// out and scratch are distinct Lane variables. Input may alias out.
static inline void fract(Lane out, Lane src, Lane scratch) {
    scratch.i = (int) src.f;
    scratch.f = (float) scratch.i;
    out.f = src.f - scratch.f;
    scratch.i = out.f < zero.f;
    scratch.f = (float) scratch.i;
    out.f = out.f + scratch.f;
}
static inline void sine(Lane out, Lane turns, Lane scratch) {
    fract(out, turns, scratch);
    out.f = out.f * 2 - 1;
    out.f = out.f * (fmaxf(out.f, -out.f) - 1) * 4;
    out.f = out.f * (0.775 + 0.225 * fmaxf(out.f, -out.f));
}
static inline void absf(Lane out, Lane src) {
    out.f = fmaxf(src.f, -src.f);
}
static inline void saturate(Lane out, Lane src) {
    out.f = fminf(1, fmaxf(0, src.f));
}
static inline void hash32(Lane out, Lane seed, Lane scratch) {
    scratch.u = 1597334677;
    out.u = seed.u * scratch.u;
    scratch.u = 16;
    scratch.u = out.u >> scratch.u;
    out.u = out.u ^ scratch.u;
    scratch.u = 1597334677;
    out.u = out.u * scratch.u;
    out.f = (float) out.i;
    out.f = out.f * 0.00000000023283064 + 0.5;
}
