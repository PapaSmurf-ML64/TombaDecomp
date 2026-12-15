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


/* 12-byte per-type entry with a collision box. */
typedef struct SBoxAttr {
    u8 box[4];   /* -> unk6C..unk72 */
    u16 unk1E;
    s16 idx;     /* scratchpad table index */
    void **anims;
} SBoxAttr;

/* Sprite packets and source positions used by startup and options. */
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} OptTag;

typedef struct {
    OptTag tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} OptSprite;

typedef struct {
    s16 x, y;
    u8 u, v;
    s16 w, h, page, clutX, clutY;
} OptPosition;

/* Score objects and individual moving digits in x06 and x17. */
typedef union {
    Obj obj;
    struct {
        u8 pad[0x90];
        s16 *motion;
        u8 pad94[0xB4 - 0x94];
        u16 digits[6], unkC0, clut, color, slot, mode;
    } display;
} ScoreDisplay;

typedef struct {
    s16 active, delay;
    s16 x, y, endX, endY;
    s16 speedY, accelY, endSpeedY, endAccelY; /* 0x0C */
} ScoreDigit;

#endif
