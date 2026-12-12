#include "../../lib/gpu/math.h"
#include "../../lib/gpu/pixel.h"

// A moving perspective grid under layered ridges and a scanline sun.
void afterglow(void) {
    Lane r, g, b, x, y, t, w, u, v, d, q, m, n, h, a, k, s, i, j, z;
    viewport(x, y, t, 512);
    sine(w, t, s);
    y.f = y.f + 0.185;
    d.i = y.f < zero.f;
    if (d.i) goto road;
    u.f = x.f - 0.15 * w.f;
    v.f = y.f - 0.412;
    d.f = sqrtf(u.f * u.f + v.f * v.f);
    q.f = 0.068 / (0.045 + fmaxf(0, d.f - 0.389));
    r.f = 0.052 + 0.56 / (1 + y.f * 6) + q.f * 0.61;
    g.f = 0.016 + q.f * 0.08;
    b.f = 0.18 + 0.4 / (1 + y.f * 3) + q.f * 0.19;
    i.u = lane_id(2);
    hash32(a, i, s);
    k.f = fmaxf(0, a.f - 0.993) * 104 * y.f;
    r.f = r.f + k.f;
    g.f = g.f + k.f;
    b.f = b.f + k.f;
    m.f = 0.392;
    j.i = d.f < m.f;
    if (!j.i) goto hills;
    h.f = y.f * 14;
    fract(h, h, s);
    n.f = 0.56 - y.f * 0.98;
    j.i = h.f < n.f;
    if (j.i) goto hills;
    r.f = 1;
    g.f = y.f * 1.35;
    b.f = 0.42 - y.f * 0.48;
hills:
    a.f = x.f + t.f * 2;
    sine(m, a, s);
    a.f = x.f * 3 + t.f * 2;
    sine(n, a, s);
    a.f = x.f * 6 + t.f * 4;
    sine(k, a, s);
    absf(h, x);
    h.f = h.f * (0.33 + m.f * 0.114 + 0.052 * n.f) + 0.065 + k.f * 0.021;
    j.i = y.f < h.f;
    if (!j.i) goto endSky;
    q.f = 0.014 / (h.f - y.f + 0.018);
    r.f = 0.21 + 0.63 * q.f;
    g.f = 0.027 + 0.12 * q.f;
    b.f = 0.35 + 0.42 * q.f;
    h.f = h.f * 0.55 - 0.045 + 0.046 * m.f;
    j.i = y.f < h.f;
    if (!j.i) goto endSky;
    q.f = 0.011 / (h.f - y.f + 0.015);
    r.f = 0.035 + q.f * 0.31;
    g.f = 0.016 + q.f * 0.048;
    b.f = 0.15 + q.f * 0.65;
endSky:
    goto done;
road:
    z.f = -y.f;
    u.f = x.f / z.f * 1.3 + w.f * 0.5;
    v.f = 1.67 / z.f - t.f * 16;
    fract(m, u, s);
    fract(n, v, s);
    m.f = fminf(m.f, 1 - m.f) * z.f;
    n.f = fminf(n.f, 1 - n.f) * z.f * z.f;
    q.f = fminf(m.f, n.f);
    q.f = 0.015 / (0.012 + q.f);
    q.f = q.f * q.f * 1.74 * fminf(1, z.f * 8);
    h.f = 0.023 / (z.f + 0.021);
    r.f = 0.055 + h.f + q.f * (0.81 - z.f);
    g.f = 0.01 + h.f * 0.48 + q.f * z.f;
    b.f = 0.14 + 0.32 * h.f + q.f * 1.27;
done:
    output_rgb(r, i);
}
