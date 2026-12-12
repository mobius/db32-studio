/* Native Windows player. Precompute a loop so audio does not underrun on slow hosts. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include "db32.h"
typedef struct {
    unsigned char *pixels;
    int16_t *samples;
    unsigned frames,used,capacity;
} Loop;
static Loop clip;
static unsigned frame;
static int closed;
static void collect(void *unused,const float *pcm,unsigned count){
    (void)unused;
    if(clip.used+count*2>clip.capacity)return;
    for(unsigned i=0;i<count*2;i++){
        int v=(int)floor((double)pcm[i]*32768.0+0.5);
        clip.samples[clip.used++]=(int16_t)(v>32767?32767:v<-32768?-32768:v);
    }
}
static void pump(void);
static int problem(const char *);
#include "live.h"
static LRESULT CALLBACK window_proc(HWND window,UINT msg,WPARAM w,LPARAM l){
    if(live&&controls(window,msg,w,l))return 0;
    if(msg==WM_PAINT){
        PAINTSTRUCT ps; HDC dc=BeginPaint(window,&ps);
        RECT rc;GetClientRect(window,&rc);
        int width=rc.right,height=rc.bottom;
        if(width*3>height*4)width=height*4/3;else height=width*3/4;
        BITMAPINFO bmi={0};
        bmi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth=160;bmi.bmiHeader.biHeight=-120;
        bmi.bmiHeader.biPlanes=1;bmi.bmiHeader.biBitCount=24;
        FillRect(dc,&rc,(HBRUSH)GetStockObject(BLACK_BRUSH));
        SetStretchBltMode(dc,COLORONCOLOR);
        StretchDIBits(dc,(rc.right-width)/2,(rc.bottom-height)/2,width,height,0,0,160,120,
                      clip.pixels+frame*57600,&bmi,DIB_RGB_COLORS,SRCCOPY);
        EndPaint(window,&ps);return 0;
    }
    if(msg==WM_DESTROY){closed=1;return 0;}
    if(msg==WM_KEYDOWN&&w==VK_ESCAPE){DestroyWindow(window);return 0;}
    return DefWindowProcW(window,msg,w,l);
}
static void pump(void){
    MSG msg;
    while(PeekMessageW(&msg,NULL,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessageW(&msg);}
}
static int problem(const char *s){
    MessageBoxA(NULL,s,"DB32",MB_OK|MB_ICONERROR);return 1;
}
int wmain(int argc,wchar_t **argv){
    if(argc<2)return problem("Drop a .db32 cartridge on this player, or pass CART [loop frames].");
    int test=argc>=3&&!wcscmp(argv[2],L"--test-game");
    int game=test||(argc>=3&&!wcscmp(argv[2],L"--live"));
    if(argc==2&&wcslen(argv[1])<MAX_PATH-12){
        wchar_t path[MAX_PATH];wcscpy(path,argv[1]);
        wchar_t *p=wcsrchr(path,L'\\');if(!p)p=wcsrchr(path,L'/');
        wcscpy(p?p+1:path,L"game.json");
        game=GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES;
    }
    clip.frames=game?8:argc>=3?(unsigned)_wtoi(argv[2]):512;
    if(!clip.frames||clip.frames>3600||clip.frames%8)return problem("Use a multiple of 8 up to 3600.");
    FILE *f=_wfopen(argv[1],L"rb");
    if(!f)return problem("Cannot open cartridge.");
    uint8_t cart[4129];size_t len=fread(cart,1,sizeof cart,f);fclose(f);
    DB32 *m=db_create();
    if(!m)return problem("Allocation failed.");
    if(!db_load(m,cart,len))return problem(db_error(m));
    if(game){if(len>4096)return problem("Game exceeds 4 KiB");live=m;}
    clip.capacity=clip.frames*1600;
    clip.samples=calloc(clip.capacity,sizeof(int16_t));
    clip.pixels=calloc(clip.frames,57600);
    if(!clip.samples||!clip.pixels)return problem("Allocation failed.");
    WNDCLASSW wc={0};
    wc.hInstance=GetModuleHandleW(NULL);wc.lpfnWndProc=window_proc;
    wc.lpszClassName=L"DB32Loop";wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    if(!RegisterClassW(&wc))return problem("Cannot register window class.");
    HWND win=CreateWindowW(wc.lpszClassName,L"DB32",WS_OVERLAPPEDWINDOW|(test?0:WS_VISIBLE),
                           CW_USEDEFAULT,CW_USEDEFAULT,816,639,NULL,NULL,wc.hInstance,NULL);
    if(!win)return problem("Cannot open window.");
    if(game)return realtime(win,test);
    for(int i=-16;i<(int)clip.frames;i++){
        pump(); if(closed)return 0;
        if(!db_frame(m,i<0?NULL:collect,NULL))return problem(db_error(m));
        if(i<0)continue;
        const uint8_t *rgb=db_rgb(m);uint8_t *dst=clip.pixels+i*57600;
        for(int p=0;p<57600;p+=3){dst[p]=rgb[p+2];dst[p+1]=rgb[p+1];dst[p+2]=rgb[p];}
        frame=(unsigned)i;
        if(i%4==0){
            char status[96];snprintf(status,sizeof status,"DB32  /  decoding  %u%%",frame*100/clip.frames);
            SetWindowTextA(win,status);InvalidateRect(win,NULL,FALSE);
        }
    }
    db_destroy(m);
    if(clip.used!=clip.capacity)return problem("Unexpected audio count.");
    WAVEFORMATEX fmt={WAVE_FORMAT_PCM,2,48000,192000,4,16,0};
    WAVEHDR buf={0};HWAVEOUT out=NULL;
    buf.lpData=(char*)clip.samples;buf.dwBufferLength=clip.used*2;
    buf.dwFlags=WHDR_BEGINLOOP|WHDR_ENDLOOP;buf.dwLoops=0xffffffffu;
    int prepared=0,playing=0;
    if(waveOutOpen(&out,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)==MMSYSERR_NOERROR){
        prepared=waveOutPrepareHeader(out,&buf,sizeof buf)==MMSYSERR_NOERROR;
        playing=prepared&&waveOutWrite(out,&buf,sizeof buf)==MMSYSERR_NOERROR;
    }
    SetWindowTextW(win,playing?L"DB32  /  ESC to exit":L"DB32  /  silent playback  /  ESC to exit");
    DWORD start=GetTickCount();
    while(!closed){
        pump();if(closed)break;
        MMTIME now={0};now.wType=TIME_SAMPLES;
        unsigned pos=(unsigned)(((uint64_t)(GetTickCount()-start)*60)/1000);
        if(playing&&waveOutGetPosition(out,&now,sizeof now)==MMSYSERR_NOERROR&&now.wType==TIME_SAMPLES)
            pos=now.u.sample/800;
        if(pos%clip.frames!=frame){frame=pos%clip.frames;InvalidateRect(win,NULL,FALSE);}
        Sleep(4);
    }
    if(out){waveOutReset(out);if(prepared)waveOutUnprepareHeader(out,&buf,sizeof buf);waveOutClose(out);}
    free(clip.pixels);free(clip.samples);
    return 0;
}
