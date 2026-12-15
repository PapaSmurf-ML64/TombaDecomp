#include "common.h"

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_80117AB0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_80117D3C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_8011812C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_80118420);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_8011855C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_80118694);


/* Initialize, update, or release the object according to its state. */
void func_80118960(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk0 = 2;
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
