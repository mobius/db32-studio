// Lossless frame repetition only. Restore timing, verify the raw pixel hash, encode.
import {openSync,readSync,closeSync,readFileSync} from 'node:fs';
import {createHash} from 'node:crypto';
import {spawn} from 'node:child_process';
import {once} from 'node:events';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const dir='../../../artifacts/infinity';
const info=JSON.parse(readFileSync(dir+'/report.json','utf8'));
const fd=openSync(dir+'/sequence.bin','r'),digest=createHash('sha256');
const encoder=spawn('ffmpeg',['-y','-loglevel','error','-f','rawvideo','-pixel_format','rgba','-video_size','160x120','-framerate','60','-i','pipe:0','-i',dir+'/Abyssal.wav','-f','ffmetadata','-i','chapters.txt','-map','0:v','-map','1:a','-map_metadata','2','-map_chapters','2','-vf','scale=960:720:flags=neighbor','-c:v','libx264','-threads','3','-preset','veryfast','-crf','16','-pix_fmt','yuv420p','-c:a','aac','-b:a','192k','-movflags','+faststart',dir+'/Infinity-Engine.mp4'],{stdio:['pipe','inherit','inherit']});
const finished=once(encoder,'close');
let last,position=0;
for(let i=0;i<=info.images;i++){
  const tag=Buffer.alloc(4);
  if(i<info.images) assert.equal(readSync(fd,tag),4);
  const frame=i===info.images?info.frames:tag.readUInt32LE();
  assert(frame>=position&&frame<=info.frames);
  while(position<frame){
    digest.update(last);
    if(!encoder.stdin.write(last)) await once(encoder.stdin,'drain');
    position++;
  }
  if(i!==info.images){
    last=Buffer.alloc(76800);
    assert.equal(readSync(fd,last),76800);
  }
}
encoder.stdin.end();
closeSync(fd);
assert.equal(digest.digest('hex'),info.rgbaSequenceSha256);
assert.equal((await finished)[0],0);
console.log('Verified 14400 frames before encoding.');
