#ifndef MS_WIN32_H
#define MS_WIN32_H
typedef unsigned short W;
typedef unsigned int U;
typedef unsigned long long Q;
typedef long long L;
typedef void *H;
typedef int I;
typedef struct{I x,y;} P;
typedef struct{I l,t,r,b;} R;
typedef struct{H hwnd;U msg;Q wp;L lp;U time;P pt;U priv;} MSG;
typedef struct{H dc;I erase;R paint;I restore,update;unsigned char reserved[32];} PS;
typedef struct{U size,style;L (__attribute__((ms_abi))*proc)(H,U,Q,L);I clsExtra,wndExtra;H inst,icon,cursor,bg;const W *menu,*name;H small;} WC;
typedef struct{U cb;R monitor,work;U flags;W device[32];} MI;
typedef struct{U cb;W name[32],desc[128];U flags;W id[128],key[128];} DD;
typedef struct{U cb;H hwnd;U id,flags,msg;H icon;W tip[128];U state,mask;W info[256];U ver;W title[64];U infoFlags;unsigned char guid[16];H balloon;} NI;
typedef struct{W* file;U len;} dummy;
typedef struct{U size;H owner,inst;const W* filter;W* custom;U maxcustom,index;W* file;U maxfile;W* title;U maxtitle;const W* dir,*caption;U flags;unsigned short offset,ext;const W* defext;L data;H hook;const W* templ;H reserved;U reserved2,flagsEx;} OFN;
typedef struct{U version;H callback;I suppressBG,suppressCodecs;} GSI;
typedef struct{U d1;unsigned short d2,d3;unsigned char d4[8];} GUID;
#define API __attribute__((ms_abi))
#define A(ret,n,...) extern API ret n(__VA_ARGS__)
#define T(x) ((const W*)u##x)
#define RGB(r,g,b) ((U)(r)|((U)(g)<<8)|((U)(b)<<16))
#define WM_APP 0x8000
A(H,GetModuleHandleW,const W*);A(void,ExitProcess,U);A(H,CreateMutexW,H,I,const W*);A(U,GetLastError,void);A(I,CloseHandle,H);A(U,GetEnvironmentVariableW,const W*,W*,U);A(I,CreateDirectoryW,const W*,H);A(void,GetLocalTime,void*);A(void,Sleep,U);
A(H,RegisterClassExW,WC*);A(H,CreateWindowExW,U,const W*,const W*,U,I,I,I,I,H,H,H,H);A(L,DefWindowProcW,H,U,Q,L);A(I,ShowWindow,H,I);A(I,UpdateWindow,H);A(I,DestroyWindow,H);A(void,PostQuitMessage,I);A(I,GetMessageW,MSG*,H,U,U);A(I,TranslateMessage,const MSG*);A(L,DispatchMessageW,const MSG*);A(I,GetClientRect,H,R*);A(I,GetWindowRect,H,R*);A(H,BeginPaint,H,PS*);A(I,EndPaint,H,PS*);A(I,InvalidateRect,H,const R*,I);A(H,GetDC,H);A(I,ReleaseDC,H,H);A(I,SetWindowPos,H,H,I,I,I,I,U);A(I,MoveWindow,H,I,I,I,I,I);A(H,LoadCursorW,H,const W*);A(H,LoadIconW,H,const W*);A(I,SetForegroundWindow,H);A(H,GetForegroundWindow,void);A(I,IsWindowVisible,H);A(I,IsIconic,H);A(I,GetCursorPos,P*);A(H,SetCapture,H);A(I,ReleaseCapture,void);A(I,SetWindowTextW,H,const W*);A(I,GetWindowTextW,H,W*,I);A(L,SendMessageW,H,U,Q,L);A(I,RegisterHotKey,H,I,U,U);A(I,UnregisterHotKey,H,I);A(Q,SetTimer,H,Q,U,H);A(I,KillTimer,H,Q);A(I,MessageBoxW,H,const W*,const W*,U);A(I,OpenClipboard,H);A(I,EmptyClipboard,void);A(H,SetClipboardData,U,H);A(I,CloseClipboard,void);A(H,CreatePopupMenu,void);A(I,AppendMenuW,H,U,Q,const W*);A(I,TrackPopupMenu,H,U,I,I,I,H,const R*);A(I,DestroyMenu,H);A(I,EnumDisplayMonitors,H,const R*,H,L);A(I,GetMonitorInfoW,H,MI*);A(I,EnumDisplayDevicesW,const W*,U,DD*,U);A(H,MonitorFromWindow,H,U);A(I,SetProcessDPIAware,void);A(U,GetDpiForWindow,H);A(H,SetFocus,H);A(short,GetKeyState,I);A(I,FillRect,H,const R*,H);A(I,DrawTextW,H,const W*,I,R*,U);A(I,AdjustWindowRectEx,R*,U,I,U);
A(H,CreateCompatibleDC,H);A(H,CreateCompatibleBitmap,H,I,I);A(H,SelectObject,H,H);A(I,DeleteObject,H);A(I,DeleteDC,H);A(I,BitBlt,H,I,I,I,I,H,I,I,U);A(I,StretchBlt,H,I,I,I,I,H,I,I,I,I,U);A(I,SetStretchBltMode,H,I);A(H,CreateSolidBrush,U);A(H,CreatePen,I,I,U);A(H,GetStockObject,I);A(I,RoundRect,H,I,I,I,I,I,I);A(I,Rectangle,H,I,I,I,I);A(I,MoveToEx,H,I,I,P*);A(I,LineTo,H,I,I);A(I,Ellipse,H,I,I,I,I);A(U,SetTextColor,H,U);A(I,SetBkMode,H,I);A(U,SetBkColor,H,U);A(H,CreateFontW,I,I,I,I,I,U,U,U,U,U,U,U,U,const W*);
A(I,Shell_NotifyIconW,U,NI*);A(H,ShellExecuteW,H,const W*,const W*,const W*,const W*,I);A(I,SHGetFolderPathW,H,I,H,U,W*);A(I,DwmSetWindowAttribute,H,U,const void*,U);A(I,DwmFlush,void);A(I,GetSaveFileNameW,OFN*);A(U,GetFileAttributesW,const W*);
A(I,GdiplusStartup,Q*,GSI*,H);A(void,GdiplusShutdown,Q);A(I,GdipCreateBitmapFromHBITMAP,H,H,H*);A(I,GdipSaveImageToFile,H,const W*,const GUID*,H);A(I,GdipDisposeImage,H);
A(H,CreateFileW,const W*,U,U,H,U,U,H);A(I,WriteFile,H,const void*,U,U*,H);A(I,SetFilePointerEx,H,L,Q*,U);A(I,SetEndOfFile,H);A(I,CoInitializeEx,H,U);A(void,CoUninitialize,void);A(I,DeleteFileW,const W*);A(Q,GetTickCount64,void);
A(H,GlobalLock,H);A(I,GlobalUnlock,H);A(I,CreateStreamOnHGlobal,H,I,H*);A(I,GetHGlobalFromStream,H,H*);A(I,GdipSaveImageToStream,H,H,const GUID*,H);
A(I,AlphaBlend,H,I,I,I,I,H,I,I,I,I,U);A(U,GetPrivateProfileIntW,const W*,const W*,I,const W*);A(I,WritePrivateProfileStringW,const W*,const W*,const W*,const W*);

A(I,SetProcessDpiAwarenessContext,H);A(I,EnumWindows,H,L);A(I,GetWindowTextLengthW,H);A(I,DwmGetWindowAttribute,H,U,void*,U);
A(I,SetWindowDisplayAffinity,H,U);A(I,GetOpenFileNameW,OFN*);A(U,MapVirtualKeyW,U,U);A(I,GetKeyNameTextW,L,W*,I);
A(I,GdipLoadImageFromFile,const W*,H*);A(I,GdipGetImageWidth,H,U*);A(I,GdipGetImageHeight,H,U*);A(I,GdipCreateHBITMAPFromBitmap,H,H*,U);
A(U,GetPrivateProfileStringW,const W*,const W*,const W*,W*,U,const W*);A(I,CoCreateInstance,const GUID*,H,U,const GUID*,H*);A(void,CoTaskMemFree,H);
A(H,CreatePatternBrush,H);A(U,timeBeginPeriod,U);A(U,timeEndPeriod,U);
A(H,LoadImageW,H,const W*,U,I,I,U);A(I,DrawIconEx,H,I,I,H,I,I,U,H,U);
A(I,SaveDC,H);A(I,RestoreDC,H,I);A(I,IntersectClipRect,H,I,I,I,I);
A(U,GetModuleFileNameW,H,W*,U);A(const W*,GetCommandLineW,void);A(L,RegOpenKeyExW,H,const W*,U,U,H*);A(L,RegCreateKeyExW,H,const W*,U,W*,U,U,H,H*,U*);A(L,RegQueryValueExW,H,const W*,U*,U*,void*,U*);A(L,RegSetValueExW,H,const W*,U,U,const void*,U);A(L,RegDeleteValueW,H,const W*);A(L,RegCloseKey,H);
A(I,GdipDrawImageRectI,H,H,I,I,I,I);A(I,GdipCreateBitmapFromScan0,I,I,I,I,void*,H*);A(I,GdipGetImageGraphicsContext,H,H*);A(I,GdipSetInterpolationMode,H,I);
A(L,CallWindowProcW,H,H,U,Q,L);A(L,SetWindowLongPtrW,H,I,L);A(I,GetTextExtentPoint32W,H,const W*,I,P*);A(I,TrackMouseEvent,void*);
A(I,GdipCreateFromHDC,H,H*);A(I,GdipDeleteGraphics,H);A(I,GdipSetSmoothingMode,H,I);A(I,GdipCreatePath,I,H*);A(I,GdipAddPathArc,H,float,float,float,float,float,float);A(I,GdipClosePathFigure,H);A(I,GdipDeletePath,H);A(I,GdipCreateSolidFill,U,H*);A(I,GdipDeleteBrush,H);A(I,GdipFillPath,H,H,H);A(I,GdipCreatePen1,U,float,I,H*);A(I,GdipDrawPath,H,H,H);A(I,GdipDeletePen,H);
A(H,CreateDIBSection,H,const void*,U,void**,H,U);
A(I,GdipDrawLineI,H,H,I,I,I,I);

#endif
