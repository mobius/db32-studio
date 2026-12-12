#include "../../lib/audio/pluck.h"
void song(void) {
#include "../../lib/audio/clock.h"
    tempo(409600, 12800);
    pluck(0, 128, 0.36, decay.f, 0.18, 0.18);
    pluck(0, 160, 0.12, envelope.f, 0.09, 0.057);
    pluck(3, 160, 0.1, envelope.f, 0.027, 0.062);
    pluck(0, 192, 0.62, decay.f, 0.15, 0.145);
    pluck(3, 192, 0.1, envelope.f, 0.055, 0.026);
    pluck(6, 192, 0.08, envelope.f, 0.016, 0.04);
#include "../../lib/audio/drums.h"
#include "../../lib/audio/stereo.h"
}
