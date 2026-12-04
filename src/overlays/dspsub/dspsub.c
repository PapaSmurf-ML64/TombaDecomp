#include "common.h"

#include "dspsub_ctx.h"

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E7B1C);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E7C34);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E7D58);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E8E10);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9004);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E91F0);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E94B8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E96A8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9900);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9C0C);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9FA8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA228);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA448);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA5F4);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA7E8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EAA60);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EAF70);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB1EC);

typedef struct { s16 x, y, w, h; } DRect;
extern void LoadImage(DRect *r, void *p);
extern u8 D_800F09B4[];
extern u8 D_800F15B4[];
extern u8 D_800F6C48[];
extern u8 D_800FD950[];
extern u8 D_800FD990[];
extern u8 D_800FD984[];
extern u8 D_800FD9F4[];
extern u8 D_800FDD20[];
extern u8 D_800FDA20[];
extern void *D_1F8003A0;
extern void *D_1F8003A4;

/* NONMATCHING notes: menu init (LoadImage + table install, cf. dspsub3 func_800EB5A0); original re-materialises D_800FD984/D_800FD990 per store, GCC CSEs them. */
INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB648);

/* NONMATCHING notes: cursor move by column unk12; regalloc (row copied into a1/a2) differs. */
/* Move the cursor to the opposite row for the current column. */
s32 func_800EB72C(D3Ctx *ctx) {
    /* Preserve the retail row registers and leaf stack frame. */
    register s32 row __asm__("$5") = ctx->unk16;
    register s32 moveRow __asm__("$6") = row;
    volatile u8 frame[1];
    register s32 next __asm__("$2");

    if (row >= 4) {
        return 0;
    }
    switch ((s32)ctx->unk12) {
    case 0:
        next = moveRow + 4;
        goto move;
    case 1:
        next = row < 3;
        if (next) {
            return 0;
        }
        next = 2;
    move:
        ctx->unk16 = next;
        return 1;
    case 2:
        goto clear;
    case 3:
    clear:
        if (row > 0) {
            ctx->unk16 = 0;
            return 1;
        }
        break;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB7BC);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EBCE0);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EBE68);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EBFC8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EC148);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EC284);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ECF9C);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED160);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED494);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED698);

extern u16 D_8009EB5A, D_1F8001FC;
extern s16 D_801102C8, D_801102D0;

/* Move the menu position with a modifier or return the pressed direction. */
s32 func_800ED7CC(void) {
    u16 held = ~D_8009EB5A;

    if (held & 0xC00) {
        if (held & 0x10) {
            D_801102C8 += 2;
        } else if (held & 0x40) {
            D_801102C8 -= 2;
        } else if (held & 0x80) {
            D_801102D0 += 2;
        } else if (held & 0x20) {
            D_801102D0 -= 2;
        }
    } else {
        u16 pressed = D_1F8001FC;

        if (pressed & 0x80) {
            return 4;
        }
        if (pressed & 0x20) {
            return 0;
        }
        if (pressed & 0x10) {
            return 2;
        }
        if (pressed & 0x40) {
            return 6;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED8D0);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EDAC4);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EE650);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EEBBC);

extern u8 D_801074A8[];
extern u8 D_8009C10B[];

/* Returns 1 + the index of the last entry of D_801074A8 whose flag in
   D_8009C10B is set (0xFF entries are empty). */
s32 func_800EEE28(void) {
    s32 last = 0;
    s32 i;

    for (i = 0; i < 0x100; i++) {
        if (D_801074A8[i] != 0xFF && D_8009C10B[D_801074A8[i]] != 0) {
            last = i;
        }
    }
    return last + 1;
}

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EEE84);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EFA10);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EFB3C);

extern u16 D_8009BCCA; /* area */
/* Text window state at 0x801102F4. */
typedef struct DText {
    s32 mode;   /* 0x801102F4 */
    u8 pad4[0x18 - 4];
    s16 x, y;
    u16 unk4;
    s16 unk6;   /* colour? */
    u8 pad8[0x10 - 8];
    void *msg;  /* 0x10 */
    void *font; /* 0x14 */
} DText;
extern DText D_801102F4;
extern void *D_80108124[];
extern void **D_801082D8[];
extern u8 D_800FEE44[];
extern void func_800EAF70(s32 a, s32 b);

extern void *D_80107F08[], *D_80107F28[];
extern void *D_80107D8C, *D_80107DA0;

/* Select the message for the stage and mode, then open the text window. */
void func_800EFEEC(D3Ctx *ctx, s32 index) {
    s32 stage = D_8009BCC8;
    void *message;
    s16 y;

    D_801102F4.x = 0x10;
    D_801102F4.y = 0xB8;
    if (stage == 0xE) {
        D_801102F4.msg = D_80107F08[D_8009BCCA];
    } else {
        D_801102F4.msg = D_80107F28[index];
    }
    switch (D_801102F4.mode) {
    case 0x26:
    case 0x27:
    case 0x2E:
        message = D_80107D8C;
        goto set_message;
    case 0xC:
        message = D_80107DA0;
    set_message:
        D_801102F4.msg = message;
        break;
    }
    y = ctx->unk10;
    D_801102F4.unk6 = 0x7B92;
    D_801102F4.font = D_800FEE44;
    D_801102F4.unk4 = y;
    func_800EAF70(5, 0);
}

extern void **D_801082E0;

/* Select the indexed message and open its text window. */
void func_800EFFF8(D3Ctx *ctx, s32 category, s32 index) {
    s32 stage = D_8009BCC8;
    s16 y;
    u32 mode;

    D_801102F4.x = 0x10;
    D_801102F4.y = 0xC8;
    if (stage == 0xE) {
        D_801102F4.msg = D_80108124[D_8009BCCA];
    } else {
        D_801102F4.msg = D_801082D8[category][index];
    }
    mode = D_801102F4.mode;
    if (mode == 0xC) {
        /* Reuse the mode temporary for the alternate table address. */
        mode = (u32)D_801082E0;
        D_801102F4.msg = ((void **)mode)[2];
    }
    y = ctx->unk10;
    D_801102F4.unk6 = 0x7B92;
    D_801102F4.font = D_800FEE44;
    D_801102F4.unk4 = y;
    func_800EAF70(5, 0);
}
