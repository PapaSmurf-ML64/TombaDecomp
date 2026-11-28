#include "common.h"
#include "agentC_script.h"

extern s32 D_8007D6A0;
extern u8 D_8009C61A;
extern void func_8011AA0C(u8 *);
extern void func_8011EE60(u8 *);
extern void func_800384F0(u8 *, s32);
extern void *D_8009E640[]; /* object slot table, 64 entries */

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80033964);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80033F50);

/* Dispatch on obj[3]: 0 -> func_8011AA0C, else func_8011EE60 (overlay code). */
void func_80033FB0(u8 *obj) {
    if (obj[3] == 0) {
        func_8011AA0C(obj);
    } else {
        func_8011EE60(obj);
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80033FF0);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800340FC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800341AC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003438C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034420);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034524);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800346A8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003473C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003481C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800348FC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800349DC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034AB8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034C14);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036440);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036494);

/* If obj[6] == 0: clear halfword 0x22 and call func_800384F0(obj, D_8009C61A - 5). */
void func_800365DC(u8 *obj) {
    if (obj[6] == 0) {
        *(s16 *)(obj + 0x22) = 0;
        func_800384F0(obj, D_8009C61A - 5);
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036618);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800369BC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036A28);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036A8C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036C14);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036C88);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036DB0);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036DF8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036F98);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80038358);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800383AC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800384F0);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80038570);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800385EC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80038748);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003887C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80038AC0);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003A10C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003A310);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003A384);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003A4F8);

/* Setter for D_8007D6A0. */
void func_8003A604(s32 a0) {
    D_8007D6A0 = a0;
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003A614);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003A8A8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B0D4);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B214);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B26C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B2C8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B410);

/* Reset a script context: clear the 64-entry object table D_8009E640, clear unk88 and pc. */
void func_8003B478(ScriptCtx *ctx) {
    s32 i;
    for (i = 0x3F; i >= 0; i--) {
        D_8009E640[i] = NULL;
    }
    ctx->unk88 = 0;
    ctx->pc = 0;
}

/* Read an unaligned little-endian u16 from a byte stream. */
u16 func_8003B4A0(u8 *src) {
    u16 v;
    s32 i;
    for (i = 0; i < 2; i++) {
        ((u8 *)&v)[i] = *src++;
    }
    return v;
}

/* Read an unaligned 32-bit value from a byte stream. */
s32 func_8003B4D8(u8 *src) {
    s32 v;
    s32 i;
    for (i = 0; i < 4; i++) {
        ((u8 *)&v)[i] = *src++;
    }
    return v;
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B510);

/* Set current script context unk89 from the sign of a0 (0 -> 0, <0 -> 1, >0 -> 2). */
void func_8003B574(s32 a0) {
    ScriptCtx *ctx = D_8009E458;
    if (a0 == 0) {
        ctx->unk89 = 0;
    } else if (a0 < 0) {
        ctx->unk89 = 1;
    } else {
        ctx->unk89 = 2;
    }
}

/* Script wait tick: increment counter, set unk88 (done) once it reaches the target. */
void func_8003B5A4(void) {
    ScriptCtx *ctx = D_8009E458;
    if (++ctx->unk11D0 >= ctx->unk11D4) {
        ctx->unk88 = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B5D8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B68C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B6E4);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B750);
