#include "../core/internal.h"
void clearBase(void){if(baseView)DeleteObject(baseView);baseView=baseSource=0;baseW=baseH=0;}
static void drawBase(H dc,int x,int y,int w,int h){
 if(baseSource!=shot||baseW!=w||baseH!=h){clearBase();H src=CreateCompatibleDC(dc),dst=CreateCompatibleDC(dc),bmp=CreateCompatibleBitmap(dc,w,h);if(src&&dst&&bmp){H os=SelectObject(src,shot),od=SelectObject(dst,bmp);SetStretchBltMode(dst,4);if(StretchBlt(dst,0,0,w,h,src,0,0,iw,ih,0xCC0020)){baseView=bmp;baseSource=shot;baseW=w;baseH=h;}SelectObject(src,os);SelectObject(dst,od);}if(bmp&&!baseView)DeleteObject(bmp);if(src)DeleteDC(src);if(dst)DeleteDC(dst);}
 H m=CreateCompatibleDC(dc);if(!m)return;H o=SelectObject(m,baseView?baseView:shot);if(baseView)BitBlt(dc,x,y,w,h,m,0,0,0xCC0020);else{SetStretchBltMode(dc,3);StretchBlt(dc,x,y,w,h,m,0,0,iw,ih,0xCC0020);}SelectObject(m,o);DeleteDC(m);
}
void imageview(H dc,R area){view=area;fill(dc,area,CANVAS);if(recording){if(previewReady&&recPreview){int w=area.r-area.l-20,h=area.b-area.t-20;if((L)w*previewH>(L)h*previewW)w=h*previewW/previewH;else h=w*previewH/previewW;int x=(area.l+area.r-w)/2,y=(area.t+area.b-h)/2;H m=CreateCompatibleDC(dc),o=SelectObject(m,recPreview);SetStretchBltMode(dc,4);StretchBlt(dc,x,y,w,h,m,0,0,previewW,previewH,0xCC0020);SelectObject(m,o);DeleteDC(m);}else text(dc,area,tr(9),sc(16),400,TEXT,0x25);W t[80];cp(t,T("● REC  "),80);num(t,liveSeconds/3600,2);cat(t,T(":"),80);num(t,liveSeconds/60%60,2);cat(t,T(":"),80);num(t,liveSeconds%60,2);cat(t,T("  ·  "),80);num(t,liveFPS,1);cat(t,T(" FPS"),80);R badge=rect(area.l+sc(12),area.t+sc(12),sc(205),sc(30));roundbox(dc,badge,RGB(35,25,32),RGB(150,65,75),sc(7));text(dc,badge,t,sc(13),400,RGB(255,120,125),0x25);return;}if(!shot){int cx=(area.l+area.r)/2,cy=(area.t+area.b)/2;int k=sc(26),q=sc(10),th=max(1,sc(2));U c=MUTED;
 // Quiet drafting marks instead of decorative cards.
 H dots=CreateSolidBrush(HAIR);for(int y=area.t+sc(20);y<area.b-sc(15);y+=sc(32))for(int x=area.l+sc(20);x<area.r-sc(15);x+=sc(32)){if(x>=cx-sc(185)&&x<=cx+sc(185)&&y>=cy-sc(106)&&y<=cy+sc(85))continue;R pt=rect(x,y,1,1);FillRect(dc,&pt,dots);}DeleteObject(dots);
 int yy=cy-sc(52);
 line(dc,cx-k,yy-k,cx-k+q,yy-k,c,th);line(dc,cx-k,yy-k,cx-k,yy-k+q,c,th);
 line(dc,cx+k,yy-k,cx+k-q,yy-k,c,th);line(dc,cx+k,yy-k,cx+k,yy-k+q,c,th);
 line(dc,cx-k,yy+k,cx-k+q,yy+k,c,th);line(dc,cx-k,yy+k,cx-k,yy+k-q,c,th);
 line(dc,cx+k,yy+k,cx+k-q,yy+k,c,th);line(dc,cx+k,yy+k,cx+k,yy+k-q,c,th);
 circle(dc,cx,yy,sc(3),MINT);
 text(dc,rect(area.l,cy-sc(10),area.r-area.l,sc(30)),tr(10),sc(19),500,TEXT,0x25);
 text(dc,rect(area.l,cy+sc(23),area.r-area.l,sc(22)),tr(11),sc(12),400,MUTED,0x25);
 W hot[80];keylabel(0,hot);int kw=max(86,min(260, len(hot)*7+20));R kb=rect(cx-sc(kw)/2,cy+sc(55),sc(kw),sc(26));roundbox(dc,kb,CHROME,HAIR,sc(7));text(dc,kb,hot,sc(11),400,MUTED,0x25);return;}int bar=(footer&&brand[0])?max(28,iw/28):0;int w=area.r-area.l-20,h=area.b-area.t-20,all=ih+bar;if((L)w*all>(L)h*iw)w=h*iw/all;else h=w*all/iw;w=max(1,w);h=max(1,h);int x=(area.l+area.r-w)/2,y=(area.t+area.b-h)/2;int rawh=max(1,h*ih/all);view=rect(x,y,w,rawh);drawBase(dc,x,y,w,rawh);renderMarks(dc,view,1);drawPending(dc);renderTexts(dc,view,1);if(textEditing)textPosition();if(bar){R f=rect(x,y+rawh,w,h-rawh);fill(dc,f,RGB(9,10,12));text(dc,f,brand,max(8,(h-rawh)/3),600,RGB(179,183,192),0x25);}if(drag&&tool)previewStroke(dc);}
