#include "../../lib/gpu/math.h"
#include "../../lib/gpu/pixel.h"
#include "../../lib/gpu/rays.h"

// Three chrome satellites. Nearest sphere wins; secondary rays see the floor.
void orbit(void) {
    Lane red, green, blue, ox, oy, oz, dx, dy, dz, cx, cy, cz, radius;
    Lane nx, ny, nz, closest, found, power, bounces, sn, cs, a, b, c, k, t;
    viewport(dx, dy, t, 512);
    sine(sn, t, a);
    t.f = t.f + 0.25;
    sine(cs, t, a);
    ox.f = 0;
    oy.f = 1.43;
    oz.f = -4.6;
    dy.f = dy.f - 0.29;
    dz.f = 2.22;
    dx = normalize3(dx);
    red.f = 0;
    green.f = 0;
    blue.f = 0;
    power.f = 1;
    bounces.u = 3;
bounce:
    closest.f = 1000;
    found.u = 0;
    cx.f = 0;
    cy.f = 1.18 + sn.f * 0.24;
    cz.f = 0.35;
    radius.f = 1.05;
    test_ball(ox, dx, cx, cy, cz, nx, ny, nz, closest, found, a, b);
    cx.f = 1.98 * cs.f;
    cy.f = 0.79 + cs.f * cs.f * 0.72;
    cz.f = sn.f * 1.95 + 0.35;
    radius.f = 0.59;
    test_ball(ox, dx, cx, cy, cz, nx, ny, nz, closest, found, a, b);
    cx.f = -cx.f;
    cy.f = 0.63 + sn.f * sn.f * 1.14;
    cz.f = 0.35 - sn.f * 1.95;
    radius.f = 0.53;
    test_ball(ox, dx, cx, cy, cz, nx, ny, nz, closest, found, a, b);
    if (!found.u) goto outside;
    cx = scale3(dx, closest.f);
    ox = add3(ox, cx);
    nx = sub3(ox, nx);
    nx = normalize3(nx);
    dx = reflect3(dx, nx);
    ox.f = ox.f + nx.f * 0.003;
    oy.f = oy.f + ny.f * 0.003;
    oz.f = oz.f + nz.f * 0.003;
    a.f = dot3(dx, nx);
    b.f = (1 - a.f) * (1 - a.f) * 0.48 + 0.038;
    red.f = red.f + power.f * b.f * 0.68;
    green.f = green.f + power.f * b.f * 0.87;
    blue.f = blue.f + power.f * b.f;
    power.f = power.f * 0.89;
    k.u = 1;
    bounces.u = bounces.u - k.u;
    if (bounces.u) goto bounce;
    goto done;
outside:
    k.i = dy.f < zero.f;
    if (k.i) goto floorHit;
    a.f = 0.12 / (0.117 + dy.f);
    b.f = dx.f + 0.56;
    c.f = dy.f - 0.51;
    b.f = 0.026 / (b.f * b.f + c.f * c.f + 0.007);
    red.f = red.f + power.f * (0.037 + a.f * 1.15 + b.f);
    green.f = green.f + power.f * (0.04 + a.f * 0.53 + b.f * 0.74);
    blue.f = blue.f + power.f * (0.39 + a.f * 0.19 + b.f * 0.35);
    goto done;
floorHit:
    a.f = -oy.f / dy.f;
    b.f = a.f * dx.f + ox.f;
    c.f = a.f * dz.f + oz.f;
    t.f = b.f * b.f + c.f * c.f;
    t.f = 1 - 0.92 / (1 + t.f * 0.8);
    nx.f = b.f - 1.98 * cs.f;
    ny.f = c.f - 1.95 * sn.f - 0.35;
    t.f = t.f - 0.23 / (0.35 + nx.f * nx.f + ny.f * ny.f);
    nx.f = b.f + 1.98 * cs.f;
    ny.f = c.f + 1.95 * sn.f - 0.35;
    t.f = t.f - 0.21 / (0.35 + nx.f * nx.f + ny.f * ny.f);
    t.f = fmaxf(t.f, 0.04);
    b.f = b.f + 1024;
    c.f = c.f + 1024;
    b.i = (int) b.f;
    c.i = (int) c.f;
    k.u = b.u ^ c.u;
    b.u = 1;
    k.u = k.u & b.u;
    k.f = (float) k.i;
    b.f = 1 / (1 + a.f * a.f * 0.006);
    c.f = power.f * b.f * t.f;
    red.f = red.f + c.f * (0.035 + k.f * 0.19);
    green.f = green.f + c.f * (0.08 + k.f * 0.86);
    blue.f = blue.f + c.f * (0.16 + k.f * 0.91);
    a.f = power.f * (1 - b.f);
    red.f = red.f + a.f;
    green.f = green.f + a.f * 0.57;
    blue.f = blue.f + a.f * 0.58;
done:
    output_rgb(red, k);
}
