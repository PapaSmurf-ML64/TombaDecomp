#include "common.h"

/* Test whether the player reached the position threshold. */
s32 x00_PlayerReachedThreshold(void) {
    return g_PlayerXRef[1] >= 0xD9;
}

#ifdef VERSION_JP
extern u16 sp_BtnCancel;
#endif
extern u8 g_X00BananasFlag, g_PlayerHitFlagAlt;
extern s16 g_PlayerVelX, g_PlayerVelY;
extern void *x00_npcAnimE, *x00_npcAnimL, *x00_npcAnimC, *x00_npcAnimM, *x00_npcAnimN, *x00_npcAnimO;
extern struct SpawnDesc x00_spawnDescA;

void common_SpawnStageEffect(s32, s16, s16, s16);

/* Coordinate player movement and dialogue with the linked actor. */
void x00_CoordPlayerMoveDialogLinked(Obj *obj) {
    Obj *actor = *(Obj **)&obj->dispatchList;
    Fix32 pos[3];
    u8 *state;
    u8 *ready;
    u8 *message;

    switch (obj->substate) {
    case 0:
        state = &g_PlayerState;
        g_InputLocked = 1;
        if (*state == 5) break;
        if (g_PlayerXRef[1] > 304) g_PlayerXRef[1] = 304;
        g_PlayerBrightness = 1;
        *(volatile s16 *)&obj->clut = 100;
        g_PlayerDirFlags = 0;
        *state = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate++;
        break;
    case 1:
        ready = &g_PlayerHitFlag;
        if (*ready && --obj->clut == 0) {
            g_PlayerDirFlags = 0;
            g_PlayerWork[9] = 5;
            g_PlayerGroundState = 1;
            *ready = 0;
            g_PlayerVelX2 = 544;
            g_PlayerState = 6;
            g_PlayerMoveSpeed = 0;
            g_PlayerVelX = 0;
            g_PlayerVelY = 0;
            g_PlayerVelY2 = 0;
            g_PlayerSubstate = 4;
            g_PlayerSubstate2 = 0;
            obj->substate++;
        }
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            if (g_PlayerHitFlag) {
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                obj->substate2++;
            }
            break;
        case 1:
            if (g_PlayerXRef[1] > 600 && g_PlayerHitFlag) {
                actor->anim = x00_npcAnimO;
                Anim_ReloadCountdown(actor);
                g_PlayerParent = Text_CreateAtPos(7, g_X00IntroNpcMsgStep, 208, 108);
                actor->anim = x00_npcAnimL;
                Anim_ReloadCountdown(actor);
                obj->clut = 48;
                obj->substate2 = 0;
                obj->substate++;
            }
            break;
        }
        break;
    case 3:
        Anim_Tick(actor);
        if (g_PlayerParent->state != 2) break;
        message = &g_X00IntroNpcMsgStep;
        switch (*message) {
        case 0:
            switch (obj->substate2) {
            case 0:
                *(volatile s16 *)&obj->clut = 32;
                actor->anim = x00_npcAnimN;
                Anim_ReloadCountdown(actor);
                obj->substate2++;
                break;
            case 1:
                actor->xRef->h.i++;
                if (--obj->clut == 0) {
                    g_PlayerState = 6;
                    g_PlayerSubstate = 5;
                    g_PlayerSubstate2 = 0;
                    g_PlayerWork[9] = 10;
                    g_PlayerVelX2 = -296;
                    g_PlayerHitFlag = 0;
                    obj->substate2++;
                }
                break;
            case 2:
                if (g_PlayerHitFlag) {
                    g_PlayerState = 6;
                    g_PlayerSubstate = 3;
                    g_PlayerSubstate2 = 0;
                    common_SpawnStageEffect(0, g_PlayerX, g_PlayerY - 8, g_PlayerZ);
                    common_SpawnStageEffect(2, g_PlayerX, g_PlayerY - 8, g_PlayerZ);
                    g_PlayerRotZ = 0;
                    obj->clut = 400;
                    obj->substate2++;
                }
                break;
            case 3:
#ifdef VERSION_JP
                if (--obj->clut == 0) {
                    ((struct { Obj *v; } *)&g_PlayerParent)->v->state = 3;
                    g_PlayerParent = Text_CreateAtPos(7, ++*message, 288, 108);
                    actor->anim = x00_npcAnimC;
                    Anim_ReloadCountdown(actor);
                    obj->substate2 = 0;
                }
#else
                if (*(u16 *)g_PlayerAnim == 61) Pad_StartVibration(0, 0, 255, 4);
                if (--obj->clut == 0) {
                    g_PlayerParent->state = 3;
                    g_PlayerParent = Text_CreateAtPos(7, ++*message, 288, 108);
                    actor->anim = x00_npcAnimC;
                    Anim_ReloadCountdown(actor);
                    obj->substate2 = 0;
                }
#endif
                break;
            }
            break;
        case 1:
            g_PlayerParent->state = 3;
            g_PlayerHitFlagAlt = 0;
            (*message)++;
            *(volatile s16 *)&obj->clut = 120;
            pos[0].h.i = actor->x.h.i;
            pos[1].h.i = actor->y.h.i;
            pos[2].h.i = actor->z.h.i;
            actor->anim = x00_npcAnimM;
            Anim_ReloadCountdown(actor);
            Obj_SpawnFromDesc(&x00_spawnDescA, (s32)pos, 0, 0, 1);
            obj->substate = 5;
            break;
        case 2:
            g_AbilityFlags |= 40;
            g_PlayerParent->state = 3;
            obj->clut = 2;
            actor->anim = x00_npcAnimE;
            Anim_ReloadCountdown(actor);
            *message = 3;
            obj->state = 3;
            break;
        }
        break;
    case 4:
        Anim_Tick(actor);
        if (--obj->clut == 0) {
            u8 *next = &g_X00IntroNpcMsgStep;

            g_PlayerParent = Text_CreateAtPos(7, ++*next, 288, 108);
            actor->anim = x00_npcAnimC;
            Anim_ReloadCountdown(actor);
            obj->substate = 3;
        }
        break;
    case 5:
        Anim_Tick(actor);
        if (obj->clut == 50) {
            Sound_PlayGetChannel(9);
            g_X00BananasFlag = 1;
            Inventory_Add(3, 1, 1);
        }
        if (--obj->clut == 0) {
            g_PlayerParent = Text_CreateAtPos(7, g_X00IntroNpcMsgStep, 288, 108);
            actor->anim = x00_npcAnimC;
            Anim_ReloadCountdown(actor);
            obj->substate = 3;
        }
        break;
    }
}

/* Set the object state to 3. */
void x00_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Spawn a type-0x14 object at the position selected by progress flags. */
void x00_SpawnCycleAnimNpc(Obj *obj) {
    u8 *state = (u8 *)obj + 0x1C;
    Obj *child;

    switch (g_EvWhoAreYou) {
    case 0:
        child = Actor_AllocEnemy();
        if (child != NULL) {
            child->active = 1;
            child->type = OBJ_ENEMY_X00_CYCLE_ANIM_NPC;
            child->dirFlags = 0;
            child->subtype = 0;
            child->x.h.i = 2616;
            child->y.h.i = -292;
            child->z.h.i = -40;
            *(Obj **)(state + 4) = child;
        }
        break;
    case 0xFF:
        obj->state = 3;
        return;
    default:
        child = Actor_AllocEnemy();
        if (child != NULL) {
            /* Halfword stores via byte offsets keep the flag read after setup. */
            child->active = 1;
            child->type = OBJ_ENEMY_X00_CYCLE_ANIM_NPC;
            *(u16 *)((u8 *)child + 0x2E) = 0;
            child->subtype = 0;
            *(s16 *)((u8 *)child + 0x12) = 2616;
            *(s16 *)((u8 *)child + 0x16) = -292;
            *(s16 *)((u8 *)child + 0x1A) = -40;
            if (g_AbilityFlags & 8) {
                if (g_AbilityFlags & 16) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_X00_CYCLE_ANIM_NPC;
                    child->dirFlags = 0;
                    child->subtype = 1;
                    child->x.h.i = 3113;
                    child->y.h.i = -739;
                    child->z.h.i = 90;
                }
            }
            *(Obj **)(state + 4) = child;
        }
        break;
    }
    obj->state = 1;
}

/* Check the player against the active target and latch the interaction. */
s16 x00_CheckPlayerTargetLatchInteract(Obj *obj) {
    Obj *target = *(Obj **)&obj->timer;
    s16 ready = 0;

    if (target->y.h.i < -500) {
        if (g_PlayerY == -739 && g_PlayerXRef[1] >= 3065) {
            if (*(u16 *)&obj->dispatchList) {
                ready = 1;
#ifdef VERSION_JP
            } else if (sp_PadPressed & sp_BtnCancel) {
#else
            } else if (g_PlayerControlMode == 1 && (sp_PadPressed & sp_BtnConfirm)) {
#endif
                g_PlayerStatusFlags = 0;
                *(u16 *)&obj->dispatchList = 1;
                ready = 1;
            }
        }
    } else if (g_PlayerState != 5 && g_PlayerY >= -299 &&
               (u16)(g_PlayerXRef[1] - 2586) < 40) {
        if (*(u16 *)&obj->dispatchList) {
            ready = 1;
#ifdef VERSION_JP
        } else if (sp_PadPressed & sp_BtnCancel) {
#else
        } else if (g_PlayerControlMode == 1 && (sp_PadPressed & sp_BtnConfirm)) {
#endif
            g_PlayerStatusFlags = 0;
            *(u16 *)&obj->dispatchList = 1;
            ready = 1;
        }
    }
    return ready;
}

extern u8 g_X00WiseManMsgStep;

/* Run the type-0x14 dialogue and select follow-ups from the progress flags. */
void x00_RunCycleAnimNpcDialog(Obj *obj) {
    u16 *facing;
    u32 *flags;
    Obj *target = *(Obj **)&obj->timer;

    switch (obj->substate) {
    case 0:
        facing = &g_Player.dirFlags;
        obj->clut = 20;
        *facing = 0;
        g_PlayerState = 1;
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        g_PlayerControlMode = 0;
        g_PlayerAnim = (s16 *)g_PlayerIdleAnim;
        Anim_ReloadCountdown(&g_Player);
        obj->substate++;
        break;
    case 1:
        if (--obj->clut == 0) {
            u8 *message = &g_X00WiseManMsgStep;
            *message = 0;
            if (g_AbilityFlags & 128) {
                if (g_AbilityFlags & 8) {
                    if (!(g_AbilityFlags & 16)) *message = 4;
                    else *message = 6;
                } else {
                    *message = 5;
                }
            }
            g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
            g_AbilityFlags |= 128;
            obj->substate++;
        }
        break;
    case 2:
        if (g_PlayerParent->state != 2) break;
        *(u16 *)&obj->dispatchList = 0;
        switch (g_X00WiseManMsgStep) {
        case 0:
            g_PlayerParent->state = 3;
            g_X00WiseManMsgStep = 1;
            obj->clut = 1;
            obj->substate = 4;
            *(u16 *)&obj->dispatchList = 1;
            break;
        case 1:
            g_PlayerParent->state = 3;
            g_X00WiseManMsgStep = 2;
            Audio_StartUncachedEntry(5, 0, 0);
            *(u16 *)&obj->dispatchList = 1;
            obj->clut = 360;
            obj->substate = 4;
            break;
        case 2:
            g_PlayerParent->state = 3;
            if (g_AbilityFlags & 24) {
                g_X00WiseManMsgStep = 3;
                g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
                obj->substate = 2;
                *(u16 *)&obj->dispatchList = 1;
            } else {
                obj->clut = 4;
                obj->substate = 3;
                *(u16 *)&obj->dispatchList = 1;
            }
            break;
        case 3:
            g_PlayerParent->state = 3;
            if (g_AbilityFlags & 8) {
                if (!(g_AbilityFlags & 16)) g_X00WiseManMsgStep = 4;
                else g_X00WiseManMsgStep = 7;
            } else {
                g_X00WiseManMsgStep = 5;
            }
            g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
            *(u16 *)&obj->dispatchList = 1;
            obj->substate = 2;
            break;
        case 4:
            g_PlayerParent->state = 3;
            if (g_AbilityFlags & 16) {
                g_X00WiseManMsgStep = 3;
                g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
                obj->substate = 2;
                *(u16 *)&obj->dispatchList = 1;
            } else {
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerStatusFlags = 0;
                obj->state = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                g_HudHidden = 0;
                g_InputLocked = 0;
                g_EventLocked = 0;
                *(u16 *)&obj->dispatchList = 0;
            }
            break;
        case 5:
            g_PlayerParent->state = 3;
            if (g_AbilityFlags & 8) {
                g_X00WiseManMsgStep = 3;
                g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
                obj->substate = 2;
                *(u16 *)&obj->dispatchList = 1;
            } else {
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerStatusFlags = 0;
                obj->state = 1;
                obj->substate = 0;
                obj->substate2 = 0;
                g_InputLocked = 0;
                g_EventLocked = 0;
                g_HudHidden = 0;
                *(u16 *)&obj->dispatchList = 0;
            }
            break;
        case 6:
            g_PlayerParent->state = 3;
            g_X00WiseManMsgStep = 7;
            g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
            *(u16 *)&obj->dispatchList = 1;
            obj->substate = 2;
            break;
        case 7:
            g_PlayerParent->state = 3;
            Audio_InvalidateAndRestart(5, 0);
            g_X00WiseManMsgStep = 8;
            obj->clut = 360;
            obj->substate = 5;
            *(u16 *)&obj->dispatchList = 1;
            break;
        case 8:
            g_PlayerParent->state = 3;
            g_X00WiseManMsgStep = 9;
            g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
            *(u16 *)&obj->dispatchList = 1;
            obj->substate = 2;
            break;
        case 9:
            g_PlayerParent->state = 3;
            g_X00WiseManMsgStep = 11;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            target->state = 2;
            target->substate = 2;
            target->substate2 = 0;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            g_HudHidden = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            *(u16 *)&obj->dispatchList = 0;
            g_PlayerStatusFlags = 0;
            break;
        }
        break;
    case 3:
        if (--obj->clut == 0) {
            flags = &g_AbilityFlags;
            g_PlayerTimer = 80;
            g_Player.active = 3;
            g_PlayerState = 5;
            /* Both views of the player facing field are cleared here. */
            g_Player.dirFlags = 0;
            g_PlayerDirFlags = 0;
            g_PlayerSubstate = 1;
            g_PlayerSubstate2 = 0;
            g_PlayerSubstate3 = 0;
            obj->state = 0;
            obj->substate = 0;
            *(u16 *)&obj->dispatchList = 0;
            g_PlayerStatusFlags = 0;
            g_HudHidden = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            *flags |= 128;
        }
        break;
    case 4:
        if (--obj->clut == 0) {
            g_PlayerParent = Text_CreateAtPos(6, g_X00WiseManMsgStep, 224, 108);
            obj->substate = 2;
            *(u16 *)&obj->dispatchList = 1;
        }
        break;
    case 5:
        if (--obj->clut == 0) {
            Audio_StartUncachedEntry(7, 0, 0);
            obj->clut = 300;
            obj->substate = 4;
            *(u16 *)&obj->dispatchList = 1;
        }
        break;
    }
}

/* Set the object state to 3. */
void x00_ObjClose2(Obj *obj) {
    obj->state = 3;
}

extern u8 g_HungryMonkeyFeedCount;

/* Spawn the selected type-0x15 target while the progress count is below six. */
void x00_SpawnApproachEnemyTarget(Obj *obj) {
#ifdef VERSION_JP
    Obj *child;

    if (g_AbilityFlags & 0x40) {
        obj->state = 3;
    }
    if (g_HungryMonkeyFeedCount < 6) {
        child = Actor_AllocEnemy();
        if (child) {
            child->active = 1;
            child->type = OBJ_ENEMY_X00_APPROACH_EVENT;
            child->dirFlags = 0;
            child->x.h.i = 312;
            child->y.h.i = -284;
            child->z.h.i = 0;
            *(Obj **)&obj->dispatchList = child;
        }
        obj->state = 1;
    } else {
        obj->state = 3;
    }
#else
    Obj **target = (Obj **)&obj->dispatchList;
    Obj *child;

    if (g_EvAHungryMonkey == 255) {
        obj->state = 3;
    }
    if (g_HungryMonkeyFeedCount < 6) {
        child = Actor_AllocEnemy();
        if (child) {
            child->active = 1;
            child->type = OBJ_ENEMY_X00_APPROACH_EVENT;
            if (g_X00MonkeyIntroSeen == 0) {
                child->dirFlags = 1;
                child->x.h.i = 320;
                child->y.h.i = -50;
                child->z.h.i = 0;
                child->subtype = 99;
            } else {
                child->dirFlags = 0;
                child->x.h.i = 312;
                child->y.h.i = -284;
                child->z.h.i = 0;
                child->subtype = 0;
            }
            *target = child;
        }
        obj->state = 1;
    } else {
        obj->state = 3;
    }
#endif
}

/* Count available event triggers and remember the type-0x15 target. */
s16 x00_CountAvailableEventTriggersRemember(Obj *obj) {
    s16 ready = 0;
    Obj **target = (Obj **)&obj->dispatchList;

    if (g_Area == 0) {
#ifdef VERSION_JP
        if (!(g_AbilityFlags & 0x40)) {
            if (g_PlayerY < -290 && g_Player.hitFlag &&
                (u16)(g_PlayerXRef[1] - 328) < 16 &&
                (sp_PadPressed & sp_BtnCancel) && !g_ItemUseActive) {
                g_PlayerStatusFlags = 1;
                g_EventLocked = 0;
                *(s16 *)&obj->anim = 1;
                ready++;
            }
            if (g_AbilityFlags & 0x20) {
#else
        if (g_EvAHungryMonkey != 255) {
            if (g_PlayerY < -290 && g_Player.hitFlag &&
                (u16)(g_PlayerXRef[1] - 328) < 16 && g_PlayerControlMode == 1 &&
                (sp_PadPressed & sp_BtnConfirm) && !g_ItemUseActive) {
                g_PlayerStatusFlags = 1;
                g_EventLocked = 0;
                *(s16 *)&obj->anim = 1;
                ready++;
            }
            if (g_InventoryCounts[3]) {
#endif
                if (!g_HungryMonkeyFeedCount) {
                    if (g_PlayerY < -272) {
                        if (g_PlayerActionId == 3) {
                            if (g_PlayerThrownObj->type == 0x15) {
                                ready++;
                                g_EventLocked = 0;
                                g_PlayerStatusFlags = 0;
                                *target = g_PlayerThrownObj;
                                *(s16 *)&obj->anim = 0;
                            }
                        } else if (g_ItemUseActive && g_ActiveItemId == 3) {
                            ready++;
                            g_EventLocked = 1;
                            g_PlayerStatusFlags = 1;
                            *(s16 *)&obj->anim = 0;
                        }
                    }
                } else if (g_PlayerY < -272 && g_PlayerXRef[1] < 380 && g_Player.hitFlag) {
                    /* Keep a single address for both writes to the event flag. */
                    u8 *active = &g_EventLocked;

                    ready++;
                    *active = 0;
                    g_PlayerStatusFlags = 0;
                    *(s16 *)&obj->anim = 0;
                    if (g_ItemUseActive && g_ActiveItemId == 3) {
                        *active = 1;
                        g_PlayerStatusFlags = 1;
                        *(s16 *)&obj->anim = 0;
                    }
                }
            } else if (!g_HungryMonkeyFeedCount) {
                if (g_PlayerY < -272 && g_PlayerActionId == 3 && g_PlayerThrownObj->type == 0x15) {
                    ready++;
                    g_EventLocked = 0;
                    g_PlayerStatusFlags = 0;
                    *target = g_PlayerThrownObj;
                    *(s16 *)&obj->anim = 0;
                }
            } else if (g_PlayerY < -272 && g_PlayerXRef[1] < 380 && g_Player.hitFlag) {
                ready++;
                g_EventLocked = 0;
                g_PlayerStatusFlags = 0;
                *(s16 *)&obj->anim = 0;
            }
        } else {
#ifdef VERSION_JP
            obj->state = 2;
#else
            if (g_FlagAbility40Got) ready++;
            if (!(g_AbilityFlags & 0x40) || g_SacredFishActive) ready++;
            if (!ready) obj->state = 2;
#endif
        }
    }
    return ready;
}

extern struct SpawnDesc x00_spawnDescB;
extern void *x00_npcAnimA, *x00_npcAnimD, *x00_npcAnimF, *x00_npcAnimG, *x00_npcAnimB;

/* Run the type-0x15 event, including the progress-dependent dialogue and actor animations. */
void x00_RunApproachEnemyDialog(Obj *obj) {
    Obj *actor = *(Obj **)&obj->dispatchList;
    Fix32 pos[3];
    s16 active;

    switch (obj->substate) {
    case 0:
        g_InputLocked = 1;
        if (*(u16 *)&obj->anim) {
            g_PlayerStatusFlags = 1;
            g_HungryMonkeyFeedCount = 1;
            obj->substate = 3;
            break;
        }
        active = 0;
#ifdef VERSION_JP
        if ((g_AbilityFlags & 0x20) && g_ItemUseActive) active = g_ActiveItemId == 3;
#else
        if (g_InventoryCounts[3] && g_ItemUseActive) active = g_ActiveItemId == 3;
#endif
        if (active) {
            g_PlayerDirFlags = 1;
            g_HungryMonkeyFeedCount = 2;
            g_HudHidden = 1;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_PlayerControlMode = 0;
            g_PlayerParent = Text_CreateAtPos(4, g_HungryMonkeyFeedCount, 128, 108);
            actor->anim = x00_npcAnimF;
            Anim_ReloadCountdown(actor);
            actor->state = 2;
            actor->substate = 4;
            actor->substate2 = 0;
        } else {
            g_HungryMonkeyFeedCount = 0;
            g_PlayerParent = Text_CreateAtPos(4, g_HungryMonkeyFeedCount, 128, 108);
        }
        obj->substate++;
        break;
    case 1:
        Anim_Tick(actor);
        if (g_PlayerParent->state != 2) break;
        switch (g_HungryMonkeyFeedCount) {
        case 0:
            g_PlayerParent->state = 3;
            actor->state = 2;
            actor->substate = 1;
            actor->substate2 = 0;
            g_PlayerDirFlags = 1;
            g_PlayerState = 6;
            g_PlayerSubstate = 5;
            g_PlayerSubstate2 = 0;
            g_PlayerWork[9] = 10;
            g_PlayerMoveSpeed = 0;
            g_PlayerVelX = 0;
            g_PlayerVelY = 0;
            g_PlayerVelX2 = 192;
            g_PlayerHitFlag = 0;
            g_HungryMonkeyFeedCount = 1;
            obj->substate = 3;
            break;
        case 1:
            g_PlayerParent->state = 3;
            actor->anim = x00_npcAnimD;
            Anim_ReloadCountdown(actor);
            actor->active = 1;
            actor->state = 1;
            actor->substate = 0;
            actor->substate2 = 0;
            if (!g_EvAHungryMonkey) {
                Audio_StartUncachedEntry(166, 0, 0);
                obj->clut = 300;
                obj->substate = 6;
                obj->substate2 = 0;
                obj->substate3 = 0;
            } else {
                g_HungryMonkeyFeedCount = 0;
                g_PlayerDirFlags = 1;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerVelX2 = 0;
                g_PlayerVelY2 = 0;
                g_PlayerHitFlag = 1;
                g_PlayerWork[9] = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                *(u16 *)&obj->anim = 0;
                g_PlayerStatusFlags = 0;
                g_InputLocked = 0;
                g_EventLocked = 0;
                g_HudHidden = 0;
            }
            break;
        case 2:
            g_PlayerParent->state = 3;
#ifdef VERSION_JP
            pos[0].h.i = g_PlayerX - 32;
            pos[1].h.i = g_PlayerY;
            pos[2].h.i = g_PlayerZ;
#else
            pos[0].h.i = actor->xRef->h.i + 16;
            pos[1].h.i = actor->y.h.i;
            pos[2].h.i = actor->xRef2->h.i;
#endif
            Obj_SpawnFromDesc(&x00_spawnDescB, (s32)pos, 0, 0, 1);
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            actor->active = 1;
            g_HungryMonkeyFeedCount = 3;
            Inventory_Remove(3, 1);
#ifdef VERSION_JP
            obj->clut = 80;
            obj->substate = 4;
#else
            *(volatile s16 *)&obj->clut = 80;
            obj->substate = 4;
            if (g_FlagAbility40Got) obj->substate = 7;
#endif
            break;
        case 3: {
            u8 *message = &g_HungryMonkeyFeedCount;

            g_PlayerParent->state = 3;
            *message = 4;
            *message += g_ControlScheme;
            actor->anim = x00_npcAnimB;
            Anim_ReloadCountdown(actor);
            obj->substate = 4;
            break;
        }
        case 4: case 5: case 6: case 7: case 8: case 9: {
            u8 *message;

            g_PlayerParent->state = 3;
            actor->anim = x00_npcAnimA;
            Anim_ReloadCountdown(actor);
            message = &g_HungryMonkeyFeedCount;
            *message = 10;
            *message += g_ControlScheme;
            obj->substate = 4;
            break;
        }
        case 10: case 11: case 12: case 13: case 14: case 15:
            g_PlayerParent->state = 3;
            Audio_InvalidateAndRestart(166, 0);
            obj->substate = 5;
#ifdef VERSION_JP
            Text_AllocObject(12, 3);
#else
            if (!g_FlagAbility40Got) Text_AllocObject(12, 3);
#endif
            actor->state = 2;
            actor->substate = 3;
            actor->substate2 = 0;
            obj->clut = 80;
            break;
        }
        break;
    case 3: {
        u8 *ready;

        Anim_Tick(actor);
        ready = &g_Player.hitFlag;
        if (*ready) {
            actor->active = 1;
            actor->anim = x00_npcAnimG;
            Anim_ReloadCountdown(actor);
            actor->state = 2;
            actor->substate = 4;
            actor->substate2 = 0;
            g_PlayerDirFlags = 1;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            *ready = 4;
            g_PlayerAnim = (s16 *)g_PlayerIdleAnim;
            Anim_ReloadCountdown(&g_Player);
            g_HungryMonkeyFeedCount = 1;
            g_PlayerParent = Text_CreateAtPos(4, g_HungryMonkeyFeedCount, 128, 108);
            obj->substate = 1;
        }
        break;
    }
    case 4:
        if (obj->clut == 10) Sound_PlayGetChannel(9);
        if (--obj->clut <= 0) {
            g_PlayerParent = Text_CreateAtPos(4, g_HungryMonkeyFeedCount, 128, 108);
            obj->substate = 1;
        }
        break;
    case 5:
        if (--obj->clut <= 0) {
            u8 *message = &g_HungryMonkeyFeedCount;

#ifndef VERSION_JP
            g_FlagAbility40Got = 0;
#endif
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_EventLocked = 0;
            g_PlayerStatusFlags = 0;
            g_HudHidden = 0;
            g_InputLocked = 0;
            (*message)++;
            obj->state = 2;
            g_ItemUseActive = 0;
            g_AbilityFlags |= 64;
        }
        break;
    case 6:
        if (--obj->clut <= 0) {
            g_PlayerDirFlags = 1;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_PlayerVelX2 = 0;
            g_PlayerVelY2 = 0;
            g_PlayerHitFlag = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            g_HungryMonkeyFeedCount = 0;
            *(u16 *)&obj->anim = 0;
            g_PlayerStatusFlags = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
        }
        break;
#ifndef VERSION_JP
    case 7:
        if (obj->clut == 10) Sound_PlayGetChannel(9);
        if (--obj->clut <= 0) {
            g_PlayerParent = Text_CreateAtPos(4, 3, 128, 108);
            obj->substate = 1;
        }
        break;
#endif
    }
}

/* Set the object state to 3. */
void x00_ObjClose3(Obj *obj) {
    obj->state = 3;
}

void x00_SetUpThreeLinkedArea(Obj *obj);

/* Initialize the task and run its update once the player reaches the X threshold. */
void x00_InitTaskRunUpdatePlayer(Obj *obj) {
    s16 ready;

    switch (obj->state) {
    case 0:
        x00_SetUpThreeLinkedArea(obj);
        break;
    case 1:
        ready = g_PlayerXRef[1] >= 0xD9;
        if (ready) {
            x00_CoordPlayerMoveDialogLinked(obj);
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

/* Initialize the task, run the update when ready, or finish and release it. */
void x00_InitTaskRunUpdateReady(Obj *obj) {
    switch (obj->state) {
    case 0:
        x00_SpawnCycleAnimNpc(obj);
        break;
    case 1:
        if (x00_CheckPlayerTargetLatchInteract(obj)) {
            x00_RunCycleAnimNpcDialog(obj);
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

/* Spawn the target, run the event when ready, or finish and release the task. */
void x00_SpawnTargetRunEventReady(Obj *obj) {
    switch (obj->state) {
    case 0:
        {
#ifdef VERSION_JP
            Obj *child;

            if (g_AbilityFlags & 0x40) {
                obj->state = 3;
            }
            if (g_HungryMonkeyFeedCount < 6) {
                child = Actor_AllocEnemy();
                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_X00_APPROACH_EVENT;
                    child->dirFlags = 0;
                    child->x.h.i = 312;
                    child->y.h.i = -284;
                    child->z.h.i = 0;
                    *(Obj **)&obj->dispatchList = child;
                }
                obj->state = 1;
            } else {
                obj->state = 3;
            }
#else
            Obj **target = (Obj **)&obj->dispatchList;
            Obj *child;

            if (g_EvAHungryMonkey == 255) {
                obj->state = 3;
            }
            if (g_HungryMonkeyFeedCount < 6) {
                child = Actor_AllocEnemy();
                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_X00_APPROACH_EVENT;
                    if (g_X00MonkeyIntroSeen == 0) {
                        child->dirFlags = 1;
                        child->x.h.i = 320;
                        child->y.h.i = -50;
                        child->z.h.i = 0;
                        child->subtype = 99;
                    } else {
                        child->dirFlags = 0;
                        child->x.h.i = 312;
                        child->y.h.i = -284;
                        child->z.h.i = 0;
                        child->subtype = 0;
                    }
                    *target = child;
                }
                obj->state = 1;
            } else {
                obj->state = 3;
            }
#endif
        }
        break;
    case 1:
        if (x00_CountAvailableEventTriggersRemember(obj)) {
            x00_RunApproachEnemyDialog(obj);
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

#ifndef VERSION_JP
void x00_OpenEventMsgWaitFinish(Obj *obj);
#endif

/* Trigger two delayed type-0x59 spawns and release the event task. */
void x00_TriggerTwoDelayedMsgEvents(Obj *obj) {
    Obj *child;
    u8 *progress;

#ifndef VERSION_JP
    switch (obj->subtype) {
    case 0:
#endif
        progress = &g_X00NpcProgressB;
        switch (*progress) {
        case 0:
            switch (obj->substate) {
            case 0:
                if (g_PlayerContactState == 3) {
                    obj->substate++;
                    obj->clut = 15;
                }
                break;
            case 1:
                if (--obj->clut == 0) {
                    obj->substate = 0;
                    if (!*progress) *progress = 1;
                    g_InputLocked = 1;
                    g_HudHidden = 1;
                    child = Actor_AllocEffect();
                    if (child) {
                        child->active = 2;
                        child->type = OBJ_EFFECT_X00_EVENT_MSG;
                    }
                }
                break;
            }
            break;
        case 1:
            switch (obj->substate) {
            case 0:
                if (g_PlayerContactState == 3 && (s16)g_PlayerMoveSpeed == 4) {
                    obj->clut = 15;
                    obj->substate++;
                }
                break;
            case 1:
                if (--obj->clut == 0) {
                    obj->substate = 0;
                    *progress = 2;
                    g_InputLocked = 1;
                    g_HudHidden = 1;
                    child = Actor_AllocEffect();
                    if (child) {
                        child->active = 2;
                        child->type = OBJ_EFFECT_X00_EVENT_MSG;
                    }
                }
                break;
            }
            break;
        case 2:
            ObjPool10_Free((s32 *)obj);
            break;
        }
#ifndef VERSION_JP
        break;
    case 1:
        x00_OpenEventMsgWaitFinish(obj);
        break;
    }
#endif
}
