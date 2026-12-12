import {createMachine} from '../kit/assets/engine/scripts/wasm-host.mjs';
import {readFileSync,writeFileSync,unlinkSync,mkdirSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {createHash} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import {resolve} from 'node:path';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const hash=b=>createHash('sha256').update(b).digest('hex');
const vm=resolve(process.argv[2]??(process.platform==='win32'?'db32.exe':'db32'));
const full=process.argv.includes('--full');
const dir='../artifacts/native';
mkdirSync(dir,{recursive:true});
const rows=[];
for(const name of ['lumen','basalt','starter','afterglow','prism','orbit','coast','ark','infinity']){
  const cart=name==='coast'?'../minic/coast/coast.db32':'../minic/demos/'+name+'/cart.db32';
  const path=dir+'/'+name;
  const frames=full&&['lumen','basalt'].includes(name)?528:16;
  const binary=readFileSync(cart);
  assert(binary.length<=4096);
  const stats=execFileSync(vm,[cart,String(frames),path+'.rgb',path+'.wav'],{encoding:'utf8'}).trim();
  const rgb=readFileSync(path+'.rgb'),wav=readFileSync(path+'.wav');
  const m=createMachine();m.load(binary);
  let sample=44,peak=0;
  for(let f=0;f<frames;f++){
    m.runFrames(1);
    const frame=m.frame();
    peak=Math.max(peak,m.exports.db_gpu_last_ticks());
    for(let i=0;i<19200;i++){
      for(let c=0;c<3;c++){
        const actual=rgb[57600*f+3*i+c],expected=frame[4*i+c];
        if(actual!==expected) throw Error(name+' frame '+(f+1)+' pixel '+i+' channel '+c+' expected '+expected+' got '+actual+' '+stats+' ref '+JSON.stringify(m.info()));
      }
    }
    for(const x of m.audio()){
      const expected=Math.max(-32768,Math.min(32767,Math.round(x*32768)));
      if(wav.readInt16LE(sample)!==expected)throw Error(name+' PCM mismatch at '+sample);
      sample+=2;
    }
  }
  assert.equal(sample,wav.length);assert.equal(rgb.length,frames*57600);
  assert(stats.includes('dispatches='+m.info().gpu.dispatches+' '));
  assert(stats.includes('max_gpu='+peak+' '));
  const result={name,bytes:binary.length,frames,cart:hash(binary),rgb24:hash(rgb),wav:hash(wav),stats};
  rows.push(result);console.log(name,stats,'exact match');
  writeFileSync(dir+(full?'/full.json':'/smoke.json'),JSON.stringify(rows,null,2));
  unlinkSync(path+'.rgb');unlinkSync(path+'.wav');
}
