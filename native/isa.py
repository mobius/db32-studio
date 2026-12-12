# Optional instruction-set test. Calls exported public functions in our own static Linux binaries.
import sys, pathlib, json, hashlib
root=pathlib.Path(__file__).resolve().parent
sys.path.insert(0,str(root/'test-tools'))
from elftools.elf.elffile import ELFFile
from unicorn import *
from unicorn.arm64_const import *
from unicorn.arm_const import *
from unicorn.riscv_const import *
targets={
 'aarch64-linux-musl':(UC_ARCH_ARM64,UC_MODE_ARM,UC_ARM64_REG_SP,UC_ARM64_REG_LR,[UC_ARM64_REG_X0,UC_ARM64_REG_X1,UC_ARM64_REG_X2]),
 'arm-linux-musleabihf':(UC_ARCH_ARM,UC_MODE_ARM,UC_ARM_REG_SP,UC_ARM_REG_LR,[UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2]),
 'riscv64-linux-musl':(UC_ARCH_RISCV,UC_MODE_RISCV64,UC_RISCV_REG_SP,UC_RISCV_REG_RA,[UC_RISCV_REG_A0,UC_RISCV_REG_A1,UC_RISCV_REG_A2])
}
def run(target, prefix):
    arch,mode,sp,lr,args=targets[target]
    u=Uc(arch,mode)
    with open(root/(prefix+target),'rb') as f:
        elf=ELFFile(f)
        syms={s.name:s.entry.st_value for s in elf.get_section_by_name('.symtab').iter_symbols()}
        segments=[s for s in elf.iter_segments() if s.header.p_type=='PT_LOAD']
        lo=min(s.header.p_vaddr for s in segments)&~4095
        hi=(max(s.header.p_vaddr+s.header.p_memsz for s in segments)+4095)&~4095
        u.mem_map(lo,hi-lo)
        for s in segments:u.mem_write(s.header.p_vaddr,s.data())
    if arch==UC_ARCH_ARM:
        u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000)
        u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
    if arch==UC_ARCH_RISCV:
        u.reg_write(UC_RISCV_REG_MSTATUS,0x6000)
        if '__global_pointer$' in syms:u.reg_write(UC_RISCV_REG_GP,syms['__global_pointer$'])
    u.mem_map(0x10000000,0x400000)
    vm=0x10000000
    end=0x103f0000
    def call(name,*values):
        u.reg_write(sp,0x103e0000)
        u.reg_write(lr,end)
        for reg,val in zip(args,values):u.reg_write(reg,val)
        u.emu_start(syms[name],end,timeout=300000000)
        assert u.reg_read(UC_ARM_REG_PC if arch==UC_ARCH_ARM else UC_ARM64_REG_PC if arch==UC_ARCH_ARM64 else UC_RISCV_REG_PC)==end
        return u.reg_read(args[0])
    if '--game' in sys.argv:
        args=args+[{UC_ARCH_ARM:UC_ARM_REG_R3,UC_ARCH_ARM64:UC_ARM64_REG_X3,UC_ARCH_RISCV:UC_RISCV_REG_A3}[arch]]
        cart=(root.parent/'minic/demos/flux/cart.db32').read_bytes()
        u.mem_write(0x10100000,cart)
        assert call('db_load',vm,0x10100000,len(cart))==1
        for key in [0]*8+[64,2,18,256]:
            call('db_input',vm,key,37,55)
            assert call('db_frame',vm,0,0)==1
            if key:
                expected={64:80,2:82,18:86,256:37}[key]
                assert call('db_peek',vm,0x2c050)==expected
        assert call('db_peek',vm,0x2c000)==256
        result={'target':prefix+target,'game':'flux','frames':12,'ship_x':37,'keys':[64,2,18,256]}
        (root.parent/'artifacts/native'/(prefix+target+'-game.json')).write_text(json.dumps(result,indent=2))
        print(result,flush=True)
        return
    results=[]
    for name in ('lumen','basalt'):
        cart=(root.parent/'minic'/'demos'/name/'cart.db32').read_bytes()
        u.mem_write(0x10100000,cart)
        assert call('db_load',vm,0x10100000,len(cart))==1
        digest=hashlib.sha256()
        count=6 if "--quick" in sys.argv else 16
        for frame in range(count):
            assert call('db_frame',vm,0,0)==1
            digest.update(u.mem_read(call('db_rgb',vm),57600))
        ref=next(row for row in json.loads((root.parent/'artifacts/native/smoke.json').read_text()) if row['name']==name)
        print(target,name,digest.hexdigest(),flush=True)
        if count==16:assert digest.hexdigest()==ref['rgb24']
        else:
            import subprocess,tempfile
            with tempfile.TemporaryDirectory(dir=root) as d:
                rgb=pathlib.Path(d)/'ref.rgb'
                subprocess.run([root/'db32.exe',root.parent/'minic'/'demos'/name/'cart.db32',str(count),rgb,rgb.with_suffix('.wav')],check=True)
                assert digest.hexdigest()==hashlib.sha256(rgb.read_bytes()).hexdigest()
        results.append({'name':name,'frames':count,'rgb24':digest.hexdigest()})
    (root.parent/'artifacts/native'/(prefix+target+('-quick' if count==6 else '')+'.json')).write_text(json.dumps(results,indent=2))
if __name__=='__main__':
    prefix='tiny-' if '--tiny' in sys.argv else 'db32-'
    for target in ([a for a in sys.argv[1:] if a in targets] or list(targets)):
        try:run(target,prefix)
        except Exception:
            import traceback
            traceback.print_exc()
            failed=True
    if globals().get('failed'):sys.exit(1)
