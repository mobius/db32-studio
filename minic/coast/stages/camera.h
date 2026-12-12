// Wrapped parabolic oscillator. Result in ox, scale in h.
static inline void wave(int offset, int wrap, float rate, float amplitude) {
    h.u = offset;
    ox.u = frame.u + h.u;
    h.u = wrap;
    ox.u = ox.u & h.u;
    ox.f = (float) ox.i;
    h.f = rate;
    ox.f = ox.f * h.f;
    h.f = 2;
    ox.f = ox.f - h.f;
    oy.f = zero.f - ox.f;
    oy.f = fmaxf(ox.f, oy.f);
    oy.f = h.f - oy.f;
    ox.f = ox.f * oy.f;
    h.f = amplitude;
}
