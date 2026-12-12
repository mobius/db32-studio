#include "stages/camera.h"
void trace(void) {
    Lane x, y, yaw, frame, pedalX, pedalY, bob, depth, pigment, light, cursor, stride, one, a, b, c, d, e, f, h, ox, oy, oz, dx, dy, dz, cx, cy, cz, radius, test;
    frame.u = uniform(0);
    one.f = 1;
    stride.u = 4;
    wave(128, 511, 0.0078125, 0.65);
    yaw.f = ox.f * h.f;
    wave(0, 255, 0.015625, 0.114);
    b.f = ox.f * h.f;
    wave(16, 63, 0.0625, 8);
    pedalX.f = ox.f * h.f;
    wave(32, 63, 0.0625, 8);
    pedalY.f = ox.f * h.f;
    wave(0, 31, 0.125, 1.3);
    bob.f = ox.f * h.f;
    wave(0, 127, 0.03125, 1);
    cz.f = ox.f * h.f;
    wave(32, 127, 0.03125, 1);
    radius.f = ox.f * h.f;
    frame.f = (float) frame.i;
    x.u = lane_id(0);
    y.u = lane_id(1);
    x.f = (float) x.i;
    y.f = (float) y.i;
    a.f = 79.5;
    x.f = x.f - a.f;
    a.f = 59.5;
    y.f = a.f - y.f;
    b.f = b.f + one.f;
    y.f = y.f * b.f;
    x.f = x.f * b.f;
    a.f = 46;
    y.f = y.f + a.f;
    a.f = yaw.f * yaw.f;
    a.f = a.f + one.f;
    a.f = sqrtf(a.f);
    x.f = x.f * a.f;
    depth.f = 200;
    light = one;
#include "stages/wheels.h"
#include "stages/intersect.h"
#include "stages/coast.h"
#include "stages/shade.h"
}
