#include "version.h"
#include "../core/internal.h"
static void editorIcon(H dc,int cx,int cy,int id,U c){
 static const signed char crop[]={-10,-12,-10,6,-10,6,12,6,10,12,10,-6,10,-6,-12,-6};
 static const signed char arrow[]={-10,10,10,-10,10,-10,10,1,10,-10,-1,-10};
 static const signed char recta[]={-10,-9,10,-9,10,-9,10,9,10,9,-10,9,-10,9,-10,-9};
 static const signed char txt[]={-10,-10,10,-10,0,-10,0,10,-5,10,5,10};
 static const signed char undo[]={-10,-3,-2,-11,-10,-3,-2,5,-10,-3,5,-3,5,-3,10,2,10,2,5,8,5,8,-2,8};
 static const signed char plus[]={-9,0,9,0,0,-9,0,9};
 static const signed char pointer[]={-8,-11,-8,10,-8,10,-2,5,-2,5,3,12,3,12,7,9,7,9,2,2,2,2,10,1,10,1,-8,-11};
 const signed char*pts=0;int n=0;switch(id){case 1:pts=crop;n=sizeof crop;break;case 2:pts=arrow;n=sizeof arrow;break;case 3:pts=recta;n=sizeof recta;break;case 4:pts=txt;n=sizeof txt;break;case 6:pts=undo;n=sizeof undo;break;case 10:pts=plus;n=sizeof plus;break;case 11:pts=pointer;n=sizeof pointer;break;}
 if(id==5){for(int j=0;j<3;j++)for(int i=0;i<3;i++)if((i+j)%2==0)roundbox(dc,rect(cx+sc(-11+i*8),cy+sc(-11+j*8),sc(6),sc(6)),c,c,sc(2));return;}
 H g=0,pen=0;int smooth=0;if(!GdipCreateFromHDC(dc,&g)&&g){GdipSetSmoothingMode(g,4);if(!GdipCreatePen1(argb(c),(float)sc(2),2,&pen)&&pen)smooth=1;}
 for(int i=0;i<n;i+=4){int x=cx+sc(pts[i]),y=cy+sc(pts[i+1]),xx=cx+sc(pts[i+2]),yy=cy+sc(pts[i+3]);if(smooth)GdipDrawLineI(g,pen,x,y,xx,yy);else line(dc,x,y,xx,yy,c,max(1,sc(2)));}if(pen)GdipDeletePen(pen);if(g)GdipDeleteGraphics(g);
}
static void toolbutton(H dc,int x,int y,int w,int h,int id,const W*title){
 R r=rect(sc(x),sc(y),sc(w),sc(h));int sel=id==11?(selectMode||tool==11):(!selectMode&&tool==id&&id!=6);
 if(sel){roundbox(dc,r,SOFT,SOFT,sc(5));fill(dc,rect(sc(x+w/2-8),sc(y+h-2),sc(16),max(1,sc(2))),MINT);}else if(hovered(x,y,w,h)&&shot&&!recording)roundbox(dc,r,FIELD,FIELD,sc(5));
 U c=sel?MINT:(!shot||recording)?mix(MUTED,BG,25):TEXT;editorIcon(dc,sc(x+w/2),sc(y+14),id,c);
 text(dc,rect(sc(x),sc(y+28),sc(w),sc(15)),title,sc(id>=10?9:10),500,sel?MINT:(!shot||recording)?mix(MUTED,BG,25):TEXT,0x25|0x8000);
}
void topbar(H dc,const W *title,const W *sub){
 (void)sub;fill(dc,rect(0,0,sc(width),sc(44)),CHROME);sep(dc,0,43,width);
 if(settings){text(dc,rect(sc(24),sc(5),sc(width-160),sc(34)),title,sc(17),500,TEXT,0x24);button(dc,width-104,6,84,32,tr(27),0,0);}
 else{
 if(icon)DrawIconEx(dc,sc(22),sc(8),icon,sc(28),sc(28),0,0,3);
 text(dc,rect(sc(53),sc(5),sc(190),sc(34)),T("MonitorSnap"),sc(16),550,TEXT,0x24);fill(dc,rect(sc(196),sc(13),max(1,sc(1)),sc(18)),HAIR);label(dc,212,5,width-340,34,tr(28),12,MUTED);
 if(hovered(width-99,6,34,32))roundbox(dc,rect(sc(width-99),sc(6),sc(34),sc(32)),FIELD,FIELD,sc(8));
 text(dc,rect(sc(width-99),sc(6),sc(34),sc(32)),T("ⓘ"),sc(18),400,MUTED,0x25);
 if(hovered(width-59,6,38,32))roundbox(dc,rect(sc(width-59),sc(6),sc(38),sc(32)),FIELD,FIELD,sc(8));
 text(dc,rect(sc(width-59),sc(6),sc(38),sc(32)),T("⚙"),sc(18),400,TEXT,0x25);
 }
}
static void audioButton(H dc,int x,int y,int w,int h,int mic){int on=(audioMode&(1<<mic))!=0;U bg=on?SOFT:FIELD;if(hovered(x,y,w,h))bg=mix(bg,TEXT,5);roundbox(dc,rect(sc(x),sc(y),sc(w),sc(h)),bg,HAIR,sc(8));U c=on?MINT:MUTED;int inset=x==16?14:0;int a=sc(x+inset+16),b=sc(y+h/2),t=max(1,sc(1)),k=sc(6);
 if(mic){H p=CreatePen(0,t,c),op=SelectObject(dc,p),ob=SelectObject(dc,GetStockObject(5));RoundRect(dc,a-sc(3),b-sc(7),a+sc(4),b+sc(2),sc(6),sc(6));SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(p);line(dc,a-k,b-sc(1),a-k,b+sc(3),c,t);line(dc,a-k,b+sc(3),a,b+sc(6),c,t);line(dc,a,b+sc(6),a+k,b+sc(3),c,t);line(dc,a+k,b+sc(3),a+k,b-sc(1),c,t);line(dc,a,b+sc(6),a,b+sc(9),c,t);}
 else{line(dc,a-k,b-sc(3),a-sc(2),b-sc(3),c,t);line(dc,a-sc(2),b-sc(3),a+sc(3),b-sc(7),c,t);line(dc,a+sc(3),b-sc(7),a+sc(3),b+sc(7),c,t);line(dc,a+sc(3),b+sc(7),a-sc(2),b+sc(3),c,t);line(dc,a-sc(2),b+sc(3),a-k,b+sc(3),c,t);line(dc,a-k,b+sc(3),a-k,b-sc(3),c,t);if(on){line(dc,a+sc(6),b-sc(4),a+sc(8),b,c,t);line(dc,a+sc(8),b,a+sc(6),b+sc(4),c,t);}}
 if(!on)line(dc,a-sc(8),b+sc(8),a+sc(8),b-sc(8),MUTED,max(1,sc(1)));label(dc,x+inset+32,y+1,w-inset-34,h-2,mic?tr(113):tr(114),11,c);}
static void actionIcon(H dc,int x,int y,int id,U c){int k=sc(7),cx=sc(x),cy=sc(y),t=max(1,sc(2));if(id==1){line(dc,cx-k,cy-k,cx-k+sc(4),cy-k,c,t);line(dc,cx-k,cy-k,cx-k,cy-k+sc(4),c,t);line(dc,cx+k,cy-k,cx+k-sc(4),cy-k,c,t);line(dc,cx+k,cy-k,cx+k,cy-k+sc(4),c,t);line(dc,cx-k,cy+k,cx-k+sc(4),cy+k,c,t);line(dc,cx-k,cy+k,cx-k,cy+k-sc(4),c,t);line(dc,cx+k,cy+k,cx+k-sc(4),cy+k,c,t);line(dc,cx+k,cy+k,cx+k,cy+k-sc(4),c,t);}else if(id==2){circle(dc,cx,cy,sc(5),c);}else if(id==3){line(dc,cx-k,cy-k/2,cx+k,cy-k/2,c,t);line(dc,cx-k,cy-k/2,cx-k,cy+k,c,t);line(dc,cx-k,cy+k,cx+k,cy+k,c,t);line(dc,cx+k,cy+k,cx+k,cy-k/2,c,t);line(dc,cx-k,cy-k/2,cx-k,cy-k,c,t);line(dc,cx-k,cy-k,cx,cy-k,c,t);}else if(id==4){line(dc,cx-k,cy-k,cx+k,cy,c,t);line(dc,cx+k,cy,cx-k,cy+k,c,t);line(dc,cx-k,cy+k,cx-k,cy-k,c,t);}}
static void actionrow(H dc,int x,int y,int w,int h,const W *name,int icon,int primary,int active){R r=rect(sc(x),sc(y),sc(w),sc(h));U c=primary?MINT:active?mix(FIELD,RGB(220,78,90),20):FIELD,fg=primary?DARK:active?RGB(241,124,132):TEXT;if(hovered(x,y,w,h))c=mix(c,theme==2?RGB(0,0,0):RGB(255,255,255),7);roundbox(dc,r,c,primary?c:HAIR,sc(9));int inset=x==16?14:0;actionIcon(dc,x+inset+18,y+h/2,icon,icon==2&&!active?RGB(218,90,103):fg);text(dc,rect(sc(x+inset+32),sc(y),sc(w-inset-36),sc(h)),name,sc(12),primary?550:400,fg,0x24|0x8000);}
static void contextBar(H dc,int x,int w){int y=113;fill(dc,rect(sc(x),sc(y),sc(w),sc(36)),PANEL);sep(dc,x,y+35,w);
 if(!shot||recording){label(dc,x+12,y,300,32,tr(115),11,MUTED);return;}
 const W* names[]={tr(116),tr(117),tr(118)};int ids[]={7,8,9};for(int j=0;j<3;j++)button(dc,x+7+j*69,y+4,65,27,names[j],!selectMode&&tool==ids[j],0);
 int a=x+222;W val[40]={0};
 if(tool==11){label(dc,a,y,300,32,tr(119),11,MUTED);return;}
 if(tool==10){button(dc,a,y+4,90,27,tr(120),0,1);button(dc,a+96,y+4,83,27,tr(121),0,0);if(w>660)label(dc,a+186,y,190,32,tr(122),10,MUTED);return;}
 if(sizeTool()){label(dc,a,y,70,32,tool==5?tr(124):tool==4?tr(211):tr(126),11,TEXT);int l=a+72,track=140,lo=sizeMin(),hi=sizeMax(),xx=l+max(0,min(track,(sizeValue()-lo)*track/(hi-lo)));fill(dc,rect(sc(l),sc(y+17),sc(track),max(1,sc(3))),HAIR);fill(dc,rect(sc(l),sc(y+17),max(1,sc(xx-l)),max(1,sc(3))),MINT);circle(dc,sc(xx),sc(y+18),sc(6),MINT);roundbox(dc,rect(sc(a+229),sc(y+4),sc(54),sc(27)),FIELD,HAIR,sc(5));label(dc,a+287,y,24,32,T("px"),11,MUTED);
  if(tool==3||tool==9)button(dc,a+306,y+4,79,27,shapeFill?tr(127):tr(128),shapeFill,0);
  if(tool==4){int flags=textSelected>=0?texts[textSelected].flags:fontFlags;button(dc,a+306,y+4,25,27,T("B"),flags&1,0);button(dc,a+333,y+4,25,27,T("I"),flags&2,0);button(dc,a+360,y+4,25,27,T("U̲"),flags&4,0);}return;}
 label(dc,a,y,190,32,tr(129),11,MUTED);
}
void paintmain(H dc){
 pixelControl();if(settings){paintsettings(dc);return;}R r;GetClientRect(hwnd,&r);background(dc,r);
 int Wd=width,Ht=height,rx=252,rw=Wd-rx-17;
 topbar(dc,T("MonitorSnap Studio"),T(""));
 fill(dc,rect(0,sc(44),sc(241),sc(Ht-78)),CHROME);fill(dc,rect(sc(240),sc(44),max(1,sc(1)),sc(Ht-78)),HAIR);
 label(dc,30,55,196,28,tr(31),15,TEXT);
 roundbox(dc,rect(sc(16),sc(88),sc(210),sc(34)),FIELD,HAIR,sc(9));
 const W *modes[]={tr(54),tr(55),tr(56)};int mx[]={16,96,162};
 for(int j=0;j<3;j++){R mr=rect(sc(mx[j]+2),sc(90),sc(j==0?75:61),sc(30));if(mode==j||hovered(mx[j],88,j==0?78:64,34))roundbox(dc,mr,mode==j?SOFT:mix(FIELD,TEXT,5),mode==j?SOFT:FIELD,sc(7));text(dc,mr,modes[j],sc(12),mode==j?550:400,mode==j?TEXT:MUTED,0x25);}
 if(!recording)actionrow(dc,16,134,210,36,tr(130),1,1,0);else{roundbox(dc,rect(sc(16),sc(134),sc(210),sc(36)),FIELD,HAIR,sc(9));text(dc,rect(sc(16),sc(134),sc(210),sc(36)),tr(130),sc(12),400,MUTED,0x25);}
 actionrow(dc,16,178,210,34,recording?tr(131):tr(35),2,0,recording);
 audioButton(dc,16,219,110,29,0);audioButton(dc,130,219,96,29,1);
 sep(dc,16,262,210);
 label(dc,30,271,196,23,tr(132),13,TEXT);
 roundbox(dc,rect(sc(16),sc(300),sc(210),sc(49)),FIELD,HAIR,sc(9));
 W temp[100];cp(temp,monitors[mon].brand,100);cat(temp,T(" · "),100);num(temp,monitors[mon].bounds.r-monitors[mon].bounds.l,1);cat(temp,T(" × "),100);num(temp,monitors[mon].bounds.b-monitors[mon].bounds.t,1);
 label(dc,40,302,169,22,temp,12,TEXT);label(dc,40,323,171,18,monitors[mon].model,10,MUTED);if(nm>1)chevron(dc,215,324,MUTED);
 label(dc,31,359,155,25,tr(133),12,TEXT);toggle(dc,190,361,footer);
 roundbox(dc,rect(sc(16),sc(395),sc(210),sc(34)),FIELD,HAIR,sc(8));
 fill(dc,rect(sc(38),sc(426),sc(180),max(1,sc(1))),footer?MINT:HAIR);
 label(dc,31,437,105,23,tr(134),12,MUTED);button(dc,147,434,79,29,delay==0?tr(58):delay==2?tr(59):tr(60),0,0);chevron(dc,215,448,MUTED);
 sep(dc,16,477,210);
 W k[80];keylabel(2,k);label(dc,30,484,196,20,k,10,MUTED);
 actionrow(dc,16,509,210,28,tr(135),3,0,0);
 if(!recording&&lastRecord[0])actionrow(dc,16,541,210,24,tr(136),4,0,0);
 // The editor is a flat, edge-to-edge workbench with a single toolbar.
 fill(dc,rect(sc(rx),sc(54),sc(rw),sc(55)),PANEL);sep(dc,rx,108,rw);
 int bx=rx+9;const W* names[]={tr(137),tr(138),tr(139),tr(123),tr(124),tr(140)};
 for(int j=0;j<6;j++)toolbutton(dc,bx+j*57,61,54,44,j+1,names[j]);
 if(shot&&!recording){button(dc,rx+rw-177,68,81,32,tr(141),0,0);button(dc,rx+rw-90,68,81,32,tr(142),0,1);}else{text(dc,rect(sc(rx+rw-177),sc(68),sc(81),sc(32)),tr(141),sc(12),400,mix(MUTED,BG,45),0x25);text(dc,rect(sc(rx+rw-90),sc(68),sc(81),sc(32)),tr(142),sc(12),400,mix(MUTED,BG,45),0x25);}
 if(shot&&!recording){toolbutton(dc,bx+6*57+3,61,34,44,10,tr(209));toolbutton(dc,bx+6*57+41,61,37,44,11,tr(210));}contextBar(dc,rx,rw);imageview(dc,rect(sc(rx),sc(150),sc(rw),sc(Ht-227)));
 W dims[80];dims[0]=0;if(recording){num(dims,previewW,1);cat(dims,T(" × "),80);num(dims,previewH,1);cat(dims,T(" px"),80);}else if(shot){num(dims,iw,1);cat(dims,T(" × "),80);num(dims,ih,1);cat(dims,T(" px"),80);}else cp(dims,T("PNG / JPG"),80);
 roundbox(dc,rect(sc(rx+12),sc(Ht-67),sc(30),sc(24)),FIELD,HAIR,sc(7));circle(dc,sc(rx+27),sc(Ht-55),sc(6),ink);
 label(dc,rx+50,Ht-67,rw-180,24,recording?tr(143):markSelected>=0?tr(144):tool==10?tr(145):tool==4?tr(146):tool?tr(147):tr(148),11,MUTED);
 text(dc,rect(sc(rx+rw-125),sc(Ht-67),sc(113),sc(24)),dims,sc(11),400,MUTED,0x26);
 fill(dc,rect(0,sc(Ht-34),sc(Wd),sc(34)),CHROME);sep(dc,0,Ht-34,Wd);label(dc,20,Ht-28,Wd-330,22,status,10,recording?RGB(240,100,105):MUTED);
 if(palette&&!recording)drawPalette(dc);text(dc,rect(sc(Wd-307),sc(Ht-28),sc(105),sc(22)),T("v" MS_VERSION),sc(10),400,MUTED,0x26);fill(dc,rect(sc(Wd-194),sc(Ht-25),max(1,sc(1)),sc(16)),HAIR);text(dc,rect(sc(Wd-185),sc(Ht-28),sc(165),sc(22)),recording?tr(149):tr(150),sc(11),400,recording?RGB(240,100,105):MUTED,0x26);
}

