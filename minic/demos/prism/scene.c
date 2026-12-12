#include "../../lib/gpu/pixel.h"
#include "../../lib/gpu/math.h"

// Rotating dihedral folds. Each ring carries a different edge frequency.
void prism(void) {
    Lane r, g, b, x, y, t, sn, cs, u, v, turn, z, a, q, edge, k, j, radius, f, s, speed;
    viewport(x, y, t, 256);
    radius.f = sqrtf(x.f * x.f + y.f * y.f);
    speed.f = t.f * 4;
    sine(speed, speed, s);
    turn.f = t.f * 0.25 + radius.f * 0.16 + speed.f * 0.018;
    sine(sn, turn, s);
    turn.f = turn.f + 0.25;
    sine(cs, turn, s);
    u.f = x.f * cs.f - y.f * sn.f;
    v.f = x.f * sn.f + y.f * cs.f;
    absf(u, u);
    absf(v, v);
    x.f = fmaxf(u.f, v.f) * 0.46;
    y.f = fminf(u.f, v.f) * 0.46;
    r.f = 0.019;
    g.f = 0.012;
    b.f = 0.061;
    j.u = 4;
    f.f = 0;
facet:
    u.f = x.f * 0.92388 + y.f * 0.38268;
    v.f = y.f * 0.92388 - x.f * 0.38268;
    absf(v, v);
    z.f = u.f * 2.22 - 0.67 + speed.f * 0.048;
    absf(x, z);
    y.f = v.f * 2.22;
    q.f = x.f + y.f * 0.7;
    edge.f = q.f - 0.34;
    absf(edge, edge);
    edge.f = 0.036 / (edge.f + 0.025);
    a.f = 0.006 / (0.008 + x.f * x.f + y.f * y.f);
    k.f = edge.f * edge.f + a.f * 1.06;
    turn.f = radius.f * 0.61 + t.f + f.f * 0.19;
    sine(sn, turn, s);
    turn.f = turn.f + 0.33333;
    sine(cs, turn, s);
    r.f = r.f + k.f * (0.62 + 0.59 * sn.f);
    g.f = g.f + k.f * (0.55 + 0.52 * cs.f);
    b.f = b.f + k.f * (0.8 - 0.55 * (sn.f + cs.f));
    x.f = fminf(2, x.f);
    y.f = fminf(2, y.f);
    f.f = f.f + 1;
    s.u = 1;
    j.u = j.u - s.u;
    if (j.u) goto facet;
    z.f = radius.f * 4 - t.f * 2;
    sine(z, z, s);
    a.f = 0.025 / (1.04 - z.f);
    r.f = r.f + 0.12 * a.f;
    g.f = g.f + 0.15 * a.f;
    b.f = b.f + 0.44 * a.f;
    output_rgb(r, s);
}
