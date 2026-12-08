#include "../core/internal.h"
int settingsOffset(void){return max(0,(height-660)/2);}
static int settingsChoice(int y){switch(settings){case 2:return y==130||y==214;case 3:return y==134||y==174;case 4:return y==123||y==155||y==195||y==293||y==400||y==434;case 5:return y==142||y==238;case 6:return y==153||y==219||y==251||y==317;case 8:return y==145||y==193;}return 0;}

void settingsButton(H dc,int x,int y,int w,int h,const W*s,int selected,int primary){
 R r=rect(sc(x),sc(y),sc(w),sc(h));int hv=hovered(x,y,w,h);U edge=mix(HAIR,TEXT,8);
 int localY=y-settingsOffset();int radio=settingsChoice(localY),isToggle=(settings==2&&localY==298)||(settings==4&&localY==229)||(settings==7&&localY==174);
 if(primary){int ww=w;R q=rect(sc(x),sc(y),sc(ww),sc(h));roundbox(dc,q,hv?mix(MINT,TEXT,10):MINT,MINT,sc(5));text(dc,q,s,sc(13),550,DARK,0x25|0x8000);return;}
 if(radio){if(hv||selected)roundbox(dc,r,mix(PANEL,TEXT,selected?9:4),selected?mix(HAIR,MINT,35):HAIR,sc(6));
  int cx=sc(x+14),cy=sc(y+h/2),k=sc(6);H pen=CreatePen(0,max(1,sc(1)),selected?MINT:MUTED),op=SelectObject(dc,pen),ob=SelectObject(dc,GetStockObject(5));Ellipse(dc,cx-k,cy-k,cx+k,cy+k);SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(pen);if(selected)circle(dc,cx,cy,sc(3),MINT);
  text(dc,rect(sc(x+28),sc(y),sc(max(1,w-32)),sc(h)),s,sc(13),selected?550:400,selected?TEXT:MUTED,0x24|0x8000);
  return;}
 if(isToggle){if(hv)fill(dc,r,mix(PANEL,TEXT,4));text(dc,rect(sc(x+10),sc(y),sc(max(1,w-64)),sc(h)),s,sc(13),400,TEXT,0x24|0x8000);int tx=x+w-49,ty=y+(h-20)/2;roundbox(dc,rect(sc(tx),sc(ty),sc(36),sc(20)),selected?MINT:FIELD,selected?MINT:HAIR,sc(20));circle(dc,sc(tx+(selected?26:10)),sc(ty+10),sc(6),selected?DARK:MUTED);fill(dc,rect(sc(x),sc(y+h-1),sc(w),max(1,sc(1))),edge);return;}
 if(hv||selected)roundbox(dc,r,mix(PANEL,TEXT,selected?7:5),HAIR,sc(6));if(w<=100){roundbox(dc,r,FIELD,HAIR,sc(5));text(dc,r,s,sc(13),400,TEXT,0x25|0x8000);return;}
 text(dc,rect(sc(x+10),sc(y),sc(max(1,w-34)),sc(h)),s,sc(13),400,TEXT,0x24|0x8000);int cx=sc(x+w-14),cy=sc(y+h/2);line(dc,cx-sc(3),cy-sc(4),cx+sc(1),cy,MUTED,sc(1));line(dc,cx+sc(1),cy,cx-sc(3),cy+sc(4),MUTED,sc(1));fill(dc,rect(sc(x),sc(y+h-1),sc(w),max(1,sc(1))),edge);
}
int settingsWidth(void){return min(900,max(1,width-208-24-44));}
int settingsLeft(void){return 208+max(0,(width-208-24-settingsWidth()-44)/2);}
void paintsettings(H dc){
 R r;GetClientRect(hwnd,&r);background(dc,r);int x=settingsLeft(),w=settingsWidth()+44,h=min(height-80,590),off=settingsOffset();
 topbar(dc,settings==1?tr(29):tr(30),T(""));
 fill(dc,rect(sc(0),sc(44),sc(202),sc(height-78)),CHROME);fill(dc,rect(sc(201),sc(44),max(1,sc(1)),sc(height-78)),HAIR);
 roundbox(dc,rect(sc(x),sc(56+off),sc(w),sc(h)),PANEL,HAIR,sc(10));
 label(dc,32,90,142,20,T("MONITORSNAP"),11,MUTED);
 const W *names[]={tr(29),tr(31),tr(32),tr(33),tr(34),tr(35),tr(36),tr(205)};
 for(int j=0;j<8;j++)navrow(dc,28,116+j*42,154,34,names[j],settings==j+1,j);
 int l=x+22,ww=w-44,bw=(ww-8)/3;
 if(settings==8){label(dc,l,(100)+off,ww,25,tr(206),17,TEXT);int half=(ww-8)/2;for(int j=0;j<LANG_COUNT;j++)button(dc,l+(j%2)*(half+8),(145+(j/2)*48)+off,half,40,languageNames[j],language==j,0);label(dc,l,(265)+off,ww,24,tr(207),12,MUTED);}
 if(settings==7){label(dc,l,(100)+off,ww,25,tr(37),17,TEXT);label(dc,l,(138)+off,ww,24,tr(38),13,TEXT);button(dc,l,(174)+off,ww,36,autostart?tr(39):tr(40),autostart,0);label(dc,l,(230)+off,ww,24,tr(41),12,MUTED);label(dc,l,(266)+off,ww,24,tr(42),12,MUTED);}
 if(settings==1){
  label(dc,l,(100)+off,ww,24,tr(43),17,TEXT);
  label(dc,l,(140)+off,ww,23,tr(44),13,TEXT);
  label(dc,l,(176)+off,ww,23,tr(45),13,TEXT);
  label(dc,l,(212)+off,ww,23,tr(46),13,TEXT);
  label(dc,l,(248)+off,ww,23,tr(47),13,TEXT);
  W k[80];keylabel(2,k);label(dc,l,(282)+off,ww,23,k,12,MINT);
  label(dc,l,(324)+off,ww,22,tr(48),15,TEXT);
  label(dc,l,(356)+off,ww,22,tr(49),12,MUTED);
  label(dc,l,(385)+off,ww,22,tr(50),12,MUTED);
  label(dc,l,(423)+off,ww,22,tr(51),12,MUTED);
  label(dc,l,(460)+off,ww,22,tr(52),12,MUTED);
 }
 if(settings==2){
  label(dc,l,(99)+off,ww,23,tr(53),16,TEXT);
  button(dc,l,(130)+off,bw,34,tr(54),mode==0,0);button(dc,l+bw+4,(130)+off,bw,34,tr(55),mode==1,0);button(dc,l+2*(bw+4),(130)+off,bw,34,tr(56),mode==2,0);
  label(dc,l,(182)+off,ww,24,tr(57),13,TEXT);
  button(dc,l,(214)+off,bw,34,tr(58),delay==0,0);button(dc,l+bw+4,(214)+off,bw,34,tr(59),delay==2,0);button(dc,l+2*(bw+4),(214)+off,bw,34,tr(60),delay==5,0);
  label(dc,l,(268)+off,ww,22,tr(61),13,TEXT);
  button(dc,l,(298)+off,ww,34,footer?tr(62):tr(63),footer,0);
  roundbox(dc,rect(sc(l),sc((349)+off),sc(ww),sc(36)),FIELD,BORDER,sc(8));
  label(dc,l,(390)+off,ww,20,tr(214),11,MUTED);
  button(dc,l,(415)+off,ww,34,tr(64),0,0);
 }
 if(settings==3){
 label(dc,l,(100)+off,ww,25,tr(65),16,TEXT);
 button(dc,l,(134)+off,ww,32,tr(66),preset==0,0);
 button(dc,l,(174)+off,ww,32,tr(67),preset==1,0);
 const W *actions[]={tr(68),tr(69),tr(70)};
 for(int j=0;j<3;j++){W key[80];keylabel(j,key);label(dc,l,(220+j*48)+off,ww-220,18,actions[j],12,MUTED);button(dc,l,(238+j*48)+off,ww-96,36,listenKey==j?tr(71):key,listenKey==j,0);button(dc,l+ww-88,(238+j*48)+off,88,36,keyOK[j]?tr(72):tr(73),0,0);}
 label(dc,l,(395)+off,ww,22,tr(74),12,MUTED);
 label(dc,l,(424)+off,ww,22,tr(75),12,MUTED);
 label(dc,l,(460)+off,ww,22,status,12,MINT);
 }
 if(settings==4){
 label(dc,l,(97)+off,ww,20,tr(76),15,TEXT);
 int half=(ww-8)/2;
 const W *st[]={tr(77),tr(78),tr(79),tr(80)};
 for(int j=0;j<4;j++)button(dc,l+(j%2)*(half+8),(123+(j/2)*32)+off,half,29,st[j],style==j,0);
 for(int j=0;j<3;j++){W z[12];z[0]=0;num(z,j+1,1);cat(z,T(" px"),12);button(dc,l+j*(bw+4),(195)+off,bw,27,z,thickness==j+1,0);}
 button(dc,l,(229)+off,ww,28,dimSelection?tr(81):tr(82),dimSelection,0);
 label(dc,l,(267)+off,ww,21,tr(83),13,TEXT);
 int fw=(ww-12)/4;const W *fs[]={tr(84),tr(85),tr(86),tr(87)};
 for(int j=0;j<4;j++)button(dc,l+j*(fw+4),(293)+off,fw,29,fs[j],fillMode==j,0);
 button(dc,l,(329)+off,ww,30,fillMode==4?tr(88):tr(89),fillMode==4,0);
 W op[32];cp(op,tr(90),32);num(op,fillOpacity,1);cat(op,T("%"),32);label(dc,l,(367)+off,ww-100,24,op,12,TEXT);
 button(dc,l+ww-85,(365)+off,40,27,T("−"),0,0);button(dc,l+ww-41,(365)+off,40,27,T("+"),0,0);
 button(dc,l,(400)+off,half,28,tr(91),!tileMode,0);button(dc,l+half+8,(400)+off,half,28,tr(92),tileMode,0);
 int sizes[]={128,256,512,1024,2048};int sw=(ww-16)/5;for(int j=0;j<5;j++){W z[24];z[0]=0;num(z,sizes[j],1);cat(z,T("×"),24);num(z,sizes[j],1);button(dc,l+j*(sw+4),(434)+off,sw,27,z,tileSize==sizes[j],0);}
 int dw=ww-10,dh=max(20,min(height-510,160));if(fillMode==4&&customBmp){if((L)dw*customH>(L)dh*customW)dw=max(1,(L)dh*customW/customH);else dh=max(1,(L)dw*customH/customW);}
 R demo=rect(sc(l+(ww-dw)/2),sc((470)+off),sc(dw),sc(dh));fill(dc,demo,mix(FIELD,MINT,9));if(fillMode==4&&customBmp){H a=CreateCompatibleDC(dc),o=SelectObject(a,customBmp);AlphaBlend(dc,demo.l,demo.t,demo.r-demo.l,demo.b-demo.t,a,0,0,customW,customH,(U)(fillOpacity*255/100)<<16);SelectObject(a,o);DeleteDC(a);}else selectionFill(dc,demo);borderstyle(dc,demo,style,thickness,phase,MINT);
 }
 if(settings==5){
  label(dc,l,(91)+off,ww,24,tr(93),16,TEXT);
  const W* tn[]={T("Obsidian"),T("Midnight"),T("Pearl")};
  for(int j=0;j<3;j++){
   int xx=l+j*(bw+4);U b=j==0?RGB(20,21,24):j==1?RGB(17,22,31):RGB(239,240,242),pan=j==0?RGB(30,31,35):j==1?RGB(26,34,47):RGB(251,251,252),can=j==0?RGB(16,17,20):j==1?RGB(11,16,24):RGB(229,232,236),ac=accentColor(j,accent);
   roundbox(dc,rect(sc(xx),sc((124)+off),sc(bw),sc(116)),theme==j?SOFT:FIELD,theme==j?MINT:HAIR,sc(8));
   int bx=xx+9,by=132,bww=bw-18;roundbox(dc,rect(sc(bx),sc((by)+off),sc(bww),sc(76)),b,b,sc(5));fill(dc,rect(sc(bx+4),sc((by+4)+off),sc(bww-8),sc(9)),pan);
   int side=max(25,bww/4);fill(dc,rect(sc(bx+4),sc((by+17)+off),sc(side),sc(55)),pan);fill(dc,rect(sc(bx+side+8),sc((by+17)+off),sc(bww-side-12),sc(55)),can);
   for(int n=0;n<3;n++)fill(dc,rect(sc(bx+8),sc((by+22+n*8)+off),sc(max(8,side-9)),sc(2)),mix(pan,ac,35));
   roundbox(dc,rect(sc(bx+8),sc((by+51)+off),sc(side-8),sc(9)),ac,ac,sc(3));
   text(dc,rect(sc(xx+2),sc((210)+off),sc(bw-4),sc(28)),tn[j],sc(12),400,theme==j?MINT:TEXT,0x25);
  }
  sep(dc,l,(255)+off,ww);label(dc,l,(269)+off,ww,24,tr(94),14,TEXT);
  const W* an[]={tr(95),tr(96),tr(97),T("Vermilion"),T("Violet"),T("Mint")};
  int aw=(ww-25)/6;
  for(int j=0;j<6;j++){int xx=l+j*(aw+5),cx=xx+aw/2,cy=315;U col=accentColor(0,j);if(accent==j)circle(dc,sc(cx),sc((cy)+off),sc(19),MINT);circle(dc,sc(cx),sc((cy)+off),sc(16),col);if(accent==j)text(dc,rect(sc(cx-13),sc((cy-13)+off),sc(26),sc(26)),T("✓"),sc(16),600,RGB(21,24,29),0x25);text(dc,rect(sc(xx),sc((338)+off),sc(aw),sc(18)),an[j],sc(10),400,MUTED,0x25|0x8000);}
  sep(dc,l,(369)+off,ww);label(dc,l,(382)+off,ww,24,tr(212),14,TEXT);
  const W* in[]={T("Original"),T("Obsidian"),T("Cobalt"),T("Mono")};int cw=(ww-18)/4;
  for(int j=0;j<4;j++){int xx=l+j*(cw+6);roundbox(dc,rect(sc(xx),sc((416)+off),sc(cw),sc(116)),iconChoice==j?SOFT:FIELD,iconChoice==j?MINT:HAIR,sc(8));if(iconPreview[j])DrawIconEx(dc,sc(xx+(cw-64)/2),sc((423)+off),iconPreview[j],sc(64),sc(64),0,0,3);text(dc,rect(sc(xx+2),sc((491)+off),sc(cw-4),sc(22)),in[j],sc(12),400,iconChoice==j?MINT:TEXT,0x25);if(iconChoice==j)text(dc,rect(sc(xx),sc((512)+off),sc(cw),sc(16)),T("✓"),sc(12),600,MINT,0x25);}
  label(dc,l,(543)+off,ww,25,tr(213),12,MUTED);
 }
 if(settings==6){
 label(dc,l,(97)+off,ww,22,tr(100),16,TEXT);
 label(dc,l,(128)+off,ww,21,tr(101),12,MUTED);
 button(dc,l,(153)+off,(ww-8)/2,30,T("720p"),recQuality==0,0);button(dc,l+(ww+8)/2,(153)+off,(ww-8)/2,30,T("1080p"),recQuality==1,0);
 label(dc,l,(194)+off,ww,21,tr(102),12,MUTED);
 int fps[]={10,15,20,30,45,60};for(int j=0;j<6;j++){W z[16];z[0]=0;num(z,fps[j],1);cat(z,T(" FPS"),16);button(dc,l+(j%3)*(bw+4),(219+(j/3)*32)+off,bw,29,z,recFPS==fps[j],0);}
 label(dc,l,(292)+off,ww,21,tr(103),12,MUTED);
 const W *a[]={tr(104),tr(105),tr(106),tr(107)};int aw=(ww-12)/4;for(int j=0;j<4;j++)button(dc,l+j*(aw+4),(317)+off,aw,36,a[j],audioMode==j,0);
 label(dc,l,(365)+off,ww,20,tr(108),12,MUTED);
 button(dc,l,(392)+off,ww,32,tr(109),0,0);
 button(dc,l,(434)+off,ww,34,recording?tr(110):tr(111),0,1);
 label(dc,l,(475)+off,ww,20,folder,11,MUTED);if(lastRecord[0]&&!recording)button(dc,l,(502)+off,ww,27,tr(112),0,0);
 }
 label(dc,22,height-27,width-44,22,tr(208),11,MUTED);
}
