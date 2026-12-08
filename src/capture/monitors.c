#include "../core/internal.h"
#include "../platform/display_config.h"

static W lower(W c) { return c>='A'&&c<='Z' ? c+32 : c; }
static int sameName(const W *a,const W *b) {
    while(*a && lower(*a)==lower(*b)) { a++; b++; }
    return lower(*a)==lower(*b);
}
static int exactName(const W *a,const W *b) {
    while(*a && *a==*b) { a++; b++; }
    return *a==*b;
}
static int starts(const W *a,const W *b) {
    while(*b) { if(lower(*a++)!=lower(*b++)) return 0; }
    return 1;
}
static int meaningful(const W *s) {
    return s[0]&&!starts(s,T("Generic "))&&!sameName(s,T("Monitor"))
        &&!starts(s,T("PnP Monitor"))&&!starts(s,T("Non-PnP Monitor"));
}

/* Prefer the friendly target name supplied by the display driver/EDID.
   Match the active path by GDI source name, not the order of display enumeration. */
static int ccdName(const W *gdi,W *name,W *path) {
    static DisplayPath paths[128];
    static DisplayMode modes[256];
    for(int attempt=0;attempt<3;attempt++) {
        U pn=0,mn=0;
        if(GetDisplayConfigBufferSizes(2,&pn,&mn)||!pn||pn>128||mn>256) return 0;
        I result=QueryDisplayConfig(2,&pn,paths,&mn,modes,0);
        if(result==122) continue; /* configuration changed, retry */
        if(result||pn>128) return 0;
        for(U i=0;i<pn;i++) {
            DisplayPath *p=&paths[i];
            if(!p->target.available) continue;
            DisplaySourceName source;
            zero(&source,sizeof source);
            source.header=(DisplayHeader){1,sizeof source,p->source.adapter,p->source.id};
            if(DisplayConfigGetDeviceInfo(&source.header)) continue;
            source.name[31]=0;
            if(!sameName(source.name,gdi)) continue;
            DisplayTargetName target;
            zero(&target,sizeof target);
            target.header=(DisplayHeader){2,sizeof target,p->target.adapter,p->target.id};
            if(DisplayConfigGetDeviceInfo(&target.header)) continue;
            target.name[63]=target.path[127]=0;
            cp(name,target.name,128);cp(path,target.path,128);
            return 1;
        }
        return 0;
    }
    return 0;
}

static const W *brandForCode(const W *s) {
    static const struct { const W *code,*name; } brands[]={
        {T("AUS"),T("ASUS")},{T("ACR"),T("ACER")},{T("DEL"),T("DELL")},
        {T("GSM"),T("LG")},{T("SAM"),T("SAMSUNG")},{T("BNQ"),T("BENQ")},
        {T("AOC"),T("AOC")},{T("MSI"),T("MSI")},{T("LEN"),T("LENOVO")},
        {T("PHL"),T("PHILIPS")},{T("HWP"),T("HP")},{T("HPN"),T("HP")},
        {T("VSC"),T("VIEWSONIC")},{T("SDC"),T("SAMSUNG")},
        {T("IVM"),T("IIYAMA")}
    };
    if(len(s)<3) return 0;
    for(U i=0;i<sizeof brands/sizeof brands[0];i++)
        if(eq3(s,brands[i].code)) return brands[i].name;
    return 0;
}

/* Local hash of the monitor interface identity; never store its raw serial/path.
   An unidentified monitor has no persistent override, to avoid mixing displays. */
static void makeNameKey(Monitor *m,const W *identity) {
    if(!identity[0]) return;
    Q hash=14695981039346656037ULL;
    for(;*identity;identity++) {
        W c=lower(*identity);
        hash=(hash^(c&255))*1099511628211ULL;
        hash=(hash^(c>>8))*1099511628211ULL;
    }
    cp(m->nameKey,T("Name_"),24);
    const W *hex=T("0123456789abcdef");
    for(int i=0;i<16;i++)m->nameKey[5+i]=hex[(hash>>(60-4*i))&15];
    m->nameKey[21]=0;
}
void monitorCommitName(Monitor *m,const W *value) {
    const W *chosen=value[0]?value:m->autoBrand;
    if(exactName(chosen,m->brand))return;
    cp(m->brand,chosen,80);
    if(prefPath[0]&&m->nameKey[0]) {
        const W *saved=exactName(chosen,m->autoBrand)?0:chosen;
        WritePrivateProfileStringW(T("MonitorNames"),m->nameKey,saved,prefPath);
    }
}

API I enumMon(H handle,H dc,R *unused,L data) {
    (void)dc;(void)unused;(void)data;if(nm>=32)return 0;
    MI mi;DD dd;zero(&mi,sizeof mi);mi.cb=sizeof mi;
    if(!GetMonitorInfoW(handle,&mi))return 1;
    Monitor *m=&monitors[nm];int i=nm++;
    m->handle=handle;m->bounds=mi.monitor;
    cp(m->model,mi.device,128);cp(m->autoBrand,T("MONITOR"),80);
    W friendly[128]={0},identity[128]={0},hardware[128]={0};
    zero(&dd,sizeof dd);dd.cb=sizeof dd;
    if(EnumDisplayDevicesW(mi.device,0,&dd,0)) {
        cp(hardware,dd.id,128);cp(m->model,dd.desc,128);
    }
    ccdName(mi.device,friendly,identity);
    if(!identity[0]) {
        zero(&dd,sizeof dd);dd.cb=sizeof dd;
        if(EnumDisplayDevicesW(mi.device,0,&dd,1)&&starts(dd.id,T("\\\\?\\")))cp(identity,dd.id,128);
    }
    const W *code=hardware;while(*code&&*code!='\\')code++;if(*code)code++;
    const W *known=brandForCode(code);
    if(meaningful(friendly))cp(m->model,friendly,128);
    if(known)cp(m->autoBrand,known,80);
    else if(meaningful(m->model)&&!sameName(m->model,mi.device))cp(m->autoBrand,m->model,80);
    else if(len(code)>=3) {
        W shortCode[4]={code[0],code[1],code[2],0};cp(m->autoBrand,shortCode,80);
    }
    cp(m->brand,m->autoBrand,80);
    makeNameKey(m,identity);
    if(prefPath[0]&&m->nameKey[0]) {
        W alias[80]={0};
        GetPrivateProfileStringW(T("MonitorNames"),m->nameKey,T(""),alias,80,prefPath);
        if(alias[0])cp(m->brand,alias,80);
    }
    if(mi.flags&1)mon=i;
    return 1;
}
