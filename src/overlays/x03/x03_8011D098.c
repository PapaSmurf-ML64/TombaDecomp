#include "common.h"

s32 Contact_TestBoxOverlapB(u8 *, u8 *);

extern u8 g_X03TriggerFlagsC[];
extern u8 g_X03TriggerFlagsB[];
extern u8 g_X03TriggerFlagsA[];

/* Move the object in depth, trigger its event, then restore the saved state. */
void x03_MoveObjInDepthTrigger(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        g_PlayerWork[8] = obj->active;
        obj->active = 2;
        obj->rot = 0;
        obj->velX2 = 180;
        obj->velY2 = 0;
        obj->groundState = 0;
        obj->wallFlags = 0;
        obj->contactState = 0;
        obj->pad9F[0] = 0;
        obj->ledgeFall = 0;
        obj->hitFlag = 0;
        obj->slopeState = 2;
        obj->dirFlags &= 1;
        common_SetHudAnimIfChanged(obj, 0x2B);
        OBJ_SAVED_POS_Z(obj) = obj->xRef2->h.i;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        obj->xRef2->h.i++;
        if ((obj->velX2 -= 2) == 0) {
            common_SetHudAnimIfChanged(obj, 0x2C);
            obj->inView = 0;
            obj->depth = 0;
            obj->groundState = 0;
            obj->wallFlags = 0;
            obj->contactState = 0;
            obj->pad9F[0] = 0;
            obj->velX2 = 180;
            obj->moveSpeed = 0;
            obj->velY2 = 0;
            *(s16 *)(g_PlayerWork + 0x20) = 0;
            obj->wallContact = 2;
            obj->timer = 60;
            obj->slopeState = 0;
            obj->substate2++;
            switch (obj->limitY) {
            case 37:
                if (g_EvStormyPigBag != 0xFF) {
                    Inventory_Add(37, 1, 1);
                    obj->timer = 60;
                    obj->substate2 = 4;
                }
                break;
            case 7:
                if (!g_X03TriggerFlagsC[0]) {
                    Inventory_Add(7, 1, 1);
                    g_X03TriggerFlagsC[0] = 1;
                }
                break;
            case 8:
                if (!g_X03TriggerFlagsC[1]) {
                    Inventory_Add(31, 1, 1);
                    g_X03TriggerFlagsC[1] = 1;
                }
                break;
            case 9:
                if (!g_X03TriggerFlagsB[0]) {
                    Inventory_Add(103, 1, 1);
                    g_X03TriggerFlagsB[0] = 1;
                }
                break;
            case 55:
                if (!g_X03TriggerFlagsA[0]) {
                    Inventory_Add(55, 1, 1);
                    g_X03TriggerFlagsA[0] = 1;
                }
                break;
            default:
                Inventory_Add(7, 1, 1);
                break;
            }
        }
        break;
    case 2:
        if (--obj->timer <= 0) {
            obj->inView = 1;
            obj->depth = -20;
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef2->h.i--;
        if ((obj->velX2 -= 2) <= 0) {
            obj->substate2 = 9;
        }
        break;
    case 4:
        if (--obj->timer <= 0) {
            Audio_InvalidateAndRestart(0x1D, 0);
            obj->timer = 200;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer <= 0) {
            Audio_StartUncachedEntry(0x1E, 0, 0);
            obj->timer = 200;
            obj->substate2 = 2;
        }
        break;
    case 6:
        obj->moveSpeed = 0;
        obj->slopeState = 1;
        common_SetHudAnimIfChanged(obj, 0x42);
        Sound_PlayGetChannel(0x20);
        obj->statusFlags = 1;
        obj->timer = 120;
        obj->substate2++;
        break;
    case 7:
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->timer = 60;
            obj->substate2 = 0;
        }
        break;
    case 9:
        Anim_Tick(obj);
        obj->xRef2->h.i = OBJ_SAVED_POS_Z(obj);
        obj->depth = -8;
        obj->active = g_PlayerWork[8];
        obj->groundState = 0;
        obj->slopeState = 0;
        obj->wallContact = 0;
        obj->moveSpeed = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        break;
    }
}

/* Run animation 0x42 for two timed phases, then restore the initial rotation. */
void x03_RunAnim42TwoTimed(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->moveSpeed = 0;
        obj->slopeState = 1;
        common_SetHudAnimIfChanged(obj, 0x42);
        Sound_PlayGetChannel(0x20);
        obj->statusFlags = 1;
        obj->timer = 120;
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 2:
        common_WrapTurnByteAngle(obj);
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->moveSpeed = 0;
            obj->actionId = 0;
            obj->statusFlags = 0;
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            obj->state = 1;
            obj->substate = 0x20;
            obj->substate2 = 0;
        }
        break;
    }
}

s32 Coll_ClampOrProbeCeiling(Obj *obj);
void common_ClearHudActionState(Obj *obj);

#ifdef VERSION_JP
#define JP_AIR_FALL_RESET(o) \
    do { \
        (o)->groundState = 2; \
        (o)->actionId = 1; \
        (o)->rotX = 0; \
        (o)->rotY = ((o)->dirFlags & 1) ? 240 : 16; \
        (o)->rot = 0; \
        (o)->timer = 10; \
        (o)->substate = 2; \
        (o)->substate2 = 3; \
    } while (0)
#endif

/* Check the airborne reaction triggers. */
void x03_CheckAirborneReactTriggers(Obj *obj) {
    if (Coll_ClampOrProbeCeiling(obj) != 0) {
#ifdef VERSION_JP
        JP_AIR_FALL_RESET(obj);
#else
        obj->groundState = 2;
        obj->actionId = 1;
        common_ClearHudActionState(obj);
        obj->substate = 2;
        obj->substate2 = 3;
#endif
    }
    if (obj->velY2 > 0) {
#ifdef VERSION_JP
        JP_AIR_FALL_RESET(obj);
#else
        obj->groundState = 2;
        obj->actionId = 1;
        common_ClearHudActionState(obj);
        obj->substate = 2;
        obj->substate2 = 3;
#endif
    }
}

extern void common_ReleaseAndResetAction(Obj *);
void common_SelectActionFromContact(Obj *, s32);

/* Launch the object, rotate it in flight and check for contact after a delay. */
void x03_LaunchObjRotInFlight(Obj *obj) {
    s32 angle, next;

    switch (obj->substate2) {
    case 0:
        obj->velX2 = (obj->dirFlags & 1) ? 512 : -512;
        obj->velY2 = -1536;
        obj->timer = 20;
        obj->substate2++;
        /* fall through */
    case 1:
#ifndef VERSION_JP
        if (!obj->invulnTimer) {
            obj->active = 1;
        } else {
            obj->active = 3;
        }
#endif
        common_SetHudAnimIfChanged(obj, 0x39);
        Sound_Play(0x23, 0x24);
        common_ReleaseAndResetAction(obj);
        break;
    case 2:
        obj->xRef->w += g_GameState.windX * 256;
        obj->y.w += g_GameState.windY * 256;
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (Coll_ClampOrProbeCeiling(obj) != 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->groundState = 2;
            obj->actionId = 1;
            common_ClearHudActionState(obj);
            obj->substate = 2;
            obj->substate2 = 3;
#endif
        }
        if (obj->velY2 > 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->groundState = 2;
            obj->actionId = 1;
            common_ClearHudActionState(obj);
            obj->substate = 2;
            obj->substate2 = 3;
#endif
        }
        if (Anim_Tick(obj)) {
            common_SetHudAnimIfChanged(obj, 0x10);
            obj->substate2 = 3;
        }
        break;
    case 3:
        obj->xRef->w += g_GameState.windX * 256;
        obj->y.w += g_GameState.windY * 256;
        angle = obj->rot;
        if (obj->dirFlags & 1) {
            next = angle - 16;
        } else {
            next = angle + 16;
        }
        next &= 255;
        obj->rot = next;
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += (obj->velY2 += 64) * 256;
        if (Coll_ClampOrProbeCeiling(obj) != 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->groundState = 2;
            obj->actionId = 1;
            common_ClearHudActionState(obj);
            obj->substate = 2;
            obj->substate2 = 3;
#endif
        }
        if (obj->velY2 > 0) {
#ifdef VERSION_JP
            JP_AIR_FALL_RESET(obj);
#else
            obj->groundState = 2;
            obj->actionId = 1;
            common_ClearHudActionState(obj);
            obj->substate = 2;
            obj->substate2 = 3;
#endif
        }
        break;
    }
    if (--obj->timer <= 0) {
        obj->timer = 0;
        /* Reuse the held-object slot for the hit result. */
        g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(obj, 0);
        if (obj->contactState) {
            g_PlayerWork[8] = 0;
            *(s16 *)(g_PlayerWork + 0x20) = 0;
            obj->actionId = 0;
            obj->groundState = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->moveSpeed = 0;
            common_SelectActionFromContact(obj, (s32)g_LinkedObj == 1);
        }
    }
}

void common_PlayerKnockbackAirSpin(Obj *);

/* Launch sideways, rotate for twenty ticks, then fall and reverse on contact. */
void x03_LaunchSidewaysRotTwentyTicks(Obj *obj) {
    s32 angle, next;

    switch (obj->substate2) {
    case 0:
        obj->velX2 = (obj->dirFlags & 1) ? -512 : 512;
        obj->groundState = 1;
        obj->velY2 = 0;
        obj->timer = 20;
        obj->substate2++;
        /* fall through */
    case 1:
        obj->inView = 1;
        common_SetHudAnimIfChanged(obj, 0x39);
        Sound_Play(0x23, 0x24);
        Sound_PlayGetChannel(0x1F);
        common_ReleaseAndResetAction(obj);
        obj->dirFlags ^= 1;
        g_PlayerWork[8] = g_GameState.paused;
        Effect_Spawn(3, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        break;
    case 2:
        obj->xRef->w += g_GameState.windX * 256;
        obj->y.w += g_GameState.windY * 256;
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        if (Anim_Tick(obj)) {
            common_SetHudAnimIfChanged(obj, 0x10);
            obj->substate2 = 3;
        }
        break;
    case 3:
        obj->xRef->w += g_GameState.windX * 256;
        obj->y.w += g_GameState.windY * 256;
        angle = obj->rot;
        if (obj->dirFlags & 1) {
            next = angle - 16;
        } else {
            next = angle + 16;
        }
        next &= 255;
        obj->rot = next;
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        if (--obj->timer <= 0) {
            obj->substate2++;
        }
        if (!g_PlayerWork[8]) {
            if (obj->velY2 > 0) {
                g_PlayerWork[8] = 0;
                obj->groundState = 2;
                obj->actionId = 1;
                obj->state = 1;
#ifdef VERSION_JP
                obj->rotX = 0;
                obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
                obj->rot = 0;
                obj->timer = 10;
#else
                common_ClearHudActionState(obj);
#endif
                obj->substate = 2;
                obj->substate2 = 3;
                obj->substate3 = 0;
            }
            if (Coll_ClampOrProbeCeiling(obj)) {
                g_PlayerWork[8] = 0;
                obj->groundState = 2;
                obj->actionId = 1;
                obj->state = 1;
#ifdef VERSION_JP
                obj->rotX = 0;
                obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
                obj->rot = 0;
                obj->timer = 10;
#else
                common_ClearHudActionState(obj);
#endif
                obj->substate = 2;
                obj->substate2 = 3;
                obj->substate3 = 0;
            }
        }
        break;
    case 4:
        obj->xRef->w += g_GameState.windX * 256;
        obj->y.w += g_GameState.windY * 256;
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        if ((obj->velY2 += 64) > 1664) {
            obj->velY2 = 1664;
        }
        Coll_ProbeAwayFromCam(obj);
        if (obj->hitFlag || Coll_ProbeGroundThreePoints(obj, 0, 0)) {
            obj->groundState = 0;
            obj->substate3 = 0;
            obj->dirFlags ^= 1;
            obj->substate2++;
        }
        if (!g_PlayerWork[8]) {
            if (Coll_ClampOrProbeCeiling(obj)) {
                g_PlayerWork[8] = 0;
                obj->groundState = 2;
                obj->actionId = 1;
                obj->state = 1;
#ifdef VERSION_JP
                obj->rotX = 0;
                obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
                obj->rot = 0;
                obj->timer = 10;
#else
                common_ClearHudActionState(obj);
#endif
                obj->substate = 2;
                obj->substate2 = 3;
                obj->substate3 = 0;
            }
            if (obj->velY2 > 0) {
                g_PlayerWork[8] = 0;
                obj->groundState = 2;
                obj->actionId = 1;
                obj->state = 1;
#ifdef VERSION_JP
                obj->rotX = 0;
                obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
                obj->rot = 0;
                obj->timer = 10;
#else
                common_ClearHudActionState(obj);
#endif
                obj->substate = 2;
                obj->substate2 = 3;
                obj->substate3 = 0;
            }
        }
        break;
    case 5:
        common_PlayerKnockbackAirSpin(obj);
        break;
    }
}

/* Start the action, advance after a countdown, and rotate according to facing. */
void x03_StartActionAdvanceCountdownRot(Obj *obj) {
    s32 angle;

    switch (obj->substate2) {
    case 0:
        common_SetHudAnimIfChanged(obj, 0x37);
        obj->timer = 8;
        common_ReleaseAndResetAction(obj);
        break;
    case 2:
        if (--obj->timer <= 0) {
            common_SetHudAnimIfChanged(obj, 0x10);
            obj->substate2++;
        }
        break;
    case 3:
        angle = obj->rot;
        {
            s32 next;

            if (!(obj->dirFlags & 1)) {
                next = angle - 16;
            } else {
                next = angle + 16;
            }
            angle = next;
        }
        obj->rot = angle & 255;
        break;
    }
}

typedef struct {
    u32 tag, color;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} X03Quad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    s8 x, y;
} X03Part;

/* Round each projection separately and add the origin first. */
#define X03_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Draw the scaled, rotated parts of the current frame, mirrored by facing. */
void x03_DrawSpriteParts(Obj *obj) {
    X03Quad *quad;
    X03Part *part;
    /* Keep the frame in a1 while reloading the base for the part offset. */
    register s16 *frame __asm__("a1");
    s32 screen;
    s16 x, y;
    s16 dx, dy, width, height;
    u16 back, angle;
    u32 scale;

    Gte_ProjectObject(obj, &sp_ProjXY, &sp_ProjZ);
    screen = sp_ProjXY;
    x = screen;
    y = screen >> 16;
    frame = (s16 *)obj->model;
    frame += *(u16 *)obj->anim * 2;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    part = (X03Part *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    do {
        quad = (X03Quad *)sp_NextPrim;
        /* Signed scale tests followed by unsigned reads preserve the part
           pointer's stack slot. Unscaled offsets use unsigned loads. */
        if (*(s8 *)&obj->actionFlag) {
            scale = obj->actionFlag;
            dx = part->x * scale >> 8;
            width = part->width * scale >> 8;
        } else {
            dx = (s8)*(u8 *)&part->x;
            width = part->width;
        }
        if (*(s8 *)&obj->ceilingHitSide) {
            scale = obj->ceilingHitSide;
            dy = part->y * scale >> 8;
            height = part->height * scale >> 8;
        } else {
            dy = (s8)*(u8 *)&part->y;
            height = part->height;
        }
        if (obj->dirFlags & 1) {
            quad->x0 = X03_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            quad->y0 = X03_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x1 = X03_PROJECT(x, g_CosTable256, (dx + width), -dy, angle, 64);
            quad->y1 = X03_PROJECT(y, g_SinTable, (dx + width), -dy, angle, 64);
            quad->x2 = X03_PROJECT(x, g_CosTable256, -dx, (dy + height), back, 64);
            quad->y2 = X03_PROJECT(y, g_SinTable, -dx, (dy + height), back, 64);
            quad->x3 = X03_PROJECT(x, g_CosTable256, (dx + width), (dy + height), angle, 192);
            quad->y3 = X03_PROJECT(y, g_SinTable, (dx + width), (dy + height), angle, 192);
        } else {
            dx = -(dx + width);
            quad->x1 = X03_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            quad->y1 = X03_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            quad->x0 = X03_PROJECT(x, g_CosTable256, (dx + width), -dy, angle, 64);
            quad->y0 = X03_PROJECT(y, g_SinTable, (dx + width), -dy, angle, 64);
            quad->x3 = X03_PROJECT(x, g_CosTable256, -dx, (dy + height), back, 64);
            quad->y3 = X03_PROJECT(y, g_SinTable, -dx, (dy + height), back, 64);
            quad->x2 = X03_PROJECT(x, g_CosTable256, (dx + width), (dy + height), angle, 192);
            quad->y2 = X03_PROJECT(y, g_SinTable, (dx + width), (dy + height), angle, 192);
        }
        if (Gfx_IsQuadOnScreen((u8 *)quad)) {
            ((u8 *)quad)[7] = 0x2D;
            if (obj->renderFlags >> 7) {
                ((u8 *)quad)[7] |= 2;
            } else {
                ((u8 *)quad)[7] &= ~2;
            }
            quad->uv0 = part->uv0;
            quad->uv1 = part->uv1;
            quad->uv2 = part->uv2;
            quad->uv3 = part->uv3;
            ((u16 *)&quad->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) {
                ((u16 *)&quad->uv0)[1] = obj->clut;
            }
            if (obj->fixedDepth) {
                Gfx_AddPrimAtZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
            } else {
                Gfx_AddPrimAtOffsetZ(&quad->tag, sp_CurFrameBuffer + 16, sp_ProjZ, obj->depth, 0x9000000);
            }
            sp_NextPrim += sizeof(X03Quad);
        }
        part++;
    } while (--sp_RenderTemp);
}

#undef X03_PROJECT


/* Run the object-pair handler. */
void x03_ContactSeparateSideOrTop(Obj *obj, Obj *other) {
    Contact_SeparateSideOrTopImpulse(obj, other);
}

/* Run the hit reaction, clear the scratch counter, and copy the facing flag. */
void x03_RunHitReactClearScratch(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        Contact_ApplyResponseA((u8 *)obj, (u8 *)other);
        facing = obj->dirFlags;
        sp_ScanCount = 0;
        other->dirFlags = facing & 1;
    }
}


/* Record the collision offset and the second object on contact. */
void x03_RecordCollOffsetSecondObj(Obj *obj, Obj *other) {
    other->scriptControl = 0;
    if ((s16)Contact_TestPointPushOutA((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->contactState = 4;
        offset = sp_ContactOffset;
        obj->workC = 0;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        sp_ContactObj = other;
        obj->workB = offset;
    }
}

/* Run the object-pair handler. */
void x03_ContactSeparateMinAxis(Obj *obj, Obj *other) {
    Contact_SeparateMinAxis(obj, other);
}

/* Run the hit reaction, clear the scratch counter, and copy the facing flag. */
void x03_RunHitReactClearScratch2(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        Contact_ApplyResponseA((u8 *)obj, (u8 *)other);
        facing = obj->dirFlags;
        sp_ScanCount = 0;
        other->dirFlags = facing & 1;
    }
}


/* Record the contact offset and mark the linked object. */
void x03_RecordContactOffsetMarkLinked(Obj *obj, Obj *other) {
    if ((s16)Contact_TestPointPushOutB((u8 *)obj, (u8 *)other)) {
        Obj *linked;
        s16 height;
        u16 facing;

        obj->contactState = 1;
        obj->workB = sp_ContactOffset;
        height = other->boxHalfH;
        obj->velY2 = 0;
        obj->workC = -(height >> 1);
        linked = *(Obj **)((u8 *)other + 0x28);
        linked->hitFlag = 1;
        facing = obj->dirFlags;
        sp_ScanCount = 0;
        sp_ContactObj = other;
        linked->dirFlags = facing & 1;
    }
}


/* Start the contact reaction when the objects overlap and contact is enabled. */
void x03_StartContactReactObjsOverlap(Obj *obj, Obj *other) {
    s32 dx;
    s32 dy;
    s32 left;
    s32 top;
    s32 x;
    s32 otherX;

    if (obj->active & 2) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    dx = (u16)obj->xRef->h.i - (u16)other->xRef->h.i;
    left = (u16)other->boxHalfW + (u16)obj->boxHalfW;
    if ((u16)(dx + left) > other->boxW + obj->boxW) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    top = (u16)other->boxHalfH + (u16)obj->boxHalfH;
    if ((u16)(dy + top) > obj->boxH + other->boxH) {
        return;
    }
#ifndef VERSION_JP
    if (*(u8 *)0x1F8001A4 == 0)
#endif
    {
        obj->active = 2;
        otherX = other->xRef->h.i;
        x = obj->xRef->h.i;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
#ifndef VERSION_JP
        obj->fastFallFlag = 1;
#endif
        obj->dirFlags = x < otherX;
        Contact_DecTimer98((u8 *)obj, 2);
        *(s16 *)0x1F80019E = 0;
    }
}

/* Link the other object on contact and preserve its facing for nonzero subtypes. */
void x03_LinkObjOnContactFacing(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->actionId) {
    case 1:
        if (hit < 3) {
            u8 subtype = other->subtype;

            other->active = 4;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->hitFlag = 0;
            if (subtype) {
                other->limitY = other->dirFlags;
            }
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->actionId = 2;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
        if (!(other->active & 2)) {
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (!sp_ContactBlocked && !(obj->active & 2)) {
#endif
                s32 otherX, x;
                obj->active = 2;
                otherX = other->xRef->h.i;
                x = obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = x < otherX;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->active != 3) {
            s32 x = obj->xRef->h.i;
            s32 otherX = other->xRef->h.i;

            other->active = 3;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->hitFlag = 0;
            other->limitY = otherX < x;
        }
        break;
    }
}

/* Select the hit state and facing for the second object on contact. */
void x03_SelectHitStateFacingSecond(Obj *obj, Obj *other) {
    s32 result;
    u16 facing;

    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        other->limitY = obj->dirFlags & 1;
        result = Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 1) {
                if (other->subtype == 0) {
                    other->active = 2;
                } else {
                    other->active = 3;
                }
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
            } else {
                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->active = 2;
                facing = obj->dirFlags;
                other->state = 2;
                other->substate = 2;
                other->substate2 = 0;
                other->dirFlags = 1 - (facing & 1);
            }
        }
        sp_ScanCount = 0;
    }
}

/* Skip subtype 4 and mark the other object before a contact reaction. */
void x03_SkipSubtype4MarkObj(Obj *obj, Obj *other) {
    s32 hit;

    if (other->subtype == 4) {
        return;
    }
    hit = (s16)Contact_ClassifyWithMargin(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->actionId) {
    case 1:
        if (hit < 3) {
            other->active = 4;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->hitFlag = 0;
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->actionId = 2;
            break;
        }
        /* fall through */
    case 0:
    case 3:
        if (!(other->active & 2)) {
            other->hitFlag = 8;
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (!sp_ContactBlocked && !(obj->active & 2)) {
#endif
                s32 otherX, x;
                obj->active = 2;
                otherX = other->xRef->h.i;
                x = obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = x < otherX;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->active != 3) {
            s32 x = obj->xRef->h.i;
            s32 otherX = other->xRef->h.i;

            other->active = 3;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->hitFlag = 0;
            other->limitY = otherX < x;
        }
        break;
    }
}

extern u8 g_EvWhereDidIComeFrom;

/* Activate the second object on overlap and choose its next state from the progress flag. */
void x03_ActivateSecondObjOnOverlap(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapC(a, b) != -1) {
        if (g_EvWhereDidIComeFrom != 0) {
            b[4] = 3;
        } else {
            b[6] = 2;
        }
        b[0] = 2;
    }
}

/* Mark the second object and spawn an effect when their collision boxes overlap. */
void x03_MarkSecondObjSpawnEffect(Obj *obj, Obj *other) {
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) >= 91) {
        return;
    }
    if ((u16)((obj->xRef->h.i - other->xRef->h.i) + (other->boxHalfW + obj->boxHalfW)) > other->boxW + obj->boxW) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->boxHalfH + other->boxHalfH)) > obj->boxH + other->boxH) {
        return;
    }
    other->active = 2;
    other->scriptControl = 1;
    Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

/* Select the contact code from the other object's subtype within reach. */
void x03_SelectContactCodeObjsSubtype(Obj *obj, Obj *other) {
    u16 delta = obj->z.h.i - other->xRef2->h.i + 60;

    if (delta > 120) {
        return;
    }
    delta = obj->x.h.i - other->xRef->h.i;
    if (delta > 90) {
        return;
    }
    if ((u16)(obj->y.h.i - other->y.h.i + 64) > 128) {
        return;
    }
    switch (other->subtype) {
    case 0:
        obj->padA8[0] = 1;
        break;
    case 4:
        obj->padA8[0] = 7;
        break;
    case 8:
        obj->padA8[0] = 11;
        break;
    case 10:
        obj->padA8[0] = 2;
        break;
    }
}

/* Start the hit reaction when neither the object nor scratch state blocks it. */
void x03_StartHitReactNeitherObj(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->active & 2) && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#else
    if (!(obj->active & 2) && !sp_ContactBlocked && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other)) {
#endif
        s32 other_x;
        s32 x;

        obj->active = 2;
        other_x = other->xRef->h.i;
        x = obj->xRef->h.i;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->dirFlags = x < other_x;
        Contact_DecTimer98((u8 *)obj, 1);
    }
}

/* Set the timed reaction and its motion after a qualifying contact. */
void x03_SetTimedReactMotionContact(Obj *obj, Obj *other) {
    other->hitFlag = 0;
#ifdef VERSION_JP
    if (obj->active != 2 && obj->contactState == 0 &&
        (s16)Coll_ClassifyBox(obj, other) == 3) {
        s16 velocity;
#else
    if (obj->active != 2 && obj->contactState == 0 &&
        (s16)Coll_ClassifyBox(obj, other) == 3 && sp_ContactBlocked == 0) {
        s16 velocity;

        Pad_StartVibration(0, 0, 255, 4);
#endif
        other->hitFlag = 1;
        obj->substate = 0x33;
        obj->state = 1;
        obj->substate2 = 1;
        obj->timer = 20;
        if (other->subtype == 0) {
            obj->velX2 = 0x200;
            velocity = -0x600;
        } else {
            obj->velX2 = 0x180;
            velocity = -0x980;
        }
        obj->velY2 = velocity;
        sp_ScanCount = 0;
    }
}


/* Run the object-pair handler when the second object has no child. */
void x03_ContactClassifyTopIfNoChild(Obj *obj, Obj *other) {
    if (other->child == NULL) {
        Contact_ClassifyTopFirst(obj, other);
    }
}

/* Record a contact and set up the linked object's facing and trigger. */
void x03_RecordContactSetUpLinked(Obj *obj, Obj *other) {
    if (other->child == NULL && (s16)Contact_TestPointPushOutA((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->contactState = 4;
        offset = sp_ContactOffset;
        /* This contact state uses the field as a signed sentinel. */
        *(s16 *)&obj->workC = -3;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        obj->workB = offset;
        other->onFlaggedCell = 2;
        facing = obj->dirFlags;
        sp_ContactObj = other;
        other->dirFlags = facing & 1;
    }
}

/* Run the hit reaction and set the second object's facing on contact. */
void x03_RunHitReactSetSecond(Obj *obj, Obj *other) {
    if (other->child == NULL && (s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;

        Contact_ApplyResponseA((u8 *)obj, (u8 *)other);
        if (obj->type != 1) {
            u16 flags = obj->dirFlags;

            if (flags < 4) {
                facing = flags & 1;
            } else {
                facing = 3;
            }
        } else {
            facing = obj->dirFlags & 1;
        }
        other->dirFlags = facing;
        sp_ScanCount = 0;
    }
}

/* Choose the hit reaction by variant and reverse facing on a launch. */
void x03_ChooseHitReactVariantRev(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) == -1) {
        return;
    }
    other->limitY = obj->dirFlags & 1;
    if (other->animSelect) {
        if (other->workA) {
            hit = Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other);
            if (hit) {
                if (hit == 2) {
                    other->onFlaggedCell = 5;
                } else if (obj->type == 0 || obj->type == 5) {
                    if (obj->health == 1) {
                        other->onFlaggedCell = 1;
                    } else {
                        other->onFlaggedCell = 2;
                    }
                } else {
                    other->onFlaggedCell = 2;
                }
                other->active = 3;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
            }
        } else {
            hit = Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other);
            if (hit) {
                if (hit == 1) {
                    other->active = 3;
                    other->state = 2;
                    other->substate = 0;
                    other->substate2 = 0;
                } else {
                    u16 facing;

                    common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                    other->active = 2;
                    facing = obj->dirFlags;
                    other->state = 2;
                    other->substate = 2;
                    other->substate2 = 0;
                    other->dirFlags = 1 - (facing & 1);
                }
            }
        }
    } else if (Contact_AdjustTargetTimer((u8 *)obj, (u8 *)other) && !other->health && other->active != 5) {
#ifndef VERSION_JP
        if (other->subtype == 3) {
            u16 facing;

            common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
            other->active = 2;
            facing = obj->dirFlags;
            other->state = 2;
            other->substate = 2;
            other->substate2 = 0;
            other->dirFlags = 1 - (facing & 1);
        } else
#endif
        {
            other->active = 3;
            other->onFlaggedCell = 0;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
        }
    }
    sp_ScanCount = 0;
}

/* Link the second object only for contact result 2 and a nonzero variant. */
void x03_LinkSecondObjContactResult(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

    if (hit == -1) {
        return;
    }
    if (!other->animSelect) {
        goto contact;
    }
    switch (obj->actionId) {
    case 1:
        if (hit == 2) {
            other->active = 2;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->dirFlags = obj->dirFlags & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->actionId = 2;
            Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
contact:
        if (!(other->active & 2)) {
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (!sp_ContactBlocked && !(obj->active & 2)) {
#endif
                s32 otherX, x;
                obj->active = 2;
                otherX = other->xRef->h.i;
                x = obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = x < otherX;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->active != 3) {
            s32 x, otherX;

            other->active = 3;
            x = obj->xRef->h.i;
            otherX = other->xRef->h.i;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->limitY = otherX < x;
        }
        break;
    }
}

/* Run the hit reaction when the object-pair check succeeds. */
void x03_ContactOverlapBApplyResponse(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapB(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
    }
}

void Contact_ResolveDepthOverlap(Obj *, Obj *);

/* Select the object-pair handler by type when the second object has no child. */
void x03_SelectObjPairHandlerType(Obj *obj, Obj *other) {
    if (other->child == 0) {
        u8 type = obj->dispatchList;
        if (type == 2 && obj->type == type) {
            Contact_ResolveDepthOverlap(obj, other);
        } else {
            Contact_SeparateMinAxisStateful(obj, other);
        }
    }
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void x03_ClearScratchCounterOnSuccessful(Obj *obj, Obj *other) {
    if (other->child == 0 && (s16)Contact_SeparateMinAxisStateful(obj, other)) {
        sp_ScanCount = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void x03_ContactStatefulClearScratch(Obj *obj, Obj *other) {
    if ((s16)Contact_SeparateMinAxisStateful(obj, other)) {
        sp_ScanCount = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void x03_ContactStatefulClearScratch2(Obj *obj, Obj *other) {
    if ((s16)Contact_SeparateMinAxisStateful(obj, other)) {
        sp_ScanCount = 0;
    }
}

extern u8 x03_frameHitboxes[][4];

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 x03_AdvanceAnimReportRepeatFlagged(Obj *obj) {
    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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

/* Step the frame and apply its offset, mirroring the horizontal component. */
s32 x03_StepFrameApplyOffsetMirror(Obj *obj) {
    Frame8 *frame;
    u16 flags;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        flags = frame->duration;
        switch (flags & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                /* Keep the signed step in a1 and the unsigned magnitude in a2. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
                offset = ((Frame8 *)obj->anim)->offset;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->dirFlags & 1) {
                    dx = -amount;
                }
                obj->xRef->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                /* Keep the signed step in a1 and the unsigned magnitude in a2. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
                offset = ((Frame8 *)obj->anim)->offset;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->dirFlags & 1) {
                    dx = -amount;
                }
                obj->xRef->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x8000:
        case 0xC000:
            obj->animTimer = flags & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Limit ground tilt to eight units and save the contact index. */
s32 x03_LimitGroundTiltEightUnits(Obj *obj) {
    struct { u8 pad[0xAE]; u16 contact; } *state = (void *)obj;
    s16 angle;
    s32 surface;

    if (obj->hitFlag == 1) {
        obj->rot = 0;
        obj->moveSpeed = 0;
        obj->hitFlag = 0;
        *(s16 *)obj->padAE = -1;
        obj->groundState = 0;
        return 1;
    }
    if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
        obj->hitFlag = 0;
        angle = sp_GroundSlope;
        if (angle < 0) {
            angle = -angle;
        }
        if (angle > 8) {
            angle = 8;
        }
        if (sp_GroundSlope < 0) {
            angle = -angle;
        }
        obj->rot = -angle & 255;
        obj->moveSpeed = angle;
        obj->workA = (u8)((u16)-angle << 2);
        state->contact = sp_GroundSurface;
        obj->groundState = 0;
        surface = (sp_GroundAttr >> 5) & 15;
        if (surface >= 14) {
            obj->health = 0;
        }
        return 1;
    }
    return 0;
}

/* Check the facing flag and probe at the rotated 16-unit offset. */
s32 x03_CheckFacingFlagProbeRot(Obj *obj) {
    typedef struct { u16 unk0, angle; s16 offset; } Probe;
    Probe *work = (Probe *)&obj->animSelect;
    s16 dx, dy;

    if ((obj->wallFlags & 2) && obj->dirFlags == (obj->wallFlags & 1)) {
        return 1;
    }
    if (obj->dirFlags) {
        work->offset = -16;
    } else {
        work->offset = 16;
    }
    if (work->angle) {
        dy = (work->offset * g_SinTable256[(u8)work->angle]) >> 12;
        dx = (work->offset * g_CosTable256[(u8)work->angle]) >> 12;
    } else {
        dy = 0;
        dx = work->offset;
    }
    return Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + dx, obj->y.h.i + dy, (s16)obj->dirFlags) != 0;
}

extern u8 *x03_rowChoiceTables[];

/* Pick a random entry based on distance from the camera. */
s32 x03_RandomByCameraDist(Obj *obj) {
    s32 dx;
    s16 distance;
    s32 innerBucket;
    s32 row;
    u8 *choices;

    if ((u16)(obj->xRef2->h.i - *(s16 *)0x1F800172 + 45) > 90) {
        return 0xFF;
    }
    if ((u16)(obj->y.h.i - *(s16 *)0x1F80016E + 70) > 110) {
        return 0xFF;
    }
    dx = (u16)obj->xRef->h.i - *(u16 *)0x1F80016A;
    if ((u16)(dx + 128) > 256) {
        return 0xFF;
    }
    distance = dx;
    if (distance < 0) {
        distance = -dx;
    }
    innerBucket = distance >= 66;
    row = (s8)innerBucket;
    if (distance >= 82) {
        row = innerBucket + 1;
    }
    choices = x03_rowChoiceTables[row];
    return choices[Rand() & 15];
}

extern Frame8 *x03_actorAnimsA[];
extern u8 g_MoveTableBounceA[];

/* Rotate during a fall, bounce twice and resume the saved action. */
void x03_RotFallBounceTwiceResume(Obj *obj) {
    typedef struct {
        u8 pad[10];
        u8 phase, step;
        s16 angle, count;
    } Motion;
    Motion *work = (Motion *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->groundState = 2;
        work->angle = obj->rot;
        work->count = 0;
        obj->hitFlag = 0;
        obj->velY = 0;
        obj->substate3++;
        if (!obj->moveTable) {
            obj->moveTable = g_MoveTableBounceB;
        }
        break;
    case 1:
        Obj_MoveXByFacingTable(obj);
#ifndef VERSION_JP
        x03_CheckFacingFlagProbeRot(obj);
#endif
        if ((obj->velY += 32) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if ((work->angle += 8) > 50) {
            obj->hitFlag = 0;
            obj->substate3++;
            work->angle = 192;
            *(s16 *)&obj->actionId = 23;
            obj->anim = x03_actorAnimsA[23];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 2:
        Obj_MoveXByFacingTable(obj);
#ifndef VERSION_JP
        x03_CheckFacingFlagProbeRot(obj);
#endif
        if ((obj->velY += 32) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if ((work->angle += 5) >= 256) {
            work->angle = 256;
        }
        if (x03_LimitGroundTiltEightUnits(obj)) {
            {
                Obj *effect;

                if (!(obj->hitFlag & 8)) {
                    effect = Actor_AllocEffect();
                    if (effect) {
                        effect->active = 1;
                        effect->type = OBJ_EFFECT_STAGE_ANIM;
                        effect->subtype = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
            }
            obj->hitFlag = 0;
            work->angle = 256;
            obj->moveTable = g_MoveTableBounceA;
            obj->timer = 2;
            obj->substate3++;
            *(s16 *)&obj->actionId = 22;
            obj->anim = x03_actorAnimsA[22];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->timer = 0;
            obj->hitFlag = 0;
            work->angle = 0;
            obj->velY = -768;
            obj->groundState = 1;
            obj->substate3++;
            *(s16 *)&obj->actionId = 23;
            obj->anim = x03_actorAnimsA[23];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 4:
        Obj_MoveXByFacingTable(obj);
#ifndef VERSION_JP
        x03_CheckFacingFlagProbeRot(obj);
#endif
        if ((obj->velY += 64) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x03_LimitGroundTiltEightUnits(obj)) {
                {
                    Obj *effect;

                    if (!(obj->hitFlag & 8)) {
                        effect = Actor_AllocEffect();
                        if (effect) {
                            effect->active = 1;
                            effect->type = OBJ_EFFECT_STAGE_ANIM;
                            effect->subtype = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                obj->timer = 2;
                obj->substate3++;
                *(s16 *)&obj->actionId = 22;
                obj->anim = x03_actorAnimsA[22];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->timer = 0;
            work->angle = 0;
            obj->groundState = 1;
            obj->velY = -512;
            obj->hitFlag = 0;
            obj->substate3++;
            *(s16 *)&obj->actionId = 23;
            obj->anim = x03_actorAnimsA[23];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 6:
        Obj_MoveXByFacingTable(obj);
#ifndef VERSION_JP
        x03_CheckFacingFlagProbeRot(obj);
#endif
        if ((obj->velY += 64) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (!obj->timer) {
            if ((work->angle += 2) >= 22) {
                work->angle = 224;
                obj->timer = 1;
                *(s16 *)&obj->actionId = 24;
                obj->anim = x03_actorAnimsA[24];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        } else if ((work->angle += 4) >= 256) {
            work->angle = 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x03_LimitGroundTiltEightUnits(obj)) {
                {
                    Obj *effect;

                    if (!(obj->hitFlag & 8)) {
                        effect = Actor_AllocEffect();
                        if (effect) {
                            effect->active = 1;
                            effect->type = OBJ_EFFECT_STAGE_ANIM;
                            effect->subtype = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                obj->hitFlag = 0;
                work->angle = 0;
                obj->timer = 20;
                obj->substate3++;
                *(s16 *)&obj->actionId = 16;
                obj->anim = x03_actorAnimsA[16];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate2 = work->phase;
            obj->substate3 = work->step;
            obj->onFlaggedCell = 0;
        }
        break;
    }
    if (obj->dirFlags) {
        obj->rot = (u8)work->angle;
    } else {
        obj->rot = -work->angle & 255;
    }
}

/* Jump, create a landing effect and resume the saved state after a pause. */
void x03_JumpCreateLandingEffectResume(Obj *obj) {
    typedef struct {
        u8 pad[10];
        u8 phase, step;
        u16 angle, unkE;
    } Jump;
    Jump *work = (Jump *)&obj->animSelect;
    Obj *effect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->substate3++;
        /* fall through */
    case 1:
        work->angle = obj->rot;
        work->unkE = 0;
        obj->moveTable = g_MoveTableBounceA;
        obj->velY = -640;
        obj->groundState = 1;
        obj->hitFlag = 0;
        obj->substate3++;
        *(s16 *)((u8 *)obj + 0xAC) = 15;
        obj->anim = x03_actorAnimsA[15];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 2:
        Obj_MoveXByFacingTable(obj);
#ifndef VERSION_JP
        x03_CheckFacingFlagProbeRot(obj);
#endif
        x03_AdvanceAnimReportRepeatFlagged(obj);
        obj->y.w += (obj->velY += 32) * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
        }
        obj->hitFlag = 0;
        obj->timer = 0;
        obj->substate3++;
        break;
    case 3:
        if (obj->velY < 1024) {
            Obj_MoveXByFacingTable(obj);
#ifndef VERSION_JP
            x03_CheckFacingFlagProbeRot(obj);
#endif
        }
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if ((obj->velY += 32) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (x03_LimitGroundTiltEightUnits(obj)) {
            if (!(obj->hitFlag & 8)) {
                effect = Actor_AllocEffect();
                if (effect) {
                    effect->active = 1;
                    effect->type = OBJ_EFFECT_STAGE_ANIM;
                    effect->subtype = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->substate3++;
        } else if (obj->timer++ >= 53) {
            obj->substate2 = 7;
            obj->substate3 = 1;
        }
        break;
    case 4:
        obj->timer = 30;
        obj->substate3++;
        *(s16 *)((u8 *)obj + 0xAC) = 16;
        obj->anim = x03_actorAnimsA[16];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 5:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate2 = work->phase;
            obj->substate3 = work->step;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

typedef struct {
    u8 variant, count;
    u16 angle;
    s16 offset;
} Rebound;

/* Jump backward, spin on the rebound and pause before resuming movement. */
void x03_JumpBackwardSpinOnRebound(Obj *obj) {
    Rebound *work = (Rebound *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        Sound_PlayGetChannel(7);
        obj->timer = 4;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->substate3++;
        *(s16 *)&obj->actionId = 25;
        obj->anim = x03_actorAnimsA[25];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->groundState = 1;
        /* fall through */
    case 1:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        {
            Rebound *work = (Rebound *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->y.w += (obj->velY += 64) * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->substate3++;
        }
        break;
    case 2:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        {
            Rebound *work = (Rebound *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->y.w += (obj->velY += 64) * 256;
        if (x03_LimitGroundTiltEightUnits(obj)) {
            if (!obj->moveTable) {
                obj->rot = work->angle;
                obj->substate3 = 4;
#ifdef VERSION_JP
                obj->timer = 60;
#else
                obj->timer = 30;
#endif
                *(s16 *)&obj->actionId = 27;
                obj->anim = x03_actorAnimsA[27];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            } else {
                obj->groundState = 1;
                obj->velY = -640;
                obj->rot = 0;
                obj->moveTable = g_MoveTableBounceB;
                obj->substate3++;
                work->count = 1;
                *(s16 *)&obj->actionId = 26;
                obj->anim = x03_actorAnimsA[26];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        {
            Rebound *work = (Rebound *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->y.w += (obj->velY += 48) * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x03_LimitGroundTiltEightUnits(obj)) {
                if (!obj->moveTable) {
                    obj->rot = work->angle;
                    obj->substate3 = 4;
#ifdef VERSION_JP
                    obj->timer = 60;
#else
                    obj->timer = 30;
#endif
                    *(s16 *)&obj->actionId = 27;
                    obj->anim = x03_actorAnimsA[27];
                    {
                        u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *box++;
                        obj->boxW = *box++;
                        obj->boxHalfH = *box++;
                        obj->boxH = *box;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
                } else if (work->count--) {
                    obj->velY = ~(obj->velY - 128) + 1;
                    if (obj->velY < 0) {
                        obj->groundState = 1;
                    }
                    obj->moveTable = g_MoveTableBounceA;
                } else {
                    obj->rot = work->angle;
#ifdef VERSION_JP
                    obj->timer = 60;
#else
                    obj->timer = 30;
#endif
                    obj->substate3++;
                    *(s16 *)&obj->actionId = 27;
                    obj->anim = x03_actorAnimsA[27];
                    {
                        u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *box++;
                        obj->boxW = *box++;
                        obj->boxHalfH = *box++;
                        obj->boxH = *box;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            obj->substate3++;
            *(s16 *)&obj->actionId = 34;
            obj->anim = x03_actorAnimsA[34];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 5:
        if (x03_AdvanceAnimReportRepeatFlagged(obj)) {
#ifdef VERSION_JP
            obj->active = 1;
#endif
            obj->timer = 60;
            obj->substate3++;
            *(s16 *)&obj->actionId = 35;
            obj->anim = x03_actorAnimsA[35];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 6:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate3++;
            *(s16 *)&obj->actionId = 36;
            obj->anim = x03_actorAnimsA[36];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 7:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->hitFlag = 0;
            obj->substate2 = 0;
            obj->substate3 = 6;
            obj->onFlaggedCell = 0;
            obj->groundState = 0;
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    }
}

/* Accelerate past the camera, slow down and reverse after two timed animations. */
void x03_AccelPastCamSlowDown(Obj *obj) {
    typedef struct {
        u8 pad[10];
        u8 phase, step;
        u16 angle;
        s16 count;
    } Motion;
    Motion *work = (Motion *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        work->count = 0;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->timer = 40;
        *(s16 *)&obj->actionId = 8;
        obj->anim = x03_actorAnimsA[8];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 1:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->onFlaggedCell = 1;
            obj->velX = 640;
            obj->moveTable = g_MoveTableBounceE;
            obj->hitFlag = 0;
            obj->substate3++;
            *(s16 *)&obj->actionId = 12;
            obj->anim = x03_actorAnimsA[12];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            break;
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 2:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        if (!x03_LimitGroundTiltEightUnits(obj) && work->count++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (x03_CheckFacingFlagProbeRot(obj)) {
            obj->substate2 = 4;
            obj->substate3 = 0;
            break;
        }
        {
            s32 past;

            if (obj->dirFlags) {
                if (obj->xRef->h.i < sp_CameraX - 48) {
                    past = 1;
                    goto cameraChecked;
                }
            } else if (obj->xRef->h.i > sp_CameraX + 48) {
                past = 1;
                goto cameraChecked;
            }
            past = 0;
        cameraChecked:
            if (past) {
                obj->substate3 = 3;
                work->count = 0;
            }
        }
        if ((obj->velX += 16) > 768) {
            obj->velX = 768;
        }
        break;
    case 3:
        obj->velX = 512;
        obj->onFlaggedCell = 0;
        obj->substate3++;
        *(s16 *)&obj->actionId = 13;
        obj->anim = x03_actorAnimsA[13];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 4:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        x03_CheckFacingFlagProbeRot(obj);
        if (!x03_LimitGroundTiltEightUnits(obj) && work->count++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if ((obj->velX -= 16) < 0) {
            obj->timer = 40;
            obj->substate3++;
            *(s16 *)&obj->actionId = 14;
            obj->anim = x03_actorAnimsA[14];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->timer = 90;
            obj->substate3++;
            *(s16 *)&obj->actionId = 32;
            obj->anim = x03_actorAnimsA[32];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 6:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate3 = 6;
            obj->substate2 = 0;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    }
}

extern u8 x03_randChanceTableA[];

/* Alternate timed steps forward and back while within range, then charge. */
void x03_AltTimedStepsForwardBack(Obj *obj) {
    typedef struct {
        u8 variant, count;
        u16 angle;
        s16 offset;
        u8 pad[4];
        u8 phase, step;
        u16 rotation;
        s16 missed;
    } Motion;
    Motion *work = (Motion *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        work->missed = 0;
        work->count = 0;
        obj->timer = 60;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->moveTable = g_MoveTableBounceB;
        *(s16 *)&obj->actionId = 10;
        obj->anim = x03_actorAnimsA[10];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 1:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            s32 inRange;

            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90 ||
                (u16)(obj->y.h.i - sp_CameraY + 70) > 140 ||
                (u16)(obj->xRef->h.i - sp_CameraX + 128) > 256) {
                inRange = 0;
            } else {
                /* Preserve the separate success branch before testing the low byte. */
                register s32 success asm("v0") = 1;
                inRange = success;
            }
            if ((u8)inRange) {
                obj->timer = 8;
                obj->substate3++;
                *(s16 *)&obj->actionId = 11;
                obj->anim = x03_actorAnimsA[11];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            } else {
                obj->substate2 = 0;
                obj->substate3 = 0;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 2:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveByFacingTable(obj);
        if (!x03_LimitGroundTiltEightUnits(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (--obj->timer == -1 || x03_CheckFacingFlagProbeRot(obj)) {
            obj->timer = 60;
            obj->substate3++;
            *(s16 *)&obj->actionId = 10;
            obj->anim = x03_actorAnimsA[10];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 3:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            s32 inRange;

            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90 ||
                (u16)(obj->y.h.i - sp_CameraY + 70) > 140 ||
                (u16)(obj->xRef->h.i - sp_CameraX + 128) > 256) {
                inRange = 0;
            } else {
                /* Preserve the separate success branch before testing the low byte. */
                register s32 success asm("v0") = 1;
                inRange = success;
            }
            if ((u8)inRange) {
                obj->substate3++;
                work->missed = 0;
                obj->timer = 8;
                *(s16 *)&obj->actionId = 11;
                obj->anim = x03_actorAnimsA[11];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            } else {
                obj->substate2 = 0;
                obj->substate3 = 0;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 4:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveByTable(obj, 1 - obj->dirFlags);
        if (!x03_LimitGroundTiltEightUnits(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
            obj->timer = 0;
        }
        if (obj->dirFlags == 1) {
            work->offset = 16;
        } else {
            work->offset = -16;
        }
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + work->offset,
                           obj->y.h.i, (1 - obj->dirFlags) & 1)) {
            obj->timer = 0;
        }
        if (--obj->timer == -1) {
            obj->substate3++;
            Obj_SetFacingByX(obj);
            obj->timer = 60;
            *(s16 *)&obj->actionId = 10;
            obj->anim = x03_actorAnimsA[10];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        {
            s32 inRange;

            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90 ||
                (u16)(obj->y.h.i - sp_CameraY + 70) > 140 ||
                (u16)(obj->xRef->h.i - sp_CameraX + 128) > 256) {
                inRange = 0;
            } else {
                /* Preserve the separate success branch before testing the low byte. */
                register s32 success asm("v0") = 1;
                inRange = success;
            }
            if ((u8)inRange) {
                if (--obj->timer == -1) {
                    obj->substate3++;
                }
            } else {
                obj->substate2 = 0;
                obj->substate3 = 0;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 6:
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        if (work->count == 2 || !x03_randChanceTableA[Rand() & 15]) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        } else {
            obj->substate3 = 2;
            work->count++;
            obj->timer = 8;
            *(s16 *)&obj->actionId = 11;
            obj->anim = x03_actorAnimsA[11];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    }
}

extern u8 x03_randChanceTableB[], x03_randAnimChoices[];

/* Walk, choose an animation or action and turn after meeting an obstacle. */
void x03_WalkChooseAnimActionTurn(Obj *obj) {
    typedef struct {
        u8 variant, count;
        u8 pad[8];
        u8 phase, step;
        u16 angle;
        s16 missed;
    } Motion;
    /* Keep the work pointer in s2 so the animation result can survive the sound call in s1. */
    register Motion *work __asm__("s2") = (Motion *)&obj->animSelect;
    u8 action;
    u8 anim;

    switch (obj->substate3) {
    case 12:
        obj->dirFlags = 1 - obj->dirFlags;
        obj->substate3 = 0;
        /* fall through */
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        work->count = 0;
        obj->substate3++;
        /* fall through */
    case 1:
        work->missed = 0;
        obj->hitFlag = 0;
        obj->wallFlags = 0;
        obj->timer = 56;
        obj->substate3++;
        if (x03_randChanceTableB[Rand() & 15]) {
            obj->timer = 96;
        }
        *(s16 *)&obj->actionId = 7;
        obj->anim = x03_actorAnimsA[7];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            obj->substate3++;
        }
        x03_StepFrameApplyOffsetMirror(obj);
        obj->y.h.i += 4;
        if (!x03_LimitGroundTiltEightUnits(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->phase = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (x03_CheckFacingFlagProbeRot(obj)) {
            obj->substate3 = 8;
            break;
        }
        action = x03_RandomByCameraDist(obj);
        if (action != 255) {
            obj->substate2 = action;
            obj->substate3 = 0;
        }
        break;
    case 3:
        if (work->count == 3) {
            obj->substate3 = 6;
            break;
        }
        work->count++;
        obj->substate3++;
        work->variant = 0;
        anim = x03_randAnimChoices[Rand() & 15];
        *(s16 *)&obj->actionId = anim;
        obj->anim = x03_actorAnimsA[anim];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        Obj_MoveYByFacingTable(obj);
        x03_LimitGroundTiltEightUnits(obj);
        {
            s32 result;
            s16 sound;

            if (obj->animTimer == 1) {
                result = x03_AdvanceAnimReportRepeatFlagged(obj);
                sound = ((Frame8 *)obj->anim)->offset;
                if (sound) {
                    Sound_Play(sound >> 8, sound & 255);
                }
            } else {
                result = x03_AdvanceAnimReportRepeatFlagged(obj);
            }
            if (result) {
                if (!work->variant) {
                    u8 action = x03_RandomByCameraDist(obj);

                    if (action != 255) {
                        obj->substate2 = action;
                        obj->substate3 = 0;
                    } else {
                        obj->substate3 = 1;
                    }
                } else {
                    *(s16 *)&obj->actionId = 3;
                    obj->substate3++;
                    if (work->variant == 1) {
                        *(s16 *)&obj->actionId = 5;
                    }
                    obj->anim = x03_actorAnimsA[*(s16 *)&obj->actionId];
                    {
                        u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *box++;
                        obj->boxW = *box++;
                        obj->boxHalfH = *box++;
                        obj->boxH = *box;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 5:
        Obj_MoveYByFacingTable(obj);
        x03_LimitGroundTiltEightUnits(obj);
        {
            s32 result;
            s16 sound;

            if (obj->animTimer == 1) {
                result = x03_AdvanceAnimReportRepeatFlagged(obj);
                sound = ((Frame8 *)obj->anim)->offset;
                if (sound) {
                    Sound_Play(sound >> 8, sound & 255);
                }
            } else {
                result = x03_AdvanceAnimReportRepeatFlagged(obj);
            }
            if (result) {
                u8 action = x03_RandomByCameraDist(obj);

                if (action != 255) {
                    obj->substate2 = action;
                    obj->substate3 = 0;
                } else {
                    obj->substate3 = 1;
                }
            }
        }
        break;
    case 6:
        obj->timer = 90;
#ifndef VERSION_JP
        obj->moveTable = g_MoveTableBounceB;
#endif
        obj->wallFlags = 0;
        obj->groundState = 0;
        obj->substate3++;
        *(s16 *)&obj->actionId = 9;
        obj->anim = x03_actorAnimsA[9];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 7:
        if (--obj->timer == -1) {
            Obj_SetFacingByX(obj);
            obj->substate2 = 0;
            obj->substate3 = 0;
            action = x03_RandomByCameraDist(obj);
            if (action == 255) {
                break;
            }
            obj->substate2 = action;
        }
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 8:
        obj->substate3++;
        *(s16 *)&obj->actionId = 6;
        obj->anim = x03_actorAnimsA[6];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 9:
        {
            s32 result;
            s16 sound;

            if (obj->animTimer == 1) {
                result = x03_AdvanceAnimReportRepeatFlagged(obj);
                sound = ((Frame8 *)obj->anim)->offset;
                if (sound) {
                    Sound_Play(sound >> 8, sound & 255);
                }
            } else {
                result = x03_AdvanceAnimReportRepeatFlagged(obj);
            }
            if (result) {
                obj->substate3++;
            }
        }
        Obj_MoveYByFacingTable(obj);
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 10:
        obj->timer = 60;
        obj->wallFlags = 0;
        obj->substate3++;
        *(s16 *)&obj->actionId = 9;
        obj->anim = x03_actorAnimsA[9];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 11:
        if (--obj->timer == -1) {
            obj->substate3 = 12;
            action = x03_RandomByCameraDist(obj);
            if (action == 255) {
                break;
            }
            obj->substate2 = action;
            obj->substate3 = 0;
        }
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        x03_LimitGroundTiltEightUnits(obj);
        break;
    }
}

/* Spin in the facing direction and accelerate downward to a speed limit. */
void x03_SpinInFacingDirAccel(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->active = 2;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        *(s16 *)((u8 *)obj + 0xAC) = 31;
        obj->substate2++;
        obj->anim = x03_actorAnimsA[31];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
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

/* Drop to the ground and run the timed impact sequence with the player. */
void x03_DropGroundRunTimedImpact(Obj *obj) {
    typedef struct { u8 pad[0xAE]; u16 contact; } State;
    s16 angle, offset;
    s32 surface;
    Obj *effect;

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
        if ((obj->velY += 64) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        if (x03_LimitGroundTiltEightUnits(obj)) {
            obj->velY = 0;
        }
        break;
    case 2:
        g_PlayerSubstate2 = 2;
        obj->timer = 4;
        obj->substate2++;
        *(s16 *)&obj->actionId = 28;
        obj->anim = x03_actorAnimsA[28];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->timer = 8;
            obj->substate2++;
            *(s16 *)&obj->actionId = 29;
            obj->anim = x03_actorAnimsA[29];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            effect = Actor_AllocEffect();
            if (effect) {
                effect->active = 1;
                effect->type = OBJ_EFFECT_STAGE_ANIM;
                effect->subtype = 0;
                offset = -16;
                if (obj->dirFlags & 1) {
                    offset = 16;
                }
                effect->x.h.i = obj->x.h.i + offset;
                effect->y.h.i = obj->y.h.i;
                effect->z.h.i = obj->z.h.i;
                effect->dirFlags = obj->dirFlags & 1;
            }
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 4:
        if (--obj->timer == -1) {
            *(s16 *)&obj->actionId = 30;
            obj->anim = x03_actorAnimsA[30];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 5:
        Obj_MoveXByFacingTable(obj);
        obj->y.h.i += 3;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        if (x03_LimitGroundTiltEightUnits(obj)) {
            angle = sp_GroundSlope;
            if (angle < 0) {
                angle = -angle;
            }
            if (angle > 8) {
                angle = 8;
            }
            if (sp_GroundSlope < 0) {
                angle = -angle;
            }
            obj->rot = -angle & 255;
            obj->moveSpeed = angle;
            obj->workA = (u8)((u16)-angle << 2);
            ((State *)obj)->contact = sp_GroundSurface;
            obj->groundState = 0;
            surface = (sp_GroundAttr >> 5) & 15;
            if (surface >= 14) {
                obj->health = 0;
            }
        }
        if (--obj->timer == -1) {
            g_PlayerActionId = 3;
            *(s16 *)&obj->actionId = 28;
            obj->anim = x03_actorAnimsA[28];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        *(s16 *)&obj->actionId = 28;
        obj->anim = x03_actorAnimsA[28];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 7:
        *(s16 *)&obj->actionId = 31;
        obj->anim = x03_actorAnimsA[31];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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

/* Recoil from the hit, bounce and restore the active state after a delay. */
void x03_RecoilHitBounceRestoreState(Obj *obj) {
    Rebound *work = (Rebound *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        Sound_PlayGetChannel(15);
        obj->dirFlags = 1 - obj->limitY;
        obj->hitFlag = 0;
        obj->rot = 0;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->groundState = 1;
        obj->substate2++;
        *(s16 *)&obj->actionId = 33;
        obj->anim = x03_actorAnimsA[33];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* fall through */
    case 1:
        {
            Rebound *work = (Rebound *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->y.w += (obj->velY += 64) * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 2:
        {
            Rebound *work = (Rebound *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->y.w += (obj->velY += 64) * 256;
        if (x03_LimitGroundTiltEightUnits(obj)) {
            if (!obj->moveTable) {
                obj->rot = work->angle;
                obj->substate2 = 4;
                obj->timer = 360;
                *(s16 *)&obj->actionId = 27;
                obj->anim = x03_actorAnimsA[27];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                obj->groundState = 1;
                obj->active = 3;
                obj->velY = -640;
                obj->rot = 0;
                obj->moveTable = g_MoveTableBounceB;
                obj->substate2++;
                work->count = 1;
                obj->hitFlag = 0;
                *(s16 *)&obj->actionId = 26;
                obj->anim = x03_actorAnimsA[26];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        {
            Rebound *work = (Rebound *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                work->offset = 16;
            } else {
                work->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + work->offset,
                               obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->y.w += (obj->velY += 48) * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x03_LimitGroundTiltEightUnits(obj)) {
                if (!obj->moveTable) {
                    obj->rot = work->angle;
                    obj->substate2 = 4;
                    obj->timer = 360;
                    *(s16 *)&obj->actionId = 27;
                    obj->anim = x03_actorAnimsA[27];
                    {
                        u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *box++;
                        obj->boxW = *box++;
                        obj->boxHalfH = *box++;
                        obj->boxH = *box;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
#ifndef VERSION_JP
                    Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
                } else if (work->count--) {
                    obj->velY = ~(obj->velY - 128) + 1;
                    if (obj->velY < 0) {
                        obj->groundState = 1;
                    }
                    if (obj->velY < -768) {
                        obj->velY = -768;
                    }
                    obj->moveTable = g_MoveTableBounceA;
                } else {
                    obj->rot = work->angle;
                    obj->timer = 360;
                    obj->substate2++;
                    *(s16 *)&obj->actionId = 27;
                    obj->anim = x03_actorAnimsA[27];
                    {
                        u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        }
        break;
    case 4:
        if (--obj->timer == -1) {
            obj->substate2++;
            *(s16 *)&obj->actionId = 34;
            obj->anim = x03_actorAnimsA[34];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 5:
        if (x03_AdvanceAnimReportRepeatFlagged(obj)) {
#ifdef VERSION_JP
            obj->active = 1;
#endif
            obj->timer = 120;
            obj->substate2++;
            *(s16 *)&obj->actionId = 35;
            obj->anim = x03_actorAnimsA[35];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 6:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate2++;
            *(s16 *)&obj->actionId = 36;
            obj->anim = x03_actorAnimsA[36];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    case 7:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->depth = -9;
            obj->active = 1;
            obj->state = 1;
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 6;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->groundState = 0;
        }
        obj->y.h.i += 2;
        x03_LimitGroundTiltEightUnits(obj);
        break;
    }
}

extern u8 x03_variantAnimIds[];
s32 x03_LimitGroundTiltEightUnits(Obj *);

/* Load the animation bounds and apply vertical motion until ground contact. */
void x03_LoadAnimBoundsApplyVert(Obj *obj) {
    u8 anim;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        anim = x03_variantAnimIds[obj->variant];
        *(s16 *)&obj->actionId = anim;
        obj->anim = x03_actorAnimsA[anim];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (x03_LimitGroundTiltEightUnits(obj)) {
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        break;
    }
}

/* Track ground contact and camera proximity through three timed animations. */
void x03_TrackGroundContactCamProximity(Obj *obj) {
    u16 dx;
    u16 dz;
    typedef struct { u16 unk0, angle; } Motion;
    Motion *work = (Motion *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        *(s16 *)((u8 *)obj + 0xAC) = 37;
        obj->anim = x03_actorAnimsA[37];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (x03_LimitGroundTiltEightUnits(obj)) {
            obj->rot = work->angle;
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        dx = obj->xRef->h.i - sp_CameraX + 160;
        dz = obj->xRef2->h.i - sp_CameraZ + 45;
        if (dx > 320) {
            obj->timer = 0;
        } else if (obj->timer++ >= 60 && dz < 90) {
            obj->substate2++;
        }
        break;
    case 3:
        obj->timer = 180;
        obj->substate2++;
        *(s16 *)((u8 *)obj + 0xAC) = 38;
        obj->anim = x03_actorAnimsA[38];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate2++;
            *(s16 *)((u8 *)obj + 0xAC) = 43;
            obj->anim = x03_actorAnimsA[43];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        if (x03_AdvanceAnimReportRepeatFlagged(obj)) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    }
}

/* Animate a jump with optional depth adjustment, then switch modes after a delay. */
void x03_AnimJumpDepthAdjustmentSwitch(Obj *obj) {
    u8 anim;

    switch (obj->substate2) {
    case 0:
        obj->depth = 0;
        obj->substate2++;
        anim = x03_variantAnimIds[obj->variant];
        *(s16 *)((u8 *)obj + 0xAC) = anim;
        obj->anim = x03_actorAnimsA[anim];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        if (x03_AdvanceAnimReportRepeatFlagged(obj)) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->groundState = 1;
        obj->moveTable = g_MoveTableBounceB;
        obj->velY = -512;
        obj->hitFlag = 0;
        obj->substate2++;
        *(s16 *)((u8 *)obj + 0xAC) = 17;
        obj->anim = x03_actorAnimsA[17];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 3:
        if (obj->xRef2->h.i && (obj->xRef2->h.i -= 8) < 0) {
            obj->active = 1;
            obj->xRef2->h.i = 0;
        }
        /* fall through */
    case 6:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        obj->y.w += (obj->velY += 32) * 256;
        if (obj->velY > 0) {
            obj->depth = -9;
            obj->groundState = 2;
            obj->substate2++;
        }
        break;
    case 4:
        if (obj->xRef2->h.i && (obj->xRef2->h.i -= 8) < 0) {
            obj->active = 1;
            obj->xRef2->h.i = 0;
        }
        /* fall through */
    case 7:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if ((obj->velY += 48) > 2048) {
            obj->velY = 2048;
        }
        obj->y.w += obj->velY * 256;
        if (x03_LimitGroundTiltEightUnits(obj)) {
            obj->groundState = 0;
            obj->substate2++;
        }
        break;
    case 5:
        obj->groundState = 1;
        obj->velY = -512;
        obj->timer = 60;
        obj->substate2++;
        *(s16 *)((u8 *)obj + 0xAC) = 19;
        obj->anim = x03_actorAnimsA[19];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 8:
        obj->groundState = 1;
        obj->timer = 60;
        obj->substate2++;
        *(s16 *)((u8 *)obj + 0xAC) = 21;
        obj->anim = x03_actorAnimsA[21];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 9:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 6;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

/* Wait for ground contact and sustained camera proximity before switching modes. */
void x03_WaitGroundContactSustainedCam(Obj *obj) {
    u16 dx;
    s16 dz;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        *(s16 *)((u8 *)obj + 0xAC) = 39;
        obj->anim = x03_actorAnimsA[39];
        {
            u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (x03_LimitGroundTiltEightUnits(obj)) {
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        dx = obj->xRef->h.i - sp_CameraX + 96;
        dz = obj->xRef2->h.i - sp_CameraZ;
        if (dz < -45 || dz > 45 || dx > 192) {
            obj->timer = 0;
        } else if (obj->timer++ >= 70) {
            obj->timer = 10;
            obj->substate2++;
        }
        break;
    case 3:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->substate3 = 6;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

/* Track the bouncing object, trigger event 31 and switch to normal movement. */
void x03_TrackBouncingObjTriggerEvent(Obj *obj) {
    typedef struct {
        u8 pad[12];
        s16 angle;
    } Motion;
    Fix32 *x;
    s32 y;
    Motion *work = (Motion *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        if (g_EvWhereDidIComeFrom) {
            obj->state = 3;
            break;
        }
        obj->rot = 256;
        obj->anim = 0;
        obj->substate2++;
        break;
    case 1:
        break;
    case 2:
        obj->substate2++;
        work->angle = 256;
        obj->groundState = 2;
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->velY = 0;
        *(s16 *)&obj->actionId = 23;
        obj->anim = x03_actorAnimsA[23];
        /* Keep frame setup, player state stores and coordinate loads in order under GCC 2.7. */
        do {
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        } while (0);
        do {
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
        } while (0);
        do {
            x = obj->xRef;
            y = obj->y.w;
        } while (0);
        sp_CamTargetX = x->w;
        sp_CamTargetY = y;
        break;
    case 3:
        if ((obj->velY += 32) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (x03_LimitGroundTiltEightUnits(obj)) {
            {
                Obj *effect;

                if (!(obj->hitFlag & 8)) {
                    effect = Actor_AllocEffect();
                    if (effect) {
                        effect->active = 1;
                        effect->type = OBJ_EFFECT_STAGE_ANIM;
                        effect->subtype = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
            }
            obj->hitFlag = 0;
            work->angle = 256;
            obj->moveTable = g_MoveTableBounceA;
            obj->timer = 2;
            obj->substate2++;
            *(s16 *)&obj->actionId = 22;
            obj->anim = x03_actorAnimsA[22];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        break;
    case 4:
        if (--obj->timer == -1) {
            obj->timer = 0;
            obj->hitFlag = 0;
            work->angle = 0;
            obj->velY = -768;
            obj->groundState = 1;
            obj->substate2++;
            *(s16 *)&obj->actionId = 23;
            obj->anim = x03_actorAnimsA[23];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        break;
    case 5:
        if ((obj->velY += 64) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x03_LimitGroundTiltEightUnits(obj)) {
                {
                    Obj *effect;

                    if (!(obj->hitFlag & 8)) {
                        effect = Actor_AllocEffect();
                        if (effect) {
                            effect->active = 1;
                            effect->type = OBJ_EFFECT_STAGE_ANIM;
                            effect->subtype = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                obj->timer = 2;
                obj->substate2++;
                *(s16 *)&obj->actionId = 22;
                obj->anim = x03_actorAnimsA[22];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->timer = 0;
            work->angle = 0;
            obj->groundState = 1;
            obj->velY = -512;
            obj->hitFlag = 0;
            obj->substate2++;
            *(s16 *)&obj->actionId = 23;
            obj->anim = x03_actorAnimsA[23];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        break;
    case 7:
        if ((obj->velY += 64) > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (!obj->timer) {
            if ((work->angle += 2) >= 22) {
                work->angle = 224;
                obj->timer = 1;
                *(s16 *)&obj->actionId = 24;
                obj->anim = x03_actorAnimsA[24];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        } else if ((work->angle += 4) >= 256) {
            work->angle = 256;
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x03_LimitGroundTiltEightUnits(obj)) {
                {
                    Obj *effect;

                    if (!(obj->hitFlag & 8)) {
                        effect = Actor_AllocEffect();
                        if (effect) {
                            effect->active = 1;
                            effect->type = OBJ_EFFECT_STAGE_ANIM;
                            effect->subtype = 1;
                            effect->x.h.i = obj->x.h.i;
                            effect->y.h.i = obj->y.h.i + 16;
                            effect->z.h.i = obj->z.h.i;
                        }
                    }
                }
                g_InputLocked = 0;
                g_EventLocked = 0;
                Audio_StartUncachedEntry(31, 0, 1);
                obj->hitFlag = 0;
                work->angle = 0;
                obj->timer = 100;
                obj->substate2++;
                *(s16 *)&obj->actionId = 16;
                obj->anim = x03_actorAnimsA[16];
                {
                    u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        }
        sp_CamTargetX = obj->xRef->w;
        sp_CamTargetY = obj->y.w;
        break;
    case 8:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (!g_InputLocked) {
            obj->substate2++;
            g_FadeMode = 6;
            *(s16 *)&obj->actionId = 9;
            obj->anim = x03_actorAnimsA[9];
            {
                u8 *box = x03_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 9:
        x03_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 10:
        obj->active = 1;
        obj->substate = 1;
        obj->subtype = 0;
        obj->substate2 = 0;
        obj->substate3 = 6;
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        break;
    }
    if (obj->dirFlags) {
        obj->rot = (u8)work->angle;
    } else {
        obj->rot = -work->angle & 255;
    }
}

extern void (*x03_subtypeHandlersA[])(Obj *);

/* Initialize the object, dispatch movement or hit reactions and release it. */
void x03_InitObjDispatchMoveHit(Obj *obj) {
    u8 *work = (u8 *)&obj->animSelect;

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 16;
            obj->boxH = 32;
            obj->dirFlags &= 1;
            if (obj->dirFlags) {
                obj->workB = -16;
            } else {
                obj->workB = 16;
            }
            obj->model = sp_CommonSpriteModel;
            obj->tpage = 1;
            obj->drawMode = 2;
            obj->renderFlags = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->depth = -9;
            work[1] = 0;
            obj->anim = 0;
            obj->rot = 0;
            obj->health = 3;
            obj->substate++;
            break;
        case 1:
            if (Obj_IsVisible(obj)) {
                obj->substate = 0;
                obj->state++;
            }
            break;
        }
        break;
    case 1:
        if (g_EventLocked && obj->subtype != 4) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
                if (Obj_DispatchIfVisible(obj)) {
                    x03_subtypeHandlersA[obj->subtype](obj);
                    if (!obj->health) {
                        obj->active = 2;
                        obj->state = 2;
                        obj->substate = 2;
                        obj->substate2 = 0;
                    }
                }
                break;
            case 1:
                if (Obj_DispatchIfVisible(obj)) {
                    switch (obj->substate2) {
                    case 0:
                        x03_WalkChooseAnimActionTurn(obj);
                        break;
                    case 1:
                    case 2:
                        x03_AltTimedStepsForwardBack(obj);
                        break;
                    case 3:
                        x03_AccelPastCamSlowDown(obj);
                        break;
                    case 4:
                        x03_JumpBackwardSpinOnRebound(obj);
                        break;
                    case 5:
                    case 6:
                        x03_JumpCreateLandingEffectResume(obj);
                        break;
                    case 7:
                        x03_RotFallBounceTwiceResume(obj);
                        break;
                    case 8:
                    case 9:
                        break;
                    }
                    if (!obj->health) {
                        obj->active = 2;
                        obj->state = 2;
                        obj->substate = 2;
                        obj->substate2 = 0;
                    }
                }
                break;
            }
#ifdef VERSION_EU
            if (!((sp_FrameCount + sp_LoopIdx) & 15) && g_CamBoundMaxY + 160 < obj->y.h.i) {
#else
            if (!((sp_FrameCount + sp_LoopIdx) & 15) && g_CamBoundMaxY + 152 < obj->y.h.i) {
#endif
                obj->state = 3;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            if (!obj->pad9F[0]) {
                obj->lastAnimIndex = obj->xRef->h.i;
                obj->pad9F[0] = 15;
            } else {
                s16 offset = Rand() & 3;
                s16 left = obj->lastAnimIndex - 2;

                obj->xRef->h.i = left + offset;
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
            if (g_EventLocked) {
                Obj_DispatchIfVisible(obj);
                break;
            }
            x03_RecoilHitBounceRestoreState(obj);
            Obj_DispatchIfVisible(obj);
            if (!obj->health) {
                obj->active = 2;
                obj->state = 2;
                obj->substate = 2;
                obj->substate2 = 0;
            }
#ifdef VERSION_EU
            if (!((sp_FrameCount + sp_LoopIdx) & 15) && g_CamBoundMaxY + 160 < obj->y.h.i) {
#else
            if (!((sp_FrameCount + sp_LoopIdx) & 15) && g_CamBoundMaxY + 152 < obj->y.h.i) {
#endif
                obj->state = 3;
            }
            break;
        case 1:
            x03_DropGroundRunTimedImpact(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            x03_SpinInFacingDirAccel(obj);
            if (!Obj_DispatchIfVisible(obj)) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 3:
        if (obj->subtype >= 2) {
            (*(u16 *)obj->parent)--;
            Actor_FreeEnemy(obj);
            break;
        }
        Actor_FreeEnemy(obj);
        break;
    }
}

extern Frame8 *x03_subtypeFrameAnims[];
extern u16 x03_frameRectTable[][4];

/* Play the triggered animation and use the subtype's first frame for idle bounds. */
void x03_PlayTriggerAnimUseSubtypes(Obj *obj) {
    Frame8 *frame;
    /* Form the byte offset separately and reuse v0 for the first bound.
       GCC otherwise puts the frame index in v1 instead of the box pointer. */
    register s32 offset __asm__("v0");
    register u16 *box __asm__("v1");
    u8 *table;

    switch (obj->state) {
    case 0:
        obj->state++;
#ifndef VERSION_JP
        obj->depth = -6;
#endif
        obj->tpage = 8;
        obj->renderFlags = 0;
        obj->hitFlag = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = 0;
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0:
                if (obj->hitFlag) {
                    Sound_PlayGetChannel(115);
                    obj->active = 2;
                    obj->substate++;
                    obj->anim = x03_subtypeFrameAnims[obj->subtype];
                    Anim_ReloadCountdown(obj);
                }
                break;
            case 1:
                if (Anim_Tick(obj)) {
                    obj->active = 1;
                    obj->hitFlag = 0;
                    obj->anim = 0;
                    obj->substate--;
                }
                break;
            }
            frame = obj->anim;
            if (!frame) {
                frame = x03_subtypeFrameAnims[obj->subtype];
            }
            do {
                offset = frame->hitbox * sizeof(x03_frameRectTable[0]);
                table = (u8 *)x03_frameRectTable;
            } while (0);
            box = (u16 *)(offset + table);
            offset = *box++;
            obj->boxHalfW = offset;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}


/* Set the sprite's bounds and texture before updating its animation. */
void x03_SetSpritesBoundsTexUpdate(Obj *obj) {
    switch (obj->state) {
    case 0: {
        /* Keep the setup stores before the texture load. */
        volatile Obj *sprite = obj;

        sprite->renderFlags = 0;
        sprite->tpage = 8;
        sprite->boxHalfW = 8;
        sprite->boxW = 16;
        sprite->boxHalfH = 8;
        sprite->boxH = 16;
        *(u32 *)((u8 *)obj + 0x3C) = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Rock the sprite by slowing and reversing the rotation on each cycle. */
void x03_RockSpriteSlowingRevRot(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX = 256;
        obj->velX2 = 8;
        obj->rot = 0;
        obj->velY2 = 0;
        obj->timer = 1 - obj->brightness;
        obj->substate2++;
        break;
    case 1:
        obj->velX -= obj->velX2;
        if (obj->timer) {
            obj->velY2 -= obj->velX;
        } else {
            obj->velY2 += obj->velX;
        }
        obj->rot = (u16)obj->velY2 >> 8;
        if (obj->velX <= 0) {
            obj->velX = 0;
            obj->substate2++;
        }
        break;
    case 2:
        obj->velX += obj->velX2;
        if (obj->timer) {
            obj->velY2 += obj->velX;
        } else {
            obj->velY2 -= obj->velX;
        }
        obj->rot = (u16)obj->velY2 >> 8;
        if (obj->velX >= 256) {
            obj->velX = 256;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
        }
        break;
    }
}

extern void *x03_scriptAnimA, *x03_scriptAnimB, *x03_scriptAnimC;

/* Change animation as the sprite rises and falls, then restore its starting height. */
void x03_ChangeAnimSpriteRisesFalls(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velY = 512;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->velY2 = 32;
        obj->substate2++;
        break;
    case 1:
        obj->y.w -= obj->velY * 256;
        if ((obj->velY -= obj->velY2) < 256) {
            obj->substate2++;
            obj->anim = x03_scriptAnimB;
        }
        break;
    case 2:
        obj->y.w -= obj->velY * 256;
        if ((obj->velY -= obj->velY2) < -256) {
            obj->substate2++;
            obj->anim = x03_scriptAnimC;
        }
        break;
    case 3:
        obj->y.w -= obj->velY * 256;
        if ((obj->velY -= obj->velY2) <= -512) {
            obj->substate2++;
        }
        break;
    case 4: {
        s32 y = obj->originY;
        void *script = x03_scriptAnimA;

        obj->velY = 512;
        obj->velY2 = 32;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->y.w = y * 65536;
        obj->anim = script;
        break;
    }
    }
}

/* Rock in place until the player enters range, then jump. */
void x03_RockInPlacePlayerEnters(Obj *obj) {
    switch (obj->state) {
    case 0: {
        /* Keep the early bounds stores ordered and the size in v1 until both writes. */
        volatile Obj *init = obj;
        u32 texture;
        register s32 size __asm__("v1") = 8;

        init->boxHalfH = size;
        init->tpage = size;
        init->renderFlags = 0;
        obj->boxHalfW = 2;
        obj->boxW = 4;
        obj->boxH = 16;
        obj->dirFlags = 1;
        init->anim = x03_scriptAnimA;
        texture = sp_StageSpriteModels[0];
        obj->brightness = 0;
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        obj->state++;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->originY = obj->y.h.i;
        obj->model = texture;
        break;
    }
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0: {
                s32 inRange;

                if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90 ||
                    (s16)(sp_CameraY - obj->y.h.i) < -176) {
                    inRange = 0;
                } else {
                    inRange = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
                }
                if (inRange) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                } else {
                    x03_RockSpriteSlowingRevRot(obj);
                }
                break;
            }
            case 1:
                x03_ChangeAnimSpriteRisesFalls(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Probe 24 units ahead for a wall or missing ground. */
s32 x03_Probe24UnitsAheadWall(Obj *obj, s16 facing) {
    s16 offset;
    s16 dx, dy;

    if ((obj->wallFlags & 2) && facing == (obj->wallFlags & 1)) {
        return 1;
    }
    offset = (facing & 1) ? -24 : 24;
    if (obj->rot) {
        dy = offset * g_SinTable256[(u8)obj->rot] >> 12;
        dx = offset * g_CosTable256[(u8)obj->rot] >> 12;
    } else {
        dy = 0;
        dx = offset;
    }
    if (!Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + dx, obj->y.h.i + dy, facing)) {
        return !Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + dx, dy + obj->y.h.i + 34);
    }
    return 1;
}

extern u8 x03_variantHitboxes[][4];
extern void *x03_actorAnimB[];

/* Initialize the sprite and adjust its tilt while it drops into view. */
void x03_InitSpriteAdjustTiltDrops(Obj *obj) {
    switch (obj->substate3) {
    case 0:
        obj->health = 3;
        *(s16 *)((u8 *)obj + 0xAC) = 30;
        obj->animSelect = 0;
        obj->workA = 0;
        obj->substate3++;
        obj->anim = x03_actorAnimB[0];
        {
            s16 variant = *(s16 *)((u8 *)obj + 0xAC);
            u8 *box = x03_variantHitboxes[variant];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        {
            u8 angle;

            obj->y.h.i++;
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (*(s16 *)((u8 *)obj + 0xAC) >= 12) {
                    obj->rot = 0;
                } else {
                    angle = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (angle) {
                        obj->rot += angle < 128 ? -1 : 1;
                        obj->rot = (u8)obj->rot;
                    }
                }
            }
        }
        if (obj->inView) {
            obj->substate2 = 2;
            obj->substate3 = 0;
        }
        break;
    }
}

extern u8 x03_randTimerShort[];
extern void *x03_actorAnimsB[], *x03_actorAnimsD[];

/* Start a delayed entry or a short animation and keep the sprite aligned to the ground. */
void x03_StartDelayEntryShortAnim(Obj *obj) {
    s16 *variant = (s16 *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->substate3++;
        obj->timer = x03_randTimerShort[Rand() & 7];
        if (*variant) {
            *(s16 *)((u8 *)obj + 0xAC) = 7;
        } else {
            *(s16 *)((u8 *)obj + 0xAC) = 30;
        }
        obj->anim = x03_actorAnimsB[*(s16 *)((u8 *)obj + 0xAC)];
        {
            s16 variant = *(s16 *)((u8 *)obj + 0xAC);
            u8 *box = x03_variantHitboxes[variant];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        {
            u8 angle;

            obj->y.h.i++;
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (*(s16 *)((u8 *)obj + 0xAC) >= 12) {
                    obj->rot = 0;
                } else {
                    angle = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (angle) {
                        obj->rot += angle < 128 ? -1 : 1;
                        obj->rot = (u8)obj->rot;
                    }
                }
            }
        }
        if (obj->inView) {
            if (--obj->timer == -1) {
                obj->substate2 = 2;
                obj->substate3 = 0;
            }
        } else if (!*variant || (u16)(obj->xRef->h.i - sp_ViewLeft + 112) >= 544 ||
                   (u16)(sp_ViewBottom - obj->y.h.i + 112) >= 448) {
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        break;
    case 2:
        obj->substate3++;
        *(s16 *)((u8 *)obj + 0xAC) = 28;
        obj->anim = x03_actorAnimsD[0];
        {
            s16 variant = *(s16 *)((u8 *)obj + 0xAC);
            u8 *box = x03_variantHitboxes[variant];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            obj->substate3 = 0;
        }
        {
            u8 angle;

            obj->y.h.i++;
            if (obj->hitFlag == 1) {
                obj->hitFlag = 0;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 14)) {
                if (*(s16 *)((u8 *)obj + 0xAC) >= 12) {
                    obj->rot = 0;
                } else {
                    angle = (u16)sp_GroundSlope * 4 + obj->rot;
                    if (angle) {
                        obj->rot += angle < 128 ? -1 : 1;
                        obj->rot = (u8)obj->rot;
                    }
                }
            }
        }
        break;
    }
}
