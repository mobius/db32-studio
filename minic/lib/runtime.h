#include "devices.h"
#include "render.h"
#include "sound.h"
#include "display.h"

static inline void screen_start(int program, int stop) {
    devices_init();
    gpu_plain(program, stop);
    display_init();
    pages_init();
}
static inline void soundtrack(int program, int stop, int table, int limit) {
    audio_init(program, stop);
    audio_data(table, limit);
    audio_play();
}
static inline void sound_only(int program, int stop, int table, int limit) {
    devices_init();
    rw = 3;
    one = 1;
    soundtrack(program, stop, table, limit);
}
