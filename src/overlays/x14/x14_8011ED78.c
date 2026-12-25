#include "x14.h"


/* Spawn type 0x46 after the second animation and advance on timeout. */
void x14_AttackBossFallingHazard(Obj *obj) {
    switch (obj->substate3) {
    case 0:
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
            x14_SpawnBossFallingHazard(obj);
            x14_PickAnimBoundsBits1(obj);
#ifndef VERSION_JP
            x14_SpawnChildParentPosSubstate(obj);
#endif
            obj->timer = 20;
            obj->substate3++;
            x14_PlayAreaSound2();
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            X14Timing *timing = (X14Timing *)obj->child;
            s32 index = *(s16 *)obj->padAE;

            obj->substate3++;
            timing += index;
            obj->timer = timing->delay;
            x14_LoadAnimFourBoundingValues(obj, 18);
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
