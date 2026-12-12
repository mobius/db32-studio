#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "vendor/cui.h"
#include "../native/db32.h"
int gpu_open(HWND);
int gpu_blit(void*,int,int);
void gpu_close(void);
BOOL WINAPI SetThreadErrorMode(DWORD m,DWORD *old){
 typedef BOOL(WINAPI *Fn)(DWORD,DWORD*);
 Fn f=(Fn)GetProcAddress(GetModuleHandleA("kernel32.dll"),"SetThreadErrorMode");
 return f?f(m,old):0;
}
int gmtime_s(struct tm *out,const time_t *t){struct tm *p=gmtime(t);if(!p)return 1;*out=*p;return 0;}
static cui_ctx *ui;
static cui_sw_renderer *sw;
static cui_texture tex;
static BOOL(WINAPI *sound)(LPCSTR,HMODULE,DWORD);
static int gpu,dirty,pi,fi,np,nf,bytes,index,frames;
static char projects[100][48],files[64][128],*project[100],*file[64];
static char src[262144],path[320],status[512]="Ready   /   Build saves your changes",action[16],created[48];
static HANDLE job;
static unsigned char rgba[76800],*video,*wav,*canvas;
static DWORD start;
static HWND window;
static long readbuf(char *name,void *buf,long cap){
 FILE *fp=fopen(name,"rb");if(!fp)return -1;
 long n=fread(buf,1,cap,fp);fclose(fp);return n;
}
static void stop(void){
 if(sound&&wav)sound(NULL,NULL,0);
 free(video);free(wav);video=wav=NULL;frames=0;
}
static void picture(const unsigned char *rgb){
 for(int i=0;i<19200;i++){memcpy(rgba+4*i,rgb+3*i,3);rgba[4*i+3]=255;}
 cui_image_update(ui,tex,0,0,160,120,rgba,640);
}
static char *folder(void){
 static char s[120];sprintf(s,"minic/%s%s",strcmp(project[pi],"coast")?"demos/":"",project[pi]);return s;
}
static void still(void){
 char cart[256];unsigned char buf[4097];
 stop();index=0;
 sprintf(cart,"%s/%s.db32",folder(),strcmp(project[pi],"coast")?"cart":"coast");
 bytes=readbuf(cart,buf,sizeof buf);
 sprintf(cart,"studio/out/%s.poster",project[pi]);
 static unsigned char cache[61700];
 if(bytes>0&&bytes<=4096&&readbuf(cart,cache,sizeof cache)==bytes+57600&&!memcmp(cache,buf,bytes)){picture(cache+bytes);return;}
 DB32 *m=db_create();int ok=bytes>0&&bytes<=4096&&db_load(m,buf,bytes);
 for(int i=0;i<18&&ok;i++)ok=db_frame(m,NULL,NULL);
 if(ok)picture(db_rgb(m));else{memset(rgba,0,sizeof rgba);cui_image_update(ui,tex,0,0,160,120,rgba,640);}
 db_destroy(m);
}
static void load(void){
 sprintf(path,"%s/%s",folder(),file[fi]);
 int n=readbuf(path,src,sizeof src);
 dirty=0;
 if(n<0||n>=sizeof src){src[0]=0;dirty=-1;strcpy(status,"Cannot open source or file too large");}
 else src[n]=0;
}
static int save(void){
 if(dirty<=0)return !dirty;
 char tmp[340];sprintf(tmp,"%s.saving",path);
 FILE *f=fopen(tmp,"wb");
 int ok=f&&fwrite(src,1,strlen(src),f)==strlen(src);
 if(f&&fclose(f))ok=0;
 if(ok&&MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING)){dirty=0;strcpy(status,"Saved   /   Build to update the cartridge");return 1;}
 strcpy(status,"Save failed");return 0;
}
static int is_game(void);
static void selectDemo(void){
 WIN32_FIND_DATAA d;char mask[200];nf=fi=0;
 sprintf(mask,"%s/*.*",folder());
 HANDLE h=FindFirstFileA(mask,&d);
 if(h==INVALID_HANDLE_VALUE)return;
 do{char *ext=strrchr(d.cFileName,'.');if(ext&&(!strcmp(ext,".c")||!strcmp(ext,".h"))&&strlen(d.cFileName)<128){if(!strcmp(d.cFileName,"scene.c")||(!strcmp(d.cFileName,"main.c")&&is_game()))fi=nf;
 file[nf]=strcpy(files[nf],d.cFileName);nf++;}}while(nf<64&&FindNextFileA(h,&d));
 FindClose(h);load();still();
}
static int scan(char *name){
 WIN32_FIND_DATAA d;np=pi=0;
 HANDLE h=FindFirstFileA("minic/demos/*",&d);if(h==INVALID_HANDLE_VALUE)return 0;
 do{char *s=d.cFileName,main[128];
 if(!strcmp(s,"coast")||!*s||strlen(s)>40||strspn(s,"abcdefghijklmnopqrstuvwxyz0123456789_-")!=strlen(s))continue;
 sprintf(main,"minic/demos/%s/main.c",s);
 if(GetFileAttributesA(main)==INVALID_FILE_ATTRIBUTES)continue;
 if(!strcmp(s,name))pi=np;
 project[np]=strcpy(projects[np],s);np++;
 }while(np<100&&FindNextFileA(h,&d));FindClose(h);
 if(np<100&&GetFileAttributesA("minic/coast/main.c")!=INVALID_FILE_ATTRIBUTES){project[np]=strcpy(projects[np],"coast");np++;}
 if(np)selectDemo();return np;
}
static void play(void){
 FILE *f=fopen("studio/out/video.rgb","rb");if(!f)return;
 fseek(f,0,SEEK_END);int n=ftell(f)/57600-16;fclose(f);
 if(n<=0||n>3584)return;
 int v=(n+16)*57600,a=44+n*3200;
 video=malloc(v);wav=malloc(a);
 if(!video||!wav||readbuf("studio/out/video.rgb",video,v)!=v||readbuf("studio/out/loop.wav",wav,a)!=a){stop();strcpy(status,"Preview cache unavailable");return;}
 if(!sound||!sound((char*)wav,NULL,15))strcpy(status,"Video only   /   audio device unavailable");
 frames=n;start=GetTickCount();
}
static int is_game(void){
 char path[200];sprintf(path,"%s/game.json",folder());
 return GetFileAttributesA(path)!=INVALID_FILE_ATTRIBUTES;
}
static void game_window(int testing){
 char cmd[320];
 sprintf(cmd,"native\\DB32-Player.exe %s/cart.db32 %s",folder(),testing?"--test-game":"--live");
 STARTUPINFOA si={0};si.cb=sizeof si;PROCESS_INFORMATION p;
 if(!CreateProcessA("native\\DB32-Player.exe",cmd,NULL,NULL,0,0,NULL,NULL,&si,&p)){
  strcpy(status,"Could not launch native/DB32-Player.exe");return;
 }
 CloseHandle(p.hThread);CloseHandle(p.hProcess);
 strcpy(status,"Live game   /   Enter to start    Arrows to steer    P pause    Esc exit");
}
static void launch(char *mode){
 if(job||!save())return;
 stop();
 char cmd[240],*name=project[pi];
 if(!strcmp(mode,"play")&&is_game()){game_window(0);return;}
 if(!strcmp(mode,"new")||!strcmp(mode,"game")){
 int i=1;do{sprintf(created,!strcmp(mode,"game")?"game%d":"sketch%d",i++);sprintf(cmd,"minic/demos/%s",created);}while(GetFileAttributesA(cmd)!=INVALID_FILE_ATTRIBUTES);
 name=created;
 }
 strcpy(action,mode);sprintf(cmd,"node.exe studio/work.mjs %s %s",mode,name);
 STARTUPINFOA si={0};si.cb=sizeof si;PROCESS_INFORMATION p;
 DeleteFileA("studio/out/status.txt");
 if(!CreateProcessA(NULL,cmd,NULL,NULL,0,CREATE_NO_WINDOW,NULL,NULL,&si,&p)){strcpy(status,"Node.js is required on PATH");return;}
 CloseHandle(p.hThread);job=p.hProcess;strcpy(status,"Starting...");
}
static void poll(void){
 if(!job)return;
 DWORD done=WaitForSingleObject(job,0),code;
 int n=readbuf("studio/out/status.txt",status,sizeof status-1);
 if(n>0){status[n]=0;status[strcspn(status,"\r\n")]=0;}
 if(done!=WAIT_OBJECT_0){
  if(!strncmp(status,"Rendering ",10)){
   WIN32_FILE_ATTRIBUTE_DATA a;
   if(GetFileAttributesExA("studio/out/video.rgb",GetFileExInfoStandard,&a)){
    int total=atoi(status+10),current=a.nFileSizeLow/57600;
    if(current<=total)sprintf(status,"Rendering   /   %d of %d frames",current,total);
   }
  }
  return;
 }
 GetExitCodeProcess(job,&code);CloseHandle(job);job=NULL;
 if(code){if(n<=0)strcpy(status,"Job failed. Check Node.js and project files.");return;}
 if(!strcmp(action,"new")||!strcmp(action,"game"))scan(created);
 else if(!strcmp(action,"play"))play();
 else still();
}
static void draw(int w,int h){
 poll();
 if(frames){index=(int)(((unsigned long long)(GetTickCount()-start)*60/1000)%frames);picture(video+(16+index)*57600);}
 int side=(w-80)*.41f;if(side>560)side=560;if(side>(h-340)*4/3)side=(h-340)*4/3;
 side=side/4*4;
 cui_set_viewport(ui,w,h,1);cui_begin_frame(ui,.016f);
 cui_column(ui,.width=CUI_FILL,.height=CUI_FILL,.pad=22,.gap=14){
  cui_row(ui,.gap=12,.width=CUI_FILL){
   cui_heading(ui,"DB32   /   Studio",2);
   cui_spacer(ui);
   if(cui_select(ui,"demo",(const char**)project,np,&pi,.width=CUI_PX(170),.disabled=dirty>0||job!=NULL)){selectDemo();strcpy(status,"Ready");}
   if(cui_button(ui,"New",.disabled=dirty>0||job!=NULL||np>=100))launch("new");
   if(cui_button(ui,"+ Game",.disabled=dirty>0||job!=NULL||np>=100))launch("game");
   if(cui_button(ui,"Build",.disabled=job!=NULL))launch("build");
   if(cui_button(ui,"Verify",.disabled=job!=NULL))launch("verify");
   if(cui_button(ui,frames?"Stop":is_game()?"Run game":"Play",.variant=CUI_BUTTON_PRIMARY,.disabled=job!=NULL||dirty>0||bytes<=0||bytes>4096)){if(frames){stop();strcpy(status,"Stopped");}else launch("play");}
  }
  cui_separator(ui);
  cui_row(ui,.width=CUI_FILL,.height=CUI_FILL,.gap=22){
   cui_column(ui,.width=CUI_FILL,.height=CUI_FILL,.gap=10){
    cui_row(ui,.width=CUI_FILL,.gap=10){
     if(cui_select(ui,project[pi],(const char**)file,nf,&fi,.width=CUI_PX(160),.disabled=dirty>0||job!=NULL))load();
     cui_secondary(ui,dirty>0?"Modified":"MiniC");
     cui_spacer(ui);
     if(cui_button(ui,"Save",.disabled=dirty<=0))save();
    }
    cui_code_editor_result ed=cui_code_editor(ui,path,src,sizeof src,.lang="c",.height=h-210,.size=14,.read_only=job!=NULL||dirty<0);
    if(ed.changed)dirty=1;
   }
   cui_column(ui,.width=CUI_PX(side),.gap=14){
    cui_row(ui,.width=CUI_FILL){cui_heading(ui,"Monitor",3);cui_spacer(ui);cui_secondary(ui,gpu?"WebGPU":"Software");}
    cui_image(ui,tex,.width=CUI_PX(side),.height=CUI_PX(side*3/4));
    cui_row(ui,.width=CUI_FILL){cui_secondary(ui,"160 x 120   /   60 Hz");cui_spacer(ui);cui_textf(ui,"Frame %04d",index);}
    cui_separator(ui);
    cui_row(ui,.width=CUI_FILL){cui_label(ui,"Cartridge");cui_spacer(ui);cui_textf(ui,"%d / 4096 B",bytes>0?bytes:0);}
    cui_progress(ui,bytes>0?bytes/4096.f:0);
    cui_secondary(ui,is_game()?"Live input    /    Keyboard + mouse    /    F5":"C VM    /    DB32    /    48 kHz stereo");
   }
  }
  cui_separator(ui);
  cui_row(ui,.width=CUI_FILL,.gap=18){cui_label(ui,job?"WORKING":"OUTPUT");cui_textf(ui,"%.100s",status);}
 }
 cui_end_frame(ui);
 canvas=realloc(canvas,w*h*4);if(!canvas)exit(1);
 cui_sw_render(sw,cui_get_draw_data(ui),canvas,w,h,w*4,CUI_SW_BGRA);
}
static void put(void *u,const char *text){
 if(!OpenClipboard(window))return;
 HGLOBAL b=GlobalAlloc(GMEM_MOVEABLE,strlen(text)+1);
 if(b){strcpy(GlobalLock(b),text);GlobalUnlock(b);EmptyClipboard();if(!SetClipboardData(CF_TEXT,b))GlobalFree(b);}
 CloseClipboard();
}
static const char *get(void *u){
 static char copy[262144];copy[0]=0;
 if(OpenClipboard(window)){HANDLE b=GetClipboardData(CF_TEXT);if(b){char *s=GlobalLock(b);if(s)lstrcpynA(copy,s,sizeof copy);GlobalUnlock(b);}CloseClipboard();}
 return copy;
}
static LRESULT CALLBACK proc(HWND hwnd,UINT msg,WPARAM k,LPARAM l){
 if(ui)switch(msg){
 case WM_GETMINMAXINFO:((MINMAXINFO*)l)->ptMinTrackSize.x=980;((MINMAXINFO*)l)->ptMinTrackSize.y=720;return 0;
 case WM_CLOSE:
 if(job){strcpy(status,"Please wait for the current job to finish");return 0;}
 if(dirty>0&&MessageBoxA(hwnd,"Discard unsaved changes?","DB32",MB_YESNO)!=IDYES)return 0;
 PostQuitMessage(0);return 0;
 case WM_MOUSEMOVE:cui_input_mouse_move(ui,(short)LOWORD(l),(short)HIWORD(l));return 0;
 case WM_LBUTTONDOWN:SetCapture(hwnd);cui_input_mouse_button(ui,CUI_MOUSE_LEFT,1);return 0;
 case WM_LBUTTONUP:ReleaseCapture();cui_input_mouse_button(ui,CUI_MOUSE_LEFT,0);return 0;
 case WM_MOUSEWHEEL:cui_input_scroll(ui,0,(short)HIWORD(k)/120.f*3);return 0;
 case WM_SETFOCUS:case WM_KILLFOCUS:cui_input_focus(ui,msg==WM_SETFOCUS);break;
 case WM_CHAR:if(k>=32&&k<127){char s[2]={k,0};cui_input_text(ui,s);}return 0;
 case WM_KEYDOWN:case WM_KEYUP:{
 int mods=(GetKeyState(VK_CONTROL)<0?CUI_MOD_CTRL:0)|(GetKeyState(VK_SHIFT)<0?CUI_MOD_SHIFT:0);
 int key=0;
 if(k==VK_F5&&msg==WM_KEYDOWN&&!(l&(1L<<30))&&!job&&!dirty&&bytes>0&&bytes<=4096){launch("play");return 0;}
 if(k=='S'&&(mods&CUI_MOD_CTRL)&&msg==WM_KEYDOWN){save();return 0;}
 if(k>='A'&&k<='Z')key=CUI_KEY_A+k-'A';
 if(k>='0'&&k<='9')key=CUI_KEY_0+k-'0';
 switch(k){
 case VK_BACK:key=CUI_KEY_BACKSPACE;break;case VK_DELETE:key=CUI_KEY_DELETE;break;
 case VK_RETURN:key=CUI_KEY_ENTER;break;case VK_TAB:key=CUI_KEY_TAB;break;
 case VK_ESCAPE:key=CUI_KEY_ESCAPE;break;case VK_SPACE:key=CUI_KEY_SPACE;break;
 case VK_LEFT:key=CUI_KEY_LEFT;break;case VK_RIGHT:key=CUI_KEY_RIGHT;break;
 case VK_UP:key=CUI_KEY_UP;break;case VK_DOWN:key=CUI_KEY_DOWN;break;
 case VK_HOME:key=CUI_KEY_HOME;break;case VK_END:key=CUI_KEY_END;break;
 case VK_PRIOR:key=CUI_KEY_PAGE_UP;break;case VK_NEXT:key=CUI_KEY_PAGE_DOWN;break;
 }
 if(key)cui_input_key(ui,key,msg==WM_KEYDOWN,mods);return 0;
 }}
 return DefWindowProcA(hwnd,msg,k,l);
}
int WINAPI WinMain(HINSTANCE inst,HINSTANCE prev,LPSTR args,int show){
 char root[MAX_PATH];GetModuleFileNameA(NULL,root,sizeof root);*strrchr(root,'\\')=0;SetCurrentDirectoryA(root);
 CreateDirectoryA("studio/out",NULL);
 int test=strstr(args,"--test")!=NULL;
 sw=cui_sw_create();cui_ctx_desc desc={0};desc.renderer=cui_sw_iface(sw);desc.theme=CUI_THEME_DARK;desc.accent=CUI_ACCENT_VIOLET;
 ui=cui_create(&desc);cui_platform_iface pf={0};pf.set_clipboard=put;pf.get_clipboard=get;cui_set_platform(ui,&pf);
 tex=cui_image_create(ui,160,120,rgba);
 if(!scan("flux"))return 2;
 if(is_game())strcpy(status,"Enter to start    /    Arrows or drag to steer    /    Space boost    /    R reset");
 WNDCLASSA wc={0};wc.hInstance=inst;wc.lpfnWndProc=proc;wc.hCursor=LoadCursor(NULL,IDC_ARROW);wc.lpszClassName="DB32Studio";RegisterClassA(&wc);
 window=CreateWindowA(wc.lpszClassName,"DB32 Studio",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,1216,839,NULL,NULL,inst,NULL);
 if(!window)return 3;
 sound=(void*)GetProcAddress(LoadLibraryA("winmm.dll"),"PlaySoundA");
 if(!strstr(args,"--software"))gpu=gpu_open(window);
 if(!test)ShowWindow(window,show);
 if(strstr(args,"--test-game"))game_window(1);
 if(strstr(args,"--test-play")){scan("lumen");launch("play");}
 MSG msg;int count=0;
 for(;;){
  DWORD tick=GetTickCount();
  while(PeekMessageA(&msg,NULL,0,0,PM_REMOVE)){if(msg.message==WM_QUIT)goto end;TranslateMessage(&msg);DispatchMessageA(&msg);}
  RECT r;GetClientRect(window,&r);int w=test?1200:r.right,h=test?800:r.bottom;
  if(!w||!h){Sleep(40);continue;}
  draw(w,h);
  if(gpu&&!gpu_blit(canvas,w,h))gpu=0;
  if(!gpu){
   BITMAPINFO b={0};b.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);b.bmiHeader.biWidth=w;b.bmiHeader.biHeight=-h;b.bmiHeader.biPlanes=1;b.bmiHeader.biBitCount=32;
   HDC dc=GetDC(window);StretchDIBits(dc,0,0,w,h,0,0,w,h,canvas,&b,DIB_RGB_COLORS,SRCCOPY);ReleaseDC(window,dc);
  }
  if(test&&!job&&++count==4){
   FILE *f=fopen("studio/out/ui.bgra","wb");fwrite(canvas,4,w*h,f);fclose(f);
   f=fopen("studio/out/backend.txt","w");fprintf(f,"%s %s %d",gpu?"WebGPU":"GDI",path,bytes);fprintf(f," frames=%d %s",frames,status);fclose(f);break;
  }
  int wait=(frames?16:30)-(int)(GetTickCount()-tick);if(wait>0)Sleep(wait);
 }
 end:stop();gpu_close();DestroyWindow(window);cui_destroy(ui);cui_sw_destroy(sw);free(canvas);return 0;
}
