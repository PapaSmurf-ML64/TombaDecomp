#include "common.h"

extern Obj *D_8009E454;

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80120708", func_80120708);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80120708", func_80120AC8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80120708", func_80120D48);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80120708", func_80120E90);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80120708", func_801210A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80120708", func_8012137C);


/* Position the object at its rotated offset from the reference object. */
void func_8012154C(Obj *obj) {
    s32 angle = ((u32)D_8009E454->unk8C + 0x400) & 0xFFF;
    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
    s32 sine = rsin(angle);
    s32 y = sine * (s16)obj->unkBA;
    Obj *reference = D_8009E454;

    obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80120708", func_801215FC);
