#ifndef INFO_H
#define INFO_H

#include "common.h"

/* Map screen state at 0x800A39D0. */
typedef struct SMapView {
    u16 tpage0;  /* 0x00 */
    u16 clut0;
    u16 tpage1;
    u16 clut1;
    u16 w;       /* 0x08: map width in cells */
    u16 h;       /* 0x0A: map height in cells */
    u16 w4;
    u16 h4;
    u8 *clutData; /* 0x10 */
    u8 *img;      /* 0x14 */
} SMapView;
extern SMapView g_MapView;

/* Struct views of fields that the shared Obj and SGameState layouts do not
   name yet. Reading or writing through a struct field (rather than a scalar
   extern or a pointer cast) gives GCC 2.7.2 the aliasing the original code
   was compiled with. Fold these into include/obj.h and include/globals.h
   when those headers gain the fields. */

/* Obj fields past 0xC1 (g_Player.pantsType and g_PlayerClut2 on the player). */
typedef struct ObjViewC2 {
    u8 pad0[0xC2];
    u8 pantsType;
    u8 padC3;
    u16 clut2;
} ObjViewC2;

/* g_GameState field 0x4A (g_AreaEntry). */
typedef struct GameStateView4A {
    u8 pad0[0x4A];
    u16 areaEntry;
} GameStateView4A;

s32 GetGraphType(void);

#endif
