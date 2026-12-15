#include "common.h"

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_80121DF0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_8012212C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_8012225C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_801222E4);

/* Spawn a type-0x4B object eight units to the side of its parent. */
void func_801229DC(Obj *parent) {
    Obj *child = func_80018354();

    if (child != NULL) {
        s32 offset;

        child->unk0 = 2;
        child->unk2 = 0x4B;
        child->unkF = -12;
        child->unkA = 2;
        child->unk8C = 0;
        child->unk3 = 1;
        child->unkC = 2;
        offset = parent->unk2E ? -8 : 8;
        child->x.h.i = parent->x.h.i + offset;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_80122A74);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_80122DF0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_801230A8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_801234A0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_80123760);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_80123814);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_80123B8C);

/* Clamp at the outer bounds or probe eight units in the direction of travel. */
s32 func_80123C60(Obj *obj) {
    s32 offset;
    s32 facing;

    if (obj->unk80 < 0) {
        offset = -8;
        facing = 1;
        if (obj->unk40->h.i < D_800A38E4 - 152) {
            obj->unk40->h.i = D_800A38E4 - 152;
            return 1;
        }
    } else {
        offset = 8;
        facing = 0;
        if (obj->unk40->h.i > D_800A38E6 + 152) {
            obj->unk40->h.i = D_800A38E6 + 152;
            return 1;
        }
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing) != 0;
}

extern u8 D_80125A3C[], D_80125A4C[];

/* Test a square centered on the camera. */
static inline s32 inCameraRange(Obj *obj, s32 radius) {
    s32 width = 2 * radius;

    if ((u16)(obj->unk40->h.i - D_1F80016A + radius) > width) {
        return 0;
    }
    return (u16)(obj->y.h.i - D_1F80016E + radius) <= width;
}

/* Choose a random entry from the near or far table, or zero outside both. */
s32 func_80123D14(Obj *obj) {
    if (inCameraRange(obj, 64)) {
        return D_80125A3C[func_80022570() & 15];
    }
    if (inCameraRange(obj, 128)) {
        return D_80125A4C[func_80022570() & 15];
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_80123E14);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_8012426C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_80121DF0", func_801244F8);
