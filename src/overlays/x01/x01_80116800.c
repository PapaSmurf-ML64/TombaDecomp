#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80116800", func_80116800);

s32 func_8011C5B4(s32 index);

/* Clear the collision box, scale rotation toward zero, or release the object. */
void func_80116F24(Obj *obj) {
    s32 angle;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 0;
        obj->unk70 = 0;
        obj->unk6E = 0;
        obj->unk72 = 0;
        break;
    case 1:
        if (func_80022D3C(obj, 0x50)) {
            angle = (s16)func_8011C5B4(obj->unk3);
            if (angle < 0x800) {
                obj->unk8C = angle * 3 / 4;
            } else {
                obj->unk8C = 0x1000 - (0x1000 - angle) * 3 / 4;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_80018828((PoolObj *)obj);
        break;
    }
}

/* Reset vertical speed or apply upward acceleration up to the speed limit. */
inline void func_8011702C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk7E = 0;
        obj->unk5++;
        break;
    case 1:
        break;
    case 2:
        obj->y.w += obj->unk7E * 256;
        obj->unk7E -= 48;
        if (obj->unk7E < -1920) {
            obj->unk7E = -1920;
        }
        break;
    }
}

/* Position the object relative to its parent. */
inline void func_801170C0(Obj *obj) {
    Obj *parent = obj->unk90;

    obj->unk40->h.i = parent->unk40->h.i - 30;
    obj->y.h.i = parent->y.h.i - 10;
    obj->unk44->h.i = parent->unk44->h.i - 50;
}

/* Set the object's two pairs of bounds. */
inline void func_8011710C(Obj *obj) {
    obj->unk6C = 0x33;
    obj->unk6E = 0x66;
    obj->unk70 = 0x1A;
    obj->unk72 = 0x34;
}

/* Initialize bounds, update motion by subtype and release the object when done. */
void func_80117130(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8011710C(obj);
        obj->unk4++;
        break;
    case 1:
        func_80022C08(obj, 0x60);
        switch (obj->unk3) {
        case 0:
            func_8011702C(obj);
            break;
        case 1:
            func_801170C0(obj);
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018828((PoolObj *)obj);
        break;
    }
}
