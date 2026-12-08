#include "../core/internal.h"
int sizeTool(void){return tool==5||tool==4||strokeTool();}
int sizeMin(void){return tool==5?2:tool==4?8:1;}
int sizeMax(void){return tool==5?80:tool==4?300:64;}
int sizeValue(void){if(tool==5)return pixelSize;if(tool==4)return textSelected>=0?max(1,(texts[textSelected].r.b-texts[textSelected].r.t)*4/5):fontSize;return penSize;}
static void sizeApply(int v){v=max(sizeMin(),min(sizeMax(),v));if(tool==5){pixelSize=v;markStyle();}else if(tool==4){if(textSelected>=0){TextObj*t=&texts[textSelected];int h=t->r.b-t->r.t,w=t->r.r-t->r.l,nh=max(1,min(ih-t->r.t,(v*5+3)/4));t->r.b=t->r.t+nh;t->r.r=t->r.l+max(1,min(iw-t->r.l,(L)w*nh/max(1,h)));}else fontSize=v;}else if(strokeTool()){penSize=v;markStyle();}}
void sizeUndo(void){if(markSelected>=0||(tool==4&&textSelected>=0))textUndoPoint();}
void pixelControl(void){if(!pixelEdit)return;int show=!settings&&shot&&!recording&&!palette&&sizeTool();if(show!=pixelShown){pixelShown=show;ShowWindow(pixelEdit,show?5:0);}if(!show){pixelEditing=0;return;}int v=sizeValue();if(!pixelEditing&&pixelSync!=v){W z[10]={0};num(z,v,1);SetWindowTextW(pixelEdit,z);pixelSync=v;}}
void pixelCommit(void){if(!pixelEditing)return;pixelEditing=0;W z[16]={0};GetWindowTextW(pixelEdit,z,16);int v=0,i=0;while(z[i]>='0'&&z[i]<='9'&&i<5)v=v*10+z[i++]-'0';if(i&&sizeTool()){v=max(sizeMin(),min(sizeMax(),v));if(v!=sizeValue()){sizeUndo();sizeApply(v);}}pixelSync=-1;pixelControl();InvalidateRect(hwnd,0,0);}
API L pixelproc(H h,U msg,Q wp,L lp){if(msg==0x100){if(wp==13){pixelCommit();SetFocus(hwnd);return 0;}if(wp==27){pixelEditing=0;pixelSync=-1;pixelControl();SetFocus(hwnd);return 0;}if(wp==65&&GetKeyState(17)<0){SendMessageW(h,0xb1,0,-1);return 0;}}return CallWindowProcW(pixelProc,h,msg,wp,lp);}
void pixelSlide(P p,int start){int a=252+222,xx=p.x*96/dpi,lo=sizeMin(),hi=sizeMax();int v=lo+(max(0,min(140,xx-a-72))*(hi-lo)+70)/140;if(start){sizeUndo();pixelDragging=1;SetCapture(hwnd);}sizeApply(v);pixelControl();InvalidateRect(hwnd,0,0);}
