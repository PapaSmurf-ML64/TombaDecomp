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
    u8 pad7[0xA - 0x7];
    u8 unkA;
    u8 padB[0xD - 0xB];
    u8 unkD;
    u8 unkE;
    u8 unkF;        /* 0x0F: draw priority / layer */
    s32 x;          /* 0x10: 16.16 */
    s32 y;          /* 0x14 */
    s32 z;          /* 0x18 */
    u8 unk1C;
    u8 pad1D;
    u16 unk1E;
    u8 pad20[0x24 - 0x20];
    void **unk24;   /* 0x24: current animation pointer */
    u8 pad28[0x2E - 0x28];
    u16 unk2E;      /* 0x2E: animation base / facing */
    u8 pad30[0x68 - 0x30];
    u8 unk68;       /* 0x68: set when standing on a flagged map cell */
    u8 pad69[0x6B - 0x69];
    u8 unk6B;       /* 0x6B: probably brightness / alpha (0x80 = normal) */
    u8 pad6C[0x90 - 0x6C];
    struct SObj *unk90; /* 0x90: parent object */
    u8 pad94[0xB6 - 0x94];
    u16 unkB6;
    u8 padB8[0xD2 - 0xB8];
    u16 unkD2;      /* 0xD2: last animation index */
} SObj;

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
} SGameState;
extern SGameState D_8009BCA0;

extern void func_80022A24(SObj *obj, s16 n);
extern void func_80018C40(void *p);

#endif
