import fs from 'node:fs';
import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('../',import.meta.url)));
const [action,name]=process.argv.slice(2);
const host=process.env.DB32_TCC==='1'?'native/tcc-host.exe':'native/db32.exe';
const dir='studio/out', log=s=>fs.writeFileSync(dir+'/status.txt',s);
fs.mkdirSync(dir,{recursive:true});
const run=(...args)=>execFileSync(process.execPath,args,{windowsHide:true});
function publish(input,cart){
 const staging=cart+'.building';
 fs.copyFileSync(input,staging);
 fs.renameSync(staging,cart);
}
async function work(){
 assert(/^[a-z][a-z0-9_-]{0,39}$/.test(name));
 if(action==='game'){
  assert(name!=='coast');
  const dest='minic/demos/'+name;
  fs.mkdirSync(dest);
  for(const file of ['main.c','game.json','track.c','notes.c'])fs.copyFileSync('minic/templates/game/'+file,dest+'/'+file);
  log('Game created   /   Build then use F5 to run');return;
 }
 if(action==='new'){assert(name!=='coast','Reserved project name');run('minic/new.mjs',name);log('Created '+name);return}
 assert(['build','verify','play'].includes(action));
 const src=name==='coast'?'minic/coast':'minic/demos/'+name, cart=src+(name==='coast'?'/coast.db32':'/cart.db32'), temp=dir+'/'+name;
 if(action!=='play'){
  log('Compiling MiniC and packing cartridge...');
  run('minic/cc.mjs',src+'/main.c',temp+'.asm');
  const pack=name==='infinity'?'compress-research':'compress';
  run('kit/scripts/'+pack+'.mjs',temp+'.asm','-o',temp+'.db32','--load','0x2d000');
  const bytes=fs.statSync(temp+'.db32').size;
  assert(bytes<=4096,bytes+' B exceeds 4096 B. Previous cartridge retained.');

 }
 const input=action==='play'?cart:temp+'.db32';
 const bin=fs.readFileSync(input);
 assert(bin.length<=4096);
 const count=action==='verify'?32:action==='build'?18:(fs.existsSync(src+'/demo.json')?JSON.parse(fs.readFileSync(src+'/demo.json')).frames:512)+16;
 assert(Number.isInteger(count)&&count>16&&count<=3600);
 const key=dir+'/playback.key';
 const fingerprint=Buffer.concat([Buffer.from(host),bin]);
 if(action==='play'&&fs.existsSync(key)&&fingerprint.equals(fs.readFileSync(key))&&fs.existsSync(dir+'/video.rgb')&&fs.statSync(dir+'/video.rgb').size===count*57600&&fs.existsSync(dir+'/loop.wav')&&fs.statSync(dir+'/loop.wav').size===(count-16)*3200+44){log('Cached loop   /   '+(count-16)+' frames');return}
 fs.rmSync(key,{force:true});
 log('Rendering '+count+' frames in the C VM...');
 const stats=execFileSync(host,[input,String(count),dir+'/video.rgb',dir+'/sound.wav'],{windowsHide:true,encoding:'utf8'});
 const rgb=fs.readFileSync(dir+'/video.rgb'), wav=fs.readFileSync(dir+'/sound.wav');
 assert.equal(rgb.length,count*57600);
 fs.writeFileSync(dir+'/'+name+'.poster',Buffer.concat([bin,rgb.subarray(17*57600,18*57600)]));
 if(action==='build'){publish(input,cart);log('Built '+name+'   /   '+bin.length+' bytes');return}
 if(action==='verify'){
  log('Comparing RGB and audio with DB32 WASM...');
  const {createMachine}=await import('../kit/assets/engine/scripts/wasm-host.mjs');
  const m=createMachine();m.load(bin);
  let off=44;
  for(let i=0;i<count;i++){
   m.runFrames(1);
   const frame=m.frame();
   for(let j=0;j<57600;j++)if(frame[j+Math.floor(j/3)]!==rgb[i*57600+j])throw Error('RGB mismatch at frame '+i+' byte '+j);
   for(const x of m.audio()){
    if(wav.readInt16LE(off)!==Math.max(-32768,Math.min(32767,Math.round(x*32768))))throw Error('PCM mismatch at byte '+off);
    off+=2;
   }
  }
  assert.equal(wav.length,off);
  fs.copyFileSync(input,cart);
  log('PASS   /   32 frames   /   RGB + stereo PCM identical');
 }else{
  const size=(count-16)*3200;
  const sound=Buffer.alloc(44+size);wav.copy(sound,0,0,44);wav.copy(sound,44,44+16*3200);
  sound.writeUInt32LE(size+36,4);sound.writeUInt32LE(size,40);
  fs.writeFileSync(dir+'/loop.wav',sound);
  fs.writeFileSync(key,fingerprint);
  log('Loop   /   '+(count-16)+' frames   /   48 kHz stereo');
 }
 console.log(stats);
}
try {await work()}
catch(e){const msg=String(e.stderr||e.message);log(msg.split('\n').find(x=>/Error:/.test(x))||msg);console.error(msg);process.exitCode=1}
