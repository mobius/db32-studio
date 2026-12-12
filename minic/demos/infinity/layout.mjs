import {createMachine} from '../../../kit/assets/engine/scripts/wasm-host.mjs';
import {png} from '../../../kit/assets/engine/scripts/png.mjs';
import {readFileSync,writeFileSync,mkdirSync} from 'node:fs';
import {execFileSync} from 'node:child_process';
import {link} from '../../library.mjs';
import {compile} from '../../cc.mjs';
import {fileURLToPath} from 'node:url';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const dir='../../../artifacts/infinity/layout';
mkdirSync(dir,{recursive:true});
const asm=link('main.c',compile,p=>readFileSync(p,'utf8').replace('store(gpu, 256, tmp);', 'store(gpu, 256, epoch); epoch = epoch + 446;').replace('soundtrack(tide, tideEnd, score, scoreEnd);','').replace('#pragma db32 spu "tide.c"','').replace('#pragma db32 data "score.c"','').replace(', tide, tideEnd, score, scoreEnd',''));
writeFileSync(dir+'/fast.asm',asm);
execFileSync(process.execPath,['../../../kit/scripts/compress.mjs',dir+'/fast.asm','-o',dir+'/fast.db32','--load','0x2d000'],{stdio:'inherit'});
const m=createMachine();m.load(readFileSync(dir+'/fast.db32'));
let count=0,prev=0,max=0;
for(let f=0;count<33;f++){
  m.runFrames(1);m.audio();
  const ticks=m.exports.db_gpu_last_ticks();
  max=Math.max(max,ticks);
  if(f>1&&m.exports.db_gpu_dispatches()!==prev) {
    prev=m.exports.db_gpu_dispatches();count++;
    writeFileSync(dir+'/'+count+'.png',png(160,120,m.frame()));
  }
}
console.log({count,max})
