static inline void audio_init(int entry, int limit) {
    tmp = entry;
    store(spu, 64, tmp);
    tmp = limit - entry;
    store(spu, 68, tmp);
    tmp = 128;
    store(spu, 72, tmp);
    tmp = 2;
    store(spu, 76, tmp);
    tmp = 0x2c200;
    store(spu, 80, tmp);
    store(spu, 256, tmp);
    tmp = 2048;
    store(spu, 260, tmp);
    store(spu, 264, rw);
}
static inline void audio_data(int base, int end) {
    tmp = base;
    store(spu, 272, tmp);
    tmp = end - base;
    store(spu, 276, tmp);
    store(spu, 280, one);
}
static inline void audio_play(void) {
    store(spu, 0, one);
}
