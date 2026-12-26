#include "common.h"

extern void *x03_actorAnimsC[];

/* The animation index spans the two bytes at unkAC and unkAD. */
#define ANIMATION(obj) (*(s16 *)((u8 *)(obj) + 0xAC))

extern u8 x03_randChanceTableC[];
extern u16 x03_randTimerTableD[];

#ifdef VERSION_JP
#define JP_PROBE_AHEAD(obj, hit) \
    do { \
        u8 _flags = (obj)->wallFlags; \
        if ((_flags & 2) && (obj)->dirFlags == (_flags & 1)) { \
            (hit) = 1; \
        } else { \
            s16 _facing = (obj)->dirFlags; \
            s32 _step = (_facing & 1) ? -16 : 16; \
            (hit) = Coll_ProbeCeiling((u8 *)(obj), (obj)->xRef->h.i + _step, (obj)->y.h.i, _facing) != 0; \
        } \
    } while (0)
#else
s32 x03_TestFacingProbeAheadHeight(Obj *obj);
#endif

/* Patrol between limits, turn on contact and alternate between attack choices. */
void x03_Patrol(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX2 = obj->dirFlags << 2;
        obj->substate2++;
        obj->timer = x03_randTimerTableD[Rand() & 7];
        ANIMATION(obj) = 1;
        obj->anim = x03_actorAnimsC[1];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->dirFlags) {
            obj->x.h.i--;
        } else {
            obj->x.h.i++;
        }
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            ANIMATION(obj) = 4;
            obj->substate2++;
            obj->anim = x03_actorAnimsC[4];
            Anim_ReloadCountdown(obj);
        } else {
            s32 outside;
#ifdef VERSION_JP
            {
                s32 hit;
                JP_PROBE_AHEAD(obj, hit);
                if (hit) {
                    goto turnAfterPause;
                }
            }
#else
            if (x03_TestFacingProbeAheadHeight(obj)) {
                goto turnAfterPause;
            }
#endif
            if (obj->dirFlags & 1) {
                if (obj->x.h.i < (s16)obj->workA) {
                    outside = 1;
                    goto checkPauseBounds;
                }
#ifndef VERSION_JP
            } else if (obj->y.h.i < -1130) {
                if (obj->x.h.i > obj->workB - 20) {
                    outside = 1;
                    goto checkPauseBounds;
                }
#endif
            } else if (obj->x.h.i > obj->workB) {
                outside = 1;
                goto checkPauseBounds;
            }
            outside = 0;
        checkPauseBounds:
            if (outside) {
            turnAfterPause:
                obj->actionFlag = obj->substate2;
                obj->slopeAngle = 1;
                obj->substate2 = 4;
                obj->substate3 = 0;
            }
        }
        break;
    case 2:
        if (obj->dirFlags) {
            obj->x.w -= 0x8000;
        } else {
            obj->x.w += 0x8000;
        }
        {
#ifdef VERSION_JP
            u8 _flags = obj->wallFlags;
#endif
            obj->eventFlag += 2;
            obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
            {
                s32 outside;
#ifdef VERSION_JP
                {
                    s32 hit;
                    if ((_flags & 2) && obj->dirFlags == (_flags & 1)) {
                        hit = 1;
                    } else {
                        s16 _facing = obj->dirFlags;
                        s32 _step = (_facing & 1) ? -16 : 16;
                        hit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + _step, obj->y.h.i, _facing) != 0;
                    }
                    if (hit) {
                        goto turnAfterWalk;
                    }
                }
#else
                if (x03_TestFacingProbeAheadHeight(obj)) {
                    goto turnAfterWalk;
                }
#endif
                if (obj->dirFlags & 1) {
                    if (obj->x.h.i < (s16)obj->workA) {
                        outside = 1;
                        goto checkWalkBounds;
                    }
#ifndef VERSION_JP
                } else if (obj->y.h.i < -1130) {
                    if (obj->x.h.i > obj->workB - 20) {
                        outside = 1;
                        goto checkWalkBounds;
                    }
#endif
                } else if (obj->x.h.i > obj->workB) {
                    outside = 1;
                    goto checkWalkBounds;
                }
                outside = 0;
            checkWalkBounds:
                if (outside) {
                turnAfterWalk:
                    obj->actionFlag = obj->substate2;
                    obj->slopeAngle = 4;
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                    break;
                }
            }
        }
        if (obj->timer) {
            obj->timer--;
        }
        if (Anim_Tick(obj) && !obj->timer) {
            obj->timer = 60;
            obj->substate2++;
            obj->ceilingHitSide = (obj->ceilingHitSide + 1) & 1;
        }
        break;
    case 3:
        if (obj->dirFlags) {
            obj->x.w -= 0x8000;
        } else {
            obj->x.w += 0x8000;
        }
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        if (Anim_Tick(obj)) {
            if (*(s8 *)&obj->ceilingHitSide) {
                if ((Rand() & 3) == 1) {
                    obj->substate++;
                    obj->substate2 = 0;
                    break;
                }
            } else if (x03_randChanceTableC[Rand() & 7] == 1) {
                obj->substate = 3;
                obj->substate2 = 0;
                obj->velX = 128;
                break;
            }
            if (!obj->timer) {
                obj->substate2 = 0;
                break;
            }
        }
        {
            s32 outside;
#ifdef VERSION_JP
            {
                s32 hit;
                JP_PROBE_AHEAD(obj, hit);
                if (hit) {
                    goto turnAfterArc;
                }
            }
#else
            if (x03_TestFacingProbeAheadHeight(obj)) {
                goto turnAfterArc;
            }
#endif
            if (obj->dirFlags & 1) {
                if (obj->x.h.i < (s16)obj->workA) {
                    outside = 1;
                    goto checkArcBounds;
                }
#ifndef VERSION_JP
            } else if (obj->y.h.i < -1130) {
                if (obj->x.h.i > obj->workB - 20) {
                    outside = 1;
                    goto checkArcBounds;
                }
#endif
            } else if (obj->x.h.i > obj->workB) {
                outside = 1;
                goto checkArcBounds;
            }
            outside = 0;
        checkArcBounds:
            if (outside) {
            turnAfterArc:
                obj->actionFlag = obj->substate2;
                obj->slopeAngle = 4;
                obj->substate2 = 4;
                obj->substate3 = 0;
            } else if (obj->timer) {
                obj->timer--;
            }
        }
        break;
    case 4:
        switch (obj->substate3) {
        case 0:
            obj->substate3++;
            ANIMATION(obj) = 6;
            obj->anim = x03_actorAnimsC[6];
            Anim_ReloadCountdown(obj);
            break;
        case 1:
            if (Anim_Tick(obj)) {
                u8 phase;
                u16 animation;

                obj->dirFlags = 1 - obj->dirFlags;
                phase = obj->actionFlag;
                animation = obj->slopeAngle;
                obj->velX2 = obj->dirFlags << 2;
                ANIMATION(obj) = animation;
                obj->substate2 = phase;
                obj->anim = x03_actorAnimsC[(s16)animation];
                Anim_ReloadCountdown(obj);
            }
            break;
        }
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        break;
    }
}

s32 x03_TestVertProbesHorizMove(Obj *obj);

/* Turn toward the player, then accelerate diagonally until blocked or timed out. */
void x03_TurnTowardPlayerAccelDiagonally(Obj *obj) {
    s32 direction;
    s32 angle;
    s16 dx, dy;
    s16 facing;

    switch (obj->substate2) {
    case 0:
        obj->velX2 = obj->dirFlags << 2;
        facing = Obj_IsRightOfCamera(obj);
        if (obj->dirFlags == facing) {
            obj->substate2 = 2;
            ANIMATION(obj) = 3;
        } else {
            ANIMATION(obj) = 6;
            obj->substate2++;
        }
        obj->anim = x03_actorAnimsC[ANIMATION(obj)];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        if (Anim_Tick(obj)) {
            ANIMATION(obj) = 3;
            obj->substate2++;
            obj->dirFlags = 1 - obj->dirFlags;
            obj->velX2 = obj->dirFlags << 2;
            obj->anim = x03_actorAnimsC[3];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 3:
        if ((u16)(sp_CameraY - obj->y.h.i + 96) < 192) {
            direction = 0;
        } else if (sp_CameraY > obj->y.h.i) {
            direction = 6;
        } else {
            direction = 2;
        }
        if (direction) {
            obj->timer = 100;
            obj->velX = 0;
            obj->substate2++;
            if (direction & 4) {
                ANIMATION(obj) = 2;
                if (obj->dirFlags) {
                    obj->velX2 = 5;
                } else {
                    obj->velX2 = 7;
                }
            } else {
                ANIMATION(obj) = 0;
                if (obj->dirFlags) {
                    obj->velX2 = 3;
                } else {
                    obj->velX2 = 1;
                }
            }
            obj->anim = x03_actorAnimsC[ANIMATION(obj)];
            Anim_ReloadCountdown(obj);
        } else {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    case 4:
        Anim_Tick(obj);
        angle = (u8)(obj->velX2 * 32);
        dx = (obj->velX * g_CosTable256[angle]) >> 12;
        dy = (obj->velX * g_SinTable[angle]) >> 12;
        obj->x.w += dx * 256;
        obj->y.w += dy * 256;
        if (x03_TestVertProbesHorizMove(obj)) {
            obj->timer = 0;
        }
        obj->velX += 32;
        if (obj->velX > 384) {
            obj->velX = 384;
        }
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

extern u8 x03_speedAnimIds[], x03_randVelYTableA[], x03_randVelYTableB[];

/* Rotate toward a random heading and back, spawning children at two rates. */
void x03_RotTowardRandHeadingBack(Obj *obj) {
    s16 delta;

    switch (obj->substate2) {
    case 0:
        if (obj->dirFlags) {
            obj->velY2 = x03_randVelYTableB[Rand() & 15];
        } else {
            obj->velY2 = x03_randVelYTableA[Rand() & 15];
        }
        obj->velX2 = obj->dirFlags << 2;
        delta = ((u16)obj->velY2 - (u16)obj->velX2) & 7;
        if (delta) {
            if ((u32)delta < 4) {
                obj->velY = 1;
            } else {
                obj->velY = -1;
            }
        } else {
            obj->velY = 0;
        }
        obj->timer = 30;
        obj->timer2 = 5;
        ANIMATION(obj) = 15;
        obj->substate2++;
        obj->anim = x03_actorAnimsC[15];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
    case 4:
        if (--obj->timer2 == -1) {
            obj->timer2 = 5;
            {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 2;
                    child->type = OBJ_ENEMY_X03_ANGULAR_FOLLOWER;
                    child->subtype = 0;
                    child->rot = (obj->velX2 * 32) & 0xF0;
                    if (obj->dirFlags) {
                        child->x.h.i = obj->x.h.i - 14;
                    } else {
                        child->x.h.i = obj->x.h.i + 14;
                    }
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->parent = obj;
                }
            }
        }
        if (--obj->timer == -1) {
            obj->timer = 30;
            if (obj->velX2 == obj->velY2) {
                if (obj->substate2 == 4) {
                    obj->timer = 10;
                    obj->substate2 = 5;
                } else {
                    obj->timer2 = 2;
                    obj->timer = 120;
                    ANIMATION(obj) = x03_speedAnimIds[obj->velX2];
                    obj->substate2++;
                }
            } else {
                obj->velX2 = (obj->velX2 + obj->velY) & 7;
                ANIMATION(obj) = x03_speedAnimIds[obj->velX2];
            }
            obj->anim = x03_actorAnimsC[ANIMATION(obj)];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        if (--obj->timer2 == -1) {
            obj->timer2 = 2;
            {
                /* Keep the second subtype live across allocation. */
                register s32 subtype asm("s1") = 1;
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 2;
                    child->type = OBJ_ENEMY_X03_ANGULAR_FOLLOWER;
                    child->subtype = subtype;
                    child->rot = (obj->velX2 * 32) & 0xF0;
                    if (obj->dirFlags) {
                        child->x.h.i = obj->x.h.i - 14;
                    } else {
                        child->x.h.i = obj->x.h.i + 14;
                    }
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->parent = obj;
                }
            }
        }
        if (--obj->timer == -1) {
            obj->timer = 30;
            obj->timer2 = 5;
            obj->substate2++;
        }
        break;
    case 3:
        obj->substate2++;
        obj->velY2 = obj->dirFlags << 2;
        if (obj->velY) {
            if (obj->velY < 0) {
                obj->velY = 1;
            } else {
                obj->velY = -1;
            }
        }
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
    Anim_Tick(obj);
    obj->eventFlag += 2;
    obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
    obj->velX -= 8;
    if (obj->velX < 64) {
        obj->velX = 64;
    }
    if (obj->dirFlags) {
        obj->x.w -= obj->velX * 256;
    } else {
        obj->x.w += obj->velX * 256;
    }
}

/* Follow a jump arc, rise from the landing point and hover before resuming. */
void x03_FollowJumpArcRiseLanding(Obj *obj) {
    /* Keep the phase in v1 so it is incremented before the facing is reversed. */
    register u8 phase asm("v1");
    u16 facing;

    switch (obj->substate2) {
    case 0:
        phase = obj->substate2;
        facing = obj->limitY;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceD;
        obj->groundState = 1;
        ANIMATION(obj) = 7;
        obj->rot = 0;
        phase++;
        obj->dirFlags = 1 - facing;
        obj->substate2 = phase;
        obj->anim = x03_actorAnimsC[7];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        {
            s32 step;

            Anim_Tick(obj);
            Obj_MoveXByTable(obj, obj->limitY);
#ifdef VERSION_JP
            step = (obj->limitY & 1) ? -16 : 16;
#else
            step = (obj->limitY & 1) ? -14 : 14;
#endif
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i, obj->limitY);
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        if (obj->velY > 0 || Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->velY = 0;
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 2:
        {
            s32 step;

            Anim_Tick(obj);
            Obj_MoveXByTable(obj, obj->limitY);
#ifdef VERSION_JP
            step = (obj->limitY & 1) ? -16 : 16;
#else
            step = (obj->limitY & 1) ? -14 : 14;
#endif
            Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i, obj->limitY);
            obj->velY += 64;
            obj->y.w += obj->velY * 256;
        }
        {
            s32 onGround;
            {
                if (obj->hitFlag == 1) {
                    obj->hitFlag = 0;
                    onGround = 1;
                    goto landingChecked;
                }
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                    obj->hitFlag = 0;
                    onGround = 1;
                    goto landingChecked;
                }
                onGround = 0;
            }
        landingChecked:
            if (onGround || obj->velY > 1408) {
                obj->groundState = 0;
                obj->substate2++;
#ifndef VERSION_JP
                Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
            }
        }
        break;
    case 3:
        obj->timer = 64;
        ANIMATION(obj) = 8;
        obj->substate2++;
        obj->anim = x03_actorAnimsC[8];
        Anim_ReloadCountdown(obj);
        break;
    case 4:
        Anim_Tick(obj);
        obj->y.w -= 0x8000;
        if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16)) ||
            --obj->timer == -1) {
            obj->timer = 300;
            obj->substate2++;
        }
        break;
    case 5:
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            ANIMATION(obj) = 9;
            obj->substate2++;
            obj->anim = x03_actorAnimsC[9];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 6:
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->active = 1;
            obj->state = 1;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

/* Reverse vertical motion, then hover while tracking the player's facing. */
void x03_RevVertMotionHoverTracking(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        Event_SetFlagAndSpawnMarker(1, 6);
        obj->depth = -7;
        obj->velY = 768;
        obj->moveTable = g_MoveTableBounceI;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        ANIMATION(obj) = 10;
        obj->substate2++;
        obj->anim = x03_actorAnimsC[10];
        Anim_ReloadCountdown(obj);
        Obj_MoveXByTable(obj, obj->limitY);
        break;
    case 1:
        obj->substate2++;
        obj->velY -= 32;
        obj->y.w += obj->velY * 256;
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        Obj_MoveXByTable(obj, obj->limitY);
        break;
    case 2:
        obj->substate2++;
        g_Player.substate2 = 2;
        g_PlayerActionId = 3;
        g_Player.groundState = 0;
        /* fall through */
    case 3:
        obj->velY -= 32;
        if (obj->velY < 0) {
            obj->substate2++;
        }
        obj->y.w += obj->velY * 256;
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        Anim_Tick(obj);
        obj->dirFlags = g_Player.dirFlags & 1;
        Obj_MoveXByFacingTable(obj);
#ifdef VERSION_JP
        {
            u8 flags = obj->wallFlags;
            if (!((flags & 2) && obj->dirFlags == (flags & 1))) {
                s16 facing = obj->dirFlags;
                s32 step = (facing & 1) ? -16 : 16;
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i, facing);
            }
        }
#else
        x03_TestFacingProbeAheadHeight(obj);
#endif
        break;
    case 4:
        obj->velY -= 32;
        if (obj->velY < -768) {
            obj->velY = -768;
            obj->substate2++;
        }
        obj->y.w += obj->velY * 256;
        Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 32));
        Anim_Tick(obj);
        obj->dirFlags = g_Player.dirFlags & 1;
        Obj_MoveXByFacingTable(obj);
#ifdef VERSION_JP
        {
            u8 flags = obj->wallFlags;
            if (!((flags & 2) && obj->dirFlags == (flags & 1))) {
                s16 facing = obj->dirFlags;
                s32 step = (facing & 1) ? -16 : 16;
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i, facing);
            }
        }
#else
        x03_TestFacingProbeAheadHeight(obj);
#endif
        break;
    case 5:
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        Anim_Tick(obj);
        obj->dirFlags = g_Player.dirFlags & 1;
        Obj_MoveXByFacingTable(obj);
#ifdef VERSION_JP
        {
            u8 flags = obj->wallFlags;
            if (!((flags & 2) && obj->dirFlags == (flags & 1))) {
                s16 facing = obj->dirFlags;
                s32 step = (facing & 1) ? -16 : 16;
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i, facing);
            }
        }
#else
        x03_TestFacingProbeAheadHeight(obj);
#endif
        break;
    case 6:
        obj->dirFlags = g_Player.dirFlags & 1;
        ANIMATION(obj) = 11;
        obj->substate2++;
        obj->anim = x03_actorAnimsC[11];
        Anim_ReloadCountdown(obj);
        break;
    case 7:
        break;
    }
}

#undef ANIMATION

/* Start the falling animation and update the player mode on the second step. */
void x03_StartFallingAnimUpdatePlayer(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        Event_SetFlagAndSpawnMarker(1, 6);
        obj->depth = -7;
        obj->onFlaggedCell = 0;
        obj->rot = 0;
        obj->velY = 0;
        *(s16 *)&obj->actionId = 29;
        obj->substate2++;
        obj->anim = x03_actorAnimsC[29];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->substate2++;
        obj->velY += 32;
        if (obj->velY > 768) obj->velY = 768;
        obj->y.w += obj->velY << 8;
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        break;
    case 2:
        obj->substate2++;
        g_Player.substate2 = 2;
        g_PlayerActionId = 3;
        /* fall through */
    case 3:
        obj->velY += 32;
        if (obj->velY > 768) obj->velY = 768;
        obj->y.w += obj->velY << 8;
        if (obj->hitFlag == 1 || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
        }
        break;
    case 4:
        obj->substate2++;
        break;
    case 5:
        break;
    }
}

/* Start the subtype animation, then accelerate and spin by facing direction. */
void x03_StartSubtypeAnimAccelSpin(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->rot = 0;
        obj->dirFlags = obj->limitY & 1;
        if (obj->substate == 0) {
            obj->velY = 0;
        } else {
            obj->velY = -1024;
        }
        obj->moveTable = g_MoveTableBounceC;
        obj->substate2++;
        if (obj->subtype == 0) {
            *(s16 *)&obj->actionId = 28;
        } else {
            *(s16 *)&obj->actionId = 11;
        }
        obj->anim = x03_actorAnimsC[*(s16 *)&obj->actionId];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->substate == 2) Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 32;
        if (obj->velY > 1024) obj->velY = 1024;
        obj->y.w += obj->velY << 8;
        break;
    }
    if (obj->dirFlags & 1) {
        obj->rot = (obj->rot + 20) & 0xFF;
    } else {
        obj->rot = (obj->rot - 20) & 0xFF;
    }
}

void x03_StartRandDelayNearCam(Obj *);
void x03_RunTimedAnimSelectNext(Obj *);
void x03_PatrolVertOscSpawnEffect(Obj *);
void x03_StartTimedAnimOscAdvance(Obj *);

typedef struct {
    s16 delay;
    s16 left;
    s16 right;
    s16 x, y, z;
} PatrolHome;

/* Dispatch both patrol variants and restore the spawn position after a delay. */
void x03_DispatchPatrolVariantsRestoreSpawn(Obj *obj) {
    s32 model;
    s32 phase;
    PatrolHome *home = (PatrolHome *)((u8 *)obj + 0xB4);

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->active = 2;
            obj->velX = 0;
            obj->velY = 0;
            obj->ceilingHitSide = 0;
            obj->velX2 = 0;
            obj->eventFlag = 0;
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 8;
            obj->boxH = 16;
            model = sp_ExtraSpriteModels[0];
            obj->tpage = 1;
            obj->renderFlags = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->depth = -9;
            obj->rot = 0;
            obj->anim = 0;
            obj->model = model;
            obj->substate++;
            home->delay = 0;
            home->x = obj->x.h.i;
            home->y = obj->y.h.i;
            home->z = obj->z.h.i;
            home->left = 1523;
#ifdef VERSION_JP
            home->right = 2575;
#else
            home->right = 2550;
#endif
            break;
        case 1:
            if (!g_EventLocked) {
                x03_StartRandDelayNearCam(obj);
            }
            break;
        }
        break;
    case 1:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        if (!obj->contactState) {
            switch (obj->subtype) {
            case 0:
                switch (obj->substate) {
                case 0:
                    x03_RunTimedAnimSelectNext(obj);
                    break;
                case 1:
                    x03_PatrolVertOscSpawnEffect(obj);
                    break;
                }
                break;
            case 1:
                switch (obj->substate) {
                case 0:
                    x03_StartTimedAnimOscAdvance(obj);
                    break;
                case 1:
                    x03_Patrol(obj);
                    break;
                case 2:
                    x03_TurnTowardPlayerAccelDiagonally(obj);
                    break;
                case 3:
                    x03_RotTowardRandHeadingBack(obj);
                    break;
                }
                break;
            }
            if (((sp_FrameCount + sp_LoopIdx) & 15) == 0) {
                Obj_CullOffscreen(obj);
            }
        } else if (!obj->pad9F[0]) {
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
        obj->wallFlags = 0;
        break;
    case 2:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        switch (obj->subtype) {
        /* Both subtypes share the spin path for phase 2. Subtype 0
         * also spins immediately when its phase is zero. */
        case 0:
            phase = obj->substate;
            if (phase != 1) {
                if (phase >= 2) {
                    goto checkSpin;
                }
                if (!phase) {
                    goto spin;
                }
                break;
            }
            x03_StartFallingAnimUpdatePlayer(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 1:
            phase = obj->substate;
            if (phase == 1) {
                goto rise;
            }
            if (phase < 2) {
                if (!phase) {
                    goto jump;
                }
                break;
            }
        checkSpin:
            if (phase == 2) {
                goto spin;
            }
            break;
        jump:
            x03_FollowJumpArcRiseLanding(obj);
            Obj_DispatchIfVisible(obj);
            break;
        rise:
            x03_RevVertMotionHoverTracking(obj);
            Obj_DispatchIfVisible(obj);
            break;
        spin:
            x03_StartSubtypeAnimAccelSpin(obj);
            if (!Obj_DispatchIfVisible(obj)) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        obj->timer = 600;
        obj->fixedDepth = 0;
        obj->depth = -9;
        obj->rot = 0;
        obj->state++;
        break;
    case 4:
        if (--obj->timer == -1) {
            home->delay = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->eventFlag = 0;
            obj->x.h.i = home->x;
            obj->y.h.i = home->y;
            obj->z.h.i = home->z;
            obj->state = 0;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    }
}

extern s8 x03_rotOffsetsA[], x03_rotOffsetsB[];

/* Move a sprite relative to its parent using angular offsets and a subtype speed. */
void x03_MoveSpriteRelParentAngular(Obj *obj) {
    Obj *parent;
    s8 *offset;
    s32 x, y, dx, dy;
    u8 subtype;
    s32 mode = obj->state;
    u8 state;

    switch (mode) {
    case 0:
        obj->boxW = 16;
        obj->boxH = 16;
        state = obj->state;
        mode = 8;
        obj->boxHalfW = mode;
        obj->boxHalfH = mode;
        obj->dirFlags = 1;
        obj->tpage = 1;
        subtype = obj->subtype;
        obj->state = state + 1;
        obj->model = sp_ExtraSpriteModels[0];
        obj->depth = -10;
        obj->renderFlags = 0x80;
        obj->drawMode = 0;
        obj->originX = 0;
        obj->originY = 0;
        if (subtype == 0) {
            obj->velX = 128;
            *(s16 *)&obj->actionId = 25;
        } else {
            obj->active = 1;
            obj->velX = 1152;
            *(s16 *)&obj->actionId = 18;
        }
        obj->anim = x03_actorAnimsC[*(s16 *)&obj->actionId];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        parent = obj->parent;
        if (parent->dirFlags) {
            offset = &x03_rotOffsetsB[(obj->rot >> 4) & 14];
        } else {
            offset = &x03_rotOffsetsA[(obj->rot >> 4) & 14];
        }
        dx = (obj->velX * g_CosTable256[obj->rot & 0xF0]) >> 4;
        dy = (obj->velX * g_SinTable[obj->rot & 0xF0]) >> 4;
        x = offset[0] << 16;
        y = offset[1] << 16;
        obj->originX += dx;
        obj->originY += dy;
        obj->x.w = parent->x.w + obj->originX + x;
        obj->y.w = parent->y.w + obj->originY + y;
        if (Anim_Tick(obj)) obj->state++;
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x03_motionAnimsA[];

/* Initialize the sprite, advance its animation, or release it. */
void x03_InitSpriteAdvanceAnimRelease(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;

        obj->state = state + 1;
        obj->tpage = 1;
        model = sp_ExtraSpriteModels[0];
        obj->depth = -11;
        obj->renderFlags = 0x80;
        *(u16 *)&obj->actionId = 27;
        obj->model = model;
        obj->anim = x03_motionAnimsA[0];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        if (Anim_Tick(obj)) {
            obj->state++;
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
