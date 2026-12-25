#include "x14.h"


/* Repeat the animation once, advancing the random index modulo four. */
void x14_RepeatAnimAdvanceRandIdx(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->animSelect;

    switch (obj->unk7) {
    case 0:
        work->repeats = 1;
        work->variant = Rand() & 3;
        x14_LoadAnimFourBoundingValues(obj, 20);
        obj->unk7++;
        x14_PlayAreaSound();
        break;
    case 1:
        if (Anim_Tick(obj)) {
            x14_LoadAnimFourBoundingValues(obj, 21);
            obj->unk7++;
        }
        break;
    case 2:
        if (Anim_Tick(obj)) {
            x14_SpawnBossRollingAttack(obj, 1, (u8)work->variant);
            x14_PickAnimBoundsBits1(obj);
#ifndef VERSION_JP
            x14_SpawnChildParentPosSubstate(obj);
#endif
            obj->unk7++;
            x14_PlayAreaSound2();
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            if (work->repeats) {
                work->repeats--;
                work->variant = (work->variant + 1) & 3;
                obj->unk7 = 2;
                x14_LoadAnimFourBoundingValues(obj, 21);
            } else {
                X14Timing *timing = (X14Timing *)obj->child;
                s32 index = *(s16 *)obj->padAE;

                obj->unk7++;
                timing += index;
                obj->timer = timing->delay;
                x14_LoadAnimFourBoundingValues(obj, 18);
            }
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate++;
            obj->substate2 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}
