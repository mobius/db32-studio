// Full uncut reference capture for a sequence longer than validate.mjs's 3600-frame limit.
import {createMachine} from '../../../kit/assets/engine/scripts/wasm-host.mjs';
import {png} from '../../../kit/assets/engine/scripts/png.mjs';
import {readFileSync,writeFileSync,mkdirSync,closeSync,openSync,writeSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {createHash} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const dir='../../../artifacts/infinity';
mkdirSync(dir,{recursive:true});
const cart=readFileSync('cart.db32');
const hash=bytes=>createHash('sha256').update(bytes).digest('hex');
const m=createMachine();
m.load(cart);
const start=Date.now(),frames=14400,skip=16;
const pcm=Buffer.alloc((frames+skip)*3200);
const movieHash=createHash('sha256');
const indexed=openSync(dir+'/sequence.bin','w');
let previous=null,offset=0,peak=0,sum=0,clipped=0,changes=0,gpu=0,spu=0;
for(let f=-skip;f<frames;f++){
  m.runFrames(1);
  const samples=m.audio();
  for(const s of samples) {
    assert(Number.isFinite(s));
    peak=Math.max(peak,Math.abs(s));sum+=s*s;
    if(Math.abs(s)>=1)clipped++;
    pcm.writeInt16LE(Math.min(32767,Math.max(-32768,Math.round(s*32768))),offset);offset+=2;
  }
  gpu=Math.max(gpu,m.exports.db_gpu_last_ticks());
  spu=Math.max(spu,m.exports.db_spu_last_ticks());
  if(f<0)continue;
  const image=Buffer.from(m.frame());
  movieHash.update(image);
  if(!previous||!previous.equals(image)){
    const frame=Buffer.alloc(4);
    frame.writeUInt32LE(f);
    writeSync(indexed,frame);writeSync(indexed,image);
    changes++;
    previous=image;
  }
  if(f%450===0){
    writeFileSync(dir+'/still-'+String(f).padStart(5,'0')+'.png',png(160,120,image));
    console.log(f,Math.round((Date.now()-start)/1000),peak,gpu);
  }
}
closeSync(indexed);
const machine=m.info();
const audio=pcm.subarray(skip*3200);
const report={ok:!machine.audio.overruns&&!clipped&&peak>0&&changes>1000&&offset===pcm.length,
  backend:'wasm-reference',cartridgeSha256:hash(cart),frames,skip,seconds:frames/60,wallMs:Date.now()-start,
  rgbaSequenceSha256:movieHash.digest('hex'),images:changes,maxDispatchTicks:gpu,maxObservedSPUTicks:spu,
  audio:{peak,rms:Math.sqrt(2*sum/offset),clipped,pcm16Sha256:hash(audio)},machine};
writeFileSync(dir+'/report.json',JSON.stringify(report,null,2));
console.log(report);
assert(report.ok);
execFileSync('ffmpeg',['-y','-loglevel','error','-f','s16le','-ar','48000','-ac','2','-i','pipe:0',dir+'/Abyssal.wav'],{input:audio});
await import('./film.mjs');
