#include "../core/internal.h"
typedef struct{H client,capture;int rate,channels,bits,block,kind;U acc,head,tail;short queue[192000*2];} Audio;
static Audio aus[2];int audioActive,actualAudio;
static const GUID CLS_MM={0xbcde0395,0xe52f,0x467c,{0x8e,0x3d,0xc4,0x57,0x92,0x91,0x69,0x2e}};
static const GUID IID_MM={0xa95664d2,0x9614,0x4f35,{0xa7,0x46,0xde,0x8d,0xb6,0x36,0x17,0xe6}};
static const GUID IID_AC={0x1cb9ad4c,0xdbfa,0x4c32,{0xb1,0x78,0xc2,0xf5,0x68,0xa7,0x03,0xb2}};
static const GUID IID_ACC={0xc8adbd64,0xe71e,0x48a0,{0xa4,0xde,0x18,0x5c,0x39,0x5c,0xd3,0x17}};
#define VT(h,n,type) ((type)((*(H**)(h))[n]))
typedef U(API *Rel)(H);
typedef I(API *HR0)(H);
static void rel(H h){if(h)VT(h,2,Rel)(h);}
static U rd16(const unsigned char*p){return p[0]|((U)p[1]<<8);}
static U rd32(const unsigned char*p){return rd16(p)|(rd16(p+2)<<16);}
static void audioClose(Audio*a){if(a->client)VT(a->client,11,HR0)(a->client);rel(a->capture);rel(a->client);a->capture=a->client=0;a->head=a->tail=a->acc=0;}
static int audioOpen(Audio*a,int flow){
 H en=0,dev=0,client=0,cap=0;unsigned char *fmt=0;int ok=0;
 typedef I(API *Endpoint)(H,I,I,H*);
 typedef I(API *Activate)(H,const GUID*,U,H,H*);
 typedef I(API *GetFmt)(H,unsigned char**);
 typedef I(API *Init)(H,I,U,L,L,const void*,const GUID*);
 typedef I(API *Service)(H,const GUID*,H*);
 if(CoCreateInstance(&CLS_MM,0,1,&IID_MM,&en)<0||!en)goto done;
 if(VT(en,4,Endpoint)(en,flow,0,&dev)<0||!dev)goto done;
 if(VT(dev,3,Activate)(dev,&IID_AC,23,0,&client)<0||!client)goto done;
 if(VT(client,8,GetFmt)(client,&fmt)<0||!fmt)goto done;
 U tag=rd16(fmt);a->channels=rd16(fmt+2);a->rate=rd32(fmt+4);a->block=rd16(fmt+12);a->bits=rd16(fmt+14);
 if(tag==0xfffe&&rd16(fmt+16)>=22)tag=rd32(fmt+24);
 a->kind=tag;if((tag!=1&&tag!=3)||a->channels<1||a->channels>32||a->rate<8000||a->rate>192000||(a->bits!=16&&a->bits!=24&&a->bits!=32)||(tag==3&&a->bits!=32)||a->block<a->channels*(a->bits/8))goto done;
 if(VT(client,3,Init)(client,0,flow==0?0x00020000:0,2000000,0,fmt,0)<0)goto done;
 if(VT(client,14,Service)(client,&IID_ACC,&cap)<0||!cap)goto done;
 if(VT(client,10,HR0)(client)<0)goto done;
 a->client=client;a->capture=cap;client=cap=0;a->head=a->tail=a->acc=0;ok=1;
 done:if(fmt)CoTaskMemFree(fmt);rel(cap);rel(client);rel(dev);rel(en);return ok;
}
static int startAudio(int mode){audioActive=0;actualAudio=0;audioClose(&aus[0]);audioClose(&aus[1]);if(mode==0)return 1;
 if((mode&1)&&!audioOpen(&aus[0],0))return 0;
 if((mode&2)&&!audioOpen(&aus[1],1)){audioClose(&aus[0]);return 0;}
 actualAudio=mode;audioActive=1;return 1;
}
static int clamp16(int n){return max(-32768,min(32767,n));}
static int pcm(Audio*a,const unsigned char*p){if(a->kind==3){union{U u;float f;}v;v.u=rd32(p);if(!(v.f==v.f))return 0;if(v.f>=1)return 32767;if(v.f<=-1)return -32768;return (int)(v.f*32767);}
 if(a->bits==16)return (short)rd16(p);if(a->bits==24){I v=p[0]|(p[1]<<8)|(p[2]<<16);if(v&0x800000)v|=0xff000000;return v>>8;}return ((I)rd32(p))>>16;}
static void queueAudio(Audio*a,int l,int r){const U cap=192000;if(a->head-a->tail>=cap)a->tail++;U i=(a->head%cap)*2;a->queue[i]=(short)l;a->queue[i+1]=(short)r;a->head++;}
static void drainAudio(Audio*a){if(!a->capture)return;
 typedef I(API *Next)(H,U*);typedef I(API *Buffer)(H,unsigned char**,U*,U*,Q*,Q*);typedef I(API *Done)(H,U);
 for(int t=0;t<32;t++){U packet=0;if(VT(a->capture,5,Next)(a->capture,&packet)<0||!packet)break;unsigned char *data=0;U frames=0,flags=0;
 if(VT(a->capture,3,Buffer)(a->capture,&data,&frames,&flags,0,0)<0)break;
 for(U i=0;i<frames;i++){int l=0,r=0;if(!(flags&2)&&data){const unsigned char*p=data+(Q)i*a->block;l=pcm(a,p);r=a->channels>1?pcm(a,p+a->bits/8):l;}
 a->acc+=48000;while(a->acc>=(U)a->rate){queueAudio(a,l,r);a->acc-=a->rate;}}
 VT(a->capture,4,Done)(a->capture,frames);}
}
static int pullAudio(Audio*a,int ch){if(!a->capture||a->tail==a->head)return 0;return a->queue[(a->tail%192000)*2+ch];}
static void popAudio(Audio*a){if(a->tail<a->head)a->tail++;}
static void endAudio(void){audioClose(&aus[0]);audioClose(&aus[1]);audioActive=0;}

static U hudSeconds,hudFPS,hudFrames,recordFPSLast;static Q hudLastTime;static int hudStopHover;

API L hudproc(H h,U msg,Q wp,L lp){switch(msg){
 case 0x14:return 1;
 case 0x0f:{PS ps;H dc=BeginPaint(h,&ps);R r;GetClientRect(h,&r);H mem=CreateCompatibleDC(dc),b=CreateCompatibleBitmap(dc,r.r,r.b),o=SelectObject(mem,b);fill(mem,r,RGB(25,28,34));
 fill(mem,rect(14,16,9,9),RGB(249,83,97));text(mem,rect(30,4,50,32),T("REC"),15,600,RGB(249,83,97),0x24);
 W t[80];t[0]=0;num(t,hudSeconds/3600,2);cat(t,T(":"),80);num(t,hudSeconds/60%60,2);cat(t,T(":"),80);num(t,hudSeconds%60,2);cat(t,T("  ·  "),80);num(t,hudFPS,1);cat(t,T(" FPS"),80);text(mem,rect(78,4,190,32),t,14,400,RGB(240,244,247),0x24);
 roundbox(mem,rect(r.r-72,6,64,28),RGB(169,49,63),RGB(205,71,81),6);text(mem,rect(r.r-72,6,64,28),tr(151),13,400,RGB(255,255,255),0x25);BitBlt(dc,0,0,r.r,r.b,mem,0,0,0xCC0020);SelectObject(mem,o);DeleteObject(b);DeleteDC(mem);EndPaint(h,&ps);return 0;}
 case 0x201:{R r;GetClientRect(h,&r);int x=(short)(lp&65535);if(x>=r.r-80)recordstop();return 0;}
 case 0x10:recordstop();return 0;
 }return DefWindowProcW(h,msg,wp,lp);}
static void showHUD(R r){R bounds=monitors[mon].bounds;int w=330,h=40,x=bounds.r-w-16,y=bounds.t+16;
 for(int j=0;j<nm;j++)if(j!=mon){bounds=monitors[j].bounds;x=bounds.r-w-16;y=bounds.t+16;break;}
 hud=CreateWindowExW(0x08000088,T("MonitorSnapHUD"),T("MonitorSnap REC"),0x80000000,x,y,w,h,0,0,inst,0);
 if(hud){SetWindowDisplayAffinity(hud,0x11);SetWindowPos(hud,(H)(Q)-1,x,y,w,h,0x10);ShowWindow(hud,4);UpdateWindow(hud);}hudSeconds=hudFPS=hudFrames=0;hudLastTime=0;
}

/* Bounded local MJPEG AVI with optional interleaved PCM audio. */
#define FCC(a,b,c,d) ((U)(a)|((U)(b)<<8)|((U)(c)<<16)|((U)(d)<<24))
static H videoFile; static U videoPos,videoFrames,videoBytes,videoMax,moviType,moviSize,avihCount,strhCount,avihRate,avihBuffer,strhBuffer,avihTime,strhScale,strhRate,lastGood;
static struct{U id,flags,offset,size;} videoIndex[240000];static U indexN,audioLength,audioCount;static H recDC,recMem,recBitmap;static short audioChunk[4800*2];
static R recordBounds;static int videoW,videoH,videoFPS;
static Q recordStarted;

int wr(const void *p,U n){U out=0;if(!WriteFile(videoFile,p,n,&out,0)||out!=n)return 0;videoPos+=n;return 1;}
static int word(U n){return wr(&n,4);}
static int patch(U pos,U v){Q at=0;U n=0;if(!SetFilePointerEx(videoFile,pos,&at,0)||!WriteFile(videoFile,&v,4,&n,0)||n!=4)return 0;return SetFilePointerEx(videoFile,videoPos,&at,0);}
static int aviheader(void){
 U h[14]={0},sh[14]={0},fmt[10]={0};
 if(!word(FCC('R','I','F','F'))||!word(0)||!word(FCC('A','V','I',' '))||!word(FCC('L','I','S','T'))||!word(actualAudio?292:192)||!word(FCC('h','d','r','l')))return 0;
 if(!word(FCC('a','v','i','h'))||!word(56))return 0;
 h[0]=1000000/videoFPS;h[3]=0x10;h[6]=actualAudio?2:1;h[8]=videoW;h[9]=videoH;
 avihTime=videoPos;avihRate=videoPos+4;avihCount=videoPos+16;avihBuffer=videoPos+28;
 if(!wr(h,56)||!word(FCC('L','I','S','T'))||!word(116)||!word(FCC('s','t','r','l'))||!word(FCC('s','t','r','h'))||!word(56))return 0;
 sh[0]=FCC('v','i','d','s');sh[1]=FCC('M','J','P','G');sh[5]=1;sh[6]=videoFPS;sh[10]=0xffffffff;sh[13]=(U)videoW|((U)videoH<<16);strhScale=videoPos+20;strhRate=videoPos+24;strhCount=videoPos+32;strhBuffer=videoPos+36;
 if(!wr(sh,56)||!word(FCC('s','t','r','f'))||!word(40))return 0;
 fmt[0]=40;fmt[1]=videoW;fmt[2]=videoH;fmt[3]=0x00180001;fmt[4]=FCC('M','J','P','G');fmt[5]=videoW*videoH*3;
 if(!wr(fmt,40))return 0;
 if(actualAudio){U ash[14]={0},af[4]={0};if(!word(FCC('L','I','S','T'))||!word(92)||!word(FCC('s','t','r','l'))||!word(FCC('s','t','r','h'))||!word(56))return 0;
 ash[0]=FCC('a','u','d','s');ash[5]=4;ash[6]=192000;ash[9]=19200;ash[10]=0xffffffff;ash[11]=4;audioLength=videoPos+32;
 af[0]=0x00020001;af[1]=48000;af[2]=192000;af[3]=0x00100004;
 if(!wr(ash,56)||!word(FCC('s','t','r','f'))||!word(16)||!wr(af,16))return 0;}
 if(!word(FCC('L','I','S','T')))return 0;
 moviSize=videoPos;if(!word(0))return 0;moviType=videoPos;return word(FCC('m','o','v','i'));
}
static int addChunk(U id,U flags,const void* data,U n){unsigned char pad=0;U offset=videoPos-moviType;if(indexN>=240000||videoPos+n+16>1800000000)return 0;
 if(!word(id)||!word(n)||!wr(data,n)||((n&1)&&!wr(&pad,1)))return 0;
 videoIndex[indexN].id=id;videoIndex[indexN].flags=flags;videoIndex[indexN].offset=offset;videoIndex[indexN].size=n;indexN++;lastGood=videoPos;return 1;}
static int writeAudio(Q elapsed){if(!actualAudio)return 1;drainAudio(&aus[0]);drainAudio(&aus[1]);Q want=elapsed*48;if(want>86400000ULL)want=86400000ULL;
 if(want<=audioCount)return 1;
 U n=(U)(want-audioCount);while(n){U batch=min(4800,n);for(U i=0;i<batch;i++){
 for(int ch=0;ch<2;ch++){int l=(audioMode&1)?pullAudio(&aus[0],ch):0,r=(audioMode&2)?pullAudio(&aus[1],ch):0;audioChunk[i*2+ch]=(short)clamp16(l+r);}
 popAudio(&aus[0]);popAudio(&aus[1]);}
 if(!addChunk(FCC('0','1','w','b'),0,audioChunk,batch*4))return 0;audioCount+=batch;n-=batch;}
 return 1;}
static void freeRecDC(void){if(recBitmap)DeleteObject(recBitmap);if(recMem)DeleteDC(recMem);if(recDC)ReleaseDC(0,recDC);recDC=recMem=recBitmap=recPreview=0;previewReady=0;}
static int recordframe(void){
 H img=0,stream=0,global=0;H old=0;int ok=0;
 if(!recDC||!recMem||!recBitmap)return 0;
 old=SelectObject(recMem,recBitmap);SetStretchBltMode(recMem,3);
 /* SRCCOPY without CAPTUREBLT: avoid layered capture path that can cause cursor blink. */
 if(!StretchBlt(recMem,0,0,videoW,videoH,recDC,recordBounds.l,recordBounds.t,recordBounds.r-recordBounds.l,recordBounds.b-recordBounds.t,0x00CC0020))goto done;
 SelectObject(recMem,old);old=0;
 if(GdipCreateBitmapFromHBITMAP(recBitmap,0,&img)||CreateStreamOnHGlobal(0,1,&stream))goto done;
 GUID jpeg={0x557cf401,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
 if(GdipSaveImageToStream(img,stream,&jpeg,0))goto done;
 Q size=0;H *vt=*(H**)stream;typedef I(API *Seek)(H,L,U,Q*);
 if(((Seek)vt[5])(stream,0,2,&size)||!size||size>24000000||GetHGlobalFromStream(stream,&global))goto done;
 void* data=GlobalLock(global);if(!data)goto done;U n=(U)size;
 if(addChunk(FCC('0','0','d','c'),0x10,data,n)){videoFrames++;videoBytes+=n;videoMax=max(videoMax,n);previewReady=1;ok=1;}
 GlobalUnlock(global);
 done:if(stream){H *vt=*(H**)stream;typedef U(API *Release)(H);((Release)vt[2])(stream);}if(img)GdipDisposeImage(img);if(old)SelectObject(recMem,old);return ok;
}
static void recTray(int on){
 cp(ni.tip,on?tr(152):tr(153),128);
 ni.flags=2|4;ni.icon=on&&recordIcon?recordIcon:smallIcon;if(!ni.icon)ni.icon=icon;Shell_NotifyIconW(1,&ni);ni.flags=7;
}
void recordstop(void){
 if(!recording)return;recording=0;SetWindowDisplayAffinity(hwnd,0);KillTimer(hwnd,79);timeEndPeriod(1);if(hud){H h=hud;hud=0;DestroyWindow(h);}
 Q actual=GetTickCount64()-recordStarted;U elapsed=(U)max(1,(int)actual);int audioOK=writeAudio(actual);endAudio();freeRecDC();Q at=0;int clean=SetFilePointerEx(videoFile,lastGood,&at,0)&&SetEndOfFile(videoFile);videoPos=lastGood;U moviEnd=videoPos;int ok=clean&&word(FCC('i','d','x','1'))&&word(indexN*16)&&wr(videoIndex,indexN*16);
 ok=ok&&patch(4,videoPos-8)&&patch(moviSize,moviEnd-moviType)&&patch(avihCount,videoFrames)&&patch(strhCount,videoFrames)&&patch(avihRate,videoMax*videoFPS)&&patch(avihBuffer,videoMax)&&patch(strhBuffer,videoMax)&&(!actualAudio||patch(audioLength,audioCount))&&(!videoFrames||(patch(avihTime,max(1000,(U)((Q)elapsed*1000/videoFrames)))&&patch(strhScale,elapsed)&&patch(strhRate,videoFrames*1000)));
 CloseHandle(videoFile);videoFile=0;recTray(0);
 if(!videoFrames){DeleteFileW(recordPath);notify(tr(154));}
 else {if(ok){cp(lastRecord,recordPath,1024);WritePrivateProfileStringW(T("Studio"),T("LastVideo"),lastRecord,prefPath);}W result[256];cp(result,ok&&audioOK?tr(155):tr(156),256);cat(result,recordPath,256);notify(result);}
 InvalidateRect(hwnd,0,0);
}
void recordstart(R r){textEnd();
 int w=r.r-r.l,h=r.b-r.t;if(w<4||h<4){busy=0;restore();return;}
 int maxh=recQuality?1080:720,maxw=recQuality?1920:1280;videoW=w;videoH=h;
 if(videoW>maxw){videoH=max(2,(L)videoH*maxw/videoW);videoW=maxw;}
 if(videoH>maxh){videoW=max(2,(L)videoW*maxh/videoH);videoH=maxh;}
 videoW=max(2,videoW&~1);videoH=max(2,videoH&~1);videoFPS=recFPS;recordBounds=r;previewW=videoW;previewH=videoH;previewReady=0;liveSeconds=liveFPS=0;
 busy=0;if(!startAudio(audioMode)){restore();error(tr(157));return;}
 recDC=GetDC(0);recMem=CreateCompatibleDC(recDC);recBitmap=CreateCompatibleBitmap(recDC,videoW,videoH);recPreview=recBitmap;if(!recDC||!recMem||!recBitmap){endAudio();freeRecDC();restore();error(tr(158));return;}
 W name[100];filename(name,100);int n=len(name);if(n>=4){name[n-3]='a';name[n-2]='v';name[n-1]='i';}
 CreateDirectoryW(folder,0);cp(recordPath,folder,1024);cat(recordPath,T("\\"),1024);cat(recordPath,name,1024);
 videoFile=CreateFileW(recordPath,0x40000000,0,0,2,0x80,0);
 busy=0;if(videoFile==(H)(Q)-1||!videoFile){videoFile=0;endAudio();freeRecDC();restore();error(tr(159));return;}
 videoPos=videoFrames=videoBytes=videoMax=indexN=audioCount=0;
 if(!aviheader()){CloseHandle(videoFile);videoFile=0;DeleteFileW(recordPath);endAudio();freeRecDC();restore();error(tr(160));return;}
 lastGood=videoPos;recording=1;recordStarted=GetTickCount64();recTray(1);SetWindowDisplayAffinity(hwnd,0x11);showHUD(r);notify(tr(161));if(wasVisible&&nm>1){for(int j=0;j<nm;j++)if(j!=mon){R b=monitors[j].bounds,wr=rect(0,0,sc(width),sc(height));GetWindowRect(hwnd,&wr);int w=wr.r-wr.l,h=wr.b-wr.t;SetWindowPos(hwnd,0,b.l+max(0,(b.r-b.l-w)/2),b.t+max(0,(b.b-b.t-h)/2),0,0,0x15);restore();break;}}else if(!trayOK&&!hud)restore();timeBeginPeriod(1);
 if(!SetTimer(hwnd,79,max(10,1000/videoFPS),0)){recordstop();restore();}
}
void recordtick(void){
 if(!recording)return;Q now=GetTickCount64(),elapsed=now-recordStarted;
 if(indexN>=239000||videoPos>=1750000000||elapsed>=1800000){recordstop();return;}
 if(!recordframe()||!writeAudio(elapsed)){recordstop();notify(tr(162));return;}
 hudSeconds=(U)(elapsed/1000);if(!hudLastTime){hudLastTime=now;hudFrames=videoFrames;}
 if(now-hudLastTime>=500){hudFPS=(U)((Q)(videoFrames-hudFrames)*1000/(now-hudLastTime));hudFrames=videoFrames;hudLastTime=now;if(hud)InvalidateRect(hud,0,0);}liveSeconds=hudSeconds;liveFPS=hudFPS;if(IsWindowVisible(hwnd)&&!settings)InvalidateRect(hwnd,0,0);
}

