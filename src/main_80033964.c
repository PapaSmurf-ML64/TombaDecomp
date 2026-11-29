#include "common.h"
#include "agentC_script.h"

extern s32 D_8007D6A0;
extern u8 *D_8009C974; /* current script bytecode */
extern u16 func_80022570(void);
typedef struct { s16 vx, vy, vz, pad; } AgentC_SVECTOR;
extern s32 RotTransPers(AgentC_SVECTOR *, s32 *, s32 *, s32 *);
extern u8 *D_1F800354;
extern void func_8003EF50(void *, void *);
extern void func_80017498(void *, s32, s32, s32, s32);
#define DECOMP_BUF ((void *)0x801FBE00) /* scratch buffer for unpacked data */
extern u8 D_8009C61A;
extern void func_80034C14(u8 *);
extern void func_80036F98(u8 *);
extern void func_8011AA0C(u8 *);
extern void func_8011EE60(u8 *);
extern void func_800384F0(u8 *, s32);
extern void *D_8009E640[]; /* object slot table, 64 entries */

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80033964);

extern u16 D_8009BCC8; /* stage */
extern void func_80120054(void);
extern void func_80119BCC(void);
extern void func_80115724(void);

/* Per-stage hook: call the overlay routine for stage 0, 6 or 11. */
void func_80033F50(void) {
    u16 stage = D_8009BCC8;
    if (stage == 0) {
        func_80120054();
    } else if (stage == 6) {
        func_80119BCC();
    } else if (stage == 11) {
        func_80115724();
    }
}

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

extern s32 D_1F800198;
extern u8 D_800A3D08[];
extern void (*D_8007D57C[])(u8 *);

/* Runs the update handler D_8007D57C[type] for each active entry of
   D_800A3D08 (10 entries of 0x6C bytes), index kept in scratchpad D_1F800198. */
void func_8003438C(void) {
    u8 *p = D_800A3D08;
    for (D_1F800198 = 0; D_1F800198 < 10; D_1F800198++, p += 0x6C) {
        if (p[0] != 0) {
            D_8007D57C[p[2]](p);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034420);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034524);

extern void func_80101574(u8 *);
extern void func_800E92C0(u8 *);
extern void func_800EA898(u8 *);
extern void func_800E9ED0(u8 *);

/* Dispatch on obj[2] (type 0..3) to overlay handlers. */
void func_800346A8(u8 *obj) {
    switch (obj[2]) {
    case 0:
        func_80101574(obj);
        break;
    case 1:
        func_800E92C0(obj);
        break;
    case 2:
        func_800EA898(obj);
        break;
    case 3:
        func_800E9ED0(obj);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003473C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003481C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800348FC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800349DC);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034AB8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80034C14);

/* Run func_80034C14 while obj[5] (mode) is 0, 1 or 2. */
void func_80036440(u8 *obj) {
    switch (obj[5]) {
    case 0:
        func_80034C14(obj);
        break;
    case 1:
        func_80034C14(obj);
        break;
    case 2:
        func_80034C14(obj);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036494);

/* If obj[6] == 0: clear halfword 0x22 and call func_800384F0(obj, D_8009C61A - 5). */
void func_800365DC(u8 *obj) {
    if (obj[6] == 0) {
        *(s16 *)(obj + 0x22) = 0;
        func_800384F0(obj, D_8009C61A - 5);
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036618);

extern ScriptObj D_800A5398; /* player */

/* NONMATCHING notes: player-in-box test ((u16)(r + dpos) <= 2r on unk40->unk2 and pos.y); best 10/27 with r=0/if form, result register and player load order differ. */
INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800369BC);

extern s16 func_8002331C(S16Pair, S16Pair);

/* Probably the angle/direction from obj to the player in the x/pos.y plane
   (both points passed by value as packed s16 pairs). */
s16 func_80036A28(ScriptObj *obj) {
    S16Pair b;
    S16Pair a;
    a.unk0 = obj->unk40->unk2;
    a.unk2 = obj->pos.y;
    b.unk0 = D_800A5398.unk40->unk2;
    b.unk2 = D_800A5398.pos.y;
    return func_8002331C(a, b);
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036A8C);

extern s16 func_80036618(u8 *);

/* Run func_80036618 (probably a movement/step routine); on result 0/1 or 2
   set halfword 0x20 to 5. Returns 1 only for result 2. */
s32 func_80036C14(u8 *obj) {
    s32 r = 0;
    switch (func_80036618(obj)) {
    case 0:
    case 1:
        *(s16 *)(obj + 0x20) = 5;
        break;
    case 2:
        *(s16 *)(obj + 0x20) = 5;
        r = 1;
        break;
    }
    return r;
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036C88);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036DB0);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036DF8);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_80036F98);

/* Run func_80036F98 while obj[5] (mode) is 0, 1 or 2. */
void func_80038358(u8 *obj) {
    switch (obj[5]) {
    case 0:
        func_80036F98(obj);
        break;
    case 1:
        func_80036F98(obj);
        break;
    case 2:
        func_80036F98(obj);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800383AC);

/* NONMATCHING notes: anim start (A4=1, A0=tbl+tbl[i+1], copy player F-2/x/y/z); original loads *&D_1F800340 twice via one lui/addiu before sb A4; best 11/32 (array global, A0 before A4, player F as scalar). */
INCLUDE_ASM("asm/nonmatchings/main_80033964", func_800384F0);


/* NONMATCHING notes: csqrt((|dx|^2+|dy|^2)<<12)<<4>>16 distance to player (unk40->unk2, pos.y); GCC keeps obj in a1 and dx in a0, original obj a0/dx v0; best 26/33 via local copy of obj. */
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

/* NONMATCHING notes: RotTransPers origin -> out[0..1]; original keeps sxy in v1, GCC uses v0 */
INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B214);

/* NONMATCHING notes: unpack archive entry i to 0x801FBE00 + func_80017498; addu operand order differs */
INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B26C);

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B2C8);

/* Start script ctx at label: returns 1 if already running, 2 if the label is empty, else
   resets stack/vars, sets pc and returns 0. */
s32 func_8003B410(ScriptCtx *ctx, s32 label) {
    s32 i;
    if (ctx->unk88 != 0) {
        return 1;
    }
    if (ctx->labels[label] == 0) {
        return 2;
    }
    ctx->unk88 = 1;
    ctx->pc = ctx->labels[label] - 1;
    ctx->sp = 0;
    for (i = 0x4F; i >= 0; i--) {
        ctx->vars[i] = 0; /* clears vars and the operand registers after them */
    }
    return 0;
}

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

/* Fetch a script operand: a local var (indexed by *p) or, if imm, a 32-bit immediate at p. */
s32 func_8003B510(u8 *p, u8 imm) {
    ScriptCtx *ctx = D_8009E458;
    s32 v;
    s32 i;
    if (imm == 0) {
        return ctx->vars[*p];
    }
    for (i = 0; i < 4; i++) {
        ((u8 *)&v)[i] = *p++;
    }
    return v;
}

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

/* NONMATCHING notes: SWAP vars[op1], vars[op2]; register assignment of the two indices differs (index version gets 9/22 words: operand load order) */
INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B68C);

/* Script op: vars[operand] = func_80022570() (u16, probably a random number). */
void func_8003B6E4(void) {
    ScriptCtx *ctx = D_8009E458;
    s32 idx = D_8009C974[ctx->pc + 1];
    ctx->vars[idx] = func_80022570();
    ctx->pc += 2;
}

INCLUDE_ASM("asm/nonmatchings/main_80033964", func_8003B750);
