#define _GNU_SOURCE
#include <stdio.h>
#include <signal.h>
#include <ucontext.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>
typedef uint16_t W;typedef uint32_t U;typedef uint64_t Q;typedef void* H;
#define MS __attribute__((ms_abi))
static unsigned char *image;
static MS Q(*wnd)(H,U,Q,Q);
static int preservedPath,menuItems,menuOpened,smallSize,bigSize,defaultEnglish,headingSeen,chosenLang,langStored,localized,englishFirst;static int runmode,createN,regN,linkN,launchN,writeN,delN,removeN,bad;static FILE *payloadFile;
static W installedRun[700];
static int wlen(const W*p){int n=0;while(p[n])n++;return n;}
static int weq(const W*a,const W*b){while(*a&&*b&&*a==*b){a++;b++;}return *a==*b;}
#define WT(s) ((const W*)u##s)
static void wcopy(W*d,const W*s){memcpy(d,s,(wlen(s)+1)*2);}
static uint32_t u32(void *p){uint32_t a;memcpy(&a,p,4);return a;}
static uint16_t u16(void *p){uint16_t a;memcpy(&a,p,2);return a;}
static uint64_t u64(void *p){uint64_t a;memcpy(&a,p,8);return a;}
static MS Q okay(void){return 1;}
static MS Q none(void){return 0;}
static MS void leave(U code){printf("mode=%d code=%u controls=%d writes=%d registry=%d links=%d launches=%d deletes=%d remove=%d bad=%d\n",runmode,code,createN,writeN,regN,linkN,launchN,delN,removeN,bad);printf("language=%d saved=%d localized=%d English first=%d\n",chosenLang,langStored,localized,englishFirst);exit(code||bad||(!runmode&&(createN<14||!preservedPath||menuItems!=8||menuOpened!=2||smallSize<2||bigSize!=2||!defaultEnglish||!headingSeen||langStored!=1||!localized||!englishFirst||writeN!=1||regN<8||linkN!=2||launchN!=1))||(runmode==1&&(delN!=4||removeN!=1))||(runmode==2&&launchN!=1));}
static MS const W* cmdline(void){return runmode==1?WT("setup.exe --remove"):runmode==2?WT("setup.exe --uninstall"):WT("setup.exe");}
static MS int folder(H h,int c,H t,U f,W *out){wcopy(out,c==0x1c?WT("C:\\Users\\Test\\AppData\\Local"):c==2?WT("C:\\Start Menu\\Programs"):WT("C:\\Users\\Test\\Desktop"));return 0;}
static MS U modulepath(H h,W*p,U n){wcopy(p,runmode==2?WT("D:\\Tools\\MonitorSnap Studio\\Uninstall.exe"):WT("C:\\Temp\\Setup.exe"));return wlen(p);}
static MS int regclass(unsigned char*p){wnd=(void*)u64(p+8);return 1;}
static MS H create(U x,const W*cls,const W*title,U st,int a,int b,int c,int d,H par,H m,H inst,H param){createN++;if(m==(H)104&&weq(title,WT("D:\\Tools\\MonitorSnap Studio")))preservedPath++;if((uintptr_t)m>=130&&(uintptr_t)m<134)menuItems++;if(weq(title,WT("Select language")))headingSeen=1;if(m==(H)120&&weq(title,WT("English")))defaultEnglish=1;if(createN==1&&weq(title,WT("MonitorSnap Studio · Setup")))englishFirst=1;if(weq(title,(const W*[]){WT("Install MonitorSnap"),WT("Встановлення MonitorSnap"),WT("MonitorSnap installieren"),WT("Zainstaluj MonitorSnap")}[chosenLang]))localized=1;return m?m:(H)(uintptr_t)(0x200+createN);}
static MS int dpi(H h){return 96;}
static MS Q send(H h,U m,Q w,Q l){if(m==0xf0)return 1;return 0;}
static MS int append(H m,U flags,Q id,const W*name){menuItems++;if(id!=129+menuItems)bad=1;return 1;}
static MS int popup(H m,U flags,int x,int y,int r,H win,H rect){menuOpened++;return 130+chosenLang;}
static MS int pos(H h,H after,int x,int y,int w,int he,U flags){if(w==370&&he==174)smallSize++;if(w==370&&he==310)menuOpened++;if(w==620&&he==404)bigSize++;return 1;}
static MS int msg(void*m,H h,U a,U b){wnd((H)0x201,0x111,120,120);wnd((H)0x201,0x111,130+(chosenLang+1)%4,130+(chosenLang+1)%4);wnd((H)0x201,0x111,125,125);wnd((H)0x201,0x111,110,110);wnd((H)0x201,0x111,111,111);wnd((H)0x201,0x111,126,126);wnd((H)0x201,0x111,120,120);wnd((H)0x201,0x111,130+chosenLang,130+chosenLang);wnd((H)0x201,0x111,125,125);wnd((H)0x201,0x111,100,100);wnd((H)0x201,0x111,100,100);return 0;}
static MS int box(H h,const W*t,const W*title,U f){return (f&0xf)==4?6:1;}
static MS int metric(int n){return n?1080:1920;}
static MS int regcreate(H h,const W*p,U r,W*c,U o,U a,H s,H*out,U*disp){*out=(H)0x501;return 0;}
static MS int regopen(H h,const W*p,U r,U a,H*out){*out=(H)0x501;return 0;}
static MS int regset(H h,const W*n,U r,U k,const void*v,U cb){regN++;if(weq(n,WT("MonitorSnap Studio"))){const W*str=v;if(!weq(str,WT("\"D:\\Tools\\MonitorSnap Studio\\MonitorSnap.exe\" --tray")))bad=1;wcopy(installedRun,str);}return 0;}
static MS int regquery(H h,const W*n,U*r,U*kind,void*v,U*cb){if(weq(n,WT("InstallLocation"))){if(!runmode)return 2;const W*loc=WT("D:\\Tools\\MonitorSnap Studio");*kind=1;wcopy(v,loc);*cb=(wlen(loc)+1)*2;return 0;}if(runmode==1)wcopy(installedRun,WT("\"D:\\Tools\\MonitorSnap Studio\\MonitorSnap.exe\" --tray"));if(!installedRun[0])return 2;*kind=1;memcpy(v,installedRun,(wlen(installedRun)+1)*2);return 0;}
static MS int gettxt(H h,W*p,int n){wcopy(p,WT("D:\\Tools\\MonitorSnap Studio"));return wlen(p);}
static MS U fullpath(const W*p,U n,W*out,W**tail){wcopy(out,p);return wlen(out);}
static MS U getenvMock(const W*k,W*out,U cap){wcopy(out,WT("C:\\Users\\Test\\AppData\\Local"));return wlen(out);}
static MS int writepref(const W*s,const W*k,const W*v,const W*p){if(!weq(s,WT("Studio"))||!weq(k,WT("Language"))||!weq(p,WT("C:\\Users\\Test\\AppData\\Local\\MonitorSnap\\settings.ini"))||v[0]!='0'+chosenLang||v[1]){bad=1;return 0;}langStored++;return 1;}
static MS U readpref(const W*s,const W*k,int d,const W*p){return chosenLang;}
static MS int regdelete(H h,const W*n){return 0;}
static MS H fileopen(const W*p,U a,U s,H sec,U d,U f,H t){payloadFile=fopen("installed-payload.exe","wb");return payloadFile;}
static MS int writefile(H f,const void*b,U n,U*out,H ov){*out=fwrite(b,1,n,payloadFile);writeN++;return *out==n;}
static MS int closehandle(H h){if(h==payloadFile){fclose(payloadFile);payloadFile=0;}return 1;}
static MS U attrs(const W*p){return runmode==1?0:0xffffffffU;}
static MS int del(const W*p){delN++;return 1;}
static MS int rmdirMock(const W*p){removeN++;return 1;}
static MS H shell(H h,const W*op,const W*path,const W*params,const W*dir,int show){launchN++;if(!runmode&&!weq(path,WT("D:\\Tools\\MonitorSnap Studio\\MonitorSnap.exe")))bad=1;return (H)33;}
static MS U temp(H n,W*out){wcopy(out,WT("C:\\Temp\\"));return 8;}
static MS U tempname(const W*p,const W*prefix,U u,W*out){wcopy(out,WT("C:\\Temp\\MSN1.tmp"));return 1;}
static void *lv[21],*pv[7];static void **lo=lv,**po=pv;
static MS int qi(H h,H iid,H*out){*out=&po;return 0;}
static MS int setW(H h,const W*p){return 0;}
static MS int save(H h,const W*p,int f){linkN++;return 0;}
static MS int cocreate(H cls,H outer,U mode,H iid,H*out){lv[20]=lv[9]=lv[7]=setW;lv[0]=qi;lv[2]=pv[2]=none;pv[6]=save;*out=&lo;return 0;}
static void *resolve(const char*n){
#define CASE(x,f) if(!strcmp(n,#x))return f
CASE(AppendMenuW,append);CASE(TrackPopupMenu,popup);CASE(SetWindowPos,pos);CASE(GetEnvironmentVariableW,getenvMock);CASE(GetPrivateProfileIntW,readpref);CASE(WritePrivateProfileStringW,writepref);CASE(GetWindowTextW,gettxt);CASE(GetFullPathNameW,fullpath);CASE(GetCommandLineW,cmdline);CASE(GetModuleFileNameW,modulepath);CASE(SHGetFolderPathW,folder);CASE(RegisterClassExW,regclass);CASE(CreateWindowExW,create);CASE(GetDpiForWindow,dpi);CASE(GetSystemMetrics,metric);CASE(SendMessageW,send);CASE(GetMessageW,msg);CASE(MessageBoxW,box);CASE(GetLastError,none);CASE(RegCreateKeyExW,regcreate);CASE(RegOpenKeyExW,regopen);CASE(RegSetValueExW,regset);CASE(RegQueryValueExW,regquery);CASE(RegDeleteValueW,regdelete);CASE(RegDeleteKeyW,regdelete);CASE(RegCloseKey,none);CASE(CreateFileW,fileopen);CASE(WriteFile,writefile);CASE(CloseHandle,closehandle);CASE(GetFileAttributesW,attrs);CASE(DeleteFileW,del);CASE(RemoveDirectoryW,rmdirMock);CASE(ShellExecuteW,shell);CASE(GetTempPathW,temp);CASE(GetTempFileNameW,tempname);CASE(CoCreateInstance,cocreate);CASE(ExitProcess,leave);return okay;
}
static void crash(int sig,siginfo_t*i,void *ctx){ucontext_t*u=ctx;fprintf(stderr,"SIGNAL %d fault=%p rip=%llx delta=%llx rsp=%llx\n",sig,i->si_addr,(unsigned long long)u->uc_mcontext.gregs[REG_RIP],(unsigned long long)(u->uc_mcontext.gregs[REG_RIP]-(uintptr_t)image),(unsigned long long)u->uc_mcontext.gregs[REG_RSP]);_Exit(128+sig);}
int main(int argc,char **argv){struct sigaction sa={.sa_sigaction=crash,.sa_flags=SA_SIGINFO};sigaction(SIGSEGV,&sa,0);sigaction(SIGILL,&sa,0);setbuf(stdout,0);if(argc>2)runmode=atoi(argv[2]);if(argc>3)chosenLang=atoi(argv[3]);FILE*f=fopen(argv[1],"rb");if(!f)return 1;fseek(f,0,SEEK_END);size_t n=ftell(f);rewind(f);unsigned char *b=malloc(n);fread(b,1,n,f);fclose(f);unsigned char *pe=b+u32(b+60),*opt=pe+24,*sh=opt+u16(pe+20);uint32_t size=u32(opt+56);image=mmap(0,size,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);if(image==MAP_FAILED)return 2;memcpy(image,b,u32(opt+60));for(int i=0;i<u16(pe+6);i++,sh+=40){if(u32(sh+16))memcpy(image+u32(sh+12),b+u32(sh+20),u32(sh+16));}/* Apply PE64 base relocations for test mapping at a nonpreferred address. */
uint32_t rv=u32(opt+112+8*5),rs=u32(opt+116+8*5);
uint64_t delta=(uintptr_t)image-u64(opt+24);
for(uint32_t off=0;rv&&off+8<=rs;){unsigned char *blk=image+rv+off;U page=u32(blk),sz=u32(blk+4);if(sz<8||off+sz>rs)break;for(U j=8;j+2<=sz;j+=2){U x=u16(blk+j);if((x>>12)==10){Q *v=(Q*)(image+page+(x&4095));*v+=delta;}}off+=sz;}
unsigned char *id=image+u32(opt+112+8);for(;u32(id);id+=20){Q*look=(Q*)(image+u32(id)),*iat=(Q*)(image+u32(id+16));for(;*look;look++,iat++)*iat=(Q)resolve((char*)image+*look+2);}fprintf(stderr,"mapped %p, entry=%x\n",image,u32(opt+16));void(MS *entry)(void)=(void*)(image+u32(opt+16));entry();return 1;}
