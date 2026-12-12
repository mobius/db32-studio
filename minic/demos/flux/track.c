#include "../../lib/audio/pluck.h"
void song(void) {
#include "../../lib/audio/clock.h"
    tempo(409600, 12800);
    pluck(0, 128, 0.23, decay.f, 0.32, 0.29);
    pluck(3, 128, 0.15, envelope.f, 0.08, 0.15);
#include "../../lib/audio/stereo.h"
}
