#include "x14.h"


/* Repeat the animation once, advancing the random index modulo four. */
void func_8011F4A4(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->animSelect;

    switch (obj->unk7) {
    case 0:
        work->repeats = 1;
        work->variant = func_80022570() & 3;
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
            func_80123B8C(obj, 1, (u8)work->variant);
            func_8011CC8C(obj);
#ifndef VERSION_JP
            func_80115FEC(obj);
#endif
            obj->unk7++;
            func_8011EBCC();
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            if (work->repeats) {
                work->repeats--;
                work->variant = (work->variant + 1) & 3;
                obj->unk7 = 2;
                func_8011CBD0(obj, 21);
            } else {
                X14Timing *timing = (X14Timing *)obj->child;
                s32 index = *(s16 *)obj->padAE;

                obj->unk7++;
                timing += index;
                obj->timer = timing->delay;
                func_8011CBD0(obj, 18);
            }
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->timer == -1) {
            obj->substate++;
            obj->substate2 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}
