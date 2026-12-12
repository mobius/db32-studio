import {createMachine} from './kit/assets/engine/scripts/wasm-host.mjs'
import {readFileSync,writeFileSync} from 'node:fs'
import {png} from './kit/assets/engine/scripts/png.mjs'
import {once} from 'node:events'
const m=createMachine()
m.load(readFileSync('demo.db32'))
let peak=0
for(let f=1;f<=528;f++){
  m.runFrames(1)
  m.audio()
  peak=Math.max(peak,m.info().gpu.lastTicks)
  if(f<=16) continue
  const frame=m.frame()
  if(f%64===0) writeFileSync('artifacts/final/coast-'+f+'.png',png(160,120,frame))
  if(!process.stdout.write(Buffer.from(frame))) await once(process.stdout,'drain')
}
console.error({peak,dispatches:m.info().gpu.dispatches})
