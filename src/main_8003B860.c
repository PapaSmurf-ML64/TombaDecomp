#include "common.h"
#include "agentC_script.h"

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003B860);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003B968);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BA00);

/* Script op: return from subroutine (pop pc from the context call stack). */
void func_8003BA60(void) {
    ScriptCtx *ctx;
    ctx = D_8009E458;
    ctx->sp = ctx->sp - 1;
    ctx->pc = (&ctx->stack[0] + ctx->sp)->pc;
}

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BA94);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BAF0);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BB48);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BC34);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BD28);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BF18);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BF58);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C124);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C5A4);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C604);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C6C0);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C78C);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C9D4);
