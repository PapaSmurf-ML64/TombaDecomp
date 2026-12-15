#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_801172E8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_8011767C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80117A74);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80117BBC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80117CE8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80117E10);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80117F6C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_801180F8);

/* Spawn a type 0x1F object and start its lifetime timer. */
void func_80118534(s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk0 = 1;
        obj->unk2 = 0x1F;
        obj->unk3 = 0;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
        obj->unk20 = 0xC;
    }
}

extern void *D_8013D9FC[];

/* Initialize the scaled sprite and advance when its animation finishes. */
void func_801185B8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype;
        u32 model;

        obj->unk4 = state + 1;
        obj->unk1E = 8;
        obj->unkA = 1;
        obj->unk64 = 0x1400;
        obj->unkF = -20;
        obj->unkD = 0x80;
        subtype = obj->unk3;
        model = D_1F8002D4[0];
        obj->unk3C = model;
        obj->unk24 = D_8013D9FC[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        if (func_80022A50(obj)) {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 0x2D object with the supplied subtype and position. */
void func_801186AC(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *xPos = obj->unk40;
        Fix32 *zPos;

        obj->unk3 = subtype;
        obj->unk0 = 1;
        obj->unk2 = 0x2D;
        xPos->w = (u32)x << 16;
        zPos = obj->unk44;
        obj->y.w = (u32)y << 16;
        zPos->w = (u32)z << 16;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_801172E8", func_80118734);

extern void *D_8013DACC[];

/* Initialize the type 0x3D object and start its selected animation. */
void func_80118A30(Obj *obj) {
    s32 index;

    obj->unk0 = 1;
    obj->unk2 = 0x3D;
    obj->unkA = 2;
    obj->unkF = -0x1E;
    obj->unk1E = 0xB;
    index = *(s16 *)&obj->unkAC;
    obj->unkB = 0;
    obj->unkD = 0;
    obj->unk3C = D_1F8002D4[0];
    obj->unk24 = D_8013DACC[index];
    func_800229FC(obj);
}
