#ifndef MS_STATE_H
#define MS_STATE_H
#include "../platform/win32.h"
/* Transitional shared application state. Module-private data stays static in its implementation. */
#pragma GCC visibility push(hidden)
#define OBJMAX 64
#define POINTMAX 512
typedef struct{R r;W value[192];U color;int alpha,flags;} TextObj;
typedef struct{int kind,thick,pixel,filled,alpha,n,img;U color;P a,b;P pts[POINTMAX];} Mark;
typedef struct{H handle;R bounds;W model[128],brand[80],autoBrand[80],nameKey[24];} Monitor;
extern U CANVAS, CHROME, HAIR, SOFT;
extern P hoverAt;
extern int mouseTracked;
extern U BG, PANEL, FIELD, BORDER, TEXT, MUTED, MINT, DARK;
extern H inst, hwnd, edit, annotation, overlay, icon, brush, oldFocus, hud;
extern H smallIcon, recordIcon, iconPreview[4];
extern int iconChoice;
extern NI ni;
extern Q gdip;
extern int tileMode, tileSize, inkAlpha, palette;
extern H recPreview;
extern int previewW, previewH, previewReady;
extern U liveSeconds, liveFPS;
extern int fillMode, fillOpacity, audioMode, listenKey, keyOK[3];
extern U keyMods[3], keyVK[3];
extern int settings, theme, accent, style, thickness, dimSelection, phase, hoverTool, recHot, recording, recQuality, recFPS;
extern W prefPath[520];
extern int dpi, mode, mon, delay, footer, tool, selectMode, preset, hotOK, trayOK, busy, action, wasVisible, drag, ovdrag, quitting;
extern int width, height, iw, ih, ow, oh;
extern H shot, ovshot;
extern H baseView, baseSource, paintDC, paintBmp, paintOld, uiFont;
extern int baseW, baseH, paintW, paintH;
extern TextObj texts[32], textHistory[64][32];
extern int textCount, textHistN[64], textSelected, textEditing, textDrag;
extern R textOrigin;
extern P textStart;
extern H textFont;
extern int ignoreTextChange;
extern H previousEditProc, pixelEdit, pixelProc;
extern int pixelEditing, pixelSync, pixelDragging, pixelShown;
extern Mark marks[OBJMAX], markHist[64][OBJMAX], markOrigin;
extern int markN, markHistN[64], markSelected, markDrag, markChanged;
extern P markStart;
extern H markImages[64], markPreviews[64];
extern int markImageN;
extern int autostart;
extern int penSize, pixelSize, shapeFill, fontFlags, fontSize;
extern P brushPoints[4096];
extern int brushN;
extern H insertImage, insertPreview;
extern U insertW, insertH;
extern R insertRect, insertOrigin;
extern P insertStart;
extern int insertDrag;
extern R view, ovbounds;
extern P begin, end, ovstart, ovend;
extern W brand[80], note[100], status[256], folder[520], recordPath[1024], lastRecord[1024];
extern U ink;
extern Monitor monitors[32];
extern int nm;
extern const W* runkey;
extern H tileBmp;
extern H customBmp;
extern U customW, customH;
extern W customPath[1024];
extern H ovBack, ovDim, ovBufferDC, ovOld;
extern int hue, sat, val, paletteDrag;
extern H wheelBmp;
extern R paletteBox;
extern int audioActive, actualAudio;
#pragma GCC visibility pop
#endif
