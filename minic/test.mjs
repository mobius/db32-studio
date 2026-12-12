import assert from 'node:assert/strict';
import {compile} from './cc.mjs';
import {createMachine} from '../kit/assets/engine/scripts/wasm-host.mjs';
import {readFileSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';

process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const body=s=>'int main(void) { '+s+' }';
const machine=createMachine();
function check(program, expected) {
  const asm=compile(body(program+
    ' int ram=0x10000; int video=0xf5000; store(ram,0,result);'+
    ' store(video,4,480); store(video,8,4); store(video,16,1); store(video,20,1); return 0;'));
  machine.load(machine.assemble(asm));
  machine.runFrames(3);
  const [r,g,b]=machine.frame();
  assert.equal(r | (g<<8) | (b<<16),expected,program);
}
check('int result=2+3*4<<1;',28);
check('int result=0; int i=5; while(i>0){result=result+i; i=i-1;}',15);
check('int result=1; do {result=result*2;} while(result!=16);',16);
check('int result=0; if(3<=2) result=5; else result=11;',11);
check('int result=(1+2)*(4+5)+(-3<0);',28);
check('int result=5; result=(result+2)*(result-1);',28);
check('int p=0x10000; store(p,4,0xabcdef); int result=load(p,4);',0xabcdef);
check('int result=(1==1)+(2!=1)+(3>=2)+(1<=0);',3);
for(const bad of ['int a=1; int a=2;', 'a=3;', 'int a=2; store(a,3,1);','int a=5/2;', 'int a=1', 'int a=0x100000000;'])
  assert.throws(()=>compile(body(bad)),/^[^:]+: 1:[0-9]+:/);
console.log('8 reference execution tests + 6 diagnostics passed');
execFileSync(process.execPath,['cc.mjs','main.c','generated.asm','kernels.asm'],{stdio:'inherit'});
execFileSync(process.execPath,['../kit/scripts/compress.mjs','generated.asm','-o','generated.db32','--load','0x2d000'],{stdio:'inherit'});
assert.ok(readFileSync('generated.db32').equals(readFileSync('../demo.db32')),'cartridge differs from original');
console.log('Sunspin binary matches byte for byte');
