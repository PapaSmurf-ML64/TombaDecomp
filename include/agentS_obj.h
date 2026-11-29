#ifndef AGENTS_OBJ_H
#define AGENTS_OBJ_H

#include "common.h"


/* 16.16 position as halves (copied as a block). */
typedef struct SPos {
    s16 xf, x, yf, y, zf, z;
} SPos;

/* 12-byte animation set entry; first word is the animation table. */
typedef struct SAnimSet {
    void **anims;
    s32 unk4;
    s32 unk8;
} SAnimSet;



/* Current task context (*0x1F8001D4, partial view). */
extern u16 D_1F8001FC; /* pad buttons pressed */

/* TILE primitive staged in scratchpad 0x1F800000 and copied to the
   primitive buffer. The original addresses it by literal pointer. */
typedef struct STile {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} STile;
#define SCR ((STile *)0x1F800000)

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
extern SMapView D_800A39D0;

extern void func_80022A24(Obj *obj, s16 n);
extern void func_80018C40(void *p);

#endif
