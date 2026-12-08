#define _GNU_SOURCE
#include <stdio.h>
#include <signal.h>
#include <ucontext.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>
typedef uint16_t W;typedef uint32_t U;typedef uint64_t Q;typedef void* H;
#define MS __attribute__((ms_abi))
static unsigned char *image; static int registered,shown,hotkeys,loop,created;static int iconMask,iconRead,iconSaved,iconPaintMask,windowIconMask,trayIconMask,accentMask,recordIconSeen;static int iconLines,pixel20,initialLang=0,langReads,langWrites,languageSeen,curLang,langWriteMask;
static int weq(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static W brandEdit[80],aliasA[80],aliasB[80];
static int monitorWrites,monitorReads,autoModelSeen,aliasSeen;
static void wcopy(W*d,const W*s){while((*d++=*s++));}
static int wpref(const W*s,const W*p){while(*p){if(*s++!=*p++)return 0;}return 1;}
static W* aliasSlot(const W*k){
 if(weq(k,(const W*)u"Name_2de376c85cfe123b"))return aliasA;
 if(weq(k,(const W*)u"Name_685557400ff4402b"))return aliasB;
 return 0;
}
static MS U readpref(const W*sec,const W*k,const W*def,W*out,U cap,const W*path){
 const W*value=def;
 if(weq(sec,(const W*)u"MonitorNames")){W*slot=aliasSlot(k);monitorReads++;if(!slot){fprintf(stderr,"unexpected monitor key: ");for(const W*p=k;*p;p++)fputc(*p,stderr);fputc(10,stderr);}else if(slot[0])value=slot;}
 U n=0;while(n+1<cap&&value[n]){out[n]=value[n];n++;}if(cap)out[n]=0;return n;
}
static MS U getenvMock(const W*k,W*out,U cap){const W p[]=u"C:\\Users\\Test\\AppData\\Local";memcpy(out,p,sizeof p);return sizeof(p)/2-1;}
static MS int writepref(const W*section,const W*k,const W*v,const W*path){if(weq(section,(const W*)u"MonitorNames")){W*slot=aliasSlot(k);if(!slot)return 0;monitorWrites++;if(v)wcopy(slot,v);else slot[0]=0;return 1;}if(weq(k,(const W*)u"Icon")){iconSaved=v[0]-'0';if(iconSaved<0||iconSaved>3||v[1])return 0;iconMask|=1<<iconSaved;}if(weq(k,(const W*)u"Accent")){int n=v[0]-'0';if(n<0||n>5||v[1])return 0;accentMask|=1<<n;}if(weq(k,(const W*)u"Language")){if(!weq(path,(const W*)u"C:\\Users\\Test\\AppData\\Local\\MonitorSnap\\settings.ini")||v[0]<'0'||v[0]>'3'||v[1])return 0;curLang=v[0]-'0';langWrites++;langWriteMask|=1<<curLang;}return 1;}
static int lastImage[4],newAnnotation,overlayChecks,wideClicks;static int proxyCreates,proxyDraws,originalDraws,wideChecked,clientW=1020,clientH=650;static int startupSets,startupDeletes,startupEnabled;static W startupValue[1100];static int bad,windowPicked,undos,audioSelect=2,menuChoice,insertDraws,exportMask,exportFormat,fontStyleMask,penWide,ellipseCalls,brushLines; static int paints,clips,detected,regions,frames,textPaint,livePaint,palettePaint,aaPaint;static U wheelPixels[160*160]; static MS Q(*wnd)(H,U,Q,Q),(*region)(H,U,Q,Q),(*hudcb)(H,U,Q,Q); static FILE* vf;static unsigned char *jpeg;static size_t jpegsize;
static uint32_t u32(void *p){uint32_t a;memcpy(&a,p,4);return a;}
static uint16_t u16(void *p){uint16_t a;memcpy(&a,p,2);return a;}
static uint64_t u64(void *p){uint64_t a;memcpy(&a,p,8);return a;}
static MS Q okay(void){return 1;}
static MS Q none(void){return 0;}
static MS H module(const W *s){return image;}
static MS void leave(U code){printf("ExitProcess=%u, window classes=%d, windows=%d, hotkeys=%d, shown=%d\n",code,registered,created,hotkeys,shown);printf("paint=%d clipboard=%d detector=%d region=%d frames=%d selected-monitor=%d undo=%d text=%d live=%d palette=%d smooth=%d\n",paints,clips,detected,regions,frames,windowPicked,undos,textPaint,livePaint,palettePaint,aaPaint);printf("insert=%d formats=%x styles=%x thick=%d ellipse=%d strokes=%d\n",insertDraws,exportMask,fontStyleMask,penWide,ellipseCalls,brushLines);printf("preview proxies=%d proxy paints=%d export originals=%d wide layout=%d\n",proxyCreates,proxyDraws,originalDraws,wideChecked);printf("overlay draws=%d centered click=%d\n",overlayChecks,wideClicks);printf("icon mask=%x paints=%x window=%x tray=%x saved=%d accents=%x record=%d\n",iconMask,iconPaintMask,windowIconMask,trayIconMask,iconSaved,accentMask,recordIconSeen);printf("language reads=%d writes=%d saved mask=%x rendered mask=%x final=%d\n",langReads,langWrites,langWriteMask,languageSeen,curLang);exit(code||bad||registered!=3||created!=6||hotkeys!=12||!shown||!paints||!clips||!detected||!regions||frames!=3||windowPicked!=2||undos<2||!textPaint||!livePaint||!palettePaint||!aaPaint||insertDraws<4||!proxyCreates||!proxyDraws||!originalDraws||!wideChecked||!wideClicks||overlayChecks!=6||iconRead!=1||iconMask!=15||iconSaved!=3||iconPaintMask!=15||windowIconMask!=15||trayIconMask!=15||accentMask!=63||!recordIconSeen||exportMask!=31||fontStyleMask!=7||!penWide||!ellipseCalls||!brushLines||!pixel20||!iconLines||langReads!=1||langWriteMask!=15||languageSeen!=15||startupSets!=1||startupDeletes!=1||startupEnabled);}
static MS int monitor(H h,void *r,MS int(*cb)(H,H,void*,Q),Q l){fprintf(stderr,"enum callback %p\n",cb);cb((H)123,0,0,l);return cb((H)124,0,0,l);}
static MS int info(H h,unsigned char *mi){if(u32(mi)!=104)bad=1;int off=h==(H)124?1920:0;int r[]={off,0,off+1920,1080,off,0,off+1920,1040,h==(H)123};memcpy(mi+4,r,sizeof r);W d[]={92,92,46,92,68,73,83,80,76,65,89,49,0};if(h==(H)124)d[11]=50;memcpy(mi+40,d,sizeof d);return 1;}
static MS int dev(const W *d,U i,unsigned char *p,U f){
 if(u32(p)!=840)bad=1;int secondary=d&&d[11]=='2';
 wcopy((W*)(p+68),(const W*)(secondary?u"Generic PnP Monitor":u"Generic PnP Monitor"));
 const W*id=(const W*)(f?(secondary?u"\\\\?\\DISPLAY#XYM_TEST#2":u"\\\\?\\DISPLAY#AUS_TEST#1"):(secondary?u"MONITOR\\XYM1":u"MONITOR\\AUS1"));
 wcopy((W*)(p+328),id);return 1;
}
static MS int ccdSizes(U flags,U*p,U*m){if(flags!=2)bad=1;if(initialLang==3)return 50;*p=2;*m=2;return 0;}
static void put32(unsigned char*p,U v){memcpy(p,&v,4);}
static MS int ccdPaths(U flags,U*n,unsigned char*p,U*m,void*mode,U*top){
 if(flags!=2||*n<2)bad=1;memset(p,0,144);*n=2;
 for(int i=0;i<2;i++){unsigned char*q=p+72*i;put32(q+8,2-i);put32(q+28,2-i);put32(q+60,1);put32(q+68,1);}return 0;
}
static MS int ccdInfo(unsigned char*p){
 U type=u32(p),id=u32(p+16);
 if(type==1){if(u32(p+4)!=84)bad=1;wcopy((W*)(p+20),(const W*)(id==1?u"\\\\.\\DISPLAY1":u"\\\\.\\DISPLAY2"));return 0;}
 if(type==2){if(u32(p+4)!=420)bad=1;if(id==1)wcopy((W*)(p+36),(const W*)u"ASUS XG32UCG");
 wcopy((W*)(p+164),(const W*)(id==1?u"\\\\?\\DISPLAY#AUS_TEST#1":u"\\\\?\\DISPLAY#XYM_TEST#2"));return 0;}
 return 1;
}
static MS int reg(unsigned char *p){if(u32(p)!=80)bad=1;uintptr_t fn=u64(p+8);if(fn<(uintptr_t)image||fn>(uintptr_t)image+0x20000)bad=1;if(!registered)wnd=(void*)fn;else if(registered==1)region=(void*)fn;else hudcb=(void*)fn;registered++;return 1;}
static MS H create(U x,const W*cls,const W*title,U st,int a,int b,int c,int d,H par,H m,H inst,H param){created++;if(created==1&&cls[0]!='M')bad=1;return (H)(uintptr_t)(0x100+created);}
static MS int client(H h,int *r){r[0]=r[1]=0;r[2]=clientW;r[3]=clientH;return 1;}
static MS int moveWin(H h,int x,int y,int w,int ht,int redraw){if(clientW==2560&&h==(H)0x102&&x==930&&y==719){wideChecked++;if(w!=884)bad=1;}return 1;}
static MS int dpi(H h){return 96;}
static MS int hot(H h,int id,U mod,U key){printf("RegisterHotKey id=%d modifiers=%x key=%u\n",id,mod,key);if(id<101||id>103)bad=1;
 if(hotkeys>=3&&hotkeys<6&&id!=103){if(mod!=0x4003||key!=(id==101?83:68))bad=1;}
 if(hotkeys>=9&&id==101){if(mod!=0x4000||key!=119)bad=1;}
 hotkeys++;return 1;}
static MS int show(H h,int x){if(h==(H)0x101&&x==5)shown++;return 1;}
static MS int folder(H h,int c,H t,U f,W *out){W s[]={67,58,92,80,105,99,116,117,114,101,115,0};memcpy(out,s,sizeof s);return 0;}
static MS int init(Q *token,void*in,H o){*token=1;return 0;}
static MS int update(H h){if(h==(H)0x101){paints++;wnd(h,15,0,0);}else if(h==(H)0x105){regions++;region(h,15,0,0);}else if(h==(H)0x106)hudcb(h,15,0,0);return 1;}
static void clickxy(int x,int y){wnd((H)0x101,0x201,0,x|((Q)y<<16));}
static MS int msg(void *m,H h,U a,U b){loop++;if(loop==1){
 if(!(languageSeen&(1<<initialLang)))bad=1;
 if(!weq(brandEdit,(const W*)u"ASUS")||monitorReads!=2||(initialLang!=3&&!autoModelSeen))bad=1;
 clickxy(100,325);update((H)0x101);
 if(!weq(brandEdit,(const W*)(initialLang?u"PROLOGIX":u"XYM")))bad=1;
 wcopy(brandEdit,(const W*)u"PROLOGIX");wnd((H)0x101,0x111,0x200ULL<<16,0x102);update((H)0x101);
 if(!weq(aliasB,(const W*)u"PROLOGIX")||!aliasSeen)bad=1;
 clickxy(100,325);if(!weq(brandEdit,(const W*)u"ASUS")||aliasA[0])bad=1;
 clickxy(100,325);if(!weq(brandEdit,(const W*)u"PROLOGIX"))bad=1;
 brandEdit[0]=0;wnd((H)0x101,0x111,0x200ULL<<16,0x102);
 if(!weq(brandEdit,(const W*)u"XYM")||aliasB[0])bad=1;
 wcopy(brandEdit,(const W*)u"PROLOGIX");wnd((H)0x101,0x111,0x200ULL<<16,0x102);
 if(!weq(aliasB,(const W*)u"PROLOGIX")||monitorWrites!=(initialLang?2:3))bad=1;
 clickxy(100,325);if(!weq(brandEdit,(const W*)u"ASUS"))bad=1;
 printf("Monitor detection: full model=%d aliases read=%d written=%d alias UI=%d\n",autoModelSeen,monitorReads,monitorWrites,aliasSeen);
 clickxy(980,22);clientW=2560;clientH=1392;wnd((H)0x101,5,0,2560|(1392ULL<<16));clickxy(55,175);update((H)0x101);clickxy(55,425);clickxy(1400,530);update((H)0x101);if(curLang!=1)bad=1;clickxy(initialLang%2?1400:1000,initialLang/2?578:530);if(curLang!=initialLang)bad=1;else wideClicks++;clickxy(2500,22);clientW=1020;clientH=650;wnd((H)0x101,5,0,1020|(650ULL<<16));update((H)0x101);
 clickxy(980,22);clickxy(55,425);update((H)0x101);
 for(int j=0;j<4;j++){clickxy(j%2?800:400,j/2?212:164);update((H)0x101);if(curLang!=j)bad=1;clickxy(960,22);update((H)0x101);clickxy(980,22);clickxy(55,425);update((H)0x101);}
 clickxy(initialLang%2?800:400,initialLang/2?212:164);clickxy(960,22);update((H)0x101);

 clickxy(980,22);clickxy(55,380);update((H)0x101);clickxy(450,190);update((H)0x101);clickxy(450,190);update((H)0x101);clickxy(960,22);clickxy(935,22);update((H)0x101);clickxy(55,210);update((H)0x101);clickxy(400,190);clickxy(400,150);
 clickxy(400,250);wnd((H)0x101,0x100,119,0);update((H)0x101);
 clickxy(55,250);update((H)0x101);clickxy(550,170);clickxy(55,292);update((H)0x101);clickxy(600,158);clickxy(550,255);update((H)0x101);
 clickxy(55,292);clickxy(550,180);update((H)0x101);clickxy(850,180);update((H)0x101);clickxy(350,180);update((H)0x101);for(int j=0;j<6;j++){clickxy(270+j*124,315);update((H)0x101);}for(int j=0;j<4;j++){clickxy(300+j*187,460);update((H)0x101);if(iconSaved!=j)bad=1;}clickxy(960,22);clickxy(115,100);wnd((H)0x101,0x312,101,0);wnd((H)0x101,0x113,77,0);
 region((H)0x105,0x201,0,100|(100ULL<<16));region((H)0x105,0x200,0,740|(580ULL<<16));region((H)0x105,0x113,81,0);update((H)0x105);region((H)0x105,0x202,0,740|(580ULL<<16));update((H)0x101);
 // two independent annotations and two undo operations
 clickxy(343,80);wnd((H)0x101,0x201,0,500|(300ULL<<16));wnd((H)0x101,0x202,0,600|(350ULL<<16));update((H)0x101);
 clickxy(390,80);wnd((H)0x101,0x201,0,500|(300ULL<<16));wnd((H)0x101,0x202,0,620|(380ULL<<16));update((H)0x101);clickxy(560,80);update((H)0x101);clickxy(560,80);update((H)0x101);
 // Text object, edit notification, move, resize, palette interaction.
 clickxy(450,80);clickxy(500,300);wnd((H)0x101,0x111,0x300ULL<<16,0x103);clickxy(700,480);update((H)0x101);
 clickxy(500,300);wnd((H)0x101,0x200,0,540|(320ULL<<16));wnd((H)0x101,0x202,0,540|(320ULL<<16));update((H)0x101);
 clickxy(275,595);update((H)0x101);clickxy(790,427);wnd((H)0x101,0x202,0,790|(427ULL<<16));update((H)0x101);wnd((H)0x101,0x100,27,0);
 // Test editor tools, formatting, both insertion sources and all codecs.
 clickxy(290,130);clickxy(480,320);wnd((H)0x101,0x202,0,620|(380ULL<<16));update((H)0x101);int before=pixel20;wnd((H)0x101,0x111,0x100ULL<<16,0x104);wnd((H)0x101,0x111,0x200ULL<<16,0x104);update((H)0x101);if(pixel20<=before)bad=1;clickxy(550,350);wnd((H)0x101,0x200,0,570|(360ULL<<16));wnd((H)0x101,0x202,0,570|(360ULL<<16));update((H)0x101);
 clickxy(360,130);clickxy(480,250);wnd((H)0x101,0x200,0,500|(255ULL<<16));wnd((H)0x101,0x200,0,530|(265ULL<<16));wnd((H)0x101,0x202,0,580|(277ULL<<16));update((H)0x101);
 clickxy(430,130);clickxy(600,130);wnd((H)0x101,0x202,0,600|(130ULL<<16));before=pixel20;wnd((H)0x101,0x111,0x100ULL<<16,0x104);wnd((H)0x101,0x111,0x200ULL<<16,0x104);update((H)0x101);if(pixel20<=before)bad=1;clickxy(815,130);clickxy(680,240);wnd((H)0x101,0x202,0,780|(315ULL<<16));update((H)0x101);
 clickxy(500,80);clickxy(580,130);wnd((H)0x101,0x200,0,630|(130ULL<<16));wnd((H)0x101,0x202,0,630|(130ULL<<16));clickxy(680,400);wnd((H)0x101,0x202,0,790|(465ULL<<16));update((H)0x101);wnd((H)0x101,0x111,0x100ULL<<16,0x104);wnd((H)0x101,0x111,0x200ULL<<16,0x104);update((H)0x101);
 clickxy(450,80);before=pixel20;wnd((H)0x101,0x111,0x100ULL<<16,0x104);wnd((H)0x101,0x111,0x200ULL<<16,0x104);update((H)0x101);if(pixel20<=before)bad=1;clickxy(790,130);clickxy(817,130);clickxy(845,130);clickxy(500,410);wnd((H)0x101,0x111,0x300ULL<<16,0x103);clickxy(700,130);update((H)0x101);
 menuChoice=2;clickxy(620,80);update((H)0x101);clickxy(630,360);wnd((H)0x101,0x200,0,660|(380ULL<<16));wnd((H)0x101,0x202,0,660|(380ULL<<16));update((H)0x101);clickxy(510,130);update((H)0x101);
 clickxy(55,100);menuChoice=1;clickxy(620,80);wnd((H)0x101,0x113,77,0);update((H)0x101);wnd((H)0x101,0x100,13,0);update((H)0x101);
 // Draw six types directly on a committed screenshot. Its position and size must not change.
 int savedImage[4];memcpy(savedImage,lastImage,sizeof savedImage);
 int tx[]={390,343,290,360,430,500},ty[]={80,80,130,130,130,80};
 for(int i=0;i<6;i++){
  clickxy(tx[i],ty[i]);update((H)0x101);
  int bx=savedImage[0]+savedImage[2]/4,by=savedImage[1]+savedImage[3]/4;
  int ex=bx+savedImage[2]/3,ey=by+savedImage[3]/3,prev=newAnnotation;
  clickxy(bx,by);wnd((H)0x101,0x200,0,ex|((Q)ey<<16));wnd((H)0x101,0x202,0,ex|((Q)ey<<16));update((H)0x101);
  if(memcmp(savedImage,lastImage,sizeof savedImage)||newAnnotation<=prev){fprintf(stderr,"overlay test failed tool %d (image %d,%d,%d,%d; status %d -> %d)\n",i,lastImage[0],lastImage[1],lastImage[2],lastImage[3],prev,newAnnotation);bad=1;}else overlayChecks++;
 }
 // Selection tool must still move an image when explicitly selected.
 clickxy(660,80);int bx=savedImage[0]+savedImage[2]*3/4,by=savedImage[1]+savedImage[3]*3/4;
 clickxy(bx,by);wnd((H)0x101,0x200,0,(bx+10)|((Q)(by+10)<<16));wnd((H)0x101,0x202,0,(bx+10)|((Q)(by+10)<<16));update((H)0x101);
 if(!memcmp(savedImage,lastImage,sizeof savedImage)){fprintf(stderr,"explicit selection did not move image\n");bad=1;}
 for(exportFormat=0;exportFormat<5;exportFormat++){clickxy(960,80);update((H)0x101);}
 clickxy(195,100);wnd((H)0x101,0x312,101,0);wnd((H)0x101,0x113,77,0);update((H)0x101);clickxy(55,100);clickxy(980,22);clickxy(55,340);update((H)0x101);clickxy(260+audioSelect*185,332);clickxy(960,22);
 clickxy(20,195);wnd((H)0x101,0x113,77,0);for(int i=0;i<3;i++){wnd((H)0x101,0x113,79,0);update((H)0x101);}wnd((H)0x101,0x312,103,0);update((H)0x101);
 }return 0;}
static MS int settext(H h,const W*s){if(h==(H)0x104&&s[0]=='2'&&s[1]=='0'&&!s[2])pixel20++;if(h==(H)0x102)wcopy(brandEdit,s);if(h==(H)0x102&&s[0]=='A'&&s[1]=='S'&&s[2]=='U'&&s[3]=='S')detected=1;return 1;}
static MS int gettext(H h,W*p,int n){if(h==(H)0x104){W a[]={'2','0',0};memcpy(p,a,sizeof a);return 2;}if(h==(H)0x103){W a[]={84,69,83,84,0};memcpy(p,a,sizeof a);return 4;}if(h==(H)0x102){int i=0;while(i+1<n&&brandEdit[i]){p[i]=brandEdit[i];i++;}p[i]=0;return i;}p[0]=0;return 0;}
static MS H clipboard(U f,H b){if(f==2&&b)clips++;return b;}

static int iconID(H h){uintptr_t v=(uintptr_t)h;return v>=0x1100&&v<0x1600?(int)((v-0x1000)/256)-1:-1;}
static MS H loadIconImage(H inst,const W*id,U type,int w,int h,U flags){if(type!=1||w!=h||w<16||w>256||!(flags&0x8000)||(uintptr_t)id<1||(uintptr_t)id>5)bad=1;return (H)(uintptr_t)(0x1000+(uintptr_t)id*256+w);}
static MS int drawIcon(H dc,int x,int y,H ico,int w,int h,U step,H brush,U flags){int id=iconID(ico);if(id>=0&&id<4&&w==64)iconPaintMask|=1<<id;return 1;}
static MS Q sendMock(H h,U m,Q w,Q l){if(m==0x80){int id=iconID((H)l);if(id<0||id>3)bad=1;else windowIconMask|=1<<id;}return 1;}
static MS int tray(U operation,unsigned char *p){if(u32(p)!=976)bad=1;if(operation<2&&(u32(p+20)&2)){int i=iconID((H)u64(p+32));if(i==4)recordIconSeen=1;else if(i>=0&&i<4)trayIconMask|=1<<i;else bad=1;}return 1;}
static MS int message(H h,const W*txt,const W*title,U f){fprintf(stderr,"Unexpected message box\n");bad=1;return 1;}
static MS H createfile(const W*p,U access,U share,H sec,U create,U flags,H temp){vf=fopen("smoke-video.avi","wb+");return vf;}
static MS int writefile(H f,const void*p,U n,U*out,H ov){*out=fwrite(p,1,n,(FILE*)f);return *out==n;}
static MS int seekfile(H f,int64_t pos,Q*out,U method){if(fseek((FILE*)f,pos,SEEK_SET))return 0;if(out)*out=ftell((FILE*)f);return 1;}
static MS int endfile(H f){return 1;}
static MS int closehandle(H h){if(h==vf){fclose(vf);vf=0;}return 1;}
static MS Q ticks(void){static Q tick=10000;tick+=66;return tick;}
static MS int seekstream(H h,int64_t n,U mode,Q*out){*out=jpegsize;return 0;}
static MS U release(H h){return 0;}
static void *vt[6]={0,0,release,0,0,seekstream};static void **str=vt;
static MS int makeStream(H h,int f,H*out){*out=&str;return 0;}
static MS int getglobal(H st,H*out){*out=jpeg;return 0;}
static MS H lock(H h){return h;}
static MS int bitmap(H b,H pal,H*out){*out=(void*)1;return 0;}
static MS int streamsave(H img,H st,H cls,H params){frames++;return 0;}
static MS U getpref(const W*s,const W*k,int d,const W*p){if(weq(k,(const W*)u"Icon")){iconRead++;return initialLang;}if(weq(k,(const W*)u"Language")){langReads++;return initialLang;}return d;}
static void *ev[5],*dv[4],*cv[15],*av[6];static void **eo=ev,**de=dv,**co=cv,**ac=av;
static unsigned char fmt[40];static short tone[960*2];static int packetReady=1;
static MS int ep(H e,int flow,int role,H*out){*out=&de;return 0;}
static MS int activate(H d,H iid,U ctx,H x,H*out){*out=&co;return 0;}
static MS int mixfmt(H c,void**out){memset(fmt,0,sizeof fmt);fmt[0]=1;fmt[2]=2;fmt[4]=0x80;fmt[5]=0xbb;fmt[8]=0;fmt[9]=0xee;fmt[10]=2;fmt[12]=4;fmt[14]=16;*out=fmt;return 0;}
static MS int ainit(H cb,int sh,U flags,int64_t dt,int64_t p,H fmt,H id){return 0;}
static MS int aservice(H c,H id,H*out){*out=&ac;return 0;}
static MS int next(H h,U*out){*out=packetReady?960:0;return 0;}
static MS int buff(H h,void**out,U*n,U*flags,Q*p,Q*q){for(int i=0;i<960*2;i++)tone[i]=i%32<16?1800:-1800;*out=tone;*n=960;*flags=0;return 0;}
static MS int releasePacket(H h,U n){packetReady=0;return 0;}
static MS int coCreate(H cls,H outer,U mode,H iid,H*out){ev[2]=release;ev[4]=ep;dv[2]=release;dv[3]=activate;cv[2]=release;cv[3]=ainit;cv[8]=mixfmt;cv[10]=none;cv[11]=none;cv[14]=aservice;av[2]=release;av[3]=buff;av[4]=releasePacket;av[5]=next;*out=&eo;return 0;}
static MS H fg(void){return (H)200;}
static MS H monfor(H w,U flags){return w==(H)200?(H)124:(H)123;}
static MS int enumwin(MS int(*cb)(H,int64_t),int64_t data){if(!cb((H)200,data))return 0;return cb((H)201,data);}
static MS int winrect(H w,int *r){if(w==(H)201){r[0]=10;r[1]=20;r[2]=1010;r[3]=720;windowPicked++;return 1;}if(w==(H)200){r[0]=1920;r[1]=0;r[2]=3840;r[3]=1080;return 1;}if(w==(H)0x101){r[0]=0;r[1]=0;r[2]=clientW;r[3]=clientH;return 1;}return 0;}
static MS int drawtxt(H dc,const W*t,int n,void*r,U flags){if(t&&weq(t,(const W*)u"ASUS XG32UCG"))autoModelSeen++;if(t&&wpref(t,(const W*)u"PROLOGIX · "))aliasSeen++;const W *ready[]={ (const W*)u"Ready to capture",(const W*)u"Готово до захоплення",(const W*)u"Bereit zur Aufnahme",(const W*)u"Gotowy do przechwytywania"};
const W *added[]={ (const W*)u"Object can be selected, moved and edited",(const W*)u"Об’єкт можна вибрати, перемістити та змінити",(const W*)u"Objekt kann gewählt, verschoben und bearbeitet werden",(const W*)u"Obiekt można wybrać, przesunąć i edytować"};if(t&&weq(t,added[initialLang]))newAnnotation++;
const W *undo[]={ (const W*)u"Previous action undone",(const W*)u"Попередню дію скасовано",(const W*)u"Vorherige Aktion rückgängig gemacht",(const W*)u"Cofnięto ostatnią akcję"};
for(int j=0;j<4;j++)if(t&&weq(t,ready[j]))languageSeen|=1<<j;
if(t&&weq(t,undo[initialLang]))undos++;
const W u[]={0x041f,0x043e,0x043f,0x0435,0x0440,0x0435,0x0434,0x043d,0x044e,0x0020,0x0434,0x0456,0x044e,0x0020,0x0441,0x043a,0x0430,0x0441,0x043e,0x0432,0x0430,0x043d,0x043e,0};int i=0;while(t&&t[i]&&u[i]&&t[i]==u[i])i++;if(t&&t[0]==84&&t[1]==69&&t[2]==83&&t[3]==84)textPaint++;if(t&&t[0]==0x25cf&&t[1]==32&&t[2]==82&&t[3]==69&&t[4]==67)livePaint++;return 1;}
static MS H dib(H dc,void*bmi,U mode,void**bits,H section,U off){*bits=wheelPixels;palettePaint++;return (H)0x500;}
static MS int gcreate(H dc,H*out){*out=(H)0x610;return 0;}
static MS int gpath(int mode,H*out){*out=(H)0x611;return 0;}
static MS int gbrush(U c,H*out){*out=(H)0x612;return 0;}
static MS int drawline(H g,H pen,int x,int y,int xx,int yy){iconLines++;return 0;}
static MS int gpen(U c,float w,int unit,H*out){*out=(H)0x613;return 0;}
static MS int gfill(H gfx,H brush,H path){if(gfx!=(H)0x610||brush!=(H)0x612||path!=(H)0x611)bad=1;aaPaint++;return 0;}
static MS int popup(H m,U flags,int x,int y,int reserved,H h,void*r){int choice=menuChoice;menuChoice=0;return choice;}
static MS int openFile(void*p){W path[]={ 't','e','s','t','.','p','n','g',0};memcpy((void*)u64((unsigned char*)p+48),path,sizeof path);return 1;}
static MS int saveFile(void*p){U index=exportFormat+1;memcpy((unsigned char*)p+44,&index,4);W path[]={'t','e','s','t',0};memcpy((void*)u64((unsigned char*)p+48),path,sizeof path);return 1;}
static MS U nonexisting(const W*p){return 0xffffffffU;}
static MS int loadImage(const W*p,H*out){*out=(H)0x621;return 0;}
static MS int imgdim(H h,U*out){*out=128;return 0;}
static MS int proxycreate(int w,int h,int stride,int fmt,void*scan,H*out){if(w>1280||h>1280||w<=0||h<=0||fmt!=0x26200a)bad=1;*out=(H)0x630;proxyCreates++;return 0;}
static MS int proxygraphics(H im,H*out){*out=(H)0x631;return 0;}
static MS int drawimage(H g,H im,int x,int y,int w,int h){if(w<=0||h<=0)bad=1;if(im==(H)0x630){proxyDraws++;lastImage[0]=x;lastImage[1]=y;lastImage[2]=w;lastImage[3]=h;}if(im==(H)1&&g!=(H)0x631)originalDraws++;insertDraws++;return 0;}
static MS int saveImage(H img,const W*p,void*guid,H pars){U ids[]={0x557cf406,0x557cf401,0x557cf400,0x557cf405,0x557cf402};if(exportFormat>=0&&exportFormat<5&&u32(guid)==ids[exportFormat])exportMask|=1<<exportFormat;else bad=1;return 0;}
static MS H font(int h,int w,int e,int o,int weight,U ital,U under,U strike,U cs,U op,U cl,U q,U pitch,const W* name){if(weight==700)fontStyleMask|=1;if(ital)fontStyleMask|=2;if(under)fontStyleMask|=4;return (H)0x624;}
static MS H pen(int style,int width,U color){if(width>=5)penWide++;return (H)0x625;}
static MS int ellipse(H dc,int l,int t,int r,int b){ellipseCalls++;return 1;}
static MS int stroke(H dc,int x,int y){brushLines++;return 1;}
static MS U moduleFile(H h,W*p,U n){const W path[]=u"C:\\Apps\\MonitorSnap.exe";memcpy(p,path,sizeof path);return sizeof(path)/2-1;}
static MS int keyCreate(H root,const W*k,U a,H c,U d,U e,H sec,H*out,U*dis){*out=(H)0x700;return 0;}
static MS int keyOpen(H root,const W*k,U a,U e,H*out){*out=(H)0x700;return 0;}
static MS int keySet(H key,const W*n,U z,U type,const W*data,U bytes){static const W expected[]=u"\"C:\\Apps\\MonitorSnap.exe\" --tray";if(bytes!=sizeof expected||memcmp(data,expected,bytes))bad=1;memcpy(startupValue,data,bytes);startupEnabled=1;startupSets++;return 0;}
static MS int keyQuery(H key,const W*n,U*z,U*type,void*data,U*bytes){if(!startupEnabled)return 2;*type=1;memcpy(data,startupValue,sizeof startupValue);return 0;}
static MS int keyDelete(H k,const W*n){startupEnabled=0;startupDeletes++;return 0;}
static void *resolve(const char*n){
#define CASE(x,f) if(!strcmp(n,#x))return f
CASE(LoadImageW,loadIconImage);CASE(DrawIconEx,drawIcon);CASE(SendMessageW,sendMock);CASE(GetModuleFileNameW,moduleFile);CASE(RegCreateKeyExW,keyCreate);CASE(RegOpenKeyExW,keyOpen);CASE(RegSetValueExW,keySet);CASE(RegQueryValueExW,keyQuery);CASE(RegDeleteValueW,keyDelete);CASE(RegCloseKey,none);CASE(GetCommandLineW,none);CASE(TrackPopupMenu,popup);CASE(GetOpenFileNameW,openFile);CASE(GetSaveFileNameW,saveFile);CASE(GetFileAttributesW,nonexisting);CASE(GdipLoadImageFromFile,loadImage);CASE(GdipGetImageWidth,imgdim);CASE(GdipGetImageHeight,imgdim);CASE(GdipDrawImageRectI,drawimage);CASE(GdipCreateBitmapFromScan0,proxycreate);CASE(GdipGetImageGraphicsContext,proxygraphics);CASE(MoveWindow,moveWin);CASE(GdipSetInterpolationMode,none);CASE(GdipSaveImageToFile,saveImage);CASE(CreateFontW,font);CASE(CreatePen,pen);CASE(Ellipse,ellipse);CASE(LineTo,stroke);CASE(GdipCreateFromHDC,gcreate);CASE(GdipCreatePath,gpath);CASE(GdipCreateSolidFill,gbrush);CASE(GdipCreatePen1,gpen);CASE(GdipFillPath,gfill);CASE(GdipAddPathArc,none);CASE(GdipClosePathFigure,none);CASE(GdipDeleteGraphics,none);CASE(GdipSetSmoothingMode,none);CASE(GdipDeletePath,none);CASE(GdipDeleteBrush,none);CASE(GdipDrawPath,none);CASE(GdipDrawLineI,drawline);CASE(GdipDeletePen,none);CASE(CreateDIBSection,dib);CASE(GetForegroundWindow,fg);CASE(MonitorFromWindow,monfor);CASE(EnumWindows,enumwin);CASE(IsIconic,none);CASE(GetWindowRect,winrect);CASE(DwmGetWindowAttribute,none);CASE(DrawTextW,drawtxt);CASE(CoCreateInstance,coCreate);CASE(CoTaskMemFree,none);CASE(GetKeyState,none);CASE(CreateFileW,createfile);CASE(WriteFile,writefile);CASE(SetFilePointerEx,seekfile);CASE(SetEndOfFile,endfile);CASE(CloseHandle,closehandle);CASE(GetTickCount64,ticks);CASE(CreateStreamOnHGlobal,makeStream);CASE(GetHGlobalFromStream,getglobal);CASE(GlobalLock,lock);CASE(GdipCreateBitmapFromHBITMAP,bitmap);CASE(GdipSaveImageToStream,streamsave);CASE(GetEnvironmentVariableW,getenvMock);CASE(WritePrivateProfileStringW,writepref);CASE(GetPrivateProfileIntW,getpref);CASE(GetPrivateProfileStringW,readpref);CASE(GetDisplayConfigBufferSizes,ccdSizes);CASE(QueryDisplayConfig,ccdPaths);CASE(DisplayConfigGetDeviceInfo,ccdInfo);CASE(UpdateWindow,update);CASE(SetWindowTextW,settext);CASE(GetWindowTextW,gettext);CASE(SetClipboardData,clipboard);CASE(GetModuleHandleW,module);CASE(ExitProcess,leave);CASE(GetLastError,none);CASE(EnumDisplayMonitors,monitor);CASE(GetMonitorInfoW,info);CASE(EnumDisplayDevicesW,dev);CASE(RegisterClassExW,reg);CASE(CreateWindowExW,create);CASE(GetClientRect,client);CASE(GetDpiForWindow,dpi);CASE(RegisterHotKey,hot);CASE(ShowWindow,show);CASE(SHGetFolderPathW,folder);CASE(GdiplusStartup,init);CASE(GetMessageW,msg);CASE(Shell_NotifyIconW,tray);CASE(MessageBoxW,message);return okay;
}
static void crash(int sig,siginfo_t*i,void *ctx){ucontext_t*u=ctx;fprintf(stderr,"SIGNAL %d fault=%p rip=%llx delta=%llx rsp=%llx\n",sig,i->si_addr,(unsigned long long)u->uc_mcontext.gregs[REG_RIP],(unsigned long long)(u->uc_mcontext.gregs[REG_RIP]-(uintptr_t)image),(unsigned long long)u->uc_mcontext.gregs[REG_RSP]);_Exit(128+sig);}
int main(int argc,char **argv){struct sigaction sa={.sa_sigaction=crash,.sa_flags=SA_SIGINFO};sigaction(SIGSEGV,&sa,0);sigaction(SIGILL,&sa,0);setbuf(stdout,0);if(argc>2)audioSelect=atoi(argv[2]);if(argc>3)initialLang=atoi(argv[3]);curLang=initialLang;if(initialLang)wcopy(aliasB,(const W*)u"PROLOGIX");FILE*j=fopen("test-frame.jpg","rb");if(!j)return 2;fseek(j,0,SEEK_END);jpegsize=ftell(j);rewind(j);jpeg=malloc(jpegsize);fread(jpeg,1,jpegsize,j);fclose(j);FILE*f=fopen(argv[1],"rb");if(!f)return 1;fseek(f,0,SEEK_END);size_t n=ftell(f);rewind(f);unsigned char *b=malloc(n);fread(b,1,n,f);fclose(f);unsigned char *pe=b+u32(b+60),*opt=pe+24,*sh=opt+u16(pe+20);uint32_t size=u32(opt+56);image=mmap(0,size,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);if(image==MAP_FAILED)return 2;memcpy(image,b,u32(opt+60));for(int i=0;i<u16(pe+6);i++,sh+=40){if(u32(sh+16))memcpy(image+u32(sh+12),b+u32(sh+20),u32(sh+16));}/* Apply PE64 base relocations for test mapping at a nonpreferred address. */
uint32_t rv=u32(opt+112+8*5),rs=u32(opt+116+8*5);
uint64_t delta=(uintptr_t)image-u64(opt+24);
for(uint32_t off=0;rv&&off+8<=rs;){unsigned char *blk=image+rv+off;U page=u32(blk),sz=u32(blk+4);if(sz<8||off+sz>rs)break;for(U j=8;j+2<=sz;j+=2){U x=u16(blk+j);if((x>>12)==10){Q *v=(Q*)(image+page+(x&4095));*v+=delta;}}off+=sz;}
unsigned char *id=image+u32(opt+112+8);for(;u32(id);id+=20){Q*look=(Q*)(image+u32(id)),*iat=(Q*)(image+u32(id+16));for(;*look;look++,iat++)*iat=(Q)resolve((char*)image+*look+2);}fprintf(stderr,"mapped %p, entry=%x\n",image,u32(opt+16));void(MS *entry)(void)=(void*)(image+u32(opt+16));entry();return 1;}
