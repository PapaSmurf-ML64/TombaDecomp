#ifndef AGENTC_OBJ_H
#define AGENTC_OBJ_H

#include "common.h"

/* Item/pickup object as seen by the collect handlers in main_8003FC18. */
typedef struct ItemObj {
    u8 pad0[3];
    u8 unk3;    /* 0x03: id passed to func_80029788 (probably event/flag id) */
    u8 unk4;    /* 0x04: state counter, advanced after collection */
    u8 unk5;    /* 0x05: sub-state */
    u8 pad6[0xC - 6];
    u8 unkC;    /* 0x0C: bit7 = no linked object; low 7 bits = model index */
    u8 padD[0x12 - 0xD];
    s16 unk12;  /* x */
    u8 pad14[2];
    s16 unk16;  /* y */
    u8 pad18[2];
    s16 unk1A;  /* z */
    u8 pad1C[0x22 - 0x1C];
    s16 unk22;  /* 0x22: timer */
    u8 pad24[0x6B - 0x24];
    u8 unk6B;   /* 0x6B: linked object slot freed by func_8002367C */
} ItemObj;

/* Freshly allocated game object as initialised by the script spawn op
   (same memory as ScriptObj, but with the 16.16 positions as words). */
typedef struct SpawnObj {
    u8 unk0;    /* 0x00: active/class */
    u8 pad1;
    u8 unk2;    /* 0x02: type */
    u8 unk3;    /* 0x03: id */
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 pad7[0xA - 7];
    u8 unkA;
    u8 padB;
    u8 unkC;    /* 0x0C: slot index */
    u8 unkD;
    u8 unkE;
    u8 unkF;
    s32 unk10;  /* 0x10: x (16.16) */
    s32 unk14;  /* 0x14: y (16.16) */
    s32 unk18;  /* 0x18: z (16.16) */
    u8 pad1C[0x2E - 0x1C];
    u16 unk2E;
    u8 pad30[0x68 - 0x30];
    u8 unk68;
    u8 pad69[2];
    u8 unk6B;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x94 - 0x78];
    void *unk94;
    u8 pad98[4];
    u8 unk9C;
    u8 pad9D[3];
    s32 unkA0;
} SpawnObj;

#endif
