/* DB32 portable interpreter. C11, IEEE binary32, little-endian guest bus. */
#include "db32.h"
#ifndef DB_TCC_LINUX
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <float.h>
#include <limits.h>
#endif
#if defined(__TINYC__) && !defined(FLT_EVAL_METHOD)
#define FLT_EVAL_METHOD 0
#endif
typedef uint32_t U;
typedef int32_t S;
typedef uint64_t Tick;
typedef uint8_t Byte;
_Static_assert(sizeof(float)==4 && FLT_RADIX==2 && FLT_MANT_DIG==24 && FLT_EVAL_METHOD==0,
               "DB32 needs binary32 operations");
#define NEVER UINT64_MAX
#define END UINT32_MAX
#define CHECK(test,why) do{if(!(test))return fault(m,why);}while(0)
typedef struct {
    U base,len,width,height,total,first,lanes,pc[64],next,work,limit;
    U code[16384],bind[16],uniform[16],r[64][32];
    Byte boundary[16384];
} Job;
struct DB32 {
    Byte mem[0x30000],scan[57600],rgb[57600];
    U cpu[16],pc,profile,rom,op,latch,high,frames,line;
    U video[11],pending[11],active[11],gpu[80],spu[144];
    U last,count,audioWork,peak;
    Tick now,cpuAt,gpuAt,lineAt,blockAt,started,samples;
    int waiting,halt,queued;
    Job graphics,sound;
    U buttons,pressed,released,pointer;
    int interactive;
    char error[160];
};
static int fault(DB32 *m,const char *why){
    if(!m->error[0])snprintf(m->error,sizeof m->error,"%s (PC %x tick %llu)",why,m->pc,(unsigned long long)m->now);
    return 0;
}
static U readLE(const Byte *p,unsigned n){
    U x=0;
    for(unsigned i=0;i<n;i++)x|=(U)p[i]<<(i*8);
    return x;
}
static void writeLE(Byte *p,U x,unsigned n){
    for(unsigned i=0;i<n;i++)p[i]=(Byte)(x>>(i*8));
}
static U sx(U x,U n){U b=1u<<(n-1);return (x^b)-b;}
static U sar(U x,U y){
    y&=31;return (x>>y)|((x&0x80000000u)?~(UINT32_MAX>>y):0);
}
static int ram(U p,U n){return p>=0x10000 && p<0x30000 && n<=0x30000-p;}
static int valid(DB32 *m,U p,U n){return ram(p,n)||(p<m->rom&&n<=m->rom-p);}
static int overlap(U a,U n,U b,U k){return n&&k&&a<b+k&&b<a+n;}
static U bits(float f){U x;memcpy(&x,&f,4);return x;}
static float fl(U x){float f;memcpy(&f,&x,4);return f;}
static float dot(const float *a,const float *b){
    return (a[0]*b[0]+a[1]*b[1])+a[2]*b[2];
}
static float clamp(float x,float lo,float hi){return x<lo?lo:x>hi?hi:x;}
static int unlocked(DB32 *m,U addr,U len,int writing){
    if(m->gpuAt==NEVER)return 1;
    for(int i=0;i<16;i+=4){
        U *b=m->graphics.bind+i;
        if((writing||b[2]==3)&&overlap(addr,len,b[0],b[1]))return 0;
    }
    return 1;
}
static U cost(U op){
    switch(op){
    case 19:case 22:case 23:case 32:return 4;
    case 31:case 33:case 35:case 36:case 37:case 38:case 39:return 2;
    case 34:return 8;
    default:return 1;
    }
}
static int literal(U op){return op==1||op>=40;}
static void wave(Job *z){
    z->lanes=z->total-z->first;
    if(z->lanes>64)z->lanes=64;
    memset(z->r,0,sizeof z->r);
    memset(z->pc,0,sizeof z->pc);
    z->next=0;
}
static int begin(DB32 *m,Job *z,int audio){
    U *cfg=audio?m->spu+16:m->gpu;
    z->base=cfg[0];z->len=cfg[1];z->width=cfg[2];z->height=cfg[3];
    CHECK(z->len&&z->len<=65536 && !((z->base|z->len)&3) && valid(m,z->base,z->len),"kernel range");
    CHECK(m->profile>=4||z->base<m->rom,"RAM kernel profile");
    CHECK(z->width&&z->width<=160&&z->height&&z->height<=120,"kernel grid");
    CHECK(unlocked(m,z->base,z->len,0),"kernel conflict");
    z->total=z->width*z->height;
    memcpy(z->bind,audio?m->spu+64:m->gpu+16,sizeof z->bind);
    memcpy(z->uniform,audio?m->spu+128:m->gpu+64,sizeof z->uniform);
    int output=0;
    for(int i=0;i<16;i+=4){
        U *b=z->bind+i;
        CHECK(!b[3],"reserved binding");
        if(!b[2]){CHECK(!b[0]&&!b[1],"unused binding");continue;}
        CHECK(b[1]&&((b[2]==1&&valid(m,b[0],b[1]))||(b[2]==3&&ram(b[0],b[1]))),"binding range");
        CHECK(unlocked(m,b[0],b[1],b[2]==3),"binding conflict");
        for(int j=0;j<i;j+=4)CHECK(!overlap(b[0],b[1],z->bind[j],z->bind[j+1]),"binding overlap");
        if(audio&&b[2]==3&&m->spu[20]>=b[0]&&b[1]>=2048&&m->spu[20]-b[0]<=b[1]-2048)output=1;
    }
    if(audio){
        CHECK(output&&!(m->spu[20]&3),"audio output");
        z->uniform[14]=(U)m->samples;z->uniform[15]=48000;
    }
    U words=z->len/4;
    for(U p=0;p<words;p++)z->code[p]=readLE(m->mem+z->base+p*4,4);
    memset(z->boundary,0,words);
    for(U p=0;p<words;p++){
        U op=z->code[p]&255;
        CHECK(op<=42&&!(z->code[p]>>28),"kernel opcode");
        z->boundary[p]=1;
        if(literal(op)){p++;CHECK(p<words,"truncated literal");}
    }
    for(U p=0;p<words;p++){
        U op=z->code[p]&255;
        if(op>=40){
            U target=z->code[p+1]-z->base;
            CHECK(!(target&3)&&target<z->len&&z->boundary[target/4],"kernel jump");
        }
        if(literal(op))p++;
    }
    z->work=20+cost(z->code[0]&255);z->first=0;z->limit=audio?65536:1048576;
    wave(z);return 1;
}
// The caller checks vector spans before dereferencing any adjacent registers.
static int vector(DB32 *m,U *r,U op,U d,U a,U b,U c){
    int scalar=op==31||op==34;
    CHECK(a<=29&&(op==30||op==32||b<=29)&&(op!=34||c<=28),"vector operand");
    CHECK(scalar||(d&&d<=29),"vector destination");
    float x[3],y[3]={0},v[3],k=0;
    for(U i=0;i<3;i++){
        x[i]=fl(r[a+i]);
        if(op!=30&&op!=32)y[i]=fl(r[b+i]);
        CHECK(isfinite(x[i])&&isfinite(y[i]),"nonfinite vector");
    }
    if(op==31)k=dot(x,y);
    else if(op==34){
        float rad=fl(r[c+3]);
        for(int i=0;i<3;i++)v[i]=x[i]-fl(r[c+i]);
        float A=dot(y,y),B=dot(v,y),C=dot(v,v)-rad*rad;
        float disc=B*B-A*C;
        CHECK(A>0&&rad>=0&&isfinite(disc),"sphere inputs");
        k=-1;
        if(disc>=0){
            float s=sqrtf(disc),near=(-B-s)/A,far=(-B+s)/A;
            if(near>=1.0f/1024)k=near;
            else if(far>=1.0f/1024)k=far;
        }
    } else {
        if(op==32)k=sqrtf(dot(x,x));
        if(op==33)k=2*dot(x,y);
        for(int i=0;i<3;i++){
            switch(op){
            case 28:v[i]=x[i]+y[i];break;
            case 29:v[i]=x[i]-y[i];break;
            case 30:v[i]=x[i]*fl(r[b]);break;
            case 32:v[i]=k?x[i]/k:0;break;
            default:v[i]=x[i]-k*y[i];
            }
            CHECK(isfinite(v[i]),"vector arithmetic");r[d+i]=bits(v[i]);
        }
    }
    if(scalar){CHECK(isfinite(k),"scalar arithmetic");if(d)r[d]=bits(k);}
    return 1;
}
// Retire one minimum-PC cohort. All lanes share a single decoded instruction.
// A cohort is either a load or a store; only stores modify memory.
static int retire(DB32 *m,Job *z){
    U pc=z->next,ins=z->code[pc],op=ins&255,d=ins>>8&31,a=ins>>13&31,b=ins>>18&31,c=ins>>23&31;
    U imm=literal(op)?z->code[pc+1]:0;
    U next=pc+1+(U)literal(op),min=END;
    for(U lane=0;lane<z->lanes;lane++){
        U pos=z->pc[lane];
        if(pos!=pc){if(pos<min)min=pos;continue;}
        U *r=z->r[lane],x=r[a],y=r[b],v=0,id=z->first+lane;
        float A=fl(x),B=fl(y),f=0;
        pos=next;
        switch(op){
        case 0:pos=END;break;
        case 1:v=imm;break;
        case 2:v=x;break;
        case 3:
            CHECK(a<6,"lane id");
            v=a==0?id%z->width:a==1?id/z->width:a==2?id:a==3?lane:a==4?z->width:z->height;
            break;
        case 4:CHECK(a<16,"uniform");v=z->uniform[a];break;
        case 5:v=x+y;break;
        case 6:v=x-y;break;
        case 7:v=x*y;break;
        case 8:v=x&y;break;
        case 9:v=x|y;break;
        case 10:v=x^y;break;
        case 11:v=x<<(y&31);break;
        case 12:v=x>>(y&31);break;
        case 13:v=sar(x,y);break;
        case 14:v=(S)x<(S)y;break;
        case 15:v=x<y;break;
        case 16:f=A+B;break;
        case 17:f=A-B;break;
        case 18:f=A*B;break;
        case 19:CHECK(B!=0,"division by zero");f=A/B;break;
        case 20:f=A==B?fl(x|y):(A<B?A:B);break;
        case 21:f=A==B?fl(x&y):(A>B?A:B);break;
        case 22:f=sqrtf(A);break;
        case 23:f=1.0f/sqrtf(A);break;
        case 24:f=(float)(S)x;break;
        case 25:v=A>=2147483648.0f?INT32_MAX:A<=-2147483648.0f?0x80000000u:(U)(S)A;break;
        case 26:v=A<B;break;
        case 27:v=A<=B;break;
        case 28:case 29:case 30:case 31:case 32:case 33:case 34:
            if(!vector(m,r,op,d,a,b,c))return 0;
            break;
        case 35:case 36:case 37:case 38:case 39:{
            CHECK(b<4,"buffer id");
            U *desc=z->bind+4*b,n=op<=36?4:op==39?3:1;
            if(op==39){CHECK(d<=29&&x<=UINT32_MAX/3,"rgb index");x*=3;}
            CHECK(n<=desc[1]&&x<=desc[1]-n&&(n!=4||!((desc[0]+x)&3)),"buffer bounds");
            Byte *p=m->mem+desc[0]+x;
            if(op==35||op==37)v=readLE(p,n);
            else{
                CHECK(desc[2]==3,"read-only binding");
                if(op==39){
                    for(U q=0;q<3;q++){
                        float color=fl(r[d+q]);
                        CHECK(isfinite(color),"nonfinite RGB");
                        p[q]=(Byte)(clamp(color,0,1)*255);
                    }
                }else writeLE(p,r[d],n);
            }
            break;
        }
        case 40:case 41:case 42:
            if(op==42||((r[d]!=0)==(op==41)))pos=(imm-z->base)/4;
            break;
        default:return fault(m,"unknown opcode");
        }
        if(op>=16&&op<=27){
            CHECK(op==24||isfinite(A),"float operand");
            CHECK((op>=22&&op<=25)||isfinite(B),"float operand");
            if(op<=24){CHECK(isfinite(f),"float result");v=bits(f);}
        }
        if(d&&((op>0&&op<=27)||op==35||op==37))r[d]=v;
        z->pc[lane]=pos;
        if(pos<min)min=pos;
    }
    if(min==END){
        z->first+=z->lanes;
        if(z->first==z->total){z->next=END;return 1;}
        wave(z);z->work+=4;
    }else{
        CHECK(min<z->len/4&&z->boundary[min],"kernel fell through");
        z->next=min;
    }
    z->work+=cost(z->code[z->next]&255);
    CHECK(z->work<=z->limit,"kernel tick limit");
    return 1;
}
static int sound(DB32 *m,DBAudio cb,void *user){
    float pcm[512]={0};m->peak=0;
    if(m->spu[0]){
        Job *z=&m->sound;
        if(!begin(m,z,1))return 0;
        while(z->next!=END)if(!retire(m,z))return 0;
        m->audioWork=z->work;
        for(U i=0;i<512;i++){
            float s=fl(readLE(m->mem+m->spu[20]+4*i,4));
            CHECK(isfinite(s),"invalid audio");
            if(fabsf(s)>fl(m->peak))m->peak=bits(fabsf(s));
            pcm[i]=clamp(s,-1,1);
        }
    }
    if(cb)cb(user,pcm,256);
    m->samples+=256;
    return 1;
}
static int mmio(DB32 *m,U addr,U *val,int wr){
    U page=addr>>12,n=(addr&4095)/4,x=wr?*val:0;
    if(page==0xf0&&!wr&&n<=5){
        if(n==2)m->high=(U)(m->now>>32);
        *val=n==0?0xdb320001u:n==1?m->profile:n==2?(U)m->now:n==3?m->high:n==4?m->frames:1;
        return 1;
    }
    if(page==0xf5&&n<11){
        U *v=m->video;
        if(!wr){
            *val=n==5?(U)m->queued:n==6?m->frames:n==7?m->line:n==8?m->active[2]:n==9?(m->active[4]|((U)m->queued<<1)):v[n];
            return 1;
        }
        CHECK(n<=5||n==10,"video register");
        if(n!=5){v[n]=x;return 1;}
        CHECK(x==1&&v[4]<=1&&v[2]<=4,"video format");
        U pitch=v[2]==4?480:20u<<v[2];
        CHECK(v[1]>=pitch&&v[1]<=131072/120&&ram(v[0],120*v[1]),"video range");
        CHECK(v[2]==4||ram(v[3],3u<<(1u<<v[2])),"palette range");
        memcpy(m->pending,v,sizeof m->pending);m->queued=1;return 1;
    }
    if(page==0xf3&&m->profile>=2&&n<80){
        int busy=m->gpuAt!=NEVER;
        if(!wr){
            switch(n){
            case 5:*val=busy?1:m->count?2:0;break;
            case 6:*val=busy?(U)(m->now-m->started):m->last;break;
            case 7:*val=m->count;break;
            case 8:*val=m->graphics.first;break;
            case 9:*val=busy?m->graphics.base+4*m->graphics.next:0;break;
            case 10:*val=m->last;break;
            case 11:*val=0x10001;break;
            default:*val=m->gpu[n];break;
            }return 1;
        }
        CHECK(!busy&&(n<=4||(n>=16&&n<32)||n>=64),"GPU config");
        if(n==4){
            CHECK(x==1,"GPU start");
            if(!begin(m,&m->graphics,0))return 0;
            m->started=m->now;m->gpuAt=m->now+m->graphics.work;
        }else m->gpu[n]=x;
        return 1;
    }
    if(page==0xf6&&m->profile>=3&&n<144){
        if(!wr){
            switch(n){
            case 1:*val=m->spu[0];break;
            case 2:*val=48000;break;
            case 3:*val=256;break;
            case 4:*val=(U)(m->samples/256);break;
            case 5:case 142:*val=(U)m->samples;break;
            case 6:*val=(U)(m->samples>>32);break;
            case 9:*val=m->audioWork;break;
            case 10:*val=m->peak;break;
            case 11:*val=65536;break;
            case 143:*val=48000;break;
            default:*val=m->spu[n];break;
            }return 1;
        }
        CHECK(n==0||(n>=16&&n<=20)||(n>=64&&n<80)||(n>=128&&n<142),"SPU config");
        if(n==0){CHECK(x<=1,"SPU enable");if(x&&!begin(m,&m->sound,1))return 0;}
        m->spu[n]=x;
        return 1;
    }
    return fault(m,"unmapped MMIO");
}
static void scanline(DB32 *m){
    U *v=m->active;
    if(m->line==120){
        memcpy(m->rgb,m->scan,sizeof m->rgb);m->frames++;
        if(m->queued){memcpy(v,m->pending,sizeof m->active);m->queued=0;}
        m->waiting=0;
    }else if(m->line<120){
        Byte *p=m->scan+m->line*480;
        if(!v[4]){
            for(U i=0;i<480;i++)p[i]=(Byte)(v[10]>>(16-8*(i%3)));
        } else {
            Byte *row=m->mem+v[0]+m->line*v[1];
            if(v[2]==4)memcpy(p,row,480);
            else{
                U bpp=1u<<v[2],mask=(1u<<bpp)-1;
                for(U i=0;i<160;i++){
                    U bit=i*bpp,idx=(row[bit/8]>>(8-bpp-bit%8))&mask;
                    memcpy(p+3*i,m->mem+v[3]+3*idx,3);
                }
            }
        }
    }
}
// Load data is sampled at issue. Device writes and ALU results retire later.
static int issue(DB32 *m){
    CHECK(!(m->pc&3)&&valid(m,m->pc,4)&&unlocked(m,m->pc,4,0),"fetch range");
    U w=m->op=readLE(m->mem+m->pc,4),op=w&255,delay=op==3?4:1;
    CHECK(op<=32,"CPU opcode");
    if(op>=17&&op<=24){
        U addr=m->cpu[w>>12&15]+sx(w>>16,16);
        U n=op==17||op==18||op==22?1:op==19||op==20||op==23?2:4;
        CHECK(!(addr&(n-1)),"CPU alignment");
        delay=addr>=0xf0000?4:2;
        if(delay==4)CHECK(n==4,"MMIO width");
        if(op<=21){
            if(delay==4){if(!mmio(m,addr,&m->latch,0))return 0;}
            else{
                CHECK(valid(m,addr,n)&&unlocked(m,addr,n,0),"load range");
                m->latch=readLE(m->mem+addr,n);
                if(op==17||op==19)m->latch=sx(m->latch,8*n);
            }
        }
    }
    m->cpuAt=m->now+delay;
    return 1;
}
static int commit(DB32 *m){
    U w=m->op,op=w&255,d=w>>8&15,x=m->cpu[w>>12&15],y=m->cpu[w>>16&15];
    U imm=w>>16,s=sx(imm,16),v=m->cpu[d],next=m->pc+4;
    switch(op){
    case 0:break;
    case 1:v=x+y;break;case 2:v=x-y;break;case 3:v=x*y;break;
    case 4:v=x&y;break;case 5:v=x|y;break;case 6:v=x^y;break;
    case 7:v=x<<(y&31);break;case 8:v=x>>(y&31);break;case 9:v=sar(x,y);break;
    case 10:v=(S)x<(S)y;break;case 11:v=x<y;break;
    case 12:v=x+s;break;case 13:v=x&imm;break;
    case 14:v=x|imm;break;case 15:v=x^imm;break;
    case 16:v=w&0xfffff000u;break;
    case 17:case 18:case 19:case 20:case 21:v=m->latch;break;
    case 22:case 23:case 24:{
        U addr=x+s,n=1u<<(op-22);
        if(addr>=0xf0000){if(!mmio(m,addr,&v,1))return 0;}
        else{
            CHECK(ram(addr,n)&&unlocked(m,addr,n,1),"store range");
            writeLE(m->mem+addr,v,n);
        }
        break;
    }
    case 25:if(v==x)next+=4*s;break;
    case 26:if(v!=x)next+=4*s;break;
    case 27:if((S)v<(S)x)next+=4*s;break;
    case 28:if(v<x)next+=4*s;break;
    case 29:v=next;next+=4*sx(w>>12,20);break;
    case 30:v=next;next=x+s;break;
    case 31:m->waiting=1;break;
    case 32:m->halt=1;break;
    }
    if(d)m->cpu[d]=v;
    m->pc=next;m->cpuAt=NEVER;return 1;
}
DB32 *db_create(void){return calloc(1,sizeof(DB32));}
void db_destroy(DB32 *m){free(m);}
const char *db_error(const DB32 *m){return m->error;}
const Byte *db_rgb(const DB32 *m){return m->rgb;}
U db_peek(const DB32 *m,U addr){return m&&ram(addr,4)?readLE(m->mem+addr,4):0;}
U db_gpu_ticks(const DB32 *m){return m->last;}
U db_dispatches(const DB32 *m){return m->count;}
int db_load(DB32 *m,const Byte *cart,size_t n){
    if(!m)return 0;
    memset(m,0,sizeof *m);
    CHECK(cart&&n>=36&&n<=4128&&!memcmp(cart,"DB32",4),"bad cartridge");
    m->profile=readLE(cart+4,4);m->rom=readLE(cart+8,4);m->pc=readLE(cart+12,4);
    CHECK(m->profile>=1&&m->profile<=4&&m->rom==n-32&&!(m->pc&3)&&m->pc<=m->rom-4,"bad header");
    for(int i=16;i<32;i++)CHECK(!cart[i],"reserved header");
    memcpy(m->mem,cart+32,m->rom);
    m->cpu[15]=0x30000;
    m->video[0]=0x10000;m->video[1]=160;m->video[2]=3;m->video[3]=0x28000;
    memcpy(m->active,m->video,sizeof m->active);
    m->cpuAt=m->gpuAt=NEVER;
    m->blockAt=65536;m->lineAt=1600;
    scanline(m);
    return 1;
}
static Tick earlier(Tick a,Tick b){return a<b?a:b;}
void db_input(DB32 *m,U held,int x,int y){
    if(!m)return;
    m->interactive=1;
    m->pressed|=held&~m->buttons;
    m->released|=m->buttons&~held;
    m->buttons=held;
    m->pointer=(x>=0&&x<160&&y>=0&&y<120)?(U)(x+y*256):65535;
}
int db_frame(DB32 *m,DBAudio cb,void *user){
    if(!m||!m->rom||m->error[0])return 0;
    if(m->interactive){
        Byte *pad=m->mem+DB_INPUT_RAM;
        writeLE(pad,m->buttons,4);
        writeLE(pad+4,m->pressed,4);
        writeLE(pad+8,m->released,4);
        writeLE(pad+12,m->pointer,4);
        m->pressed=m->released=0;
    }
    Tick stop=m->now+DB_FRAME_TICKS;
    while(m->now<stop){
        if(m->cpuAt==NEVER&&!m->waiting&&!m->halt&&!issue(m))return 0;
        m->now=earlier(stop,earlier(earlier(m->cpuAt,m->gpuAt),earlier(m->lineAt,m->blockAt)));
        if(m->cpuAt==m->now&&!commit(m))return 0;
        if(m->gpuAt==m->now){
            Job *z=&m->graphics;
            if(!retire(m,z))return 0;
            if(z->next==END){
                m->gpuAt=NEVER;m->last=z->work;m->count++;m->waiting=0;
            } else m->gpuAt=m->started+z->work;
        }
        if(m->blockAt==m->now){
            if(!sound(m,cb,user))return 0;
            m->blockAt+=65536;
        }
        if(m->lineAt==m->now){m->line=(m->line+1)&127;scanline(m);m->lineAt+=1600;}
    }
    return 1;
}
