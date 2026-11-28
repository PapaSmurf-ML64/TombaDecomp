#include "common.h"
#include "agentC_script.h"

extern u8 *D_8009C974; /* current script bytecode */
extern void func_8003C124(u8);
extern void func_8003E408(u8);

/* Script conditional jump (ops 8..0x10): test the last compare result (unk89)
   and jump to the 16-bit target operand, else skip the 3-byte instruction. */
void func_8003B860(u8 op) {
    u8 *code = D_8009C974;
    ScriptCtx *ctx = D_8009E458;
    u8 take;
    u8 buf[2];
    u8 *src;
    u8 *dst;

    switch (op) {
    case 8: take = 1; break;
    case 9: case 11: take = ctx->unk89 == 0; break;
    case 10: case 12: take = ctx->unk89 != 0; break;
    case 14: take = ctx->unk89 == 2; break;
    case 16: take = ctx->unk89 != 1; break;
    case 13: take = ctx->unk89 == 1; break;
    case 15: take = ctx->unk89 != 2; break;
    }
    if (take) {
        dst = buf;
        src = (u8 *)((u32)ctx->pc + (u32)code) + 1;
        do {
            *dst++ = *src++;
        } while ((s32)dst < (s32)(buf + 2));
        ctx->pc = *(u16 *)buf;
    } else {
        ctx->pc += 3;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003B968);

/* Script op CALL label: push return pc (pc + 2) and jump to labels[operand] (- 1, the dispatcher adds it back). */
void func_8003BA00(void) {
    ScriptCtx *ctx = D_8009E458;
    u32 ret = ctx->pc + 2;
    (&ctx->stack[0] + ctx->sp)->w = ret;
    ctx->sp++;
    ctx->pc = ctx->labels[D_8009C974[ctx->pc + 1]] - 1;
}

/* Script op: return from subroutine (pop pc from the context call stack). */
void func_8003BA60(void) {
    ScriptCtx *ctx;
    ctx = D_8009E458;
    ctx->sp = ctx->sp - 1;
    ctx->pc = (&ctx->stack[0] + ctx->sp)->pc;
}

/* Script op: push all 64 local vars onto the stack. */
void func_8003BA94(void) {
    ScriptCtx *ctx = D_8009E458;
    ScriptCtx *s = ctx;
    ScriptCtx *v = ctx;
    s32 i;
    for (i = 0; i < 0x40; i++) {
        s32 t = v->vars[0];
        (&s->stack[0] + s->sp)->w = t;
        s->sp++;
        v = (ScriptCtx *)((s32 *)v + 1);
    }
    ctx->pc++;
}

/* Script op: pop all 64 local vars from the stack. */
void func_8003BAF0(void) {
    ScriptCtx *ctx = D_8009E458;
    ScriptCtx *s = ctx;
    s32 i;
    for (i = 0x3F; i >= 0; i--) {
        s->sp--;
        ctx->vars[i] = (&s->stack[0] + s->sp)->w;
    }
    ctx->pc++;
}

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BB48);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BC34);

/* NONMATCHING notes: script arithmetic ops 0x1C..0x2B (add/sub/mul/div/mod/and/or/xor, var or imm32); logic and size match, register allocation differs (code ptr t1 vs t0, switch index t0 vs a1). */
INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BD28);

/* Script op WAIT n: start a wait of n (operand byte) ticks; unk88 = 2 (waiting). */
void func_8003BF18(void) {
    ScriptCtx *ctx = D_8009E458;
    u8 n = D_8009C974[ctx->pc + 1];
    ctx->unk11D0 = 0;
    ctx->unk88 = 2;
    ctx->pc += 2;
    ctx->unk11D4 = n;
}

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003BF58);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C124);

/* Execute one script opcode: < 0x80 -> func_8003C124, else func_8003E408 (extended ops). */
void func_8003C5A4(void) {
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    u8 op = code[ctx->pc];
    if (op < 0x80) {
        func_8003C124(op);
    } else {
        func_8003E408(op);
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C604);

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C6C0);

extern u16 D_8009BCC8; /* stage */
extern u16 D_8009BCCA; /* area within stage */
extern u16 D_8009EBA0; /* stage offset added before dispatch */
extern s32 D_8009CA04; /* set to 1/2 when a stage-entry event was started */
extern u8 D_8009C119;
extern u8 D_8009C120;
extern u8 D_8009C121;
extern u8 D_8009C245;
extern void func_80021BC4(s32, s32);

/* Pick the stage/area entry event (func_80021BC4(0xF, n)) and record in
   D_8009CA04 whether one was started (1) or a variant (2). */
void func_8003C78C(void) {
    D_8009CA04 = 0;
    switch (D_8009BCC8 + D_8009EBA0) {
    case 0:
        switch (D_8009BCCA) {
        case 0:
        case 1:
        case 2:
            func_80021BC4(0xF, 6);
            D_8009CA04 = 1;
            break;
        }
        break;
    case 1:
    case 7:
        switch (D_8009BCCA) {
        case 0:
        case 1:
            if (D_8009C119 != 0xFF) {
                func_80021BC4(0xF, 0);
                D_8009CA04 = 1;
            }
            if (D_8009C120 == 0xFF) {
                if (D_8009C121 == 0) {
                    func_80021BC4(0xF, 0);
                    D_8009CA04 = 1;
                } else if (D_8009C245 == 2) {
                    func_80021BC4(0xF, 0);
                    D_8009CA04 = 1;
                }
            }
            break;
        case 2:
            func_80021BC4(0xF, 5);
            D_8009CA04 = 1;
            break;
        case 3:
            func_80021BC4(0xF, 4);
            D_8009CA04 = 1;
            break;
        case 4:
            func_80021BC4(0xF, 3);
            D_8009CA04 = 1;
            break;
        }
        break;
    case 2:
        switch (D_8009BCCA) {
        case 0:
            if (D_8009C120 == 1) {
                func_80021BC4(0xF, 8);
            } else {
                func_80021BC4(0xF, 1);
            }
            D_8009CA04 = 2;
            break;
        case 1:
            func_80021BC4(0xF, 2);
            D_8009CA04 = 1;
            break;
        case 2:
            func_80021BC4(0xF, 7);
            D_8009CA04 = 1;
            break;
        }
        break;
    case 19:
        switch (D_8009BCCA) {
        case 0:
            if (D_8009C120 == 1) {
                func_80021BC4(0xF, 8);
            } else {
                func_80021BC4(0xF, 1);
            }
            D_8009CA04 = 2;
            break;
        case 1:
            func_80021BC4(0xF, 2);
            D_8009CA04 = 1;
            break;
        }
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8003B860", func_8003C9D4);
