int gpu, video, spu, tmp, rw, one, page, flip;
static inline void devices_init(void) {
    gpu = 0xf3000;
    video = 0xf5000;
    spu = 0xf6000;
}
