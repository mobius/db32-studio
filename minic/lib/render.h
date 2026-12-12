static inline void gpu_init(int entry, int limit) {
    tmp = entry;
    store(gpu, 0, tmp);
    tmp = limit - entry;
    store(gpu, 4, tmp);
    tmp = 160;
    store(gpu, 8, tmp);
    tmp = 120;
    store(gpu, 12, tmp);
    tmp = 57600;
    store(gpu, 68, tmp);
    rw = 3;
    store(gpu, 72, rw);
}
static inline void gpu_data(int base, int end) {
    tmp = base;
    store(gpu, 80, tmp);
    tmp = end - base;
    store(gpu, 84, tmp);
    one = 1;
    store(gpu, 88, one);
}
static inline void gpu_plain(int entry, int limit) {
    gpu_init(entry, limit);
    one = 1;
}
static inline void draw_frame(int mask) {
    tmp = load(video, 24);
    tmp = tmp & mask;
    store(gpu, 256, tmp);
    store(gpu, 64, page);
    store(gpu, 16, one);
    do {
        wfi();
        tmp = load(gpu, 20);
    } while (tmp == one);
}
