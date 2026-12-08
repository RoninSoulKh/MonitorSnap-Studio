#include "../core/internal.h"
void setstatus(const W*s){cp(status,s,256);InvalidateRect(hwnd,0,0);}
void restore(void){ShowWindow(hwnd,9);SetForegroundWindow(hwnd);InvalidateRect(hwnd,0,0);}
void hide(void){ShowWindow(hwnd,0);}
void error(const W*s){setstatus(s);MessageBoxW(hwnd,s,T("MonitorSnap"),0x10);}
void readbrand(void){GetWindowTextW(edit,brand,80);}
void commitbrand(void){readbrand();monitorCommitName(&monitors[mon],brand);if(!brand[0]){cp(brand,monitors[mon].brand,80);SetWindowTextW(edit,brand);}InvalidateRect(hwnd,0,0);}
void displaybrand(void){cp(brand,monitors[mon].brand,80);SetWindowTextW(edit,brand);}
void layout(void){R r;GetClientRect(hwnd,&r);width=(r.r*96)/dpi;height=(r.b*96)/dpi;
 if(!settings)MoveWindow(edit,sc(38),sc(400),sc(181),sc(25),1);
 else if(settings==2)MoveWindow(edit,sc(settingsLeft()+30),sc(353+settingsOffset()),sc(max(100,settingsWidth()-16)),sc(27),1);
 ShowWindow(edit,!settings||settings==2?5:0);
 if(settings||recording||tool!=4)textEnd();else if(textEditing)textPosition();
 }
void notify(const W*s){setstatus(s);if(!IsWindowVisible(hwnd)){ni.flags=0x10;cp(ni.title,T("MonitorSnap"),64);cp(ni.info,s,256);ni.infoFlags=1;Shell_NotifyIconW(1,&ni);ni.flags=7;}}
void bind(void){for(int j=0;j<3;j++)UnregisterHotKey(hwnd,101+j);for(int j=0;j<3;j++)keyOK[j]=RegisterHotKey(hwnd,101+j,keyMods[j]|0x4000,keyVK[j]);hotOK=keyOK[0]&&keyOK[1];recHot=keyOK[2];InvalidateRect(hwnd,0,0);}
/* WASAPI shared-mode loopback and optional default microphone.
   Convert device mix format to 48 kHz stereo PCM and mix, locally. */
static void menu(void){H m=CreatePopupMenu();AppendMenuW(m,0,1,tr(186));AppendMenuW(m,0,2,tr(68));AppendMenuW(m,0,3,tr(187));AppendMenuW(m,0,6,recording?tr(131):tr(35));AppendMenuW(m,0,4,tr(188));AppendMenuW(m,0x800,0,0);AppendMenuW(m,0,5,tr(189));P p;GetCursorPos(&p);SetForegroundWindow(hwnd);int cmd=TrackPopupMenu(m,0x102,p.x,p.y,0,hwnd,0);DestroyMenu(m);if(cmd==1)restore();if(cmd==2)trigger(1);if(cmd==3)trigger(2);if(cmd==4){CreateDirectoryW(folder,0);ShellExecuteW(hwnd,T("open"),folder,0,0,1);}if(cmd==6)toggleRecord();if(cmd==5){quitting=1;if(recording)recordstop();DestroyWindow(hwnd);}}
static void click(P p){int x=p.x*96/dpi,y=p.y*96/dpi;int rx=252,rw=width-rx-17;
 if(palette){if(inside(paletteBox,p)){paletteChange(p,1);return;}palette=0;InvalidateRect(hwnd,0,0);}
 if(settings){
  int l=settingsLeft()+22,ww=settingsWidth(),bw=(ww-8)/3;
  if(x>=width-104&&y>=6&&y<38){cancelKeys();settings=0;layout();}
  else if(x>=28&&x<182&&y>=116&&y<116+8*42){cancelKeys();settings=1+(y-116)/42;layout();}
  else if(x>=l&&x<l+ww){
   y-=settingsOffset();
   if(settings==8&&y>=145&&y<233&&((y-145)%48)<40){int half=(ww-8)/2;int n=(y-145)/48*2+(x>=l+half+8);if(n>=0&&n<LANG_COUNT){language=n;setstatus(tr(200));SendMessageW(annotation,0x1501,0,(L)tr(202));if(!recording&&trayOK){cp(ni.tip,tr(203),128);Shell_NotifyIconW(1,&ni);}}}
   if(settings==7&&y>=174&&y<210){if(startupWrite(!autostart))autostart=startupRead();else error(tr(190));}
   if(settings==2){
    if(y>=130&&y<164)mode=min(2,(x-l)/(bw+4));
    if(y>=214&&y<248){int n=min(2,(x-l)/(bw+4));delay=n==0?0:n==1?2:5;}
    if(y>=298&&y<332)footer=!footer;
    if(y>=415&&y<449){CreateDirectoryW(folder,0);ShellExecuteW(hwnd,T("open"),folder,0,0,1);}
   }
   if(settings==3){if(y>=134&&y<166){cancelKeys();setPreset(0);}else if(y>=174&&y<206){cancelKeys();setPreset(1);}else if(y>=238&&y<274)beginKeys(0);else if(y>=286&&y<322)beginKeys(1);else if(y>=334&&y<370)beginKeys(2);}
   if(settings==4){
    if(y>=123&&y<152)style=(x-l)>=(ww-8)/2+8?1:0;
    if(y>=155&&y<184)style=(x-l)>=(ww-8)/2+8?3:2;
    if(y>=195&&y<222)thickness=min(2,(x-l)/(bw+4))+1;
    if(y>=229&&y<257)dimSelection=!dimSelection;
    if(y>=293&&y<322)fillMode=min(3,(x-l)/((ww-12)/4+4));
    if(y>=329&&y<359)chooseCustom();
    if(y>=365&&y<392&&x>=l+ww-85)fillOpacity=max(0,min(100,fillOpacity+(x>=l+ww-41?10:-10)));
 if(y>=400&&y<428)tileMode=x>=l+(ww-8)/2+8;
 if(y>=434&&y<461){int sizes[]={128,256,512,1024,2048};tileSize=sizes[min(4,(x-l)/((ww-16)/5+4))];}
   }
   if(settings==5){
    if(y>=124&&y<240){theme=min(2,(x-l)/(bw+4));settheme();}
    int aw=(ww-25)/6;if(y>=293&&y<357&&((x-l)%(aw+5))<aw){accent=min(5,(x-l)/(aw+5));settheme();}
    int cw=(ww-18)/4;if(y>=416&&y<532&&((x-l)%(cw+6))<cw){iconChoice=min(3,(x-l)/(cw+6));updateBrand();}
   }
   if(settings==6){
    if(!recording&&y>=153&&y<183)recQuality=(x-l)>=(ww+8)/2;
    if(!recording&&y>=219&&y<280){int v=min(2,(x-l)/(bw+4))+(y>=251?3:0);int fs[]={10,15,20,30,45,60};recFPS=fs[v];}
    if(!recording&&y>=317&&y<353)audioMode=min(3,(x-l)/((ww-12)/4+4));
    if(y>=392&&y<424){CreateDirectoryW(folder,0);ShellExecuteW(hwnd,T("open"),folder,0,0,1);}
    if(y>=434&&y<468)toggleRecord();if(y>=502&&y<529&&lastRecord[0]&&!recording)ShellExecuteW(hwnd,T("open"),lastRecord,0,0,1);
   }
  }
  saveprefs();InvalidateRect(hwnd,0,0);return;
 }
 if(y>=6&&y<38&&x>=width-99&&x<width-65){settings=1;layout();InvalidateRect(hwnd,0,0);return;}
 if(y>=6&&y<38&&x>=width-59&&x<width-21){settings=2;layout();InvalidateRect(hwnd,0,0);return;}
 if(y>=88&&y<122&&x>=16&&x<226){mode=x<94?0:x<159?1:2;saveprefs();InvalidateRect(hwnd,0,0);return;}
 if(nm>1&&!recording&&x>=16&&x<226&&y>=300&&y<349){commitbrand();mon=(mon+1)%nm;displaybrand();InvalidateRect(hwnd,0,0);return;}
 if(x>=16&&x<226&&y>=359&&y<385){footer=!footer;saveprefs();InvalidateRect(hwnd,0,0);return;}
 if(x>=147&&x<226&&y>=434&&y<463){delay=delay==0?2:delay==2?5:0;saveprefs();InvalidateRect(hwnd,0,0);return;}
 if(x>=16&&x<226&&y>=134&&y<170){trigger(0);return;}
 if(x>=16&&x<226&&y>=178&&y<212){toggleRecord();return;}if(x>=16&&x<226&&y>=219&&y<248){int flag=x<128?1:2;if(!recording||(actualAudio&flag)){audioMode^=flag;saveprefs();InvalidateRect(hwnd,0,0);}else setstatus(tr(191));return;}if(x>=16&&x<226&&y>=509&&y<537){CreateDirectoryW(folder,0);ShellExecuteW(hwnd,T("open"),folder,0,0,1);return;}
 if(!recording&&lastRecord[0]&&x>=16&&x<226&&y>=541&&y<565){ShellExecuteW(hwnd,T("open"),lastRecord,0,0,1);return;}if(recording)return;
 if(y>=61&&y<105){
  if(x>=rx+9+6*57+41&&x<rx+9+6*57+78&&shot&&!insertImage){textEnd();textSelected=markSelected=-1;tool=11;selectMode=1;setstatus(tr(192));return;}
  if(x>=rx+9+6*57+3&&x<rx+9+6*57+37&&shot){addMenu();return;}
  if(x>=rx+9&&x<rx+9+6*57){int n=(x-rx-9)/57+1;if(n==6)undoedit();else if(shot){if(insertImage){insertCommit();if(insertImage)return;}textEnd();textSelected=markSelected=-1;selectMode=0;tool=n;layout();if(tool==4)setstatus(tr(193));}InvalidateRect(hwnd,0,0);return;}
  if(x>=rx+rw-177&&x<rx+rw-96&&shot){if(insertImage){insertCommit();if(insertImage)return;}notify(copyimage()?tr(194):tr(195));return;}
  if(x>=rx+rw-90&&x<rx+rw-9&&shot){if(insertImage){insertCommit();if(insertImage)return;}savesnap(1);return;}
 }
 if(shot&&y>=113&&y<149&&x>=rx&&x<rx+rw){int a=rx+222;
 if(x>=rx+7&&x<rx+207){if(insertImage){insertCommit();if(insertImage)return;}textEnd();textSelected=markSelected=-1;int ids[]={7,8,9};int n=ids[min(2,(x-rx-7)/69)];selectMode=0;tool=n;}
 else if(tool==10){if(x>=a&&x<a+90)insertCommit();else if(x>=a+96&&x<a+179)clearInsert();}
 else if(sizeTool()){if(x>=a+64&&x<=a+219)pixelSlide(p,1);
   else if((tool==3||tool==9)&&x>=a+306&&x<a+385){sizeUndo();shapeFill=!shapeFill;markStyle();}
   else if(tool==4&&x>=a+306&&x<a+385){int f=1<<min(2,(x-a-306)/27);if(textSelected>=0){sizeUndo();texts[textSelected].flags^=f;}else fontFlags^=f;}}
 InvalidateRect(hwnd,0,0);return;}
 if(x>=rx+12&&x<rx+42&&y>=height-67&&y<=height-43){pickColor();return;}
 if(shot&&inside(view,p)){SetFocus(hwnd);if(tool==10){insertClick(p);return;}if(selectMode||tool==11||!tool){if(textHit(p)>=0){selectMode=1;markSelected=-1;tool=4;textClick(p);return;}if(markClick(p)){selectMode=1;return;}textSelected=markSelected=-1;if(selectMode)tool=11;InvalidateRect(hwnd,0,0);return;}/* A selected annotation's visible resize handles remain usable, but its body never blocks a new stroke. */if(markSelected>=0&&markSelected<markN&&marks[markSelected].kind==tool&&isMarkStyle(tool)){Mark*m=&marks[markSelected];if((nearP(p,mapPoint(m->a,view),sc(5))||nearP(p,mapPoint(m->b,view),sc(5)))&&markClick(p))return;}markSelected=-1;if(tool!=4)textSelected=-1;begin=end=p;brushN=0;if(tool==8)brushPoints[brushN++]=p;if(tool==4){textClick(p);return;}drag=1;SetCapture(hwnd);InvalidateRect(hwnd,0,0);}
}

void freePaint(void){if(paintDC){SelectObject(paintDC,paintOld);DeleteDC(paintDC);}if(paintBmp)DeleteObject(paintBmp);paintDC=paintBmp=paintOld=0;paintW=paintH=0;}
static H paintBuffer(H dc,int w,int h){if(paintDC&&paintW==w&&paintH==h)return paintDC;freePaint();paintDC=CreateCompatibleDC(dc);paintBmp=CreateCompatibleBitmap(dc,w,h);if(!paintDC||!paintBmp){freePaint();return dc;}paintOld=SelectObject(paintDC,paintBmp);paintW=w;paintH=h;return paintDC;}
API L wndproc(H h,U msg,Q wp,L lp){P p={(short)(lp&65535),(short)((lp>>16)&65535)};switch(msg){case 0x14:return 1;case 0x24:{P *a=(P*)lp;a[3].x=sc(880);a[3].y=sc(660);return 0;}
case 0x02e0:{dpi=(int)(wp&65535);R *r=(R*)lp;if(r)SetWindowPos(h,0,r->l,r->t,r->r-r->l,r->b-r->t,0x14);if(edit){H newFont=CreateFontW(-sc(13),0,0,0,400,0,0,0,1,0,0,5,0,T("Segoe UI Variable Text"));if(newFont){SendMessageW(edit,0x30,(Q)newFont,1);if(pixelEdit)SendMessageW(pixelEdit,0x30,(Q)newFont,1);if(annotation&&!textEditing)SendMessageW(annotation,0x30,(Q)newFont,1);if(uiFont)DeleteObject(uiFont);uiFont=newFont;}updateBrand();layout();}if(pixelEdit)MoveWindow(pixelEdit,sc(707),sc(120),sc(48),sc(21),1);InvalidateRect(h,0,0);return 0;}
case 0x06:if(!(wp&65535)&&listenKey>=0)cancelKeys();return DefWindowProcW(h,msg,wp,lp);
case 0x05:if(hwnd&&edit){if(wp==1&&trayOK)hide();else{layout();InvalidateRect(hwnd,0,0);}}return 0;
case 0x0f:{PS ps;H dc=BeginPaint(h,&ps);R r;GetClientRect(h,&r);if(r.r>0&&r.b>0){H mem=paintBuffer(dc,r.r,r.b);paintmain(mem);if(mem!=dc)BitBlt(dc,0,0,r.r,r.b,mem,0,0,0xCC0020);}EndPaint(h,&ps);return 0;}
case 0x203:if(!settings&&!recording&&tool==4&&inside(view,p))textDouble(p);return 0;case 0x201:textEnd();SetFocus(h);click(p);return 0;case 0x2a3:hoverAt.x=hoverAt.y=-1;mouseTracked=0;hoverTool=0;InvalidateRect(h,0,0);return 0;case 0x200:if(!mouseTracked){struct{U size,flags;H hwnd;U time;}tr={sizeof tr,2,h,0};TrackMouseEvent(&tr);mouseTracked=1;}if(pixelDragging){pixelSlide(p,0);return 0;}if(paletteDrag){paletteChange(p,0);return 0;}if(markDrag){markMove(p);return 0;}if(insertDrag){insertMove(p);return 0;}if(textDrag){textMove(p);return 0;}if(drag){end=p;if(tool==8&&brushN<4095)brushPoints[brushN++]=p;InvalidateRect(h,0,0);}else {int x=p.x*96/dpi,y=p.y*96/dpi;if(x/6!=hoverAt.x/6||y/6!=hoverAt.y/6){hoverAt.x=x;hoverAt.y=y;if(settings||x<241||y<114||y>height-77)InvalidateRect(h,0,0);}int n=(y>=61&&y<105&&x>=261&&x<603)?(x-261)/57+1:0;if(n!=hoverTool){hoverTool=n;InvalidateRect(h,0,0);}}return 0;case 0x202:if(pixelDragging){pixelSlide(p,0);pixelDragging=0;ReleaseCapture();return 0;}if(paletteDrag){paletteChange(p,0);paletteDrag=0;ReleaseCapture();saveprefs();return 0;}if(markDrag){markMove(p);markDrag=0;ReleaseCapture();return 0;}if(insertDrag){insertMove(p);insertDrag=0;ReleaseCapture();return 0;}if(textDrag){textMove(p);textDrag=0;ReleaseCapture();return 0;}if(drag){drag=0;ReleaseCapture();end=p;if(tool==8&&brushN<4096)brushPoints[brushN++]=p;annotate(begin,end);}return 0;
case 0x215:pixelDragging=0;return 0;case 0x111:if((H)lp==pixelEdit){if((wp>>16)==0x100){pixelEditing=1;SendMessageW(pixelEdit,0xb1,0,-1);}else if((wp>>16)==0x200)pixelCommit();return 0;}if((H)lp==annotation&&(wp>>16)==0x300&&textEditing&&!ignoreTextChange&&textSelected>=0){GetWindowTextW(annotation,texts[textSelected].value,192);return 0;}if((H)lp==edit&&(wp>>16)==0x300){readbrand();InvalidateRect(h,0,0);}else if((H)lp==edit&&(wp>>16)==0x200){commitbrand();}return 0;
case 0x133:SetTextColor((H)wp,TEXT);SetBkColor((H)wp,FIELD);return (L)brush;
case 0x104:case 0x100:if(pickKey((U)wp))return 0;if(recording)return 0;if(GetKeyState(17)<0&&wp==90){undoedit();return 0;}if(GetKeyState(17)<0&&wp==67&&shot){if(insertImage){insertCommit();if(insertImage)return 0;}notify(copyimage()?tr(194):tr(195));return 0;}if(wp==46&&shot&&!settings&&!insertImage){textEnd();markDelete();return 0;}if(wp==13&&insertImage){insertCommit();return 0;}if(wp==27){if(insertImage){clearInsert();InvalidateRect(hwnd,0,0);return 0;}if(palette){palette=0;InvalidateRect(h,0,0);return 0;}textEnd();textSelected=markSelected=-1;markDrag=0;if(settings){settings=0;layout();InvalidateRect(h,0,0);return 0;}tool=0;selectMode=0;drag=0;ReleaseCapture();layout();InvalidateRect(h,0,0);}return 0;
case 0x312:if(wp==101)trigger(1);if(wp==102)trigger(2);if(wp==103)toggleRecord();return 0;
case 0x113:if(wp==77)doCapture();if(wp==79)recordtick();if(wp==82&&settings==4&&style==2){phase=(phase+1)%12;InvalidateRect(h,0,0);}return 0;
case WM_APP+1:if(lp==0x203)restore();if(lp==0x205||lp==0x7b)menu();return 0;
case 0x10:if(!quitting&&trayOK){hide();return 0;}DestroyWindow(h);return 0;
case 0x02:if(recording)recordstop();UnregisterHotKey(h,101);UnregisterHotKey(h,102);UnregisterHotKey(h,103);Shell_NotifyIconW(2,&ni);PostQuitMessage(0);return 0;}
return DefWindowProcW(h,msg,wp,lp);}
