#include "common.h"

extern u8 g_MoveTableBounceA[];
extern u8 x03_variantHitboxes[];
extern s16 x03_randTimerLong[];
extern u8 x03_randTimerMed[], x03_randTimerShort[];
extern u8 x03_stepAnimIds[], x03_stepAnimIdsB[];
extern void *x03_actorAnimsB[];
extern void *x03_actorAnimE;
extern void *x03_actorAnimB;

/* Animation numbers span the two bytes at unkAC and unkAD. */
#define ANIM(obj) (*(s16 *)((u8 *)(obj) + 0xAC))

/* Preserve the animation store before setBounds reloads the index. */
#define STORE_ANIM(obj, n) (*(volatile s16 *)((u8 *)(obj) + 0xAC) = (n))

s32 x03_Probe24UnitsAheadWall(Obj *obj, s16 facing);

/* Alternate walking and waiting, turning at obstacles or toward the player. */
void x03_AltWalkingWaitingTurningObstacle(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);
    u16 timer;

    switch (obj->substate3) {
    case 0:
        if ((s16)Obj_IsRightOfCamera(obj) != obj->dirFlags) {
            obj->substate3 = 3;
            if (state[0]) {
                obj->moveTable = g_MoveTableBounceG;
                ANIM(obj) = 15;
            } else {
                ANIM(obj) = 30;
                obj->moveTable = g_MoveTableBounceD;
            }
            goto startAnimation;
        }
        obj->substate3++;
        break;
    case 1:
        obj->substate3++;
        if (state[0]) {
            timer = x03_randTimerShort[Rand() & 7];
            obj->moveTable = g_MoveTableBounceG;
            ANIM(obj) = 8;
        } else {
            timer = x03_randTimerMed[Rand() & 7];
            ANIM(obj) = 1;
            obj->moveTable = g_MoveTableBounceD;
        }
setTimer:
        obj->timer = timer;
        goto startAnimation;
    case 2:
        if (--obj->timer == -1) {
            {
                s32 inRange;
                {
                    u16 distance;
                    s32 horizontal, height;
                    s32 limit;

                    distance = sp_CameraZ - obj->xRef2->h.i + 45;
                    if (distance > 90) {
                        inRange = 0;
                        goto rangeChecked;
                    }
                    distance = (u16)(sp_CameraX - obj->xRef->h.i + 96);
                    horizontal = distance;
                    /* Materialize the doubled width before the signed comparison. */
                    do {
                        limit = 96 * 2;
                    } while (0);
                    if (horizontal > limit) {
                        inRange = 0;
                        goto rangeChecked;
                    }
                    height = (u16)(sp_CameraY - obj->y.h.i + 64);
                    inRange = height <= 64 + 64;
                }
            rangeChecked:
                if (inRange && (Rand() & 1)) {
                    obj->substate3 = 0;
                    obj->substate2++;
                    break;
                }
            }
            obj->substate3 = 5;
            if (state[0]) {
                timer = x03_randTimerMed[Rand() & 7];
                ANIM(obj) = 7;
                obj->moveTable = g_MoveTableBounceG;
            } else {
                timer = x03_randTimerLong[Rand() & 7];
                ANIM(obj) = 0;
                obj->moveTable = g_MoveTableBounceD;
            }
            goto setTimer;
        }
        Obj_MoveByFacingTable(obj);
        Anim_Tick(obj);
        {
            u8 turn;

            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->rot = 0;
                } else {
                    turn = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (turn) {
                        if (turn < 128) {
                            obj->rot--;
                        } else {
                            obj->rot++;
                        }
                        obj->rot = *(u8 *)&obj->rot;
                    }
                }
            }
        }
        if (x03_Probe24UnitsAheadWall(obj, (s16)obj->dirFlags)) {
            obj->substate3++;
            if (state[0]) {
                ANIM(obj) = 15;
            } else {
                ANIM(obj) = 30;
            }
            goto startAnimation;
        }
        if (!obj->inView) {
            goto checkView;
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            obj->timer2 = 30;
            obj->dirFlags = 1 - obj->dirFlags;
            obj->substate3++;
            if (state[0]) {
                ANIM(obj) = 8;
            } else {
                ANIM(obj) = 0;
            }
            goto startAnimation;
        }
        break;
    case 4:
        if (--obj->timer2 == -1) {
            if (state[0]) {
                ANIM(obj) = 8;
                obj->timer = x03_randTimerShort[Rand() & 7];
            } else {
                ANIM(obj) = 1;
                obj->timer = x03_randTimerMed[Rand() & 7];
            }
            obj->substate3 = 2;
        }
        break;
    case 5:
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->rot = 0;
                } else {
                    turn = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (turn) {
                        if (turn < 128) {
                            obj->rot--;
                        } else {
                            obj->rot++;
                        }
                        obj->rot = *(u8 *)&obj->rot;
                    }
                }
            }
        }
        if (obj->inView) {
            if (--obj->timer == -1) {
                if ((Rand() & 1) != obj->dirFlags) {
                    obj->substate3 = 3;
                    if (state[0]) {
                        ANIM(obj) = 15;
                    } else {
                        ANIM(obj) = 30;
                    }
startAnimation:
                    obj->anim = x03_actorAnimsB[ANIM(obj)];
                    {
                        u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                        obj->boxHalfW = *bounds++;
                        obj->boxW = *bounds++;
                        obj->boxHalfH = *bounds++;
                        obj->boxH = *bounds;
                        Anim_ReloadCountdown(obj);
                    }
                } else {
                    obj->substate3 = 1;
                }
            }
        } else {
checkView:
            if (!state[0] || (u16)(obj->xRef->h.i - sp_ViewLeft + 112) >= 544 ||
                (u16)(sp_ViewBottom - obj->y.h.i + 112) >= 448) {
                obj->substate2 = 0;
                obj->substate3 = 0;
            }
        }
        break;
    }
}

/* Alternate timed movement and turns, advancing when the player is in range. */
void x03_AltTimedMoveTurnsAdvance(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->substate3) {
    case 0:
        obj->substate3++;
        obj->timer = x03_randTimerShort[Rand() & 7];
        if (state[0]) {
            ANIM(obj) = 7;
        } else {
            ANIM(obj) = 30;
        }
        obj->anim = x03_actorAnimsB[ANIM(obj)];
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->rot = 0;
                } else {
                    turn = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (turn) {
                        if (turn < 128) {
                            obj->rot--;
                        } else {
                            obj->rot++;
                        }
                        obj->rot = *(u8 *)&obj->rot;
                    }
                }
            }
        }
        if (--obj->timer == -1) {
            obj->substate3++;
        }
        break;
    case 2:
        if (state[0]) {
            state[1] = 1;
            obj->substate3 = 7;
            ANIM(obj) = 13;
            obj->rot = 0;
        } else {
            ANIM(obj) = 27;
            obj->substate3++;
        }
        obj->anim = x03_actorAnimsB[ANIM(obj)];
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            obj->moveTable = g_MoveTableBounceB;
            obj->timer = x03_randTimerMed[Rand() & 7];
            if ((s16)Obj_IsRightOfCamera(obj) != obj->dirFlags) {
                obj->timer2 = 30;
                obj->substate3 = 5;
                ANIM(obj) = 29;
            } else {
                ANIM(obj) = 3;
                obj->substate3++;
            }
            obj->anim = x03_actorAnimsB[ANIM(obj)];
            {
                u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 4:
        if (--obj->timer != -1) {
            Obj_MoveByFacingTable(obj);
            Anim_Tick(obj);
            {
                u8 turn;

                if (obj->hitFlag == 1) {
                    obj->hitFlag = 0;
                } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->rot = 0;
                    } else {
                        turn = (u16)sp_GroundSlope * 4 + obj->rot;
                        if (turn) {
                            if (turn < 128) {
                                obj->rot--;
                            } else {
                                obj->rot++;
                            }
                            obj->rot = *(u8 *)&obj->rot;
                        }
                    }
                }
            }
            if (x03_Probe24UnitsAheadWall(obj, (s16)obj->dirFlags)) {
                obj->timer2 = 60;
                STORE_ANIM(obj, 29);
                obj->substate3++;
                obj->anim = x03_actorAnimsB[29];
                {
                    u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    Anim_ReloadCountdown(obj);
                }
            } else if (!((sp_FrameCount + sp_LoopIdx) & 63) &&
                       (s16)Obj_IsRightOfCamera(obj) != obj->dirFlags) {
                obj->timer2 = 30;
                STORE_ANIM(obj, 29);
                obj->substate3++;
                obj->anim = x03_actorAnimsB[29];
                {
                    u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    Anim_ReloadCountdown(obj);
                }
            }
        } else {
            obj->substate2 = 1;
            obj->substate3 = 2;
        }
        break;
    case 5:
        if (Anim_Tick(obj)) {
            STORE_ANIM(obj, 3);
            obj->substate3++;
            obj->dirFlags = 1 - obj->dirFlags;
            obj->anim = x03_actorAnimsB[3];
            {
                u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 6:
        Anim_Tick(obj);
        if (--obj->timer2 == -1) {
            obj->substate3 = 4;
        }
        break;
    case 7:
        if (Anim_Tick(obj)) {
            obj->timer = x03_randTimerLong[Rand() & 7];
            state[1] = 1;
            obj->moveTable = g_MoveTableBounceA;
            STORE_ANIM(obj, 12);
            obj->anim = x03_actorAnimsB[12];
            {
                u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                Anim_ReloadCountdown(obj);
            }
            if ((s16)Obj_IsRightOfCamera(obj) != obj->dirFlags) {
                obj->substate3 = 9;
                obj->timer2 = 20;
            } else {
                obj->substate3++;
            }
        }
        break;
    case 8:
        {
            s32 inRange;
            {
                u16 distance;
                s32 horizontal, height;
                s32 limit;

                distance = sp_CameraZ - obj->xRef2->h.i + 45;
                if (distance > 90) {
                    inRange = 0;
                    goto rangeChecked;
                }
                distance = (u16)(sp_CameraX - obj->xRef->h.i + 32);
                horizontal = distance;
                /* Materialize the doubled width before the signed comparison. */
                do {
                    limit = 32 * 2;
                } while (0);
                if (horizontal > limit) {
                    inRange = 0;
                    goto rangeChecked;
                }
                height = (u16)(sp_CameraY - obj->y.h.i + 160);
                inRange = height <= 160 + 64;
            }
        rangeChecked:
            if (inRange) {
                obj->substate3 = 0;
                obj->substate2++;
                break;
            }
        }
        if (!--obj->timer) {
            obj->substate3 = 10;
            state[1] = 0;
            STORE_ANIM(obj, 14);
            obj->anim = x03_actorAnimsB[14];
            {
                u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                Anim_ReloadCountdown(obj);
            }
        } else {
            Obj_MoveByFacingTable(obj);
            Anim_Tick(obj);
            {
                u8 turn;

                if (obj->hitFlag == 1) {
                    obj->hitFlag = 0;
                } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->rot = 0;
                    } else {
                        turn = (u16)sp_GroundSlope * 4 + obj->rot;
                        if (turn) {
                            if (turn < 128) {
                                obj->rot--;
                            } else {
                                obj->rot++;
                            }
                            obj->rot = *(u8 *)&obj->rot;
                        }
                    }
                }
            }
            if (x03_Probe24UnitsAheadWall(obj, (s16)obj->dirFlags)) {
                obj->timer2 = 60;
                obj->substate3++;
            } else if (!((sp_FrameCount + sp_LoopIdx) & 63) &&
                       (s16)Obj_IsRightOfCamera(obj) != obj->dirFlags) {
                obj->timer2 = 30;
                obj->substate3++;
            }
        }
        break;
    case 9:
        Anim_Tick(obj);
        if (--obj->timer2 == -1) {
            obj->substate3--;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    case 10:
        if (Anim_Tick(obj)) {
            obj->substate2 = 1;
            obj->substate3 = 0;
        }
        break;
    }
}

/* Hold a variant-specific animation for a random interval, then play its exit. */
void x03_HoldVariantSpecificAnimRand(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        obj->rot = 0;
        Obj_SetFacingByX(obj);
        obj->timer = x03_randTimerLong[Rand() & 7];
        obj->substate3++;
        ANIM(obj) = x03_stepAnimIds[(s16)obj->workA];
        obj->anim = x03_actorAnimsB[ANIM(obj)];
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Obj_SetFacingByX(obj);
        Anim_Tick(obj);
        if (--obj->timer == -1 || (s16)obj->workA == 5) {
            obj->substate3++;
            ANIM(obj) = x03_stepAnimIdsB[(s16)obj->workA];
            obj->workA = 0;
            obj->anim = x03_actorAnimsB[ANIM(obj)];
            {
                u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 2:
        if (Anim_Tick(obj)) {
            obj->substate2 = 1;
            obj->substate3 = 0;
        }
        break;
    }
}

/* Rise until the upper probe hits and align to the ceiling. */
void x03_RiseUpperProbeHitsAlign(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        STORE_ANIM(obj, 30);
        obj->anim = x03_actorAnimB;
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        obj->y.h.i -= 4;
        if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->rot = (-sp_GroundSlope * 4 + 128) & 255;
            obj->substate2++;
        }
        break;
    case 2:
        break;
    }
}

/* Move down until the lower probe touches ground, then adopt the ground angle. */
void x03_MoveDownLowerProbeTouches(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceA;
        STORE_ANIM(obj, 30);
        obj->substate2++;
        obj->anim = x03_actorAnimB;
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        /* fall through */
    case 1:
        Obj_MoveYByFacingTable(obj);
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
            obj->rot = (-sp_GroundSlope * 4) & 255;
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    }
}

/* Advance to a wall or the player, then descend and turn to the ground slope. */
void x03_AdvanceWallPlayerDescendTurn(Obj *obj) {
    s32 offset;

    switch (obj->substate2) {
    case 0:
        obj->groundState = 1;
        obj->moveTable = g_MoveTableBounceE;
        STORE_ANIM(obj, 4);
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->substate2++;
        obj->anim = x03_actorAnimE;
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        /* fall through */
    case 1:
        if (obj->inView && !((sp_FrameCount + sp_LoopIdx) & 31)) {
            Sound_PlayGetChannel(118);
        }
        Anim_Tick(obj);
        Obj_MoveXByFacingTable(obj);
        offset = (obj->dirFlags & 1) ? -24 : 24;
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, (s16)obj->dirFlags) ||
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14) ||
            (u16)(offset = (u16)sp_CameraX - (u16)obj->xRef->h.i + 64) < 128) {
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->inView && !((sp_FrameCount + sp_LoopIdx) & 31)) {
            Sound_PlayGetChannel(118);
        }
        Anim_Tick(obj);
        obj->y.h.i++;
        offset = (obj->dirFlags & 1) ? -24 : 24;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, (s16)obj->dirFlags);
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
            obj->rot = (-sp_GroundSlope * 4) & 255;
            obj->substate2 = 1;
            obj->groundState = 0;
            obj->substate++;
        }
        break;
    }
#ifdef VERSION_EU
    if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 160) {
#else
    if (!((sp_FrameCount + sp_LoopIdx) & 15) && obj->y.h.i > g_CamBoundMaxY + 152) {
#endif
        obj->state = 3;
    }
}

/* Move to the right wall, then descend until the object leaves the screen. */
void x03_MoveRightWallDescendObj(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->groundState = 1;
        obj->moveTable = g_MoveTableBounceE;
        STORE_ANIM(obj, 4);
        obj->dirFlags = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->substate2++;
        obj->anim = x03_actorAnimE;
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->inView && !((sp_FrameCount + sp_LoopIdx) & 31)) {
            Sound_PlayGetChannel(118);
        }
        Obj_MoveXByFacingTable(obj);
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 24, obj->y.h.i, 0)) {
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 2:
        if (obj->inView && !((sp_FrameCount + sp_LoopIdx) & 31)) {
            Sound_PlayGetChannel(118);
        }
        Anim_Tick(obj);
        obj->y.h.i++;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 24, obj->y.h.i, 0);
#ifdef VERSION_EU
        if (obj->y.h.i > g_CamBoundMaxY + 160) {
#else
        if (obj->y.h.i > g_CamBoundMaxY + 152) {
#endif
            obj->state = 3;
        }
        break;
    }
    if ((s16)Obj_IsRightOfCamera(obj) == 1 && !obj->inView) {
        obj->state = 3;
    }
}

extern void *x03_actorAnimC;

/* Jump, slide to a stop on landing or spin downward before resuming movement. */
void x03_JumpSlideStopOnLanding(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->substate2) {
    case 0:
        if (!state[0] && !obj->health) {
            obj->substate2 = 4;
            break;
        }
        if (state[1]) {
            if ((state[1] += obj->onFlaggedCell) > 5) {
                state[1] = 5;
            }
            obj->onFlaggedCell = 1;
            obj->active = 1;
            obj->state = 1;
            obj->substate = 1;
            obj->displayHealth = 0;
            obj->substate2 = 4;
            obj->substate3 = 0;
        } else {
            obj->velY = -1024;
            obj->moveTable = g_MoveTableBounceB;
            obj->rot = 0;
            obj->groundState = 1;
            /* Keep this increment even when the caller immediately resets the phase. */
            *(volatile u8 *)&obj->substate2 = obj->substate2 + 1;
        }
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s32 offset = (obj->limitY & 1) ? -24 : 24;
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, obj->limitY);
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->velY = 0;
        }
        if (obj->velY > 0) {
            obj->hitFlag = 0;
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if ((obj->velY += 64) > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY * 256;
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s32 offset = (obj->limitY & 1) ? -24 : 24;
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, obj->limitY);
        }
        {
            s32 aligned;
            {
                u8 turn;

                if (obj->hitFlag == 1) {
                    obj->hitFlag = 0;
                    aligned = 1;
                    goto slopeChecked;
                }
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->rot = 0;
                    } else {
                        turn = (u16)sp_GroundSlope * 4 + obj->rot;
                        if (turn) {
                            if (turn < 128) {
                                obj->rot--;
                            } else {
                                obj->rot++;
                            }
                            obj->rot = *(u8 *)&obj->rot;
                        }
                    }
                    aligned = 1;
                    goto slopeChecked;
                }
                aligned = 0;
            }
        slopeChecked:
            if (aligned) {
                obj->groundState = 0;
                obj->velX = 384;
                obj->substate2++;
            }
        }
        break;
    case 3:
        {
            s16 wall;
            s32 offset = (obj->limitY & 1) ? -24 : 24;
            wall = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, obj->limitY);
            if (wall) {
                obj->velX = 0;
            }
        }
        Obj_MoveYByFacingTable(obj);
        {
            u8 turn;

            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->rot = 0;
                } else {
                    turn = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (turn) {
                        if (turn < 128) {
                            obj->rot--;
                        } else {
                            obj->rot++;
                        }
                        obj->rot = *(u8 *)&obj->rot;
                    }
                }
            }
        }
        if (obj->limitY & 1) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        if ((obj->velX -= 32) < 0) {
            obj->velX = 0;
            obj->active = 1;
            obj->state = 1;
            obj->substate = 1;
            obj->substate2 = 1;
            obj->substate3 = 0;
        }
        break;
    case 4:
        if (obj->subtype == 2 && obj->groundState) {
            {
                Obj *child;

                state[0] = 1;
                STORE_ANIM(obj, 8);
                obj->anim = x03_actorAnimC;
                {
                    u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    Anim_ReloadCountdown(obj);
                }
                child = Actor_AllocEffect();
                if (child) {
                    child->active = 2;
                    child->type = OBJ_EFFECT_X03_SPIN_FALL;
                    child->dirFlags = 1 - obj->limitY;
                    child->x.h.i = obj->x.h.i;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->rot = obj->rot;
                }
            }
            obj->velY = -1024;
            obj->moveTable = g_MoveTableBounceB;
            obj->rot = 0;
            obj->groundState = 1;
            /* Keep this increment even when the caller immediately resets the phase. */
            *(volatile u8 *)&obj->substate2 = obj->substate2 + 1;
            obj->substate2 = 1;
            Sound_PlayGetChannel(119);
        } else if ((u8)(obj->rot - 112) <= 32) {
            obj->active = 5;
            obj->substate2++;
        } else {
            Sound_PlayGetChannel(119);
            obj->active = 1;
            obj->state = 1;
            obj->substate = 1;
            obj->substate2 = 1;
            obj->substate3 = 0;
            {
                Obj *child;

                state[0] = 1;
                STORE_ANIM(obj, 8);
                obj->anim = x03_actorAnimC;
                {
                    u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                    obj->boxHalfW = *bounds++;
                    obj->boxW = *bounds++;
                    obj->boxHalfH = *bounds++;
                    obj->boxH = *bounds;
                    Anim_ReloadCountdown(obj);
                }
                child = Actor_AllocEffect();
                if (child) {
                    child->active = 2;
                    child->type = OBJ_EFFECT_X03_SPIN_FALL;
                    child->dirFlags = 1 - obj->limitY;
                    child->x.h.i = obj->x.h.i;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->rot = obj->rot;
                }
            }
        }
        break;
    case 5:
        obj->velY = 0;
        obj->hitFlag = 0;
        obj->groundState = 2;
        if (obj->rot >= 128) {
            obj->substate2 = 6;
        } else {
            obj->substate2 = 7;
        }
        break;
    case 6:
    case 7:
        if (obj->substate2 == 6) {
            obj->rot += 8;
        } else {
            obj->rot -= 8;
        }
        obj->rot = *(u8 *)&obj->rot;
        if ((obj->velY += 32) > 1536) {
            obj->velY = 1536;
        }
        obj->y.w += obj->velY * 256;
        {
            s32 aligned;
            {
                u8 turn;

                if (obj->hitFlag == 1) {
                    obj->hitFlag = 0;
                    aligned = 1;
                    goto slopeCheckedAgain;
                }
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                    if (ANIM(obj) >= 12) {
                        obj->rot = 0;
                    } else {
                        turn = (u16)sp_GroundSlope * 4 + obj->rot;
                        if (turn) {
                            if (turn < 128) {
                                obj->rot--;
                            } else {
                                obj->rot++;
                            }
                            obj->rot = *(u8 *)&obj->rot;
                        }
                    }
                    aligned = 1;
                    goto slopeCheckedAgain;
                }
                aligned = 0;
            }
        slopeCheckedAgain:
            if (aligned) {
                obj->rot = (-sp_GroundSlope * 4) & 255;
                obj->active = 1;
                obj->state = 1;
                obj->substate = 1;
                obj->substate2 = 2;
                obj->substate3 = 0;
                {
                    Obj *child;

                    state[0] = 1;
                    STORE_ANIM(obj, 8);
                    obj->anim = x03_actorAnimC;
                    {
                        u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                        obj->boxHalfW = *bounds++;
                        obj->boxW = *bounds++;
                        obj->boxHalfH = *bounds++;
                        obj->boxH = *bounds;
                        Anim_ReloadCountdown(obj);
                    }
                    child = Actor_AllocEffect();
                    if (child) {
                        child->active = 2;
                        child->type = OBJ_EFFECT_X03_SPIN_FALL;
                        child->dirFlags = 1 - obj->limitY;
                        child->x.h.i = obj->x.h.i;
                        child->y.h.i = obj->y.h.i;
                        child->z.h.i = obj->z.h.i;
                        child->rot = obj->rot;
                    }
                }
            }
        }
        break;
    }
}

extern void *x03_actorAnimN, *x03_actorAnimF;

/* Advance the timed animation sequence and update the player's action. */
void x03_AdvanceTimedAnimSeqUpdate(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        Event_SetFlagAndSpawnMarker(2, 6);
        if (!state[1] || state[1] == 5) {
            obj->substate2 = 2;
            obj->timer = 2;
            STORE_ANIM(obj, 9);
            obj->anim = x03_actorAnimN;
            {
                u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                Anim_ReloadCountdown(obj);
            }
        } else {
#ifdef VERSION_JP
            obj->timer = 2;
#else
            obj->timer = 7;
#endif
            obj->substate2++;
            state[1]++;
            ANIM(obj) = x03_stepAnimIds[state[1]];
            obj->anim = x03_actorAnimsB[ANIM(obj)];
            {
                u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
                obj->boxHalfW = *bounds++;
                obj->boxW = *bounds++;
                obj->boxHalfH = *bounds++;
                obj->boxH = *bounds;
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2 = 0;
        }
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->rot = 0;
                } else {
                    turn = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (turn) {
                        if (turn < 128) {
                            obj->rot--;
                        } else {
                            obj->rot++;
                        }
                        obj->rot = *(u8 *)&obj->rot;
                    }
                }
            }
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        obj->y.h.i++;
        {
            u8 turn;

            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (ANIM(obj) >= 12) {
                    obj->rot = 0;
                } else {
                    turn = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (turn) {
                        if (turn < 128) {
                            obj->rot--;
                        } else {
                            obj->rot++;
                        }
                        obj->rot = *(u8 *)&obj->rot;
                    }
                }
            }
        }
        break;
    case 3:
        g_PlayerSubstate2 = 2;
        g_PlayerActionId = 3;
        obj->substate2++;
        STORE_ANIM(obj, 10);
        obj->anim = x03_actorAnimF;
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 4:
        break;
    }
}

/* Launch a spinning sprite, then accelerate it downward. */
void x03_LaunchSpinningSpriteAccelDownward(Obj *obj) {
    /* Read the spin phase before writing movement and rotation fields. */
    volatile Obj *init = obj;
    u8 state;

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        {
            /* Keep phase, facing and animation index in a0/v0/v1 to match JP store scheduling. */
            register u8 st __asm__("a0");
            register u16 facing __asm__("v0");
            register s32 anim __asm__("v1");
            st = init->substate2;
            init->fixedDepth = 1;
            init->depth = 4;
            init->velY = -1024;
            init->moveTable = g_MoveTableBounceC;
            STORE_ANIM(obj, 10);
            facing = *(volatile u16 *)&obj->dirFlags;
            anim = 2;
            init->active = anim;
            init->drawMode = anim;
            anim = ANIM(obj);
            obj->rot = 0;
            obj->rotY = 0;
            obj->rotX = 0;
            st++;
            facing &= 1;
            anim <<= 2;
            obj->dirFlags = facing;
            obj->substate2 = st;
            obj->anim = x03_actorAnimF;
            {
                anim += (s32)x03_variantHitboxes;
                obj->boxHalfW = *(u8 *)anim;
                anim++;
                obj->boxW = *(u8 *)anim;
                anim++;
                obj->boxHalfH = *(u8 *)anim;
                obj->boxH = ((u8 *)anim)[1];
                Anim_ReloadCountdown(obj);
            }
        }
        break;
#else
        state = 2;
        init->active = state;
        init->drawMode = state;
        state = init->substate2;
        init->fixedDepth = 1;
        init->depth = 4;
        init->velY = -1024;
        init->moveTable = g_MoveTableBounceC;
        init->rot = 0;
        init->rotY = 0;
        init->rotX = 0;
        init->substate2 = state + 1;
        obj->dirFlags &= 1;
        if (obj->subtype == 3) {
            ANIM(obj) = 4;
        } else {
            ANIM(obj) = 10;
        }
        obj->anim = x03_actorAnimsB[ANIM(obj)];
#endif
        {
            u8 *bounds = x03_variantHitboxes + ANIM(obj) * 4;
            obj->boxHalfW = *bounds++;
            obj->boxW = *bounds++;
            obj->boxHalfH = *bounds++;
            obj->boxH = *bounds;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        if ((obj->velY += 64) > 1024) {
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

extern u16 x03_randTimerTableA[];
extern void (*x03_subtypeHandlersB[])(Obj *);
void x03_InitSpriteAdjustTiltDrops(Obj *obj);
void x03_StartDelayEntryShortAnim(Obj *obj);

/* Dispatch patrol and impact states, then remove the object or delay its respawn. */
void x03_DispatchPatrolImpactStatesRemove(Obj *obj) {
    s16 *state = (s16 *)((u8 *)obj + 0xB4);

    switch (obj->state) {
    case 0:
        if (!obj->substate) {
            state[2] = obj->xRef->h.i;
            state[3] = obj->y.h.i;
            state[4] = obj->xRef2->h.i;
            obj->tpage = 11;
            obj->substate++;
            obj->model = sp_ExtraSpriteModels[0];
        } else {
            state[0] = 0;
            state[1] = 0;
            obj->depth = -9;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->hitFlag = 0;
            obj->health = 3;
            obj->displayHealth = 0;
            obj->onFlaggedCell = 0;
            obj->contactState = 0;
            obj->substate = 0;
            obj->anim = 0;
            obj->state++;
        }
        break;
    case 1:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        if (!(obj->onFlaggedCell | obj->contactState)) {
            switch (obj->substate) {
            case 0:
                x03_subtypeHandlersB[obj->subtype](obj);
                break;
            case 1:
                switch (obj->substate2) {
                case 0:
                    x03_InitSpriteAdjustTiltDrops(obj);
                    break;
                case 1:
                    x03_StartDelayEntryShortAnim(obj);
                    break;
                case 2:
                    x03_AltWalkingWaitingTurningObstacle(obj);
                    break;
                case 3:
                    x03_AltTimedMoveTurnsAdvance(obj);
                    break;
                case 4:
                    x03_HoldVariantSpecificAnimRand(obj);
                    break;
                }
                break;
            }
        } else if (obj->contactState) {
            if (!obj->pad9F[0]) {
                obj->lastAnimIndex = obj->xRef->h.i;
                obj->pad9F[0] = 15;
            } else {
                s32 jitter = Rand() & 3;
                s32 base = obj->lastAnimIndex - 2;

                obj->xRef->h.i = base + jitter;
                if (--obj->pad9F[0] == 0) {
                    obj->contactState = 0;
                    obj->xRef->h.i = obj->lastAnimIndex;
                }
            }
        } else if (!obj->displayHealth) {
            obj->originX = obj->xRef->h.i;
            obj->displayHealth = 20;
        } else {
            s32 jitter = Rand() & 3;
            s32 base = obj->originX - 2;

            obj->xRef->h.i = base + jitter;
            if (ANIM(obj) != 30 && !state[1]) {
                if (obj->limitY) {
                    obj->originX--;
                } else {
                    obj->originX++;
                }
                if (x03_Probe24UnitsAheadWall(obj, obj->limitY)) {
                    if (obj->limitY) {
                        obj->originX++;
                    } else {
                        obj->originX--;
                    }
                }
                obj->y.h.i += 2;
                {
                    u8 turn;

                    if (obj->hitFlag == 1) {
                        obj->hitFlag = 0;
                    } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                        if (ANIM(obj) >= 12) {
                            obj->rot = 0;
                        } else {
                            turn = (u16)sp_GroundSlope * 4 + obj->rot;
                            if (turn) {
                                if (turn < 128) {
                                    obj->rot--;
                                } else {
                                    obj->rot++;
                                }
                                obj->rot = *(u8 *)&obj->rot;
                            }
                        }
                    }
                }
            }
            if (--obj->displayHealth == 0) {
                obj->onFlaggedCell = 0;
                if (ANIM(obj) == 30 || state[1]) {
                    obj->xRef->h.i = obj->originX;
                }
            }
        }
        obj->wallFlags = 0;
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x03_JumpSlideStopOnLanding(obj);
            if (!obj->inView) {
                Obj_CullOffscreen(obj);
            }
            break;
        case 1:
            x03_AdvanceTimedAnimSeqUpdate(obj);
            break;
        case 2:
            x03_LaunchSpinningSpriteAccelDownward(obj);
            if (!obj->inView) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        if (obj->subtype >= 2) {
            (*(s16 *)obj->parent)--;
            Actor_FreeEnemy(obj);
        } else {
            obj->depth = -9;
            obj->timer = x03_randTimerTableA[Rand() & 7] + 300;
            obj->fixedDepth = 0;
            obj->xRef->h.i = state[2];
            obj->y.h.i = state[3];
            obj->xRef2->h.i = state[4];
            obj->state++;
        }
        break;
    case 4:
        if (obj->timer) {
            obj->timer--;
        } else if (!((sp_FrameCount + sp_LoopIdx) & 63) && !Obj_IsVisible(obj)) {
            obj->active = 1;
            obj->state = 0;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

/* Start the spinning object and accelerate downward as it moves. */
void x03_StartSpinningObjAccelDownward(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 11;
        obj->drawMode = 2;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->model = sp_ExtraSpriteModels[0];
        ANIM(obj) = 5;
        obj->anim = x03_actorAnimsB[5];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0:
                obj->fixedDepth = 1;
                obj->depth = 4;
                obj->velY = -1024;
                obj->moveTable = g_MoveTableBounceC;
                ANIM(obj) = 5;
                obj->substate++;
                obj->anim = x03_actorAnimsB[5];
                Anim_ReloadCountdown(obj);
                break;
            case 1:
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
                obj->velY += 64;
                if (obj->velY > 1024) {
                    obj->velY = 1024;
                }
                obj->y.w += obj->velY << 8;
                break;
            }
            if (obj->dirFlags & 1) {
                obj->rot = (obj->rot + 20) & 255;
            } else {
                obj->rot = (obj->rot - 20) & 255;
            }
        } else {
            obj->state = 3;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

#undef STORE_ANIM
#undef ANIM

extern SAnimSet x03_animSets[];

/* Select the animation and starting frame for the object subtype. */
void x03_SelectAnimStartingFrameObj(Obj *obj, s16 anim, s16 frame) {
    obj->anim = x03_animSets[obj->subtype].anims[anim];
    Anim_Step(obj, frame);
}

extern u8 g_X03ActorArrivalCount;

/* Move the sprite into position and advance the paired-object event on contact. */
void x03_MoveSpritePosAdvancePaired(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u8 subtype = obj->subtype;
        u8 state;

        obj->dirFlags = 1;
        obj->anim = x03_animSets[subtype].anims[1];
        Anim_ReloadCountdown(obj);
        obj->velX2 = -512;
        state = obj->substate2;
        obj->velY2 = 2048;
        obj->substate2 = state + 1;
        /* Fall through. */
    }
    case 1:
        if (g_X03ActorArrivalCount == 0) {
            break;
        }
        obj->anim = x03_animSets[obj->subtype].anims[1];
        Anim_ReloadCountdown(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        position = obj->xRef;
        if (position->h.i < 500) {
            position->h.i = 500;
        }
        obj->y.w += obj->velY2 * 256;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->xRef->h.i <= 500) {
            progress = &g_X03ActorArrivalCount;
            obj->dirFlags = 0;
            (*progress)++;
        advance:
            obj->substate2++;
        }
        break;
    }
    case 3:
        if (g_X03ActorArrivalCount == 4) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Animate and move the second sprite into position for the paired-object event. */
void x03_AnimMoveSecondSpritePos(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u8 subtype = obj->subtype;
        u8 state;

        obj->dirFlags = 1;
        obj->anim = x03_animSets[subtype].anims[1];
        Anim_ReloadCountdown(obj);
        obj->velX2 = -512;
        state = obj->substate2;
        obj->velY2 = 2048;
        obj->substate2 = state + 1;
        /* Fall through. */
    }
    case 1:
        Anim_Tick(obj);
        if (g_X03ActorArrivalCount == 0) {
            break;
        }
        obj->anim = x03_animSets[obj->subtype].anims[1];
        Anim_ReloadCountdown(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        position = obj->xRef;
        if (position->h.i < 536) {
            position->h.i = 536;
        }
        obj->y.w += obj->velY2 * 256;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->xRef->h.i <= 536) {
            progress = &g_X03ActorArrivalCount;
            (*progress)++;
        advance:
            obj->substate2++;
        }
        break;
    }
    case 3:
        if (g_X03ActorArrivalCount == 4) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    }
}


/* Animate the object as it descends and rebounds on contact. */
void x03_AnimObjDescendsReboundOn(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u8 subtype = obj->subtype;
        u8 state;

        obj->dirFlags = 1;
        obj->anim = x03_animSets[subtype].anims[1];
        Anim_ReloadCountdown(obj);
        obj->velX2 = -0x300;
        state = obj->substate2;
        obj->velY2 = 0x300;
        obj->substate2 = state + 1;
        break;
    }
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->substate2;

            obj->velX2 = -0x80;
            obj->velY2 = 0;
            obj->substate2 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        speed = obj->velY2;
        position = obj->xRef;
        bottom = obj->y.h.i;
        obj->velY2 = speed + 0x40;
        if (Coll_ProbeSideA((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->velX2 = -0x300;
            obj->velY2 = 0x400;
            obj->substate2 = 1;
        }
        break;
    }
    }
}

/* Animate the rebound variant with a faster horizontal drift. */
void x03_AnimReboundVariantFasterHoriz(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u8 subtype = obj->subtype;
        u8 state;

        obj->dirFlags = 1;
        obj->anim = x03_animSets[subtype].anims[1];
        Anim_ReloadCountdown(obj);
        obj->velX2 = -0x300;
        state = obj->substate2;
        obj->velY2 = 0x300;
        obj->substate2 = state + 1;
        break;
    }
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->substate2;

            obj->velX2 = -0x100;
            obj->velY2 = 0;
            obj->substate2 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        speed = obj->velY2;
        position = obj->xRef;
        bottom = obj->y.h.i;
        obj->velY2 = speed + 0x40;
        if (Coll_ProbeSideA((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->velX2 = -0x300;
            obj->velY2 = 0x400;
            obj->substate2 = 1;
        }
        break;
    }
    }
}

void x03_MoveSpritePosAdvancePaired(Obj *);
void x03_AnimObjDescendsReboundOn(Obj *);

/* Select the update for the current substate. */
void x03_SelectUpdateSubstate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x03_MoveSpritePosAdvancePaired(obj);
        break;
    case 1:
        Anim_Tick(obj);
        break;
    case 2:
        x03_AnimObjDescendsReboundOn(obj);
        break;
    }
}

void x03_AnimMoveSecondSpritePos(Obj *);
void x03_AnimReboundVariantFasterHoriz(Obj *);

/* Select the update for the current substate. */
void x03_SelectUpdateSubstate2(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x03_AnimMoveSecondSpritePos(obj);
        break;
    case 1:
        Anim_Tick(obj);
        break;
    case 2:
        x03_AnimReboundVariantFasterHoriz(obj);
        break;
    }
}
