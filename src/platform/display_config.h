#ifndef MS_DISPLAY_CONFIG_H
#define MS_DISPLAY_CONFIG_H
#include "win32.h"
/* Native Windows CCD ABI: the app uses active paths and device-name queries only. */
typedef struct { U low; I high; } DisplayLuid;
typedef struct { DisplayLuid adapter; U id, modeIndex, flags; } DisplaySource;
typedef struct {
    DisplayLuid adapter;
    U id, modeIndex, technology, rotation, scaling, refreshNumerator, refreshDenominator;
    U scanline, available, flags;
} DisplayTarget;
typedef struct { DisplaySource source; DisplayTarget target; U flags; } DisplayPath;
/* Largest member of DISPLAYCONFIG_MODE_INFO's union is TARGET_MODE (48 bytes). */
typedef struct { U type, id; DisplayLuid adapter; Q modeData[6]; } DisplayMode;
typedef struct { U type, size; DisplayLuid adapter; U id; } DisplayHeader;
typedef struct { DisplayHeader header; W name[32]; } DisplaySourceName;
typedef struct {
    DisplayHeader header;
    U flags, technology;
    W manufacturer, product;
    U connector;
    W name[64], path[128];
} DisplayTargetName;
_Static_assert(sizeof(DisplayPath)==72,"CCD path ABI");
_Static_assert(sizeof(DisplayMode)==64,"CCD mode ABI");
_Static_assert(sizeof(DisplaySourceName)==84,"CCD source-name ABI");
_Static_assert(sizeof(DisplayTargetName)==420,"CCD target-name ABI");
A(I,GetDisplayConfigBufferSizes,U,U*,U*);
A(I,QueryDisplayConfig,U,U*,DisplayPath*,U*,DisplayMode*,U*);
A(I,DisplayConfigGetDeviceInfo,DisplayHeader*);
#endif
