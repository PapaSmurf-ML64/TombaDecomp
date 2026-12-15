#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06_motion", func_8011D890);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06_motion", func_8011DF14);

extern void *D_80122360[];

/* Animate the object, then spin through an arc and release it offscreen. */
void func_8011E068(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unkD = 0;
        obj->unk1E = 3;
        obj->unkF = 0xF0;
        obj->unkA = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_80122360[obj->unkC];
        func_800229FC(obj);
        break;
    case 1:
        func_8011DF14(obj);
        func_80022A50(obj);
        break;
    case 2:
        func_8011DF14(obj);
        switch (obj->unk5) {
        case 0:
            obj->unkB = 1;
            obj->unkF = 4;
            obj->unk0 = 2;
            obj->unk82 = -1024;
            obj->unk28 = D_8007722C;
            obj->unk5++;
            obj->unk24 = D_80122360[3];
            func_800229FC(obj);
            break;
        case 1:
            if (obj->unk82 > 0) {
                obj->unk24 = D_80122360[1];
                func_800229FC(obj);
                obj->unk5++;
            }
            /* Fall through. */
        case 2:
            func_80022A50(obj);
            func_80022618(obj, 1 - obj->unk2E);
            obj->unk82 += 64;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 << 8;
            if (!obj->unk1) {
                obj->unk4++;
            }
            break;
        }
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 20) & 255;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
