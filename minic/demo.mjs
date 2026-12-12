import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {mkdirSync, readFileSync, writeFileSync} from 'node:fs';
import {createMachine} from '../kit/assets/engine/scripts/wasm-host.mjs';
import {png} from '../kit/assets/engine/scripts/png.mjs';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('.', import.meta.url)));
const [name, mode='build']=process.argv.slice(2);
if(!name || !/^[a-z][a-z0-9_-]+$/.test(name)||!['build','test','movie'].includes(mode))
  throw Error('node demo.mjs <project> [build|test|movie]');
const src='demos/'+name, dir='../artifacts/'+name;
const frames=JSON.parse(readFileSync(src+'/demo.json','utf8')).frames;
assert(Number.isInteger(frames)&&frames>0&&frames<=3584);
mkdirSync(dir,{recursive:true});
function node(...args){ execFileSync(process.execPath,args,{stdio:'inherit'}); }
node('cc.mjs',src+'/main.c',src+'/cart.asm');
node('../kit/scripts/compress.mjs',src+'/cart.asm','-o',src+'/cart.db32','--load','0x2d000');
if(mode==='build') process.exit(0);
node('../kit/scripts/validate.mjs',src+'/cart.db32','--frames',String(frames+16),'--out',dir);
const report=JSON.parse(readFileSync(dir+'/report.json','utf8'));
assert(report.ok && report.audio.clippedSamples===0 && report.audio.peak>0 && !report.machine.audio.overruns);
if(mode==='movie'){
  const m=createMachine();
  m.load(readFileSync(src+'/cart.db32'));
  const raw=Buffer.alloc(frames*160*120*4);
  let peak=0,changes=0;
  for(let i=-16;i<frames;i++) {
    m.runFrames(1);
    m.audio();
    peak=Math.max(peak,m.exports.db_gpu_last_ticks?.()??m.info().gpu.lastTicks);
    if(i<0) continue;
    const image=m.frame();
    const offset=i*76800;
    raw.set(image,offset);
    if(i && !raw.subarray(offset,offset+76800).equals(raw.subarray(offset-76800,offset))) changes++;
    if(i%Math.floor(frames/4)===0) writeFileSync(dir+'/still-'+i+'.png',png(160,120,image));
  }
  assert(changes>1,'static output');
  writeFileSync(dir+'/capture.json',JSON.stringify({frames,peak,changes},null,2));
  execFileSync('ffmpeg',['-loglevel','error','-y','-f','rawvideo','-pixel_format','rgba','-video_size','160x120','-framerate','60','-i','pipe:0','-ss','0.266666667','-i',dir+'/audio.wav','-vf','scale=960:720:flags=neighbor','-c:v','libx264','-threads','2','-crf','13','-pix_fmt','yuv420p','-c:a','aac','-b:a','192k','-movflags','+faststart',dir+'/'+name+'.mp4'],{input:raw});
}
