#ifndef MS_TRANSLATIONS_H
#define MS_TRANSLATIONS_H
#include "../platform/win32.h"
#define LANG_COUNT 4
extern int language;
extern const W *const languageNames[LANG_COUNT];
const W *tr(int id);
#endif
