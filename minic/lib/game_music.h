// Small indexed-video games can use the stock stereo SPU sequencer.
static inline void music(int program, int limit, int table, int stop) {
    port = 0xf6000;
    store(port, 64, program);
    store(port, 68, limit - program);
    store(port, 72, 128);
    store(port, 76, 2);
    store(port, 80, 0x2c200);
    store(port, 256, 0x2c200);
    store(port, 260, 2048);
    store(port, 264, 3);
    store(port, 272, table);
    store(port, 276, stop - table);
    store(port, 280, 1);
    store(port, 0, 1);
    port = 0xf5000;
}
