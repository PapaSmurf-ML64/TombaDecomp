#ifndef AGENTA_OBJ_H
#define AGENTA_OBJ_H

#include "common.h"

/* Generic game object (allocated by func_800183E4; the player D_800A5398
   shares the layout). Field meanings are partly guessed. */
typedef struct ObjA {
    u8 unk0;    /* 0x00: active / class */
    u8 unk1;
    u8 unk2;    /* 0x02: type */
    u8 unk3;    /* 0x03: state */
    u8 unk4;
    u8 unk5;
    u8 unk6;    /* 0x06: sub-state */
    u8 unk7;
    u16 unk8;   /* 0x08: clut */
    u8 unkA;
    u8 unkB;
    u8 unkC;    /* 0x0C: variant / param */
    u8 unkD;
    u8 unkE;
    s8 unkF;    /* 0x0F: depth offset */
    s32 x;      /* 0x10: 16.16 */
    s32 y;      /* 0x14 */
    s32 z;      /* 0x18 */
    u8 unk1C;
    u8 unk1D;
    s16 unk1E;
    s16 unk20;
    u8 pad22[2];
    s32 unk24;
    u8 pad28[0x2E - 0x28];
    s16 unk2E;  /* 0x2E: facing / flags */
    u8 pad30[0x3C - 0x30];
    s32 unk3C;  /* 0x3C: model/texture data */
    s32 *unk40;
    s32 *unk44;
    u8 pad48[0x6B - 0x48];
    u8 unk6B;   /* 0x6B: draw priority */
    u8 pad6C[0x8C - 0x6C];
    s32 unk8C;
    struct ObjA *unk90; /* 0x90: parent */
    u8 pad94[0xAC - 0x94];
    s16 unkAC;
} ObjA;

#endif
