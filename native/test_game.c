// Run from the project root. Optional filename records an RGB24 playthrough.
#include "db32.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static DB32 *vm;
static FILE *capture;
static unsigned ticks;
static unsigned state(unsigned off){return db_peek(vm,0x2c040+off);}
static void step(unsigned keys,int x,int y){
    db_input(vm,keys,x,y);
    if(!db_frame(vm,NULL,NULL)){fprintf(stderr,"%s\n",db_error(vm));exit(2);}
    if(capture)assert(fwrite(db_rgb(vm),1,57600,capture)==57600);
    ticks++;
}
int main(int argc,char **argv){
    unsigned char rom[4097];
    FILE *in=fopen("minic/demos/flux/cart.db32","rb");assert(in);
    size_t len=fread(rom,1,sizeof rom,in);fclose(in);
    vm=db_create();assert(len<=4096&&db_load(vm,rom,len));
    if(argc>1){capture=fopen(argv[1],"wb");assert(capture);}
    for(int i=0;i<35;i++)step(0,-1,-1);
    assert(state(0)==0&&state(16)==80);
    db_input(vm,DB_START,-1,-1);step(0,-1,-1);
    assert(db_peek(vm,DB_INPUT_RAM+4)==DB_START&&db_peek(vm,DB_INPUT_RAM+8)==DB_START);
    assert(state(0)==1);
    step(DB_RIGHT,-1,-1);assert(state(16)==82);
    step(DB_RIGHT,-1,-1);assert(state(16)==84&&!db_peek(vm,DB_INPUT_RAM+4));
    step(DB_LEFT|DB_A,-1,-1);assert(state(16)==80&&db_peek(vm,DB_INPUT_RAM+8)==DB_RIGHT);
    step(DB_POINTER,42,72);assert(state(16)==42&&db_peek(vm,DB_INPUT_RAM+12)==42+72*256);
    for(int i=0;i<105;i++)step(0,-1,-1);
    assert(state(0)==2&&state(4)==0);
    step(DB_B,-1,-1);assert(state(0)==0);
    step(DB_A,-1,-1);assert(state(0)==1);
    for(int i=0;i<1100&&state(0)==1;i++){
        int d=(int)state(24)-(int)state(16);
        unsigned keys=d>1?DB_RIGHT:d< -1?DB_LEFT:0;
        if(abs(d)>5)keys|=DB_A;
        step(keys,-1,-1);
    }
    printf("frames=%u mode=%u gates=%u bytes=%u\n",ticks,state(0),state(4),(unsigned)len);
    assert(state(0)==3&&state(4)==10);
    for(int i=0;i<60;i++)step(0,-1,-1);
    step(DB_START,-1,-1);assert(state(0)==1&&!state(4));
    if(capture)fclose(capture);
    db_destroy(vm);
    puts("PASS tap, hold, release, combined keys, pointer, collision, reset, ten gates, replay");
}
