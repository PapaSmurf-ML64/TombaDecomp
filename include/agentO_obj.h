#ifndef AGENTO_OBJ_H
#define AGENTO_OBJ_H

#include "common.h"

/* Actor as seen by the area-overlay common module (same memory as ScriptObj). */
typedef struct OvlObj {
    u8 unk0;
    u8 pad1[0x5 - 1];
    u8 unk5;
    u8 pad6[0xA - 6];
    u8 unkA;        /* 0x0A: state */
    u8 padB[0x14 - 0xB];
    s32 unk14;      /* 0x14: y (16.16) */
    u8 pad18[0x20 - 0x18];
    s16 unk20;      /* 0x20: timer */
    u8 pad22[0x2E - 0x22];
    u16 unk2E;      /* 0x2E: flags; bit0 = facing */
    u8 pad30[0x44 - 0x30];
    s32 *unk44;     /* 0x44: x (16.16) pointer */
    u8 pad48[0x7A - 0x48];
    s16 unk7A;
    u8 pad7C[0x80 - 0x7C];
    s16 unk80;      /* 0x80: x velocity */
    s16 unk82;      /* 0x82: y velocity */
    s32 unk84;
    s32 unk88;
    s32 unk8C;
    u8 pad90[0xAD - 0x90];
    u8 unkAD;
    u8 padAE[0xB2 - 0xAE];
    s16 unkB2;
} OvlObj;

#endif
