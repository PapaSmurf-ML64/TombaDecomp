#include "common.h"

extern Frame8 *x01_frameAnimB;
s32 x01_AdvanceAnimReportRepeatFlagged(Obj *obj);
extern u8 x01_frameHitboxes[][4];

extern u8 g_MoveTableBounceH[];
extern Frame8 *x01_frameAnimA[];

extern Frame8 *x01_frameAnimH, *x01_frameAnimI;
/* The label marks slope zero. Signed indices reach eight entries either side. */
extern s16 x01_speedDeltaTable[];

/* Jump, slide along the slope until stopped and wait before moving again. */
void x01_JumpSlideSlopeStoppedWait(Obj *obj) {
    s32 landed;
    u16 *data = &obj->animSelect;

    switch (obj->substate3) {
    case 0:
        /* Set the movement table before the animation lookup. */
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceH;
        obj->groundState = 1;
        /* Initialize velocity before advancing the state. */
        *(volatile s16 *)&obj->velY = -768;
        obj->wallFlags = 0;
        *(s16 *)&obj->actionId = 2;
        obj->substate3++;
        obj->anim = x01_frameAnimH;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        if (obj->xRef->h.i > 2370) {
            obj->active = 2;
            obj->state = 3;
            if (obj->inView) {
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i + 10), 46, obj->xRef2->h.i, 1);
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i - 10), 46, obj->xRef2->h.i, 1);
            }
        }
        /* fall through */
    case 1:
        x01_AdvanceAnimReportRepeatFlagged(obj);
        {
            /* Keep dx in s1 before the second call. GCC otherwise delays the copy.
               Use v1 for the scaled step and v0 for its destination to leave dx intact. */
            register s16 dx asm("s1") = Math_CosScale(data[1], 592);
            s16 dy = Math_SinScale(data[1], 592);
            register s32 offset asm("v1");
            register Fix32 *x asm("v0");

            if (obj->dirFlags) {
                x = obj->xRef;
                offset = dx * 256;
                x->w -= offset;
            } else {
                x = obj->xRef;
                offset = dx * 256;
                x->w += offset;
            }
            obj->y.w += dy * 256;
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate3++;
        }
        if (obj->xRef->h.i > 2370) {
            obj->active = 2;
            obj->state = 3;
            if (obj->inView) {
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i + 10), 46, obj->xRef2->h.i, 1);
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i - 10), 46, obj->xRef2->h.i, 1);
            }
        }
        break;
    case 2:
        {
            /* Keep dx in s1 before the second call. GCC otherwise delays the copy.
               Use v1 for the scaled step and v0 for its destination to leave dx intact. */
            register s16 dx asm("s1") = Math_CosScale(data[1], 592);
            s16 dy = Math_SinScale(data[1], 592);
            register s32 offset asm("v1");
            register Fix32 *x asm("v0");

            if (obj->dirFlags) {
                x = obj->xRef;
                offset = dx * 256;
                x->w -= offset;
            } else {
                x = obj->xRef;
                offset = dx * 256;
                x->w += offset;
            }
            obj->y.w += dy * 256;
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->velY = 0;
            obj->rot = data[1];
            if (obj->inView) {
                if (!obj->dirFlags) {
                    ((s16 *)data)[2] = 16;
                } else {
                    ((s16 *)data)[2] = -16;
                }
                common_SpawnShortAreaEffect((s16)(obj->x.h.i + ((s16 *)data)[2]), obj->y.h.i, obj->z.h.i, 1);
                Sound_PlayGetChannel(63);
            }
            /* Initialize the timer before advancing the state. */
            *(volatile s16 *)&obj->timer = 15;
            obj->velX = 592;
            obj->substate3++;
        } else {
            if (obj->xRef->h.i > 2370) {
                obj->active = 2;
                obj->state = 3;
                if (obj->inView) {
                    common_SpawnShortAreaEffect((s16)(obj->xRef->h.i + 10), 46, obj->xRef2->h.i, 1);
                    common_SpawnShortAreaEffect((s16)(obj->xRef->h.i - 10), 46, obj->xRef2->h.i, 1);
                }
            }
        }
        break;
    case 3:
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            if (--obj->timer == -1) {
                if (obj->inView) {
                    if (!obj->dirFlags) {
                        ((s16 *)data)[2] = 16;
                    } else {
                        ((s16 *)data)[2] = -16;
                    }
                    common_SpawnShortAreaEffect((s16)(obj->x.h.i + ((s16 *)data)[2]), obj->y.h.i, obj->z.h.i, 1);
                    Sound_PlayGetChannel(63);
                }
                obj->timer = 15;
            }
            obj->rot = data[1];
            {
                /* GCC otherwise reuses v1 for the slope table value. */
                register s16 change asm("s1");

                if (obj->dirFlags) {
                    change = x01_speedDeltaTable[-obj->moveSpeed];
                } else {
                    change = x01_speedDeltaTable[obj->moveSpeed];
                }
                obj->velX += change;
                if (obj->velX > 768) {
                    obj->velX = 768;
                }
            }
        }
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        if (obj->velX < 336) {
            x01_AdvanceAnimReportRepeatFlagged(obj);
            if (obj->velX < 0) {
                obj->velX = 0;
                obj->substate3++;
            }
        }
        if (obj->xRef->h.i > 2370) {
            obj->active = 2;
            obj->state = 3;
            if (obj->inView) {
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i + 10), 46, obj->xRef2->h.i, 1);
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i - 10), 46, obj->xRef2->h.i, 1);
            }
        }
        break;
    case 4:
        /* Initialize the timer before advancing the state. */
        *(volatile s16 *)&obj->timer = 100;
        *(s16 *)&obj->actionId = 3;
        obj->substate3++;
        obj->anim = x01_frameAnimI;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 5:
        x01_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            if (!obj->variant) {
                if (obj->dirFlags) {
                    if (obj->moveSpeed <= 0) {
                        goto restart;
                    }
                } else if (obj->moveSpeed >= 0) {
                    goto restart;
                }
                obj->substate2 = 9;
                obj->substate3 = 2;
            } else {
                obj->substate2 = 9;
            restart:
                obj->substate3 = 0;
            }
        }
        break;
    }
}

/* Play the waiting animation for 90 ticks and switch to state 8. */
void x01_PlayWaitingAnim90Ticks(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        /* Start the timer before advancing the animation state. */
        *(volatile s16 *)&obj->timer = 90;
        obj->wallFlags = 0;
        *(s16 *)&obj->actionId = 1;
        obj->substate3++;
        obj->anim = x01_frameAnimB;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        if (!--obj->timer) {
            obj->substate3++;
        }
        x01_AdvanceAnimReportRepeatFlagged(obj);
        break;
    case 2:
        obj->substate2 = 8;
        obj->substate3 = 0;
        break;
    }
}

extern Frame8 *x01_frameAnimG;

/* Launch the object, then spin it while applying gravity. */
void x01_LaunchObjSpinApplyingGravity(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->active = 2;
        /* Set velocity and the movement table before advancing the state. */
        *(volatile s16 *)&obj->velY = -1024;
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceC;
        *(s16 *)&obj->actionId = 9;
        obj->substate2++;
        obj->anim = x01_frameAnimG;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 64;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY * 256;
        break;
    }
    if (obj->dirFlags & 1) {
        obj->rot = (obj->rot + 20) & 255;
    } else {
        obj->rot = (obj->rot - 20) & 255;
    }
}

extern Frame8 *x01_frameAnimD, *x01_frameAnimE, *x01_frameAnimF;

/* Spawn a companion object, slide in the saved direction and stop on contact. */
void x01_SpawnCompObjSlideIn(Obj *obj) {
    s32 landed;
    s16 *data = (s16 *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->wallFlags = 0;
        Event_SetFlagAndSpawnMarker(0, 6);
        /* Start the delay and set priority before advancing the state. */
        *(volatile s16 *)&obj->timer = 30;
        *(volatile s8 *)&obj->depth = -7;
        obj->onFlaggedCell = 0;
        *(s16 *)&obj->actionId = 7;
        obj->substate2++;
        obj->anim = x01_frameAnimE;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        {
            Obj *child;
            s16 offset;

            child = Actor_AllocEffect();
            if (child) {
                child->active = 1;
                child->type = OBJ_EFFECT_STAGE_ANIM;
                if (obj->dirFlags & 1) {
                    offset = 16;
                } else {
                    offset = -16;
                }
                child->x.h.i = obj->x.h.i + offset;
                child->y.h.i = obj->y.h.i;
                child->z.h.i = obj->z.h.i;
                child->dirFlags = obj->dirFlags & 1;
            }
        }
        break;
    case 1:
        g_PlayerSubstate2 = 2;
        obj->substate2++;
        if (!obj->velY) {
            obj->substate2++;
            break;
        }
        /* fall through */
    case 2:
        {
            /* Keep dx in s1 before the second call. GCC otherwise delays the copy.
               Use v1 for the scaled step and v0 for its destination to leave dx intact. */
            register s16 dx asm("s1") = Math_CosScale(data[1], 592);
            s16 dy = Math_SinScale(data[1], 592);
            register s32 offset asm("v1");
            register Fix32 *x asm("v0");

            if (data[8]) {
                x = obj->xRef;
                offset = dx * 256;
                x->w -= offset;
            } else {
                x = obj->xRef;
                offset = dx * 256;
                x->w += offset;
            }
            obj->y.w += dy * 256;
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->velY = 0;
            obj->rot = (u16)data[1];
            if (obj->inView) {
                if (!obj->dirFlags) {
                    data[2] = 16;
                } else {
                    data[2] = -16;
                }
                common_SpawnShortAreaEffect((s16)(obj->x.h.i + data[2]), obj->y.h.i, obj->z.h.i, 1);
            }
            obj->substate2 = 3;
            obj->velX = 512;
            obj->timer = 30;
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            if (obj->inView) {
                if (!obj->dirFlags) {
                    data[2] = 16;
                } else {
                    data[2] = -16;
                }
                common_SpawnShortAreaEffect((s16)(obj->x.h.i + data[2]), obj->y.h.i, obj->z.h.i, 1);
            }
            obj->timer = 30;
        }
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->rot = (u16)data[1];
            {
                /* GCC otherwise reuses v1 for the slope table value. */
                register s16 change asm("s1");

                if (data[8]) {
                    change = x01_speedDeltaTable[-obj->moveSpeed];
                } else {
                    change = x01_speedDeltaTable[obj->moveSpeed];
                }
                obj->velX += change;
                if (obj->velX > 768) {
                    obj->velX = 768;
                }
            }
        }
        if (data[8]) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        if (obj->wallFlags & 2) {
            if (data[8] == (obj->wallFlags & 1)) {
                obj->velX = 0;
            }
        } else {
            if (!data[8]) {
                data[2] = 16;
            } else {
                data[2] = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + data[2], obj->y.h.i + 8, data[8])) {
                obj->velX = 0;
            }
        }
        if (obj->velX < 336) {
            *(s16 *)&obj->actionId = 8;
            obj->anim = x01_frameAnimF;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            if (obj->velX <= 0) {
                g_PlayerActionId = 3;
                obj->substate2 = 6;
            }
        }
        break;
    case 6:
        /* Install the movement table before looking up the animation. */
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceB;
        *(s16 *)&obj->actionId = 6;
        obj->anim = x01_frameAnimD;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 7:
        *(s16 *)&obj->actionId = 9;
        obj->anim = x01_frameAnimG;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->substate2++;
        break;
    case 8:
        break;
    }
}

/* Fall, advance the timed animations and switch to sliding on a downhill slope. */
void x01_FallAdvanceTimedAnimsSwitch(Obj *obj) {
    s32 landed;
    s16 *data = (s16 *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        Event_SetFlagAndSpawnMarker(0, 6);
        obj->moveTable = g_MoveTableBounceB;
        obj->depth = -7;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        obj->velY = 0;
        obj->substate2++;
        /* fall through */
    case 1:
        obj->velY += 64;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->velY = 0;
        }
        break;
    case 2:
        g_PlayerSubstate2 = 2;
        /* Set the delay before advancing the state. */
        *(volatile s16 *)&obj->timer = 4;
        *(s16 *)&obj->actionId = 6;
        obj->substate2++;
        obj->anim = x01_frameAnimD;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            /* Set the delay before advancing the state. */
            *(volatile s16 *)&obj->timer = 8;
            *(s16 *)&obj->actionId = 7;
            obj->substate2++;
            obj->anim = x01_frameAnimE;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            {
                Obj *child;
                s16 offset;

                child = Actor_AllocEffect();
                if (child) {
                    child->active = 1;
                    child->type = OBJ_EFFECT_STAGE_ANIM;
                    child->subtype = 0;
                    if (obj->dirFlags & 1) {
                        offset = 16;
                    } else {
                        offset = -16;
                    }
                    child->x.h.i = obj->x.h.i + offset;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->dirFlags = obj->dirFlags & 1;
                }
            }
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            *(s16 *)&obj->actionId = 8;
            obj->anim = x01_frameAnimF;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            obj->substate2++;
            obj->timer = 14;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 5:
        Obj_MoveXByFacingTable(obj);
        obj->y.h.i += 3;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            {
                s16 slope;

                slope = sp_GroundSlope;
                if (slope < 0) {
                    slope = -slope;
                }
                if (slope > 8) {
                    slope = 8;
                }
                if (sp_GroundSlope < 0) {
                    slope = -slope;
                }
                obj->rot = (-slope) & 255;
                obj->moveSpeed = slope;
                *(s16 *)obj->padAE = sp_GroundSurface;
                obj->workA = (u8)((u16)(-slope) << 2);
            }
            obj->groundState = 0;
            if (obj->dirFlags) {
                if (obj->moveSpeed < 0) {
                    obj->velX = 512;
                    obj->substate = 3;
                    obj->substate2 = 1;
                    data[8] = 1;
                    break;
                }
            } else if (obj->moveSpeed >= 2) {
                obj->velX = 512;
                obj->substate = 3;
                obj->substate2 = 1;
                data[8] = 0;
                break;
            }
        }
        if (--obj->timer == -1) {
            g_PlayerActionId = 3;
            *(s16 *)&obj->actionId = 6;
            obj->anim = x01_frameAnimD;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            obj->substate2++;
        }
        break;
    case 6:
        *(s16 *)&obj->actionId = 6;
        obj->anim = x01_frameAnimD;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 7:
        *(s16 *)&obj->actionId = 9;
        obj->anim = x01_frameAnimG;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->substate2++;
        break;
    case 8:
        break;
    }
}

extern u8 g_MoveTableBounceA[];
extern Frame8 *x01_frameAnimJ, *x01_frameAnimC;
extern Frame8 *x01_frameAnimK, *x01_frameAnimL, *x01_frameAnimM, *x01_frameAnimN;

typedef struct BounceState {
    u8 unk0, remaining;
    u16 angle;
    s16 offset;
} BounceState;

/* Jump backwards, spin through the bounces and resume movement after recovery. */
void x01_JumpBackwardsSpinBouncesResume(Obj *obj) {
    /* Keep the saved state in s3 across calls. Reusing it for motion
     * changes the allocation of the side probe offset. */
    register BounceState *state asm("s3") = (BounceState *)&obj->animSelect;
    BounceState *motion;
    u8 phase;
    s32 landed;
    /* Reserve a0 for facing so the phase can advance independently. */
    register u16 facing asm("a0");

    switch (obj->substate2) {
    case 0:
        obj->wallFlags = 0;
        Sound_PlayGetChannel(15);
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        *(s16 *)&obj->actionId = 10;
        obj->hitFlag = 0;
        obj->rot = 0;
        /* Read the phase before the facing and set both before the frame. */
        phase = *(volatile u8 *)&obj->substate2;
        facing = *(volatile u16 *)&obj->limitY;
        phase++;
        obj->dirFlags = 1 - facing;
        obj->substate2 = phase;
        /* Isolate the frame assignment to keep it after the phase store. */
        do {
            obj->anim = x01_frameAnimK;
        } while (0);
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 1:
        motion = (BounceState *)&obj->animSelect;
        if (obj->moveTable) {
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        }
        if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
            obj->moveTable = NULL;
        }
        if (obj->dirFlags == 1) {
            motion->offset = 16;
        } else {
            motion->offset = -16;
        }
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + motion->offset,
                          obj->y.h.i, (s16)(1 - obj->dirFlags))) {
            obj->moveTable = NULL;
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 2:
        motion = (BounceState *)&obj->animSelect;
        if (obj->moveTable) {
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        }
        if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
            obj->moveTable = NULL;
        }
        if (obj->dirFlags == 1) {
            motion->offset = 16;
        } else {
            motion->offset = -16;
        }
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + motion->offset,
                          obj->y.h.i, (s16)(1 - obj->dirFlags))) {
            obj->moveTable = NULL;
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            if (!obj->moveTable) {
                /* Keep the timer before the frame index. The separate frame
                 * blocks on all three recovery paths stop GCC from merging
                 * their stores before it schedules the angle update. */
                u32 angle = state->angle;

                obj->substate2 = 4;
                *(volatile s16 *)&obj->timer = 360;
                *(s16 *)&obj->actionId = 5;
                obj->rot = angle;
                do {
                    obj->anim = x01_frameAnimC;
                } while (0);
                {
                    u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
#ifndef VERSION_JP
                Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
            } else {
                obj->active = 3;
                obj->velY = -640;
                obj->rot = 0;
                obj->moveTable = g_MoveTableBounceB;
                obj->substate2++;
                state->remaining = 1;
                obj->hitFlag = 0;
                *(s16 *)&obj->actionId = 4;
                obj->anim = x01_frameAnimJ;
                {
                    u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 3:
        if (obj->dirFlags) {
            obj->rot = (obj->rot - 20) & 255;
        } else {
            obj->rot = (obj->rot + 20) & 255;
        }
        motion = (BounceState *)&obj->animSelect;
        if (obj->moveTable) {
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        }
        if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
            obj->moveTable = NULL;
        }
        if (obj->dirFlags == 1) {
            motion->offset = 16;
        } else {
            motion->offset = -16;
        }
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + motion->offset,
                          obj->y.h.i, (s16)(1 - obj->dirFlags))) {
            obj->moveTable = NULL;
        }
        obj->velY += 48;
        obj->y.w += obj->velY * 256;
        if (obj->velY <= 0) {
            break;
        }
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            if (!obj->moveTable) {
                obj->rot = state->angle;
                obj->substate2 = 4;
                *(volatile s16 *)&obj->timer = 360;
                *(s16 *)&obj->actionId = 5;
                do {
                    obj->anim = x01_frameAnimC;
                } while (0);
                {
                    u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
#ifndef VERSION_JP
                Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
            } else if (state->remaining--) {
                obj->moveTable = g_MoveTableBounceA;
                obj->velY -= 128;
                obj->velY = ~obj->velY;
                obj->velY++;
            } else {
                obj->rot = state->angle;
                obj->substate2++;
                obj->timer = 360;
                *(s16 *)&obj->actionId = 5;
                do {
                    obj->anim = x01_frameAnimC;
                } while (0);
                {
                    u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
#ifndef VERSION_JP
                Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
            }
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            *(s16 *)&obj->actionId = 11;
            obj->substate2++;
            obj->anim = x01_frameAnimL;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 5:
        if (x01_AdvanceAnimReportRepeatFlagged(obj)) {
#ifdef VERSION_JP
            obj->active = 1;
#endif
            /* Reset the timer before advancing the state. */
            *(volatile s16 *)&obj->timer = 120;
            *(s16 *)&obj->actionId = 12;
            obj->substate2++;
            obj->anim = x01_frameAnimM;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 6:
        x01_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            /* Reset the timer before advancing the state. */
            *(volatile s16 *)&obj->timer = 60;
            *(s16 *)&obj->actionId = 13;
            obj->substate2++;
            obj->anim = x01_frameAnimN;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    case 7:
        x01_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->depth = -9;
            obj->active = 1;
            obj->state = 1;
            obj->substate = 3;
            obj->substate2 = 0;
            obj->substate3 = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
        }
        obj->y.h.i += 2;
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
        }
        break;
    }
}

/* Enter from the screen edge, land and switch to the next movement phase. */
void x01_EnterScreenEdgeLandSwitch(Obj *obj) {
    s32 landed;
    u16 *data = &obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->wallFlags = 0;
        obj->hitFlag = 0;
        obj->moveTable = g_MoveTableBounceH;
        obj->clut2 = obj->dirFlags;
        if (!obj->variant) {
            obj->substate2 = 2;
            *(s16 *)&obj->actionId = 0;
            obj->y.h.i = sp_ViewY[0] - 240;
        } else {
            if (obj->variant == 2) {
                *(s16 *)&obj->actionId = 14;
                obj->substate2++;
            } else {
                *(s16 *)&obj->actionId = 0;
                obj->substate2++;
            }
        }
        obj->anim = x01_frameAnimA[*(s16 *)&obj->actionId];
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        if (Obj_IsVisible(obj)) {
            obj->substate2++;
        }
        break;
    case 2:
        if (!obj->variant) {
            if (!obj->dirFlags) {
                obj->xRef->h.i = sp_ViewLeft - 16;
                if (obj->xRef->h.i < 970) {
                    obj->state = 3;
                    break;
                }
            } else {
                obj->xRef->h.i = sp_ViewLeft + 336;
            }
        }
        Obj_MoveYByFacingTable(obj);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)obj->padAE = -1;
            obj->groundState = 0;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            s16 slope;

            slope = sp_GroundSlope;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (sp_GroundSlope < 0) {
                slope = -slope;
            }
            obj->rot = (-slope) & 255;
            obj->moveSpeed = slope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workA = (u8)((u16)(-slope) << 2);
            obj->groundState = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->rot = data[1];
            obj->active = 1;
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 3:
        switch (obj->variant) {
        case 0:
            Obj_DispatchIfVisible(obj);
            Obj_MoveByFacingTable(obj);
            x01_AdvanceAnimReportRepeatFlagged(obj);
            if (obj->hitFlag == 1) {
                obj->rot = 0;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                *(s16 *)obj->padAE = -1;
                obj->groundState = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                s16 slope;

                slope = sp_GroundSlope;
                if (slope < 0) {
                    slope = -slope;
                }
                if (slope > 8) {
                    slope = 8;
                }
                if (sp_GroundSlope < 0) {
                    slope = -slope;
                }
                obj->rot = (-slope) & 255;
                obj->moveSpeed = slope;
                *(s16 *)obj->padAE = sp_GroundSurface;
                data[1] = (u8)((u16)(-slope) << 2);
                obj->groundState = 0;
            }
            if ((u16)(obj->xRef->h.i - 48 - sp_ViewLeft) < 224) {
                obj->substate2 = 8;
                obj->substate3 = 0;
                obj->substate++;
                if (obj->dirFlags) {
                    if (obj->moveSpeed > 0) {
                        obj->substate2 = 9;
                        obj->substate3 = 2;
                    }
                } else if (obj->moveSpeed < 0) {
                    obj->substate2 = 9;
                    obj->substate3 = 2;
                }
            }
            break;
        case 1:
            if (Obj_DispatchIfVisible(obj)) {
                obj->substate2 = 9;
                obj->substate3 = 0;
                obj->substate++;
            }
            break;
        case 2:
            if (Obj_DispatchIfVisible(obj)) {
                x01_AdvanceAnimReportRepeatFlagged(obj);
            }
            break;
        }
        break;
    }
}

extern void (*x01_subtypeHandlers[])(Obj *);
void x01_PauseFollowGroundEmitPair(Obj *);

/* Dispatch object behavior, shake briefly on request and release inactive objects. */
void x01_DispatchObjBehaviorShakeBriefly(Obj *obj) {
    struct {
        u8 unk0, unk1;
        s16 unk2, offset;
    } *data = (void *)&obj->animSelect;

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            if (!obj->dirFlags) {
                data->offset = 16;
            } else {
                data->offset = -16;
            }
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 16;
            /* Finish writing the bounds before reading the model. */
            *(volatile s16 *)&obj->boxH = 32;
            obj->model = sp_CommonSpriteModel;
            obj->tpage = 1;
            obj->drawMode = 2;
            obj->renderFlags = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->depth = -9;
            data->unk1 = 0;
            obj->rot = 0;
            obj->health = 3;
            obj->anim = NULL;
            obj->substate++;
            break;
        case 1:
            obj->state++;
            obj->substate = 2;
            break;
        }
        break;
    case 1:
        if (g_EventLocked) {
            if (obj->inView) {
                Obj_DispatchIfVisible(obj);
            }
            break;
        }
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
            case 1:
            case 2:
                x01_subtypeHandlers[obj->subtype](obj);
                if (!obj->variant) {
#ifdef VERSION_EU
                    if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 160) {
#else
                    if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 152) {
#endif
                        obj->state = 3;
                    }
                }
                break;
            case 3:
                Obj_DispatchIfVisible(obj);
                switch (obj->substate2) {
                case 0:
                    x01_PlayWaitingAnim90Ticks(obj);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                    x01_JumpSlideSlopeStoppedWait(obj);
                    break;
                case 9:
                    x01_PauseFollowGroundEmitPair(obj);
                    break;
                }
                if (!obj->variant) {
                    if (!((sp_FrameCount + sp_LoopIdx) & 15)) {
                        Obj_CullOffscreenWide(obj, 80);
                    }
                } else {
#ifdef VERSION_EU
                    if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 160) {
#else
                    if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 152) {
#endif
                        obj->state = 3;
                    }
                }
                break;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            if (!obj->pad9F[0]) {
                obj->lastAnimIndex = obj->xRef->h.i;
                obj->pad9F[0] = 15;
            } else {
                s32 jitter = Rand() & 3;
                s32 left = obj->lastAnimIndex - 2;

                obj->xRef->h.i = left + jitter;
                if (!--obj->pad9F[0]) {
                    obj->contactState = 0;
                    obj->xRef->h.i = obj->lastAnimIndex;
                }
            }
        }
        obj->wallFlags = 0;
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            if (!g_EventLocked) {
                x01_JumpBackwardsSpinBouncesResume(obj);
                Obj_DispatchIfVisible(obj);
#ifdef VERSION_EU
                if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 160) {
#else
                if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 152) {
#endif
                    obj->state = 3;
                }
            } else {
                Obj_DispatchIfVisible(obj);
            }
            break;
        case 1:
            x01_FallAdvanceTimedAnimsSwitch(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            x01_LaunchObjSpinApplyingGravity(obj);
            if (!Obj_DispatchIfVisible(obj)) {
                obj->state = 3;
            }
            break;
        case 3:
            x01_SpawnCompObjSlideIn(obj);
            Obj_DispatchIfVisible(obj);
            break;
        }
        break;
    case 3:
        if (obj->subtype == 8 && !obj->variant) {
            (*(s16 *)obj->child)--;
        }
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u16 x01_spawnBoxHalfWB[], x01_spawnBoxWB[], x01_spawnBoxHalfHB[], x01_spawnBoxHB[], x01_spawnTpageB[];
extern s16 x01_spawnActionIdsB[];
extern s32 x01_spawnTexSlotB[];
extern void **x01_spawnAnimTablesB[];
extern u8 x01_spawnDescsD[][6];

/* Rotate around the root of the chain, then detach and spawn the indexed item. */
void x01_RotRootChainDetachSpawn(Obj *obj) {
    Fix32 position[3];
    Obj *root;
    s32 angle;
    s32 x;
    s32 y;

    switch (obj->state) {
    case 0:
        obj->state++;
#ifndef VERSION_JP
        obj->brightness = obj->dirFlags;
        obj->dirFlags = 0;
#endif
        obj->renderFlags = 0;
        obj->boxHalfW = x01_spawnBoxHalfWB[obj->subtype * 10];
        obj->boxW = x01_spawnBoxWB[obj->subtype * 10];
        obj->boxHalfH = x01_spawnBoxHalfHB[obj->subtype * 10];
        obj->boxH = x01_spawnBoxHB[obj->subtype * 10];
        obj->tpage = x01_spawnTpageB[obj->subtype * 10];
        obj->model = sp_TexSlots[x01_spawnTexSlotB[obj->subtype * 5]];
        *(s16 *)&obj->actionId = x01_spawnActionIdsB[obj->subtype * 10];
        obj->anim = x01_spawnAnimTablesB[obj->subtype * 5][*(s16 *)&obj->actionId];
        Anim_ReloadCountdown(obj);
        if (!obj->child) {
            obj->active = 1;
        } else {
            obj->active = 3;
        }
        obj->drawMode = 2;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        if (obj->parent) {
            root = obj->parent;
            while (root->parent) {
                root = root->parent;
            }
            *(Obj **)obj->padA8 = root;
            obj->velX2 = obj->xRef->h.i - root->xRef->h.i;
            obj->velY2 = obj->y.h.i - root->y.h.i;
        } else {
            *(Obj **)obj->padA8 = NULL;
        }
        break;
    case 1:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        if (Obj_DispatchIfVisible(obj)) {
            obj->depth = g_Player.depth + 1;
            root = *(Obj **)obj->padA8;
            if (root) {
                if (obj->onFlaggedCell) {
                    root->onFlaggedCell = 1;
                    obj->onFlaggedCell = 0;
                }
                angle = (root->rot + 1024) & 4095;
                x = (rcos(angle) * obj->velY2) >> 12;
                y = (rsin(angle) * obj->velY2) >> 12;
                obj->xRef->h.i = x + (root->xRef->h.i + obj->velX2);
                obj->y.h.i = root->y.h.i + y;
            }
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            root = obj->parent;
            root->active = 1;
            root->child = NULL;
            obj->substate = 1;
            obj->substate2 = 0;
            if (!obj->subtype) {
                Event_SetFlagAndSpawnMarker(0, 6);
            }
            break;
        case 1:
            if (obj->substate2 == 1) {
                obj->substate2++;
#ifdef VERSION_JP
                if (obj->brightness != 255) {
#else
                if (obj->brightness) {
#endif
                    position[0].h.i = obj->xRef->h.i;
                    position[1].h.i = obj->y.h.i;
                    position[2].h.i = obj->xRef2->h.i;
                    Obj_SpawnFromDesc((struct SpawnDesc *)x01_spawnDescsD[obj->brightness],
                                  (s32)position, 0, 0, 1);
                }
            }
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                obj->velY = -1024;
                obj->moveTable = g_MoveTableBounceC;
                obj->dirFlags &= 1;
                obj->substate2++;
                break;
            case 1:
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
                obj->velY += 64;
                if (obj->velY > 1024) {
                    obj->velY = 1024;
                }
                obj->y.w += obj->velY * 256;
                break;
            }
            if (obj->dirFlags & 1) {
                obj->rot = (obj->rot + 20) & 255;
            } else {
                obj->rot = (obj->rot - 20) & 255;
            }
            if (!obj->inView) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 g_X01CameraWorkFlag;
void x01_FollowGroundTipEdgeWait(Obj *obj);

/* Run the object update. */
void x01_RunObjUpdate2(Obj *obj) {
    x01_FollowGroundTipEdgeWait(obj);
}

/* Follow the ground, then tip over the edge and wait for the landing event. */
void x01_FollowGroundTipEdgeWait(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 32;
        obj->boxW = 64;
        obj->boxHalfH = 24;
        obj->boxH = 56;
        obj->hitFlag = 0;
        obj->animSelect = obj->brightness;
        obj->brightness = 0;
        obj->rotX = 0;
        obj->rotY = -1024;
        obj->rot = 0;
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        switch (obj->substate) {
        case 0:
            obj->y.h.i += 4;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i + 32, obj->y.h.i + 24)) {
                obj->rot = (-sp_GroundSlope * 64) & 0xFC0;
                obj->substate++;
            }
            break;
        case 1:
            if (obj->scriptControl) {
                if (obj->scriptControl & 1) {
                    obj->xRef->h.i--;
                } else {
                    obj->xRef->h.i++;
                }
            }
            obj->y.h.i += 2;
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 32, obj->y.h.i, 0);
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 24)) {
                obj->rot = (-sp_GroundSlope * 64) & 0xFC0;
            }
            if (obj->xRef->h.i < 720) {
                /* Keep the next state in v1 to avoid merging the store with case 2. */
                register s32 next asm("v1");

                StageFlags_Set(obj->animSelect);
                obj->type = 12;
                obj->dispatchList = 2;
                g_InputLocked = 1;
                g_HudHidden = 1;
                g_EventLocked = 1;
                g_FlagDirtyMirrorState = 1;
                g_FadeMode = 5;
                g_CamTargetOffset = 0;
                g_X01CameraWorkFlag = 0;
                /* Read the position pointer after setting the camera mode. */
                sp_CamTargetX = (*(Fix32 *volatile *)&obj->xRef)->w;
                sp_CamTargetY = obj->y.w;
                obj->velX = 0;
                obj->timer = 32;
                next = obj->substate + 1;
                obj->substate = next;
            }
            break;
        case 2:
            obj->velX += 16;
            if (obj->velX >= 768) {
                obj->velX = 768;
            }
            obj->xRef->w -= obj->velX * 256;
            obj->y.h.i += 3;
            if (!Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 24)) {
                obj->hitFlag = 0;
                obj->velY = 0;
                obj->substate++;
            } else {
                obj->rot = (-sp_GroundSlope * 64) & 0xFC0;
            }
            break;
        case 3:
            if (obj->rot == 512) {
                obj->substate++;
            }
            obj->rot += 32;
            obj->xRef->h.i--;
            break;
        case 4:
            if (obj->timer) {
                obj->xRef->h.i--;
                if (!--obj->timer) {
                    Sound_QueuePitchEffect(13, 1, -8, 180);
                }
            }
            obj->rot += 16;
            if (obj->rot >= 4096) {
                obj->rot = 4096;
            }
            obj->velY += 16;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY * 256;
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 32, obj->y.h.i, 0);
            if (obj->hitFlag || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 24)) {
                Sound_Play(5, 0);
                obj->substate++;
                g_FlagDirtyMirrorState = 2;
            }
            sp_CamTargetX = obj->xRef->w;
            sp_CamTargetY = obj->y.w;
            break;
        case 5:
            if (g_FlagDirtyMirrorState == 3) {
                obj->substate++;
            }
            obj->y.h.i += 4;
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 30);
            break;
        case 6:
            obj->y.h.i += 4;
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 30);
            if (g_FlagDirtyMirrorState == 4) {
                obj->state++;
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Obj_FreeByPoolType((PoolObj *)obj);
        break;
    }
}

/* The eight choices are in rodata despite the generated symbol name. */
typedef struct MoveChoices {
    u8 state[8];
} MoveChoices;

const MoveChoices x01_moveChoices = {{0, 1, 1, 1, 0, 1, 1, 1}};
extern void *x01_effectAnimA, *x01_effectAnimC;

/* Choose between waiting and walking, turning at the ends of the range. */
void x01_ChooseWaitingWalkingTurningEnds(Obj *obj) {
    MoveChoices choices = x01_moveChoices;
    s32 speed;

    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->substate2++;
        /* fall through */
    case 1:
        switch (choices.state[Rand() & 7]) {
        case 0:
            obj->anim = x01_effectAnimA;
            Anim_ReloadCountdown(obj);
            obj->timer = 30;
            obj->substate2 = 2;
            break;
        case 1:
            obj->anim = x01_effectAnimC;
            Anim_ReloadCountdown(obj);
            obj->dirFlags = Rand() & 1;
            speed = 512;
            if (obj->dirFlags & 1) {
                speed = -512;
            }
            obj->velX2 = speed;
            obj->timer = 120;
            obj->substate2 = 3;
            break;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        if ((u32)((u16)obj->xRef->h.i - 1240) >= 209) {
            obj->dirFlags ^= 1;
            obj->velX2 = -obj->velX2;
            obj->xRef->w += obj->velX2 * 256;
        }
        /* fall through */
    case 2:
        if (--obj->timer <= 0) {
            obj->substate2 = 1;
        }
        break;
    }
}

/* Move left and bounce when the object contacts the ground. */
void x01_MoveLeftBounceObjContacts(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        /* Set facing before looking up the animation. */
        *(volatile u16 *)&obj->dirFlags = 1;
        obj->anim = x01_effectAnimC;
        Anim_ReloadCountdown(obj);
        obj->velX2 = -512;
        obj->velY2 = -768;
        obj->active = 2;
        obj->substate2++;
        /* fall through */
    case 1:
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 48;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 48;
        if (obj->hitFlag || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + obj->boxH - obj->boxHalfH)) {
            obj->velY2 = -768;
            obj->substate2 = 1;
        }
        break;
    }
    if (!obj->inView) {
        obj->state = 3;
    }
}

/* Follow the ground until visible and advance when the camera passes. */
void x01_FollowGroundVisAdvanceCam(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags = 1;
        obj->y.h.i += 4;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->rotX = (-sp_GroundSlope * 4) & 255;
        }
        /* Clear rotation and mode before advancing the state. */
        *(volatile s32 *)&obj->rot = 0;
        *(volatile s16 *)&obj->slopeAngle = 0;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x01_effectAnimA;
        Anim_ReloadCountdown(obj);
        /* fall through */
    case 1:
        obj->y.h.i += 4;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->rotX = (-sp_GroundSlope * 4) & 255;
        }
        if (obj->inView) {
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->xRef->h.i < sp_CameraX) {
            obj->substate2 = 0;
            obj->dirFlags = 0;
            obj->substate++;
        }
        break;
    }
}

extern u8 g_MoveTableBounceE[];

/* Follow the slope and distinguish a blocked path from a missing floor. */
void x01_FollowSlopeDistinguishBlockedPath(Obj *obj) {
    s16 *work = (s16 *)&obj->animSelect;
    s16 facing;
    s32 offset;
    s32 ground;

    switch (obj->substate2) {
    case 0:
        obj->active = 1;
        /* Install the movement table before the animation. */
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceE;
        *(s16 *)&obj->actionId = 3;
        obj->anim = x01_effectAnimC;
        Anim_ReloadCountdown(obj);
        obj->workA = 0;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        Obj_MoveByFacingTable(obj);
        facing = obj->dirFlags;
        offset = 16;
        if (facing & 1) {
            offset = -16;
        }
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
            work[1] = 0;
            obj->substate = 2;
            obj->substate2 = 0;
            obj->slopeAngle = 0;
            break;
        }
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            ground = 1;
            obj->rotX = (-sp_GroundSlope * 4) & 255;
        } else {
            ground = 0;
        }
        if (!ground) {
            work[1] = 0;
            obj->substate = 2;
            obj->substate2 = 0;
            obj->slopeAngle = 1;
        }
        obj->rot = obj->rotX;
        break;
    }
    if (obj->y.h.i < -1538 && obj->xRef->h.i < 1347) {
        obj->substate = 5;
        obj->substate2 = 0;
    }
}
