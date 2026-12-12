// World height 2, origin at center, +Y points up. Time in loop turns.
static inline void viewport(Lane px, Lane py, Lane time, float frames) {
    px.u = lane_id(0);
    py.u = lane_id(1);
    time.u = uniform(0);
    px.f = (float) px.i;
    py.f = (float) py.i;
    time.f = (float) time.i;
    px.f = (px.f - 79.5) / 60;
    py.f = (59.5 - py.f) / 60;
    time.f = time.f / frames;
}
static inline void output_rgb(Lane color, Lane index) {
    index.u = lane_id(2);
    write_rgb(color, index.u, 0);
}
