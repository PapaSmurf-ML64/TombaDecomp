#include "x14.h"

extern u8 x14_randRepeats[];

/* Repeat the animation with successive indices for a random number of cycles. */
void x14_RepeatAnimIndicesRandNumber(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        work->repeats = x14_randRepeats[Rand() & 15];
        work->variant = 0;
        x14_LoadAnimFourBoundingValues(obj, 20);
        obj->substate3++;
        x14_PlayAreaSound();
        break;
    case 1:
        if (Anim_Tick(obj)) {
            x14_LoadAnimFourBoundingValues(obj, 21);
            obj->substate3++;
        }
        break;
    case 2:
        if (Anim_Tick(obj)) {
            Obj_SetFacingByX(obj);
            x14_SpawnBossRollingShot(obj, (u8)work->variant);
            x14_PickAnimBoundsBits1(obj);
#ifndef VERSION_JP
            x14_SpawnChildParentPosSubstate(obj);
#endif
            obj->substate3++;
            x14_PlayAreaSound2();
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            if (work->repeats) {
                work->repeats--;
                work->variant++;
                obj->substate3 = 2;
                x14_LoadAnimFourBoundingValues(obj, 21);
            } else {
                X14Timing *timing = (X14Timing *)obj->child;
                s32 index = *(s16 *)obj->padAE;

                obj->substate3++;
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
            obj->substate3 = 0;
        }
        break;
    }
}
