#include "common.h"

#ifdef VERSION_JP
#define X01_HOLD_PTR(o) (*(Obj **)((u8 *)(o) + 0xD4))
#define X01_PROJ_X(o) (*(s16 *)((u8 *)(o) + 0xD8))
#define X01_PROJ_Y(o) (*(s16 *)((u8 *)(o) + 0xDA))
#define X01_PROJ_XU(o) (*(u16 *)((u8 *)(o) + 0xD8))
#define X01_PROJ_YU(o) (*(u16 *)((u8 *)(o) + 0xDA))
#define X01_BTN_UD 0x5000
#define X01_BTN_UP 0x1000
#define X01_BTN_DOWN 0x4000
#define X01_BTN_LEFT 0x8000
#define X01_BTN_RIGHT 0x2000
#else
#define X01_HOLD_PTR(o) (*(Obj **)(o)->padE4)
#define X01_PROJ_X(o) (*(s16 *)&(o)->padE4[4])
#define X01_PROJ_Y(o) (*(s16 *)&(o)->padE4[6])
#define X01_PROJ_XU(o) (*(u16 *)((u8 *)(o) + 0xE8))
#define X01_PROJ_YU(o) (*(u16 *)((u8 *)(o) + 0xEA))
#define X01_BTN_UD 0x50
#define X01_BTN_UP 0x10
#define X01_BTN_DOWN 0x40
#define X01_BTN_LEFT 0x80
#define X01_BTN_RIGHT 0x20
#endif

s32 Contact_TestBoxOverlapB(u8 *, u8 *);
extern s16 Contact_ResolveHorizOrTop(void *, void *);

typedef struct {
    s16 value[12];
} LinkSteps;
void x01_OnBtnPressResetMove(Obj *);
extern LinkSteps x01_linkSteps;

/* Follow a rotating link, move up or down and switch sides on input. */
void x01_FollowRotLinkMoveUp(Obj *obj) {
    LinkSteps steps = x01_linkSteps;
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
        obj->interactFlag = 0;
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
        x01_OnBtnPressResetMove(obj);
        break;
    case 3:
        Anim_Tick(obj);
        if (!(g_PadHeld[0] & X01_BTN_UD)) {
#ifdef VERSION_JP
            obj->anim = g_PlayerLandAnim;
            Anim_Step(obj, 0);
            *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
            *(u16 *)(g_PlayerWork + 0x28) = 0xFFFF;
            *(u16 *)(g_PlayerWork + 0x2A) = 0xFFFF;
            obj->velY2 = 0;
            if (obj->dirFlags & 1) {
                if (sp_PadPressed & X01_BTN_LEFT) {
                    g_PlayerWork[4] = 1;
                    g_LinkedObj->hitFlag = 4;
                    Sound_Play(30, 8);
                    *(s16 *)(g_PlayerWork + 0x10) = -((g_LinkedObj->boxW << 8) / 24);
                    obj->substate2++;
                }
            } else if (sp_PadPressed & X01_BTN_RIGHT) {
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
            if (g_PadHeld[0] & X01_BTN_UP) {
                if (g_LinkedObj->y.h.i - g_LinkedObj->originZ - 16 < obj->y.h.i) {
                    obj->y.w -= 0x18000;
                }
            } else {
                obj->y.w += 0x28000;
            }
        }
#else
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
                    obj->anim = g_PlayerSlideAnim;
                    Anim_Step(obj, 0);
                    g_PlayerWork[4] = 1;
                    g_LinkedObj->hitFlag = 4;
                    Sound_Play(30, 8);
                    *(s16 *)(g_PlayerWork + 0x10) = -((g_LinkedObj->boxW << 8) / 24);
                    obj->substate2++;
                }
            } else if (sp_PadPressed & 0x20) {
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
            register Obj *found asm("a0") = (Obj *)Contact_ProbeAheadAndDispatch(obj, 0);

            if (!found) {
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
                g_LinkedObj = found;
                obj->groundState = 2;
                obj->velX = 0;
                obj->velY = 0;
                obj->velX2 = 0;
                obj->velY2 = 0;
                obj->rotX = 0;
                obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
                obj->rot = 0;
                obj->timer = 10;
                g_PlayerWork[4] = 0;
                obj->substate = 2;
                obj->substate2 = 3;
                break;
            }
            g_LinkedObj = found;
            {
                s32 angle = ((u32)found->rot + 1024) & 4095;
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
            obj->groundState = 2;
            obj->velX = 0;
            obj->velY = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            common_ClearHudActionState(obj);
            g_PlayerWork[4] = 0;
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
        x01_OnBtnPressResetMove(obj);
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
                {
                    s32 angle = ((u32)link->rot + 1024) & 4095;
                    s32 x = (rcos(angle) * (s16)obj->workC) >> 12;
                    s32 sine = rsin(angle);
                    s32 y = sine * (s16)obj->workC;
                    Obj *reference = g_LinkedObj;

                    obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->workB + reference->originX;
                    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
                }
            } while (0);
            {
                /* Set both arguments before loading the animation address. */
                register Obj *target __asm__("$4") = obj;
                register s32 index __asm__("$5") = 0;
                obj->anim = g_PlayerLandAnim;
                Anim_Step(target, index);
            }
            obj->substate2 = 1;
            obj->velY2 = 0;
            obj->rotX = 0;
            obj->rotY = 0;
            g_PlayerWork[4] = 0;
        }
        break;
    }
}

#ifndef VERSION_JP
/* Select an offset from the held object's angle and report contact. */
s16 x01_SelectOffsetHeldObjsAngle(Obj *obj) {
    /* Keep the selected angle in s0 across both trig calls, separate from opposite. */
    register s32 angle __asm__("$16") = g_LinkedObj->rot;
    s32 opposite = (angle + 2048) & 4095;
    s32 contact = 0;

    switch (g_LinkedObj->limitY) {
    case 0:
        if (obj->dirFlags & 1) {
            angle &= 4095;
            obj->workB = rcos(angle) * (g_LinkedObj->boxHalfW - 12) >> 12;
            obj->workC = -(rsin(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
            if (opposite < 1536) {
                obj->hitFlag = 1;
                contact = 1;
            }
        } else {
            angle = opposite;
            obj->workB = rcos(angle) * (g_LinkedObj->boxHalfW - 12) >> 12;
            obj->workC = -(rsin(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
            if (angle > 2560) {
                obj->hitFlag = 1;
                contact = 1;
            }
        }
        break;
    case 1:
        angle &= 4095;
        obj->workB = rcos(angle) * (g_LinkedObj->boxHalfW - 12) >> 12;
        obj->workC = -(rsin(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
        break;
    case 2:
        angle = (angle + 1024) & 4095;
        obj->workB = rcos(angle) * (g_LinkedObj->boxHalfW - 12) >> 12;
        obj->workC = -(rsin(angle) * (g_LinkedObj->boxHalfW - 12)) >> 12;
        if (opposite > 3584) {
            obj->hitFlag = 1;
            contact = 1;
        }
        break;
    }
    g_LinkedObj->hitFlag = 1;
    return contact;
}
#endif

s32 x01_ObjRotSegRecordContact(Obj *, Obj *, u8, s32);
s32 x01_ReturnPairCheckResultRetrying(Obj *, Obj *);

/* Climb a rotating segment and release on contact loss or a button press. */
void x01_ClimbRotSegReleaseOn(Obj *obj) {
    /* The segment mode must be 0, 1 or 2 to initialize both coordinates. */
    s16 y, bound;
    s32 x;
    /* Preserve the offsets across the sine and cosine calls, with the
     * current sine result in v0 until the next projection starts. */
    register s32 dx asm("s0");
    register s32 offset asm("s2");
    register s32 sine asm("v0");
    s32 sideY;
    register Obj *pivot asm("v1");
    register s32 trigAngle asm("a0");
    s32 cosine;
    s32 side;
    register s32 direction asm("s1");
    s32 initial;
    s32 center;
    s32 angle;
    s32 shifted;
    s32 oppositeX;
    s32 oppositeY;
    register s32 phase asm("v1");
    Obj *other, *target;
    u16 pressed;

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
        obj->xRef->h.i = center + ((obj->dirFlags & 1) ? 8 : -8);
        obj->y.h.i = g_LinkedObj->y.h.i + obj->workC + 8;
        Sound_Play2(4, 127);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        switch (g_LinkedObj->limitY) {
        case 0:
        case 1:
            initial = g_LinkedObj->rot;
            if (initial < 2048) {
                y = rsin(initial & 4095) * (g_LinkedObj->boxHalfW - 36) >> 12;
            } else {
                y = -(rsin(initial & 4095) * (g_LinkedObj->boxHalfW - 36)) >> 12;
            }
            break;
        case 2:
            initial = (g_LinkedObj->rot + 1024) & 4095;
            if (initial < 2048) {
                y = rsin(initial) * (g_LinkedObj->boxHalfW - 36) >> 12;
            } else {
                y = -(rsin(initial) * (g_LinkedObj->boxHalfW - 36)) >> 12;
            }
            break;
        }
        if (*(s16 *)(g_PlayerWork + 2)) {
            obj->y.w += 0x10000;
        }
        *(s16 *)(g_PlayerWork + 2) = 1;
        if (!(g_PadHeld[0] & X01_BTN_UD)) {
            common_SetHudAnimIfChanged(obj, 12);
        } else if (g_PadHeld[0] & X01_BTN_UP) {
            common_SetHudAnimIfChanged(obj, 45);
            obj->y.w -= 0x18000;
            Coll_ProbeSurfaceBelow((u8 *)obj, (s16)(obj->xRef->h.i + ((obj->dirFlags & 1) ? -4 : 4)),
                          (s16)(obj->y.h.i - 21));
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
        } else if (g_PadHeld[0] & X01_BTN_DOWN) {
            common_SetHudAnimIfChanged(obj, 12);
            if (!(sp_FrameCount & 15)) {
                Sound_Play(29, 0);
            }
            obj->y.w += 0x18000;
        }
        switch (g_LinkedObj->limitY) {
        case 1:
            x01_ObjRotSegRecordContact(obj, g_LinkedObj, 2, (g_LinkedObj->rot + 1024) & 4095);
            break;
        case 2:
            x01_ObjRotSegRecordContact(obj, g_LinkedObj, 1, g_LinkedObj->rot);
            break;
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
        bound = g_LinkedObj->y.h.i - y;
        if (obj->y.h.i <= bound) {
            obj->y.h.i = bound;
        }
        /* Keep the two facing paths separate through the angle adjustment.
         * Narrowing the angle after the X step preserves the load order. */
        pivot = g_LinkedObj;
        switch (pivot->limitY) {
        case 0:
        case 1:
            angle = pivot->rot;
            if (obj->dirFlags & 1) {
                obj->xRef->h.i -= 4;
                do {
                    x = (s16)angle;
                } while (0);
                if (x >= 2048) {
                    obj->rot = ((x + 1024) >> 4) & 255;
                    side = x + 3072;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
                    cosine = rcos(side);
                    trigAngle = side;
                    dx = cosine * 8;
                    dx >>= 12;
                    sine = rsin(trigAngle);
                    phase = angle & 4095;
                    direction -= phase;
                    trigAngle = direction;
                    offset = sine * 8;
                    offset >>= 12;
                    x = dx + (-(rcos(trigAngle) * 8) >> 12);
                    y = offset + (-(rsin(direction) * 8) >> 12);
                    break;
                } else {
                    obj->rot = ((x + 3072) >> 4) & 255;
                    side = x + 1024;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
                    goto projectOpposite;
                }
            } else {
                obj->xRef->h.i += 4;
                do {
                    x = (s16)angle;
                } while (0);
                if (x > 2048) {
                    direction = 4096;
                    dx = x + 1024;
                    obj->rot = (dx >> 4) & 255;
                    dx &= 4095;
                    side = direction - dx;
                    cosine = rcos(side);
                    trigAngle = side;
                    dx = cosine * 8;
                    dx >>= 12;
                    sine = rsin(trigAngle);
                    phase = angle & 4095;
                    direction -= phase;
                    trigAngle = direction;
                    offset = sine * 8;
                    offset >>= 12;
                    x = dx + (-(rcos(trigAngle) * 8) >> 12);
                    y = offset + (-(rsin(direction) * 8) >> 12);
                    break;
                } else {
                    goto lowAngle;
                }
            }
        case 2:
            shifted = (pivot->rot + 1024) & 4095;
            if (obj->dirFlags & 1) {
                obj->xRef->h.i -= 4;
                x = shifted;
                if (x >= 2048) {
                    obj->rot = ((x + 1024) >> 4) & 255;
                    side = x + 3072;
                    goto projectPerpendicular;
                } else {
                    obj->rot = ((x + 3072) >> 4) & 255;
                    side = shifted + 1024;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
                    goto projectOpposite;
                }
            } else {
                obj->xRef->h.i += 4;
                x = shifted;
                if (x <= 2048) {
lowAngle:
                    dx = x + 3072;
                    obj->rot = (dx >> 4) & 255;
                    side = dx;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
projectOpposite:
                    cosine = rcos(side);
                    trigAngle = side;
                    offset = cosine * 8;
                    offset >>= 12;
                    sideY = (rsin(trigAngle) * 8) >> 12;
                    direction -= ((x + 2048) & 4095);
                    oppositeX = -(rcos(direction) * 8) >> 12;
                    x = offset + oppositeX;
                    oppositeY = -(rsin(direction) * 8) >> 12;
                    y = sideY + oppositeY;
                    break;
                }
                dx = x + 1024;
                obj->rot = (dx >> 4) & 255;
                side = dx;
            }
projectPerpendicular:
            side &= 4095;
            direction = 4096;
            side = direction - side;
            cosine = rcos(side);
            trigAngle = side;
            dx = cosine * 8;
            dx >>= 12;
            sine = rsin(trigAngle);
            direction -= x;
            trigAngle = direction;
            offset = sine * 8;
            offset >>= 12;
            x = dx + (-(rcos(trigAngle) * 8) >> 12);
            y = offset + (-(rsin(direction) * 8) >> 12);
            break;
        }
        /* Keep the projected X pointer in v0 and the release pointer in a0. */
        target = g_LinkedObj;
        {
            register Fix32 *projectPos asm("v0") = obj->xRef;
            X01_PROJ_X(obj) = projectPos->h.i + x;
            X01_PROJ_Y(obj) = obj->y.h.i + y;
        }
        if (!x01_ReturnPairCheckResultRetrying(obj, target)) {
            obj->xRef->h.i += (obj->dirFlags & 1) ? 4 : -4;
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
            obj->rotY = (obj->dirFlags & 1) ? 240 : 16;
            obj->timer = 10;
            obj->substate = 2;
            obj->rot = 0;
            obj->substate2 = 3;
#else
            common_ClearHudActionState(obj);
            obj->substate = 2;
            obj->substate2 = 3;
#endif
            break;
        }
        other = g_LinkedObj;
        obj->xRef->h.i = other->xRef->h.i + obj->workB - x;
        obj->y.h.i = other->y.h.i + obj->workC - y;
        break;
    }
    pressed = sp_PadPressed;
    if (pressed & sp_BtnJump) {
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        obj->throwAngle = 0;
        obj->groundState = 1;
        obj->contactState = 0;
        *(s16 *)(g_PlayerWork + 2) = 0;
        {
            register Fix32 *pos asm("a0") = obj->xRef;
            s32 current = pos->h.i;
            s32 dest = (obj->dirFlags & 1) ? current + 16 : current - 16;
            /* Store the release position before testing the other buttons. */
            do {
                pos->h.i = dest;
            } while (0);
        }
        if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm)) {
            obj->eventFlag = 1;
        }
        obj->substate = 2;
        obj->substate2 = 0;
    }
}

/* Check for a launch input, then return to movement as speed falls or contact changes. */
void x01_CheckLaunchInputReturnMove(Obj *obj) {
    u16 pressed;

    switch (obj->substate2) {
    case 0:
        common_InitSlideSpeedClamp(obj);
        /* fall through */
    case 1:
        common_SlideHighSpeedTurnSfx(obj);
        common_ApplySpeedAdjustClamp(obj);
        common_MoveWithWindDrift(obj);
        if (!obj->groundAttr) {
            if (g_PlayerWork[8] == obj->dirFlags) {
                obj->groundState = 1;
                obj->rotY = -512;
#ifndef VERSION_JP
                obj->substate = 30;
#endif
                obj->interactFlag = 0;
                obj->substate2 = 2;
            } else {
                g_PlayerWork[8] = 0;
                obj->groundState = 0;
                obj->rotY = 0;
                obj->interactFlag = 0;
                obj->substate = 1;
                obj->substate2 = 0;
            }
        } else if (obj->ceilingHitSide >= 2) {
            obj->groundState = 1;
            obj->rotY = -256;
            obj->interactFlag = 0;
            if (obj->ceilingHitSide & 6) {
                obj->moveSpeed = 0;
                obj->velX = 0;
                obj->velY = 0;
                obj->velX2 = 0;
                obj->velY2 = 0;
            }
#ifndef VERSION_JP
            obj->substate = 30;
#endif
            obj->substate2 = 2;
        }
        common_ContactResponseOrFall(obj);
        pressed = sp_PadPressed;
        if (pressed & sp_BtnJump) {
#ifndef VERSION_JP
            /* Finish the input reset before checking the speed limits. */
            do {
                g_PlayerControlMode = 0;
            } while (0);
#endif
            if (obj->moveSpeed > 512) {
                obj->moveSpeed = 512;
            }
            if (obj->moveSpeed < -512) {
                obj->moveSpeed = -512;
            }
            obj->interactFlag = 0;
            obj->groundState = 1;
            if ((g_AbilityFlags & 64) && (g_PadHeld[0] & sp_BtnConfirm)) {
                obj->eventFlag = 1;
            }
            obj->substate = 2;
            obj->substate2 = 0;
        }
        if (((Obj *)g_PlayerWork)->animTimer < 4) {
            obj->rot = (-obj->slopeAngle * 4) & 255;
        }
        if (obj->interactFlag) {
#ifndef VERSION_JP
            if (!(sp_FrameCount & 3)) {
                Pad_StartVibration(0, 0, 255, 2);
            }
#endif
            if (!(sp_FrameCount & 7)) {
                common_SpawnShortAreaEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 0);
            }
        }
        break;
    case 2:
        common_DecelHorizFourBands(obj);
        Obj_SetVelocityFromAngle2(obj, (s16)obj->workA, obj->moveSpeed);
        Obj_ApplyVelocity(obj);
        if (!obj->moveSpeed) {
            g_PlayerWork[8] = 0;
            obj->groundState = 0;
            obj->rotY = 0;
            obj->interactFlag = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        if (obj->groundAttr) {
            obj->moveTable = g_MoveTableBounceB;
#ifndef VERSION_JP
            obj->substate = 30;
#endif
            obj->actionId = 0;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->brightness = 0;
            obj->substate2 = 1;
        }
        common_ContactResponseOrFall(obj);
        break;
    }
    common_SetRotFromIndexTable(obj, 1);
}

/* Follow the falling item with the camera and scatter effects until landing. */
void x01_FollowFallingItemCamScatter(Obj *obj) {
    Obj *effect;

    switch (obj->state) {
    case 0:
        Item_InitFromDesc(obj);
        obj->velY = 0;
        if (obj->velX) {
            obj->substate = 2;
        } else {
            obj->substate = 0;
        }
        obj->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->velY += 16;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY * 256;
            sp_CamTargetX = obj->xRef->w;
            sp_CamTargetY = obj->y.w;
            if (obj->hitFlag || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                obj->timer = 30;
                obj->substate++;
            } else {
                effect = Actor_AllocEffect();
                if (effect) {
                    effect->active = 1;
                    effect->type = OBJ_EFFECT_RANDOM_BURST;
                    effect->subtype = 1;
                    effect->variant = ((u8)sp_FrameCount + sp_LoopIdx) & 3;
                    effect->xRef->w = obj->xRef->w;
                    effect->y.w = obj->y.w;
                    effect->xRef2->w = obj->xRef2->w;
                    if (sp_FrameCount & 1) {
                        effect->xRef->w += (Rand() & 15) << 16;
                    } else {
                        effect->xRef->w -= (Rand() & 15) << 16;
                    }
                }
            }
            break;
        case 1:
            if (!--obj->timer) {
                g_FadeMode = 4;
                obj->substate++;
            }
            break;
        case 2:
            if (obj->inView) {
                obj->y.h.i += 2;
                Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8);
            }
            break;
        }
        break;
    case 2:
        AreaFlags_Set(obj->brightness);
        g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Spawn item 19 at the supplied integer coordinates with the requested X velocity. */
void x01_SpawnItem19(Fix32 *position, u8 variant, s16 velocity) {
    Obj *child = (Obj *)Actor_AllocItem();

    if (child != NULL) {
        child->active = 1;
        child->type = OBJ_ITEM_SCATTER_DROP;
        child->subtype = 19;
        child->variant = 0x80;
        child->depth = g_ItemDescs[g_ItemDescIds[child->subtype]][3];
        child->dirFlags = 0;
        child->brightness = variant;
        child->xRef->w = position[0].h.i * 65536;
        child->y.w = position[1].h.i * 65536;
        child->xRef2->w = position[2].h.i * 65536;
        child->velX = velocity;
    }
}

/* Set up the model and bounds, then play the sound and add item 11 on activation. */
void x01_SetUpModelBoundsPlay(Obj *obj) {
    /* Read the model pointer twice and keep its base and offset apart from
       the bounds constants until the final pointer store. */
    register u8 *table asm("v0");
    u8 *volatile *model;
    u8 *base;
    s32 offset;

    switch (obj->state) {
    case 0:
        if (!g_EvLookAndSee) {
            model = (u8 *volatile *)&sp_ModelFile;
            table = *model;
            base = *model;
            offset = ((s32 *)table)[9];
            obj->interactFlag = 0;
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 8;
            obj->boxH = 16;
            obj->active = 1;
            obj->hitFlag = 0;
            obj->state++;
            *(u8 **)((u8 *)obj + 0xA0) = base + offset;
        } else {
            obj->state = 3;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        if (!g_EvLookAndSee) {
#ifdef VERSION_JP
            Audio_StartUncachedEntry(22, 0, 1);
#else
            Audio_StartUncachedEntry(22, 0, 0);
#endif
            Inventory_Add(11, 1, 1);
        }
        obj->state++;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

#ifndef VERSION_JP
/* Set the first object's state and the second object's flag when the pair check succeeds. */
void x01_SetFirstObjsStateSecond(u8 *a, u8 *b) {
    b[0x69] = 0;
    if ((s16)Contact_TestBoxOverlapA(a, b)) {
        a[0xA0] = 0x35;
        b[0x69] = 1;
    }
}
#endif

/* Link a contacted object, apply its hit reaction or award points based on player state. */
void x01_LinkContactedObjApplyHit(Obj *obj, Obj *other) {
    s16 hit = Contact_ClassifyWithMargin(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->actionId) {
    case 1:
        if (hit < 3) {
            if (other->subtype == 8) {
                if ((*(u32 *)&other->state & 0xFFFFFF) == 0x80301 && other->substate3 < 4) {
                    other->substate = 3;
                    other->substate2 = 0;
                    goto link;
                }
                if (!other->variant) {
                    (*(s16 *)other->child)--;
                }
                /* Keep the state writes in their subtype branches for scheduling. */
                other->subtype = 0;
                other->substate = 1;
            } else {
                other->substate = 1;
            }
            other->substate2 = 0;
            other->hitFlag = 0;
        link:
            other->active = 4;
            other->state = 2;
            other->dirFlags = obj->dirFlags & 1;
            X01_HOLD_PTR(obj) = other;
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
                obj->active = 2;
                obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        Sound_PlayGetChannel(7);
        common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
        other->limitY = obj->xRef->h.i > other->xRef->h.i;
        other->active = 2;
        other->state = 2;
        other->substate = 2;
        other->substate2 = 0;
        other->hitFlag = 0;
        break;
    }
}

/* Set the second object's hit state and facing after the collision check. */
void x01_SetSecondObjsHitState(Obj *obj, Obj *other) {
    if (other->subtype != 0) {
        s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

        if (hit != -1 && hit < 3) {
            other->active = 2;
            other->state = 2;
            other->scriptControl = 0;
            other->substate = 3;
            other->substate2 = 0;
            other->dirFlags = obj->dirFlags & 1;
        }
    }
}

/* Set the hit state and start the subtype-zero message when applicable. */
void x01_SetHitStateStartSubtype(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

    if (hit != -1 && hit < 3) {
        u8 subtype = other->subtype;

        other->active = 2;
        other->state = 2;
        other->scriptControl = 0;
        other->substate = 3;
        other->substate2 = 0;
        if (subtype == 0) {
            Text_AllocObject(0x12, 2);
        }
        other->dirFlags = obj->dirFlags & 1;
    }
}

/* Store whether the object-pair check succeeded in byte 0x6A. */
void x01_StoreObjPairCheckSucceeded(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)Contact_TestBoxOverlapA(a, b)) {
        b[0x6A] = 1;
    }
}

/* Start the marked hit reaction when the first object is ready. */
void x01_StartMarkedHitReactFirst(Obj *obj, Obj *other) {
    s32 hit = (s16)Contact_ClassifyWithMargin(obj, other);

    if (hit != -1 && hit < 3 && obj->actionId == 1) {
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        other->hitFlag = 0;
        X01_HOLD_PTR(obj) = other;
        obj->actionId = 2;
        Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

/* Separate the object from a rotating segment and record contact. */
s32 x01_ObjRotSegRecordContact(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Widen the offsets into v1 for the projection multiplies. */
    s16 dx, dy;
    register s32 delta __asm__("$3");
    s16 rx, ry;
#ifdef VERSION_JP
    u32 vx;
    s16 vy, ax, ay, distance, x, y;
    s16 axis;
    s16 otherX;
    s16 step, gap;
    u32 edge;
    u32 base;
#else
    /* Preserve the projected width in s6 for the edge tests. */
    register u32 vx __asm__("$22");
    s16 vy, ax, ay, distance, x, y;
    s16 axis;
    s16 otherX;
    s16 step, gap;
    /* Keep the unsigned base in v0 and the endpoint in a2. Otherwise
       GCC reloads the base into the endpoint register. */
    register u32 edge __asm__("$6");
    register u32 base __asm__("$2");
#endif
    s16 current;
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
#ifdef VERSION_JP
    case 0:
        vx = (u32)(rcos(angle) * other->boxHalfW) >> 12;
        vy = (rsin(angle) * other->boxHalfW) >> 12;
        break;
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
        vx = (u32)(rcos(angle) * other->boxHalfW) >> 12;
        vy = (rsin(angle) * other->boxHalfW) >> 12;
        break;
#else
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
#endif
    }

    ax = vx;
    ay = vy;
    if ((s16)vx < 0) {
        ax = -vx;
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
        y = delta * vy / (s16)vx;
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
        if (obj->y.h.i < other->y.h.i - y) {
            pad = 4;
            if (other->y.h.i - (y + pad) > obj->y.h.i + obj->boxHalfH) {
                return 3;
            }
            if (sp_GroundHitThisFrame) {
                if (dx > 0) {
                    obj->xRef->h.i = other->xRef->h.i + vx;
                } else {
                    obj->xRef->h.i = other->xRef->h.i - vx;
                }
                return 3;
            }
            obj->y.h.i = other->y.h.i - (y + pad) - obj->boxHalfH;
            obj->y.h.frac = 0;
            obj->velY2 = 0;
            obj->hitFlag = 1;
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
#ifndef VERSION_JP
            if (obj->state == 1 && obj->substate < 2) {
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
            if (other->y.h.i - (y - pad) < obj->y.h.i - (obj->boxH - obj->boxHalfH)) {
                return 3;
            }
            if (sp_GroundHitThisFrame) {
                gap = obj->y.h.i - (other->y.h.i - (y - pad) + (obj->boxH - obj->boxHalfH));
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
            obj->y.h.i = other->y.h.i - (y - pad) + (obj->boxH - obj->boxHalfH);
            if (obj->velY2 < 0) {
                obj->velY2 = 0;
            }
        }
    } else {
#ifdef VERSION_JP
        otherX = other->xRef->h.i;
        if (otherX + x < obj->xRef->h.i) {
            if (otherX + 12 + x < obj->xRef->h.i - (obj->boxW - obj->boxHalfW)) {
                return 3;
            }
            obj->xRef->h.i = x + (otherX + 12) + (obj->boxW - obj->boxHalfW);
            if (obj->velY2 > 0x300) {
                obj->velY2 = 0x300;
            }
        } else {
            if (otherX - 12 + x > obj->xRef->h.i + obj->boxHalfW) {
                return 3;
            }
            obj->xRef->h.i = x + (otherX - 12) - obj->boxHalfW;
            if (obj->velY2 > 0x300) {
                obj->velY2 = 0x300;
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
            obj->xRef->h.i = x + (otherX + y) + (obj->boxW - obj->boxHalfW);
            if (obj->velY2 > 0x300) {
                obj->velY2 = 0x300;
            }
        } else {
            if (otherX - y + x > obj->xRef->h.i + obj->boxHalfW) {
                return 3;
            }
            obj->xRef->h.i = x + (otherX - y) - obj->boxHalfW;
            if (obj->velY2 > 0x300) {
                obj->velY2 = 0x300;
            }
        }
#endif
    }
    /* The caller ignores the return value on contact. */
}

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void x01_UseOriginalAngleAddPerpendicular(Obj *first, Obj *second) {
    u8 subtype = second->subtype;

    if (!subtype) {
        x01_ObjRotSegRecordContact(first, second, 0, second->rot);
    } else {
        x01_ObjRotSegRecordContact(first, second, subtype, second->rot);
        x01_ObjRotSegRecordContact(first, second, 2, ((u32)second->rot + 0x400) & 0xFFF);
    }
}

extern s16 *x01_subtypeTables[];

/* Separate side hits using a height-indexed offset, or land on top. */
s32 x01_SideHitsHeightIdxOffset(Obj *a, Obj *b) {
    s16 dy, dx, height, index, shift, offset, width;
    s16 bx, ax, bw, aw;
    s16 *table;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    /* Reuse the height test temporary for the profile offset to keep its register. */
    offset = dy + (b->boxHalfH + a->boxHalfH);
    if ((u16)offset > a->boxH + b->boxH) {
        return 0;
    }
    height = -dy;
    index = height - 24;
    table = x01_subtypeTables[b->subtype];
    if (index < 0) {
        index = 0;
    }
    offset = table[index >> 3];
    dx = a->xRef->h.i - (b->xRef->h.i + offset);
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    if (dx < 0) {
        shift = -width;
    } else {
        shift = (bw - bx) + (aw - ax);
    }
    if ((u16)(b->boxHalfH + a->boxHalfH) - height > 8) {
        a->xRef->h.i = shift + (b->xRef->h.i + offset);
        if (shift < 0) {
            a->ceilingHitSide = 2;
        } else {
            a->ceilingHitSide = 3;
        }
        return 2;
    }
    if (a->groundState & 1) {
        a->xRef->h.i = shift + (b->xRef->h.i + offset);
        return 2;
    }
    a->y.h.i = b->y.h.i - (b->boxHalfH + a->boxHalfH);
    a->y.h.frac = 0;
    a->hitFlag = 1;
    b->hitFlag = 1;
    if (shift >= 0) {
        a->groundAttr = 8;
        a->slopeAngle = 2;
    } else {
        a->groundAttr = 9;
        a->slopeAngle = -2;
    }
    return 1;
}

/* Resolve contact with the slope and limit the horizontal push to eight. */
s32 x01_ResolveContactSlopeLimitHoriz(Obj *a, Obj *b) {
    s16 dx, dy, width, height, rise;
    s16 speed;
    s16 at, bt, ah, bh;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        return 0;
    }
    dx = a->xRef->h.i - b->xRef->h.i;
    if ((u16)(b->boxHalfW + dx) > b->boxW) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    at = a->boxHalfH;
    bt = b->boxHalfH;
    ah = a->boxH;
    bh = b->boxH;
    if ((u16)(dy + (at + bt)) > ah + bh) {
        return 0;
    }
    if (dy <= 24) {
        width = b->originX - b->xRef->h.i;
        height = b->originY - b->y.h.i;
        if (dx <= 0) {
            rise = 0;
        } else {
            rise = dx * height / width;
        }
        if (b->y.h.i + rise > a->y.h.i + a->boxHalfH) {
            return 0;
        }
        a->y.h.i = b->y.h.i + rise - a->boxHalfH;
        a->y.h.frac = 0;
        a->velY2 = 0;
        a->hitFlag = 1;
#ifdef VERSION_JP
        b->hitFlag = 1;
#else
        if (a->actionId != 3) {
            b->hitFlag = 1;
        }
#endif
        if (b->rot > 2048) {
            speed = ((u32)-b->rot & 4095) >> 6;
            if (speed > 8) {
                speed = 8;
            }
        } else {
            speed = (b->rot >> 6) & 255;
            if (speed > 8) {
                speed = 8;
            }
            speed = -speed;
        }
        a->slopeAngle = speed;
        return 1;
    }
    /* This path leaves the return value unspecified. The caller ignores it. */
    a->y.h.i = b->y.h.i + ((bh - bt) + (ah - at));
    if (a->velY2 < 0) {
        a->velY2 = 0;
    }
}

/* Run the object-pair handler when the second object has subtype zero. */
void x01_RunObjPairHandlerSecond(Obj *obj, Obj *other) {
    if (other->subtype == 0) {
        Contact_SeparateSideOrTopImpulse(obj, other);
    }
}

/* Run the object-pair handler when the second object has subtype zero. */
void x01_RunObjPairHandlerSecond2(Obj *obj, Obj *other) {
    if (other->subtype == 0) {
        Contact_ResolveHorizOrTop(obj, other);
    }
}

/* On contact, face the other object and start the hit response. */
void x01_OnContactFaceObjStart(Obj *obj, Obj *other) {
    s16 contact;

    if (obj->substate != 0x22) {
        if (other->subtype == 7) {
            contact = Contact_SeparateSideOrTopImpulse(obj, other);
        } else {
            contact = x01_SideHitsHeightIdxOffset(obj, other);
        }
#ifdef VERSION_JP
        if (contact == 1 && !(obj->active & 2) && !(other->active & 2)) {
#else
        if (contact == 1 && !sp_ContactBlocked && !(obj->active & 2) && !(other->active & 2)) {
#endif
            obj->active = 2;
            if (other->xRef->h.i > obj->xRef->h.i) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
            sp_ScanCount = 0;
        }
    }
}

/* Separate side hits and adjust vertical position on the upper and lower edges. */
void x01_SideHitsAdjustVertPos(Obj *a, Obj *b) {
    s32 pad[1]; /* Preserve the local frame used for the overlap test. */
    s16 dx, dy, x, top, originalX;
    s16 bx, ax, bw, aw;
    s16 width;
    s32 height;
    u16 test;

#ifdef VERSION_JP
    if (a->active == 3 || b->subtype != 6) {
#else
    if (a->active == 4 || b->subtype != 6) {
#endif
        return;
    }
    if ((u16)(a->xRef2->h.i - b->originZ + 45) >= 91) {
        return;
    }
    dx = a->xRef->h.i - b->originX;
    bx = b->boxHalfW;
    ax = a->boxHalfW;
    width = bx + ax;
    bw = b->boxW;
    aw = a->boxW;
    if ((u16)(dx + width) > bw + aw) {
        return;
    }
    dy = (s16)(a->y.h.i - 16) - b->originY;
    test = dy + (b->boxHalfH + a->boxHalfH);
    if (test > a->boxH + b->boxH) {
        return;
    }
    originalX = dx;
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->xRef->h.i = b->originX + width;
        return;
    }
    if (dy <= 0) {
        if (!(a->groundState & 1)) {
            top = b->originY - (s16)(b->boxHalfH + a->boxHalfH - 16);
            a->hitFlag = 1;
            a->y.h.frac = 0;
            a->y.h.i = top;
            if (originalX >= 0) {
                a->groundAttr = 8;
                a->slopeAngle = 2;
            } else {
                a->groundAttr = 9;
                a->slopeAngle = -2;
            }
        }
    } else {
        height = ((u16)b->boxH - (u16)b->boxHalfH) + ((u16)a->boxH - (u16)a->boxHalfH) + 16;
        a->y.h.i = b->originY + height;
        if (a->velY2 < 0) {
            a->velY2 = 0;
        }
    }
}

/* Run the object-pair handler after clearing the second object flag. */
void x01_RunObjPairHandlerClearing(Obj *obj, Obj *other) {
    other->hitFlag = 0;
    x01_ResolveContactSlopeLimitHoriz(obj, other);
}

extern u8 x01_dirAngleTable[];

/* Test contact against a rotated segment and set the direction and strength of its response. */
s32 x01_SegmentContact(Obj *a, Obj *b, s32 subtype, s32 angle) {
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
    if ((u8)(x01_dirAngleTable[a->dirFlags & 7] - direction) < 128) {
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

/* Retry a failed check at a perpendicular angle for nonzero subtypes. */
void x01_RetryFailedCheckPerpendicularAngle(Obj *first, Obj *second) {
    u8 subtype = second->subtype;

    if (!subtype) {
        x01_SegmentContact(first, second, 0, second->rot);
    } else if (!x01_SegmentContact(first, second, subtype, second->rot)) {
        x01_SegmentContact(first, second, 2, ((u32)second->rot + 0x400) & 0xFFF);
    }
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void x01_RunHitReactOnSuccessful(u8 *a, u8 *b) {
    if (b[3] == 0 && (s16)Contact_TestBoxOverlapB(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
    }
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void x01_RunHitReactOnSuccessful2(u8 *a, u8 *b) {
    if (b[3] == 0 && (s16)Contact_TestBoxOverlapB(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
    }
}

/* Check a height-dependent contact profile and copy the facing on a hit. */
void x01_CheckHeightDependentContactProfile(Obj *a, Obj *b) {
    s16 dy, dx, index, offset, width;
    s16 *table;

    if (b->active & 4) {
        return;
    }
    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) > 90) {
        return;
    }
    dy = a->y.h.i - b->y.h.i;
    /* Keep the height test and profile lookup in the same register. */
    offset = dy + (b->boxHalfH + a->boxHalfH);
    if ((u16)offset > a->boxH + b->boxH) {
        return;
    }
    index = -dy - 24;
    table = x01_subtypeTables[b->subtype];
    if (index < 0) {
        index = 0;
    }
    offset = table[index >> 3];
    dx = a->xRef->h.i - (b->xRef->h.i + offset);
    width = b->boxHalfW + a->boxHalfW;
    if ((u16)(dx + width) > b->boxW + a->boxW) {
        return;
    }
    if (Contact_ApplyResponseA((u8 *)a, (u8 *)b)) {
        b->dirFlags = a->dirFlags & 1;
    }
    sp_ScanCount = 0;
}

/* Record the reaction strength and choose the affected object's facing. */
void x01_RecordReactStrengthChooseAffected(Obj *obj, Obj *other) {
    if (other->subtype == 0) {
        s32 contact = Contact_ClassifyShallowXOrY((u8 *)obj, (u8 *)other);
        s16 direction = contact;

        if (direction >= 0) {
            u16 facing;

            other->displayHealth = (s16)Contact_ApplyResponseA((u8 *)obj, (u8 *)other) >> 1;
            if (direction == 2) {
                facing = (u32)contact << 1;
            } else {
                facing = (obj->dirFlags & 1) << 1;
            }
            other->dirFlags = facing;
            sp_ScanCount = 0;
        }
    }
}

s32 Contact_TestBoxOverlapC(u8 *, u8 *);

/* Propagate the hit response along the linked pieces in both directions. */
void x01_PropagateHitRespLinkedPieces(Obj *obj, Obj *other) {
    Obj *piece;
    s32 result;

    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) < 0) {
        return;
    }
    if (!other->variant) {
        result = Contact_ResetTimerOnReact2((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 2) {
                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
            }
            if (other->active != 3) {
                if (result == 2) {
                    other->active = 2;
                } else {
                    other->active = 3;
#ifndef VERSION_JP
                    if (other->state != 2) {
                        Effect_SpawnOverlaySpriteChild((u8 *)other);
                    }
#endif
                }
                other->dirFlags = (obj->dirFlags & 1) + 2;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                for (piece = other->child; piece; piece = piece->child) {
                    if (result == 2) {
                        piece->active = 2;
                    } else {
                        piece->active = 3;
                    }
                    piece->dirFlags = (obj->dirFlags & 1) + 2;
                    piece->state = 2;
                    piece->substate = 0;
                    piece->substate2 = 0;
                }
            }
        }
    } else {
        switch (Contact_ApplyReactionWithSfx((u8 *)obj, (u8 *)other)) {
        case 0:
            piece = *(Obj **)other->padA8;
            piece->onFlaggedCell = 0;
            piece->contactState = 1;
            piece->pad9F[0] = 0;
            break;
        case 2:
            if (!(other->active & 2)) {
                common_SpawnStageScoreDisplay(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->active = 2;
                piece = *(Obj **)other->padA8;
                piece->health = 0;
                other->dirFlags = (obj->dirFlags & 1) + 2;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                for (piece = other->parent; piece; piece = piece->parent) {
                    piece->active = 2;
                    piece->dirFlags = (obj->dirFlags & 1) + 2;
                    piece->state = 2;
                    piece->substate = 0;
                    piece->substate2 = 0;
                }
                for (piece = other->child; piece; piece = piece->child) {
                    piece->active = 2;
                    piece->dirFlags = (obj->dirFlags & 1) + 2;
                    piece->state = 2;
                    piece->substate = 0;
                    piece->substate2 = 0;
                }
            }
            break;
        case 1:
            if (!(other->active & 2)) {
                other->active = 3;
                piece = *(Obj **)other->padA8;
                piece->onFlaggedCell = 1;
                piece->contactState = 0;
                other->dirFlags = (obj->dirFlags & 1) + 2;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                for (piece = other->parent; piece; piece = piece->parent) {
                    piece->active = other->active;
                    piece->dirFlags = (obj->dirFlags & 1) + 2;
#ifndef VERSION_JP
                    if (!piece->variant && piece->state != 2) {
                        Effect_SpawnOverlaySpriteChild((u8 *)piece);
                    }
#endif
                    piece->state = 2;
                    piece->substate = 0;
                    piece->substate2 = 0;
                }
                for (piece = other->child; piece; piece = piece->child) {
                    piece->active = other->active;
                    piece->dirFlags = (obj->dirFlags & 1) + 2;
                    piece->state = 2;
                    piece->substate = 0;
                    piece->substate2 = 0;
                }
            }
            break;
        }
    }
    sp_ScanCount = 0;
}

/* Reset script control on contact and advance the affected object on a hit. */
void x01_ResetScriptCtrlOnContact(Obj *obj, Obj *other) {
    if ((s16)Contact_TestBoxOverlapC((u8 *)obj, (u8 *)other) != -1) {
        if (other->scriptControl == 2) {
            g_Player.active = 1;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
        }
        other->scriptControl = 0;
        other->limitY = obj->dirFlags & 1;
        if (Contact_AdjustTargetTimer((u8 *)obj, (u8 *)other)) {
            other->active = 3;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
        }
        sp_ScanCount = 0;
    }
}

/* Run the hit reaction when the object-pair check succeeds. */
void x01_ContactOverlapBApplyResponse(u8 *a, u8 *b) {
    if ((s16)Contact_TestBoxOverlapB(a, b) >= 0) {
        Contact_ApplyResponseA(a, b);
    }
}

extern u8 g_X01BarrierCleared;
void x01_SpawnSevenSpinFallEffects(s32 x, s32 y, s32 z);

/* Respond to a hit by reducing the counter or starting the removal effects. */
void x01_RespondHitReducingCounterStarting(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)Contact_TestBoxOverlapB((u8 *)obj, (u8 *)other) < 0) {
        return;
    }
    if (g_X01BarrierCleared) {
        Contact_ApplyResponseA((u8 *)obj, (u8 *)other);
        return;
    }
    hit = Contact_MapReaction((u8 *)obj, (u8 *)other);
    if (hit == 0) {
        return;
    }
    if (hit >= 3) {
        if (hit != 6) {
            Sound_PlayGetChannel(5);
        }
        Effect_Spawn(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        x01_SpawnSevenSpinFallEffects(other->xRef->h.i, other->y.h.i, other->xRef2->h.i);
        Effect_SpawnBurstEmitter(0, other->xRef->h.i, other->y.h.i, other->xRef2->h.i);
    } else {
        if (hit == 2) {
            /* Keep each effect call in its own branch for the shared tail. */
            other->health = 0;
            Sound_PlayGetChannel(5);
            Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        } else {
            if (--other->health <= 0) {
                other->health = 0;
            }
            Sound_PlayGetChannel(5);
            Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Classify contact against the secondary bounds, allowing an extra horizontal margin. */
s32 x01_ClassifyContactSecondaryBounds(Obj *a, Obj *b) {
    s32 pad[1]; /* Preserve the local frame used for the overlap test. */
    s16 dx, dy, x, y;
    s16 bx, bw, width, height;
    s16 margin, depth;

    if ((u16)(a->xRef2->h.i - b->xRef2->h.i + 45) >= 91) {
        return -1;
    }
    bx = ((s16 *)b->pad48)[0];
    margin = a->actionId == 1;
    width = margin + (bx + a->boxHalfW);
    dx = a->xRef->h.i - b->xRef->h.i;
    bw = ((s16 *)b->pad48)[1];
    if ((u16)(dx + width) > bw + a->boxW + margin * 2) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    height = ((s16 *)b->pad48)[3] + a->boxHalfH;
    if ((u16)(dy + height) > a->boxH + ((s16 *)b->pad48)[4]) {
        return -1;
    }
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        width = margin + ((bw - bx) + (a->boxW - a->boxHalfW));
    }
    depth = width - dx;
    y = dy;
    if (dy < 0) {
        dy = -dy;
    } else {
        height = (a->boxH - a->boxHalfH) + (((s16 *)b->pad48)[4] - ((s16 *)b->pad48)[3]);
    }
    dy = height - dy;
    if (y <= 8) {
        if (depth < dy) {
            return x >= 0;
        }
        return 2;
    }
    if (depth >= dy) {
        return 3;
    }
    return x >= 0;
}

/* Link the contacted object or trigger a reaction according to the contact side. */
void x01_LinkContactedObjTriggerReact(Obj *obj, Obj *other) {
    u8 state;
    s32 mode;
    s32 side = x01_ClassifyContactSecondaryBounds(obj, other);

    if ((s16)side == -1) {
        return;
    }
    state = obj->actionId;
    if (state != 2 && *(s16 *)&other->actionId == 19) {
        mode = 0;
    } else {
        mode = state;
    }
    switch ((s16)mode) {
    case 1:
        if ((s16)side < 3) {
            other->active = 2;
            other->scriptControl = 0;
            other->state = 2;
            other->substate = 1;
            other->substate2 = 0;
            other->dirFlags = obj->dirFlags & 1;
            X01_HOLD_PTR(obj) = other;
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
            if ((s16)side == 3 && other->scriptControl == 1) {
                if (obj->actionId == 1) {
                    obj->actionId = 0;
                }
                other->active = 4;
                other->scriptControl = 2;
                obj->active = 2;
                obj->state = 1;
                obj->substate = 64;
                obj->substate2 = 0;
                obj->substate3 = 0;
            } else {
                obj->active = 2;
                obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->active != 3) {
            other->active = 3;
            if (other->scriptControl == 2) {
                g_Player.active = 1;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
            }
            other->scriptControl = 0;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            other->limitY = obj->xRef->h.i > other->xRef->h.i;
        }
        break;
    }
}

/* Propagate contact and release in both directions along the linked pieces. */
void x01_PropagateContactReleaseInDirections(Obj *obj, Obj *other) {
    s16 side = Contact_ClassifyWithMargin(obj, other);
    Obj *part;

    if (side == -1) {
        return;
    }
    switch (obj->actionId) {
    case 1:
        if (side < 3) {
            if (!other->scriptControl) {
#ifdef VERSION_JP
                if (!(obj->active & 2)) {
#else
                if (!sp_ContactBlocked && !(obj->active & 2)) {
#endif
                    obj->actionId = 0;
                    obj->active = 2;
                    obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
                    obj->state = 2;
                    obj->substate = 0;
                    obj->substate2 = 0;
                    Contact_DecTimer98((u8 *)obj, 1);
                }
            } else {
                other->active = 2;
                other->state = 2;
                other->hitFlag = 0;
                other->substate = 1;
                other->substate2 = 0;
                for (part = other->parent; part; part = part->parent) {
                    part->active = 2;
                    part->hitFlag = 0;
                    part->state = 2;
                    part->substate = 3;
                    part->substate2 = 0;
                }
                for (part = other->child; part; part = part->child) {
                    part->active = 2;
                    part->hitFlag = 0;
                    part->state = 2;
                    part->substate = 3;
                    part->substate2 = 0;
                }
                X01_HOLD_PTR(obj) = other;
                obj->actionId = 2;
                Effect_Spawn(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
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
            obj->active = 2;
            obj->dirFlags = other->xRef->h.i > obj->xRef->h.i;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
        }
        break;
    case 2:
        if (other->active != 3) {
            other->active = 3;
            other->onFlaggedCell = 1;
            other->dirFlags = obj->xRef->h.i > other->xRef->h.i ? 3 : 2;
            other->state = 2;
            other->substate = 0;
            other->substate2 = 0;
            for (part = other->parent; part; part = part->parent) {
                part->active = 3;
                part->onFlaggedCell = 1;
                part->dirFlags = obj->xRef->h.i > other->xRef->h.i ? 3 : 2;
                part->state = 2;
                part->substate = 0;
                part->substate2 = 0;
            }
            for (part = other->child; part; part = part->child) {
                part->active = 3;
                part->onFlaggedCell = 1;
                part->dirFlags = obj->xRef->h.i > other->xRef->h.i ? 3 : 2;
                part->state = 2;
                part->substate = 0;
                part->substate2 = 0;
            }
        }
        break;
    }
}

/* Handle contact by selecting a side, linking the other object or reacting to a hit. */
void x01_HandleContactSelectSideLinking(Obj *obj, Obj *other) {
    u8 state;
    s16 hit;

    if (obj->contactState) {
        return;
    }
    state = other->active;
    if (state == 5) {
        return;
    }
    if (!(state & 2)) {
        hit = Contact_SeparateMinAxis(obj, other);
        if (!hit) {
            return;
        }
        if (hit == 1) {
            if (obj->actionId != 1) {
                if ((s16)(obj->xRef->h.i - other->xRef->h.i) >= 0) {
                    obj->groundAttr = 8;
                    obj->slopeAngle = 2;
                } else {
                    obj->groundAttr = 9;
                    obj->slopeAngle = -2;
                }
            } else {
                other->active = 2;
                other->state = 2;
                other->substate = 0;
                other->substate2 = 0;
                other->hitFlag = 0;
                X01_HOLD_PTR(obj) = other;
                obj->actionId = 2;
            }
        } else if (!other->subtype) {
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (!sp_ContactBlocked && !(obj->active & 2)) {
#endif
                obj->active = 2;
                if (other->xRef->h.i > obj->xRef->h.i) {
                    obj->dirFlags = 1;
                } else {
                    obj->dirFlags = 0;
                }
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
                sp_ScanCount = 0;
            }
            return;
        }
        sp_ScanCount = 0;
    } else if ((s16)Contact_PushOutSolidX((u8 *)obj, (u8 *)other) && !other->subtype) {
#ifdef VERSION_JP
        if (!(obj->active & 2)) {
#else
        if (!sp_ContactBlocked && !(obj->active & 2)) {
#endif
            obj->active = 2;
            if (other->xRef->h.i > obj->xRef->h.i) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            Contact_DecTimer98((u8 *)obj, 1);
            sp_ScanCount = 0;
        }
    }
}

extern u8 g_DwarfVariantSlots[];

/* Handle contact, trigger event 0xB1 once and start the hit response. */
void x01_HandleContactTriggerEventB1(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if ((s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) && !(obj->active & 2)) {
#else
    if (obj->actionId != 2 && (s16)Contact_TestBoxOverlapA((u8 *)obj, (u8 *)other) &&
        !sp_ContactBlocked && !(obj->active & 2)) {
#endif
        obj->active = 2;
        if (obj->actionId == 1) {
            obj->actionId = 0;
        }
        if (obj->health != 1 && !g_DwarfVariantSlots[0]) {
            Audio_StartUncachedEntry(0xB1, 0, 1);
            g_DwarfVariantSlots[0] = 1;
        }
        if (other->xRef->h.i > obj->xRef->h.i) {
            obj->dirFlags = 1;
        } else {
            obj->dirFlags = 0;
        }
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
#ifndef VERSION_JP
        obj->fastFallFlag = 1;
#endif
        Contact_DecTimer98((u8 *)obj, 1);
        sp_ScanCount = 0;
    }
}

/* Run the object-pair handler. */
void x01_ContactResolveHorizOrTop(Obj *obj, Obj *other) {
    Contact_ResolveHorizOrTop(obj, other);
}


/* Set the contact reaction or copy the script mode to the affected object. */
void x01_SetContactReactCopyScript(Obj *obj, Obj *other) {
    other->scriptControl = 0;
    if (Contact_SeparateMinAxis(obj, other) && g_X01BarrierCleared == 0) {
        if (other->health != 0) {
#ifdef VERSION_JP
            if (!(obj->active & 2)) {
#else
            if (sp_ContactBlocked == 0 && !(obj->active & 2)) {
#endif
                s32 otherX, x;

                obj->active = 2;
                otherX = other->xRef->h.i;
                x = obj->xRef->h.i;
                if (x < otherX) {
                    obj->dirFlags = 1;
                } else {
                    obj->dirFlags = 0;
                }
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                Contact_DecTimer98((u8 *)obj, 1);
                sp_ScanCount = 0;
            }
        } else if (((u8 *)obj)[0xC3] != 0) {
            other->scriptControl = obj->ceilingHitSide;
        }
    }
}


/* Copy the contact byte on collision result 2 when the first object's flag is set. */
void x01_CopyContactByteOnColl(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)Contact_SeparateMinAxis(a, b) == 2 && a[0xC3] != 0) {
        b[0x6A] = a[0xA6];
    }
}

/* Snap a contacting object to the facing edge of the vertical profile. */
void x01_SnapContactingObjFacingEdge(Obj *obj, Obj *other) {
    u8 subtype = other->subtype;
    s16 dx, offset, width;
    /* Reuse a0 for the edge after the vertical delta has selected the row. */
    register s16 edge asm("a0");
    register s32 dy asm("a0");
    /* Preserve the signed height for the overlap comparison. */
    register s32 height asm("v0");
    register s16 *table asm("v1");
    s16 index;

    if (subtype == 7) {
        return;
    }
    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return;
    }
    dy = other->originY;
    dy = X01_PROJ_YU(obj) - dy;
    height = other->originZ;
    offset = dy + height;
    if ((u16)offset > height) {
        return;
    }
    {
        /* Reuse v1 for the scaled subtype and its row so GCC scales before negating dy. */
        register s32 slot asm("v1") = subtype * sizeof(*x01_subtypeTables);
        table = *(s16 **)((u8 *)x01_subtypeTables + slot);
    }
    index = (s16)-dy;
    offset = table[index >> 3];
    edge = other->boxHalfW;
    dx = edge + (X01_PROJ_XU(obj) - (other->xRef->h.i + offset));
    other->originX = offset;
    width = other->boxW;
    if ((u16)dx > width) {
        return;
    }
    if (!(obj->dirFlags & 1)) {
        edge = -edge;
    } else {
        edge = width - edge;
    }
    obj->xRef->h.i = edge + (other->xRef->h.i + offset);
    obj->contactState = 7;
    obj->workB = edge;
    obj->workC = obj->y.h.i - other->y.h.i;
    sp_ScanCount = 0;
    sp_ContactObj = other;
    obj->velY2 = 0;
    if (!((u8 *)obj)[0xA9]) {
        other->onFlaggedCell = 2;
        other->dirFlags = obj->dirFlags & 1;
    }
}

/* Record the contact and relative offsets for a subtype-six object. */
void x01_RecordContactRelOffsetsSubtype(Obj *obj, Obj *other) {
    s32 otherY;
    u16 positionY;

    if (other->subtype != 6) {
        return;
    }
    if ((u16)((u32)obj->xRef2->h.i - (u32)other->originZ + 45) >= 91) {
        return;
    }
    if ((u16)((u32)X01_PROJ_XU(obj) - (u32)other->originX + other->boxHalfW) > other->boxW) {
        return;
    }
    if ((u16)((u32)X01_PROJ_YU(obj) - (u32)other->originY + other->boxHalfH) > other->boxH) {
        return;
    }
    obj->contactState = 3;
    obj->workB = (s16)((u32)other->originX - (u32)other->xRef->h.i);
    otherY = other->originY;
    positionY = other->y.h.i;
    obj->velY2 = 0;
    obj->workC = (u16)((u32)otherY - positionY);
    other->hitFlag = 1;
    sp_ScanCount = 0;
    sp_ContactObj = other;
}


/* Record the collision offset and mark the nonzero-subtype object on contact. */
void x01_RecordCollOffsetMarkNonzero(Obj *obj, Obj *other) {
    if (other->subtype != 0 && (s16)Contact_TestPointPushOutA((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->contactState = 4;
        offset = sp_ContactOffset;
        obj->workC = 0;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        obj->workB = offset;
        other->onFlaggedCell = 1;
        sp_ContactObj = other;
    }
}

/* Record contact with a subtype-zero object and copy the facing as bit 1. */
void x01_RecordContactSubtypeZeroObj(Obj *obj, Obj *other) {
    if (other->subtype == 0 && (s16)Contact_TestPointPushOutA((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->contactState = 4;
        offset = sp_ContactOffset;
        obj->workC = 0;
        obj->velY2 = 0;
        sp_ScanCount = 0;
        obj->workB = offset;
        other->scriptControl = 1;
        facing = obj->dirFlags;
        sp_ContactObj = other;
        other->dirFlags = (facing & 1) * 2;
    }
}

/* Test contact with the rotating segment and save the attachment offsets. */
s32 x01_SegmentAttach(Obj *obj, Obj *other, u8 mode, s32 angle) {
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
    rx = X01_PROJ_X(obj) - other->xRef->h.i;
    ay = other->boxHalfW;
    ax = ay + rx;
    dx = rx;
    if ((u16)ax > other->boxW) {
        return 0;
    }
    ry = X01_PROJ_Y(obj) - other->y.h.i;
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
        ay = X01_PROJ_Y(obj) - (other->y.h.i - y) + 4;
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
            ax = X01_PROJ_X(obj) - (other->xRef->h.i + point) + 19;
            if ((u16)ax >= 36) {
                return 0;
            }
            distance = ay - distance;
            if ((u16)distance < 8) {
                return 0;
            }
        } else {
            ax = X01_PROJ_X(obj) - (other->xRef->h.i + point) + 11;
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
            ax = X01_PROJ_X(obj) - (other->xRef->h.i + point) + 16;
            if ((u16)ax >= 36) {
                return 0;
            }
        } else {
            ax = X01_PROJ_X(obj) - (other->xRef->h.i + point) + 8;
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

/* Return the pair check result, retrying at a right angle for nonzero subtypes. */
s32 x01_ReturnPairCheckResultRetrying(Obj *first, Obj *second) {
    u8 subtype = second->subtype;

    if (!subtype) {
        return x01_SegmentAttach(first, second, 0, second->rot);
    }
    if (x01_SegmentAttach(first, second, subtype, second->rot)) {
        return 1;
    }
    return x01_SegmentAttach(first, second, 2, ((u32)second->rot + 0x400) & 0xFFF);
}

/* Snap the object to a sloped surface and carry over its angle. */
s32 x01_SnapObjSlopeSurfaceCarry(Obj *obj, Obj *other) {
    s16 x, left, y, extent;
    s16 bottom, dx, dy, width, rise;
    s16 base, top;

    if ((u16)(obj->xRef2->h.i - other->xRef2->h.i + 45) > 90) {
        return 0;
    }
    x = obj->xRef->h.i;
    left = other->xRef->h.i;
    extent = other->boxHalfW;
    if ((u16)(extent + (x - left)) > other->boxW) {
        return 0;
    }
    top = obj->y.h.i;
    y = other->y.h.i;
    dy = top - y;
    bottom = obj->boxH - obj->boxHalfH;
    dy += bottom + other->boxHalfH;
    if ((u16)dy > obj->boxH + other->boxH + 64) {
        return 0;
    }
    width = other->originX - left;
    rise = other->originY - y;
    dx = x - (left - extent);
    if (dx <= 0) {
        width = 0;
    } else {
        width = (dx * rise) / width;
    }
    base = other->y.h.i;
    if (base + width > obj->y.h.i + bottom) {
        return 0;
    }
    obj->y.h.i = base + width - bottom;
    obj->y.h.frac = 0;
    obj->hitFlag = 1;
    obj->originZ = other->rot;
    return 1;
}

extern s32 Contact_ResolveShallowSideOrTop(Obj *obj, Obj *other);

/* Clear the scratch counter on a successful object-pair check. */
void x01_ClearScratchCounterOnSuccessful(Obj *obj, Obj *other) {
    if ((s16)Contact_ResolveShallowSideOrTop(obj, other)) {
        sp_ScanCount = 0;
    }
}

/* Align an object with a rotating segment and set its contact angle. */
s32 x01_AlignObjRotSegSet(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Widen the offsets into v1 for the projection multiplies. */
    s16 dx, dy;
    register s32 delta __asm__("$3");
    s16 rx, ry;
    /* Keep the cosine projection in s3 across the sine call. */
    register u32 vx __asm__("$19");
    u32 vy;
    /* Sign-extend the projection in v0 so the saved width stays intact. */
    register s32 width __asm__("$2");
    s16 ax, ay, distance, x, y;
    s16 axis;
    s32 pad, rotation;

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
        vy = (u32)(rsin(angle) * other->boxHalfW) >> 12;
        break;
    }

    ax = vx;
    ay = vy;
    if ((s16)vx < 0) {
        ax = -vx;
    }
    if ((s16)vy < 0) {
        ay = -vy;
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
        width = (s16)vx;
        y = delta * (s16)vy / width;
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
        width = (s16)vx;
        x = delta * width / -(s16)vy;
        break;
    case 2:
        y = 0;
        break;
    case 3:
        x = 0;
        break;
    }
    if (!(axis & 1)) {
        pad = 4;
        if (obj->y.h.i < other->y.h.i - y) {
            if (other->y.h.i - (y + pad) > obj->y.h.i + obj->boxH - obj->boxHalfH) {
                return 3;
            }
            obj->y.h.i = other->y.h.i - (y + pad) - (obj->boxH - obj->boxHalfH);
            obj->hitFlag = 1;
            if (obj->dispatchList == 2 && !obj->groundState && (obj->type || obj->substate != 2)) {
                if ((angle > 1024 && angle < 2048) || angle > 3072) {
                    rotation = (angle & 1023) + 3072;
                } else {
                    rotation = angle & 1023;
                }
                obj->rot = (u32)rotation >> 4;
            }
        } else {
            if (other->y.h.i - (y - pad) < obj->y.h.i - obj->boxHalfH) {
                return 3;
            }
            obj->y.h.i = other->y.h.i - (y - pad) + obj->boxHalfH;
            if (obj->dispatchList == 2) {
                obj->hitFlag = 4;
                if (obj->groundState == 1) {
                    if (obj->velY < 0) {
                        obj->velY = 0;
                    }
                } else if (!obj->groundState && (obj->type || obj->substate != 2)) {
                    if ((angle > 1024 && angle < 2048) || angle > 3072) {
                        rotation = (angle & 1023) + 3072;
                    } else {
                        rotation = angle & 1023;
                    }
                    obj->rot = (((u32)rotation >> 4) + 128) & 255;
                }
            }
        }
    } else {
        pad = 12;
        if (obj->dispatchList == 2 && obj->type) {
            /* Keep the x pointer in a2 for both side tests. */
            register Fix32 *position __asm__("$6") = obj->xRef;
            if (other->xRef->h.i + x < position->h.i) {
                if (other->xRef->h.i + (x + pad) < position->h.i) {
                    return 3;
                }
                position->h.i = other->xRef->h.i + (x + pad);
                obj->wallFlags = 3;
                if (angle < 2048) {
                    obj->rot = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->rot = angle >> 4;
                }
            } else {
                if (other->xRef->h.i + (x - pad) > position->h.i) {
                    return 3;
                }
                position->h.i = other->xRef->h.i + (x - pad);
                obj->wallFlags = 2;
                if (angle >= 2048) {
                    obj->rot = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->rot = angle >> 4;
                }
            }
            return 3;
        }
        pad = 12;
        if (other->xRef->h.i + x < obj->xRef->h.i) {
            if (other->xRef->h.i + (x + pad) < obj->xRef->h.i - obj->boxHalfW) {
                return 3;
            }
            obj->xRef->h.i = other->xRef->h.i + (x + pad) + obj->boxHalfW;
            obj->wallFlags = 3;
            if (obj->dispatchList == 2 && !obj->groundState && (obj->type || obj->substate != 2 || obj->substate2 == 2)) {
                if (angle < 2048) {
                    obj->rot = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->rot = angle >> 4;
                }
            }
        } else {
            if (other->xRef->h.i + (x - pad) > obj->xRef->h.i + (obj->boxW - obj->boxHalfW)) {
                return 3;
            }
            obj->xRef->h.i = other->xRef->h.i + (x - pad) - (obj->boxW - obj->boxHalfW);
            obj->wallFlags = 2;
            if (obj->dispatchList == 2 && !obj->groundState && (obj->type || obj->substate != 2 || obj->substate2 == 2)) {
                if (angle >= 2048) {
                    obj->rot = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->rot = angle >> 4;
                }
            }
        }
    }
    /* The caller ignores the result after contact. */
}

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void x01_UseOriginalAngleAddPerpendicular2(Obj *first, Obj *second) {
    u8 subtype = second->subtype;

    if (!subtype) {
        x01_AlignObjRotSegSet(first, second, 0, second->rot);
    } else {
        x01_AlignObjRotSegSet(first, second, subtype, second->rot);
        x01_AlignObjRotSegSet(first, second, 2, ((u32)second->rot + 0x400) & 0xFFF);
    }
}

/* Advance both objects and play a sound on the eligible overlap. */
void x01_AdvanceObjsPlaySfxOn(Obj *obj, Obj *other) {
    if (obj->type == 0 && obj->variant == 1 && (s16)Contact_SeparateMinAxisStateful(obj, other)) {
        obj->active = 2;
        obj->state = 2;
        obj->substate = 2;
        obj->substate2 = 0;
        other->active = 2;
        other->state = 2;
        other->substate = 0;
        other->substate2 = 0;
        Sound_PlayGetChannel(7);
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void x01_ClearScratchCounterOnSuccessful2(Obj *obj, Obj *other) {
    if ((s16)x01_SnapObjSlopeSurfaceCarry(obj, other)) {
        sp_ScanCount = 0;
    }
}

extern u8 x01_randSubstatesA[], x01_randSubstatesB[];

/* Turn toward the saved position outside its bounds, or choose a nearby action. */
void x01_TurnTowardPosBoundsChoose(Obj *obj) {
    s16 *data = (s16 *)&obj->animSelect;
    s32 outside;

    if ((u16)(obj->y.h.i - data[1] + 200) > 400) {
        outside = 2;
    } else {
        outside = (u16)(obj->xRef->h.i - data[0] + 240) > 480;
    }
    if (outside) {
        obj->timer2 = 1;
        obj->dirFlags = obj->xRef->h.i > data[0];
        obj->substate = 1;
        if (outside == 2) {
            if (obj->y.h.i > data[1] || data[4] == 1) {
                obj->substate = 3;
            } else {
                obj->timer2 = 2;
            }
        }
    } else {
        /* Keep the axis in v1 and finish the state writes before loading camera X. */
        register Fix32 *axis asm("v1");

        do {
            axis = obj->xRef;
            obj->timer2 = 0;
            obj->substate = 0;
        } while (0);
        if ((u16)(sp_CameraX - axis->h.i + 240) <= 480 &&
            (u16)(sp_CameraY - obj->y.h.i + 160) <= 320) {
            if (obj->eventFlag) {
                obj->substate = x01_randSubstatesA[Rand() & 15];
            } else {
                obj->substate = x01_randSubstatesB[Rand() & 15];
            }
            if (!obj->substate) {
                obj->substate++;
            }
            obj->dirFlags = sp_CameraX < obj->xRef->h.i;
        }
    }
}

extern u8 x01_randActionTableB[], x01_randActionTable[];
extern void *x01_effectAnimH, *x01_effectAnimN;

/* Track the ground until the timer expires, then turn and choose the next action. */
void x01_TrackGroundTimerExpiresTurn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
        obj->slopeAngle = 0;
        if (!x01_randActionTableB[Rand() & 15]) {
            obj->timer = 192;
        } else {
            obj->timer = 384;
        }
        /* Keep the pointer store ahead of the state increment. */
        *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceD;
        *(s16 *)&obj->actionId = 16;
        obj->substate2++;
        obj->anim = x01_effectAnimH;
        Anim_ReloadCountdown(obj);
        /* fall through */
    case 1:
        if (obj->inView) {
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->rot != 64 && obj->rot != 192) {
            Obj_MoveYByFacingTable(obj);
            if (obj->hitFlag == 1) {
                *(s16 *)obj->padAE = -1;
                obj->moveSpeed = 0;
                obj->hitFlag = 0;
                obj->workC = 1;
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + 16))) {
                obj->hitFlag = 0;
                obj->moveSpeed = sp_GroundSlope;
                *(s16 *)obj->padAE = sp_GroundSurface;
                obj->rot = (-(sp_GroundSlope << 2)) & 255;
                obj->workC = 0;
            }
        }
        if (--obj->timer == -1) {
            obj->timer = 128;
            obj->substate2++;
            if (obj->timer2) {
                s32 x = obj->xRef->h.i;
                obj->dirFlags = (s16)obj->animSelect < x;
            } else {
                s32 camera = sp_CameraX;
                obj->dirFlags = camera < obj->xRef->h.i;
            }
            *(s16 *)&obj->actionId = 18;
            obj->anim = x01_effectAnimN;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            s32 action;

            obj->substate2 = 0;
            switch (obj->health) {
            case 0:
            case 1:
                /* Keep the table result and the selected action in the same register. */
                action = x01_randActionTableB[Rand() & 15];
                if (action) {
                    action = 3;
                } else {
                    action = 1;
                }
                goto setAction;
            case 2:
                if (x01_randActionTable[Rand() & 15]) {
                    obj->substate = 1;
                    break;
                }
                goto action3;
            case 3:
                if (x01_randActionTableB[Rand() & 15]) {
                    action = 1;
                } else {
                action3:
                    action = 3;
                }
            setAction:
                obj->substate = action;
                break;
            }
        }
        break;
    }
}

extern u8 x01_randChanceTable[];
extern void *x01_effectAnimB;

/* Follow the ground until a wall, gap or timeout changes the movement mode. */
void x01_FollowGroundWallGapTimeout(Obj *obj) {
    s32 atWall;
    s32 landed;
    s16 *data = (s16 *)&obj->animSelect;
    u16 angle;
    s16 speed;

    switch (obj->substate2) {
    case 0:
        obj->groundState = 0;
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
        *(s16 *)&obj->actionId = 1;
        obj->anim = x01_effectAnimB;
        Anim_ReloadCountdown(obj);
        obj->substate2++;
        data[4] = 0;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->timer = 128;
            obj->substate2++;
            break;
        }
        Anim_Tick(obj);
        if (obj->inView && !((sp_FrameCount + sp_LoopIdx) & 15)) {
            Sound_PlayGetChannel(94);
        }
        if (data[3]) {
            angle = obj->rot;
            speed = *(s16 *)obj->moveTable;
            if (obj->dirFlags) {
                angle += 128;
            }
            angle &= 255;
            obj->xRef->w += (g_CosTable256[angle] * speed) >> 4;
            obj->y.w += (g_SinTable256[angle] * speed) >> 4;
            obj->y.h.i += 2;
            {
                /* Use a local base for the wall flag writes. */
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
            if (atWall && !data[3]) {
                data[4] = 0;
                obj->substate = 2;
                obj->substate2 = 0;
                obj->slopeAngle = 0;
                break;
            }
        } else {
            obj->groundState = 1;
            Obj_MoveByFacingTable(obj);
            {
                /* Use a local base for the wall flag writes. */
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
                data[4] = 0;
                obj->substate = 2;
                obj->substate2 = 0;
                obj->slopeAngle = 0;
                break;
            }
        }
        if (obj->hitFlag == 1) {
            *(s16 *)obj->padAE = -1;
            obj->moveSpeed = 0;
            obj->hitFlag = 0;
            obj->workC = 1;
            landed = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            obj->moveSpeed = sp_GroundSlope;
            *(s16 *)obj->padAE = sp_GroundSurface;
            obj->workC = 0;
            obj->rot = (-sp_GroundSlope * 4) & 255;
            landed = 1;
        } else {
            landed = 0;
        }
        if (!landed) {
            data[4] = 0;
            obj->substate = 2;
            obj->substate2 = 0;
            obj->slopeAngle = 1;
        }
        break;
    case 2:
        x01_TurnTowardPosBoundsChoose(obj);
        obj->substate2 = 0;
        obj->eventFlag = 0;
        break;
    }
}
