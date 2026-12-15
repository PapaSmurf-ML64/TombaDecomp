#include "agentM5_x14.h"

extern u8 D_80125624[];
void func_80120AB0(Obj *obj, u8 index);

/* Repeat the animation with successive indices for a random number of cycles. */
void func_8011F2C4(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        work->repeats = D_80125624[func_80022570() & 15];
        work->variant = 0;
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
            func_80022474(obj);
            func_80120AB0(obj, (u8)work->variant);
            func_8011CC8C(obj);
            func_80115FEC(obj);
            obj->unk7++;
            func_8011EBCC();
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            if (work->repeats) {
                work->repeats--;
                work->variant++;
                obj->unk7 = 2;
                func_8011CBD0(obj, 21);
            } else {
                X14Timing *timing = (X14Timing *)obj->unk94;
                s32 index = *(s16 *)obj->padAE;

                obj->unk7++;
                timing += index;
                obj->unk20 = timing->delay;
                func_8011CBD0(obj, 18);
            }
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
