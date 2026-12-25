#include "common.h"

extern void *D_80130FE8[], *D_80131030;

/* Project the sprite with area-specific parallax and draw it in horizontal range. */
void x10_ProjectSpriteAreaSpecificParallax(Obj *obj) {
    u8 state = obj->state;
    s16 x, y;

    switch (state) {
    case 0:
        obj->renderFlags = 0;
#ifdef VERSION_EU
        obj->y.h.i += 32;
#endif
        if (obj->subtype == 99) {
            if (D_8009C62B & 0x40) {
                obj->state = 3;
                break;
            }
            obj->depth = 0;
            obj->tpage = 12;
            obj->anim = D_80131030;
            Anim_ReloadCountdown(obj);
        } else {
            obj->tpage = 13;
            obj->anim = D_80130FE8[obj->subtype];
            obj->depth = 3;
        }
        obj->model = sp_StageSpriteModels[0];
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->state++;
        break;
    case 1:
        if (obj->subtype == 99) {
            Anim_Tick(obj);
        }
        x = obj->originX - sp_ViewLeft + (D_800A38DC >> 8) * 4;
#ifdef VERSION_EU
        y = obj->originY - D_1F80017A[6] - (D_800A38D8 >> 8) * 8;
#else
        y = obj->originY - D_1F80017A[0] - (D_800A38D8 >> 8) * 8;
#endif
        switch (g_Area) {
        case 0:
        case 2:
        case 4:
        case 6:
            x >>= 2;
            y >>= 1;
            break;
        case 1:
        case 5:
            x >>= 1;
            y >>= 1;
            break;
        }
        obj->x.h.i = x;
        obj->y.h.i = y;
        obj->z.h.i = 0;
        if (obj->x.h.i - 64 <= 320 && obj->x.h.i + 64 >= 0) {
            obj->inView = 1;
            ObjList6_Push(obj);
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

extern void *D_8013100C;

/* Draw a sprite at half its offset from the camera. */
void x10_DrawSpriteHalfOffsetCam(Obj *p) {
#ifdef VERSION_EU
    register Obj *obj __asm__("t0") = p;
    register s32 state __asm__("a0") = obj->state;
#else
    /* Keep the object separate from the state across the switch. */
    register Obj *obj __asm__("a3") = p;
    register s32 state __asm__("a0") = obj->state;
#endif
    s16 x, y;

    switch ((u8)state) {
    case 0:
        obj->renderFlags = 0;
        obj->tpage = 8;
#ifdef VERSION_EU
        obj->y.h.i += 32;
#endif
        obj->anim = D_8013100C;
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 3;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->state++;
        break;
    case 1: {
        u16 cameraX = sp_ViewLeft;
#ifdef VERSION_EU
        u16 cameraY = D_1F80017A[6];
        s32 shakeY = D_800A38D8;

        obj->inView = 1;
        x = obj->originX - cameraX;
        y = obj->originY - cameraY - (shakeY >> 8) * 8;
#else
        u16 cameraY = D_1F80017A[0];

        obj->inView = 1;
        x = obj->originX - cameraX;
        y = obj->originY - cameraY;
#endif
        obj->x.h.i = x >> 1;
        obj->y.h.i = y >> 1;
        obj->z.h.i = 0;
        ObjList6_Push(obj);
        break;
    }
    case 2: {
        /* Preserve the original state while computing the next one. */
        register s32 next __asm__("v0") = state + 1;

        obj->state = next;
        break;
    }
    case 3:
        Pool214_Free(obj);
        break;
    }
}

void common_TiltFrameRestoreIdle(Obj *obj);
void common_UpdateHorizSpeed(Obj *obj);

/* Start flight, update contact and motion, and handle the action button. */
void x10_StartFlightUpdateContactMotion(Obj *obj) {
    Obj *child;
    s16 speed;

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        D_8009C650 = *(Obj **)((u8 *)obj + 0xD4);
#else
        D_8009C650 = *(Obj **)obj->padE4;
#endif
        if (obj->actionId >= 2) {
            if (D_8009C650->type == 0x3A) {
                child = PoolEC_Alloc();
                if (child) {
                    child->active = 1;
                    child->type = 1;
                    child->subtype = 12;
                    D_8009C650->state = 3;
                }
                /* The original assumes a free slot for the remaining writes. */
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
            } else {
                common_HandControlAndClear(obj);
            }
        }
        obj->hitFlag = 0;
        obj->contactState = 0;
        obj->padC3 = 0;
        obj->hitFlag = 0;
        obj->groundState = 1;
        obj->pad9F[1] = 0;
        obj->pad9F[2] = 0;
        obj->timer = 10;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->slopeAngle = 0;
        obj->unkB6 = 0;
        D_8009B698[8] = 1;
        *(s16 *)(D_8009B698 + 0x2C) = 4;
        *(s16 *)(D_8009B698 + 0x20) = 0;
        D_8009B698[5] = 0;
        obj->actionId = 0;
        common_SetAnimFromStatus(obj);
        Anim_ReloadCountdown(obj);
        *(s16 *)(D_8009B698 + 0x2E) = *(s16 *)(D_8009B698 + 0x2C);
        Sound_Play(2, 4);
        obj->substate2++;
        /* fall through */
    case 1:
        /* The raw store keeps the vertical offset load after updating X. */
        *(s32 *)obj->xRef += D_8009BCAC * 256;
        obj->y.w += D_8009BCAE * 256;
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        common_UpdateHorizSpeed(obj);
        if (obj->velY2 >= -899) {
            common_TiltFrameRestoreIdle(obj);
        }
        if (obj->velY2 > 0) {
            obj->rotX = 0;
            obj->rotY = obj->dirFlags & 1 ? 240 : 16;
            obj->actionId = 1;
            obj->groundState = 2;
            obj->timer = 10;
            obj->substate = 2;
            obj->substate2 = 3;
        }
        if (Coll_ClampOrProbeCeiling(obj)) {
            obj->rotX = 0;
            obj->rotY = obj->dirFlags & 1 ? 240 : 16;
            obj->actionId = 1;
            obj->timer = 10;
            obj->groundState = 2;
            obj->substate = 2;
            obj->substate2 = 3;
            obj->velY2 = 0;
            obj->velY = 0;
        }
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16);
        obj->hitFlag = 0;
#ifdef VERSION_JP
        if (obj->contactState) {
            break;
        }
        if (sp_PadPressed & sp_BtnCancel) {
            obj->padC3 = 0;
            if (((s8 *)obj)[0xD3] < D_8007D5D0[D_8009C61A] &&
                D_8009C619 != 1 && D_8009C619 != 2 &&
                !D_8009B698[0] && !obj->padBF[1] && obj->actionId != 2) {
                D_8009B698[8] = 1;
                D_8009B698[7] = obj->dirFlags;
                speed = obj->moveSpeed;
                if (speed < 0) {
                    obj->moveSpeed = obj->dirFlags & 1 ? speed : -speed;
                } else {
                    obj->moveSpeed = obj->dirFlags & 1 ? -speed : speed;
                }
                obj->substate = 4;
                obj->substate2 = 0;
            }
        }
#else
        if (sp_PadPressed & sp_BtnCancel) {
            switch (D_8009BCF8) {
            case 1:
                if (obj->unkCC == 1) {
                    Actor_SpawnGroups(0);
                }
                break;
            case 2:
                if (obj->unkCC == 1) {
                    Actor_SpawnGroups(1);
                }
                break;
            default:
                obj->padC3 = 0;
                if (obj->unkE3 < D_8007D5D0[D_8009C61A] &&
                    D_8009C619 != 1 && D_8009C619 != 2 &&
                    !D_8009B698[0] && !obj->padBF[1] && obj->actionId != 2) {
                    D_8009B698[8] = 1;
                    D_8009B698[7] = obj->dirFlags;
                    speed = obj->moveSpeed;
                    if (speed < 0) {
                        obj->moveSpeed = obj->dirFlags & 1 ? speed : -speed;
                    } else {
                        obj->moveSpeed = obj->dirFlags & 1 ? -speed : speed;
                    }
                    obj->substate = 4;
                    obj->substate2 = 0;
                }
                break;
            }
        }
#endif
        break;
    }
}

/* Update flight, checking contact, vertical speed and the linked object's flags. */
void x10_UpdateFlightCheckingContactVert(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->contactState = 0;
        obj->hitFlag = 0;
        obj->groundState = 1;
        obj->pad9F[1] = 0;
        obj->padC8[0] = 0;
        obj->padC3 = 0;
        obj->actionId = 0;
        obj->rot = 0;
        obj->slopeAngle = 0;
        obj->unkB6 = 0;
        *(s16 *)(D_8009B698 + 0x20) = 0;
        Sound_Play(2, 4);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->substate2++;
        /* fall through */
    case 2:
        /* The raw store keeps the vertical offset load after updating X. */
        *(s32 *)obj->xRef += D_8009BCAC * 256;
        obj->y.w += D_8009BCAE * 256;
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        common_UpdateHorizSpeed(obj);
        if (obj->actionId == 2) {
#ifdef VERSION_JP
            D_8009C650 = *(Obj **)((u8 *)obj + 0xD4);
#else
            D_8009C650 = *(Obj **)obj->padE4;
#endif
            D_8009B698[8] = 0;
            obj->unkA5 = 0;
            obj->substate = 14;
            obj->substate2 = 0;
            break;
        }
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16);
        if (Coll_ClampOrProbeCeiling(obj)) {
            D_8009B698[7] = obj->dirFlags;
            obj->actionId = 1;
            obj->groundState = 2;
            obj->timer = 10;
            obj->substate = 4;
            obj->velY2 = 0;
            obj->substate2 = 3;
        }
        if (obj->velY2 > 0) {
            D_8009B698[7] = obj->dirFlags;
            obj->groundState = 2;
            obj->actionId = 1;
            obj->timer = 10;
            obj->substate = 4;
            obj->substate2 = 3;
        } else if (!D_8009B698[0]) {
            if (!obj->unkC6) {
                obj->dirFlags = (s8)D_8009B698[7];
                common_SetHudAnimIfChanged(obj, 4);
                obj->wallFlags = 0;
                obj->timer = 0;
                obj->rotX = 0;
                obj->rotY = obj->dirFlags & 1 ? 240 : 16;
                obj->rot = 0;
                obj->substate = 2;
            }
        } else if (obj->padC8[0]) {
            D_8009B698[8] = 0;
            obj->actionId = 0;
            obj->unkA7 = 0;
            obj->groundState = 0;
            obj->substate = 50;
            obj->substate2 = 0;
        }
        break;
    }
}

void common_SlowHorizGroupThresholds(Obj *obj);

/* Reset the linked state, update the object's flight, and handle its exit conditions. */
void x10_ResetLinkedStateUpdateObjs(Obj *obj) {
    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        obj->timer = 10;
        obj->rotX = 0;
        obj->rotY = obj->dirFlags & 1 ? 240 : 16;
        obj->rot = 0;
#else
        common_ClearHudActionState(obj);
#endif
        obj->wallFlags = 1;
        obj->padC8[0] = 0;
        obj->pad9F[1] = 0;
        obj->pad9F[2] = 0;
        obj->slopeAngle = 0;
        obj->unkB6 = 0;
        D_8009B698[0] = 2;
        *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
        *(u16 *)(D_8009B698 + 0x28) = 0xFFFF;
        *(u16 *)(D_8009B698 + 0x2A) = 0xFFFF;
        obj->substate2 = 2;
        break;
    case 2:
        /* The raw store keeps the vertical offset load after updating X. */
        *(s32 *)obj->xRef += D_8009BCAC * 256;
        obj->y.w += D_8009BCAE * 256;
        common_SlowHorizGroupThresholds(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (obj->actionId == 2) {
#ifdef VERSION_JP
            D_8009C650 = *(Obj **)((u8 *)obj + 0xD4);
#else
            D_8009C650 = *(Obj **)obj->padE4;
#endif
            D_8009B698[8] = 0;
            obj->unkA5 = 0;
            obj->substate = 14;
            obj->substate2 = 0;
            break;
        }
        if (obj->velY2 > 0) {
#ifdef VERSION_JP
            obj->timer = 10;
            obj->rotX = 0;
            obj->rotY = obj->dirFlags & 1 ? 240 : 16;
            obj->rot = 0;
#else
            common_ClearHudActionState(obj);
#endif
            obj->actionId = 1;
            obj->groundState = 2;
            obj->substate = 4;
            obj->substate2 = 3;
        }
        if (!D_8009B698[0]) {
            if (!obj->unkC6) {
                obj->actionId = 0;
                common_SetHudAnimIfChanged(obj, 4);
                obj->wallFlags = 0;
                obj->groundState = 1;
                obj->rotX = 0;
                obj->rotY = obj->dirFlags & 1 ? 240 : 16;
                obj->rot = 0;
                obj->substate = 2;
                obj->substate2 = 2;
            }
        } else if (obj->padC8[0]) {
            D_8009B698[8] = 0;
            obj->actionId = 0;
            obj->unkA7 = 0;
            obj->groundState = 0;
            obj->substate = 50;
            obj->substate2 = 0;
        }
        break;
    }
}

extern Obj *D_8009E454;

/* Position the object at its rotated offset from the reference object. */
void x10_PlaceAtRotatedOffset(Obj *obj) {
    s32 angle = ((u32)D_8009E454->rot + 0x400) & 0xFFF;
    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
    s32 sine = rsin(angle);
    s32 y = sine * (s16)obj->unkBA;
    Obj *reference = D_8009E454;

    obj->xRef->h.i = (u16)reference->xRef->h.i + x + (u16)obj->unkB8 + reference->originX;
    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
}

/* On a button press, reset motion and activate the last linked object. */
void x10_OnBtnPressResetMotion(Obj *obj) {
    Obj *child, *first;
    s32 x;
    Fix32 *pos;

    if (!(sp_PadPressed & sp_BtnJump)) return;
#ifndef VERSION_JP
    D_8009C618 = 0;
#endif
    obj->padA8[1] = 0;
    if (D_8009C61A - 5 < 3) D_8009E454->active = 1;
    obj->groundState = 1;
    obj->timer = 10;
    obj->velX = 0;
    obj->velY = 0;
    obj->velX2 = 0;
    obj->velY2 = 0;
    first = D_8009E454->child;
    /* A back edge keeps the class assignment inside the linked-list walk. */
    if (first) {
        child = first;
        if (!child->child) {
            child->active = 1;
        } else {
next:
            child->active = 3;
            child = child->child;
            if (child->child) goto next;
            child->active = 1;
        }
    }
    pos = obj->xRef;
    x = pos->h.i;
    /* Finish the position update before testing the button configuration. */
    *(volatile s16 *)&pos->h.i = (obj->dirFlags & 1) ? x + 16 : x - 16;
    if ((D_8009BCEC & 0x40) && (g_PadHeld[0] & sp_BtnConfirm)) {
        obj->unkA7 = 1;
    }
    D_8009B698[4] = 0;
    obj->substate = 2;
    obj->substate2 = 0;
}
