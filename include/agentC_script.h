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
    s32 unk11A4;
    s32 unk11A8;
    s32 unk11AC;
    u8 pad11B0[0x11D0 - 0x11B0];
    u32 unk11D0; /* wait counter */
    u32 unk11D4; /* wait target */
} ScriptCtx;

typedef struct {
    s16 unk0;
    s16 unk2;
} S16Pair;

/* 16.16 x/y/z as halfwords (2-byte aligned, so struct copies use lwl/lwr). */
typedef struct {
    u16 xfrac;
    s16 x;
    u16 yfrac;
    s16 y;
    u16 zfrac;
    s16 z;
} FixPos;

/* Game object (entries of D_8009E640[]; the player D_800A5398 shares the layout). */
typedef struct ScriptObj {
    u8 unk0;
    u8 unk1;
    u8 unk2;    /* 0x02: type (bit7 = flag; 0x18, 0x19 special) */
    u8 unk3;
    u8 unk4;
    u8 unk5;    /* 0x05: script-set mode */
    u8 unk6;    /* 0x06: mode sub-state */
    u8 pad7[0xE - 7];
    u8 unkE;
    s8 unkF;
    FixPos pos;    /* 0x10 */
    u8 pad1C[0x20 - 0x1C];
    s16 unk20;
    u8 pad22[0x2E - 0x22];
    u16 unk2E;
    s32 unk30;
    s32 unk34;
    u8 pad38[0x40 - 0x38];
    S16Pair *unk40;
    S16Pair *unk44;
    u8 pad48[0x68 - 0x48];
    u8 unk68;
    u8 unk69;
    u8 unk6A;   /* 0x6A: script control active */
    u8 unk6B;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    u8 pad7A[2];
    s16 unk7C;
    s16 unk7E;
    u8 pad80[0x90 - 0x80];
    s32 unk90;
    struct ScriptObj *unk94;
    s16 unk98;
    s16 unk9A;
    u8 unk9C;
} ScriptObj;



/* Script file header (0x88 bytes): magic 0x00530057, then the 64 labels. */
typedef struct {
    u16 magic[2];
    u16 pad4[2];
    u16 labels[64];
} ScriptHeader;

extern ScriptCtx *D_8009E458;

#endif
