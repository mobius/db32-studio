/* DB32 linker symbols hold byte addresses. */
extern int trace, traceEnd, model, modelEnd;
extern int music, musicEnd, score, scoreEnd;

int main(void) {
    int gpu = 0xf3000;
    int video = 0xf5000;
    int spu = 0xf6000;
    int tmp = trace;
    store(gpu, 0, tmp);
    tmp = traceEnd - trace;
    store(gpu, 4, tmp);
    tmp = 160;
    store(gpu, 8, tmp);
    tmp = 120;
    store(gpu, 12, tmp);
    tmp = 57600;
    store(gpu, 68, tmp);
    int rw = 3;
    store(gpu, 72, rw);
    tmp = model;
    store(gpu, 80, tmp);
    tmp = modelEnd - model;
    store(gpu, 84, tmp);
    int one = 1;
    store(gpu, 88, one);

    tmp = 480;
    store(video, 4, tmp);
    tmp = 4;
    store(video, 8, tmp);
    store(video, 16, one);

    tmp = music;
    store(spu, 64, tmp);
    tmp = musicEnd - music;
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
    tmp = score;
    store(spu, 272, tmp);
    tmp = scoreEnd - score;
    store(spu, 276, tmp);
    store(spu, 280, one);
    store(spu, 0, one);

    int page = 0x10000;
    int flip = 57600;
    while (1) {
        tmp = load(video, 24);
        tmp = tmp & 511;
        store(gpu, 256, tmp);
        store(gpu, 64, page);
        store(gpu, 16, one);
        do {
            wfi();
            tmp = load(gpu, 20);
        } while (tmp == one);
        store(video, 0, page);
        store(video, 20, one);
        page = page ^ flip;
        wfi();
    }
}
