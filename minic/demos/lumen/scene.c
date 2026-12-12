#include "../../lib/gpu/pixel.h"
#include "../../lib/gpu/math.h"
// Pulsing umbrella and six trailing ribbons, drawn at three depths.
static inline void medusa(float x0, float y0, float zoom, float offset, float brightness) {
    a.f = t.f + offset;
    sine(c, a, i);
    u.f = (x.f - x0 - 0.17 * c.f) * zoom;
    a.f = t.f * 3 + offset;
    sine(c, a, i);
    v.f = (y.f - y0 - c.f * 0.095) * zoom;
    u.f = u.f * (1 + 0.115 * c.f);
    d.f = v.f + u.f * u.f * 0.34;
    h.f = 0.031 / (0.18 + u.f * u.f + v.f * v.f);
    i.i = d.f < zero.f;
    if (i.i) goto ribbons;
    q.f = sqrtf(u.f * u.f + d.f * d.f * 1.55);
    k.f = q.f - 0.53;
    absf(k, k);
    e.f = 0.018 / (0.015 + k.f);
    h.f = h.f + e.f;
    k.f = 0.53;
    i.i = q.f < k.f;
    if (!i.i) goto blend;
    a.f = u.f / (0.59 - d.f) * 3.4;
    sine(a, a, i);
    h.f = h.f + (1 + a.f) * 0.094 + d.f * 0.36;
    e.f = 0.012 / (0.011 + d.f);
    h.f = h.f + e.f;
    goto blend;
ribbons:
    e.f = 0;
    n.f = -0.375;
    j.u = 6;
ribbon:
    a.f = t.f * 3 + n.f + v.f * 1.7;
    sine(a, a, i);
    k.f = u.f - n.f + a.f * v.f * 0.133;
    absf(k, k);
    q.f = fmaxf(0, 1 + v.f * 0.91);
    e.f = e.f + q.f * 0.007 / (0.007 + k.f);
    n.f = n.f + 0.15;
    i.u = 1;
    j.u = j.u - i.u;
    if (j.u) goto ribbon;
    h.f = h.f + e.f * 0.69;
blend:
    r.f = r.f + brightness * (e.f * 1.04 + h.f * 0.19);
    g.f = g.f + brightness * h.f * 0.57;
    b.f = b.f + brightness * h.f * 1.22;
}
void lumen(void) {
    Lane r, g, b, x, y, t, u, v, a, c, d, h, q, k, n, e, i, j;
    viewport(x, y, t, 512);
    a.f = x.f / (1.8 - y.f) * 4 + t.f;
    sine(c, a, i);
    a.f = a.f * 3 - t.f * 2;
    sine(a, a, i);
    h.f = (y.f + 1.05) * (0.07 + c.f * 0.027 + a.f * 0.015);
    i.u = lane_id(0);
    j.f = (y.f - 2 * t.f + 4) * 64;
    j.i = (int) j.f;
    k.u = 127;
    j.u = j.u & k.u;
    k.u = 9;
    j.u = j.u << k.u;
    i.u = i.u + j.u;
    hash32(q, i, k);
    q.f = fmaxf(0, q.f - 0.99) * 42;
    r.f = 0.012 + q.f;
    g.f = h.f * 1.64 + q.f;
    b.f = 0.11 + h.f * 1.77 + q.f;
    medusa(-0.95, 0.51, 2.56, 0.64, 0.61);
    medusa(0.89, -0.07, 1.68, 0.31, 0.8);
    medusa(-0.18, 0.19, 0.94, 0, 1.06);
    output_rgb(r, i);
}
