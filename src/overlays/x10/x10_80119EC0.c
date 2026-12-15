#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80119EC0", func_80119EC0);

extern u8 D_8009C3E0;
void func_80119EC0(Obj *obj);

/* Initialize subtype bounds and start the action on contact or a camera trigger. */
void func_8011A0A4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C3E0) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unk69 = 0;
        obj->unk6B = 0;
        obj->unk98 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk34 = obj->y.h.i;
        obj->unk8C = obj->unk2E << 5;
        if (obj->unk3 == 0) {
            obj->unk0 = 2;
        } else if (obj->unk3 == 1) {
            obj->unk6C = 14;
            obj->unk6E = 22;
            obj->unk70 = 4;
            obj->unk72 = 8;
        } else {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 4;
            obj->unk72 = 8;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk69 == 1) {
            obj->unk98 = 1;
            obj->unk6B = 1;
        }
        obj->unk69 = 0;
        if (obj->unk98) {
            func_80119EC0(obj);
        }
        if (obj->unk3 == 1 && !obj->unk98 && D_1F80016A > 3200 && D_1F80016E >= -39) {
            obj->unk98 = 1;
            obj->unk6B = 1;
            func_80119EC0(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Initialize the object’s position and rotation, update it, or release it. */
void func_8011A270(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 next;

        if (D_8009C62B & 0x40) {
            obj->y.h.i += 160;
        }
        next = obj->unk4;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk4 = next + 1;
        break;
    }
    case 1:
        func_80022C08(obj, 0x80);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
