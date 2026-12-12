// Exercise the same entry points as Studio in a private temporary project.
import {readFileSync,writeFileSync,appendFileSync,rmSync,readdirSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {execFileSync} from 'node:child_process';
import {randomBytes} from 'node:crypto';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('../',import.meta.url)));
const name='test_'+randomBytes(8).toString('hex');
const src='minic/demos/'+name,cart=src+'/cart.db32';
function job(action,success=true){
 try{execFileSync(process.execPath,['studio/work.mjs',action,name],{windowsHide:true});}
 catch(error){if(success)throw error;return readFileSync('studio/out/status.txt','utf8')}
 if(!success)throw Error(action+' unexpectedly succeeded');
}
job('new');
try{
 job('build');const original=readFileSync(cart);
 assert(original.length<=4096);
 job('verify');assert.deepEqual(readFileSync(cart),original);
 writeFileSync(src+'/demo.json','{"frames":32}');
 job('play');job('play');
 assert.match(readFileSync('studio/out/status.txt','utf8'),/Cached loop/);
 assert.equal(readFileSync('studio/out/loop.wav').length,44+32*3200);
 appendFileSync(src+'/main.c','\n???');
 assert.match(job('build',false),/unexpected token/);
 assert.deepEqual(readFileSync(cart),original);
 writeFileSync(cart,Buffer.alloc(4097));
 assert.match(job('play',false),/4096/);
 console.log('PASS new, build, verify, playback, cache, failed build rollback, 4097-byte rejection');
}finally{
 rmSync(src,{recursive:true});
 for(const f of readdirSync('studio/out'))if(f.startsWith(name+'.'))rmSync('studio/out/'+f);
}
