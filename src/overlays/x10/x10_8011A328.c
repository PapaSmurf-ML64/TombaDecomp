#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011A328", func_8011A328);

/* NONMATCHING notes: 16/70 words differ solely in the object pointer register with camera locals and an ordered animation store. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011A328", func_8011A538);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011A328", func_8011A650);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011A328", func_8011AAF4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011A328", func_8011ADC0);

extern Obj *D_8009E454;

/* Position the object at its rotated offset from the reference object. */
void func_8011AFCC(Obj *obj) {
    s32 angle = ((u32)D_8009E454->unk8C + 0x400) & 0xFFF;
    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
    s32 sine = rsin(angle);
    s32 y = sine * (s16)obj->unkBA;
    Obj *reference = D_8009E454;

    obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
}

/* On a button press, reset motion and activate the last linked object. */
void func_8011B07C(Obj *obj) {
    Obj *child, *first;
    s32 x;
    Fix32 *pos;

    if (!(D_1F8001FC & D_1F8003C6)) return;
    D_8009C618 = 0;
    obj->padA8[1] = 0;
    if (D_8009C61A - 5 < 3) D_8009E454->unk0 = 1;
    obj->unk9C = 1;
    obj->unk20 = 10;
    obj->unk80 = 0;
    obj->unk82 = 0;
    obj->unk7C = 0;
    obj->unk7E = 0;
    first = D_8009E454->unk94;
    /* A back edge keeps the class assignment inside the linked-list walk. */
    if (first) {
        child = first;
        if (!child->unk94) {
            child->unk0 = 1;
        } else {
next:
            child->unk0 = 3;
            child = child->unk94;
            if (child->unk94) goto next;
            child->unk0 = 1;
        }
    }
    pos = obj->unk40;
    x = pos->h.i;
    /* Finish the position update before testing the button configuration. */
    *(volatile s16 *)&pos->h.i = (obj->unk2E & 1) ? x + 16 : x - 16;
    if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4)) {
        obj->unkA7 = 1;
    }
    D_8009B698[4] = 0;
    obj->unk5 = 2;
    obj->unk6 = 0;
}
