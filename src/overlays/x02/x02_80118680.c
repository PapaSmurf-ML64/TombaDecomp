#include "common.h"
#include "agentS_obj.h"

extern void *D_8011EF08[];
void func_801184C8(Obj *obj);

/* Set a subtype-specific delay and update motion until the object closes. */
void func_80118680(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C1A9) {
            obj->unk4 = 2;
            break;
        }
        obj->unk1E = 7;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_8011EF08[obj->unk3];
        func_800229FC(obj);
        if (obj->unk3 >= 4) {
            obj->unk2E = 1;
        }
        switch (obj->unk3) {
        case 0:
            obj->unk20 = 120;
            break;
        case 1:
            obj->unk20 = 180;
            break;
        case 2:
            obj->unk20 = 60;
            break;
        case 3:
            obj->unk20 = 240;
            break;
        case 4:
            obj->unk20 = 30;
            break;
        case 5:
            obj->unk20 = 0;
            break;
        case 6:
            obj->unk20 = 150;
            break;
        }
        obj->unk4++;
        break;
    case 1:
        func_80022E44(obj);
        func_801184C8(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
