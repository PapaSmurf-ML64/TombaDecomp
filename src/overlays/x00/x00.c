#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80115AA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80115B68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116064);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801168F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116A28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116FFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117390);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117788);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117988);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117B5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117CEC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117F10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801180DC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801181C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801182E0);

/* Spawn the two type 3 variants at the same position. */
void func_80118500(s16 mode, s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Obj *obj = func_800183E4();

        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 3;
            obj->unk3 = i;
            obj->unkA = 5;
            obj->unk2C = 0;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            if (mode == 0) {
                obj->unkC = 1;
            } else {
                obj->unkC = 0;
            }
        }
    }
}

extern void *D_8013A538;

/* Initialize the sprite and play its sound, then update or release it. */
void func_801185BC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 8;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk3 = 0;
        obj->unkF = -8;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A538;
        func_800229FC(obj);
        func_8001FFE8(0x30);
        break;
    case 1:
        if (func_80022E44(obj) == 0 || func_80022A50(obj) != 0) {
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

extern s16 D_801379C0[];
extern void *D_8013A53C[];

/* Set the sprite palette and animation, then update or release it. */
void func_801186AC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype;

        obj->unk4 = state + 1;
        obj->unk1E = 9;
        obj->unk8 = GetClut(0xC0, D_801379C0[obj->unkC]);
        obj->unkD = 1;
        obj->unkF = -20;
        subtype = obj->unk3;
        obj->unkA = 0;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A53C[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern u8 D_8013AB58[];

/* Initialize the sprite, advance its animation and release it when done. */
void func_801187B8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 10;
        obj->unk8 = GetClut(224, 484);
        obj->unkD = 1;
        obj->unkA = 0;
        obj->unk3 = 0;
        obj->unkF = -13;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013AB58;
        func_800229FC(obj);
        break;
    case 1:
        if (!func_80022E44(obj)) {
            func_80023020(obj);
        }
        if (func_80022A50(obj)) {
            obj->unk4++;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 8 object at the supplied integer coordinates. */
void func_801188D4(s32 unused, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != 0) {
        obj->unk0 = 1;
        obj->unk2 = 8;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
}
