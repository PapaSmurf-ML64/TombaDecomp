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

extern u16 D_8009C60C;

/* Handle directional input in the global eight-entry paged list. */
s32 func_800EB7DC(D3Ctx *c) {
    /* Keep the signed index and the rounded quotient in separate registers. */
    register s32 index __asm__("$3");
    u16 buttons = D_1F8001FC;
    register s32 page __asm__("$4");

    if (buttons & 0x10) {
        if ((s16)(c->unk1E % 8) > 0) {
            c->unk1E--;
            func_8001FFE8(8);
        }
    } else if (buttons & 0x40) {
        if ((s16)(c->unk1E % 8) < 7 && c->unk1E < D_8009C60C - 1) {
            c->unk1E++;
            func_8001FFE8(8);
        }
    } else {
        if (buttons & 0x80) {
            if (c->unk1E >= 8) {
                func_8001FFE8(8);
                c->unk1E -= 8;
            }
        } else if (buttons & 0x20) {
            /* The scalar store keeps the count load after this update. */
            *(s16 *)((u8 *)c + 0x1E) += 8;
            if (c->unk1E >= D_8009C60C) {
                c->unk1E -= 8;
            } else {
                func_8001FFE8(8);
            }
        } else {
            return 0;
        }
        index = c->unk1E;
        page = index;
        if (index < 0) {
            page = index + 7;
        }
        page >>= 3;
        if (page != c->pad14) {
            c->pad14 = page;
        }
    }
    return 1;
}

/* Handle directional input within a list of eight-entry pages. */
s32 func_800EB964(D3Ctx *c, s32 count) {
    /* Keep the signed index and the rounded quotient in separate registers. */
    register s32 index __asm__("$3");
    u16 buttons = D_1F8001FC;
    register s32 page __asm__("$4");

    if (buttons & 0x10) {
        if ((s16)(c->unk1E % 8) > 0) {
            c->unk1E--;
            func_8001FFE8(8);
        }
    } else if (buttons & 0x40) {
        if ((s16)(c->unk1E % 8) < 7 && c->unk1E < count - 1) {
            c->unk1E++;
            func_8001FFE8(8);
        }
    } else {
        if (buttons & 0x80) {
            if (c->unk1E >= 8) {
                func_8001FFE8(8);
                c->unk1E -= 8;
            }
        } else if (buttons & 0x20) {
            c->unk1E += 8;
            if (c->unk1E >= count) {
                c->unk1E -= 8;
            } else {
                func_8001FFE8(8);
            }
        } else {
            return 0;
        }
        index = c->unk1E;
        page = index;
        if (index < 0) {
            page = index + 7;
        }
        page >>= 3;
        if (page != c->pad14) {
            c->pad14 = page;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EBAD4);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC7AC);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800EC96C);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ECED8);

INCLUDE_ASM("asm/overlays/dspsub3/nonmatchings/dspsub3", func_800ED0B8);
