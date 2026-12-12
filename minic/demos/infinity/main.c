#pragma db32 gpu "scene.c"
#pragma db32 data "flight.c"
#pragma db32 spu "tide.c"
#pragma db32 data "score.c"
extern int flight, flightEnd, route, routeEnd, tide, tideEnd, score, scoreEnd;
#include "../../lib/runtime.h"
int main(void) {
    screen_start(flight, flightEnd);
    gpu_data(route, routeEnd);
    soundtrack(tide, tideEnd, score, scoreEnd);
    int epoch = 0;
    while (1) {
        tmp = load(video, 24);
        tmp = tmp - epoch;
        if (tmp >= 14400) {
            epoch = epoch + 14400;
            tmp = tmp - 14400;
        }
        store(gpu, 256, tmp);
        store(gpu, 64, page);
        store(gpu, 16, one);
        do {
            wfi();
            tmp = load(gpu, 20);
        } while (tmp == one);
        present();
        wfi();
        wfi();
        wfi();
    }
}
