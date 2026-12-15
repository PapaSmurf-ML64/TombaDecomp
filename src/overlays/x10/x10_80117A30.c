#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80117A30", func_80117A30);

void func_80117A30(Obj *obj);

/* Set the bounds and save the starting coordinates, then animate and update. */
void func_80117DC8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk69 = 0;
        obj->unk6A = 0;
        obj->unk30 = obj->unk40->w;
        obj->unk34 = obj->y.w;
        break;
    case 1:
        func_80022E44(obj);
        func_80117A30(obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
