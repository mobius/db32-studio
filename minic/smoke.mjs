import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import {fileURLToPath} from 'node:url';
import {readFileSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {link} from './library.mjs';
import {compile} from './cc.mjs';
import {kernel} from './compute.mjs';
import {createMachine} from '../kit/assets/engine/scripts/wasm-host.mjs';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const golden={"afterglow":"c0ecbce663b691980a18a3a76a39404860c83db2b363130cc5b23d8d7cb9e5fa","orbit":"426ddfccbf525273abc55c7dccc5d0027771bbd6f955d203cd8d99f45b706be7","prism":"039ceb6ae63ab91209015df8aafba2de94db4dd0186048c7d702a69a4138e480"};
for(const name of ['afterglow','prism','orbit','starter']) {
  execFileSync(process.execPath,['demo.mjs',name],{stdio:'inherit'});
  const cart=readFileSync('demos/'+name+'/cart.db32');
  if(golden[name]) assert.equal(createHash('sha256').update(cart).digest('hex'),golden[name],name+' changed since validation');
  const m=createMachine();
  m.load(cart);
  for(let f=0;f<12;f++){m.runFrames(1);m.audio();}
  assert(m.info().gpu.dispatches>0&&m.frame().some((x,i)=>i%4!==3&&x>0));
}
// Exercise devices independently, without linking the unused kernel.
for(const visual of [true,false]) {
  const src=visual?
    '#pragma db32 gpu "scene.c"\nextern int pixels, pixelsEnd;\n#include "../../lib/runtime.h"\nint main(void){screen_start(pixels,pixelsEnd);while(1){draw_frame(511);present();}}':
    '#pragma db32 spu "track.c"\n#pragma db32 data "notes.c"\nextern int song,songEnd,notes,notesEnd;\n#include "../../lib/runtime.h"\nint main(void){sound_only(song,songEnd,notes,notesEnd);return 0;}';
  const asm=link('demos/starter/main.c',compile,p=>p.endsWith('main.c')?src:readFileSync(p,'utf8'));
  const m=createMachine();m.load(m.assemble(asm));
  let sound=false;
  for(let i=0;i<10;i++){m.runFrames(1);sound = m.audio().some(x=>x!==0)||sound;}
  assert.equal(m.info().gpu.dispatches>0,visual);
  assert.equal(sound,!visual);
}
assert.throws(()=>kernel('void over(void){\nLane '+Array.from({length:31},(_,i)=>'r'+i).join(',')+';\nr0.f = r1.f + 1;\n}'),/scratch/);
console.log('4 projects + graphics-only + audio-only + register pressure passed');
