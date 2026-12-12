/* Headless player. Outputs pixel-exact RGB24 scanouts and little-endian PCM16. */
#include "db32.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct { FILE *wav; unsigned samples; int failed; } Sink;
static void put32(FILE *f,unsigned x){
    for(int j=0;j<4;j++) fputc((x>>(j*8))&255,f);
}
static void header(Sink *s){
    FILE *f=s->wav;
    rewind(f);
    fwrite("RIFF",1,4,f); put32(f,36+s->samples*4);
    fwrite("WAVEfmt ",1,8,f);put32(f,16);put32(f,0x20001);
    put32(f,DB_RATE);put32(f,DB_RATE*4);put32(f,0x100004);
    fwrite("data",1,4,f);put32(f,s->samples*4);
}
static void audio(void *context,const float *pcm,unsigned frames){
    Sink *s=context;
    unsigned char data[1024];
    for(unsigned i=0;i<frames*2;i++){
        int q=(int)floor((double)pcm[i]*32768.0+0.5);
        if(q>32767) q=32767;
        if(q< -32768) q=-32768;
        data[2*i]=(unsigned char)q;
        data[2*i+1]=(unsigned char)((unsigned)q>>8);
    }
    s->samples+=frames;
    if(s->wav && fwrite(data,4,frames,s->wav)!=frames) s->failed=1;
}
int main(int argc,char **argv){
    if(argc!=3 && argc!=5){
        fprintf(stderr,"Usage: db32 CART.db32 FRAMES [OUTPUT.rgb OUTPUT.wav]\n");return 2;
    }
    char *end;
    long n=strtol(argv[2],&end,10);
    if(*end || n<1 || n>1000000) return 2;
    unsigned char cart[4129];
    FILE *file=fopen(argv[1],"rb");
    if(!file){perror(argv[1]);return 2;}
    size_t bytes=fread(cart,1,sizeof cart,file);
    fclose(file);
    DB32 *vm=db_create();
    if(!vm) return 2;
    if(!db_load(vm,cart,bytes)){fprintf(stderr,"%s\n",db_error(vm));db_destroy(vm);return 1;}
    FILE *rgb=NULL;
    Sink sink={0};
    if(argc==5){
        if(!strcmp(argv[1],argv[3])||!strcmp(argv[1],argv[4])||!strcmp(argv[3],argv[4]))return 2;
        rgb=fopen(argv[3],"wb");sink.wav=fopen(argv[4],"wb");
        if(!rgb||!sink.wav){perror("output");return 2;}
        header(&sink);
    }
    uint32_t peak=0;
    long count=0;
    clock_t start=clock();
    for(;count<n;count++){
        if(!db_frame(vm,audio,&sink)){fprintf(stderr,"frame %ld: %s\n",count,db_error(vm));break;}
        if(db_gpu_ticks(vm)>peak)peak=db_gpu_ticks(vm);
        if(rgb && fwrite(db_rgb(vm),1,57600,rgb)!=57600) sink.failed=1;
        if(sink.failed) break;
    }
    if(rgb){
        if(fclose(rgb))sink.failed=1;
        header(&sink);
        if(ferror(sink.wav))sink.failed=1;
        if(fclose(sink.wav))sink.failed=1;
    }
    printf("frames=%ld pcm=%u dispatches=%u max_gpu=%u seconds=%.3f\n",count,sink.samples,db_dispatches(vm),peak,(double)(clock()-start)/CLOCKS_PER_SEC);
    db_destroy(vm);
    return count!=n||sink.failed;
}
