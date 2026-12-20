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

typedef Pair16 S16Pair;

/* 16.16 x/y/z as halfwords (2-byte aligned, so struct copies use lwl/lwr). */
typedef struct {
    u16 xfrac;
    s16 x;
    u16 yfrac;
    s16 y;
    u16 zfrac;
    s16 z;
} FixPos;




/* Script file header (0x88 bytes): magic 0x00530057, then the 64 labels. */
typedef struct {
    u16 magic[2];
    u16 pad4[2];
    u16 labels[64];
} ScriptHeader;

extern ScriptHeader *D_1F8002B8;
extern ScriptCtx *D_8009E458;
extern ScriptCtx D_8009EBA8;
extern s32 D_8009CA04; /* Set to 1 or 2 when a stage-entry event starts. */

s32 func_8003B2C8(ScriptHeader *file, ScriptCtx *ctx);
s32 func_8003B410(ScriptCtx *ctx, s32 label);
void func_8003B478(ScriptCtx *ctx);

#endif
