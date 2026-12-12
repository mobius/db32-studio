#include "../../lib/gpu/pixel.h"
#include "../../lib/gpu/math.h"
// Inverse isometric projection. Search rows front-to-back for the first column.
void basalt(void) {
    Lane r, g, b, x, y, t, row, col, u, v, h, p, a, d, e, s, i, k, side, q, f;
    viewport(x, y, t, 512);
    x.f = x.f * 4.8 + t.f * 4;
    y.f = y.f * 8.3;
    row.f = y.f - 6;
    row.f = row.f + 32;
    row.i = (int) row.f;
    row.f = (float) row.i;
    row.f = row.f - 32;
    r.f = 0.02;
    g.f = 0.025;
    b.f = 0.063;
    k.u = 10;
scan:
    u.f = (x.f - row.f + 1) * 0.5;
    fract(u, u, i);
    u.f = u.f * 2 - 1;
    col.f = x.f - u.f - t.f * 4;
    v.f = y.f - row.f;
    absf(a, u);
    d.f = sqrtf(col.f * col.f + row.f * row.f * 0.56);
    p.f = d.f * 0.19 - t.f * 4;
    sine(h, p, i);
    s.f = col.f * 0.095 + t.f * 2;
    sine(s, s, i);
    h.f = h.f * 1.21 + s.f * 0.74 + 2.35;
    e.f = h.f + 1 - a.f;
    i.i = e.f < v.f;
    if (i.i) goto advance;
    side.f = h.f - 1 + a.f;
    q.f = p.f * 0.5 + t.f * 3;
    sine(q, q, i);
    f.f = 0.83;
    i.i = side.f < v.f;
    if (i.i) goto lid;
    f.f = 0.26;
    i.i = u.f < zero.f;
    if (!i.i) goto face;
    f.f = 0.11;
face:
    e.f = side.f - v.f;
    a.f = fminf(a.f, 1 - a.f);
    e.f = fminf(e.f, a.f);
    goto paint;
lid:
    e.f = fminf(e.f - v.f, v.f - side.f);
paint:
    s.f = 0.016 / (0.023 + e.f);
    r.f = f.f * (0.51 + q.f * 0.48) + s.f;
    g.f = f.f * (0.54 - q.f * 0.39) + s.f * 0.87;
    b.f = f.f * (0.72 - q.f * 0.54) + s.f * 0.64;
    goto done;
advance:
    row.f = row.f + 1;
    i.u = 1;
    k.u = k.u - i.u;
    if (k.u) goto scan;
done:
    output_rgb(r, i);
}
