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

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011A328", func_8011B07C);
