#pragma db32 gpu "scene.c"
#pragma db32 spu "track.c"
#pragma db32 data "notes.c"
extern int prism, prismEnd, song, songEnd, notes, notesEnd;
#include "../../lib/runtime.h"

int main(void) {
    screen_start(prism, prismEnd);
    soundtrack(song, songEnd, notes, notesEnd);
    while (1) {
        draw_frame(255);
        present();
    }
}
