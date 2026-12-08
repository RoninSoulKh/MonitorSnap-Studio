#include "../core/internal.h"
H brandIcon(int id,int size){return LoadImageW(inst,(const W*)(Q)(id+1),1,size,size,0x8000);}
void titleStyle(void){if(!hwnd)return;I dark=theme!=2,corner=2;DwmSetWindowAttribute(hwnd,20,&dark,4);DwmSetWindowAttribute(hwnd,33,&corner,4);DwmSetWindowAttribute(hwnd,35,&BG,4);DwmSetWindowAttribute(hwnd,36,&TEXT,4);DwmSetWindowAttribute(hwnd,34,&HAIR,4);}
U accentColor(int t,int a){
 static const U dark[]={RGB(175,192,218),RGB(125,186,226),RGB(224,179,127),RGB(244,111,86),RGB(167,151,238),RGB(112,203,163)};
 static const U light[]={RGB(60,87,132),RGB(0,108,163),RGB(145,91,38),RGB(176,53,34),RGB(105,75,165),RGB(31,114,80)};
 return t==2?light[a]:dark[a];
}
void settheme(void){
 U old=MINT;
 if(theme==0){BG=RGB(20,21,24);CHROME=RGB(25,26,30);PANEL=RGB(30,31,35);FIELD=RGB(39,40,45);BORDER=RGB(57,59,64);HAIR=RGB(41,43,48);CANVAS=RGB(16,17,20);TEXT=RGB(237,239,242);MUTED=RGB(155,160,170);}
 else if(theme==1){BG=RGB(17,22,31);CHROME=RGB(21,28,40);PANEL=RGB(26,34,47);FIELD=RGB(34,44,59);BORDER=RGB(56,70,87);HAIR=RGB(40,51,65);CANVAS=RGB(11,16,24);TEXT=RGB(231,238,249);MUTED=RGB(154,170,191);}
 else{BG=RGB(239,240,242);CHROME=RGB(246,247,248);PANEL=RGB(251,251,252);FIELD=RGB(233,235,238);BORDER=RGB(210,214,221);HAIR=RGB(222,225,229);CANVAS=RGB(229,232,236);TEXT=RGB(30,35,43);MUTED=RGB(91,102,118);}
 MINT=accentColor(theme,accent);
 DARK=theme==2?RGB(255,255,255):RGB(21,27,35);SOFT=mix(FIELD,MINT,12);
 if(ink==old||ink==RGB(75,215,172))ink=MINT;
 if(brush)DeleteObject(brush);brush=CreateSolidBrush(FIELD);if(hwnd){titleStyle();InvalidateRect(hwnd,0,0);}}
void updateBrand(void){
 H b=brandIcon(iconChoice,sc(32)),sm=brandIcon(iconChoice,sc(16));
 if(!b)b=LoadIconW(inst,(const W*)1);if(!b)b=LoadIconW(0,(const W*)32512);
 icon=b;smallIcon=sm?sm:b;recordIcon=brandIcon(4,sc(16));
 if(hwnd){SendMessageW(hwnd,0x80,1,(L)icon);SendMessageW(hwnd,0x80,0,(L)smallIcon);}
 if(trayOK){ni.flags=2;ni.icon=recording&&recordIcon?recordIcon:smallIcon;Shell_NotifyIconW(1,&ni);ni.flags=7;}
}
