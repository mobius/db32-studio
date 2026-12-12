import {execFileSync} from 'node:child_process';
import {mkdirSync,readFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const mode=process.argv[2]??'build';
assert(['build','compact','capture'].includes(mode),'node build.mjs [compact|capture]');
const run=(...args)=>execFileSync(process.execPath,args,{stdio:'inherit'});
const kit='../../../kit/scripts/';
run('../../cc.mjs','main.c','cart.asm');
run(kit+'compress.mjs','cart.asm','-o','cart.db32','--load','0x2d000');
if(mode==='compact'){
  const dir='../../../artifacts/ark/check';
  mkdirSync(dir,{recursive:true});
  run(kit+'compress-research.mjs','cart.asm','-o',dir+'/research.db32','--load','0x2d000');
  assert(readFileSync('cart.image.bin').equals(readFileSync(dir+'/research.image.bin')));
  run(kit+'validate.mjs',dir+'/research.db32','--frames','60','--out',dir+'/compact');
}
if(mode==='capture') run('capture.mjs');
