import {execFileSync} from 'node:child_process';
import {mkdirSync,readFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const mode=process.argv[2]??'build';
assert(['build','test','capture'].includes(mode),'node build.mjs [test|capture]');
const run=(...args)=>execFileSync(process.execPath,args,{stdio:'inherit'});
const kit='../../../kit/scripts/';
run('../../cc.mjs','main.c','cart.asm');
run(kit+'compress-research.mjs','cart.asm','-o','cart.db32','--load','0x2d000');
if(mode==='test')run(kit+'validate.mjs','cart.db32','--frames','120','--out','../../../artifacts/infinity/test');
if(mode==='capture'){
  run('capture.mjs');
  run('release.mjs');
}
