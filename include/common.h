#ifndef COMMON_H
#define COMMON_H

#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define NULL ((void *)0)

/* Four halfwords: animation frame entry (Obj.unk24) and similar tables. */
typedef struct { u16 unk0; u16 unk2; u16 unk4; u16 unk6; } Frame8;

/* A pair of 16-bit coordinates, passed by value in one register. */
typedef struct { s16 x, y; } SVec2;

typedef struct {
    u8 unk0[0x14];
    s16 tpage;
    u8 unk16[0x4A];
} DrawEnvBuf; /* PsyQ DRAWENV (0x5C) plus slack */
typedef struct {
    s16 x, y, w, h;
} TileRect;

/* Keep each rectangle pointer reload present in the original TIM setup. */
typedef struct {
    u32 mode;
    TileRect *volatile clutRect;
    void *clutData;
    TileRect *volatile pixelRect;
    void *pixelData;
} TimImage;

typedef struct {
    s32 unk0, unk4, unk8, unkC;
    u8 pad10[0xC];
    u8 unk1C;
    u8 pad1D[0x7F];
    u8 unk9C, unk9D, unk9E, unk9F;
} PoolObj;

typedef struct {
    s16 unk0, unk2;
    u8 u, v, w, h;
    u8 unk8, unk9;
} SprCell;

/* Double-buffered frame: reverse ordering table + display/draw environments (0xD10 bytes). */
typedef struct {
    u32 ot[0x328];   /* 0x000: ordering table, 808 entries, cleared with ClearOTagR */
    u8 disp[0x14];   /* 0xCA0: DISPENV */
    u8 draw[0x5C];   /* 0xCB4: DRAWENV */
} FrameBuffer;

typedef struct { s32 w[8]; } Blk32;
typedef struct { s16 unk0; s16 unk2; } Pair16;

#include "stages.h"
#include "items.h"
#include "events.h"
#include "obj_types.h"
#include "obj.h"
#include "functions.h"
#include "globals.h"

#endif
