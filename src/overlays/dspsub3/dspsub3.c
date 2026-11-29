#include "common.h"

/* Menu context (partial). */
typedef struct D3Ctx {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;      /* 0x12: cursor column / mode */
    s16 pad14;
    s16 unk16;      /* 0x16: cursor row */
    u8 pad18[0x1E - 0x18];
    s16 unk1E;
    u8 pad20[0x48 - 0x20];
    void *unk48[8]; /* 0x48: handler / data pointers */
} D3Ctx;


INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E7A74);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E7B8C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E7CB0);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E889C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E8B6C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E8D68);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E8F5C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9148);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9410);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9600);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9858);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9B64);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E9F00);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA180);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA3A0);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA54C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA740);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EA9B8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EAEC8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB144);

/* NONMATCHING notes: LoadImage + table install; original re-materialises each address (no CSE), mine CSEs. */
INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB5A0);

/* Cursor up from the bottom row (3) to row 2; returns 1 if it moved. */
s32 func_800EB674(D3Ctx *c) {
    s16 row = c->unk16;

    if (row < 4) {
        if (row < 3) {
            return 0;
        }
        c->unk16 = 2;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB6A8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB7DC);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB964);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EBAD4);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC148);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC7AC);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC96C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ECAF4);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ECED8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ED0B8);
