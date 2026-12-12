#include "../../lib/gpu/math.h"
#include "../../lib/gpu/pixel.h"

void pixels(void) {
    Lane red, green, blue, x, y, t, angle, value, scratch;
    viewport(x, y, t, 512);
    angle.f = sqrtf(x.f*x.f + y.f*y.f) * 2 - t.f;
    sine(value, angle, scratch);
    red.f = 0.4 + 0.38 * value.f;
    green.f = 0.24 - value.f * 0.21;
    blue.f = 0.62 - value.f * 0.35;
    output_rgb(red, scratch);
}
