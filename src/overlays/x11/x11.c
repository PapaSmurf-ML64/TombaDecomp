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

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801161A4);

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_801162F8);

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

INCLUDE_ASM("asm/overlays/x11/nonmatchings/x11", func_80118C0C);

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
