// One pad snapshot per DB32 frame. Words 0,4,8,12 are held,down,up,xy.
#define LEFT 1
#define RIGHT 2
#define UP 4
#define DOWN 8
#define FIRE 16
#define BACK 32
#define START 64
#define SELECT 128
#define CLICK 256
#define HELD 0
#define PRESSED 4
#define RELEASED 8
#define POINTER 12
int pad, state, page, port, ptr, row, end;

static inline void game_init(void) {
    pad = 0x2c000;
    state = 0x2c040;
    page = 0x10000;
    port = 0xf5000;
    store(port, 4, 160);
    store(port, 8, 3);
    store(port, 12, 0x28000);
    store(port, 16, 1);
}
static inline void flip_screen(void) {
    store(port, 0, page);
    store(port, 20, 1);
    page = page ^ 0x8000;
    wfi();
}
static inline void palette(int slot, int red, int green, int blue) {
    ptr = 0x28000 + slot * 3;
    store8(ptr, 0, red);
    store8(ptr, 1, green);
    store8(ptr, 2, blue);
}
// Clipped filled rectangle. Scratch registers ptr, row and end.
static inline void box(int left, int top, int width, int height, int color) {
    row = top;
    if (row < 0) row = 0;
    while ((row < top + height) & (row < 120)) {
        ptr = left;
        if (ptr < 0) ptr = 0;
        end = left + width;
        if (end > 160) end = 160;
        ptr = ptr + page + row * 160;
        end = end + page + row * 160;
        while (ptr < end) {
            store8(ptr, 0, color);
            ptr = ptr + 1;
        }
        row = row + 1;
    }
}
static inline void clear_screen(int slot) {
    ptr = page;
    end = page + 19200;
    row = slot * 0x01010101;
    while (ptr < end) {
        store(ptr, 0, row);
        store(ptr, 4, row);
        store(ptr, 8, row);
        store(ptr, 12, row);
        ptr = ptr + 16;
    }
}
static inline void overlaps(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh) {
    row = (ax < bx + bw) & (bx < ax + aw) & (ay < by + bh) & (by < ay + ah);
}
// Draw a transparent 5x5 monochrome sprite. Bit zero is the top-left.
// Position within x=0..155 and y=0..115.
static inline void sprite5(int left, int top, int bits, int color) {
    if ((left >= 0) & (left <= 155) & (top >= 0) & (top <= 115)) {
        ptr = page + top * 160 + left;
        row = bits;
        end = ptr + 800;
        while (ptr < end) {
            if (row & 1) store8(ptr, 0, color);
            if (row & 2) store8(ptr, 1, color);
            if (row & 4) store8(ptr, 2, color);
            if (row & 8) store8(ptr, 3, color);
            if (row & 16) store8(ptr, 4, color);
            row = row >> 5;
            ptr = ptr + 160;
        }
    }
}
