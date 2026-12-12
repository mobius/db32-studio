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
    while (1) {
        draw_frame(8191);
        present();
        wfi();
        wfi();
    }
}
