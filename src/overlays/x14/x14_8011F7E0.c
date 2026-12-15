#include "agentM5_x14.h"

extern u8 D_8009BCA6;
void func_80116778(Obj *obj);

/* Spawn type 0x4F and reset the animation state when the timer expires. */
void func_8011F7E0(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk0 = 2;
        D_8009C618 = 0;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        func_8011CBD0(obj, 20);
        obj->unk7++;
        func_8011EB94();
        break;
    case 1:
        if (func_80022A50(obj)) {
            func_8011CBD0(obj, 21);
            obj->unk7++;
        }
        break;
    case 2:
        if (func_80022A50(obj)) {
            func_80116778(obj);
            D_8009BCC0 = 0;
            func_8011CC8C(obj);
            func_80115FEC(obj);
            obj->unk7++;
            func_8011EBCC();
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            X14Timing *timing = (X14Timing *)obj->unk94;
            s32 index = *(s16 *)obj->padAE;

            obj->unk7++;
            timing += index;
            obj->unk20 = timing->delay;
            func_8011CBD0(obj, 18);
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            work->unkE = 1;
        }
        break;
    }
}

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
