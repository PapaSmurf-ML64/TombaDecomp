#include "common.h"


extern s16 sp_ViewZ;

/* Use the depth range from -180 through 450. */
s32 x04_SubmitVisible(Obj *obj) {
    s32 scale;
    s32 pad;

    if (!obj->active) {
        return 0;
    }
    obj->inView = 0;
    /* Read the axis as signed and reuse the depth temporary for the scale. */
    if (*(s16 *)&sp_FadeTarget) {
        scale = sp_ViewZ - obj->xRef2->h.i;
    } else {
        scale = obj->xRef2->h.i - sp_ViewZ;
    }
    scale += 180;
    if ((u32)scale > 630) {
        return 0;
    }
    if (*(s16 *)&sp_FadeTarget) {
        scale = sp_ViewZ * 256 / obj->xRef2->h.i;
    } else {
        scale = obj->xRef2->h.i * 256 / sp_ViewZ;
    }
    pad = ((scale * 320 >> 8) - 320) / 2;
    if ((u16)(obj->xRef->h.i - sp_ViewLeft + 64 + pad) > pad * 2 + 448) {
        return 0;
    }
    pad = ((scale * 240 >> 8) - 240) / 2;
    if ((u16)(sp_ViewBottom - obj->y.h.i + 64 + pad) > pad * 2 + 368) {
        return 0;
    }
    obj->inView++;
    switch (obj->dispatchList & 0x7F) {
    case 1:
        ObjList1_Push(obj);
        break;
    case 2:
        ObjList2_Push(obj);
        break;
    case 3:
        ObjList3_Push(obj);
        break;
    case 4:
        ObjList4_Push(obj);
        break;
    case 5:
        ObjList5_Push(obj);
        break;
    case 7:
        ObjList6_Push(obj);
        break;
    case 8:
        ObjList7_Push(obj);
        break;
    }
    return 1;
}

/* Use the depth range from -90 through 540. */
s32 x04_UseDepthRange90540(Obj *obj) {
    s32 scale;
    s32 pad;

    if (!obj->active) {
        return 0;
    }
    obj->inView = 0;
    /* Read the axis as signed and reuse the depth temporary for the scale. */
    if (*(s16 *)&sp_FadeTarget) {
        scale = sp_ViewZ - obj->xRef2->h.i;
    } else {
        scale = obj->xRef2->h.i - sp_ViewZ;
    }
    scale += 90;
    if ((u32)scale > 630) {
        return 0;
    }
    if (*(s16 *)&sp_FadeTarget) {
        scale = sp_ViewZ * 256 / obj->xRef2->h.i;
    } else {
        scale = obj->xRef2->h.i * 256 / sp_ViewZ;
    }
    pad = ((scale * 320 >> 8) - 320) / 2;
    if ((u16)(obj->xRef->h.i - sp_ViewLeft + 64 + pad) > pad * 2 + 448) {
        return 0;
    }
    pad = ((scale * 240 >> 8) - 240) / 2;
    if ((u16)(sp_ViewBottom - obj->y.h.i + 64 + pad) > pad * 2 + 368) {
        return 0;
    }
    obj->inView++;
    switch (obj->dispatchList & 0x7F) {
    case 1:
        ObjList1_Push(obj);
        break;
    case 2:
        ObjList2_Push(obj);
        break;
    case 3:
        ObjList3_Push(obj);
        break;
    case 4:
        ObjList4_Push(obj);
        break;
    case 5:
        ObjList5_Push(obj);
        break;
    case 7:
        ObjList6_Push(obj);
        break;
    case 8:
        ObjList7_Push(obj);
        break;
    }
    return 1;
}

/* Select a contact reaction for an overlapping subtype. */
void x04_SelectContactReactOverlapSubtype(Obj *obj, Obj *other) {
    s32 delta;
    s32 reaction;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->xRef->h.i - other->xRef->h.i) >= 65) {
        return;
    }
    delta = (u16)obj->y.h.i - (u16)other->y.h.i;
    if ((u16)((u16)obj->boxHalfH + (delta + 32)) > obj->boxH + 64) {
        return;
    }
    switch (other->subtype) {
    case 0:
        reaction = 1;
        break;
    case 4:
        reaction = 5;
        break;
    case 8:
        reaction = 6;
        break;
    case 10:
        reaction = 2;
        break;
    default:
        return;
    }
    obj->padA8[0] = reaction;
}

/* Set the contact reaction according to the object mode and hit result. */
void x04_SetContactReactObjMode(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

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
        /* Fall through. */
    case 0:
    case 3:
        if (!(other->active & 2)) {
            other->hitFlag = 8;
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (*(u8 *)0x1F8001A4 == 0 && !(obj->active & 2)) {
#endif
                s32 x, otherX;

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

            x = obj->xRef->h.i;
            otherX = other->xRef->h.i;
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

/* Separate the pair on contact or activate the linked objects when hit from above. */
void x04_PairOnContactActivateLinked(Obj *obj, Obj *other) {
    s16 dx, dy, x, width, side;
    u16 test;
    Obj *parent, *child;

    if (!other->subtype) {
        Contact_PushOutSolidX((u8 *)obj, (u8 *)other);
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) >= 91) {
        return;
    }
    dx = obj->xRef->h.i - other->xRef->h.i;
    x = other->boxHalfW + obj->boxHalfW;
    if ((u16)(dx + x) > other->boxW + obj->boxW) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->boxHalfH + obj->boxHalfH);
    if (test > obj->boxH + other->boxH) {
        return;
    }
    width = x;
    side = dx;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = width = (other->boxW - other->boxHalfW) + (obj->boxW - obj->boxHalfW);
    }
    if ((u16)(width - dx) < 5) {
        obj->xRef->h.i = other->xRef->h.i + x;
        return;
    }
    if (dy <= 0) {
        if (obj->actionId == 2) {
            obj->y.h.i = other->y.h.i - (other->boxHalfH + obj->boxHalfH);
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
            return;
        }
        if (!(obj->active & 2) && other->scriptControl) {
#ifndef VERSION_JP
            if (!sp_ContactBlocked)
#endif
            {
                parent = other->parent;
                child = other->child;
                other->scriptControl = 0;
                other->hitFlag = 1;
                parent->hitFlag = 1;
                child->hitFlag = 1;
                other->active = 2;
                parent->active = 2;
                child->active = 2;
                obj->active = 2;
                obj->state = 2;
                obj->substate = 1;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        } else {
            obj->y.h.i = other->y.h.i - (other->boxHalfH + obj->boxHalfH);
            obj->y.h.frac = 0;
            obj->hitFlag = 1;
            if (!obj->ceilingHitSide) {
                if (side >= 0) {
                    obj->groundAttr = 8;
                    obj->slopeAngle = 2;
                } else {
                    obj->groundAttr = 9;
                    obj->slopeAngle = -2;
                }
            }
        }
    } else {
        obj->y.h.i = other->y.h.i + ((other->boxH - other->boxHalfH) + (obj->boxH - obj->boxHalfH));
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
    }
}

/* Keep the first object's leading edge from passing the second object's near edge. */
void x04_FirstObjsLeadingEdgePassing(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    Contact_SeparateMinAxis(obj, other);
#else
    s16 extent = obj->boxHalfW;
    Fix32 *x = obj->xRef;
    Fix32 *otherX = other->xRef;
    s16 otherExtent = other->boxHalfW;
    s16 position = otherX->h.i;

    if (x->h.i + extent > position - otherExtent) {
        x->h.i = position - otherExtent - extent;
    }
#endif
}

s32 Contact_MapReaction(u8 *, u8 *);

/* Select the sound and effect for a successful contact. */
void x04_SelectSfxEffectSuccessfulContact(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapB((u8 *)obj, (u8 *)other) >= 0) {
        s32 hit = Contact_MapReaction((u8 *)obj, (u8 *)other);

        if (hit != 0) {
            if (hit == 7 && obj->subtype == 0) {
                other->active = 2;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                Sound_PlayGetChannel(7);
                Effect_Spawn(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            } else {
                Sound_PlayGetChannel(5);
                Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
        sp_ScanCount = 0;
    }
}


/* Apply the second object's velocity when the contact check succeeds. */
void x04_ApplySecondObjsVelContact(Obj *obj, Obj *other) {
    if (obj->contactState == 0) {
        other->hitFlag = 0;
        if (Contact_SeparateMinAxis(obj, other) == 1) {
            Fix32 *x = obj->xRef;
            s32 dx = other->velX * 0x100;

            sp_ScanCount = 0;
            x->w += dx;
            obj->y.w += other->velY * 0x100;
        }
    }
}

s32 Contact_TestBoxOverlapB(u8 *, u8 *);
s32 Contact_ApplyResponseA(u8 *, u8 *);

/* Run the hit reaction and clear the scratch counter when the object-pair check succeeds. */
void x04_ContactOverlapBApplyResponse(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapB(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
        sp_ScanCount = 0;
    }
}

/* Run the object-pair handler after clearing the second object flag. */
void x04_RunObjPairHandlerClearing(Obj *obj, Obj *other) {
    other->hitFlag = 0;
    Contact_SeparateMinAxis(obj, other);
}


/* Record a contact with the target's facing-side boundary. */
void x04_RecordContactTargetsFacingSide(Obj *obj, Obj *other) {
    u16 extent = other->boxHalfH;
    u16 distance;
    s32 delta;

    if ((u16)(extent + (*(u16 *)(OBJ_PAD_E4(obj) + 6) - (u16)other->y.h.i)) > (s16)extent) {
        return;
    }
    delta = *(u16 *)(OBJ_PAD_E4(obj) + 4) - (u16)other->xRef->h.i;
    distance = delta;
    if ((s16)delta > 0) {
        if (!(obj->dirFlags & 1)) {
            return;
        }
    } else {
        if (obj->dirFlags & 1) {
            return;
        }
        distance = -delta;
    }
#ifdef VERSION_JP
    if (other->boxHalfW - (s16)distance < 17) {
#else
    if ((u16)(other->boxHalfW - distance) < 17) {
#endif
        obj->contactState = 9;
        if (obj->dirFlags & 1) {
            obj->workB = other->boxHalfW;
        } else {
            obj->workB = -other->boxHalfW;
        }
        obj->workC = 10;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        sp_ContactObj = other;
    }
}

/* Link the hit object and spawn effect 2, or update the contact response by mode. */
void x04_LinkHitObjSpawnEffect(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->actionId) {
    case 1:
        if (hit < 3) {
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
#ifdef VERSION_JP
        if (!(other->active & 2) && !(obj->active & 2)) {
#else
        if (!(other->active & 2) && !sp_ContactBlocked && !(obj->active & 2)) {
#endif
            s32 x, otherX;

            obj->active = 2;
            otherX = other->xRef->h.i;
            x = obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = x < otherX;
            Contact_DecTimer98((u8 *)obj, 1);
        }
        break;
    case 2:
        if (other->active != 3) {
            other->active = 3;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
        }
        break;
    }
}

/* Apply the selected reaction, subtracting two health points for type 6. */
void x04_ApplyReactSubtractingTwoHp(Obj *obj, Obj *other) {
    s32 facing;
    s32 hit;
    s32 dir;
    /* Reuse the comparison constant for both facing reversals. */
    s32 one;

    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        hit = (s16)Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other);
        one = 1;
        if (hit) {
            if (hit == one) {
#ifdef VERSION_JP
                other->active = 3;
                dir = obj->dirFlags & 1;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                other->dirFlags = dir;
                if (obj->type == 6) {
                    other->health -= 2;
                    if (other->health <= 0) {
                        other->health = 0;
                        common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                        other->active = 2;
                        facing = obj->dirFlags & 1;
                        other->state = 2;
                        other->substate = 2;
                        other->substate2 = 0;
                        facing = one - facing;
                        other->dirFlags = facing;
                    }
                }
#else
                if (obj->type == 6) {
                    other->health -= 2;
                    if (other->health <= 0) {
                        other->health = 0;
                        common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                        other->active = 2;
                        facing = obj->dirFlags & 1;
                        other->state = 2;
                        other->substate = 2;
                        other->substate2 = 0;
                        facing = one - facing;
                        other->dirFlags = facing;
                        goto done;
                    }
                }
                other->active = 3;
                dir = obj->dirFlags & 1;
                dir = one - dir;
                other->dirFlags = dir;
                if (other->state != 2) {
                    Effect_SpawnOverlaySpriteChild((u8 *)other);
                }
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
#endif
            } else {
                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->active = 2;
#ifdef VERSION_JP
                {
                    s32 f2 = obj->dirFlags & 1;
                    other->state = 2;
                    other->substate = 2;
                    other->substate2 = 0;
                    f2 = one - f2;
                    other->dirFlags = f2;
                }
#else
                facing = obj->dirFlags & 1;
                other->state = 2;
                other->substate = 2;
                other->substate2 = 0;
                facing = one - facing;
                other->dirFlags = facing;
#endif
            }
        }
    done:
        sp_ScanCount = 0;
    }
}

/* Run the hit reaction on overlap when the second object has variant zero. */
void x04_RunHitReactOnOverlap(u8 *a, u8 *b) {
    if (b[0xC] == 0 && (s16)Contact_TestBoxOverlapB(a, b) != -1) {
        Contact_ApplyResponseA(a, b);
        sp_ScanCount = 0;
    }
}

/* Start the marked reaction on a successful object-pair check. */
void x04_StartMarkedReactOnSuccessful(Obj *obj, Obj *other) {
    if (other->variant == 0) {
        s32 hit = (s16)Contact_ResolveHorizOrTop(obj, other);

        if (hit != 0) {
            s32 state = obj->actionId;

            if (state == 1 && hit == state) {
                other->active = 2;
                other->state = 2;
                other->substate = 1;
                other->substate2 = 0;
                other->hitFlag = 0;
                *(Obj **)OBJ_PAD_E4(obj) = other;
                obj->actionId = 2;
            }
            sp_ScanCount = 0;
        }
    }
}

s32 Contact_SeparateMinAxisStateful(Obj *, Obj *);

/* Move the first object by the second object's velocity on a successful collision check. */
void x04_MoveFirstObjSecondObjs(Obj *obj, Obj *other) {
    if ((s16)Contact_SeparateMinAxisStateful(obj, other)) {
        Fix32 *x = obj->xRef;
        s32 delta = other->velX * 256;
        sp_ScanCount = 0;
        x->w += delta;
        obj->y.w += other->velY * 256;
    }
}

#ifndef VERSION_JP
extern s32 Contact_PushOutMirroredX(u8 *obj, u8 *other);
#endif

/* Clear the scratch counter on a successful object-pair check. */
void x04_ClearScratchCounterOnSuccessful(u8 *obj, u8 *other) {
#ifdef VERSION_JP
    if ((s16)Contact_ResolveShallowSideOrTop((void *)obj, (void *)other)) {
#else
    if ((s16)Contact_PushOutMirroredX(obj, other)) {
#endif
        sp_ScanCount = 0;
    }
}

extern u8 x04_frameHitboxes[][4];

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 x04_AdvanceAnimReportRepeatFlagged(Obj *obj) {
    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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

/* Move on ordinary frames and report completion on either end marker. */
s32 x04_MoveOnOrdinaryFramesReport(Obj *obj) {
    u16 move;
    s16 magnitude;
    /* Keep the signed displacement separate from the packed magnitude. */
    register s16 dx asm("a1");
    s16 dy;

    Frame8 *frame;

    if (--obj->animTimer == 0) {
        frame = obj->anim;
        switch (frame->duration & 0xC000) {
        case 0:
            obj->anim = frame + 1;
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            move = ((Frame8 *)obj->anim)->offset;
            magnitude = move & 255;
            dx = magnitude;
            dy = move >> 8;
            if (obj->dirFlags & 1) {
                dx = -magnitude;
            }
            obj->xRef->h.i += dx;
            obj->y.h.i += dy;
            break;
        case 0x4000:
            obj->anim = frame + 1;
            obj->anim = *(Frame8 **)obj->anim;
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
            move = ((Frame8 *)obj->anim)->offset;
            magnitude = move & 255;
            dx = magnitude;
            dy = move >> 8;
            if (obj->dirFlags & 1) {
                dx = -magnitude;
            }
            obj->xRef->h.i += dx;
            obj->y.h.i += dy;
            break;
        case 0x8000:
            obj->animTimer = frame->duration & 0x3FFF;
            return 1;
        /* Separate cases preserve the duration mask in each branch. */
        case 0xC000:
            obj->animTimer = frame->duration & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Update the ground flag and clamp the signed slope to eight units. */
s32 x04_ProbeGround(Obj *obj) {
    s16 slope, type;
    u16 surface;

    if (obj->hitFlag == 1) {
        obj->rot = 0;
        obj->moveSpeed = 0;
        obj->hitFlag = 0;
        *(s16 *)obj->padAE = -1;
        obj->groundState = 0;
        return 1;
    }
    if (!Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
        return 0;
    }
    obj->hitFlag = 0;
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
    obj->moveSpeed = slope;
    obj->rot = -obj->moveSpeed & 255;
    obj->workA = ((u16)-slope << 2) & 255;
    surface = sp_GroundSurface;
    obj->groundState = 0;
    type = (sp_GroundAttr >> 5) & 15;
    *(u16 *)obj->padAE = surface;
    if (type >= 13) {
        obj->health = 0;
    }
    return 1;
}

/* Check the facing flag and probe at the rotated 16-unit offset. */
s32 x04_CheckFacingFlagProbeRot(Obj *obj) {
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

extern u8 *x04_choiceTables[];

/* Pick a random entry based on distance from the camera. */
s32 x04_RandomByCameraDist(Obj *obj) {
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
    choices = x04_choiceTables[row];
    return choices[Rand() & 15];
}

extern Pair16 g_MoveTableBounceA[];
extern Frame8 *x04_actorAnimsA[];

typedef struct {
    u8 unk0, repeats;
    u16 angle;
    s16 offset;
    u16 unk6, unk8;
    u8 action, step;
    s16 rotation;
    s16 missed;
} X04Jump;

/* Fall and rebound twice, rotating with the facing direction before resuming the saved action. */
void x04_FallReboundTwiceRotFacing(Obj *obj) {
    Obj *effect;
    X04Jump *work = (X04Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->groundState = 2;
        work->rotation = obj->rot;
        work->missed = 0;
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
        x04_CheckFacingFlagProbeRot(obj);
#endif
        obj->velY += 32;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        work->rotation += 8;
        if (work->rotation >= 51) {
            obj->hitFlag = 0;
            obj->substate3++;
            work->rotation = 192;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x04_actorAnimsA[30];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_CheckFacingFlagProbeRot(obj);
#endif
        obj->velY += 32;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        work->rotation += 5;
        if (work->rotation >= 256) {
            work->rotation = 256;
        }
        if (x04_ProbeGround(obj)) {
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
            obj->hitFlag = 0;
            work->rotation = 256;
            obj->moveTable = g_MoveTableBounceA;
            obj->timer = 2;
            obj->substate3++;
            *(u16 *)&obj->actionId = 29;
            obj->anim = x04_actorAnimsA[29];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            work->rotation = 0;
            obj->velY = -768;
            obj->groundState = 1;
            obj->substate3++;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x04_actorAnimsA[30];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_CheckFacingFlagProbeRot(obj);
#endif
        obj->velY += 64;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x04_ProbeGround(obj)) {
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
                obj->timer = 2;
                obj->substate3++;
                *(u16 *)&obj->actionId = 29;
                obj->anim = x04_actorAnimsA[29];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            work->rotation = 0;
            obj->groundState = 1;
            obj->velY = -512;
            obj->hitFlag = 0;
            obj->substate3++;
            *(u16 *)&obj->actionId = 30;
            obj->anim = x04_actorAnimsA[30];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_CheckFacingFlagProbeRot(obj);
#endif
        obj->velY += 64;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (!obj->timer) {
            work->rotation += 2;
            if (work->rotation >= 22) {
                work->rotation = 224;
                obj->timer = 1;
                *(u16 *)&obj->actionId = 31;
                obj->anim = x04_actorAnimsA[31];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                    obj->boxHalfW = *box++;
                    obj->boxW = *box++;
                    obj->boxHalfH = *box++;
                    obj->boxH = *box;
                    obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                }
            }
        } else {
            work->rotation += 4;
            if (work->rotation >= 256) {
                work->rotation = 256;
            }
        }
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x04_ProbeGround(obj)) {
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
                obj->hitFlag = 0;
                work->rotation = 0;
                obj->timer = 20;
                obj->substate3++;
                *(u16 *)&obj->actionId = 23;
                obj->anim = x04_actorAnimsA[23];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate2 = work->action;
            obj->substate3 = work->step;
            obj->onFlaggedCell = 0;
        }
        break;
    }
    if (obj->dirFlags) {
        obj->rot = (u8)work->rotation;
    } else {
        obj->rot = -work->rotation & 255;
    }
}

/* Jump, spawn a landing effect on unflagged surfaces and restore the saved action. */
void x04_JumpSpawnLandingEffectOn(Obj *obj) {
    Obj *effect;
    X04Jump *work = (X04Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->substate3++;
        /* Fall through. */
    case 1:
        work->rotation = obj->rot;
        work->missed = 0;
        obj->moveTable = g_MoveTableBounceA;
        obj->velY = -640;
        obj->groundState = 1;
        obj->hitFlag = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 22;
        obj->anim = x04_actorAnimsA[22];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_CheckFacingFlagProbeRot(obj);
#endif
        x04_AdvanceAnimReportRepeatFlagged(obj);
        obj->velY += 32;
        obj->y.w += obj->velY * 256;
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
            x04_CheckFacingFlagProbeRot(obj);
#endif
        }
        x04_AdvanceAnimReportRepeatFlagged(obj);
        obj->velY += 32;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        if (x04_ProbeGround(obj)) {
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
        *(u16 *)&obj->actionId = 23;
        obj->anim = x04_actorAnimsA[23];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 5:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate2 = work->action;
            obj->substate3 = work->step;
            obj->onFlaggedCell = 0;
        }
        break;
    }
}

/* Recoil, rebound while moving backward and play the recovery sequence on landing. */
void x04_RecoilReboundMoveBackwardPlay(Obj *obj) {
    X04Jump *work = (X04Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        Sound_PlayGetChannel(7);
        obj->timer = 4;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->substate3++;
        *(u16 *)&obj->actionId = 32;
        obj->anim = x04_actorAnimsA[32];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        obj->groundState = 1;
        /* Fall through. */
    case 1:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        {
            X04Jump *step = (X04Jump *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->substate3++;
        }
        break;
    case 2:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        {
            X04Jump *step = (X04Jump *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (x04_ProbeGround(obj)) {
            if (!obj->moveTable) {
                obj->rot = work->angle;
                obj->substate3 = 4;
#ifdef VERSION_JP
                obj->timer = 60;
#else
                obj->timer = 30;
#endif
                *(u16 *)&obj->actionId = 34;
                obj->anim = x04_actorAnimsA[34];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                work->repeats = 1;
                *(u16 *)&obj->actionId = 33;
                obj->anim = x04_actorAnimsA[33];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            X04Jump *step = (X04Jump *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->velY += 48;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x04_ProbeGround(obj)) {
                if (!obj->moveTable) {
                    obj->rot = work->angle;
                    obj->substate3 = 4;
#ifdef VERSION_JP
                    obj->timer = 60;
#else
                    obj->timer = 30;
#endif
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x04_actorAnimsA[34];
                    {
                        u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *box++;
                        obj->boxW = *box++;
                        obj->boxHalfH = *box++;
                        obj->boxH = *box;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
                } else if (work->repeats--) {
                    obj->velY -= 128;
                    /* Negate after narrowing the reduced speed to a halfword. */
                    obj->velY = ~obj->velY + 1;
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
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x04_actorAnimsA[34];
                    {
                        u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            *(u16 *)&obj->actionId = 42;
            obj->anim = x04_actorAnimsA[42];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 5:
        if (x04_AdvanceAnimReportRepeatFlagged(obj)) {
#ifdef VERSION_JP
            obj->active = 1;
#endif
            obj->timer = 60;
            obj->substate3++;
            *(u16 *)&obj->actionId = 43;
            obj->anim = x04_actorAnimsA[43];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 6:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate3++;
            *(u16 *)&obj->actionId = 44;
            obj->anim = x04_actorAnimsA[44];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 7:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->hitFlag = 0;
            obj->substate2 = 0;
            obj->substate3 = 6;
            obj->onFlaggedCell = 0;
            obj->groundState = 0;
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    }
}

/* Move along the facing direction, increasing speed before braking and turning back. */
void x04_MoveFacingDirIncreasingSpeed(Obj *obj) {
    s32 passed;
    X04Jump *work = (X04Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        work->missed = 0;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->timer = 40;
        *(u16 *)&obj->actionId = 9;
        obj->anim = x04_actorAnimsA[9];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        x04_ProbeGround(obj);
        break;
    case 1:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->onFlaggedCell = 1;
            obj->velX = 640;
            obj->moveTable = g_MoveTableBounceE;
            obj->hitFlag = 0;
            obj->substate3++;
            *(u16 *)&obj->actionId = 17;
            obj->anim = x04_actorAnimsA[17];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        } else {
            obj->y.h.i += 2;
            x04_ProbeGround(obj);
        }
        break;
    case 2:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        if (!x04_ProbeGround(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (x04_CheckFacingFlagProbeRot(obj)) {
            obj->substate2 = 4;
            obj->substate3 = 0;
            break;
        }
        if (obj->dirFlags) {
            if (obj->xRef->h.i < sp_CameraX - 48) {
                passed = 1;
                goto checkTurn;
            }
        } else {
            if (obj->xRef->h.i > sp_CameraX + 48) {
                passed = 1;
                goto checkTurn;
            }
        }
        passed = 0;
    checkTurn:
        if (passed) {
            obj->substate3 = 3;
            work->missed = 0;
        }
        obj->velX += 16;
        if (obj->velX > 768) {
            obj->velX = 768;
        }
        break;
    case 3:
        obj->velX = 512;
        obj->onFlaggedCell = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 18;
        obj->anim = x04_actorAnimsA[18];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* Fall through. */
    case 4:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (obj->dirFlags) {
            obj->xRef->w -= obj->velX * 256;
        } else {
            obj->xRef->w += obj->velX * 256;
        }
        x04_CheckFacingFlagProbeRot(obj);
        if (!x04_ProbeGround(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        obj->velX -= 16;
        if (obj->velX < 0) {
            obj->timer = 40;
            obj->substate3++;
            *(u16 *)&obj->actionId = 19;
            obj->anim = x04_actorAnimsA[19];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->timer = 90;
            obj->substate3++;
            *(u16 *)&obj->actionId = 39;
            obj->anim = x04_actorAnimsA[39];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 6:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate3 = 6;
            obj->substate2 = 0;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    }
}

extern u8 x04_randChanceTableA[];

/* Alternate short forward and reverse steps while in range, then choose the next action. */
void x04_AltShortForwardRevSteps(Obj *obj) {
    s32 inRange;
    X04Jump *work = (X04Jump *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->wallFlags = 0;
        obj->groundState = 0;
        work->missed = 0;
        work->repeats = 0;
        obj->timer = 60;
        obj->substate3++;
        Obj_SetFacingByX(obj);
        obj->moveTable = g_MoveTableBounceB;
        *(u16 *)&obj->actionId = 15;
        obj->anim = x04_actorAnimsA[15];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* Fall through. */
    case 1:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
                inRange = 0;
            } else if ((u16)(obj->y.h.i - sp_CameraY + 70) > 110) {
                inRange = 0;
            } else {
                inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            }
            if (inRange) {
                obj->timer = 8;
                obj->substate3++;
                *(u16 *)&obj->actionId = 16;
                obj->anim = x04_actorAnimsA[16];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_ProbeGround(obj);
        break;
    case 2:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveByFacingTable(obj);
        if (!x04_ProbeGround(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (--obj->timer == -1 || x04_CheckFacingFlagProbeRot(obj)) {
            obj->timer = 60;
            obj->substate3++;
            *(u16 *)&obj->actionId = 15;
            obj->anim = x04_actorAnimsA[15];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 3:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
                inRange = 0;
            } else if ((u16)(obj->y.h.i - sp_CameraY + 70) > 110) {
                inRange = 0;
            } else {
                inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
            }
            if (inRange) {
                obj->substate3++;
                work->missed = 0;
                obj->timer = 8;
                *(u16 *)&obj->actionId = 16;
                obj->anim = x04_actorAnimsA[16];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_ProbeGround(obj);
        break;
    case 4:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveByTable(obj, 1 - obj->dirFlags);
        if (!x04_ProbeGround(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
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
        if (Coll_ClassifySideContact(obj, obj->xRef->h.i + work->offset, obj->y.h.i)) {
            obj->timer = 0;
        }
        if (--obj->timer == -1) {
            obj->substate3++;
            Obj_SetFacingByX(obj);
            obj->timer = 60;
            *(u16 *)&obj->actionId = 15;
            obj->anim = x04_actorAnimsA[15];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
            inRange = 0;
        } else if ((u16)(obj->y.h.i - sp_CameraY + 70) > 110) {
            inRange = 0;
        } else {
            inRange = (u16)(obj->xRef->h.i - sp_CameraX + 128) <= 256;
        }
        if (inRange) {
            if (--obj->timer == -1) {
                obj->substate3++;
            }
        } else {
            obj->substate2 = 0;
            obj->substate3 = 0;
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 6:
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        if (work->repeats == 2 || !x04_randChanceTableA[Rand() & 15]) {
            obj->substate2 = 3;
            obj->substate3 = 0;
        } else {
            obj->substate3 = 2;
            work->repeats++;
            obj->timer = 8;
            *(u16 *)&obj->actionId = 16;
            obj->anim = x04_actorAnimsA[16];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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

extern u8 x04_randChanceTableB[], x04_randAnimChoices[];

/* Cycle idle animations and choose an action by proximity or a failed ground probe. */
void x04_CycleIdleAnimsChooseAction(Obj *obj) {
    u16 anim;
    s32 done;
    s16 cue;

    /* Keep the work pointer in s2 across calls so the frame result uses s1. */
    register X04Jump *work asm("s2") = (X04Jump *)&obj->animSelect;
    u8 action;

    switch (obj->substate3) {
    case 12:
        obj->dirFlags = 1 - obj->dirFlags;
        obj->substate3 = 0;
        /* Fall through. */
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        work->repeats = 0;
        obj->substate3++;
        /* Fall through. */
    case 1:
        work->missed = 0;
        obj->hitFlag = 0;
        obj->wallFlags = 0;
        obj->timer = 56;
        obj->substate3++;
        if (x04_randChanceTableB[Rand() & 15]) {
            obj->timer = 96;
        }
        *(u16 *)&obj->actionId = 7;
        obj->anim = x04_actorAnimsA[7];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_MoveOnOrdinaryFramesReport(obj);
        obj->y.h.i += 4;
        if (!x04_ProbeGround(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->substate2 = 7;
            obj->substate3 = 0;
            break;
        }
        if (x04_CheckFacingFlagProbeRot(obj)) {
            obj->substate3 = 8;
            break;
        }
        action = x04_RandomByCameraDist(obj);
        if (action != 255) {
            obj->substate2 = action;
            obj->substate3 = 0;
        }
        break;
    case 3:
        if (work->repeats == 3) {
            obj->substate3 = 6;
            break;
        }
        work->repeats++;
        obj->substate3++;
        work->unk0 = 0;
        anim = x04_randAnimChoices[Rand() & 15];
        *(u16 *)&obj->actionId = anim;
        obj->anim = x04_actorAnimsA[anim];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        Obj_MoveYByFacingTable(obj);
        x04_ProbeGround(obj);
        if (obj->animTimer == 1) {
            done = x04_AdvanceAnimReportRepeatFlagged(obj);
            cue = ((Frame8 *)obj->anim)->offset;
            if (cue) {
                Sound_Play(cue >> 8, cue & 255);
            }
        } else {
            done = x04_AdvanceAnimReportRepeatFlagged(obj);
        }
        if (done) {
            if (!work->unk0) {
                action = x04_RandomByCameraDist(obj);
                if (action != 255) {
                    obj->substate2 = action;
                    obj->substate3 = 0;
                } else {
                    obj->substate3 = 1;
                }
            } else {
                *(s16 *)&obj->actionId = 3;
                obj->substate3++;
                if (work->unk0 == 1) {
                    *(s16 *)&obj->actionId = 5;
                }
                obj->anim = x04_actorAnimsA[*(s16 *)&obj->actionId];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        Obj_MoveYByFacingTable(obj);
        x04_ProbeGround(obj);
        if (obj->animTimer == 1) {
            done = x04_AdvanceAnimReportRepeatFlagged(obj);
            cue = ((Frame8 *)obj->anim)->offset;
            if (cue) {
                Sound_Play(cue >> 8, cue & 255);
            }
        } else {
            done = x04_AdvanceAnimReportRepeatFlagged(obj);
        }
        if (done) {
            action = x04_RandomByCameraDist(obj);
            if (action != 255) {
                obj->substate2 = action;
                obj->substate3 = 0;
            } else {
                obj->substate3 = 1;
            }
        }
        break;
    case 6:
        obj->timer = 90;
#ifdef VERSION_JP
        obj->wallFlags = 0;
        obj->groundState = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 10;
        obj->anim = x04_actorAnimsA[10];
#else
        *(s16 *)&obj->actionId = 10;
        obj->moveTable = g_MoveTableBounceB;
        obj->wallFlags = 0;
        obj->groundState = 0;
        obj->substate3++;
        obj->anim = x04_actorAnimsA[*(s16 *)&obj->actionId];
#endif
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            action = x04_RandomByCameraDist(obj);
            if (action == 255) {
                break;
            }
            obj->substate2 = action;
        }
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        x04_ProbeGround(obj);
        break;
    case 8:
        obj->substate3++;
        *(u16 *)&obj->actionId = 6;
        obj->anim = x04_actorAnimsA[6];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 9:
        if (obj->animTimer == 1) {
            done = x04_AdvanceAnimReportRepeatFlagged(obj);
            cue = ((Frame8 *)obj->anim)->offset;
            if (cue) {
                Sound_Play(cue >> 8, cue & 255);
            }
        } else {
            done = x04_AdvanceAnimReportRepeatFlagged(obj);
        }
        if (done) {
            obj->substate3++;
        }
        Obj_MoveYByFacingTable(obj);
        x04_ProbeGround(obj);
        break;
    case 10:
        obj->timer = 60;
        obj->wallFlags = 0;
        obj->substate3++;
        *(u16 *)&obj->actionId = 10;
        obj->anim = x04_actorAnimsA[10];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            action = x04_RandomByCameraDist(obj);
            if (action == 255) {
                break;
            }
            obj->substate2 = action;
            obj->substate3 = 0;
        }
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        x04_ProbeGround(obj);
        break;
    }
}

/* Start the spinning animation and increase vertical speed up to the fall limit. */
void x04_StartSpinningAnimIncreaseVert(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->active = 2;
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->substate2++;
        *(u16 *)&obj->actionId = 38;
        obj->anim = x04_actorAnimsA[38];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        Obj_MoveXByTable(obj, (u16)(1 - obj->dirFlags));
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

/* Apply gravity, cycle the reaction frames and offset an effect according to facing. */
void x04_ApplyGravityCycleReactFrames(Obj *obj) {
    s16 slope, type;
    u16 surface;
    Obj *effect;
    s32 offset;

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
        /* Fall through. */
    case 1:
        obj->velY += 64;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        if (x04_ProbeGround(obj)) {
            obj->velY = 0;
        }
        break;
    case 2:
        g_PlayerSubstate2 = 2;
        obj->timer = 4;
        obj->substate2++;
        *(u16 *)&obj->actionId = 35;
        obj->anim = x04_actorAnimsA[35];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x04_ProbeGround(obj);
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->timer = 8;
            obj->substate2++;
            *(u16 *)&obj->actionId = 36;
            obj->anim = x04_actorAnimsA[36];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                offset = obj->dirFlags & 1 ? 16 : -16;
                effect->x.h.i = obj->x.h.i + offset;
                effect->y.h.i = obj->y.h.i;
                effect->z.h.i = obj->z.h.i;
                effect->dirFlags = obj->dirFlags & 1;
            }
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x04_ProbeGround(obj);
        break;
    case 4:
        if (--obj->timer == -1) {
            *(u16 *)&obj->actionId = 37;
            obj->anim = x04_actorAnimsA[37];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        x04_ProbeGround(obj);
        break;
    case 5:
        Obj_MoveXByFacingTable(obj);
        obj->y.h.i += 3;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        if (x04_ProbeGround(obj)) {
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
            obj->moveSpeed = slope;
            obj->rot = -obj->moveSpeed & 255;
            obj->workA = ((u16)-slope << 2) & 255;
            surface = sp_GroundSurface;
            obj->groundState = 0;
            type = (sp_GroundAttr >> 5) & 15;
            *(u16 *)obj->padAE = surface;
            if (type >= 13) {
                obj->health = 0;
            }
        }
        if (--obj->timer == -1) {
            g_PlayerActionId = 3;
            *(u16 *)&obj->actionId = 35;
            obj->anim = x04_actorAnimsA[35];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
        *(u16 *)&obj->actionId = 35;
        obj->anim = x04_actorAnimsA[35];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        Obj_MoveYByFacingTable(obj);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 8, 0);
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 8, 1);
        x04_ProbeGround(obj);
        break;
    case 7:
        *(u16 *)&obj->actionId = 38;
        obj->anim = x04_actorAnimsA[38];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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

/* Apply a spinning recoil, wait on the ground and return the actor to its active state. */
void x04_ApplySpinningRecoilWaitOn(Obj *obj) {
    X04Jump *work = (X04Jump *)&obj->animSelect;

    switch (obj->substate2) {
    case 0:
        Sound_PlayGetChannel(15);
        obj->velY = -1024;
        obj->moveTable = g_MoveTableBounceC;
        obj->groundState = 1;
        obj->hitFlag = 0;
        obj->rot = 0;
        obj->dirFlags = 1 - obj->limitY;
        obj->substate2++;
        *(u16 *)&obj->actionId = 41;
        obj->anim = x04_actorAnimsA[41];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        /* Fall through. */
    case 1:
        {
            X04Jump *step = (X04Jump *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            obj->hitFlag = 0;
            obj->substate2++;
        }
        break;
    case 2:
        {
            X04Jump *step = (X04Jump *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->velY += 64;
        obj->y.w += obj->velY * 256;
        if (x04_ProbeGround(obj)) {
            if (!obj->moveTable) {
                obj->rot = work->angle;
                obj->substate2 = 4;
                obj->timer = 360;
                *(u16 *)&obj->actionId = 34;
                obj->anim = x04_actorAnimsA[34];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
                work->repeats = 1;
                obj->hitFlag = 0;
                *(u16 *)&obj->actionId = 33;
                obj->anim = x04_actorAnimsA[33];
                {
                    u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            X04Jump *step = (X04Jump *)&obj->animSelect;

            if (obj->moveTable) {
                Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            }
            if ((obj->wallFlags & 2) && obj->dirFlags != (obj->wallFlags & 1)) {
                obj->moveTable = 0;
            }
            if (obj->dirFlags == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->dirFlags))) {
                obj->moveTable = 0;
            }
        }
        obj->velY += 48;
        obj->y.w += obj->velY * 256;
        if (obj->velY > 0) {
            obj->groundState = 2;
            if (x04_ProbeGround(obj)) {
                if (!obj->moveTable) {
                    obj->rot = work->angle;
                    obj->substate2 = 4;
                    obj->timer = 360;
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x04_actorAnimsA[34];
                    {
                        u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                        obj->boxHalfW = *box++;
                        obj->boxW = *box++;
                        obj->boxHalfH = *box++;
                        obj->boxH = *box;
                        obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
                    }
#ifndef VERSION_JP
                    Effect_SpawnOverlaySpriteChild((u8 *)obj);
#endif
                } else if (work->repeats--) {
                    obj->velY -= 128;
                    /* Negate after narrowing the reduced speed to a halfword. */
                    obj->velY = ~obj->velY + 1;
                    if (obj->velY < 0) {
                        obj->groundState = 1;
                    }
                    obj->moveTable = g_MoveTableBounceA;
                } else {
                    obj->rot = work->angle;
                    obj->timer = 360;
                    obj->substate2++;
                    *(u16 *)&obj->actionId = 34;
                    obj->anim = x04_actorAnimsA[34];
                    {
                        u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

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
            *(u16 *)&obj->actionId = 42;
            obj->anim = x04_actorAnimsA[42];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 5:
        if (x04_AdvanceAnimReportRepeatFlagged(obj)) {
#ifdef VERSION_JP
            obj->active = 1;
#endif
            obj->timer = 120;
            obj->substate2++;
            *(u16 *)&obj->actionId = 43;
            obj->anim = x04_actorAnimsA[43];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 6:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->timer = 60;
            obj->substate2++;
            *(u16 *)&obj->actionId = 44;
            obj->anim = x04_actorAnimsA[44];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        x04_ProbeGround(obj);
        break;
    case 7:
        x04_AdvanceAnimReportRepeatFlagged(obj);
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
        x04_ProbeGround(obj);
        break;
    }
}

extern u8 x04_variantActionIds[];

/* Select the variant's animation, then update motion until the object lands. */
void x04_SelectVariantsAnimUpdateMotion(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        *(u16 *)&obj->actionId = x04_variantActionIds[obj->variant];
        obj->anim = x04_actorAnimsA[*(u16 *)&obj->actionId];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (x04_ProbeGround(obj)) {
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        break;
    }
}

/* Wait in range, run the timed animation, then finish the sequence. */
void x04_WaitInRangeRunTimed(Obj *obj) {
    typedef struct { u16 unk0, angle; } Rotation;
    Rotation *work = (Rotation *)&obj->animSelect;
    u16 dx, dz;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        *(u16 *)&obj->actionId = 45;
        obj->anim = x04_actorAnimsA[45];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (x04_ProbeGround(obj)) {
            obj->rot = work->angle;
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        dx = obj->xRef->h.i - *(u16 *)0x1F80016A + 160;
        dz = obj->xRef2->h.i - *(u16 *)0x1F800172 + 45;
        if (dx > 320) {
            obj->timer = 0;
        } else if (obj->timer++ >= 60 && dz < 90) {
            obj->substate2++;
        }
        break;
    case 3:
        obj->timer = 180;
        obj->substate2++;
        *(u16 *)&obj->actionId = 48;
        obj->anim = x04_actorAnimsA[48];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 4:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        if (--obj->timer == -1) {
            obj->substate2++;
            *(u16 *)&obj->actionId = 66;
            obj->anim = x04_actorAnimsA[66];
            {
                u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

                obj->boxHalfW = *box++;
                obj->boxW = *box++;
                obj->boxHalfH = *box++;
                obj->boxH = *box;
                obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
            }
        }
        break;
    case 5:
        if (x04_AdvanceAnimReportRepeatFlagged(obj)) {
            obj->substate2 = 0;
            obj->substate++;
        }
        break;
    }
}

/* Wait in range after landing, then switch to mode 1 after a short delay. */
void x04_WaitInRangeLandingSwitch(Obj *obj) {
    u16 dx, dz;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceB;
        obj->hitFlag = 0;
        obj->substate2++;
        *(u16 *)&obj->actionId = 15;
        obj->anim = x04_actorAnimsA[15];
        {
            u8 *box = x04_frameHitboxes[((Frame8 *)obj->anim)->hitbox];

            obj->boxHalfW = *box++;
            obj->boxW = *box++;
            obj->boxHalfH = *box++;
            obj->boxH = *box;
            obj->animTimer = ((Frame8 *)obj->anim)->duration & 0x3FFF;
        }
        break;
    case 1:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        Obj_MoveYByFacingTable(obj);
        if (x04_ProbeGround(obj)) {
            obj->timer = 0;
            obj->substate2++;
        }
        break;
    case 2:
        x04_AdvanceAnimReportRepeatFlagged(obj);
        dx = obj->xRef->h.i - *(u16 *)0x1F80016A + 96;
        dz = obj->xRef2->h.i - *(u16 *)0x1F800172 + 45;
        if (dz > 90 || dx > 192) {
            obj->timer = 0;
        } else if (obj->timer++ >= 70) {
            obj->timer = 10;
            obj->substate2++;
        }
        break;
    case 3:
        x04_AdvanceAnimReportRepeatFlagged(obj);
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

extern void (*x04_subtypeHandlers[])(Obj *);

/* Initialize the actor, dispatch visible actions and handle hit reactions and removal. */
void x04_InitActorDispatchVisActions(Obj *obj) {
    u8 *work = (u8 *)&obj->animSelect;
    s32 dx, model;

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
            model = sp_CommonSpriteModel;
            obj->tpage = 1;
            obj->drawMode = 2;
            obj->renderFlags = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->depth = -9;
            obj->model = model;
            work[1] = 0;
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
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        if (!obj->contactState) {
            switch (obj->substate) {
            case 0:
                if (Obj_DispatchIfVisible(obj)) {
                    x04_subtypeHandlers[obj->subtype](obj);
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
                        x04_CycleIdleAnimsChooseAction(obj);
                        break;
                    case 1:
                    case 2:
                        x04_AltShortForwardRevSteps(obj);
                        break;
                    case 3:
                        x04_MoveFacingDirIncreasingSpeed(obj);
                        break;
                    case 4:
                        x04_RecoilReboundMoveBackwardPlay(obj);
                        break;
                    case 5:
                    case 6:
                        x04_JumpSpawnLandingEffectOn(obj);
                        break;
                    case 7:
                        x04_FallReboundTwiceRotFacing(obj);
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
                dx = Rand() & 3;
                obj->xRef->h.i = (s16)(obj->lastAnimIndex - 2) + dx;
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
            x04_ApplySpinningRecoilWaitOn(obj);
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
            x04_ApplyGravityCycleReactFrames(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            x04_StartSpinningAnimIncreaseVert(obj);
            if (!Obj_DispatchIfVisible(obj)) {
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

extern Frame8 *x04_subtypeAnims[];
extern s16 x04_subtypeBounds[][4];
s32 x04_GetProgressBit(s32);
void x04_UpdateSubtypeZeroObjPropagate(Obj *);
void x04_UpdateObjPropagateSubstateTwo(Obj *);
void x04_UpdateSubtypeZeroObjPropagate2(Obj *);
void x04_RunUpdateOnObjChild(Obj *);

/* Set up each linked part and choose a motion from player proximity and contact. */
void x04_SetUpLinkedPartChoose(Obj *obj) {
    s32 canBounce;
    s16 bounceY;
    s16 *bounds;
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (!(g_EvilPigsDefeated & 8) && g_Area < 4) {
            if (!x04_GetProgressBit(obj->variant)) {
                break;
            }
            obj->substate = 4;
            obj->substate2 = 0;
            obj->state++;
        } else {
            obj->state = state + 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        obj->tpage = 8;
        if (obj->variant == 1) {
            obj->health = obj->brightness;
        }
        obj->dirFlags = 1;
        obj->renderFlags = 0;
        obj->drawMode = 2;
        obj->anim = x04_subtypeAnims[obj->subtype];
        bounds = x04_subtypeBounds[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        obj->boxHalfW = *bounds++;
        obj->boxW = *bounds++;
        obj->boxHalfH = *bounds++;
        obj->boxH = *bounds;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->brightness = 0;
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->limitY = 2;
            break;
        case 1:
            obj->limitY = -2;
            break;
        case 2:
            obj->limitY = -1;
            obj->active = 2;
            break;
        }
        obj->depth = obj->limitY;
        break;
    case 1:
        if (g_Area < 4) {
            x04_UseDepthRange90540(obj);
        } else {
            Obj_DispatchIfVisible(obj);
        }
        if (!obj->substate) {
            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
                canBounce = 0;
            } else {
                bounceY = sp_CameraY - obj->y.h.i;
                if (bounceY >= -31 || (u16)(bounceY + 172) >= 173) {
                    canBounce = 0;
                } else {
                    canBounce = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
                }
            }
            if (canBounce) {
                if (g_Player.active == 1) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            } else if (obj->onFlaggedCell) {
                obj->substate = 2;
                obj->substate2 = 0;
            }
        }
        switch (obj->substate) {
        case 0:
            x04_UpdateSubtypeZeroObjPropagate(obj);
            if (obj->variant == 7 && !obj->subtype) {
                obj->inView = 0;
            }
            break;
        case 1:
            x04_UpdateObjPropagateSubstateTwo(obj);
            break;
        case 2:
            x04_UpdateSubtypeZeroObjPropagate2(obj);
            if (obj->variant == 7 && !obj->subtype) {
                obj->inView = 0;
            }
            break;
        case 3:
            x04_RunUpdateOnObjChild(obj);
            break;
        case 4:
            if (obj->variant == 7 && !obj->subtype) {
                obj->inView = 0;
            }
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                obj->timer = 32;
                if (obj->variant == 7) {
                    obj->y.h.i += 28;
                } else {
                    obj->y.h.i += 48;
                }
                break;
            case 1:
                if (--obj->timer == -1) {
                    obj->substate2++;
                    if (obj->variant == 7) {
                        obj->timer = 56;
                    } else {
                        obj->timer = 96;
                    }
                }
                break;
            case 2:
                obj->y.w -= 32768;
                if (--obj->timer == -1) {
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        }
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

void x04_SwingParentBackForthSlowing(Obj *);
void x04_CopyParentsLowRotByte(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x04_UpdateSubtypeZeroObjPropagate(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;
        x04_SwingParentBackForthSlowing(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x04_CopyParentsLowRotByte(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Swing the parent back and forth, slowing at the extremes and speeding up on return. */
void x04_SwingParentBackForthSlowing(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX = 128;
        obj->velX2 = 4;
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
        if (obj->velX >= 128) {
            obj->velX = 128;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
        }
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void x04_CopyParentsLowRotByte(Obj *obj) {
    obj->rot = *(u8 *)&obj->parent->rot;
}

void x04_BounceLinkedParentAdjustingFour(Obj *);
void x04_FollowParentHeightChangeFirst(Obj *);
void x04_TurnSecondPartInOpp(Obj *);

/* Update the object and propagate its substate to the two distinct child parts. */
void x04_UpdateObjPropagateSubstateTwo(Obj *obj) {
    if (obj->subtype == 0) {
        Obj *part;

        x04_BounceLinkedParentAdjustingFour(obj);
        part = obj->child;
        x04_FollowParentHeightChangeFirst(part);
        part->substate2 = obj->substate2;
        part = part->child;
        x04_TurnSecondPartInOpp(part);
        part->substate2 = obj->substate2;
    }
}

typedef struct {
    s16 x, y, z, pad;
} X04Corner;

/* Bounce the linked parent, adjusting its four corners and disabling contact on landing. */
void x04_BounceLinkedParentAdjustingFour(Obj *obj) {
    s32 canBounce;
    s16 bounceY;
    X04Corner *a = (X04Corner *)&obj->animSelect;
    X04Corner *b = (X04Corner *)obj->padBC;
    X04Corner *c = (X04Corner *)&obj->clut2;
    X04Corner *d = (X04Corner *)&obj->auxParamB;
    Obj *part;

    switch (obj->substate2) {
    case 0:
        obj->hitFlag = 0;
        obj->velY = -2048;
        obj->rot = 0;
        obj->velY2 = 128;
        obj->timer = 0;
        obj->timer2 = 0;
        if (sp_FadeTarget & 1) {
            a->z = -4;
            a->y = 0;
            a->x = 0;
            b->z = 4;
            b->y = 0;
            b->x = 0;
            c->z = -4;
            c->y = 32;
            c->x = 0;
            d->z = 4;
            d->y = 32;
            d->x = 0;
        } else {
            a->x = -4;
            a->y = 0;
            a->z = 0;
            b->x = 4;
            b->y = 0;
            b->z = 0;
            c->x = -4;
            c->y = 32;
            c->z = 0;
            d->x = 4;
            d->y = 32;
            d->z = 0;
        }
        obj->drawMode = 4;
        obj->substate2++;
        break;
    case 1:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            if (g_Area < 4) {
                Sound_PlayGetChannel(0xF8);
            } else {
                Sound_PlayGetChannel(0xFA);
            }
            break;
        }
        obj->y.w += obj->velY * 256;
        obj->velY += obj->velY2;
        c->y -= obj->velY >> 9;
        d->y -= obj->velY >> 9;
        if (obj->velY >= 0) {
            obj->substate2 = 2;
            obj->timer = 0;
            obj->timer2 = 0;
            obj->velY = 0;
            obj->velY2 = 48;
            obj->anim = x04_subtypeAnims[3];
        }
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 6) & 255;
            if (++obj->timer2 >= 4) {
                obj->dirFlags = 3;
            }
            break;
        case 3:
            obj->rot = (obj->rot - 6) & 255;
            if (--obj->timer2 < -3) {
                obj->dirFlags = 1;
            }
            break;
        }
        break;
    case 2:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            if (g_Area < 4) {
                Sound_PlayGetChannel(0xF8);
            } else {
                Sound_PlayGetChannel(0xFA);
            }
            break;
        }
        obj->y.w += obj->velY * 256;
        obj->velY += obj->velY2;
        c->y -= obj->velY >> 10;
        d->y -= obj->velY >> 10;
        if (obj->velY >= 512) {
            obj->anim = x04_subtypeAnims[obj->subtype];
        }
        if (obj->originY - obj->y.h.i < 25) {
            obj->substate2 = 3;
        }
        break;
    case 3:
        if (obj->hitFlag == 1) {
            obj->substate = 3;
            obj->substate2 = 0;
            if (g_Area < 4) {
                Sound_PlayGetChannel(0xF8);
            } else {
                Sound_PlayGetChannel(0xFA);
            }
            break;
        }
        obj->y.w += obj->velY * 256;
        obj->velY += obj->velY2;
        if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
            canBounce = 0;
        } else {
            bounceY = sp_CameraY - obj->y.h.i;
            if (bounceY >= -31 || (u16)(bounceY + 172) >= 173) {
                canBounce = 0;
            } else {
                canBounce = (u16)(obj->xRef->h.i - sp_CameraX + 16) <= 32;
            }
        }
        if (canBounce) {
            obj->velY = -1792;
            obj->substate2 = 1;
            obj->velY2 = 128;
            if (sp_FadeTarget & 1) {
                a->z = -4;
                a->y = 0;
                a->x = 0;
                b->z = 4;
                b->y = 0;
                b->x = 0;
                c->z = -4;
                c->y = 32;
                c->x = 0;
                d->z = 4;
                d->y = 32;
                d->x = 0;
            } else {
                a->x = -4;
                a->y = 0;
                a->z = 0;
                b->x = 4;
                b->y = 0;
                b->z = 0;
                c->x = -4;
                c->y = 32;
                c->z = 0;
                d->x = 4;
                d->y = 32;
                d->z = 0;
            }
        }
        if (obj->y.h.i >= obj->originY) {
            part = obj->child;
            obj->scriptControl = 0;
            obj->substate2++;
            part->scriptControl = 0;
            part = part->child;
            part->scriptControl = 0;
        }
        break;
    case 4:
        obj->substate = 0;
        obj->substate2 = 0;
        obj->drawMode = 2;
        obj->y.w = obj->originY << 16;
        break;
    }
}

/* Follow the parent height and change the first part's rotation and contact bounds. */
void x04_FollowParentHeightChangeFirst(Obj *obj) {
    obj->y.w = obj->parent->y.w;
    switch (obj->substate2) {
    case 0:
        obj->rot = *(u8 *)&obj->parent->rot;
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer2;
        obj->scriptControl = 1;
        obj->boxHalfH = 10;
        obj->boxH = 10;
        break;
    case 1:
        obj->scriptControl = 1;
        obj->boxHalfH = 10;
        obj->boxH = 10;
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer2;
        obj->dirFlags = obj->parent->dirFlags;
        if (obj->timer < 10) {
            obj->rot = (obj->rot + 6) & 255;
        }
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 8) & 255;
            break;
        case 3:
            obj->rot = (obj->rot - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->rot) {
            if ((u32)(obj->rot - 6) > 244) {
                obj->rot = 0;
            } else {
                obj->rot = (obj->rot - 6) & 255;
            }
        }
        break;
    case 3:
        if (obj->parent->substate2 == 4) {
            obj->scriptControl = 0;
        }
        break;
    case 4:
        obj->rot = 0;
        obj->boxHalfH = 32;
        obj->boxH = 32;
        break;
    }
}

/* Turn the second part in the opposite direction and play a cue when it stops. */
void x04_TurnSecondPartInOpp(Obj *obj) {
    obj->y.w = obj->parent->y.w;
    switch (obj->substate2) {
    case 0:
        obj->rot = *(u8 *)&obj->parent->rot;
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer;
        break;
    case 1:
        obj->timer = obj->parent->timer;
        obj->timer2 = obj->parent->timer;
        obj->dirFlags = obj->parent->dirFlags;
        if (obj->timer < 10) {
            obj->rot = (obj->rot - 6) & 255;
        }
        switch (obj->dirFlags) {
        case 1:
            obj->rot = (obj->rot + 8) & 255;
            break;
        case 3:
            obj->rot = (obj->rot - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->rot) {
            if ((u32)(obj->rot - 6) > 244) {
                obj->rot = 0;
            } else {
                obj->rot = (obj->rot + 6) & 255;
            }
            if (!obj->rot) {
                if (g_Area < 4) {
                    Sound_PlayGetChannel(0xF8);
                } else {
                    Sound_PlayGetChannel(0xFA);
                }
            }
        }
        break;
    case 3:
        break;
    case 4:
        obj->rot = 0;
        break;
    }
}

void x04_RockBackForthReducingAngular(Obj *);
void x04_CopyParentsLowRotByte2(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void x04_UpdateSubtypeZeroObjPropagate2(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;
        x04_RockBackForthReducingAngular(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x04_CopyParentsLowRotByte2(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Rock back and forth, reducing the angular speed on each cycle. */
void x04_RockBackForthReducingAngular(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->rot = 0;
        obj->timer = 1;
        obj->brightness = obj->onFlaggedCell & 1;
        if (obj->brightness) {
            obj->velX = 160;
            obj->velX2 = -32;
            obj->substate2 = 1;
        } else {
            obj->velX = -160;
            obj->velX2 = 32;
            obj->substate2 = 2;
        }
        obj->onFlaggedCell = 0;
        break;
    case 1:
        if (obj->onFlaggedCell) {
            obj->substate2 = 0;
        }
        if (obj->timer < 5) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 255;
            obj->velX += obj->velX2;
            if (obj->velX < 0) {
                if (obj->brightness) {
                    obj->timer++;
                }
                obj->rot = 0;
                obj->velX = -160 / obj->timer;
                obj->velX2 = 32 / obj->timer;
                obj->substate2 = 2;
            }
        }
        if (obj->timer >= 5) {
            obj->substate2 = 3;
        }
        break;
    case 2:
        if (obj->onFlaggedCell) {
            obj->substate2 = 0;
        }
        if (obj->timer < 5) {
            obj->rot = (obj->rot + (obj->velX >> 4)) & 255;
            obj->velX += obj->velX2;
            if (obj->velX > 0) {
                if (!obj->brightness) {
                    obj->timer++;
                }
                obj->rot = 0;
                obj->velX = 160 / obj->timer;
                obj->velX2 = -32 / obj->timer;
                obj->substate2 = 1;
            }
        }
        if (obj->timer >= 5) {
            obj->substate2 = 3;
        }
        break;
    case 3:
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void x04_CopyParentsLowRotByte2(Obj *obj) {
    obj->rot = *(u8 *)&obj->parent->rot;
}

void x04_RockPlayerLinkedPartsTogether(Obj *);

/* Run the same update on the object and both child parts. */
void x04_RunUpdateOnObjChild(Obj *obj) {
    if (obj->subtype == 0) {
        s32 i;
        Obj *part;

        x04_RockPlayerLinkedPartsTogether(obj);
        part = obj->child;
        for (i = 1; i < 3; i++, part = part->child) {
            x04_RockPlayerLinkedPartsTogether(part);
            part->substate2 = obj->substate2;
        }
    }
}

/* Rock the player and linked parts together, then return each part to its resting height. */
void x04_RockPlayerLinkedPartsTogether(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->rotY = 0;
            break;
        case 1:
            obj->rotY = 16;
            g_PlayerXRef[1] = obj->xRef->h.i;
            g_PlayerY = obj->y.h.i - 10;
            obj->depth = g_Player.depth + obj->limitY;
            break;
        case 2:
            obj->rotY = -16;
            obj->depth = g_Player.depth + obj->limitY;
            break;
        }
        obj->scriptControl = 0;
        obj->hitFlag = 0;
        obj->brightness = g_Player.dirFlags & 1;
        obj->velX = 1024;
        obj->velX2 = 64;
        obj->timer = 1 - obj->brightness;
        obj->substate2++;
        obj->timer2 = 0;
        obj->velY2 = 0;
        break;
    case 1:
        obj->velX -= obj->velX2;
        if (obj->timer) {
            obj->velY2 -= obj->velX;
        } else {
            obj->velY2 += obj->velX;
        }
        obj->rot = ((obj->velY2 >> 8) + obj->rotY) & 255;
        g_Player.rot = obj->rot;
        if (obj->velX <= 0) {
            obj->velX = 0;
            obj->substate2++;
            if (obj->timer) {
                obj->timer2++;
            }
        }
        if (obj->timer2 >= 3) {
            obj->substate2 = 3;
        }
        break;
    case 2:
        obj->velX += obj->velX2;
        if (obj->timer) {
            obj->velY2 += obj->velX;
        } else {
            obj->velY2 -= obj->velX;
        }
        obj->rot = ((obj->velY2 >> 8) + obj->rotY) & 255;
        g_Player.rot = obj->rot;
        if (obj->velX >= 1024) {
            obj->velX = 1024;
            obj->substate2--;
            obj->timer = 1 - obj->timer;
            if (!obj->timer) {
                obj->timer2++;
            }
        }
        if (obj->timer2 >= 3) {
            obj->substate2 = 3;
        }
        break;
    case 3:
        if (!g_HudHealth) {
            obj->substate2 = 6;
            g_Player.substate2++;
            break;
        }
        if (obj->subtype == 1) {
            g_Player.substate2++;
            g_Player.dirFlags = 1 - obj->brightness;
        }
        obj->substate2++;
        break;
    case 4:
        switch (obj->subtype) {
        case 0:
            obj->anim = x04_subtypeAnims[0];
            obj->rot = 0;
            obj->drawMode = 2;
            break;
        case 1:
            obj->rot = 0;
            obj->scriptControl = 0;
            obj->boxHalfH = 32;
            obj->boxH = 32;
            break;
        case 2:
            obj->rot = 0;
            break;
        }
        obj->substate2++;
        break;
    case 5:
        obj->y.h.i += 2;
        if (obj->y.h.i >= obj->originY) {
            obj->y.w = obj->originY << 16;
            obj->substate = 0;
            obj->substate2 = 0;
            if (obj->subtype != 2) {
                obj->active = 1;
            }
        }
        obj->depth = obj->limitY;
        break;
    case 6:
        break;
    }
}

extern void *x04_propAnimA;

typedef struct X04Position {
    Fix32 x, y, z;
} X04Position;

/* Animate the object, spawn a child at its position, and release it. */
void x04_AnimObjSpawnChildPos(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;
        u8 next;

        obj->boxHalfW = 20;
        obj->boxW = 40;
        obj->boxHalfH = 24;
        /* Keep the bounds initialization ahead of the model and state loads. */
        *(volatile s16 *)&obj->boxH = 48;
        model = *(u32 *)0x1F8002D4;
        next = obj->state;
        obj->tpage = 10;
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->depth = 0;
        obj->model = model;
        obj->state = next + 1;
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        if (!obj->inView) {
            break;
        }
        switch (obj->substate) {
        case 0:
            obj->anim = x04_propAnimA;
            Anim_ReloadCountdown(obj);
            obj->substate++;
            break;
        case 1:
            break;
        case 2: {
            Obj *child = PoolEC_Alloc();

            if (child != NULL) {
                child->active = 1;
                child->type = 2;
                child->dirFlags = (obj->dirFlags & 1) | 2;
                *(X04Position *)&child->x = *(X04Position *)&obj->x;
                child->subtype = obj->subtype;
                child->variant = obj->variant;
                child->brightness = obj->brightness;
                child->texSlot = obj->texSlot;
            }
            obj->state = 3;
            break;
        }
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x04_eventAnimA, *x04_actorAnimsB, *x04_eventAnimB;
extern u16 x04_randActionTable[];

/* Start animation 10 and select the next action after 112 updates. */
void x04_StartAnim10SelectNext(Obj *obj) {
    s32 dx;
    s32 dy;

    switch (obj->substate3) {
    case 0:
        /* Keep the timer and animation stores ahead of the table load. */
        *(volatile s16 *)&obj->timer = 112;
        *(volatile u16 *)&obj->animSelect = 0;
        *(u16 *)&obj->actionId = 10;
        obj->anim = x04_eventAnimA;
        Anim_ReloadCountdown(obj);
        obj->substate3++;
        /* Fall through. */
    case 1:
        if (--obj->timer == 0) {
            u16 action = x04_randActionTable[Rand() & 15];
            obj->substate3 = 0;
            obj->substate2 = action;
            if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                dx = (u16)g_PlayerXRef[1] - (u16)obj->xRef->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                }
            }
        }
        break;
    }
}

/* Restart the animation every 46 updates until the action timer expires. */
void x04_RestartAnim46UpdatesAction(Obj *obj) {
    s32 dx;
    s32 dy;

    switch (obj->substate3) {
    case 0:
        obj->timer = 138;
        obj->timer2 = 1;
        obj->animSelect = 0;
        obj->substate3++;
        /* Fall through. */
    case 1:
        if (--obj->timer2 == 0) {
            *(u16 *)&obj->actionId = 0;
            obj->anim = x04_actorAnimsB;
            Anim_ReloadCountdown(obj);
            obj->timer2 = 46;
        }
        if (--obj->timer == 0) {
            u16 action = x04_randActionTable[Rand() & 15];
            obj->substate3 = 0;
            obj->substate2 = action;
            if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                dx = (u16)g_PlayerXRef[1] - (u16)obj->xRef->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                }
            }
        }
        break;
    }
}

/* Restart animation 11 every 46 updates, playing its cue when enabled. */
void x04_RestartAnim1146Updates(Obj *obj) {
    s32 dx;
    s32 dy;

    switch (obj->substate3) {
    case 0:
        obj->timer = 116;
        obj->timer2 = 1;
        obj->animSelect = 0;
        obj->substate3++;
        /* Fall through. */
    case 1:
        if (--obj->timer2 == 0) {
            *(u16 *)&obj->actionId = 11;
            obj->anim = x04_eventAnimB;
            Anim_ReloadCountdown(obj);
            if (*(u16 *)((u8 *)obj + 0xCA)) {
                Sound_PlayGetChannel(19);
            }
            obj->timer2 = 46;
        }
        if (--obj->timer == 0) {
            u16 action = x04_randActionTable[Rand() & 15];
            obj->substate3 = 0;
            obj->substate2 = action;
            if (obj->xRef2->h.i == g_PlayerZRef[1]) {
                dy = (u16)g_PlayerY - (u16)obj->y.h.i + 48;
                dx = (u16)g_PlayerXRef[1] - (u16)obj->xRef->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->substate2 = 4;
                    obj->substate3 = 0;
                }
            }
        }
        break;
    }
}
