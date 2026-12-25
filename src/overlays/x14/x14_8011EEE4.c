#include "x14.h"

extern u8 D_80125454[];

/* Select a single spawn or three spawns at different angles. */
void x14_SelectSingleSpawnThreeSpawn(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->animSelect;

    switch (obj->unk7) {
    case 0:
#ifdef VERSION_JP
        if (obj->unk38 < 128) {
#else
        if (obj->unk38 < 128 && g_Area != 7) {
#endif
            work->variant = D_80125454[Rand() & 15];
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
            Obj_SetFacingByX(obj);
            if (work->variant == 0) {
                x14_SpawnBossAimedShot(obj, (u8)work->angle);
            } else {
                x14_SpawnBossGrabSpin(obj);
            }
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
                if (work->repeats == 1) {
                    work->angle = (obj->unk38 + 16) & 0xFF;
                } else {
                    work->angle = (obj->unk38 - 16) & 0xFF;
                }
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
