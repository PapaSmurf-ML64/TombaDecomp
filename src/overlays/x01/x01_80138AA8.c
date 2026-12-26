#include "common.h"

#ifdef VERSION_JP
#define X01_TALK_BTN sp_BtnCancel
#else
#define X01_TALK_BTN sp_BtnConfirm
#endif

extern void *x01_eventAnimB, *x01_eventAnimA;

/* Select the message by facing and release the player when it closes. */
void x01_SelectMsgFacingReleasePlayer(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->onFlaggedCell) {
            /* Keep the signed facing load in v0 after setting the player state. */
            register s32 facing asm("v0");

            obj->substate2++;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            do {
                facing = obj->health;
            } while (0);
            if (!facing) {
                obj->parent = Text_CreateDefault(2, 126, &obj->x);
            } else {
                obj->parent = Text_CreateDefault(2, 127, &obj->x);
            }
            /* Commit the pose and direction before loading the animation. */
            do {
                *(s16 *)&obj->actionId = 15;
                obj->dirFlags = obj->onFlaggedCell & 1;
            } while (0);
            obj->anim = x01_eventAnimB;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == state) {
            obj->parent->state = 3;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            /* Read the saved facing before restoring the pose. */
            do {
                u16 restore = obj->health;

                *(s16 *)&obj->actionId = 10;
                obj->dirFlags = restore;
            } while (0);
            obj->anim = x01_eventAnimA;
            Anim_ReloadCountdown(obj);
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *x01_actorAnimsC[];
extern u8 g_EvTheBrokenFountain;
void x01_AltAnimFramesTimeEvent(Obj *obj);

/* Initialize the variant and select its interaction handler from the progress flag. */
void x01_InitVariantSelectInteractHandler(Obj *obj) {
    u8 state = obj->state;
    s32 variant;

    switch (state) {
    case 0:
        obj->boxHalfW = 8;
        obj->state = state + 1;
        obj->boxHalfH = 8;
        obj->active = 2;
        obj->depth = -6;
        obj->boxW = 16;
        obj->boxH = 16;
        obj->tpage = 5;
        variant = obj->variant;
        obj->renderFlags = 0;
        /* Keep the facing read and animation store ahead of the progress check. */
        obj->health = *(volatile u16 *)&obj->dirFlags;
        obj->model = sp_AreaSpriteModels[0];
        *(s16 *)&obj->actionId = variant;
        *(void *volatile *)&obj->anim = x01_actorAnimsC[variant];
        obj->brightness = 0;
        if (g_EvTheBrokenFountain == 255) {
            if (obj->variant) {
                obj->state = 3;
            } else {
                *(s16 *)&obj->actionId = 10;
                obj->anim = x01_eventAnimA;
                Anim_ReloadCountdown(obj);
                obj->brightness = 1;
            }
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!obj->brightness) {
            x01_AltAnimFramesTimeEvent(obj);
        } else {
            x01_SelectMsgFacingReleasePlayer(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

typedef struct {
    u8 pad[4];
    u8 state;
    u8 pad5[0x17];
    Obj *target;
    Obj *partner;
    u16 armed;
} X01Trigger;

extern u8 g_EvReadySetGo, g_ReadySetGoPhase, g_ReadySetGoStarted;
extern u8 g_EvALostChild, g_InvBrokenVase;
void x01_MovePlayerEventPosWait(Obj *obj);
void x01_ActivateTriggerTargetCouldSpawned(Obj *obj);

/* Spawn the target of the area trigger while progress permits. */
void x01_SpawnTargetAreaTriggerProg(X01Trigger *trigger) {
    Obj *obj;

    if (g_EvALostChild < 2 && !(g_AbilityFlags & 0x100)) {
        obj = Actor_AllocEnemy();
        if (obj) {
            obj->active = 1;
            obj->type = OBJ_ENEMY_X01_STAGE_MODEL_ACTOR;
            obj->drawMode = 2;
            obj->x.h.i = 4187;
            obj->y.h.i = -1286;
            obj->dirFlags = 0;
            obj->subtype = 0;
            obj->variant = 0;
            obj->z.h.i = 1146;
            trigger->target = obj;
        }
        trigger->state = 1;
    } else {
        trigger->state = 3;
    }
}

/* Arm the area event when the player is near its target and presses the required input. */
s32 x01_ArmAreaEventPlayerNear(X01Trigger *trigger) {
    u32 mode = g_EvALostChild;
    Obj *target = trigger->target;
    s32 success = 0;
    u8 phase;
    u16 pressed;

    if (mode >= 2) {
        return 0;
    }
    if (g_AbilityFlags & 0x100) {
        goto done;
    }
#ifdef VERSION_JP
    if (g_PlayerHitFlag == 0) {
        goto done;
    }
#else
    phase = g_PlayerState;
    if (phase != 1 || g_PlayerHitFlag == 0) {
        goto done;
    }
#endif
    if ((u16)(g_PlayerY + 1290) >= 16) {
        goto done;
    }
    if ((u16)(g_PlayerXRef[1] - target->xRef->h.i + 48) >= 96) {
        goto done;
    }
    if (trigger->armed) {
        success = 1;
    } else {
#ifndef VERSION_JP
        if (g_PlayerControlMode != phase) {
            goto done;
        }
#endif
        pressed = sp_PadPressed;
        if (pressed & X01_TALK_BTN) {
            success = 1;
            trigger->armed = 1;
            g_EventLocked = 1;
            g_PlayerStatusFlags = 1;
        }
    }
done:
    return success;
}

extern u8 g_X01NpcProgress;

/* Show the message for this stage and launch the target toward the player on the second visit. */
void x01_ShowMsgStageLaunchTarget(X01Trigger *trigger) {
    Obj *obj = (Obj *)trigger;
    Obj *target = trigger->target;
    Obj *message;
    s16 **animation;
    u8 *progress;
#ifdef VERSION_JP
    u32 *flags;
#else
    /* Reuse v1 after finishTrigger and set up a0 before testing the timer. */
    register u32 *flags asm("v1");
#endif
    u32 old;
    register s32 messageId asm("a0");

    switch (obj->substate) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        /* Recover the player base from its animation field at offset 0x24. */
        animation = &g_PlayerAnim;
        *animation = (s16 *)g_PlayerIdleAnim;
        Anim_ReloadCountdown((Obj *)((u8 *)animation - 0x24));
        target->substate = 1;
        target->substate2 = 0;
        switch (g_X01NpcProgress) {
        case 0:
            g_PlayerParent = Text_CreateAtPos(2, 10, 128, 108);
            obj->substate++;
            break;
        case 1:
            g_PlayerParent = Text_CreateAtPos(2, 11, 128, 108);
            obj->substate++;
            break;
        }
        break;
    case 1:
        message = g_PlayerParent;
        if (message->state == 2) {
            progress = &g_X01NpcProgress;
            switch (*progress) {
            case 0:
                message->state = 3;
                *progress = 1;
                obj->substate = 0;
                obj->substate2 = 0;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                target->substate = 0;
                target->substate2 = 1;
                target->dirFlags = target->brightness;
                trigger->armed = 0;
#ifndef VERSION_JP
                ((Obj *)g_PlayerWork)->dirFlags = 0xFFFF;
#endif
                goto release;
            case 1:
                message->state = 3;
                g_PlayerDirFlags = 0;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                obj->substate = 2;
                obj->substate2 = 0;
#ifndef VERSION_JP
                ((Obj *)g_PlayerWork)->dirFlags = 0xFFFF;
#endif
                *progress = 2;
                /* Keep the trigger write before clearing the player flag. */
                *(volatile u16 *)&trigger->armed = 1;
                g_PlayerStatusFlags = 0;
                break;
            }
        }
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            obj->clut = 32;
            /* Clear rotation and velocity before calculating X and then Y. */
            *(volatile s32 *)&target->rot = 0;
            target->hitFlag = 0;
            target->velY2 = -768;
            *(volatile s16 *)&target->velY = 0;
            *(volatile s16 *)&target->velX = (g_PlayerXRef[1] - target->xRef->h.i) * 8;
            target->velY = (g_PlayerY - target->y.h.i) * 8;
            obj->substate2 = 1;
            break;
        case 1:
            Obj_ApplyVelocity(target);
            target->y.w += target->velY2 * 256;
            target->velY2 += 48;
            if (target->velY2 > 0) {
                obj->substate2 = 2;
            }
            messageId = 19;
            if (!--obj->clut) {
#ifdef VERSION_JP
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                target->hitFlag = 0;
                target->velX = 0;
                target->velY = 0;
                target->velX2 = 0;
                target->velY2 = 0;
                target->state = 2;
                target->substate = 3;
                target->substate2 = 0;
                obj->state = 3;
                obj->substate = 0;
                obj->substate2 = 0;
                g_EvALostChild = 2;
                *(u32 *)((u8 *)&g_GameState + 0x4C) |= 0x100;
#else
                {
                    /* Reuse v0 for the state constants and reserve v1 for the linked object.
                       Otherwise GCC loads the progress pointer before clearing the link field. */
                    register Obj *linked asm("v1");
                    register s32 value asm("v0");

                    value = 1;
                    g_PlayerState = value;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    linked = (Obj *)g_PlayerWork;
                    value = 0xFFFF;
                    linked->dirFlags = value;
                    value = 3;
                    target->hitFlag = 0;
                    target->velX = 0;
                    target->velY = 0;
                    target->velX2 = 0;
                    target->velY2 = 0;
                    target->state = 2;
                    target->substate = value;
                    target->substate2 = 0;
                    obj->state = value;
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                flags = &g_AbilityFlags;
                old = *flags;
                g_EvALostChild = 2;
                *flags = old | 0x100;
#endif
                Text_AllocObject(messageId, 2);
            release:
                g_HudHidden = 0;
                g_EventLocked = 0;
                g_PlayerStatusFlags = 0;
                g_InputLocked = 0;
            }
            break;
        case 2:
            Obj_ApplyVelocity(target);
            target->y.w += target->velY2 * 256;
            target->velY2 += 48;
            if (!--obj->clut) {
#ifdef VERSION_JP
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                target->hitFlag = 0;
                target->velX = 0;
                target->velY = 0;
                target->velX2 = 0;
                target->velY2 = 0;
                target->state = 2;
                target->substate = 3;
                target->substate2 = 0;
                obj->state = 3;
                obj->substate = 0;
                obj->substate2 = 0;
                g_EvALostChild = 2;
                g_EventLocked = 0;
                g_PlayerStatusFlags = 0;
                g_InputLocked = 0;
                g_HudHidden = 0;
                *(u32 *)((u8 *)&g_GameState + 0x4C) |= 0x100;
#else
                {
                    /* Reuse v0 for the state constants and reserve v1 for the linked object.
                       Otherwise GCC loads the progress pointer before clearing the link field. */
                    register Obj *linked asm("v1");
                    register s32 value asm("v0");

                    value = 1;
                    g_PlayerState = value;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    linked = (Obj *)g_PlayerWork;
                    value = 0xFFFF;
                    linked->dirFlags = value;
                    value = 3;
                    target->hitFlag = 0;
                    target->velX = 0;
                    target->velY = 0;
                    target->velX2 = 0;
                    target->velY2 = 0;
                    target->state = 2;
                    target->substate = value;
                    target->substate2 = 0;
                    obj->state = value;
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                flags = &g_AbilityFlags;
                old = *flags;
                g_EvALostChild = 2;
                g_EventLocked = 0;
                g_PlayerStatusFlags = 0;
                g_InputLocked = 0;
                g_HudHidden = 0;
                *flags = old | 0x100;
#endif
            }
            break;
        }
        break;
    }
}

/* Set the object state to 3. */
void x01_ObjClose(Obj *obj) {
    obj->state = 3;
}

extern u8 g_BaronHintSeen, g_InvBaron;

/* Spawn the trigger target and link a second object to it in modes 1 and 2. */
void x01_SpawnTriggerTargetLinkSecond(X01Trigger *trigger) {
    Obj *target;
    Obj *partner;

    if (!g_BaronHintSeen && !g_InvBaron && g_InfoCarriedItemState && g_InfoCarriedItemState != 0xFF && g_InfoCarriedItemState < 3) {
        target = Actor_AllocEnemy();
        if (target) {
            target->active = 1;
            target->type = OBJ_ENEMY_X01_STAGE_MODEL_ACTOR;
            target->drawMode = 2;
            target->x.h.i = 2765;
            target->dirFlags = 0;
            target->subtype = 0;
            target->variant = 0;
            target->y.h.i = -266;
            target->z.h.i = 0;
            trigger->target = target;
        }
        partner = Actor_AllocEnemy();
        if (partner) {
            partner->active = 1;
            partner->type = OBJ_ENEMY_X01_TWO_SUBTYPE_ACTOR;
            partner->drawMode = 2;
            partner->x.h.i = 2472;
            partner->dirFlags = 0;
            partner->subtype = 0;
            partner->variant = 0;
            partner->y.h.i = -512;
            partner->z.h.i = 0;
            trigger->partner = partner;
            partner->parent = target;
        }
        trigger->state = 1;
    } else {
        trigger->state = 3;
    }
}

/* Enable the area event when the player is in range and presses the required input. */
s32 x01_EnableAreaEventPlayerIn(Obj *obj) {
    u32 mode = g_InfoCarriedItemState;
    s32 success = 0;
    u16 pressed;

    if (mode == 0) {
        goto done;
    }
    if (mode >= 4) {
        goto done;
    }
    if (g_PlayerHitFlag == 0 || (u32)((u16)g_PlayerXRef[1] - 2733) >= 64 || g_PlayerY < -271) {
        goto done;
    }
    if (obj->animTimer != 0) {
        success = 1;
        goto done;
    }
#ifndef VERSION_JP
    if (g_PlayerControlMode == 1) {
#endif
        pressed = sp_PadPressed;
        if (pressed & X01_TALK_BTN) {
            success = 1;
            g_EventLocked = 1;
            g_PlayerStatusFlags = 1;
            obj->animTimer = 1;
        }
#ifndef VERSION_JP
    }
#endif
done:
    return success;
}

/* Face the target while the message for the current mode is open. */
void x01_FaceTargetMsgModeOpen(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    Obj *message;
    s16 **animation;
    s32 playerX, targetX;
    u8 state = obj->substate;

    switch (state) {
    case 0:
        animation = &g_PlayerAnim;
        *animation = (s16 *)g_PlayerIdleAnim;
        Anim_ReloadCountdown((Obj *)((u8 *)animation - 0x24));
        switch (g_InfoCarriedItemState) {
        case 1:
            g_PlayerParent = Text_CreateAtPos(2, 31, 128, 108);
            break;
        case 2:
            g_PlayerParent = Text_CreateAtPos(2, 32, 128, 108);
            break;
        case 3:
            g_PlayerParent = Text_CreateAtPos(2, 33, 128, 108);
            break;
        default:
            return;
        }
        /* Read both coordinates before changing the player state. */
        do {
            playerX = g_PlayerXRef[1];
            targetX = target->xRef->h.i;
        } while (0);
        do {
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
        } while (0);
        g_PlayerDirFlags = targetX < playerX;
        obj->substate++;
        break;
    case 1:
        message = g_PlayerParent;
        if (message->state == 2) {
            s32 mode = g_InfoCarriedItemState;

            /* The original checks mode 1 separately before checking the range. */
            if (mode == state || (mode && mode < 4)) {
                message->state = 3;
                obj->substate = 0;
                obj->substate2 = 0;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                obj->animTimer = 0;
                g_InputLocked = 0;
                g_HudHidden = 0;
                g_EventLocked = 0;
                g_PlayerStatusFlags = 0;
            }
        }
        break;
    }
}

/* Set the object state to 3. */
void x01_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Activate the trigger only if the target could be spawned. */
void x01_ActivateTriggerTargetCouldSpawned(Obj *obj) {
    Obj **target = &((X01Trigger *)obj)->target;
    Obj *child;
    u8 *progress;

    obj->state = 3;
    switch (g_EvReadySetGo) {
    case 1:
    case 3:
        progress = &g_ReadySetGoPhase;
        if (*progress == 1) {
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 1;
                child->type = OBJ_ENEMY_X01_DISPATCH_MOVE;
                child->dirFlags = 1;
                child->drawMode = 2;
                child->x.h.i = 4187;
                child->y.h.i = -376;
                child->subtype = 0;
                child->variant = 0;
                child->z.h.i = 618;
                *target = child;
                g_EvReadySetGo = 3;
                *progress = 0;
                g_ReadySetGoStarted = 0;
                obj->state = 1;
            }
        } else {
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 1;
                child->type = OBJ_ENEMY_X01_DISPATCH_MOVE;
                child->dirFlags = 1;
                child->drawMode = 2;
                child->x.h.i = 4187;
                child->y.h.i = -376;
                child->subtype = 0;
                child->variant = 0;
                child->z.h.i = 618;
                *target = child;
                obj->state = 1;
            }
        }
        break;
    case 2:
        child = Actor_AllocEnemy();
        if (child) {
            child->active = 1;
            child->type = OBJ_ENEMY_X01_DISPATCH_MOVE;
            child->dirFlags = 1;
            child->drawMode = 2;
            child->x.h.i = 4187;
            child->y.h.i = -1748;
            child->subtype = 0;
            child->variant = 0;
            child->z.h.i = 1340;
            ((X01Trigger *)obj)->target = child;
            obj->state = 1;
        }
        break;
    }
}

/* Check the progress-specific trigger and latch the input while the player is in range. */
s16 x01_CheckProgSpecificTriggerLatch(Obj *obj) {
    X01Trigger *trigger = (X01Trigger *)obj;
    Obj *target = trigger->target;
    s32 success = 0;
    u16 pressed;

    switch (g_EvReadySetGo) {
    case 1:
        switch (g_ReadySetGoPhase) {
        case 0:
            if (g_PlayerXRef[1] >= 411) {
                success = 1;
            }
            break;
        case 1:
            success = 1;
            break;
        case 2:
            success = 1;
            break;
        }
        break;
    case 2:
        if (g_PlayerHitFlag && (u16)(g_PlayerXRef[1] - target->xRef->h.i + 32) < 64 &&
            (u16)(g_PlayerY + 1748) < 4) {
            if (trigger->armed) {
                success = 1;
#ifdef VERSION_JP
            } else {
#else
            } else if (g_PlayerControlMode == 1) {
#endif
                pressed = sp_PadPressed;
                if (pressed & X01_TALK_BTN) {
                    success = 1;
                    g_EventLocked = 1;
                    g_PlayerStatusFlags = 1;
                    trigger->armed = 1;
                }
            }
        }
        break;
    case 3:
#ifdef VERSION_JP
        if (g_PlayerHitFlag &&
            (u16)(g_PlayerXRef[1] - target->xRef->h.i + 32) < 64 && g_PlayerY >= -380) {
            if (trigger->armed) {
                success = 1;
            } else {
#else
        if (g_PlayerState == 1 && g_PlayerHitFlag &&
            (u16)(g_PlayerXRef[1] - target->xRef->h.i + 32) < 64 && g_PlayerY >= -380) {
            if (trigger->armed) {
                success = 1;
            } else if (g_PlayerControlMode == 1) {
#endif
                pressed = sp_PadPressed;
                if (pressed & X01_TALK_BTN) {
                    success = 1;
                    g_EventLocked = 1;
                    g_PlayerStatusFlags = 1;
                    g_InputLocked = 1;
                    trigger->armed = 1;
                }
            }
        }
        break;
    case 255:
        success = 1;
        break;
    }
    return success;
}

/* Move the player to the event position and wait for the message to close. */
void x01_MovePlayerEventPosWait(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    Obj *message;

    switch (obj->substate) {
    case 0:
        g_EventLocked = 1;
        g_InputLocked = 1;
        /* Set facing before switching the player state. */
        *(volatile u16 *)&g_Player.dirFlags = 0;
        g_PlayerState = 5;
        g_PlayerSubstate = 100;
        g_PlayerSubstate2 = 0;
        common_StartAnimAtFrame(&g_Player, 2, 0);
        obj->substate++;
        /* fall through */
    case 1:
        g_Player.xRef->w += 65536;
#ifndef VERSION_JP
        g_Player.y.w += 5 * 65536;
        Coll_ProbeGroundThreePoints(&g_Player, 0, 0);
#endif
        if (g_Player.xRef->h.i >= 633) {
            target->dirFlags = 0;
            g_Player.parent = Text_CreateAtPos(2, 25, 128, 108);
            common_StartAnimAtFrame(&g_Player, 0, 0);
            obj->substate++;
        }
        break;
    case 2:
        message = g_Player.parent;
        if (message->state == 2) {
            message->state = 3;
            g_GameplayActive = 1;
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            g_ReadySetGoPhase = 1;
            g_PlayerStatusFlags = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            target->subtype = 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run one of two conversations and restore player control after the final delay. */
void x01_RunOneTwoConversationsRestore(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    /* Separate message and progress pointers preserve the register choices in each phase. */
    Obj *message, *finalMessage;
    u8 *phase, *progress, *result;

    switch (obj->substate) {
    case 0:
        g_ReadySetGoStarted = 0;
        obj->substate++;
        break;
    case 1:
#ifdef VERSION_JP
        if (g_PlayerHitFlag && (u16)(g_PlayerY + 1750) < 6) {
            progress = &g_ReadySetGoStarted;
            if (!*progress) {
                g_Player.active = 1;
                g_PlayerDirFlags = 1;
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerContactState = 0;
                g_PlayerScriptFlagA = 0;
                g_PlayerAreaFlag = 0;
                g_PlayerStatusFlags = 0;
                if (target->substate != 5) {
                    target->substate = 5;
                    target->substate2 = 0;
                }
                *progress = 1;
                obj->substate++;
            } else if (*progress == 254) {
                g_Player.active = 1;
                g_PlayerDirFlags = 1;
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerContactState = 0;
                g_PlayerScriptFlagA = 0;
                g_PlayerAreaFlag = 0;
#else
        phase = &g_PlayerState;
        if (*phase == 1 && g_PlayerHitFlag && (u16)(g_PlayerY + 1750) < 6) {
            progress = &g_ReadySetGoStarted;
            if (!*progress) {
                g_Player.active = 1;
                g_PlayerDirFlags = 1;
                *phase = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerContactState = 0;
                g_PlayerScriptFlagA = 0;
                g_PlayerAreaFlag = 0;
                g_PlayerStatusFlags = 0;
                if (target->substate != 5) {
                    target->substate = 5;
                    target->substate2 = 0;
                }
                *progress = 1;
                obj->substate++;
            } else if (*progress == 254) {
                g_Player.active = 1;
                g_PlayerDirFlags = 1;
                *phase = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerContactState = 0;
                g_PlayerScriptFlagA = 0;
                g_PlayerAreaFlag = 0;
#endif
                g_PlayerStatusFlags = 0;
                if (target->substate != 5) {
                    target->substate = 5;
                    target->substate2 = 0;
                }
                obj->substate++;
            }
        }
        break;
    case 2:
        switch (g_ReadySetGoStarted) {
        case 254:
            g_PlayerParent = Text_CreateAtPos(2, 28, 128, 108);
            obj->substate++;
            break;
        case 255:
            g_PlayerParent = Text_CreateAtPos(2, 26, 128, 108);
            obj->substate++;
            break;
        }
        break;
    case 3:
        switch (g_ReadySetGoStarted) {
        case 254:
            message = g_PlayerParent;
            if (message->state == 2) {
                message->state = 3;
                g_PlayerParent = Text_CreateAtPos(2, 29, 128, 108);
                obj->substate++;
            }
            break;
        case 255:
            message = g_PlayerParent;
            if (message->state == 2) {
                message->state = 3;
                g_PlayerParent = Text_CreateAtPos(2, 27, 128, 108);
                obj->substate++;
            }
            break;
        }
        break;
    case 4:
        finalMessage = g_PlayerParent;
        if (finalMessage->state == 2) {
            finalMessage->state = 3;
            target->subtype = 0;
            switch (g_ReadySetGoStarted) {
            case 254:
                target->substate = 1;
                target->substate2 = 0;
                obj->clut = 4;
                obj->substate = 6;
                break;
            case 255:
                target->dirFlags = 0;
                target->substate = 3;
                target->substate2 = 0;
                Inventory_Add(102, 1, 1);
                Audio_InvalidateAndRestart(181, 0);
                obj->clut = 180;
                obj->substate = 5;
                break;
            }
        }
        break;
    case 5:
        if (--obj->clut <= 0) {
            obj->clut = 120;
            obj->substate++;
        }
        break;
    case 6:
        if (--obj->clut <= 0) {
            result = &g_ReadySetGoStarted;
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            g_PlayerStatusFlags = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            ((X01Trigger *)obj)->armed = 0;
            switch (*result) {
            case 254:
                g_ReadySetGoPhase = 0;
                *result = 0;
                g_EvReadySetGo = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                break;
            case 255:
                *result = 0;
                obj->state = 3;
                break;
            }
        }
        break;
    }
}

/* Turn the player and target toward each other, show a message and reload the area. */
void x01_TurnPlayerTargetTowardShow(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    Obj *message;

    switch (obj->substate) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        g_Player.anim = g_PlayerIdleAnim;
        Anim_ReloadCountdown(&g_Player);
        g_PlayerDirFlags = 0;
        target->state = 1;
        target->substate = 0;
        target->substate2 = 0;
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_Player.parent = Text_CreateAtPos(2, 30, 128, 108);
        g_Player.dirFlags = g_PlayerXRef[1] > target->xRef->h.i;
        target->dirFlags = g_PlayerXRef[1] < target->xRef->h.i;
        obj->substate++;
        /* fall through */
    case 1:
        message = g_Player.parent;
        if (message->state == 2) {
            message->state = 3;
            g_GameState.areaTransitionState = 3;
            obj->substate++;
        }
        break;
    case 2:
        if (g_GameState.areaTransitionState == 1) {
            g_EvReadySetGo = 1;
            g_ReadySetGoPhase = 0;
            g_ReadySetGoStarted = 0;
            g_NextStage = g_Stage;
            g_NextArea = g_Area;
            g_NextEntry = 0;
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
}

/* Show the event message, then return control to the player and reset the target. */
void x01_ShowEventMsgReturnCtrl(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    Obj *message;

    switch (obj->substate) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        g_Player.anim = g_PlayerIdleAnim;
        Anim_ReloadCountdown(&g_Player);
        target->dirFlags = 0;
        g_PlayerDirFlags = 0;
        g_Player.parent = Text_CreateAtPos(2, 25, 128, 108);
        common_StartAnimAtFrame(&g_Player, 0, 0);
        obj->substate++;
        break;
    case 1:
        message = g_Player.parent;
        if (message->state == 2) {
            message->state = 3;
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            g_EvReadySetGo = 1;
            g_ReadySetGoPhase = 1;
            g_PlayerStatusFlags = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            target->subtype = 1;
            target->substate = 1;
            target->substate2 = 0;
            target->dirFlags = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

void x01_TurnPlayerTargetTowardShow(Obj *obj);
void x01_ShowEventMsgReturnCtrl(Obj *obj);

/* Select the event handler from the two progress bytes. */
void x01_SelectEventHandlerTwoProg(Obj *obj) {
    switch (g_EvReadySetGo) {
    case 1:
        switch (g_ReadySetGoPhase) {
        case 0:
            x01_MovePlayerEventPosWait(obj);
            break;
        case 1:
            x01_RunOneTwoConversationsRestore(obj);
            break;
        }
        break;
    case 2:
        if (g_ReadySetGoPhase == 0) {
            x01_TurnPlayerTargetTowardShow(obj);
        }
        break;
    case 3:
        if (g_ReadySetGoPhase == 0) {
            x01_ShowEventMsgReturnCtrl(obj);
        }
        break;
    case 0xFF:
        x01_RunOneTwoConversationsRestore(obj);
        break;
    }
}

/* Set the object state to 3. */
void x01_ObjClose3(Obj *obj) {
    obj->state = 3;
}

/* Link the two targets and spawn at most thirty children according to progress. */
void x01_LinkTwoTargetsSpawnThirty(Obj *obj) {
    Obj *first, *second;
    s16 count, i;

    obj->state = 3;
    if (g_EvLeafButterflies == 255) {
        return;
    }
    first = (Obj *)PoolD4b_Alloc();
    if (first) {
        {
            /* Keep both reads of the scratchpad table pointer. */
            u8 *table = *(u8 *volatile *)&sp_StageAnimData;

            first->active = 1;
            first->type = 6;
            first->dirFlags = 0;
            first->drawMode = 16;
            first->subtype = 0;
            first->variant = 0;
            first->depth = 0;
            *(u8 **)((u8 *)first + 0xA0) = *(u8 *volatile *)&sp_StageAnimData + ((u32 *)table)[1];
            first->x.h.i = 3522;
            first->y.h.i = -933;
            first->interactFlag = 1;
            first->z.h.i = 2176;
        }
        ((X01Trigger *)obj)->target = first;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
    }
    second = (Obj *)PoolD4b_Alloc();
    if (second) {
        {
            /* Keep both reads of the scratchpad table pointer. */
            u8 *table = *(u8 *volatile *)&sp_StageAnimData;

            second->active = 1;
            second->type = 6;
            second->dirFlags = 0;
            second->drawMode = 16;
            second->subtype = 1;
            second->variant = 0;
            second->depth = 0;
            *(u8 **)((u8 *)second + 0xA0) = *(u8 *volatile *)&sp_StageAnimData + ((u32 *)table)[2];
            second->x.h.i = 3522;
            second->y.h.i = -933;
            second->interactFlag = 1;
            second->z.h.i = 2176;
        }
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
    }
    /* The original links the pair unconditionally, assuming both allocations succeed. */
    first->child = second;
    /* Finish linking the objects before reading the child count. */
    *(Obj *volatile *)&second->parent = first;
    count = g_LeafButterflyDelivered;
    if (count > 30) {
        count = 30;
    }
    for (i = 0; i < count; i++) {
        common_SpawnFallingBlinkWithParent((s32)first, 2, first->x.h.i, first->y.h.i, 2172);
    }
}

/* Test whether the progress flag is below 0xFF. */
s32 x01_TestProgFlagFF(void) {
    return g_EvLeafButterflies != 0xFF;
}

extern u8 g_X01EventDoneA, g_TearsFlowerFlag;
extern Obj *g_ScenePartnerObj;

typedef struct X01Lift {
    u8 pad0[5];
    u8 phase;
    u8 pad6[2];
    s16 timer;
    s16 delay;
    u8 padC[4];
    s32 x, y;
    u8 pad18[4];
    Obj *target;
    u8 pad20[20];
    s16 playerX, playerY, partnerX, partnerY;
} X01Lift;

/* Shake the target, then raise it with the player and partner before the area change. */
void x01_ShakeTargetRaisePlayerPartner(Obj *obj) {
    X01Lift *lift = (X01Lift *)obj;
    Obj *target = lift->target;
    Obj *partner;
    struct {
        s16 x, padX, y, padY, z;
    } *position;
    s16 **animation;
    s16 count, i, dx, dy;

    switch (lift->phase) {
    case 0:
        lift->phase++;
        /* fall through */
    case 1:
        if (g_TearsFlowerFlag) {
            count = g_InvLeafButterfly;
            if (count > 30) {
                count = 30;
            }
            i = 0;
            if (count > 0) {
                /* Start at the integer half of the player X coordinate. */
                position = (void *)&g_PlayerX;
                do {
                    dx = Rand() & 3;
                    dy = Rand() & 3;
                    common_SpawnFallingBlinkWithParent((s32)target, 1, (s16)(position->x + dx), (s16)(position->y - dy),
                                  (s16)(position->z - 16));
                } while (++i < count);
            }
            g_X01EventDoneA = 1;
            g_TearsFlowerFlag = 0;
        }
        if (g_EvLeafButterflies == 2) {
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_EventLocked = 1;
            /* The animation field at player offset 0x24 supplies the base for both accesses. */
            animation = &g_PlayerAnim;
            *animation = (s16 *)g_PlayerIdleAnim;
            Anim_ReloadCountdown((Obj *)((u8 *)animation - 0x24));
            lift->x = target->xRef->w;
            lift->y = target->y.w;
            lift->phase++;
            lift->timer = 60;
        }
        break;
    case 2:
        target->xRef->w = lift->x + ((Rand() & 3) * 256 - 384) * 256;
        target->y.w = lift->y + ((Rand() & 7) * 256 - 896) * 256;
        if (lift->timer && --lift->timer <= 0) {
            g_EvLeafButterflies = 3;
        }
        if (g_EvLeafButterflies == 4) {
            target->xRef->w = lift->x;
            target->y.w = lift->y;
            /* Clear the vertical speed before loading the player position. */
            *(volatile s32 *)&lift->y = 0;
            dx = g_PlayerXRef[1] - target->xRef->h.i;
            partner = g_ScenePartnerObj;
            /* Keep the partner lookup ahead of the player offset stores. */
            *(volatile s16 *)&lift->playerX = dx;
            lift->playerY = g_PlayerY - target->y.h.i;
            lift->partnerX = partner->xRef->h.i - target->xRef->h.i;
            lift->partnerY = partner->y.h.i - target->y.h.i;
            lift->delay = 0;
            lift->phase++;
        }
        break;
    case 3:
        if (--lift->delay <= 0) {
            lift->delay = 60;
            lift->phase++;
        }
        break;
    case 4:
        lift->timer = (lift->timer + 2) & 255;
        target->xRef->w = lift->x + Math_SinScale(lift->timer, 64) * 256;
        target->y.w += lift->y * 256;
        g_PlayerXRef[1] = target->xRef->h.i + lift->playerX;
        g_PlayerY = target->y.h.i + lift->playerY;
        partner = g_ScenePartnerObj;
        /* Reload the target position pointer after moving the player. */
        partner->xRef->h.i = (*(Fix32 *volatile *)&target->xRef)->h.i + lift->partnerX;
        partner->y.h.i = target->y.h.i + lift->partnerY;
        lift->y -= 8;
        if (--lift->delay <= 0) {
            g_LeafButterflyReadyFlag = 1;
            g_GameState.areaTransitionState = 3;
            lift->phase++;
        }
        break;
    case 5:
        if (g_GameState.areaTransitionState == 1) {
            g_NextStage = 19;
            g_NextArea = 2;
            g_NextEntry = 1;
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
            lift->phase++;
        }
        break;
    }
}

/* Set the object state to 3. */
void x01_ObjClose4(Obj *obj) {
    obj->state = 3;
}


/* Initialize the first input trigger, run its armed event or release the task. */
void x01_InitFirstInputTriggerRun(X01Trigger *trigger) {
    switch (trigger->state) {
    case 0:
        {
            Obj *obj;

            if (g_EvALostChild < 2 && !(g_AbilityFlags & 0x100)) {
                obj = Actor_AllocEnemy();
                if (obj) {
                    obj->active = 1;
                    obj->type = OBJ_ENEMY_X01_STAGE_MODEL_ACTOR;
                    obj->drawMode = 2;
                    obj->x.h.i = 4187;
                    obj->y.h.i = -1286;
                    obj->dirFlags = 0;
                    obj->subtype = 0;
                    obj->variant = 0;
                    obj->z.h.i = 1146;
                    trigger->target = obj;
                }
                trigger->state = 1;
            } else {
                trigger->state = 3;
            }
        }
        break;
    case 1:
#ifdef VERSION_JP
        {
            Obj *target = trigger->target;
            s32 success = 0;
            s16 result;
            u16 pressed;

            if (g_EvALostChild >= 2) {
                result = 0;
                goto check;
            }
            if (g_AbilityFlags & 0x100) {
                goto done;
            }
            if (g_PlayerHitFlag == 0) {
                goto done;
            }
            if ((u16)(g_PlayerY + 1290) >= 16) {
                goto done;
            }
            if ((u16)(g_PlayerXRef[1] - target->xRef->h.i + 48) >= 96) {
                goto done;
            }
            if (trigger->armed) {
                success = 1;
            } else {
                pressed = sp_PadPressed;
                if (pressed & X01_TALK_BTN) {
                    success = 1;
                    trigger->armed = 1;
                    g_EventLocked = 1;
                    g_PlayerStatusFlags = 1;
                }
            }
        done:
            result = success;
        check:
            if (result) {
                x01_ShowMsgStageLaunchTarget(trigger);
            }
        }
#else
        if ((s16)x01_ArmAreaEventPlayerNear(trigger)) {
            x01_ShowMsgStageLaunchTarget(trigger);
        }
#endif
        break;
    case 2:
        trigger->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)trigger);
        break;
    }
}


/* Initialize the second input trigger, run its armed event or release the task. */
void x01_InitSecondInputTriggerRun(Obj *obj) {
    switch (obj->state) {
    case 0:
        x01_SpawnTriggerTargetLinkSecond((X01Trigger *)obj);
        break;
    case 1:
        {
            u32 mode = g_InfoCarriedItemState;
            s32 success = 0;
            u16 pressed;

            if (mode == 0) {
                goto done;
            }
            if (mode >= 4) {
                goto done;
            }
            if (g_PlayerHitFlag == 0 || (u32)((u16)g_PlayerXRef[1] - 2733) >= 64 || g_PlayerY < -271) {
                goto done;
            }
            if (obj->animTimer != 0) {
                success = 1;
                goto done;
            }
#ifndef VERSION_JP
            if (g_PlayerControlMode == 1) {
#endif
                pressed = sp_PadPressed;
                if (pressed & X01_TALK_BTN) {
                    success = 1;
                    g_EventLocked = 1;
                    g_PlayerStatusFlags = 1;
                    obj->animTimer = 1;
                }
#ifndef VERSION_JP
            }
#endif
        done:
            if ((s16)success) {
                x01_FaceTargetMsgModeOpen(obj);
            }
        }
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

void x01_ActivateTriggerTargetCouldSpawned(Obj *obj);

/* Initialize, dispatch the selected event when ready, or release the task. */
void x01_InitDispatchEventReadyRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x01_ActivateTriggerTargetCouldSpawned(obj);
        break;
    case 1:
        if (x01_CheckProgSpecificTriggerLatch(obj)) {
            switch (g_EvReadySetGo) {
            case 1:
                switch (g_ReadySetGoPhase) {
                case 0:
                    x01_MovePlayerEventPosWait(obj);
                    break;
                case 1:
                    x01_RunOneTwoConversationsRestore(obj);
                    break;
                }
                break;
            case 2:
                if (g_ReadySetGoPhase == 0) {
                    x01_TurnPlayerTargetTowardShow(obj);
                }
                break;
            case 3:
                if (g_ReadySetGoPhase == 0) {
                    x01_ShowEventMsgReturnCtrl(obj);
                }
                break;
            case 0xFF:
                x01_RunOneTwoConversationsRestore(obj);
                break;
            }
        }
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}


/* Initialize the task, update while progress is incomplete, or finish and release it. */
void x01_InitTaskUpdateProgIncomplete(Obj *obj) {
    s32 active;

    switch (obj->state) {
    case 0:
        x01_LinkTwoTargetsSpawnThirty(obj);
        break;
    case 1:
        active = g_EvLeafButterflies != 0xFF;
        if (active) {
            x01_ShakeTargetRaisePlayerPartner(obj);
        }
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern s16 x01_randClutTable[];

/* Start the spawn timer on a 32-unit boundary and track up to two children. */
void x01_StartSpawnTimerOn32(Obj *obj) {
    s16 *work = (s16 *)&obj->dispatchList;
    Obj *child;
    u16 position;

    switch (obj->state) {
    case 0:
        work[0] = 0;
        work[1] = 0;
        work[2] = 0;
        /* Set the delay before checking the progress flag. */
        *(volatile s16 *)&obj->clut = x01_randClutTable[Rand() & 7];
        if (g_EvSaveTheDwarves) {
            obj->state++;
        } else {
            obj->state = 3;
        }
        break;
    case 1:
        position = sp_ViewLeft;
        if ((u32)(position - 1000) >= 1181 || work[0] >= 2) {
            break;
        }
        if (!(position & 31)) {
            work[1] = 1;
            if (--obj->clut != -1) {
                break;
            }
        } else {
            if (work[1] != 1 || --obj->clut != -1) {
                break;
            }
            work[1] = 0;
        }
        obj->clut = x01_randClutTable[Rand() & 7];
        child = Actor_AllocEnemy();
        if (child) {
            child->active = 2;
            child->type = OBJ_ENEMY_STAGE_CONTACT;
            /* Initialize facing and x before reading the camera position. */
            *(volatile u16 *)&child->dirFlags = 0;
            child->subtype = 8;
            child->variant = 0;
            *(volatile s16 *)&child->x.h.i = 0;
            child->y.h.i = sp_CameraY;
            child->z.h.i = 0;
            (*(s16 *)&obj->dispatchList)++;
            child->child = (Obj *)work;
        }
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern struct { s32 x, y, z; } sp_CamPosX32;
extern Pair16 x01_spawnOffsetPairs[];
extern s16 x01_randClutTableB[];

/* Spawn up to two objects with randomized delays and positions. */
void x01_SpawnUpTwoObjsRandomized(Obj *obj) {
    Obj *child;
    s32 index;

    switch (obj->state) {
    case 0:
        /* Start the timer before publishing the spawner. */
        *(volatile s16 *)&obj->clut = 600;
        *(s16 *)&obj->drawMode = 0;
        g_ActiveTargetObj = (u32)obj;
        obj->state++;
        break;
    case 1:
        if (*(s16 *)&obj->drawMode < 2 && --obj->clut == -1) {
            obj->clut = x01_randClutTableB[Rand() & 3];
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 2;
                child->type = OBJ_ENEMY_X01_SHAKING_CHAIN;
                child->subtype = (*(u8 *)&sp_FrameCount + sp_LoopIdx) & 1;
                child->variant = 0;
                index = Rand() & 3;
                child->x.w = sp_CamPosX32.x;
                child->y.w = x01_spawnOffsetPairs[index].dy * 65536;
                /* Store z before reloading the spawner to increment its count. */
                *(volatile s32 *)&child->z.w = x01_spawnOffsetPairs[index].dx * 65536;
                (*(s16 *)&((Obj *)g_ActiveTargetObj)->drawMode)++;
            }
        }
        break;
    case 2:
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
