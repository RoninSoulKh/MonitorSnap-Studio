#include "../core/internal.h"
int min(int a,int b){return a<b?a:b;} int max(int a,int b){return a>b?a:b;}
void zero(void*p,U n){unsigned char *d=p;while(n--)*d++=0;}
void cp(W*d,const W*s,int cap){int i=0;while(i<cap-1&&s[i]){d[i]=s[i];i++;}d[i]=0;}
void cat(W*d,const W*s,int cap){int i=0;while(i<cap&&d[i])i++;if(i<cap)cp(d+i,s,cap-i);}
const W* runkey=T("Software\\Microsoft\\Windows\\CurrentVersion\\Run");
int eq3(const W*a,const W*b){return a[0]==b[0]&&a[1]==b[1]&&a[2]==b[2];}
int len(const W*s){int n=0;while(s[n])n++;return n;}
void num(W*d,int n,int digits){W b[16];int i=0;do{b[i++]=(W)('0'+n%10);n/=10;}while(n||i<digits);int j=len(d);while(i)d[j++]=b[--i];d[j]=0;}
U mix(U a,U b,int amount){U c=0;for(int i=0;i<3;i++){int aa=(a>>(i*8))&255,bb=(b>>(i*8))&255;c|=(U)((aa*(100-amount)+bb*amount)/100)<<(i*8);}return c;}
int sc(int n){return n*dpi/96;}
R rect(int x,int y,int w,int h){R r={x,y,x+w,y+h};return r;}
int inside(R r,P p){return p.x>=r.l&&p.x<r.r&&p.y>=r.t&&p.y<r.b;}
R sorted(P a,P b){R r={min(a.x,b.x),min(a.y,b.y),max(a.x,b.x),max(a.y,b.y)};return r;}
