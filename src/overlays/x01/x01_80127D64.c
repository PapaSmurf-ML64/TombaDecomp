#include "common.h"

void x01_TurnTowardPosBoundsChoose(Obj *obj);
extern void *x01_effectAnimB, *x01_effectAnimG;
extern u8 g_MoveTableBounceA[];
extern u8 x01_randActionTable[];

extern void *x01_actionAnims[];

extern void *x01_effectAnimJ, *x01_effectAnimQ, *x01_effectAnimR;

/* Follow a wall, turn at corners and resume movement on the floor or ceiling. */
void x01_FollowWallTurnCornersResume(Obj *obj) {
    s32 atWall;
    s16 *data = (s16 *)&obj->animSelect;
    s32 dx, dy;
    s16 slope;
    /* Use a0 and v0 at the shared animation call. Cases 7 and 10 set
       a0 first to keep their updates separate from cases 1 and 6.
       x01_effectAnimB is entry 1 of x01_actionAnims. */
    register Obj *target asm("a0");
    register void *animation asm("v0");

    if (obj->inView && !((sp_FrameCount + sp_LoopIdx) & 15)) {
        Sound_PlayGetChannel(94);
    }
    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        if (data[4]) {
            if (!obj->slopeAngle) {
                if (obj->dirFlags & 1) {
                    obj->rot = 64;
                } else {
                    obj->rot = 192;
                }
                obj->moveTable = g_MoveTableBounceA;
                if (data[3]) {
                    obj->substate2 = 10;
                } else {
                    obj->substate2 = 7;
                }
                *(s16 *)&obj->actionId = 22;
            } else {
                *(s16 *)&obj->actionId = 2;
                obj->substate2++;
                obj->dirFlags = 1 - obj->dirFlags;
            }
        } else if (!obj->slopeAngle) {
            *(s16 *)&obj->actionId = 2;
            obj->substate2++;
        } else {
            if (obj->dirFlags & 1) {
                obj->rot = 64;
            } else {
                obj->rot = 192;
            }
            obj->moveTable = g_MoveTableBounceA;
            obj->dirFlags = 1 - obj->dirFlags;
            if (data[3]) {
                obj->substate2 = 10;
            } else {
                obj->substate2 = 7;
            }
            *(s16 *)&obj->actionId = 22;
        }
        animation = x01_actionAnims[*(s16 *)&obj->actionId];
        goto setAnimation;
    case 1:
        if (Anim_Tick(obj)) {
            if (data[4]) {
                obj->dirFlags = 1 - obj->dirFlags;
                data[4] = 0;
            }
            obj->substate2++;
            if (obj->dirFlags & 1) {
                obj->rot = 192;
            } else {
                obj->rot = 64;
            }
            *(s16 *)&obj->actionId = 1;
            animation = x01_actionAnims[1];
            goto setAnimation;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->rot & 128) {
            if (!obj->slopeAngle) {
                dy = -128;
                obj->dirFlags = 1;
            } else {
                dy = 128;
                obj->dirFlags = 0;
            }
            dx = -768;
        } else {
            if (!obj->slopeAngle) {
                dy = -128;
                obj->dirFlags = 0;
            } else {
                dy = 128;
                obj->dirFlags = 1;
            }
            dx = 768;
        }
        obj->y.w += dy * 256;
        obj->xRef->w += dx * 256;
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->animSelect;
            s16 facing;
            s16 offset;

            if (obj->rot & 128) {
                offset = -16;
                facing = 1;
            } else {
                offset = 16;
                facing = 0;
            }
            if ((obj->wallFlags & 2) && facing == (obj->wallFlags & 1)) {
                wall[3] = 1;
                atWall = 1;
            } else if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
                wall[3] = 0;
                atWall = 1;
            } else {
                atWall = 0;
            }
        }
        if (!atWall) {
            if (obj->slopeAngle & 1) {
                if (data[3]) {
                    obj->substate2 = 13;
                } else {
                    obj->substate2 = 11;
                }
            } else {
                if (data[3]) {
                    obj->substate2 = 8;
                } else {
                    obj->substate2 = 3;
                }
            }
            break;
        }
        if (obj->slopeAngle & 1) {
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                data[4] = 0;
                obj->substate2 = 5;
                break;
            }
        } else if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            data[4] = 1;
            obj->substate2 = 5;
            break;
        }
        if (--obj->timer == -1) {
            obj->timer = 128;
            x01_TurnTowardPosBoundsChoose(obj);
            if (obj->substate == 1) {
                obj->substate = 2;
                obj->eventFlag = 0;
                if (obj->timer2 == 2) {
                    if (obj->y.h.i > (s16)obj->workA) {
                        obj->slopeAngle = 0;
                    } else {
                        obj->slopeAngle = 1;
                    }
                }
            } else {
                obj->substate2 = 0;
                obj->eventFlag = 0;
            }
        }
        break;
    case 3:
    case 8:
        obj->moveTable = g_MoveTableBounceD;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s16 *)&obj->actionId = 21;
        obj->substate2++;
        animation = x01_effectAnimQ;
        goto setAnimation;
    case 4:
        Obj_MoveXByFacingTable(obj);
        obj->y.w -= 0xC000;
        if (Anim_Tick(obj)) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->y.w += 0x40000;
            {
                s16 slope;

                if (obj->hitFlag == 1) {
                    *(s16 *)((u8 *)obj + 0xAE) = -1;
                    obj->moveSpeed = 0;
                    obj->hitFlag = 0;
                    obj->workC = 1;
                } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                    obj->hitFlag = 0;
                    slope = sp_GroundSlope;
                    obj->moveSpeed = slope;
                    *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                    obj->workC = 0;
                    obj->rot = (-slope * 4) & 255;
                }
            }
        }
        break;
    case 5:
        if (data[4]) {
            if (obj->dirFlags & 1) {
                obj->rot = 192;
            } else {
                obj->rot = 64;
            }
        }
        obj->moveTable = g_MoveTableBounceD;
        obj->hitFlag = 0;
        *(s16 *)&obj->actionId = 2;
        obj->substate2++;
        animation = x01_effectAnimJ;
        goto setAnimation;
    case 6:
        if (data[4]) {
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            obj->y.w -= 0x8000;
            if (Anim_Tick(obj)) {
                obj->substate2 = 0;
                if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
                    obj->rot = (-sp_GroundSlope * 4 + 128) & 255;
                    data[3] = 0;
                    obj->substate = 8;
                    *(s16 *)&obj->actionId = 1;
                    *(u16 *)((u8 *)obj + 0x2E) = 1 - obj->dirFlags;
                    animation = x01_effectAnimB;
                    goto setAnimation;
                } else {
                    data[4] = 0;
                    obj->substate = 7;
                }
            } else {
                Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16));
            }
        } else {
            Obj_MoveXByFacingTable(obj);
            obj->y.w += 0x8000;
            if (Anim_Tick(obj)) {
                obj->substate2 = 0;
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                    slope = sp_GroundSlope;
                    obj->moveSpeed = slope;
                    *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                    obj->rot = (-slope * 4) & 255;
                    data[3] = 0;
                    obj->substate = 1;
                    *(s16 *)&obj->actionId = 1;
                    animation = x01_effectAnimB;
                    goto setAnimation;
                } else {
                    obj->substate = 7;
                }
            } else {
                Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16);
            }
        }
        break;
    case 7:
        if (data[4]) {
            Obj_MoveXByFacingTable(obj);
            obj->y.h.i--;
        } else {
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            obj->y.h.i++;
        }
        if (Anim_Tick(obj)) {
            if (data[4]) {
                data[4] = 0;
                obj->dirFlags = 1 - obj->dirFlags;
            } else if (obj->dirFlags & 1) {
                obj->rot = 192;
                obj->dirFlags = 0;
            } else {
                obj->rot = 64;
                obj->dirFlags = 1;
            }
            obj->substate2 = 2;
            *(s16 *)&obj->actionId = 1;
            do {
                target = obj;
            } while (0);
            animation = x01_effectAnimB;
            goto applyAnimation;
        }
        break;
    case 9:
        Obj_MoveXByFacingTable(obj);
        if (Anim_Tick(obj)) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->y.h.i += 4;
        }
        break;
    case 10:
        if (data[4]) {
            obj->y.h.i--;
        } else {
            obj->y.h.i++;
        }
        if (Anim_Tick(obj)) {
            if (data[4]) {
                data[4] = 0;
                if (obj->dirFlags & 1) {
                    obj->dirFlags = 0;
                    obj->rot = 64;
                } else {
                    /* Preserve the rotation store before the facing change. */
                    *(volatile s32 *)&obj->rot = 192;
                    obj->dirFlags = 1;
                }
            } else if (obj->dirFlags & 1) {
                obj->rot = 192;
                obj->dirFlags = 0;
                obj->xRef->h.i -= 3;
            } else {
                obj->rot = 64;
                obj->dirFlags = 1;
                obj->xRef->h.i += 3;
            }
            obj->substate2 = 2;
            *(s16 *)&obj->actionId = 1;
            do {
                target = obj;
            } while (0);
            animation = x01_actionAnims[1];
            goto applyAnimation;
        }
        break;
    case 11:
    case 13:
        {
            /* Advance the phase in v1 before reversing the facing in v0. */
            register u32 phase asm("v1") = obj->substate2;
            obj->rot = 128;
            *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceD;
            *(s16 *)&obj->actionId = 22;
            obj->hitFlag = 0;
            phase++;
            *(u16 *)((u8 *)obj + 0x2E) = 1 - obj->dirFlags;
            obj->substate2 = phase;
        }
        animation = x01_effectAnimR;
setAnimation:
        target = obj;
applyAnimation:
        target->anim = animation;
        Anim_ReloadCountdown(target);
        break;
    case 12:
        Obj_MoveXByFacingTable(obj);
        obj->y.w += 0x5000;
        if (Anim_Tick(obj)) {
            obj->substate2 = 0;
            obj->y.h.i -= 4;
            if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
                obj->rot = (-sp_GroundSlope * 4 + 128) & 255;
                data[3] = 0;
                obj->substate = 8;
            } else {
                obj->substate = 7;
            }
        }
        break;
    case 14:
        Obj_MoveXByFacingTable(obj);
        if (Anim_Tick(obj)) {
            obj->hitFlag = 0;
            obj->y.h.i -= 3;
            obj->substate2++;
        }
        break;
    case 15:
        obj->substate2 = 0;
        if (obj->hitFlag == 4) {
            data[3] = 1;
            obj->hitFlag = 0;
            obj->substate = 8;
        } else if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->hitFlag = 0;
            obj->rot = (-sp_GroundSlope * 4 + 128) & 255;
            data[3] = 0;
            obj->substate = 8;
        } else {
            obj->substate = 7;
        }
        break;
    }
}

extern void *x01_effectAnimD, *x01_effectAnimK;

/* Jump toward the ceiling, slow sideways motion and rotate into alignment. */
void x01_JumpTowardCeilSlowSideways(Obj *obj) {
    s16 *data = (s16 *)&obj->animSelect;
    s16 delta;

    switch (obj->substate2) {
    case 0:
        obj->hitFlag = 0;
        obj->groundState = 0;
        *(s16 *)&obj->actionId = 5;
        obj->substate2++;
        obj->anim = x01_effectAnimD;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->groundState = 1;
        *(s16 *)&obj->actionId = 3;
        obj->anim = x01_effectAnimK;
        Anim_ReloadCountdown(obj);
        obj->moveTable = g_MoveTableBounceB;
        if ((u32)(obj->rot - 33) < 192) {
            obj->velX = 768;
            obj->substate2 = 7;
            if (obj->rot & 128) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
        } else {
            obj->substate2++;
        }
        break;
    case 3:
        obj->groundState = 1;
        obj->hitFlag = 0;
        obj->rot = 0;
        obj->velY = -1024;
        obj->substate2++;
        /* fall through */
    case 4:
        Anim_Tick(obj);
        obj->velY += 32;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 1;
            obj->substate2++;
        } else if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->velY = 0;
        }
        break;
    case 5:
        obj->rot = 0;
        if (obj->timer2) {
            obj->velY = -1280;
            goto setJump; /* Keep the fixed speed path separate from the random choice. */
        }
        if (x01_randActionTable[Rand() & 15]) {
            obj->velY = -1280;
        } else {
            obj->velY = -1024;
        }
    setJump:
        obj->groundState = 1;
        obj->hitFlag = 0;
        *(s16 *)&obj->actionId = 12;
        obj->substate2++;
        obj->anim = x01_effectAnimG;
        Anim_ReloadCountdown(obj);
        break;
    case 6:
        Anim_Tick(obj);
        if (obj->timer2) {
            s32 reached = obj->y.h.i <= (s16)obj->workA;

            if (reached) {
                obj->velY += 64;
            } else if (obj->velY > -256) {
                obj->velY = -256;
            }
        } else {
            obj->velY += 64;
        }
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->substate = 5;
            obj->substate2 = 0;
            break;
        }
        if (obj->hitFlag == 4 || Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->velY = 0;
            if (obj->hitFlag == 4) {
                data[3] = 1;
                obj->moveSpeed = 128;
            } else {
                obj->moveSpeed = (-(u16)sp_GroundSlope * 4 + 128) & 255;
                data[3] = 0;
            }
            delta = obj->rot - (u16)obj->moveSpeed;
            if ((delta & 255u) > 128u) {
                obj->substate2 = 8;
            } else {
                obj->substate2 = 9;
            }
        }
        break;
    case 7:
        obj->velX -= 16;
        if (obj->velX < 0) {
            obj->velX = 0;
            obj->substate2 = 3;
        }
        if (obj->dirFlags & 1) {
            if (obj->rot) {
                obj->rot--;
            }
            obj->xRef->w -= obj->velX * 256;
        } else {
            if (obj->rot) {
                obj->rot++;
            }
            obj->xRef->w += obj->velX * 256;
        }
        obj->rot &= 255;
        obj->y.w -= 32768;
        Anim_Tick(obj);
        Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16));
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->animSelect;
            s32 facing;
            s16 offset;

            if ((obj->wallFlags & 2) && obj->dirFlags == (obj->wallFlags & 1)) {
                wall[3] = 1;
            } else {
                facing = obj->dirFlags & 1;
                offset = 16;
                if ((u16)facing) {
                    offset = -16;
                }
                if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
                    wall[3] = 0;
                }
            }
        }
        break;
    case 8:
        obj->rot += 2;
        delta = obj->rot - (u16)obj->moveSpeed;
        if ((delta & 255u) < 128u) {
            if (obj->timer2) {
                obj->dirFlags = obj->xRef->h.i > (s16)obj->animSelect;
            } else {
                obj->dirFlags = sp_CameraX < obj->xRef->h.i;
            }
            /* Write rotation before selecting the animation. */
            *(s32 *)((u8 *)obj + 0x8C) = obj->moveSpeed;
            obj->substate = 8;
            obj->substate2 = 0;
            *(s16 *)&obj->actionId = 1;
            obj->anim = x01_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 9:
        obj->rot -= 2;
        delta = obj->rot - (u16)obj->moveSpeed;
        if ((delta & 255u) > 128u) {
            if (obj->timer2) {
                obj->dirFlags = obj->xRef->h.i > (s16)obj->animSelect;
            } else {
                obj->dirFlags = sp_CameraX < obj->xRef->h.i;
            }
            /* Write rotation before selecting the animation. */
            *(s32 *)((u8 *)obj + 0x8C) = obj->moveSpeed;
            obj->substate = 8;
            obj->substate2 = 0;
            *(s16 *)&obj->actionId = 1;
            obj->anim = x01_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}

/* Rotate upright while falling and change state on landing or a scripted hit. */
void x01_RotUprightFallingChangeState(Obj *obj) {
    s32 landed;
    switch (obj->substate2) {
    case 0:
        obj->groundState = 2;
        if (!obj->rot) {
            obj->substate2 = 3;
        } else if (obj->rot >= 128) {
            obj->substate2 = 1;
        } else {
            obj->substate2 = 2;
        }
        break;
    case 1:
        obj->rot += 4;
        if (obj->rot >= 256) {
            obj->substate2 = 3;
            obj->rot = 0;
        }
        obj->velY += 8;
        obj->y.w += obj->velY * 256;
        break;
    case 2:
        obj->rot -= 4;
        if (obj->rot <= 0) {
            obj->substate2 = 3;
            obj->rot = 0;
        }
        obj->velY += 8;
        obj->y.w += obj->velY * 256;
        break;
    case 3:
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->hitFlag = 0;
        obj->scriptControl = 1;
        obj->substate2++;
        /* fall through */
    case 4:
        if (obj->scriptControl == 2) {
            obj->depth = -11;
            Sound_PlayGetChannel(95);
            /* Set both bounds before selecting the next animation. */
            *(volatile s16 *)&obj->boxHalfW = 12;
            *(volatile s16 *)&obj->boxW = 24;
            obj->substate = 6;
            obj->substate2 = 0;
            *(s16 *)&obj->actionId = 5;
            obj->anim = x01_effectAnimD;
            Anim_ReloadCountdown(obj);
            break;
        }
        {
            s16 slope;

            Anim_Tick(obj);
            obj->velY += 16;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY * 256;
            if (obj->hitFlag == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                obj->workC = 1;
                landed = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                slope = sp_GroundSlope;
                obj->moveSpeed = slope;
                *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                obj->workC = 0;
                obj->rot = (-slope * 4) & 255;
                landed = 1;
            } else {
                landed = 0;
            }
        }
        if (landed) {
            obj->boxHalfW = 12;
            obj->boxW = 24;
            obj->groundState = 0;
            obj->scriptControl = 0;
            obj->hitFlag &= 1;
            x01_TurnTowardPosBoundsChoose(obj);
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_MoveTableBounceF[];

/* Travel toward the target and turn when a ceiling or wall is detected. */
void x01_TravelTowardTargetTurnCeil(Obj *obj) {
    s32 atWall;
    s16 delta;
    s16 *data = (s16 *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        obj->groundState = 1;
        if (obj->timer2) {
            obj->moveTable = g_MoveTableBounceF;
            obj->timer = 500;
        } else {
            if (x01_randActionTable[Rand() & 15]) {
                obj->moveTable = g_MoveTableBounceB;
            } else {
                obj->moveTable = g_MoveTableBounceF;
            }
            if (!x01_randActionTable[Rand() & 15]) {
                obj->timer = 60;
            } else {
                obj->timer = 120;
            }
        }
        obj->substate2++;
        if (obj->timer2) {
            obj->dirFlags = obj->xRef->h.i > (s16)obj->animSelect;
        } else {
            obj->dirFlags = sp_CameraX < obj->xRef->h.i;
        }
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByFacingTable(obj);
        if (!obj->timer2) {
            if (obj->dirFlags) {
                if (obj->xRef->h.i <= sp_CameraX) {
                    obj->substate2 = 0;
                    obj->substate = 4;
                    break;
                }
            } else if (sp_CameraX <= obj->xRef->h.i) {
                obj->substate2 = 0;
                obj->substate = 4;
                break;
            }
        } else {
            s32 facing = obj->xRef->h.i > data[0];

            if (facing != obj->dirFlags) {
                obj->substate2 = 0;
                obj->substate = 4;
                break;
            }
        }
        if (obj->hitFlag == 4 || Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->velY = 0;
            if (obj->hitFlag == 4) {
                data[3] = 1;
                obj->moveSpeed = 128;
            } else {
                obj->moveSpeed = (-(u16)sp_GroundSlope * 4 + 128) & 255;
                data[3] = 0;
            }
            delta = obj->rot - (u16)obj->moveSpeed;
            obj->substate = 3;
            if ((delta & 255u) > 128u) {
                obj->substate2 = 8;
            } else {
                obj->substate2 = 9;
            }
            break;
        }
        if (--obj->timer == -1) {
            obj->timer = 128;
            obj->substate2 = 0;
            obj->substate = 4;
            break;
        }
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->animSelect;
            s32 facing;
            s16 offset;

            if ((obj->wallFlags & 2) && obj->dirFlags == (obj->wallFlags & 1)) {
                wall[3] = 1;
                atWall = 1;
            } else {
                facing = obj->dirFlags & 1;
                offset = 16;
                if ((u16)facing) {
                    offset = -16;
                }
                if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
                    wall[3] = 0;
                    atWall = 1;
                } else {
                    atWall = 0;
                }
            }
        }
        if (atWall) {
            if (obj->dirFlags) {
                obj->substate2 = 3;
            } else {
                obj->substate2 = 2;
            }
        }
        break;
    case 2:
        obj->rot = (obj->rot + 2) & 255;
        if (obj->rot > 64) {
            obj->rot = 64;
            obj->substate = 2;
            obj->substate2 = 2;
            obj->groundState = 0;
            data[4] = 0;
            if (obj->timer2) {
                if (obj->y.h.i > (s16)obj->workA) {
                    obj->slopeAngle = 0;
                } else {
                    obj->slopeAngle = 1;
                }
            } else if (obj->y.h.i > sp_CameraY) {
                obj->slopeAngle = 0;
            } else {
                obj->slopeAngle = 1;
            }
            /* Write the movement table before reading the animation. */
            *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceA;
            *(s16 *)&obj->actionId = 1;
            obj->anim = x01_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        obj->rot = (obj->rot - 2) & 255;
        if (obj->rot < 192) {
            obj->rot = 192;
            obj->substate = 2;
            obj->substate2 = 2;
            obj->groundState = 0;
            if (obj->timer2) {
                if (obj->y.h.i > (s16)obj->workA) {
                    obj->slopeAngle = 0;
                } else {
                    obj->slopeAngle = 1;
                }
            } else if (obj->y.h.i > sp_CameraY) {
                obj->slopeAngle = 0;
            } else {
                obj->slopeAngle = 1;
            }
            data[4] = 0;
            /* Write the movement table before reading the animation. */
            *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceA;
            *(s16 *)&obj->actionId = 1;
            obj->anim = x01_effectAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}

extern void *x01_effectAnimE, *x01_effectAnimL, *x01_effectAnimS;

/* Lift the player, release them near the top of the jump and resume movement. */
void x01_LiftPlayerReleaseNearTop(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->groundState = 1;
        obj->substate2++;
        /* fall through */
    case 1:
        if (Anim_Tick(obj)) {
            /* Keep velocity ahead of the animation state change. */
            *(s16 *)((u8 *)obj + 0x82) = -1024;
            *(s16 *)&obj->actionId = 6;
            obj->substate2++;
            obj->anim = x01_effectAnimE;
            Anim_ReloadCountdown(obj);
        }
        g_Player.hitFlag = 1;
        g_PlayerXRef[1] = obj->xRef->h.i;
        {
            s16 baseY = g_Player.y.h.i - 24;
            obj->velY2 = obj->y.h.i - baseY;
        }
        if (obj->velY2) {
            if (obj->velY2 < 0) {
                g_PlayerY--;
            } else {
                g_PlayerY++;
            }
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->velY += 16;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->substate2++;
        } else if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->velY = 0;
        }
        g_Player.hitFlag = 1;
        g_PlayerXRef[1] = obj->xRef->h.i;
        g_PlayerY = obj->y.h.i + (g_PlayerBoxH - g_Player.boxHalfH);
        break;
    case 3:
        obj->depth = -9;
        obj->scriptControl = 0;
        g_PlayerDirFlags = 2;
        g_PlayerVelY2 = 0;
        g_Player.active = 2;
        g_PlayerState = 2;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 1;
        Contact_DecTimer98((u8 *)&g_Player, 1);
        g_PlayerVelY2 = 512;
        *(s16 *)&obj->actionId = 7;
        obj->substate2++;
        obj->anim = x01_effectAnimL;
        Anim_ReloadCountdown(obj);
        break;
    case 4:
        if (Anim_Tick(obj)) {
            obj->active = 1;
            obj->substate2++;
        }
        break;
    case 5:
        obj->substate2++;
        if (!x01_randActionTable[Rand() & 15]) {
            obj->timer = 50;
        } else {
            obj->timer = 80;
        }
        *(s16 *)&obj->actionId = 23;
        obj->anim = x01_effectAnimS;
        Anim_ReloadCountdown(obj);
        break;
    case 6:
        Obj_MoveXByFacingTable(obj);
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->timer = 128;
            obj->substate = 7;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Fall until contact, then align with the ground and choose the facing direction. */
void x01_FallContactAlignGroundChoose(Obj *obj) {
    s32 landed;
    switch (obj->substate2) {
    case 0:
        obj->groundState = 2;
        obj->hitFlag = 0;
        obj->scriptControl = 0;
        /* Keep the reset before the animation change. */
        *(volatile s32 *)&obj->rot = 0;
        *(volatile s16 *)&obj->velY = 0;
        *(s16 *)&obj->actionId = 6;
        obj->substate2++;
        obj->anim = x01_effectAnimE;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        {
            s16 slope;

            Anim_Tick(obj);
            obj->velY += 16;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY * 256;
            if (obj->hitFlag == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                obj->workC = 1;
                landed = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                slope = sp_GroundSlope;
                obj->moveSpeed = slope;
                *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                obj->workC = 0;
                obj->rot = (-slope * 4) & 255;
                landed = 1;
            } else {
                landed = 0;
            }
        }
        if (landed) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->hitFlag &= 1;
            if (obj->timer2) {
                obj->dirFlags = obj->xRef->h.i > (s16)obj->animSelect;
            } else {
                obj->dirFlags = sp_CameraX < obj->xRef->h.i;
            }
        }
        break;
    }
}

extern u8 x01_randChanceTable[];

/* Follow the ceiling until a wall, gap or timeout changes the movement mode. */
void x01_FollowCeilWallGapTimeout(Obj *obj) {
    s32 atWall;
    s16 *data = (s16 *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        /* Scalar writes keep the state fields ahead of each animation load. */
        *(s16 *)((u8 *)obj + 0xBC) = 1;
        *(s16 *)&obj->actionId = 1;
        obj->substate2++;
        obj->anim = x01_effectAnimB;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->inView && !((sp_FrameCount + sp_LoopIdx) & 15)) {
            Sound_PlayGetChannel(94);
        }
        Anim_Tick(obj);
        if (data[3]) {
            {
                u16 angle = obj->rot;
                s16 speed = *(s16 *)obj->moveTable;

                if (!obj->dirFlags) {
                    angle += 128;
                }
                angle &= 255;
                obj->xRef->w += (g_CosTable256[angle] * speed) >> 4;
                obj->y.w += (g_SinTable256[angle] * speed) >> 4;
            }
            obj->y.h.i -= 2;
        } else {
            Obj_MoveXByFacingTable(obj);
            obj->y.h.i -= 3;
        }
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->animSelect;
            s32 facing;
            s16 offset;

            if ((obj->wallFlags & 2) && obj->dirFlags == (obj->wallFlags & 1)) {
                wall[3] = 1;
                atWall = 1;
            } else {
                facing = obj->dirFlags & 1;
                offset = 16;
                if ((u16)facing) {
                    offset = -16;
                }
                if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
                    wall[3] = 0;
                    atWall = 1;
                } else {
                    atWall = 0;
                }
            }
        }
        if (atWall) {
            data[4] = 1;
            obj->substate = 2;
            obj->substate2 = 0;
            obj->slopeAngle = 1;
            break;
        }
        if (obj->hitFlag == 4) {
            data[3] = 1;
            obj->hitFlag = 0;
        } else if (!Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            data[4] = 1;
            obj->substate = 2;
            obj->substate2 = 0;
            obj->slopeAngle = 0;
            break;
        } else {
            obj->hitFlag = 0;
            obj->rot = (-sp_GroundSlope * 4 + 128) & 255;
            data[3] = 0;
        }
        if (--obj->timer == -1) {
            obj->timer = 128;
            obj->substate2++;
        }
        break;
    case 2:
        x01_TurnTowardPosBoundsChoose(obj);
        obj->substate2 = 0;
        if (obj->substate == 1) {
            if (x01_randActionTable[Rand() & 15]) {
                obj->moveTable = g_MoveTableBounceD;
            } else {
                obj->moveTable = g_MoveTableBounceB;
            }
            if (x01_randChanceTable[Rand() & 7]) {
                obj->timer = 300;
                obj->eventFlag = 0;
            } else {
                obj->timer = 200;
                obj->eventFlag = 1;
            }
            obj->substate = 8;
            obj->substate2 = 1;
        } else if (obj->substate == 3) {
            obj->substate = 4;
            *(s16 *)((u8 *)obj + 0x82) = 0;
            obj->substate2 = 0;
            *(s16 *)&obj->actionId = 12;
            obj->anim = x01_effectAnimG;
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}

extern void *x01_effectAnimO, *x01_effectAnimP;

/* Launch the object, slide to a stop on landing and wait for recovery. */
void x01_LaunchObjSlideStopOn(Obj *obj) {
    s32 wallHit;
    s32 landed;
    /* Keep the phase in v1 and facing in a0 to load the phase first.
       Reuse v1 for the recovery timer so the phase can advance in v0. */
    register u32 phase asm("v1");
    register u32 facing asm("a0");
    register s32 timer asm("v1");

    switch (obj->substate2) {
    case 0:
        if (!obj->health) {
            obj->active = 2;
            obj->substate = 2;
            obj->dirFlags = obj->limitY;
            common_SpawnStageScoreDisplay(500, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        phase = obj->substate2;
        obj->groundState = 1;
        facing = (u16)obj->limitY;
        *(s16 *)((u8 *)obj + 0x82) = -1024;
        *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceC;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        obj->substate2 = phase + 1;
        obj->dirFlags = 1 - facing;
        if (*(s16 *)&obj->actionId == 13 || *(s16 *)&obj->actionId == 19) {
            *(s16 *)&obj->actionId = 15;
        } else {
            *(s16 *)&obj->actionId = 13;
        }
        obj->anim = x01_actionAnims[*(s16 *)&obj->actionId];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s32 facing = obj->limitY & 1;
            s16 offset = 16;

            if (facing) {
                offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
                obj->workC = 0;
            }
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->velY = 0;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->velY += 64;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY * 256;
        Obj_MoveXByTable(obj, obj->limitY);
        {
            s32 facing = obj->limitY & 1;
            s16 offset = 16;

            if (facing) {
                offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
                obj->workC = 0;
            }
        }
        {
            s16 slope;

            if (obj->hitFlag == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                obj->workC = 1;
                landed = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                slope = sp_GroundSlope;
                obj->moveSpeed = slope;
                *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                obj->workC = 0;
                obj->rot = (-slope * 4) & 255;
                landed = 1;
            } else {
                landed = 0;
            }
        }
        if (landed) {
            obj->velX = 384;
            obj->substate2++;
        }
        break;
    case 3:
        Obj_MoveYByFacingTable(obj);
        {
            s16 slope;

            if (obj->hitFlag == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                obj->workC = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                slope = sp_GroundSlope;
                obj->moveSpeed = slope;
                *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                obj->workC = 0;
                obj->rot = (-slope * 4) & 255;
            }
        }
        if (obj->limitY & 1) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        {
            s32 facing = obj->limitY & 1;
            s16 offset = 16;

            if (facing) {
                offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
                obj->workC = 0;
                wallHit = 1;
            } else {
                wallHit = 0;
            }
        }
        if (wallHit) {
            obj->velX = 0;
        }
        obj->velX -= 32;
        if (obj->velX < 0) {
            timer = 120;
            obj->timer = timer;
            /* Keep the reset before the phase change. */
            *(volatile s16 *)&obj->velX = 0;
            obj->substate2++;
            if (*(s16 *)&obj->actionId == 13) {
                *(s16 *)((u8 *)obj + 0x50) = 12;
                obj->active = 1;
                *(s16 *)((u8 *)obj + 0x4E) = 0;
                *(s16 *)&obj->actionId = 19;
                obj->anim = x01_effectAnimO;
                Anim_ReloadCountdown(obj);
            }
#ifndef VERSION_JP
            else {
                Effect_SpawnOverlaySpriteChild((u8 *)obj);
            }
#endif
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->timer = 128;
            obj->substate2++;
            if (*(s16 *)&obj->actionId == 19) {
                *(s16 *)((u8 *)obj + 0x4E) = 7;
                *(s16 *)((u8 *)obj + 0x50) = 14;
                *(s16 *)&obj->actionId = 20;
                obj->anim = x01_effectAnimP;
                Anim_ReloadCountdown(obj);
            }
        }
        Obj_MoveYByFacingTable(obj);
        {
            s16 slope;

            if (obj->hitFlag == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                obj->workC = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                slope = sp_GroundSlope;
                obj->moveSpeed = slope;
                *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                obj->workC = 0;
                obj->rot = (-slope * 4) & 255;
            }
        }
        break;
    case 5:
        if (Anim_Tick(obj)) {
            *(s16 *)((u8 *)obj + 0x6C) = 12;
            *(s16 *)((u8 *)obj + 0x6E) = 24;
            obj->active = 1;
            obj->onFlaggedCell = 0;
            obj->state = 1;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->groundState = 0;
        }
        Obj_MoveYByFacingTable(obj);
        {
            s16 slope;

            if (obj->hitFlag == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                obj->workC = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->hitFlag = 0;
                slope = sp_GroundSlope;
                obj->moveSpeed = slope;
                *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                obj->workC = 0;
                obj->rot = (-slope * 4) & 255;
            }
        }
        break;
    }
}

extern void *x01_effectAnimF;

/* Launch the sprite, accelerate it downward and spin it according to facing. */
void x01_LaunchSpriteAccelDownwardSpin(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->fixedDepth = 1;
        obj->depth = 4;
        /* Scalar writes keep the facing mask after the animation index. */
        *(s16 *)((u8 *)obj + 0x82) = -1024;
        *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceC;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        *(u16 *)((u8 *)obj + 0x2E) &= 1;
        obj->substate2++;
        obj->anim = x01_effectAnimF;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (!obj->health) {
            Obj_MoveXByFacingTable(obj);
        } else {
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        }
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

void x01_TrackGroundTimerExpiresTurn(Obj *);
void x01_FollowGroundWallGapTimeout(Obj *);
extern void *x01_effectAnimM, *x01_effectAnimH;

/* Dispatch movement and hit reactions, reset offscreen and follow a scripted jump. */
void x01_DispatchMoveHitReactsReset(Obj *obj) {
    s32 landed;
    s16 *data = (s16 *)&obj->animSelect;
    s32 model;
    s32 jitter;
    s16 base;
    /* Keep both repeated bounds available while v0 advances the state. */
    register s32 width asm("a0");
    register s32 diameter asm("v1");

    switch (obj->state) {
    case 0:
        if (!obj->substate) {
            data[3] = 0;
            data[0] = obj->xRef->h.i;
            data[1] = obj->y.h.i;
            /* Save the depth before loading the model. */
            do {
                data[2] = obj->xRef2->h.i;
                width = 12;
            } while (0);
            model = sp_CommonSpriteModel;
            obj->tpage = 1;
            obj->timer2 = 0;
            obj->renderFlags = 0;
            obj->onFlaggedCell = 0;
            obj->eventFlag = 0;
            obj->model = model;
            data[4] = 0;
            /* Scalar stores preserve the order of the bounds and state updates. */
            *(s16 *)((u8 *)obj + 0x4E) = 7;
            *(s16 *)((u8 *)obj + 0x50) = 14;
            *(s16 *)((u8 *)obj + 0x70) = 16;
            diameter = 24;
            *(s16 *)((u8 *)obj + 0x4A) = diameter;
            *(s16 *)((u8 *)obj + 0x6E) = diameter;
            *(s16 *)((u8 *)obj + 0x48) = width;
            *(s16 *)((u8 *)obj + 0x6C) = width;
            *(s16 *)((u8 *)obj + 0x72) = 32;
            obj->substate++;
        } else {
            obj->active = 1;
            obj->depth = -9;
            obj->scriptControl = 0;
            obj->contactState = 0;
            obj->hitFlag = 0;
            *(s16 *)((u8 *)obj + 0xB0) = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s32 *)((u8 *)obj + 0x88) = 0;
            *(s32 *)((u8 *)obj + 0x84) = 0;
            *(s16 *)((u8 *)obj + 0x22) = 0;
            obj->substate = 0;
            *(s16 *)((u8 *)obj + 0x98) = 3;
            *(s16 *)((u8 *)obj + 0x9A) = 3;
            *(void **)((u8 *)obj + 0x24) = NULL;
            obj->state++;
        }
        break;
    case 1:
        if (obj->variant == 1 && g_FlagDirtyMirrorState == 1) {
            obj->state = 5;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            break;
        }
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
                x01_TrackGroundTimerExpiresTurn(obj);
                break;
            case 1:
                x01_FollowGroundWallGapTimeout(obj);
                break;
            case 2:
                x01_FollowWallTurnCornersResume(obj);
                break;
            case 3:
                x01_JumpTowardCeilSlowSideways(obj);
                break;
            case 4:
                x01_RotUprightFallingChangeState(obj);
                break;
            case 5:
                x01_TravelTowardTargetTurnCeil(obj);
                break;
            case 6:
                x01_LiftPlayerReleaseNearTop(obj);
                break;
            case 7:
                x01_FallContactAlignGroundChoose(obj);
                break;
            case 8:
                x01_FollowCeilWallGapTimeout(obj);
                break;
            }
            if (!((sp_FrameCount + sp_LoopIdx) & 7)) {
#ifdef VERSION_EU
                if (obj->y.h.i > g_CamBoundMaxY + 160 ||
#else
                if (obj->y.h.i > g_CamBoundMaxY + 152 ||
#endif
                    (u16)(obj->xRef->h.i + 170 - g_CamBoundMinX) > g_CamBoundMaxX + 176) {
                    obj->state = 3;
                    obj->active = 2;
                    obj->inView = 0;
                }
            }
        } else if (!obj->pad9F[0]) {
            obj->lastAnimIndex = obj->xRef->h.i;
            obj->pad9F[0] = 15;
        } else {
            jitter = Rand() & 3;
            /* Narrow the base before adding the random displacement. */
            base = obj->lastAnimIndex - 2;
            obj->xRef->h.i = base + jitter;
            if (!--obj->pad9F[0]) {
                obj->contactState = 0;
                obj->xRef->h.i = obj->lastAnimIndex;
            }
        }
        obj->wallFlags = 0;
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            x01_LaunchObjSlideStopOn(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                obj->groundState = 0;
                Event_SetFlagAndSpawnMarker(1, 6);
                *(s16 *)((u8 *)obj + 0x70) = 4;
                *(s16 *)((u8 *)obj + 0x72) = 20;
                *(s16 *)&obj->actionId = 8;
                obj->substate2++;
                obj->anim = x01_effectAnimM;
                Anim_ReloadCountdown(obj);
                break;
            case 1:
                break;
            case 2:
                obj->substate2++;
                *(s16 *)&obj->actionId = 9;
                obj->anim = x01_effectAnimF;
                Anim_ReloadCountdown(obj);
                break;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            x01_LaunchSpriteAccelDownwardSpin(obj);
            if (!Obj_DispatchIfVisible(obj)) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        obj->depth = -9;
        obj->fixedDepth = 0;
        obj->xRef->h.i = data[0];
        obj->y.h.i = data[1];
        obj->xRef2->h.i = data[2];
        obj->state++;
        break;
    case 4:
        if (obj->variant == 1 && g_FlagDirtyMirrorState == 1) {
            obj->state = 5;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            break;
        }
        if (!((sp_FrameCount + sp_LoopIdx) & 15) && !Obj_IsVisible(obj)) {
            *(s16 *)((u8 *)obj + 0x70) = 16;
            *(s16 *)((u8 *)obj + 0x72) = 32;
            obj->state = 0;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    case 5:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->xRef->h.i = 772;
            *(s16 *)((u8 *)obj + 0x16) = -474;
            obj->xRef2->h.i = data[2];
            obj->active = 3;
            obj->depth = -9;
            *(s16 *)((u8 *)obj + 0x70) = 16;
            *(s16 *)((u8 *)obj + 0x72) = 32;
            obj->contactState = 0;
            obj->scriptControl = 0;
            obj->hitFlag = 0;
            *(s16 *)((u8 *)obj + 0xB0) = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            obj->substate++;
            data[4] = 0;
            *(s16 *)&obj->actionId = 16;
            obj->anim = x01_effectAnimH;
            Anim_ReloadCountdown(obj);
            break;
        case 1:
            Anim_Tick(obj);
            if (g_FlagDirtyMirrorState == 2) {
                obj->substate++;
            }
            break;
        case 2:
            Anim_Tick(obj);
            if (g_FlagDirtyMirrorState == 3) {
                obj->substate++;
            }
            sp_CamTargetX = obj->xRef->w;
            sp_CamTargetY = obj->y.w;
            break;
        case 3:
            Anim_Tick(obj);
            obj->y.h.i -= 4;
            if (obj->y.h.i < -940) {
                obj->velY = -1024;
                obj->substate++;
            }
            obj->rot = (obj->rot - 6) & 255;
            sp_CamTargetX = obj->xRef->w;
            sp_CamTargetY = obj->y.w;
            break;
        case 4:
            Anim_Tick(obj);
            obj->velY += 16;
            obj->y.w += obj->velY * 256;
            if (obj->velY > 0) {
                obj->hitFlag = 0;
                obj->substate++;
            }
            obj->rot = (obj->rot - 6) & 255;
            sp_CamTargetX = obj->xRef->w;
            sp_CamTargetY = obj->y.w;
            break;
        case 5:
            Anim_Tick(obj);
            obj->velY += 16;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY * 256;
            obj->rot = (obj->rot - 6) & 255;
            sp_CamTargetX = obj->xRef->w;
            sp_CamTargetY = obj->y.w;
            {
                s16 slope;

                if (obj->hitFlag == 1) {
                    *(s16 *)((u8 *)obj + 0xAE) = -1;
                    obj->moveSpeed = 0;
                    obj->hitFlag = 0;
                    obj->workC = 1;
                    landed = 1;
                } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                    obj->hitFlag = 0;
                    slope = sp_GroundSlope;
                    obj->moveSpeed = slope;
                    *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
                    obj->workC = 0;
                    obj->rot = (-slope * 4) & 255;
                    landed = 1;
                } else {
                    landed = 0;
                }
            }
            if (landed) {
                obj->substate++;
            }
            break;
        case 6:
            Anim_Tick(obj);
            break;
        }
        break;
    }
}

extern u8 x01_frameHitboxes[][4];

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 x01_AdvanceAnimReportRepeatFlagged(Obj *obj) {
    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            break;
        case 0x8000:
            obj->animTimer = frame->duration & 0x3FFF;
            return 1;
        case 0xC000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            return 1;
        }
    }
    return 0;
}

/* Check the facing flag, then probe at the rotated 16-unit offset. */
s32 x01_CheckFacingFlagProbeRot(Obj *obj) {
    s16 *work = (s16 *)&obj->animSelect;
    s16 dx, dy;

    if ((obj->wallFlags & 2) && obj->dirFlags == (obj->wallFlags & 1)) {
        return 1;
    }
    if (obj->dirFlags) {
        work[2] = -16;
    } else {
        work[2] = 16;
    }
    work[1] = (u8)work[1];
    if (work[1]) {
        dy = (work[2] * g_SinTable256[work[1]]) >> 12;
        dx = (work[2] * g_CosTable256[work[1]]) >> 12;
    } else {
        dy = 0;
        dx = work[2];
    }
    return Coll_ClassifySideContact(obj, obj->xRef->h.i + dx, obj->y.h.i + dy) != 0;
}

extern Frame8 *x01_frameAnimA, *x01_frameAnimB;

/* Optionally pause, follow the ground, and emit a pair of effects at the edge. */
void x01_PauseFollowGroundEmitPair(Obj *obj) {
    s32 pause;
    s16 slope;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        pause = Rand() & 1;
        if (!obj->variant) {
            pause = 0;
        }
        if (!pause) {
            obj->substate3 = 2;
            Obj_SetFacingByX(obj);
            break;
        }
        /* Set the timer before advancing the state. */
        *(volatile s16 *)&obj->timer = 60;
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
        /* fall through */
    case 1:
        x01_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer != -1) {
            break;
        }
        obj->substate3++;
        Obj_SetFacingByX(obj);
        /* fall through */
    case 2:
        /* Install the movement table before advancing the state. */
        *(void *volatile *)&obj->moveTable = g_MoveTableBounceC;
        *(s16 *)&obj->actionId = 0;
        obj->substate3++;
        obj->anim = x01_frameAnimA;
        {
            u8 *box = x01_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 3:
        Obj_MoveByFacingTable(obj);
        x01_AdvanceAnimReportRepeatFlagged(obj);
        if (obj->hitFlag == 1) {
            obj->rot = 0;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            *(s16 *)((u8 *)obj + 0xAE) = -1;
            obj->groundState = 0;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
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
            obj->rot = -slope & 255;
            obj->moveSpeed = slope;
            obj->workA = (u8)((u16)(-slope) << 2);
            *(s16 *)((u8 *)obj + 0xAE) = sp_GroundSurface;
            obj->groundState = 0;
        }
        if (obj->xRef->h.i > 2370) {
            obj->active = 2;
            obj->state = 3;
            if (obj->inView) {
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i + 10), 46, obj->xRef2->h.i, 1);
                common_SpawnShortAreaEffect((s16)(obj->xRef->h.i - 10), 46, obj->xRef2->h.i, 1);
            }
        }
        if (obj->dirFlags) {
            if (obj->moveSpeed <= 0) {
                obj->substate2 = 8;
                obj->substate3 = 0;
            }
        } else if (obj->moveSpeed >= 0) {
            obj->substate2 = 8;
            obj->substate3 = 0;
        }
        break;
    }
}
