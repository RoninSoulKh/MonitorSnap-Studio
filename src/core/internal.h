#ifndef MS_INTERNAL_H
#define MS_INTERNAL_H
#include "../platform/win32.h"
#include "../i18n/translations.h"
#pragma GCC visibility push(hidden)
#include "state.h"

/* Internal module interfaces (not a public SDK). */
/* app/window.c */
void setstatus(const W*s);
void restore(void);
void hide(void);
void error(const W*s);
void readbrand(void);
void commitbrand(void);
void monitorCommitName(Monitor *m,const W *value);
void displaybrand(void);
void layout(void);
void notify(const W*s);
void bind(void);
void freePaint(void);
API L wndproc(H h,U msg,Q wp,L lp);

/* core/util.c */
int min(int a,int b);
void zero(void*p,U n);
void cp(W*d,const W*s,int cap);
void cat(W*d,const W*s,int cap);
int len(const W*s);
void num(W*d,int n,int digits);
U mix(U a,U b,int amount);
int sc(int n);
R rect(int x,int y,int w,int h);
int inside(R r,P p);
R sorted(P a,P b);
int eq3(const W *a,const W *b);

/* shared */
int max(int a,int b);

/* core/preferences.c */
int startupRead(void);
int startupWrite(int enabled);
int trayArg(void);
void saveprefs(void);
void loadprefs(void);

/* core/appearance.c */
H brandIcon(int id,int size);
void titleStyle(void);
U accentColor(int t,int a);
void settheme(void);
void updateBrand(void);

/* capture/capture.c */
API I enumMon(H handle,H dc,R *unused,L data);
H copybmp(H src,int x,int y,int w,int h);
H capture(R r);
void trigger(int a);
void toggleRecord(void);
void doCapture(void);
API L regionproc(H h,U msg,Q wp,L lp);

/* capture/selection.c */
int loadCustom(const W *path);
void chooseCustom(void);
void selectionFill(H dc,R r);
void borderstyle(H dc,R r,int mode,int thick,int phase,U color);
int setupOverlay(void);
void freeOverlay(void);
void paintOverlay(H dc);

/* capture/export.c */
int copyimage(void);
void filename(W* p,int cap);
int savesnap(int dialog);

/* editor/canvas.c */
void clearBase(void);
void imageview(H dc,R area);

/* editor/history.c */
void copyMark(Mark*d,const Mark*s);
void clearHistory(void);
void pushHistory(H b,int w,int h);
void undoedit(void);

/* editor/text.c */
void renderTexts(H dc,R target,int isView);
void textEnd(void);
void textPosition(void);
void textUndoPoint(void);
API L annotationproc(H h,U msg,Q wp,L lp);
int textHit(P p);
void textClick(P p);
void textDouble(P p);
void textMove(P p);

/* editor/palette.c */
void pickColor(void);
void drawPalette(H dc);
void paletteChange(P p,int start);

/* editor/images.c */
void addMenu(void);
void clearInsert(void);
void drawPending(H dc);
void startInsert(H img,U w,U h);
void insertCommit(void);
void insertClick(P p);
void insertMove(P p);

/* editor/annotations.c */
int strokeTool(void);
void previewStroke(H dc);
P mapPoint(P p,R t);
void markReset(void);
int isMarkStyle(int k);
int nearP(P a,P b,int d);
void renderMarks(H dc,R target,int isView);
int markClick(P p);
void markMove(P p);
void markStyle(void);
void markDelete(void);
void annotate(P a,P b);

/* editor/properties.c */
int sizeTool(void);
int sizeMin(void);
int sizeMax(void);
int sizeValue(void);
void sizeUndo(void);
void pixelControl(void);
void pixelCommit(void);
API L pixelproc(H h,U msg,Q wp,L lp);
void pixelSlide(P p,int start);

/* ui/drawing.c */
void fill(H dc,R r,U col);
U argb(U c);
void roundbox(H dc,R r,U c,U line,int radius);
void text(H dc,R r,const W*s,int size,int weight,U color,U flags);
void line(H dc,int x,int y,int xx,int yy,U c,int w);
void label(H dc,int x,int y,int w,int h,const W*s,int sz,U c);
int hovered(int x,int y,int w,int h);
void button(H dc,int x,int y,int w,int h,const W*s,int selected,int primary);
void sep(H dc,int x,int y,int w);
void circle(H dc,int x,int y,int radius,U col);
void toggle(H dc,int x,int y,int active);
void chevron(H dc,int x,int y,U c);
void navrow(H dc,int x,int y,int w,int h,const W *name,int active,int glyph);
void background(H dc,R r);

/* ui/settings.c */
int settingsOffset(void);
void settingsButton(H dc,int x,int y,int w,int h,const W*s,int selected,int primary);
int settingsWidth(void);
int settingsLeft(void);
void paintsettings(H dc);

/* ui/workspace.c */
void topbar(H dc,const W *title,const W *sub);
void paintmain(H dc);

/* app/hotkeys.c */
void keylabel(int id,W*out);
void setPreset(int p);
void cancelKeys(void);
int pickKey(U vk);
void beginKeys(int id);

/* recording/recorder.c */
API L hudproc(H h,U msg,Q wp,L lp);
int wr(const void *p,U n);
void recordstop(void);
void recordstart(R r);
void recordtick(void);

#pragma GCC visibility pop
#endif
