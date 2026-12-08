#include "../core/internal.h"
H tileBmp;static int cachedTile;H customBmp;U customW,customH;W customPath[1024];
int loadCustom(const W *path){H img=0,bmp=0;U w=0,h=0;if(!path[0]||GdipLoadImageFromFile(path,&img))return 0;
 if(GdipGetImageWidth(img,&w)||GdipGetImageHeight(img,&h)||!w||!h||w>10000||h>10000||GdipCreateHBITMAPFromBitmap(img,&bmp,0xff202020)){GdipDisposeImage(img);return 0;}GdipDisposeImage(img);
 if(tileBmp)DeleteObject(tileBmp);tileBmp=0;cachedTile=0;if(customBmp)DeleteObject(customBmp);customBmp=bmp;customW=w;customH=h;return 1;}
void chooseCustom(void){W p[1024];p[0]=0;OFN of;zero(&of,sizeof of);of.size=sizeof of;of.owner=hwnd;of.filter=(language==1?T("Зображення\0*.png;*.jpg;*.jpeg;*.bmp;*.gif\0Усі файли\0*.*\0\0"):language==2?T("Bilder\0*.png;*.jpg;*.jpeg;*.bmp;*.gif\0Alle Dateien\0*.*\0\0"):language==3?T("Obrazy\0*.png;*.jpg;*.jpeg;*.bmp;*.gif\0Wszystkie pliki\0*.*\0\0"):T("Images\0*.png;*.jpg;*.jpeg;*.bmp;*.gif\0All files\0*.*\0\0"));of.file=p;of.maxfile=1024;of.flags=0x1000|0x800|0x80000;if(GetOpenFileNameW(&of)){if(loadCustom(p)){cp(customPath,p,1024);fillMode=4;WritePrivateProfileStringW(T("Studio"),T("Image"),customPath,prefPath);}else error(tr(14));}}
/* Local HSV wheel, saturation radius, value and opacity controls. */
void selectionFill(H dc,R r){int w=r.r-r.l,h=r.b-r.t;if(fillMode==0||fillOpacity==0||w<=0||h<=0)return;
 H src=CreateCompatibleDC(dc);H bmp=0,old=0;
 U alpha=(U)(fillOpacity*255/100)<<16;
 if(fillMode==4&&customBmp){old=SelectObject(src,customBmp);
 if(!tileMode)AlphaBlend(dc,r.l,r.t,w,h,src,0,0,customW,customH,alpha);
 else {int tw=tileSize,th=max(1,(L)tileSize*customH/customW);th=min(4096,th);
 if(!tileBmp||cachedTile!=tw){if(tileBmp)DeleteObject(tileBmp);tileBmp=CreateCompatibleBitmap(dc,tw,th);cachedTile=tw;if(tileBmp){H t=CreateCompatibleDC(dc),o=SelectObject(t,tileBmp);SetStretchBltMode(t,4);StretchBlt(t,0,0,tw,th,src,0,0,customW,customH,0xCC0020);SelectObject(t,o);DeleteDC(t);}}
 if(tileBmp){SelectObject(src,tileBmp);for(int y=0;y<h;){int sy=((r.t+y)%th+th)%th,ch=min(th-sy,h-y);for(int x=0;x<w;){int sx=((r.l+x)%tw+tw)%tw,cw=min(tw-sx,w-x);AlphaBlend(dc,r.l+x,r.t+y,cw,ch,src,sx,sy,cw,ch,alpha);x+=cw;}y+=ch;}}}
 }
 else{int tile=fillMode==1?1:32;bmp=CreateCompatibleBitmap(dc,tile,tile);if(bmp){old=SelectObject(src,bmp);fill(src,rect(0,0,tile,tile),mix(BG,MINT,fillMode==1?35:12));if(fillMode==2){line(src,0,0,31,31,MINT,1);line(src,0,31,31,0,MINT,1);}if(fillMode==3){fill(src,rect(6,6,3,3),MINT);fill(src,rect(22,22,3,3),MINT);}if(tile==1)AlphaBlend(dc,r.l,r.t,w,h,src,0,0,1,1,alpha);else{SelectObject(src,old);old=0;H layer=CreateCompatibleDC(dc),pat=CreateCompatibleBitmap(dc,w,h),brush=CreatePatternBrush(bmp);if(layer&&pat&&brush){H before=SelectObject(layer,pat);R rr=rect(0,0,w,h);FillRect(layer,&rr,brush);AlphaBlend(dc,r.l,r.t,w,h,layer,0,0,w,h,alpha);SelectObject(layer,before);}if(brush)DeleteObject(brush);if(pat)DeleteObject(pat);if(layer)DeleteDC(layer);}}}

 if(old)SelectObject(src,old);if(bmp)DeleteObject(bmp);DeleteDC(src);}
static void dashededge(H dc,int x,int y,int dx,int dy,int length,int mode,int thick,int offset,U color){
 int dash=mode==3?max(2,thick+1):7,gap=mode==3?max(3,thick+2):5,period=dash+gap;
 H pen=CreatePen(0,thick,color),old=SelectObject(dc,pen);
 for(int i=-offset;i<length;i+=period){int a=max(0,i),b=min(length,i+dash);if(b>a){MoveToEx(dc,x+dx*a,y+dy*a,0);LineTo(dc,x+dx*b,y+dy*b);}}
 SelectObject(dc,old);DeleteObject(pen);
}
void borderstyle(H dc,R r,int mode,int thick,int phase,U color){
 if(r.r<=r.l||r.b<=r.t)return;
 if(mode==0){line(dc,r.l,r.t,r.r,r.t,color,thick);line(dc,r.r,r.t,r.r,r.b,color,thick);line(dc,r.r,r.b,r.l,r.b,color,thick);line(dc,r.l,r.b,r.l,r.t,color,thick);return;}
 if(mode==2){borderstyle(dc,r,0,thick,0,RGB(245,245,245));color=RGB(20,20,20);}
 int off=mode==2?phase%12:0;
 dashededge(dc,r.l,r.t,1,0,r.r-r.l,mode,thick,off,color);dashededge(dc,r.l,r.b,1,0,r.r-r.l,mode,thick,(mode==2?12-off:0),color);
 dashededge(dc,r.l,r.t,0,1,r.b-r.t,mode,thick,(mode==2?12-off:0),color);dashededge(dc,r.r,r.t,0,1,r.b-r.t,mode,thick,off,color);
}
H ovBack,ovDim,ovBufferDC,ovOld;
int setupOverlay(void){
 H dc=GetDC(0),a=CreateCompatibleDC(dc),b=CreateCompatibleDC(dc);ovBufferDC=CreateCompatibleDC(dc);ovBack=CreateCompatibleBitmap(dc,ow,oh);ovDim=CreateCompatibleBitmap(dc,ow,oh);
 if(!dc||!a||!b||!ovBufferDC||!ovBack||!ovDim){if(a)DeleteDC(a);if(b)DeleteDC(b);if(dc)ReleaseDC(0,dc);return 0;}
 ovOld=SelectObject(ovBufferDC,ovBack);H oa=SelectObject(a,ovshot),ob=SelectObject(b,ovDim);BitBlt(b,0,0,ow,oh,a,0,0,0xCC0020);
 if(dimSelection){H black=CreateCompatibleBitmap(dc,1,1),old=SelectObject(a,black);fill(a,rect(0,0,1,1),RGB(0,0,0));AlphaBlend(b,0,0,ow,oh,a,0,0,1,1,0x00640000);SelectObject(a,old);DeleteObject(black);}
 SelectObject(a,oa);SelectObject(b,ob);DeleteDC(a);DeleteDC(b);ReleaseDC(0,dc);return 1;
}
void freeOverlay(void){if(ovBufferDC){if(ovOld)SelectObject(ovBufferDC,ovOld);DeleteDC(ovBufferDC);}if(ovBack)DeleteObject(ovBack);if(ovDim)DeleteObject(ovDim);ovBufferDC=ovBack=ovDim=ovOld=0;}
void paintOverlay(H dc){
 H mem=ovBufferDC,src=CreateCompatibleDC(dc),old=SelectObject(src,ovDim?ovDim:ovshot);
 BitBlt(mem,0,0,ow,oh,src,0,0,0xCC0020);
 if(ovdrag){R r=sorted(ovstart,ovend);r.l=max(0,r.l);r.t=max(0,r.t);r.r=min(ow,r.r);r.b=min(oh,r.b);
 SelectObject(src,ovshot);if(r.r>r.l&&r.b>r.t)BitBlt(mem,r.l,r.t,r.r-r.l,r.b-r.t,src,r.l,r.t,0xCC0020);
 selectionFill(mem,r);borderstyle(mem,r,style,max(1,sc(thickness)),phase,MINT);W d[60];d[0]=0;num(d,max(0,r.r-r.l),1);cat(d,T(" × "),60);num(d,max(0,r.b-r.t),1);
 R size=rect(max(0,r.l),max(0,r.t-30),126,27);roundbox(mem,size,RGB(20,24,30),RGB(70,78,90),8);text(mem,size,d,15,400,RGB(240,242,245),0x25);
 }else{R box=rect(24,24,320,35);roundbox(mem,box,RGB(20,24,30),RGB(70,78,90),10);text(mem,box,tr(23),15,400,RGB(240,242,245),0x25);}
 SelectObject(src,old);DeleteDC(src);BitBlt(dc,0,0,ow,oh,mem,0,0,0xCC0020);
}

