#include "common.h"

#ifndef OBJ_INVULN_TIMER
#ifdef VERSION_JP
#define OBJ_INVULN_TIMER(o) (*(s16 *)((u8 *)(o) + 0xD0))
#define OBJ_USED_ITEM_ID(o) (*((u8 *)(o) + 0xD2))
#define OBJ_ACTIVE_WEAPONS(o) (*((s8 *)(o) + 0xD3))
#define OBJ_PAD_E4(o) ((u8 *)(o) + 0xD4)
#define OBJ_SAVED_POS_Z(o) (*(s16 *)((u8 *)(o) + 0xE6))
#define OBJ_SIZE 0xE8
#else
#define OBJ_INVULN_TIMER(o) ((o)->invulnTimer)
#define OBJ_USED_ITEM_ID(o) ((o)->usedItemId)
#define OBJ_ACTIVE_WEAPONS(o) ((o)->activeWeapons)
#define OBJ_PAD_E4(o) ((o)->padE4)
#define OBJ_SAVED_POS_Z(o) ((o)->savedPosZ)
#define OBJ_SIZE 0xF8
#endif
#endif

#ifdef VERSION_JP
#define JP_PAD(m) ((((m) & 0xFF) << 8) | (((m) >> 8) & 0xFF))
#else
#define JP_PAD(m) (m)
#endif

#ifdef VERSION_JP
#define CLEAR_HOLD_STATE(o) g_PlayerAttachObj = 0; (o)->actionId = 0
#else
#define CLEAR_HOLD_STATE(o) (o)->actionId = 0; g_PlayerAttachObj = 0
#endif

#ifdef VERSION_JP
#define INIT_HEADING_10(o) \
    { \
        s32 _a = 0x10; \
        (o)->rotX = 0; \
        if ((o)->dirFlags & 1) { \
            _a = 0xF0; \
        } \
        (o)->timer = 10; \
        (o)->rotY = _a; \
        (o)->rot = 0; \
    }
#else
#define INIT_HEADING_10(o) common_ClearHudActionState(o)
#endif

/* Scratchpad words without a linker symbol are indexed from the base. */
extern u16 sp_BtnCancel;
extern u16 sp_BtnJump;

void common_SetHorizSpeedFromPad(Obj *);
void common_AdjustVertSpeedDownPad(Obj *);
void common_SetAnimFromStatus(Obj *);
extern Obj *g_HeldObj;
extern u8 g_PlayerJumpAnim[];

extern u8 g_PlayerIdleAnim[];
extern u8 common_hudFieldPairsA[];
extern u8 common_hudFieldPairsB[];
void common_SpawnShortAreaEffect(s32, s32, s32, s32);
#ifdef VERSION_JP
void common_PlayerState57Jp(Obj *);
#endif

#ifdef VERSION_JP
void x04_UseDepthRange90540(Obj *o);
#endif

/* Probably: generic object lifecycle: 0 activate (state 0x10), 1 run (stages 4/12 use ObjList4_Push), 2 advance, 3 free. */
void common_ObjLifecycle10(Obj *o) {
    switch (o->state) {
    case 0:
        o->active = 2;
        o->drawMode = 0x10;
        o->state++;
        break;
    case 1:
        if (g_GameState.stage == 4 || g_GameState.stage == 12) {
#ifdef VERSION_JP
            x04_UseDepthRange90540(o);
#else
            o->inView = 1;
            ObjList4_Push(o);
#endif
        } else {
            Obj_DispatchIfVisible(o);
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeProp(o);
        break;
    }
}

void x00_SyncLinkedPartsStartSix(void);
void x09_EventController(void);

/* Probably: stage-dependent hook (stage 0 / stage 9). */
void common_StageHook(void) {
    if (g_GameState.stage == 0) {
        x00_SyncLinkedPartsStartSix();
    } else if (g_GameState.stage == 9) {
        x09_EventController();
    }
}

/* Initialize the variant's bounds, update the animation and release the actor. */
void common_VariantBoundsLifecycle(Obj *o) {
    switch (o->state) {
    case 0:
        o->state++;
        if (o->variant == 0) {
            o->boxHalfW = 4;
            o->boxW = 8;
            o->boxHalfH = 170;
            o->boxH = 340;
            o->subtype = 1;
        } else if (o->variant == 1) {
            o->boxHalfW = 6;
            o->boxW = 8;
            o->boxHalfH = 170;
            o->boxH = 340;
        } else if (o->variant == 2) {
            o->boxHalfW = 6;
            o->boxW = 8;
            o->boxHalfH = 40;
            o->boxH = 180;
        } else if (o->variant == 3) {
            o->boxHalfW = 6;
            o->boxW = 8;
            o->boxHalfH = 100;
            o->boxH = 200;
        }
        *(s32 *)((u8 *)o + 0xA0) = 0;
        break;
    case 1:
        Obj_DispatchIfVisibleX(o, 0x40);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(o);
        break;
    }
}

/* Probably: reset HUD block counters/markers and the object's motion state. */
#ifndef VERSION_JP
void common_ResetHudAndMotion(Obj *o) {
    g_PlayerWork[8] = 0;
    g_PlayerWork[9] = 0;
    *(s16 *)(g_PlayerWork + 0xC) = 0;
    *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
    *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
    o->velX = 0;
    o->velY = 0;
    o->slopeAngle = 0;
    o->rotX = 0;
    o->rotY = 0;
    o->rot = 0;
}
#endif

/* Probably: init a 10-frame state; heading 0x10 or 0xF0 depending on facing bit. */
void common_ClearHudActionState(Obj *o) {
#ifdef VERSION_JP
    Actor_FreeProp(o);
#else
    s32 a = 0x10;
    o->timer = 10;
    o->rotX = 0;
    if (o->dirFlags & 1) {
        a = 0xF0;
    }
    o->rotY = a;
    o->rot = 0;
#endif
}

/* Approach the target angle with steps of four, two or one. */
void common_ApproachTargetAngle(Obj *o) {
    register s32 angle __asm__("a1") = o->rot;
    /* Test the signed distance and its unsigned copy in separate registers. */
    register u32 diff __asm__("v0") = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
    register s32 distance __asm__("v1");
    register u32 delta __asm__("a2");
    do {
        distance = diff;
    } while (0);
    delta = diff;
    if (distance) {
        diff = delta < 128;
        if (diff) {
            if (distance >= 4) diff = angle + 4;
            else if ((diff = distance < 2)) diff = angle + 1;
            else diff = angle + 2;
        } else {
            if (distance < 253) diff = angle - 4;
            else if ((diff = distance < 255)) diff = angle - 2;
            else diff = angle - 1;
        }
        o->rot = diff;
        o->rot = *(u8 *)&o->rot;
    }
}

extern u8 common_slopeAngleTable[];

/* Probably: set 0x8C from one of two per-index byte tables, chosen by flag. */
void common_SetRotFromIndexTable(Obj *o, s16 flag) {
    if (flag) {
        o->rot = common_slopeAngleTable[o->slopeAngle];
    } else {
        o->rot = common_slopeRotTable[o->slopeAngle];
    }
}

/* Step the angle using the wrapped difference from the table entry. */
void common_StepAngleTowardTable(Obj *o) {
    s32 angle = o->rot;
    /* Keep the low byte in v0 for the zero test, then compare the copy in a1. */
    register u32 diff __asm__("v0") = (u8)(common_slopeAngleTable[o->slopeAngle] - angle);
    register u32 delta __asm__("a1") = diff;
    if (diff) {
        diff = delta <= 128;
        o->rot = !diff ? angle + 1 : angle - 1;
    }
}

/* Probably: play sound 0x1C, start animation g_PlayerJumpAnim, reset and enter sub-state 5. */
void common_StartAnimDB0Sub5(Obj *o) {
    Sound_Play2(0x1C, 0x7F);
    o->groundState = 0;
    o->anim = g_PlayerJumpAnim;
    Anim_Step(o, 4);
    o->originX = 0;
    o->originY = 0;
    o->rotY = 0;
    o->rot = 0;
    o->throwAngle = 0;
    o->substate2 = 5;
}

/* Probably: advance angle 0xB6 by HUD 0xE and toggle HUD byte 8 when crossing quadrant ranges. */
void common_AdvanceSwingQuadrant(Obj *o) {
    u8 *h = g_PlayerWork;
    o->workA += *(u16 *)(h + 0xE);
    if ((u16)o->workA < 0x800) {
        h[8] = 1;
    }
    if ((u16)(o->workA - 0x800) < 0x800) {
        g_PlayerWork[8] = 0;
    }
    if ((u16)(o->workA + 0x7FF) < 0x800) {
        g_PlayerWork[8] = 0;
    }
    if ((u16)(o->workA + 0xFFF) < 0x800) {
        g_PlayerWork[8] = 1;
    }
}

void common_AdjustHorizAirSpeed(Obj *);
void common_ApplyGroupJumpGravity(Obj *);

/* Probably: move x by velocity 0x7C between two helper calls, then finish. */
void common_MoveVelX2AndFinish(Obj *o) {
    common_AdjustHorizAirSpeed(o);
    o->xRef->w += o->velX2 << 8;
    common_ApplyGroupJumpGravity(o);
    Obj_ApplyVelY2(o);
}

/* Steer one step toward the held direction and add a periodic rotation. */
void common_SteerHeldDirWithRot(Obj *o) {
    /* Copy the masked delta before reusing its register for the unsigned comparison. */
    volatile u16 *pad = g_PadHeld;
    s32 amplitude = 10;
    register u32 raw asm("v0");
    register u32 delta asm("a0");

    s32 current;
    s16 wave;

    if (!(*pad & JP_PAD(0xA0)))
        o->animStartFrame = 0;
    if (*pad & JP_PAD(0x40))
        amplitude = 8;
    if (*pad & JP_PAD(0x80))
        o->animStartFrame = 0xF0;
    if (*pad & JP_PAD(0x20))
        o->animStartFrame = 0x10;
    current = o->rotY;
    raw = ((u16)o->animStartFrame - current) & 0xFF;
    delta = raw;
    if (raw) {
        if ((raw = delta < 128))
            o->rotY = current + 1;
        else
            o->rotY = current - 1;
    }
    if (g_Stage == 3)
        o->rotX += 6;
    else
        o->rotX += 4;
    wave = Math_CosScale2((u8)o->rotX, amplitude);
    o->rot = (o->rotY + wave) & 0xFF;
}

/* Probably: animate, drift by g_WindVelX/AE and x velocity 0x7C; on timer expiry finish. */
void common_AnimateWindDriftTimer(Obj *o) {
    Anim_Tick(o);
    o->xRef->w += g_GameState.windX << 7;
    o->y.w += g_GameState.windY << 7;
    common_SetHorizSpeedFromPad(o);
    o->xRef->w += o->velX2 << 8;
    if (--o->timer <= 0) {
        o->timer = 0;
        common_AdjustVertSpeedDownPad(o);
        Obj_ApplyVelY2(o);
    }
}

/* Probably: lift y by an amount depending on sub-type (0x3) and whether |index 0xB0| <= 5. */
void common_LiftYBySubtypeIndex(Obj *o) {
    if (o->ledgeFall == 0) {
        if (o->subtype != 0) {
            if ((u16)(o->slopeAngle + 5) >= 11) {
                o->y.w += 0x50000;
            } else {
                o->y.w += 0x30000;
            }
        } else {
            if ((u16)(o->slopeAngle + 5) >= 11) {
                o->y.w += 0xC0000;
            } else {
                o->y.w += 0x80000;
            }
        }
    }
}

/* Probably: unless flag 0xAD is set, push the actor down by 0x7C000 (gravity step). */
void common_ApplyGravityStep(Obj *o) {
    if (o->ledgeFall == 0) {
        o->y.w += 0x7C000;
    }
}

extern s16 g_WeaponMaxActive[];

/* Spawn another object while the type-specific count is below its limit. */
void common_SpawnBelowTypeLimit(Obj *o, s32 mode) {
    /* Reserve the unused local space below the saved registers. */
    s32 unused[2];
    /* Preserve the type pointer and mode, then reuse the count for the limit test. */
    register u8 *type asm("s1") = &g_EquippedWeapon;
    register s32 saved asm("s0") = mode;
    register s32 count asm("v1") = OBJ_ACTIVE_WEAPONS(o);
    register s32 previous asm("a1") = count;
    Obj *child;

    if ((count = count < g_WeaponMaxActive[*type])) {
        register s32 next asm("v0") = previous + 1;
        OBJ_ACTIVE_WEAPONS(o) = next;
        child = PoolEC_Alloc();
        if (child) {
            child->active = 1;
            child->type = *type;
            child->substate = saved;
            child->substate2 = 0;
        }
    }
}

void Obj_SetVelocityFromAngle2(Obj *, s32, s32);

/* Probably: move by (0xB6, 0xB2), drift with the wind/scroll vector, then commit position. */
void common_MoveWithWindDrift(Obj *o) {
    Obj_SetVelocityFromAngle2(o, *(s16 *)&o->workA, o->moveSpeed);
    o->xRef->w += g_GameState.windX << 8;
    o->y.w += g_GameState.windY << 8;
    Obj_ApplyVelocity(o);
}

/* Convert a signed turn to a wrapped byte angle. */
void common_WrapTurnByteAngle(Obj *o) {
    s32 padding[2]; /* Preserve the local frame. */
    /* Keep the signed test separate from the scaled angle. */
    register s32 turn asm("v1");
    s32 angle;

    turn = o->slopeAngle;
    angle = turn;
    if (turn < 0) {
        angle = angle * 4 + 256;
        goto store;
    } else if (turn > 0) {
        angle *= 4;
    store:
        o->workA = angle & 255;
    } else {
        o->workA = 0;
        return;
    }
}

/* Probably: set HUD animation id (0x2C), call common_SetAnimFromStatus, start anim, latch 0x2C into 0x2E. */
void common_SetHudAnimAndLatch(Obj *o, s16 id, s16 arg) {
    *(s16 *)(g_PlayerWork + 0x2C) = id;
    common_SetAnimFromStatus(o);
    Anim_Step(o, arg);
    *(s16 *)(g_PlayerWork + 0x2E) = *(s16 *)(g_PlayerWork + 0x2C);
}

/* Start the requested animation at the given frame when its id changes. */
void common_StartAnimAtFrame(void *o, s32 id, s32 frame) {
    /* Keep the status pointer separate from the third argument until the frame is saved. */
    register u8 *h asm("a3") = g_PlayerWork;

    *(u16 *)(h + 0x2C) = id;
    if (*(u16 *)(h + 0x2E) != (u16)id) {
        *(u16 *)(h + 0x2C) = id;
        common_SetAnimFromStatus(o);
        Anim_Step(o, frame);
        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
    }
}

/* Probably: set HUD animation id (0x2C); if it differs from the current one (0x2E), restart the
   animation (inlined common_SetHudAnimAndLatch body, hence the second store). */
void common_SetHudAnimIfChanged(Obj *o, s32 id) {
    u8 *h = g_PlayerWork;
    *(u16 *)(h + 0x2C) = id;
    if (*(u16 *)(h + 0x2E) != (u16)id) {
        *(u16 *)(h + 0x2C) = id;
        common_SetAnimFromStatus(o);
        Anim_Step(o, 0);
        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
    }
}

extern u8 g_SharedObjAnimE[];
extern u8 g_PlayerIdleWindAnim[];

/* Probably: pick idle animation; a windy variant in stage 3 when g_WindVelX != 0. */
void common_SelectIdleAnim(Obj *o) {
    if (g_GameState.stage == 3 && g_GameState.windX != 0) {
        o->anim = g_SharedObjAnimE;
        Anim_ReloadCountdown(o);
    } else {
        o->anim = g_PlayerIdleWindAnim;
        Anim_Step(o, 3);
    }
    o->rot = 0;
}

/* Tilt according to the current frame and facing, then restore the idle animation. */
void common_TiltFrameRestoreIdle(Obj *o) {
    switch (*(u16 *)o->anim) {
#ifdef VERSION_JP
    case 85:
#else
    case 71:
#endif
        o->rot = 0;
        break;
#ifdef VERSION_JP
    case 300 ... 302:
#else
    case 250 ... 252:
#endif
        if (o->dirFlags & 1) {
            if (o->rot > 0)
                o->rot = -o->rot;
            o->rot -= 4;
            if (o->rot < -32)
                o->rot = -32;
        } else {
            if (o->rot < 0)
                o->rot = -o->rot;
            o->rot += 4;
            if (o->rot > 32)
                o->rot = 32;
        }
        break;
    default:
        if (o->dirFlags & 1) {
            if (o->rot > 128)
                o->rot = (256 - o->rot) & 255;
            o->rot = (o->rot + 4) & 255;
            if (o->rot > 64) {
                if (g_Stage == 3 && g_WindVelX) {
                    o->anim = g_SharedObjAnimE;
                    Anim_ReloadCountdown(o);
                } else {
                    o->anim = g_PlayerIdleWindAnim;
                    Anim_Step(o, 3);
                }
                o->rot = 0;
            }
        } else {
            if (o->rot < 128)
                o->rot = (256 - o->rot) & 255;
            o->rot = (o->rot - 4) & 255;
            if (o->rot < 192) {
                if (g_Stage == 3 && g_WindVelX) {
                    o->anim = g_SharedObjAnimE;
                    Anim_ReloadCountdown(o);
                } else {
                    o->anim = g_PlayerIdleWindAnim;
                    Anim_Step(o, 3);
                }
                o->rot = 0;
            }
        }
        break;
    }
}

extern Obj *g_PlayerThrownObj;

/* Probably: if 0xAC >= 2, make g_PlayerThrownObj the current object (g_HeldObj) and set its state 2/0. */
#ifndef VERSION_JP
void common_HandControlToObj47C(Obj *o) {
    if (o->actionId >= 2) {
        g_HeldObj = g_PlayerThrownObj;
        g_HeldObj->state = 2;
        g_HeldObj->substate = 2;
        g_HeldObj->substate2 = 0;
    }
    o->actionId = 0;
}
#endif

extern s32 g_PlayerAttachObj;

/* Probably: like common_HandControlToObj47C (hand control to g_PlayerThrownObj), then clear more state; sets 0xC7. */
void common_HandControlAndClear(Obj *o) {
    if (o->actionId >= 2) {
        g_HeldObj = g_PlayerThrownObj;
        g_HeldObj->state = 2;
        g_HeldObj->substate = 2;
        g_HeldObj->substate2 = 0;
    }
    CLEAR_HOLD_STATE(o);
    o->auxFlag = 1;
    o->wallFlags = 0;
    o->auxParamA = 0;
    OBJ_ACTIVE_WEAPONS(o) = 0;
    g_PlayerWork[0] = 0;
}

extern s16 sp_ActorPoolAvail;
extern s16 common_effectOffsets[2][8][2];

/* Choose an effect by player preset and spawn it at a frame-dependent offset. */
s16 common_SpawnPresetEffect(void) {
    s32 effect = 0;
    Obj *p;
    s16 *d;
    Fix32 *x;

    switch (g_PlayerOutfit) {
    case 1:
        effect = 5;
        break;
    case 2:
        effect = (*(u16 *)&sp_FrameCount & 1) + 5;
        break;
    case 3:
        effect = 1;
        break;
    }
    if (effect) {
        if (sp_ActorPoolAvail < 6) {
            return 0;
        }
        p = Actor_AllocEffect();
        if (p) {
            p->active = 1;
            p->type = OBJ_EFFECT_PLAYER_AURA;
            /* Load the X pointer first and preserve the order of the three coordinate stores. */
            x = *(Fix32 *volatile *)&p->xRef;
            p->subtype = g_PlayerOutfit - 1;
            p->variant = effect;
            d = common_effectOffsets[0][(*(u16 *)&sp_FrameCount + 2) & 7];
            *(volatile s16 *)&p->x.h.i = g_PlayerX;
            *(volatile s16 *)&p->y.h.i = g_PlayerY;
            *(volatile s16 *)&p->z.h.i = g_PlayerZ;
            x->h.i += d[0];
            p->y.h.i += d[1];
            p->substate = 1;
        }
    }
    return effect;
}

/* Probably: spawn a type-0x31 effect at (x, y, z) with a random offset from common_effectOffsets (bank chosen by flag bit 0). */
void common_SpawnRandomBurstOffset(s32 flag, s16 x, s16 y, s16 z) {
    Obj *p;
    s16 *d;
    if (common_SpawnPresetEffect() == 0 && sp_ActorPoolAvail >= 6) {
        p = Actor_AllocEffect();
        if (p != NULL) {
            p->active = 1;
            p->type = OBJ_EFFECT_RANDOM_BURST;
            p->subtype = 1;
            p->x.h.i = x;
            p->y.h.i = y;
            p->z.h.i = z;
            d = common_effectOffsets[flag & 1][*(u16 *)&sp_FrameCount & 7];
            p->xRef->h.i += d[0];
            p->y.h.i += d[1];
        }
    }
}

/* Probably: play sound 0x1C, clear HUD byte 8 and the object's state bytes. */
void common_ClearStateWithSfx1C(Obj *o) {
    Sound_Play2(0x1C, 0x7F);
    g_PlayerWork[8] = 0;
    o->eventFlag = 0;
    o->actionId = 0;
    o->groundState = 0;
    o->contactState = 0;
    o->throwAngle = 0;
    o->substate = 0;
    o->substate2 = 0;
}

/* Reset movement on contact and choose a release animation by facing direction. */
void common_ResetMotionPickReleaseAnim(Obj *o) {
    Obj *e;
    u8 *h;

    if (o->hitFlag) {
        o->throwAngle = 0;
        o->contactState = 0;
        o->eventFlag = 0;
        o->actionId = 0;
        o->groundState = 0;
        o->rot = common_slopeRotTable[o->slopeAngle];
        if (o->groundAttr & 8) {
            g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
            if ((o->groundAttr & 1) != o->dirFlags) {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 8;
                if (*(u16 *)(h + 0x2E) != 8) {
                    *(u16 *)(h + 0x2C) = 8;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                Anim_Step(o, 2);
            } else {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 17;
                if (*(u16 *)(h + 0x2E) != 17) {
                    *(u16 *)(h + 0x2C) = 17;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            }
            o->substate = 27;
        } else {
            Sound_Play2(28, 127);
            g_PlayerWork[8] = 0;
            o->substate = 0;
        }
        o->substate2 = 0;
    }
    e = g_LinkedObj;
    if (e != NULL && e->type == 0x14 && Coll_ProbeGroundThreePoints(o, 0, 0)) {
        Sound_Play2(0x1C, 0x7F);
        g_PlayerWork[8] = 0;
        o->eventFlag = 0;
        o->actionId = 0;
        o->groundState = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->substate = 0;
        o->substate2 = 0;
    }
}


/* Probably: release a held/grab state (sound 0x1C, clear grab fields) when flag 0x69
   is set, or when the held object (g_LinkedObj, type 0x14) reports contact. */
void common_ReleaseGrabState(Obj *o) {
    Obj *e;

    if (o->hitFlag) {
        Sound_Play2(0x1C, 0x7F);
        g_PlayerWork[8] = 0;
        o->eventFlag = 0;
        o->actionId = 0;
        o->groundState = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->substate = 0;
        o->substate2 = 0;
    }
    e = g_LinkedObj;
    if (e != NULL && e->type == 0x14 && Coll_ProbeGroundThreePoints(o, 0, 0)) {
        Sound_Play2(0x1C, 0x7F);
        g_PlayerWork[8] = 0;
        o->eventFlag = 0;
        o->actionId = 0;
        o->groundState = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->substate = 0;
        o->substate2 = 0;
    }
}

/* Apply velocity (0x80, 0x82, 8.8) to the actor position. */
void common_ApplyVel8_8(Obj *o) {
    o->xRef2->w += o->velX << 8;
    o->y.w += o->velY << 8;
}


/* Probably: keep facing bit of 0x2E, then set it from pad input g_PadHeld (0x20 / 0x80). */
void common_SetFacingFromPad(Obj *o) {
    u16 f = o->dirFlags & 1;
    volatile u16 *pad = g_PadHeld;
    o->dirFlags = f;
    if (*pad & JP_PAD(0x20)) {
        o->dirFlags = 0;
    } else if (*pad & JP_PAD(0x80)) {
        o->dirFlags = 1;
    } else {
        o->dirFlags = f | 2;
    }
}

/* Probably: common_SetFacingFromPad plus flags 8 (pad 0x10) and 4 (pad 0x40). */
void common_SetFacingAndVertFromPad(Obj *o) {
    u16 f = o->dirFlags & 1;
    volatile u16 *pad = g_PadHeld;
    volatile u16 *pad2;
    o->dirFlags = f;
    if (*pad & JP_PAD(0x20)) {
        o->dirFlags = 0;
    } else if (*pad & JP_PAD(0x80)) {
        o->dirFlags = 1;
    } else {
        o->dirFlags = f | 2;
    }
    pad2 = g_PadHeld;
    if (*pad2 & JP_PAD(0x10)) {
        o->dirFlags |= 8;
    }
    if (*pad2 & JP_PAD(0x40)) {
        o->dirFlags |= 4;
    }
}

/* Probably: like common_DirFlagsFromPad but derives 0x2E from up/left/right input and the old facing bit. */
void common_DirFlagsFromPadUpLR(Obj *o) {
    volatile u16 *pad = g_PadHeld;
    u16 f = o->dirFlags & 1;
    o->dirFlags = f;
    if (*pad & JP_PAD(0x10)) {
        if (*pad & JP_PAD(0x80)) {
            o->dirFlags = 5;
        } else if (*pad & JP_PAD(0x20)) {
            o->dirFlags = 4;
        } else if (f) {
            o->dirFlags = 7;
        } else {
            o->dirFlags = 6;
        }
    } else {
        if (*pad & JP_PAD(0x80)) {
            o->dirFlags = 3;
        } else if (*pad & JP_PAD(0x20)) {
            o->dirFlags = 2;
        } else if (f) {
            o->dirFlags = 3;
        } else {
            o->dirFlags = 2;
        }
    }
}

/* Probably: variant of common_DirFlagsFromPadUpLR (directional flags from pad input and facing). */
void common_DirFlagsFromPadUpLR2(Obj *o) {
    volatile u16 *pad = g_PadHeld;
    u16 f = o->dirFlags & 1;
    o->dirFlags = f;
    if (*pad & JP_PAD(0x10)) {
        if (*pad & JP_PAD(0x80)) {
            o->dirFlags = 5;
        } else if (*pad & JP_PAD(0x20)) {
            o->dirFlags = 4;
        } else if (f) {
            o->dirFlags = 7;
        } else {
            o->dirFlags = 6;
        }
    } else {
        if (*pad & JP_PAD(0x80)) {
            o->dirFlags = 1;
        } else if (*pad & JP_PAD(0x20)) {
            o->dirFlags = 0;
        } else if (f) {
            o->dirFlags = 3;
        } else {
            o->dirFlags = 2;
        }
    }
}

/* Probably: compute 0x2E direction flags from pad input g_PadHeld and current facing. */
void common_DirFlagsFromPad(Obj *o) {
    volatile u16 *pad;
    if (o->dirFlags & 1) {
        pad = g_PadHeld;
        if (!(*pad & JP_PAD(0x10))) {
            o->dirFlags = 3;
        } else if (*pad & JP_PAD(0x80)) {
            o->dirFlags = 5;
        } else {
            o->dirFlags = 7;
        }
    } else {
        pad = g_PadHeld;
        if (!(*pad & JP_PAD(0x10))) {
            o->dirFlags = 2;
        } else if (*pad & JP_PAD(0x20)) {
            o->dirFlags = 4;
        } else {
            o->dirFlags = 6;
        }
    }
}

extern u8 g_SharedObjAnimA[];
extern u8 g_SharedObjAnimI[];
extern u8 g_SharedObjAnimJ[];
extern u8 g_SharedObjAnimL[];

/* Select an animation and map the current frame to its new sequence. */
void common_SwitchAnimMapFrame(Obj *o, u16 animation) {
    s32 frame = 0;

    switch (animation) {
    case 0:
        o->anim = g_PlayerIdleAnim;
        Anim_ReloadCountdown(o);
        break;
    case 1:
        switch (*(u16 *)o->anim) {
#ifdef VERSION_JP
        case 8: case 22: case 38: frame = 0; break;
        case 9: case 23: frame = 1; break;
        case 10: case 24: frame = 2; break;
        case 11: case 25: frame = 3; break;
        case 12: case 26: case 27: frame = 4; break;
        case 13: case 28: frame = 5; break;
        case 14: case 29: frame = 6; break;
        case 15: case 30: frame = 7; break;
        case 16: case 31: frame = 8; break;
        case 17: case 32: frame = 9; break;
        case 18: case 33: frame = 10; break;
        case 19: case 34: case 35: frame = 11; break;
        case 20: case 36: frame = 12; break;
        case 21: case 37: frame = 13; break;
#else
        case 8: case 24: frame = 0; break;
        case 9: frame = 1; break;
        case 10: frame = 2; break;
        case 12: frame = 3; break;
        case 13: frame = 4; break;
        case 14: frame = 5; break;
        case 15: frame = 6; break;
        case 16: frame = 7; break;
        case 17: frame = 8; break;
        case 18: frame = 9; break;
        case 19: frame = 10; break;
        case 20: frame = 11; break;
        case 21: frame = 12; break;
        case 22: frame = 13; break;
#endif
        }
        o->anim = g_SharedObjAnimA;
        Anim_Step(o, frame);
        break;
    case 2:
        switch (*(u16 *)o->anim) {
#ifdef VERSION_JP
        case 22: case 38: case 54: frame = 0; break;
        case 9: case 23: case 39: frame = 1; break;
        case 10: case 24: case 40: frame = 2; break;
        case 11: case 25: case 41: frame = 3; break;
        case 26: case 42: frame = 4; break;
        case 12: case 27: case 43: frame = 5; break;
        case 13: case 28: case 44: frame = 6; break;
        case 14: case 29: case 45: frame = 7; break;
        case 15: case 30: case 46: frame = 8; break;
        case 16: case 31: case 47: frame = 9; break;
        case 17: case 32: case 48: frame = 10; break;
        case 18: case 33: case 49: frame = 11; break;
        case 34: case 50: frame = 12; break;
        case 19: case 35: case 51: frame = 13; break;
        case 20: case 36: case 52: frame = 14; break;
        case 21: case 37: case 53: frame = 15; break;
#else
        case 17: case 34: frame = 0; break;
        case 18: case 35: frame = 1; break;
        case 19: case 36: frame = 2; break;
        case 20: case 37: frame = 3; break;
        case 38: frame = 4; break;
        case 21: case 39: frame = 5; break;
        case 22: case 40: frame = 6; break;
        case 24: case 25: frame = 7; break;
        case 9: case 26: frame = 8; break;
        case 10: case 27: frame = 9; break;
        case 12: case 28: frame = 10; break;
        case 13: case 29: frame = 11; break;
        case 30: frame = 12; break;
        case 14: case 31: frame = 13; break;
        case 15: case 32: frame = 14; break;
        case 16: case 33: frame = 15; break;
#endif
        }
        o->anim = g_SharedObjAnimI;
        Anim_Step(o, frame);
        break;
    case 3:
        switch (*(u16 *)o->anim) {
#ifdef VERSION_JP
        case 38: case 54: frame = 0; break;
        case 23: case 39: frame = 1; break;
        case 24: case 40: frame = 2; break;
        case 25: case 41: frame = 3; break;
        case 26: case 42: frame = 4; break;
        case 27: case 43: frame = 5; break;
        case 28: case 44: frame = 6; break;
        case 29: case 45: frame = 7; break;
        case 30: case 46: frame = 8; break;
        case 31: case 47: frame = 9; break;
        case 32: case 48: frame = 10; break;
        case 33: case 49: frame = 11; break;
        case 34: case 50: frame = 12; break;
        case 35: case 51: frame = 13; break;
        case 36: case 52: frame = 14; break;
        case 37: case 53: frame = 15; break;
#else
        case 18: case 40: frame = 0; break;
        case 19: case 25: frame = 1; break;
        case 20: case 26: frame = 2; break;
        case 21: case 27: frame = 3; break;
        case 22: case 28: frame = 4; break;
        case 23: case 29: frame = 5; break;
        case 24: case 30: frame = 6; break;
        case 9: case 31: frame = 7; break;
        case 10: case 32: frame = 8; break;
        case 11: case 33: frame = 9; break;
        case 12: case 34: frame = 10; break;
        case 13: case 35: frame = 11; break;
        case 14: case 36: frame = 12; break;
        case 15: case 37: frame = 13; break;
        case 16: case 38: frame = 14; break;
        case 17: case 39: frame = 15; break;
#endif
        }
        o->anim = g_SharedObjAnimJ;
        Anim_Step(o, frame);
        break;
    case 33:
        switch (*(u16 *)o->anim) {
#ifdef VERSION_JP
        case 273: frame = 1; break;
        case 274: frame = 2; break;
        case 275: frame = 3; break;
        case 276: frame = 4; break;
        case 277: frame = 5; break;
        case 278: frame = 6; break;
        case 279: frame = 7; break;
        case 280: frame = 0; break;
#else
        case 223: frame = 1; break;
        case 224: frame = 2; break;
        case 225: frame = 3; break;
        case 226: frame = 4; break;
        case 227: frame = 5; break;
        case 228: frame = 6; break;
        case 229: frame = 7; break;
        case 230: frame = 0; break;
#endif
        }
        o->anim = g_SharedObjAnimL;
        Anim_Step(o, frame);
        break;
    }
}

void common_SwitchAnimMapFrame(Obj *, u16);

/* Select a movement animation from speed and input and start it when it changes. */
void common_SelectMoveAnim(u8 *data) {
    Obj *o = (Obj *)data;
    s32 speed;

    if (!o->moveSpeed) {
        *(u16 *)(g_PlayerWork + 0x2C) = 0;
    } else {
        if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm) && o->state == 1) {
            *(u16 *)(g_PlayerWork + 0x2C) = 33;
        } else {
            speed = o->moveSpeed;
            if (speed < -323) {
                *(u16 *)(g_PlayerWork + 0x2C) = 3;
            } else if (speed < -132) {
                *(u16 *)(g_PlayerWork + 0x2C) = 2;
            } else if (speed < 0) {
                *(u16 *)(g_PlayerWork + 0x2C) = 1;
            } else if (speed >= 324) {
                *(u16 *)(g_PlayerWork + 0x2C) = 3;
            } else if (speed >= 133) {
                *(u16 *)(g_PlayerWork + 0x2C) = 2;
            } else if (speed > 0) {
                *(u16 *)(g_PlayerWork + 0x2C) = 1;
            }
        }
        if (o->subtype) {
            *(u16 *)(g_PlayerWork + 0x2C) = 33;
        }
    }
    if (*(u16 *)(g_PlayerWork + 0x2E) != *(u16 *)(g_PlayerWork + 0x2C)) {
        common_SwitchAnimMapFrame(o, *(u16 *)(g_PlayerWork + 0x2C));
        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
    }
}

typedef struct {
#ifdef VERSION_JP
    void *animation[74];
#else
    void *animation[90];
#endif
} CommonAnimations;

/* The shared animation table precedes the area jump tables. */
const CommonAnimations common_defaultAnims = {{
#ifdef VERSION_JP
    g_PlayerIdleAnim, g_PlayerIdleAnim + 0x48, g_PlayerIdleAnim + 0xBC, g_PlayerIdleAnim + 0x140,
    g_PlayerIdleAnim - 0x1D4, g_PlayerIdleAnim + 0x46C, g_PlayerIdleAnim + 0x398, g_PlayerIdleAnim + 0x374,
    g_PlayerIdleAnim + 0x82C, g_PlayerIdleAnim - 0xCC, g_PlayerIdleAnim - 0xA4, g_PlayerIdleAnim - 0x9C,
    g_PlayerIdleAnim - 0x34, g_PlayerIdleAnim - 0x1B4, g_PlayerIdleAnim - 0x1A4, g_PlayerIdleAnim - 0x14C,
    g_PlayerIdleAnim + 0x238, g_PlayerIdleAnim - 0x24, g_PlayerIdleAnim - 0x18, g_PlayerIdleAnim,
    g_PlayerIdleAnim + 0x4A0, g_PlayerIdleAnim + 0x4A8, g_PlayerIdleAnim + 0x4B0, g_PlayerIdleAnim + 0x4B8,
    g_PlayerIdleAnim + 0x4EC, g_PlayerIdleAnim + 0x4F4, g_PlayerIdleAnim + 0x1C4, g_PlayerIdleAnim + 0x4B0,
    g_PlayerIdleAnim + 0x4B0, g_PlayerIdleAnim - 0xD4, g_PlayerIdleAnim + 0x2D0, g_PlayerIdleAnim + 0x424,
    g_PlayerIdleAnim + 0x7B8, g_PlayerIdleAnim + 0x8DC, g_PlayerIdleAnim + 0x78C, g_PlayerIdleAnim + 0x31C,
    g_PlayerIdleAnim - 0x214, g_PlayerIdleAnim + 0x51C, g_PlayerIdleAnim + 0x844, g_PlayerIdleAnim + 0x878,
    g_PlayerIdleAnim + 0x7A4, g_PlayerIdleAnim + 0x920, g_PlayerIdleAnim + 0x1D4, g_PlayerIdleAnim + 0x954,
    g_PlayerIdleAnim + 0x998, g_PlayerIdleAnim - 0x68, g_PlayerIdleAnim + 0x304, g_PlayerIdleAnim + 0x260,
    g_PlayerIdleAnim + 0x8BC, g_PlayerIdleAnim + 0x6C0, g_PlayerIdleAnim + 0x740, g_PlayerIdleAnim + 0x758,
    g_PlayerIdleAnim + 0x768, g_PlayerIdleAnim + 0x9DC, g_PlayerIdleAnim + 0xA00, g_PlayerIdleAnim + 0x288,
    g_PlayerIdleAnim + 0x89C, g_PlayerIdleAnim + 0xA80, g_PlayerIdleAnim + 0xA90, g_PlayerIdleAnim + 0xAA0,
    g_PlayerIdleAnim + 0xAA8, g_PlayerIdleAnim + 0xAB8, g_PlayerIdleAnim + 0xAD8, g_PlayerIdleAnim + 0xAFC,
    g_PlayerIdleAnim + 0xB04, g_PlayerIdleAnim + 0xB0C, g_PlayerIdleAnim + 0xB40, g_PlayerIdleAnim + 0xB54,
    g_PlayerIdleAnim + 0xC18, g_PlayerIdleAnim + 0xC4C, g_PlayerIdleAnim + 0xC7C, g_PlayerIdleAnim + 0xBB4,
    g_PlayerIdleAnim + 0x10, g_PlayerIdleAnim + 0x8
#else
    g_PlayerIdleAnim, g_PlayerIdleAnim + 0xCC, g_PlayerIdleAnim + 0x140, g_PlayerIdleAnim + 0x1C4,
    g_PlayerIdleAnim + 0x3A0, g_PlayerIdleAnim + 0x620, g_PlayerIdleAnim + 0x4C4, g_PlayerIdleAnim + 0x4A0,
    g_PlayerIdleAnim + 0x9E8, g_PlayerIdleAnim + 0x508, g_PlayerIdleAnim + 0x598, g_PlayerIdleAnim + 0x5A0,
    g_PlayerIdleAnim + 0x608, g_PlayerIdleAnim + 0x3C8, g_PlayerIdleAnim + 0x3D8, g_PlayerIdleAnim + 0x438,
    g_PlayerIdleAnim + 0x2BC, g_PlayerIdleAnim + 0x99C, g_PlayerIdleAnim + 0x9A8, g_PlayerIdleAnim,
    g_PlayerIdleAnim + 0x698, g_PlayerIdleAnim + 0x6A0, g_PlayerIdleAnim + 0x6A8, g_PlayerIdleAnim + 0x6B0,
    g_PlayerIdleAnim + 0x6E4, g_PlayerIdleAnim + 0x6EC, g_PlayerIdleAnim + 0x248, g_PlayerIdleAnim + 0x6A8,
    g_PlayerIdleAnim + 0x6A8, g_PlayerIdleAnim + 0x430, g_PlayerIdleAnim + 0x354, g_PlayerIdleAnim + 0x558,
    g_PlayerIdleAnim + 0x950, g_PlayerIdleAnim + 0xA98, g_PlayerIdleAnim + 0x924, g_PlayerIdleAnim + 0x498,
    g_PlayerIdleAnim + 0x8C, g_PlayerIdleAnim + 0x714, g_PlayerIdleAnim + 0xA00, g_PlayerIdleAnim + 0xA34,
    g_PlayerIdleAnim + 0x93C, g_PlayerIdleAnim + 0xADC, g_PlayerIdleAnim + 0x258, g_PlayerIdleAnim + 0xB10,
    g_PlayerIdleAnim + 0xB54, g_PlayerIdleAnim + 0x5D4, g_PlayerIdleAnim + 0x388, g_PlayerIdleAnim + 0x2E4,
    g_PlayerIdleAnim + 0xA78, g_PlayerIdleAnim + 0x858, g_PlayerIdleAnim + 0x8D8, g_PlayerIdleAnim + 0x8F0,
    g_PlayerIdleAnim + 0x900, g_PlayerIdleAnim + 0xB98, g_PlayerIdleAnim + 0xBBC, g_PlayerIdleAnim + 0x30C,
    g_PlayerIdleAnim + 0xA58, g_PlayerIdleAnim + 0xCC0, g_PlayerIdleAnim + 0xCD0, g_PlayerIdleAnim + 0xCE0,
    g_PlayerIdleAnim + 0xCE8, g_PlayerIdleAnim + 0xCF8, g_PlayerIdleAnim, g_PlayerIdleAnim,
    g_PlayerIdleAnim, g_PlayerIdleAnim + 0xEB8, g_PlayerIdleAnim + 0xEEC, g_PlayerIdleAnim + 0xD70,
    g_PlayerIdleAnim + 0xE34, g_PlayerIdleAnim + 0xE68, g_PlayerIdleAnim, g_PlayerIdleAnim + 0xDD0,
    g_PlayerIdleAnim + 0x5C, g_PlayerIdleAnim + 0x54, g_PlayerIdleAnim + 0xF18, g_PlayerIdleAnim + 0xF34,
    g_PlayerIdleAnim + 0xF4C, g_PlayerIdleAnim + 0xD18, g_PlayerIdleAnim + 0xC94, g_PlayerIdleAnim + 0xD28,
    g_PlayerIdleAnim + 0xF5C, g_PlayerIdleAnim + 0xF70, g_PlayerIdleAnim + 0xFC8, g_PlayerIdleAnim + 0xFE8,
    g_PlayerIdleAnim + 0xFF8, g_PlayerIdleAnim + 0x1008, g_PlayerIdleAnim + 0x1010, g_PlayerIdleAnim + 0x1020,
    g_PlayerIdleAnim + 0x1028, g_PlayerIdleAnim + 0x1028,
#endif
}};

/* Set the animation indexed by the current status entry. */
void common_SetAnimFromStatus(Obj *o) {
    CommonAnimations table = common_defaultAnims;
    o->anim = table.animation[*(u16 *)(g_PlayerWork + 0x2C)];
}

extern u8 g_SharedObjAnimK[];

/* Reset contact flags and select the next action from the contact type. */
void common_SelectActionFromContact(Obj *o, s32 mode) {
    if (o->actionId >= 2) {
        g_HeldObj = g_PlayerThrownObj;
        g_HeldObj->state = 2;
        g_HeldObj->substate = 2;
        g_HeldObj->substate2 = 0;
    }
    CLEAR_HOLD_STATE(o);
    o->auxFlag = 1;
    o->wallFlags = 0;
    o->auxParamA = 0;
    OBJ_ACTIVE_WEAPONS(o) = 0;
    g_PlayerWork[0] = 0;
    switch (o->contactState) {
    case 1:
        o->velX2 = 0;
        o->velY2 = 0;
        o->substate = 7;
        o->substate2 = 0;
        break;
    case 2:
        o->velX2 = 0;
        o->velY2 = 0;
        o->substate = 6;
        o->substate2 = 0;
        break;
    case 3:
        if ((u16)(o->velX2 + 448) > 896)
            g_PlayerWork[5] = 1;
        o->anim = g_SharedObjAnimK;
        Anim_ReloadCountdown(o);
        o->depth = 0;
        o->originX = g_LinkedObj->xRef->h.i + o->workB + 4;
        o->originY = g_LinkedObj->y.h.i + (s16)o->workC - 4;
        o->xRef->h.i = o->originX;
        o->y.h.i = o->originY + 12;
        o->substate = 5;
        o->substate2 = 0;
        break;
    case 4:
        if ((g_LinkedObj->dispatchList & 127) == 2) {
            Sound_Play(30, 28);
            o->substate = 8;
            o->substate2 = 0;
        } else {
            if (g_LinkedObj->type == 2)
                g_LinkedObj->hitFlag = 1;
            Sound_Play(30, 28);
            o->substate = 8;
            o->substate2 = 0;
        }
        break;
    case 5:
        o->velX2 = 0;
        o->velY2 = 0;
        o->animIndex = o->xRef->h.i;
        o->animStartFrame = o->y.h.i;
        o->substate = (s16)mode ? 12 : 36;
        o->substate2 = 0;
        break;
    case 6:
        o->velX2 = 0;
        o->velY2 = 0;
        Sound_Play2(4, 127);
        o->substate = (s16)mode ? 13 : 37;
        o->substate2 = 0;
        break;
    case 7:
        if (g_Stage == 10)
            o->substate = 70;
        else
            o->substate = 34;
        o->substate2 = 0;
        break;
    case 8:
        o->substate = 46;
        o->substate2 = 0;
        break;
    case 9:
        o->velX2 = 0;
        o->velY2 = 0;
        o->substate = 6;
        o->substate2 = 0;
        break;
    case 10:
    case 11:
    case 12:
        o->substate = 47;
        o->substate2 = 0;
        break;
    }
}

/* Resolve contact flags and trigger the alternate action when available. */
s32 common_ResolveContactAltAction(Obj *o) {
    s32 result = 0;
    /* Keep the action intact through the byte tests and the range check. */
    register s32 range asm("v0");
    register s32 action asm("a2");
    s32 flags;

    if (o->groundAttr) {
        action = o->substate;
        o->velY2 = 0;
        o->groundState = 0;
        if ((u8)action != 16 && (u8)action != 23 && (u8)action != 27 &&
            (u32)(range = action - 30) >= 2) {
            flags = o->groundAttr;
            /* A narrow response in a1 keeps GCC from folding the speed test
               into the result or reusing the low bit of the contact flags. */
            if (flags & 2) {
                if (flags & 1) {
                    if (o->moveSpeed < -324) {
                        register u16 response asm("a1") = 1;
                        result = response;
                    }
                } else if (o->moveSpeed > 324) {
                    register u16 response asm("a1") = 1;
                    result = response;
                }
            } else if (flags & 4) {
                result = 2;
            } else if (flags & 8) {
                result = 3;
            } else if (flags & 16) {
                if (flags & 1) {
                    if (o->moveSpeed < -324)
                        result = 4;
                } else if (o->moveSpeed > 324) {
                    result = 4;
                }
            } else if (flags & 64) {
                result = 5;
            }
        }
        if (o->groundAttr & 32 && o->substate != 31) {
            if (!g_PlayerWork[0] && !o->auxParamA) {
                g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                o->substate = 31;
                o->substate2 = 0;
            }
            result = 0;
        }
    }
    return result;
}

/* Select a response to contact, or accelerate downward while unsupported. */
void common_ContactResponseOrFall(Obj *o) {
    o->ledgeFall = 0;
    if (o->statusFlags != 2) {
        switch (common_ResolveContactAltAction(o)) {
        case 1:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            g_PlayerWork[8] = o->dirFlags & 1;
            o->substate = 16;
            o->substate2 = 0;
            break;
        case 2:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            g_PlayerWork[8] = o->dirFlags & 1;
            o->substate = 23;
            o->substate2 = 0;
            break;
        case 3:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            g_PlayerWork[8] = o->dirFlags & 1;
            o->substate = 27;
            o->substate2 = 0;
            break;
        case 4:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            g_PlayerWork[8] = o->dirFlags & 1;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->substate = 30;
            o->substate2 = 0;
            break;
        case 5:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            g_PlayerWork[8] = o->dirFlags & 1;
            o->substate = 33;
            o->substate2 = 0;
            break;
        }
    }
    Coll_ProbeGroundThreePoints(o, 0, 0);
    if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
        o->ledgeFall = 1;
        o->velY2 += 547;
        o->y.w += o->velY2 * 256;
        *(u16 *)(g_PlayerWork + 32) = 33;
        if (o->velY2 > 1094) {
            o->ledgeFall = 0;
            /* Keep the velocity reset ahead of the contact state change. */
            ((volatile Obj *)o)->velY2 = 0;
            ((volatile Obj *)o)->groundState = 2;
            o->actionId = 1;
            o->padC3 = 0;
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
            g_PlayerControlMode = 0;
#endif
            if (o->substate == 3) {
                o->timer = 10;
                o->rotX = 0;
                o->rotY = (o->dirFlags & 1) ? 240 : 16;
                o->rot = 0;
                o->substate = 4;
                o->substate2 = 1;
            } else {
                o->timer = 10;
                o->rotX = 0;
                o->rotY = (o->dirFlags & 1) ? 240 : 16;
                o->rot = 0;
                o->substate = 2;
                o->substate2 = 3;
            }
        }
    } else {
        o->velY2 = 0;
        o->groundState = 0;
    }
}

/* Apply vertical acceleration until contact or the transition speed is reached. */
s32 common_AccelerateFallToContact(Obj *o) {
    /* Keep the completion flag in the return register through the reset. */
    register s32 done asm("v0");

    o->ledgeFall = 0;
    Coll_ProbeGroundThreePoints(o, 0, 0);
    if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
        o->ledgeFall = 1;
        o->velY2 += 0x223;
        o->y.w += o->velY2 * 256;
        *(u16 *)(g_PlayerWork + 0x20) = 0x21;
        if (o->velY2 >= 0x447) {
            done = 1;
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            o->ledgeFall = 0;
            o->velY2 = 0;
            o->groundState = 2;
            o->padC3 = 0;
            o->rot = 0;
        } else {
            return 0;
        }
    } else {
        o->velY2 = 0;
        o->groundState = 0;
        do {
            done = 0;
        } while (0);
    }
    return done;
}


/* Probably: if flag 0x69 set nudge y down 2 px, then call Coll_ProbeGroundThreePoints(o, 0, 0). */
void common_NudgeDownProbeGround(Obj *o) {
    if (o->hitFlag) {
        o->y.h.i += 2;
    }
    Coll_ProbeGroundThreePoints(o, 0, 0);
}

void Player_SpawnShadowEffect(void);
void Effect_SpawnSubtypeDispatchChild(Obj *, s16, s32);
void x00_SetAreaSpecificPrioritySpawn(Obj *);
void x01_SpawnAreaObjsUpdateProg(Obj *);
void x03_SelectObjsStartingStateArea(Obj *);
void x04_SetStartingStateSpawnEffect(Obj *);
void x09_ClearEventFlagTriggerPositional(Obj *);
void x00_SetTimerAreaProgConds(Obj *);
void x09_SpawnAnimReleaseEffect(void);
extern u8 **common_stageEntryTables[];

typedef struct {
#ifdef VERSION_JP
    u8 pad[0xDE];
#else
    u8 pad[0xEE];
#endif
    s16 unkEE;
    s16 padF0;
    s16 unkF2;
} ObjPosSave;

/* Probably: initialize player object, HUD block, stage callback and area entry state. */
void common_PlayerAreaInit(Obj *o) {
    u8 pad[0xE0];
    u8 *hud;
    u8 *hud2;
    u8 *entry;
    s16 mode;
    s32 arg;

    g_PlayerWork = (u8 *)o + OBJ_SIZE;
    switch (o->substate) {
    case 0:
        hud = g_PlayerWork;
#ifndef VERSION_EU
        if (GetGraphType() != 1) {
            GetGraphType();
        }
#endif
        *(s16 *)(hud + 0x14) = 0;
        o->tpage = 0;
        switch (g_GameState.equippedWeapon) {
        case 8:
            arg = 1;
            break;
        case 9:
            arg = 2;
            break;
        case 0:
        default:
            arg = 0;
            break;
        }
        Archive_LoadEntry(arg);
        hud2 = g_PlayerWork;
        hud2[0] = 0;
        *(u16 *)(hud2 + 0x28) = 0xFFFF;
        *(u16 *)(hud2 + 0x2A) = 0xFFFF;
        *(u16 *)(hud2 + 0x2E) = 0xFFFF;
        {
            /* GCC allocates g_PlayerWork reload to v0 instead of a0 here. */
            register u8 *hud3 asm("a0") = g_PlayerWork;
            hud3[4] = 0;
        }
        o->inView = 1;
        o->depth = -8;
        o->drawMode = 0;
        o->actionFlag = 0;
        o->slopeAngle = 0;
        o->velX = 0;
        o->velY = 0;
        o->moveSpeed = 0;
        o->wallFlags = 0;
        o->subtype = 0;
        g_GameState.tearJarEquipped = 0;
        if (g_GameState.psychicFishActive) {
            o->subtype = 2;
        }
        if (g_MouseFormActive) {
            o->subtype = 1;
        } else {
            g_GameState.equippedPants &= 3;
        }
        g_Player.pantsType = g_GameState.equippedPants;
        g_Player.clut = g_PlayerClutTable[g_GameState.playerOutfit][0];
        g_Player.clut2 = g_PantsClutTable[g_GameState.equippedPants][0];
        o->displayHealth = g_GameState.hudHealth;
        o->health = g_GameState.hudHealth;
        o->model = sp_TexSlots[0];
        o->anim = g_PlayerIdleAnim;
        Anim_ReloadCountdown(o);
        o->substate++;
        if (g_GameState.parasolEquipped) {
            o->padC8[1] = 1;
            Player_SpawnShadowEffect();
        }
        switch (g_GameState.stage) {
        case 0:
            x00_SetAreaSpecificPrioritySpawn(o);
            break;
        case 1:
        case 7:
            x01_SpawnAreaObjsUpdateProg(o);
            break;
        case 3:
            x03_SelectObjsStartingStateArea(o);
            break;
        case 4:
        case 12:
            x04_SetStartingStateSpawnEffect(o);
            break;
        case 9:
            x09_ClearEventFlagTriggerPositional(o);
            break;
        }
        switch (g_GameState.lockMode) {
        case 3:
            entry = (u8 *)common_stageEntryTables[g_GameState.stage];
            entry = ((u8 **)entry)[g_GameState.area];
            entry += g_GameState.areaEntry * 4;
            o->dirFlags = entry[2];
            o->state = 5;
            o->substate = 4;
            o->substate2 = 0;
            o->substate3 = 0;
            break;
        case 4:
            entry = (u8 *)common_stageEntryTables[g_GameState.stage];
            entry = ((u8 **)entry)[g_GameState.area];
            entry += g_GameState.areaEntry * 4;
            o->active = 1;
            o->dirFlags = entry[2];
            o->state = 1;
            o->substate = 0x63;
            o->substate2 = 0;
            break;
        }
        if (*(s32 *)&g_GameState.stage == 0x2000E) {
            o->state = 1;
            o->substate = 0x3E;
            o->substate2 = 0;
            o->active = 1;
            o->dirFlags = 0;
            o->timer2 = 0;
            o->waterSurfaceY = -2000;
            g_GameState.gameplayActive = 1;
        }
        break;
    case 1:
        entry = (u8 *)common_stageEntryTables[g_GameState.stage];
        entry = ((u8 **)entry)[g_GameState.area];
        entry += g_GameState.areaEntry * 4;
        mode = *entry;
        entry += 2;
        o->dirFlags = entry[0];
        o->timer = entry[1];
        {
            /* Retail emits a fresh move from s1 for each mode comparison block;
               otherwise GCC 2.7.2 CSEs the first s16 sign-extend across Effect_SpawnSubtypeDispatchChild. */
            register s16 m asm("v1") = mode;
            if (m == 0x63) {
                o->state = 5;
                o->substate = 0xC;
                o->substate2 = 0;
                break;
            }
            if (m == 0x62) {
                if (!g_EvSevenFriends) {
                    o->state = 5;
                    o->substate = 4;
                    o->substate2 = 0;
                }
                break;
            }
        }
        if (o->dirFlags & 0x80) {
            Effect_SpawnSubtypeDispatchChild(o, 0, 0);
        }
        if (o->dirFlags & 0x40) {
            o->timer2 = 60;
            {
                register s16 m asm("v1") = mode;
                if (m == 7 || m == 9) {
                    o->timer2 = 1;
                }
            }
        }
        o->state = 5;
        o->dirFlags &= 0xF;
        if (mode == 2) {
            g_GameState.gameplayActive = 1;
            o->active = 1;
        }
        o->substate = mode;
        o->substate2 = 0;
        o->substate3 = 0;
        if (g_GameState.stage == 0) {
            x00_SetTimerAreaProgConds(o);
        }
        switch (o->substate) {
        case 2:
            ((ObjPosSave *)o)->unkEE = o->xRef->h.i;
            ((ObjPosSave *)o)->unkF2 = o->y.h.i;
            OBJ_SAVED_POS_Z(o) = 0;
            o->active = 3;
            o->timer2 = 60;
            o->state = 0;
            o->substate = 3;
            o->substate2 = 0;
            o->substate3 = 0;
            g_GameState.gameplayActive = 1;
            break;
        case 3:
            x09_SpawnAnimReleaseEffect();
            ((ObjPosSave *)o)->unkEE = o->xRef->h.i;
            ((ObjPosSave *)o)->unkF2 = o->y.h.i;
            {
                s16 z = ((o->xRef2->h.i - 90) / 90) * 90;
                o->active = 3;
                o->timer = 60;
                o->timer2 = 60;
                o->state = 0;
                o->substate = 4;
                o->substate2 = 0;
                o->substate3 = 0;
                OBJ_SAVED_POS_Z(o) = z;
            }
            break;
        }
        break;
    case 2:
        o->active = 3;
        entry = (u8 *)common_stageEntryTables[g_GameState.stage];
        entry = ((u8 **)entry)[g_GameState.area];
        entry += g_GameState.areaEntry * 4;
        mode = *entry;
        o->timer2 = 60;
        o->dirFlags = entry[2] & 0xF;
        o->state = 1;
        o->substate2 = 0;
        o->substate3 = 0;
        o->substate = mode;
        g_GameState.gameplayActive = 1;
        break;
    case 3:
        break;
    case 4:
        if (--o->timer <= 0) {
            o->state = 5;
            o->substate = 2;
            o->substate2 = 0;
            o->substate3 = 0;
        }
        break;
    }
}

extern u8 g_EvSaveTheDwarves;
extern u8 g_InvNavyEvilPigBag;

/* Probably: returns 1 unless the current stage/area forbids something (stage 1/9 area 1 checks story flags and player x). */
s16 common_IsActionAllowedInArea(void) {
    s16 r = 0;
    switch (g_GameState.stage) {
    case 1:
        if (g_GameState.area == 1) {
            if (g_EvSaveTheDwarves) {
                r = 1;
            }
        } else {
            r = 1;
        }
        break;
    case 9:
        if (g_GameState.area == 1) {
            if (g_InvNavyEvilPigBag == 0) {
                if (g_Player.xRef->h.i >= 0x73) {
                    r = 1;
                }
            } else if (g_Player.xRef->h.i < 0x72) {
                r = 1;
            }
        } else {
            r = 1;
        }
        break;
    default:
        r++;
        break;
    }
    return r;
}

extern Frame8 g_SharedObjAnimC[], g_SharedObjAnimD[];
extern u8 g_EvWhatsAFunga;

/* Select an action by request and event flags, returning 255 for unavailable requests. */
s32 common_SelectActionByFlags(Obj *o) {
    s32 action = 0;

    switch (o->padA8[0]) {
    case 1:
        if (g_MushroomEffect == 1) {
            if (g_Stage == 3) {
                action = 12;
                o->limitY = 7;
            } else {
                action = 10;
            }
        } else {
            action = 255;
        }
        break;
    case 2:
        action = g_MushroomEffect == 2 ? 9 : 255;
        break;
    case 4:
        if (g_EvTheCuteWitch)
            goto count;
        *(u16 *)(g_PlayerWork + 46) = 0xFFFF;
        o->anim = g_SharedObjAnimC;
        Anim_ReloadCountdown(o);
        action = 1;
        break;
    case 5:
        if (g_InvSmallKey)
            goto count;
        action = 255;
        break;
    case 6:
        if (g_InvBigKey)
            goto count;
        action = 255;
        break;
    case 7:
        if (!(g_EvilPigsDefeated & 2))
            goto unavailable;
        g_PlayerWork[30]++;
        action = 11;
        o->limitY = 8;
        break;
    case 8:
    count:
        g_PlayerWork[30]++;
        action = 3;
        break;
    case 9:
        *(u16 *)(g_PlayerWork + 46) = 0xFFFF;
        o->anim = g_SharedObjAnimC;
        Anim_ReloadCountdown(o);
        action = 13;
        break;
    case 10:
        if (g_EvWhatsAFunga == 255) {
            g_PlayerWork[30]++;
            action = 11;
            o->limitY = 9;
        } else {
            action = 255;
        }
        break;
    case 11:
        if (!g_InvBigKey)
            goto unavailable;
        g_PlayerWork[30]++;
        action = 11;
        o->limitY = 37;
        break;
    case 12:
        if (g_EvTheFamousDigger == 255) {
            g_PlayerWork[30]++;
            action = 11;
            o->limitY = 55;
        } else {
            action = 255;
        }
        break;
    case 3:
    unavailable:
        action = 255;
        break;
    }
    return action;
}

extern u8 g_EvALostChild;

/* Select an action and animation from the direction flags and packed action codes. */
s16 common_SelectActionAndAnim(Obj *o) {
    s16 action = 0;
    u8 *h;

    if (o->dirFlags & 2) {
        if (o->dirFlags & 8) {
            g_PlayerWork[0x1F] = 0;
            switch (o->pad9F[1] & 15) {
            case 1:
                o->slopeState = 1;
                if (common_IsActionAllowedInArea()) {
                    *(u16 *)(g_PlayerWork + 0x2C) = 73;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                    if (o->padA8[0])
                        action = common_SelectActionByFlags(o);
                    else {
                        action = 3;
                        g_PlayerWork[0x1E]++;
                    }
                }
                break;
            case 2:
                if (g_Area == 1 && (g_Stage == 2 || g_Stage == 19)) {
                    if (g_EvALostChild != 255 || g_EvSaveTheDwarves != 255)
                        break;
                }
                *(u16 *)(g_PlayerWork + 0x2C) = 20;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                action = 1;
                o->slopeState = 1;
                break;
            case 3:
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 36;
                if (*(u16 *)(h + 0x2E) != 36) {
                    *(u16 *)(h + 0x2C) = 36;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                action = 5;
                break;
            case 4:
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 36;
                if (*(u16 *)(h + 0x2E) != 36) {
                    *(u16 *)(h + 0x2C) = 36;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                o->slopeState = 1;
                action = 4;
                break;
#ifndef VERSION_JP
            case 5:
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 36;
                if (*(u16 *)(h + 0x2E) != 36) {
                    *(u16 *)(h + 0x2C) = 36;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                o->slopeState = 1;
                action = 117;
                break;
#endif
            }
        } else if (o->dirFlags & 4) {
            g_PlayerWork[0x1E] = 0;
            switch (o->pad9F[1] >> 4) {
            case 1:
                *(u16 *)(g_PlayerWork + 0x2C) = 24;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                action = 2;
                o->wallContact = 1;
                break;
            case 2:
                *(u16 *)(g_PlayerWork + 0x2C) = 72;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                action = 7;
                g_PlayerWork[0x1F]++;
                break;
            case 3:
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 36;
                if (*(u16 *)(h + 0x2E) != 36) {
                    *(u16 *)(h + 0x2C) = 36;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                action = 6;
                break;
            case 4:
                *(u16 *)(g_PlayerWork + 0x2C) = 24;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                o->wallContact = 1;
                g_PlayerWork[0x1F]++;
                action = 8;
                break;
            }
        } else {
            g_PlayerWork[0x1E] = 0;
            g_PlayerWork[0x1F] = 0;
        }
    }
    return action;
}

int rand(void);

/* Update the selected animation, occasionally restarting animation 76 in mode one. */
#ifndef VERSION_JP
void common_UpdateSelectedAnim76(Obj *o) {
    u8 *h;

    switch (g_PlayerInteractHit) {
    case 1:
        if (!(rand() & 63)) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 76;
            if (*(u16 *)(h + 0x2E) != 76) {
                *(u16 *)(h + 0x2C) = 76;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
        }
        if (Anim_Tick(o)) {
            *(u16 *)(g_PlayerWork + 0x2E) = 255;
        }
        break;
    case 2:
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 77;
        if (*(u16 *)(h + 0x2E) != 77) {
            *(u16 *)(h + 0x2C) = 77;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        break;
    case 3:
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 78;
        if (*(u16 *)(h + 0x2E) != 78) {
            *(u16 *)(h + 0x2C) = 78;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        break;
    case 4:
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 79;
        if (*(u16 *)(h + 0x2E) != 79) {
            *(u16 *)(h + 0x2C) = 79;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        break;
    case 5:
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 75;
        if (*(u16 *)(h + 0x2E) != 75) {
            *(u16 *)(h + 0x2C) = 75;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        break;
    }
}
#endif

extern u8 g_SharedObjAnimF[], g_SharedObjAnimM[], g_MasterSkiesFlag;
s32 common_PlayerStateStubD464(void);
void common_UpdateHorizSpeed(Obj *);

/* Handle standing actions, starting movement and button-triggered transitions. */
void common_PlayerStandingUpdate(Obj *o) {
    s32 padding[2]; /* Preserve the local frame. */
    u8 *h;
    u8 action;
    /* Preserve the call argument across both drift updates. */
    register Obj *actor asm("a0");

    o->slopeState = 0;
    o->wallContact = 0;
#ifndef VERSION_JP
    if (o->actionId >= 2) {
        g_HeldObj = g_PlayerThrownObj;
        g_HeldObj->state = 2;
        g_HeldObj->substate = 2;
        g_HeldObj->substate2 = 0;
    }
#endif
    o->actionId = 0;
    action = 0;
    if (g_PadHeld[0] & JP_PAD(160)) {
        if (!o->moveSpeed) {
#ifdef VERSION_JP
            o->anim = g_SharedObjAnimF;
#else
            if ((u32)(*(u16 *)o->anim - 269) >= 7)
                o->anim = g_SharedObjAnimF;
            else
                o->anim = g_SharedObjAnimM;
#endif
            Anim_ReloadCountdown(o);
            h = g_PlayerWork;
            *(u16 *)(h + 44) = 999;
            *(u16 *)(h + 46) = 65535;
            *(u16 *)(h + 40) = 65535;
            *(u16 *)(h + 42) = 65535;
            if (o->dirFlags & 1)
                o->xRef->w -= 65536;
            else
                o->xRef->w += 65536;
        } else {
            common_SelectMoveAnim((u8 *)o);
        }
        if (!o->ledgeFall) {
            if (o->subtype) {
                if ((u16)(o->slopeAngle + 5) >= 11)
                    o->y.w += 5 * 65536;
                else
                    o->y.w += 3 * 65536;
            } else {
                if ((u16)(o->slopeAngle + 5) >= 11)
                    o->y.w += 12 * 65536;
                else
                    o->y.w += 8 * 65536;
            }
        }
        g_PlayerWork[30] = 0;
        g_PlayerWork[31] = 0;
        o->velX2 = 0;
        o->substate = 1;
        o->substate2 = 0;
#ifndef VERSION_JP
        o->substate3 = 0;
#endif
    } else {
        switch (o->substate2) {
        case 0:
            o->padC3 = 0;
            o->velX2 = 0;
            h = g_PlayerWork;
#ifndef VERSION_JP
            *(u16 *)(h + 44) = 0;
#endif
            *(u16 *)(h + 46) = 65535;
#ifndef VERSION_JP
            o->substate3 = 0;
#endif
            o->substate2++;
            /* fall through */
        case 1:
#ifdef VERSION_JP
            action = common_SelectActionAndAnim(o);
            if (!action) {
                *(u16 *)(g_PlayerWork + 46) = 65535;
                common_SelectMoveAnim((u8 *)o);
            }
            Anim_Tick(o);
#else
            if (g_PlayerInteractHit) {
                common_UpdateSelectedAnim76(o);
            } else {
                action = common_SelectActionAndAnim(o);
                if (!action)
                    common_SelectMoveAnim((u8 *)o);
                if (*(u16 *)o->anim || (!g_InputLocked && !sp_PlayerMenuLock))
                    Anim_Tick(o);
            }
#endif
            {
                /* Keep the signed test separate from the scaled turn. */
                register s32 turn asm("v1") = o->slopeAngle;
                s32 angle = turn;
                if (turn < 0) {
                    angle = angle * 4 + 256;
                    goto store;
                } else if (turn > 0) {
                    angle *= 4;
                store:
                    o->workA = angle & 255;
                } else {
                    o->workA = 0;
                }
            }
            common_UpdateHorizSpeed(o);
            if (o->velY2 > 1024) {
                s32 heading = 16;
                o->actionId = 1;
                g_PlayerWork[30] = 0;
                g_PlayerWork[31] = 0;
                o->timer = 10;
                o->rotX = 0;
                if (o->dirFlags & 1)
                    heading = 240;
                /* Schedule both heading stores before the substate change. */
#ifdef VERSION_JP
                o->substate = 2;
                o->rotY = heading;
                o->rot = 0;
                o->substate2 = 3;
#else
                ((volatile Obj *)o)->rotY = heading;
                ((volatile Obj *)o)->rot = 0;
                g_PlayerControlMode = 0;
                ((volatile Obj *)o)->substate = 2;
                o->substate2 = 3;
                o->substate3 = 0;
#endif
            }
            if (!o->ledgeFall) {
                if (o->subtype) {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 5 * 65536;
                    else
                        o->y.w += 3 * 65536;
                } else {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 12 * 65536;
                    else
                        o->y.w += 8 * 65536;
                }
            }
            if (!((sp_BtnJump | sp_BtnCancel) & sp_PadPressed)) {
                Obj_SetVelocityFromAngle2(o, *(s16 *)&o->workA, o->moveSpeed);
                actor = o;
                do {
                    o->xRef->w += g_WindVelX * 256;
                } while (0);
                o->y.w += g_WindVelY * 256;
                Obj_ApplyVelocity(actor);
            }
            break;
        }
    }
    switch (action) {
    case 4:
#ifdef VERSION_JP
        if (sp_PadPressed & sp_BtnCancel) {
#else
        if (sp_PadPressed & sp_BtnConfirm) {
#endif
            o->state = 5;
            o->substate = 97;
            o->substate2 = 0;
#ifndef VERSION_JP
            o->substate3 = 0;
#endif
            o->moveSpeed = 0;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_EventLocked = 1;
            /* Finish the state change before reloading the counter pointer. */
            do {
                o->inView = 1;
            } while (0);
            g_PlayerWork[30] = 0;
            g_PlayerWork[31] = 0;
            g_PlayerStatusFlags = 1;
        }
        break;
    case 9:
        if (sp_PadPressed & sp_BtnCancel) {
            o->state = 1;
            o->substate = 59;
            o->substate2 = 0;
#ifndef VERSION_JP
            o->substate3 = 0;
#endif
        }
        break;
    case 10:
        if (sp_PadPressed & sp_BtnCancel) {
            o->state = 1;
            o->substate = 60;
            o->substate2 = 0;
#ifndef VERSION_JP
            o->substate3 = 0;
#endif
        }
        break;
    case 12:
        if (sp_PadPressed & sp_BtnCancel) {
            o->state = 5;
            o->substate = 11;
            o->substate2 = 6;
#ifndef VERSION_JP
            o->substate3 = 0;
#endif
        }
        break;
    default:
        if (!common_PlayerStateStubD464())
            common_HandleButtonByHoldMode(o, 0);
        break;
    }
    if (sp_PadPressed & sp_BtnJump) {
        o->interactFlag = 0;
        g_PlayerWork[30] = 0;
        g_PlayerWork[31] = 0;
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
        o->substate3 = 0;
#endif
        switch (action) {
        case 0:
            o->groundState = 1;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->state = 1;
            o->substate = 2;
            o->substate2 = 0;
            break;
        case 1:
            o->state = 1;
            o->substate = 17;
            o->substate2 = 0;
            break;
        case 2:
            {
                u16 x = o->xRef->h.i;
                u16 y = o->y.h.i;
                u16 dir = sp_FadeTarget;
                *(u16 *)&OBJ_PAD_E4(o)[10] = x;
                *(u16 *)&OBJ_PAD_E4(o)[14] = y;
                if (dir & 1)
                    OBJ_SAVED_POS_Z(o) = (o->xRef2->h.i + 1) / 90 * 90;
                else
                    OBJ_SAVED_POS_Z(o) = (o->xRef2->h.i - 1) / 90 * 90;
            }
            o->state = 1;
            o->substate = 18;
            o->substate2 = 0;
            break;
        case 5:
            o->state = 1;
            o->substate = 40;
            o->substate2 = 0;
            break;
        case 6:
            o->state = 1;
            o->substate = 41;
            o->substate2 = 0;
            break;
        case 8:
            o->state = 1;
            o->substate = 58;
            o->substate2 = 0;
            break;
        case 13:
            o->state = 5;
            o->substate = 101;
            o->substate2 = 0;
            g_MasterSkiesFlag = 1;
            break;
        }
    } else if (g_PlayerWork[30] >= 31) {
        switch (action) {
        case 3:
            g_PlayerWork[30] = 0;
            g_PlayerWork[31] = 0;
            o->state = 1;
            o->substate = 32;
            o->substate2 = 0;
            break;
        case 11:
            g_PlayerWork[30] = 0;
            g_PlayerWork[31] = 0;
            o->state = 5;
            o->substate = 11;
            o->substate2 = 0;
            break;
        }
    } else if (g_PlayerWork[31] >= 31) {
#ifndef VERSION_JP
        o->substate3 = 0;
#endif
        if (action == 7) {
            g_PlayerWork[30] = 0;
            g_PlayerWork[31] = 0;
            o->state = 1;
            o->substate = 49;
            o->substate2 = 0;
        }
    }
}

/* Handle horizontal input, sustained wall contact and direction changes. */
void common_PlayerRunAndWallUpdate(Obj *o) {
    s32 padding[2]; /* Preserve the local frame. */
    u8 *h;
    u8 mode;
    s32 limit;
    /* Hold the call argument through both drift updates. */
    register Obj *actor asm("a0");

#ifndef VERSION_JP
    if (o->actionId >= 2) {
        g_HeldObj = g_PlayerThrownObj;
        g_HeldObj->state = 2;
        g_HeldObj->substate = 2;
        g_HeldObj->substate2 = 0;
    }
#endif
    o->actionId = 0;
    if (g_PadHeld[0] & JP_PAD(160)) {
        switch (o->substate2) {
        case 0:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            g_PlayerWork[8] = 0;
            o->padC3 = 0;
            o->velX2 = 0;
            o->substate2++;
            /* fall through */
        case 1:
            if (g_EquippedPants >= 3)
                o->animTimer = 1;
            Anim_Tick(o);
            {
                /* Keep the signed test separate from the scaled turn. */
                register s32 turn asm("v1") = o->slopeAngle;
                s32 angle = turn;
                if (turn < 0) {
                    angle = angle * 4 + 256;
                    goto store;
                } else if (turn > 0) {
                    angle *= 4;
                store:
                    o->workA = angle & 255;
                } else {
                    o->workA = 0;
                }
            }
            common_UpdateHorizSpeed(o);
            common_SelectMoveAnim((u8 *)o);
            Obj_SetVelocityFromAngle2(o, *(s16 *)&o->workA, o->moveSpeed);
            actor = o;
            do {
                o->xRef->w += g_WindVelX * 256;
            } while (0);
            o->y.w += g_WindVelY * 256;
            Obj_ApplyVelocity(actor);
            if (!o->ledgeFall) {
                if (o->subtype) {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 5 * 65536;
                    else
                        o->y.w += 3 * 65536;
                } else {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 12 * 65536;
                    else
                        o->y.w += 8 * 65536;
                }
            }
            switch (o->ceilingHitSide) {
            case 2:
                if (g_PadHeld[0] & JP_PAD(32)) {
                    if (o->moveSpeed >= 512) {
                        g_PlayerWork[8]++;
                        if (g_PlayerWork[8] >= 21) {
#ifndef VERSION_JP
                            o->padCD[0] = 0;
                            o->padCD[1] = 0;
#endif
                            g_PlayerWork[8] = 0;
                            o->substate = 28;
                            o->substate2 = 0;
                        }
                    } else {
                        g_PlayerWork[8] = 0;
                    }
                }
                break;
            case 3:
                if (g_PadHeld[0] & JP_PAD(128)) {
                    if (o->moveSpeed <= -512) {
                        g_PlayerWork[8]++;
                        if (g_PlayerWork[8] >= 21) {
#ifndef VERSION_JP
                            o->padCD[0] = 0;
                            o->padCD[1] = 0;
#endif
                            g_PlayerWork[8] = 0;
                            o->substate = 28;
                            o->substate2 = 0;
                        }
                    } else {
                        g_PlayerWork[8] = 0;
                    }
                }
                break;
            case 4: case 5:
                o->moveSpeed = 0;
                break;
            default:
                if (!(*(u16 *)&sp_FrameCount & 7)) {
                    if (!(*(u16 *)&sp_FrameCount & 15))
                        Sound_PlayGetChannel(0);
                    else
                        Sound_PlayGetChannel(1);
                }
                break;
            }
#ifndef VERSION_JP
            if (g_DualShockPads == 7) {
                if ((!(o->dirFlags & 3) && (o->padD4[1] == 3 || o->padD4[2] == 3 ||
                     o->padD4[3] == 3 || o->padBF[0] == 3)) ||
                    ((o->dirFlags & 3) == 1 && (o->padD4[1] == 2 || o->padD4[2] == 2 ||
                     o->padD4[3] == 2 || o->padBF[0] == 2))) {
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
                    if (o->ceilingHitSide & 6) {
                        o->moveSpeed = 0;
                    } else {
                        /* Load speed before fetching the animation pointer. */
                        register u16 speed asm("v0") = *(u16 *)o->padBC;
                        o->moveSpeed = speed;
                        h = g_PlayerWork;
                        *(u16 *)(h + 0x2C) = 26;
                        if (*(u16 *)(h + 0x2E) != 26) {
                            *(u16 *)(h + 0x2C) = 26;
                            common_SetAnimFromStatus(o);
                            Anim_Step(o, 0);
                            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                        }
                        o->substate = 19;
                        o->substate2 = 0;
                    }
                }
            } else {
#endif
                if ((o->dirFlags & 1) ? o->moveSpeed > 324 : o->moveSpeed < -324) {
#ifndef VERSION_JP
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
#endif
                    if (o->ceilingHitSide & 6) {
                        o->moveSpeed = 0;
                    } else {
                        h = g_PlayerWork;
                        *(u16 *)(h + 0x2C) = 26;
                        if (*(u16 *)(h + 0x2E) != 26) {
                            *(u16 *)(h + 0x2C) = 26;
                            common_SetAnimFromStatus(o);
                            Anim_Step(o, 0);
                            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                        }
                        o->substate = 19;
                        o->substate2 = 0;
                    }
                }
#ifndef VERSION_JP
            }
#endif
            break;
        }
#ifdef VERSION_JP
        mode = 0;
        if (g_MushroomEffect == 1)
            mode = 1;
        else if (g_MushroomEffect == 2)
            mode = 2;
        limit = 512;
        if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
            limit = 864;
        if (mode) {
            if ((u16)(o->moveSpeed + limit) > limit * 2) {
                s32 speed = limit;
                if (o->moveSpeed < 0)
                    speed = -speed;
                o->moveSpeed = speed;
                if (mode == 1) {
                    o->substate = 42;
                } else {
                    o->substate = 43;
                }
                o->substate2 = 0;
            }
        }
#else
        mode = 0;
        if (g_MushroomEffect == 1)
            mode = 1;
        else if (g_MushroomEffect == 2)
            mode = 2;
        limit = 512;
        if (g_AbilityFlags & 64) {
            limit = 864;
            if (!(g_PadHeld[0] & sp_BtnConfirm) && (u32)(o->subtype - 1) >= 2)
                limit = 512;
        }
        if (mode) {
            if ((u16)(o->moveSpeed + limit) >= limit * 2) {
                s32 speed = limit;
                if (o->moveSpeed < 0)
                    speed = -speed;
                o->moveSpeed = speed;
                if (!o->padCD[0]) {
                    o->padCD[0] = 1;
                    o->padCD[1] = (rand() % 2) * 45;
                    if (!o->padCD[1])
                        o->padCD[1] = 12;
                } else {
                    o->padCD[1]--;
                }
                if (!o->padCD[1]) {
                    switch (mode) {
                    case 1:
                        o->padCD[0] = 0;
                        o->padCD[1] = 0;
                        o->substate = 42;
                        o->substate2 = 0;
                        break;
                    case 2:
                        o->padCD[0] = 0;
                        o->padCD[1] = 0;
                        o->substate = 43;
                        o->substate2 = 0;
                        break;
                    }
                }
            } else {
                o->padCD[0] = 0;
                o->padCD[1] = 0;
            }
        }
#endif
        if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm)) {
            s16 x = o->x.h.i;
            s16 y = o->y.h.i;
            s16 z = o->z.h.i;
            Obj *p;
            s16 *d;

            if (common_SpawnPresetEffect() == 0 && sp_ActorPoolAvail >= 6) {
                p = Actor_AllocEffect();
                if (p != NULL) {
                    p->active = 1;
                    p->type = OBJ_EFFECT_RANDOM_BURST;
                    p->subtype = 1;
                    p->x.h.i = x;
                    p->y.h.i = y;
                    p->z.h.i = z;
                    d = common_effectOffsets[0][*(u16 *)&sp_FrameCount & 7];
                    p->xRef->h.i += d[0];
                    p->y.h.i += d[1];
                }
            }
        }
        if (o->subtype) {
            s16 x = o->x.h.i;
            s16 y = o->y.h.i;
            s16 z = o->z.h.i;
            Obj *p;
            s16 *d;

            if (common_SpawnPresetEffect() == 0 && sp_ActorPoolAvail >= 6) {
                p = Actor_AllocEffect();
                if (p != NULL) {
                    p->active = 1;
                    p->type = OBJ_EFFECT_RANDOM_BURST;
                    p->subtype = 1;
                    p->x.h.i = x;
                    p->y.h.i = y;
                    p->z.h.i = z;
                    d = common_effectOffsets[0][*(u16 *)&sp_FrameCount & 7];
                    p->xRef->h.i += d[0];
                    p->y.h.i += d[1];
                }
            }
        }
    } else {
        common_SelectMoveAnim((u8 *)o);
        if (o->dirFlags & 8) {
            if ((o->dirFlags & 2) && (o->pad9F[1] & 2)) {
                *(u16 *)(g_PlayerWork + 46) = 65535;
                o->anim = g_SharedObjAnimC;
                o->slopeState = 1;
            } else if ((o->dirFlags & 4) && (o->pad9F[1] & 16)) {
                *(u16 *)(g_PlayerWork + 46) = 65535;
                o->anim = g_SharedObjAnimD;
                o->wallContact = 1;
            }
        }
#ifndef VERSION_JP
        o->padCD[0] = 0;
        o->padCD[1] = 0;
#endif
        o->substate = 0;
        o->substate2 = 0;
    }
    common_SpawnPresetEffect();
}

void common_SelectJumpVelByHold(Obj *);

/* Probably: variable-height jump: while the jump button is held extend HUD timer 0x20 (up to 14, or 5 once released), re-pick velocity via common_SelectJumpVelByHold. */
void common_ExtendVariableJump(Obj *o) {
    u8 *h;
    u16 t;
    if (o->velY2 >= 0) {
        g_PlayerWork[8] = 1;
        o->substate2 = 2;
    }
    if (g_PadHeld[0] & sp_BtnJump) {
        h = g_PlayerWork;
        if (h[8] != 0) {
            return;
        }
        if (++*(u16 *)(h + 0x20) >= 14) {
            h[8] = 1;
            o->substate2 = 2;
        }
    } else {
        u8 *h2;
        g_PlayerWork[8] = 1;
        h2 = g_PlayerWork;
        t = *(u16 *)(h2 + 0x20);
        if (t >= 5) {
            o->substate2 = 2;
            return;
        }
        *(u16 *)(h2 + 0x20) = t + 1;
    }
    common_SelectJumpVelByHold(o);
}

/* Start animation four, optionally spawn a trailing effect and advance movement. */
void common_StartAnim4WithTrail(Obj *o) {
    u8 *h = g_PlayerWork;

    *(u16 *)(h + 0x2C) = 4;
    if (*(u16 *)(h + 0x2E) != 4) {
        *(u16 *)(h + 0x2C) = 4;
        common_SetAnimFromStatus(o);
        Anim_Step(o, 0);
        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
    }
    if (o->eventFlag) {
        s16 x = o->x.h.i;
        s16 y = o->y.h.i;
        s16 z = o->z.h.i;
        Obj *p;
        s16 *d;

        if (common_SpawnPresetEffect() == 0 && sp_ActorPoolAvail >= 6) {
            p = Actor_AllocEffect();
            if (p != NULL) {
                p->active = 1;
                p->type = OBJ_EFFECT_RANDOM_BURST;
                p->subtype = 1;
                p->x.h.i = x;
                p->y.h.i = y;
                p->z.h.i = z;
                d = common_effectOffsets[0][*(u16 *)&sp_FrameCount & 7];
                p->xRef->h.i += d[0];
                p->y.h.i += d[1];
            }
        }
    }
    common_TiltFrameRestoreIdle(o);
    common_AdjustHorizAirSpeed(o);
    o->xRef->w += o->velX2 << 8;
    common_ApplyGroupJumpGravity(o);
    Obj_ApplyVelY2(o);
}

/* Select the wind animation, apply drift and steer. */
void common_PlayerWindDriftUpdate(Obj *o) {
    /* Keep the call argument in a0 while applying the two drift components. */
    register Obj *actor asm("a0");
    if (g_Stage == 3 && g_WindVelX != 0) {
        *(u16 *)(g_PlayerWork + 0x2C) = 0x35;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 0x35) {
            *(u16 *)(g_PlayerWork + 0x2C) = 0x35;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
    } else {
        o->anim = g_PlayerIdleWindAnim;
        Anim_Step(o, 3);
    }
    Anim_Tick(o);
    actor = o;
    do {
        o->xRef->w += g_WindVelX * 128;
    } while (0);
    o->y.w += g_WindVelY * 128;
    common_SetHorizSpeedFromPad(actor);
    o->xRef->w += o->velX2 * 256;
    if (--o->timer <= 0) {
        o->timer = 0;
        common_AdjustVertSpeedDownPad(o);
        Obj_ApplyVelY2(o);
    }
    common_SteerHeldDirWithRot(o);
}

/* Probably: flag HUD byte 8, stop vertical motion, 10-frame heading state, sub-state 3. */
void common_EnterHeadingSubstate3(Obj *o) {
    s32 a = 0x10;
    g_PlayerWork[8] = 1;
    o->velY2 = 0;
    o->velY = 0;
    o->rotX = 0;
    if (o->dirFlags & 1) {
        a = 0xF0;
    }
    o->timer = 10;
    o->groundState = 2;
    o->rotY = a;
    o->actionId = 1;
    o->substate2 = 3;
}

extern u8 g_EvRedPlusBlue;

/* Slow the horizontal movement, save the remaining speed and clear the held state. */
void common_DecelSaveSpeedRelease(Obj *o) {
#ifndef VERSION_JP
    if (o->padC8[1]) {
        *(u16 *)(g_PlayerWork + 0x2E) = 255;
    }
#endif
    o->eventFlag = 0;
    g_PlayerWork[8] = 0;
    Sound_Play2(28, 127);
    o->groundState = 0;
#ifndef VERSION_JP
    if (o->actionId >= 2) {
        g_HeldObj = g_PlayerThrownObj;
        g_HeldObj->state = 2;
        g_HeldObj->substate = 2;
        g_HeldObj->substate2 = 0;
    }
#endif
    o->actionId = 0;
    if (o->velX2 > 0) {
        o->velX2 -= 208;
        if (o->velX2 < 0) {
            o->velX2 = 0;
        }
    } else {
        o->velX2 += 208;
        if (o->velX2 > 0) {
            o->velX2 = 0;
        }
    }
    o->moveSpeed = o->velX2;
    o->velX2 = 0;
    o->velY2 = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->actionFlag = 0;
    *(u16 *)(g_PlayerWork + 0x20) = 0;
    if (g_MouseFormActive && o->subtype != 1) {
        o->subtype = 1;
        if (g_EvRedPlusBlue != 255) {
            Audio_InvalidateAndRestart(189, 1);
        }
    }
}

/* Update jump timing, airborne movement, landing actions and nearby interactions. */
void common_PlayerAirborneUpdateA(Obj *o) {
    CommonAnimations table;
    s32 padding[2]; /* Preserve the local frame. */
    u16 t;
    /* Prepare the actor argument before applying drift. */
    register Obj *actor asm("a0");

    switch (o->substate2) {
    case 0: {
        u8 *h;
        o->timer = 10;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        o->hitFlag = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->padC3 = 0;
        o->hitFlag = 0;
        o->groundState = 1;
        o->slopeAngle = 0;
        o->pad9F[1] = 0;
        o->pad9F[2] = 0;
        o->workA = 0;
        o->velX2 = Math_CosScale(0, o->moveSpeed);
        o->velY2 = 0;
        g_PlayerWork[8] = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 44) = 4;
        *(u16 *)(h + 32) = 0;
        h[5] = 0;
#ifndef VERSION_JP
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
#endif
        o->actionId = 0;
        common_SelectJumpVelByHold(o);
        table = common_defaultAnims;
        o->anim = table.animation[*(u16 *)(g_PlayerWork + 44)];
        Anim_ReloadCountdown(o);
        *(u16 *)(g_PlayerWork + 46) = *(u16 *)(g_PlayerWork + 44);
        Sound_Play(2, 4);
        o->substate2 = 1;
        /* fall through */
    }
    case 1:
        if (o->velY2 >= 0) {
            g_PlayerWork[8] = 1;
            o->substate2 = 2;
        }
        if (g_PadHeld[0] & sp_BtnJump) {
            u8 *h = g_PlayerWork;
            if (h[8])
                goto move;
            if (++*(u16 *)(h + 0x20) >= 14) {
                h[8] = 1;
                o->substate2 = 2;
            }
        } else {
            u8 *h;
            g_PlayerWork[8] = 1;
            h = g_PlayerWork;
            t = *(u16 *)(h + 0x20);
            if (t >= 5) {
                o->substate2 = 2;
                goto move;
            }
            *(u16 *)(h + 0x20) = t + 1;
        }
        common_SelectJumpVelByHold(o);
        /* fall through */
    case 2:
    move:
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        Anim_Tick(actor);
        if (o->eventFlag) {
            s16 x = o->x.h.i;
            s16 y = o->y.h.i;
            s16 z = o->z.h.i;
            Obj *p;
            s16 *d;

            if (common_SpawnPresetEffect() == 0 && sp_ActorPoolAvail >= 6) {
                p = Actor_AllocEffect();
                if (p != NULL) {
                    p->active = 1;
                    p->type = OBJ_EFFECT_RANDOM_BURST;
                    p->subtype = 1;
                    p->x.h.i = x;
                    p->y.h.i = y;
                    p->z.h.i = z;
                    d = common_effectOffsets[0][*(u16 *)&sp_FrameCount & 7];
                    p->xRef->h.i += d[0];
                    p->y.h.i += d[1];
                }
            }
        }
        common_UpdateHorizSpeed(o);
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        if (o->velY2 > -900)
            common_TiltFrameRestoreIdle(o);
        if (o->velY2 > 0) {
            s32 a = 0x10;
            g_PlayerWork[8] = 1;
            o->velY2 = 0;
            o->velY = 0;
            o->rotX = 0;
            if (o->dirFlags & 1) {
                a = 0xF0;
            }
            o->timer = 10;
            o->groundState = 2;
            o->rotY = a;
            o->actionId = 1;
            o->substate2 = 3;
        }
        if (Coll_ClampOrProbeCeiling(o)) {
            s32 a = 0x10;
            g_PlayerWork[8] = 1;
            o->velY2 = 0;
            o->velY = 0;
            o->rotX = 0;
            if (o->dirFlags & 1) {
                a = 0xF0;
            }
            o->timer = 10;
            o->groundState = 2;
            o->rotY = a;
            o->actionId = 1;
            o->substate2 = 3;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        o->hitFlag = 0;
        break;
    case 3:
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        Anim_Tick(actor);
        if (o->padC8[1])
            common_PlayerWindDriftUpdate(o);
        else
            common_StartAnim4WithTrail(o);
        common_UpdateHorizSpeed(o);
        g_PlayerWork[8] = 1;
        o->contactState = 0;
        o->slopeAngle = 0;
        o->workA = 0;
#ifndef VERSION_JP
        Coll_ClampOrProbeCeiling(o);
#endif
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->eventFlag = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            o->statusFlags &= 127;
        } else if (o->hitFlag == 1) {
#ifdef VERSION_JP
            o->eventFlag = 0;
            g_PlayerWork[8] = 0;
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->actionId = 0;
            if (o->velX2 > 0) {
                o->velX2 -= 208;
                if (o->velX2 < 0) {
                    o->velX2 = 0;
                }
            } else {
                o->velX2 += 208;
                if (o->velX2 > 0) {
                    o->velX2 = 0;
                }
            }
            o->moveSpeed = o->velX2;
            o->velX2 = 0;
            o->velY2 = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->actionFlag = 0;
            *(u16 *)(g_PlayerWork + 0x20) = 0;
            if (g_MouseFormActive && o->subtype != 1) {
                o->subtype = 1;
                if (g_EvRedPlusBlue != 255) {
                    Audio_InvalidateAndRestart(189, 1);
                }
            }
#else
            common_DecelSaveSpeedRelease(o);
#endif
            if (o->statusFlags & 128) {
                o->interactFlag = 0;
                switch (g_MushroomEffect) {
                case 1:
                    o->substate = 42;
                    break;
                case 2:
                    o->substate = 43;
                    break;
                }
                o->substate2 = 0;
            } else if (o->groundAttr & 8) {
                g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                o->substate = 27;
                o->substate2 = 0;
            } else {
                u8 *h;
                o->interactFlag = 0;
                h = g_PlayerWork;
                *(u16 *)(h + 46) = 65535;
                *(u16 *)(h + 40) = 65535;
                *(u16 *)(h + 42) = 65535;
                o->rot = common_slopeRotTable[o->slopeAngle];
                o->substate = 1;
                o->substate2 = 0;
                if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
                    g_PlayerControlMode = 0;
#endif
                    o->substate = 2;
                    o->substate2 = 0;
                }
            }
        } else if (Coll_ProbeGroundThreePoints(o, 4, 0)) {
#ifdef VERSION_JP
            o->eventFlag = 0;
            g_PlayerWork[8] = 0;
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->actionId = 0;
            if (o->velX2 > 0) {
                o->velX2 -= 208;
                if (o->velX2 < 0) {
                    o->velX2 = 0;
                }
            } else {
                o->velX2 += 208;
                if (o->velX2 > 0) {
                    o->velX2 = 0;
                }
            }
            o->moveSpeed = o->velX2;
            o->velX2 = 0;
            o->velY2 = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->actionFlag = 0;
            *(u16 *)(g_PlayerWork + 0x20) = 0;
            if (g_MouseFormActive && o->subtype != 1) {
                o->subtype = 1;
                if (g_EvRedPlusBlue != 255) {
                    Audio_InvalidateAndRestart(189, 1);
                }
            }
#else
            common_DecelSaveSpeedRelease(o);
#endif
            if (o->statusFlags & 128) {
                o->interactFlag = 0;
                o->actionFlag = 0;
                *(u16 *)(g_PlayerWork + 32) = 0;
                switch (g_MushroomEffect) {
                case 1:
                    o->substate = 42;
                    break;
                case 2:
                    o->substate = 43;
                    break;
                }
                o->substate2 = 0;
            } else if (o->groundAttr) {
                /* Reload the action after the landing stores, as in the original. */
                o->substate = 1;
                o->velY2 = 0;
                o->substate2 = 0;
                if (o->substate != 16 && o->substate != 23 && o->substate != 27 && o->substate != 30) {
                    if ((o->groundAttr & 2) && !o->groundState) {
                        if ((o->groundAttr & 1) ? o->moveSpeed < -324 : o->moveSpeed > 324) {
                            g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                            o->substate = 16;
                            o->substate2 = 0;
                        }
                    } else if (o->groundAttr & 4) {
                        g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                        o->substate = 23;
                        o->substate2 = 0;
                    } else if (o->groundAttr & 16) {
                        if ((o->groundAttr & 1) ? o->moveSpeed < -324 : o->moveSpeed > 324) {
                            g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                            o->substate = 30;
                            o->substate2 = 0;
                        }
                    }
                }
                if (o->groundAttr & 32) {
                    g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                    o->substate = 31;
                    o->substate2 = 0;
                }
            } else {
                u8 *h;
                o->interactFlag = 0;
                o->actionFlag = 0;
                h = g_PlayerWork;
                *(u16 *)(h + 32) = 0;
                *(u16 *)(h + 46) = 65535;
                *(u16 *)(h + 40) = 65535;
                *(u16 *)(h + 42) = 65535;
                o->substate = 1;
                o->substate2 = 0;
                if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
                    g_PlayerControlMode = 0;
#endif
                    o->substate = 2;
                    o->substate2 = 0;
                }
            }
        } else if (g_PlayerOutfit == 3 && (sp_PadPressed & sp_BtnJump)) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            if (o->auxParamB == 1) {
                s32 original;
                /* Keep speed separate from the signed test and the reversed value. */
                register s32 speed asm("v1");
#ifndef VERSION_JP
                o->actionId = 0;
#endif
                g_PlayerWork[4] = 0;
                original = o->moveSpeed;
                speed = original;
                if (original < 0) {
                    s32 reverse = speed;
                    if (!(o->dirFlags & 1))
                        reverse = -speed;
                    o->moveSpeed = reverse;
                } else {
                    if (o->dirFlags & 1)
                        speed = -speed;
                    o->moveSpeed = speed;
                }
                o->substate = 69;
                o->substate2 = 0;
                return;
            }
        }
        if (o->velY2 > 0)
            o->groundState = 2;
        break;
    }
    if (o->actionId < 2) {
        g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(o, 0);
        if (g_LinkedObj) {
            actor = o;
            g_PlayerWork[8] = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->actionId = 0;
            o->eventFlag = 0;
            o->groundState = 0;
            actor->moveSpeed = 0;
            common_SelectActionFromContact(actor, (s32)g_LinkedObj == 1);
        }
    }
    common_SpawnPresetEffect();
}


/* Probably: play sound 0x1C, reset; if flag 0xBE&0x20, play sound 0x3E and spawn two effects at the object. */
void common_ResetWithSfx1COr3E(Obj *o) {
    Sound_Play2(0x1C, 0x7F);
    g_PlayerWork[8] = 0;
    o->substate = 3;
    o->substate2 = 1;
    o->eventFlag = 0;
    o->actionId = 0;
    o->groundState = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    if (o->groundAttr & 0x20) {
        Sound_PlayGetChannel(0x3E);
        common_SpawnShortAreaEffect(o->xRef->h.i, o->y.h.i, o->xRef2->h.i, 0);
        common_SpawnShortAreaEffect(o->xRef->h.i, o->y.h.i, o->xRef2->h.i, 0);
    }
}

/* Probably: init a 10-frame state (heading by facing) and enter sub-state 3. */
void common_Init10FrameHeadingSub3(Obj *o) {
    s32 a = 0x10;
    o->timer = 10;
    o->rotX = 0;
    if (o->dirFlags & 1) {
        a = 0xF0;
    }
    o->actionId = 1;
    o->groundState = 2;
    o->rotY = a;
    o->rot = 0;
    o->substate2 = 3;
}

extern s16 g_PlayerAnimSeqB0[], g_PlayerAnimSeqB1[], g_PlayerAnimSeqB2[];

/* Handle jump timing, airborne movement and landing transitions. */
void common_PlayerAirborneUpdateB(Obj *o) {
    s32 a;
    /* Keep the call argument in a0 and schedule horizontal drift before vertical drift. */
    register Obj *actor asm("a0");
    u16 t;
    Obj *child;

    switch (o->substate2) {
    case 0: {
        u8 *h;
        a = 16;
        o->timer = 10;
        o->rotX = 0;
        if (o->dirFlags & 1)
            a = 240;
        o->wallFlags = 1;
        o->padC8[0] = 0;
        o->pad9F[1] = 0;
        o->pad9F[2] = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->rotY = a;
        o->rot = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        g_PlayerWork[0] = 2;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2E) = 0xFFFF;
        *(u16 *)(h + 0x28) = 0xFFFF;
        *(u16 *)(h + 0x2A) = 0xFFFF;
        switch (o->dirFlags) {
        case 0: case 1: case 2: case 3:
            g_PlayerAnim = g_PlayerAnimSeqB0;
            break;
        case 4: case 5:
            g_PlayerAnim = g_PlayerAnimSeqB1;
            break;
        case 6: case 7:
            g_PlayerAnim = g_PlayerAnimSeqB2;
            break;
        }
        Anim_Step(o, 0);
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
        o->actionId = 0;
        if (OBJ_ACTIVE_WEAPONS(o) < g_WeaponMaxActive[g_EquippedWeapon]) {
            OBJ_ACTIVE_WEAPONS(o)++;
            child = PoolEC_Alloc();
            if (child) {
                child->active = 1;
                child->type = g_EquippedWeapon;
                child->substate = 0;
                child->substate2 = 0;
            }
        }
        if (g_PlayerWork[8])
            o->substate2 = 2;
        else
            o->substate2 = 1;
        break;
    }
    case 1:
        if (o->velY2 >= 0) {
            g_PlayerWork[8] = 1;
            o->substate2 = 2;
        }
        if (g_PadHeld[0] & sp_BtnJump) {
            u8 *h = g_PlayerWork;
            if (h[8])
                goto move;
            if (++*(u16 *)(h + 0x20) >= 14) {
                h[8] = 1;
                o->substate2 = 2;
            }
        } else {
            u8 *h;
            g_PlayerWork[8] = 1;
            h = g_PlayerWork;
            t = *(u16 *)(h + 0x20);
            if (t >= 5) {
                o->substate2 = 2;
                goto move;
            }
            *(u16 *)(h + 0x20) = t + 1;
        }
        common_SelectJumpVelByHold(o);
        /* fall through */
    case 2:
    move:
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        common_SlowHorizGroupThresholds(actor);
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
#ifndef VERSION_JP
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
#endif
        if (o->velY2 > 0) {
            a = 16;
            o->timer = 10;
            o->rotX = 0;
            if (o->dirFlags & 1)
                a = 240;
            o->actionId = 1;
            o->groundState = 2;
            o->rotY = a;
            o->rot = 0;
            o->substate2 = 3;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i + 16);
        if (Coll_ClampOrProbeCeiling(o)) {
            a = 16;
            o->timer = 10;
            o->rotX = 0;
            if (o->dirFlags & 1)
                a = 240;
            o->actionId = 1;
            o->groundState = 2;
            o->rotY = a;
            o->rot = 0;
            o->substate2 = 3;
            o->velY2 = 0;
            o->velY = 0;
        }
#ifdef VERSION_JP
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
#endif
        if (o->padC8[0])
            goto change;
        if (!g_PlayerWork[0] && !o->auxParamA) {
            u8 *h;
            o->actionId = 0;
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 4;
            if (*(u16 *)(h + 0x2E) != 4) {
                *(u16 *)(h + 0x2C) = 4;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            a = 16;
            o->wallFlags = 0;
            o->groundState = 1;
            o->rotX = 0;
            if (o->dirFlags & 1)
                a = 240;
            o->rotY = a;
            o->rot = 0;
            o->substate = 2;
            o->substate2 = 2;
        }
        break;
    case 3:
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        common_SlowHorizGroupThresholds(actor);
        o->rot = 0;
        g_PlayerWork[8] = 1;
        if (o->padC8[1]) {
            Anim_Tick(o);
            actor = o;
            do {
                o->xRef->w += g_WindVelX * 128;
            } while (0);
            o->y.w += g_WindVelY * 128;
            common_SetHorizSpeedFromPad(actor);
            o->xRef->w += o->velX2 * 256;
            if (--o->timer <= 0) {
                o->timer = 0;
                common_AdjustVertSpeedDownPad(o);
                Obj_ApplyVelY2(o);
            }
        } else {
            common_AdjustHorizAirSpeed(o);
            o->xRef->w += o->velX2 * 256;
            common_ApplyGroupJumpGravity(o);
            Obj_ApplyVelY2(o);
        }
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
        if (o->padC8[0]) {
        change:
            g_PlayerWork[8] = 0;
            o->actionId = 0;
            o->eventFlag = 0;
            o->groundState = 0;
            o->substate = 50;
            o->substate2 = 0;
            break;
        }
        if (o->hitFlag == 1 || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(0x1C, 0x7F);
            g_PlayerWork[8] = 0;
            o->substate = 3;
            o->substate2 = 1;
            o->eventFlag = 0;
            o->actionId = 0;
            o->groundState = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            if (o->groundAttr & 0x20) {
                Sound_PlayGetChannel(0x3E);
                common_SpawnShortAreaEffect(o->xRef->h.i, o->y.h.i, o->xRef2->h.i, 0);
                common_SpawnShortAreaEffect(o->xRef->h.i, o->y.h.i, o->xRef2->h.i, 0);
            }
        } else {
            u8 *h = g_PlayerWork;
            if (h[0] || o->auxParamA)
                break;
            *(u16 *)(h + 0x2C) = 4;
            if (*(u16 *)(h + 0x2E) != 4) {
                *(u16 *)(h + 0x2C) = 4;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            a = 16;
            o->dirFlags = (s8)g_PlayerWork[7];
            o->wallFlags = 0;
            o->actionId = 1;
            o->rotX = 0;
            o->groundState = 2;
            if (o->dirFlags & 1)
                a = 240;
            o->rotY = a;
            o->rot = 0;
            o->substate = 2;
            o->substate2 = 3;
        }
        break;
    }
}

/* Probably: flag HUD block (byte 8 = 1, byte 7 = facing flags) and enter sub-state 4/3. */
void common_FlagHudEnterSub4(Obj *o) {
    g_PlayerWork[8] = 1;
    g_PlayerWork[7] = o->dirFlags;
    o->groundState = 2;
    o->timer = 10;
    o->substate = 4;
    o->velY2 = 0;
    o->actionId = 1;
    o->substate2 = 3;
}

s32 Coll_ClampOrProbeCeiling(Obj *);

/* Vary jump height with the held button, then check for contact and descent. */
void common_PlayerJumpHoldUpdate(Obj *o) {
    u8 *h;
    s32 angle;
    /* Keep the movement argument in a0 across both drift updates. */
    register Obj *actor asm("a0");

    switch (o->substate2) {
    case 0:
        o->contactState = 0;
        o->hitFlag = 0;
        o->groundState = 1;
        o->pad9F[1] = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->padC3 = 0;
        o->rot = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        o->velX2 = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        g_PlayerWork[8] = 0;
        common_SelectJumpVelByHold(o);
#ifndef VERSION_JP
        o->y.h.i -= 4;
#endif
        Sound_Play(2, 4);
        o->substate2 = 1;
        /* fall through */
    case 1:
        if (o->velY2 >= 0) {
            g_PlayerWork[8] = 1;
            o->substate2 = 2;
        }
        if (g_PadHeld[0] & sp_BtnJump) {
            u8 *held = g_PlayerWork;
            if (held[8])
                goto move;
            if (++*(u16 *)(held + 32) >= 14) {
                held[8] = 1;
                o->substate2 = 2;
            }
        } else {
            g_PlayerWork[8] = 1;
            if (*(u16 *)(g_PlayerWork + 32) >= 5) {
                o->substate2 = 2;
                goto move;
            }
            (*(u16 *)(g_PlayerWork + 32))++;
        }
        common_SelectJumpVelByHold(o);
        /* fall through */
    case 2:
    move:
        actor = o;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        common_UpdateHorizSpeed(actor);
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            g_PlayerWork[8] = 1;
            g_PlayerWork[7] = o->dirFlags;
            o->groundState = 2;
            o->timer = 10;
            o->substate = 4;
            o->velY2 = 0;
            o->actionId = 1;
            o->substate2 = 3;
#ifndef VERSION_JP
            o->velY2 = 0;
            o->velY = 0;
#endif
        }
        if (o->velY2 > 0) {
            g_PlayerWork[8] = 1;
            g_PlayerWork[7] = o->dirFlags;
            o->groundState = 2;
            o->timer = 10;
            o->substate = 4;
            o->velY2 = 0;
            o->actionId = 1;
            o->substate2 = 3;
        } else if (!(h = g_PlayerWork)[0] && !o->auxParamA) {
            o->dirFlags = (s8)h[7];
            *(u16 *)(h + 0x2C) = 4;
            if (*(u16 *)(h + 0x2E) != 4) {
                *(u16 *)(h + 0x2C) = 4;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            angle = 16;
            o->wallFlags = 0;
            o->timer = 0;
            o->rotX = 0;
            if (o->dirFlags & 1)
                angle = 240;
            o->rotY = angle;
            o->rot = 0;
            o->substate = 2;
        }
        if (o->padC8[0]) {
            g_PlayerWork[8] = 0;
            o->actionId = 0;
            o->eventFlag = 0;
            o->groundState = 0;
            o->substate = 50;
            o->substate2 = 0;
        }
        break;
    }
}

/* Probably: play sound 0x1C, reset, then state 0x1F/1 if flag 0xBE&0x20 else 1/0. */
void common_ResetAndSelectState1F(Obj *o) {
    Sound_Play2(0x1C, 0x7F);
    o->groundState = 0;
    o->eventFlag = 0;
    o->actionId = 0;
    o->wallFlags = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    if (o->groundAttr & 0x20) {
        o->substate = 0x1F;
        o->substate2 = 1;
    } else {
        o->substate = 1;
        o->substate2 = 0;
    }
}

/* Probably: offset the held object according to the release direction. */
void common_OffsetHeldObjByReleaseDir(Obj *o) {
    switch ((s8)g_PlayerWork[7]) {
    case 0:
    case 2:
        o->xRef->h.i += 16;
        o->y.h.i += 4;
        break;
    case 1:
    case 3:
        o->xRef->h.i -= 16;
        o->y.h.i += 4;
        break;
    case 4:
        o->xRef->h.i -= 12;
        o->y.h.i -= 12;
        break;
    case 5:
        o->xRef->h.i -= 12;
        o->y.h.i -= 12;
        break;
    case 6:
    case 7:
        o->y.h.i -= 16;
        break;
    }
    o->hitFlag = 0;
}

/* Select a directional action and handle movement, release offsets and landing. */
void common_PlayerHeldDirAction(Obj *o) {
    s32 padding[2]; /* Preserve the local frame. */
    /* Keep the actor in a0 across both drift updates. */
    register Obj *actor asm("a0");

    if (!o->wallFlags) {
        g_PlayerWork[7] = o->dirFlags;
        {
            volatile u16 *pad = g_PadHeld;
            u16 f = o->dirFlags & 1;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x10)) {
                if (*pad & JP_PAD(0x80)) {
                    o->dirFlags = 5;
                } else if (*pad & JP_PAD(0x20)) {
                    o->dirFlags = 4;
                } else if (f) {
                    o->dirFlags = 7;
                } else {
                    o->dirFlags = 6;
                }
            } else {
                if (*pad & JP_PAD(0x80)) {
                    o->dirFlags = 3;
                } else if (*pad & JP_PAD(0x20)) {
                    o->dirFlags = 2;
                } else if (f) {
                    o->dirFlags = 3;
                } else {
                    o->dirFlags = 2;
                }
            }
        }
    }
    switch (o->substate2) {
    case 0: {
        u8 *h;
        Obj *child;
#ifndef VERSION_JP
        o->rot = 0;
#endif
        o->wallFlags = 1;
        o->padC8[0] = 0;
#ifndef VERSION_JP
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
#endif
        o->actionId = 0;
        o->padC3 = 0;
        o->contactState = 0;
        o->throwAngle = 0;
#ifdef VERSION_JP
        o->rot = 0;
#endif
        g_PlayerWork[0] = 2;
        g_PlayerWork[7] = o->dirFlags;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2E) = 0xFFFF;
        *(u16 *)(h + 0x28) = 0xFFFF;
        *(u16 *)(h + 0x2A) = 0xFFFF;
        switch (o->dirFlags) {
        case 0: case 1: case 2: case 3:
            g_PlayerAnim = g_PlayerAnimSeqB0;
            break;
        case 4: case 5:
            g_PlayerAnim = g_PlayerAnimSeqB1;
            break;
        case 6: case 7:
            g_PlayerAnim = g_PlayerAnimSeqB2;
            break;
        }
        Anim_Step(o, 0);
        o->substate2 = 1;
        if (OBJ_ACTIVE_WEAPONS(o) < g_WeaponMaxActive[g_EquippedWeapon]) {
            OBJ_ACTIVE_WEAPONS(o)++;
            child = PoolEC_Alloc();
            if (child) {
                child->active = 1;
                child->type = g_EquippedWeapon;
                child->substate = 0;
                child->substate2 = 0;
            }
        }
        break;
    }
    case 1:
        {
            /* Keep the signed test separate from the scaled turn. */
            register s32 turn asm("v1") = o->slopeAngle;
            s32 angle = turn;
            if (turn < 0) {
                angle = angle * 4 + 256;
                goto store;
            } else if (turn > 0) {
                angle *= 4;
            store:
                o->workA = angle & 255;
            } else {
                o->workA = 0;
            }
        }
        common_SlowHorizGroupThresholds(o);
        Obj_SetVelocityFromAngle2(o, *(s16 *)&o->workA, o->moveSpeed);
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        Obj_ApplyVelocity(actor);
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        if (!g_PlayerWork[0] && !o->auxParamA) {
            common_SelectMoveAnim((u8 *)o);
            o->wallFlags = 0;
            if (o->groundAttr & 32) {
                o->substate = 31;
                o->substate2 = 1;
            } else {
                o->substate2 = 2;
            }
        }
#ifndef VERSION_JP
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
#endif
        if (o->groundState) {
            s32 heading = 16;
            o->timer = 10;
            o->rotX = 0;
            if (o->dirFlags & 1)
                heading = 240;
            o->substate = 4;
            o->rotY = heading;
            o->rot = 0;
            o->substate2 = 1;
            o->groundState = 0;
        }
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            o->groundState = 1;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->substate = 10;
            o->substate2 = 0;
        }
        if (o->padC8[0]) {
            switch ((s8)g_PlayerWork[7]) {
            case 0:
            case 2:
                o->xRef->h.i += 16;
                o->y.h.i += 4;
                break;
            case 1:
            case 3:
                o->xRef->h.i -= 16;
                o->y.h.i += 4;
                break;
            case 4:
                o->xRef->h.i -= 12;
                o->y.h.i -= 12;
                break;
            case 5:
                o->xRef->h.i -= 12;
                o->y.h.i -= 12;
                break;
            case 6:
            case 7:
                o->y.h.i -= 16;
                break;
            }
            o->hitFlag = 0;
            g_PlayerWork[8] = 0;
            o->actionId = 0;
            o->eventFlag = 0;
            o->groundState = 0;
            o->substate = 50;
            o->substate2 = 0;
            break;
        }
        if (!o->ledgeFall) {
            if (o->subtype) {
                if ((u16)(o->slopeAngle + 5) >= 11)
                    o->y.w += 5 * 65536;
                else
                    o->y.w += 3 * 65536;
            } else {
                if ((u16)(o->slopeAngle + 5) >= 11)
                    o->y.w += 12 * 65536;
                else
                    o->y.w += 8 * 65536;
            }
        }
        break;
    case 2:
        common_SlowHorizGroupThresholds(o);
        common_ApplyGroupJumpGravity(o);
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        Obj_ApplyVelocity(actor);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->padC8[0]) {
            switch ((s8)g_PlayerWork[7]) {
            case 0:
            case 2:
                o->xRef->h.i += 16;
                o->y.h.i += 4;
                break;
            case 1:
            case 3:
                o->xRef->h.i -= 16;
                o->y.h.i += 4;
                break;
            case 4:
                o->xRef->h.i -= 12;
                o->y.h.i -= 12;
                break;
            case 5:
                o->xRef->h.i -= 12;
                o->y.h.i -= 12;
                break;
            case 6:
            case 7:
                o->y.h.i -= 16;
                break;
            }
            o->hitFlag = 0;
            g_PlayerWork[8] = 0;
            o->actionId = 0;
            o->eventFlag = 0;
            o->groundState = 0;
            o->substate = 50;
            o->substate2 = 0;
            break;
        }
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            o->eventFlag = 0;
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
        if (o->hitFlag == 1) {
            if (!o->ledgeFall) {
                if (o->subtype) {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 5 * 65536;
                    else
                        o->y.w += 3 * 65536;
                } else {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 12 * 65536;
                    else
                        o->y.w += 8 * 65536;
                }
            }
            Sound_Play2(0x1C, 0x7F);
            o->groundState = 0;
            o->eventFlag = 0;
            o->actionId = 0;
            o->wallFlags = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            if (o->groundAttr & 0x20) {
                o->substate = 0x1F;
                o->substate2 = 1;
            } else {
                o->substate = 1;
                o->substate2 = 0;
            }
        } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            if (!o->ledgeFall) {
                if (o->subtype) {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 5 * 65536;
                    else
                        o->y.w += 3 * 65536;
                } else {
                    if ((u16)(o->slopeAngle + 5) >= 11)
                        o->y.w += 12 * 65536;
                    else
                        o->y.w += 8 * 65536;
                }
            }
            Sound_Play2(0x1C, 0x7F);
            o->groundState = 0;
            o->eventFlag = 0;
            o->actionId = 0;
            o->wallFlags = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            if (o->groundAttr & 0x20) {
                o->substate = 0x1F;
                o->substate2 = 1;
            } else {
                o->substate = 1;
                o->substate2 = 0;
            }
        }
        break;
    }
}

/* Probably: set two fields of the g_PlayerWork block from byte-pair table common_hudFieldPairsA[unkB2]. */
void common_SetHudFieldsTable4570(Obj *o) {
    u8 *t = &common_hudFieldPairsA[o->moveSpeed * 2];
    *(u16 *)(g_PlayerWork + 0xE) = t[0];
    *(u16 *)(g_PlayerWork + 0x2) = t[1];
}

/* Same as common_SetHudFieldsTable4570 with table common_hudFieldPairsB. */
void common_SetHudFieldsTable4578(Obj *o) {
    u8 *t = &common_hudFieldPairsB[o->moveSpeed * 2];
    *(u16 *)(g_PlayerWork + 0xE) = t[0];
    *(u16 *)(g_PlayerWork + 0x2) = t[1];
}

/* Position the object around its origin and advance the signed rotation. */
void common_OrbitOriginSignedRotA(Obj *o, s32 phase, s32 angle) {
    s32 ang;
    u8 *h;
    s32 rotation, next;

    if (o->dirFlags & 1) {
        ang = (0x1BF - angle) & 255;
        o->xRef->h.i = Math_CosScale(ang, g_PlayerWork[1]) + o->originX;
        o->y.h.i = Math_SinScale(ang, g_PlayerWork[1]) + o->originY;
        o->rotX = 0;
        o->rot = 256 - (s16)phase * 4;
    } else {
        ang = (angle + 192) & 255;
        o->xRef->h.i = Math_CosScale(ang, g_PlayerWork[1]) + o->originX;
        o->y.h.i = Math_SinScale(ang, g_PlayerWork[1]) + o->originY;
        o->rotX = 0;
        o->rot = (s16)phase * 4;
    }
    h = g_PlayerWork;
    rotation = *(s16 *)(h + 14);
    if (h[8]) {
        next = rotation - *(s16 *)(h + 2);
    } else {
        next = rotation + *(s16 *)(h + 2);
    }
    *(s16 *)(h + 14) = next;
}


/* Probably: start a fade, play sound 3 with arg, copy a byte of g_LinkedObj into the HUD block. */
#ifndef VERSION_JP
void common_StartFadeSfxCopyObjByte(s16 a) {
#ifndef VERSION_JP
    Pad_StartVibration(0, 0, 0xFF, 2);
#endif
    Sound_Play(3, a);
    g_PlayerWork[0xA] = g_LinkedObj->variant;
}
#endif

extern u8 g_PlayerClimbAnim[];
extern u8 common_animPhaseSteps[];
void common_MapHeldDirToFacingAngle(Obj *);
void common_SelectFacingAngleTable(Obj *);

/* Drive the swing-and-spin grab state machine across its six sub-states. */
void common_PlayerSwingSpinGrab(Obj *o) {
    u8 *h;
    s16 angle;
    u32 phase;
    /* Keep the animation phase in s1 for the final two swing states while s2 holds the call phase. */
    register u32 animPhase asm("s1");
    s32 wrapped;

    g_PlayerWork[0xA] = 0xFF;
    switch (o->substate2) {
    case 0: {
        s8 prev;
        o->workA = 0;
        prev = g_PlayerWork[5];
        o->actionId = 2;
        o->moveSpeed = prev + 1;
        g_PlayerWork[5] = 0;
#ifdef VERSION_JP
        g_PlayerWork[8] = 0;
        g_PlayerWork[9] = 0;
        g_PlayerWork[0xA] = g_LinkedObj->variant;
        *(u16 *)(g_PlayerWork + 0xC) = 0;
        *(s16 *)(g_PlayerWork + 0x2) = 0;
        *(s16 *)(g_PlayerWork + 0xE) = 0;
        *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->interactFlag = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
#else
        g_PlayerWork[0xA] = g_LinkedObj->variant;
        *(s16 *)(g_PlayerWork + 0x2) = 0;
        *(s16 *)(g_PlayerWork + 0xE) = 0;
        o->interactFlag = 0;
        g_PlayerWork[8] = 0;
        g_PlayerWork[9] = 0;
        *(u16 *)(g_PlayerWork + 0xC) = 0;
        *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
#endif
        Sound_Play2(4, 0x7F);
        {
            u8 *base = common_hudFieldPairsB;
            s32 idx = o->moveSpeed;
            u8 *p = g_PlayerWork;
            u8 *e = base + idx * 2;
            *(u16 *)(p + 0xE) = e[0];
            *(u16 *)(p + 0x2) = e[1];
        }
        o->substate2 = 1;
    }
        /* fall through */
    case 1:
        o->workA += *(s16 *)(g_PlayerWork + 0xE);
        if ((s16)o->workA >= 0 && (s16)o->workA < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA >= 0x800 && (s16)o->workA < 0x1000)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0x7FF && (s16)o->workA <= 0)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0xFFF && (s16)o->workA <= -0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            if (o->dirFlags & 1) {
                if (*(s16 *)(g_PlayerWork + 0xE) > 0) {
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    if (g_PadHeld[0] & JP_PAD(0x80))
                        o->moveSpeed += o->moveSpeed < 9 ? 1 : 0;
                    if (g_PadHeld[0] & JP_PAD(0x20)) {
                        o->dirFlags = 0;
                        g_LinkedObj->substate2 = 0;
                    }
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                    }
                }
            } else {
                if (*(s16 *)(g_PlayerWork + 0xE) > 0) {
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    if (g_PadHeld[0] & JP_PAD(0x20))
                        o->moveSpeed += o->moveSpeed < 9 ? 1 : 0;
                    if (g_PadHeld[0] & JP_PAD(0x80)) {
                        o->dirFlags = 1;
                        g_LinkedObj->substate2 = 0;
                    }
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                    }
                }
            }
        }
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 6;
        if (*(u16 *)(h + 0x2E) != 6) {
            *(u16 *)(h + 0x2C) = 6;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        g_PlayerWork[1] = 0x20;
        {
            u32 raw = (s16)o->workA >> 4;
            angle = raw;
            phase = (raw >> 2) & 0x3F;
        }
        switch (g_LinkedObj->type) {
        case 0xE: {
#ifdef VERSION_JP
            s32 dx = (o->dirFlags & 1) * 6 + 4;
#else
            s32 dx = (o->dirFlags & 1) * 6 - 4;
#endif
            o->originX = g_LinkedObj->originX + dx;
            o->originY = g_LinkedObj->originY + 6;
            break;
        }
        case 0x42:
            o->originX = g_LinkedObj->xRef->h.i;
            o->originY = g_LinkedObj->y.h.i;
            break;
        }
        common_OrbitOriginSignedRotA(o, phase, angle);
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            o->groundState = 1;
            o->actionId = 0;
            common_MapHeldDirToFacingAngle(o);
            o->xRef->h.i += (o->dirFlags & 1) ? 16 : -16;
            o->depth = -8;
            o->slopeAngle = 0;
            g_PlayerWork[1] = 0;
            o->timer = 6;
            o->originX = 0;
            o->originY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->slopeAngle = 0;
            o->contactState = 0;
            o->substate = 9;
            o->substate2 = 0;
            break;
        }
        if (o->moveSpeed >= 2)
            o->substate2 = 2;
        break;
    case 2:
        o->workA += *(s16 *)(g_PlayerWork + 0xE);
        if ((s16)o->workA >= 0 && (s16)o->workA < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA >= 0x800 && (s16)o->workA < 0x1000)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0x7FF && (s16)o->workA <= 0)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0xFFF && (s16)o->workA <= -0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            if (o->dirFlags & 1) {
                if (*(s16 *)(g_PlayerWork + 0xE) > 0) {
#ifndef VERSION_JP
                    Pad_StartVibration(0, 0, 0xFF, 2);
#endif
                    Sound_Play(3, 0);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    if (g_PadHeld[0] & JP_PAD(0x80))
                        o->moveSpeed += o->moveSpeed < 9 ? 1 : 0;
                    if (g_PadHeld[0] & JP_PAD(0x20))
                        o->moveSpeed -= o->moveSpeed > 0 ? 1 : 0;
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                    }
                } else {
#ifdef VERSION_JP
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    Sound_Play(3, 0);
#else
                    Pad_StartVibration(0, 0, 0xFF, 2);
                    Sound_Play(3, 0);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
                    if (g_PadHeld[0] & JP_PAD(0x80))
                        o->moveSpeed += o->moveSpeed < 3 ? 1 : 0;
                    if (g_PadHeld[0] & JP_PAD(0x20))
                        o->moveSpeed -= o->moveSpeed > 0 ? 1 : 0;
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                        *(s16 *)(p + 0xE) = -*(s16 *)(p + 0xE);
                    }
                }
            } else {
                if (*(s16 *)(g_PlayerWork + 0xE) > 0) {
#ifndef VERSION_JP
                    Pad_StartVibration(0, 0, 0xFF, 2);
#endif
                    Sound_Play(3, 0);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    if (g_PadHeld[0] & JP_PAD(0x20))
                        o->moveSpeed += o->moveSpeed < 9 ? 1 : 0;
                    if (g_PadHeld[0] & JP_PAD(0x80))
                        o->moveSpeed -= o->moveSpeed > 0 ? 1 : 0;
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                    }
                } else {
#ifdef VERSION_JP
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    Sound_Play(3, 0);
#else
                    Pad_StartVibration(0, 0, 0xFF, 2);
                    Sound_Play(3, 0);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
                    if (g_PadHeld[0] & JP_PAD(0x20))
                        o->moveSpeed += o->moveSpeed < 3 ? 1 : 0;
                    if (g_PadHeld[0] & JP_PAD(0x80))
                        o->moveSpeed -= o->moveSpeed > 0 ? 1 : 0;
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                        *(s16 *)(p + 0xE) = -*(s16 *)(p + 0xE);
                    }
                }
            }
        }
        {
            /* Keep arg0 in a0, sentinel in v1, and shift/mask in v0 to match retail scheduling. */
            register Obj *arg0 asm("a0") = o;
            register u32 ff asm("v1") = 0xFFFF;
            u8 *hud = g_PlayerWork;
            register u32 raw asm("v0") = (s16)o->workA >> 4;
            angle = raw;
            ((Obj *)hud)->dirFlags = ff;
            {
                register u8 *tbl asm("v1") = g_PlayerClimbAnim;
                o->anim = tbl;
            }
            raw = (raw >> 2) & 0x3F;
            phase = raw;
            Anim_Step(arg0, common_animPhaseSteps[raw]);
        }
        g_PlayerWork[1] = 0x20;
        switch (g_LinkedObj->type) {
        case 0xE: {
#ifdef VERSION_JP
            s32 dx = (o->dirFlags & 1) * 6 + 4;
#else
            s32 dx = (o->dirFlags & 1) * 6 - 4;
#endif
            o->originX = g_LinkedObj->originX + dx;
            o->originY = g_LinkedObj->originY + 6;
            break;
        }
        case 0x42:
            o->originX = g_LinkedObj->xRef->h.i;
            o->originY = g_LinkedObj->y.h.i;
            break;
        }
        common_OrbitOriginSignedRotA(o, phase, angle);
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            common_SelectFacingAngleTable(o);
            if ((s16)o->workA > o->rotY)
                g_PlayerWork[9] = 1;
            else
                g_PlayerWork[9] = 0;
            o->substate2 = 3;
            break;
        }
        if (o->moveSpeed >= 4)
            o->substate2 = 4;
        if (o->moveSpeed < 2)
            o->substate2 = 1;
        break;
    case 3:
        o->workA += *(s16 *)(g_PlayerWork + 0xE);
        if ((s16)o->workA >= 0 && (s16)o->workA < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA >= 0x800 && (s16)o->workA < 0x1000)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0x7FF && (s16)o->workA <= 0)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0xFFF && (s16)o->workA <= -0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            if (o->dirFlags & 1) {
                if (*(s16 *)(g_PlayerWork + 0xE) > 0) {
#ifdef VERSION_JP
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    Sound_Play(3, 2);
#else
                    Pad_StartVibration(0, 0, 0xFF, 2);
                    Sound_Play(3, 2);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
                    g_PlayerWork[9] = 0;
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                    }
                } else {
#ifdef VERSION_JP
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    Sound_Play(3, 2);
#else
                    Pad_StartVibration(0, 0, 0xFF, 2);
                    Sound_Play(3, 2);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
                }
            } else {
                if (*(s16 *)(g_PlayerWork + 0xE) > 0) {
#ifdef VERSION_JP
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    Sound_Play(3, 2);
#else
                    Pad_StartVibration(0, 0, 0xFF, 2);
                    Sound_Play(3, 2);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
                    g_PlayerWork[9] = 0;
                    {
                        u8 *base = common_hudFieldPairsB;
                        s32 idx = o->moveSpeed;
                        u8 *p = g_PlayerWork;
                        u8 *e = base + idx * 2;
                        *(u16 *)(p + 0xE) = e[0];
                        *(u16 *)(p + 0x2) = e[1];
                    }
                } else {
#ifdef VERSION_JP
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
                    Sound_Play(3, 2);
#else
                    Pad_StartVibration(0, 0, 0xFF, 2);
                    Sound_Play(3, 2);
                    g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
                }
            }
        }
        {
            /* Keep arg0 in a0, sentinel in v1, and shift/mask in v0 to match retail scheduling. */
            register Obj *arg0 asm("a0") = o;
            register u32 ff asm("v1") = 0xFFFF;
            u8 *hud = g_PlayerWork;
            register u32 raw asm("v0") = (s16)o->workA >> 4;
            angle = raw;
            ((Obj *)hud)->dirFlags = ff;
            {
                register u8 *tbl asm("v1") = g_PlayerClimbAnim;
                o->anim = tbl;
            }
            raw = (raw >> 2) & 0x3F;
            phase = raw;
            Anim_Step(arg0, common_animPhaseSteps[raw]);
        }
        switch (g_LinkedObj->type) {
        case 0xE: {
#ifdef VERSION_JP
            s32 dx = (o->dirFlags & 1) * 6 + 4;
#else
            s32 dx = (o->dirFlags & 1) * 6 - 4;
#endif
            o->originX = g_LinkedObj->originX + dx;
            o->originY = g_LinkedObj->originY + 6;
            break;
        }
        case 0x42:
            o->originX = g_LinkedObj->xRef->h.i;
            o->originY = g_LinkedObj->y.h.i;
            break;
        }
        common_OrbitOriginSignedRotA(o, phase, angle);
        if (!g_PlayerWork[9] && (s16)o->workA > o->rotY) {
            o->actionId = 0;
            o->depth = -8;
            o->slopeAngle = 0;
            g_PlayerWork[1] = 0;
            o->timer = 6;
            o->contactState = 4;
            o->originX = 0;
            o->originY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->slopeAngle = 0;
            o->substate = 9;
            o->substate2 = 0;
        }
        break;
    case 4:
        {
            /* Keep the first HUD pointer in v1 so the reload takes a0 while v0 holds 0xFFFF. */
            register u8 *h1 asm("v1") = g_PlayerWork;
            u8 *h2;
            h1[9] = 0;
            h2 = g_PlayerWork;
            *(u16 *)(h1 + 0x2E) = 0xFFFF;
            h2[0xA] = 0;
        }
        o->workA += *(s16 *)(g_PlayerWork + 0xE);
        wrapped = 0;
        if ((s16)o->workA >= 0 && (s16)o->workA < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA >= 0x800 && (s16)o->workA < 0x1000)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0x7FF && (s16)o->workA <= 0)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0xFFF && (s16)o->workA <= -0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA < -0xFFE) {
            u8 *base = common_hudFieldPairsB;
            s32 idx = o->moveSpeed;
            u8 *p = g_PlayerWork;
            u8 *e = base + idx * 2;
            *(u16 *)(p + 0xE) = e[0];
            *(u16 *)(p + 0x2) = e[1];
            wrapped = 1;
        }
        if ((s16)o->workA >= 0xFFF) {
            u8 *base = common_hudFieldPairsB;
            s32 idx = o->moveSpeed;
            u8 *p = g_PlayerWork;
            u8 *e = base + idx * 2;
            *(u16 *)(p + 0xE) = e[0];
            *(u16 *)(p + 0x2) = e[1];
            wrapped = 1;
        }
        if ((s32)(s8)wrapped) {
            o->workA = 0;
            if (o->dirFlags & 1) {
#ifndef VERSION_JP
                Pad_StartVibration(0, 0, 0xFF, 2);
#endif
                Sound_Play(3, 2);
                g_PlayerWork[0xA] = g_LinkedObj->variant;
                if (g_PadHeld[0] & JP_PAD(0x80))
                    o->moveSpeed += o->moveSpeed < 9 ? 1 : 0;
                if (g_PadHeld[0] & JP_PAD(0x20))
                    o->moveSpeed -= o->moveSpeed > 0 ? 1 : 0;
            } else {
#ifndef VERSION_JP
                Pad_StartVibration(0, 0, 0xFF, 2);
#endif
                Sound_Play(3, 2);
                g_PlayerWork[0xA] = g_LinkedObj->variant;
                if (g_PadHeld[0] & JP_PAD(0x20))
                    o->moveSpeed += o->moveSpeed < 9 ? 1 : 0;
                if (g_PadHeld[0] & JP_PAD(0x80))
                    o->moveSpeed -= o->moveSpeed > 0 ? 1 : 0;
            }
            if ((sp_PadPressed & sp_BtnJump) && o->moveSpeed < 4)
                o->moveSpeed = 4;
            {
                u8 *base = common_hudFieldPairsB;
                s32 idx = o->moveSpeed;
                u8 *p = g_PlayerWork;
                u8 *e = base + idx * 2;
                *(u16 *)(p + 0xE) = e[0];
                *(u16 *)(p + 0x2) = e[1];
            }
        }
        {
            u32 raw = (s16)o->workA >> 4;
            angle = raw;
            phase = (raw >> 2) & 0x3F;
        }
        switch (g_LinkedObj->type) {
        case 0xE: {
#ifdef VERSION_JP
            s32 dx = (o->dirFlags & 1) * 6 + 4;
#else
            s32 dx = (o->dirFlags & 1) * 6 - 4;
#endif
            o->originX = g_LinkedObj->originX + dx;
            o->originY = g_LinkedObj->originY + 6;
            break;
        }
        case 0x42:
            o->originX = g_LinkedObj->xRef->h.i;
            o->originY = g_LinkedObj->y.h.i;
            break;
        }
        {
            /* Load arg0 before copying s2 -> s1 so switch exits fill delay slots with a0. */
            register Obj *arg0 asm("a0") = o;
            animPhase = phase;
            common_OrbitOriginSignedRotA(arg0, animPhase, angle);
        }
        o->anim = g_PlayerClimbAnim;
        if (o->dirFlags & 1) {
            /* Keep the shifted phase in v1 so s1 is not clobbered and both stores cross-jump. */
            register s32 step asm("v1");
            Anim_Step(o, common_animPhaseSteps[animPhase]);
            step = animPhase << 2;
            o->rot = 0x100 - step;
        } else {
            register s32 rot asm("v0");
            Anim_Step(o, common_animPhaseSteps[animPhase]);
            rot = animPhase << 2;
            o->rot = rot;
        }
        if (sp_PadPressed & sp_BtnJump) {
            common_MapHeldDirToFacingAngle(o);
            if ((s16)o->workA > o->rotY)
                g_PlayerWork[9] = 1;
            else
                g_PlayerWork[9] = 0;
            o->substate2 = 5;
            break;
        }
        if (o->moveSpeed < 4)
            o->substate2 = 2;
        break;
    case 5:
        *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
        o->workA += *(s16 *)(g_PlayerWork + 0xE);
        wrapped = 0;
        if ((s16)o->workA >= 0 && (s16)o->workA < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA >= 0x800 && (s16)o->workA < 0x1000)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0x7FF && (s16)o->workA <= 0)
            g_PlayerWork[8] = 0;
        if ((s16)o->workA >= -0xFFF && (s16)o->workA <= -0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA < -0xFFF) {
            u8 *base = common_hudFieldPairsB;
            s32 idx = o->moveSpeed;
            u8 *p = g_PlayerWork;
            u8 *e = base + idx * 2;
            *(u16 *)(p + 0xE) = e[0];
            *(u16 *)(p + 0x2) = e[1];
            wrapped = 1;
        }
        if ((s16)o->workA >= 0x1000) {
            u8 *base = common_hudFieldPairsB;
            s32 idx = o->moveSpeed;
            u8 *p = g_PlayerWork;
            u8 *e = base + idx * 2;
            *(u16 *)(p + 0xE) = e[0];
            *(u16 *)(p + 0x2) = e[1];
            wrapped = 1;
        }
        if ((s32)(s8)wrapped) {
            o->workA = 0;
            if (*(s16 *)(g_PlayerWork + 0xE) > 0) {
#ifdef VERSION_JP
                g_PlayerWork[0xA] = g_LinkedObj->variant;
                Sound_Play(3, 2);
#else
                Pad_StartVibration(0, 0, 0xFF, 2);
                Sound_Play(3, 2);
                g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
                g_PlayerWork[9] = 0;
                {
                    u8 *base = common_hudFieldPairsB;
                    s32 idx = o->moveSpeed;
                    u8 *p = g_PlayerWork;
                    u8 *e = base + idx * 2;
                    *(u16 *)(p + 0xE) = e[0];
                    *(u16 *)(p + 0x2) = e[1];
                }
            } else {
#ifdef VERSION_JP
                g_PlayerWork[0xA] = g_LinkedObj->variant;
                Sound_Play(3, 2);
#else
                Pad_StartVibration(0, 0, 0xFF, 2);
                Sound_Play(3, 2);
                g_PlayerWork[0xA] = g_LinkedObj->variant;
#endif
            }
        }
        {
            u32 raw = (s16)o->workA >> 4;
            angle = raw;
            phase = (raw >> 2) & 0x3F;
        }
        switch (g_LinkedObj->type) {
        case 0xE: {
#ifdef VERSION_JP
            s32 dx = (o->dirFlags & 1) * 6 + 4;
#else
            s32 dx = (o->dirFlags & 1) * 6 - 4;
#endif
            o->originX = g_LinkedObj->originX + dx;
            o->originY = g_LinkedObj->originY + 6;
            break;
        }
        case 0x42:
            o->originX = g_LinkedObj->xRef->h.i;
            o->originY = g_LinkedObj->y.h.i;
            break;
        }
        {
            /* Load arg0 before copying s2 -> s1 so switch exits fill delay slots with a0. */
            register Obj *arg0 asm("a0") = o;
            animPhase = phase;
            common_OrbitOriginSignedRotA(arg0, animPhase, angle);
        }
        o->anim = g_PlayerClimbAnim;
        if (o->dirFlags & 1) {
            /* Keep the shifted phase in v1 so s1 is not clobbered and both stores cross-jump. */
            register s32 step asm("v1");
            Anim_Step(o, common_animPhaseSteps[animPhase]);
            step = animPhase << 2;
            o->rot = 0x100 - step;
        } else {
            register s32 rot asm("v0");
            Anim_Step(o, common_animPhaseSteps[animPhase]);
            rot = animPhase << 2;
            o->rot = rot;
        }
        if (!g_PlayerWork[9]) {
            s32 cur = (s16)o->workA;
            s32 target = o->rotY;
            if (cur > target) {
                u8 *p;
                u8 *p2;
                o->workA = target;
                common_OrbitOriginSignedRotA(o, phase, (s16)target >> 4);
                p = g_PlayerWork;
                p[8] = 0;
                p2 = g_PlayerWork;
                *(u16 *)(p + 0xE) = 0;
                *(u16 *)(p2 + 0x2) = 0;
                o->actionId = 0;
                o->depth = -8;
                o->slopeAngle = 0;
                g_PlayerWork[1] = 0;
                o->timer = 6;
                o->contactState = 4;
                o->originX = 0;
                o->originY = 0;
                o->velX2 = 0;
                o->velY2 = 0;
                o->slopeAngle = 0;
                o->substate = 9;
                o->substate2 = 0;
            }
        }
        break;
    }
}

/* Probably: start a hurt/knockback: HUD anim 4, timer 10, push away from facing (0x88/0x8C), sub-state 2/3. */
#ifndef VERSION_JP
void common_StartHurtKnockback(Obj *o) {
    s32 vx;
    s32 vy;
    u8 *h = g_PlayerWork;
    *(u16 *)(h + 0x2C) = 4;
    if (*(u16 *)(h + 0x2E) != 4) {
        *(u16 *)(h + 0x2C) = 4;
        common_SetAnimFromStatus(o);
        Anim_Step(o, 1);
        *(s16 *)(g_PlayerWork + 0x2E) = *(s16 *)(g_PlayerWork + 0x2C);
    }
    o->actionId = 1;
    o->groundState = 2;
    o->timer = 10;
    g_PlayerWork[8] = 1;
    o->velY2 = 0;
    o->velY = 0;
    o->rotX = 0;
    vx = 0x10;
    if (o->dirFlags & 1) {
        vx = 0xF0;
    }
    o->rotY = vx;
    vy = 0xE8;
    if (o->dirFlags & 1) {
        vy = 0x18;
    }
    o->rot = vy;
    o->substate = 2;
    o->substate2 = 3;
}
#endif

extern s16 common_launchVelTable[], common_launchVelX[], common_launchVelY[];
void common_ApplyJumpGravity(Obj *);

/* Select launch speeds, switch animation on descent, and check for a grab. */
void common_PlayerLaunchAndGrabCheck(Obj *o) {
    /* Keep the movement argument in a0 across both drift updates. */
    register Obj *actor asm("a0");
    s32 row;
    s16 i;
    s16 launchX;
    u8 *h;

    switch (o->substate2) {
    case 0:
        o->contactState = 0;
        o->hitFlag = 0;
        o->groundState = 1;
        o->actionId = 0;
        o->rot = 0;
        o->slopeAngle = 0;
        g_PlayerWork[5] = o->moveSpeed >= 9 ? 2 : 1;
        i = row = g_PlayerWork[11] * 7;
        if (o->moveSpeed < 4) {
            if (o->dirFlags & 1)
                o->velX2 = -common_launchVelX[row] / 3;
            else
                o->velX2 = common_launchVelX[row] / 3;
            o->velY2 = common_launchVelY[i] >> 1;
        } else {
            launchX = common_launchVelTable[row + o->moveSpeed];
            if (o->dirFlags & 1)
                launchX = -launchX;
            o->velX2 = launchX;
            o->velY2 = common_launchVelTable[row + 10];
        }
        h = g_PlayerWork;
#ifdef VERSION_JP
        *(u16 *)(h + 32) = 10;
#else
        *(u16 *)(h + 32) = 14;
#endif
        o->moveSpeed = 0;
        o->workA = 0;
        *(u16 *)(h + 0x2C) = 8;
        if (*(u16 *)(h + 0x2E) != 8) {
            *(u16 *)(h + 0x2C) = 8;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Sound_Play(2, 4);
        o->substate2++;
        /* fall through */
    case 1:
        actor = o;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        common_ApplyJumpGravity(actor);
        Obj_ApplyVelocity2(o);
        Anim_Tick(o);
        if (Coll_ClampOrProbeCeiling(o)) {
            s32 vx;
            s32 vy;
            u8 *h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 4;
            if (*(u16 *)(h + 0x2E) != 4) {
                *(u16 *)(h + 0x2C) = 4;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 1);
                *(s16 *)(g_PlayerWork + 0x2E) = *(s16 *)(g_PlayerWork + 0x2C);
            }
            o->actionId = 1;
            o->groundState = 2;
            o->timer = 10;
#ifndef VERSION_JP
            g_PlayerWork[8] = 1;
            o->velY2 = 0;
            o->velY = 0;
#endif
            o->rotX = 0;
            vx = 0x10;
            if (o->dirFlags & 1) {
                vx = 0xF0;
            }
            o->rotY = vx;
            vy = 0xE8;
            if (o->dirFlags & 1) {
                vy = 0x18;
            }
            o->rot = vy;
            o->substate = 2;
            o->substate2 = 3;
        }
        if (o->velY2 > 0) {
            s32 vx;
            s32 vy;
            u8 *h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 4;
            if (*(u16 *)(h + 0x2E) != 4) {
                *(u16 *)(h + 0x2C) = 4;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 1);
                *(s16 *)(g_PlayerWork + 0x2E) = *(s16 *)(g_PlayerWork + 0x2C);
            }
            o->actionId = 1;
            o->groundState = 2;
            o->timer = 10;
#ifndef VERSION_JP
            g_PlayerWork[8] = 1;
            o->velY2 = 0;
            o->velY = 0;
#endif
            o->rotX = 0;
            vx = 0x10;
            if (o->dirFlags & 1) {
                vx = 0xF0;
            }
            o->rotY = vx;
            vy = 0xE8;
            if (o->dirFlags & 1) {
                vy = 0x18;
            }
            o->rot = vy;
            o->substate = 2;
            o->substate2 = 3;
        }
        break;
    }
    g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(o, 0);
    if (o->contactState) {
        g_PlayerWork[8] = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->actionId = 0;
        o->groundState = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->moveSpeed = 0;
        common_SelectActionFromContact(o, (s32)g_LinkedObj == 1);
    }
    if (o->actionId != 2 && o->substate == 9 && !o->contactState)
        common_HandleButtonByHoldMode(o, 1);
}

/* Release the held object and select the next state from the direction buttons. */
void common_ReleaseHeldPickDirState(Obj *o) {
    volatile u16 *pad = g_PadHeld;
    if (*pad & sp_BtnJump) {
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        g_PlayerWork[9] = 0;
        o->substate = 11;
        o->substate2 = 0;
        g_LinkedObj->hitFlag = 0;
    }
    if (*pad & JP_PAD(0x10)) {
        g_PlayerWork[9] = 0;
        o->substate = 11;
        o->substate2 = 0;
        g_LinkedObj->hitFlag = 0;
    }
    if (*pad & JP_PAD(0x40)) {
        s32 angle;
        Fix32 *p;
        s32 x;

        g_PlayerWork[9] = 0;
        o->actionId = 1;
        o->contactState = 0;
        o->moveSpeed = 0;
        o->velX = 0;
        o->velY = 0;
        o->originX = 0;
        o->originY = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        p = o->xRef;
        x = p->h.i;
        p->h.i = o->dirFlags & 1 ? x + 14 : x - 14;
        angle = 16;
        o->timer = 10;
        o->rotX = 0;
        if (o->dirFlags & 1) {
            angle = 240;
        }
        o->substate = 2;
        o->substate2 = 3;
        o->rotY = angle;
        o->rot = 0;
        g_LinkedObj->hitFlag = 0;
    }
}

/* Probably: enter a 10-frame heading state, stop all motion, and step x 14 px in the facing direction. */
void common_StopAndStepForward14(Obj *o) {
    s32 a = 0x10;
    g_PlayerWork[9] = 0;
    o->actionId = 1;
    o->contactState = 0;
    o->moveSpeed = 0;
    o->velX = 0;
    o->velY = 0;
    o->originX = 0;
    o->originY = 0;
    o->velX2 = 0;
    o->velY2 = 0;
    o->timer = 10;
    o->rotX = 0;
    if (o->dirFlags & 1) {
        a = 0xF0;
    }
    o->rotY = a;
    o->rot = common_slopeRotTable[o->slopeAngle];
    {
        Fix32 *p = o->xRef;
        s32 x = p->h.i;
        p->h.i = (o->dirFlags & 1) ? x + 14 : x - 14;
    }
    g_LinkedObj->hitFlag = 0;
}

#ifdef VERSION_JP
s32 rsin(s32 angle);
#endif

/* Probably: record the grabbed/target object (g_LinkedObj) position and test per-type whether it can be held; returns 1 if so. */
s16 common_RecordTargetTestGrab(Obj *o) {
    Obj *e = g_LinkedObj;
    s16 r;
    o->originX = e->xRef->h.i;
    o->originY = e->y.h.i;
    r = 0;
    switch (e->type) {
    case 0xE:
        o->workB = e->originX - e->xRef->h.i;
        o->workC = e->originY - e->y.h.i;
        break;
    case 0x14:
#ifdef VERSION_JP
        {
            s32 angle = e->rot;
            s32 opposite = (angle + 2048) & 4095;
            switch (e->limitY) {
            case 0:
                if (o->dirFlags & 1) {
                    o->workB = rcos(angle & 4095) * (g_LinkedObj->boxHalfW - 12) >> 12;
                    o->workC = -(rsin(g_LinkedObj->rot & 4095) * (g_LinkedObj->boxHalfW - 12)) >> 12;
                    if (opposite < 1536) {
                        o->hitFlag = 1;
                        r = 1;
                    }
                } else {
                    o->workB = rcos(opposite) * (g_LinkedObj->boxHalfW - 12) >> 12;
                    o->workC = -(rsin((g_LinkedObj->rot + 2048) & 4095) * (g_LinkedObj->boxHalfW - 12)) >> 12;
                    if (opposite > 2560) {
                        o->hitFlag = 1;
                        r = 1;
                    }
                }
                break;
            case 1:
                o->workB = rcos(angle & 4095) * (g_LinkedObj->boxHalfW - 12) >> 12;
                o->workC = -(rsin(g_LinkedObj->rot & 4095) * (g_LinkedObj->boxHalfW - 12)) >> 12;
                break;
            case 2:
                o->workB = rcos((angle + 1024) & 4095) * (g_LinkedObj->boxHalfW - 12) >> 12;
                o->workC = -(rsin((g_LinkedObj->rot + 1024) & 4095) * (g_LinkedObj->boxHalfW - 12)) >> 12;
                if (opposite > 3584) {
                    o->hitFlag = 1;
                    r = 1;
                }
                break;
            }
            g_LinkedObj->hitFlag = 1;
        }
#else
        r = x01_SelectOffsetHeldObjsAngle(o);
#endif
        break;
#ifndef VERSION_JP
    case 0x34:
        r = x10_SetRotLinkOffsetFlag(o);
        break;
#endif
    case 0x1F:
        if (e->scriptControl && (e->dirFlags & 1) == (o->dirFlags & 1)) {
            o->hitFlag = 1;
            r = 1;
        }
        break;
    }
    return r;
}


/* Probably: place the actor on a circle around its origin (0x30/0x34 + 0xB8/0xBA)
   at angle `a` (mirrored when facing left), radius from the HUD block byte 1. */
void common_PlaceOnCircle(Obj *o, s32 a) {
    s32 ang;

    if (o->dirFlags & 1) {
        ang = (0x1BF - a) & 0xFF;
        o->xRef->h.i = Math_CosScale2(ang, g_PlayerWork[1]) + (o->workB + o->originX);
        o->y.h.i = Math_SinTableScale(ang, g_PlayerWork[1]) + (o->workC + o->originY);
        o->rotX = 0;
        o->rot = 0x100 - (u8)a;
    } else {
        ang = (a + 0xC0) & 0xFF;
        o->xRef->h.i = Math_CosScale2(ang, g_PlayerWork[1]) + (o->workB + o->originX);
        o->y.h.i = Math_SinTableScale(ang, g_PlayerWork[1]) + (o->workC + o->originY);
        o->rotX = 0;
        o->rot = (u8)a;
    }
}

extern u8 g_PlayerClimbAnim[];

/* Swing around a moving target and release when contact is detected. */
void common_PlayerSwingMovingTarget(Obj *o) {
    s32 padding[2]; /* Preserve the local frame. */
    u8 *h, *start, *state, *swing;
    /* Reuse the index register for the pair of swing parameters. */
    register u8 *pair asm("v0");
    Obj *held;
    s32 rotation;
    s32 a;
    s16 hit;

    switch (o->substate2) {
    case 0:
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        g_LinkedObj->hitFlag = 1;
        start = g_PlayerWork;
        *(s16 *)&o->workA = -0x420;
        *(u16 *)(start + 2) = 16;
        *(u16 *)(start + 14) = 0;
        o->moveSpeed = 2;
        start[8] = 0;
        g_PlayerWork[9] = 0;
        state = g_PlayerWork;
        held = g_LinkedObj;
        *(u16 *)(state + 12) = 0;
        *(u16 *)(state + 40) = 65535;
        *(u16 *)(state + 42) = 65535;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->rotX = 0;
        o->rotY = 0;
#ifndef VERSION_JP
        o->rot = 0;
#endif
        o->originX = held->xRef->h.i;
        o->originY = held->y.h.i;
        o->actionId = 0;
        if (o->dirFlags & 1) {
            o->rot = 256;
            o->workB -= 6;
        } else {
            o->rot = 0;
            o->workB += 6;
        }
        o->workC -= 16;
        Sound_Play2(4, 127);
        o->substate2++;
        /* fall through */
    case 1:
        swing = g_PlayerWork;
        o->workA += *(u16 *)(swing + 14);
        if (o->workA < 0x800)
            swing[8] = 1;
        if ((u32)(o->workA - 0x800) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0x7FF) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0xFFF) < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            swing = g_PlayerWork;
            if (*(s16 *)(swing + 14) > 0) {
                o->moveSpeed--;
                pair = &common_hudFieldPairsB[o->moveSpeed * 2];
                *(u16 *)(swing + 14) = pair[0];
                *(u16 *)(swing + 2) = pair[1];
            }
        }
        rotation = (s16)o->workA >> 4;
        *(u16 *)(g_PlayerWork + 46) = 65535;
        o->anim = g_PlayerClimbAnim;
        Anim_Step(o, 0);
        g_PlayerWork[1] = 24;
        hit = common_RecordTargetTestGrab(o);
        common_PlaceOnCircle(o, rotation);
        {
            u8 *status = g_PlayerWork;
            s32 speed = *(s16 *)(status + 14);
            s32 next;
            if (status[8])
                next = speed - *(s16 *)(status + 2);
            else
                next = speed + *(s16 *)(status + 2);
            *(s16 *)(status + 14) = next;
        }
        if (o->moveSpeed < 2)
            o->substate2++;
        if (o->hitFlag) {
            s32 a = 0x10;
            g_PlayerWork[9] = 0;
            o->actionId = 1;
            o->contactState = 0;
            o->moveSpeed = 0;
            o->velX = 0;
            o->velY = 0;
            o->originX = 0;
            o->originY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->timer = 10;
            o->rotX = 0;
            if (o->dirFlags & 1) {
                a = 0xF0;
            }
            o->rotY = a;
            o->rot = common_slopeRotTable[o->slopeAngle];
            {
                Fix32 *p = o->xRef;
                s32 x = p->h.i;
                p->h.i = (o->dirFlags & 1) ? x + 14 : x - 14;
            }
            g_LinkedObj->hitFlag = 0;
            if (hit) {
                o->substate = 2;
                o->substate2 = 3;
                o->substate3 = 0;
            } else {
                o->substate = 0;
                o->substate2 = 0;
                o->substate3 = 0;
            }
        }
        break;
    case 2:
        swing = g_PlayerWork;
        o->workA += *(u16 *)(swing + 14);
        if (o->workA < 0x800)
            swing[8] = 1;
        if ((u32)(o->workA - 0x800) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0x7FF) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0xFFF) < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            swing = g_PlayerWork;
            if (*(s16 *)(swing + 14) > 0) {
                o->moveSpeed--;
                pair = &common_hudFieldPairsB[o->moveSpeed * 2];
                *(u16 *)(swing + 14) = pair[0];
                *(u16 *)(swing + 2) = pair[1];
            } else {
                swing[9] = 1;
            }
        }
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 6;
        if (*(u16 *)(h + 0x2E) != 6) {
            *(u16 *)(h + 0x2C) = 6;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        a = (s16)o->workA >> 4;
        hit = common_RecordTargetTestGrab(o);
        common_PlaceOnCircle(o, a);
        {
            s32 ang;
            s32 phase = (u8)a;

            if (o->dirFlags & 1) {
                ang = (0x1BF - a) & 0xFF;
                o->xRef->h.i = Math_CosScale2(ang, g_PlayerWork[1]) + (o->workB + o->originX);
                o->y.h.i = Math_SinTableScale(ang, g_PlayerWork[1]) + (o->workC + o->originY);
                o->rotX = 0;
                o->rot = 0x100 - phase;
            } else {
                ang = (a + 0xC0) & 0xFF;
                o->xRef->h.i = Math_CosScale2(ang, g_PlayerWork[1]) + (o->workB + o->originX);
                o->y.h.i = Math_SinTableScale(ang, g_PlayerWork[1]) + (o->workC + o->originY);
                o->rotX = 0;
                o->rot = phase;
            }
        }
        {
            u8 *status = g_PlayerWork;
            s32 speed = *(s16 *)(status + 14);
            s32 next;
            if (status[8])
                next = speed - *(s16 *)(status + 2);
            else
                next = speed + *(s16 *)(status + 2);
            *(s16 *)(status + 14) = next;
        }
        if (!o->moveSpeed) {
            o->rot = 0;
            o->substate2++;
        }
        if (!g_PlayerWork[9])
            break;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            s32 a = 0x10;
            g_PlayerWork[9] = 0;
            o->actionId = 1;
            o->contactState = 0;
            o->moveSpeed = 0;
            o->velX = 0;
            o->velY = 0;
            o->originX = 0;
            o->originY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->timer = 10;
            o->rotX = 0;
            if (o->dirFlags & 1) {
                a = 0xF0;
            }
            o->rotY = a;
            o->rot = common_slopeRotTable[o->slopeAngle];
            {
                Fix32 *p = o->xRef;
                s32 x = p->h.i;
                p->h.i = (o->dirFlags & 1) ? x + 14 : x - 14;
            }
            g_LinkedObj->hitFlag = 0;
            if (hit) {
                o->substate = 2;
                o->substate2 = 3;
                o->substate3 = 0;
            } else {
                o->substate = 0;
                o->substate2 = 0;
                o->substate3 = 0;
            }
        }
        common_ReleaseHeldPickDirState(o);
        break;
    case 3:
        hit = common_RecordTargetTestGrab(o);
        o->xRef->h.i = Math_CosScale2(192, g_PlayerWork[1]) + (o->workB + o->originX);
        o->y.h.i = Math_SinTableScale(192, g_PlayerWork[1]) + (o->workC + o->originY);
        Anim_Tick(o);
        if (o->hitFlag) {
            s32 a = 0x10;
            g_PlayerWork[9] = 0;
            o->actionId = 1;
            o->contactState = 0;
            o->moveSpeed = 0;
            o->velX = 0;
            o->velY = 0;
            o->originX = 0;
            o->originY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->timer = 10;
            o->rotX = 0;
            if (o->dirFlags & 1) {
                a = 0xF0;
            }
            o->rotY = a;
            o->rot = common_slopeRotTable[o->slopeAngle];
            {
                Fix32 *p = o->xRef;
                s32 x = p->h.i;
                p->h.i = (o->dirFlags & 1) ? x + 14 : x - 14;
            }
            g_LinkedObj->hitFlag = 0;
            if (hit) {
                o->substate = 2;
                o->substate2 = 3;
                o->substate3 = 0;
            } else {
                o->substate = 0;
                o->substate2 = 0;
                o->substate3 = 0;
            }
        }
        common_ReleaseHeldPickDirState(o);
        break;
    }
    common_ResetMotionPickReleaseAnim(o);
}

/* Probably: play sound 0x1C, start animation g_PlayerJumpAnim, set 0x8C from index table, next sub-state. */
void common_StartAnimDB0NextSub(Obj *o) {
    Sound_Play2(0x1C, 0x7F);
    o->groundState = 0;
    o->throwAngle = 0;
    o->anim = g_PlayerJumpAnim;
    Anim_Step(o, 4);
    o->rotY = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->substate2++;
}

/* Rotate through a jump and switch to a fall if the landing timer expires. */
void common_PlayerJumpRotOrFall(Obj *o) {
    u8 *h;
    s32 mode;

    switch (o->substate2) {
    case 0:
        o->rot = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 9;
        if (*(u16 *)(h + 0x2E) != 9) {
            *(u16 *)(h + 0x2C) = 9;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        o->throwAngle = 0;
        o->workA = 0;
        *(u16 *)(g_PlayerWork + 2) = 0;
        o->moveSpeed = 0;
        mode = o->contactState;
        if (!mode || (mode >= 3 && mode != 11))
            o->xRef->h.i += (o->dirFlags & 1) ? 8 : -8;
        o->originX = o->xRef->h.i;
        o->originY = o->y.h.i;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        #ifdef VERSION_JP
        if (*(u16 *)o->anim == 135) {
#else
        if (*(u16 *)o->anim == 97) {
#endif
            o->velX2 = (o->dirFlags & 1) ? -448 : 448;
            o->velY2 = -768;
            o->rotY = 256;
            o->contactState = 0;
            o->substate2 = 2;
        } else {
            o->xRef->h.i = o->originX;
            o->y.h.i = o->originY + ((s16 *)o->anim)[2];
        }
        break;
    case 2:
        if (o->dirFlags & 1) {
            o->rotY += 16;
            if (o->rotY > 368)
                o->rotY = 368;
        } else {
            o->rotY -= 16;
            if (o->rotY < 176)
                o->rotY = 176;
        }
        o->rot = o->rotY & 255;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 128;
        if (o->velY2 > 0) {
            o->velX2 = (o->dirFlags & 1) ? -256 : 256;
            o->groundState = 2;
            o->contactState = 0;
            o->substate2 = 3;
        }
        break;
    case 3:
        if (o->dirFlags & 1) {
            o->rotY += 32;
            if (o->rotY > 352) {
                o->anim = g_PlayerJumpAnim;
                Anim_Step(o, 3);
                o->rotY = 256;
                o->timer = 12;
                o->substate2++;
            }
        } else {
            o->rotY -= 32;
            if (o->rotY < 160) {
                o->anim = g_PlayerJumpAnim;
                Anim_Step(o, 3);
                o->rotY = 256;
                o->timer = 12;
                o->substate2++;
            }
        }
        o->rot = o->rotY & 255;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 128;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->anim = g_PlayerJumpAnim;
            Anim_Step(o, 4);
            o->originX = 0;
            o->originY = 0;
            o->rotY = 0;
            o->rot = 0;
            o->throwAngle = 0;
            o->substate2 = 5;
        }
        break;
    case 4:
        if (o->dirFlags & 1) {
            o->rotY += 16;
            if (o->rotY > 304)
                o->rotY = 304;
        } else {
            o->rotY -= 16;
            if (o->rotY < 208)
                o->rotY = 208;
        }
        o->rot = o->rotY & 255;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 128;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->throwAngle = 0;
            o->anim = g_PlayerJumpAnim;
            Anim_Step(o, 4);
            o->rotY = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2++;
        } else if (--o->timer <= 0) {
            o->actionId = 1;
            o->timer = 10;
            o->rotX = 0;
            o->rotY = (o->dirFlags & 1) ? 240 : 16;
            o->rot = 0;
            o->substate = 2;
            o->substate2 = 3;
        }
        break;
    case 5:
        if (Anim_Tick(o)) {
            o->depth = -8;
            *(u16 *)(g_PlayerWork + 2) = 0;
            o->throwAngle = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->anim = g_PlayerIdleAnim;
            Anim_ReloadCountdown(o);
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

/* Probably: play sound 0x1C, start animation g_PlayerJumpAnim, set 0x8C from index table, sub-state 5. */
void common_StartAnimDB0Sub5Table(Obj *o) {
    Sound_Play2(0x1C, 0x7F);
    o->groundState = 0;
    o->throwAngle = 0;
    o->anim = g_PlayerJumpAnim;
    Anim_Step(o, 1);
    o->rotY = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->substate2 = 5;
}

/* Probably: start an attack state (sound 0x1C, anim g_PlayerJumpAnim, nudge x by 12 in facing direction). */
void common_StartAttackNudge12(Obj *o) {
    s32 x;
    Fix32 *p;
    Sound_Play2(0x1C, 0x7F);
    o->groundState = 0;
    o->throwAngle = 0;
    o->anim = g_PlayerJumpAnim;
    Anim_Step(o, 1);
    p = o->xRef;
    x = p->h.i;
    p->h.i = (o->dirFlags & 1) ? x - 0xC : x + 0xC;
    o->rotY = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->substate2++;
}

/* Rotate through a jump, then play the landing animation and reset movement. */
void common_PlayerJumpRotLanding(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->rot = 0;
        *(u16 *)(g_PlayerWork + 44) = 9;
        o->workA = 0;
        *(u16 *)(g_PlayerWork + 2) = 0;
        o->moveSpeed = 0;
        o->xRef->h.i += (o->dirFlags & 1) ? 8 : -8;
        o->originX = o->xRef->h.i;
        o->originY = o->y.h.i;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (*(u16 *)o->anim == 135) {
            o->velX2 = (o->dirFlags & 1) ? -512 : 512;
            o->velY2 = -768;
            o->rotY = 256;
            o->contactState = 0;
            o->substate2 = 2;
        } else {
            o->xRef->h.i = o->originX;
            o->y.h.i = o->originY + ((s16 *)o->anim)[2];
        }
        break;
    case 2:
        if (o->dirFlags & 1) {
            o->rotY += 16;
            if (o->rotY > 336)
                o->rotY = 336;
        } else {
            o->rotY -= 16;
            if (o->rotY < 176)
                o->rotY = 176;
        }
        o->rot = o->rotY & 255;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 128;
        if (o->velY2 > 0) {
            o->groundState = 2;
            o->contactState = 0;
            o->substate2 = 3;
        }
        break;
    case 3:
        if (o->dirFlags & 1) {
            o->rotY += 32;
            if (o->rotY > 352) {
                o->anim = g_PlayerJumpAnim;
                Anim_Step(o, 0);
                o->rotY = 256;
                o->substate2++;
            }
        } else {
            o->rotY -= 32;
            if (o->rotY < 160) {
                o->anim = g_PlayerJumpAnim;
                Anim_Step(o, 0);
                o->rotY = 256;
                o->substate2++;
            }
        }
        o->rot = o->rotY & 255;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 128;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->throwAngle = 0;
            o->anim = g_PlayerJumpAnim;
            Anim_Step(o, 1);
            o->rotY = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2 = 5;
        }
        break;
    case 4:
        if (o->dirFlags & 1) {
            o->rotY += 16;
            if (o->rotY > 288)
                o->rotY = 288;
        } else {
            o->rotY -= 16;
            if (o->rotY < 224)
                o->rotY = 224;
        }
        o->rot = o->rotY & 255;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 128;
        if (o->hitFlag) {
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->throwAngle = 0;
            o->anim = g_PlayerJumpAnim;
            Anim_Step(o, 1);
            o->xRef->h.i += (o->dirFlags & 1) ? -12 : 12;
            o->rotY = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2++;
        } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->throwAngle = 0;
            o->anim = g_PlayerJumpAnim;
            Anim_Step(o, 1);
            o->xRef->h.i += (o->dirFlags & 1) ? -12 : 12;
            o->rotY = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2++;
        }
        break;
    case 5:
        if (Anim_Tick(o)) {
            o->depth = -8;
            *(u16 *)(g_PlayerWork + 2) = 0;
            o->contactState = 0;
            o->throwAngle = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->dirFlags = 0;
            o->timer = 70;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->xRef->h.i += (o->dirFlags & 1) ? 10 : -10;
            o->anim = g_PlayerIdleAnim;
            Anim_ReloadCountdown(o);
            o->state = 5;
            o->substate = 1;
            o->substate2 = 0;
        }
        break;
    }
}

extern u8 g_SharedObjAnimB[];

/* Probably: play sound 0x1C, start animation g_SharedObjAnimB, set 0x8C from index table, next sub-state. */
void common_StartAnimE00NextSub(Obj *o) {
    if (o->substate != 0x49) {
        o->slopeState = 1;
    }
    o->actionId = 0;
    Sound_Play2(0x1C, 0x7F);
    o->depth = -8;
    o->anim = g_SharedObjAnimB;
    Anim_Step(o, 4);
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->substate2++;
}

/* Update the vertical launch, handle contact and reset after the landing animation. */
void common_PlayerVerticalLaunch(Obj *o) {
    u8 *h, *flag;

    switch (o->substate2) {
    case 0:
#ifndef VERSION_JP
        o->pad9F[1] = 0;
#endif
        o->active = 4;
        o->contactState = 0;
        o->rot = 0;
        o->workA = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 31;
        if (*(u16 *)(h + 0x2E) != 31) {
            *(u16 *)(h + 0x2C) = 31;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        *(u16 *)(g_PlayerWork + 2) = 0;
        o->velY2 = -0x340;
        o->moveSpeed = 0;
        o->velX2 = 0;
        if (o->substate == 0x49)
            o->velY2 = -0x580;
        OBJ_SAVED_POS_Z(o) = o->xRef2->h.i;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        o->y.w += o->velY2 * 256;
        if (o->substate == 0x49)
            o->velY2 += 64;
        else
            o->velY2 += 32;
        if (o->substate != 0x49 && Coll_ClampOrProbeCeiling(o)) {
            o->active = 3;
            o->actionId = 1;
            o->groundState = 2;
            o->velY2 = 0;
            o->velY = 0;
            o->substate2 = 2;
            if (o->substate == 0x49) {
                o->slopeState = 0;
                o->depth = -8;
                if (OBJ_INVULN_TIMER(o))
                    o->active = 3;
                else
                    o->active = 1;
                o->substate = 2;
                o->substate2 = 3;
            }
        }
        if (o->velY2 > 0) {
            o->active = 3;
            o->actionId = 1;
            o->groundState = 2;
            o->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(o);
        o->y.w += o->velY2 * 256;
        o->velY2 += 32;
        if (o->actionId == 2) {
            if (!OBJ_INVULN_TIMER(o))
                o->active = 1;
            else
                o->active = 3;
            flag = &g_EventLocked;
            if (*flag)
                *flag = 0;
            if (g_InputLocked)
                g_InputLocked = 0;
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            o->depth = -8;
            g_PlayerWork[8] = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->actionFlag = 0;
            *(u16 *)(g_PlayerWork + 2) = 0;
            o->contactState = 0;
            o->slopeState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->throwAngle = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
        if (o->hitFlag == 1 || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            if (o->substate != 0x49)
                o->slopeState = 1;
            o->actionId = 0;
            Sound_Play2(28, 127);
            o->depth = -8;
            o->anim = g_SharedObjAnimB;
            Anim_Step(o, 4);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2++;
        } else if (o->substate == 0x49 && o->velY2 > 512) {
#ifndef VERSION_JP
            o->throwAngle = 0;
#endif
            o->slopeState = 0;
            o->depth = -8;
            if (OBJ_INVULN_TIMER(o))
                o->active = 3;
            else
                o->active = 1;
            o->substate = 2;
            o->substate2 = 3;
        }
        break;
    case 3:
        if (Anim_Tick(o)) {
            flag = &g_EventLocked;
            if (*flag)
                *flag = 0;
            if (g_InputLocked)
                g_InputLocked = 0;
            o->depth = -8;
            if (OBJ_INVULN_TIMER(o))
                o->active = 3;
            else
                o->active = 1;
            o->actionId = 0;
            *(u16 *)(g_PlayerWork + 2) = 0;
            o->contactState = 0;
            o->throwAngle = 0;
            o->slopeState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

/* Position the actor around the held object and advance the rotation angle. */
void common_OrbitHeldObjAdvanceAngle(Obj *obj, s32 unused, s32 rotation) {
    /* Save the angle across the trig calls and keep each base separate from its offset. */
    register Obj *o asm("s1") = obj;
    register s32 angle asm("s2");
    register Obj *held asm("a0") = g_LinkedObj;
    register s16 phase asm("s0");
    register s16 result asm("v0");
    register u8 *h asm("v1");
    register s32 current asm("a0");

    angle = rotation;
    o->originX = held->xRef->h.i + o->workB;
    {
        register s32 y asm("v0") = held->y.h.i;
        register s32 dy asm("a0") = (s16)o->workC;
        register u32 flags asm("v1") = o->dirFlags;
        o->originY = y + dy;
        if (flags & 1) {
            phase = (447 - angle) & 255;
            o->xRef->h.i = Math_CosScale2(phase, g_PlayerWork[1]) + o->originX;
            phase = Math_SinTableScale(phase, g_PlayerWork[1]);
            result = Math_SinTableScale(((g_LinkedObj->rot >> 4) + 112) & 255, g_LinkedObj->boxHalfW);
            {
                register u32 turn asm("a0") = (u8)angle;
                register s32 base asm("a1") = o->originY;
                phase += base;
                o->rotX = 0;
                o->rot = 256 - turn;
            }
        } else {
            phase = (angle + 192) & 255;
            o->xRef->h.i = Math_CosScale2(phase, g_PlayerWork[1]) + o->originX;
            phase = Math_SinTableScale(phase, g_PlayerWork[1]);
            result = Math_SinTableScale(((g_LinkedObj->rot >> 4) + 16) & 255, g_LinkedObj->boxHalfW);
            {
                register u32 turn asm("v1") = (u8)angle;
                register s32 base asm("a0") = o->originY;
                phase += base;
                o->rotX = 0;
                o->rot = turn;
            }
        }
    }
    /* Finish the Y store before reading the next angle and its signed step. */
    do {
        o->y.h.i = result + phase;
    } while (0);
    h = g_PlayerWork;
    current = *(s16 *)(h + 14);
    {
        register s32 next asm("v0");
        register s32 step asm("v0");
        if (h[8]) {
            step = *(s16 *)(h + 2);
            next = current - step;
        } else {
            step = *(s16 *)(h + 2);
            next = current + step;
        }
        *(s16 *)(h + 14) = next;
    }
}


/* Swing with the moving object and handle release or a drop. */
void common_PlayerSwingHeldObj(Obj *o) {
    /* The original leaves phase uninitialized. common_OrbitHeldObjAdvanceAngle ignores this argument.
       Keep the incoming low half of s2 and prepare the call before updating the HUD. */
    register s16 phase asm("s2");
    u8 *h;
    u8 *start;
    u8 *state;
    u8 *swing;
    /* Reuse the table index register for the selected pair. */
    register u8 *pair asm("v0");
    /* Keep the vertical offset in the trig return register. */
    register s16 heightOffset asm("v0");
    Obj *held;
    Obj *target;
    s32 rotation;
    register Obj *actor asm("a0");
    register s32 arg asm("a1");
    register s32 tilt asm("a2");
    volatile u16 *pad;
    volatile u16 *release;

    switch (o->substate2) {
    case 0:
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        g_LinkedObj->hitFlag = 1;
        start = g_PlayerWork;
        *(s16 *)&o->workA = -0x420;
        *(u16 *)(start + 2) = 16;
        *(u16 *)(start + 14) = 0;
        o->moveSpeed = 2;
        start[8] = 0;
        g_PlayerWork[9] = 0;
        state = g_PlayerWork;
        held = g_LinkedObj;
        *(u16 *)(state + 12) = 0;
        *(u16 *)(state + 40) = 65535;
        *(u16 *)(state + 42) = 65535;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        o->originX = held->xRef->h.i + o->workB;
        o->originY = held->y.h.i + (s16)o->workC;
        Sound_Play2(4, 127);
        o->throwAngle = 1;
        o->substate2++;
        /* fall through */
    case 1:
        swing = g_PlayerWork;
        o->workA += *(u16 *)(swing + 14);
        if (o->workA < 0x800)
            swing[8] = 1;
        if ((u32)(o->workA - 0x800) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0x7FF) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0xFFF) < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            swing = g_PlayerWork;
            if (*(s16 *)(swing + 14) > 0) {
                o->moveSpeed--;
                pair = &common_hudFieldPairsB[o->moveSpeed * 2];
                *(u16 *)(swing + 14) = pair[0];
                *(u16 *)(swing + 2) = pair[1];
            }
        }
        actor = o;
        arg = 0;
        rotation = (s16)o->workA >> 4;
        *(u16 *)(g_PlayerWork + 46) = 65535;
        o->anim = g_PlayerClimbAnim;
        Anim_Step(actor, arg);
        actor = o;
        arg = phase;
        tilt = rotation;
        g_PlayerWork[1] = 16;
        common_OrbitHeldObjAdvanceAngle(actor, arg, tilt);
        if (o->moveSpeed < 2)
            o->substate2++;
        break;
    case 2:
        swing = g_PlayerWork;
        o->workA += *(u16 *)(swing + 14);
        if (o->workA < 0x800)
            swing[8] = 1;
        if ((u32)(o->workA - 0x800) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0x7FF) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0xFFF) < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            swing = g_PlayerWork;
            if (*(s16 *)(swing + 14) > 0) {
                o->moveSpeed--;
                pair = &common_hudFieldPairsB[o->moveSpeed * 2];
                *(u16 *)(swing + 14) = pair[0];
                *(u16 *)(swing + 2) = pair[1];
            } else {
                swing[9] = 1;
            }
        }
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 7;
        if (*(u16 *)(h + 0x2E) != 7) {
            *(u16 *)(h + 0x2C) = 7;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        tilt = (s16)o->workA >> 4;
        common_OrbitHeldObjAdvanceAngle(o, ((u32)tilt >> 2) & 63, tilt);
        if (!o->moveSpeed) {
            o->rot = 0;
            o->substate2++;
        }
        if (!g_PlayerWork[9])
            break;
        release = g_PadHeld;
        if (*release & sp_BtnJump) {
            g_PlayerWork[9] = 0;
            o->substate = 11;
            o->substate2 = 0;
            o->throwAngle = 0;
            g_LinkedObj->hitFlag = 0;
        }
        if (*release & JP_PAD(16)) {
            g_PlayerWork[9] = 0;
            o->substate = 11;
            o->substate2 = 0;
            o->throwAngle = 0;
            g_LinkedObj->hitFlag = 0;
        }
        if (*release & JP_PAD(64)) {
            g_PlayerWork[9] = 0;
            o->actionId = 1;
            o->contactState = 0;
            o->moveSpeed = 0;
            o->velX = 0;
            o->velY = 0;
            o->originX = 0;
            o->originY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->timer = 10;
            o->rotX = 0;
            o->rotY = (o->dirFlags & 1) ? 240 : 16;
            o->rot = 0;
            o->xRef->h.i += (o->dirFlags & 1) ? 10 : -10;
            o->substate = 2;
            o->substate2 = 3;
            o->throwAngle = 0;
            o->y.h.i += 4;
            g_LinkedObj->hitFlag = 0;
        }
        break;
    case 3:
        target = g_LinkedObj;
        o->originX = target->xRef->h.i + o->workB;
        o->originY = target->y.h.i + (s16)o->workC;
        o->xRef->h.i = o->originX;
        if (o->dirFlags & 1)
            heightOffset = Math_SinTableScale(((target->rot >> 4) + 112) & 255, target->boxHalfW);
        else
            heightOffset = Math_SinTableScale(((target->rot >> 4) + 16) & 255, target->boxHalfW);
        /* Finish positioning before setting up the animation call. */
        do {
            o->y.h.i = heightOffset + o->originY + 16;
        } while (0);
        Anim_Tick(o);
        pad = g_PadHeld;
        if (*pad & sp_BtnJump) {
            g_PlayerWork[9] = 0;
            o->substate = 11;
            o->substate2 = 0;
            o->throwAngle = 0;
            g_LinkedObj->hitFlag = 0;
        }
        if (*pad & JP_PAD(16)) {
            g_PlayerWork[9] = 0;
            o->substate = 11;
            o->substate2 = 0;
            o->throwAngle = 0;
            g_LinkedObj->hitFlag = 0;
        }
        if (*pad & JP_PAD(64)) {
            g_PlayerWork[9] = 0;
            o->actionId = 1;
            o->contactState = 0;
            o->moveSpeed = 0;
            o->velX = 0;
            o->velY = 0;
            o->originX = 0;
            o->originY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->timer = 10;
            o->rotX = 0;
            o->y.h.i += 8;
            o->rotY = (o->dirFlags & 1) ? 240 : 16;
            o->rot = 0;
            o->substate = 2;
            o->substate2 = 3;
            o->throwAngle = 0;
            g_LinkedObj->hitFlag = 0;
        }
        break;
    }
}

/* Position the object around its origin and advance the signed rotation. */
void common_OrbitOriginSignedRotB(Obj *o, s32 phase, s32 angle) {
    s32 ang;
    u8 *h;
    s32 rotation, next;

    if (o->dirFlags & 1) {
        ang = (0x1BF - angle) & 255;
        o->xRef->h.i = Math_CosScale2(ang, g_PlayerWork[1]) + o->originX;
        o->y.h.i = Math_SinTableScale(ang, g_PlayerWork[1]) + o->originY;
        o->rotX = 0;
        o->rot = 256 - (u8)angle;
    } else {
        ang = (angle + 192) & 255;
        o->xRef->h.i = Math_CosScale2(ang, g_PlayerWork[1]) + o->originX;
        o->y.h.i = Math_SinTableScale(ang, g_PlayerWork[1]) + o->originY;
        o->rotX = 0;
        o->rot = (u8)angle;
    }
    h = g_PlayerWork;
    rotation = *(s16 *)(h + 14);
    if (h[8]) {
        next = rotation - *(s16 *)(h + 2);
    } else {
        next = rotation + *(s16 *)(h + 2);
    }
    *(s16 *)(h + 14) = next;
}

s16 Coll_ProbeFloor(u8 *, s16, s16);

/* Choose the landing animation or continue moving down and forward. */
void common_PlayerDescentOrLandAnim(Obj *o) {
    u8 *h;

    if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
        if (o->groundAttr & 8) {
            g_PlayerWork[8] = o->dirFlags & 1;
            o->substate = 27;
            o->substate2 = 0;
            if ((o->groundAttr & 1) != o->dirFlags) {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 8;
                if (*(u16 *)(h + 0x2E) != 8) {
                    *(u16 *)(h + 0x2C) = 8;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                Anim_Step(o, 2);
            } else {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 17;
                if (*(u16 *)(h + 0x2E) != 17) {
                    *(u16 *)(h + 0x2C) = 17;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            }
        } else {
            o->interactFlag = 0;
            o->throwAngle = 0;
            o->contactState = 0;
            *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
            *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
            *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate = 0;
            o->substate2 = 0;
        }
    } else {
        g_PlayerWork[9] = 0;
        o->y.h.i += 9;
        o->xRef->h.i += (o->dirFlags & 1) ? -2 : 2;
        Coll_ProbeFloor((u8 *)o, o->xRef->h.i, o->y.h.i);
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 10;
        if (*(u16 *)(h + 0x2E) != 10) {
            *(u16 *)(h + 0x2C) = 10;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        o->substate = 13;
        o->substate2 = 0;
    }
}

/* Swing about the saved position, then check the directional release inputs. */
void common_PlayerSwingSavedPos(Obj *o) {
    /* The original leaves phase uninitialized. common_OrbitOriginSignedRotB ignores this argument.
       Keep the incoming low half of s1 and prepare the call before updating the HUD. */
    register s16 phase asm("s1");
    u8 *h;
    u8 *start;
    u8 *state;
    u8 *swing;
    /* Reuse the table index register for the selected pair. */
    register u8 *pair asm("v0");
    s32 angle;
    register Obj *actor asm("a0");
    register s32 arg asm("a1");
    register s32 tilt asm("a2");
    volatile u16 *pad;

    switch (o->substate2) {
    case 0:
        start = g_PlayerWork;
        *(s16 *)&o->workA = -0x420;
        *(u16 *)(start + 2) = 16;
        *(u16 *)(start + 14) = 0;
        o->moveSpeed = 2;
        start[8] = 0;
        g_PlayerWork[9] = 0;
        state = g_PlayerWork;
        *(u16 *)(state + 12) = 0;
        *(u16 *)(state + 40) = 65535;
        *(u16 *)(state + 42) = 65535;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        o->anim = g_PlayerClimbAnim;
        Anim_Step(o, 0);
        o->originX = o->xRef->h.i;
        o->originY = o->y.h.i - 4;
        Sound_Play2(4, 127);
        o->substate2++;
        /* fall through */
    case 1:
        swing = g_PlayerWork;
        o->workA += *(u16 *)(swing + 14);
        if (o->workA < 0x800)
            swing[8] = 1;
        if ((u32)(o->workA - 0x800) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0x7FF) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0xFFF) < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            swing = g_PlayerWork;
            if (*(s16 *)(swing + 14) > 0) {
                o->moveSpeed--;
                pair = &common_hudFieldPairsA[o->moveSpeed * 2];
                *(u16 *)(swing + 14) = pair[0];
                *(u16 *)(swing + 2) = pair[1];
            }
        }
        actor = o;
        arg = phase;
        tilt = (s16)o->workA >> 4;
        *(u16 *)(g_PlayerWork + 46) = 65535;
        g_PlayerWork[1] = 18;
        common_OrbitOriginSignedRotB(actor, arg, tilt);
        if (o->moveSpeed < 2)
            o->substate2++;
        break;
    case 2:
        swing = g_PlayerWork;
        o->workA += *(u16 *)(swing + 14);
        if (o->workA < 0x800)
            swing[8] = 1;
        if ((u32)(o->workA - 0x800) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0x7FF) < 0x800)
            g_PlayerWork[8] = 0;
        if ((u16)(o->workA + 0xFFF) < 0x800)
            g_PlayerWork[8] = 1;
        if ((s16)o->workA == 0) {
            swing = g_PlayerWork;
            if (*(s16 *)(swing + 14) > 0) {
                o->moveSpeed--;
                pair = &common_hudFieldPairsA[o->moveSpeed * 2];
                *(u16 *)(swing + 14) = pair[0];
                *(u16 *)(swing + 2) = pair[1];
            } else {
                swing[9] = 1;
            }
        }
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 7;
        if (*(u16 *)(h + 0x2E) != 7) {
            *(u16 *)(h + 0x2C) = 7;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        angle = (s16)o->workA >> 4;
        common_OrbitOriginSignedRotB(o, ((u32)angle >> 2) & 63, angle);
        if (!o->moveSpeed) {
            o->rot = 0;
            o->xRef->h.i = o->animIndex + ((o->dirFlags & 1) ? -4 : 4);
            o->y.h.i = o->animStartFrame + 12;
            o->substate2++;
        } else if (g_PlayerWork[9]) {
            common_OrbitOriginSignedRotB(o, 0, 0);
            pad = g_PadHeld;
            if (*pad & sp_BtnJump) {
                g_PlayerWork[9] = 0;
                o->substate = 11;
                o->substate2 = 0;
            }
            if (*pad & JP_PAD(16)) {
                g_PlayerWork[9] = 0;
                o->xRef->h.i += (o->dirFlags & 1) ? -4 : 4;
                Coll_ProbeFloor((u8 *)o, o->xRef->h.i + ((o->dirFlags & 1) ? -8 : 8), o->y.h.i - 16);
                o->substate = 11;
                o->substate2 = 0;
            }
            if (g_PadHeld[0] & JP_PAD(64)) {
                o->xRef->h.i += (o->dirFlags & 1) ? -4 : 4;
                Coll_ProbeFloor((u8 *)o, o->xRef->h.i + ((o->dirFlags & 1) ? -8 : 8), o->y.h.i - 16);
                common_PlayerDescentOrLandAnim(o);
            }
        }
        break;
    case 3:
        Anim_Tick(o);
        pad = g_PadHeld;
        if (*pad & sp_BtnJump) {
            g_PlayerWork[9] = 0;
            o->substate = 11;
            o->substate2 = 0;
        }
        if (*pad & JP_PAD(16)) {
            g_PlayerWork[9] = 0;
            o->substate = 11;
            o->substate2 = 0;
        }
        if (*pad & JP_PAD(64)) {
            g_PlayerWork[9] = 0;
            o->y.h.i += 9;
            Coll_ProbeFloor((u8 *)o, o->xRef->h.i, o->y.h.i);
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 10;
            if (*(u16 *)(h + 0x2E) != 10) {
                *(u16 *)(h + 0x2C) = 10;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->substate = 13;
            o->substate2 = 0;
        }
        break;
    }
    common_ResetMotionPickReleaseAnim(o);
}

/* Reset motion and switch animations or drop forward in response to input. */
void common_PlayerResetOrDropForward(Obj *o) {
    u8 *h;
    u8 *state;
    u8 *next;

    switch (o->substate2) {
    case 0:
        o->workA = 0;
        state = g_PlayerWork;
        state[8] = 0;
        /* Reload the pointer after the byte store, before clearing both halfwords. */
        next = g_PlayerWork;
        *(u16 *)(state + 14) = 0;
        *(u16 *)(state + 2) = 0;
        next[9] = 0;
        *(u16 *)(g_PlayerWork + 12) = 0;
        *(u16 *)(g_PlayerWork + 40) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 42) = 0xFFFF;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        /* Preserve the original X read and write with a zero offset. */
        o->xRef->h.i += 0;
        o->y.h.i += 4;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 7;
        if (*(u16 *)(h + 0x2E) != 7) {
            *(u16 *)(h + 0x2C) = 7;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Sound_Play2(4, 127);
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (*(s32 *)&g_Stage == 0x30000)
            break;
        if (sp_PadPressed & sp_BtnJump) {
            g_PlayerWork[9] = 0;
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 9;
            if (*(u16 *)(h + 0x2E) != 9) {
                *(u16 *)(h + 0x2C) = 9;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->state = 1;
            o->substate = 11;
            o->substate2 = 0;
        }
        if (sp_PadPressed & JP_PAD(16)) {
            g_PlayerWork[9] = 0;
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 9;
            if (*(u16 *)(h + 0x2E) != 9) {
                *(u16 *)(h + 0x2C) = 9;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->state = 1;
            o->substate = 11;
            o->substate2 = 0;
        }
        if (sp_PadPressed & JP_PAD(64)) {
            g_PlayerWork[9] = 0;
            o->y.h.i += 9;
            o->xRef->h.i += (o->dirFlags & 1) ? -4 : 4;
            Coll_ProbeFloor((u8 *)o, o->xRef->h.i, o->y.h.i);
            o->substate = 13;
            o->substate2 = 0;
        }
        break;
    }
    common_ResetMotionPickReleaseAnim(o);
}

void common_SelectStageRecoveryPoint(Obj *, s32);

/* Spin during the fall, then turn back to the target angle while recovering. */
void common_PlayerSpinFallRecover(Obj *o) {
    u8 *h;
    s32 angle;
    /* Keep the signed and unsigned tests separate. Store each turn in its
       branch so GCC retains the angle adjustment in all three states. */
    register u32 diff asm("v0");
    s32 distance;
    register u32 delta asm("a1");

    switch (o->substate3) {
    case 0:
        o->timer = 20;
        o->velX2 = 0;
        o->velY2 = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 16;
        if (*(u16 *)(h + 0x2E) != 16) {
            *(u16 *)(h + 0x2C) = 16;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        o->substate3++;
        common_SelectStageRecoveryPoint(o, 0);
        /* fall through */
    case 1:
        if (o->timer)
            o->timer--;
        Anim_Tick(o);
        o->rot = (o->rot + ((o->dirFlags & 1) ? -16 : 16)) & 255;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 2048;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->ceilingHitSide) {
            o->rot = 0;
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 47;
            if (*(u16 *)(h + 0x2E) != 47) {
                *(u16 *)(h + 0x2C) = 47;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->timer = 30;
            o->substate3++;
            break;
        }
        if (o->hitFlag) {
            o->velY2 = 0;
            if (o->timer <= 0) {
                o->rot = 0;
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 47;
                if (*(u16 *)(h + 0x2E) != 47) {
                    *(u16 *)(h + 0x2C) = 47;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                o->timer = 30;
                o->substate3++;
                break;
            }
        }
        if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->hitFlag = 0;
            o->velY2 = 0;
            if (o->timer <= 0) {
                o->rot = 0;
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 47;
                if (*(u16 *)(h + 0x2E) != 47) {
                    *(u16 *)(h + 0x2C) = 47;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
                o->timer = 30;
                o->substate3++;
            }
            common_SelectStageRecoveryPoint(o, 0);
        }
        break;
    case 2:
        Anim_Tick(o);
        o->y.w += o->velY2 * 256;
        o->velY2 += 2048;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->timer && --o->timer <= 0)
            o->substate3++;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->velY2 = 0;
            common_SelectStageRecoveryPoint(o, 0);
        }
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (!distance)
            return;
        diff = delta < 128;
        if (diff) {
            if ((diff = distance < 4) == 0)
                o->rot = diff = angle + 4;
            else if ((diff = distance < 2))
                o->rot = diff = angle + 1;
            else
                o->rot = diff = angle + 2;
        } else {
            if (distance < 253)
                o->rot = diff = angle - 4;
            else if ((diff = distance < 255))
                o->rot = diff = angle - 2;
            else
                o->rot = diff = angle - 1;
        }
        o->rot = *(u8 *)&o->rot;
        break;
    case 3:
        o->hitFlag = 0;
        o->actionId = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 48;
        if (*(u16 *)(h + 0x2E) != 48) {
            *(u16 *)(h + 0x2C) = 48;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        {
            diff = o->substate3;
            o->substate3 = diff + 1;
            distance = o->slopeAngle;
            angle = o->rot;
            diff = (u8)(common_slopeRotTable[distance] - angle);
        }
        do { distance = diff; } while (0);
        delta = diff;
        if (!distance)
            return;
        diff = delta < 128;
        if (diff) {
            if ((diff = distance < 4) == 0)
                o->rot = diff = angle + 4;
            else if ((diff = distance < 2))
                o->rot = diff = angle + 1;
            else
                o->rot = diff = angle + 2;
        } else {
            if (distance < 253)
                o->rot = diff = angle - 4;
            else if ((diff = distance < 255))
                o->rot = diff = angle - 2;
            else
                o->rot = diff = angle - 1;
        }
        o->rot = *(u8 *)&o->rot;
        break;
    case 4:
        o->y.w += o->velY2 * 256;
        o->velY2 += 2048;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->velY2 = 0;
            common_SelectStageRecoveryPoint(o, 0);
        }
        if (Anim_Tick(o)) {
            g_PlayerWork[8] = 0;
            o->active = 1;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
            o->substate3 = 0;
        }
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (!distance)
            return;
        diff = delta < 128;
        if (diff) {
            if ((diff = distance < 4) == 0)
                o->rot = diff = angle + 4;
            else if ((diff = distance < 2))
                o->rot = diff = angle + 1;
            else
                o->rot = diff = angle + 2;
        } else {
            if (distance < 253)
                o->rot = diff = angle - 4;
            else if ((diff = distance < 255))
                o->rot = diff = angle - 2;
            else
                o->rot = diff = angle - 1;
        }
        o->rot = *(u8 *)&o->rot;
        break;
    }
}

/* Probably: count direction presses within a time limit and interrupt the action on damage. */
void common_PlayerCountStruggleInput(Obj *o) {
    u8 *h;
    /* Load health before fetching the animation table. */
    register u16 health asm("v0");

    switch (o->substate2) {
    case 0:
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->hitFlag = 0;
        o->pad9F[0] = 0;
        o->dirFlags &= 1;
        if (o->contactState) {
            if (o->contactState == 4 || o->contactState == 7)
                g_LinkedObj->active = 1;
            if (g_LinkedObj->type == 33)
                g_LinkedObj->eventFlag = 0;
            else
                g_LinkedObj->scriptControl = 0;
        }
        o->contactState = 0;
        o->groundAttr = 0;
        o->throwAngle = 0;
        o->interactFlag = 0;
        o->wallFlags = 0;
        o->rot = 0;
        o->slopeAngle = 0;
        g_PlayerWork[8] = 0;
        g_PlayerWork[9] = 0;
        g_PlayerWork[10] = 0;
        o->velY = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 30;
        if (*(u16 *)(h + 0x2E) != 30) {
            *(u16 *)(h + 0x2C) = 30;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        g_PlayerWork[10] = 0;
        g_PlayerWork[9] = 255;
        o->substate3 = 0;
        o->substate2++;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        /* fall through */
    case 1:
        o->slopeAngle = 0;
        o->workA = 0;
        Anim_Tick(o);
        if (--g_PlayerWork[9]) {
            u16 pressed = sp_PadPressed;
            if (pressed) {
                if (pressed & JP_PAD(128))
                    o->dirFlags = 1;
                if (sp_PadPressed & JP_PAD(32))
                    o->dirFlags = 0;
                if (sp_PadPressed & JP_PAD(240))
                    g_PlayerWork[10]++;
                if (g_PlayerWork[10] > 10) {
                    o->groundState = 2;
                    Sound_Play(2, 4);
                    g_PlayerWork[10] = 0;
                    g_PlayerWork[9] = 0;
                    o->substate2 = 3;
                    o->timer = 0;
                    o->substate3 = 1;
                }
            }
        } else {
            g_PlayerWork[10] = 0;
            g_PlayerWork[9] = 255;
            o->timer = 0;
        }
        if (o->health != o->displayHealth) {
            /* Publish the change before rechecking health. */
            do {
                g_HudHealth = o->health;
            } while (0);
            if (o->health <= 0) {
                o->state = 2;
                o->substate = 3;
                o->substate2 = 0;
            } else {
                o->substate2 = 2;
            }
            health = o->health;
            o->displayHealth = health;
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 16;
            if (*(u16 *)(h + 0x2E) != 16) {
                *(u16 *)(h + 0x2C) = 16;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            g_PlayerWork[10] = 0;
            g_PlayerWork[9] = 255;
            Sound_Play(35, 36);
#ifndef VERSION_JP
            Pad_StartVibration(0, 129, 129, 60);
#endif
            o->timer = 60;
        }
        break;
    case 2:
        Anim_Tick(o);
        if (!--o->timer) {
            u8 *idle = g_PlayerWork;
            *(u16 *)(idle + 0x2C) = 0;
            if (*(u16 *)(idle + 0x2E) != 0) {
                *(u16 *)(idle + 0x2C) = 0;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            g_PlayerWork[10] = 0;
            g_PlayerWork[9] = 0;
            o->substate2 = 1;
        }
        break;
    case 3:
        Anim_Tick(o);
        break;
    }
}

/* Reset movement on input or contact and test overhead clearance at three heights. */
void common_PlayerResetCheckOverhead(Obj *o) {
    u8 *h;
    s16 hits;
    s32 up;

    if (sp_PadPressed & (sp_BtnJump | sp_BtnCancel)) {
        g_PlayerAttachObj = 0;
        o->auxFlag = 1;
        o->interactFlag = 0;
        o->actionId = 0;
        o->hitFlag = 0;
        o->groundState = 0;
        o->wallFlags = 0;
        o->padC8[0] = 0;
        o->eventFlag = 0;
        o->velX = 0;
        o->velY = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->rotX = 0;
        o->rotY = 0;
        g_PlayerWork[8] = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 32) = 0;
        *(u16 *)(h + 34) = 0;
        up = 0;
        if ((s16)o->animSelect <= 40)
            up = (g_PadHeld[0] & JP_PAD(16)) != 0;
        if ((s16)up) {
            o->xRef->h.i = o->originX;
            o->y.h.i = o->originY + 20;
            hits = 0;
            if (Coll_ProbeSideB((u8 *)o, o->xRef->h.i, o->y.h.i - 64))
                hits++;
            if (Coll_ProbeSideB((u8 *)o, o->xRef->h.i, o->y.h.i - 80))
                hits++;
            if (Coll_ProbeSideB((u8 *)o, o->xRef->h.i, o->y.h.i - 96))
                hits++;
            if (!hits) {
                o->depth = -20;
                o->throwAngle = 1;
                o->substate = 73;
            } else {
                o->substate = 2;
            }
        } else {
            o->substate = 55;
        }
        o->substate2 = 0;
    } else if (o->hitFlag == 1) {
        /* Preserve the table index separately from the activity flag. */
        register s32 index asm("v1");
        h = g_PlayerWork;
        *(u16 *)(h + 32) = 0;
        *(u16 *)(h + 34) = 0;
        h[8] = 0;
        g_PlayerAttachObj = 0;
        Sound_Play2(28, 127);
        index = o->slopeAngle;
        o->auxFlag = 1;
        o->groundState = 0;
        o->actionId = 0;
        o->wallFlags = 0;
        o->padC8[0] = 0;
        o->rot = common_slopeRotTable[index];
        o->substate = 0;
        o->substate2 = 0;
    } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
        h = g_PlayerWork;
        *(u16 *)(h + 32) = 0;
        *(u16 *)(h + 34) = 0;
        h[8] = 0;
        g_PlayerAttachObj = 0;
        Sound_Play2(28, 127);
        o->auxFlag = 1;
        o->groundState = 0;
        o->actionId = 0;
        o->wallFlags = 0;
        o->padC8[0] = 0;
        o->rot = common_slopeRotTable[o->slopeAngle];
        o->substate = 1;
        o->substate2 = 0;
    }
}

/* Set 0x84 from 0x7A, mirrored (0x100 - x) when facing bit is set. */
void common_SetMirroredAngle84(Obj *o) {
    if (o->dirFlags & 1) {
        o->rotX = 0x100 - o->limitY;
    } else {
        o->rotX = o->limitY;
    }
}

/* Accelerate the vertical adjustment with held input and limit the setting to 40 through 120. */
void common_AccelVerticalLimit40_120(Obj *o) {
    u8 *h;
    s32 value;

    if (!(g_PadHeld[0] & JP_PAD(16)))
        *(u16 *)(g_PlayerWork + 32) = 0;
    if (!(g_PadHeld[0] & JP_PAD(64)))
        *(u16 *)(g_PlayerWork + 34) = 0;
    if (!g_PlayerWork[10]) {
        if ((g_PadHeld[0] & JP_PAD(16)) && !Coll_ClampOrProbeCeiling(o)) {
            h = g_PlayerWork;
            o->originZ -= *(u16 *)(h + 32) << 8;
            *(u16 *)(h + 32) += 8;
            if (*(u16 *)(h + 32) > 512)
                *(u16 *)(h + 32) = 512;
            if (o->originZ < (40 << 16))
                o->originZ = 40 << 16;
        }
        if (g_PadHeld[0] & JP_PAD(64)) {
            h = g_PlayerWork;
            o->originZ += *(u16 *)(h + 34) << 8;
            *(u16 *)(h + 34) += 8;
            if (*(u16 *)(h + 34) > 512)
                *(u16 *)(h + 34) = 512;
            if (o->originZ > (120 << 16))
                o->originZ = 120 << 16;
        }
    }
    value = *((s16 *)&o->originZ + 1);
    o->animSelect = value;
    if (value < 40)
        o->animSelect = 40;
    if (*(s16 *)&o->animSelect > 120)
        o->animSelect = 120;
}

/* Probably: classify the player's current hold/charge level (0xB2 mode, 0xB4 amount) into 0/2/3, or 4 when HUD byte 0xA is set. */
s32 common_ClassifyChargeLevel(void) {
    s32 r = 0;
    switch (g_Player.moveSpeed) {
    case 1:
        if (*(s16 *)&g_Player.animSelect > 0x50) {
            r = 2;
        } else if (*(s16 *)&g_Player.animSelect > 0x28) {
            r = 2;
        } else if (*(s16 *)&g_Player.animSelect > 0) {
            r = 3;
        }
        break;
    case 2:
        if (*(s16 *)&g_Player.animSelect > 0x50) {
            r = 2;
        } else if (*(s16 *)&g_Player.animSelect > 0x28) {
            r = 3;
        } else if (*(s16 *)&g_Player.animSelect > 0) {
            r = 3;
        }
        break;
    case 3:
        if (*(s16 *)&g_Player.animSelect > 0x50) {
            r = 2;
        } else if (*(s16 *)&g_Player.animSelect > 0x28) {
            r = 3;
        } else if (*(s16 *)&g_Player.animSelect > 0) {
            r = 3;
        }
        break;
    case 4:
        if (*(s16 *)&g_Player.animSelect > 0x50) {
            r = 2;
        } else if (*(s16 *)&g_Player.animSelect > 0x28) {
            r = 3;
        } else if (*(s16 *)&g_Player.animSelect > 0) {
            r = 3;
        }
        break;
    }
    if (g_PlayerWork[0xA]) {
        r = 4;
    }
    return r;
}

/* Probably: set HUD animation 0x31; animation frame from 0x84 when 0xB4 > 0x28, else 15. */
void common_SetChargeAnim31(Obj *o) {
    if (*(s16 *)&o->animSelect > 0x28) {
        s32 fr = (o->rotX >> 3) & 0xF;
        *(s16 *)(g_PlayerWork + 0x2C) = 0x31;
        common_SetAnimFromStatus(o);
        Anim_Step(o, fr);
    } else {
        *(s16 *)(g_PlayerWork + 0x2C) = 0x31;
        common_SetAnimFromStatus(o);
        Anim_Step(o, 0xF);
    }
    *(s16 *)(g_PlayerWork + 0x2E) = *(s16 *)(g_PlayerWork + 0x2C);
}

/* Copy byte 0x88 into word 0x8C. */
void common_CopyByte88ToRot(u8 *o) {
    *(s32 *)(o + 0x8C) = o[0x88];
}

extern s16 common_swayRotScales[][2];

/* Adjust swing speed, trace the arc and stop or reverse on contact. */
void common_PlayerSwingArcUpdate(Obj *o) {
    u8 *h;
    /* Reuse the angle offset as the contact count to preserve the saved register.
     * Both speed increases need the result in v0, separate from the old speed. */
    s16 clear;

    switch (o->substate2) {
    case 0:
        o->moveSpeed = 3;
        o->groundState = 0;
        o->interactFlag = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
        o->actionId = 0;
        if (o->hitFlag) {
            s32 index;
            u8 *h = g_PlayerWork;
            *(u16 *)(h + 32) = 0;
            *(u16 *)(h + 34) = 0;
            h[8] = 0;
            g_PlayerAttachObj = 0;
            Sound_Play2(28, 127);
            index = o->slopeAngle;
            o->auxFlag = 1;
            o->groundState = 0;
            o->actionId = 0;
            o->wallFlags = 0;
            o->padC8[0] = 0;
            o->rot = common_slopeRotTable[index];
            o->substate = 0;
            o->substate2 = 0;
            break;
        }
        if (!o->velX2) {
            s32 angle = (*(u16 *)&o->limitY - 160) & 255;
            if ((o->dirFlags & 6) == 6) {
                o->rotX = o->dirFlags & 1 ? 64 : 192;
                o->moveSpeed = 0;
            } else if (angle > 64) {
                if (o->dirFlags & 1)
                    o->rotX = 16;
                else
                    o->rotX = 144;
                o->moveSpeed = 4;
            } else {
                if (o->dirFlags & 1)
                    o->rotX = 256 - o->limitY;
                else
                    o->rotX = o->limitY;
                o->moveSpeed = 2;
            }
        } else if (!(o->dirFlags & 4)) {
            if (((*(u16 *)&o->limitY - 160) & 255) > 64) {
                if (o->dirFlags & 1)
                    o->rotX = 16;
                else
                    o->rotX = 144;
                o->moveSpeed = 3;
            } else {
                if (o->dirFlags & 1)
                    o->rotX = 256 - o->limitY;
                else
                    o->rotX = o->limitY;
                o->moveSpeed = 3;
                if ((u16)(o->velX2 + 256) < 512)
                    o->moveSpeed = 3;
                if ((u16)(o->velX2 + 512) < 1024)
                    o->moveSpeed = 3;
            }
        }
        {
            u8 *h = g_PlayerWork;
            u8 *next;
            h[8] = 0;
            next = g_PlayerWork;
            *(u16 *)(h + 32) = 0;
            *(u16 *)(h + 34) = 0;
            next[9] = 0;
        }
        g_PlayerWork[10] = 0;
        *(s16 *)(g_PlayerWork + 12) = 0;
        *(s16 *)(g_PlayerWork + 2) = 0;
        *(s16 *)(g_PlayerWork + 14) = 0;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        o->wallFlags = 0;
        Sound_Play2(38, 127);
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 49;
        if (*(u16 *)(h + 0x2E) != 49) {
            *(u16 *)(h + 0x2C) = 49;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        g_PlayerWork[9] = g_PlayerWork[7] & 1;
        o->rotX = o->dirFlags & 1 ? 256 - o->limitY : o->limitY;
        o->originZ = *(s16 *)&o->animSelect * 65536;
        o->dirFlags = g_PlayerWork[9];
        o->timer = 0;
        o->velX = o->xRef->h.i;
        o->velY = o->y.h.i;
        o->substate2++;
        if (!o->moveSpeed) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 52;
            if (*(u16 *)(h + 0x2E) != 52) {
                *(u16 *)(h + 0x2C) = 52;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->substate2 = 2;
            break;
        }
        /* fall through */
    case 1:
        if (o->dirFlags & 1) {
            clear = *(u8 *)&o->rotX - 62;
            if ((u32)clear < 4) {
                if (o->moveSpeed >= 4)
                    o->moveSpeed = 3;
                o->rotX = 65;
                Sound_Play(3, 0);
                if (g_PadHeld[0] & JP_PAD(128)) {
                    s32 speed = o->moveSpeed;
                    register s32 value asm("v0");
                    if (speed < 3)
                        value = speed + 1;
                    else
                        value = speed;
                    o->moveSpeed = value;
                }
                if (g_PadHeld[0] & JP_PAD(32)) {
                    s32 speed = o->moveSpeed;
                    if (speed > 0)
                        speed--;
                    o->moveSpeed = speed;
                }
            }
        } else {
            clear = *(u8 *)&o->rotX - 190;
            if ((u32)clear < 4) {
                if (o->moveSpeed >= 4)
                    o->moveSpeed = 3;
                o->rotX = 193;
                Sound_Play(3, 0);
                if (g_PadHeld[0] & JP_PAD(32)) {
                    s32 speed = o->moveSpeed;
                    register s32 value asm("v0");
                    if (speed < 3)
                        value = speed + 1;
                    else
                        value = speed;
                    o->moveSpeed = value;
                }
                if (g_PadHeld[0] & JP_PAD(128)) {
                    s32 speed = o->moveSpeed;
                    if (speed > 0)
                        speed--;
                    o->moveSpeed = speed;
                }
            }
        }
        o->rotX += (s16)common_ClassifyChargeLevel();
        if ((o->rotX & 255) < 128)
            o->dirFlags = 1;
        else
            o->dirFlags = 0;
        {
            u8 *h = g_PlayerWork;
            if (!h[10]) {
                clear = 0;
                o->rotY = Math_CosScale2(*(u8 *)&o->rotX, common_swayRotScales[o->moveSpeed][0]);
                o->xRef->h.i = o->originX + Math_CosScale2((o->rotY + 192) & 255, *(s16 *)&o->animSelect);
                o->y.h.i = o->originY + Math_SinTableScale((o->rotY + 192) & 255, *(s16 *)&o->animSelect);
#ifdef VERSION_JP
                if (!Coll_ProbeAwayFromCam(o) && !Coll_ClampOrProbeCeiling(o))
                    clear++;
#else
                Coll_ProbeAwayFromCam(o);
                if (!o->ceilingHitSide && !Coll_ClampOrProbeCeiling(o))
                    clear++;
#endif
                if (!clear) {
                    g_PlayerWork[10] = 1;
                    if ((u8)(*(u8 *)&o->rotX - 64) < 128) {
                        *(s16 *)(g_PlayerWork + 12) = (256 - *(u8 *)&o->rotX) & 255;
                        o->rotX = *(u8 *)&o->rotX;
                        g_PlayerWork[9] = 0;
                    } else {
                        *(s16 *)(g_PlayerWork + 12) = (u8)-*(u8 *)&o->rotX;
                        o->rotX = *(u8 *)&o->rotX;
                        g_PlayerWork[9] = 1;
                    }
                    if (*(s16 *)(g_PlayerWork + 12) < o->rotX)
                        o->rotX |= 256;
                }
        } else if (h[9]) {
            if (*(s16 *)(h + 12) >= o->rotX)
                h[9] = 0;
        } else if (o->rotX >= *(s16 *)(h + 12)) {
            o->rotX += 4;
            h[10] = 0;
        }
        }
        o->rot = *(u8 *)&o->rotY;
        if (*(s16 *)&o->animSelect > 0x28) {
            s32 fr = (o->rotX >> 3) & 0xF;
            *(s16 *)(g_PlayerWork + 0x2C) = 0x31;
            common_SetAnimFromStatus(o);
            Anim_Step(o, fr);
        } else {
            *(s16 *)(g_PlayerWork + 0x2C) = 0x31;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0xF);
        }
        {
            /* Keep the status pointer in v1 until the animation id is stored. */
            register u8 *status asm("v1") = g_PlayerWork;
            do {
                *(u16 *)(status + 46) = *(u16 *)(status + 44);
            } while (0);
        }
        common_AccelVerticalLimit40_120(o);
        if (!o->moveSpeed) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 52;
            if (*(u16 *)(h + 0x2E) != 52) {
                *(u16 *)(h + 0x2C) = 52;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->substate2++;
        }
        common_PlayerResetCheckOverhead(o);
        o->rotX = *(u8 *)&o->rotX;
        break;
    case 2:
        o->xRef->h.i = o->originX + Math_CosScale2(192, *(s16 *)&o->animSelect);
        o->y.h.i = o->originY + Math_SinTableScale(192, *(s16 *)&o->animSelect);
        common_AccelVerticalLimit40_120(o);
        if (sp_PadPressed & JP_PAD(160)) {
            o->moveSpeed = 1;
            o->substate2 = 1;
        }
        common_PlayerResetCheckOverhead(o);
        break;
    }
}

/* Probably: set jump velocity (0x7C x, 0x7E y) from facing and pad input (0x80 = stronger, 0x20 = weaker). */
void common_SetJumpVelFromPad(Obj *o) {
    if (o->dirFlags & 1) {
        o->velX2 = -0x300;
        o->velY2 = -0x600;
        if (g_PadHeld[0] & JP_PAD(0x80)) {
            o->velX2 = -0x480;
            o->velY2 = -0x800;
        }
        if (g_PadHeld[0] & JP_PAD(0x20)) {
            o->velX2 = -0x200;
            o->velY2 = -0x400;
        }
    } else {
        o->velX2 = 0x300;
        o->velY2 = -0x600;
        if (g_PadHeld[0] & JP_PAD(0x80)) {
            o->velX2 = 0x200;
            o->velY2 = -0x400;
        }
        if (g_PadHeld[0] & JP_PAD(0x20)) {
            o->velX2 = 0x480;
            o->velY2 = -0x800;
        }
    }
}

extern s16 common_knockbackVels[];

/* Look up launch speed by angle, then override it according to facing and held directions. */
void common_LookupLaunchSpeedByAngle(Obj *o) {
    s16 angle, index;
    u8 *h;

    if (!o->substate2) {
        o->rot = 0;
        o->contactState = 0;
        o->hitFlag = 0;
        o->groundState = 1;
        o->slopeAngle = 0;
        o->actionId = 0;
        angle = o->rotX;
        if ((u16)(angle - 64) < 128) {
            angle -= 64;
            if (angle < 32)
                index = 4;
            else if (angle < 64)
                index = 5;
            else if (angle < 96)
                index = 6;
            else if (angle < 128)
                index = 7;
        } else {
            if (angle < 32)
                index = 0;
            else if (angle < 64)
                index = 1;
            else if (angle < 224)
                index = 2;
            else
                index = 3;
        }
        index *= 2;
        o->velX2 = (o->dirFlags & 1) ? -common_knockbackVels[index] : common_knockbackVels[index];
        o->velY2 = common_knockbackVels[index + 1];
        if (!o->moveSpeed)
            o->velX2 = 0;
        if ((s16)o->animSelect <= 40)
            o->velX2 = 0;
        if (o->dirFlags & 1) {
            o->velX2 = -768;
            o->velY2 = -1536;
            if (g_PadHeld[0] & JP_PAD(128)) {
                o->velX2 = -1152;
                o->velY2 = -2048;
            }
            if (g_PadHeld[0] & JP_PAD(32)) {
                o->velX2 = -512;
                o->velY2 = -1024;
            }
        } else {
            o->velX2 = 768;
            o->velY2 = -1536;
            if (g_PadHeld[0] & JP_PAD(128)) {
                o->velX2 = 512;
                o->velY2 = -1024;
            }
            if (g_PadHeld[0] & JP_PAD(32)) {
                o->velX2 = 1152;
                o->velY2 = -2048;
            }
        }
        h = g_PlayerWork;
        *(s16 *)(h + 0x20) = 10;
        o->moveSpeed = 0;
        o->workA = 0;
        *(u16 *)(h + 0x2C) = 8;
        if (*(u16 *)(h + 0x2E) != 8) {
            *(u16 *)(h + 0x2C) = 8;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Sound_Play(2, 4);
        o->substate = 2;
        o->substate2 = 2;
    }
}

/* Probably: hand control back (as common_HandControlAndClear) and reset the player's action state. */
void common_ReleaseAndResetAction(Obj *o) {
    o->groundState = 1;
    if (o->actionId >= 2) {
        g_HeldObj = g_PlayerThrownObj;
        g_HeldObj->state = 2;
        g_HeldObj->substate = 2;
        g_HeldObj->substate2 = 0;
    }
    CLEAR_HOLD_STATE(o);
    o->auxFlag = 1;
    o->wallFlags = 0;
    o->auxParamA = 0;
    OBJ_ACTIVE_WEAPONS(o) = 0;
    g_PlayerWork[0] = 0;
    o->rot = 0;
    if (o->contactState) {
        g_LinkedObj->scriptControl = 0;
    }
    o->contactState = 0;
    o->throwAngle = 0;
    o->eventFlag = 0;
    o->slopeAngle = 0;
    g_PlayerWork[8] = 0;
    o->depth = -8;
    o->interactFlag = 0;
    o->hitFlag = 0;
    o->velY = 0;
    o->substate2++;
}


/* Probably: when the counter 0x98 changes, mirror it to the HUD/game state; at <= 0 trigger game over. */
void common_SyncHealthOrGameOver(Obj *o) {
#ifdef VERSION_JP
    if (o->displayHealth != o->health) {
#else
    if (((u8 *)&sp_WorkMatrix)[0x1A4] == 0 && o->displayHealth != o->health) {
#endif
        o->displayHealth = o->health;
        g_PlayerWork[8] = 1;
        g_GameState.hudHealth = o->health;
        if (o->health <= 0) {
            g_GameState.eventLock = 1;
            g_GameState.paused = 1;
            Seq_PrepareStage(0);
            Seq_PlaySecondary(3);
        }
    }
}


/* Record the height limit and clamp Y or report a crossing beyond the margin. */
s32 common_ClampOrCheckHeightLimit(Obj *o) {
    s32 result = 0;
    if (g_EvilPigsDefeated & 0x40) {
        if (o->y.h.i > -140) {
            result = 1;
            o->waterSurfaceY = -140;
            if (o->y.h.i > -124) {
                if (g_EvWhatsUnderwater == 255) {
                    result = 2;
                } else {
                    o->y.h.i = -140;
                }
            }
        }
    } else {
        if (o->y.h.i > -960) {
            result = 1;
            o->waterSurfaceY = -960;
            if (o->y.h.i > -944) {
                if (g_EvWhatsUnderwater == 255) {
                    result = 2;
                } else {
                    o->y.h.i = -960;
                }
            }
        }
    }
    return result;
}

/* Start the fast fall response and select a substate from the area and height limit. */
s32 common_StartFastFallResponse(Obj *o) {

    if (g_GameState.paused)
        return 0;
    if (o->velY2 < 1664)
        return 0;
    g_PlayerWork[8] = 0;
#ifndef VERSION_JP
    o->fastFallFlag = 0;
#endif
    o->active = 3;
    /* Finish these state writes in order before testing the area. */
    *(volatile s16 *)&OBJ_INVULN_TIMER(o) = 140;
    *(volatile s16 *)&o->moveSpeed = 0;
    *(volatile u8 *)&o->state = 1;
    if (*(s32 *)&g_Stage == 0x2000E) {
        o->substate = 62;
        o->substate2 = 0;
        o->substate3 = 0;
    } else if ((*(s32 *)&g_Stage & 0x3FFFF) == 0x3000A) {
        /* Keep the height result and the switch operand separate. */
        register s32 result asm("a1") = 0;
        register s32 mode asm("v1");
        if (g_EvilPigsDefeated & 0x40) {
            if (o->y.h.i > -140) {
                result = 1;
                o->waterSurfaceY = -140;
                if (o->y.h.i > -124) {
                    if (g_EvWhatsUnderwater == 255) {
                        result = 2;
                    } else {
                        o->y.h.i = -140;
                    }
                }
            }
        } else {
            if (o->y.h.i > -960) {
                result = 1;
                o->waterSurfaceY = -960;
                if (o->y.h.i > -944) {
                    if (g_EvWhatsUnderwater == 255) {
                        result = 2;
                    } else {
                        o->y.h.i = -960;
                    }
                }
            }
        }
        mode = result;
        switch (mode) {
        case 0:
            o->groundState = 2;
            o->actionId = 1;
            o->substate = 2;
            o->substate2 = 3;
            o->substate3 = 0;
            break;
        case 1:
            o->substate = 61;
            o->substate2 = 0;
            o->substate3 = 0;
            break;
        case 2:
            o->substate = 62;
            o->substate2 = 0;
            o->substate3 = 0;
            break;
        }
    } else {
        o->groundState = 2;
        o->actionId = 1;
        o->substate = 2;
        o->substate2 = 3;
        o->substate3 = 0;
    }
    return 1;
}

/* Run the air-spin, recovery and timeout state machine for knockback and falls. */
void common_PlayerKnockbackAirSpin(Obj *o) {
    u8 *h;
    s32 angle;
    /* Keep the signed and unsigned tests separate across the four angle-step blocks. */
    register u32 diff asm("v0");
    s32 distance;
    register u32 delta asm("a1");

    switch (o->substate3) {
    case 0:
        o->moveTable = g_MoveTableBounceB;
#ifdef VERSION_JP
        o->rot = 0;
        o->timer = 25;
#else
        o->timer = 25;
        o->rot = 0;
#endif
        o->velX2 = 0;
        o->velY2 = 0;
#ifndef VERSION_JP
        if (o->fastFallFlag == 1) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 87;
            if (*(u16 *)(h + 0x2E) != 87) {
                *(u16 *)(h + 0x2C) = 87;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
        } else {
#endif
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 16;
            if (*(u16 *)(h + 0x2E) != 16) {
                *(u16 *)(h + 0x2C) = 16;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
#ifndef VERSION_JP
        }
#endif
        o->substate3++;
        /* fall through */
    case 1:
        if (o->timer)
            o->timer--;
        Anim_Tick(o);
        Obj_MoveXByTable(o, (o->dirFlags & 1) ^ 1);
        o->rot = (o->rot + ((o->dirFlags & 1) ? -16 : 16)) & 255;
        if (o->ceilingHitSide) {
            o->rot = 0;
            #ifndef VERSION_JP
            if (o->fastFallFlag == 1) {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 85;
                if (*(u16 *)(h + 0x2E) != 85) {
                    *(u16 *)(h + 0x2C) = 85;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            } else {
#endif
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 59;
                if (*(u16 *)(h + 0x2E) != 59) {
                    *(u16 *)(h + 0x2C) = 59;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
#ifndef VERSION_JP
            }
#endif
            o->timer = 10;
            o->substate3++;
            break;
        }
        if (!o->hitFlag) {
            common_ApplyGroupJumpGravity(o);
            Obj_ApplyVelY2(o);
#ifndef VERSION_JP
            if (!o->timer) {
                o->rot = 0;
                if (o->fastFallFlag == 1) {
                    h = g_PlayerWork;
                    *(u16 *)(h + 0x2C) = 85;
                    if (*(u16 *)(h + 0x2E) != 85) {
                        *(u16 *)(h + 0x2C) = 85;
                        common_SetAnimFromStatus(o);
                        Anim_Step(o, 0);
                        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                    }
                } else {
                    h = g_PlayerWork;
                    *(u16 *)(h + 0x2C) = 59;
                    if (*(u16 *)(h + 0x2E) != 59) {
                        *(u16 *)(h + 0x2C) = 59;
                        common_SetAnimFromStatus(o);
                        Anim_Step(o, 0);
                        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                    }
                }
                o->timer = 10;
                o->substate3++;
            }
#endif
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i)) {
                o->hitFlag = 1;
                o->velY2 = 0;
                o->groundState = 0;
            }
        } else {
            if (!o->ledgeFall)
                o->y.w += 0x7C000;
            if (!o->timer) {
                o->rot = 0;
#ifndef VERSION_JP
                if (o->fastFallFlag == 1) {
                    h = g_PlayerWork;
                    *(u16 *)(h + 0x2C) = 85;
                    if (*(u16 *)(h + 0x2E) != 85) {
                        *(u16 *)(h + 0x2C) = 85;
                        common_SetAnimFromStatus(o);
                        Anim_Step(o, 0);
                        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                    }
                } else {
#endif
                    h = g_PlayerWork;
                    *(u16 *)(h + 0x2C) = 59;
                    if (*(u16 *)(h + 0x2E) != 59) {
                        *(u16 *)(h + 0x2C) = 59;
                        common_SetAnimFromStatus(o);
                        Anim_Step(o, 0);
                        *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                    }
#ifndef VERSION_JP
                }
#endif
                o->timer = 10;
                o->substate3++;
            } else {
                common_SelectStageRecoveryPoint(o, 0);
            }
            o->ledgeFall = 0;
            Coll_ProbeGroundThreePoints(o, 0, 0);
            if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
                o->ledgeFall = 1;
                o->velY2 += 0x223;
                o->y.w += o->velY2 * 256;
                *(u16 *)(g_PlayerWork + 0x20) = 0x21;
                if (o->velY2 >= 0x447) {
#ifndef VERSION_JP
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
#endif
                    o->ledgeFall = 0;
                    o->velY2 = 0;
                    o->groundState = 2;
                    o->padC3 = 0;
                    o->rot = 0;
                }
            } else {
                o->velY2 = 0;
                o->groundState = 0;
            }
        }
        break;
    case 2:
        Anim_Tick(o);
        if (o->timer && --o->timer <= 0)
            o->substate3++;
        if (!o->hitFlag) {
            common_ApplyGroupJumpGravity(o);
            Obj_ApplyVelY2(o);
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i)) {
                o->hitFlag = 1;
                o->velY2 = 0;
                o->groundState = 0;
            }
        } else {
            if (!o->ledgeFall)
                o->y.w += 0x7C000;
            o->ledgeFall = 0;
            Coll_ProbeGroundThreePoints(o, 0, 0);
            if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
                o->ledgeFall = 1;
                o->velY2 += 0x223;
                o->y.w += o->velY2 * 256;
                *(u16 *)(g_PlayerWork + 0x20) = 0x21;
                if (o->velY2 >= 0x447) {
#ifndef VERSION_JP
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
#endif
                    o->ledgeFall = 0;
                    o->velY2 = 0;
                    o->groundState = 2;
                    o->padC3 = 0;
                    o->rot = 0;
                }
            } else {
                o->velY2 = 0;
                o->groundState = 0;
            }
        }
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (!distance)
            return;
        diff = delta < 128;
        if (diff) {
            if ((diff = distance < 4) == 0)
                o->rot = diff = angle + 4;
            else if ((diff = distance < 2))
                o->rot = diff = angle + 1;
            else
                o->rot = diff = angle + 2;
        } else {
            if (distance < 253)
                o->rot = diff = angle - 4;
            else if ((diff = distance < 255))
                o->rot = diff = angle - 2;
            else
                o->rot = diff = angle - 1;
        }
        o->rot = *(u8 *)&o->rot;
        break;
    case 3:
        if (!o->hitFlag) {
            common_ApplyGroupJumpGravity(o);
            Obj_ApplyVelY2(o);
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i)) {
                o->hitFlag = 1;
                o->velY2 = 0;
                o->groundState = 0;
            }
        } else {
            if (!o->ledgeFall)
                o->y.w += 0x7C000;
            o->ledgeFall = 0;
            Coll_ProbeGroundThreePoints(o, 0, 0);
            if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
                o->ledgeFall = 1;
                o->velY2 += 0x223;
                o->y.w += o->velY2 * 256;
                *(u16 *)(g_PlayerWork + 0x20) = 0x21;
                if (o->velY2 >= 0x447) {
#ifndef VERSION_JP
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
#endif
                    o->ledgeFall = 0;
                    o->velY2 = 0;
                    o->groundState = 2;
                    o->padC3 = 0;
                    o->rot = 0;
                }
            } else {
                o->velY2 = 0;
                o->groundState = 0;
            }
        }
        if (!g_GameState.paused) {
            o->actionId = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 61;
            if (*(u16 *)(h + 0x2E) != 61) {
                *(u16 *)(h + 0x2C) = 61;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->substate3++;
        } else {
#ifndef VERSION_JP
            if (o->fastFallFlag == 1) {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 86;
                if (*(u16 *)(h + 0x2E) != 86) {
                    *(u16 *)(h + 0x2C) = 86;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            } else {
#endif
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 60;
                if (*(u16 *)(h + 0x2E) != 60) {
                    *(u16 *)(h + 0x2C) = 60;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
#ifndef VERSION_JP
            }
#endif
#ifdef VERSION_JP
            o->timer = 30;
#else
            o->timer = 180;
#endif
            o->substate3 = 5;
        }
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (!distance)
            return;
        diff = delta < 128;
        if (diff) {
            if ((diff = distance < 4) == 0)
                o->rot = diff = angle + 4;
            else if ((diff = distance < 2))
                o->rot = diff = angle + 1;
            else
                o->rot = diff = angle + 2;
        } else {
            if (distance < 253)
                o->rot = diff = angle - 4;
            else if ((diff = distance < 255))
                o->rot = diff = angle - 2;
            else
                o->rot = diff = angle - 1;
        }
        o->rot = *(u8 *)&o->rot;
        break;
    case 4:
        if (!o->hitFlag) {
            common_ApplyGroupJumpGravity(o);
            Obj_ApplyVelY2(o);
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i)) {
                o->hitFlag = 1;
                o->velY2 = 0;
                o->groundState = 0;
            }
        } else {
            if (!o->ledgeFall)
                o->y.w += 0x7C000;
            common_ApplyGroupJumpGravity(o);
            if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
                o->hitFlag = 1;
                o->velY2 = 0;
            }
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (Anim_Tick(o)) {
                g_PlayerWork[8] = 0;
                o->active = 3;
                *(volatile s16 *)&OBJ_INVULN_TIMER(o) = 140;
#ifndef VERSION_JP
                o->fastFallFlag = 0;
#endif
                *(volatile s16 *)&o->moveSpeed = 0;
                *(volatile u8 *)&o->state = 1;
                if (*(s32 *)&g_Stage == 0x2000E) {
                    o->substate = 62;
                    o->substate2 = 0;
                    o->substate3 = 0;
                } else if ((*(s32 *)&g_Stage & 0x3FFFF) == 0x3000A) {
                    register s32 result asm("a0") = 0;
                    register s32 mode asm("v1");
                    if (g_EvilPigsDefeated & 0x40) {
                        if (o->y.h.i > -140) {
                            result = 1;
                            o->waterSurfaceY = -140;
                            if (o->y.h.i > -124) {
                                if (g_EvWhatsUnderwater == 255) {
                                    result = 2;
                                } else {
                                    o->y.h.i = -140;
                                }
                            }
                        }
                    } else {
                        if (o->y.h.i > -960) {
                            result = 1;
                            o->waterSurfaceY = -960;
                            if (o->y.h.i > -944) {
                                if (g_EvWhatsUnderwater == 255) {
                                    result = 2;
                                } else {
                                    o->y.h.i = -960;
                                }
                            }
                        }
                    }
                    mode = result;
                    switch (mode) {
                    case 0:
                        o->anim = g_PlayerIdleAnim;
                        Anim_ReloadCountdown(o);
                        o->substate = 0;
                        o->substate2 = 0;
                        o->substate3 = 0;
                        break;
                    case 1:
                        o->substate = 61;
                        o->substate2 = 0;
                        o->substate3 = 0;
                        break;
                    case 2:
                        o->substate = 62;
                        o->substate2 = 0;
                        o->substate3 = 0;
                        break;
                    }
                } else {
                    o->anim = g_PlayerIdleAnim;
                    Anim_ReloadCountdown(o);
                    o->substate = 0;
                    o->substate2 = 0;
                    o->substate3 = 0;
                }
            }
            o->ledgeFall = 0;
            Coll_ProbeGroundThreePoints(o, 0, 0);
            if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
                o->ledgeFall = 1;
                o->velY2 += 0x223;
                o->y.w += o->velY2 * 256;
                *(u16 *)(g_PlayerWork + 0x20) = 0x21;
                if (o->velY2 >= 0x447) {
#ifndef VERSION_JP
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
#endif
                    o->ledgeFall = 0;
                    o->velY2 = 0;
                    o->groundState = 2;
                    o->padC3 = 0;
                    o->rot = 0;
                }
            } else {
                o->velY2 = 0;
                o->groundState = 0;
            }
        }
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (!distance)
            return;
        diff = delta < 128;
        if (diff) {
            if ((diff = distance < 4) == 0)
                o->rot = diff = angle + 4;
            else if ((diff = distance < 2))
                o->rot = diff = angle + 1;
            else
                o->rot = diff = angle + 2;
        } else {
            if (distance < 253)
                o->rot = diff = angle - 4;
            else if ((diff = distance < 255))
                o->rot = diff = angle - 2;
            else
                o->rot = diff = angle - 1;
        }
        o->rot = *(u8 *)&o->rot;
        break;
    case 5:
        o->inView = 1;
        Anim_Tick(o);
        if (!o->hitFlag) {
            common_ApplyGroupJumpGravity(o);
            Obj_ApplyVelY2(o);
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i)) {
                o->hitFlag = 1;
                o->velY2 = 0;
                o->groundState = 0;
            }
        } else {
            common_ApplyGroupJumpGravity(o);
            if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
                o->hitFlag = 1;
                o->velY2 = 0;
            }
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (!o->ledgeFall)
                o->y.w += 0x7C000;
            o->ledgeFall = 0;
            Coll_ProbeGroundThreePoints(o, 0, 0);
            if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
                o->ledgeFall = 1;
                o->velY2 += 0x223;
                o->y.w += o->velY2 * 256;
                *(u16 *)(g_PlayerWork + 0x20) = 0x21;
                if (o->velY2 >= 0x447) {
#ifndef VERSION_JP
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
#endif
                    o->ledgeFall = 0;
                    o->velY2 = 0;
                    o->groundState = 2;
                    o->padC3 = 0;
                    o->rot = 0;
                }
            } else {
                o->velY2 = 0;
                o->groundState = 0;
            }
        }
        if (--o->timer == 0) {
            u8 *p;
            /* Keep the g_MushroomEffect address in a0 and use scalar pointer loads so g_MouseFormActive stays ordered first. */
            do { p = &g_ItemUseActive + 0x971; } while (0);
            *p = 0;
            g_MouseFormActive = 0;
            if (*(u16 *)(&g_ItemUseActive + 0x20) != 10 || *(u16 *)(&g_ItemUseActive + 0x22) != 0)
                g_GameState.paused = 2;
            o->substate3++;
        }
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (!distance)
            return;
        diff = delta < 128;
        if (diff) {
            if ((diff = distance < 4) == 0)
                o->rot = diff = angle + 4;
            else if ((diff = distance < 2))
                o->rot = diff = angle + 1;
            else
                o->rot = diff = angle + 2;
        } else {
            if (distance < 253)
                o->rot = diff = angle - 4;
            else if ((diff = distance < 255))
                o->rot = diff = angle - 2;
            else
                o->rot = diff = angle - 1;
        }
        o->rot = *(u8 *)&o->rot;
        break;
    case 6:
        if (!o->hitFlag) {
            common_ApplyGroupJumpGravity(o);
            Obj_ApplyVelY2(o);
            if ((s16)common_StartFastFallResponse(o))
                break;
            if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i, o->y.h.i)) {
                o->hitFlag = 1;
                o->velY2 = 0;
                o->groundState = 0;
            }
        } else {
            if (!o->ledgeFall)
                o->y.w += 0x7C000;
            o->ledgeFall = 0;
            Coll_ProbeGroundThreePoints(o, 0, 0);
            if (!(o->hitFlag | o->groundState | o->contactState | o->pad9F[0] | o->groundAttr)) {
                o->ledgeFall = 1;
                o->velY2 += 0x223;
                o->y.w += o->velY2 * 256;
                *(u16 *)(g_PlayerWork + 0x20) = 0x21;
                if (o->velY2 >= 0x447) {
#ifndef VERSION_JP
                    o->padCD[0] = 0;
                    o->padCD[1] = 0;
#endif
                    o->ledgeFall = 0;
                    o->velY2 = 0;
                    o->groundState = 2;
                    o->padC3 = 0;
                    o->rot = 0;
                }
            } else {
                o->velY2 = 0;
                o->groundState = 0;
            }
        }
        break;
    }
}

void Effect_SpawnPlayerAuraWithMode(s32, s32, s32);
void common_PlayerKnockbackAirSpin(Obj *);

/* Apply knockback, choose the damage animation and transition to landing. */
void common_PlayerDamageKnockback(Obj *o) {
    u8 *h;

    switch (o->substate2) {
    case 0:
        o->velY2 = -1280;
        o->dirFlags = ~o->dirFlags & 1;
        o->substate2++;
        /* fall through */
    case 1:
        o->rot = 0;
        if (o->contactState) {
            if (o->contactState == 4 || o->contactState == 7)
                g_LinkedObj->active = 1;
            if (g_LinkedObj->type == 33)
                g_LinkedObj->eventFlag = 0;
            else
                g_LinkedObj->scriptControl = 0;
        }
        o->contactState = 0;
        o->throwAngle = 0;
        o->eventFlag = 0;
        o->padC3 = 0;
        o->slopeState = 0;
        o->wallContact = 0;
        o->slopeAngle = 0;
        g_PlayerWork[8] = 0;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        o->pad9F[2] = 0;
        o->depth = -8;
#ifdef VERSION_JP
        if (o->displayHealth != o->health) {
#else
        if (!sp_ContactBlocked && o->displayHealth != o->health) {
#endif
            o->displayHealth = o->health;
            g_PlayerWork[8] = 1;
            do {
                g_HudHealth = o->health;
            } while (0);
            if (o->health <= 0) {
                g_EventLocked = 1;
                g_GameState.paused = 1;
                Seq_PrepareStage(0);
                Seq_PlaySecondary(3);
            }
        }
        g_PlayerWork[8] = g_GameState.paused;
        o->interactFlag = 0;
        o->hitFlag = 0;
        o->velY = 0;
        o->moveTable = g_MoveTableBounceG;
#ifdef VERSION_JP
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 57;
        if (*(u16 *)(h + 0x2E) != 57) {
            *(u16 *)(h + 0x2C) = 57;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        o->y.w += o->velY2 * 256;
        if (o->active != 1)
            Effect_Spawn(3, o->x.h.i, o->y.h.i, o->z.h.i);
        Sound_Play(35, 36);
        Sound_PlayGetChannel(31);
        o->substate2++;
        break;
    case 2:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        Anim_Tick(o);
        if (!o->hitFlag && !(o->dirFlags & 2))
            Obj_MoveXByTable(o, o->dirFlags ^ 1);
        o->xRef->w += g_WindVelX * 256;
        o->y.w += g_GameState.windY * 256;
        o->velY2 += 64;
        o->y.w += o->velY2 * 256;
        if (o->velY2 > 0) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 58;
            if (*(u16 *)(h + 0x2E) != 58) {
                *(u16 *)(h + 0x2C) = 58;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->groundState = 2;
            o->substate2++;
        }
        if (Coll_ClampOrProbeCeiling(o)) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 58;
            if (*(u16 *)(h + 0x2E) != 58) {
                *(u16 *)(h + 0x2C) = 58;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->groundState = 2;
            o->velY2 = 0;
            o->substate2 = 3;
        }
        break;
    case 3:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        Anim_Tick(o);
        if (!o->hitFlag && !(o->dirFlags & 2))
            Obj_MoveXByTable(o, o->dirFlags ^ 1);
        o->xRef->w += g_WindVelX * 256;
        o->y.w += g_GameState.windY * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 64;
        if ((s16)common_StartFastFallResponse(o))
            break;
        if (o->hitFlag == 1 || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 59;
            if (*(u16 *)(h + 0x2E) != 59) {
                *(u16 *)(h + 0x2C) = 59;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->state = 2;
            o->substate = 0;
            o->substate2 = 4;
            o->substate3 = 0;
        }
        break;
    case 4:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        common_PlayerKnockbackAirSpin(o);
        break;
#else
        o->timer = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2E) = 255;
        switch (o->fastFallFlag) {
        case 1:
            *(u16 *)(h + 0x2C) = 83;
            if (*(u16 *)(h + 0x2E) != 83) {
                *(u16 *)(h + 0x2C) = 83;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            Effect_SpawnPlayerAuraWithMode(9, 0, 0);
            break;
        case 3:
            *(u16 *)(h + 0x2C) = 80;
            if (*(u16 *)(h + 0x2E) != 80) {
                *(u16 *)(h + 0x2C) = 80;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->timer = 60;
            break;
        default:
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 57;
            if (*(u16 *)(h + 0x2E) != 57) {
                *(u16 *)(h + 0x2C) = 57;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            break;
        }
        o->y.w += o->velY2 * 256;
        if (o->active != 1)
            Effect_Spawn(3, o->x.h.i, o->y.h.i, o->z.h.i);
        Sound_Play(35, 36);
        Sound_PlayGetChannel(31);
        Pad_StartVibration(0, 129, 129, 60);
        o->inView = 1;
        o->substate2++;
        /* fall through */
    case 2:
        if (o->fastFallFlag == 3) {
            Anim_Tick(o);
            if (--o->timer > 0)
                break;
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 57;
            if (*(u16 *)(h + 0x2E) != 57) {
                *(u16 *)(h + 0x2C) = 57;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
        }
        o->substate2++;
        break;
    case 3:
        if (!o->fastFallFlag && !g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        Anim_Tick(o);
        if (!o->hitFlag && !(o->dirFlags & 2))
            Obj_MoveXByTable(o, o->dirFlags ^ 1);
        o->xRef->w += g_WindVelX * 256;
        o->y.w += g_GameState.windY * 256;
        o->velY2 += 64;
        o->y.w += o->velY2 * 256;
        if (o->velY2 > 0) {
            if (o->fastFallFlag == 1) {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 84;
                if (*(u16 *)(h + 0x2E) != 84) {
                    *(u16 *)(h + 0x2C) = 84;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            } else {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 58;
                if (*(u16 *)(h + 0x2E) != 58) {
                    *(u16 *)(h + 0x2C) = 58;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            }
            o->groundState = 2;
            o->substate2++;
        }
        if (Coll_ClampOrProbeCeiling(o)) {
            if (o->fastFallFlag == 1) {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 84;
                if (*(u16 *)(h + 0x2E) != 84) {
                    *(u16 *)(h + 0x2C) = 84;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            } else {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 58;
                if (*(u16 *)(h + 0x2E) != 58) {
                    *(u16 *)(h + 0x2C) = 58;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            }
            o->groundState = 2;
            o->velY2 = 0;
            o->substate2 = 4;
        }
        break;
    case 4:
        if (!o->fastFallFlag && !g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        Anim_Tick(o);
        if (!o->hitFlag && !(o->dirFlags & 2))
            Obj_MoveXByTable(o, o->dirFlags ^ 1);
        o->xRef->w += g_WindVelX * 256;
        o->y.w += g_GameState.windY * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 64;
        if ((s16)common_StartFastFallResponse(o))
            break;
        if (o->hitFlag == 1 || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            if (o->fastFallFlag == 1) {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 85;
                if (*(u16 *)(h + 0x2E) != 85) {
                    *(u16 *)(h + 0x2C) = 85;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            } else {
                h = g_PlayerWork;
                *(u16 *)(h + 0x2C) = 59;
                if (*(u16 *)(h + 0x2E) != 59) {
                    *(u16 *)(h + 0x2C) = 59;
                    common_SetAnimFromStatus(o);
                    Anim_Step(o, 0);
                    *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
                }
            }
            o->state = 2;
            o->substate = 0;
            o->substate2 = 5;
            o->substate3 = 0;
        }
        break;
    case 5:
        if (!o->fastFallFlag && !g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        common_PlayerKnockbackAirSpin(o);
        break;
#endif
    }
}

/* Update health and play the knockback, fall and landing sequence. */
void common_PlayerHurtFallSequence(Obj *o) {
    u8 *h;

    switch (o->substate2) {
    case 0:
        o->rot = 0;
        o->slopeAngle = 0;
        o->throwAngle = 0;
        o->eventFlag = 0;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        g_PlayerWork[8] = 0;
        o->padC3 = 0;
#ifdef VERSION_JP
        if (o->displayHealth != o->health) {
#else
        if (!sp_ContactBlocked && o->displayHealth != o->health) {
#endif
            o->displayHealth = o->health;
            g_PlayerWork[8] = 1;
            /* Publish health before reading it back for the state change. */
            do {
                g_HudHealth = o->health;
            } while (0);
            if (o->health <= 0) {
                g_EventLocked = 1;
                g_GameState.paused = 1;
                Seq_PrepareStage(0);
                Seq_PlaySecondary(3);
            }
        }
        g_PlayerWork[8] = g_GameState.paused;
        o->dirFlags &= 1;
        if (o->contactState) {
            if (o->contactState == 4 || o->contactState == 7)
                g_LinkedObj->active = 1;
            if (g_LinkedObj->type == 33)
                g_LinkedObj->eventFlag = 0;
            else
                g_LinkedObj->scriptControl = 0;
        }
        o->pad9F[2] = 0;
        o->depth = -8;
        o->contactState = 0;
        o->interactFlag = 0;
        o->hitFlag = 0;
        o->velY2 = 0;
        o->velY = 0;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 30;
        if (*(u16 *)(h + 0x2E) != 30) {
            *(u16 *)(h + 0x2C) = 30;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        o->substate2 = 1;
        Effect_Spawn(3, o->x.h.i, o->y.h.i, o->z.h.i);
        Sound_Play(35, 36);
#ifndef VERSION_JP
        Pad_StartVibration(0, 129, 129, 60);
#endif
        /* fall through */
    case 1:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 30;
        if (*(u16 *)(h + 0x2E) != 30) {
            *(u16 *)(h + 0x2C) = 30;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Anim_Tick(o);
        break;
    case 2:
        Anim_Tick(o);
        o->rot = 0;
        o->velY2 = -1024;
        o->velY = 0;
        o->velX2 = (o->dirFlags & 1) ? -512 : 512;
        o->substate2++;
        if (g_GameState.paused == 1) {
            o->state = 2;
            o->substate = 3;
            o->substate2 = 0;
            break;
        }
        /* fall through */
    case 3:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        Anim_Tick(o);
        o->velY2 += 32;
        o->y.w += o->velY2 * 256;
        if (o->ceilingHitSide)
            o->velX2 = 0;
        if (!o->hitFlag)
            o->xRef->w += o->velX2 * 256;
        if (o->velY2 > 0) {
            o->substate2 = 4;
            o->groundState = 2;
        }
        if (Coll_ClampOrProbeCeiling(o)) {
            o->groundState = 2;
            o->velY2 = 0;
            o->substate2 = 4;
        }
        break;
    case 4:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        Anim_Tick(o);
        o->y.w += o->velY2 * 256;
        o->velY2 += 32;
        if ((s16)common_StartFastFallResponse(o))
            break;
        if (o->ceilingHitSide)
            o->velX2 = 0;
        if (!o->hitFlag)
            o->xRef->w += o->velX2 * 256;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->dirFlags ^= 1;
            o->substate2++;
            o->substate3 = 0;
        }
        break;
    case 5:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        common_PlayerKnockbackAirSpin(o);
        break;
    }
}

typedef struct {
#ifdef VERSION_JP
    u8 pad[0xDC];
#else
    u8 pad[0xEC];
#endif
    s32 unkEC;
    s32 unkF0;
} ObjPosSave32;

extern u8 g_SharedObjAnimG[];
extern u8 g_SharedObjAnimN[];

/* Probably: player fall/recovery/respawn sequence (cases 0..9). */
void common_PlayerFallRespawn(Obj *o) {
    CommonAnimations table;
    u8 *hud;
    u8 *p;

    switch (o->substate2) {
    case 0:
        o->timer = 0x40;
        o->depth = -8;
        *(s16 *)(g_PlayerWork + 0xE) = (o->dirFlags & 1) ? 0x10 : -0x10;
        o->rotY = 0x400;
        o->rot = 0;
        if (o->contactState) {
            if (o->contactState == 4 || o->contactState == 7) {
                g_LinkedObj->active = 1;
            }
            if (g_LinkedObj->type == 0x21) {
                g_LinkedObj->eventFlag = 0;
            } else {
                g_LinkedObj->scriptControl = 0;
            }
        }
        o->throwAngle = 0;
        o->eventFlag = 0;
        o->contactState = 0;
        o->interactFlag = 0;
        o->slopeAngle = 0;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        o->active = 4;
        o->velY2 = -0x800;
        o->wallFlags = 0;
        o->padC3 = 0;
#ifndef VERSION_JP
        o->inView = 1;
#endif
        o->hitFlag = 0;
        o->velY = 0;
        {
            /* GCC allocates unk2E/unkEE/unk40->h.i/y.h.i/vy to different caller-saved regs,
               reordering the velocity loads and hoisting g_PlayerWork. */
            register u16 flags asm("v1") = o->dirFlags;
            flags &= 1;
            o->dirFlags = flags;
        }
        {
            register s32 vx asm("v1") = ((ObjPosSave *)o)->unkEE;
            register s32 px asm("a2") = o->xRef->h.i;
            vx = (vx - px) * 4;
            o->velX = vx;
        }
        OBJ_INVULN_TIMER(o) = 0x8C;
        o->pad9F[2] = 0;
        o->actionId = 0;
        {
            register s32 py asm("a2") = o->y.h.i;
            register s32 vy asm("v1") = (((ObjPosSave *)o)->unkF2 - py) * 4;
            o->velY = vy;
        }
        *(u16 *)(g_PlayerWork + 0x2C) = 0x10;
        *(u16 *)(g_PlayerWork + 0x2E) = 0x10;
        o->anim = g_SharedObjAnimG;
        Anim_Step(o, 0);
        Effect_Spawn(3, o->x.h.i, o->y.h.i, o->z.h.i);
        Sound_Play(0x23, 0x24);
#ifndef VERSION_JP
        Pad_StartVibration(0, 0x81, 0x81, 0x3C);
#endif
        o->substate2 = 1;
        break;
    case 1:
        o->rot = *(u8 *)&o->rotY;
        o->rotY += *(s16 *)(g_PlayerWork + 0xE);
        Obj_ApplyVelocity(o);
        o->y.w += o->velY2 * 256;
        o->velY2 += 0x40;
        if (o->velY2 > 0x680) {
            o->velY2 = 0x680;
        }
        Coll_ClampOrProbeCeiling(o);
        if (--o->timer < 0x10) {
            o->anim = g_SharedObjAnimG;
            Anim_Step(o, 0);
        }
        if (o->timer == 0) {
            hud = g_PlayerWork;
            *(s16 *)(hud + 0xE) = 0;
            o->xRef->w = ((ObjPosSave32 *)o)->unkEC;
            o->y.w = ((ObjPosSave32 *)o)->unkF0;
            if (hud[8]) {
                OBJ_INVULN_TIMER(o) = 0x8C;
                o->active = 3;
            }
            if (OBJ_INVULN_TIMER(o) == 0) {
                OBJ_INVULN_TIMER(o) = 0x8C;
            }
            o->active = 3;
            if (g_GameState.paused) {
                g_PlayerWork[8] = 0;
#ifdef VERSION_JP
                o->timer = 60;
#else
                o->timer = 0xB4;
#endif
                o->substate2 = 2;
#ifdef VERSION_JP
            } else {
                u8 ang;
                g_PlayerWork[8] = 0;
                ang = common_slopeRotTable[o->slopeAngle];
                o->state = 1;
                o->substate = 0;
                o->substate2 = 0;
                o->rot = ang;
            }
#else
            } else if (o->fastFallFlag == 2) {
                o->xRef->h.i = ((ObjPosSave *)o)->unkEE;
                o->y.h.i = ((ObjPosSave *)o)->unkF2;
                o->timer = 10;
                o->substate2 = 4;
            } else {
                o->substate2 = 9;
            }
#endif
            o->hitFlag = 0;
            o->moveSpeed = 0;
            o->velX = 0;
            o->velY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
        }
        break;
    case 2:
        o->auxFlag = 1;
        *(u16 *)(g_PlayerWork + 0x2C) = 0x3C;
        table = common_defaultAnims;
        o->anim = table.animation[*(u16 *)(g_PlayerWork + 0x2C)];
        Anim_Step(o, 1);
        if (--o->timer == 0) {
            do {
                p = &g_ItemUseActive + 0x5C6;
            } while (0);
            o->substate2 = 3;
            *p = 0;
            g_MushroomEffect = 0;
            if (*(u16 *)(&g_ItemUseActive + 0x20) != 10 || *(u16 *)(&g_ItemUseActive + 0x22) != 0) {
                g_GameState.paused = 2;
            }
        }
        break;
#ifndef VERSION_JP
    case 3:
    case 7:
    case 8:
        break;
    case 4:
        o->rot = *(u8 *)&o->rotY;
        o->rotY += *(s16 *)(g_PlayerWork + 0xE);
        o->y.w += 0x50000;
        if (o->hitFlag || (s16)Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->rot = 0;
            o->substate2++;
        }
        if (--o->timer <= 0) {
            o->rot = 0;
            o->substate2 = 9;
        }
        common_SelectStageRecoveryPoint(o, 0);
        break;
    case 5:
        o->anim = g_SharedObjAnimN;
        Anim_Step(o, 0);
        o->substate2++;
    case 6:
        o->y.w += 0x50000;
        if (Anim_Tick(o)) {
            o->substate2 = 9;
        }
        Coll_ProbeGroundThreePoints(o, 0, 0);
        common_SelectStageRecoveryPoint(o, 0);
        break;
    case 9:
        o->fastFallFlag = 0;
        g_PlayerWork[8] = 0;
        {
            u8 ang = common_slopeRotTable[o->slopeAngle];
            o->state = 1;
            o->substate = 2;
            o->substate2 = 3;
            o->rot = ang;
        }
        break;
#endif
    }
}

/* Start a transition and wait 180 frames before clearing the player flags. */
void common_StartTransitionWait180(Obj *o) {
    switch (o->substate2) {
    case 0:
        if (o->contactState && (o->contactState == 4 || o->contactState == 7)) {
            g_LinkedObj->active = 1;
        }
        if (g_GameState.paused != 1) {
            g_EventLocked = 1;
            g_GameState.paused = 1;
            Seq_PrepareStage(0);
            Seq_PlaySecondary(3);
        }
        o->timer = 180;
        o->depth = -8;
        o->inView = 1;
        o->substate2++;
        break;
    case 1:
        if (--o->timer == 0) {
            g_MushroomEffect = 0;
            g_MouseFormActive = 0;
            if (g_Stage != 10 || g_Area != 0) {
                g_GameState.paused = 2;
            }
            o->substate2++;
        }
        break;
    case 2:
        break;
    }
}

/* Probably: (re)activate the object in a 10-frame heading state, state 1/2/3/0. */
void common_Reactivate10FrameHeading(Obj *o) {
    s32 a = 0x10;
    g_PlayerWork[8] = 0;
    OBJ_INVULN_TIMER(o) = 0x8C;
    o->active = 3;
    o->groundState = 2;
    o->actionId = 1;
#ifndef VERSION_JP
    o->fastFallFlag = 0;
    o->timer = 10;
#endif
    o->rotX = 0;
    if (o->dirFlags & 1) {
        a = 0xF0;
    }
    o->rotY = a;
    o->rot = 0;
#ifdef VERSION_JP
    o->timer = 10;
#endif
    o->state = 1;
    o->substate = 2;
    o->substate2 = 3;
    o->substate3 = 0;
}

/* Probably: apply wind drift, update 0x1 from frame parity unless HUD busy, then apply velocity. */
void common_ApplyWindDriftAndVel(Obj *o) {
    o->xRef->w += g_GameState.windX << 8;
    o->y.w += g_GameState.windY << 8;
    if (g_PlayerWork[8] == 0) {
        o->inView = sp_FrameCount & 1;
    }
    o->xRef->w += o->velX2 << 8;
    o->y.w += o->velY2 << 8;
}

/* Apply horizontal knockback, spin for a timed interval and recover on contact. */
void common_PlayerHorizKnockbackSpin(Obj *o) {
    u8 *h;
    /* Reuse the vertical position register for rotation while keeping facing separate. */
    register s32 facing asm("a0");
    register s32 value asm("v0");

    switch (o->substate2) {
    case 0:
        o->velX2 = (o->dirFlags & 1) ? -512 : 512;
        o->groundState = 1;
        o->velY2 = 0;
        o->padC3 = 0;
        o->timer = 20;
        o->substate2++;
        /* fall through */
    case 1:
        o->inView = 1;
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 46;
        if (*(u16 *)(h + 0x2E) != 46) {
            *(u16 *)(h + 0x2C) = 46;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        Sound_Play(35, 36);
        Sound_PlayGetChannel(31);
        o->groundState = 1;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        o->rot = 0;
        if (o->contactState)
            g_LinkedObj->scriptControl = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->eventFlag = 0;
        o->slopeAngle = 0;
        g_PlayerWork[8] = 0;
        o->depth = -8;
        o->interactFlag = 0;
        o->hitFlag = 0;
        /* A scalar store keeps the health check after the velocity reset. */
        *(s16 *)((u8 *)o + 0x82) = 0;
        o->substate2++;
#ifdef VERSION_JP
        if (o->displayHealth != o->health) {
#else
        if (!sp_ContactBlocked && o->displayHealth != o->health) {
#endif
            o->displayHealth = o->health;
            g_PlayerWork[8] = 1;
            /* Publish health before reading it back for the state change. */
            do {
                g_HudHealth = o->health;
            } while (0);
            if (o->health <= 0) {
                g_EventLocked = 1;
                g_GameState.paused = 1;
                Seq_PrepareStage(0);
                Seq_PlaySecondary(3);
            }
        }
        g_PlayerWork[8] = g_GameState.paused;
        Effect_Spawn(3, o->x.h.i, o->y.h.i, o->z.h.i);
#ifndef VERSION_JP
        Pad_StartVibration(0, 129, 129, 60);
#endif
        break;
    case 2:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        if (Anim_Tick(o)) {
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 16;
            if (*(u16 *)(h + 0x2E) != 16) {
                *(u16 *)(h + 0x2C) = 16;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            o->substate2 = 3;
        }
        break;
    case 3:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        o->xRef->w += o->velX2 * 256;
        value = o->y.w;
        value += o->velY2 * 256;
        facing = o->dirFlags & 1;
        o->y.w = value;
        value = o->rot;
        if (facing)
            value += 16;
        else
            value -= 16;
        value &= 255;
        o->rot = value;
        Anim_Tick(o);
        if (--o->timer <= 0)
            o->substate2++;
        if (!g_PlayerWork[8]) {
            if (o->velY2 > 0) {
                g_PlayerWork[8] = 0;
                o->active = 3;
                OBJ_INVULN_TIMER(o) = 140;
                o->groundState = 2;
                o->actionId = 1;
#ifndef VERSION_JP
                o->fastFallFlag = 0;
                o->timer = 10;
#endif
                o->rotX = 0;
                o->rotY = (o->dirFlags & 1) ? 240 : 16;
                o->rot = 0;
#ifdef VERSION_JP
                o->timer = 10;
#endif
                o->state = 1;
                o->substate = 2;
                o->substate2 = 3;
                o->substate3 = 0;
            }
            if (Coll_ClampOrProbeCeiling(o)) {
                g_PlayerWork[8] = 0;
                o->active = 3;
                OBJ_INVULN_TIMER(o) = 140;
                o->groundState = 2;
                o->actionId = 1;
#ifndef VERSION_JP
                o->fastFallFlag = 0;
                o->timer = 10;
#endif
                o->rotX = 0;
                o->rotY = (o->dirFlags & 1) ? 240 : 16;
                o->rot = 0;
#ifdef VERSION_JP
                o->timer = 10;
#endif
                o->state = 1;
                o->substate = 2;
                o->substate2 = 3;
                o->substate3 = 0;
            }
        }
        break;
    case 4:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        Anim_Tick(o);
        o->velY2 += 64;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->groundState = 0;
            o->dirFlags ^= 1;
            o->substate2++;
            o->substate3 = 0;
        }
        if (!g_PlayerWork[8] && o->velY2 > 0) {
            g_PlayerWork[8] = 0;
            o->active = 3;
            OBJ_INVULN_TIMER(o) = 140;
            o->groundState = 2;
            o->actionId = 1;
#ifndef VERSION_JP
            o->fastFallFlag = 0;
            o->timer = 10;
#endif
            o->rotX = 0;
            o->rotY = (o->dirFlags & 1) ? 240 : 16;
            o->rot = 0;
#ifdef VERSION_JP
            o->timer = 10;
#endif
            o->state = 1;
            o->substate = 2;
            o->substate2 = 3;
            o->substate3 = 0;
        }
        break;
    case 5:
        if (!g_PlayerWork[8])
            o->inView = sp_FrameCount & 1;
        common_PlayerKnockbackAirSpin(o);
        break;
    }
}


/* Count two flags unless the current area or mode suppresses them. */
s32 common_CountUnsuppressedFlags(void) {
    /* Keep the first flag in a separate register while accumulating the result. */
    register s32 count asm("a0");
    s32 first = g_SacredFishActive != 0;

    count = first;
    if (g_EvICantSwim == 0xFF)
        count = first + 1;
    if (g_Stage == 0 && g_Area < 2)
        count = 0;
    if (g_PlayerOutfit == 1)
        count = 0;
    return count;
}

/* Set vertical drift when the player crosses a stage-specific height threshold. */
void common_ApplyStageHeightDrift(Obj *o) {
    s32 above;
    /* Hold the threshold in v1 while v0 reads the player height. */
    register s32 height asm("v1");

    if ((o->substate >= 61 && o->substate <= 62) || (o->substate >= 66 && o->substate <= 67) ||
        o->substate == 68 || (o->substate >= 71 && o->substate <= 72))
        return;
    switch (g_Stage) {
    case 0:
        if (g_Area != 5)
            return;
        o->waterSurfaceY = -256;
        #ifdef VERSION_JP
        if ((u32)((u16)o->xRef->h.i - 236) >= 454)
#else
        if ((u32)((u16)o->xRef->h.i - 236) >= 460)
#endif
            return;
        above = o->y.h.i <= -256;
        goto drift;
    case 1:
        if (g_Area != 2)
            return;
        o->waterSurfaceY = -177;
        if ((u32)((u16)o->xRef->h.i - 296) >= 1504)
            return;
        above = o->y.h.i <= -177;
        goto drift;
    case 4:
    case 12:
        switch (g_Area) {
        case 4:
            o->waterSurfaceY = -19;
            if ((u32)((u16)o->xRef->h.i - 47) >= 249)
                return;
            above = o->y.h.i <= -19;
            break;
        case 6:
            o->waterSurfaceY = -57;
            if ((u32)((u16)o->xRef->h.i - 135) >= 415)
                return;
            above = o->y.h.i <= -57;
            break;
        case 7:
            o->waterSurfaceY = -29;
            if ((u32)((u16)o->xRef->h.i - 151) >= 445)
                return;
            above = o->y.h.i <= -29;
            break;
        case 8:
            o->waterSurfaceY = -163;
            if ((u16)(o->xRef->h.i + 16) >= 148)
                return;
            above = o->y.h.i <= -163;
            break;
        case 16:
            height = -22;
            o->waterSurfaceY = height;
            above = o->y.h.i <= -22;
            break;
        default:
            return;
        }
        goto drift;
    case 10:
        switch (g_Area) {
        case 1:
        case 5:
            /* Store the threshold before loading the area flag. */
            do {
                o->waterSurfaceY = -228;
            } while (0);
            if (g_X10CameraEventPhase == 4) {
                above = o->y.h.i <= -228;
            } else {
                o->pad9F[2] = 0;
                return;
            }
            break;
        case 3:
        case 7:
            if ((u32)((u16)o->xRef->h.i - 113) >= 1830)
                return;
            if (g_EvilPigsDefeated & 64) {
                height = -140;
                o->waterSurfaceY = height;
                above = o->y.h.i <= -140;
            } else {
                height = -960;
                o->waterSurfaceY = height;
                above = o->y.h.i <= -960;
            }
            break;
        default:
            return;
        }
    drift:
        if (above) {
            g_WindVelX = 0;
            g_WindVelY = 0;
        } else {
            g_WindVelX = 0;
            g_WindVelY = -64;
        }
        break;
    case 14:
        if (g_Area != 2)
            return;
        o->y.h.i = -228;
        g_WindVelX = 0;
        g_WindVelY = -64;
        return;
    default:
        return;
    }
}

/* Select a value by mode, stage and horizontal position in stage ten. */
s16 common_SelectStage10ZoneValue(Obj *o) {
    s16 value;
    switch (g_PlayerOutfit & 3) {
    case 0:
        value = 1;
        if (*(s32 *)&g_Stage == 0x20003)
            value = 2;
#ifdef VERSION_JP
        if (*(s32 *)&g_Stage == 10)
            value = o->xRef->h.i < 3200 ? 2 : 0;
        if (*(s32 *)&g_Stage == 0x3000A)
            value = 2;
#else
        if (*(s32 *)&g_Stage == 10)
            value = o->xRef->h.i < 3200 ? 2 : 0;
        if (*(s32 *)&g_Stage == 0x3000A)
            value = 2;
#endif
        break;
    case 1:
        value = 2;
        if (*(s32 *)&g_Stage == 0x20000)
            value = 1;
        if (*(s32 *)&g_Stage == 0x30001)
            value = 1;
        if (*(s32 *)&g_Stage == 0x20003)
            value = 0;
        if (*(s32 *)&g_Stage == 10 && o->xRef->h.i > 3200)
            value = 0;
        if (*(s32 *)&g_Stage == 0x3000A)
#ifdef VERSION_JP
            value = 0;
#else
            value = 2;
#endif
        break;
    case 2:
        value = 0;
        if (*(s32 *)&g_Stage == 0x20000)
            value = 1;
        if (*(s32 *)&g_Stage == 0x30001)
            value = 1;
        if (*(s32 *)&g_Stage == 0x20003)
            value = 6;
        if (*(s32 *)&g_Stage == 10 && o->xRef->h.i < 3200)
            value = 2;
        if (*(s32 *)&g_Stage == 0x3000A)
            value = 1;
        break;
    case 3:
        value = 2;
        if (*(s32 *)&g_Stage == 0x20003)
            value = 4;
        if (*(s32 *)&g_Stage == 10 && o->xRef->h.i < 3200)
            value = 4;
        if (*(s32 *)&g_Stage == 0x3000A)
            value = 4;
        break;
    }
    return value;
}

/* Select a recovery point by stage and area and apply the damage or drift state. */
void common_SelectStageRecoveryPoint(Obj *o, s32 damage) {
    s16 drift = 0;

    if (!(o->active & 1))
        return;
    common_ApplyStageHeightDrift(o);
    if (!o->pad9F[2])
        return;
    switch (o->pad9F[2]) {
    case 1:
        switch (g_Stage) {
        case 0:
            if (o->xRef2->h.i == 90) {
                if (o->xRef->h.i > 1600) {
                    *(s16 *)&OBJ_PAD_E4(o)[10] = 2597;
                    *(s16 *)&OBJ_PAD_E4(o)[14] = -513;
                }
            } else if (o->xRef->h.i >= 2911) {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 2914;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -444;
            } else if (o->xRef->h.i >= 2791) {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 2792;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -408;
            } else if (o->xRef->h.i >= 2651) {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 2643;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -416;
            }
            break;
        case 1:
            if (g_Area == 3) {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 1223;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -528;
            }
            break;
        case 3:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            if (o->active == 1) {
                o->dirFlags = 0;
                Contact_DecTimer98((u8 *)o, common_SelectStage10ZoneValue(o));
                o->active = 2;
                o->state = 2;
                o->substate = 0;
                o->substate2 = 0;
            }
            o->pad9F[2] = 0;
            return;
        case 9:
            if (!g_Area) {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 3796;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -507;
            }
            break;
        case 10:
            switch (g_Area) {
            case 0: case 4:
                if (g_AreaEntry == 3) {
                    if (o->xRef2->h.i == 90) {
                        if (o->xRef->h.i >= 2781) {
                            *(s16 *)&OBJ_PAD_E4(o)[10] = 2810;
                            *(s16 *)&OBJ_PAD_E4(o)[14] = -200;
                        } else {
                            *(s16 *)&OBJ_PAD_E4(o)[10] = 2596;
                            *(s16 *)&OBJ_PAD_E4(o)[14] = -88;
                        }
                    } else {
                        *(s16 *)&OBJ_PAD_E4(o)[10] = 2534;
                        *(s16 *)&OBJ_PAD_E4(o)[14] = -300;
                    }
                } else {
                    if (o->xRef2->h.i == 90) {
                        if (o->xRef->h.i >= 2781) {
                            *(s16 *)&OBJ_PAD_E4(o)[10] = 2600;
                            *(s16 *)&OBJ_PAD_E4(o)[14] = -92;
                        } else {
                            *(s16 *)&OBJ_PAD_E4(o)[10] = 1746;
                            *(s16 *)&OBJ_PAD_E4(o)[14] = -192;
                        }
                    } else {
                        *(s16 *)&OBJ_PAD_E4(o)[10] = 1740;
                        *(s16 *)&OBJ_PAD_E4(o)[14] = -82;
                    }
                }
                break;
            case 3: case 7:
                if (!(g_EvilPigsDefeated & 64))
                    goto hit;
                if (o->xRef->h.i < 770) {
                    *(s16 *)&OBJ_PAD_E4(o)[10] = 716;
                    *(s16 *)&OBJ_PAD_E4(o)[14] = -1056;
                } else if (o->xRef->h.i < 1150) {
#ifdef VERSION_EU
                    *(s16 *)&OBJ_PAD_E4(o)[10] = 1098;
                    *(s16 *)&OBJ_PAD_E4(o)[14] = -1044;
#else
                    *(s16 *)&OBJ_PAD_E4(o)[10] = 1112;
                    *(s16 *)&OBJ_PAD_E4(o)[14] = -940;
#endif
                } else if (o->xRef->h.i < 1620) {
                    *(s16 *)&OBJ_PAD_E4(o)[10] = 1425;
                    *(s16 *)&OBJ_PAD_E4(o)[14] = -1076;
                } else {
                    *(s16 *)&OBJ_PAD_E4(o)[10] = 1931;
                    *(s16 *)&OBJ_PAD_E4(o)[14] = -948;
                }
                break;
            }
            break;
        case 14:
            if (g_Area == 2)
                break;
            if (g_InputLocked)
                return;
        hit:
#ifndef VERSION_JP
            o->padCD[0] = 0;
            o->padCD[1] = 0;
#endif
            if (o->active == 1) {
                Contact_DecTimer98((u8 *)o, 2);
                o->active = 2;
                o->state = 2;
                o->substate = 0;
                o->substate2 = 0;
            }
            o->pad9F[2] = 0;
            return;
        }
        break;
    case 2: {
        /* Keep the flag sum in a0 and copy it to v0 before the halfword test. */
        register s32 count asm("a0");
        register s32 result asm("v0");
        s32 first = g_SacredFishActive != 0;

        count = first;
        if (g_EvICantSwim == 255)
            count = first + 1;
        if (!g_Stage && g_Area < 2)
            count = 0;
        if (g_PlayerOutfit == 1)
            count = 0;
        result = count;
        drift = result;
        if (result)
            goto check;
#ifndef VERSION_JP
        o->fastFallFlag = 2;
#endif
        switch (g_Stage) {
        case 0:
            if (g_Area == 5) {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 210;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -303;
            } else if (o->xRef2->h.i == 90) {
                if (o->xRef->h.i <= 1600) {
                    *(s16 *)&OBJ_PAD_E4(o)[10] = 1202;
                    *(s16 *)&OBJ_PAD_E4(o)[14] = -276;
                }
            } else {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 1202;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -235;
            }
            break;
        case 1:
            if (g_Area == 2) {
                *(s16 *)&OBJ_PAD_E4(o)[10] = 1394;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -272;
            }
            break;
        case 4:
            switch (g_Area) {
            case 6:
                *(s16 *)&OBJ_PAD_E4(o)[10] = 111;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -116;
                break;
            case 7:
                *(s16 *)&OBJ_PAD_E4(o)[10] = 136;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -84;
                break;
            case 8:
                *(s16 *)&OBJ_PAD_E4(o)[10] = 143;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -188;
                break;
            case 16:
                *(s16 *)&OBJ_PAD_E4(o)[10] = 45;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -72;
                break;
            case 14:
                return;
            }
            break;
        case 10:
            switch (g_Area) {
            case 3: case 7:
                *(s16 *)&OBJ_PAD_E4(o)[10] = 95;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -1036;
                break;
            case 1: case 5:
                *(s16 *)&OBJ_PAD_E4(o)[10] = 180;
                *(s16 *)&OBJ_PAD_E4(o)[14] = -232;
                break;
            }
            break;
        }
        break;
    }
    case 3:
        switch (g_Stage) {
        case 4:
            break;
        case 14:
            return;
        }
        break;
    }
    if (drift) {
    check:
        if (o->state == 2)
            return;
        if ((o->substate >= 61 && o->substate <= 62) || (o->substate >= 66 && o->substate <= 67) ||
            o->substate == 68 || (o->substate >= 71 && o->substate <= 72))
            return;
        o->state = 1;
        o->substate = 61;
#ifndef VERSION_JP
        o->padCD[0] = 0;
        o->padCD[1] = 0;
#endif
        o->substate2 = 0;
        g_WindVelX = 0;
        g_WindVelY = -64;
        o->pad9F[2] = 0;
        Sound_Play2(14, 127);
        return;
    }
    if (o->active == 1 && damage) {
        Contact_DecTimer98((u8 *)o, common_SelectStage10ZoneValue(o));
#ifdef VERSION_JP
        if (o->displayHealth != o->health) {
#else
        if (!sp_ContactBlocked && o->displayHealth != o->health) {
#endif
            o->displayHealth = o->health;
            g_PlayerWork[8] = 1;
            /* Publish health before testing the updated value. */
            do {
                g_HudHealth = o->health;
            } while (0);
            if (o->health <= 0) {
                g_EventLocked = 1;
                g_GameState.paused = 1;
                Seq_PrepareStage(0);
                Seq_PlaySecondary(3);
            }
        }
    }
#ifndef VERSION_JP
    Pad_StartVibration(0, 129, 129, 60);
#endif
    o->active = 3;
    o->auxFlag = 1;
#ifndef VERSION_JP
    o->padCD[0] = 0;
    o->padCD[1] = 0;
#endif
    o->pad9F[2] = 0;
    o->state = 2;
    o->substate = 2;
    o->substate2 = 0;
    o->substate3 = 0;
    if (g_GameState.paused) {
#ifdef VERSION_JP
        o->timer = 120;
#else
        o->timer = 180;
#endif
        *(u16 *)(g_PlayerWork + 44) = 47;
        {
            CommonAnimations table = common_defaultAnims;
            o->anim = table.animation[*(u16 *)(g_PlayerWork + 44)];
        }
        Anim_Step(o, 1);
        o->substate2 = 2;
    }
}

extern u8 g_EvTearsFromAFlower, g_TearsFlowerFlag, g_TearsFlowerState;
void common_SpawnEightColorParticles(s32 color);
void Player_SpawnShadowEffect(void);

/* Reset player movement and select the next action from the pending event. */
void common_PlayerApplyPendingEvent(Obj *o) {
    u8 *h;

    switch (o->substate2) {
    case 0:
#ifndef VERSION_JP
        o->padCD[0] = 0;
        o->padCD[1] = 0;
#endif
        o->interactFlag = 0;
        o->actionFlag = 0;
        o->eventFlag = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->timer2 = 0;
#ifdef VERSION_JP
        o->pad9F[2] = 0;
#endif
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        g_PlayerWork[8] = 0;
        o->groundState = 0;
        o->inView = 1;
#ifndef VERSION_JP
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
#endif
        if ((*(u32 *)&g_Stage & 0x3FFFF) != 0x3000A) {
            o->anim = g_PlayerIdleAnim;
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 46) = 65535;
            *(u16 *)(g_PlayerWork + 40) = 65535;
            *(u16 *)(g_PlayerWork + 42) = 65535;
        }
        o->substate2++;
        /* fall through */
    case 1: {
        u32 *stage;
        s32 color;
        if (!OBJ_INVULN_TIMER(o))
            o->active = 1;
        o->state = 1;
        o->substate = 0;
        o->substate2 = 0;
        if ((*(u32 *)&g_Stage & 0x3FFFF) == 0x3000A) {
            s16 height = -960;
            if (g_EvilPigsDefeated & 64)
                height = -140;
            if (o->y.h.i > height) {
                o->state = 1;
                o->substate = 62;
                o->substate2 = 0;
            }
        }
#ifndef VERSION_JP
        stage = (u32 *)&g_Stage;
        if (*stage == 0x2000E) {
            o->state = 1;
            o->substate = 62;
            o->substate2 = 0;
        }
#endif
#ifdef VERSION_JP
        do { o->rot = common_slopeRotTable[o->slopeAngle]; } while (0);
#else
        o->rot = common_slopeRotTable[o->slopeAngle];
#endif
#ifndef VERSION_JP
        color = ((u8 *)o)[0xD3];
        if (color <= 100) {
            if (color >= 98) {
                common_SpawnEightColorParticles(color - 98);
                ((u8 *)o)[0xD3] = 0;
                if (o->pad9F[2] == 2) {
                    o->pad9F[2] = 0;
                } else if (*stage != 0x2000E) {
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                    o->state = 1;
                    o->substate = 48;
                    o->substate2 = 3;
                    o->timer = 80;
                }
            }
        }
        o->pad9F[2] = 0;
#endif
        if (!g_ItemUseActive)
            break;
        OBJ_USED_ITEM_ID(o) = g_ActiveItemId;
        switch (g_ActiveItemId) {
        case 4:
            g_ItemUseActive = 0;
            g_PlayerTempFlags[0] = 3;
            h = g_PlayerWork;
            goto idle;
#ifdef VERSION_JP
        case 117:
        case 125:
            Inventory_Remove(g_ActiveItemId, 1);
            break;
#else
        case 125:
            Inventory_Remove(g_ActiveItemId, 1);
            break;
        case 117:
            g_InputLocked = 1;
            g_EventLocked = 1;
            Inventory_Remove(g_ActiveItemId, 1);
            break;
#endif
        case 3:
            if (g_Stage)
                break;
            h = g_PlayerWork;
        idle:
            *(u16 *)(h + 0x2C) = 0;
            if (*(u16 *)(h + 0x2E) != 0) {
                *(u16 *)(h + 0x2C) = 0;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            goto freeze;
        case 9:
            g_ItemUseActive = 0;
            g_MushroomEffect = 0;
            Inventory_Remove(g_ActiveItemId, 1);
            break;
        case 10:
            g_ItemUseActive = 0;
            if (*(u32 *)&g_Stage == 0x30001 && g_EvSomethingsCookin < 3)
                Prop_SpawnSubtypeOverlayWithProg(1, o->x.h.i, o->y.h.i, o->z.h.i);
            break;
        case 18:
            g_ItemUseActive = 0;
            if (*(u32 *)&g_Stage == 1 && g_EvSomethingsCookin < 2 &&
                (u32)((u16)o->xRef->h.i - 1867) < 240) {
                Prop_SpawnSubtypeOverlayWithProg(2, o->x.h.i, o->y.h.i, o->z.h.i);
                goto freeze;
            }
            break;
        case 5: case 124: case 151: case 152: {
#ifdef VERSION_JP
            o->state = 5;
            o->substate = 5;
            o->substate3 = 1;
            o->substate2 = 0;
            o->scale = 1;
            break;
#else
            u8 one;

            /* Keep the byte flag live across the action change. */
            do { one = 1; } while (0);
            g_PlayerControlMode = 3;
            g_InputLocked = one;
            g_EventLocked = one;
            o->state = 5;
            o->substate = 5;
            o->substate2 = 0;
            o->substate3 = one;
            o->scale = 1;
            break;
#endif
        }
        case 7:
#ifndef VERSION_JP
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerControlMode = 3;
#endif
            o->state = 5;
            o->substate = 5;
            o->substate2 = 0;
            o->substate3 = 0;
            Inventory_Remove(g_ActiveItemId, 1);
            o->scale = 1;
            break;
        case 16:
            g_ItemUseActive = 0;
            if (g_EvLeafButterflies != 255) {
                g_EventLocked = 1;
                g_InputLocked = 1;
                g_TearsFlowerFlag = 1;
            }
            break;
#ifndef VERSION_JP
        case 130:
            o->statusFlags |= 128;
            switch (g_MushroomEffect) {
            case 1:
                o->substate = 42;
                break;
            case 2:
                o->substate = 43;
                break;
            }
            o->substate2 = 0;
            break;
#endif
        case 60:
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 0;
            if (*(u16 *)(h + 0x2E) != 0) {
                *(u16 *)(h + 0x2C) = 0;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            break;
        case 17:
            g_EvWheredTheLightsGo = 4;
            Inventory_Remove(g_ActiveItemId, 1);
            g_ItemUseActive = 0;
            break;
            g_ItemUseActive = 0;
            break;
        case 20:
            Player_SpawnShadowEffect();
            /* fall through */
        case 63: case 154:
            g_ItemUseActive = 0;
            break;
        case 141:
            g_ItemUseActive = 0;
            Inventory_Remove(g_ActiveItemId, 1);
            g_TearsFlowerState = 3;
            break;
        case 13: case 138:
        freeze:
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
            break;
        case 92:
            h = g_PlayerWork;
            *(u16 *)(h + 0x2C) = 0;
            if (*(u16 *)(h + 0x2E) != 0) {
                *(u16 *)(h + 0x2C) = 0;
                common_SetAnimFromStatus(o);
                Anim_Step(o, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            g_InputLocked = 1;
            g_EventLocked = 1;
            break;
        case 12:
            g_ItemUseActive = 0;
            if (*(u32 *)&g_Stage == 9 && g_EvTearsFromAFlower != 255)
                Prop_SpawnSubtypeOverlayWithProg(0, o->x.h.i, o->y.h.i, o->z.h.i);
            break;
        case 14:
            o->interactFlag = 0;
            o->actionFlag = 0;
            o->groundState = 1;
            o->inView = 1;
            o->eventFlag = 0;
            o->active = 4;
            o->scale = 1;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->rot = 0;
            o->timer = 30;
            o->timer2 = 0;
            if (o->actionId >= 2) {
                g_HeldObj = g_PlayerThrownObj;
                g_HeldObj->state = 2;
                g_HeldObj->substate = 2;
                g_HeldObj->substate2 = 0;
            }
            CLEAR_HOLD_STATE(o);
            o->auxFlag = 1;
            o->wallFlags = 0;
            o->auxParamA = 0;
            OBJ_ACTIVE_WEAPONS(o) = 0;
            g_PlayerWork[0] = 0;
            g_PlayerControlMode = 3;
            g_InputLocked = 1;
            g_EventLocked = 1;
            o->substate = 48;
            o->rot = 0;
            o->state = 1;
            o->substate2 = 2;
            break;
        }
        break;
    }
    case 2:
        break;
#ifndef VERSION_JP
    case 3:
        if (--o->timer <= 0) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
#endif
    }
}

s32 Coll_ProbeThreePoints(Obj *, s16);
void common_PlayerSwingSpinGrab(Obj *);
void common_StageHook1Or10(Obj *);
void common_AlignLinkedDispatchType(Obj *);
void common_PositionHeldDispatchType(Obj *);
void common_ResetMotionDispatchLinked(Obj *);
void common_TimedMoveAnim40Or60(Obj *);
void common_TimedMoveAnimRestore(Obj *);
void common_StageHook3Or4(Obj *);
void common_PlayerSlideInitAndInput(Obj *);
void common_SlideFallAndLandJump(Obj *);
void common_SlideDescentUpdate(Obj *);
void common_DepthMove120AfterFlag(Obj *);
void common_DepthJumpAlignLane(Obj *);
void common_DepthMoveByStage(Obj *);
void common_JumpAdjacentDepthPlane(Obj *);
void common_HeldDirHorizMove(Obj *);
void common_PlayerClimbUpdate(Obj *);
void common_TimedAnimSnapDepthLane(Obj *);
void common_FollowHeldRestoreChain(Obj *);
void common_SwingHeldObj12Frames(Obj *);
void common_AttachClimbChangeSides(Obj *);
void common_SelectEightDir10Ticks(Obj *);
void common_PlayerFlySteerAndBoost(Obj *);
void common_PlayerFlyFrameSteer(Obj *);
void common_LaunchUpSwitchDescentPose(Obj *);
void common_SlowJumpRotToLinked(Obj *);
void common_AccelUpToDescentPose(Obj *);
/* Area-specific action handlers share addresses across overlays. */
void x14_FlipFacingLaunchPlayerApply(Obj *);
void x10_StartFlightUpdateContactMotion(Obj *);
void x10_UpdateFlightCheckingContactVert(Obj *);
void x10_FollowRotLinkMoveUp(Obj *);
void x09_RotCarrierRespondInputTurn(Obj *);
void x04_HoldEventFlagAnim41(Obj *);
void x04_ShakeObjFallsRetryHigh(Obj *);
void x09_RideCarrierObjOnEntry(Obj *);
void x09_JumpOffCarrierCheckContact(Obj *);
void x03_LaunchObjRotInFlight(Obj *);
void x09_MoveCarrierProbingAheadContact(Obj *);
void x03_LaunchSidewaysRotTwentyTicks(Obj *);
void x03_StartActionAdvanceCountdownRot(Obj *);
void x01_SelectFallingAnimUpdateVert(Obj *);
void x01_StartEffectUpdateMoveAccept(Obj *);
void x01_MoveEnterAction22On(Obj *);
void x01_Descend32TicksCheckGround(Obj *);
void x01_FollowRotLinkMoveUp(Obj *);
void x00_LaunchObjSlowHorizMove(Obj *);
void x00_RotFacingUpdateContactStates(Obj *);
void x01_CheckLaunchInputReturnMove(Obj *);

/* Read directional input for the current player action and dispatch its update. */
void common_PlayerDispatchAction(Obj *o) {
    s32 angle, distance;
    /* Keep the signed distance and unsigned delta separate so GCC preserves
       each action's turn calculation and shares only the final stores. */
    register u32 diff asm("v0");
    register u32 delta asm("a1");
    s16 skip;

    switch (o->substate) {
    case 0:
        /* Finish the flag update before the separate volatile pad reads. */
        do { g_PlayerControlMode = 1; } while (0);
        {
            u16 f = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            volatile u16 *pad2;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x20)) {
                o->dirFlags = 0;
            } else if (*pad & JP_PAD(0x80)) {
                o->dirFlags = 1;
            } else {
                o->dirFlags = f | 2;
            }
            pad2 = g_PadHeld;
            if (*pad2 & JP_PAD(0x10)) {
                o->dirFlags |= 8;
            }
            if (*pad2 & JP_PAD(0x40)) {
                o->dirFlags |= 4;
            }
        }
        common_PlayerStandingUpdate(o);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        common_ContactResponseOrFall(o);
        break;
    case 1:
        do { g_PlayerControlMode = 1; } while (0);
        {
            u16 f = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            volatile u16 *pad2;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x20)) {
                o->dirFlags = 0;
            } else if (*pad & JP_PAD(0x80)) {
                o->dirFlags = 1;
            } else {
                o->dirFlags = f | 2;
            }
            pad2 = g_PadHeld;
            if (*pad2 & JP_PAD(0x10)) {
                o->dirFlags |= 8;
            }
            if (*pad2 & JP_PAD(0x40)) {
                o->dirFlags |= 4;
            }
            common_PlayerRunAndWallUpdate(o);
            if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
                g_PlayerControlMode = 0;
#endif
                o->groundState = 1;
                o->interactFlag = 0;
#ifndef VERSION_JP
                o->padCD[0] = 0;
                o->padCD[1] = 0;
#endif
                if ((g_AbilityFlags & 64) && (*pad2 & sp_BtnConfirm))
                    o->eventFlag = 1;
                o->substate = 2;
                o->substate2 = 0;
            }
        }
        common_HandleButtonByHoldMode(o, 0);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        common_ContactResponseOrFall(o);
        break;
    case 2:
        {
            u16 f = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x20)) {
                o->dirFlags = 0;
            } else if (*pad & JP_PAD(0x80)) {
                o->dirFlags = 1;
            } else {
                o->dirFlags = f | 2;
            }
        }
        common_PlayerAirborneUpdateA(o);
        if (o->actionId != 2 && o->substate == 2 && !o->contactState)
            common_HandleButtonByHoldMode(o, 1);
        break;
    case 3:
        common_PlayerHeldDirAction(o);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
#ifndef VERSION_JP
        if (o->actionId >= 2)
            break;
#endif
        common_ContactResponseOrFall(o);
        break;
    case 4:
        if (!o->wallFlags) {
            u16 facing = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            o->dirFlags = facing;
            if (*pad & JP_PAD(16)) {
                if (*pad & JP_PAD(128))
                    o->dirFlags = 5;
                else if (*pad & JP_PAD(32))
                    o->dirFlags = 4;
                else
                    o->dirFlags = facing ? 7 : 6;
            } else if (*pad & JP_PAD(128)) {
                o->dirFlags = 3;
            } else if (*pad & JP_PAD(32)) {
                o->dirFlags = 2;
            } else {
                o->dirFlags = facing ? 3 : 2;
            }
            g_PlayerWork[7] = o->dirFlags;
        }
        common_PlayerAirborneUpdateB(o);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        break;
    case 5:
        common_PlayerSwingSpinGrab(o);
        break;
    case 6:
        common_PlayerSwingMovingTarget(o);
        break;
    case 7:
        common_PlayerSwingHeldObj(o);
        break;
    case 8:
        common_SwingHeldObj12Frames(o);
        break;
    case 9:
        common_PlayerLaunchAndGrabCheck(o);
        break;
    case 10:
        {
            u16 facing = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            o->dirFlags = facing;
            if (*pad & JP_PAD(16)) {
                if (*pad & JP_PAD(128))
                    o->dirFlags = 5;
                else if (*pad & JP_PAD(32))
                    o->dirFlags = 4;
                else
                    o->dirFlags = facing ? 7 : 6;
            } else if (*pad & JP_PAD(128)) {
                o->dirFlags = 1;
            } else if (*pad & JP_PAD(32)) {
                o->dirFlags = 0;
            } else {
                o->dirFlags = facing ? 3 : 2;
            }
        }
        common_PlayerJumpHoldUpdate(o);
        break;
    case 11:
        common_PlayerJumpRotOrFall(o);
        break;
    case 12:
        common_PlayerSwingSavedPos(o);
        break;
    case 13:
        common_PlayerClimbUpdate(o);
        break;
    case 14:
        common_AlignLinkedDispatchType(o);
        break;
    case 15:
        common_PositionHeldDispatchType(o);
        break;
    case 16:
        common_SlideFallAndLandJump(o);
        break;
    case 17:
        common_DepthJumpAlignLane(o);
        break;
    case 18:
        common_JumpAdjacentDepthPlane(o);
        break;
    case 19:
        g_PlayerControlMode = 1;
        common_PlayerSlideInitAndInput(o);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        break;
    case 21:
        common_TimedAnimSnapDepthLane(o);
        break;
    case 23:
        x00_RotFacingUpdateContactStates(o);
        break;
    case 24:
        common_FollowHeldRestoreChain(o);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        break;
    case 27:
        common_SlideDescentUpdate(o);
        break;
    case 28:
        do { g_PlayerControlMode = 1; } while (0);
        {
            u16 f = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            volatile u16 *pad2;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x20)) {
                o->dirFlags = 0;
            } else if (*pad & JP_PAD(0x80)) {
                o->dirFlags = 1;
            } else {
                o->dirFlags = f | 2;
            }
            pad2 = g_PadHeld;
            if (*pad2 & JP_PAD(0x10)) {
                o->dirFlags |= 8;
            }
            if (*pad2 & JP_PAD(0x40)) {
                o->dirFlags |= 4;
            }
        }
        common_HeldDirHorizMove(o);
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            o->groundState = 1;
            o->padC3 = 0;
            o->substate = 2;
            o->substate2 = 0;
        }
        common_HandleButtonByHoldMode(o, 0);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        common_ContactResponseOrFall(o);
        break;
    case 29:
        common_PlayerResetOrDropForward(o);
        break;
    case 30:
        x01_CheckLaunchInputReturnMove(o);
        break;
    case 31:
        g_PlayerControlMode = 1;
        x01_StartEffectUpdateMoveAccept(o);
        common_HandleButtonByHoldMode(o, 0);
        break;
    case 32:
        common_DepthMove120AfterFlag(o);
        break;
    case 33:
        x01_SelectFallingAnimUpdateVert(o);
        break;
    case 34:
        x01_FollowRotLinkMoveUp(o);
        break;
    case 36:
        x09_RotCarrierRespondInputTurn(o);
        break;
    case 37:
        x09_MoveCarrierProbingAheadContact(o);
        break;
    case 38:
        x09_RideCarrierObjOnEntry(o);
        break;
    case 39:
        x09_JumpOffCarrierCheckContact(o);
        break;
    case 40:
        x01_MoveEnterAction22On(o);
        break;
    case 41:
        x01_Descend32TicksCheckGround(o);
        break;
    case 42:
        common_TimedMoveAnim40Or60(o);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        common_ContactResponseOrFall(o);
        break;
    case 43:
        common_TimedMoveAnimRestore(o);
        angle = o->rot;
        diff = (u8)(common_slopeRotTable[o->slopeAngle] - angle);
        do { distance = diff; } while (0);
        delta = diff;
        if (distance) {
            diff = delta < 128;
            if (diff) {
                if ((diff = distance < 4) == 0)
                    o->rot = diff = angle + 4;
                else if ((diff = distance < 2))
                    o->rot = diff = angle + 1;
                else
                    o->rot = diff = angle + 2;
            } else {
                if (distance < 253)
                    o->rot = diff = angle - 4;
                else if ((diff = distance < 255))
                    o->rot = diff = angle - 2;
                else
                    o->rot = diff = angle - 1;
            }
            o->rot = *(u8 *)&o->rot;
        }
        common_ContactResponseOrFall(o);
        break;
    case 46:
        common_StageHook1Or10(o);
        break;
    case 35: case 47:
        common_AttachClimbChangeSides(o);
        break;
    case 48:
        common_PlayerApplyPendingEvent(o);
        break;
    case 49:
        common_DepthMoveByStage(o);
        break;
    case 50:
        common_PlayerSwingArcUpdate(o);
        break;
    case 51:
        x03_LaunchObjRotInFlight(o);
        break;
    case 52:
        x03_LaunchSidewaysRotTwentyTicks(o);
        break;
    case 53:
        x00_LaunchObjSlowHorizMove(o);
        break;
    case 54:
        x03_StartActionAdvanceCountdownRot(o);
        break;
    case 55:
        common_LookupLaunchSpeedByAngle(o);
        if (o->actionId != 2 && o->substate == 55 && !o->contactState)
            common_HandleButtonByHoldMode(o, 1);
        break;
#ifdef VERSION_JP
    case 57:
        {
            u16 f = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x20)) {
                o->dirFlags = 0;
            } else if (*pad & JP_PAD(0x80)) {
                o->dirFlags = 1;
            } else {
                o->dirFlags = f | 2;
            }
        }
        common_PlayerState57Jp(o);
        if (o->actionId != 2 && o->substate == 57 && !o->contactState)
            common_HandleButtonByHoldMode(o, 1);
        break;
#endif
    case 58:
        x04_ShakeObjFallsRetryHigh(o);
        break;
    case 59:
        x04_HoldEventFlagAnim41(o);
        break;
    case 60:
        common_StageHook3Or4(o);
        break;
    case 61:
        g_PlayerControlMode = 1;
        common_PlayerFlySteerAndBoost(o);
        break;
    case 62:
        g_PlayerControlMode = 1;
        common_SelectEightDir10Ticks(o);
        common_PlayerFlyFrameSteer(o);
        break;
    case 63:
        {
            u16 f = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x20)) {
                o->dirFlags = 0;
            } else if (*pad & JP_PAD(0x80)) {
                o->dirFlags = 1;
            } else {
                o->dirFlags = f | 2;
            }
        }
        x10_StartFlightUpdateContactMotion(o);
        break;
    case 64:
        common_PlayerCountStruggleInput(o);
        break;
    case 65:
        {
            u16 facing = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            o->dirFlags = facing;
            if (*pad & JP_PAD(16)) {
                if (*pad & JP_PAD(128))
                    o->dirFlags = 5;
                else if (*pad & JP_PAD(32))
                    o->dirFlags = 4;
                else
                    o->dirFlags = facing ? 7 : 6;
            } else if (*pad & JP_PAD(128)) {
                o->dirFlags = 1;
            } else if (*pad & JP_PAD(32)) {
                o->dirFlags = 0;
            } else {
                o->dirFlags = facing ? 3 : 2;
            }
        }
        x10_UpdateFlightCheckingContactVert(o);
        break;
    case 67:
        {
            u16 f = o->dirFlags & 1;
            volatile u16 *pad = g_PadHeld;
            o->dirFlags = f;
            if (*pad & JP_PAD(0x20)) {
                o->dirFlags = 0;
            } else if (*pad & JP_PAD(0x80)) {
                o->dirFlags = 1;
            } else {
                o->dirFlags = f | 2;
            }
        }
        common_LaunchUpSwitchDescentPose(o);
        if (o->actionId != 2 && o->substate == 67 && !o->contactState)
            common_HandleButtonByHoldMode(o, 1);
        break;
    case 68:
        common_SlowJumpRotToLinked(o);
        break;
    case 69:
        common_AccelUpToDescentPose(o);
        break;
    case 70:
        x10_FollowRotLinkMoveUp(o);
        break;
    case 71:
        x14_FlipFacingLaunchPlayerApply(o);
        break;
    case 72:
        common_ResetMotionDispatchLinked(o);
        break;
    case 22: case 73:
        common_PlayerVerticalLaunch(o);
        break;
    case 99:
        switch (o->substate2) {
        case 0:
            o->timer = 60;
            o->substate2++;
            /* fall through */
        case 1:
            if (--o->timer <= 0) {
                o->state = 1;
                o->substate = 0;
                o->substate2 = 0;
                o->substate3 = 0;
                o->active = 1;
                g_PlayerControlMode = 0;
                g_GameplayActive = 1;
            }
            break;
        }
        break;
    }
    skip = 0;
    o->padA8[0] = 0;
    o->ceilingHitSide = 0;
    if (!o->contactState && o->state == 5) {
        skip = o->substate == 64;
        if (o->substate == 65)
            skip++;
        if (o->substate == 101)
            skip++;
    }
    if (!skip)
        Coll_ProbeAwayFromCam(o);
    if (!sp_ContactBlocked)
        common_SelectStageRecoveryPoint(o, 1);
    Coll_ProbeThreePoints(o, 4);
}

void common_PlayerHurtFallSequence(Obj *);
void common_PlayerFallRespawn(Obj *);
void common_StartTransitionWait180(Obj *);
void common_PlayerHorizKnockbackSpin(Obj *);

/* Dispatch the substate and skip the final update for two state-five modes. */
void common_PlayerDispatchSubstate(Obj *o) {
    /* Keep the first comparison separate from the final skip count. */
    register s32 skip asm("a0");

    switch (o->substate) {
    case 0:
        common_PlayerDamageKnockback(o);
        break;
    case 1:
        common_PlayerHurtFallSequence(o);
        break;
    case 2:
        common_PlayerFallRespawn(o);
        break;
    case 3:
        common_StartTransitionWait180(o);
        break;
    case 4:
        common_PlayerHorizKnockbackSpin(o);
        break;
    }
    skip = 0;
    o->padA8[0] = 0;
    o->ceilingHitSide = 0;
    if (!o->contactState && o->state == 5) {
        s32 first = o->substate == 0x40;
        skip = first;
        if (o->substate == 0x65)
            skip = first + 1;
    }
    if (!skip)
        Coll_ProbeAwayFromCam(o);
}


/* Probably: reset state, start animation g_PlayerIdleAnim, invalidate HUD ids, set first-time flag g_AreaEnteredFlag, next sub-state. */
void common_PlayerResetFirstTime(Obj *o) {
    u8 *f;
    g_PlayerWork[8] = 0;
    o->interactFlag = 0;
    o->actionFlag = 0;
    o->groundState = 0;
    o->actionId = 0;
    o->moveSpeed = 0;
    o->velX2 = 0;
    o->velY2 = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    *(s16 *)(g_PlayerWork + 0x20) = 0;
    o->anim = g_PlayerIdleAnim;
    Anim_Step(o, 0);
    *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
    *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
    *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
    f = &g_AreaEnteredFlag;
    if (*f == 0) {
        *f = 1;
        g_GameState.gameplayActive = 1;
    }
    o->substate2++;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 3 && *(s32 *)((u8 *)o + 0x60) == 1) {
        *(s32 *)((u8 *)o + 0x60) = 0;
        o->active = 1;
        o->state = 1;
        o->substate = 0;
        o->substate2 = 0;
    }
#endif
}

/* Release the held actor, then switch animations when contact resumes. */
void common_PlayerReleaseAndResume(Obj *o) {
    Obj *held;
    u8 *h;

    switch (o->substate2) {
    case 0:
        o->interactFlag = 0;
        o->actionFlag = 0;
        o->groundState = 2;
        o->eventFlag = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        *(u16 *)(g_PlayerWork + 0x20) = 0;
        o->inView = 1;
        if (o->active == 2)
            OBJ_INVULN_TIMER(o) = 140;
        o->timer2 = 0;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        held = g_LinkedObj;
        if (held && (s32)held != 1) {
            switch (held->type) {
            case 5:
                held->scriptControl = 0;
                break;
            case 33:
                held->onFlaggedCell = 0;
                break;
            }
        }
        o->substate2++;
        if (o->hitFlag != 1 && !Coll_ProbeGroundThreePoints(o, 4, 0))
            break;
        g_PlayerWork[8] = 0;
        o->interactFlag = 0;
        o->actionFlag = 0;
        o->groundState = 0;
        o->actionId = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->rot = common_slopeRotTable[o->slopeAngle];
        *(u16 *)(g_PlayerWork + 0x20) = 0;
        o->anim = g_PlayerIdleAnim;
        Anim_Step(o, 0);
        *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
        if (!g_AreaEnteredFlag) {
            g_AreaEnteredFlag = 1;
            g_GameplayActive = 1;
        }
#ifdef VERSION_JP
        o->substate2++;
        if (*(s32 *)&g_Stage == 3 && *(s32 *)((u8 *)o + 0x60) == 1) {
            *(s32 *)((u8 *)o + 0x60) = 0;
            o->active = 1;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
#endif
        o->substate2 = 2;
        break;
    case 1:
        common_TiltFrameRestoreIdle(o);
        Anim_Tick(o);
        g_PlayerWork[8] = 1;
        o->contactState = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        h = g_PlayerWork;
        *(u16 *)(h + 0x2C) = 4;
        if (*(u16 *)(h + 0x2E) != 4) {
            *(u16 *)(h + 0x2C) = 4;
            common_SetAnimFromStatus(o);
            Anim_Step(o, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        if (o->hitFlag != 1 && !Coll_ProbeGroundThreePoints(o, 4, 0))
            break;
        Sound_Play2(28, 127);
        g_PlayerWork[8] = 0;
        o->interactFlag = 0;
        o->actionFlag = 0;
        o->groundState = 0;
        o->actionId = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->rot = common_slopeRotTable[o->slopeAngle];
        *(u16 *)(g_PlayerWork + 0x20) = 0;
        o->anim = g_PlayerIdleAnim;
        Anim_Step(o, 0);
        *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
        if (!g_AreaEnteredFlag) {
            g_AreaEnteredFlag = 1;
            g_GameplayActive = 1;
        }
        o->substate2++;
#ifdef VERSION_JP
        if (*(s32 *)&g_Stage == 3 && *(s32 *)((u8 *)o + 0x60) == 1) {
            *(s32 *)((u8 *)o + 0x60) = 0;
            o->active = 1;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
#endif
        break;
    case 2:
#ifndef VERSION_JP
        if (g_PlayerInteractHit) {
            common_UpdateSelectedAnim76(o);
        } else {
            *(u16 *)(g_PlayerWork + 0x2C) = 0;
            o->anim = g_PlayerIdleAnim;
            Anim_Step(o, 0);
        }
#endif
        if (o->hitFlag)
            o->y.h.i += 2;
        Coll_ProbeGroundThreePoints(o, 0, 0);
        break;
    }
}

void common_DepthMove90AfterFlag(Obj *);
void common_DepthStageLaunchGravity(Obj *);
void common_StepSidewaysAnim44(Obj *);
void common_LaunchToTargetDepth(Obj *);
void common_DescendToSavedHeight(Obj *);
void common_TwoPhaseVerticalMove(Obj *);
void common_AccelUpToHeightLimit(Obj *);
void common_FootstepSfxAndWallAnim(Obj *);
void x03_MoveObjInDepthTrigger(Obj *);
void x00_SpawnGroupFourObjsAnim(Obj *);

/* Dispatch the scripted player action and skip the contact check for excluded states. */
void common_PlayerDispatchScripted(Obj *o) {
    s16 skip;

    switch (o->substate) {
    case 1:
        if (--o->timer > 0)
            goto move;
        if (*(s32 *)&g_Stage == 0x40000)
            o->depth = 8;
        else if (*(s32 *)&g_Stage == 0x50000)
            o->depth = -5;
        else
            o->depth = -8;
        o->rot = common_slopeRotTable[o->slopeAngle];
        o->state = 1;
        o->substate = 0;
        o->substate2 = 0;
        o->substate3 = 0;
        o->timer = 0;
        /* Finish the state reset before enabling control. */
        do {
            g_GameplayActive = 1;
        } while (0);
        break;
    case 2:
        common_LaunchToTargetDepth(o);
        break;
    case 3:
        x00_SpawnGroupFourObjsAnim(o);
        break;
    case 4:
        common_DescendToSavedHeight(o);
        break;
    case 5:
        common_TwoPhaseVerticalMove(o);
        break;
    case 0:
    case 6:
        common_PlayerReleaseAndResume(o);
        break;
    case 7:
        common_DepthMove90AfterFlag(o);
        break;
    case 8:
        common_DepthStageLaunchGravity(o);
        break;
    case 9:
        common_StepSidewaysAnim44(o);
        break;
    case 10:
        if (--o->timer <= 0) {
            Anim_Tick(o);
            break;
        }
    move:
        o->dirFlags &= 1;
        if (o->actionId >= 2) {
            g_HeldObj = g_PlayerThrownObj;
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
        }
        CLEAR_HOLD_STATE(o);
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        o->moveSpeed = (o->dirFlags & 1) ? -296 : 296;
        common_FootstepSfxAndWallAnim(o);
        if (o->hitFlag)
            o->y.h.i += 2;
        Coll_ProbeGroundThreePoints(o, 0, 0);
        o->rot = common_slopeRotTable[o->slopeAngle];
        break;
    case 11:
        x03_MoveObjInDepthTrigger(o);
        break;
    case 12:
        common_AccelUpToHeightLimit(o);
        break;
    case 64:
        o->inView = 0;
        break;
    case 97:
        o->slopeState = 0;
        o->wallContact = 0;
        Anim_Tick(o);
        o->rot = 0;
        break;
    case 98:
        o->anim = g_PlayerIdleAnim;
        Anim_ReloadCountdown(o);
        o->substate++;
        /* fall through */
    case 99:
        o->anim = g_PlayerIdleAnim;
        Anim_ReloadCountdown(o);
        o->rot = 0;
        break;
    case 100:
        o->rot = 0;
        /* fall through */
    case 101:
#ifdef VERSION_JP
        Anim_Tick(o);
#else
        if (g_PlayerInteractHit)
            common_UpdateSelectedAnim76(o);
        else if (!sp_PlayerMenuLock || *(u16 *)o->anim)
            Anim_Tick(o);
#endif
        break;
    }
    o->padA8[0] = 0;
    o->ceilingHitSide = 0;
    skip = 0;
    if (!o->contactState && o->state == 5) {
        if (o->substate == 64)
            skip++;
        if (o->substate == 65)
            skip++;
        if (o->substate == 101)
            skip++;
    }
    if (!skip)
        Coll_ProbeAwayFromCam(o);
}

void common_PlayerResetOrDropForward(Obj *);
void common_ResetMotionAnim1E(Obj *);
void common_CheckLinkedJumpLand(Obj *);
void common_CountdownJumpToDescent(Obj *);

/* Dispatch movement, clear the temporary flags and probe for contact. */
void common_PlayerMoveAndProbe(Obj *o) {
    switch (o->substate) {
    case 0:
        common_PlayerResetOrDropForward(o);
        break;
    case 3:
        o->dirFlags &= 1;
        common_ResetMotionAnim1E(o);
        break;
    case 4:
        o->dirFlags &= 1;
        common_CountdownJumpToDescent(o);
        break;
    case 5:
        o->dirFlags &= 1;
        common_CheckLinkedJumpLand(o);
        o->rot = 0;
        break;
    case 6:
        common_PlayerJumpRotLanding(o);
        break;
    case 7:
        o->rot = 0;
        common_CheckLinkedJumpLand(o);
        if (o->hitFlag) {
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
    o->padA8[0] = 0;
    o->ceilingHitSide = 0;
    if (!o->contactState)
        Coll_ProbeAwayFromCam(o);
}

/* Save pad input, dispatch the main player state machine and restore pad input. */
void common_PlayerMainStateMachine(Obj *o) {
    u16 savedPad[4];
    CommonAnimations table;
    u16 saved1FC;
    u16 saved1FE;
    s8 *mode;
    s32 skip;

    /* Keep the short copy as a call when GCC recognizes memcpy. */
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
#ifdef VERSION_JP
        register void *padSrc asm("a1") = (void *)g_PadHeld;
        copy(savedPad, padSrc, 8);
#else
        copy(savedPad, (void *)g_PadHeld, 8);
#endif
    }
    saved1FC = sp_PadPressed;
    saved1FE = sp_PadPrev;
    OBJ_USED_ITEM_ID(o) = 0;
    if (g_HudHidden) {
        o->inView = 1;
        return;
    }
#ifndef VERSION_JP
    if (!g_RawPadBuf[0] && g_DualShockPads == 7) {
        u8 d6, d5, bf;
        Pad_AnalogToButtons();
        d6 = o->padD4[2];
        d5 = o->padD4[1];
        bf = o->padBF[0];
        o->padBF[0] = 0;
        o->padD4[3] = d6;
        o->padD4[2] = d5;
        o->padD4[1] = bf;
    }
#endif
    if (g_InputLocked) {
        g_PadHeld[0] = 0;
        sp_PadPressed = 0;
        g_PadHeldPrev = 0;
        sp_PadPrev = 0;
#ifndef VERSION_JP
        *(s16 *)&o->padD4[8] = 0;
        *(s16 *)&o->padD4[10] = 0;
#endif
    }
    sp_GroundHitThisFrame = 0;
    o->auxFlag = 0;
    switch (o->subtype) {
    case 0:
        if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm) && o->substate == 1)
            o->speedTier = 1;
        else
            o->speedTier = o->eventFlag;
        break;
    case 1:
        o->speedTier = 1;
        o->eventFlag = 1;
        g_Player.clut = g_PlayerClutTable[4][0];
        g_PlayerClut2 = g_PlayerClutTable[4][1];
        break;
    case 2:
        o->speedTier = 1;
        o->eventFlag = 1;
        g_Player.clut = g_PlayerClutTable[4][0];
        g_PlayerClut2 = g_PlayerClutTable[4][1];
        break;
    }
    mode = &g_PlayerControlMode;
    if (*mode >= 5)
        *mode = 0;
    else if (*mode < 3)
        *mode = 0;
    switch (o->state) {
    case 0:
        common_PlayerAreaInit(o);
        break;
    case 1:
        if (g_GameState.paused) {
            void **anims = table.animation;
            o->active = 3;
            o->pad9F[2] = 0;
            o->state = 2;
            o->substate = 2;
            o->substate2 = 2;
            o->substate3 = 0;
            o->timer = 120;
            *(u16 *)(g_PlayerWork + 0x2C) = 47;
            table = common_defaultAnims;
            o->anim = anims[*(u16 *)(g_PlayerWork + 0x2C)];
            Anim_Step(o, 1);
            break;
        }
        if (o->substate != 48 && OBJ_INVULN_TIMER(o) > 0) {
            if (o->wallContact & 2) {
                o->inView ^= 1;
            } else if (o->slopeState & 2) {
                o->inView ^= 1;
            } else {
                OBJ_INVULN_TIMER(o)--;
                o->inView = OBJ_INVULN_TIMER(o) & 1;
                if (OBJ_INVULN_TIMER(o) <= 0) {
#ifdef VERSION_EU
                    if (o->padC8[4] != 2) {
                        o->active = 1;
                    }
#else
                    o->active = 1;
#endif
                    OBJ_INVULN_TIMER(o) = 0;
                    o->inView = 1;
                }
            }
        }
        if (o->timer2 > 0) {
            if (--o->timer2 <= 0) {
                o->active = 1;
                o->inView = 1;
            }
        }
        common_PlayerDispatchAction(o);
        break;
    case 2:
        if (OBJ_INVULN_TIMER(o) > 0) {
            OBJ_INVULN_TIMER(o)--;
#ifdef VERSION_JP
            o->inView = OBJ_INVULN_TIMER(o) & 1;
#else
            if (!o->fastFallFlag)
                o->inView = OBJ_INVULN_TIMER(o) & 1;
#endif
            if (OBJ_INVULN_TIMER(o) <= 0) {
                o->active = 1;
                OBJ_INVULN_TIMER(o) = 0;
                o->inView = 1;
            }
        }
        switch (o->substate) {
        case 0:
            common_PlayerDamageKnockback(o);
            break;
        case 1:
            common_PlayerHurtFallSequence(o);
            break;
        case 2:
            common_PlayerFallRespawn(o);
            break;
        case 3:
            common_StartTransitionWait180(o);
            break;
        case 4:
            common_PlayerHorizKnockbackSpin(o);
            break;
        }
        o->padA8[0] = 0;
        o->ceilingHitSide = 0;
        skip = 0;
        if (!o->contactState && o->state == 5) {
            s16 s = 0;
            if (o->substate == 64)
                s++;
            if (o->substate == 101)
                s++;
            skip = s;
        }
        if (!skip)
            Coll_ProbeAwayFromCam(o);
        break;
    case 3:
        o->state = 1;
        break;
    case 4:
        break;
    case 5:
        if (g_GameState.paused) {
            void **anims = table.animation;
            o->active = 3;
            o->pad9F[2] = 0;
            o->state = 2;
            o->substate = 2;
            o->substate2 = 2;
            o->substate3 = 0;
            o->timer = 120;
            *(u16 *)(g_PlayerWork + 0x2C) = 47;
            table = common_defaultAnims;
            o->anim = anims[*(u16 *)(g_PlayerWork + 0x2C)];
            Anim_Step(o, 1);
            break;
        }
        if (o->timer2 > 0) {
            if (--o->timer2 <= 0) {
                o->active = 1;
                o->timer2 = 0;
                o->inView = 1;
            }
        }
        common_PlayerDispatchScripted(o);
        break;
    case 6:
        if (g_GameState.paused) {
            void **anims = table.animation;
            o->active = 3;
            o->pad9F[2] = 0;
            o->state = 2;
            o->substate = 2;
            o->substate2 = 2;
            o->substate3 = 0;
            o->timer = 120;
            *(u16 *)(g_PlayerWork + 0x2C) = 47;
            table = common_defaultAnims;
            o->anim = anims[*(u16 *)(g_PlayerWork + 0x2C)];
            Anim_Step(o, 1);
            break;
        }
        if (o->timer2 > 0) {
            if (--o->timer2 <= 0) {
                o->active = 1;
                o->timer2 = 0;
                o->inView = 1;
            }
        }
        switch (o->substate) {
        case 0:
            common_PlayerResetOrDropForward(o);
            break;
        case 3:
            o->dirFlags &= 1;
            common_ResetMotionAnim1E(o);
            break;
        case 4:
            o->dirFlags &= 1;
            common_CountdownJumpToDescent(o);
            break;
        case 5:
            o->dirFlags &= 1;
            common_CheckLinkedJumpLand(o);
            o->rot = 0;
            break;
        case 6:
            common_PlayerJumpRotLanding(o);
            break;
        case 7:
            o->rot = 0;
            common_CheckLinkedJumpLand(o);
            if (o->hitFlag) {
                o->state = 1;
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        o->padA8[0] = 0;
        o->ceilingHitSide = 0;
        if (!o->contactState)
            Coll_ProbeAwayFromCam(o);
        break;
    }
    /* Keep each coordinate load paired with its scratchpad store and reload unk44 for the division. */
    sp_CameraX = (*(Fix32 *volatile *)&o->xRef)->h.i;
    sp_CameraY = *(volatile s16 *)&o->y.h.i;
    sp_CameraZ = (*(Fix32 *volatile *)&o->xRef2)->h.i;
    g_DepthLayerCur = (*(Fix32 *volatile *)&o->xRef2)->h.i / 90;
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
        copy((void *)g_PadHeld, savedPad, 8);
    }
    sp_PadPressed = saved1FC;
    sp_PadPrev = saved1FE;
}

/* Probably: stage-dependent hook (stage 1 / stage 10). */
void common_StageHook1Or10(Obj *obj) {
    switch (g_GameState.stage) {
    case 1:
        x01_ClimbRotSegReleaseOn(obj);
        break;
    case 10:
        x10_ClimbRotSegReleaseOn(obj);
        break;
    }
}

#ifdef VERSION_JP
/* Handle airborne/falling action state 57 (JP-only common state). */
void common_PlayerState57Jp(Obj *o) {
    register Obj *actor asm("a0");

    switch (o->substate2) {
    case 0:
        o->substate2++;
        /* fall through */
    case 1:
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        Anim_Tick(actor);
        g_PlayerWork[8] = 1;
        o->contactState = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        common_UpdateHorizSpeed(o);
        common_AnimateWindDriftTimer(o);
        common_SetHudAnimIfChanged(o, 4);
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->eventFlag = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            o->statusFlags &= 127;
        } else if (o->hitFlag == 1) {
            o->eventFlag = 0;
            g_PlayerWork[8] = 0;
            Sound_Play2(28, 127);
            o->groundState = 0;
            o->actionId = 0;
            if (o->velX2 > 0) {
                o->velX2 -= 208;
                if (o->velX2 < 0)
                    o->velX2 = 0;
            } else {
                o->velX2 += 208;
                if (o->velX2 > 0)
                    o->velX2 = 0;
            }
            o->moveSpeed = o->velX2;
            o->velX2 = 0;
            o->velY2 = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->actionFlag = 0;
            *(u16 *)(g_PlayerWork + 0x20) = 0;
            if (g_MouseFormActive && o->subtype != 1) {
                o->subtype = 1;
                if (g_EvRedPlusBlue != 255)
                    Audio_InvalidateAndRestart(189, 1);
            }
            if (o->statusFlags & 128) {
                o->interactFlag = 0;
                switch (g_MushroomEffect) {
                case 1:
                    o->substate = 42;
                    break;
                case 2:
                    o->substate = 43;
                    break;
                }
                o->substate2 = 0;
            } else if (o->groundAttr & 8) {
                g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                o->substate = 27;
                o->substate2 = 0;
            } else {
                u8 *h;
                o->interactFlag = 0;
                h = g_PlayerWork;
                *(u16 *)(h + 46) = 65535;
                *(u16 *)(h + 40) = 65535;
                *(u16 *)(h + 42) = 65535;
                o->rot = common_slopeRotTable[o->slopeAngle];
                o->substate = 1;
                o->substate2 = 0;
                if (sp_PadPressed & sp_BtnJump) {
                    o->substate = 2;
                    o->substate2 = 0;
                }
            }
        } else if (Coll_ProbeGroundThreePoints(o, 4, 0)) {
            Sound_Play2(28, 127);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->eventFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            g_PlayerWork[8] = 0;
            if (o->velX2 > 0) {
                o->velX2 -= 208;
                if (o->velX2 < 0)
                    o->velX2 = 0;
            } else {
                o->velX2 += 208;
                if (o->velX2 > 0)
                    o->velX2 = 0;
            }
            do { o->moveSpeed = o->velX2; } while (0);
            if (g_MouseFormActive && o->subtype != 1) {
                o->subtype = 1;
                if (g_EvRedPlusBlue != 255)
                    Audio_InvalidateAndRestart(189, 1);
            }
            if (o->statusFlags & 128) {
                o->interactFlag = 0;
                o->actionFlag = 0;
                *(u16 *)(g_PlayerWork + 32) = 0;
                switch (g_MushroomEffect) {
                case 1:
                    o->substate = 42;
                    break;
                case 2:
                    o->substate = 43;
                    break;
                }
                o->substate2 = 0;
            } else if (o->groundAttr) {
                o->substate = 1;
                o->velY2 = 0;
                o->substate2 = 0;
                if (o->substate != 16 && o->substate != 23 && o->substate != 27 && o->substate != 30) {
                    if ((o->groundAttr & 2) && !o->groundState) {
                        if ((o->groundAttr & 1) ? o->moveSpeed < -324 : o->moveSpeed > 324) {
                            g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                            o->substate = 16;
                            o->substate2 = 0;
                        }
                    } else if (o->groundAttr & 4) {
                        g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                        o->substate = 23;
                        o->substate2 = 0;
                    } else if (o->groundAttr & 16) {
                        if ((o->groundAttr & 1) ? o->moveSpeed < -324 : o->moveSpeed > 324) {
                            g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                            o->substate = 30;
                            o->substate2 = 0;
                        }
                    }
                }
                if (o->groundAttr & 32) {
                    g_PlayerWork[8] = *(u8 *)&o->dirFlags & 1;
                    o->substate = 31;
                    o->substate2 = 0;
                }
            } else {
                u8 *h;
                o->interactFlag = 0;
                o->actionFlag = 0;
                h = g_PlayerWork;
                *(u16 *)(h + 32) = 0;
                *(u16 *)(h + 46) = 65535;
                *(u16 *)(h + 40) = 65535;
                *(u16 *)(h + 42) = 65535;
                o->substate = 1;
                o->substate2 = 0;
                if (sp_PadPressed & sp_BtnJump) {
                    o->substate = 2;
                    o->substate2 = 0;
                }
            }
        }
        if (o->velY2 > 0)
            o->groundState = 2;
        break;
    }
    if (o->actionId < 2) {
        g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(o, 0);
        if (g_LinkedObj) {
            actor = o;
            g_PlayerWork[8] = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->actionId = 0;
            o->eventFlag = 0;
            o->groundState = 0;
            actor->moveSpeed = 0;
            common_SelectActionFromContact(actor, (s32)g_LinkedObj == 1);
        }
    }
}
#endif

/* Probably: set animation 0xD, spawn effect 2 at the object; current object (if type 2) to sub-state 2. */
void common_SetAnim0DSpawnEffect2(Obj *o) {
    o->timer = 0;
    common_SetHudAnimIfChanged(o, 0xD);
    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
    if (g_HeldObj->type == 2) {
        g_HeldObj->substate2 = 2;
    }
}

/* Approach a linked actor, share its facing and rotation, and release on input. */
void common_ApproachLinkedShareRot(Obj *o) {
    volatile u16 *pad;
    s16 reached;

    switch (o->substate2) {
    case 1:
        o->timer++;
        common_MoveVelX2AndFinish(o);
        g_HeldObj->dirFlags = o->dirFlags & 1;
        reached = 0;
        o->y.h.i += 8;
        if (o->y.h.i + 8 > g_HeldObj->y.h.i) {
            o->y.h.i = g_HeldObj->y.h.i - 8;
            reached++;
        }
        if (o->velX2 < 0) {
            o->xRef->h.i -= 8;
            if (o->xRef->h.i <= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    if (g_HeldObj->type == 2)
                        g_HeldObj->substate2 = 2;
                }
            }
        } else {
            o->xRef->h.i += 8;
            if (o->xRef->h.i >= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    if (g_HeldObj->type == 2)
                        g_HeldObj->substate2 = 2;
                }
            }
        }
        if (g_HeldObj->type == 33) {
            g_HeldObj->xRef->h.i = o->xRef->h.i;
            g_HeldObj->y.h.i = o->y.h.i + 8;
            common_SetHudAnimIfChanged(o, 13);
            Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
            o->substate2 = 2;
        } else if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 1)) {
            g_HeldObj->xRef->h.i = o->xRef->h.i;
            g_HeldObj->y.h.i = o->y.h.i + 8;
            common_SetHudAnimIfChanged(o, 13);
            Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
            if (g_HeldObj->type == 2)
                g_HeldObj->substate2 = 2;
            o->substate2 = 2;
        } else if (o->timer > 10) {
            g_HeldObj->xRef->h.i = o->xRef->h.i;
            g_HeldObj->y.h.i = o->y.h.i + 8;
            o->timer = 0;
            common_SetHudAnimIfChanged(o, 13);
            Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
            if (g_HeldObj->type == 2)
                g_HeldObj->substate2 = 2;
            o->substate2 = 2;
        }
        break;
    case 2:
        common_SetHudAnimIfChanged(o, 13);
        o->groundState = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->substate2++;
        /* fall through */
    case 3:
        pad = g_PadHeld;
        if (*pad & JP_PAD(128))
            o->dirFlags = 1;
        if (*pad & JP_PAD(32))
            o->dirFlags = 0;
        g_HeldObj->dirFlags = o->dirFlags & 1;
        o->xRef->h.i = g_HeldObj->xRef->h.i;
        o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
        o->rot = g_HeldObj->rot;
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            o->groundState = 1;
            o->hitFlag = 0;
            o->actionId = 3;
            o->moveSpeed = 0;
            if (g_HeldObj->type == 2) {
                g_HeldObj->active = 2;
                g_HeldObj->substate2 = 6;
            }
            o->substate = 15;
            o->substate2 = 0;
        }
        break;
    }
}

/* Probably: put the current object g_HeldObj on top of this one (copy facing and x, y + 0xBA). */
void common_PlaceCurrentObjAbove(Obj *o) {
    Obj *p;
    o->timer = 0;
    common_SetHudAnimIfChanged(o, 0x23);
    o->actionId = 3;
    o->groundState = 0;
    p = g_HeldObj;
    o->velX2 = 0;
    o->velY2 = 0;
    p->dirFlags = o->dirFlags & 1;
    o->xRef->h.i = p->xRef->h.i;
    p->y.h.i = o->y.h.i + o->workC;
    common_SetRotFromIndexTable(o, 0);
    o->substate2 = 2;
}

/* Approach the linked actor, align the pair on contact and wait for action input. */
void common_ApproachLinkedAlignWait(Obj *o) {
    s32 aligned;
    /* Preserve the linked pointer and reuse the comparison register for the state and facing copy. */
    register s32 value asm("v0");
    register Obj *linked asm("v1");
    Obj *other;

    switch (o->substate2) {
    case 1:
        o->timer++;
        linked = g_HeldObj;
        if (linked->type == 3 || linked->type == 31)
            linked->rot = 0;
        common_MoveVelX2AndFinish(o);
        aligned = 0;
        if (o->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
            g_HeldObj->y.h.i = o->y.h.i + o->workC;
            aligned = 1;
        } else {
            o->y.h.i += 8;
        }
        if (o->velX2 < 0) {
            if (o->xRef->h.i <= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                value = aligned;
                if (value)
                    common_SetHudAnimIfChanged(o, 35);
            } else {
                o->xRef->h.i -= 8;
            }
        } else {
            if (o->xRef->h.i >= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                value = aligned;
                if (value)
                    common_SetHudAnimIfChanged(o, 35);
            } else {
                o->xRef->h.i += 8;
            }
        }
        if (g_HeldObj->hitFlag || o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 1) || o->timer > 20) {
            o->timer = 0;
            common_SetHudAnimIfChanged(o, 35);
            value = 3;
            o->actionId = value;
            value = o->dirFlags;
            o->groundState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            other = g_HeldObj;
            other->dirFlags = value & 1;
            o->xRef->h.i = other->xRef->h.i;
            other->y.h.i = o->y.h.i + o->workC;
            common_SetRotFromIndexTable(o, 0);
            o->substate2 = 2;
        }
        break;
    case 2:
        if (g_PadHeld[0] & JP_PAD(128))
            o->dirFlags = 1;
        if (g_PadHeld[0] & JP_PAD(32))
            o->dirFlags = 0;
        other = g_HeldObj;
        o->xRef->h.i = other->xRef->h.i;
        other->y.h.i = o->y.h.i + o->workC;
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            o->groundState = 1;
            o->hitFlag = 0;
            o->moveSpeed = 0;
            o->substate = 15;
            o->substate2 = 0;
        }
        break;
    }
}

/* Probably: attach this actor to g_HeldObj (spawns effect 2 at its position, copies y offset). */
void common_AttachToCurrentObj(Obj *o) {
    Obj *p;
    o->timer = 0;
    common_SetHudAnimIfChanged(o, 0xD);
    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
    o->actionId = 3;
    o->groundState = 0;
    p = g_HeldObj;
    o->velX2 = 0;
    o->velY2 = 0;
    o->xRef->h.i = p->xRef->h.i;
    o->y.h.i = p->y.h.i - (p->boxH - p->boxHalfH);
    o->substate2 = 2;
}

Obj *x01_SpawnNumberedStageActor(s16, s16, s16, s16, s16, s16);

/* Approach the linked actor, track its position and handle release by type. */
void common_ApproachLinkedTrackPos(Obj *o) {
    volatile u16 *pad;
    s16 reached;

    switch (o->substate2) {
    case 1:
        o->timer++;
        common_MoveVelX2AndFinish(o);
        reached = 0;
        o->y.h.i += 8;
        if (o->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            reached++;
        }
        if (o->velX2 < 0) {
            o->xRef->h.i -= 8;
            if (o->xRef->h.i <= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->actionId = 3;
                    o->groundState = 0;
                    o->velX2 = 0;
                    o->velY2 = 0;
                    o->xRef->h.i = g_HeldObj->xRef->h.i;
                    o->y.h.i = g_HeldObj->y.h.i - (g_HeldObj->boxH - g_HeldObj->boxHalfH);
                    o->substate2 = 2;
                }
            }
        } else {
            o->xRef->h.i += 8;
            if (o->xRef->h.i >= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->actionId = 3;
                    o->groundState = 0;
                    o->velX2 = 0;
                    o->velY2 = 0;
                    o->xRef->h.i = g_HeldObj->xRef->h.i;
                    o->y.h.i = g_HeldObj->y.h.i - (g_HeldObj->boxH - g_HeldObj->boxHalfH);
                    o->substate2 = 2;
                }
            }
        }
        if ((o->hitFlag | Coll_ProbeGroundThreePoints(o, 0, 1)) || o->timer > 10) {
            o->timer = 0;
            common_SetHudAnimIfChanged(o, 13);
            Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
            o->actionId = 3;
            o->groundState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->xRef->h.i = g_HeldObj->xRef->h.i;
            o->y.h.i = g_HeldObj->y.h.i - (g_HeldObj->boxH - g_HeldObj->boxHalfH);
            o->substate2 = 2;
        }
        break;
    case 2:
        pad = g_PadHeld;
        if (*pad & JP_PAD(128))
            o->dirFlags = 1;
        if (*pad & JP_PAD(32))
            o->dirFlags = 0;
        o->xRef->h.i = g_HeldObj->xRef->h.i;
        if (g_HeldObj->type == 11) {
            if (!g_HeldObj->subtype)
                o->y.h.i = g_HeldObj->y.h.i - (g_HeldObj->boxH - g_HeldObj->boxHalfH) + 8;
            else
                o->y.h.i = g_HeldObj->y.h.i - (g_HeldObj->boxH - g_HeldObj->boxHalfH);
        }
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            o->groundState = 1;
            o->hitFlag = 0;
            o->moveSpeed = 0;
            if (g_HeldObj->type == 11) {
                if (g_HeldObj->variant)
                    o->parent = x01_SpawnNumberedStageActor(6, 0, g_HeldObj->variant, g_HeldObj->x.h.i,
                                             g_HeldObj->y.h.i, g_HeldObj->z.h.i);
                g_HeldObj->substate2 = 1;
            }
            o->substate = 15;
            o->substate2 = 0;
        }
        break;
    }
}

/* Align with the linked actor and choose its substate and rotation by type. */
void common_AlignLinkedPickRot(Obj *o) {
    o->xRef->h.i = g_HeldObj->xRef->h.i;
    o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
    o->timer = 0;
    common_SetHudAnimIfChanged(o, 13);
    o->velX = 0;
    o->velY = 0;
    o->moveSpeed = 0;
    switch (g_HeldObj->type) {
    case 0:
    case 58:
        o->actionId = 3;
        g_HeldObj->substate2 = 2;
        o->substate2 = 2;
        break;
    case 10:
    case 40:
        break;
    case 19:
        o->actionId = 3;
        o->substate2 = 2;
        break;
    case 56:
        o->groundState = 0;
        /* fall through */
    case 66:
    default:
        o->actionId = 3;
        g_HeldObj->substate2 = 3;
        o->substate2 = 2;
        break;
    }
    switch (g_HeldObj->type) {
    case 0:
    case 8:
    case 19:
    case 30:
    case 31:
    case 58:
        g_HeldObj->rot = 0;
        break;
    }
    o->rot = (u8)g_HeldObj->rot;
    g_HeldObj->dirFlags = o->dirFlags & 1;
}

/* Probably: stop/reset motion, set 0x8C from the index table and copy it to the current object. */
void common_StopAndCopyTableRot(Obj *o) {
    o->hitFlag = 0;
    o->actionId = 3;
    o->groundState = 0;
    o->velX2 = 0;
    o->velY2 = 0;
    o->velX = 0;
    o->velY = 0;
    o->moveSpeed = 0;
    common_SetRotFromIndexTable(o, 0);
    g_HeldObj->rot = (u8)o->rot;
}

/* Approach the linked actor, align the pair and handle release by actor type. */
void common_ApproachLinkedReleaseType(Obj *o) {
    volatile u16 *pad;
    volatile u16 *pad2;
    s16 reached;

    o->velY2 += 8;
    if (o->velY2 > 1664)
        o->velY2 = 1664;
    if (o->velY2 < -1664)
        o->velY2 = -1664;
    switch (o->substate2) {
    case 1:
        o->timer++;
        Obj_ApplyVelY2(o);
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        reached = 0;
        o->y.h.i += 8;
        if (o->y.h.i + g_HeldObj->boxHalfH > g_HeldObj->y.h.i) {
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            reached++;
        }
        if (o->velX2 < 0) {
            o->xRef->h.i -= 8;
            if (o->xRef->h.i <= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached)
                    common_AlignLinkedPickRot(o);
            }
        } else {
            o->xRef->h.i += 8;
            if (o->xRef->h.i >= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached)
                    common_AlignLinkedPickRot(o);
            }
        }
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, (s16)(g_HeldObj->y.h.i - o->y.h.i - o->boxHalfH +
                (g_HeldObj->boxH - g_HeldObj->boxHalfH)), 1) || o->timer > 10)
            common_AlignLinkedPickRot(o);
        break;
    case 2:
        switch (g_HeldObj->type) {
        case 56:
            pad = g_PadHeld;
            if (*pad & JP_PAD(128))
                o->dirFlags = 1;
            if (*pad & JP_PAD(32))
                o->dirFlags = 0;
            o->xRef->h.i = g_HeldObj->xRef->h.i;
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            break;
        case 10:
            o->xRef->h.i = g_HeldObj->xRef->h.i;
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            o->groundState = 0;
            pad2 = g_PadHeld;
            if (*pad2 & JP_PAD(128))
                o->dirFlags = 1;
            if (*pad2 & JP_PAD(32))
                o->dirFlags = 0;
            break;
        default:
            pad = g_PadHeld;
            if (*pad & JP_PAD(128))
                o->dirFlags = 1;
            if (*pad & JP_PAD(32))
                o->dirFlags = 0;
            g_HeldObj->dirFlags = o->dirFlags & 1;
            g_HeldObj->xRef->h.i = o->xRef->h.i;
            g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
            Obj_ApplyVelY2(o);
            if (o->hitFlag || Coll_ProbeGroundThreePoints(o, (s16)(g_HeldObj->y.h.i - o->y.h.i - o->boxHalfH +
                (g_HeldObj->boxH - g_HeldObj->boxHalfH)), 1)) {
                o->hitFlag = 0;
                o->actionId = 3;
                o->groundState = 0;
                o->velX2 = 0;
                o->velY2 = 0;
                o->velX = 0;
                o->velY = 0;
                o->moveSpeed = 0;
                common_SetRotFromIndexTable(o, 0);
                g_HeldObj->rot = (u8)o->rot;
            }
            break;
        }
        if (sp_PadPressed & sp_BtnJump) {
            o->groundState = 1;
            o->hitFlag = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            switch (g_HeldObj->type) {
            case 0: case 19: case 31: case 40:
            case 58: case 59: case 60: case 61: case 62:
            case 63: case 64: case 65: case 66:
                g_HeldObj->substate2 = 7;
                break;
            case 10:
                g_HeldObj->substate2++;
                break;
            case 56:
                if (g_HeldObj->subtype) {
                    g_HeldObj->substate2 = 6;
                    break;
                }
                /* fall through */
            default:
                g_HeldObj->substate2 = 4;
                break;
            }
            o->substate = 15;
            o->substate2 = 0;
        }
        break;
    }
}

/* Probably: attach to the current object g_HeldObj: copy its x, sit 0x70 above it, copy 0x8C. */
void common_AttachAboveCurrentObj(Obj *o) {
    Obj *p;
    o->timer = 0;
    common_SetHudAnimIfChanged(o, 0xD);
    o->actionId = 3;
    o->groundState = 0;
    p = g_HeldObj;
    o->velX2 = 0;
    o->velY2 = 0;
    o->xRef->h.i = p->xRef->h.i;
    o->y.h.i = p->y.h.i - p->boxHalfH;
    o->rot = (u8)p->rot;
    o->substate2 = 2;
}

/* Approach the linked actor, then follow its position until released. */
void common_ApproachLinkedFollow(Obj *o) {
    volatile u16 *pad;
    s16 reached;

    switch (o->substate2) {
    case 1:
        o->timer++;
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        o->velY2 += 8;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->velY2 < -1664)
            o->velY2 = -1664;
        Obj_ApplyVelY2(o);
        reached = 0;
        o->y.h.i += 8;
        if (o->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            reached++;
        }
        if (o->velX2 < 0) {
            o->xRef->h.i -= 8;
            if (o->xRef->h.i <= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    common_SetHudAnimAndLatch(o, 13, 0);
                    *(u16 *)(g_PlayerWork + 46) = 255;
                }
            }
        } else {
            o->xRef->h.i += 8;
            if (o->xRef->h.i >= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    common_SetHudAnimAndLatch(o, 13, 0);
                    *(u16 *)(g_PlayerWork + 46) = 255;
                }
            }
        }
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, (s16)(g_HeldObj->y.h.i - o->y.h.i - o->boxHalfH), 1) || o->timer > 10) {
            o->timer = 0;
            common_SetHudAnimIfChanged(o, 13);
            o->actionId = 3;
            o->groundState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->xRef->h.i = g_HeldObj->xRef->h.i;
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            o->rot = (u8)g_HeldObj->rot;
            o->substate2 = 2;
        }
        break;
    case 2:
        pad = g_PadHeld;
        if (*pad & JP_PAD(128))
            o->dirFlags = 1;
        if (*pad & JP_PAD(32))
            o->dirFlags = 0;
        o->xRef->h.i = g_HeldObj->xRef->h.i;
        o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
        if (sp_PadPressed & sp_BtnJump) {
            o->groundState = 1;
            o->hitFlag = 0;
            o->moveSpeed = 0;
            o->substate = 15;
            o->substate2 = 0;
        }
        break;
    }
}

/* Probably: like common_PlaceCurrentObjAbove with effect 2 spawned; carried object sits 0x70 above. */
#ifdef VERSION_JP
/* Play animation 13 and spawn contact effect at actor position. */
void common_AttachAndPlayAnimJp(Obj *obj) {
    common_SetHudAnimIfChanged(obj, 0xD);
    Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

/* Approach the linked object and stop at its position on contact. */
void common_ApproachLinkedStopJp(Obj *obj) {
    s16 aligned;

    if (obj->substate2 != 1) return;
    common_AdjustHorizAirSpeed(obj);
    obj->xRef->w += obj->velX2 * 256;
    obj->velY2 += 8;
    if (obj->velY2 > 0x680) obj->velY2 = 0x680;
    if (obj->velY2 < -0x680) obj->velY2 = -0x680;
    Obj_ApplyVelY2(obj);
    aligned = 0;
    obj->y.h.i += 8;
    if (obj->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
        obj->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
        aligned = 1;
    }
    if (obj->velX2 < 0) {
        obj->xRef->h.i -= 8;
        if (obj->xRef->h.i <= g_HeldObj->xRef->h.i) {
            obj->xRef->h.i = g_HeldObj->xRef->h.i;
            if (aligned) {
                common_SetHudAnimIfChanged(obj, 0xD);
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    } else {
        obj->xRef->h.i += 8;
        if (obj->xRef->h.i >= g_HeldObj->xRef->h.i) {
            obj->xRef->h.i = g_HeldObj->xRef->h.i;
            if (aligned) {
                common_SetHudAnimIfChanged(obj, 0xD);
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    }
    if (Coll_ProbeGroundThreePoints(obj, 270, 1)) {
        common_SetHudAnimIfChanged(obj, 13);
        obj->actionId = 3;
        obj->groundState = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->xRef->h.i = g_HeldObj->xRef->h.i;
        obj->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
        obj->substate2 = 2;
    }
}
#endif

void common_AttachLinkedOffset(Obj *o) {
    Obj *p;
    o->timer = 0;
    common_SetHudAnimIfChanged(o, 0xD);
    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
    o->actionId = 3;
    o->groundState = 0;
    p = g_HeldObj;
    o->velX2 = 0;
    o->velY2 = 0;
    p->xRef->h.i = o->xRef->h.i;
    p->y.h.i = o->y.h.i + p->boxHalfH;
    o->substate2 = 2;
}

/* Approach the linked actor and take over its positioning until release. */
void common_ApproachLinkedTakePos(Obj *o) {
    volatile u16 *pad;
    s16 reached;

    switch (o->substate2) {
    case 1:
        o->timer++;
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        o->velY2 += 8;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->velY2 < -1664)
            o->velY2 = -1664;
        Obj_ApplyVelY2(o);
        reached = 0;
        o->y.h.i += 8;
        if (o->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            reached++;
        }
        if (o->velX2 < 0) {
            o->xRef->h.i -= 8;
            if (o->xRef->h.i <= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->actionId = 3;
                    o->groundState = 0;
                    o->velX2 = 0;
                    o->velY2 = 0;
                    g_HeldObj->xRef->h.i = o->xRef->h.i;
                    g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
                    o->substate2 = 2;
                }
            }
        } else {
            o->xRef->h.i += 8;
            if (o->xRef->h.i >= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->actionId = 3;
                    o->groundState = 0;
                    o->velX2 = 0;
                    o->velY2 = 0;
                    g_HeldObj->xRef->h.i = o->xRef->h.i;
                    g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
                    o->substate2 = 2;
                }
            }
        }
        if (o->timer > 10) {
            o->timer = 0;
            common_SetHudAnimIfChanged(o, 13);
            Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
            o->actionId = 3;
            o->groundState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            g_HeldObj->xRef->h.i = o->xRef->h.i;
            g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
            o->substate2 = 2;
        }
        break;
    case 2:
        pad = g_PadHeld;
        if (*pad & JP_PAD(128))
            o->dirFlags = 1;
        if (*pad & JP_PAD(32))
            o->dirFlags = 0;
        g_HeldObj->xRef->h.i = o->xRef->h.i;
        g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
        if (sp_PadPressed & sp_BtnJump) {
            o->groundState = 1;
            o->hitFlag = 0;
            o->moveSpeed = 0;
            g_HeldObj->substate2 = 4;
            o->substate = 15;
            o->substate2 = 0;
        }
        break;
    }
}

/* Probably: play sound 9, set animation 0xD, spawn effect 2 at the object, advance sub-state. */
void common_PlaySfx9Anim0DSpawnEff2(Obj *o) {
    o->timer = 0;
    Sound_PlayGetChannel(9);
    common_SetHudAnimIfChanged(o, 0xD);
    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
    o->substate2++;
}

/* Move toward the other actor and advance on arrival or after eleven ticks. */
void common_MoveTowardActor11Ticks(Obj *o) {
    s16 reached;

    if (o->substate2 == 1) {
        o->timer++;
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        o->velY2 += 8;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->velY2 < -1664)
            o->velY2 = -1664;
        Obj_ApplyVelY2(o);
        reached = 0;
        o->y.h.i += 8;
        if (o->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            reached++;
        }
        if (o->velX2 < 0) {
            o->xRef->h.i -= 8;
            if (o->xRef->h.i <= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    Sound_PlayGetChannel(9);
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->substate2++;
                }
            }
        } else {
            o->y.h.i += 8;
            if (o->y.h.i + g_HeldObj->boxHalfH >= g_HeldObj->y.h.i) {
                o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
                reached++;
            }
            o->xRef->h.i += 8;
            if (o->xRef->h.i >= g_HeldObj->xRef->h.i) {
                o->xRef->h.i = g_HeldObj->xRef->h.i;
                if (reached) {
                    o->timer = 0;
                    Sound_PlayGetChannel(9);
                    common_SetHudAnimIfChanged(o, 13);
                    Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
                    o->substate2++;
                }
            }
        }
        if (o->timer > 10) {
            o->timer = 0;
            Sound_PlayGetChannel(9);
            common_SetHudAnimIfChanged(o, 13);
            Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
            o->substate2++;
        }
    }
}

void common_ApproachLinkedReleaseType(Obj *);
void common_ApproachLinkedStopJp(Obj *);

/* Align the player with the linked object and dispatch its type-specific action. */
void common_AlignLinkedDispatchType(Obj *o) {
    if (!o->substate2) {
        *(u16 *)(g_PlayerWork + 46) = 255;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        o->timer = 0;
        o->moveSpeed = 0;
        o->workA = 0;
        o->slopeAngle = 0;
        o->rot = 0;
        o->dirFlags &= 1;
        g_PlayerWork[0] = 0;
        switch (g_HeldObj->type) {
        case 31:
            o->rot = 0;
            g_HeldObj->rot = 0;
#ifndef VERSION_JP
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            Coll_ClampOrProbeCeiling(o);
            g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
#endif
            break;
        case 3:
        case 18:
        case 43:
            o->workC = 0;
            o->rot = 0;
            g_HeldObj->rot = 0;
            o->hitFlag = 0;
            g_HeldObj->depth = o->depth + 1;
            Effect_Spawn(2, o->x.h.i, o->y.h.i, o->z.h.i);
            break;
        case 4:
        case 41:
            o->rot = 0;
            g_HeldObj->depth = o->depth + 1;
            g_HeldObj->dirFlags = 1;
            o->xRef->h.i = g_HeldObj->xRef->h.i;
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            break;
        case 8:
        case 30:
            o->rot = 0;
            g_HeldObj->substate2 = 2;
            /* fall through */
        case 0:
        case 10:
#ifndef VERSION_JP
            o->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            Coll_ClampOrProbeCeiling(o);
            g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
#endif
            /* fall through */
        case 40:
            g_HeldObj->depth = o->depth + 1;
            o->velY2 = 256;
            break;
        case 14:
            common_SetHudAnimIfChanged(o, 13);
            break;
        case 56:
        case 58:
#ifndef VERSION_JP
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
#endif
            break;
        }
        common_SetHudAnimIfChanged(o, 13);
        o->substate3 = 0;
#ifndef VERSION_JP
        Pad_StartVibration(0, 0, 255, 4);
#endif
        o->substate2++;
    } else {
        switch (g_HeldObj->type) {
        case 2:
        case 33:
            common_ApproachLinkedShareRot(o);
            break;
        case 3:
        case 18:
        case 43:
            common_ApproachLinkedAlignWait(o);
            break;
        case 41:
            if (g_HeldObj->scriptControl == 1)
                goto alternate;
            /* fall through */
        case 4:
            common_ApproachLinkedTakePos(o);
            break;
        case 0:
        case 8:
        case 10:
        case 19:
        case 26:
        case 30:
        case 31:
        case 39:
        case 40:
        case 56:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
            common_ApproachLinkedReleaseType(o);
            break;
        case 11:
        case 28:
            common_ApproachLinkedTrackPos(o);
            break;
        case 14:
        alternate:
            common_ApproachLinkedFollow(o);
            break;
        case 21:
            common_ApproachLinkedStopJp(o);
            break;
        case 24:
            common_MoveTowardActor11Ticks(o);
            break;
        }
    }
}

/* Probably: reset actor state fields; 0x8C from the common_slopeRotTable index table. */
void common_ResetActorTableRot(Obj *o) {
    g_PlayerWork[8] = 0;
    o->groundState = 0;
    o->eventFlag = 0;
    o->moveSpeed = 0;
    o->velY2 = 0;
    o->actionId = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->substate = 0;
    o->substate2 = 0;
}

/* Turn toward the facing limit, then handle a landing, grab or action request. */
void common_TurnToFacingAndCheckGrab(Obj *o) {
    o->xRef->w += g_GameState.windX * 256;
    o->y.w += g_GameState.windY * 256;
    common_SetFacingFromPad(o);
    common_MoveVelX2AndFinish(o);
    if (o->actionId == 2) {
        g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
        g_PlayerWork[8] = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->rot = 0;
        o->eventFlag = 0;
        o->actionFlag = 0;
        o->substate = 14;
        o->substate2 = 0;
        return;
    }
    if (o->hitFlag == 1) {
        common_SetAnimFromStatus(o);
        Anim_Step(o, 0);
        g_PlayerWork[8] = 0;
        goto reset;
    }
    if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
        g_PlayerWork[8] = 0;
        o->rotX = 0;
        g_PlayerWork[8] = 0;
    reset:
        o->groundState = 0;
        o->eventFlag = 0;
        o->moveSpeed = 0;
        o->velY2 = 0;
        o->actionId = 0;
        o->rot = common_slopeRotTable[o->slopeAngle];
        o->substate = 0;
        o->substate2 = 0;
        return;
    }
    if (o->dirFlags & 1) {
        o->rot += 16;
        if (o->rot >= 768) {
            o->rot = 768;
            g_PlayerWork[8] = 0;
            o->ledgeFall = 0;
            o->groundState = 2;
            o->moveSpeed = 0;
            *(u16 *)(g_PlayerWork + 32) = 14;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->substate = 2;
            o->substate2 = 3;
#ifdef VERSION_JP
            o->timer = 10;
            o->rotX = 0;
            o->rotY = (o->dirFlags & 1) ? 240 : 16;
            o->rot = 0;
#else
            INIT_HEADING_10(o);
#endif
        }
    } else {
        o->rot -= 16;
        if (o->rot <= 256) {
            o->rot = 256;
            g_PlayerWork[8] = 0;
            o->ledgeFall = 0;
            o->groundState = 2;
            o->moveSpeed = 0;
            *(u16 *)(g_PlayerWork + 32) = 14;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->substate = 2;
            o->substate2 = 3;
#ifdef VERSION_JP
            o->timer = 10;
            o->rotX = 0;
            o->rotY = (o->dirFlags & 1) ? 240 : 16;
            o->rot = 0;
#else
            INIT_HEADING_10(o);
#endif
        }
    }
    if (o->actionId < 2) {
        g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(o, 0);
        if (g_LinkedObj) {
            g_PlayerWork[8] = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->actionId = 0;
            o->eventFlag = 0;
            o->groundState = 0;
            o->moveSpeed = 0;
            common_SelectActionFromContact(o, (s32)g_LinkedObj == 1);
        }
    }
    if (o->substate == 15 && !o->contactState)
        common_HandleButtonByHoldMode(o, 1);
}


/* Probably: hold the current object (g_HeldObj) on a circle around this one: angle from the animation (mirrored when facing), radius 0x70+16. */
void common_HoldCurrentObjOnCircle(Obj *o) {
    s32 a = *(u16 *)((u8 *)o->anim + 4);
    o->rotY = a;
    if (o->dirFlags & 1) {
        if (a < 0x41) {
            o->rotY = 0x80 - a;
        } else if (a < 0xC0) {
            o->rotY = 0x80 - a;
        } else {
            o->rotY = 0x180 - a;
        }
    }
    g_HeldObj->dirFlags = o->dirFlags & 1;
    g_HeldObj->xRef->h.i = o->xRef->h.i + Math_CosScale((u8)o->rotY, g_HeldObj->boxHalfH + 0x10);
    g_HeldObj->y.h.i = o->y.h.i + Math_SinScale((u8)o->rotY, g_HeldObj->boxHalfH + 0x10);
    g_HeldObj->rot = (o->rotY - 0xC0) & 0xFF;
}

/* Probably: carry the current object (g_HeldObj) along with this one, move, and stop vertical motion when it lands or hits ground. */
void common_CarryCurrentObjMove(Obj *o) {
    Obj *c = g_HeldObj;
    c->xRef->h.i = o->xRef->h.i;
    c->y.h.i = o->y.h.i + c->boxHalfH;
    common_SetFacingFromPad(o);
    common_ApplyGroupJumpGravity(o);
    Obj_ApplyVelY2(o);
    Anim_Tick(o);
    if (o->velY2 > 0) {
        o->groundState = 2;
        o->rotX = 0;
        o->velY2 = 0;
        o->substate3 = 1;
    }
    Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 0x10));
    if (Coll_ClampOrProbeCeiling(o)) {
        o->groundState = 2;
        o->rotX = 0;
        o->velY2 = 0;
        o->substate3 = 1;
    }
}

/* Probably: on button press, choose HUD animation 0xF (pad 0x40 held) or 0xE and enter sub-state 7 = 2. */
void common_CheckButtonHudAnimEF(Obj *o) {
    if ((sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump)) {
        if (g_PadHeld[0] & JP_PAD(0x40)) {
            *(s16 *)(g_PlayerWork + 0x2C) = 0xF;
        } else {
            *(s16 *)(g_PlayerWork + 0x2C) = 0xE;
        }
        o->groundState = 0;
        o->velY2 = 0;
        o->substate3 = 2;
    }
}

/* Probably: if a button (mask sp_PadPressed) is pressed/held, set HUD 0x2C = 15 and sub-state 7 = 2. */
void common_CheckButtonHudAnimF(Obj *o) {
    if ((sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump)) {
        *(s16 *)(g_PlayerWork + 0x2C) = 0xF;
        o->velY2 = 0;
        o->substate3 = 2;
    }
}

/* Carry a held object through a jump and release it according to its type. */
void common_CarryObjJumpRelease(Obj *o) {
    Obj *child;
    /* Preserve the call argument in a0 across the two drift updates. */
    register Obj *actor asm("a0");

    switch (o->substate3) {
    case 0:
        g_HeldObj->dirFlags = o->dirFlags & 1;
        g_HeldObj->rot = o->rotY - 192;
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        g_HeldObj->xRef->h.i = o->xRef->h.i;
        g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
        common_SetFacingFromPad(o);
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->velY2 > 0) {
            o->groundState = 2;
            o->rotX = 0;
            o->velY2 = 0;
            o->substate3 = 1;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            o->groundState = 2;
            o->rotX = 0;
            o->velY2 = 0;
            o->substate3 = 1;
        }
        if ((sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump)) {
            if (g_PadHeld[0] & JP_PAD(0x40))
                *(u16 *)(g_PlayerWork + 44) = 15;
            else
                *(u16 *)(g_PlayerWork + 44) = 14;
            o->groundState = 0;
            o->velY2 = 0;
            o->substate3 = 2;
        }
        break;
    case 1:
        common_SetFacingFromPad(o);
        g_HeldObj->dirFlags = o->dirFlags & 1;
        g_HeldObj->xRef->h.i = o->xRef->h.i;
        g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
        g_HeldObj->rot = o->rotY - 192;
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        common_MoveVelX2AndFinish(actor);
        Anim_Tick(o);
        if (o->hitFlag || Coll_RecordFirstGroundSpan(o, o->xRef->h.i, (s16)(o->y.h.i + 48)) ||
            (sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump) || Coll_ProbeGroundThreePoints(o, 4, 0)) {
            if (g_PadHeld[0] & JP_PAD(0x40))
                *(u16 *)(g_PlayerWork + 44) = 15;
            else
                *(u16 *)(g_PlayerWork + 44) = 14;
            o->groundState = 0;
            o->velY2 = 0;
            o->substate3 = 2;
        }
        break;
    case 2:
        if (*(u16 *)(g_PlayerWork + 46) != *(u16 *)(g_PlayerWork + 44)) {
            g_HeldObj->substate2 = 7;
            common_SetAnimFromStatus(o);
            Anim_ReloadCountdown(o);
            *(u16 *)(g_PlayerWork + 46) = *(u16 *)(g_PlayerWork + 44);
        }
        if (Anim_Tick(o)) {
            Sound_Play(34, 35);
            switch (g_HeldObj->type) {
            case 33:
            case 59: case 60: case 61: case 62:
            case 63: case 64: case 65: case 66:
                break;
            default:
                child = PoolEC_Alloc();
                if (child) {
                    child->active = 1;
                    child->type = 1;
                    switch (g_HeldObj->type) {
                    case 0:
                        child->subtype = 3;
                        break;
                    case 2:
                        switch (g_Stage) {
                        case 0: case 1: case 2:
                            child->subtype = 0;
                            break;
                        case 3:
                            child->subtype = 8;
                            break;
                        }
                        break;
                    case 58:
                        child->subtype = 12;
                        break;
                    case 26:
                        child->type = 4;
                        child->subtype = 0;
                        break;
                    case 39:
                        child->subtype = 13;
                        break;
                    case 8:
                        child->subtype = 1;
                        break;
                    case 30:
                        child->subtype = 9;
                        break;
                    case 10:
                        child->subtype = 4;
                        child->renderFlags = g_HeldObj->renderFlags;
                        break;
                    case 19:
                        child->subtype = 5;
                        break;
                    case 40:
                        child->subtype = 7;
                        break;
                    case 11:
                        child->subtype = g_HeldObj->subtype * 2;
                        break;
                    case 56:
                        child->subtype = g_HeldObj->subtype + 10;
                        break;
                    }
                    child->dirFlags = o->dirFlags & 1;
                    if (g_PadHeld[0] & JP_PAD(0x40))
                        child->dirFlags |= 2;
                    child->x.h.i = o->x.h.i;
                    child->y.h.i = o->y.h.i;
                    child->z.h.i = o->z.h.i;
                    child->xRef->h.i += (o->dirFlags & 1) ? -16 : 16;
                }
                break;
            }
            o->velY2 = 0;
            common_SetHudAnimIfChanged(o, 29);
            o->rot = 512;
            o->substate3 = 3;
        } else {
            common_HoldCurrentObjOnCircle(o);
        }
        break;
    case 3:
        switch (g_HeldObj->type) {
        case 19: {
            Obj *link;
            for (link = g_HeldObj->parent; link; link = link->parent)
                link->state = 3;
            for (link = g_HeldObj->child; link; link = link->child)
                link->state = 3;
            break;
        }
        case 33:
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            g_HeldObj->substate2 = 0;
            break;
        case 59: case 60: case 61: case 62:
        case 63: case 64: case 65: case 66:
            g_HeldObj->state = 2;
            g_HeldObj->substate = 3;
            g_HeldObj->substate2 = 0;
            g_HeldObj->dirFlags = o->dirFlags & 1;
            if (g_PadHeld[0] & JP_PAD(0x40))
                g_HeldObj->dirFlags |= 2;
            break;
        default:
            g_HeldObj->state = 3;
            break;
        }
        o->moveSpeed = 256;
        o->groundState = 2;
        o->actionId = 1;
        o->velY2 = 0;
        o->substate3 = 4;
        break;
    case 4:
        common_TurnToFacingAndCheckGrab(o);
        break;
    }
}

/* Carry the linked actor through a jump and spawn its replacement on release. */
void common_CarryObjJumpSpawnReplace(Obj *o) {
    Obj *child;

    switch (o->substate3) {
    case 0:
        g_HeldObj->rot = o->rotY - 192;
        g_HeldObj->xRef->h.i = o->xRef->h.i;
        g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
        common_SetFacingFromPad(o);
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->velY2 > 0) {
            o->groundState = 2;
            o->rotX = 0;
            o->velY2 = 0;
            o->substate3 = 1;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            o->groundState = 2;
            o->rotX = 0;
            o->velY2 = 0;
            o->substate3 = 1;
        }
        if ((sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump)) {
            *(u16 *)(g_PlayerWork + 44) = 15;
            o->velY2 = 0;
            o->substate3 = 2;
        }
        break;
    case 1:
        common_SetFacingFromPad(o);
        g_HeldObj->xRef->h.i = o->xRef->h.i;
        g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
        g_HeldObj->rot = o->rotY - 192;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->hitFlag || Coll_RecordFirstGroundSpan(o, o->xRef->h.i, (s16)(o->y.h.i + 64)) ||
            (sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump) || Coll_ProbeGroundThreePoints(o, 4, 0)) {
            o->groundState = 0;
            o->velY2 = 0;
            o->substate3 = 2;
        }
        break;
    case 2:
        common_SetHudAnimIfChanged(o, 15);
        if (Anim_Tick(o)) {
            Sound_Play(34, 35);
            child = PoolEC_Alloc();
            if (child) {
                child->active = 1;
                child->type = 2;
                child->dirFlags = (o->dirFlags & 1) | 2;
                child->x.h.i = o->x.h.i;
                child->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
                child->z.h.i = o->z.h.i;
                child->brightness = g_HeldObj->brightness;
                child->texSlot = g_HeldObj->texSlot;
                child->subtype = g_HeldObj->subtype;
                child->variant = g_HeldObj->variant;
            }
#ifndef VERSION_JP
            g_HeldObj->state = 3;
            o->actionId = 1;
#endif
            o->velY2 = 0;
            o->substate3 = 3;
        } else {
            common_HoldCurrentObjOnCircle(o);
        }
        break;
    case 3:
#ifdef VERSION_JP
        g_HeldObj->state = 3;
        common_SetHudAnimIfChanged(o, 29);
        o->rot = 512;
        o->moveSpeed = 256;
        o->groundState = 2;
        o->actionId = 1;
        o->velY2 = 0;
        o->substate3 = 4;
#else
        common_SetHudAnimIfChanged(o, 29);
        o->rot = 512;
        o->moveSpeed = 256;
        o->groundState = 2;
        o->velY2 = 0;
        o->substate3 = 4;
#endif
        break;
    case 4:
        common_TurnToFacingAndCheckGrab(o);
        break;
    }
}


/* Probably: reset; if the current object is type 0x1C pick state 0x2A/0x2B by g_MushroomEffect and set 0xAB bit 7. */
void common_ResetAndPickState2A2B(Obj *o) {
    o->rot = common_slopeRotTable[o->slopeAngle];
    g_PlayerWork[8] = 0;
    o->groundState = 0;
    o->eventFlag = 0;
    o->actionId = 0;
    o->rotX = 0;
    o->moveSpeed = 0;
    o->velY2 = 0;
    if (g_HeldObj->type == 0x1C) {
        switch (g_MushroomEffect) {
        case 1:
            o->actionId = 0;
            o->substate = 0x2A;
            o->substate2 = 0;
            o->statusFlags |= 0x80;
            break;
        case 2:
            o->actionId = 0;
            o->substate = 0x2B;
            o->substate2 = 0;
            o->statusFlags |= 0x80;
            break;
        default:
            o->actionId = 0;
            o->substate = 0;
            o->substate2 = 0;
            break;
        }
    } else {
        o->substate = 0;
        o->substate2 = 0;
    }
}

/* Probably: begin an attack/grab: clear flags, HUD timer 14, mark 0xAB bit 7 for object 0x1C (g_MushroomEffect 1-2), latch button 0xA7, sub-state 2/3. */
void common_BeginGrabAttack1C(Obj *o) {
    Obj *c;
    u8 *h;
    g_PlayerWork[8] = 0;
    o->ledgeFall = 0;
    h = g_PlayerWork;
    c = g_HeldObj;
    o->moveSpeed = 0;
    *(s16 *)(h + 0x20) = 0xE;
    if (c->type == 0x1C) {
        switch (g_MushroomEffect) {
        case 1:
        case 2:
            o->statusFlags |= 0x80;
            break;
        }
    }
    if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
        o->eventFlag = 1;
    }
#ifdef VERSION_JP
    {
        s32 a = 0x10;
        o->rotX = 0;
        if (o->dirFlags & 1) {
            a = 0xF0;
        }
        o->timer = 10;
        o->substate = 2;
        o->rotY = a;
        o->rot = 0;
        o->substate2 = 3;
    }
#else
    INIT_HEADING_10(o);
    o->substate = 2;
    o->substate2 = 3;
#endif
}

/* Carry and release the linked actor, then test for landing or another grab. */
void common_CarryReleaseCheckLand(Obj *o) {
    /* Keep the call argument in a0 during the drift updates. */
    register Obj *actor asm("a0");

    switch (o->substate3) {
    case 0:
        g_HeldObj->dirFlags = o->dirFlags & 1;
        g_HeldObj->xRef2->h.i = o->xRef2->h.i;
        g_HeldObj->substate = 1;
        g_HeldObj->substate2 = 6;
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        common_AdjustHorizAirSpeed(actor);
        if (g_HeldObj->type != 28)
            o->xRef->w += o->velX2 * 256;
        g_HeldObj->xRef->h.i = o->xRef->h.i;
        g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
        common_SetFacingFromPad(o);
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->velY2 > 0) {
            o->rotX = 0;
            o->groundState = 2;
            o->velY2 = 0;
            o->substate3 = 1;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            o->rotX = 0;
            o->groundState = 2;
            o->velY2 = 0;
            o->substate3 = 1;
        }
        if ((sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump)) {
            *(u16 *)(g_PlayerWork + 44) = 15;
            o->velY2 = 0;
            o->substate3 = 2;
        }
        break;
    case 1:
        common_SetFacingFromPad(o);
        g_HeldObj->dirFlags = o->dirFlags & 1;
        g_HeldObj->xRef->h.i = o->xRef->h.i;
        g_HeldObj->y.h.i = o->y.h.i + g_HeldObj->boxHalfH;
        g_HeldObj->rot = o->rotY - 192;
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        common_AdjustHorizAirSpeed(actor);
        if (g_HeldObj->type != 28)
            o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->hitFlag || Coll_RecordFirstGroundSpan(o, o->xRef->h.i, (s16)(o->y.h.i + 48)) ||
            (sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump) || Coll_ProbeGroundThreePoints(o, 4, 0)) {
            o->velY2 = 0;
            o->substate3 = 2;
        }
        break;
    case 2:
        common_SetHudAnimIfChanged(o, 15);
        if (Anim_Tick(o)) {
            Sound_Play(34, 35);
            o->velY2 = 0;
            *(u16 *)(g_PlayerWork + 44) = 29;
            o->substate3 = 3;
        } else {
            common_HoldCurrentObjOnCircle(o);
        }
        break;
    case 3:
        switch (g_HeldObj->type) {
        case 31:
            g_HeldObj->state = 2;
            g_HeldObj->substate = 1;
            break;
        case 3: case 43:
            g_HeldObj->state = 2;
            g_HeldObj->substate = 2;
            break;
        case 18:
            g_HeldObj->state = 2;
            g_HeldObj->substate = 3;
            break;
        case 28:
            o->statusFlags = 0;
            switch (g_HeldObj->subtype) {
            case 0: case 1: case 2:
                g_MushroomEffect = g_HeldObj->subtype;
                break;
            case 4:
                g_MouseFormActive = 1;
                break;
            }
            {
                /* Separate pointer registers keep these release paths distinct. */
                register Obj *held asm("v0") = g_HeldObj;
                held->substate = 3;
            }
            break;
        default:
            {
                register Obj *held asm("v1") = g_HeldObj;
                held->state = 3;
            }
            g_HeldObj->substate = 0;
            break;
        }
        /* Finish the state reset before setting up the animation call. */
        do {
            g_HeldObj->substate2 = 0;
        } while (0);
        common_SetAnimFromStatus(o);
        Anim_ReloadCountdown(o);
        *(u16 *)(g_PlayerWork + 46) = *(u16 *)(g_PlayerWork + 44);
        o->rot = 512;
        o->moveSpeed = 256;
        o->groundState = 2;
        o->actionId = 1;
        o->velY2 = 0;
        o->substate3 = 4;
        break;
    case 4:
        actor = o;
        do {
            o->xRef->w += g_WindVelX * 256;
        } while (0);
        o->y.w += g_WindVelY * 256;
        common_SetFacingFromPad(actor);
        common_MoveVelX2AndFinish(o);
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->eventFlag = 0;
            o->actionFlag = 0;
            o->substate = 14;
            o->substate2 = 0;
            o->statusFlags &= 127;
            break;
        }
        if (o->hitFlag == 1) {
            o->rot = common_slopeRotTable[o->slopeAngle];
            g_PlayerWork[8] = 0;
            o->groundState = 0;
            o->eventFlag = 0;
            o->actionId = 0;
            o->rotX = 0;
            o->moveSpeed = 0;
            o->velY2 = 0;
            if (g_HeldObj->type == 0x1C) {
                switch (g_MushroomEffect) {
                case 1:
                    o->actionId = 0;
                    o->substate = 0x2A;
                    o->substate2 = 0;
                    o->statusFlags |= 0x80;
                    break;
                case 2:
                    o->actionId = 0;
                    o->substate = 0x2B;
                    o->substate2 = 0;
                    o->statusFlags |= 0x80;
                    break;
                default:
                    o->actionId = 0;
                    o->substate = 0;
                    o->substate2 = 0;
                    break;
                }
            } else {
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->rot = common_slopeRotTable[o->slopeAngle];
            g_PlayerWork[8] = 0;
            o->groundState = 0;
            o->eventFlag = 0;
            o->actionId = 0;
            o->rotX = 0;
            o->moveSpeed = 0;
            o->velY2 = 0;
            if (g_HeldObj->type == 0x1C) {
                switch (g_MushroomEffect) {
                case 1:
                    o->actionId = 0;
                    o->substate = 0x2A;
                    o->substate2 = 0;
                    o->statusFlags |= 0x80;
                    break;
                case 2:
                    o->actionId = 0;
                    o->substate = 0x2B;
                    o->substate2 = 0;
                    o->statusFlags |= 0x80;
                    break;
                default:
                    o->actionId = 0;
                    o->substate = 0;
                    o->substate2 = 0;
                    break;
                }
            } else {
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        if (o->dirFlags & 1) {
            o->rot += 16;
            if (o->rot >= 768) {
                Obj *c;
                u8 *h;
                o->rot = 768;
                g_PlayerWork[8] = 0;
                o->ledgeFall = 0;
                h = g_PlayerWork;
                c = g_HeldObj;
                o->moveSpeed = 0;
                *(s16 *)(h + 0x20) = 0xE;
                if (c->type == 0x1C) {
                    switch (g_MushroomEffect) {
                    case 1:
                    case 2:
                        o->statusFlags |= 0x80;
                        break;
                    }
                }
                if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
                    o->eventFlag = 1;
                }
                INIT_HEADING_10(o);
                o->substate = 2;
                o->substate2 = 3;
            }
        } else {
            o->rot -= 16;
            if (o->rot <= 256) {
                Obj *c;
                u8 *h;
                o->rot = 256;
                g_PlayerWork[8] = 0;
                o->ledgeFall = 0;
                h = g_PlayerWork;
                c = g_HeldObj;
                o->moveSpeed = 0;
                *(s16 *)(h + 0x20) = 0xE;
                if (c->type == 0x1C) {
                    switch (g_MushroomEffect) {
                    case 1:
                    case 2:
                        o->statusFlags |= 0x80;
                        break;
                    }
                }
                if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
                    o->eventFlag = 1;
                }
                INIT_HEADING_10(o);
                o->substate = 2;
                o->substate2 = 3;
            }
        }
        if (o->actionId < 2) {
            g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(o, 0);
            if (g_LinkedObj) {
                g_PlayerWork[8] = 0;
                *(u16 *)(g_PlayerWork + 32) = 0;
                o->actionId = 0;
                o->eventFlag = 0;
                o->groundState = 0;
                o->moveSpeed = 0;
                common_SelectActionFromContact(o, (s32)g_LinkedObj == 1);
            }
        }
        if (o->substate == 15 && !o->contactState)
            common_HandleButtonByHoldMode(o, 1);
        break;
    }
}

/* Update the linked actor, apply drift and change state when falling or touching ground. */
void common_CarryDriftCheckFall(Obj *o) {
    /* Prepare the actor argument before the separate X and Y movement updates. */
    register Obj *actor asm("a0");

    switch (o->substate3) {
    case 0:
        o->velX2 = 0;
        if (g_HeldObj->type == 41) {
            g_HeldObj->substate = 3;
        } else {
            g_HeldObj->substate = 1;
            o->actionId = 0;
        }
        Sound_Play(34, 35);
        o->substate3++;
        /* fall through */
    case 1:
        actor = o;
        do {
            o->xRef->w += g_WindVelX << 8;
        } while (0);
        o->y.w += g_WindVelY << 8;
        common_MoveVelX2AndFinish(actor);
        Anim_Tick(o);
        /* Both paths finish the motion resets before checking input. */
        if (o->velY2 > 0) {
            *(volatile s32 *)&o->rotX = 0;
            o->groundState = 2;
            *(volatile s16 *)&o->velY2 = 0;
            o->actionId = 1;
            if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            INIT_HEADING_10(o);
            o->substate = 2;
            o->substate2 = 3;
            o->substate3 = 0;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            *(volatile s32 *)&o->rotX = 0;
            o->groundState = 2;
            o->actionId = 1;
            *(volatile s16 *)&o->velY2 = 0;
            if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            INIT_HEADING_10(o);
            o->substate = 2;
            o->substate2 = 3;
            o->substate3 = 0;
        }
        break;
    }
}

extern void x09_MoveLinkedObjCarrierRelease(Obj *);
extern void x01_SpawnLinkedEffectSub5(Obj *);

/* Position the held object and dispatch its action by type. */
void common_PositionHeldDispatchType(Obj *o) {
    switch (o->substate2) {
    case 0:
        switch (g_HeldObj->type) {
        case 19:
            ((Obj *)g_PlayerWork)->timer = 0;
            g_HeldObj->rotX = 0;
            common_SelectJumpVelByHold(o);
            break;
        case 0: case 2: case 8: case 10: case 11:
        case 30: case 33: case 40: case 56:
        case 58: case 59: case 60: case 61: case 62:
        case 63: case 64: case 65: case 66:
        case 18:
            g_HeldObj->dirFlags = o->dirFlags & 1;
            /* fall through */
        case 4: case 26:
            ((Obj *)g_PlayerWork)->timer = 0;
            g_HeldObj->xRef->h.i = o->xRef->h.i + ((o->dirFlags & 1) ? 8 : -8);
            goto lift;
        case 3: case 28: case 31: case 43:
            ((Obj *)g_PlayerWork)->timer = 0;
            g_HeldObj->dirFlags = o->dirFlags & 1;
            g_HeldObj->xRef->h.i = o->xRef->h.i + ((o->dirFlags & 1) ? 8 : -8);
            goto lift;
        case 41:
            if (g_HeldObj->scriptControl != 1)
                goto offset;
            /* fall through */
        case 14:
            ((Obj *)g_PlayerWork)->timer = 13;
            o->velY2 = -1536;
            break;
        offset:
            ((Obj *)g_PlayerWork)->timer = 0;
            g_HeldObj->xRef->h.i = o->xRef->h.i + ((o->dirFlags & 1) ? 8 : -8);
        lift:
            g_HeldObj->y.h.i = o->y.h.i + 8;
            g_HeldObj->rot = o->rotY - 192;
            common_SelectJumpVelByHold(o);
            break;
        }
        common_SetFacingFromPad(o);
        o->rotY = 448;
        o->rot = 0;
        o->slopeAngle = o->moveSpeed = 0;
        g_PlayerWork[9] = g_HeldObj->type;
        o->hitFlag = 0;
        o->velY = 0;
        common_SetHudAnimIfChanged(o, 13);
        if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm))
            o->eventFlag = 1;
        else
            o->eventFlag = 0;
        o->substate2 = 1;
        o->substate3 = 0;
        /* fall through */
    case 1:
        if (g_PlayerWork[9] != 14)
            common_ExtendVariableJump(o);
        /* fall through */
    case 2:
        switch (g_PlayerWork[9]) {
        case 0: case 2: case 8: case 10: case 11:
        case 30: case 33: case 40: case 56:
        case 58: case 59: case 60: case 61: case 62:
        case 63: case 64: case 65: case 66:
            common_CarryObjJumpRelease(o);
            break;
        case 3: case 18: case 28: case 31: case 43:
            common_CarryReleaseCheckLand(o);
            break;
        case 41:
            if (g_HeldObj->scriptControl == 1)
                goto scripted;
            /* fall through */
        case 4:
            common_CarryObjJumpSpawnReplace(o);
            break;
        case 14:
        scripted:
            common_CarryDriftCheckFall(o);
            break;
        case 26:
            x09_MoveLinkedObjCarrierRelease(o);
            break;
        case 19:
            x01_SpawnLinkedEffectSub5(o);
            break;
        }
        break;
    }
}

void x10_MoveTowardLinkedObjBtn(Obj *);
void x10_CarryLinkedObjPlayRelease(Obj *);
void x14_AlignPlayerLinkedObjRelease(Obj *);

/* Reset movement, then dispatch by the linked object's type. */
void common_ResetMotionDispatchLinked(Obj *o) {
    if (o->substate2 == 0) {
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        o->timer = 0;
        o->moveSpeed = 0;
        o->workA = 0;
        o->slopeAngle = 0;
        o->rot = 0;
        o->dirFlags &= 1;
        g_PlayerWork[0] = 0;
        common_SetHudAnimIfChanged(o, 13);
        o->substate3 = 0;
        o->substate2++;
    } else {
        switch (g_HeldObj->type) {
        case 14:
            x10_MoveTowardLinkedObjBtn(o);
            break;
        case 39:
            x10_CarryLinkedObjPlayRelease(o);
            break;
#ifdef VERSION_JP
        default:
            x14_AlignPlayerLinkedObjRelease(o);
            break;
#else
        case 61:
            x14_AlignPlayerLinkedObjRelease(o);
            break;
        default:
            common_HandControlAndClear(o);
            o->groundState = 0;
            o->hitFlag = 0;
            o->actionId = 0;
            o->moveSpeed = 0;
            o->substate = 62;
            o->substate2 = 0;
            break;
#endif
        }
    }
}

void common_ApplyFourDecelRates(Obj *);

/* Run a timed movement animation for forty or sixty ticks, then restore the angle. */
void common_TimedMoveAnim40Or60(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->moveSpeed = 0;
        common_SetHudAnimIfChanged(o, 40);
        Sound_PlayGetChannel(32);
        if (o->statusFlags & 128) {
            o->active = 3;
            o->timer = 60;
            o->substate2++;
        } else {
            o->timer = 40;
            o->substate2 = 2;
        }
        break;
    case 1:
        common_WrapTurnByteAngle(o);
        if (o->velY2 > 1024) {
            o->actionId = 1;
            g_PlayerWork[30] = 0;
            g_PlayerWork[31] = 0;
            INIT_HEADING_10(o);
            o->substate = 2;
            o->substate2 = 3;
        }
        common_LiftYBySubtypeIndex(o);
        common_ApplyFourDecelRates(o);
        common_MoveWithWindDrift(o);
        Anim_Tick(o);
        if (--o->timer <= 0) {
            o->active = 1;
            o->moveSpeed = 0;
            o->actionId = 0;
            o->statusFlags = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    case 2:
        o->statusFlags = 1;
        o->dirFlags = (o->dirFlags & 1) | 2;
        o->substate2++;
        /* fall through */
    case 3:
        common_WrapTurnByteAngle(o);
        if (o->velY2 > 1024) {
            o->actionId = 1;
            g_PlayerWork[30] = 0;
            g_PlayerWork[31] = 0;
            INIT_HEADING_10(o);
            o->substate = 2;
            o->substate2 = 3;
        }
        common_LiftYBySubtypeIndex(o);
        common_ApplyFourDecelRates(o);
        common_MoveWithWindDrift(o);
        Anim_Tick(o);
        if (--o->timer <= 0) {
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->statusFlags = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

/* Run a timed animation with optional horizontal movement and restore the normal state. */
void common_TimedMoveAnimRestore(Obj *o) {
    /* Separate the facing mask from the signed launch speed. */
    register u16 flags asm("v0");
    register s32 speed asm("a0");

    switch (o->substate2) {
    case 0:
        o->moveSpeed = 0;
        common_SetHudAnimIfChanged(o, 41);
        Sound_Play(37, 40);
        if (o->statusFlags & 128) {
            o->active = 3;
            o->timer = 60;
            o->substate2++;
        } else {
            o->timer = 30;
            o->substate2 = 2;
            common_SetHudAnimIfChanged(o, 54);
        }
        break;
    case 1:
        common_WrapTurnByteAngle(o);
        common_LiftYBySubtypeIndex(o);
        common_MoveWithWindDrift(o);
        Anim_Tick(o);
        if (--o->timer <= 0) {
            o->active = 1;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->moveSpeed = 0;
            o->actionId = 0;
            o->statusFlags = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    case 2:
        o->statusFlags = 2;
        o->actionId = 2;
        flags = o->dirFlags & 1;
        o->dirFlags = flags;
        speed = flags ? -640 : 640;
        o->moveSpeed = speed;
        o->substate2++;
        /* fall through */
    case 3:
        common_WrapTurnByteAngle(o);
        common_LiftYBySubtypeIndex(o);
        common_MoveWithWindDrift(o);
        Anim_Tick(o);
        if (--o->timer <= 0) {
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->moveSpeed = 0;
            o->actionId = 0;
            o->statusFlags = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

void x03_RunAnim42TwoTimed(void);
void x04_RunAnim42ChangingEvent(void);

/* Probably: stage-dependent hook (stage 3 / stage 4). */
void common_StageHook3Or4(Obj *o) {
    switch (g_GameState.stage) {
    case 3:
        x03_RunAnim42TwoTimed();
        break;
    case 4:
        x04_RunAnim42ChangingEvent();
        break;
    }
}

void common_AccelTowardFacingOrStop(Obj *);

/* Select the starting animation and respond to facing, input and ground contact. */
void common_PlayerSlideInitAndInput(Obj *o) {
    switch (o->substate2) {
    case 0:
#ifndef VERSION_JP
        o->padD4[1] = 0;
        o->padD4[2] = 0;
        o->padD4[3] = 0;
        o->padBF[0] = 0;
#endif
        o->velX2 = 0;
        o->velY2 = 0;
        *(u16 *)(g_PlayerWork + 44) = 26;
        if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
            *(u16 *)(g_PlayerWork + 44) = 42;
        if (*(u16 *)(g_PlayerWork + 46) != *(u16 *)(g_PlayerWork + 44)) {
            common_SetAnimFromStatus(o);
            Anim_ReloadCountdown(o);
            *(u16 *)(g_PlayerWork + 46) = *(u16 *)(g_PlayerWork + 44);
        }
        o->substate2++;
        /* fall through */
    case 1:
        common_SetFacingAndVertFromPad(o);
        common_WrapTurnByteAngle(o);
        common_AccelTowardFacingOrStop(o);
        if (o->hitFlag & 2) {
            Anim_Tick(o);
            common_AccelTowardFacingOrStop(o);
            o->hitFlag = 1;
        }
        common_MoveWithWindDrift(o);
        common_LiftYBySubtypeIndex(o);
        common_ContactResponseOrFall(o);
        if (Anim_Tick(o)) {
            o->groundState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->substate = 0;
            o->substate2 = 0;
            break;
        }
        if ((o->dirFlags & 1) && o->moveSpeed < 0) {
            o->substate = 1;
            o->substate2 = 0;
        }
        if (!(o->dirFlags & 1) && o->moveSpeed > 0) {
            o->substate = 1;
            o->substate2 = 0;
        }
        if ((o->dirFlags & 2) && o->dirFlags < 4) {
            *(u16 *)(g_PlayerWork + 46) = 0xFFFF;
            o->substate = 0;
            o->substate2 = 0;
        }
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            o->groundState = 1;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->substate = 2;
            o->substate2 = 0;
        }
        common_HandleButtonByHoldMode(o, 0);
        break;
    case 2:
        Anim_Tick(o);
        common_WrapTurnByteAngle(o);
        Obj_ApplyVelY2(o);
        o->velY2 += 48;
        if (o->velY2 > 0)
            o->groundState = 2;
        if (!o->hitFlag && Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->groundState = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}


/* Probably: (re)initialise the player-like object: clear flags, clamp 0xB2 to +-0x144 by facing, sub-state 1. */
void common_InitSlideSpeedClamp(Obj *o) {
    o->auxFlag = 1;
    o->wallFlags = 0;
    o->auxParamA = 0;
    OBJ_ACTIVE_WEAPONS(o) = 0;
    g_PlayerWork[0] = 0;
    o->moveTable = g_MoveTableBounceC;
    o->actionId = 0;
    o->brightness = 0;
    o->interactFlag = 0;
    o->rotX = 0;
    o->rotY = 0;
    o->rot = 0;
    g_PlayerWork[8] = o->groundAttr & 1;
    if (g_PlayerWork[8] == 0) {
        if (o->moveSpeed < -0x144) {
            o->moveSpeed = -0x144;
        }
    } else {
        if (o->moveSpeed > 0x144) {
            o->moveSpeed = 0x144;
        }
    }
    o->substate2 = 1;
    o->dirFlags = o->groundAttr & 1;
}

/* Increase the turn at high speed and play a stage-specific sound every 32 ticks. */
void common_SlideHighSpeedTurnSfx(Obj *o) {
    u8 amount;
    s32 angle;

    if ((u16)(o->moveSpeed + 324) > 648) {
        *(u16 *)(g_PlayerWork + 0x2C) = 17;
        if (*(u16 *)(g_PlayerWork + 0x2E) != 17) {
            o->rotX = 0;
            common_SetAnimFromStatus(o);
            Anim_ReloadCountdown(o);
            *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
        }
        o->interactFlag = 1;
        amount = o->brightness;
        if (amount < 255)
            amount += 2;
        o->brightness = amount;
        if (o->dirFlags & 1)
            angle = (256 - (o->brightness >> 2)) & 255;
        else
            angle = o->brightness >> 2;
        o->rot = angle;
        if (!(*(u16 *)&sp_FrameCount & 31)) {
            switch (g_Stage) {
            case 0:
                Sound_Play(55, 2);
                break;
            case 1:
                switch (g_Area) {
                case 0:
                case 1:
                    Sound_Play(63, 2);
                    break;
                case 3:
                    Sound_Play(89, 2);
                    break;
                case 5:
                    Sound_Play(144, 2);
                    break;
                }
                break;
            }
        }
    } else {
        common_SelectMoveAnim((u8 *)o);
        common_SetFacingAndVertFromPad(o);
        g_PlayerWork[8] = 0;
        o->groundState = 0;
        o->rotY = 0;
        o->interactFlag = 0;
        o->substate = 1;
        o->substate2 = 0;
    }
    Anim_Tick(o);
    common_WrapTurnByteAngle(o);
    o->y.w += 18 << 16;
}

/* Probably: enter state 0x10/2; when flags 0xA6 bits 1-2 set, also stop all motion. */
#ifndef VERSION_JP
void common_EnterState10Sub2(Obj *o) {
    o->groundState = 1;
    o->rotY = -0x100;
    o->interactFlag = 0;
    if (o->ceilingHitSide & 6) {
        o->moveSpeed = 0;
        o->velX = 0;
        o->velY = 0;
        o->velX2 = 0;
        o->velY2 = 0;
    }
    o->substate = 0x10;
    o->substate2 = 2;
}
#endif

void common_AdjustSpeedTwoDirFlags(Obj *);

/* Limit horizontal speed, turn through the fall and check for a jump on landing. */
void common_SlideFallAndLandJump(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        g_PlayerWork[0] = 0;
        o->moveTable = g_MoveTableBounceC;
        o->actionId = 0;
        o->brightness = 0;
        o->interactFlag = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        g_PlayerWork[8] = o->groundAttr & 1;
        if (g_PlayerWork[8] == 0) {
            if (o->moveSpeed < -0x144) {
                o->moveSpeed = -0x144;
            }
        } else {
            if (o->moveSpeed > 0x144) {
                o->moveSpeed = 0x144;
            }
        }
        o->substate2 = 1;
        o->dirFlags = o->groundAttr & 1;
        /* fall through */
    case 1:
        common_SlideHighSpeedTurnSfx(o);
        common_AdjustSpeedTwoDirFlags(o);
        common_MoveWithWindDrift(o);
        if (!o->groundAttr) {
            if (g_PlayerWork[8] == o->dirFlags)
                goto fall;
            g_PlayerWork[8] = 0;
            o->groundState = 0;
            o->rotY = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->interactFlag = 0;
            o->substate = 1;
            o->substate2 = 0;
        } else if (o->ceilingHitSide >= 2) {
        fall:
            o->groundState = 1;
            o->rotY = -256;
            o->interactFlag = 0;
            if (o->ceilingHitSide & 6) {
                o->moveSpeed = 0;
                o->velX = 0;
                o->velY = 0;
                o->velX2 = 0;
                o->velY2 = 0;
            }
#ifndef VERSION_JP
            o->substate = 16;
#endif
            o->substate2 = 2;
        }
        common_ContactResponseOrFall(o);
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            /* Clear the flag before loading horizontal speed. */
            do {
                g_PlayerControlMode = 0;
            } while (0);
#endif
            if (o->moveSpeed > 512)
                o->moveSpeed = 512;
            if (o->moveSpeed < -512)
                o->moveSpeed = -512;
            o->interactFlag = 0;
            o->groundState = 1;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->substate = 2;
            o->substate2 = 0;
        }
        if (*(u16 *)(g_PlayerWork + 44) < 4)
            o->rot = (-o->slopeAngle * 4) & 255;
        if (o->interactFlag) {
#ifndef VERSION_JP
            if (!(*(u16 *)&sp_FrameCount & 3))
                Pad_StartVibration(0, 0, 255, 2);
#endif
            if (!(*(u16 *)&sp_FrameCount & 15))
                common_SpawnShortAreaEffect(o->xRef->h.i, o->y.h.i, o->xRef2->h.i, 0);
        }
        break;
    case 2:
        if (o->brightness + 32 > 255)
            o->brightness = 255;
        else
            o->brightness += 32;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        Obj_MoveXByFacingTable(o);
        Anim_Tick(o);
        o->rot = (o->dirFlags & 1) ? 256 - (o->brightness >> 2) : o->brightness >> 2;
        o->y.w += o->rotY * 256;
        o->rotY += 32;
        if (o->rotY > 0) {
            o->timer = 4;
            o->substate2 = 3;
        }
        break;
    case 3:
        if (!--o->timer) {
            o->groundState = 2;
            common_SetHudAnimIfChanged(o, 18);
            o->substate2++;
        }
        break;
    case 4:
        if (o->brightness - 32 < 0)
            o->brightness = 0;
        else
            o->brightness -= 32;
        Obj_MoveXByFacingTable(o);
        o->rot = (o->dirFlags & 1) ? 256 - (o->brightness >> 2) : o->brightness >> 2;
        o->y.w += o->rotY * 256;
        o->rotY += 32;
        if (!Coll_ProbeGroundThreePoints(o, 0, 0))
            break;
        if (Anim_Tick(o)) {
            o->eventFlag = 0;
            g_PlayerWork[8] = 0;
            o->groundState = 0;
            o->rotY = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->interactFlag = 0;
            if (!((o->dirFlags & 1) ? g_PadHeld[0] & JP_PAD(128) : g_PadHeld[0] & JP_PAD(32)))
                o->moveSpeed = 0;
            o->substate = 0;
            o->substate2 = 0;
        }
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            /* Clear the flag before loading horizontal speed. */
            do {
                g_PlayerControlMode = 0;
            } while (0);
#endif
            if (o->moveSpeed > 512)
                o->moveSpeed = 512;
            if (o->moveSpeed < -512)
                o->moveSpeed = -512;
            o->groundState = 1;
            o->interactFlag = 0;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            o->substate = 2;
            o->substate2 = 0;
        }
        break;
    }
}

/* Update facing and animation while descending, then handle contact or release. */
void common_SlideDescentUpdate(Obj *o) {
    volatile u16 *pad;

    switch (o->substate2) {
    case 0:
        g_PlayerWork[11] = o->dirFlags;
        o->dirFlags &= 1;
        /* Preserve the facing test and speed correction before the reset. */
        if (o->dirFlags & 1) {
            if (o->moveSpeed > 0)
                o->moveSpeed = -o->moveSpeed;
        } else if (o->moveSpeed < 0) {
            o->moveSpeed = -o->moveSpeed;
        }
        o->actionId = 0;
        o->groundState = 0;
        o->brightness = 0;
        o->auxFlag = 1;
        o->wallFlags = 0;
        o->auxParamA = 0;
        OBJ_ACTIVE_WEAPONS(o) = 0;
        o->rot = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->moveSpeed = 0;
        g_PlayerWork[0] = 0;
        o->interactFlag = 1;
        common_WrapTurnByteAngle(o);
        o->substate2++;
        /* fall through */
    case 1:
        pad = g_PadHeld;
        if (*pad & JP_PAD(160)) {
            if (*pad & JP_PAD(128))
                o->dirFlags = 1;
            if (*pad & JP_PAD(32))
                o->dirFlags = 0;
        }
        if (o->groundAttr & 1) {
            if (!(o->dirFlags & 1)) {
                common_SetHudAnimAndLatch(o, 8, 2);
                o->rot = 224;
            } else {
                common_SetHudAnimAndLatch(o, 17, 0);
                o->rot = 0;
            }
        } else if (o->dirFlags & 1) {
            common_SetHudAnimAndLatch(o, 8, 2);
            o->rot = 32;
        } else {
            common_SetHudAnimAndLatch(o, 17, 0);
            o->rot = 0;
        }
        o->y.w += 0x80000;
        common_AccelerateTowardFacing(o);
        common_MoveWithWindDrift(o);
        if (o->groundAttr & 2) {
            o->substate = 19;
            o->substate2 = 0;
            o->substate3 = 0;
        }
        if (!o->groundAttr) {
            if (*(u16 *)(g_PlayerWork + 44) == 8 && o->actionId < 2) {
                g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(o, 1);
                if (g_LinkedObj) {
                    g_PlayerWork[8] = 0;
                    *(u16 *)(g_PlayerWork + 32) = 0;
                    o->actionId = 0;
                    o->groundState = 0;
                    o->moveSpeed = 0;
                    common_SelectActionFromContact(o, (s32)g_LinkedObj == 1);
                }
            }
            if (o->dirFlags != (o->groundAttr & 1))
                o->moveSpeed = 0;
            o->interactFlag = 0;
            o->workA = 0;
            common_SetHudAnimIfChanged(o, 4);
            if (!g_PlayerWork[0]) {
                o->velX2 = 0;
                o->velY2 = 0;
                o->actionId = 1;
                o->y.h.i -= 4;
#ifdef VERSION_JP
                {
                    s32 _a = 0x10;
                    register s32 _t asm("v0");
                    o->rotX = 0;
                    if (o->dirFlags & 1) {
                        _a = 0xF0;
                    }
                    _t = 10;
                    pad = g_PadHeld;
                    o->rotY = _a;
                    o->rot = 0;
                    o->timer = _t;
                }
#else
                INIT_HEADING_10(o);
                pad = g_PadHeld;
#endif
                if (*pad & JP_PAD(128))
                    o->dirFlags = 1;
                if (*pad & JP_PAD(32))
                    o->dirFlags = 0;
                o->anim = g_PlayerIdleWindAnim;
                Anim_Step(o, 3);
                o->substate = 2;
                o->substate2 = 3;
                o->substate3 = 0;
                break;
            } else {
                o->velX2 = 0;
                o->velY2 = 0;
#ifdef VERSION_JP
                {
                    s32 _a = 0x10;
                    o->timer = 10;
                    o->rotX = 0;
                    if (o->dirFlags & 1) {
                        _a = 0xF0;
                    }
                    o->rotY = _a;
                    o->rot = 0;
                }
#else
                INIT_HEADING_10(o);
#endif
                pad = g_PadHeld;
                if (*pad & JP_PAD(128))
                    o->dirFlags = 1;
                if (*pad & JP_PAD(32))
                    o->dirFlags = 0;
                o->substate = 4;
                o->substate2 = 3;
                o->substate3 = 0;
            }
        }
        o->velX2 = 0;
        o->velY2 = 0;
        common_ContactResponseOrFall(o);
        break;
    }
}

/* Wait for the transition flag to clear, then move 120 units in depth. */
void common_DepthMove120AfterFlag(Obj *o) {
    switch (o->substate2) {
    case 0:
        g_PlayerWork[8] = o->active;
        o->velX2 = 120;
        o->active = 2;
        o->rot = 0;
        o->velY2 = 0;
        o->groundState = 0;
        o->wallFlags = 0;
        o->contactState = 0;
        o->pad9F[0] = 0;
        o->ledgeFall = 0;
        o->hitFlag = 0;
        o->depth = -20;
        o->slopeState = 2;
        o->dirFlags &= 1;
        common_SetHudAnimIfChanged(o, 43);
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (!g_TransitionActive)
            o->substate2++;
        break;
    case 2:
        Anim_Tick(o);
        if (sp_FadeTarget & 1)
            o->xRef2->h.i -= 5;
        else
            o->xRef2->h.i += 5;
        o->velX2 -= 5;
        if (o->velX2 == 0) {
            o->depth = -8;
            o->active = g_PlayerWork[8];
            o->groundState = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
        }
        break;
    }
}

/* Wait for the transition flag to clear, then move 90 units in depth. */
void common_DepthMove90AfterFlag(Obj *o) {
    s32 *stage = (s32 *)&g_Stage;

    switch (o->substate2) {
    case 0:
        g_PlayerWork[8] = o->active;
        o->velX2 = 90;
        o->active = 2;
        o->rot = 0;
        o->velY2 = 0;
        o->groundState = 0;
        o->wallFlags = 0;
        o->contactState = 0;
        o->pad9F[0] = 0;
        o->ledgeFall = 0;
        o->hitFlag = 0;
        o->depth = -20;
        o->slopeState = 2;
        o->dirFlags &= 1;
        common_SetHudAnimIfChanged(o, 43);
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (!g_TransitionActive)
            o->substate2++;
        break;
    case 2:
        Anim_Tick(o);
        o->xRef2->h.i += 5;
        o->velX2 -= 5;
        if (*stage == 0x40001) {
            #ifdef VERSION_JP
            o->y.w -= 0x28000;
#else
            o->y.w -= 0x60000;
#endif
            if (o->y.h.i < -527)
                o->y.h.i = -527;
        }
        if (o->velX2 == 0) {
            o->depth = -8;
            o->active = g_PlayerWork[8];
            o->groundState = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
            o->substate3 = 0;
            o->timer = 0;
            g_GameplayActive = 1;
        }
        break;
    }
}

/* Launch in selected stages, apply gravity and return control on landing. */
void common_DepthStageLaunchGravity(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->active = 4;
        o->velX = 0;
        o->velY = 0;
#ifdef VERSION_JP
        if (g_GameState.stage == 4) {
            o->velX2 = 0;
            o->velY2 = 0;
        } else {
            o->velX2 = (o->dirFlags & 1) ? -256 : 256;
            o->velY2 = -2560;
        }
#else
        if ((g_GameState.stage == 2 || g_GameState.stage == 19) && g_GameState.area == 1) {
            o->velX2 = (o->dirFlags & 1) ? -256 : 256;
            o->velY2 = -2560;
        } else if (g_GameState.stage != 4) {
            o->active = 1;
            o->velX2 = 0;
            o->velY2 = 0;
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->depth = -8;
            o->moveSpeed = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->state = 1;
            o->substate = 2;
            o->substate2 = 3;
            o->substate3 = 0;
            o->timer = 0;
            g_PlayerControlMode = 0;
            g_GameplayActive = 1;
            break;
        } else {
            o->velX2 = 0;
            o->velY2 = 0;
        }
#endif
        o->hitFlag = 0;
        o->contactState = 0;
        o->groundState = 1;
        o->moveSpeed = 0;
        o->rot = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        g_PlayerWork[8] = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->actionId = 0;
        common_SetHudAnimIfChanged(o, 4);
        Sound_Play(2, 4);
        o->substate2 = 1;
        /* fall through */
    case 1:
        common_TiltFrameRestoreIdle(o);
        Anim_Tick(o);
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 64;
        if (o->velY2 > 0) {
            o->active = 3;
            o->groundState = 2;
            o->substate2++;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            o->active = 3;
            o->groundState = 2;
            o->velY2 = 0;
            o->velY = 0;
            o->substate2 = 2;
        }
        o->hitFlag = 0;
        break;
    case 2:
        common_TiltFrameRestoreIdle(o);
        Anim_Tick(o);
        o->contactState = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        o->xRef->w += o->velX2 * 256;
        o->y.w += o->velY2 * 256;
        o->velY2 += 64;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        if (o->hitFlag || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->active = 1;
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->depth = -8;
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
            o->substate3 = 0;
            o->timer = 0;
            g_GameplayActive = 1;
        }
        break;
    }
}

s32 Coll_CheckVerticalSpansB(s32, s32, s32);

/* Jump across depth, check the next step for contact and align to a depth lane. */
void common_DepthJumpAlignLane(Obj *o) {
    s16 contact;

    switch (o->substate2) {
    case 0:
        g_PlayerWork[8] = o->active;
        o->velX2 = 90;
        o->velY2 = -512;
        o->active = 2;
        o->rot = 0;
        o->groundState = 0;
        o->actionId = 0;
        o->wallFlags = 0;
        o->contactState = 0;
        o->pad9F[0] = 0;
        o->ledgeFall = 0;
        o->hitFlag = 0;
        o->depth = -20;
        o->slopeState = 2;
        o->dirFlags &= 1;
        common_SetHudAnimIfChanged(o, 21);
        o->substate2++;
#ifndef VERSION_JP
        if (g_Stage == 10 && (g_Area == 1 || g_Area == 5)) {
            o->velY2 = -768;
            o->substate2 = 2;
        }
#endif
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (sp_FadeTarget & 1)
            o->xRef2->h.i -= 5;
        else
            o->xRef2->h.i += 5;
        o->y.w += o->velY2 * 256;
        o->velX2 -= 5;
        o->velY2 += 16;
        if (!o->velX2) {
            o->depth = -8;
            common_SetHudAnimIfChanged(o, 22);
            o->xRef2->h.i = (s16)(o->xRef2->h.i / 90) * 90;
            if (OBJ_INVULN_TIMER(o))
                o->active = 3;
            else
                o->active = 1;
            o->groundState = 2;
            o->moveSpeed = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            INIT_HEADING_10(o);
            o->state = 1;
#ifndef VERSION_JP
            o->slopeState = 0;
#endif
            o->substate = 2;
            o->substate2 = 3;
        } else {
            contact = Coll_CheckVerticalSpansB(o->xRef->h.i, o->y.h.i,
                                    (s16)(o->xRef2->h.i + ((sp_FadeTarget & 1) ? -5 : 5)));
            if (contact) {
                o->throwAngle = 1;
                if (contact == 1) {
                    o->xRef2->h.i += (sp_FadeTarget & 1) ? -5 : 5;
                    o->xRef2->h.i = (s16)(o->xRef2->h.i / 90) * 90;
                    o->slopeState = 3;
                    o->moveSpeed = 0;
                    o->substate = 21;
                    o->substate2 = 0;
                }
            }
        }
        break;
#ifndef VERSION_JP
    case 2:
        Anim_Tick(o);
        if (sp_FadeTarget & 1)
            o->xRef2->h.i -= 5;
        else
            o->xRef2->h.i += 5;
        o->y.w += o->velY2 * 256;
        o->velY2 += 16;
        if (o->velY2 > 1664)
            o->velY2 = 1664;
        break;
#endif
    }
}

/* Move through depth by stage, alternating depth and height in stage 1 area 4. */
void common_DepthMoveByStage(Obj *o) {
    u16 *stage;

    switch (o->substate2) {
    case 0:
        g_PlayerWork[8] = o->active;
        g_PlayerWork[9] = 0;
        o->velX2 = 180;
        o->substate2++;
        stage = &g_Stage;
        if (*(s32 *)stage == 0x40001) {
            g_PlayerWork[9] = 1;
            o->velX2 = 120;
            o->substate2 = 2;
        }
        if (*stage == 8) {
            o->velX2 = 300;
            o->substate2 = 1;
        }
        o->active = 2;
        o->rot = 0;
        o->velY2 = 0;
        o->groundState = 0;
        o->wallFlags = 0;
        o->contactState = 0;
        o->pad9F[0] = 0;
        o->ledgeFall = 0;
        o->hitFlag = 0;
        o->depth = -20;
        o->wallContact = 2;
        o->dirFlags &= 1;
        common_SetHudAnimIfChanged(o, 44);
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (sp_FadeTarget & 1)
            o->xRef2->h.i += 2;
        else
            o->xRef2->h.i -= 2;
        o->velX2 -= 2;
        if (o->velX2 <= 0)
            o->substate2 = 9;
        break;
    case 2:
        Anim_Tick(o);
        o->xRef2->h.i--;
        if (--o->velX2 <= 0) {
            o->velX2 = 24;
            o->substate2 = 3;
        }
        break;
    case 3:
        Anim_Tick(o);
        o->y.h.i += 2;
        o->velX2 -= 2;
        if (o->velX2 <= 0) {
            o->velX2 = 24;
            o->substate2 = 4;
        }
        break;
    case 4:
        Anim_Tick(o);
        o->xRef2->h.i--;
        if (--o->velX2 <= 0) {
            o->velX2 = 24;
            o->substate2 = 3;
        }
        if (o->xRef2->h.i < 2000)
            o->substate2 = 8;
        break;
    case 8:
        Anim_Tick(o);
        o->xRef2->h.i--;
        break;
    case 9:
        Anim_Tick(o);
        o->depth = -8;
        o->active = g_PlayerWork[8];
        o->groundState = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        break;
    }
}


/* Step sideways during animation 44 and return to normal movement. */
void common_StepSidewaysAnim44(Obj *o) {
    switch (o->substate2) {
    case 0:
        g_PlayerWork[8] = o->active;
        g_PlayerWork[9] = 0;
        o->velX2 = 90;
        o->active = 3;
        o->wallContact = 2;
        o->rot = 0;
        o->velY2 = 0;
        o->groundState = 0;
        o->wallFlags = 0;
        o->contactState = 0;
        o->pad9F[0] = 0;
        o->ledgeFall = 0;
        o->hitFlag = 0;
        o->substate2++;
        o->dirFlags &= 1;
        common_SetHudAnimIfChanged(o, 44);
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (sp_FadeTarget & 1)
            o->xRef2->h.i += 2;
        else
            o->xRef2->h.i -= 2;
        o->velX2 -= 2;
        if (o->velX2 == 0)
            o->substate2 = 9;
        break;
    case 9:
        g_GameplayActive = 1;
        o->depth = -8;
        o->actionFlag = 0;
        o->groundState = 0;
        o->actionId = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        *(u16 *)(g_PlayerWork + 0x20) = 0;
        o->active = 1;
        o->rot = common_slopeRotTable[o->slopeAngle];
        o->state = 1;
        o->substate = 0;
        o->substate2 = 0;
        break;
    }
}

extern u8 g_PlayerDepthJumpAnim[];

/* Probably: play sound 0x1C, start animation g_PlayerDepthJumpAnim, set z from 0xF6, sub-state 3. */
#ifndef VERSION_JP
void common_StartAnimF94SetZ(Obj *o) {
    Sound_Play2(0x1C, 0x7F);
    o->wallContact = 1;
    o->anim = g_PlayerDepthJumpAnim;
    Anim_Step(o, 2);
    o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->actionId = 0;
    o->substate2 = 3;
}
#endif

/* Probably: reset object for a new state (0xF = -8, 0x8C from index table, state 1/0/0). */
#ifndef VERSION_JP
void common_ResetDepthState(Obj *o) {
    o->depth = -8;
    o->actionFlag = 0;
    o->wallContact = 0;
    o->groundState = 0;
    o->actionId = 0;
    o->moveSpeed = 0;
    o->velX2 = 0;
    o->velY2 = 0;
    o->rot = common_slopeRotTable[o->slopeAngle];
    *(s16 *)(g_PlayerWork + 0x20) = 0;
    o->state = 1;
    o->substate = 0;
    o->substate2 = 0;
}
#endif

/* Jump to the adjacent depth plane and restore control on landing. */
void common_JumpAdjacentDepthPlane(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->active = 3;
        o->groundState = 1;
        o->rot = 0;
        o->hitFlag = 0;
        o->contactState = 0;
        o->hitFlag = 0;
        o->actionId = 0;
        o->slopeAngle = 0;
        o->wallContact = 2;
        o->workA = 0;
        o->dirFlags &= 1;
        o->velX2 = Math_CosScale(0, o->moveSpeed);
        o->velY2 = -0x570;
        *(u16 *)(g_PlayerWork + 32) = 5;
        common_SetHudAnimIfChanged(o, 25);
        if (sp_FadeTarget & 1)
            OBJ_SAVED_POS_Z(o) = (o->xRef2->h.i + 90) / 90 * 90;
        else
            OBJ_SAVED_POS_Z(o) = (o->xRef2->h.i - 90) / 90 * 90;
        o->substate2 = 1;
        /* fall through */
    case 1:
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->velY2 > 0) {
            o->groundState = 2;
            o->substate2 = 2;
        }
        if (Coll_ClampOrProbeCeiling(o)) {
            o->groundState = 2;
            o->velY2 = 0;
            o->velY = 0;
            o->substate2 = 2;
        }
        if (sp_FadeTarget & 1) {
            o->xRef2->w += 0x28000;
            if (o->xRef2->h.i > OBJ_SAVED_POS_Z(o)) {
                o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            }
        } else {
            o->xRef2->w -= 0x28000;
            if (o->xRef2->h.i < OBJ_SAVED_POS_Z(o)) {
                o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            }
        }
        break;
    case 2:
        o->slopeAngle = 0;
        o->workA = 0;
        common_ApplyGroupJumpGravity(o);
        if (sp_FadeTarget & 1) {
            o->xRef2->w += 0x28000;
            if (o->xRef2->h.i > OBJ_SAVED_POS_Z(o)) {
                o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
                if (!o->actionId)
                    o->actionId = 1;
            }
        } else {
            o->xRef2->w -= 0x28000;
            if (o->xRef2->h.i < OBJ_SAVED_POS_Z(o)) {
                o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
                if (!o->actionId)
                    o->actionId = 1;
            }
        }
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->actionId == 2) {
            {
#ifdef VERSION_JP
                s32 inv = OBJ_INVULN_TIMER(o);
                g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
                if (!inv)
                    o->active = 1;
                else
                    o->active = 3;
#else
                g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
                if (!OBJ_INVULN_TIMER(o))
                    o->active = 1;
                else
                    o->active = 3;
#endif
            }
            o->depth = -8;
            o->state = 1;
            o->wallContact = 0;
            o->substate = 14;
            o->substate2 = 0;
            break;
        }
#ifdef VERSION_JP
        if (o->hitFlag == 1) {
            Sound_Play2(28, 127);
            o->wallContact = 1;
            o->depth = -8;
            o->anim = g_PlayerDepthJumpAnim;
            Anim_Step(o, 2);
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->actionId = 0;
            o->substate2 = 3;
        } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->wallContact = 1;
            o->anim = g_PlayerDepthJumpAnim;
            o->actionId = 0;
            Anim_Step(o, 2);
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2 = 3;
        }
#else
        if (o->hitFlag == 1) {
            o->depth = -8;
            Sound_Play2(28, 127);
            o->wallContact = 1;
            o->anim = g_PlayerDepthJumpAnim;
            Anim_Step(o, 2);
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->actionId = 0;
            o->substate2 = 3;
        } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->wallContact = 1;
            o->anim = g_PlayerDepthJumpAnim;
            Anim_Step(o, 2);
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->actionId = 0;
            o->substate2 = 3;
        }
#endif
        break;
    case 3:
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Coll_ProbeGroundThreePoints(o, 0, 0);
        if (Anim_Tick(o)) {
            if (!OBJ_INVULN_TIMER(o))
                o->active = 1;
            else
                o->active = 3;
            o->depth = -8;
            o->actionFlag = 0;
            o->wallContact = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

extern u8 g_InvBluePowder;

/* Launch toward the target depth, then restore normal control after landing. */
void common_LaunchToTargetDepth(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->rot = 0;
        o->hitFlag = 0;
        o->contactState = 0;
        o->hitFlag = 0;
        o->groundState = 1;
        o->slopeAngle = 0;
        o->wallContact = 2;
        o->workA = 0;
        o->dirFlags &= 1;
        o->velX2 = Math_CosScale(0, o->moveSpeed);
        o->velY2 = -0x570;
        *(u16 *)(g_PlayerWork + 32) = 5;
        common_SetHudAnimIfChanged(o, 25);
        if (!g_Stage) {
            Sound_QueuePitchEffect(13, 1, -8, 150);
            Seq_StartStageDefault();
        }
        o->substate2 = 1;
        /* fall through */
    case 1:
        common_ApplyGroupJumpGravity(o);
        if (!g_Stage)
            o->xRef2->w -= 0x80000;
        else
            o->xRef2->w -= 0x50000;
        if (o->xRef2->h.i < OBJ_SAVED_POS_Z(o))
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->velY2 > 0) {
            o->groundState = 2;
            o->substate2 = 2;
        }
        if (Coll_ClampOrProbeCeiling(o)) {
            o->groundState = 2;
            o->velY2 = 0;
            o->velY = 0;
            o->substate2 = 2;
        }
        break;
    case 2:
        o->slopeAngle = 0;
        o->workA = 0;
        common_ApplyGroupJumpGravity(o);
        o->xRef2->w -= 0x28000;
        if (o->xRef2->h.i < OBJ_SAVED_POS_Z(o))
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
#ifdef VERSION_JP
        if (o->hitFlag == 1) {
            Sound_Play2(28, 127);
            o->depth = -8;
            o->wallContact = 0;
            o->anim = g_PlayerDepthJumpAnim;
            Anim_Step(o, 2);
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2 = 3;
        } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->wallContact = 0;
            o->anim = g_PlayerDepthJumpAnim;
            Anim_Step(o, 2);
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2 = 3;
        }
        break;
    case 3:
        o->velY2 = 0x780;
        Obj_ApplyVelY2(o);
        Coll_ProbeGroundThreePoints(o, 0, 0);
        if (Anim_Tick(o)) {
            s32 rot;
            g_GameplayActive = 1;
            o->depth = -8;
            o->actionFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            rot = common_slopeRotTable[o->slopeAngle];
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
            o->active = 1;
            do {
                o->rot = rot;
            } while (0);
#else
        if (o->hitFlag == 1 || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            Sound_Play2(28, 127);
            o->wallContact = 1;
            o->anim = g_PlayerDepthJumpAnim;
            Anim_Step(o, 2);
            o->xRef2->h.i = OBJ_SAVED_POS_Z(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->actionId = 0;
            o->substate2 = 3;
            o->wallContact = 0;
        }
        break;
    case 3:
        o->velY2 = 0x780;
        Obj_ApplyVelY2(o);
        Coll_ProbeGroundThreePoints(o, 0, 0);
        if (Anim_Tick(o)) {
            s32 index;
            /* Finish the control flag store before loading the rotation index. */
            do {
                g_GameplayActive = 1;
            } while (0);
            index = o->slopeAngle;
            o->depth = -8;
            o->actionFlag = 0;
            o->wallContact = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            o->rot = common_slopeRotTable[index];
            *(u16 *)(g_PlayerWork + 32) = 0;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
            o->active = 1;
#endif
            if (!g_EvRedPlusBlue && g_InvBluePowder)
                Audio_StartUncachedEntry(189, 0, 1);
        }
        break;
    }
}

/* Update horizontal motion while a direction is held and reset on release. */
void common_HeldDirHorizMove(Obj *o) {
    volatile u16 *pad = g_PadHeld;
    if (*pad & JP_PAD(0xA0)) {
        if ((*(u16 *)&sp_FrameCount & 15) == 0) {
            Sound_Play(36, 36);
        }
        switch (o->substate2) {
        case 0:
            o->moveSpeed = (o->dirFlags & 1) ? -512 : 512;
            o->velX = 0;
            o->velY = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            common_SetHudAnimIfChanged(o, 32);
            o->padC3 = 1;
            o->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(o);
            common_WrapTurnByteAngle(o);
            common_UpdateHorizSpeed(o);
            common_MoveWithWindDrift(o);
            common_LiftYBySubtypeIndex(o);
            if (!o->ceilingHitSide) {
                o->padC3 = 0;
                o->substate = 1;
                o->substate2 = 0;
            }
            break;
        }
    } else {
        u8 rotation = common_slopeRotTable[o->slopeAngle];
        o->padC3 = 0;
        o->moveSpeed = 0;
        o->substate = 0;
        o->substate2 = 0;
        o->rot = rotation;
    }
}

/* Probably: state handler; on entry resets motion fields and sets anim 0x1E, then animates. */
void common_ResetMotionAnim1E(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->rot = 0;
        o->slopeAngle = 0;
        g_PlayerWork[8] = 0;
        o->hitFlag = 0;
        o->velY2 = 0;
        o->velY = 0;
        o->actionId = 0;
        o->dirFlags &= 1;
        common_SetHudAnimIfChanged(o, 0x1E);
        o->substate2++;
    case 1:
        Anim_Tick(o);
        break;
    }
}

/* Probably: climb up or down, check for a ledge and allow jumping away. */
void common_PlayerClimbUpdate(Obj *o) {
    volatile u16 *pad;
    s16 probe;
    s16 y;


    switch (o->substate2) {
    case 0:
        common_SetHudAnimIfChanged(o, 10);
#ifndef VERSION_JP
        o->pad9F[1] = 0;
        o->groundAttr = 0;
#endif
        o->contactState = 6;
        o->rot = 0;
        o->workA = 0;
        *(u16 *)(g_PlayerWork + 2) = 0;
        o->moveSpeed = 0;
        o->velX = 0;
        o->velY = 0;
        o->throwAngle = 1;
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        pad = g_PadHeld;
        if (!(*pad & JP_PAD(0x50))) {
            common_SetHudAnimIfChanged(o, 10);
        } else if (*pad & JP_PAD(0x10)) {
            common_SetHudAnimIfChanged(o, 11);
            if (!(sp_FrameCount & 15))
                Sound_Play(29, 0);
            o->y.w -= 0x18000;
            Coll_ProbeSurfaceBelow((u8 *)o, (s16)(o->xRef->h.i + ((o->dirFlags & 1) ? -4 : 4)), (s16)(o->y.h.i - 21));
        } else if (*pad & JP_PAD(0x40)) {
            common_SetHudAnimIfChanged(o, 12);
            if (!(sp_FrameCount & 15))
                Sound_Play(29, 0);
            o->y.w += 0x28000;
            if (o->hitFlag) {
                o->throwAngle = 0;
                o->contactState = 0;
                if (o->groundAttr & 8) {
                    g_PlayerWork[8] = o->dirFlags & 1;
                    if ((o->groundAttr & 1) != o->dirFlags) {
                        common_SetHudAnimIfChanged(o, 8);
                        Anim_Step(o, 2);
                    } else {
                        common_SetHudAnimIfChanged(o, 17);
                    }
                    o->substate = 27;
                    o->substate2 = 0;
                } else {
                    o->rot = common_slopeRotTable[o->slopeAngle];
                    o->substate = 0;
                    o->substate2 = 0;
                }
                break;
            }
            if (Coll_ProbeSideA((u8 *)o, o->xRef->h.i + ((o->dirFlags & 1) ? 2 : -2), o->y.h.i + 16) > 0) {
#ifndef VERSION_JP
                Coll_ApplyGroundSlope(o);
#endif
                o->throwAngle = 0;
                o->contactState = 0;
                if (o->groundAttr & 8) {
                    g_PlayerWork[8] = o->dirFlags & 1;
                    if ((o->groundAttr & 1) != o->dirFlags) {
                        common_SetHudAnimIfChanged(o, 8);
                        Anim_Step(o, 2);
                    } else {
                        common_SetHudAnimIfChanged(o, 17);
                    }
                    o->substate = 27;
                    o->substate2 = 0;
                } else {
                    o->rot = common_slopeRotTable[o->slopeAngle];
                    o->substate = 0;
                    o->substate2 = 0;
                }
                break;
            }
        }
        o->xRef->h.i += ((o->dirFlags & 1) ? -2 : 2);
        probe = o->xRef->h.i + ((o->dirFlags & 1) ? -8 : 8);
        y = o->y.h.i;
        switch (Coll_ProbeFloor((u8 *)o, probe, y - 16)) {
        case 0:
            o->xRef->h.i += ((o->dirFlags & 1) ? 4 : -4);
#ifdef VERSION_JP
            {
                s32 a = 0x10;
                o->velX2 = 0;
                o->velY2 = 0;
                o->moveSpeed = 0;
                o->velX = 0;
                o->velY = 0;
                o->throwAngle = 0;
                o->actionId = 1;
                o->rotX = 0;
                if (o->dirFlags & 1) {
                    a = 0xF0;
                }
                o->rotY = a;
                o->rot = 0;
                g_PlayerWork[8] = 1;
                o->timer = 10;
                o->substate = 2;
                o->substate2 = 3;
            }
#else
            o->throwAngle = 0;
            o->actionId = 1;
            o->velX2 = 0;
            o->velY2 = 0;
            o->moveSpeed = 0;
            o->velX = 0;
            o->velY = 0;
            g_PlayerWork[8] = 1;
            INIT_HEADING_10(o);
            o->substate = 2;
            o->substate2 = 3;
#endif
            break;
        case 2:
            o->contactState = 5;
            o->substate = 29;
            o->substate2 = 0;
            break;
        }
        break;
    }
    if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        /* Finish the jump offset before checking the held buttons. */
        do {
            o->groundState = 1;
            o->throwAngle = 0;
            o->contactState = 0;
            o->xRef->h.i += ((o->dirFlags & 1) ? 16 : -16);
        } while (0);
        if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm))
            o->eventFlag = 1;
        o->substate = 2;
        o->substate2 = 0;
    }
    common_ResetMotionPickReleaseAnim(o);
}

/* Run a timed animation, then snap depth to a lane on contact. */
void common_TimedAnimSnapDepthLane(Obj *o) {
    s16 left, right, y, z;

    switch (o->substate2) {
    case 0:
#ifndef VERSION_JP
        o->pad9F[1] = 0;
#endif
        common_SetHudAnimIfChanged(o, 27);
        o->workA = 0;
        *(u16 *)(g_PlayerWork + 2) = 0;
        o->slopeState = 3;
        o->throwAngle = 1;
        o->slopeAngle = 0;
        o->moveSpeed = 0;
        o->velX = 0;
        o->velY = 0;
        o->rot = 0;
        o->timer = 15;
        Sound_Play2(4, 127);
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        if (!--o->timer) {
            o->timer = 8;
            common_SetHudAnimIfChanged(o, 23);
            o->substate2++;
        }
        break;
    case 2:
        if (!Coll_ClampOrProbeCeiling(o))
            o->y.w -= 0x18000;
        Anim_Tick(o);
        if (!(sp_FrameCount & 15))
            Sound_Play(29, 0);
        left = o->xRef->h.i - 8;
        right = o->xRef->h.i + 8;
        y = o->y.h.i - 8;
        z = o->xRef2->h.i / 90;
        z *= 90;
        if ((Coll_CheckVerticalSpansA(left, y, z) & 2) || (Coll_CheckVerticalSpansA(right, y, z) & 2)) {
            o->xRef2->h.i = (s16)(o->xRef2->h.i / 90) * 90;
            o->state = 1;
            o->substate = 22;
            o->substate2 = 0;
        }
        break;
    case 3:
        Anim_Tick(o);
        o->y.w += o->velY2 * 256;
        o->velY2 += 16;
        left = o->xRef->h.i - 8;
        right = o->xRef->h.i + 8;
        y = o->y.h.i - 8;
        z = o->xRef2->h.i / 90;
        z *= 90;
        if ((Coll_CheckVerticalSpansA(left, y, z) & 2) || (Coll_CheckVerticalSpansA(right, y, z) & 2)) {
            o->xRef2->h.i = (s16)(o->xRef2->h.i / 90) * 90;
            o->state = 1;
            o->substate = 22;
            o->substate2 = 0;
        }
        break;
    }
}

/* Map held directions to a facing-relative index and angle. */
void common_MapHeldDirToFacingAngle(Obj *o) {
    s16 angles[9] = {2048, 2048, 2048, 0, 0, 512, 1024, 1536, 1024};
    volatile u16 *pad;

    g_PlayerWork[11] = 8;
    if (o->dirFlags & 1) {
        pad = g_PadHeld;
        if (*pad & JP_PAD(16)) {
            g_PlayerWork[11] = 0;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 7;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 1;
        } else if (*pad & JP_PAD(128)) {
            g_PlayerWork[11] = 6;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 7;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 5;
        } else if (*pad & JP_PAD(64)) {
            g_PlayerWork[11] = 4;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 5;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 3;
        } else if (*pad & JP_PAD(32)) {
            g_PlayerWork[11] = 2;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 1;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 3;
        }
    } else {
        pad = g_PadHeld;
        if (*pad & JP_PAD(16)) {
            g_PlayerWork[11] = 0;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 1;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 7;
        } else if (*pad & JP_PAD(128)) {
            g_PlayerWork[11] = 2;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 1;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 3;
        } else if (*pad & JP_PAD(64)) {
            g_PlayerWork[11] = 4;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 3;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 5;
        } else if (*pad & JP_PAD(32)) {
            g_PlayerWork[11] = 6;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 7;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 5;
        }
    }
    o->rotY = angles[g_PlayerWork[11]];
}

/* Select one of three facing-relative angle tables for the held direction. */
void common_SelectFacingAngleTable(Obj *o) {
    s16 first[9] = {0, 0, 0, 0, 0, 140, 280, 140, 280};
    s16 second[9] = {0, 0, 0, 0, 0, 512, 1024, 1360, 1024};
    s16 third[9] = {0, 0, 0, 0, 0, 512, 1024, 1840, 1024};
    volatile u16 *pad;

    g_PlayerWork[11] = 8;
    if (o->dirFlags & 1) {
        pad = g_PadHeld;
        if (*pad & JP_PAD(16)) {
            g_PlayerWork[11] = 0;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 7;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 1;
        } else if (*pad & JP_PAD(128)) {
            g_PlayerWork[11] = 6;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 7;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 5;
        } else if (*pad & JP_PAD(64)) {
            g_PlayerWork[11] = 4;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 5;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 3;
        } else if (*pad & JP_PAD(32)) {
            g_PlayerWork[11] = 2;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 1;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 3;
        }
    } else {
        pad = g_PadHeld;
        if (*pad & JP_PAD(16)) {
            g_PlayerWork[11] = 0;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 1;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 7;
        } else if (*pad & JP_PAD(128)) {
            g_PlayerWork[11] = 2;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 1;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 3;
        } else if (*pad & JP_PAD(64)) {
            g_PlayerWork[11] = 4;
            if (*pad & JP_PAD(128))
                g_PlayerWork[11] = 3;
            if (*pad & JP_PAD(32))
                g_PlayerWork[11] = 5;
        } else if (*pad & JP_PAD(32)) {
            g_PlayerWork[11] = 6;
            if (*pad & JP_PAD(16))
                g_PlayerWork[11] = 7;
            if (*pad & JP_PAD(64))
                g_PlayerWork[11] = 5;
        }
    }
    switch (o->moveSpeed) {
    case 1:
        o->rotY = first[g_PlayerWork[11]];
        break;
    case 2:
        o->rotY = second[g_PlayerWork[11]];
        break;
    case 3:
        o->rotY = third[g_PlayerWork[11]];
        break;
    }
}

void Effect_SpawnSubtypeDispatchChild(Obj *, s16, s32);

/* Reset movement and animation, descend to the saved height and restore control. */
void common_DescendToSavedHeight(Obj *o) {
    Obj *effect;
    u8 *h;
    /* Keep the first status pointer live across the reload for the animation IDs. */
    register u8 *status asm("v0");

    switch (o->substate2) {
    case 0:
        o->active = 5;
        o->rot = 0;
        status = g_PlayerWork;
        status[8] = 0;
        h = g_PlayerWork;
        *(u16 *)(status + 32) = 0;
        *(u16 *)(h + 46) = 0xFFFF;
        *(u16 *)(h + 40) = 0xFFFF;
        *(u16 *)(h + 42) = 0xFFFF;
        o->interactFlag = 0;
        o->actionFlag = 0;
        o->groundState = 2;
        o->actionId = 0;
        o->eventFlag = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 4096;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->rot = 0;
        o->inView = 1;
        o->timer2 = 0;
        common_HandControlAndClear(o);
        o->anim = g_PlayerIdleWindAnim;
        Anim_Step(o, 3);
        g_EventLocked = 1;
        g_InputLocked = 1;
        if (*(s32 *)&g_Stage == 0x30000)
            Effect_SpawnSubtypeDispatchChild(o, 0, 0);
        o->substate2++;
        if (g_TransitionEventFlag) {
            effect = Actor_AllocEnemy();
            if (effect) {
                effect->active = 2;
                effect->type = OBJ_ENEMY_TRANSITION_ROUTER;
                effect->subtype = 1;
            }
            o->substate2 = 3;
        }
        break;
    case 1:
        Anim_Tick(o);
        g_PlayerWork[8] = 1;
        o->contactState = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        o->velY2 -= 12288;
        if (o->velY2 < 512)
            o->velY2 = 512;
        Obj_ApplyVelY2(o);
        if (o->y.h.i >= *(s16 *)&OBJ_PAD_E4(o)[14]) {
            o->y.h.i = *(s16 *)&OBJ_PAD_E4(o)[14];
            o->velX2 = 0;
            o->velY2 = 0;
            o->active = 4;
            Coll_ProbeGroundThreePoints(o, 4, 0);
            o->anim = g_PlayerIdleAnim;
            Anim_Step(o, 0);
            Sound_Play2(28, 127);
            o->substate2++;
        }
        break;
    case 2:
        /* Finish restoring the angle before updating the global flags. */
        do {
            o->rot = 0;
            o->active = 1;
            o->state = 1;
            o->substate = 0;
            o->substate2 = 0;
            o->rot = common_slopeRotTable[o->slopeAngle];
        } while (0);
        g_GameplayActive = 1;
        g_PlayerControlMode = 0;
        g_EventLocked = 0;
        g_InputLocked = 0;
        break;
    }
}

/* Move vertically through two timed phases and signal the current task on completion. */
void common_TwoPhaseVerticalMove(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->interactFlag = 0;
        o->actionFlag = 0;
        o->groundState = 1;
        o->inView = 1;
        o->eventFlag = 0;
        o->active = 4;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->rot = 0;
        o->timer = 30;
        o->timer2 = 0;
        common_HandControlAndClear(o);
        g_InputLocked = 1;
        g_EventLocked = 1;
        g_PlayerControlMode = 3;
        o->rot = 0;
        o->substate2++;
        break;
    case 1:
        if (o->substate3 && !(*(u16 *)&sp_FrameCount & 3))
            Sound_PlayGetChannel(22);
        Anim_Tick(o);
        common_TiltFrameRestoreIdle(o);
        o->y.w += o->velY2 << 8;
        o->velY2 -= 48;
        common_SetHudAnimIfChanged(o, 4);
        if (--o->timer <= 0) {
            o->timer = 60;
            g_GameState.areaTransitionState = 3;
            g_CameraTransitionFlag = 0;
            o->substate2++;
        }
        break;
    case 2:
        Anim_Tick(o);
        common_TiltFrameRestoreIdle(o);
        o->y.w += o->velY2 << 8;
        o->velY2 -= 48;
        common_SetHudAnimIfChanged(o, 4);
        if (o->timer && --o->timer <= 0) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

/* Reset movement and accelerate upward until the height threshold is crossed. */
void common_AccelUpToHeightLimit(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->groundState = 1;
        o->inView = 1;
        o->interactFlag = 0;
        o->actionFlag = 0;
        o->eventFlag = 0;
        o->active = 4;
        o->moveSpeed = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        *(u16 *)(g_PlayerWork + 0x20) = 0;
        o->rot = 0;
        o->timer = 30;
        o->timer2 = 0;
        common_HandControlAndClear(o);
        o->rot = 0;
        o->substate2++;
        break;
    case 1:
        Anim_Tick(o);
        common_TiltFrameRestoreIdle(o);
        o->y.w += o->velY2 * 256;
        o->velY2 -= 0x30;
        if (o->velY2 < -0x570)
            o->velY2 = -0x570;
        common_SetHudAnimIfChanged(o, 4);
        if (o->y.h.i < -524) {
            Audio_InvalidateAndRestart(0xA4, 0);
            o->state = 5;
            OBJ_SAVED_POS_Z(o) = 0;
            o->substate = 2;
            o->substate2 = 0;
        }
        break;
    }
}


/* Probably: reset HUD/object state, start animation g_PlayerIdleAnim, next sub-state. */
void common_ResetStartAnim8A8(Obj *o) {
    g_PlayerWork[8] = 0;
    o->actionFlag = 0;
    o->groundState = 0;
    o->actionId = 0;
    o->moveSpeed = 0;
    o->velX2 = 0;
    o->velY2 = 0;
    *(s16 *)(g_PlayerWork + 0x20) = 0;
    *(s16 *)(g_PlayerWork + 0x2C) = 0;
    *(s16 *)(g_PlayerWork + 0x2E) = 0;
    o->anim = g_PlayerIdleAnim;
    Anim_ReloadCountdown(o);
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->substate2++;
}

/* Check the linked actor type before jumping and reset movement on landing. */
void common_CheckLinkedJumpLand(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->hitFlag = 0;
        o->contactState = 0;
        o->groundState = 1;
        o->moveSpeed = 0;
        o->velX = 0;
        o->velY = 0;
        o->rot = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        g_PlayerWork[8] = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        switch (g_PlayerThrownObj->type) {
        case 21:
        case 24:
        case 78:
            break;
        default:
            common_HandControlAndClear(o);
            break;
        }
        o->actionId = 0;
        common_SelectJumpVelByHold(o);
        common_SetHudAnimIfChanged(o, 46);
        o->substate2 = 1;
        /* fall through */
    case 1:
        if (--g_PlayerWork[9]) {
            if (!g_PlayerWork[8]) {
                (*(u16 *)(g_PlayerWork + 32))++;
                common_SelectJumpVelByHold(o);
            }
        } else {
            g_PlayerWork[8] = 1;
            if (*(u16 *)(g_PlayerWork + 32) >= 5) {
                g_PlayerWork[8] = 0;
                o->substate2 = 2;
            } else {
                (*(u16 *)(g_PlayerWork + 32))++;
                common_SelectJumpVelByHold(o);
            }
        }
        /* fall through */
    case 2:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->velY2 > 0) {
            o->groundState = 2;
            o->substate2 = 3;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            o->groundState = 2;
            o->velY2 = 0;
            o->velY = 0;
            o->substate2 = 3;
        }
        o->hitFlag = 0;
        break;
    case 3:
        o->contactState = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        Anim_Tick(o);
        if (o->hitFlag == 1 || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            *(u16 *)(g_PlayerWork + 32) = 0;
            *(u16 *)(g_PlayerWork + 44) = 0;
            *(u16 *)(g_PlayerWork + 46) = 0;
            o->anim = g_PlayerIdleAnim;
            Anim_ReloadCountdown(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2++;
        }
        break;
    case 4:
        break;
    }
}

/* Probably: like common_ResetStartAnim8A8 but invalidates the HUD animation id (0x2E = 0xFFFF), sub-state 4. */
void common_ResetStartAnim8A8Sub4(Obj *o) {
    g_PlayerWork[8] = 0;
    o->actionFlag = 0;
    o->groundState = 0;
    o->actionId = 0;
    o->moveSpeed = 0;
    o->velX2 = 0;
    o->velY2 = 0;
    *(s16 *)(g_PlayerWork + 0x20) = 0;
    *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
    *(s16 *)(g_PlayerWork + 0x2C) = 0;
    o->anim = g_PlayerIdleAnim;
    Anim_ReloadCountdown(o);
    o->rot = common_slopeRotTable[o->slopeAngle];
    o->substate2 = 4;
}

/* Adjust jump velocity on a countdown, then switch to descent and landing. */
void common_CountdownJumpToDescent(Obj *o) {
    /* Keep the state pointer in v1 so v0 can load the landing animation. */
    register u8 *h asm("v1");
    switch (o->substate2) {
    case 0:
        o->hitFlag = 0;
        o->contactState = 0;
        o->groundState = 1;
        o->moveSpeed = 0;
        o->rot = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        g_PlayerWork[8] = 0;
        *(u16 *)(g_PlayerWork + 32) = 0;
        o->actionId = 0;
        common_SelectJumpVelByHold(o);
        common_SetHudAnimIfChanged(o, 4);
        Sound_Play(2, 4);
        o->substate2 = 1;
        /* fall through */
    case 1:
        if (--g_PlayerWork[9]) {
            if (!g_PlayerWork[8]) {
                (*(u16 *)(g_PlayerWork + 32))++;
                common_SelectJumpVelByHold(o);
            }
        } else {
            g_PlayerWork[8] = 1;
            if (*(u16 *)(g_PlayerWork + 32) >= 5) {
                g_PlayerWork[8] = 0;
                o->substate2 = 2;
            } else {
                (*(u16 *)(g_PlayerWork + 32))++;
                common_SelectJumpVelByHold(o);
            }
        }
        /* fall through */
    case 2:
        common_TiltFrameRestoreIdle(o);
        Anim_Tick(o);
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        if (o->velY2 > 0) {
            o->groundState = 2;
            o->substate2 = 3;
        }
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 16));
        if (Coll_ClampOrProbeCeiling(o)) {
            o->groundState = 2;
            o->velY2 = 0;
            o->velY = 0;
            o->substate2 = 3;
        }
        o->hitFlag = 0;
        break;
    case 3:
        common_TiltFrameRestoreIdle(o);
        Anim_Tick(o);
        o->contactState = 0;
        o->slopeAngle = 0;
        o->workA = 0;
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        o->xRef->w += o->velX2 * 256;
        common_ApplyGroupJumpGravity(o);
        Obj_ApplyVelY2(o);
        if (o->hitFlag == 1 || Coll_ProbeGroundThreePoints(o, 0, 0)) {
            g_PlayerWork[8] = 0;
            o->actionFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->moveSpeed = 0;
            o->velX2 = 0;
            o->velY2 = 0;
            h = g_PlayerWork;
            *(u16 *)(h + 46) = 0xFFFF;
            *(u16 *)(h + 32) = 0;
            *(u16 *)(h + 44) = 0;
            o->anim = g_PlayerIdleAnim;
            Anim_ReloadCountdown(o);
            o->rot = common_slopeRotTable[o->slopeAngle];
            o->substate2 = 4;
        }
        break;
    case 4:
        break;
    }
}

/* Set the held object's activity by type and activate the last child in a chain. */
void common_SetHeldObjChainActive(void) {
    Obj *child;

    switch (g_LinkedObj->type) {
    case 11:
        if (!g_LinkedObj->child) {
            g_LinkedObj->active = 1;
        } else {
            g_LinkedObj->active = 3;
        }
        /* fall through */
    case 21:
        if (g_LinkedObj->child) {
            g_LinkedObj->active = 3;
            child = g_LinkedObj->child;
            if (!child->child) {
                child->active = 1;
            } else {
                do {
                    /* Keep the activity value in the same register as the child test. */
                    register s32 active asm("v0") = 3;
                    child->active = active;
                    child = child->child;
                } while (child->child);
                child->active = 1;
            }
        } else {
            g_LinkedObj->active = 1;
        }
        break;
    case 29:
    case 49:
        g_LinkedObj->active = 1;
        break;
    case 20:
    default:
        g_LinkedObj->active = 3;
        break;
    }
}

extern u8 g_PlayerAnimSeqB3[], g_PlayerAnimSeqB4[], g_PlayerAnimSeqB5[];

/* Follow the held object, then restore its child chain and select a release action. */
void common_FollowHeldRestoreChain(Obj *o) {
    Obj *child, *vertical;
    /* Keep the horizontal lookup separate from the later vertical lookup. */
    register Obj *held asm("v1");
    /* Preserve the first child test and keep the activity value across loop iterations. */
    register Obj *first asm("v0");
    register s32 inactive asm("a0");
    u8 *h;
    Obj *initial;

    if (!o->wallFlags)
        common_DirFlagsFromPad(o);
    switch (o->substate2) {
    case 0:
        o->wallFlags = 1;
        o->padC8[0] = 0;
        o->rot = 0;
        g_PlayerWork[0] = 2;
        h = g_PlayerWork;
        initial = g_LinkedObj;
        *(u16 *)(h + 46) = 0xFFFF;
        *(u16 *)(h + 40) = 0xFFFF;
        *(u16 *)(h + 42) = 0xFFFF;
        h[6] = initial->active;
        switch (o->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            o->anim = g_PlayerAnimSeqB3;
            break;
        case 4:
        case 5:
            o->anim = g_PlayerAnimSeqB4;
            break;
        case 6:
        case 7:
            o->anim = g_PlayerAnimSeqB5;
            break;
        }
        Anim_ReloadCountdown(o);
        common_SpawnBelowTypeLimit(o, 1);
        held = g_LinkedObj;
        if (held->type == 21 || held->type == 49)
            o->xRef->h.i = o->workB + (held->xRef->h.i + held->originX);
        else
            o->xRef->h.i = held->xRef->h.i + o->workB;
        vertical = g_LinkedObj;
        if (vertical->type == 36)
            o->y.h.i = vertical->y.h.i + o->workC + 16;
        else
            o->y.h.i = vertical->y.h.i + o->workC;
        switch (g_LinkedObj->type) {
        case 11:
        case 21:
            first = g_LinkedObj->child;
            child = first;
            if (first) {
                if (!child->child) {
                    child->active = 2;
                } else {
                    do {
                        inactive = 2;
                        child->active = inactive;
                        child = child->child;
                    } while (child->child);
                    child->active = inactive;
                }
            }
            break;
        case 29:
            g_LinkedObj->active = 3;
            break;
        case 49:
            g_LinkedObj->active = 5;
            break;
        }
        o->substate2 = 1;
        break;
    case 1:
        held = g_LinkedObj;
        if (held->type == 21 || held->type == 49)
            o->xRef->h.i = o->workB + (held->xRef->h.i + held->originX);
        else
            o->xRef->h.i = held->xRef->h.i + o->workB;
        vertical = g_LinkedObj;
        if (vertical->type == 36)
            o->y.h.i = vertical->y.h.i + o->workC + 16;
        else
            o->y.h.i = vertical->y.h.i + o->workC;
        if (!g_PlayerWork[0] && !o->auxParamA) {
            switch (g_LinkedObj->type) {
            case 11:
                if (!g_LinkedObj->child) {
                    g_LinkedObj->active = 1;
                } else {
                    g_LinkedObj->active = 3;
                }
                /* fall through */
            case 21:
                if (g_LinkedObj->child) {
                    g_LinkedObj->active = 3;
                    child = g_LinkedObj->child;
                    if (!child->child) {
                        child->active = 1;
                    } else {
                        do {
                            /* Keep the activity value in the same register as the child test. */
                            register s32 active asm("v0") = 3;
                            child->active = active;
                            child = child->child;
                        } while (child->child);
                        child->active = 1;
                    }
                } else {
                    g_LinkedObj->active = 1;
                }
                break;
            case 29:
            case 49:
                g_LinkedObj->active = 1;
                break;
            case 20:
            default:
                g_LinkedObj->active = 3;
                break;
            }
#ifndef VERSION_JP
            o->anim = g_PlayerLandAnim;
            Anim_Step(o, 0);
#endif
            o->wallFlags = 0;
            switch (g_LinkedObj->type) {
            case 21:
                o->substate = 34;
                break;
            case 49:
                o->substate = 70;
                break;
            default:
                o->substate = 8;
                break;
            }
            o->substate2 = 0;
        }
        break;
    }
}

/* Stop movement, restore the held object's activity and shift the actor by sixteen pixels. */
void common_StopRestoreHeldShift16(Obj *o) {
    Obj *child;
    Obj *held;

    g_PlayerWork[4] = 0;
    o->timer = 6;
    o->velX = 0;
    o->velY = 0;
    o->velX2 = 0;
    o->velY2 = 0;
    held = g_LinkedObj;
    switch (held->type) {
    case 5:
        held->scriptControl = 0;
        break;
    case 33:
        held->eventFlag = 0;
        break;
    }
    if (g_EquippedWeapon - 5 >= 4) {
        g_LinkedObj->active = g_PlayerWork[6];
    } else {
        switch (g_LinkedObj->type) {
        case 11:
            if (!g_LinkedObj->child) {
                g_LinkedObj->active = 1;
            } else {
                g_LinkedObj->active = 3;
            }
            /* fall through */
        case 21:
            if (g_LinkedObj->child) {
                g_LinkedObj->active = 3;
                child = g_LinkedObj->child;
                if (!child->child) {
                    child->active = 1;
                } else {
                    do {
                        /* Keep the activity value in the same register as the child test. */
                        register s32 active asm("v0") = 3;
                        child->active = active;
                        child = child->child;
                    } while (child->child);
                    child->active = 1;
                }
            } else {
                g_LinkedObj->active = 1;
            }
            break;
        case 29:
        case 49:
            g_LinkedObj->active = 1;
            break;
        case 20:
        default:
            g_LinkedObj->active = 3;
            break;
        }
    }
    o->xRef->h.i += (o->dirFlags & 1) ? 16 : -16;
}

/* Probably: on button press start an action (state 2/0); returns 1 if started. */
s16 common_TryStartButtonAction(Obj *o) {
    s32 r = 0;
    if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        common_StopRestoreHeldShift16(o);
        if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
            o->eventFlag = 1;
        }
        r++;
        o->groundState = 1;
        o->substate = 2;
        o->substate2 = 0;
    }
    return r;
}

extern u8 g_PlayerSlideAnim[];

/* Probably: start animation g_PlayerSlideAnim, flag HUD, play sound 0x1E, set HUD x speed from g_LinkedObj 0x6E by facing. */
void common_StartAnimF0CSfx1E(Obj *o) {
    s32 v;
    u8 *h;
#ifndef VERSION_JP
    o->anim = g_PlayerSlideAnim;
    Anim_Step(o, 0);
#endif
    g_PlayerWork[4] = 1;
    g_LinkedObj->hitFlag = 4;
    Sound_Play(0x1E, 8);
    v = (g_LinkedObj->boxW << 8) / 24;
    h = g_PlayerWork;
    *(s16 *)(h + 0x10) = (o->dirFlags & 1) ? -v : v;
    o->rotY = 0;
    o->substate2++;
}

/* Track a held object, then swing to its other side over twelve frames. */
void common_SwingHeldObj12Frames(Obj *o) {
    s16 weights[12] = {1, 1, 2, 2, 3, 3, 3, 3, 2, 2, 1, 1};
    /* Keep the held object in a1 while the two HUD reads use a0 and v0. */
    register Obj *held asm("a1");
    register u8 *h asm("a0");
    s32 speed;
    s32 jump;
    s32 direction;
    Fix32 *x;
    s32 pos;
    s16 next;
    register u8 *state asm("v0");

    g_PlayerWork[7] = o->dirFlags;
    switch (o->substate2) {
    case 0:
        h = g_PlayerWork;
        held = g_LinkedObj;
        *(s16 *)&o->workA = -0x420;
        *(u16 *)(h + 14) = 0;
        *(u16 *)(h + 2) = 16;
        o->moveSpeed = held->boxW;
        o->dirFlags &= 1;
        h[6] = held->active;
        g_PlayerWork[9] = 0;
        state = g_PlayerWork;
        held = g_LinkedObj;
        *(u16 *)(state + 12) = 0;
        *(u16 *)(state + 40) = 65535;
        *(u16 *)(state + 42) = 65535;
        o->xRef->h.i = o->workB + (held->xRef->h.i + held->originX);
        o->y.h.i = held->y.h.i + o->workC;
        o->velX = 0;
        o->velY = 0;
        o->slopeAngle = 0;
        o->interactFlag = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        {
            /* Reuse v0 so the offset loads before the held object is read again. */
            register u16 offset asm("v0") = o->workB;
            o->velX2 = offset;
        }
        held = g_LinkedObj;
        *(s16 *)(g_PlayerWork + 16) = held->xRef->h.i + o->workB;
        *(s16 *)(g_PlayerWork + 18) = held->y.h.i + o->workC;
        o->anim = g_PlayerLandAnim;
        Anim_Step(o, 0);
        o->timer = 10;
        o->substate2++;
        /* fall through */
    case 1:
        held = g_LinkedObj;
        o->xRef->h.i = held->xRef->h.i + o->workB;
        if (held->type == 36)
            o->y.h.i = held->y.h.i + o->workC + 16;
        else
            o->y.h.i = held->y.h.i + o->workC;
        if (!--o->timer)
            o->substate2++;
        goto checkJump;
    case 2:
        held = g_LinkedObj;
        o->xRef->h.i = held->xRef->h.i + o->workB;
        switch (held->type) {
        case 36:
            o->y.h.i = held->y.h.i + o->workC + 16;
            break;
        case 29:
            o->y.h.i = held->y.h.i + o->workC;
            if (held->substate == 3) {
#ifndef VERSION_JP
                held->scriptControl = 0;
#endif
                g_PlayerWork[4] = 0;
                o->timer = 6;
                o->groundState = 2;
                o->velX = 0;
                o->velY = 0;
                o->velX2 = 0;
                o->velY2 = 0;
                direction = o->dirFlags & 1;
                x = o->xRef;
                pos = x->h.i;
                if (direction)
                    next = pos + 16;
                else
                    next = pos - 16;
                x->h.i = next;
                o->substate = 2;
                o->substate2 = 3;
            }
            break;
        case 33:
            o->y.h.i = held->y.h.i + o->workC;
            if (!held->health || *(u16 *)&held->state == 0x502) {
                common_StopRestoreHeldShift16(o);
                o->groundState = 2;
                o->substate = 2;
                o->substate2 = 3;
            }
            break;
        default:
            o->y.h.i = g_LinkedObj->y.h.i + o->workC;
            break;
        }
#ifndef VERSION_JP
        Anim_Tick(o);
#endif
        direction = (o->dirFlags & 1) ? sp_PadPressed & JP_PAD(128) : sp_PadPressed & JP_PAD(32);
        if (direction) {
#ifndef VERSION_JP
            o->anim = g_PlayerSlideAnim;
            Anim_Step(o, 0);
#endif
            g_PlayerWork[4] = 1;
            g_LinkedObj->hitFlag = 4;
            Sound_Play(30, 8);
            speed = g_LinkedObj->boxW * 256 / 24;
            *(s16 *)(g_PlayerWork + 16) = (o->dirFlags & 1) ? -speed : speed;
            o->rotY = 0;
            o->substate2++;
        }
    checkJump:
        jump = 0;
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            g_PlayerControlMode = 0;
#endif
            common_StopRestoreHeldShift16(o);
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm))
                o->eventFlag = 1;
            jump++;
            o->groundState = 1;
            o->substate = 2;
            o->substate2 = 0;
        }
        if (!(s16)jump)
            common_HandleButtonByHoldMode(o, 2);
        break;
    case 3:
        Anim_Tick(o);
        held = g_LinkedObj;
        o->xRef->h.i = held->xRef->h.i + o->workB;
        if (held->type == 36)
            o->y.h.i = held->y.h.i + o->workC + 16;
        else
            o->y.h.i = held->y.h.i + o->workC;
        o->workB += (*(s16 *)(g_PlayerWork + 16) * weights[o->rotY % 12]) >> 8;
        if (++o->rotY >= 12) {
            o->dirFlags ^= 1;
            if (o->dirFlags & 1) {
                o->workB = o->velX2 + o->moveSpeed;
                held = g_LinkedObj;
                o->xRef->h.i = held->xRef->h.i + o->workB;
                if (held->type == 36)
                    o->y.h.i = held->y.h.i + o->workC + 16;
                else
                    o->y.h.i = held->y.h.i + o->workC;
            } else {
                o->workB = o->velX2 - o->moveSpeed;
                held = g_LinkedObj;
                o->xRef->h.i = held->xRef->h.i + o->workB;
                if (held->type == 36)
                    o->y.h.i = held->y.h.i + o->workC + 16;
                else
                    o->y.h.i = held->y.h.i + o->workC;
            }
            o->anim = g_PlayerLandAnim;
            Anim_Step(o, 0);
            o->velY2 = 0;
            o->rotX = 0;
            o->rotY = 0;
            g_PlayerWork[4] = 0;
            o->substate2 = 0;
        }
        break;
    }
}

/* Keep the saved offset from the contact object or move away when contact ends. */
void common_KeepContactOffset(Obj *o) {
    /* Keep the candidate in a1 so the offset store follows the argument loads. */
    register Obj *other asm("a1");
    register s32 x asm("v1") = o->xRef->h.i;

#ifdef VERSION_JP
    if (o->dirFlags & 1) {
        x -= 6;
    } else {
        x += 6;
    }
    {
        register s32 y asm("v0") = (u16)o->y.h.i;
        other = g_LinkedObj;
        *(s16 *)&OBJ_PAD_E4(o)[4] = x;
        *(s16 *)&OBJ_PAD_E4(o)[6] = y - 8;
    }
    other = Contact_ScanCandidatesUntilHit(o, other);
    if (!other) {
        register Fix32 *position asm("a0");
        register s32 px asm("v1");
        register s32 nx asm("v0");
        s32 a;
        o->depth = -8;
        position = o->xRef;
        px = position->h.i;
        nx = (o->dirFlags & 1) ? px + 8 : px - 8;
        a = 0x10;
        position->h.i = nx;
        o->velX2 = 0;
        o->velY2 = 0;
        o->moveSpeed = 0;
        o->velX = 0;
        o->velY = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->actionId = 1;
        o->rotX = 0;
        if (o->dirFlags & 1) {
            a = 0xF0;
        }
        o->timer = 10;
        o->substate = 2;
        o->rotY = a;
        o->rot = 0;
        o->substate2 = 3;
#else
    register s32 offset asm("v0") = (o->dirFlags & 1) ? x - 6 : x + 6;
    *(s16 *)&OBJ_PAD_E4(o)[4] = offset;
    other = g_LinkedObj;
    offset = (u16)o->y.h.i - 8;
    *(s16 *)&OBJ_PAD_E4(o)[6] = offset;
    other = Contact_ScanCandidatesUntilHit(o, other);
    if (!other) {
        register Fix32 *position asm("a1");
        o->depth = -8;
        position = o->xRef;
        x = position->h.i;
        offset = (o->dirFlags & 1) ? x + 8 : x - 8;
        position->h.i = offset;
        o->velX2 = 0;
        o->velY2 = 0;
        o->moveSpeed = 0;
        o->velX = 0;
        o->velY = 0;
        o->contactState = 0;
        o->throwAngle = 0;
        o->actionId = 1;
        INIT_HEADING_10(o);
        o->substate = 2;
        o->substate2 = 3;
#endif
    } else {
        o->xRef->h.i = other->xRef->h.i + o->workB;
        o->y.h.i = other->y.h.i + o->workC + 8;
        g_LinkedObj = other;
        if (o->contactState == 11) {
            o->depth = -8;
            o->substate = 11;
            o->substate2 = 0;
        }
    }
}

/* Stop movement, step sideways and start the next action. */
void common_StopStepSideways(Obj *o) {
    o->depth = -8;
    o->padA8[1] = 0;
    g_LinkedObj->active = 1;
    /* Finish the timer and velocity stores before the stage check. */
    do {
        o->timer = 6;
    } while (0);
    o->groundState = 1;
    o->velX = 0;
    o->velY = 0;
    o->velX2 = 0;
    do {
        o->velY2 = 0;
    } while (0);
    if (*(s32 *)&g_Stage == 0x30000) {
        Fix32 *p = o->xRef;
        s32 x = p->h.i;
        p->h.i = (o->dirFlags & 1) ? x + 16 : x - 16;
    } else {
        volatile u16 *pad = g_PadHeld;
        if (*pad & JP_PAD(0x80)) {
            Fix32 *p = o->xRef;
            s32 x = p->h.i;
            p->h.i = x - 16;
        } else if (*pad & JP_PAD(0x20)) {
            Fix32 *p = o->xRef;
            s32 x = p->h.i;
            p->h.i = x + 16;
        } else {
            Fix32 *p = o->xRef;
            s32 x = p->h.i;
            p->h.i = (o->dirFlags & 1) ? x + 16 : x - 16;
        }
    }
#ifndef VERSION_JP
    if ((g_AbilityFlags & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
        o->eventFlag = 1;
    }
#endif
    o->substate = 2;
    o->substate2 = 0;
}

extern u8 g_SharedObjAnimH[];

/* Attach to the target and handle climbing, changing sides and release. */
void common_AttachClimbChangeSides(Obj *o) {
    Obj *target;
    u8 *h;
    /* Keep the initial target in v1 until its width has been read. */
    register Obj *first asm("v1");
    volatile u16 *pad;

    g_PlayerWork[7] = o->dirFlags;
    switch (o->substate2) {
    case 0:
        h = g_PlayerWork;
        first = g_LinkedObj;
        *(s16 *)&o->workA = -0x420;
        *(u16 *)(h + 14) = 0;
        *(u16 *)(h + 2) = 16;
        o->moveSpeed = first->boxW;
        o->padA8[1] = 1;
        o->dirFlags &= 1;
        g_PlayerWork[8] = 0;
        g_PlayerWork[9] = 0;
        target = g_LinkedObj;
        *(u16 *)(g_PlayerWork + 12) = 0;
        *(u16 *)(g_PlayerWork + 46) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 40) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 42) = 0xFFFF;
        o->velX = target->xRef->h.i - o->xRef->h.i;
        o->velY = target->y.h.i - o->y.h.i;
        o->slopeAngle = 0;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        o->velX2 = o->workB;
        o->xRef->h.i = target->xRef->h.i + o->workB;
        o->y.h.i = target->y.h.i + o->workC + 8;
        o->anim = g_SharedObjAnimH;
        Anim_Step(o, 0);
        o->timer = 10;
        o->substate2++;
        /* fall through */
    case 1:
        common_KeepContactOffset(o);
        if (!--o->timer)
            o->substate2 = 2;
        break;
    case 2:
        if (g_LinkedObj->type != 53) {
            pad = g_PadHeld;
            if (*pad & JP_PAD(16)) {
                common_SetHudAnimIfChanged(o, 38);
                Anim_Tick(o);
                if (o->contactState != 12)
                    o->y.w -= 0x18000;
            } else if (*pad & JP_PAD(64)) {
                common_SetHudAnimIfChanged(o, 39);
                Anim_Tick(o);
                o->y.w += 0x28000;
            }
        } else {
            common_SetHudAnimIfChanged(o, 39);
            Anim_Tick(o);
            o->y.w += 0x28000;
        }
#ifdef VERSION_JP
        if (*(u16 *)o->anim == 268)
#else
        if (*(u16 *)o->anim == 218)
#endif
            o->depth = 1;
        else
            o->depth = -8;
        common_KeepContactOffset(o);
        if (*(s32 *)&g_Stage != 0x30000) {
            s32 pressed;
            pressed = (o->dirFlags & 1) ? (sp_PadPressed & JP_PAD(128)) : (sp_PadPressed & JP_PAD(32));
            if (pressed) {
                Sound_Play(30, 8);
                *(u16 *)(g_PlayerWork + 46) = 255;
                common_SetHudAnimIfChanged(o, 56);
                o->substate2 = 3;
            }
        }
        break;
    case 3:
        if (Anim_Tick(o)) {
            o->xRef->h.i += (o->dirFlags & 1) ? -12 : 12;
            o->dirFlags ^= 1;
            o->anim = g_SharedObjAnimH;
            Anim_Step(o, 0);
            o->timer = 10;
            o->substate2 = 1;
        }
        break;
    default:
        return;
    }
    if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        common_StopStepSideways(o);
    }
}

/* Select a direction and angle from held buttons, then return to idle after ten ticks. */
void common_SelectDirAngle10Ticks(Obj *o) {
    volatile u16 *pad;

    if (g_EvWhatsUnderwater != 255) {
        pad = g_PadHeld;
        if (*pad & JP_PAD(0x20)) {
            o->animStartFrame = 0;
            o->workA = 0;
        }
        if (*pad & JP_PAD(0x80)) {
            o->animStartFrame = 4;
            o->workA = 128;
        }
    } else {
        pad = g_PadHeld;
        if (!(*pad & JP_PAD(0xE0))) {
            if (o->timer && --o->timer <= 0) {
                if (o->workA >= 64 && o->workA < 192)
                    o->animStartFrame = 4;
                else
                    o->animStartFrame = 0;
                o->animStartFrame |= 8;
            }
        } else {
            o->timer = 10;
            if (*pad & JP_PAD(0x20)) {
                if (*pad & JP_PAD(0x40)) {
                    if (o->workA >= 80 && o->workA <= 112)
                        o->workA = 224;
                    o->animStartFrame = 7;
                } else {
                    if (o->animStartFrame == 4 && (s16)o->workA == 128)
                        o->workA = 0;
                    o->animStartFrame = 0;
                }
            } else if (*pad & JP_PAD(0x80)) {
                if (*pad & JP_PAD(0x40)) {
                    if (o->workA >= 16 && o->workA <= 48)
                        o->workA = 160;
                    o->animStartFrame = 5;
                } else {
                    if (o->animStartFrame == 0 && (s16)o->workA == 0)
                        o->workA = 128;
                    o->animStartFrame = 4;
                }
            } else if (*pad & JP_PAD(0x40)) {
                if (o->workA >= 48 && o->workA <= 80)
                    o->workA = 192;
                o->animStartFrame = 6;
            }
        }
    }
}

/* Set the two angles from the low four bits of the frame index. */
void common_SetTwoAnglesFromFrameA(Obj *o) {
    switch (o->animStartFrame & 7) {
    case 0:
        o->limitY = 0;
        break;
    case 1:
        o->limitY = 32;
        break;
    case 2:
        o->limitY = 64;
        break;
    case 3:
        o->limitY = 96;
        break;
    case 4:
        o->limitY = 128;
        break;
    case 5:
        o->limitY = 160;
        break;
    case 6:
        o->limitY = 192;
        break;
    case 7:
        o->limitY = 224;
        break;
    }
    if (o->animStartFrame & 8)
        o->animIndex = 0;
    else
        o->animIndex = 0x200;
}

/* Choose one of eight directions and switch to the idle frame after ten ticks. */
void common_SelectEightDir10Ticks(Obj *o) {
    volatile u16 *pad = g_PadHeld;

    if (!(*pad & JP_PAD(0xF0))) {
        if (o->timer && --o->timer <= 0) {
            if (o->workA >= 64 && o->workA < 192)
                o->animStartFrame = 4;
            else
                o->animStartFrame = 0;
            o->animStartFrame |= 8;
        }
    } else {
        o->timer = 10;
        if (*pad & JP_PAD(0x20)) {
            if (*pad & JP_PAD(0x10)) {
                if (o->workA >= 144 && o->workA <= 176)
                    o->workA = 32;
                o->animStartFrame = 1;
            } else if (*pad & JP_PAD(0x40)) {
                if (o->workA >= 80 && o->workA <= 112)
                    o->workA = 224;
                o->animStartFrame = 7;
            } else {
                if ((s16)o->workA == 128)
                    o->workA = 0;
                o->animStartFrame = 0;
            }
        } else if (*pad & JP_PAD(0x80)) {
            if (*pad & JP_PAD(0x10)) {
                if (o->workA >= 208 && o->workA <= 240)
                    o->workA = 96;
                o->animStartFrame = 3;
            } else if (*pad & JP_PAD(0x40)) {
                if (o->workA >= 16 && o->workA <= 48)
                    o->workA = 160;
                o->animStartFrame = 5;
            } else {
                if ((s16)o->workA == 0)
                    o->workA = 128;
                o->animStartFrame = 4;
            }
        } else if (*pad & JP_PAD(0x10)) {
            if (o->workA >= 176 && o->workA <= 208)
                o->workA = 64;
            o->animStartFrame = 2;
        } else if (*pad & JP_PAD(0x40)) {
            if (o->workA >= 48 && o->workA <= 80)
                o->workA = 192;
            o->animStartFrame = 6;
        }
    }
}


/* Probably: fly along angle 0xB6 at speed 0xB2 (clamped 0..0x400) with wind, then collide with the map. */
#ifndef VERSION_JP
void common_FlyAlongAngleWithWind(Obj *o) {
    if (o->moveSpeed > 0x400) {
        o->moveSpeed = 0x400;
    }
    if (o->moveSpeed < 0) {
        o->moveSpeed = 0;
    }
    o->xRef->w += g_GameState.windX << 8;
    o->y.w += g_GameState.windY << 8;
    o->velX = Math_CosScale2(o->workA, o->moveSpeed);
    o->velY = Math_SinTableScale(o->workA, o->moveSpeed);
    o->xRef->w += o->velX << 8;
    o->y.w += o->velY << 8;
    Coll_ClampOrProbeCeiling(o);
    Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 0x10));
    Coll_ProbeCeiling((u8 *)o, o->xRef->h.i, o->y.h.i, (s16)o->dirFlags);
}
#endif

/* Steer toward the selected direction, boost on input and check the vertical limits. */
void common_PlayerFlySteerAndBoost(Obj *o) {
    s16 delta, special;
    u8 *h;

    common_SelectDirAngle10Ticks(o);
    switch (o->substate2) {
    case 0:
        o->contactState = 0;
        o->throwAngle = 0;
        o->eventFlag = 0;
        o->padC3 = 0;
        o->rot = 0;
        o->slopeAngle = 0;
        g_PlayerWork[8] = 0;
        o->padC8[2] = 1;
        o->timer = 10;
        common_HandControlAndClear(o);
        o->interactFlag = 0;
        o->hitFlag = 0;
        if (o->dirFlags & 1) {
            o->animStartFrame = 4;
            o->workA = 128;
        } else {
            o->animStartFrame = 0;
            o->workA = 0;
        }
        o->moveSpeed = 0;
        common_SetHudAnimIfChanged(o, 67);
        o->substate2++;
        /* fall through */
    case 1:
        if (Anim_Tick(o)) {
            h = g_PlayerWork;
            *(u16 *)(h + 44) = 71;
            if (*(u16 *)(h + 46) != 71)
                common_SetHudAnimIfChanged(o, 71);
        }
        switch (o->animStartFrame & 7) {
        case 0:
            o->limitY = 0;
            break;
        case 1:
            o->limitY = 32;
            break;
        case 2:
            o->limitY = 64;
            break;
        case 3:
            o->limitY = 96;
            break;
        case 4:
            o->limitY = 128;
            break;
        case 5:
            o->limitY = 160;
            break;
        case 6:
            o->limitY = 192;
            break;
        case 7:
            o->limitY = 224;
            break;
        }
        if (o->animStartFrame & 8)
            o->animIndex = 0;
        else
            o->animIndex = 512;
        delta = o->limitY - o->workA;
        delta &= 255;
        if (delta) {
            if ((u32)delta < 128)
                o->workA += 4;
            else
                o->workA -= 4;
        }
        o->workA &= 255;
        if (((o->workA - 64) & 255) < 128) {
            o->dirFlags = 1;
            o->rot = ((s16)o->workA + 128) & 255;
        } else {
            o->dirFlags = 0;
            o->rot = (s16)o->workA;
        }
        if ((s16)(o->animIndex - o->moveSpeed) > 0)
            o->moveSpeed += 8;
        else
            o->moveSpeed -= 8;
        if (sp_PadPressed & sp_BtnConfirm) {
            h = g_PlayerWork;
            *(u16 *)(h + 44) = 67;
            if (*(u16 *)(h + 46) != 67) {
                common_SetHudAnimIfChanged(o, 67);
                o->moveSpeed = 1024;
            }
        }
#ifdef VERSION_JP
        if (o->moveSpeed > 0x400) {
            o->moveSpeed = 0x400;
        }
        if (o->moveSpeed < 0) {
            o->moveSpeed = 0;
        }
        o->xRef->w += g_GameState.windX << 8;
        o->y.w += g_GameState.windY << 8;
        o->velX = Math_CosScale2(o->workA, o->moveSpeed);
        o->velY = Math_SinTableScale(o->workA, o->moveSpeed);
        o->xRef->w += o->velX << 8;
        o->y.w += o->velY << 8;
        Coll_ClampOrProbeCeiling(o);
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 0x10));
        Coll_ProbeCeiling((u8 *)o, o->xRef->h.i, o->y.h.i, (s16)o->dirFlags);
#else
        common_FlyAlongAngleWithWind(o);
#endif
        if (o->y.h.i < o->waterSurfaceY)
            o->y.h.i = o->waterSurfaceY;
        if (o->y.h.i > o->waterSurfaceY + 16) {
            if (g_EvWhatsUnderwater == 255 || g_SacredFishActive) {
                special = 0;
                if (g_Stage == 10 && (g_Area == 1 || g_Area == 5)) {
                    o->y.h.i = o->waterSurfaceY + 16;
                    special = 1;
                }
                if (!special) {
                    common_SetHudAnimAndLatch(o, 68, 0);
                    o->substate = 62;
                    o->substate2 = 0;
                }
            } else {
                o->y.h.i = o->waterSurfaceY + 16;
            }
        }
        if (sp_PadPressed & sp_BtnJump) {
            o->padC8[2] = 0;
            special = 0;
            if ((g_PadHeld[0] & JP_PAD(16)) && g_Stage == 10 &&
                (g_Area == 1 || g_Area == 5) &&
                !o->xRef2->h.i && o->y.h.i < -227) {
                u16 x = o->xRef->h.i;
                if ((u32)(x - 461) < 32)
                    special++;
                if ((u32)(x - 831) < 32)
                    special++;
            }
            if (special) {
                o->pad9F[2] = 0;
                o->substate = 17;
                o->substate2 = 0;
            } else {
                common_SetHudAnimAndLatch(o, 4, 0);
                *(u16 *)(g_PlayerWork + 46) = 255;
                o->substate = 67;
                o->substate2 = 0;
            }
        }
        break;
    }
}

/* Set the two angles from the low four bits of the frame index. */
void common_SetTwoAnglesFromFrameB(Obj *o) {
    switch (o->animStartFrame & 7) {
    case 0:
        o->limitY = 0;
        break;
    case 1:
        o->limitY = 32;
        break;
    case 2:
        o->limitY = 64;
        break;
    case 3:
        o->limitY = 96;
        break;
    case 4:
        o->limitY = 128;
        break;
    case 5:
        o->limitY = 160;
        break;
    case 6:
        o->limitY = 192;
        break;
    case 7:
        o->limitY = 224;
        break;
    }
    if (o->animStartFrame & 8)
        o->animIndex = 0;
    else
        o->animIndex = 0x200;
}

/* Steer toward the frame direction and adjust speed for boost and exit inputs. */
void common_PlayerFlyFrameSteer(Obj *o) {
    /* Keep the current angle separate while copying the masked difference for the turn test. */
    register s32 value asm("v0");
    register s32 current asm("a0");
    register s32 delta asm("v1");

    switch (o->substate2) {
    case 0:
        common_SetHudAnimAndLatch(o, 68, 0);
        o->timer = 10;
        o->padC8[2] = 1;
        *(u16 *)(g_PlayerWork + 46) = 255;
        o->substate2++;
        /* fall through */
    case 1:
#ifdef VERSION_JP
        if (Anim_Tick(o) && (u32)(*(u16 *)o->anim - 352) >= 4)
#else
        if (Anim_Tick(o) && (u32)(*(u16 *)o->anim - 310) >= 4)
#endif
            common_SetHudAnimIfChanged(o, 68);
        switch (o->animStartFrame & 7) {
        case 0:
            o->limitY = 0;
            break;
        case 1:
            o->limitY = 32;
            break;
        case 2:
            o->limitY = 64;
            break;
        case 3:
            o->limitY = 96;
            break;
        case 4:
            o->limitY = 128;
            break;
        case 5:
            o->limitY = 160;
            break;
        case 6:
            o->limitY = 192;
            break;
        case 7:
            o->limitY = 224;
            break;
        }
        if (o->animStartFrame & 8)
            o->animIndex = 0;
        else
            o->animIndex = 512;
        value = (u16)o->limitY;
        current = o->workA;
        value -= current;
        value &= 255;
        delta = value;
        if (value) {
            value = (u32)delta < 128;
            value = value ? current + 4 : current - 4;
            o->workA = value;
        }
        o->workA &= 255;
        if (((o->workA - 64) & 255) < 128) {
            o->dirFlags = 1;
            o->rot = ((s16)o->workA + 128) & 255;
        } else {
            o->dirFlags = 0;
            o->rot = (s16)o->workA;
        }
        if ((s16)(o->animIndex - o->moveSpeed) > 0)
            o->moveSpeed += 8;
        else
            o->moveSpeed -= 8;
#ifdef VERSION_JP
        if ((sp_PadPressed & sp_BtnConfirm) && (u32)(*(u16 *)o->anim - 352) < 4) {
#else
        if ((sp_PadPressed & sp_BtnConfirm) && (u32)(*(u16 *)o->anim - 310) < 4) {
#endif
            common_SetHudAnimIfChanged(o, 69);
            o->moveSpeed = 1024;
        }
#ifdef VERSION_JP
        if (o->moveSpeed > 0x400) {
            o->moveSpeed = 0x400;
        }
        if (o->moveSpeed < 0) {
            o->moveSpeed = 0;
        }
        o->xRef->w += g_GameState.windX << 8;
        o->y.w += g_GameState.windY << 8;
        o->velX = Math_CosScale2(o->workA, o->moveSpeed);
        o->velY = Math_SinTableScale(o->workA, o->moveSpeed);
        o->xRef->w += o->velX << 8;
        o->y.w += o->velY << 8;
        Coll_ClampOrProbeCeiling(o);
        Coll_ProbeSideA((u8 *)o, o->xRef->h.i, (s16)(o->y.h.i + 0x10));
        Coll_ProbeCeiling((u8 *)o, o->xRef->h.i, o->y.h.i, (s16)o->dirFlags);
#else
        common_FlyAlongAngleWithWind(o);
#endif
        if (sp_PadPressed & sp_BtnJump) {
            o->padC8[2] = 0;
            o->substate = 68;
            o->substate2 = 0;
        }
        if (o->y.h.i < o->waterSurfaceY + 8) {
            o->substate = 61;
            o->substate2 = 0;
        }
        break;
    }
}

/* Launch upward, switch to a facing-dependent pose on descent and handle contact. */
void common_LaunchUpSwitchDescentPose(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->contactState = 0;
        o->hitFlag = 0;
        o->groundState = 1;
        o->padC8[2] = 0;
        o->actionId = 0;
        o->velY2 = -1920;
        o->rot = 0;
        o->slopeAngle = 0;
        o->velX2 = 0;
#ifdef VERSION_JP
        *(s16 *)(g_PlayerWork + 0x20) = 10;
#else
        *(s16 *)(g_PlayerWork + 0x20) = 14;
#endif
        Sound_Play(2, 4);
        Sound_Play2(14, 127);
        o->substate2++;
        break;
    case 1:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        Anim_Tick(o);
        if (o->eventFlag)
            common_SpawnRandomBurstOffset(0, o->x.h.i, o->y.h.i, o->z.h.i);
        common_MoveVelX2AndFinish(o);
        if (o->velY2 > -900)
            common_TiltFrameRestoreIdle(o);
#ifndef VERSION_JP
        Coll_ClampOrProbeCeiling(o);
#endif
        if (o->velY2 > 0) {
            *(s16 *)(g_PlayerWork + 0x2C) = 4;
#ifdef VERSION_JP
            common_StartAnimAtFrame(o, 4, 1);
#else
            common_SetHudAnimAndLatch(o, 4, 1);
#endif
            o->actionId = 1;
#ifndef VERSION_JP
            g_PlayerWork[8] = 1;
            o->velY2 = 0;
            o->velY = 0;
#endif
            o->groundState = 2;
            o->timer = 10;
            o->rotX = 0;
            o->rotY = (o->dirFlags & 1) ? 240 : 16;
#ifdef VERSION_JP
            o->rot = (o->dirFlags & 1) ? 24 : 232;
#else
            o->rot = (o->dirFlags & 1) ? 64 : 192;
#endif
            o->substate = 2;
            o->substate2 = 3;
        }
        break;
    }
    /* The held-object slot stores the hit result here. */
    g_LinkedObj = (Obj *)Contact_ProbeAheadAndDispatch(o, 0);
    if (o->contactState) {
        g_PlayerWork[8] = 0;
        *(s16 *)(g_PlayerWork + 0x20) = 0;
        o->actionId = 0;
        o->groundState = 0;
        o->velX2 = 0;
        o->velY2 = 0;
        o->moveSpeed = 0;
        common_SelectActionFromContact(o, (s32)g_LinkedObj == 1);
    }
    common_SpawnPresetEffect();
}

/* Probably: call common_SetHudAnimAndLatch(o, 0x44, 0) and switch to state 0x3E. */
#ifndef VERSION_JP
void common_SetAnim44State3E(Obj *o) {
    common_SetHudAnimAndLatch(o, 0x44, 0);
    o->hitFlag = 0;
    o->groundState = 0;
    o->actionId = 0;
    o->substate = 0x3E;
    o->substate2 = 0;
}
#endif

/* Rotate through a slowing jump, then switch to a linked object or the next animation. */
void common_SlowJumpRotToLinked(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->velY2 = 768;
        o->groundState = 2;
        o->actionId = 1;
        o->hitFlag = 0;
        o->moveSpeed = 512;
        o->padC8[2] = 0;
        common_SetHudAnimIfChanged(o, 29);
        o->timer = 120;
        o->substate2++;
        /* fall through */
    case 1:
        {
            s32 angle = o->rot;
            o->rot = (o->dirFlags & 1) ? angle + 16 : angle - 16;
        }
        o->velX = Math_CosScale2((s16)o->workA, o->moveSpeed);
        o->xRef->w += o->velX << 8;
        o->y.w += o->velY2 << 8;
        o->moveSpeed -= 16;
        if (o->moveSpeed < 0)
            o->moveSpeed = 0;
        {
            /* Keep the timer and velocity in separate registers and reload speed for the contact test. */
            register s32 timer asm("v1") = (u16)o->timer;
            register s32 velocity asm("v0") = (u16)o->velY2;
            o->timer = timer - 1;
            *(volatile s16 *)&o->velY2 = velocity - 16;
        }
        if (o->actionId == 2) {
            g_HeldObj = *(Obj **)OBJ_PAD_E4(o);
            g_PlayerWork[8] = 0;
            o->eventFlag = 0;
            o->actionFlag = 0;
            o->substate = 72;
            o->substate2 = 0;
            o->substate3 = 0;
            o->statusFlags &= 127;
#ifdef VERSION_JP
        } else if (o->velY2 < 0) {
            common_SetHudAnimAndLatch(o, 68, 0);
            o->groundState = 0;
            o->actionId = 0;
            o->substate = 62;
            o->substate2 = 0;
        } else if (o->hitFlag) {
            o->velY2 -= 16;
            o->hitFlag = 0;
        } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->velY2 -= 16;
            o->hitFlag = 0;
        } else if (o->timer <= 0) {
            common_SetHudAnimAndLatch(o, 68, 0);
            o->hitFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->substate = 62;
            o->substate2 = 0;
        }
#else
        } else if (o->velY2 < 0) {
            goto finish;
        } else if (o->hitFlag) {
            o->velY2 -= 16;
            o->hitFlag = 0;
        } else if (Coll_ProbeGroundThreePoints(o, 0, 0)) {
            o->velY2 -= 16;
            o->hitFlag = 0;
        } else if (o->timer <= 0) {
        finish:
            common_SetHudAnimAndLatch(o, 68, 0);
            o->hitFlag = 0;
            o->groundState = 0;
            o->actionId = 0;
            o->substate = 62;
            o->substate2 = 0;
        }
#endif
        break;
    }
}

/* Probably: alternate footstep sounds during movement and switch animations on side contact. */
void common_FootstepSfxAndWallAnim(Obj *o) {
    o->actionId = 0;
    if (o->dirFlags < 2) {
        switch (o->substate2) {
        case 0:
            o->rot = 0;
            g_PlayerWork[8] = 0;
            o->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(o);
            common_WrapTurnByteAngle(o);
            common_SelectMoveAnim((u8 *)o);
            common_MoveWithWindDrift(o);
            common_LiftYBySubtypeIndex(o);
            if (!(*(u16 *)&sp_FrameCount & 7)) {
                if (!(*(u16 *)&sp_FrameCount & 15)) {
                    Sound_PlayGetChannel(0);
                } else {
                    Sound_PlayGetChannel(1);
                }
            }
            break;
        }
    } else {
        if ((*(u32 *)&o->animTimer & 0xA0000) == 0xA0000 && (o->pad9F[1] & 2)) {
            *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
            o->anim = g_SharedObjAnimC;
            o->slopeState = 1;
        } else if ((*(u32 *)&o->animTimer & 0xC0000) == 0xC0000 && (o->pad9F[1] & 1)) {
            *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
            o->anim = g_SharedObjAnimD;
            o->wallContact = 1;
        } else {
            common_SelectMoveAnim((u8 *)o);
        }
        o->substate = 0;
        o->substate2 = 0;
    }
}

extern s32 g_PlayerScale;

/* Scan active interactable objects in front of the player when the action button is pressed. */
s32 common_PlayerStateStubD464(void) {
    Obj **list = (Obj **)sp_VisList;
    u16 pressed = sp_PadPressed;
#ifdef VERSION_JP
    u16 mask = sp_BtnCancel;
#else
    u16 mask = sp_BtnConfirm;
#endif
    s32 count = (u16)sp_VisListCount;
    /* Keep the result in a3 instead of t0 so the early return clears it in the branch delay slot. */
    register s32 found asm("a3");

    sp_ScanCount = count;
    found = 0;
    if (!(pressed & mask)) {
        return 0;
    } else {
        if (count != 0) {
            do {
                Obj *o = *list++;
                sp_ScanCount--;
                if (!(o->active & 2))
                    continue;
                switch (o->type) {
                case 0x18:
                case 0x23:
                case 0x32:
                case 0x37:
                case 0x4D:
                case 0x55:
                case 0x58:
                case 0x59:
                case 0x5A:
                    if (o->onFlaggedCell)
                        break;
                    if (!g_GameState.gameplayActive || g_GameState.eventLock ||
                        o->xRef2->h.i != g_PlayerZRef[1]) {
                        o->onFlaggedCell = found;
                        break;
                    }
                    {
                        s16 dy = o->boxH + 10;
                        u16 diffY = dy + (g_Player.y.h.i - o->y.h.i);
                        s16 dx = o->boxW + 10;
                        if (diffY < dy * 2) {
                            s16 diffX = dx + (g_PlayerXRef[1] - o->xRef->h.i);
                            if ((u16)diffX < dx * 2) {
                                u32 facing = g_Player.dirFlags & 1;
                                if (diffX > dx) {
                                    u32 inv = facing ^ 1;
                                    if (inv)
                                        goto finish;
                                } else {
                                    if (facing)
                                        goto finish;
                                }
                                if (diffX < dx)
                                    found = 5;
                                else
                                    found = 4;
                            }
                        }
                    }
                finish:
                    g_PlayerScale = 1;
                    o->onFlaggedCell = found;
                    if (found)
                        sp_ScanCount = 0;
                    break;
                }
            } while (sp_ScanCount != 0);
        }
        return found;
    }
}

/* Handle a button press according to movement mode and held-object state. */
void common_HandleButtonByHoldMode(Obj *o, s16 mode) {
    if (!(sp_PadPressed & sp_BtnCancel))
        return;
#ifndef VERSION_JP
    g_PlayerControlMode = 0;
    o->padCD[0] = 0;
    o->padCD[1] = 0;
#endif
    switch (g_PlayerOutfit) {
    case 1:
        if (o->auxParamB == 1)
            Actor_SpawnGroups(0);
        common_PlayerStateStubD464();
        break;
    case 2:
        if (o->auxParamB == 1)
            Actor_SpawnGroups(1);
        common_PlayerStateStubD464();
        break;
    default:
        o->padC3 = 0;
        if (OBJ_ACTIVE_WEAPONS(o) >= g_WeaponMaxActive[g_EquippedWeapon])
            break;
        switch (mode) {
        case 0:
            switch (g_MushroomEffect) {
            case 1:
                o->substate = 42;
                o->substate2 = 0;
                break;
            case 2:
                o->substate = 43;
                o->substate2 = 0;
                break;
            default:
                if (!(s16)common_PlayerStateStubD464() && !g_PlayerWork[0] && !o->padBF[1]) {
                    o->substate = 3;
                    o->substate2 = 0;
                }
                break;
            }
            break;
        case 1:
            if (g_MushroomEffect == 1 || g_MushroomEffect == 2)
                break;
            if (!g_PlayerWork[0] && !o->padBF[1] && o->actionId != 2) {
                g_PlayerWork[7] = o->dirFlags;
                if (o->moveSpeed < 0)
                    o->moveSpeed = (o->dirFlags & 1) ? o->moveSpeed : -o->moveSpeed;
                else
                    o->moveSpeed = (o->dirFlags & 1) ? -o->moveSpeed : o->moveSpeed;
                o->substate = 4;
                o->substate2 = 0;
            }
            break;
        case 2:
            if (g_MushroomEffect == 1 || g_MushroomEffect == 2)
                break;
            if (!g_PlayerWork[0] && !o->padBF[1]) {
                g_PlayerWork[4] = 0;
                g_LinkedObj->hitFlag = 4;
                o->velX = 0;
                o->velY = 0;
                o->velX2 = 0;
                o->velY2 = 0;
                o->substate = 24;
                o->substate2 = 0;
            }
            break;
        }
        break;
    }
}

/* Probably: accelerate 0x7E downward (clamped at -0x800); sub-state 2 when 0xCC == 3. */
void common_AccelDownClamp800(Obj *o) {
#ifdef VERSION_JP
    o->velY2 -= 0x50;
#else
    o->velY2 -= 0x10;
#endif
    if (o->velY2 < -0x800) {
        o->velY2 = -0x800;
    }
    if (o->auxParamB == 3) {
        o->substate2 = 2;
    }
}

/* Probably: init 10-frame state (heading by facing), state 2 / sub-state 3. */
#ifndef VERSION_JP
void common_Init10FrameHeadingState2(Obj *o) {
    s32 a = 0x10;
    o->rotX = 0;
    if (o->dirFlags & 1) {
        a = 0xF0;
    }
    o->rotY = a;
    o->actionId = 1;
    o->groundState = 2;
    o->timer = 10;
    o->substate = 2;
    o->substate2 = 3;
}
#endif

/* Accelerate upward until the phase changes, then set the descent pose on contact or downward motion. */
void common_AccelUpToDescentPose(Obj *o) {
    u8 *h;
    u8 *status;
    /* Reuse the flag register for the timer while keeping the next state separate. */
    register s32 value asm("v0");
    register s32 state asm("v1");

    switch (o->substate2) {
    case 0:
        o->timer = 49;
        o->rotX = 0;
        o->rotY = 0;
        o->rot = 0;
        o->hitFlag = 0;
        o->contactState = 0;
        o->padC3 = 0;
        o->hitFlag = 0;
        o->groundState = 1;
        o->slopeAngle = 0;
        o->pad9F[1] = 0;
        o->pad9F[2] = 0;
        o->workA = 0;
        o->velX2 = Math_CosScale(0, o->moveSpeed);
        o->velY2 = -10;
        g_PlayerWork[8] = 0;
        h = g_PlayerWork;
        h[5] = 0;
        status = g_PlayerWork;
        *(u16 *)(h + 44) = 4;
        *(u16 *)(h + 32) = 0;
        status[29] = 0;
        o->actionId = 0;
        common_SetAnimFromStatus(o);
        Anim_ReloadCountdown(o);
        *(u16 *)(g_PlayerWork + 46) = *(u16 *)(g_PlayerWork + 44);
        Sound_Play(2, 4);
        Actor_SpawnGroups(2);
        o->substate2 = 1;
        /* fall through */
#ifdef VERSION_JP
    case 1:
        o->velY2 -= 80;
        if (o->velY2 < -2048)
            o->velY2 = -2048;
        if (o->auxParamB == 3)
            o->substate2 = 2;
        /* fall through */
    case 2:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        Anim_Tick(o);
        common_UpdateHorizSpeed(o);
        common_MoveVelX2AndFinish(o);
#else
    case 1:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        Anim_Tick(o);
        common_UpdateHorizSpeed(o);
        common_AdjustHorizAirSpeed(o);
        o->xRef->w += o->velX2 * 256;
        o->velY2 -= 16;
        if (o->velY2 < -2048)
            o->velY2 = -2048;
        if (o->auxParamB == 3)
            o->substate2 = 2;
        Obj_ApplyVelY2(o);
        goto contact;
    case 2:
        o->xRef->w += g_GameState.windX * 256;
        o->y.w += g_GameState.windY * 256;
        Anim_Tick(o);
        common_UpdateHorizSpeed(o);
        common_MoveVelX2AndFinish(o);
    contact:
#endif
#ifndef VERSION_JP
        Coll_ProbeGroundThreePoints(o, 0, 0);
#endif
        if (o->velY2 > -900)
            common_TiltFrameRestoreIdle(o);
        if (Coll_ClampOrProbeCeiling(o) || o->velY2 > 0) {
            s32 pose;
            o->rotX = 0;
            pose = (o->dirFlags & 1) ? 240 : 16;
            value = 1;
            o->rotY = pose;
            /* Finish storing the pose before updating the flags. */
            do {
                state = 2;
            } while (0);
            o->actionId = value;
            value = 10;
            o->timer = value;
            o->groundState = state;
            o->substate = state;
            o->substate2 = 3;
        }
        o->hitFlag = 0;
        break;
    }
}


/* Select a four-entry group and override the index when either flag is set. */
s32 common_SelectMoveGroupIndex(Obj *o) {
    /* A narrow base keeps GCC from reusing the scaled index in the flag branch. */
    register s32 group asm("a1") = o->speedTier;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    return index;
}

/* Reduce horizontal speed in four bands and stop within eight units of zero. */
void common_DecelHorizFourBands(Obj *o) {
    /* Keep the last store separate so GCC does not merge the exits for different speed bands. */
    register Obj *actor asm("a3") = o;

    if (o->speedTier & 1) {
        if ((u16)(o->moveSpeed + 8) <= 16) {
            o->moveSpeed = 0;
            return;
        } else if (o->moveSpeed > 512) {
            o->moveSpeed -= 32;
            return;
        } else if (o->moveSpeed > 324) {
            o->moveSpeed -= 16;
            return;
        } else if (o->moveSpeed > 132) {
            o->moveSpeed -= 12;
            return;
        } else if (o->moveSpeed > 0) {
            o->moveSpeed -= 8;
            return;
        } else if (o->moveSpeed < -512) {
            o->moveSpeed += 32;
            return;
        } else if (o->moveSpeed < -324) {
            o->moveSpeed += 16;
            return;
        } else if (o->moveSpeed < -132) {
            o->moveSpeed += 12;
            return;
        } else if (o->moveSpeed < 0) {
            o->moveSpeed += 8;
            return;
        }
    } else {
        if ((u16)(o->moveSpeed + 8) <= 16) {
            o->moveSpeed = 0;
            return;
        } else if (o->moveSpeed > 512) {
            o->moveSpeed -= 8;
            return;
        } else if (o->moveSpeed > 324) {
            o->moveSpeed -= 4;
            return;
        } else if (o->moveSpeed > 132) {
            o->moveSpeed -= 6;
            return;
        } else if (o->moveSpeed > 0) {
            o->moveSpeed -= 7;
            return;
        } else if (o->moveSpeed < -512) {
            o->moveSpeed += 8;
            return;
        } else if (o->moveSpeed < -324) {
            o->moveSpeed += 4;
            return;
        } else if (o->moveSpeed < -132) {
            o->moveSpeed += 6;
            return;
        } else if (o->moveSpeed < 0) {
            actor->moveSpeed += 7;
            return;
        }
    }
}

extern s16 common_airTargetSpeed[][10];
extern s16 common_airMaxSpeed[][10];
extern s16 common_airAccelStep[][10];
extern s16 common_groundDrag[][10];
extern s16 common_groundBrake[][10];

/* Adjust horizontal air speed using the movement group and vertical direction. */
void common_AdjustHorizAirSpeed(Obj *o) {
#ifdef VERSION_JP
    s32 unused[4];
    register s32 group asm("a1") = o->speedTier;
    s16 base = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    register s32 slot asm("a0");
    s32 step;
    s16 target;
    s16 limit;
    s32 raw;
    s16 drag;
    s32 speed;
    s32 result;
#else
    s32 unused[8]; /* Preserve the original stack frame. */
    /* Keep the group available for the flag override, the table slot in t1
       across both mode paths, and the speed in a0 through the sign tests. */
    register s32 group asm("a2") = o->speedTier;
    s16 base = group << 2;
    s32 index = g_EquippedPants + base;
    register s32 slot asm("t1");
    s32 step;
    s16 target;
    s16 limit;
    s32 raw;
    s16 drag;
    register s32 speed asm("a0");
    s32 result;
#endif

    if (g_PlayerOutfit & 3) {
        /* Recompute the wide base here instead of reusing the halfword. */
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
#ifdef VERSION_JP
    do { slot = index; } while (0);
    if (0) {
#else
    do { slot = index; } while (0);
    step = (u16)common_airAccelStep[index][0];
    target = common_airTargetSpeed[index][0];
    limit = common_airMaxSpeed[index][0];
    if (g_DualShockPads == 7) {
#endif
        if (o->velY2 > 0) {
            switch (o->dirFlags) {
            case 0: case 4:
                if (o->ceilingHitSide & 2) {
                    if (!(o->ceilingHitSide & 1))
                        return;
                }
                raw = o->velX2;
                speed = raw;
                result = target;
                raw = raw < result;
                if (!raw)
                    result = speed - step;
                else
                    result = speed + step;
                o->velX2 = result;
                break;
            case 1: case 5:
                if (o->ceilingHitSide & 2) {
                    if (o->ceilingHitSide & 1)
                        return;
                }
                raw = o->velX2;
                result = -target;
                result = raw > result;
                speed = raw;
                if (!result)
                    result = speed + step;
                else
                    result = speed - step;
                o->velX2 = result;
                break;
            default:
                speed = (u16)o->velX2;
                drag = common_groundDrag[slot][0];
                if ((u16)(speed + drag) <= drag * 2) {
                    o->velX2 = 0;
                    break;
                }
                if (o->dirFlags & 1) {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed < 0)
                        result = speed + common_groundDrag[o->speedTier][0];
                    else
                        result = speed - common_groundBrake[slot][0];
                } else {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed > 0)
                        result = speed - common_groundDrag[o->speedTier][0];
                    else
                        result = speed + common_groundBrake[slot][0];
                }
                o->velX2 = result;
                break;
            }
        } else {
            switch (o->dirFlags) {
            case 1: case 5:
                if (o->ceilingHitSide & 2) {
                    if (o->ceilingHitSide & 1)
                        return;
                }
                o->velX2 -= step;
                if (o->velX2 < -limit)
                    o->velX2 = -limit;
                break;
            case 0: case 4:
                if (o->ceilingHitSide & 2) {
                    if (!(o->ceilingHitSide & 1))
                        return;
                }
                o->velX2 += step;
                if (o->velX2 > limit)
                    o->velX2 = limit;
                break;
            default:
                speed = (u16)o->velX2;
                drag = common_groundDrag[slot][0];
                if ((u16)(speed + drag) <= drag * 2) {
                    o->velX2 = 0;
                    break;
                }
                if (o->dirFlags & 1) {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed < 0)
                        result = speed + common_groundDrag[o->speedTier][0];
                    else
                        result = speed - common_groundBrake[slot][0];
                } else {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed > 0)
                        result = speed - common_groundDrag[o->speedTier][0];
                    else
                        result = speed + common_groundBrake[slot][0];
                }
                o->velX2 = result;
                break;
            }
        }
    } else {
#ifdef VERSION_JP
        if (o->velY2 > 0) {
            switch (o->dirFlags) {
            case 0: case 4: {
                register s32 tmp asm("v0");
                register s32 off asm("a1");
                register s32 r asm("v0");
                register s32 t asm("v1");
                if (o->ceilingHitSide & 2) {
                    if (!(o->ceilingHitSide & 1))
                        return;
                }
                tmp = slot * 5;
                off = tmp << 2;
                r = o->velX2;
                t = *(s16 *)((u8 *)common_airTargetSpeed + off);
                slot = r;
                r = (r < t);
                if (!r)
                    result = slot - *(u16 *)((u8 *)common_airAccelStep + off);
                else
                    result = slot + *(u16 *)((u8 *)common_airAccelStep + off);
                o->velX2 = result;
                break;
            }
            case 1: case 5: {
                register s32 tmp asm("v0");
                register s32 off asm("a1");
                register s32 r asm("v1");
                if (o->ceilingHitSide & 2) {
                    if (o->ceilingHitSide & 1)
                        return;
                }
                tmp = slot * 5;
                off = tmp << 2;
                do { r = o->velX2; } while (0);
                target = *(s16 *)((u8 *)common_airTargetSpeed + off);
                result = r > -target;
                slot = r;
                if (result)
                    result = slot - *(u16 *)((u8 *)common_airAccelStep + off);
                else
                    result = slot + *(u16 *)((u8 *)common_airAccelStep + off);
                o->velX2 = result;
                break;
            }
            default: {
                register s32 tmp asm("v0") = slot * 5;
                register s32 off asm("a1") = tmp << 2;
                slot = (u16)o->velX2;
                drag = *(s16 *)((u8 *)common_groundDrag + off);
                if ((u16)(slot + drag) <= drag * 2) {
                    o->velX2 = 0;
                    break;
                }
                if (o->dirFlags & 1) {
                    result = (u32)slot << 16;
                    slot = result >> 16;
                    if (slot < 0)
                        result = slot + common_groundDrag[o->speedTier][0];
                    else
                        result = slot - *(s16 *)((u8 *)common_groundBrake + off);
                } else {
                    result = (u32)slot << 16;
                    slot = result >> 16;
                    if (slot > 0)
                        result = slot - common_groundDrag[o->speedTier][0];
                    else
                        result = slot + *(s16 *)((u8 *)common_groundBrake + off);
                }
                o->velX2 = result;
                break;
            }
            }
        } else {
            switch (o->dirFlags) {
            case 0: case 4:
                if (o->ceilingHitSide & 2) {
                    if (!(o->ceilingHitSide & 1))
                        return;
                }
                o->velX2 += common_airAccelStep[slot][0];
                if (o->velX2 > common_airMaxSpeed[slot][0])
                    o->velX2 = common_airMaxSpeed[slot][0];
                break;
            case 1: case 5:
                if (o->ceilingHitSide & 2) {
                    if (o->ceilingHitSide & 1)
                        return;
                }
                o->velX2 -= common_airAccelStep[slot][0];
                if (o->velX2 < -common_airMaxSpeed[slot][0])
                    o->velX2 = -common_airMaxSpeed[slot][0];
                break;
            default: {
                register s32 tmp asm("v0") = slot * 5;
                register s32 off asm("a1") = tmp << 2;
                slot = (u16)o->velX2;
                drag = *(s16 *)((u8 *)common_groundDrag + off);
                if ((u16)(slot + drag) <= drag * 2) {
                    o->velX2 = 0;
                    break;
                }
                if (o->dirFlags & 1) {
                    result = (u32)slot << 16;
                    slot = result >> 16;
                    if (slot < 0)
                        result = slot + common_groundDrag[o->speedTier][0];
                    else
                        result = slot - *(s16 *)((u8 *)common_groundBrake + off);
                } else {
                    result = (u32)slot << 16;
                    slot = result >> 16;
                    if (slot > 0)
                        result = slot - common_groundDrag[o->speedTier][0];
                    else
                        result = slot + *(s16 *)((u8 *)common_groundBrake + off);
                }
                o->velX2 = result;
                break;
            }
            }
        }
#else
        if (o->velY2 > 0) {
            switch (o->dirFlags) {
            case 0: case 4:
                if (o->ceilingHitSide & 2) {
                    if (!(o->ceilingHitSide & 1))
                        return;
                }
                raw = o->velX2;
                speed = raw;
                result = target;
                raw = raw < result;
                if (!raw)
                    result = speed - step;
                else
                    result = speed + step;
                o->velX2 = result;
                break;
            case 1: case 5:
                if (o->ceilingHitSide & 2) {
                    if (o->ceilingHitSide & 1)
                        return;
                }
                raw = o->velX2;
                result = -target;
                result = raw > result;
                speed = raw;
                if (!result)
                    result = speed + step;
                else
                    result = speed - step;
                o->velX2 = result;
                break;
            default:
                speed = (u16)o->velX2;
                drag = common_groundDrag[slot][0];
                if ((u16)(speed + drag) <= drag * 2) {
                    o->velX2 = 0;
                    break;
                }
                if (o->dirFlags & 1) {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed < 0)
                        result = speed + common_groundDrag[o->speedTier][0];
                    else
                        result = speed - common_groundBrake[slot][0];
                } else {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed > 0)
                        result = speed - common_groundDrag[o->speedTier][0];
                    else
                        result = speed + common_groundBrake[slot][0];
                }
                o->velX2 = result;
                break;
            }
        } else {
            switch (o->dirFlags) {
            case 0: case 4:
                if (o->ceilingHitSide & 2) {
                    if (!(o->ceilingHitSide & 1))
                        return;
                }
                o->velX2 += step;
                if (o->velX2 > limit)
                    o->velX2 = limit;
                break;
            case 1: case 5:
                if (o->ceilingHitSide & 2) {
                    if (o->ceilingHitSide & 1)
                        return;
                }
                o->velX2 -= step;
                if (o->velX2 < -limit)
                    o->velX2 = -limit;
                break;
            default:
                speed = (u16)o->velX2;
                drag = common_groundDrag[slot][0];
                if ((u16)(speed + drag) <= drag * 2) {
                    o->velX2 = 0;
                    break;
                }
                if (o->dirFlags & 1) {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed < 0)
                        result = speed + common_groundDrag[o->speedTier][0];
                    else
                        result = speed - common_groundBrake[slot][0];
                } else {
                    result = (u32)speed << 16;
                    speed = result >> 16;
                    if (speed > 0)
                        result = speed - common_groundDrag[o->speedTier][0];
                    else
                        result = speed + common_groundBrake[slot][0];
                }
                o->velX2 = result;
                break;
            }
        }
#endif
    }
}

typedef struct OvlJumpParm {
    s16 unk0;
    s16 unk2;   /* initial y velocity when HUD timer is 13 */
    s16 unk4;   /* initial y velocity when HUD timer is 0..12 */
    s16 pad6[7];
} OvlJumpParm;
extern OvlJumpParm common_gravityAccel[];

extern s16 common_fallSpeedLimit[];

/* Apply movement-group gravity based on jump hold time and clamp vertical speed. */
void common_ApplyGroupJumpGravity(Obj *o) {
    /* Unused local keeps the 16-byte stack frame; bindings match the original register layout. */
    s32 unused;
    register Obj *actor asm("a1") = o;
    s32 rawSpeed = actor->moveSpeed;
    u8 group = actor->speedTier;
    register s32 index asm("v1");
    register s32 speed asm("a3") = rawSpeed;
    register s32 savedIndex asm("a2");
    s32 time;

    do {
        index = g_EquippedPants;
    } while (0);
    if (rawSpeed < 0)
        speed = -speed;
    {
        register s16 base asm("a0") = group << 2;
        index += base;
    }
    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    time = *(u16 *)(g_PlayerWork + 0x20);
    savedIndex = index;
    switch (time) {
    case 0 ... 12:
        actor->velY2 = (u16)actor->velY2 + (u16)common_gravityAccel[index].unk0;
        break;
    default:
        {
            register s32 off0 asm("v0") = savedIndex * 20;
            register s32 delta asm("v1") = (s16)speed >> 7;
            register s32 vel asm("a0") = (u16)actor->velY2;
            s32 grav = *(u16 *)((u8 *)common_gravityAccel + off0);
            vel -= 8;
            vel += grav - delta;
            actor->velY2 = vel;
        }
        break;
    }
    {
        register s32 off asm("a2") = savedIndex * 20;
        if (actor->velY2 > *(s16 *)((u8 *)common_fallSpeedLimit + off))
            actor->velY2 = *(s16 *)((u8 *)common_fallSpeedLimit + off);
        if (actor->velY2 < -*(s16 *)((u8 *)common_fallSpeedLimit + off))
            actor->velY2 = -*(s16 *)((u8 *)common_fallSpeedLimit + off);
    }
}

/* Apply gravity based on jump hold time and clamp vertical speed. */
void common_ApplyJumpGravity(Obj *o) {
    /* Keep the original frame and separate the speed and limit temporaries. */
    s32 unused[4];
    register Obj *actor asm("a1") = o;
    register u8 *h asm("v1");
    register s32 value asm("v1");
    register s32 signedSpeed asm("v0");
    register s32 speed asm("a0");
    register s32 velocity asm("v0");
    register s32 index asm("a3");
    register s32 slot asm("a2");
    register u16 limit asm("a0");

    do {
        h = g_PlayerWork;
    } while (0);
    signedSpeed = actor->moveSpeed;
    speed = signedSpeed;
    value = *(u16 *)(h + 0x20);
    if (signedSpeed < 0)
        speed = -speed;
    index = 0;
    if (value >= 13)
        goto falling;
    if (value >= 0) {
        velocity = (u16)actor->velY2;
        value = (u16)common_gravityAccel[index].unk0;
        velocity += value;
    } else {
    falling:
        value = (s16)speed >> 7;
        velocity = (u16)actor->velY2 - 8;
        speed = (u16)common_gravityAccel[index].unk0 - value;
        velocity += speed;
    }
    do {
        /* Force the signed speed reload before applying the limit. */
        *(volatile s16 *)&actor->velY2 = velocity;
    } while (0);
    slot = index * 2;
    limit = *(u16 *)((u8 *)common_fallSpeedLimit + slot);
    value = actor->velY2;
    if ((s16)limit < value) {
        actor->velY2 = limit;
        limit = *(u16 *)((u8 *)common_fallSpeedLimit + slot);
        value = actor->velY2;
    }
    value = value < -(s16)limit;
    if (value) {
        register s16 lower asm("v0") = -limit;
        actor->velY2 = lower;
    }
}

/* Choose the vertical jump velocity for the current hold time. */
void common_SelectJumpVelByHold(Obj *o) {
    /* Preserve the actor across the narrow base calculation and recompute the wide index for the flag branch. */
    register Obj *actor asm("a2") = o;
    register s32 group asm("a1") = actor->speedTier;
    register s16 base asm("a0") = group << 2;
    register s32 index asm("v1") = g_EquippedPants + base;
    s32 time;

    if (g_PlayerOutfit & 3) {
        register s32 last asm("v0") = group << 2;
        index = last | 3;
    }
    if (g_MouseFormActive)
        index = 8;
    if (g_PsychicFishActive)
        index = 8;
    time = *(u16 *)(g_PlayerWork + 0x20);
    switch (time) {
    case 0 ... 12:
        actor->velY2 = common_gravityAccel[index].unk4;
        break;
    case 13:
        actor->velY2 = common_gravityAccel[index].unk2;
        break;
    }
}
