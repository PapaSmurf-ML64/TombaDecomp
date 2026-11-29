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
    u8 padD[2];
    s8 unkF;
    Fix32 x;        /* 0x10 */
    Fix32 y;        /* 0x14 */
    Fix32 z;        /* 0x18 */
    u8 unk1C;
    u8 pad1D;
    s16 unk1E;
    s16 unk20;      /* 0x20: timer */
    s16 unk22;
    void *unk24;    /* 0x24: animation / script pointer */
    void *unk28;
    u8 pad2C[0x2E - 0x2C];
    u16 unk2E;      /* 0x2E: flags; bit0 = facing */
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    Fix32 *unk40;   /* 0x40: points at an x coordinate */
    Fix32 *unk44;   /* 0x44: points at an x coordinate */
    u8 pad48[0x56 - 0x48];
    s16 unk56;
    u8 pad58[0x5C - 0x58];
    s32 unk5C;
    u8 pad60[0x68 - 0x60];
    u8 unk68;
    u8 unk69;
    u8 unk6A;
    u8 unk6B;
    u8 pad6C[0x70 - 0x6C];
    u16 unk70;
    u16 unk72;
    s16 unk74;
    s16 unk76;
    u8 pad78[0x7A - 0x78];
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;      /* 0x80: x velocity */
    s16 unk82;      /* 0x82: y velocity */
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    struct OvlObj *unk90; /* 0x90: parent object */
    u8 pad94[0x98 - 0x94];
    s16 unk98;
    s16 unk9A;
    u8 unk9C;
    u8 unk9D;
    u8 unk9E;
    u8 pad9F[0xA2 - 0x9F];
    u8 unkA2;
    u8 unkA3;
    u8 unkA4;
    u8 unkA5;
    u8 unkA6;
    u8 unkA7;
    u8 padA8[0xAA - 0xA8];
    u8 unkAA;
    u8 unkAB;
    u8 unkAC;
    u8 unkAD;
    u8 padAE[0xB0 - 0xAE];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    u8 padB8[0xBA - 0xB8];
    u16 unkBA;
    u8 padBC[0xBE - 0xBC];
    u8 unkBE;
    u8 padBF[0xC1 - 0xBF];
    u8 unkC1;
    u8 padC2[0xC6 - 0xC2];
    u8 unkC6;
    u8 unkC7;
    u8 padC8[0xCC - 0xC8];
    u8 unkCC;
    u8 padCD[0xD1 - 0xCD];
    u8 unkD1;
    u8 padD2[0xE0 - 0xD2];
    s16 unkE0;
    u8 padE2;
    s8 unkE3;
    u8 padE4[0xF6 - 0xE4];
    s16 unkF6;
} OvlObj;

/* Game state block at 0x8009BCA0 (partial view, see main_8003CE18.c). */
typedef struct OvlGameState {
    u8 unk0;     /* 8009BCA0 */
    u8 pad1;
    u8 unk2;     /* 8009BCA2 */
    u8 pad3[3];
    u8 unk6;     /* 8009BCA6 */
    u8 unk7;     /* 8009BCA7 */
    u8 pad8[0xA - 8];
    u8 unkA;     /* 8009BCAA */
    u8 padB;
    s16 unkC;    /* 8009BCAC: probably wind/scroll x */
    s16 unkE;    /* 8009BCAE: probably wind/scroll y */
    u8 pad10[0x21 - 0x10];
    u8 unk21;    /* 8009BCC1: spawned-object counter */
    u8 pad22[0x28 - 0x22];
    u16 unk28;   /* 8009BCC8: stage */
    u16 unk2A;   /* 8009BCCA: area */
    u8 unk2C;    /* 8009BCCC */
    u8 pad2D[0x38 - 0x2D];
    u8 unk38;    /* 8009BCD8 */
    u8 pad39[0x58 - 0x39];
    u8 unk58;    /* 8009BCF8 */
} OvlGameState;

#endif
