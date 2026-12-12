#include "common.h"

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115310);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801154CC);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801155A8);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115608);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115724);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801158DC);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801159D8);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115C70);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115C74);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115D0C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80115EA8);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116064);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801160A0);

extern void *D_8011B750[];
extern s16 D_800771F0[];

/* Move vertically through two cycles, moving horizontally on the first, then turn. */
void func_801161A4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unk28 = D_800771F0;
        obj->unk88 = 0;
        obj->unk82 = 96;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = D_8011B750[0];
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk2E);
        goto move;
    case 2:
        func_80022A50(obj);
    move:
        obj->y.w -= (D_8007DB88[(u8)obj->unk88] * obj->unk82) >> 4;
        obj->unk88 = (obj->unk88 + 1) & 0xFF;
        if (obj->unk88 == 0) {
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk2E = 1 - obj->unk2E;
        obj->unk6 = 1;
        break;
    }
}

extern s32 D_1F8002F0[];

/* Set up the object's dimensions and animation, update it, or release it. */
void func_801162F8(Obj *obj) {
    s32 model;
    void *anim;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unkD = 1;
        obj->unk8 = 0x7952;
        obj->unk1E = 9;
        model = D_1F8002F0[0];
        anim = D_8011B750[0];
        obj->unk3C = model;
        obj->unk24 = anim;
        *(s16 *)&obj->unkAC = 0;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801161A4(obj);
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801163DC);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116814);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801168B0);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116B2C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116C78);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116F84);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80116FFC);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_8011700C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801171EC);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801172E8);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80117390);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801173FC);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_8011740C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801175F4);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_8011767C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80117790);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801178B8);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80117AA0);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80117C4C);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80117C60);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80117CC4);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80117EAC);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118094);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118300);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801184E8);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118764);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118A48);

void func_80118A48(Obj *obj);
void func_80118764(Obj *obj);

/* Initialize the object, update it while active, or advance to release. */
void func_80118C0C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80118A48(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80118764(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Return immediately. */
void func_80118CB4(void) {
}

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118CBC);

/* Return immediately. */
void func_80118E60(void) {
}

/* Set the object's state to 3. */
void func_80118E68(Obj *obj) {
    obj->unk4 = 3;
}

void func_80118CBC(Obj *obj);

/* Initialize the task, advance its closing state, or free it. */
void func_80118E74(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80118CBC(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C(obj);
        break;
    }
}
