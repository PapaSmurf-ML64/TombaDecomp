#include "x14.h"

extern u8 D_80125454[];

/* Select a single spawn or three spawns at different angles. */
void func_8011EEE4(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->animSelect;

    switch (obj->unk7) {
    case 0:
#ifdef VERSION_JP
        if (obj->unk38 < 128) {
#else
        if (obj->unk38 < 128 && D_8009BCCA != 7) {
#endif
            work->variant = D_80125454[func_80022570() & 15];
            if (work->variant == 0) {
                work->repeats = 2;
            } else {
                work->repeats = 0;
            }
        } else {
            work->variant = 0;
            work->repeats = 2;
        }
        work->angle = (u8)obj->unk38;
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
            if (work->variant == 0) {
                func_80123760(obj, (u8)work->angle);
            } else {
                func_8011F97C(obj);
            }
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
                if (work->repeats == 1) {
                    work->angle = (obj->unk38 + 16) & 0xFF;
                } else {
                    work->angle = (obj->unk38 - 16) & 0xFF;
                }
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
