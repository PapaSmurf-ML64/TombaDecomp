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

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9ED0);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800E9FA8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA228);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA448);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA5F4);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EA7E8);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EAA60);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EAF70);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB1EC);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB648);

/* NONMATCHING notes: cursor move by column unk12; regalloc (row copied into a1/a2) differs. */
INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EB72C);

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

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800ED7CC);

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

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EFEEC);

INCLUDE_ASM("asm/overlays/dspsub/nonmatchings/dspsub", func_800EFFF8);
