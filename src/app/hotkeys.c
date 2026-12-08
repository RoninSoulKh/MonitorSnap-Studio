#include "../core/internal.h"

void keylabel(int id,W*out){out[0]=0;U m=keyMods[id],v=keyVK[id];if(m&2)cat(out,T("Ctrl + "),80);if(m&1)cat(out,T("Alt + "),80);if(m&4)cat(out,T("Shift + "),80);if(m&8)cat(out,T("Win + "),80);
 W t[48];t[0]=0;if(v>=112&&v<=135){cp(t,T("F"),48);num(t,v-111,1);}else if((v>=65&&v<=90)||(v>=48&&v<=57)){t[0]=(W)v;t[1]=0;}
 else{U scan=MapVirtualKeyW(v,0);if(v==0x2d||v==0x2e||v==0x25||v==0x26||v==0x27||v==0x28||v==0x21||v==0x22||v==0x23||v==0x24)scan|=0x100;GetKeyNameTextW(scan<<16,t,48);if(!t[0]){cp(t,T("VK "),48);num(t,v,1);}}
 cat(out,t,80);}
void setPreset(int p){preset=p;keyMods[0]=keyMods[1]=p?3:2;keyVK[0]=p?83:120;keyVK[1]=p?68:121;keyMods[2]=2;keyVK[2]=122;bind();saveprefs();}
void cancelKeys(void){if(listenKey>=0){listenKey=-1;bind();}}
int pickKey(U vk){
 if(listenKey<0)return 0;if(vk==27){cancelKeys();return 1;}
 if(vk==0||vk>254||vk==16||vk==17||vk==18||vk==0x5b||vk==0x5c||vk==0xa0||vk==0xa1||vk==0xa2||vk==0xa3||vk==0xa4||vk==0xa5)return 1;
 U mods=0;if(GetKeyState(17)<0)mods|=2;if(GetKeyState(18)<0)mods|=1;if(GetKeyState(16)<0)mods|=4;if(GetKeyState(0x5b)<0||GetKeyState(0x5c)<0)mods|=8;
 int id=listenKey;listenKey=-1;U oldm=keyMods[id],oldv=keyVK[id];int oldpreset=preset;if(!mods&&vk>=48&&vk<=90){if(MessageBoxW(hwnd,tr(19),T("MonitorSnap"),0x24)!=6){bind();return 1;}}
 for(int j=0;j<3;j++)if(j!=id&&keyMods[j]==mods&&keyVK[j]==vk){bind();setstatus(tr(20));return 1;}
 keyMods[id]=mods;keyVK[id]=vk;preset=2;bind();if(!keyOK[id]){keyMods[id]=oldm;keyVK[id]=oldv;preset=oldpreset;bind();setstatus(tr(21));}else{saveprefs();setstatus(tr(22));}InvalidateRect(hwnd,0,0);return 1;
}
void beginKeys(int id){listenKey=id;for(int j=0;j<3;j++)UnregisterHotKey(hwnd,101+j);SetFocus(hwnd);InvalidateRect(hwnd,0,0);}

