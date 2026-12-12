/* Win32 frontend only. The game logic runs entirely inside the cartridge. */
static DB32 *live;
static unsigned char keys[256];
static int paused,unfocused,mx=-1,my=-1,pointer;
static unsigned held(void){
 return ((keys[VK_LEFT]||keys['A'])?DB_LEFT:0)|
 ((keys[VK_RIGHT]||keys['D'])?DB_RIGHT:0)|
 ((keys[VK_UP]||keys['W'])?DB_UP:0)|
 ((keys[VK_DOWN]||keys['S'])?DB_DOWN:0)|
 ((keys[VK_SPACE]||keys['Z'])?DB_A:0)|
 ((keys['X']||keys['R'])?DB_B:0)|
 (keys[VK_RETURN]?DB_START:0)|(keys[VK_SHIFT]?DB_SELECT:0)|
 (pointer?DB_POINTER:0);
}
static void clear_input(void){
 memset(keys,0,sizeof keys);pointer=0;mx=my=-1;
 db_input(live,0,-1,-1);
}
static void caption(HWND win){
 SetWindowTextW(win,paused||unfocused?L"DB32  /  Paused   |   P to resume":
 L"DB32  /  Arrows or WASD    Space / X    Enter    P Pause    Esc Exit");
}
static int controls(HWND win,UINT msg,WPARAM w,LPARAM l){
 if(msg==WM_KILLFOCUS||msg==WM_SETFOCUS){
  unfocused=msg==WM_KILLFOCUS;
  clear_input();caption(win);return 1;
 }
 if(msg==WM_KEYDOWN||msg==WM_KEYUP){
  if(msg==WM_KEYDOWN&&w==VK_ESCAPE)return 0;
  if(w=='P'&&msg==WM_KEYDOWN&&!(l&(1L<<30))){
   paused=!paused;clear_input();caption(win);
  }else if(!paused&&!unfocused&&w<256)keys[w]=msg==WM_KEYDOWN;
 }else if(msg==WM_MOUSEMOVE||msg==WM_LBUTTONDOWN||msg==WM_LBUTTONUP){
  RECT r;GetClientRect(win,&r);int a=r.right,b=r.bottom;
  if(a*3>b*4)a=b*4/3;else b=a*3/4;
  int x=(short)LOWORD(l)-(r.right-a)/2,y=(short)HIWORD(l)-(r.bottom-b)/2;
  if(x>=0&&x<a&&y>=0&&y<b){mx=x*160/a;my=y*120/b;}else mx=my=-1;
  if(msg==WM_LBUTTONDOWN&&mx>=0){SetCapture(win);pointer=1;}
  if(msg==WM_LBUTTONUP){pointer=0;ReleaseCapture();}
 }else if(msg==WM_CAPTURECHANGED)pointer=0;
 else return 0;
 if(!paused&&!unfocused)db_input(live,mx<0?held()&~DB_POINTER:held(),mx,my);
 return 1;
}
#define BUFFERS 10
static HWAVEOUT stream;
static WAVEHDR headers[BUFFERS];
static int16_t pcm[BUFFERS][512];
static unsigned head;
static void feed(void *user,const float *samples,unsigned n){
 (void)user;
 WAVEHDR *h=&headers[head];
 if(!stream||n>256||(h->dwFlags&WHDR_INQUEUE))return;
 for(unsigned j=0;j<n*2;j++){
  int v=(int)floor(samples[j]*32768.0+0.5);
  pcm[head][j]=(int16_t)(v>32767?32767:v<-32768?-32768:v);
 }
 h->dwBufferLength=n*4;
 if(!waveOutWrite(stream,h,sizeof *h))head=(head+1)%BUFFERS;
}
static void close_audio(void){
 if(!stream)return;
 waveOutReset(stream);
 for(int i=0;i<BUFFERS;i++)if(headers[i].dwFlags&WHDR_PREPARED)waveOutUnprepareHeader(stream,&headers[i],sizeof(WAVEHDR));
 waveOutClose(stream);stream=NULL;
}
static int realtime(HWND win,int test){
 WAVEFORMATEX fmt={WAVE_FORMAT_PCM,2,48000,192000,4,16,0};
 if(!waveOutOpen(&stream,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)){
  for(int i=0;i<BUFFERS;i++){
   headers[i].lpData=(char*)pcm[i];headers[i].dwBufferLength=sizeof pcm[i];
   if(waveOutPrepareHeader(stream,&headers[i],sizeof(WAVEHDR))){close_audio();break;}
  }
 }
 clear_input();caption(win);
 if(test){
  SendMessageW(win,WM_KEYDOWN,VK_LEFT,0);
  if(held()!=DB_LEFT)return 3;
  SendMessageW(win,WM_KILLFOCUS,0,0);
  if(held()||!unfocused)return 4;
  SendMessageW(win,WM_SETFOCUS,0,0);
  SendMessageW(win,WM_KEYDOWN,'P',0);
  SendMessageW(win,WM_KEYDOWN,'P',1L<<30);
  if(!paused||unfocused)return 5;
  SendMessageW(win,WM_KEYDOWN,'P',0);
  if(paused)return 6;
 }
 LARGE_INTEGER hz,t;QueryPerformanceFrequency(&hz);QueryPerformanceCounter(&t);
 long long due=t.QuadPart*60;
 int frames=0,failed=0,freeze=0;
 while(!closed){
  pump();if(closed)break;
  QueryPerformanceCounter(&t);
  long long now=t.QuadPart*60;
  if(paused||unfocused||IsIconic(win)){
   if(!freeze&&stream)waveOutPause(stream);
   freeze=1;due=now;Sleep(12);continue;
  }
  if(freeze&&stream)waveOutRestart(stream);
  freeze=0;
  if(now<due){Sleep(1);continue;}
  if(now-due>hz.QuadPart*3)due=now;
  due+=hz.QuadPart;
  if(test){
   if(frames==12)SendMessageW(win,WM_KEYDOWN,VK_RETURN,0);
   if(frames==13)SendMessageW(win,WM_KEYUP,VK_RETURN,0);
   if(frames==14)SendMessageW(win,WM_KEYDOWN,VK_RIGHT,0);
   if(frames==27)SendMessageW(win,WM_KEYUP,VK_RIGHT,0);
  }
  if(!db_frame(live,feed,NULL)){failed=1;break;}
  const uint8_t *rgb=db_rgb(live);
  for(int p=0;p<57600;p+=3){clip.pixels[p]=rgb[p+2];clip.pixels[p+1]=rgb[p+1];clip.pixels[p+2]=rgb[p];}
  InvalidateRect(win,NULL,FALSE);UpdateWindow(win);
  if(test&&++frames==60){
   if(db_peek(live,0x2c050)!=106||db_peek(live,0x2c040)!=1)failed=1;
   FILE *f=fopen("studio/out/live.rgb","wb");
   if(f){fwrite(rgb,1,57600,f);fclose(f);}else failed=1;
   break;
  }
 }
 close_audio();
 if(failed&&!test)problem(db_error(live));
 db_destroy(live);free(clip.pixels);return failed;
}
