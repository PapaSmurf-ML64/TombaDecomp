#ifndef AGENTS_OBJ_H
#define AGENTS_OBJ_H

#include "common.h"

/* Actor/object as seen by the support overlays (info, info2, ...).
   Same memory as the main executable's Actor. */
typedef struct SObj {
    u8 unk0;        /* 0x00: active */
    u8 unk1;        /* 0x01: set to 1 before func_80018C40 */
    u8 unk2;
    u8 unk3;        /* 0x03: id / sub-type, indexes animation-set tables */
    u8 unk4;        /* 0x04: state */
    u8 unk5;        /* 0x05: sub-state */
    u8 unk6;        /* 0x06: sub-sub-state */
    u8 unk7;
    s16 unk8;       /* 0x08: timer */
    u8 unkA;
    u8 padB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    s8 unkF;        /* 0x0F: draw priority / layer */
    s32 x;          /* 0x10: 16.16 */
    s32 y;          /* 0x14 */
    s32 z;          /* 0x18 */
    u8 unk1C;
    u8 pad1D;
    u16 unk1E;
    s16 unk20;      /* 0x20: timer */
    u8 pad22[0x24 - 0x22];
    void **unk24;   /* 0x24: current animation pointer */
    u8 pad28[0x2E - 0x28];
    u16 unk2E;      /* 0x2E: animation base / facing */
    s32 unk30;
    s32 unk34;
    u8 pad38[0x3C - 0x38];
    u32 unk3C;      /* 0x3C: probably collision / hit handler data */
    s16 *unk40;     /* 0x40: points at a 16.16 x (unk40[1] = integer part) */
    u8 pad44[0x68 - 0x44];
    u8 unk68;       /* 0x68: set when standing on a flagged map cell */
    u8 pad69;
    u8 unk6A;
    u8 unk6B;       /* 0x6B: probably brightness / alpha (0x80 = normal) */
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;      /* 0x74: animation index */
    s16 unk76;      /* 0x76: animation start frame */
    u8 pad78[0x7C - 0x78];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s32 unk84;
    s32 unk88;
    s32 unk8C;      /* 0x8C: probably rotation */
    struct SObj *unk90; /* 0x90: parent object */
    struct SObj *unk94; /* 0x94: child object */
    s16 unk98;
    s16 unk9A;
    u8 pad9C[0xB4 - 0x9C];
    u16 unkB4;      /* 0xB4: probably variant / animation selector */
    u16 unkB6;
    u8 padB8[0xD2 - 0xB8];
    u16 unkD2;      /* 0xD2: last animation index */
} SObj;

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

/* Game state block at 0x8009BCA0 (partial view). */
typedef struct SGameState {
    u8 unk0;
    u8 unk1;
    u8 unk2;     /* 8009BCA2 */
    u8 pad3[7 - 3];
    u8 unk7;     /* 8009BCA7 */
    u8 unk8;     /* 8009BCA8 */
    u8 unk9;     /* 8009BCA9 */
    u8 unkA;     /* 8009BCAA: probably pause / event lock */
    u8 padB[0x978 - 0xB];
    s8 unk978;   /* 8009C618: 3 = probably vertical-lock mode */
} SGameState;
extern SGameState D_8009BCA0;

/* Player object at 0x800A5398 (partial view). */
typedef struct SPlayer {
    u8 unk0;
    u8 unk1;     /* 800A5399 */
    u8 pad2[4 - 2];
    u8 unk4;     /* 800A539C */
    u8 unk5;     /* 800A539D */
    u8 unk6;     /* 800A539E */
    u8 pad7[0x12 - 7];
    s16 x;       /* 800A53AA: integer x */
    s16 pad14;
    s16 y;       /* 800A53AE: integer y */
    u8 pad18[0x2E - 0x18];
    s16 unk2E;   /* 800A53C6: facing / animation base */
    u8 pad30[0xAC - 0x30];
    u8 unkAC;    /* 800A5444 */
} SPlayer;
extern SPlayer D_800A5398;

/* Current task context (*0x1F8001D4, partial view). */
typedef struct STask {
    u8 pad0[0x4C];
    u16 unk4C;   /* 0x4C: probably "exit requested" */
    u16 unk4E;   /* 0x4E: step */
} STask;
extern STask *D_1F8001D4;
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
extern u32 *D_1F800164; /* next free primitive */
extern u32 *D_1F8001E0; /* current ordering table */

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

extern void func_80022A24(SObj *obj, s16 n);
extern void func_80018C40(void *p);

#endif
