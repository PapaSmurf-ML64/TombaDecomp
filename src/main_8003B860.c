#include "common.h"
#include "script.h"

extern s32 func_8003E408(u8);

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
    case 9: case 11: take = ctx->cmpResult == 0; break;
    case 10: case 12: take = ctx->cmpResult != 0; break;
    case 14: take = ctx->cmpResult == 2; break;
    case 16: take = ctx->cmpResult != 1; break;
    case 13: take = ctx->cmpResult == 1; break;
    case 15: take = ctx->cmpResult != 2; break;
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

/* Script op DJNZ var, target: decrement vars[operand]; while it stays
   positive jump to the 16-bit target, else skip the 4-byte instruction. */
void func_8003B968(void) {
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    u8 buf[2];
    u8 *src;
    u8 *dst;
    s32 v;

    v = ctx->vars[code[ctx->pc + 1]] - 1;
    ctx->vars[code[ctx->pc + 1]] = v;
    if (v > 0) {
        dst = buf;
        src = (u8 *)((u32)ctx->pc + (u32)code) + 2;
        do {
            *dst++ = *src++;
        } while ((s32)dst < (s32)(buf + 2));
        ctx->pc = *(u16 *)buf;
    } else {
        ctx->pc += 4;
    }
}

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

/* Compare a script variable to another variable or a signed immediate. */
void func_8003BB48(u8 immediate) {
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    u8 index;
    s32 lhs;
    u8 *src;
    s32 rhs;
    s32 value;
    u8 *dst;

    /* Separate the two volatile reads so the stack setup follows the index load. */
    index = ((volatile u8 *)code)[ctx->pc + 1];
    do {
        lhs = ((volatile ScriptCtx *)ctx)->vars[index];
    } while (0);
    src = ((volatile ScriptCtx *)ctx)->pc + code;
    src += 2;
    /* Reuse the bytecode register for a fresh context read. */
    code = *(u8 **)&D_8009E458;
    if (!immediate) {
        rhs = ((ScriptCtx *)code)->vars[*src];
    } else {
        dst = (u8 *)&value;
        do {
            *dst++ = *src++;
        } while ((s32)dst < (s32)(&value + 1));
        rhs = value;
    }
    if (lhs == rhs) {
        ctx->cmpResult = 0;
    } else if (lhs < rhs) {
        ctx->cmpResult = 1;
    } else {
        ctx->cmpResult = 2;
    }
    if (!immediate) {
        ctx->pc += 3;
    } else {
        ctx->pc += 6;
    }
}

/* Script unary ops on vars[operand]: 0x18 INC, 0x19 DEC, 0x1A NOT, 0x1B NEG;
   then set unk89 from the sign of the result (func_8003B574 inlined). */
void func_8003BC34(u8 op) {
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    u8 i = *(u8 *)((u32)ctx->pc + (u32)code + 1);
    s32 v;
    switch (op) {
    case 0x18:
        ctx->vars[i]++;
        break;
    case 0x19:
        ctx->vars[i]--;
        break;
    case 0x1A:
        ctx->vars[i] = ~ctx->vars[i];
        break;
    case 0x1B:
        ctx->vars[i] = -ctx->vars[i];
        break;
    }
    v = ctx->vars[i];
    {
        ScriptCtx *c = D_8009E458;
        if (v == 0) {
            c->cmpResult = 0;
        } else if (v < 0) {
            c->cmpResult = 1;
        } else {
            c->cmpResult = 2;
        }
    }
    ctx->pc += 2;
}

/* Apply a binary arithmetic or bitwise opcode to a local variable and update its sign flag. */
void func_8003BD28(u8 op) {
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    u8 index = code[ctx->pc + 1];
    /* Reuse the address local for both switch indices and the PC increment. */
    u32 offset = index * sizeof(s32);
    s32 lhs;
    s32 rhs;
    s32 result;
    s32 immediate;
    u8 buf[4];
    u8 *src;
    u8 *dst;
    ScriptCtx *current;

    offset += (u32)ctx;
    lhs = ((ScriptCtx *)offset)->vars[0];
    offset = op;
    switch (offset) {
    case 0x1C: case 0x1E: case 0x20: case 0x22:
    case 0x24: case 0x26: case 0x28: case 0x2A:
        rhs = D_8009E458->vars[code[ctx->pc + 2]];
        immediate = 0;
        break;
    case 0x1D: case 0x1F: case 0x21: case 0x23:
    case 0x25: case 0x27: case 0x29: case 0x2B:
        dst = buf;
        src = (u8 *)((u32)ctx->pc + (u32)code) + 2;
        do {
            *dst++ = *src++;
        } while ((s32)dst < (s32)(buf + 4));
        rhs = *(s32 *)buf;
        immediate = 1;
        break;
    }
    offset = op;
    switch (offset) {
    case 0x1C: case 0x1D: result = lhs + rhs; break;
    case 0x1E: case 0x1F: result = lhs - rhs; break;
    case 0x20: case 0x21: result = lhs * rhs; break;
    case 0x22: case 0x23:
        result = 0;
        if (rhs) {
            result = lhs / rhs;
        }
        break;
    case 0x24: case 0x25:
        result = 0;
        if (rhs) {
            result = lhs % rhs;
        }
        break;
    case 0x26: case 0x27: result = lhs & rhs; break;
    case 0x28: case 0x29: result = lhs | rhs; break;
    case 0x2A: case 0x2B: result = lhs ^ rhs; break;
    }
    ctx->vars[index] = result;
    current = D_8009E458;
    if (result == 0) {
        current->cmpResult = 0;
    } else if (result < 0) {
        current->cmpResult = 1;
    } else {
        current->cmpResult = 2;
    }
    /* Reuse the operand local to keep the PC load before the immediate test. */
    rhs = ctx->pc;
    offset = (u8)immediate;
    offset = rhs + (offset ? 6 : 3);
    ctx->pc = offset;
}

/* Script op WAIT n: start a wait of n (operand byte) ticks; unk88 = 2 (waiting). */
void func_8003BF18(void) {
    ScriptCtx *ctx = D_8009E458;
    u8 n = D_8009C974[ctx->pc + 1];
    ctx->waitCount = 0;
    ctx->waitState = 2;
    ctx->pc += 2;
    ctx->waitTarget = n;
}

extern char D_80013798[]; /* "Not Script File" */

/* Script op LOAD name: copy the (unused) length-prefixed name operand, reset
   the context (func_8003B478 inlined) and re-enter the script file at
   ctx+0x80: check its magic, copy its 64 labels and set the code pointer
   (ctx+0x84) past the header. On a bad magic prints "Not Script File". */
void func_8003BF58(void) {
    ScriptCtx *ctx = D_8009E458;
    u8 *code = D_8009C974;
    u8 name[0x50];
    ScriptHeader hdr;
    ScriptHeader *h;
    ScriptHeader *file;
    s32 n;
    s32 i;

    n = code[ctx->pc + 1];
    for (i = 0; i < n; i++) {
        name[i] = code[i + ctx->pc + 2];
    }
    name[i] = 0;
    for (i = 0x3F; i >= 0; i--) {
        D_8009E640[i] = NULL;
    }
    file = *(ScriptHeader **)((u8 *)ctx + 0x80);
    ctx->waitState = 0;
    ctx->pc = 0;
    h = &hdr;
    *h = *file;
    if (*(u32 *)hdr.magic != 0x530057) {
        printf(D_80013798);
        D_8009CA04 = 0;
        return;
    }
    for (n = 0; n < 0x40; n++) {
        ctx->labels[n] = h->labels[n];
    }
    *(ScriptHeader **)((u8 *)ctx + 0x80) = file;
    *(u8 **)((u8 *)ctx + 0x84) = (u8 *)file + 0x88;
    ctx->waitState = 0;
}

void func_8003B750(void);

/* Execute a base script opcode and report whether the interpreter can continue. */
s32 func_8003C124(u8 op) {
    ScriptCtx *ctx = D_8009E458;
    s32 result;
    u8 buf[4]; /* Shared by the immediate and jump operands. */

    switch (op) {
    case 1: {
        s32 i;

        for (i = 63; i >= 0; i--) {
            D_8009E640[i] = NULL;
        }
        ctx->waitState = 0;
        ctx->pc = 0;
        result = 0;
        break;
    }
    case 2: {
        /* Keep the context and copied value live while reusing the same
           register for both variable addresses. */
        register ScriptCtx *c __asm__("$4") = D_8009E458;
        u8 *code = D_8009C974;
        u8 *p = (u8 *)(c->pc + (u32)code);
        s32 lhs = p[1];
        s32 rhs = p[2];
        register s32 value __asm__("$3");
        register u32 offset __asm__("$2");

        offset = rhs * sizeof(s32);
        offset += (u32)c;
        value = ((ScriptCtx *)offset)->vars[0];
        offset = lhs * sizeof(s32);
        offset += (u32)c;
        ((ScriptCtx *)offset)->vars[0] = value;
        c->pc += 3;
        result = 1;
        break;
    }
    case 3: {
        ScriptCtx *c = D_8009E458;
        u8 *code = D_8009C974;
        u8 *p = (u8 *)(c->pc + (u32)code);
        u8 index = p[1];
        u8 *dst = buf;
        u8 *src = p + 2;

        do {
            *dst++ = *src++;
        } while ((s32)dst < (s32)(buf + 4));
        c->vars[index] = *(s32 *)buf;
        c->pc += 6;
        result = 1;
        break;
    }
    case 4: {
        ScriptCtx *c = D_8009E458;
        u8 *code = D_8009C974;
        u8 *p = (u8 *)(c->pc + (u32)code);
        s32 first = p[1];
        s32 second = p[2];
        s32 left = c->vars[first];
        s32 right = c->vars[second];

        c->vars[first] = right;
        c->vars[second] = left;
        c->pc += 3;
        result = 1;
        break;
    }
    case 6: {
        ScriptCtx *c = D_8009E458;
        s32 index = D_8009C974[c->pc + 1];

        c->vars[index] = func_80022570();
        c->pc += 2;
        result = 1;
        break;
    }
    case 5:
        func_8003B750();
        result = 1;
        break;
    case 8: case 9: case 10: case 11: case 12:
    case 13: case 14: case 15: case 16:
        func_8003B860(op);
        result = 1;
        break;
    case 0x11: {
        ScriptCtx *c = D_8009E458;
        u8 *code = D_8009C974;
        u8 *src;
        u8 *dst;
        s32 v;

        v = c->vars[code[c->pc + 1]] - 1;
        c->vars[code[c->pc + 1]] = v;
        if (v > 0) {
            dst = buf;
            src = (u8 *)((u32)c->pc + (u32)code) + 2;
            do {
                *dst++ = *src++;
            } while ((s32)dst < (s32)(buf + 2));
            c->pc = *(u16 *)buf;
        } else {
            c->pc += 4;
        }
        result = 1;
        break;
    }
    case 0x12:
        {
            ScriptCtx *ctx = D_8009E458;
            u32 ret = ctx->pc + 2;
            (&ctx->stack[0] + ctx->sp)->w = ret;
            ctx->sp++;
            ctx->pc = ctx->labels[D_8009C974[ctx->pc + 1]] - 1;
        }
        result = 1;
        break;
    case 0x13:
        {
            ScriptCtx *ctx;
            ctx = D_8009E458;
            ctx->sp = ctx->sp - 1;
            ctx->pc = (&ctx->stack[0] + ctx->sp)->pc;
        }
        result = 1;
        break;
    case 0x14:
        {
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
        result = 1;
        break;
    case 0x15:
        {
            ScriptCtx *ctx = D_8009E458;
            ScriptCtx *s = ctx;
            s32 i;
            for (i = 0x3F; i >= 0; i--) {
                s->sp--;
                ctx->vars[i] = (&s->stack[0] + s->sp)->w;
            }
            ctx->pc++;
        }
        result = 1;
        break;
    case 0x16:
        func_8003BB48(0);
        result = 1;
        break;
    case 0x17:
        func_8003BB48(1);
        result = 1;
        break;
    case 0x18: case 0x19: case 0x1A: case 0x1B:
        func_8003BC34(op);
        result = 1;
        break;
    case 0x1C: case 0x1D: case 0x1E: case 0x1F:
    case 0x20: case 0x21: case 0x22: case 0x23:
    case 0x24: case 0x25: case 0x26: case 0x27:
    case 0x28: case 0x29: case 0x2A: case 0x2B:
        func_8003BD28(op);
        result = 1;
        break;
    case 0x2C:
        {
            ScriptCtx *ctx = D_8009E458;
            u8 n = D_8009C974[ctx->pc + 1];
            ctx->waitCount = 0;
            ctx->waitState = 2;
            ctx->pc += 2;
            ctx->waitTarget = n;
        }
        result = 0;
        break;
    default: {
        s32 i;

        for (i = 63; i >= 0; i--) {
            D_8009E640[i] = NULL;
        }
        ctx->waitState = 0;
        ctx->pc = 0;
        result = 0;
        break;
    }
    }
    return result;
}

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

/* Run the current script context for one frame: tick an active wait
   (unk88 == 2 -> 1 when done), then execute ops while running (unk88 == 1)
   until an op returns 0. Returns unk88. */
u8 func_8003C604(void) {
    ScriptCtx *ctx = D_8009E458;
    if (ctx->waitState == 2) {
        if (++ctx->waitCount >= ctx->waitTarget) {
            ctx->waitState = 1;
        }
    }
    if (ctx->waitState == 1) {
        s32 r;
        do {
            ScriptCtx *c = D_8009E458;
            u8 *code = D_8009C974;
            u8 op = code[c->pc];
            if (op < 0x80) {
                r = func_8003C124(op);
            } else {
                r = func_8003E408(op);
            }
        } while (r != 0);
        return ctx->waitState;
    }
    return ctx->waitState;
}

/* Like func_8003C604, but first makes ctx current (code pointer at 0x84). */
u8 func_8003C6C0(ScriptCtx *arg) {
    ScriptCtx *ctx;
    u8 *code = *(u8 **)((u8 *)arg + 0x84); /* probably the code pointer (overlaps labels[0x42]) */
    D_8009E458 = arg;
    D_8009C974 = code;
    ctx = arg;
    if (ctx->waitState == 2) {
        if (++ctx->waitCount >= ctx->waitTarget) {
            ctx->waitState = 1;
        }
    }
    if (ctx->waitState == 1) {
        s32 r;
        do {
            ScriptCtx *c = D_8009E458;
            u8 *code = D_8009C974;
            u8 op = code[c->pc];
            if (op < 0x80) {
                r = func_8003C124(op);
            } else {
                r = func_8003E408(op);
            }
        } while (r != 0);
        return ctx->waitState;
    }
    return ctx->waitState;
}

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

extern u32 D_8009C858;

/* Tick the stage-entry script in the areas that support it. */
void func_8003C9D4(void) {
    /* The first two cases share a status store in v0, the last two in v1. */
    if (D_8009CA04 == 0 || *(u16 *)&D_800A539C == 0x505) {
        return;
    }

    switch (D_8009BCC8) {
    case 0:
        switch (D_8009BCCA) {
        case 0:
        case 1:
        case 2:
            {
                ScriptCtx *ctx;
                register s32 status __asm__("v0");

                D_8009E458 = &D_8009EBA8;
                D_8009C974 = *(u8 **)((u8 *)&D_8009EBA8 + 0x84);
                ctx = &D_8009EBA8;
                if (ctx->waitState == 2 && ++ctx->waitCount >= ctx->waitTarget) {
                    ctx->waitState = 1;
                }
                if (ctx->waitState != 1) {
                    status = ctx->waitState;
                } else {
                    s32 result;

                    do {
                        ScriptCtx *current = D_8009E458;
                        u8 *script = D_8009C974;
                        u8 op = script[current->pc];

                        if (op < 0x80) {
                            result = func_8003C124(op);
                        } else {
                            result = func_8003E408(op);
                        }
                    } while (result != 0);
                    status = ctx->waitState;
                }
                D_8009C858 = status;
            }
            break;
        }
        break;
    case 1:
        switch (D_8009BCCA) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            {
                ScriptCtx *ctx;
                register s32 status __asm__("v0");

                D_8009E458 = &D_8009EBA8;
                D_8009C974 = *(u8 **)((u8 *)&D_8009EBA8 + 0x84);
                ctx = &D_8009EBA8;
                if (ctx->waitState == 2 && ++ctx->waitCount >= ctx->waitTarget) {
                    ctx->waitState = 1;
                }
                if (ctx->waitState != 1) {
                    status = ctx->waitState;
                } else {
                    s32 result;

                    do {
                        ScriptCtx *current = D_8009E458;
                        u8 *script = D_8009C974;
                        u8 op = script[current->pc];

                        if (op < 0x80) {
                            result = func_8003C124(op);
                        } else {
                            result = func_8003E408(op);
                        }
                    } while (result != 0);
                    status = ctx->waitState;
                }
                D_8009C858 = status;
            }
            break;
        }
        break;
    case 2:
        switch (D_8009BCCA) {
        case 0:
        case 1:
        case 2:
            {
                ScriptCtx *ctx;
                register s32 status __asm__("v1");

                D_8009E458 = &D_8009EBA8;
                D_8009C974 = *(u8 **)((u8 *)&D_8009EBA8 + 0x84);
                ctx = &D_8009EBA8;
                if (ctx->waitState == 2 && ++ctx->waitCount >= ctx->waitTarget) {
                    ctx->waitState = 1;
                }
                if (ctx->waitState != 1) {
                    status = ctx->waitState;
                } else {
                    s32 result;

                    do {
                        ScriptCtx *current = D_8009E458;
                        u8 *script = D_8009C974;
                        u8 op = script[current->pc];

                        if (op < 0x80) {
                            result = func_8003C124(op);
                        } else {
                            result = func_8003E408(op);
                        }
                    } while (result != 0);
                    status = ctx->waitState;
                }
                D_8009C858 = status;
            }
            break;
        }
        break;
    case 0x13:
        switch (D_8009BCCA) {
        case 0:
        case 1:
            {
                ScriptCtx *ctx;
                register s32 status __asm__("v1");

                D_8009E458 = &D_8009EBA8;
                D_8009C974 = *(u8 **)((u8 *)&D_8009EBA8 + 0x84);
                ctx = &D_8009EBA8;
                if (ctx->waitState == 2 && ++ctx->waitCount >= ctx->waitTarget) {
                    ctx->waitState = 1;
                }
                if (ctx->waitState != 1) {
                    status = ctx->waitState;
                } else {
                    s32 result;

                    do {
                        ScriptCtx *current = D_8009E458;
                        u8 *script = D_8009C974;
                        u8 op = script[current->pc];

                        if (op < 0x80) {
                            result = func_8003C124(op);
                        } else {
                            result = func_8003E408(op);
                        }
                    } while (result != 0);
                    status = ctx->waitState;
                }
                D_8009C858 = status;
            }
            break;
        }
        break;
    }
}
