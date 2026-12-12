import {spawn} from 'node:child_process'
const capture=spawn(process.execPath,['capture.mjs'],{stdio:['ignore','pipe','inherit']})
const encoder=spawn('ffmpeg',['-hide_banner','-loglevel','error','-y','-f','rawvideo','-pixel_format','rgba','-video_size','160x120','-framerate','60','-i','pipe:0','-ss','0.266666667','-i','artifacts/final/audio.wav','-vf','scale=1280:960:flags=neighbor','-c:v','libx264','-crf','13','-pix_fmt','yuv420p','-c:a','aac','-b:a','192k','-movflags','+faststart','Sunspin.mp4'],{stdio:['pipe','inherit','inherit']})
capture.stdout.pipe(encoder.stdin)
for(const child of [capture,encoder]) child.on('exit',code=>{if(code)process.exitCode=code})
