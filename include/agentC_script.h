#ifndef AGENTC_SCRIPT_H
#define AGENTC_SCRIPT_H

#include "common.h"

/* Script interpreter context (D_8009E458). Opcode handlers read their
   operands from vars at 0x1190.. and advance pc at 0x8A. */
typedef struct {
    u16 labels[0x44]; /* 0x00: jump/call targets indexed by operand byte */
    u8 unk88;   /* set to 1 to yield/stop? */
    u8 unk89;
    u16 pc;     /* 0x8A */
    u16 sp;     /* 0x8C: call stack depth */
    u8 pad8E[2];
    union { u32 w; u16 pc; } stack[(0x1090 - 0x90) / 4]; /* 0x90: call/push stack */
    s32 vars[64];  /* 0x1090: local variables (saved/restored with PUSH/POP ALL) */
    s32 unk1190;
    s32 unk1194;
    s32 unk1198;
    s32 unk119C;
    s32 unk11A0;
    u8 pad11A4[0x11D0 - 0x11A4];
    u32 unk11D0; /* wait counter */
    u32 unk11D4; /* wait target */
} ScriptCtx;

typedef struct {
    s16 unk0;
    s16 unk2;
} S16Pair;

/* Game object (entries of D_8009E640[]; the player D_800A5398 shares the layout). */
typedef struct ScriptObj {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    u8 unk4;
    u8 pad5[0xE - 5];
    u8 unkE;
    s8 unkF;
    u8 pad10[0x16 - 0x10];
    s16 unk16;
    u8 pad18[0x2E - 0x18];
    u16 unk2E;
    u8 pad30[0x40 - 0x30];
    S16Pair *unk40;
    S16Pair *unk44;
    u8 pad48[0x68 - 0x48];
    u8 unk68;
    u8 unk69;
    u8 unk6A;
    u8 unk6B;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    u8 pad78[0x94 - 0x78];
    struct ScriptObj *unk94;
    u8 pad98[4];
    u8 unk9C;
} ScriptObj;



extern ScriptCtx *D_8009E458;

#endif
