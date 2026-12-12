#include "../../lib/audio/pluck.h"
void song(void) {
#include "../../lib/audio/clock.h"
    tempo(409600, 12800);
    pluck(0, 128, 0.26, decay.f, 0.225, 0.225);
    pluck(0, 160, 0.2, envelope.f, 0.12, 0.072);
    pluck(3, 160, 0.12, envelope.f, 0.036, 0.081);
    pluck(0, 192, 0.55, decay.f, 0.132, 0.157);
    pluck(3, 192, 0.1, envelope.f, 0.085, 0.032);
    pluck(6, 192, 0.1, envelope.f, 0.024, 0.051);
    pluck(1, 128, 0.15, decay.f, 0.1, 0.12);
    pluck(5, 160, 0.1, decay.f, 0.065, 0.023);

#include "../../lib/audio/stereo.h"
}
