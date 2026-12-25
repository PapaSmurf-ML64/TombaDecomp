#include "common.h"

extern Obj *D_8009E454;

void Coll_ApplyGroundSlope(Obj *);
void common_ContactResponseOrFall(Obj *);
void common_TurnToFacingAndCheckGrab(Obj *);
void common_SlowAtFourRatesClamp(Obj *);

/* Update the linked object and spawn type 1 subtype 5 at the end of the animation. */
void x01_SpawnLinkedEffectSub5(Obj *obj) {
    Obj *linked;
    Obj *child;

    switch (obj->substate3) {
    case 0:
        D_8009C650->rotX = obj->rotY - 192;
        obj->xRef->w += g_GameState.windX << 8;
        obj->y.w += g_GameState.windY << 8;
        common_AdjustHorizAirSpeed(obj);
        obj->xRef->w += obj->velX2 << 8;
        common_CarryCurrentObjMove(obj);
        common_CheckButtonHudAnimEF(obj);
        break;
    case 1:
        common_SetFacingFromPad(obj);
        linked = D_8009C650;
        linked->xRef->h.i = obj->xRef->h.i;
        linked->y.h.i = obj->y.h.i + linked->boxHalfH;
        linked->rotX = obj->rotY - 192;
        obj->xRef->w += g_GameState.windX << 8;
        obj->y.w += g_GameState.windY << 8;
        common_MoveVelX2AndFinish(obj);
        Anim_Tick(obj);
        if (obj->hitFlag || Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 48)) ||
            (sp_PadPressed & sp_BtnCancel) || (sp_PadPressed & sp_BtnJump) || Coll_ProbeGroundThreePoints(obj, 4, 0)) {
#ifdef VERSION_JP
            if (g_PadHeld[0] & 0x4000) {
#else
            if (g_PadHeld[0] & 0x40) {
#endif
                ((Obj *)D_8009B698)->animTimer = 15;
            } else {
                ((Obj *)D_8009B698)->animTimer = 14;
            }
            obj->groundState = 0;
            obj->velY2 = 0;
            obj->substate3 = 2;
        }
        break;
    case 2:
        if (((Obj *)D_8009B698)->dirFlags != ((Obj *)D_8009B698)->animTimer) {
            common_SetAnimFromStatus(obj);
            Anim_ReloadCountdown(obj);
            ((Obj *)D_8009B698)->dirFlags = ((Obj *)D_8009B698)->animTimer;
        }
        if (Anim_Tick(obj)) {
            Sound_Play(34, 35);
            child = PoolEC_Alloc();
            if (child != NULL) {
                Fix32 *position;
                s32 x, dest;

                child->active = 1;
                child->type = 1;
                child->subtype = 5;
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
                position = child->xRef;
                x = position->h.i;
                dest = (obj->dirFlags & 1) ? x - 16 : x + 16;
                position->h.i = dest;
            }
            obj->velY2 = 0;
            common_SetHudAnimIfChanged(obj, 29);
            obj->rot = 512;
            obj->substate3 = 3;
        } else {
            common_HoldCurrentObjOnCircle(obj);
        }
        break;
    case 3:
        D_8009C650->state = 2;
        D_8009C650->substate = 4;
        D_8009C650->substate2 = 0;
        D_8009C650->substate3 = 0;
        obj->moveSpeed = 256;
        obj->velY2 = 0;
        obj->groundState = 2;
        obj->actionId = 1;
        obj->substate3 = 4;
        break;
    case 4:
        common_TurnToFacingAndCheckGrab(obj);
        break;
    }
}

/* Select the falling animation and update vertical speed and rotation. */
void x01_SelectFallingAnimUpdateVert(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        D_8009B698[11] = obj->dirFlags;
        if ((obj->dirFlags &= 1) != 0) {
            if (obj->moveSpeed > 0) {
                obj->moveSpeed = -obj->moveSpeed;
            }
        } else if (obj->moveSpeed < 0) {
            obj->moveSpeed = -obj->moveSpeed;
        }
        obj->actionId = 0;
        obj->groundState = 0;
        obj->brightness = 0;
        obj->unkC7 = 1;
        obj->wallFlags = 0;
        obj->unkC6 = 0;
        OBJ_UNK_E3(obj) = 0;
        obj->rot = 0;
        obj->velX2 = 0;
        obj->velY2 = 256;
        D_8009B698[0] = 0;
        obj->unkA4 = 1;
        if ((obj->unkBE & 1) != obj->dirFlags) {
            common_SetHudAnimIfChanged(obj, 8);
        } else {
            common_SetHudAnimIfChanged(obj, 17);
        }
        obj->substate2++;
        /* fall through */
    case 1:
        obj->brightness = obj->brightness < 255 ? obj->brightness + 1 : obj->brightness;
        Anim_Tick(obj);
        common_WrapTurnByteAngle(obj);
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 8;
        switch (((Obj *)D_8009B698)->animTimer) {
        case 8:
            obj->rot = (obj->dirFlags & 1) ? 32 : 224;
            break;
        case 17:
            obj->rot = (obj->dirFlags & 1) ? 256 - (obj->brightness >> 2) : obj->brightness >> 2;
            break;
        }
        if (!obj->unkBE) {
            if (obj->dirFlags != (obj->unkBE & 1)) {
                obj->moveSpeed = 0;
            }
            obj->unkA4 = 0;
#ifdef VERSION_JP
            {
                s32 rotY;

                if (!D_8009B698[0]) {
                    obj->actionId = 1;
                    obj->rotX = 0;
                    rotY = (obj->dirFlags & 1) ? 0xF0 : 0x10;
                    obj->timer = 10;
                    obj->substate = 2;
                } else {
                    obj->timer = 10;
                    obj->rotX = 0;
                    rotY = (obj->dirFlags & 1) ? 0xF0 : 0x10;
                    obj->substate = 4;
                }
                obj->rotY = rotY;
                obj->rot = 0;
                obj->substate2 = 3;
            }
#else
            if (!D_8009B698[0]) {
                obj->actionId = 1;
                common_ClearHudActionState(obj);
                obj->substate = 2;
            } else {
                common_ClearHudActionState(obj);
                obj->substate = 4;
            }
            obj->substate2 = 3;
#endif
        }
        if (obj->unkBE & 2) {
            obj->substate = 19;
            obj->substate2 = 0;
        }
        common_ContactResponseOrFall(obj);
        break;
    }
}

/* Reset the current action when inactive and launch on a button press. */
void x01_ResetActionInactiveLaunchOn(Obj *obj) {
    if (!D_8009B698[0] && !obj->unkC6) {
        common_SelectMoveAnim((u8 *)obj);
        obj->wallFlags = 0;
        if (obj->unkBE & 0x20) {
            obj->substate = 31;
            obj->substate2 = 1;
        } else {
            obj->substate = 0;
            obj->substate2 = 0;
        }
    }
    if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
        D_8009C618 = 0;
#endif
        Sound_PlayGetChannel(62);
        common_SpawnShortAreaEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 0);
        common_SpawnShortAreaEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 0);
        obj->groundState = 1;
        obj->state = 1;
        /* Keep the position store before the held-button test. */
        *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 8;
        if ((D_8009BCEC & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
            obj->unkA7 = 1;
        }
        obj->substate = 2;
        obj->substate2 = 0;
    }
}

/* Start the effect, update movement and accept input after the animation resets. */
void x01_StartEffectUpdateMoveAccept(Obj *obj) {
    Obj *linked;

    obj->actionId = 0;
    switch (obj->substate2) {
    case 0:
        Sound_PlayGetChannel(62);
#ifndef VERSION_JP
        Pad_StartVibration(0, 0, 255, 20);
#endif
        common_SpawnShortAreaEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->rot = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->unkB6 = 0;
        obj->substate2++;
        /* fall through */
    case 2:
        common_SlowAtFourRatesClamp(obj);
        common_MoveWithWindDrift(obj);
        common_ContactResponseOrFall(obj);
        x01_ResetActionInactiveLaunchOn(obj);
        if (!obj->moveSpeed) {
            obj->substate2 = 3;
        }
        break;
    case 3:
        linked = (Obj *)D_8009B698;
        linked->dirFlags = 0xFFFF;
        linked->animTimer = 0;
        obj->anim = D_800108A8;
        Anim_ReloadCountdown(obj);
        obj->moveSpeed = 0;
        obj->unkA4 = 0;
        obj->contactState = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->substate2++;
        /* fall through */
    case 4:
        common_SetFacingAndVertFromPad(obj);
#ifdef VERSION_JP
        if (sp_PadPressed & 0xA000) {
#else
        if (sp_PadPressed & 0xA0) {
#endif
            Sound_PlayGetChannel(62);
        }
        if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
            D_8009C618 = 0;
#endif
            Sound_PlayGetChannel(62);
            common_SpawnShortAreaEffect(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 0);
            obj->groundState = 1;
            obj->state = 1;
            /* Keep the position store before the held-button test. */
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 8;
            if ((D_8009BCEC & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
                obj->unkA7 = 1;
            }
            obj->substate = 2;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Move vertically and enter action 22 on contact at either upper corner. */
void x01_MoveEnterAction22On(Obj *obj) {
    s16 left, right, y, z;

    switch (obj->substate2) {
    case 0:
#ifndef VERSION_JP
        obj->pad9F[1] = 0;
#endif
        common_SetHudAnimIfChanged(obj, 27);
        obj->unkB6 = 0;
        ((s16 *)D_8009B698)[1] = 0;
        obj->unkA2 = 3;
        obj->slopeAngle = 0;
        obj->moveSpeed = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->rot = 0;
        obj->unkAA = 1;
        obj->timer = 15;
        g_GameState.eventLock = 1;
        g_GameState.unk7 = 1;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (--obj->timer == 0) {
            obj->timer = 8;
            common_SetHudAnimIfChanged(obj, 23);
            obj->substate2++;
        }
        break;
    case 2:
        if (!Coll_ClampOrProbeCeiling(obj)) {
            obj->y.h.i--;
        }
        Anim_Tick(obj);
        if (!(sp_FrameCount & 15)) {
            Sound_Play(29, 0);
        }
        left = obj->xRef->h.i - 8;
        right = obj->xRef->h.i + 8;
        y = obj->y.h.i - 8;
        z = obj->xRef2->h.i;
        if ((Coll_CheckVerticalSpansA(left, y, z) & 2) || (Coll_CheckVerticalSpansA(right, y, z) & 2)) {
            obj->state = 1;
            obj->substate = 22;
            obj->substate2 = 0;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 16;
        left = obj->xRef->h.i - 8;
        right = obj->xRef->h.i + 8;
        y = obj->y.h.i - 8;
        z = obj->xRef2->h.i / 90;
        z *= 90;
        if ((Coll_CheckVerticalSpansA(left, y, z) & 2) || (Coll_CheckVerticalSpansA(right, y, z) & 2)) {
            D_8009BCAA = 0;
            obj->state = 1;
            obj->substate = 22;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Descend for 32 ticks, then check for ground until the object lands. */
void x01_Descend32TicksCheckGround(Obj *obj) {
    s16 x;

    switch (obj->substate2) {
    case 0:
        common_SetHudAnimIfChanged(obj, 23);
        obj->unkB6 = 0;
        ((s16 *)D_8009B698)[1] = 0;
        obj->unkA2 = 3;
        obj->slopeAngle = 0;
        obj->moveSpeed = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->rot = 0;
        obj->unkAA = 1;
        obj->timer = 32;
        obj->y.h.i += 8;
        g_GameState.eventLock = 1;
        g_GameState.unk7 = 1;
        obj->substate2++;
        /* fall through */
    case 1:
        obj->y.h.i++;
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->y.h.i++;
        Anim_Tick(obj);
        x = obj->xRef->h.i;
        if (Coll_ProbeSideA((u8 *)obj, x + ((obj->dirFlags & 1) ? 9 : -9), obj->y.h.i + 16)) {
#ifndef VERSION_JP
            Coll_ApplyGroundSlope(obj);
#endif
            g_GameState.eventLock = 0;
            g_GameState.unk7 = 0;
            obj->unkAA = 0;
            obj->hitFlag = 0;
            obj->contactState = 0;
            obj->rot = D_80114638[obj->slopeAngle];
            obj->substate = 0;
            obj->substate2 = 0;
        }
        if (!(sp_FrameCount & 15)) {
            Sound_Play(29, 0);
        }
        break;
    }
}

/* Position the object at its rotated offset from the reference object. */
void x01_PlaceAtRotatedOffset(Obj *obj) {
    s32 angle = ((u32)D_8009E454->rot + 0x400) & 0xFFF;
    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
    s32 sine = rsin(angle);
    s32 y = sine * (s16)obj->unkBA;
    Obj *reference = D_8009E454;

    obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->unkB8 + reference->originX;
    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
}

/* On a button press, reset movement and release the linked objects. */
void x01_OnBtnPressResetMove(Obj *obj) {
    Obj *child, *first;

    if (sp_PadPressed & sp_BtnJump) {
#ifndef VERSION_JP
        D_8009C618 = 0;
#endif
        obj->padA8[1] = 0;
        if (D_8009C61A - 5 < 3) {
            D_8009E454->active = 1;
        }
        D_8009B698[4] = 0;
        obj->groundState = 1;
        obj->timer = 10;
        obj->velX = 0;
        obj->velY = 0;
        obj->velX2 = 0;
        obj->velY2 = 0;
        first = D_8009E454->child;
        if (first != NULL) {
            child = first;
            if (child->child == NULL) {
                child->active = 1;
            } else {
                /* The label keeps the state constant inside the traversal. */
            release:
                child->active = 3;
                child = child->child;
                if (child->child != NULL) {
                    goto release;
                }
                child->active = 1;
            }
        }
        {
            Fix32 *position = obj->xRef;
            s32 x = position->h.i;
            s32 dest = (obj->dirFlags & 1) ? x + 16 : x - 16;
            /* Store the offset before testing held input. */
            *(volatile s16 *)&position->h.i = dest;
        }
        if ((D_8009BCEC & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
            obj->unkA7 = 1;
        }
        obj->substate = 2;
        obj->substate2 = 0;
    }
}
