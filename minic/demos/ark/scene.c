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
    Lane r, g, b, x, y, t, bank, sea, px, py, size, hull, gold, gate;
    Lane a, c, d, e, f, h, k, m, n, i, j, weight;
    viewport(x, y, t, 512);
    i.i = (int) t.f;
    weight.f = (float) i.i;
    weight.f = t.f - weight.f;
    weight.f = weight.f * weight.f * (3 - 2 * weight.f);
    j.u = 3;
    i.u = i.u << j.u;
    key(bank);
    key(sea);
    key(px);
    key(py);
    key(size);
    key(hull);
    key(gold);
    key(gate);
    bank.f = bank.f * 2 - 0.5;
    sine(a, bank, j);
    bank.f = bank.f + 0.25;
    sine(c, bank, j);
    d.f = x.f * c.f - y.f * a.f;
    y.f = y.f * c.f + x.f * a.f;
    x = d;
    px.f = px.f - 1;
    py.f = py.f - 1;

    // Mirror the whole sky on a rippled water plane.
    n.f = y.f + sea.f;
    k.f = n.f;
    i.i = n.f < zero.f;
    if (!i.i) goto sky;
    d.f = 3 / (0.04 - n.f) + t.f * 9;
    e.f = x.f / (0.04 - n.f) + d.f * 0.4;
    sine(d, d, j);
    sine(e, e, j);
    k.f = -n.f + (0.016 - n.f * 0.07) * (d.f + e.f);
    k.f = fmaxf(k.f, 0);
sky:
    a.f = k.f - sea.f;
    c.f = (x.f + px.f * 0.28) * 78 + 200;
    d.f = (a.f + py.f * 0.23) * 78 + 200;
    c.i = (int) c.f;
    d.i = (int) d.f;
    j.u = 11;
    d.u = d.u << j.u;
    c.u = c.u + d.u;
    hash32(d, c, j);
    d.f = fmaxf(0, d.f - 0.988) * 76;
    e.f = 0.11 / (0.08 + k.f);
    h.f = a.f + x.f * 0.35 + px.f * 0.35;
    m.f = x.f * 1.28 + t.f * 0.25;
    sine(m, m, i);
    h.f = h.f + 0.096 * m.f;
    f.f = 0.09 / (0.2 + h.f * h.f * 3);
    r.f = 0.012 + f.f * 0.32 + d.f + e.f * (0.23 + gold.f);
    g.f = 0.015 + f.f * 0.14 + d.f + e.f * 0.52;
    b.f = 0.058 + f.f * 0.71 + d.f + e.f * (1 - gold.f * 0.61);

    // A close binary star with a narrow diffraction cross in the ion haze.
    c.f = x.f + px.f * 1.25 + 0.21;
    d.f = a.f - py.f * 0.39 - 0.47;
    absf(c, c);
    absf(d, d);
    f.f = 0.016 / (0.006 + c.f * c.f + d.f * d.f);
    e.f = fminf(c.f, d.f);
    h.f = 0.004 / (0.005 + e.f);
    f.f = f.f + h.f / (0.28 + c.f + d.f);
    r.f = r.f + f.f * 1.28;
    g.f = g.f + f.f * 0.61;
    b.f = b.f + f.f * 0.27;
    // Ring plane, limb, and striped gas giant.
    c.f = (x.f - px.f) / size.f;
    d.f = (a.f - py.f) / size.f;
    e.f = c.f * c.f + d.f * d.f;
    h.f = d.f - c.f * 0.28;
    f.f = sqrtf(c.f * c.f + h.f * h.f * 26);
    m.f = 0.04 / (0.045 + fmaxf(0, e.f - 1));
    r.f = r.f + m.f * (gold.f + 0.17);
    g.f = g.f + m.f * 0.39;
    b.f = b.f + m.f * 0.68;
    j.f = 1;
    i.i = e.f < j.f;
    if (!i.i) goto rings;
    j.f = sqrtf(1 - e.f);
    m.f = fmaxf(0, d.f * 0.72 - c.f * 0.61 + j.f * 0.11);
    a.f = h.f * 5 + j.f * 0.48 + t.f * 0.25;
    sine(a, a, i);
    m.f = m.f * (0.84 + a.f * 0.14);
    e.f = 0.064 / (j.f + 0.063);
    r.f = 0.04 + m.f * (gold.f + 0.24) + e.f;
    g.f = 0.022 + m.f * 0.57 + e.f * 0.61;
    b.f = 0.115 + m.f * (0.95 - gold.f * 0.56) + e.f;
    i.i = zero.f < h.f;
    if (i.i) goto ocean;
rings:
    a.f = 1.31;
    i.i = f.f < a.f;
    if (i.i) goto ocean;
    a.f = 2.13;
    i.i = a.f < f.f;
    if (i.i) goto ocean;
    a.f = f.f * 4.8;
    fract(a, a, i);
    a.f = 0.19 + a.f * a.f * 0.81;
    r.f = r.f * 0.28 + a.f;
    g.f = g.f * 0.28 + a.f * 0.78;
    b.f = b.f * 0.28 + a.f * 0.59;
ocean:
    i.i = n.f < zero.f;
    if (!i.i) goto arch;
    m.f = 0.56 / (1 - n.f * 1.8);
    r = scale3(r, m.f);
    b.f = b.f + 0.085;
    g.f = g.f + 0.035;
arch:
    if (!gate.i) goto finish;
    // A curved vanishing point and a square-to-circle morph.
    a.f = t.f * 0.5;
    sine(a, a, i);
    c.f = t.f * 0.75;
    sine(c, c, i);
    x.f = x.f - a.f * 0.32;
    y.f = y.f - c.f * 0.23;
    d.f = sqrtf(x.f * x.f + y.f * y.f + 0.0001);
    absf(x, x);
    absf(y, y);
    e.f = fmaxf(x.f, y.f);
    f.f = d.f + (e.f - d.f) * hull.f * hull.f;
    h.f = gate.f / f.f;
    m.f = fminf(1, f.f * 4) * fminf(1, gate.f * 3);
    // A distant portal falls into blue atmospheric fog.
    a.f = fminf(1, h.f * 0.073) * hull.f;
    r.f = r.f * (1 - a.f) + a.f * 0.17;
    g.f = g.f * (1 - a.f) + a.f * 0.22;
    b.f = b.f * (1 - a.f) + a.f * 0.61;
    m.f = m.f * (1 - a.f);
    k.f = h.f + t.f * 4;
    fract(k, k, i);
    // Distance to a rib and to a longitudinal power rail.
    n.f = fminf(x.f, y.f) / d.f;
    n.f = n.f * 8.48 + c.f * 0.35;
    fract(n, n, i);
    n.f = fminf(n.f, 1 - n.f);
    a.f = 0.023 / (0.021 + n.f);
    c.f = 0.018 / (0.015 + fminf(k.f, 1 - k.f));
    e.f = 0.072 + hull.f * 0.96;
    i.i = k.f < e.f;
    if (!i.i) goto bloom;
    // Plated walls. Portholes form short rows along the flight axis.
    h.f = k.f * 6;
    fract(h, h, i);
    j.f = 0.19;
    i.i = h.f < j.f;
    h.f = (float) i.i;
    j.f = 0.24;
    i.i = j.f < n.f;
    j.f = (float) i.i;
    h.f = h.f * j.f;
    n.f = 0.045 + n.f * 0.16 + h.f * 0.55;
    j.f = 1 - m.f;
    r = scale3(r, j.f);
    r.f = r.f + n.f * m.f * (0.46 + gold.f);
    g.f = g.f + n.f * m.f * 0.81;
    b.f = b.f + n.f * m.f;
bloom:
    a.f = a.f * a.f * (hull.f + 0.12);
    c.f = c.f * c.f;
    r.f = r.f + m.f * (a.f + c.f * (0.21 + gold.f));
    g.f = g.f + m.f * (0.17 * a.f + c.f * 0.85);
    b.f = b.f + m.f * (a.f * 0.66 + c.f * (1.53 - gold.f));
finish:
    // The Manta: swept airfoil, dorsal glazing, pair of hot ion exhausts.
    x.u = lane_id(0);
    y.u = lane_id(1);
    x.f = (float) x.i;
    y.f = (float) y.i;
    x.f = (x.f - 79.5) / 60;
    y.f = (59.5 - y.f) / 60;
    a.f = t.f * 0.5 + 0.08;
    sine(a, a, j);
    c.f = t.f * 0.75;
    sine(c, c, j);
    x.f = x.f + 0.46 * a.f;
    y.f = y.f + 0.32 + 0.16 * c.f;
    y.f = y.f + x.f * (a.f * 0.33 - c.f * 0.28);
    absf(x, x);
    h.f = 0.195 + fminf(1, gate.f * 1.48) * 0.265;
    x.f = x.f / h.f;
    y.f = y.f / h.f;
    // Two tapered cones below the engines.
    d.f = x.f - 0.32 + 0.046 * y.f;
    absf(d, d);
    m.f = fmaxf(0, 1 + y.f * 0.53);
    n.f = 0.014 / (0.019 + d.f);
    e.f = zero.f;
    i.i = y.f < e.f;
    if (!i.i) goto body;
    f.f = t.f * 16;
    fract(f, f, j);
    m.f = m.f * (1.38 - f.f * 0.35) * n.f;
    r.f = r.f + m.f * 0.32;
    g.f = g.f + m.f;
    b.f = b.f + m.f * 2.2;
body:
    e.f = 1;
    i.i = e.f < x.f;
    if (i.i) goto tail;
    e.f = 0.32 - x.f * 0.42;
    e.f = fmaxf(e.f, 0.49 - x.f * 1.72);
    e.f = fmaxf(e.f, 0.24 - d.f * 1.9);
    i.i = e.f < y.f;
    if (i.i) goto tail;
    f.f = -0.11 + x.f * 0.24 - x.f * x.f * 0.26;
    f.f = fminf(f.f, -0.18 + d.f * 0.66);
    i.i = y.f < f.f;
    if (i.i) goto tail;
    a.f = 0.022 / (0.021 + e.f - y.f);
    c.f = fmaxf(0, 1 - x.f * 7);
    c.f = c.f * fmaxf(0, y.f * 2.8);
    h.f = 0.021 / (0.023 + y.f - f.f);
    r.f = 0.065 + a.f * 1.48 + h.f * 0.47;
    g.f = 0.044 + a.f * 0.83 + c.f + h.f * 0.29;
    b.f = 0.129 + a.f * 0.58 + c.f * 1.5 + h.f * 0.74;
    k.f = 0.073;
    i.i = d.f < k.f;
    if (!i.i) goto tail;
    r.f = 0.31;
    g.f = 0.37;
    b.f = 0.52;
tail:
    f.f = y.f + 0.088;
    n.f = 0.006 / (0.003 + d.f * d.f + f.f * f.f);
    r.f = r.f + n.f * 0.42;
    g.f = g.f + n.f * 0.92;
    b.f = b.f + n.f * 1.9;
    output_rgb(r, i);
}
