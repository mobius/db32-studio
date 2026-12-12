// Four consecutive lanes at center store xyz and radius.
// The compiler makes the internal skip label private to each call.
static inline void test_ball(Lane origin, Lane direction, Lane center, Lane second, Lane third, Lane bestX, Lane bestY, Lane bestZ, Lane distance, Lane valid, Lane hit, Lane flag) {
    hit.f = hit_sphere(origin, direction, center);
    flag.i = hit.f < zero.f;
    if (flag.i) goto skip;
    flag.i = hit.f < distance.f;
    if (!flag.i) goto skip;
    distance = hit;
    bestX = center;
    bestY = second;
    bestZ = third;
    valid.u = 1;
skip:
}
