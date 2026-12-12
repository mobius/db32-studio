import {createMachine} from '../../../kit/assets/engine/scripts/wasm-host.mjs';
import {png} from '../../../kit/assets/engine/scripts/png.mjs';
import {readFileSync,writeFileSync,mkdirSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {link} from '../../library.mjs';
import {compile} from '../../cc.mjs';
import {fileURLToPath} from 'node:url';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const dir='../../../artifacts/infinity/mix';
mkdirSync(dir,{recursive:true});
const asm=link('main.c',compile,p=>readFileSync(p,'utf8').replace(/    screen_start[\s\S]*?\n}/,'    sound_only(tide, tideEnd, score, scoreEnd);\n    return 0;\n}').replace('#pragma db32 gpu "scene.c"','').replace('#pragma db32 data "flight.c"','').replace('flight, flightEnd, route, routeEnd, ',''));
writeFileSync(dir+'/sound.asm',asm);
execFileSync(process.execPath,['../../../kit/scripts/compress.mjs',dir+'/sound.asm','-o',dir+'/sound.db32','--load','0x2d000'],{stdio:'inherit'});
const m=createMachine();m.load(readFileSync(dir+'/sound.db32'));
const raw=Buffer.alloc(14400*800*4);
let offset=0,peak=0;
for(let f=0;f<14400;f++){
  m.runFrames(1);
  for(const s of m.audio()){
    peak=Math.max(peak,Math.abs(s));
    raw.writeInt16LE(Math.min(32767,Math.max(-32768,Math.round(s*32768))),offset);offset+=2;
  }
}
console.log({peak,offset});writeFileSync(dir+'/audio.raw',raw);
