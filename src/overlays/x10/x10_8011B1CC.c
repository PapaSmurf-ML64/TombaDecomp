#include "common.h"

typedef struct {
    s16 value[12];
} LinkSteps;
extern LinkSteps x10_linkSteps;
extern u8 g_PlayerLandAnim[];

/* Follow a rotating link, move up or down and switch sides on input. */
void x10_FollowRotLinkMoveUp(Obj *obj) {
    LinkSteps steps = x10_linkSteps;
    Obj *other, *source;
    Obj *child, *first;
    /* Keep the link in a2 and the divisor multiplier in a1 in case 4. */
    register Obj *link __asm__("$6");
    u8 *state;

    g_PlayerWork[7] = obj->dirFlags;
    switch (obj->substate2) {
    case 0:
        Sound_Play2(4, 127);
        obj->substate2++;
        /* fall through */
    case 1:
        state = g_PlayerWork;
        source = g_LinkedObj;
        *(s16 *)&obj->workA = -0x420;
        *(s16 *)(state + 0xE) = 0;
        *(s16 *)(state + 2) = 16;
        obj->moveSpeed = source->boxW;
        obj->dirFlags &= 1;
        state[6] = source->active;
        g_PlayerWork[9] = 0;
        *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
        *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
        *(s16 *)(g_PlayerWork + 0xC) = 0;
        obj->padA8[1] = 1;
        other = g_LinkedObj;
        obj->xRef->h.i = obj->workB + (other->xRef->h.i + other->originX);
        obj->y.h.i = other->y.h.i + obj->workC;
        obj->velX = other->xRef->h.i - obj->xRef->h.i;
        obj->velY = other->y.h.i - obj->y.h.i;
        obj->velX2 = obj->workB;
        obj->slopeAngle = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        *(s16 *)(g_PlayerWork + 0x10) = other->xRef->h.i + obj->workB;
        *(s16 *)(g_PlayerWork + 0x12) = other->y.h.i + obj->workC;
        obj->anim = g_PlayerLandAnim;
        Anim_Step(obj, 0);
        obj->timer = 10;
        obj->substate2++;
        /* fall through */
    case 2:
        {
            s32 angle = ((u32)g_LinkedObj->rot + 1024) & 4095;
            s32 x = (rcos(angle) * (s16)obj->workC) >> 12;
            s32 sine = rsin(angle);
            s32 y = sine * (s16)obj->workC;
            Obj *reference = g_LinkedObj;

            obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->workB + reference->originX;
            obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
        }
        if (--obj->timer == 0) {
            obj->substate2++;
        }
        x10_OnBtnPressResetMotion(obj);
        break;
    case 3:
        Anim_Tick(obj);
#ifdef VERSION_JP
        if (!(g_PadHeld[0] & 0x5000)) {
            obj->anim = g_PlayerLandAnim;
            Anim_Step(obj, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
            *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
            *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
            obj->velY2 = 0;
            if (obj->dirFlags & 1) {
                if (sp_PadPressed & 0x8000) {
                    g_PlayerWork[4] = 1;
                    g_LinkedObj->hitFlag = 4;
                    Sound_Play(30, 8);
                    *(s16 *)(g_PlayerWork + 0x10) = -((g_LinkedObj->boxW << 8) / 24);
                    obj->substate2++;
                }
            } else if (sp_PadPressed & 0x2000) {
                g_PlayerWork[4] = 1;
                g_LinkedObj->hitFlag = 4;
                Sound_Play(30, 8);
                *(s16 *)(g_PlayerWork + 0x10) = (g_LinkedObj->boxW << 8) / 24;
                obj->substate2++;
            }
        } else {
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
            common_SetHudAnimIfChanged(obj, 37);
            if (g_PadHeld[0] & 0x1000) {
                if (g_LinkedObj->y.h.i - g_LinkedObj->originZ - 16 < obj->y.h.i) {
                    obj->y.w -= 0x18000;
                }
            } else {
                obj->y.w += 0x28000;
            }
        }
#else
        if (!(g_PadHeld[0] & 0x50)) {
            switch (*(u16 *)obj->anim) {
            case 0x75:
            case 0x149:
            case 0x14A:
            case 0x14B:
                break;
            default:
                obj->anim = g_PlayerLandAnim;
                Anim_Step(obj, 0);
                *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
                *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
                *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
                break;
            }
            obj->velY2 = 0;
            if (obj->dirFlags & 1) {
                if (sp_PadPressed & 0x80) {
                    obj->timer = 0;
                    obj->anim = g_PlayerSlideAnim;
                    Anim_Step(obj, 0);
                    g_PlayerWork[4] = 1;
                    g_LinkedObj->hitFlag = 4;
                    Sound_Play(30, 8);
                    *(s16 *)(g_PlayerWork + 0x10) = -((g_LinkedObj->boxW << 8) / 24);
                    obj->substate2++;
                }
            } else if (sp_PadPressed & 0x20) {
                obj->timer = 0;
                obj->anim = g_PlayerSlideAnim;
                Anim_Step(obj, 0);
                g_PlayerWork[4] = 1;
                g_LinkedObj->hitFlag = 4;
                Sound_Play(30, 8);
                *(s16 *)(g_PlayerWork + 0x10) = (g_LinkedObj->boxW << 8) / 24;
                obj->substate2++;
            }
        } else {
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
            if (g_PadHeld[0] & 0x10) {
                common_SetHudAnimIfChanged(obj, 37);
                if (g_LinkedObj->y.h.i - g_LinkedObj->originZ - 16 < obj->y.h.i) {
                    obj->y.w -= 0x18000;
                }
            } else {
                common_SetHudAnimIfChanged(obj, 74);
                obj->y.w += 0x28000;
            }
        }
#endif
        /* Clear the contact state before preparing the probe arguments. */
        do {
            obj->contactState = 0;
        } while (0);
#ifdef VERSION_JP
        {
            register Obj *probe __asm__("$4") = (Obj *)Contact_ProbeAheadAndDispatch(obj, 0);
            if (!probe) {
                obj->padA8[1] = 0;
                first = g_LinkedObj->child;
                if (first) {
                    child = first;
                    goto checkChild;
nextChild:
                    child->active = 3;
                    child = child->child;
checkChild:
                    if (child->child) {
                        goto nextChild;
                    }
                    child->active = 1;
                }
                g_LinkedObj = probe;
                g_PlayerWork[4] = 0;
                obj->groundState = 2;
                obj->velX = 0;
                obj->velY = 0;
                obj->velX2 = 0;
                obj->velY2 = 0;
                obj->rotX = 0;
                obj->rotY = obj->dirFlags & 1 ? 240 : 16;
                obj->timer = 10;
                obj->rot = 0;
                obj->substate = 2;
                obj->substate2 = 3;
                break;
            }
            g_LinkedObj = probe;
            {
                s32 angle = ((u32)probe->rot + 1024) & 4095;
                s32 x = (rcos(angle) * (s16)obj->workC) >> 12;
                s32 sine = rsin(angle);
                s32 y = sine * (s16)obj->workC;
                Obj *reference = g_LinkedObj;

                obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->workB + reference->originX;
                obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
            }
        }
#else
        other = (Obj *)Contact_ProbeAheadAndDispatch(obj, 0);
        if (!other) {
            obj->padA8[1] = 0;
            first = g_LinkedObj->child;
            if (first) {
                child = first;
                /* A shared test avoids duplicating the first link check. */
                goto checkChild;
nextChild:
                child->active = 3;
                child = child->child;
checkChild:
                if (child->child) {
                    goto nextChild;
                }
                child->active = 1;
            }
            g_LinkedObj = other;
            obj->timer = 0;
            g_PlayerWork[4] = 0;
            obj->groundState = 2;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            common_ClearHudActionState(obj);
            obj->substate = 2;
            obj->substate2 = 3;
            break;
        }
        g_LinkedObj = other;
        {
            s32 angle = ((u32)g_LinkedObj->rot + 1024) & 4095;
            s32 x = (rcos(angle) * (s16)obj->workC) >> 12;
            s32 sine = rsin(angle);
            s32 y = sine * (s16)obj->workC;
            Obj *reference = g_LinkedObj;

            obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->workB + reference->originX;
            obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
        }
#endif
        obj->rotY = 0;
        common_HandleButtonByHoldMode(obj, 2);
        x10_OnBtnPressResetMotion(obj);
        break;
    case 4:
        Anim_Tick(obj);
        {
            s32 angle = ((u32)g_LinkedObj->rot + 1024) & 4095;
            s32 x = (rcos(angle) * (s16)obj->workC) >> 12;
            s32 sine = rsin(angle);
            s32 y = sine * (s16)obj->workC;
            Obj *reference = g_LinkedObj;

            obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->workB + reference->originX;
            obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
            link = reference;
        }
        obj->workB += (*(s16 *)(g_PlayerWork + 0x10) * steps.value[obj->rotY % 12]) >> 8;
        if (++obj->rotY >= 12) {
            obj->dirFlags ^= 1;
            if (obj->dirFlags & 1) {
                obj->workB = obj->velX2 + obj->moveSpeed;
            } else {
                obj->workB = obj->velX2 - obj->moveSpeed;
            }
            /* Finish the position stores before setting up the animation. */
            do {
                s32 angle = ((u32)link->rot + 1024) & 4095;
                s32 x = (rcos(angle) * (s16)obj->workC) >> 12;
                s32 sine = rsin(angle);
                s32 y = sine * (s16)obj->workC;
                Obj *reference = g_LinkedObj;

                obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->workB + reference->originX;
                obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
            } while (0);
            {
                /* Set both arguments before loading the animation address. */
                register Obj *target __asm__("$4") = obj;
                register s32 index __asm__("$5") = 0;
                obj->anim = g_PlayerLandAnim;
                Anim_Step(target, index);
            }
            obj->velY2 = 0;
            obj->rotX = 0;
            obj->rotY = 0;
            g_PlayerWork[4] = 0;
            obj->substate2 = 1;
        }
        break;
    }
}

void common_AlignLinkedPickRot(Obj *obj);
void common_AttachAboveCurrentObj(Obj *obj);

/* Move toward the linked object and keep following it until a button press. */
void x10_MoveTowardLinkedObjBtn(Obj *obj) {
    s16 aligned;

    switch (obj->substate2) {
    case 1:
        obj->timer++;
        common_AdjustHorizAirSpeed(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->velY2 += 8;
        if (obj->velY2 > 0x680) {
            obj->velY2 = 0x680;
        }
        if (obj->velY2 < -0x680) {
            obj->velY2 = -0x680;
        }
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
                    common_SetHudAnimIfChanged(obj, 13);
                }
            }
        } else {
            obj->xRef->h.i += 8;
            if (obj->xRef->h.i >= g_HeldObj->xRef->h.i) {
                obj->xRef->h.i = g_HeldObj->xRef->h.i;
                if (aligned) {
                    common_SetHudAnimIfChanged(obj, 13);
                }
            }
        }
        if (obj->hitFlag || Coll_ProbeGroundThreePoints(obj, (s16)(g_HeldObj->y.h.i - obj->y.h.i - obj->boxHalfH), 1)
            || obj->timer > 10) {
            common_AttachAboveCurrentObj(obj);
        }
        break;
    case 2:
#ifdef VERSION_JP
        if (g_PadHeld[0] & 0x8000) {
            obj->dirFlags = 1;
        }
        if (g_PadHeld[0] & 0x2000) {
            obj->dirFlags = 0;
        }
#else
        if (g_PadHeld[0] & 0x80) {
            obj->dirFlags = 1;
        }
        if (g_PadHeld[0] & 0x20) {
            obj->dirFlags = 0;
        }
#endif
        obj->xRef->h.i = g_HeldObj->xRef->h.i;
        obj->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
        if (sp_PadPressed & sp_BtnJump) {
#ifdef VERSION_JP
            obj->groundState = 1;
#else
            obj->groundState = 0;
#endif
            obj->hitFlag = 0;
            obj->actionId = 0;
            obj->moveSpeed = 0;
            g_HeldObj->substate = 1;
            obj->substate = 62;
            obj->substate2 = 0;
        }
        break;
    }
}

#ifndef VERSION_JP
/* Set the rotated link offset and flag a turn beyond the angle limit. */
s16 x10_SetRotLinkOffsetFlag(Obj *obj) {
    s32 angle = g_LinkedObj->originX;
    s32 opposite;
    /* Keep the selected angle and its limit test in v0. */
    register s32 selected asm("v0");
    /* Keep the turn result and the narrow comparison angle across trig calls. */
    register s16 turned asm("s3") = 0;
    register s16 check asm("s4");

    opposite = (angle + 2048) & 4095;
    check = opposite;
    switch (g_LinkedObj->limitY) {
    case 0:
        if (obj->dirFlags & 1) {
            angle &= 4095;
            obj->workB = (rcos(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
            obj->workC = -(rsin(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
            if (opposite < 1536) {
                obj->hitFlag = 1;
                turned = 1;
            }
        } else {
            /* Copy the angle into s0 before the two projections. */
            register s32 oppositeAngle asm("s0");
            do {
                oppositeAngle = opposite;
            } while (0);
            obj->workB = (rcos(oppositeAngle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
            obj->workC = -(rsin(oppositeAngle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
            if (oppositeAngle > 2560) {
                obj->hitFlag = 1;
                turned = 1;
            }
        }
        break;
    case 1:
        angle &= 4095;
        obj->workB = (rcos(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
        obj->workC = -(rsin(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
        break;
    case 2:
        selected = g_LinkedObj->subtype == 3 ? angle & 4095 : (angle + 1024) & 4095;
        angle = selected;
        obj->workB = (rcos(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
        obj->workC = -(rsin(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
        if (g_LinkedObj->subtype == 3) {
            selected = check <= 2560;
        } else {
            selected = check <= 3584;
        }
        if (!selected) {
            obj->hitFlag = 1;
            turned++;
        }
        break;
    }
    g_LinkedObj->hitFlag = 1;
    return turned;
}
#endif

s32 x10_ObjRotSegRecordContact(Obj *obj, Obj *segment, u8 mode, s32 angle);
s32 x10_GateSubtypeCheckOnProg(Obj *first, Obj *second);

/* Climb a rotating segment and release on contact loss or a button press. */
void x10_ClimbRotSegReleaseOn(Obj *player) {
    /* Keep the object in s3 and the signed segment angle in s4.
     * The segment modes 0 through 2 initialize both projected coordinates. */
    register Obj *start asm("s3") = player;
    Obj *obj = start;
    register s32 raw asm("s4");
    register s32 angle asm("s0");
    s32 base;
    /* The scaled sine can reuse the base register after the phase is set. */
    register s32 offset asm("s2");
    s16 limit;
    s32 secondAngle;
    /* Keep the pending sine result live until the next projection. */
    register s32 sine asm("v0");
    /* Preserve the sine input when the horizontal offset replaces the angle. */
    register s32 phase asm("a0");
    s32 cosine;
    s32 center;

    switch (obj->substate2) {
    case 0:
        common_SetHudAnimIfChanged(obj, 10);
        obj->rot = 0;
        obj->workA = 0;
        *(s16 *)(g_PlayerWork + 2) = 0;
        obj->throwAngle = 1;
        obj->moveSpeed = 0;
        obj->velX = 0;
        obj->velY = 0;
        center = g_LinkedObj->xRef->h.i + obj->workB;
        obj->xRef->h.i = (obj->dirFlags & 1) ? center + 8 : center - 8;
        obj->y.h.i = g_LinkedObj->y.h.i + obj->workC + 8;
        Sound_Play2(4, 127);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        switch (g_LinkedObj->limitY) {
        case 0:
            center = g_LinkedObj->originX;
            if ((s16)center < 2048) {
                angle = (u32)(rsin(center & 4095) * (g_LinkedObj->boxHalfW - 36)) >> 12;
            } else {
                register s32 product asm("v0");
                product = -(rsin(center & 4095) * (g_LinkedObj->boxHalfW - 36));
                angle = (u32)product >> 12;
            }
            break;
        case 1:
            center = g_LinkedObj->originX;
            if ((s16)center < 2048) {
                angle = (u32)(rsin(center & 4095) * (g_LinkedObj->boxHalfW - 36)) >> 12;
            } else {
                register s32 product asm("v0");
                product = -(rsin(center & 4095) * (g_LinkedObj->boxHalfW - 36));
                angle = (u32)product >> 12;
            }
            break;
        case 2:
            if (g_LinkedObj->subtype == 3) {
                base = g_LinkedObj->originX & 4095;
            } else {
                base = (g_LinkedObj->originX + 1024) & 4095;
            }
            if (base < 2048) {
                angle = (u32)(rsin(base) * (g_LinkedObj->boxHalfW - 36)) >> 12;
            } else {
                register s32 product asm("v0");
                product = -(rsin(base) * (g_LinkedObj->boxHalfW - 36));
                angle = (u32)product >> 12;
            }
            break;
        }
        if (*(s16 *)(g_PlayerWork + 2)) {
            obj->y.w += 0x10000;
        }
        *(s16 *)(g_PlayerWork + 2) = 1;
#ifdef VERSION_JP
        if (!(g_PadHeld[0] & 0x5000)) {
            common_SetHudAnimIfChanged(obj, 12);
        } else if (g_PadHeld[0] & 0x1000) {
            common_SetHudAnimIfChanged(obj, 45);
            obj->y.w -= 0x18000;
            Coll_ProbeSurfaceBelow((u8 *)obj, (s16)(obj->xRef->h.i + ((obj->dirFlags & 1) ? -4 : 4)),
                          (s16)(obj->y.h.i - 21));
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
        } else if (g_PadHeld[0] & 0x4000) {
            common_SetHudAnimIfChanged(obj, 12);
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
            obj->y.w += 0x18000;
        }
#else
        if (!(g_PadHeld[0] & 0x50)) {
            common_SetHudAnimIfChanged(obj, 12);
        } else if (g_PadHeld[0] & 0x10) {
            common_SetHudAnimIfChanged(obj, 45);
            obj->y.w -= 0x18000;
            Coll_ProbeSurfaceBelow((u8 *)obj, (s16)(obj->xRef->h.i + ((obj->dirFlags & 1) ? -4 : 4)),
                          (s16)(obj->y.h.i - 21));
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
        } else if (g_PadHeld[0] & 0x40) {
            common_SetHudAnimIfChanged(obj, 12);
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
            obj->y.w += 0x18000;
        }
#endif
        if (g_LinkedObj->subtype != 3) {
            switch (g_LinkedObj->limitY) {
            case 1:
                x10_ObjRotSegRecordContact(obj, g_LinkedObj, 2, (g_LinkedObj->originX + 1024) & 4095);
                break;
            case 2:
                x10_ObjRotSegRecordContact(obj, g_LinkedObj, 1, g_LinkedObj->originX);
                break;
            }
        }
        if (obj->hitFlag || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i + ((obj->dirFlags & 1) ? 9 : -9),
                                       obj->y.h.i + 16)) {
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            *(s16 *)(g_PlayerWork + 2) = 0;
            obj->throwAngle = 0;
            obj->contactState = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        limit = g_LinkedObj->y.h.i - angle;
        if (obj->y.h.i <= limit) {
            obj->y.h.i = limit;
        }
        /* Repeat the upper projections and join the lower paths only after
         * reversing the side angle. Earlier joins merge the facing checks. */
        switch (g_LinkedObj->limitY) {
        case 0:
        case 1:
            base = g_LinkedObj->originX;
            if (obj->dirFlags & 1) {
                {
                    /* Keep the shifted angle separate from the sign-extended offset. */
                    register s32 turn asm("v0");
                    turn = (u16)obj->xRef->h.i;
                    turn -= 4;
                    obj->xRef->h.i = turn;
                    turn = (u32)base << 16;
                    raw = turn >> 16;
                }
                if (raw >= 2048) {
                    obj->rot = ((raw + 1024) >> 4) & 255;
                    angle = raw + 3072;
                    angle &= 4095;
                    angle = 4096 - angle;
                    cosine = rcos(angle);
                    phase = angle;
                    angle = cosine * 8;
                    angle >>= 12;
                    sine = rsin(phase);
                    {
                        register s32 masked asm("v1") = base & 4095;
                        secondAngle = 4096 - masked;
                    }
                    phase = secondAngle;
                    offset = sine * 8;
                    offset >>= 12;
                    raw = angle + ((rcos(phase) * -8) >> 12);
                    angle = offset + ((rsin(secondAngle) * -8) >> 12);
                    break;
                }
                obj->rot = ((raw + 3072) >> 4) & 255;
                angle = raw + 1024;
                angle &= 4095;
                secondAngle = 4096;
                angle = secondAngle - angle;
                goto projectLower;
            }
            {
                register s32 turn asm("v0");
                turn = (u16)obj->xRef->h.i;
                turn += 4;
                obj->xRef->h.i = turn;
                turn = (u32)base << 16;
                raw = turn >> 16;
            }
            if (raw <= 2048) {
                goto leftSide;
            }
            angle = raw + 1024;
            obj->rot = (angle >> 4) & 255;
            angle = 4096 - (angle & 4095);
            cosine = rcos(angle);
            phase = angle;
            angle = cosine * 8;
            angle >>= 12;
            sine = rsin(phase);
            secondAngle = 4096 - (base & 4095);
            phase = secondAngle;
            offset = sine * 8;
            offset >>= 12;
            raw = angle + ((rcos(phase) * -8) >> 12);
            angle = offset + ((rsin(secondAngle) * -8) >> 12);
            break;
        case 2:
            if (g_LinkedObj->subtype == 3) {
                base = g_LinkedObj->originX & 4095;
            } else {
                base = (g_LinkedObj->originX + 1024) & 4095;
            }
            raw = base;
            if (obj->dirFlags & 1) {
                obj->xRef->h.i -= 4;
                if (raw >= 2048) {
                    obj->rot = ((raw + 1024) >> 4) & 255;
                    angle = raw + 3072;
                    goto projectUpper;
                }
                obj->rot = ((raw + 3072) >> 4) & 255;
                angle = raw + 1024;
                angle &= 4095;
                secondAngle = 4096;
                angle = secondAngle - angle;
                goto projectLower;
            }
            obj->xRef->h.i += 4;
            if (raw <= 2048) {
leftSide:
                angle = raw + 3072;
                obj->rot = (angle >> 4) & 255;
                angle &= 4095;
                secondAngle = 4096;
                angle = secondAngle - angle;
projectLower:
                cosine = rcos(angle);
                phase = angle;
                base = cosine * 8;
                base >>= 12;
                sine = rsin(phase);
                {
                    register s32 opposite asm("v1") = raw + 2048;
                    opposite &= 4095;
                    secondAngle -= opposite;
                }
                phase = secondAngle;
                angle = sine * 8;
                angle >>= 12;
                raw = base + ((rcos(phase) * -8) >> 12);
                angle += (rsin(secondAngle) * -8) >> 12;
                break;
            }
            angle = raw + 1024;
            obj->rot = (angle >> 4) & 255;
projectUpper:
            angle = 4096 - (angle & 4095);
            cosine = rcos(angle);
            phase = angle;
            angle = cosine * 8;
            angle >>= 12;
            sine = rsin(phase);
            secondAngle = 4096 - base;
            phase = secondAngle;
            offset = sine * 8;
            offset >>= 12;
            raw = angle + ((rcos(phase) * -8) >> 12);
            angle = offset + ((rsin(secondAngle) * -8) >> 12);
            break;
        }
        {
            Obj *actor = obj;
            Obj *segment = g_LinkedObj;
            register s32 ox asm("v0") = (u16)obj->xRef->h.i + raw;
            s32 oy = (u16)obj->y.h.i + angle;
#ifdef VERSION_JP
            *(s16 *)((u8 *)obj + 0xD8) = ox;
            *(s16 *)((u8 *)obj + 0xDA) = oy;
#else
            *(s16 *)&obj->padE4[4] = ox;
            *(s16 *)&obj->padE4[6] = oy;
#endif
            base = x10_GateSubtypeCheckOnProg(actor, segment);
        }
        if (!base) {
            obj->xRef->h.i = obj->xRef->h.i + ((obj->dirFlags & 1) ? 4 : -4);
            obj->contactState = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->moveSpeed = 0;
            obj->velX = 0;
            obj->velY = 0;
            *(s16 *)(g_PlayerWork + 2) = 0;
            obj->throwAngle = 0;
            obj->actionId = 1;
#ifdef VERSION_JP
            obj->rotX = 0;
            obj->rotY = obj->dirFlags & 1 ? 240 : 16;
            obj->timer = 10;
            obj->rot = 0;
#else
            common_ClearHudActionState(obj);
#endif
            obj->substate = 2;
            obj->substate2 = 3;
        } else {
            obj->xRef->h.i = g_LinkedObj->xRef->h.i + obj->workB - raw;
            obj->y.h.i = g_LinkedObj->y.h.i + obj->workC - angle;
        }
        break;
    }
    if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        obj->throwAngle = 0;
        obj->groundState = 1;
        obj->contactState = 0;
        *(s16 *)(g_PlayerWork + 2) = 0;
        {
            register Fix32 *p asm("a0") = obj->xRef;
            s32 x = p->h.i;
            s32 dest = x + ((obj->dirFlags & 1) ? 16 : -16);
            /* Store the release position before testing the other buttons. */
            do {
                p->h.i = dest;
            } while (0);
        }
        if (g_AbilityFlags & 0x40) {
            if (g_PadHeld[0] & sp_BtnConfirm) {
                obj->eventFlag = 1;
            }
        }
        obj->substate = 2;
        obj->substate2 = 0;
    }
}

/* Carry the linked object, play the release animation and spawn its replacement. */
void x10_CarryLinkedObjPlayRelease(Obj *obj) {
    s16 aligned;
    Obj *child;

    switch (obj->substate2) {
    case 1:
        obj->timer++;
        obj->y.h.i += 8;
        aligned = 0;
        if (obj->y.h.i + g_HeldObj->boxHalfH > g_HeldObj->y.h.i) {
            obj->y.h.i = g_HeldObj->y.h.i - g_HeldObj->boxHalfH;
            aligned = 1;
        }
        if (obj->velX2 < 0) {
            obj->xRef->h.i -= 8;
            if (obj->xRef->h.i <= g_HeldObj->xRef->h.i) {
                obj->xRef->h.i = g_HeldObj->xRef->h.i;
                if (aligned) {
                    common_AlignLinkedPickRot(obj);
                    common_StopAndCopyTableRot(obj);
                }
            }
        } else {
            obj->xRef->h.i += 8;
            if (obj->xRef->h.i >= g_HeldObj->xRef->h.i) {
                obj->xRef->h.i = g_HeldObj->xRef->h.i;
                if (aligned) {
                    common_AlignLinkedPickRot(obj);
                    common_StopAndCopyTableRot(obj);
                }
            }
        }
        if (obj->timer > 10) {
            common_AlignLinkedPickRot(obj);
            common_StopAndCopyTableRot(obj);
        }
        break;
    case 2:
        /* Read the vertical camera offset after changing X. */
        *(s32 *)obj->xRef += g_WindVelX * 256;
        obj->y.w += g_WindVelY * 256;
#ifdef VERSION_JP
        if (g_PadHeld[0] & 0x8000) {
            obj->dirFlags = 1;
        }
        if (g_PadHeld[0] & 0x2000) {
            obj->dirFlags = 0;
        }
#else
        Coll_ClampOrProbeCeiling(obj);
        if (g_PadHeld[0] & 0x80) {
            obj->dirFlags = 1;
        }
        if (g_PadHeld[0] & 0x20) {
            obj->dirFlags = 0;
        }
#endif
        g_HeldObj->dirFlags = obj->dirFlags & 1;
        g_HeldObj->xRef->h.i = obj->xRef->h.i;
        g_HeldObj->y.h.i = obj->y.h.i + g_HeldObj->boxHalfH;
        if (sp_PadPressed & sp_BtnJump) {
            obj->hitFlag = 0;
            obj->moveSpeed = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
#ifdef VERSION_JP
            if (g_PadHeld[0] & 0x4000) {
#else
            if (g_PadHeld[0] & 0x40) {
#endif
                *(u16 *)(g_PlayerWork + 0x2C) = 15;
            } else {
                *(u16 *)(g_PlayerWork + 0x2C) = 14;
            }
            if (*(u16 *)(g_PlayerWork + 0x2E) != *(u16 *)(g_PlayerWork + 0x2C)) {
                common_SetAnimFromStatus(obj);
                Anim_ReloadCountdown(obj);
                *(u16 *)(g_PlayerWork + 0x2E) = *(u16 *)(g_PlayerWork + 0x2C);
            }
            obj->groundState = 0;
            obj->velY2 = 0;
            obj->substate2 = 3;
        }
        if (obj->y.h.i < obj->waterSurfaceY + 16) {
            obj->y.h.i = obj->waterSurfaceY + 16;
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            child = PoolEC_Alloc();
            if (child) {
                child->active = 1;
                child->type = 1;
                child->subtype = 13;
                child->variant = g_HeldObj->subtype;
                child->dirFlags = obj->dirFlags & 1;
#ifdef VERSION_JP
                if (g_PadHeld[0] & 0x4000) {
#else
                if (g_PadHeld[0] & 0x40) {
#endif
                    child->dirFlags |= 2;
                }
                child->x.h.i = obj->x.h.i;
                child->y.h.i = obj->y.h.i;
                child->z.h.i = obj->z.h.i;
                child->xRef->h.i += obj->dirFlags & 1 ? -16 : 16;
            }
            obj->velY2 = 0;
            Sound_Play(34, 35);
            obj->velY2 = 0;
            common_SetHudAnimIfChanged(obj, 29);
            obj->rot = 512;
            obj->substate2 = 4;
        } else {
            common_HoldCurrentObjOnCircle(obj);
        }
        break;
    case 4:
        g_HeldObj->state = 3;
        g_HeldObj->dirFlags = obj->dirFlags & 1;
#ifdef VERSION_JP
        if (g_PadHeld[0] & 0x4000) {
#else
        if (g_PadHeld[0] & 0x40) {
#endif
            g_HeldObj->dirFlags |= 2;
        }
        obj->groundState = 0;
        obj->actionId = 0;
        obj->substate = 62;
        obj->substate2 = 0;
        break;
    }
}

extern void *x10_hudEffectAnim;
extern u8 g_HudGaugeFlashFrame2, g_HudGaugeFlashTime2; /* Slot 2 of g_HudGaugeFlashFrame and g_HudGaugeFlashTime. */

/* Start the item 0x7E animation, oscillate in depth, then start event 0x77. */
void x10_ExternU8D800b07d6D(Obj *obj) {
    u8 *trigger;

    switch (obj->state) {
    case 0:
        trigger = &g_ItemUseActive;
        if (*trigger) {
            if (g_ActiveItemId == 0x7E) {
                /* Keep the bounds and flags in separate registers, then reuse them
                 * for the initial depth and the scratchpad value. */
                register s32 depth asm("v0");
                register s32 value asm("v1");

                *trigger = 0;
                value = 8;
                obj->boxHalfW = value;
                obj->boxHalfH = value;
                value = 1;
                obj->active = value;
                obj->hitFlag = 0;
                obj->drawMode = 0;
                obj->renderFlags = value;
                depth = 16;
                obj->boxW = depth;
                obj->boxH = depth;
                depth = 12;
                obj->tpage = depth;
                depth = 0x7ACC;
                obj->clut = depth;
                obj->anim = x10_hudEffectAnim;
                depth = obj->z.h.i;
                value = sp_StageSpriteModels[0];
                obj->originZ = depth;
                obj->model = value;
                obj->timer2 = 0;
                Anim_ReloadCountdown(obj);
                obj->state++;
            }
        } else {
            obj->active = 2;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        obj->z.h.i = obj->originZ + (rcos(obj->timer2 & 4095) >> 7);
        if ((obj->timer2 & 4095) > 2048) {
            obj->dirFlags = 0;
        } else {
            obj->dirFlags = 1;
        }
        obj->timer2 += 16;
        break;
    case 2:
        Audio_InvalidateAndRestart(0x77, 0);
        Text_AllocObject(50, 2);
        g_GreenGemLevel = 9;
        g_GemExp[2] = 60;
#ifdef VERSION_JP
        g_HudGaugeFlashFrame2 = 1;
        g_HudGaugeCharge[2] = 0;
#else
        g_HudGaugeCharge[2] = 60;
        g_HudGaugeFlashFrame2 = 1;
#endif
        g_HudGaugeFlashTime2 = 30;
        obj->state++;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

s32 Contact_TestBoxOverlapC(u8 *, u8 *);

/* Link the second object on a close hit or start the reaction for either object. */
void x10_LinkSecondObjOnClose(Obj *obj, Obj *other) {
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
#ifdef VERSION_JP
            *(Obj **)((u8 *)obj + 0xD4) = other;
#else
            *(Obj **)obj->padE4 = other;
#endif
            obj->actionId = 2;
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
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->active = 2;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        }
        break;
    case 2:
        if (other->active != 3) {
            other->dirFlags = obj->xRef->h.i > other->xRef->h.i;
            other->active = 3;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->hitFlag = 0;
        }
        break;
    }
}

/* On a hit, start the reaction and face the second object away from the first. */
void x10_OnHitStartReactFace(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        if (Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other)) {
            u16 facing;

            common_SpawnStageScoreDisplay(0x1F4, other->x.h.i, other->y.h.i, other->z.h.i);
            other->active = 2;
            facing = obj->dirFlags;
            other->state = 2;
            other->substate = 2;
            other->substate2 = 0;
            other->dirFlags = ~facing & 1;
        }
        sp_ScanCount = 0;
    }
}

/* On contact, reset and link the other object and spawn effect 2. */
void x10_OnContactResetLinkObj(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

    if (hit != -1 && hit < 3 && obj->actionId == 1) {
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        other->hitFlag = 0;
#ifdef VERSION_JP
        *(Obj **)((u8 *)obj + 0xD4) = other;
#else
        *(Obj **)obj->padE4 = other;
#endif
        obj->actionId = 2;
        Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

extern s16 Contact_ResolveHorizOrTop(void *, void *);

/* Set the event flag when the object-pair check succeeds. */
void x10_SetEventFlagObjPair(Obj *obj, Obj *other) {
    if (Contact_ResolveHorizOrTop(obj, other)) {
        g_GameState.inputLocked = 1;
    }
}


/* Run the object-pair handler. */
void x10_ContactSeparateSideOrTop(Obj *obj, Obj *other) {
    Contact_SeparateSideOrTopImpulse(obj, other);
}


/* Run the hit reaction and clear the scratch counter when the object-pair check succeeds. */
void x10_RunHitReactClearScratch(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapC(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
        sp_ScanCount = 0;
    }
}


/* Record the collision offset and mark the second object on contact. */
void x10_RecordCollOffsetMarkSecond(Obj *obj, Obj *other) {
    other->scriptControl = 0;
    if ((s16)Contact_TestPointPushOutA((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->contactState = 4;
        offset = sp_ContactOffset;
        obj->workC = 0;
        obj->velY2 = 0;
        obj->workB = offset;
        other->scriptControl = 1;
        sp_ScanCount = 0;
        sp_ContactObj = other;
    }
}

/* Separate the object from a rotating segment and record contact. */
s32 x10_ObjRotSegRecordContact(Obj *obj, Obj *segment, u8 mode, s32 angle) {
    /* Keep the segment in s0 so GCC does not swap the two object pointers. */
    register Obj *other __asm__("$16") = segment;
#ifdef VERSION_JP
    s16 dx;
    register s16 dy __asm__("$21");
    register s32 v0 __asm__("$2");
    register s32 delta __asm__("$3");
    s16 rx, ry;
    u32 vx;
    s16 vy, ax, ay, distance, x;
    register s32 y __asm__("$22");
#else
    /* Widen the offsets into v1 for the projection multiplies. */
    s16 dx, dy;
    register s32 delta __asm__("$3");
    s16 rx, ry;
    u32 vx;
    s16 vy, ax, ay, distance, x, y;
#endif
    s16 axis;
    s16 otherX;
    s16 step, gap;
#ifdef VERSION_JP
    u32 edge;
    u32 base;
    s16 current;
#else
    /* Keep the unsigned base in v0 and the endpoint in a2. Otherwise
       GCC reloads the base into the endpoint register. */
    register u32 edge __asm__("$6");
    register u32 base __asm__("$2");
    s16 current;
#endif
    /* A local keeps the padding grouped with the projected height. */
    s32 pad;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return 0;
    }
    rx = obj->xRef->h.i - other->xRef->h.i;
    ay = other->boxHalfW;
    ax = ay + rx;
    dx = rx;
    if ((u16)ax > other->boxW) {
        return 0;
    }
    ry = obj->y.h.i - other->y.h.i;
    ay += ry;
    dy = ry;
    if ((u16)ay > other->boxW) {
        return 0;
    }

    /* Only modes zero through two supply the segment vector. */
    switch (mode) {
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 1;
        }
        /* fall through */
    case 0:
        vx = (u32)(rcos(angle) * other->boxHalfW) >> 12;
        vy = (rsin(angle) * other->boxHalfW) >> 12;
        break;
    }

    ax = vx;
    ay = vy;
    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    axis = ax < ay;
    if (!ax) {
        axis = 3;
    } else if (!ay) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        delta = dx;
#ifdef VERSION_JP
        {
            register s32 denom __asm__("$2") = (s16)vx;
            delta = delta * vy;
            v0 = delta / denom;
            y = v0;
        }
#else
        y = delta * vy / (s16)vx;
#endif
        break;
    case 1:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        delta = dy;
        x = delta * (s16)vx / -vy;
        break;
    case 2:
        y = 0;
        break;
    case 3:
        x = 0;
        break;
    }
    if (!(axis & 1)) {
#ifdef VERSION_JP
        register s32 yext __asm__("$3");
        v0 = y << 16;
        yext = v0 >> 16;
        if (obj->y.h.i < other->y.h.i - yext) {
            ay = other->y.h.i;
#else
        ay = other->y.h.i;
        if (obj->y.h.i < ay - y) {
#endif
            pad = 4;
#ifdef VERSION_JP
            if (ay - (yext + pad) > obj->y.h.i + obj->boxHalfH) {
#else
            if (ay - (y + pad) > obj->y.h.i + obj->boxHalfH) {
#endif
                return 3;
            }
            if (g_EvilPigsDefeated & 0x40) {
                if (sp_GroundHitThisFrame) {
                    if (dx > 0) {
                        obj->xRef->h.i = other->xRef->h.i + vx;
#ifndef VERSION_JP
                    } else if (other->subtype == 3) {
                        obj->xRef->h.i = other->xRef->h.i + vx;
#endif
                    } else {
                        obj->xRef->h.i = other->xRef->h.i - vx;
                    }
                    return 3;
                }
#ifdef VERSION_JP
                obj->y.h.i = ay - (v0 = y + pad) - obj->boxHalfH;
#else
                obj->y.h.i = ay - (y + pad) - obj->boxHalfH;
#endif
                obj->y.h.frac = 0;
                obj->hitFlag = 1;
                obj->velY2 = 0;
                if (obj->contactState) {
                    return 3;
                }
                other->velX2 = dx;
                other->hitFlag = 1;
                if ((angle > 1024 && angle <= 2048) || angle > 3072) {
                    step = ((~angle + 1) & 1023U) >> 6;
                    if (step > 8) {
                        step = 8;
                    }
                    obj->slopeAngle = step;
                } else {
                    step = (angle & 1023U) >> 6;
                    if (step > 8) {
                        step = 8;
                    }
                    step = -step;
                    obj->slopeAngle = step;
                }
            } else {
#ifdef VERSION_JP
                obj->y.h.i = ay - (v0 = y + pad) - obj->boxHalfH;
#else
                obj->y.h.i = ay - (y + pad) - obj->boxHalfH;
#endif
                obj->y.h.frac = 0;
                other->hitFlag = 1;
                if (dx > 0) {
                    other->wallFlags = 0;
                } else {
                    other->wallFlags = 1;
                }
            }
        } else {
#ifndef VERSION_JP
            if (obj->state == 1 && obj->substate < 2 && (g_EvilPigsDefeated & 0x40)) {
                if (dy < 0) {
                    distance = -dy;
                } else {
                    distance = dy;
                }
                if (distance < 8) {
                    pad = 4;
                    if (other->y.h.i - (y - pad) < obj->y.h.i - (obj->boxH - obj->boxHalfH)) {
                        return 3;
                    }
                    other->hitFlag = 1;
                    other->velX2 = dx;
                    obj->y.h.i = other->y.h.i - (y - pad) + (obj->boxH - obj->boxHalfH);
                    if (dx < 0) {
                        obj->xRef->h.i -= y;
                    } else {
                        obj->xRef->h.i += y;
                    }
                    return 3;
                }
            }
#endif
            pad = 4;
#ifdef VERSION_JP
            v0 = yext - pad;
            if (other->y.h.i - v0 < obj->y.h.i - (obj->boxH - obj->boxHalfH)) {
#else
            if (other->y.h.i - (y - pad) < obj->y.h.i - (obj->boxH - obj->boxHalfH)) {
#endif
                return 3;
            }
            if (g_EvilPigsDefeated & 0x40) {
                if (sp_GroundHitThisFrame) {
#ifdef VERSION_JP
                    gap = obj->y.h.i - (other->y.h.i - (v0 = y - pad) + (obj->boxH - obj->boxHalfH));
#else
                    gap = obj->y.h.i - (other->y.h.i - (y - pad) + (obj->boxH - obj->boxHalfH));
#endif
                    if (dx > 0) {
                        base = *(u16 *)&other->xRef->h.i;
                        edge = base + vx;
                        current = obj->xRef->h.i;
                        ay = edge - current + 2;
                        if ((u16)ay >= 8) {
                            obj->xRef->h.i = current + gap;
                        } else {
                            obj->xRef->h.i = edge;
                        }
                    } else {
                        base = *(u16 *)&other->xRef->h.i;
                        edge = base - vx;
                        current = obj->xRef->h.i;
                        ay = current - edge + 2;
                        if ((u16)ay >= 8) {
                            obj->xRef->h.i = current - gap;
                        } else {
                            obj->xRef->h.i = edge;
                        }
                    }
                    return 3;
                }
#ifdef VERSION_JP
                obj->y.h.i = other->y.h.i - (v0 = y - pad) + (obj->boxH - obj->boxHalfH);
#else
                obj->y.h.i = other->y.h.i - (y - pad) + (obj->boxH - obj->boxHalfH);
                other->velX2 = dx;
                other->hitFlag = 1;
#endif
                if (obj->velY2 < 0) {
                    obj->velY2 = 0;
                }
            } else {
#ifdef VERSION_JP
                obj->y.h.i = other->y.h.i - (v0 = y - pad) + (obj->boxH - obj->boxHalfH);
#else
                obj->y.h.i = other->y.h.i - (y - pad) + (obj->boxH - obj->boxHalfH);
#endif
                other->hitFlag = 1;
                if (dx < 0) {
                    other->wallFlags = 0;
                } else {
                    other->wallFlags = 1;
                }
            }
        }
    } else {
#ifdef VERSION_JP
        pad = 12;
        otherX = other->xRef->h.i;
        if (otherX + x < obj->xRef->h.i) {
            if (otherX + (x + pad) < obj->xRef->h.i - (obj->boxW - obj->boxHalfW)) {
                return 3;
            }
            if (g_EvilPigsDefeated & 0x40) {
                obj->xRef->h.i = otherX + (x + pad) + (obj->boxW - obj->boxHalfW);
                if (obj->velY2 > 0x300) {
                    obj->velY2 = 0x300;
                }
            } else {
                obj->xRef->h.i = otherX + (x + pad) + (obj->boxW - obj->boxHalfW);
                other->hitFlag = 1;
                if ((u16)angle > 2048) {
                    v0 = dy << 16;
                    if (v0 < 0) {
                        other->wallFlags = 1;
                    } else {
                        other->wallFlags = 0;
                    }
                } else {
                    v0 = dy << 16;
                    if (v0 > 0) {
                        other->wallFlags = 0;
                    } else {
                        other->wallFlags = 1;
                    }
                }
            }
        } else if (g_EvilPigsDefeated & 0x40) {
            if (otherX + (x - pad) > obj->xRef->h.i + obj->boxHalfW) {
                return 3;
            }
            obj->xRef->h.i = otherX + (x - pad) - obj->boxHalfW;
            if (obj->velY2 > 0x300) {
                obj->velY2 = 0x300;
            }
        } else {
            if (otherX + (x - pad) > obj->xRef->h.i + obj->boxHalfW) {
                return 3;
            }
            obj->xRef->h.i = otherX + (x - pad) - obj->boxHalfW;
            other->hitFlag = 1;
            if ((u16)angle > 2048) {
                v0 = dy << 16;
                if (v0 > 0) {
                    other->wallFlags = 1;
                } else {
                    other->wallFlags = 0;
                }
            } else {
                v0 = dy << 16;
                if (v0 < 0) {
                    other->wallFlags = 0;
                } else {
                    other->wallFlags = 1;
                }
            }
        }
#else
        y = 16;
        if (obj->hitFlag) {
            if (dx < 0) {
                distance = -dx;
            } else {
                distance = dx;
            }
            if (distance < 10) {
                y = 4;
            }
        }
        otherX = other->xRef->h.i;
        if (otherX + x < obj->xRef->h.i) {
            if (otherX + y + x < obj->xRef->h.i - (obj->boxW - obj->boxHalfW)) {
                return 3;
            }
            if (g_EvilPigsDefeated & 0x40) {
                other->velX2 = dx;
                other->hitFlag = 1;
                obj->xRef->h.i = x + (other->xRef->h.i + y) + (obj->boxW - obj->boxHalfW);
                if (obj->velY2 > 0x300) {
                    obj->velY2 = 0x300;
                }
            } else {
                obj->xRef->h.i = x + (otherX + y) + (obj->boxW - obj->boxHalfW);
                other->hitFlag = 1;
                if ((u16)angle > 2048) {
                    if (dy < 0) {
                        other->wallFlags = 1;
                    } else {
                        other->wallFlags = 0;
                    }
                } else if (dy > 0) {
                    other->wallFlags = 0;
                } else {
                    other->wallFlags = 1;
                }
            }
        } else {
            if (otherX - y + x > obj->xRef->h.i + obj->boxHalfW) {
                return 3;
            }
            if (g_EvilPigsDefeated & 0x40) {
                obj->xRef->h.i = x + (otherX - y) - obj->boxHalfW;
                other->velX2 = dx;
                other->hitFlag = 1;
                if (obj->velY2 > 0x300) {
                    obj->velY2 = 0x300;
                }
            } else {
                obj->xRef->h.i = x + (otherX - y) - obj->boxHalfW;
                other->hitFlag = 1;
                if ((u16)angle > 2048) {
                    if (dy > 0) {
                        other->wallFlags = 1;
                    } else {
                        other->wallFlags = 0;
                    }
                } else if (dy < 0) {
                    other->wallFlags = 0;
                } else {
                    other->wallFlags = 1;
                }
            }
        }
#endif
    }
    /* The caller ignores the return value on contact. */
}

/* Process the current angle and also its perpendicular for subtypes one and two. */
void x10_ProcessAnglePerpendicularSubtypesOne(Obj *first, Obj *second) {
    /* A byte view keeps the subtype argument separate from the switch load. */
    switch (((u8 *)second)[3]) {
    case 0:
        x10_ObjRotSegRecordContact(first, second, 0, second->originX);
        return;
    case 1:
    case 2:
        x10_ObjRotSegRecordContact(first, second, second->subtype, second->originX);
        x10_ObjRotSegRecordContact(first, second, 2, (second->originX + 0x400) & 0xFFF);
        return;
    }
    x10_ObjRotSegRecordContact(first, second, 2, second->originX);
}

#ifdef VERSION_JP
#define OBJ_PADE4_4(o) (*(s16 *)((u8 *)(o) + 0xD8))
#define OBJ_PADE4_6(o) (*(s16 *)((u8 *)(o) + 0xDA))
#else
#define OBJ_PADE4_4(o) (*(s16 *)&(o)->padE4[4])
#define OBJ_PADE4_6(o) (*(s16 *)&(o)->padE4[6])
#endif

/* Test contact with the rotating segment and save the attachment offsets. */
s32 x10_SegmentAttach(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Preserve the offsets in s3 and s6 across the trig calls. Widen them
       into v1 for multiplication so GCC keeps the original offsets. */
    register s16 dx __asm__("$19"), dy __asm__("$22");
    register s32 delta __asm__("$3");
    /* Keep the quotient in v0 before saving the point in s7. Reuse v0
       for the final offset so the adjustment leaves the point intact. */
    register s32 x __asm__("$2");
    register s16 offset __asm__("$2");
    register s16 point __asm__("$23");
    s16 rx, ry, ay;
    s16 vx, vy, ax, distance, y;
    s16 axis;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return 0;
    }
    rx = OBJ_PADE4_4(obj) - other->xRef->h.i;
    ay = other->boxHalfW;
    ax = ay + rx;
    dx = rx;
    if ((u16)ax > other->boxW) {
        return 0;
    }
    ry = OBJ_PADE4_6(obj) - other->y.h.i;
    ay += ry;
    dy = ry;
    if ((u16)ay > other->boxW) {
        return 0;
    }

    /* Only modes zero through two supply the segment vector. */
    switch (mode) {
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 0;
        }
        /* fall through */
    case 0:
        vx = (rcos(angle) * other->boxHalfW) >> 12;
        vy = (rsin(angle) * other->boxHalfW) >> 12;
        break;
    }

    ax = vx;
    ay = vy;
    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    axis = ax < ay;
    if (!ax) {
        axis = 3;
    } else if (!ay) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        delta = dx;
        y = delta * vy / vx;
        break;
    case 1:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        delta = dy;
        x = delta * vx / -vy;
        point = x;
        break;
    case 2:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        y = 0;
        break;
    case 3:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        point = 0;
        break;
    }
    if (!(axis & 1)) {
        ay = OBJ_PADE4_6(obj) - (other->y.h.i - y) + 4;
        if ((u16)ay > 8) {
            return 0;
        }
        distance = ax - distance;
        if ((u16)distance > 28) {
            return 0;
        }
        switch (mode) {
        case 0:
            if (dx < 0) {
                if (obj->dirFlags & 1) {
                    return 0;
                }
            } else if (!(obj->dirFlags & 1)) {
                return 0;
            }
            break;
        case 1:
        case 2:
            if (vx < 0) {
                if (obj->dirFlags & 1) {
                    return 0;
                }
            } else if (!(obj->dirFlags & 1)) {
                return 0;
            }
            break;
        }
        obj->contactState = 9;
        if (!mode && dx <= 0) {
            obj->workB = -vx;
        } else {
            obj->workB = vx;
        }
        obj->workC = -y + 16;
        obj->velY2 = 0;
        other->velX2 = dx;
        other->hitFlag = 1;
        other->limitY = mode;
        sp_ScanCount = 0;
        sp_ContactObj = other;
        return 1;
    }
    ax = (obj->dirFlags & 1) ? 8 : -8;
    if (obj->xRef->h.i + ax > other->xRef->h.i + point) {
        if (obj->contactState == 8) {
            ax = OBJ_PADE4_4(obj) - (other->xRef->h.i + point) + 19;
            if ((u16)ax >= 36) {
                return 0;
            }
            distance = ay - distance;
            if ((u16)distance < 8) {
                return 0;
            }
        } else {
            ax = OBJ_PADE4_4(obj) - (other->xRef->h.i + point) + 11;
            if ((u16)ax >= 20) {
                return 0;
            }
            distance = ay - distance;
            if ((u16)distance < 16) {
                return 0;
            }
        }
        offset = point + 8;
    } else {
        if (obj->contactState == 8) {
            ax = OBJ_PADE4_4(obj) - (other->xRef->h.i + point) + 16;
            if ((u16)ax >= 36) {
                return 0;
            }
        } else {
            ax = OBJ_PADE4_4(obj) - (other->xRef->h.i + point) + 8;
            if ((u16)ax >= 20) {
                return 0;
            }
        }
        distance = ay - distance;
        if ((u16)distance < 8) {
            return 0;
        }
        offset = point - 8;
    }
    /* Keep the vertical offset store ahead of the horizontal one. */
    do {
        obj->workC = dy;
    } while (0);
    obj->workB = offset;
    other->hitFlag = 1;
    if (dx > 0) {
        dx += 10;
    } else if (dx < 0) {
        dx -= 10;
    }
    other->velX2 = dx;
    other->limitY = mode;
    obj->velY2 = 0;
    obj->contactState = 8;
    sp_ScanCount = 0;
    sp_ContactObj = other;
    return 1;
}

/* Gate the subtype check on progress and retry at a quarter turn if needed. */
s32 x10_GateSubtypeCheckOnProg(Obj *first, Obj *second) {
    if (!(g_EvilPigsDefeated & 0x40)) {
        return 0;
    }
    switch (second->subtype) {
    case 0:
        return x10_SegmentAttach(first, second, 0, second->originX);
    case 1:
    case 2:
        if (x10_SegmentAttach(first, second, 1, second->originX)) {
            return 1;
        }
        return x10_SegmentAttach(first, second, 2, (second->originX + 0x400) & 0xFFF);
    default:
        return x10_SegmentAttach(first, second, 2, second->originX);
    }
}

extern u8 x10_dirAngleTable[];

/* Test contact against a rotated segment and set the direction and strength of its response. */
s32 x10_SegmentContact(Obj *a, Obj *b, s32 subtype, s32 angle) {
    /* Keep the angle in s3 and subtype in s6 across the two trig calls. */
    register s32 theta asm("s3") = angle;
    register s32 kind asm("s6") = subtype;
    s16 dx, dy;
    s16 x, y, width, height, distance;
    s32 base;
    /* Use v0 for the angle shift and subtype mask so the saved values stay intact. */
    register s32 scaled asm("v0");
    s16 offset;
    s16 axis;
    s32 result;
    u16 direction;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    width = b->boxHalfW + dx;
    if ((u16)width > b->boxW) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->boxHalfW + dy;
    if ((u16)height > b->boxW) {
        return 0;
    }
    /* Only subtypes 0 through 2 initialize the projected coordinates. */
    switch ((u8)kind) {
    case 1:
    case 2:
        /* Reuse width for the quadrant to preserve the register used by the bounds tests. */
        base = dy < 0 ? 3072 : 0;
        width = base;
        if (dx > 0) {
            width = base - 1024;
            if (!base) {
                width = 1024;
            }
        }
        if ((u32)(((u16)(theta - width) & 4095) - 1536) > 1792) {
            return 0;
        }
        /* fall through */
    case 0:
        x = rcos(theta) * b->boxHalfW >> 12;
        y = rsin(theta) * b->boxHalfW >> 12;
        break;
    }
    width = x;
    height = y;
    if (width < 0) {
        width = -width;
    }
    if (height < 0) {
        height = -height;
    }
    axis = width < height;
    if (width == 0) {
        axis = 3;
    } else if (height == 0) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        distance = dx;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance > width) {
            return 0;
        }
        offset = b->y.h.i - dx * y / x;
        offset = a->y.h.i - offset + 6;
        height = a->boxHalfH + offset;
        if ((u16)height > a->boxH + 12) {
            return 0;
        }
        break;
    case 1:
        distance = dy;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance > height) {
            return 0;
        }
        offset = b->xRef->h.i - dy * x / y;
        offset = a->xRef->h.i - offset + 6;
        width = a->boxHalfW + offset;
        if ((u16)width > a->boxW + 12) {
            return 0;
        }
        break;
    case 2:
        offset = a->y.h.i - b->y.h.i + 6;
        height = a->boxHalfH + offset;
        if ((u16)height > a->boxH + 12) {
            return 0;
        }
        break;
    case 3:
        offset = a->xRef->h.i - b->xRef->h.i + 6;
        width = a->boxHalfW + offset;
        if ((u16)width > a->boxW + 12) {
            return 0;
        }
        break;
    }
    scaled = theta >> 4;
    direction = scaled & 255;
    scaled = (u8)kind;
    if (!scaled) {
        if (axis & 1) {
            if (y <= 0) {
                if (dy < 0) {
                    direction = (direction + 128) & 255;
                }
            } else if (dy > 0) {
                direction = (direction + 128) & 255;
            }
        } else {
            if (x > 0) {
                if (dx < 0) {
                    direction = (direction + 128) & 255;
                }
            } else if (dx > 0) {
                direction = (direction + 128) & 255;
            }
        }
    }
    if ((u8)(x10_dirAngleTable[a->dirFlags & 7] - direction) < 128) {
        b->velX = 1536;
    } else {
        b->velX = -1536;
    }
    result = Contact_MapReaction((u8 *)a, (u8 *)b);
    if (result) {
        if (result >= 4) {
            if (b->velX > 0) {
                b->velX += 1024;
            } else {
                b->velX -= 1024;
            }
        } else if (result >= 2) {
            if (b->velX > 0) {
                b->velX += 512;
            } else {
                b->velX -= 512;
            }
        }
        Sound_PlayGetChannel(5);
        Effect_Spawn(1, a->x.h.i, a->y.h.i, a->z.h.i);
    }
    sp_ScanCount = 0;
    return 1;
}

/* Try the quarter-turn check only when the first check returns zero. */
void x10_TryQuarterTurnCheckFirst(Obj *first, Obj *second) {
    switch (second->subtype) {
    case 0:
        x10_SegmentContact(first, second, 0, second->originX);
        break;
    case 1:
    case 2:
        if (!x10_SegmentContact(first, second, second->subtype, second->originX)) {
            x10_SegmentContact(first, second, 2, (second->originX + 0x400) & 0xFFF);
        }
        break;
    default:
        x10_SegmentContact(first, second, 2, second->originX);
        break;
    }
}

s32 Contact_TestBoxOverlapB(u8 *, u8 *);

/* Run the hit reaction when the object-pair check succeeds. */
void x10_ContactOverlapBApplyResponse(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapB(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
    }
}

/* Choose the next substate and reset the secondary substate for state 10. */
void x10_ChooseNextSubstateResetSecondary(Obj *obj) {
    u8 state = obj->substate;
    u8 next;

    if (state == 4 || state == 0x41) {
        next = 0x41;
    } else if (state == 10) {
        obj->substate = 4;
        obj->substate2 = 3;
        return;
    } else {
        next = 0x3F;
    }
    obj->substate = next;
}
