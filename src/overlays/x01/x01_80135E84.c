#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_80135E84);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_80136554);

extern void *D_8013D8E0;

/* Spawn a type 0x17 object in state 2 with the player facing bit. */
void func_801367F8(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = func_80018354();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0x17;
        obj->unk2E = D_800A53C6 & 1;
        /* Scalar position stores keep the facing load ahead of all three writes. */
        *(s32 *)((u8 *)obj + 0x10) = (u32)x << 16;
        *(s32 *)((u8 *)obj + 0x14) = (u32)y << 16;
        *(s32 *)((u8 *)obj + 0x18) = (u32)z << 16;
        obj->unk3 = subtype;
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013D8E0;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_801368D4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_80136A4C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_80136CA0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_80136E34);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_801370C4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80135E84", func_801376D4);
