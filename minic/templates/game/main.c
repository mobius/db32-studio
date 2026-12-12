#pragma db32 spu "track.c"
#pragma db32 data "notes.c"
extern int song, songEnd, notes, notesEnd;
#include "../../lib/game.h"
#include "../../lib/game_music.h"

// Collect the yellow spark. Arrow keys or WASD, click to teleport.
int x, y, keys;
int main(void) {
    game_init();
    music(song, songEnd, notes, notesEnd);
    palette(0, 10, 11, 36);
    palette(1, 38, 239, 245);
    palette(2, 255, 201, 67);
    x = 40;
    y = 60;
    store(state, 0, 100);
    store(state, 4, 0);
    while (1) {
        keys = load(pad, HELD);
        if (keys & LEFT) x = x - 2;
        if (keys & RIGHT) x = x + 2;
        if (keys & UP) y = y - 2;
        if (keys & DOWN) y = y + 2;
        if (keys & CLICK) {
            x = load(pad, POINTER) & 255;
            y = load(pad, POINTER) >> 8;
        }
        if (x < 0) x = 0;
        if (x > 155) x = 155;
        if (y < 0) y = 0;
        if (y > 115) y = 115;
        clear_screen(0);
        sprite5(x, y, 15255086, 1);
        keys = load(state, 0);
        sprite5(keys, 60, 4539716, 2);
        overlaps(x, y, 5, 5, keys, 60, 5, 5);
        if (row) {
            store(state, 0, 10 + ((keys + 57) & 127));
            store(state, 4, load(state, 4) + 1);
        }
        keys = load(state, 4) & 31;
        box(2, 3, keys, 2, 2);
        flip_screen();
    }
}
