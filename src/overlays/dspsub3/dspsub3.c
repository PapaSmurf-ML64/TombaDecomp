#include "common.h"

#include "dspsub_ctx.h"
#include "agentS_obj.h"

/* NONMATCHING notes: player preset update, 45/70 words differ; GCC shares indexed table reads and schedules the fallback stores differently. */
INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E7A74);

/* NONMATCHING notes: apply menu settings, 31/73 words differ; GCC schedules setting and indexed preset reads differently. */
INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E7B8C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800E7CB0);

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

/* NONMATCHING notes: upload menu image and install tables, 28/53 words differ; GCC shares repeated table addresses and reorders the corresponding stores. */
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

/* Move the cursor between rows and return whether the input changed it. */
s32 func_800EB6A8(D3Ctx *c) {
    s16 row = c->unk16;

    if (row < 4) {
        u16 buttons = D_1F8001FC;

        if (buttons & 0x10) {
            func_8001FFE8(8);
            row = --c->unk16;
            if (row < 0) {
                c->unk16 = 8;
            } else if (row < 4) {
                if (row < 3) {
                    return 1;
                }
                c->unk16 = 2;
            }
            return 1;
        } else if (buttons & 0x40) {
            s32 adjusted;

            if ((u32)row >= 3 && (u16)(row - 4) >= 3) {
                return 1;
            }
            row = c->unk16 = row + 1;
            if (row < 4) {
                if (row >= 3) {
                    c->unk16 = 2;
                    adjusted = 1;
                } else {
                    adjusted = 0;
                }
            } else {
                adjusted = 0;
            }
            if (adjusted) {
                goto moved;
            }
            goto play_sound;
        }
    } else if (D_1F8001FC & 0x40) {
        c->unk16 = 0;
    play_sound:
        func_8001FFE8(8);
    moved:
        return 1;
    }
    return 0;
}

/* NONMATCHING notes: paged cursor movement, 3/98 words differ; GCC uses a different register for the final signed quotient. */
INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB7DC);

/* NONMATCHING notes: count-parameterized page movement, 3/92 words differ; GCC uses a different register for the final signed quotient. */
INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EB964);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EBAD4);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC7AC);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC96C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ECED8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ED0B8);
