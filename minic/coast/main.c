#include "scene.h"
#include "song.h"
#include "../lib/devices.h"
#include "../lib/render.h"
#include "../lib/display.h"
#include "../lib/sound.h"

int main(void) {
    devices_init();
    gpu_init(trace, traceEnd);
    gpu_data(model, modelEnd);
    display_init();
    audio_init(music, musicEnd);
    audio_data(score, scoreEnd);
    audio_play();
    pages_init();
    while (1) {
        draw_frame(511);
        present();
    }
}
