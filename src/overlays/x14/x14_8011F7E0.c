#include "common.h"

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_8011F7E0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_8011F97C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_8011FA04);

extern s16 D_801258F4[];

/* Spawn three objects with the selected facing, offsets and initial speeds. */
void func_8011FF98(Obj *parent, s32 flags) {
    s32 offset, facing, i;

    if ((flags & 3) == 2) {
        offset = -36;
        facing = 1;
    } else {
        offset = 36;
        facing = 0;
    }
    for (i = 0; i < 3; i++) {
        Obj *obj = func_80018354();

        if (obj) {
            obj->unk0 = 2;
            obj->unk2 = 0x46;
            obj->unk3 = i + 1;
            obj->unk2E = facing;
            obj->unk80 = D_801258F4[i * 2];
            if ((flags & 3) == 1) {
                obj->unk80 = -obj->unk80;
            }
            obj->unk82 = D_801258F4[i * 2 + 1];
            if (!(flags & 4)) {
                obj->x.h.i = parent->x.h.i + offset;
                obj->unkC = 0;
            } else {
                obj->unk82 -= 512;
                obj->unkC = 1;
                obj->x.h.i = parent->x.h.i;
            }
            obj->y.h.i = parent->y.h.i;
            obj->z.h.i = parent->z.h.i;
        }
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_801200E4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_801204B4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_80120534);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_80120738);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_801208F4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_80120AB0);

/* Spawn six type 0x47 objects with the parent's appearance and position. */
void func_80120BA0(Obj *parent, u8 subtype) {
    s32 i;

    for (i = 0; i < 6; i++) {
        Obj *child = func_80018354();

        if (child) {
            child->unk0 = 2;
            child->unk2 = 0x47;
            child->unk3 = subtype;
            child->unkC = i + 1;
            child->unk4 = 2;
            child->unkA = parent->unkA;
            child->unk1E = parent->unk1E;
            child->unkD = parent->unkD;
            child->unk3C = parent->unk3C;
            child->unkF = parent->unkF;
            child->x.w = parent->x.h.i << 16;
            child->y.w = parent->y.h.i << 16;
            child->z.w = parent->z.h.i << 16;
        }
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_80120C90);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_80120E90);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_8011F7E0", func_8012104C);
