#ifndef AGENTO_OBJ_H
#define AGENTO_OBJ_H

#include "common.h"

/* 16.16 fixed-point coordinate, also readable as its integer half. */
typedef union Fix32 {
    s32 w;
    struct {
        u16 frac;
        s16 i;
    } h;
} Fix32;

/* Actor as seen by the area-overlay common module (same memory as ScriptObj). */
typedef struct OvlObj {
    u8 unk0;        /* 0x00: active */
    u8 unk1;
    u8 unk2;        /* 0x02: type */
    u8 unk3;        /* 0x03: id / sub-type */
    u8 unk4;
    u8 unk5;
    u8 unk6;        /* 0x06: sub-state */
    u8 unk7;
    u8 unk8;
    u8 pad9;
    u8 unkA;        /* 0x0A: state */
    u8 padB;
    u8 unkC;
    u8 padD[3];
    Fix32 x;        /* 0x10 */
    Fix32 y;        /* 0x14 */
    Fix32 z;        /* 0x18 */
    u8 pad1C[0x20 - 0x1C];
    s16 unk20;      /* 0x20: timer */
    u8 pad22[0x24 - 0x22];
    void *unk24;    /* 0x24: animation / script pointer */
    u8 pad28[0x2E - 0x28];
    u16 unk2E;      /* 0x2E: flags; bit0 = facing */
    u8 pad30[0x40 - 0x30];
    Fix32 *unk40;   /* 0x40: points at an x coordinate */
    Fix32 *unk44;   /* 0x44: points at an x coordinate */
    u8 pad48[0x69 - 0x48];
    u8 unk69;
    u8 pad6A[0x70 - 0x6A];
    u16 unk70;
    u16 unk72;
    u8 pad74[0x7A - 0x74];
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;      /* 0x80: x velocity */
    s16 unk82;      /* 0x82: y velocity */
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    u8 pad94[0x9C - 0x94];
    u8 unk9C;
    u8 pad9D[0xAA - 0x9D];
    u8 unkAA;
    u8 padAB;
    u8 unkAC;
    u8 unkAD;
    u8 padAE[0xB0 - 0xAE];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
} OvlObj;

/* Game state block at 0x8009BCA0 (partial view, see main_8003CE18.c). */
typedef struct OvlGameState {
    u8 pad0[0xC];
    s16 unkC;    /* 8009BCAC: probably wind/scroll x */
    s16 unkE;    /* 8009BCAE: probably wind/scroll y */
    u8 pad10[0x21 - 0x10];
    u8 unk21;    /* 8009BCC1: spawned-object counter */
} OvlGameState;

#endif
