import {mkdirSync,writeFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
process.chdir(fileURLToPath(new URL('.',import.meta.url)));
const name=process.argv[2];
if(!/^[a-z][a-z0-9_-]*$/.test(name??'')) throw Error('node new.mjs <lowercase-name>');
const dest='demos/'+name;
mkdirSync(dest); // never overwrite an existing project
const save=(path,text)=>writeFileSync(dest+'/'+path,text,{flag:'wx'});
save('demo.json','{"frames":512}\n');
save('main.c',`#pragma db32 gpu "scene.c"
#pragma db32 spu "track.c"
#pragma db32 data "notes.c"
extern int pixels, pixelsEnd, song, songEnd, notes, notesEnd;
#include "../../lib/runtime.h"

int main(void) {
    screen_start(pixels, pixelsEnd);
    soundtrack(song, songEnd, notes, notesEnd);
    while (1) {
        draw_frame(511);
        present();
    }
}`);
save('scene.c',`#include "../../lib/gpu/math.h"
#include "../../lib/gpu/pixel.h"

void pixels(void) {
    Lane red, green, blue, x, y, t, angle, value, scratch;
    viewport(x, y, t, 512);
    angle.f = sqrtf(x.f*x.f + y.f*y.f) * 2 - t.f;
    sine(value, angle, scratch);
    red.f = 0.4 + 0.38 * value.f;
    green.f = 0.24 - value.f * 0.21;
    blue.f = 0.62 - value.f * 0.35;
    output_rgb(red, scratch);
}
`);
save('track.c',`#include "../../lib/audio/pluck.h"
void song(void) {
#include "../../lib/audio/clock.h"
    tempo(409600, 12800);
    pluck(0, 128, 0.23, decay.f, 0.32, 0.29);
    pluck(3, 128, 0.15, envelope.f, 0.08, 0.15);
#include "../../lib/audio/stereo.h"
}
`);
const table=[0,...[48,52,55,59,60,62,64,67].map(m=>Math.round(440*2**((m-69)/12)*2**32/48000)),...Array(23).fill(0)];
save('notes.c','const unsigned int notes[] = {'+table.join(', ')+'};\nconst unsigned char phrase[] = {1,3,5,7,8,0,7,5,2,3,5,7,8,0,6,5,1,3,5,7,8,0,7,5,3,4,6,7,8,6,4,3};\n');
console.log('Created '+dest+'\nnode demo.mjs '+name+' test');
