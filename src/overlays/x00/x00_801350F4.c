#include "common.h"

void func_80135528(Obj *obj);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801350F4", func_801350F4);

extern void *D_8013A4A4[], *D_8013A4E4;
void func_80134E50(Obj *obj);
void func_801350F4(Obj *obj);

/* Check progress, initialize the sprite and update it by subtype. */
void func_801353D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C114 != 0xFF) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unk0 = 2;
        obj->unk6C = 24;
        obj->unk6E = 48;
        obj->unk70 = 24;
        obj->unk72 = 48;
        obj->unk3C = D_1F8002D4[0];
        obj->unkD = 0;
        if (!obj->unk3) {
            obj->unk1E = 8;
            obj->unk24 = D_8013A4A4[0];
        } else {
            obj->unk1E = 11;
            obj->unk34 = obj->y.h.i;
            obj->unk24 = D_8013A4E4;
        }
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unk3) {
            func_80022A50(obj);
            func_80134E50(obj);
        } else {
            func_801350F4(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801350F4", func_80135528);
