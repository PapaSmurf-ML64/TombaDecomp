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

#include "obj.h"
#include "functions.h"
#include "globals.h"

#endif
