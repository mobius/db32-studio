static inline void display_init(void) {
    tmp = 480;
    store(video, 4, tmp);
    tmp = 4;
    store(video, 8, tmp);
    store(video, 16, one);
}
static inline void pages_init(void) {
    page = 0x10000;
    flip = 57600;
}
static inline void present(void) {
    store(video, 0, page);
    store(video, 20, one);
    page = page ^ flip;
    wfi();
}
