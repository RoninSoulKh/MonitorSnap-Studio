#include "../core/internal.h"
H copybmp(H src,int x,int y,int w,int h){H dc=GetDC(0),a=CreateCompatibleDC(dc),b=CreateCompatibleDC(dc),out=CreateCompatibleBitmap(dc,w,h);if(out){H oa=SelectObject(a,src),ob=SelectObject(b,out);if(!BitBlt(b,0,0,w,h,a,x,y,0xCC0020)){SelectObject(b,ob);DeleteObject(out);out=0;}else SelectObject(b,ob);SelectObject(a,oa);}DeleteDC(a);DeleteDC(b);ReleaseDC(0,dc);return out;}
H capture(R r){int w=r.r-r.l,h=r.b-r.t;H dc=GetDC(0),mem=CreateCompatibleDC(dc),b=CreateCompatibleBitmap(dc,w,h);if(b){H old=SelectObject(mem,b);int ok=BitBlt(mem,0,0,w,h,dc,r.l,r.t,0x40CC0020);SelectObject(mem,old);if(!ok){DeleteObject(b);b=0;}}DeleteDC(mem);ReleaseDC(0,dc);return b;}
static H chosenWindow;
static API I windowCandidate(H w,L param){(void)param;if(w==hwnd||w==hud||!IsWindowVisible(w)||IsIconic(w)||MonitorFromWindow(w,2)!=monitors[mon].handle)return 1;R r;if(!GetWindowRect(w,&r)||r.r-r.l<64||r.b-r.t<64||GetWindowTextLengthW(w)==0)return 1;U cloak=0;DwmGetWindowAttribute(w,14,&cloak,4);if(cloak)return 1;chosenWindow=w;return 0;}
static H targetWindow(void){H f=GetForegroundWindow();chosenWindow=0;if(f&&windowCandidate(f,0)==0)return chosenWindow;EnumWindows(windowCandidate,0);return chosenWindow;}

static void assignshot(H b,int w,int h){clearBase();clearInsert();markReset();if(shot)DeleteObject(shot);textEnd();textCount=0;textSelected=-1;clearHistory();shot=b;iw=w;ih=h;tool=0;selectMode=0;layout();InvalidateRect(hwnd,0,0);}
static void finish(H b,int w,int h){if(action==4){H img=0;if(b){if(!GdipCreateBitmapFromHBITMAP(b,0,&img))startInsert(img,w,h);else setstatus(tr(168));DeleteObject(b);}else setstatus(tr(169));busy=0;restore();return;}if(b){assignshot(b,w,h);int saved=action==2?savesnap(0):0;if(action){int ok=copyimage();notify(ok?(saved?tr(170):action==2?tr(171):tr(172)):tr(173));}else setstatus(tr(174));}else setstatus(tr(175));busy=0;if(!action||wasVisible||!trayOK)restore();}
void trigger(int a){if(busy||recording)return;clearInsert();palette=0;paletteDrag=0;textEnd();commitbrand();if(settings){settings=0;layout();}action=a;wasVisible=IsWindowVisible(hwnd);busy=1;hide();if(!SetTimer(hwnd,77,a?180:max(180,delay*1000),0)){busy=0;restore();error(tr(176));}}
void toggleRecord(void){if(recording){recordstop();return;}trigger(3);}
void doCapture(void){KillTimer(hwnd,77);R r=monitors[mon].bounds;if(mode==2){H f=targetWindow();R fr;if(!f||!GetWindowRect(f,&fr)){finish(0,0,0);notify(tr(177));return;}
 r.l=max(fr.l,r.l);r.t=max(fr.t,r.t);r.r=min(fr.r,r.r);r.b=min(fr.b,r.b);}
DwmFlush();if(action==3&&mode!=1){recordstart(r);return;}int w=r.r-r.l,h=r.b-r.t;H b=(w>0&&h>0)?capture(r):0;if(!b){finish(0,0,0);notify(tr(178));return;}if(mode==1){ovshot=b;ow=w;oh=h;ovbounds=r;ovdrag=0;if(!setupOverlay()){freeOverlay();DeleteObject(b);ovshot=0;finish(0,0,0);return;}overlay=CreateWindowExW(0x88,T("MonitorSnapRegion"),tr(179),0x80000000,r.l,r.t,w,h,0,0,inst,0);if(!overlay){freeOverlay();DeleteObject(b);ovshot=0;finish(0,0,0);return;}SetWindowPos(overlay,(H)(Q)-1,r.l,r.t,w,h,0x10);ShowWindow(overlay,5);if(style==2)SetTimer(overlay,81,80,0);SetForegroundWindow(overlay);SetFocus(overlay);UpdateWindow(overlay);}else finish(b,w,h);}
static void regionend(int ok){H res=0;R r=sorted(ovstart,ovend);r.l=max(0,r.l);r.t=max(0,r.t);r.r=min(ow,r.r);r.b=min(oh,r.b);int valid=ok&&r.r-r.l>2&&r.b-r.t>2;
 if(valid&&action!=3)res=copybmp(ovshot,r.l,r.t,r.r-r.l,r.b-r.t);
 ReleaseCapture();H h=overlay;overlay=0;KillTimer(h,81);DestroyWindow(h);freeOverlay();DeleteObject(ovshot);ovshot=0;
 if(action==3){if(valid){R bounds={ovbounds.l+r.l,ovbounds.t+r.t,ovbounds.l+r.r,ovbounds.t+r.b};DwmFlush();recordstart(bounds);}else{busy=0;setstatus(tr(185));if(wasVisible||!trayOK)restore();}return;}
 finish(res,r.r-r.l,r.b-r.t);
}
API L regionproc(H h,U msg,Q wp,L lp){P p={(short)(lp&65535),(short)((lp>>16)&65535)};switch(msg){
 case 0x14:return 1;
 case 0x0f:{PS ps;H dc=BeginPaint(h,&ps);if(ovBufferDC)paintOverlay(dc);EndPaint(h,&ps);return 0;}
 case 0x201:ovdrag=1;ovstart=ovend=p;SetCapture(h);InvalidateRect(h,0,0);return 0;
 case 0x200:if(ovdrag){ovend=p;InvalidateRect(h,0,0);}return 0;
 case 0x202:if(ovdrag){ovend=p;ovdrag=0;regionend(1);}return 0;
 case 0x113:if(wp==81&&ovdrag){phase=(phase+1)%12;InvalidateRect(h,0,0);}return 0;
 case 0x100:if(wp==27)regionend(0);return 0;
 case 0x10:regionend(0);return 0;
 }return DefWindowProcW(h,msg,wp,lp);}
