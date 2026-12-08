#include "version.h"
/* MonitorSnap Studio per-user installer. Native Win32, no network. */
typedef unsigned short W;typedef unsigned int U;typedef unsigned long long Q;typedef long long L;typedef void* H;typedef int I;
#define API __attribute__((ms_abi))
#define A(ret,n,...) extern API ret n(__VA_ARGS__)
#define T(x) ((const W*)u##x)
#include "setup-lang.h"
typedef struct{I x,y;} P;typedef struct{I l,t,r,b;} R;
typedef struct{H hwnd;U msg;Q wp;L lp;U time;P pt;U priv;} MSG;
typedef struct{U size,style;L(API *proc)(H,U,Q,L);I clsExtra,wndExtra;H inst,icon,cursor,bg;const W*menu,*name;H small;} WC;
typedef struct{U d1;unsigned short d2,d3;unsigned char d4[8];} GUID;
A(H,GetModuleHandleW,const W*);A(U,GetModuleFileNameW,H,W*,U);A(const W*,GetCommandLineW,void);A(void,ExitProcess,U);A(U,GetLastError,void);A(H,CreateMutexW,H,I,const W*);A(I,CloseHandle,H);A(void,Sleep,U);
A(I,CreateDirectoryW,const W*,H);A(U,GetFileAttributesW,const W*);A(I,CopyFileW,const W*,const W*,I);A(I,MoveFileExW,const W*,const W*,U);A(I,DeleteFileW,const W*);A(I,RemoveDirectoryW,const W*);
A(H,CreateFileW,const W*,U,U,H,U,U,H);A(I,WriteFile,H,const void*,U,U*,H);A(U,GetTempPathW,U,W*);A(U,GetTempFileNameW,const W*,const W*,U,W*);
A(I,SHGetFolderPathW,H,I,H,U,W*);A(H,ShellExecuteW,H,const W*,const W*,const W*,const W*,I);
A(I,CoInitializeEx,H,U);A(void,CoUninitialize,void);A(I,CoCreateInstance,const GUID*,H,U,const GUID*,H*);
A(I,RegOpenKeyExW,H,const W*,U,U,H*);A(I,RegCreateKeyExW,H,const W*,U,W*,U,U,H,H*,U*);A(I,RegSetValueExW,H,const W*,U,U,const void*,U);A(I,RegQueryValueExW,H,const W*,U*,U*,void*,U*);A(I,RegDeleteValueW,H,const W*);A(I,RegDeleteKeyW,H,const W*);A(I,RegCloseKey,H);
A(H,CreateWindowExW,U,const W*,const W*,U,I,I,I,I,H,H,H,H);A(H,RegisterClassExW,WC*);A(H,GetStockObject,I);A(H,LoadCursorW,H,const W*);A(H,LoadIconW,H,const W*);A(H,CreateFontW,I,I,I,I,I,U,U,U,U,U,U,U,U,const W*);A(I,DeleteObject,H);A(I,SetProcessDPIAware,void);A(U,GetDpiForWindow,H);A(I,GetSystemMetrics,I);A(I,SetWindowPos,H,H,I,I,I,I,U);A(I,MoveWindow,H,I,I,I,I,I);A(I,AdjustWindowRectEx,R*,U,I,U);A(I,SetWindowTextW,H,const W*);A(L,SendMessageW,H,U,Q,L);A(I,ShowWindow,H,I);A(I,UpdateWindow,H);A(I,DestroyWindow,H);A(void,PostQuitMessage,I);A(I,GetMessageW,MSG*,H,U,U);A(I,TranslateMessage,const MSG*);A(L,DispatchMessageW,const MSG*);A(I,IsDialogMessageW,H,MSG*);A(L,DefWindowProcW,H,U,Q,L);A(I,MessageBoxW,H,const W*,const W*,U);A(I,EnableWindow,H,I);
A(I,GetWindowTextW,H,W*,I);A(I,InvalidateRect,H,const R*,I);A(H,CreateSolidBrush,U);A(H,CreatePen,I,I,U);A(H,SelectObject,H,H);A(I,RoundRect,H,I,I,I,I,I,I);A(I,FillRect,H,const R*,H);A(I,DrawTextW,H,const W*,I,R*,U);A(I,SetBkMode,H,I);A(U,SetBkColor,H,U);A(U,SetTextColor,H,U);A(I,MoveToEx,H,I,I,P*);A(I,LineTo,H,I,I);A(I,DwmSetWindowAttribute,H,U,const void*,U);
A(H,CreatePopupMenu,void);A(I,AppendMenuW,H,U,Q,const W*);A(I,TrackPopupMenu,H,U,I,I,I,H,const R*);A(I,DestroyMenu,H);A(I,GetWindowRect,H,R*);
A(U,GetFullPathNameW,const W*,U,W*,W**);A(H,SHBrowseForFolderW,void*);A(I,SHGetPathFromIDListW,H,W*);A(void,CoTaskMemFree,H);
typedef struct{H owner,root;W*display;const W*title;U flags;H cb;L lp;I image;} BI;
typedef struct{U type,id,item,action,state;H wnd,dc;R r;Q data;} DI;
#define RGB(r,g,b) ((U)(r)|((U)(g)<<8)|((U)(b)<<16))
static const U BG=RGB(25,27,31),FIELD=RGB(38,41,47),BORDER=RGB(64,67,75),TEXT=RGB(239,241,245),MUTED=RGB(163,170,182),ACC=RGB(126,188,224);
#include "payload.h"
static H langControls[3],langRows[4],installControls[11],btnBack;static int languagePage=1,expanded=0,optsLoaded=0;static H inst,win,chkStart,chkDesk,chkLaunch,btnInstall,txtStatus,font,big,langTitle,locked,pathEdit,btnBrowse,bgBrush,fieldBrush;static int opts[3]={0,0,1},done=0;static W previousRoot[520];
static W root[520],exe[600],uninst[600],menu[520],menuLink[600],desktopLink[600],self[600];static int dpi=96;
static const W* appName=T("MonitorSnap Studio");
static const W* runkey=T("Software\\Microsoft\\Windows\\CurrentVersion\\Run");
static const W* unkey=T("Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\MonitorSnapStudio");
static H hk(void){return (H)(L)(I)0x80000001;}
static int len(const W*s){int n=0;while(s[n])n++;return n;}
static void cp(W*d,const W*s,int n){int i=0;while(i<n-1&&s[i]){d[i]=s[i];i++;}d[i]=0;}
static void cat(W*d,const W*s,int n){int i=len(d);if(i<n)cp(d+i,s,n-i);}
static int eq(const W*a,const W*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static int ends(const W*s,const W*tail){int a=len(s),b=len(tail);return a>=b&&eq(s+a-b,tail);}
static int scale(int x){return x*dpi/96;}
A(U,GetEnvironmentVariableW,const W*,W*,U);A(U,GetPrivateProfileIntW,const W*,const W*,I,const W*);A(I,WritePrivateProfileStringW,const W*,const W*,const W*,const W*);
static W langPref[520];
static void languagePath(void){W d[520]={0};GetEnvironmentVariableW(T("LOCALAPPDATA"),d,480);if(!d[0])return;cat(d,T("\\MonitorSnap"),520);CreateDirectoryW(d,0);cp(langPref,d,520);cat(langPref,T("\\settings.ini"),520);}
static int storeLanguage(void){W value[2]={'0'+language,0};return langPref[0]&&WritePrivateProfileStringW(T("Studio"),T("Language"),value,langPref);}
static int dir(const W*p){return CreateDirectoryW(p,0)||(GetFileAttributesW(p)!=0xffffffffU&&(GetFileAttributesW(p)&16));}
static void appPaths(void){cp(exe,root,600);cat(exe,T("\\MonitorSnap.exe"),600);cp(uninst,root,600);cat(uninst,T("\\Uninstall.exe"),600);}
static int validRoot(const W*p){int n=len(p);if(n<4||n>450||!((p[0]>='A'&&p[0]<='Z')||(p[0]>='a'&&p[0]<='z'))||p[1]!=':'||p[2]!='\\')return 0;for(int i=3;i<n;i++)if(p[i]<32||p[i]=='"'||p[i]=='<'||p[i]=='>'||p[i]=='|'||p[i]=='?'||p[i]=='*'||p[i]==':')return 0;return 1;}
static int registeredRoot(W*out){H key=0;U n=1040,kind=0;out[0]=0;if(RegOpenKeyExW(hk(),unkey,0,1,&key))return 0;int ok=!RegQueryValueExW(key,T("InstallLocation"),0,&kind,out,&n)&&kind==1&&n<=1040;RegCloseKey(key);out[519]=0;if(!ok||!validRoot(out)){out[0]=0;return 0;}return 1;}
static void paths(void){W base[520]={0};if(SHGetFolderPathW(0,0x1c,0,0,base)!=0||!base[0])ExitProcess(1);cp(root,base,520);cat(root,T("\\Programs\\MonitorSnap Studio"),520);if(registeredRoot(previousRoot))cp(root,previousRoot,520);appPaths();if(SHGetFolderPathW(0,2,0,0,menu)==0){cp(menuLink,menu,600);cat(menuLink,T("\\MonitorSnap Studio.lnk"),600);}W desktop[520]={0};if(SHGetFolderPathW(0,0x10,0,0,desktop)==0){cp(desktopLink,desktop,600);cat(desktopLink,T("\\MonitorSnap Studio.lnk"),600);}GetModuleFileNameW(0,self,600);}
static int makeDirs(void){W p[520];cp(p,root,520);for(int i=3;p[i];i++)if(p[i]=='\\'){p[i]=0;int ok=dir(p);p[i]='\\';if(!ok)return 0;}return dir(p);}
static int choosePath(void){W typed[520]={0},full[520]={0};GetWindowTextW(pathEdit,typed,520);U n=GetFullPathNameW(typed,520,full,0);if(!validRoot(typed)||!n||n>=520||!validRoot(full)){MessageBoxW(win,tr(0),appName,0x30);return 0;}while(n>3&&full[n-1]=='\\')full[--n]=0;if(!validRoot(full))return 0;cp(root,full,520);appPaths();SetWindowTextW(pathEdit,root);return 1;}
static void browse(void){W display[260]={0},path[520]={0};BI b={win,0,display,tr(1),0x51,0,0,0};H id=SHBrowseForFolderW(&b);if(id){if(SHGetPathFromIDListW(id,path))SetWindowTextW(pathEdit,path);CoTaskMemFree(id);}}
static void cmdline(W*d,const W*p,const W*args){cp(d,T("\""),700);cat(d,p,700);cat(d,T("\""),700);if(args){cat(d,T(" "),700);cat(d,args,700);}}
static int setstr(H k,const W*n,const W*v){return !RegSetValueExW(k,n,0,1,v,(len(v)+1)*2);}
static int setnum(H k,const W*n,U v){return !RegSetValueExW(k,n,0,4,&v,4);}
static int startup(int enable){H k=0;if(RegCreateKeyExW(hk(),runkey,0,0,0,3,0,&k,0))return 0;W cmd[700];cmdline(cmd,exe,T("--tray"));int result;if(enable)result=setstr(k,appName,cmd);else {W old[700]={0};U n=sizeof old,kind=0;int rc=RegQueryValueExW(k,appName,0,&kind,old,&n);if(!rc&&kind==1&&eq(old,cmd))result=!RegDeleteValueW(k,appName);else result=1;}RegCloseKey(k);return result;}
static int startupOn(void){H k=0;int ok=0;W old[700]={0},cmd[700];U n=sizeof old,kind=0;cmdline(cmd,exe,T("--tray"));if(!RegOpenKeyExW(hk(),runkey,0,1,&k)){ok=!RegQueryValueExW(k,appName,0,&kind,old,&n)&&kind==1&&eq(old,cmd);RegCloseKey(k);}return ok;}
typedef U(API *Rel)(H);typedef I(API *QI)(H,const GUID*,H*);typedef I(API *SetW)(H,const W*);typedef I(API *Save)(H,const W*,I);
#define VT(h,n,typ) ((typ)(*(H**)(h))[n])
static const GUID cls={0x00021401,0,0,{0xc0,0,0,0,0,0,0,0x46}},iid={0x000214f9,0,0,{0xc0,0,0,0,0,0,0,0x46}},persist={0x0000010b,0,0,{0xc0,0,0,0,0,0,0,0x46}};
static int link(const W*p){if(!p[0])return 0;H sh=0,ps=0;if(CoCreateInstance(&cls,0,1,&iid,&sh)<0||!sh)return 0;int ok=VT(sh,20,SetW)(sh,exe)>=0&&VT(sh,9,SetW)(sh,root)>=0&&VT(sh,7,SetW)(sh,appName)>=0&&VT(sh,0,QI)(sh,&persist,&ps)>=0&&ps;if(ok)ok=VT(ps,6,Save)(ps,p,1)>=0;if(ps)VT(ps,2,Rel)(ps);VT(sh,2,Rel)(sh);return ok;}
static int regapp(void){H k=0;if(RegCreateKeyExW(hk(),unkey,0,0,0,2,0,&k,0))return 0;W cmd[700];cmdline(cmd,uninst,T("--uninstall"));int ok=setstr(k,T("DisplayName"),appName)&&setstr(k,T("DisplayVersion"),T("" MS_VERSION))&&setstr(k,T("Publisher"),T("MonitorSnap"))&&setstr(k,T("InstallLocation"),root)&&setstr(k,T("DisplayIcon"),exe)&&setstr(k,T("UninstallString"),cmd)&&setnum(k,T("NoModify"),1)&&setnum(k,T("NoRepair"),1)&&setnum(k,T("EstimatedSize"),(sizeof payload+1023)/1024+250);RegCloseKey(k);return ok;}
static int lockApp(void){locked=CreateMutexW(0,1,T("Local\\MonitorSnapStudio5"));if(!locked||GetLastError()==183){if(locked)CloseHandle(locked);locked=0;MessageBoxW(win,tr(2),appName,0x30);return 0;}return 1;}
static int writePayload(void){W tmp[600];cp(tmp,root,600);cat(tmp,T("\\MonitorSnap.new"),600);H f=CreateFileW(tmp,0x40000000,0,0,2,0x80,0);if(f==(H)(L)-1)return 0;U n=0;int ok=WriteFile(f,payload,sizeof payload,&n,0)&&n==sizeof payload;CloseHandle(f);if(ok)ok=MoveFileExW(tmp,exe,1|8);if(!ok)DeleteFileW(tmp);return ok;}
static void finishSetup(void){if(opts[2])ShellExecuteW(win,T("open"),exe,0,root,1);DestroyWindow(win);}
static void install(void){if(done){finishSetup();return;}if(!choosePath())return;if(!lockApp())return;
 int moving=previousRoot[0]&&!eq(root,previousRoot);if(moving&&MessageBoxW(win,tr(3),appName,0x24)!=6){CloseHandle(locked);locked=0;return;}
 if((!previousRoot[0]||moving)&&(GetFileAttributesW(exe)!=0xffffffffU||GetFileAttributesW(uninst)!=0xffffffffU)){CloseHandle(locked);locked=0;MessageBoxW(win,tr(4),appName,0x30);return;}
 EnableWindow(btnInstall,0);SetWindowTextW(txtStatus,tr(5));int ok=makeDirs()&&writePayload();if(ok&&!eq(self,uninst))ok=CopyFileW(self,uninst,0);if(ok)ok=link(menuLink);if(ok&&opts[1])ok=link(desktopLink);if(ok&&!opts[1]&&desktopLink[0]&&previousRoot[0])DeleteFileW(desktopLink);if(ok)ok=regapp();if(ok){if(moving&&!opts[0]){W target[600];cp(target,exe,600);cp(exe,previousRoot,600);cat(exe,T("\\MonitorSnap.exe"),600);startup(0);cp(exe,target,600);}ok=startup(opts[0]);if(ok)ok=storeLanguage();}
 if(ok&&moving){W old[600];cp(old,previousRoot,600);cat(old,T("\\MonitorSnap.exe"),600);DeleteFileW(old);cp(old,previousRoot,600);cat(old,T("\\Uninstall.exe"),600);DeleteFileW(old);/* Leave the old directory and all other files untouched. */}
 CloseHandle(locked);locked=0;if(!ok){SetWindowTextW(txtStatus,tr(6));MessageBoxW(win,tr(7),appName,0x10);EnableWindow(btnInstall,1);return;}done=1;EnableWindow(btnBack,0);EnableWindow(pathEdit,0);EnableWindow(btnBrowse,0);EnableWindow(chkStart,0);EnableWindow(chkDesk,0);SetWindowTextW(txtStatus,tr(8));SetWindowTextW(btnInstall,tr(9));EnableWindow(btnInstall,1);InvalidateRect(win,0,1);}
static int removeInstalled(void){if(!lockApp())return 0;int ok=1;if(GetFileAttributesW(exe)!=0xffffffffU&&!DeleteFileW(exe))ok=0;if(ok){if(GetFileAttributesW(uninst)!=0xffffffffU&&!DeleteFileW(uninst))ok=0;}if(ok){if(menuLink[0])DeleteFileW(menuLink);if(desktopLink[0])DeleteFileW(desktopLink);startup(0);RegDeleteKeyW(hk(),unkey);RemoveDirectoryW(root);}CloseHandle(locked);locked=0;return ok;}
static void uninstall(void){if(MessageBoxW(0,tr(10),appName,0x24)!=6)return;if(!lockApp())return;CloseHandle(locked);locked=0;W tmp[520],p[600],dst[600];if(!GetTempPathW(520,tmp)||!GetTempFileNameW(tmp,T("MSN"),0,p)){MessageBoxW(0,tr(11),appName,0x10);return;}cp(dst,p,600);cat(dst,T(".exe"),600);if(!MoveFileExW(p,dst,1)||!CopyFileW(self,dst,0)){DeleteFileW(p);DeleteFileW(dst);MessageBoxW(0,tr(12),appName,0x10);return;}if((L)ShellExecuteW(0,T("open"),dst,T("--remove"),0,1)<=32){DeleteFileW(dst);MessageBoxW(0,tr(13),appName,0x10);}}
static H control(const W*c,const W*t,U flags,int x,int y,int w,int h,int id,H f){H a=CreateWindowExW(0,c,t,0x50000000|flags,scale(x),scale(y),scale(w),scale(h),win,(H)(L)id,inst,0);SendMessageW(a,0x30,(Q)f,1);return a;}
static void paintButton(DI*d){if(!d||!d->dc)return;R r=d->r;H dc=d->dc;int id=d->id,check=id>=110&&id<=112,selected=d->state&1,disabled=d->state&4;int option=id>=130&&id<134,chosen=option&&id==130+language;int primary=id==100||id==125;U color=check?BG:primary?ACC:FIELD,fg=primary?RGB(18,36,48):TEXT;if(disabled){color=FIELD;fg=MUTED;}if(chosen)color=RGB(43,60,73);if(selected&&!check)color=primary?RGB(104,168,207):RGB(49,54,62);
 H b=CreateSolidBrush(color),p=CreatePen(0,1,check?BG:primary?color:BORDER),ob=SelectObject(dc,b),op=SelectObject(dc,p);FillRect(dc,&r,bgBrush);if(!check)RoundRect(dc,r.l,r.t,r.r,r.b,scale(9),scale(9));SelectObject(dc,op);SelectObject(dc,ob);DeleteObject(p);DeleteObject(b);
 W t[128]={0};GetWindowTextW(d->wnd,t,128);H old=SelectObject(dc,font);SetBkMode(dc,1);SetTextColor(dc,fg);
 if(check){int x=r.l+scale(1),y=(r.t+r.b-scale(18))/2;int on=opts[id-110];H f=CreateSolidBrush(on?ACC:FIELD),pn=CreatePen(0,1,on?ACC:BORDER),o1=SelectObject(dc,f),o2=SelectObject(dc,pn);RoundRect(dc,x,y,x+scale(18),y+scale(18),scale(4),scale(4));SelectObject(dc,o2);SelectObject(dc,o1);DeleteObject(f);DeleteObject(pn);if(on){H tick=CreatePen(0,scale(2),RGB(20,35,48)),ot=SelectObject(dc,tick);MoveToEx(dc,x+scale(4),y+scale(9),0);LineTo(dc,x+scale(8),y+scale(13));LineTo(dc,x+scale(14),y+scale(5));SelectObject(dc,ot);DeleteObject(tick);}r.l+=scale(27);DrawTextW(dc,t,-1,&r,0x24|0x800);}
 else if(option){r.l+=scale(15);r.r-=scale(24);DrawTextW(dc,t,-1,&r,0x24|0x800);if(chosen){R rr={r.r-scale(5),r.t,r.r+scale(20),r.b};SetTextColor(dc,ACC);DrawTextW(dc,T("✓"),-1,&rr,0x25);}}else if(id==120){r.l+=scale(14);r.r-=scale(30);DrawTextW(dc,t,-1,&r,0x24|0x800);int x=r.r+scale(14),y=(r.t+r.b)/2;H pen=CreatePen(0,scale(2),TEXT),op=SelectObject(dc,pen);MoveToEx(dc,x-scale(4),y-scale(2),0);LineTo(dc,x,y+scale(2));LineTo(dc,x+scale(4),y-scale(2));SelectObject(dc,op);DeleteObject(pen);}else DrawTextW(dc,t,-1,&r,0x25|0x800);SelectObject(dc,old);}
static void showInstall(void);static void showLanguage(void);static void expandLanguage(int on);
static void resizePage(int w,int h){R r={0,0,scale(w),scale(h)};AdjustWindowRectEx(&r,0x00ca0000,0,0);int ww=r.r-r.l,hh=r.b-r.t;SetWindowPos(win,0,(GetSystemMetrics(0)-ww)/2,(GetSystemMetrics(1)-hh)/2,ww,hh,0x14);}
static API L proc(H h,U m,Q w,L l){if(m==0x111){int id=w&65535;if(languagePage){if(id==120)expandLanguage(!expanded);else if(id>=130&&id<134&&expanded){language=id-130;SetWindowTextW(langControls[1],languageNames[language]);expandLanguage(0);}else if(id==125){showInstall();}return 0;}if(id==100)install();else if(id==101)DestroyWindow(h);else if(id==126&&!done){GetWindowTextW(pathEdit,root,520);for(int j=0;j<11;j++)if(installControls[j]){DestroyWindow(installControls[j]);installControls[j]=0;}showLanguage();}else if(id==103&&!done)browse();else if(id>=110&&id<=112&&!done){opts[id-110]=!opts[id-110];InvalidateRect((H)l,0,1);}return 0;}if(m==0x2b){paintButton((DI*)l);return 1;}if(m==0x138||m==0x133){SetBkMode((H)w,1);SetTextColor((H)w,TEXT);SetBkColor((H)w,m==0x133?FIELD:BG);return (L)(m==0x133?fieldBrush:bgBrush);}if(m==0x10){DestroyWindow(h);return 0;}if(m==2){PostQuitMessage(0);return 0;}return DefWindowProcW(h,m,w,l);}
API void mainCRTStartup(void){paths();languagePath();const W*cmd=GetCommandLineW();if(cmd&&(ends(cmd,T(" --remove"))||ends(cmd,T(" --uninstall")))&&langPref[0]){int n=GetPrivateProfileIntW(T("Studio"),T("Language"),0,langPref);language=n>=0&&n<LANG_COUNT?n:0;}if(cmd&&ends(cmd,T(" --remove"))){if(!previousRoot[0])ExitProcess(1);Sleep(850);int ok=0;for(int i=0;i<5;i++){if(removeInstalled()){ok=1;break;}Sleep(250);}MessageBoxW(0,ok?tr(14):tr(15),appName,ok?0x40:0x10);MoveFileExW(self,0,4);ExitProcess(ok?0:1);}if(cmd&&ends(cmd,T(" --uninstall"))){if(!previousRoot[0]||!eq(self,uninst)){MessageBoxW(0,tr(16),appName,0x30);ExitProcess(1);}uninstall();ExitProcess(0);}SetProcessDPIAware();I com=CoInitializeEx(0,2);bgBrush=CreateSolidBrush(BG);fieldBrush=CreateSolidBrush(FIELD);inst=GetModuleHandleW(0);WC wc={sizeof wc,0,proc,0,0,inst,LoadIconW(inst,(const W*)1),LoadCursorW(0,(const W*)32512),bgBrush,0,T("MonitorSnapSetup"),0};RegisterClassExW(&wc);win=CreateWindowExW(0,T("MonitorSnapSetup"),tr(17),0x00ca0000,0,0,370,200,0,0,inst,0);if(!win)ExitProcess(1);dpi=GetDpiForWindow(win);if(dpi<96)dpi=96;I dark=1,corner=2;DwmSetWindowAttribute(win,20,&dark,4);DwmSetWindowAttribute(win,33,&corner,4);DwmSetWindowAttribute(win,35,&BG,4);DwmSetWindowAttribute(win,36,&TEXT,4);DwmSetWindowAttribute(win,34,&BORDER,4);R r={0,0,scale(370),scale(174)};AdjustWindowRectEx(&r,0x00ca0000,0,0);int w=r.r-r.l,h=r.b-r.t;SetWindowPos(win,0,(GetSystemMetrics(0)-w)/2,(GetSystemMetrics(1)-h)/2,w,h,0x14);
 font=CreateFontW(-scale(14),0,0,0,400,0,0,0,1,0,0,5,0,T("Segoe UI"));big=CreateFontW(-scale(25),0,0,0,600,0,0,0,1,0,0,5,0,T("Segoe UI"));
 langTitle=CreateFontW(-scale(19),0,0,0,500,0,0,0,1,0,0,5,0,T("Segoe UI"));
 showLanguage();
 ShowWindow(win,5);UpdateWindow(win);MSG m;while(GetMessageW(&m,0,0,0)>0){if(!IsDialogMessageW(win,&m)){TranslateMessage(&m);DispatchMessageW(&m);}}DeleteObject(font);DeleteObject(big);DeleteObject(langTitle);DeleteObject(bgBrush);DeleteObject(fieldBrush);if(com>=0)CoUninitialize();ExitProcess(0);}

static void expandLanguage(int on){
 if(on==expanded)return;expanded=on;
 if(on){resizePage(370,310);MoveWindow(langControls[2],scale(20),scale(253),scale(330),scale(36),1);for(int j=0;j<4;j++)langRows[j]=control(T("BUTTON"),languageNames[j],0x1000b,20,104+j*35,330,32,130+j,font);}
 else{for(int j=0;j<4;j++)if(langRows[j]){DestroyWindow(langRows[j]);langRows[j]=0;}MoveWindow(langControls[2],scale(20),scale(117),scale(330),scale(36),1);resizePage(370,174);}
 InvalidateRect(win,0,1);
}
static void showLanguage(void){languagePage=1;expanded=0;SetWindowTextW(win,T("MonitorSnap Studio · Setup"));resizePage(370,174);
 langControls[0]=control(T("STATIC"),T("Select language"),0,20,15,330,32,0,langTitle);
 langControls[1]=control(T("BUTTON"),languageNames[language],0x1000b,20,62,330,36,120,font);
 langControls[2]=control(T("BUTTON"),T("Continue"),0x1000b,20,117,330,36,125,font);
 InvalidateRect(win,0,1);
}
static void showInstall(void){if(expanded)expandLanguage(0);for(int j=0;j<3;j++){if(langControls[j])DestroyWindow(langControls[j]);langControls[j]=0;}languagePage=0;SetWindowTextW(win,tr(17));resizePage(620,404);
 installControls[0]=control(T("STATIC"),tr(18),0,24,22,572,37,0,big);installControls[1]=control(T("STATIC"),tr(19),0,24,68,572,24,0,font);installControls[2]=control(T("STATIC"),tr(20),0,24,109,572,22,0,font);
 installControls[3]=pathEdit=control(T("EDIT"),root,0x10080,24,139,456,32,104,font);SendMessageW(pathEdit,0xc5,449,0);SendMessageW(pathEdit,0xd3,3,scale(8)|((Q)scale(8)<<16));installControls[4]=btnBrowse=control(T("BUTTON"),tr(21),0x1000b,490,136,106,36,103,font);
 installControls[5]=chkDesk=control(T("BUTTON"),tr(22),0x1000b,24,195,572,28,111,font);installControls[6]=chkStart=control(T("BUTTON"),tr(23),0x1000b,24,232,572,28,110,font);installControls[7]=chkLaunch=control(T("BUTTON"),tr(24),0x1000b,24,269,572,28,112,font);if(!optsLoaded){opts[0]=startupOn();optsLoaded=1;}installControls[8]=txtStatus=control(T("STATIC"),tr(25),0,24,312,572,23,0,font);installControls[9]=btnBack=control(T("BUTTON"),tr(27),0x1000b,24,344,144,43,126,font);installControls[10]=btnInstall=control(T("BUTTON"),tr(26),0x1000b,180,344,416,43,100,font);InvalidateRect(win,0,1);}
