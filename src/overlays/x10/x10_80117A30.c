#include "common.h"

extern u8 g_BossIntroFlag[], g_HudHidden;
s16 Coll_RecordFirstGroundSpan(Obj *, s32, s32);

/* Accelerate from the saved position and reset after reaching the end of the path. */
void x10_AccelPosResetReachingEnd(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (!obj->scriptControl) {
            break;
        }
        switch (obj->variant) {
        case 5:
        case 7:
            obj->animIndex = 0x300;
            obj->animStartFrame = 0x300;
            obj->velX2 = 24;
            obj->velY2 = 24;
            obj->velX = 0;
            obj->velY = 0;
            obj->substate++;
            Sound_PlayGetChannel(0xA2);
            break;
        case 6:
            obj->animIndex = 0x300;
            obj->animStartFrame = 0x260;
            obj->velX2 = 24;
            obj->velY2 = 19;
            obj->velX = 0;
            obj->velY = 0;
            obj->substate++;
            Sound_PlayGetChannel(0xA2);
            break;
        case 8:
            obj->animIndex = 0x400;
            obj->animStartFrame = 0x180;
            obj->velX2 = 32;
            obj->velY2 = 11;
            obj->velX = 0;
            obj->velY = 0;
            obj->substate++;
            Sound_PlayGetChannel(0xA2);
            break;
        }
        break;
    case 1:
        obj->velX += obj->velX2;
        obj->velY += obj->velY2;
        if (obj->velX >= obj->animIndex) {
            obj->velX = obj->animIndex;
            obj->substate++;
        }
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        break;
    case 2:
        if (g_EvilPigsDefeated & 0x20) {
            if (obj->variant == 8) {
                if (obj->x.h.i > 2670) {
                    obj->y.w += obj->velY << 8;
                    if (Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 8))) {
                        obj->substate++;
                    }
                } else {
                    obj->xRef->w += obj->velX << 8;
                    obj->y.w += obj->velY << 8;
                }
                break;
            }
        } else if (obj->variant == 8) {
            if (obj->x.h.i > 2760) {
                if (obj->scriptControl) {
                    g_MouseFormActive = 0;
                    g_InputLocked = 1;
                    g_GameState.paused = 1;
                    g_HudHidden = 1;
                    g_BossIntroFlag[0]++;
                }
#ifndef VERSION_JP
                obj->active = 2;
#endif
                obj->substate++;
            } else {
                obj->xRef->w += obj->velX << 8;
                obj->y.w += obj->velY << 8;
            }
            break;
        }
        obj->xRef->w += obj->velX << 8;
        obj->y.w += obj->velY << 8;
        if (Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 8))) {
#ifndef VERSION_JP
            obj->active = 2;
#endif
            obj->substate++;
        }
        break;
    case 3:
#ifndef VERSION_JP
        if (obj->variant == 8 && !obj->scriptControl) {
            obj->active = 2;
        }
#endif
        if (!obj->inView) {
#ifdef VERSION_JP
            obj->active = 2;
#endif
            obj->substate++;
            obj->xRef->w = obj->originX;
            obj->y.w = obj->originY;
            if (obj->variant == 8) {
                g_BossIntroFlag[0] = 0;
            }
        }
        break;
    case 4:
        if (!obj->inView) {
            obj->substate = 0;
            obj->active = 1;
        } else {
            obj->inView = 0;
        }
        break;
    }
}

/* Set the bounds and save the starting coordinates, then animate and update. */
void x10_SetBoundsSaveStartingCoords(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        obj->hitFlag = 0;
        obj->scriptControl = 0;
        obj->originX = obj->xRef->w;
        obj->originY = obj->y.w;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x10_AccelPosResetReachingEnd(obj);
        obj->hitFlag = 0;
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
