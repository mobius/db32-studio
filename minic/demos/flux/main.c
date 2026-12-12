#pragma db32 spu "track.c"
#pragma db32 data "notes.c"
extern int song, songEnd, notes, notesEnd;
#include "../../lib/game.h"
#include "../../lib/game_music.h"
#define MODE 0
#define SCORE 4
#define TICK 8
#define ACTION 336
#define SHIP 16
#define GATE 20
#define GAP 24
#define READY 0
#define RUN 1
#define LOST 2
#define WON 3
int x, y, z;
static inline void reset(void) {
    store(state, SHIP, 80);
    store(state, GATE, 20);
    store(state, GAP, 106);
    store(state, SCORE, 0);
    store(state, MODE, READY);
}
static inline void update(void) {
    if (load(pad, PRESSED) & BACK) reset();
    if (load(state, MODE) != RUN) {
        if (load(pad, PRESSED) & ACTION) {
            reset();
            store(state, MODE, RUN);
        }
    }
    if (load(state, MODE) == RUN) {
        x = load(state, SHIP);
        y = load(pad, HELD);
        z = 2;
        if (y & FIRE) z = 4;
        if (y & LEFT) x = x - z;
        if (y & RIGHT) x = x + z;
        if (y & CLICK) x = load(pad, POINTER) & 255;
        if (x < 9) x = 9;
        if (x > 150) x = 150;
        store(state, SHIP, x);
        y = load(state, GATE);
        y = y + 1 + (load(state, SCORE) >> 2);
        z = load(state, GAP);
        if ((y >= 85) & (y <= 101)) {
            if ((x < z - 15) | (x > z + 15)) store(state, MODE, LOST);
        }
        if (y > 116) {
            y = 10;
            x = load(state, SCORE) + 1;
            store(state, SCORE, x);
            if (x == 10) store(state, MODE, WON);
            z = (z * 13 + 37) & 127;
            if (z > 104) z = z - 88;
            store(state, GAP, z + 28);
        }
        store(state, GATE, y);
    }
    store(state, TICK, load(state, TICK) + 1);
}
static inline void sky(void) {
    clear_screen(0);
    x = 0;
    while (x < 70) {
        y = (x * 53 + 3) & 127;
        z = (load(state, TICK) + x * x * 13) & 127;
        if (z < 120) {
            ptr = page + z * 160 + y + 16;
            store8(ptr, 0, 1 + (x & 3));
        }
        x = x + 1;
    }
    y = load(state, TICK) & 15;
    while (y < 120) {
        box(0, y, 160, 1, 1);
        y = y + 16;
    }
    y = 0;
    while (y < 120) {
        x = 10 + ((y * 3) >> 3);
        ptr = page + y * 160 + 80 - x;
        store8(ptr, 0, 1);
        ptr = ptr + x + x;
        store8(ptr, 0, 1);
        x = x >> 1;
        ptr = ptr - x;
        store8(ptr, 0, 1);
        ptr = ptr - x - x;
        store8(ptr, 0, 1);
        y = y + 1;
    }
    box(1, 0, 2, 120, 2);
    box(157, 0, 2, 120, 2);
    box(3, 0, 1, 120, 3);
    box(156, 0, 1, 120, 3);
}
static inline void gate(void) {
    y = load(state, GATE);
    x = load(state, GAP) - 20;
    z = x + 40;
    box(0, y, x, 7, 5);
    box(z, y, 160, 7, 5);
    box(0, y, x, 2, 6);
    box(z, y, 160, 2, 6);
    x = x - 5;
    box(x, y, 5, 7, 7);
    box(z, y, 5, 7, 7);
    x = x + 11;
    y = y + 3;
    box(x, y, 28, 1, 2);
}
static inline void ship(void) {
    x = load(state, SHIP);
    y = 101;
    z = 9 + (load(state, TICK) & 7);
    x = x - 2;
    box(x, y, 5, z, 2);
    box(x, y, 5, 7, 3);
    x = x + 2;
    box(x, y, 1, z, 4);
    y = 0;
    while (y < 9) {
        z = 91 + y;
        x = load(state, SHIP) - y;
        ptr = page + z * 160 + x;
        store8(ptr, 0, 3);
        store8(ptr, 1, 4);
        ptr = ptr + y * 2;
        store8(ptr, 0, 4);
        store8(ptr, 1, 3);
        y = y + 1;
    }
    x = load(state, SHIP) - 3;
    box(x, 96, 7, 6, 4);
    x = x + 2;
    box(x, 95, 3, 5, 2);
    box(x, 95, 3, 2, 7);
}
static inline void hud(void) {
    box(0, 0, 160, 10, 0);
    z = 0;
    while (z < 10) {
        x = 11 + z * 14;
        y = 2;
        if (z < load(state, SCORE)) y = 7;
        box(x, 3, 11, 4, y);
        z = z + 1;
    }
    if (load(state, MODE) != RUN) {
        box(39, 33, 82, 15, 2);
        box(40, 34, 80, 13, 0);
        if (load(state, MODE) == READY) {
        sprite5(44, 38, 1096767, 4);
        sprite5(52, 38, 32539681, 4);
        sprite5(60, 38, 33080881, 4);
        sprite5(68, 38, 18157905, 4);

        sprite5(84, 38, 33092671, 4);
        sprite5(92, 38, 18415150, 4);
        sprite5(100, 38, 4329631, 4);
        sprite5(108, 38, 32554047, 4);
        } else {
            if (load(state, MODE) == LOST) {
        sprite5(64, 38, 32539681, 6);
        sprite5(72, 38, 15255086, 6);
        sprite5(80, 38, 33061951, 6);
        sprite5(88, 38, 4329631, 6);
            } else {
        sprite5(68, 38, 11195953, 7);
        sprite5(76, 38, 32641183, 7);
        sprite5(84, 38, 18667121, 7);
            }
        }
        box(62, 47, 36, 23, 2);
        box(63, 47, 34, 22, 0);
        y = 0;
        while (y < 13) {
            z = 50 + y;
            x = 74 + y;
            if (load(state, MODE) == READY) {
                if (y > 6) x = 86 - y;
                x = x - 73;
                box(77, z, x, 1, 3);
            } else {
                if (load(state, MODE) == LOST) {
                    box(x, z, 2, 1, 6);
                    x = 86 - y;
                    box(x, z, 2, 1, 6);
                } else {
                    if (y < 5) x = 82 - y;
                    z = 62 - y;
                    box(x, z, 3, 2, 7);
                }
            }
            y = y + 1;
        }
    }
}
int main(void) {
    game_init();
    music(song, songEnd, notes, notesEnd);
    palette(0, 9, 10, 32);
    palette(1, 27, 27, 66);
    palette(2, 65, 51, 150);
    palette(3, 23, 234, 247);
    palette(4, 240, 251, 255);
    palette(5, 139, 23, 93);
    palette(6, 255, 68, 126);
    palette(7, 255, 212, 78);
    reset();
    while (1) {
        update();
        sky();
        gate();
        ship();
        hud();
        flip_screen();
    }
}
