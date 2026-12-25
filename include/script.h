#ifndef SCRIPT_H
#define SCRIPT_H

#include "common.h"

/* Script interpreter context (g_ScriptCtx). Opcode handlers read their
   operands from vars at 0x1190.. and advance pc at 0x8A. */
typedef struct {
    u16 labels[0x44]; /* 0x00: jump/call targets indexed by operand byte */
    u8 waitState;     /* 0x88: wait/yield state */
    u8 cmpResult;     /* 0x89: last comparison result (0/1/2) */
    u16 pc;           /* 0x8A */
    u16 sp;           /* 0x8C: call stack depth */
    u8 pad8E[2];
    union { u32 w; u16 pc; } stack[(0x1090 - 0x90) / 4]; /* 0x90: call/push stack */
    s32 vars[64];     /* 0x1090: local variables (saved/restored with PUSH/POP ALL) */
    s32 arg0;         /* 0x1190: opcode arg 0 */
    s32 arg1;         /* 0x1194: opcode arg 1 */
    s32 arg2;         /* 0x1198: opcode arg 2 */
    s32 arg3;         /* 0x119C: opcode arg 3 */
    s32 arg4;         /* 0x11A0: opcode arg 4 */
    s32 arg5;         /* 0x11A4: opcode arg 5 */
    s32 arg6;         /* 0x11A8: opcode arg 6 */
    s32 arg7;         /* 0x11AC: opcode arg 7 */
    u8 pad11B0[0x11D0 - 0x11B0];
    u32 waitCount;    /* 0x11D0: wait counter */
    u32 waitTarget;   /* 0x11D4: wait target */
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

extern ScriptHeader *sp_ScriptHeader;
extern ScriptCtx *g_ScriptCtx;
extern ScriptCtx g_MainScriptCtx;
extern s32 g_EntrySoundEvent; /* Set to 1 or 2 when a stage-entry event starts. */

s32 Script_Attach(ScriptHeader *file, ScriptCtx *ctx);
s32 Script_Start(ScriptCtx *ctx, s32 label);
void Script_Reset(ScriptCtx *ctx);

#endif
