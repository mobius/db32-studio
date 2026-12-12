#pragma db32 gpu "scene.c"
#pragma db32 spu "track.c"
#pragma db32 data "notes.c"
extern int basalt, basaltEnd, song, songEnd, notes, notesEnd;
#include "../../lib/runtime.h"

int main(void) {
    screen_start(basalt, basaltEnd);
    soundtrack(song, songEnd, notes, notesEnd);
    while (1) {
        draw_frame(511);
        present();
        wfi();
    }
}
