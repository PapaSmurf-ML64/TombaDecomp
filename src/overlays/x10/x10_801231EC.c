#include "common.h"

/* Probe the sides indicated by the angle and return the combined contact flags. */
s32 x10_ProbeSidesIndicatedAngleReturn(Obj *obj, u8 angle) {
    s32 flags = 0;

    switch (angle >> 4) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i, 0)) {
            flags = 1;
        }
        goto ceiling;
    case 4:
        if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            flags = 8;
        } else {
            goto checkHeight;
        }
        break;
    case 5:
    case 6:
    case 7:
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i, 1)) {
            flags = 2;
        }
    ceiling:
        if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            goto hitCeiling;
        }
    checkHeight:
        if (obj->y.h.i < -920) {
            obj->y.h.i = -920;
        hitCeiling:
            flags |= 8;
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i, 1)) {
            flags = 2;
        }
        goto ground;
    case 12:
    case 13:
    case 14:
    case 15:
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i, 0)) {
            flags = 1;
        }
    ground:
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            flags |= 4;
        }
        break;
    }
    flags |= obj->hitFlag;
    flags |= obj->wallFlags;
    return flags;
}

/* Check the ground below the object and probe both sides while in range. */
s32 x10_CheckGroundObjProbeSides(Obj *obj) {
    if (obj->hitFlag == 1) {
        return 1;
    }
    if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 18)) {
        obj->hitFlag = 0;
        return 1;
    }
#ifdef VERSION_EU
    if (obj->y.h.i > g_CamBoundMaxY + 128) {
#else
    if (obj->y.h.i > g_CamBoundMaxY + 120) {
#endif
        return 1;
    }
    if (!Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 16, obj->y.h.i, 1)) {
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 16, obj->y.h.i, 0);
    }
    return 0;
}

/* Adjust horizontal speed according to the subtype and motion flags. */
void x10_AdjustHorizSpeedSubtypeMotion(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        switch (obj->velX2 & 3) {
        case 0:
            obj->velX += 8;
            if (obj->velX > 0x180) {
                obj->velX = 0x180;
            }
            break;
        case 1:
            goto slow;
        case 2:
            obj->velX += 8;
            if (obj->velX > 0x80) {
                obj->velX = 0x80;
            }
            break;
        case 3:
            obj->velX -= 8;
            if (obj->velX < 0x40) {
                obj->velX = 0x40;
            }
            break;
        }
        break;
    case 1:
        switch (obj->velX2 & 3) {
        case 0:
            obj->velX += 8;
            if (obj->velX > 0x280) {
                obj->velX = 0x280;
            }
            break;
        case 1:
        slow:
            obj->velX -= 8;
            if (obj->velX < 0) {
                obj->velX = 0;
            }
            break;
        case 2:
            obj->velX += 8;
            if (obj->velX > 0x1C0) {
                obj->velX = 0x1C0;
            }
            break;
        case 3:
            obj->velX -= 8;
            if (obj->velX < 0x100) {
                obj->velX = 0x100;
            }
            break;
        }
        break;
    }
}

/* Alternate random and horizontal motion, reversing after contact. */
void x10_AltRandHorizMotionRev(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        *(s16 *)&obj->actionId = 0;
        obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
        Anim_ReloadCountdown(obj);
        obj->velX = 0x80;
        obj->timer = Rand() & 0x7F;
        obj->velX2 = Rand() & 3;
        if (!obj->subtype) {
            obj->originX = Rand() & 0xFF;
        } else {
            obj->originX = Rand() & 0x80;
        }
        break;
    case 1:
        Anim_Tick(obj);
        {
            s16 dx = obj->velX * g_CosTable256[obj->originZ] >> 12;
            s16 dy = obj->velX * g_SinTable[obj->originZ] >> 12;

            obj->xRef->w += dx * 256;
            obj->y.w += dy * 256;
        }
        if (obj->subtype == 0 && !((sp_FrameCount + sp_LoopIdx) & 15)) {
            s32 target = obj->originX;
            s32 heading = obj->originZ;
            u8 delta = target - heading;

            if (delta) {
                if (delta <= 128) {
                    if (delta >= 2) {
                        delta = 2;
                    }
                } else if (delta < 255) {
                    delta = 254;
                }
                obj->originZ = heading + delta;
                obj->originZ = *(u8 *)&obj->originZ;
            }
        }
        if (--obj->timer == -1) {
            obj->timer = Rand() & 0xBF;
            obj->substate2++;
            if ((u8)(obj->originZ - 64) > 128) {
                obj->originX = 0;
            } else {
                obj->originX = 128;
            }
        }
        if (x10_ProbeSidesIndicatedAngleReturn(obj, obj->originZ)) {
            *(s16 *)&obj->actionId = 2;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[2];
            Anim_ReloadCountdown(obj);
            obj->substate2 = 3;
        } else if (!obj->subtype) {
            s32 inRange;

            if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) > 90) {
                inRange = 0;
            } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 100) > 200) {
                inRange = 0;
            } else {
                inRange = (u16)(g_PlayerY - obj->y.h.i + 80) <= 160;
            }
            if (inRange) {
                obj->substate++;
                obj->substate2 = 0;
            }
        }
        if (!((sp_FrameCount + sp_LoopIdx) & 31)) {
            obj->velX2 = Rand() & 3;
        }
        x10_AdjustHorizSpeedSubtypeMotion(obj);
        break;
    case 2:
        Anim_Tick(obj);
        {
            s16 dx = obj->velX * g_CosTable256[obj->originZ] >> 12;
            s16 dy = obj->velX * g_SinTable[obj->originZ] >> 12;

            obj->xRef->w += dx * 256;
            obj->y.w += dy * 256;
        }
        if (obj->subtype == 0 && !((sp_FrameCount + sp_LoopIdx) & 15)) {
            s32 target = obj->originX;
            s32 heading = obj->originZ;
            u8 delta = target - heading;

            if (delta) {
                if (delta <= 128) {
                    if (delta >= 2) {
                        delta = 2;
                    }
                } else if (delta < 255) {
                    delta = 254;
                }
                obj->originZ = heading + delta;
                obj->originZ = *(u8 *)&obj->originZ;
            }
        }
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->timer = Rand() & 0xBF;
            if (!obj->subtype) {
                obj->originX = Rand() & 0xFF;
            } else {
                obj->originX = Rand() & 0x80;
            }
        }
        if (x10_ProbeSidesIndicatedAngleReturn(obj, obj->originZ)) {
            *(s16 *)&obj->actionId = 2;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[2];
            Anim_ReloadCountdown(obj);
            obj->substate2 = 3;
        } else if (!obj->subtype) {
            s32 inRange;

            if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) > 90) {
                inRange = 0;
            } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 100) > 200) {
                inRange = 0;
            } else {
                inRange = (u16)(g_PlayerY - obj->y.h.i + 80) <= 160;
            }
            if (inRange) {
                obj->substate++;
                obj->substate2 = 0;
            }
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            obj->velX = 0x100;
            obj->timer = 16;
            obj->substate2++;
            obj->originZ = (obj->originZ + 128) & 255;
            *(s16 *)&obj->actionId = 0;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->timer = Rand() & 0xBF;
        }
        {
            s16 dx = obj->velX * g_CosTable256[obj->originZ] >> 12;
            s16 dy = obj->velX * g_SinTable[obj->originZ] >> 12;

            obj->xRef->w += dx * 256;
            obj->y.w += dy * 256;
        }
        x10_ProbeSidesIndicatedAngleReturn(obj, obj->originZ);
        break;
    }
}

/* Steer toward the target, reverse on contact and stop tracking outside the player range. */
void x10_SteerTowardTargetRevOn(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        *(s16 *)&obj->actionId = 1;
        obj->anim = (*(void ***)((u8 *)obj + 0xA8))[1];
        Anim_ReloadCountdown(obj);
        /* The byte-offset store keeps the scratchpad loads after this update. */
        *(s16 *)((u8 *)obj + 0x7C) = Rand() & 3;
        {
            s32 target = Math_Atan2(sp_CameraX - obj->xRef->h.i, sp_CameraY - obj->y.h.i);
            s32 heading = obj->originZ;
            u8 delta = target - heading;

            if (delta) {
                if (delta <= 128) {
                    if (delta >= 2) {
                        delta = 2;
                    }
                } else if (delta < 255) {
                    delta = 254;
                }
                obj->originZ = heading + delta;
                obj->originZ = *(u8 *)&obj->originZ;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        {
            s16 dx = obj->velX * g_CosTable256[obj->originZ] >> 12;
            s16 dy = obj->velX * g_SinTable[obj->originZ] >> 12;

            obj->xRef->w += dx * 256;
            obj->y.w += dy * 256;
        }
        {
            s32 target = Math_Atan2(sp_CameraX - obj->xRef->h.i, sp_CameraY - obj->y.h.i);
            s32 heading = obj->originZ;
            u8 delta = target - heading;

            if (delta) {
                if (delta <= 128) {
                    if (delta >= 2) {
                        delta = 2;
                    }
                } else if (delta < 255) {
                    delta = 254;
                }
                obj->originZ = heading + delta;
                obj->originZ = *(u8 *)&obj->originZ;
            }
        }
        if (x10_ProbeSidesIndicatedAngleReturn(obj, obj->originZ)) {
            *(s16 *)&obj->actionId = 2;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[2];
            Anim_ReloadCountdown(obj);
            obj->substate2 = 2;
        } else {
            s32 inRange;

            if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) > 90) {
                inRange = 0;
            } else if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 100) > 200) {
                inRange = 0;
            } else {
                inRange = (u16)(g_PlayerY - obj->y.h.i + 80) <= 160;
            }
            if (!inRange) {
                obj->substate = 0;
                obj->substate2 = 1;
                obj->timer = Rand() & 0xBF;
                *(s16 *)&obj->actionId = 0;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
                Anim_ReloadCountdown(obj);
            }
        }
        switch (obj->velX2 & 3) {
        case 0:
            obj->velX += 8;
            if (obj->velX > 0x200) {
                obj->velX = 0x200;
            }
            break;
        case 1:
            obj->velX -= 8;
            if (obj->velX < 0x100) {
                obj->velX = 0x100;
            }
            break;
        case 2:
            obj->velX += 8;
            if (obj->velX > 0x180) {
                obj->velX = 0x180;
            }
            break;
        case 3:
            obj->velX += 8;
            if (obj->velX > 0x280) {
                obj->velX = 0x280;
            }
            break;
        }
        break;
    case 2:
        if (Anim_Tick(obj)) {
            obj->velX = 0x100;
            obj->timer = 16;
            obj->substate2++;
            obj->originZ = (obj->originZ + 128) & 255;
            *(s16 *)&obj->actionId = 1;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[1];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 1;
            obj->timer = Rand() & 0xBF;
        }
        {
            s16 dx = obj->velX * g_CosTable256[obj->originZ] >> 12;
            s16 dy = obj->velX * g_SinTable[obj->originZ] >> 12;

            obj->xRef->w += dx * 256;
            obj->y.w += dy * 256;
        }
        x10_ProbeSidesIndicatedAngleReturn(obj, obj->originZ);
        break;
    }
}

/* Animate the falling sprite and rotate it according to its facing. */
void x10_AnimFallingSpriteRotFacing(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->velY = -0x400;
        obj->moveTable = g_MoveTableBounceC;
        *(s16 *)&obj->actionId = 4;
        obj->rot = 0;
        obj->dirFlags &= 1;
        obj->substate2++;
        obj->anim = (*(void ***)((u8 *)obj + 0xA8))[4];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 0x40;
        if (obj->velY > 0x400) {
            obj->velY = 0x400;
        }
        obj->y.w += obj->velY * 256;
        break;
    }
    if (obj->dirFlags & 1) {
        obj->rot = (obj->rot + 20) & 0xFF;
    } else {
        obj->rot = (obj->rot - 20) & 0xFF;
    }
}

extern void **x10_subtypeAnimPtrs[];

/* Initialize the moving sprite, dispatch tracking and falling, and restore its saved position. */
void x10_InitMoveSpriteDispatchTracking(Obj *obj) {
    s16 *saved = (s16 *)((u8 *)obj + 0xB4);
    u8 state;
    void **anims;
    s32 next;
    s16 width;

    switch (obj->state) {
    case 0:
        if (g_EvilPigsDefeated & 0x40) {
            Actor_FreeEnemy(obj);
            break;
        }
        obj->variant = obj->subtype;
        saved[0] = obj->xRef->h.i;
        saved[1] = obj->y.h.i;
        /* Keep the subtype and state loads immediately after saving the last coordinate. */
        do {
            saved[2] = obj->xRef2->h.i;
            obj->originZ = 0;
            obj->rot = 0;
            next = obj->state + 1;
            anims = x10_subtypeAnimPtrs[obj->subtype];
            width = 8;
            obj->state = next;
        } while (0);
        obj->boxW = 16;
        obj->boxH = 16;
        obj->depth = -9;
        obj->boxHalfW = width;
        obj->boxHalfH = width;
        obj->tpage = 5;
        obj->renderFlags = 0;
        *(void ***)((u8 *)obj + 0xA8) = anims;
        obj->model = sp_ExtraSpriteModels[0];
        *(s16 *)&obj->actionId = 0;
        obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x10_AltRandHorizMotionRev(obj);
            break;
        case 1:
            x10_SteerTowardTargetRevOn(obj);
            break;
        }
        if ((u8)(obj->originZ - 64) < 128) {
            obj->dirFlags = 1;
            obj->rot = (obj->originZ + 128) & 255;
        } else {
            obj->dirFlags = 0;
            obj->rot = obj->originZ;
        }
        obj->wallFlags = 0;
        obj->hitFlag = 0;
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 1:
            state = obj->substate2;
            switch (state) {
            case 0:
                obj->depth = -7;
                obj->groundState = 0;
                obj->variant = obj->subtype;
                obj->substate2++;
                *(s16 *)&obj->actionId = 3;
                obj->anim = (*(void ***)((u8 *)obj + 0xA8))[3];
                Anim_ReloadCountdown(obj);
                break;
            case 1:
                break;
            case 2:
                obj->substate2 = state + 1;
                break;
            }
            break;
        case 0:
        case 2:
            x10_AnimFallingSpriteRotFacing(obj);
            if (!obj->inView) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        obj->depth = -9;
        obj->fixedDepth = 0;
        obj->xRef->h.i = saved[0];
        obj->y.h.i = saved[1];
        obj->xRef2->h.i = saved[2];
        obj->state++;
        break;
    case 4:
        if (!((sp_FrameCount + sp_LoopIdx) & 15) && !Obj_IsVisible(obj)) {
            obj->active = 1;
            obj->wallFlags = 0;
            obj->hitFlag = 0;
            obj->originZ = 0;
            obj->originX = 0;
            obj->velX2 = 0;
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            *(s16 *)&obj->actionId = 0;
            obj->anim = (*(void ***)((u8 *)obj + 0xA8))[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}
