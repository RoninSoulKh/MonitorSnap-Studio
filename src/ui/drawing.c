#include "../core/internal.h"
void fill(H dc,R r,U col){H b=CreateSolidBrush(col);FillRect(dc,&r,b);DeleteObject(b);}
U argb(U c){return 0xff000000|((c&255)<<16)|(c&0xff00)|((c>>16)&255);}
static int smoothbox(H dc,R r,U c,U edge,int radius){H g=0,path=0,b=0,p=0;int ok=0;float d=(float)min(radius,min(r.r-r.l-1,r.b-r.t-1));if(d<2||GdipCreateFromHDC(dc,&g)||!g)return 0;GdipSetSmoothingMode(g,4);
 if(GdipCreatePath(0,&path)||!path)goto done;float x=r.l+.5f,y=r.t+.5f,w=r.r-r.l-1.f,h=r.b-r.t-1.f;
 if(GdipAddPathArc(path,x,y,d,d,180,90)||GdipAddPathArc(path,x+w-d,y,d,d,270,90)||GdipAddPathArc(path,x+w-d,y+h-d,d,d,0,90)||GdipAddPathArc(path,x,y+h-d,d,d,90,90)||GdipClosePathFigure(path)||GdipCreateSolidFill(argb(c),&b)||GdipFillPath(g,b,path))goto done;
 if(c!=edge&&!GdipCreatePen1(argb(edge),1.f,2,&p))GdipDrawPath(g,p,path);ok=1;
 done:if(p)GdipDeletePen(p);if(b)GdipDeleteBrush(b);if(path)GdipDeletePath(path);GdipDeleteGraphics(g);return ok;}
void roundbox(H dc,R r,U c,U line,int radius){if(smoothbox(dc,r,c,line,radius))return;H b=CreateSolidBrush(c),p=CreatePen(0,1,line);H ob=SelectObject(dc,b),op=SelectObject(dc,p);RoundRect(dc,r.l,r.t,r.r,r.b,radius,radius);SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(b);DeleteObject(p);}
void text(H dc,R r,const W*s,int size,int weight,U color,U flags){H f=CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,T("Segoe UI Variable Text"));H old=SelectObject(dc,f);SetTextColor(dc,color);SetBkMode(dc,1);DrawTextW(dc,s,-1,&r,flags|0x800);SelectObject(dc,old);DeleteObject(f);}
void line(H dc,int x,int y,int xx,int yy,U c,int w){H p=CreatePen(0,w,c),o=SelectObject(dc,p);MoveToEx(dc,x,y,0);LineTo(dc,xx,yy);SelectObject(dc,o);DeleteObject(p);}
void label(H dc,int x,int y,int w,int h,const W*s,int sz,U c){text(dc,rect(sc(x),sc(y),sc(w),sc(h)),s,sc(sz),400,c,0x24|0x8000);}
int hovered(int x,int y,int w,int h){return inside(rect(x,y,w,h),hoverAt);}
void button(H dc,int x,int y,int w,int h,const W*s,int selected,int primary){if(settings&&y>50){settingsButton(dc,x,y,w,h,s,selected,primary);return;}R r=rect(sc(x),sc(y),sc(w),sc(h));int hv=hovered(x,y,w,h);U body=primary?MINT:selected?SOFT:FIELD;if(hv)body=mix(body,theme==2?RGB(0,0,0):RGB(255,255,255),primary?6:7);U edge=primary?body:selected?mix(BORDER,MINT,25):mix(FIELD,BORDER,58);roundbox(dc,r,body,edge,sc(9));text(dc,r,s,sc(12),primary?550:400,primary?DARK:TEXT,0x25|0x8000);}
void sep(H dc,int x,int y,int w){fill(dc,rect(sc(x),sc(y),sc(w),max(1,sc(1))),HAIR);}
void circle(H dc,int x,int y,int radius,U col){H b=CreateSolidBrush(col),ob=SelectObject(dc,b),op=SelectObject(dc,GetStockObject(8));Ellipse(dc,x-radius,y-radius,x+radius,y+radius);SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(b);}
void toggle(H dc,int x,int y,int active){R r=rect(sc(x),sc(y),sc(36),sc(20));U c=active?MINT:FIELD;roundbox(dc,r,c,active?MINT:BORDER,sc(20));circle(dc,sc(x+(active?26:10)),sc(y+10),sc(6),active?DARK:MUTED);}
void chevron(H dc,int x,int y,U c){line(dc,sc(x-3),sc(y-2),sc(x),sc(y+1),c,max(1,sc(1)));line(dc,sc(x),sc(y+1),sc(x+3),sc(y-2),c,max(1,sc(1)));}
static void outline(H dc,int x,int y,int w,int h,U c,int radius){roundbox(dc,rect(sc(x),sc(y),sc(w),sc(h)),CHROME,c,sc(radius));}
void navrow(H dc,int x,int y,int w,int h,const W *name,int active,int glyph){U c=active?TEXT:MUTED;if(active||hovered(x,y,w,h))roundbox(dc,rect(sc(x),sc(y),sc(w),sc(h)),active?SOFT:FIELD,active?SOFT:FIELD,sc(8));if(active)roundbox(dc,rect(sc(x+2),sc(y+8),sc(3),sc(h-16)),MINT,MINT,sc(3));
 int cx=x+25,cy=y+h/2,t=max(1,sc(1));H pen=CreatePen(0,max(1,sc(1)),c),op=SelectObject(dc,pen),ob=SelectObject(dc,GetStockObject(5));
 if(glyph==0){Ellipse(dc,sc(cx-7),sc(cy-7),sc(cx+7),sc(cy+7));line(dc,sc(cx),sc(cy-1),sc(cx),sc(cy+4),c,t);circle(dc,sc(cx),sc(cy-4),max(1,sc(1)),c);}
 else if(glyph==1){RoundRect(dc,sc(cx-8),sc(cy-6),sc(cx+8),sc(cy+5),sc(2),sc(2));line(dc,sc(cx),sc(cy+5),sc(cx),sc(cy+8),c,t);line(dc,sc(cx-4),sc(cy+8),sc(cx+4),sc(cy+8),c,t);}
 else if(glyph==2){RoundRect(dc,sc(cx-8),sc(cy-5),sc(cx+8),sc(cy+6),sc(3),sc(3));for(int i=0;i<3;i++){line(dc,sc(cx-5+i*4),sc(cy-2),sc(cx-3+i*4),sc(cy-2),c,t);}line(dc,sc(cx-4),sc(cy+2),sc(cx+4),sc(cy+2),c,t);}
 else if(glyph==3){for(int j=0;j<2;j++)for(int i=0;i<2;i++){int xx=cx+(i?6:-6),yy=cy+(j?6:-6);line(dc,sc(xx),sc(yy),sc(xx+(i?-4:4)),sc(yy),c,t);line(dc,sc(xx),sc(yy),sc(xx),sc(yy+(j?-4:4)),c,t);}}
 else if(glyph==4){Ellipse(dc,sc(cx-7),sc(cy-7),sc(cx+7),sc(cy+7));line(dc,sc(cx),sc(cy-7),sc(cx),sc(cy+7),c,t);}
 else if(glyph==5){RoundRect(dc,sc(cx-8),sc(cy-5),sc(cx+3),sc(cy+6),sc(3),sc(3));line(dc,sc(cx+3),sc(cy-2),sc(cx+8),sc(cy-5),c,t);line(dc,sc(cx+8),sc(cy-5),sc(cx+8),sc(cy+6),c,t);line(dc,sc(cx+8),sc(cy+6),sc(cx+3),sc(cy+3),c,t);}
 else if(glyph==6){for(int i=0;i<3;i++){int yy=cy-5+i*5,xx=cx+(i==1?3:-3);line(dc,sc(cx-8),sc(yy),sc(cx+8),sc(yy),c,t);circle(dc,sc(xx),sc(yy),max(2,sc(2)),c);}}
 else{Ellipse(dc,sc(cx-7),sc(cy-7),sc(cx+7),sc(cy+7));Ellipse(dc,sc(cx-3),sc(cy-7),sc(cx+3),sc(cy+7));line(dc,sc(cx-7),sc(cy),sc(cx+7),sc(cy),c,t);}
 SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(pen);label(dc,x+41,y,w-45,h,name,13,c);}
void background(H dc,R r){fill(dc,r,BG);}
