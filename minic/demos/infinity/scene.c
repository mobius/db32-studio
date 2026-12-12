#include "../../lib/gpu/math.h"
#include "../../lib/gpu/pixel.h"

// Hermite interpolation between adjacent knots in an 8-byte flight recorder.
static inline void key(Lane result) {
    result.u = read_byte(i.u, 1);
    result.f = (float) result.i;
    j.u = 8;
    j.u = i.u + j.u;
    j.u = read_byte(j.u, 1);
    j.f = (float) j.i;
    result.f = (result.f + weight.f * (j.f - result.f)) * 0.01;
    j.u = 1;
    i.u = i.u + j.u;
}
void flight(void) {
    Lane r, g, b, x, y, t, red, green, blue, sea, city, size, roll, fold;
    Lane u, v, a, c, d, e, f, h, k, m, i, j, weight;
    viewport(x, y, t, 900);
    i.i = (int) t.f;
    weight.f = (float) i.i;
    weight.f = t.f - weight.f;
    weight.f = weight.f * weight.f * (3 - 2 * weight.f);
    j.u = 3;
    i.u = i.u << j.u;
    key(red);
    key(green);
    key(blue);
    key(sea);
    key(city);
    key(size);
    key(roll);
    key(fold);
    // Break up the image into independently shearing 4x4 pieces.
    h.f = t.f - 13;
    absf(h, h);
    h.f = fmaxf(0, 1 - h.f);
    if (!h.i) goto intact;
    c.u = lane_id(0);
    d.u = lane_id(1);
    j.u = 2;
    c.u = c.u >> j.u;
    d.u = d.u >> j.u;
    j.u = 8;
    c.u = c.u << j.u;
    c.u = c.u + d.u;
    hash32(a, c, i);
    a.f = (a.f - 0.5) * h.f * h.f;
    x.f = x.f + y.f * a.f * 2.4;
    y.f = y.f - x.f * a.f * 2.4;
intact:
    roll.f = roll.f * 2;
    sine(a, roll, j);
    roll.f = roll.f + 0.25;
    sine(c, roll, j);
    u.f = x.f * c.f + y.f * a.f;
    y.f = y.f * c.f - x.f * a.f;
    x = u;
    // Reflect the skyline, engine and lights in a moving liquid plane.
    roll.f = y.f + sea.f;
    i.i = roll.f < zero.f;
    if (!i.i) goto above;
    u.f = 2 / (0.035 - roll.f) + t.f * 14;
    v.f = u.f * (x.f * 0.27 + 0.67);
    sine(a, u, i);
    sine(c, v, i);
    y.f = -roll.f - sea.f + (a.f + c.f) * (0.011 - roll.f * 0.065);
    x.f = x.f + a.f * 0.025;
above:
    // Drifting motes and axial shafts.
    u.f = t.f * 0.5;
    sine(a, u, i);
    u.f = x.f - 0.3 * a.f;
    v.f = y.f + sea.f;
    h.f = u.f / fmaxf(0.15, 2.3 - y.f);
    c.f = h.f * 4 + t.f * 0.75;
    sine(c, c, i);
    d.f = h.f * 11 - t.f;
    sine(d, d, i);
    e.f = 0.052 / (0.15 + fmaxf(v.f, 0));
    e.f = e.f + (1.2 + c.f * 0.55 + d.f * 0.25) * (y.f + 1.6) * 0.081;
    e.f = e.f / (1 + sea.f * sea.f);
    r = scale3(red, e.f);
    c.f = x.f * 61 + t.f * 13 + 246;
    d.f = y.f * 61 - t.f * 31 + 700;
    c.i = (int) c.f;
    d.i = (int) d.f;
    j.u = 12;
    d.u = d.u << j.u;
    c.u = c.u + d.u;
    hash32(k, c, i);
    k.f = fmaxf(0, k.f - 0.99) * 55;
    r.f = r.f + k.f;
    g.f = g.f + k.f;
    b.f = b.f + k.f + 0.037;

    // Approach the heart. Invert the projected radius to move through it.
    v.f = y.f - 0.125;
    u.f = u.f / size.f;
    v.f = v.f / size.f;
    d.f = sqrtf(u.f * u.f + v.f * v.f + 0.0001);
    // Pass through the iris. A reciprocal lens turns the surface inside out.
    a.f = t.f - 8.85;
    absf(a, a);
    a.f = fmaxf(0, 1 - a.f * 0.79);
    if (!a.i) goto outsideLens;
    c.f = 1 + a.f * 0.16 / (d.f * d.f + 0.0003);
    u.f = u.f * c.f;
    v.f = v.f * c.f;
    d.f = d.f * c.f;
outsideLens:
    // A satellite belt of rotating tiles. Edge-on in the city.
    a.f = t.f * 0.375;
    sine(a, a, i);
    c.f = v.f + a.f * u.f * 0.43;
    f.f = 0.11 + 0.57 * fold.f;
    e.f = c.f / f.f;
    k.f = sqrtf(u.f * u.f + e.f * e.f);
    h.f = k.f - 1.58;
    absf(h, h);
    m.f = 0.32;
    i.i = h.f < m.f;
    if (!i.i) goto noBelt;
    a.f = u.f * 6 + e.f * 2 + t.f * 2;
    fract(a, a, j);
    j.f = 0.13;
    i.i = a.f < j.f;
    if (i.i) goto noBelt;
    f.f = 0.022 / (0.016 + h.f);
    c.f = h.f - 0.19;
    absf(c, c);
    f.f = f.f + 0.007 / (0.008 + c.f);
    e.f = 0.66 - fminf(0.55, a.f);
    r = scale3(r, e.f);
    r.f = r.f + f.f * (red.f + 0.14);
    g.f = g.f + f.f * (green.f + 0.15);
    b.f = b.f + f.f * (blue.f + 0.17);
noBelt:
    c.f = 1.29;
    i.i = c.f < d.f;
    if (i.i) goto skyline;
    h.f = t.f * 0.25 + fold.f * d.f * 0.135;
    sine(a, h, i);
    h.f = h.f + 0.25;
    sine(c, h, i);
    h.f = u.f * c.f - v.f * a.f;
    v.f = v.f * c.f + u.f * a.f;
    u = h;
    // Orbit trap: fold each quadrant into a brass petal.
    h.f = 1;
    e.f = 0;
    f.f = 0;
    m.u = 3;
petal:
    absf(u, u);
    absf(v, v);
    a.f = fmaxf(u.f, v.f);
    c.f = fminf(u.f, v.f);
    u.f = a.f * 0.92388 + c.f * 0.38268;
    v.f = c.f * 0.92388 - a.f * 0.38268;
    absf(v, v);
    u.f = u.f * 2.41 - 1.37 + 0.42 * fold.f;
    v.f = v.f * 2.41;
    a.f = fmaxf(u.f, -u.f) + v.f;
    c.f = a.f - 0.57;
    absf(c, c);
    h.f = fminf(h.f, c.f);
    k.f = 0.013 / (0.012 + c.f);
    e.f = e.f + k.f;
    k.f = 0.005 / (0.006 + a.f * a.f);
    f.f = f.f + k.f;
    i.u = 1;
    m.u = m.u - i.u;
    if (m.u) goto petal;
    // Annular stator: layered metal, light leaking through the joints.
    a.f = d.f - 0.934;
    absf(a, a);
    c.f = 0.011 / (0.008 + a.f);
    k.f = 0.098;
    i.i = a.f < k.f;
    if (i.i) goto rim;
    k.f = 1;
    i.i = k.f < d.f;
    if (i.i) goto glint;
    k.f = 0.15;
    i.i = h.f < k.f;
    if (!i.i) goto glint;
rim:
    k.f = 0.039;
    r = scale3(red, k.f);
glint:
    k.f = d.f * 12 - t.f * 6;
    fract(k, k, i);
    e.f = e.f * (0.44 + k.f * 0.86);
    a.f = d.f - 0.234;
    absf(a, a);
    a.f = 0.026 / (0.014 + a.f);
    e.f = e.f + c.f + a.f;
    c.f = 0.021 / (0.012 + d.f * d.f);
    f.f = f.f + c.f;
    r.f = r.f + e.f * red.f + f.f;
    g.f = g.f + e.f * green.f + f.f * 0.71;
    b.f = b.f + e.f * blue.f + f.f * 0.36;
skyline:
    if (!city.i) goto surface;
    // Three layers of sliding fluted towers. Maximum altitude follows the camera.
    v.f = y.f + sea.f;
    e.f = 1;
    m.u = 3;
    a.f = t.f * 0.25;
    sine(a, a, i);
    weight.f = a.f * 0.74;
layer:
    u.f = x.f * (1 + 0.16 * y.f) + weight.f * e.f;
    u.f = u.f * 9 / e.f + 90 + e.f * t.f * 0.73;
    c.i = (int) u.f;
    hash32(d, c, i);
    fract(h, u, i);
    h.f = h.f - 0.5;
    absf(h, h);
    k.f = 0.395;
    i.i = k.f < h.f;
    if (i.i) goto next;
    c.f = d.f * d.f + 0.11;
    a.f = fmaxf(0, 0.34 - h.f) * 0.27;
    c.f = c.f * city.f + a.f;
    k.f = 0.021;
    i.i = h.f < k.f;
    if (!i.i) goto roof;
    c.f = c.f + 0.17;
roof:
    i.i = c.f < v.f;
    if (i.i) goto next;
    // Window grid, alternating dark service decks and lit rooms.
    f.f = v.f * 24 / e.f;
    k.f = h.f * 8;
    fract(k, k, i);
    fract(f, f, i);
    j.f = 0.48;
    i.i = f.f < j.f;
    f.f = (float) i.i;
    i.i = k.f < j.f;
    k.f = (float) i.i;
    k.f = k.f * f.f * d.f * 0.64;
    a.f = 0.01 / (0.015 + c.f - v.f);
    f.f = 0.19 / (e.f * e.f) + 0.067 * h.f;
    f.f = f.f + k.f + a.f;
    r = scale3(red, f.f);
    r.f = r.f + k.f * 0.4;
    g.f = g.f + k.f * 0.37;
    b.f = b.f + 0.055;
next:
    e.f = e.f * 1.92;
    i.u = 1;
    m.u = m.u - i.u;
    if (m.u) goto layer;
surface:
    i.i = roll.f < zero.f;
    if (!i.i) goto grade;
    k.f = 0.55 / (1 - roll.f * 2);
    r = scale3(r, k.f);
    b.f = b.f + 0.062;
grade:
    // Lift cables streaking past the camera during ascent.
    h.f = t.f - 5;
    absf(h, h);
    h.f = fmaxf(0, 1.52 - h.f);
    if (!h.i) goto noLift;
    u.f = x.f * 5 / fmaxf(0.06, 1.62 - y.f) + t.f * 0.5;
    fract(u, u, i);
    u.f = fminf(u.f, 1 - u.f);
    v.f = 3 / fmaxf(0.06, 1.62 - y.f) + t.f * 12;
    fract(v, v, i);
    a.f = h.f * 0.018 / (0.017 + u.f);
    a.f = a.f * a.f * (0.34 + v.f);
    r.f = r.f + a.f;
    g.f = g.f + a.f * 0.46;
    b.f = b.f + a.f * 0.12;
noLift:
    // A rotating beam sweeps the solar foundry.
    h.f = t.f - 11;
    absf(h, h);
    h.f = fmaxf(0, 1 - h.f);
    if (!h.i) goto noRay;
    u.f = t.f * 1.5;
    sine(c, u, i);
    u.f = u.f + 0.25;
    sine(d, u, i);
    a.f = x.f * c.f + y.f * d.f;
    u.f = x.f * d.f - y.f * c.f;
    absf(a, a);
    absf(u, u);
    a.f = fminf(a.f, u.f);
    c.f = 0.033 / (0.029 + a.f);
    c.f = h.f * c.f * c.f;
    r.f = r.f + c.f;
    g.f = g.f + c.f;
    b.f = b.f + c.f;
noRay:
    // Gentle edge falloff and a flash that travels with the clock.
    k.f = t.f * 32;
    fract(k, k, i);
    k.f = 1 - k.f;
    k.f = k.f * k.f * 0.072 + 1;
    c.f = x.f * x.f + y.f * y.f;
    k.f = k.f / (1 + c.f * 0.13);
    r = scale3(r, k.f);
    output_rgb(r, i);
}
