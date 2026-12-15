#include "agentM5_x14.h"

void func_801204B4(Obj *obj);

/* Spawn type 0x46 after the second animation and advance on timeout. */
void func_8011ED78(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        func_8011CBD0(obj, 20);
        obj->unk7++;
        func_8011EB94();
        break;
    case 1:
        if (func_80022A50(obj)) {
            func_8011CBD0(obj, 21);
            obj->unk7++;
        }
        break;
    case 2:
        if (func_80022A50(obj)) {
            func_801204B4(obj);
            func_8011CC8C(obj);
            func_80115FEC(obj);
            obj->unk20 = 20;
            obj->unk7++;
            func_8011EBCC();
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            X14Timing *timing = (X14Timing *)obj->unk94;
            s32 index = *(s16 *)obj->padAE;

            obj->unk7++;
            timing += index;
            obj->unk20 = timing->delay;
            func_8011CBD0(obj, 18);
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}
