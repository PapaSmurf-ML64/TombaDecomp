#include "common.h"

/* Advance the object's state and clear both substates. */
void x16_AdvanceObjsStateClearSubstates(Obj *obj) {
    u8 state = obj->state;

    obj->substate = 0;
    obj->substate2 = 0;
    obj->state = state + 1;
}

/* Start the player helper and optionally wait for the timed cue before release. */
void x16_StartPlayerHelperWaitTimed(Obj *obj) {
    SPos pos;
    u8 next;

    switch (obj->substate2) {
    case 0:
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
        g_GameState.hudHidden = 1;
        obj->substate2++;
        break;
    case 2:
        pos = *(SPos *)&g_Player.x;
        g_Player.parent = Text_CreateDefault(4, 0, &pos);
        obj->substate2++;
        break;
    case 3:
        if (g_Player.parent->state == 2) {
            g_Player.parent->state = 3;
            if (!g_EvSlot62) {
                Audio_StartUncachedEntry(0x62, 0, 0);
                next = obj->substate2 + 1;
                obj->clut = 200;
                obj->substate2 = next;
            } else {
                obj->substate2 = 15;
            }
        }
        break;
    case 4:
        if (--obj->clut <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.hudHidden = 0;
        g_Player.moveSpeed = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_InvIronWheel;

/* Lock the player for the timed event, then restore the player state. */
void x16_LockPlayerTimedEventRestore(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        break;
    case 1: {
        u8 next;
        g_GameState.hudHidden = 1;
        Audio_InvalidateAndRestart(0x61, 0);
        Inventory_Remove(0x3E, g_InvIronWheel);
        next = obj->substate2 + 1;
        obj->clut = 200;
        obj->substate2 = next;
        break;
    }
    case 2:
        if (--obj->clut <= 0) {
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            g_GameState.hudHidden = 0;
            g_Player.moveSpeed = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_InvBananaJuice;

/* Advance the event when the player is in range and a trigger is active. */
void x16_AdvanceEventPlayerInRange(Obj *obj) {
    u8 state;

    if (g_EvSlot61 == 0xFF || (u32)((u16)g_PlayerXRef[1] - 0x82) >= 0x28 || g_PlayerY != -0x3D) {
        return;
    }
    if (g_ItemUseActive && g_ActiveItemId == 0x3E) {
        state = 2;
    } else {
#ifdef VERSION_JP
        if (!(g_PadHeld[0] & 0x1000) || !(sp_PadPressed & 0x20)) {
#else
        if (!(g_PadHeld[0] & 0x10) || !(sp_PadPressed & 0x2000)) {
#endif
            return;
        }
        g_GameState.hudHidden = 1;
        state = 1;
    }
    obj->substate = state;
    obj->substate2 = 0;
}

/* Check the player range or run the active event step. */
void x16_CheckPlayerRangeRunEvent(Obj *obj) {
    switch (obj->substate) {
    case 0:
        {
            u8 state;

            if (g_EvSlot61 == 0xFF || (u32)((u16)g_PlayerXRef[1] - 0x82) >= 0x28 || g_PlayerY != -0x3D) {
                break;
            }
            if (g_ItemUseActive && g_ActiveItemId == 0x3E) {
                state = 2;
            } else {
#ifdef VERSION_JP
                if (!(g_PadHeld[0] & 0x1000) || !(sp_PadPressed & 0x20)) {
#else
                if (!(g_PadHeld[0] & 0x10) || !(sp_PadPressed & 0x2000)) {
#endif
                    break;
                }
                g_GameState.hudHidden = 1;
                state = 1;
            }
            obj->substate = state;
            obj->substate2 = 0;
        }
        break;
    case 1:
        x16_StartPlayerHelperWaitTimed(obj);
        break;
    case 2:
        x16_LockPlayerTimedEventRestore(obj);
        break;
    }
}

/* Set the object's state to 3. */
void x16_ObjClose4(Obj *obj) {
    obj->state = 3;
}

/* Advance the range-gated event through its active substates. */
void x16_AdvanceRangeGatedEventSubstates(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            {
                u8 state;

                if (g_EvSlot61 == 0xFF || (u32)((u16)g_PlayerXRef[1] - 0x82) >= 0x28 || g_PlayerY != -0x3D) {
                    break;
                }
                if (g_ItemUseActive && g_ActiveItemId == 0x3E) {
                    state = 2;
                } else {
#ifdef VERSION_JP
                    if (!(g_PadHeld[0] & 0x1000) || !(sp_PadPressed & 0x20)) {
#else
                    if (!(g_PadHeld[0] & 0x10) || !(sp_PadPressed & 0x2000)) {
#endif
                        break;
                    }
                    g_GameState.hudHidden = 1;
                    state = 1;
                }
                obj->substate = state;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x16_StartPlayerHelperWaitTimed(obj);
            break;
        case 2:
            x16_LockPlayerTimedEventRestore(obj);
            break;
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

extern SBoxAttr x16_objBoxesA[];

/* Start the contact animation, wait for the helper and restore the player. */
void x16_StartContactAnimWaitHelper(Obj *obj) {
    SPos pos;
    u16 flags;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_Player.state = 5;
            g_GameState.eventLock = 1;
            g_GameState.inputLocked = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_PlayerControlMode = 2;
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->anim = x16_objBoxesA[obj->subtype].anims[2];
            Anim_ReloadCountdown(obj);
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->parent = Text_CreateDefault(2, 12, &pos);
            obj->substate2 = 1;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x16_objBoxesA[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
        g_GameState.inputLocked = 0;
        g_Player.moveSpeed = 0;
        flags = *(u16 *)obj->padBC;
        sp_FadeLevel = 0;
        obj->dirFlags = flags;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Limit the player value and activate the object's substate when triggered. */
void x16_LimitPlayerValueActivateObjs(Obj *obj) {
    /* Preserve the retail leaf function's stack frame. */
    u8 frame[1];

    s16 bound = obj->xRef->h.i;
    s16 *value = g_PlayerXRef;

    if (bound < value[1]) {
        value[1] = bound;
    }
    if (obj->onFlaggedCell) {
        obj->substate = 1;
        obj->substate2 = 0;
    }
}

/* Check the trigger or run the active substate. */
void x16_CheckTriggerRunSubstate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        {
            s16 bound = obj->xRef->h.i;
            s16 *value = g_PlayerXRef;

            if (bound < value[1]) {
                value[1] = bound;
            }
            if (obj->onFlaggedCell) {
                obj->substate = 1;
                obj->substate2 = 0;
            }
        }
        break;
    case 1:
        x16_StartContactAnimWaitHelper(obj);
        break;
    }
}

/* Load the subtype collision box, model, and animation, then advance the state. */
void x16_LoadSubtypeCollBoxModel(Obj *obj) {
    u8 state, flags;

    obj->boxHalfW = x16_objBoxesA[obj->subtype].box[0];
    obj->boxW = x16_objBoxesA[obj->subtype].box[1];
    obj->boxHalfH = x16_objBoxesA[obj->subtype].box[2];
    obj->boxH = x16_objBoxesA[obj->subtype].box[3];
    obj->tpage = x16_objBoxesA[obj->subtype].tpage;
    obj->model = sp_TexSlots[x16_objBoxesA[obj->subtype].idx];
    obj->anim = x16_objBoxesA[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    state = obj->state + 1;
    flags = obj->dispatchList | 0x80;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->drawMode = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList = flags;
    obj->state = state;
}

/* Initialize the contact object, dispatch its active step or release it. */
void x16_InitContactObjDispatchStep(Obj *obj) {
    u8 state = obj->state;
    u8 frame[1]; /* Preserve the original stack frame. */

    switch (state) {
    case 0:
        x16_LoadSubtypeCollBoxModel(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            {
                s16 bound = obj->xRef->h.i;
                s16 *value = g_PlayerXRef;

                if (bound < value[1]) {
                    value[1] = bound;
                }
                if (obj->onFlaggedCell) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            }
            break;
        case 1:
            x16_StartContactAnimWaitHelper(obj);
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern SBoxAttr x16_objBoxes[];

/* Start the selected directional animation only when its index changes. */
void x16_StartDirAnimIdxChanges(Obj *obj, s16 anim, s16 frame) {
    u16 index = obj->dirFlags + anim;

    if ((s16)index != obj->lastAnimIndex) {
        obj->anim = x16_objBoxes[obj->subtype].anims[(s16)index];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = index;
    }
}

extern u8 g_X16EventFlagA, g_X16EventFlagB;

/* Select the contact dialogue, then restore the idle animation and facing. */
void x16_SelectContactDialogRestoreIdle(Obj *obj) {
    SPos pos;
    u16 facing, flags;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_PlayerControlMode = 2;
            g_GameState.eventLock = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->anim = x16_objBoxes[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            facing = obj->onFlaggedCell & 1;
            flags = obj->dirFlags;
            *(u16 *)obj->padBC = flags;
            *(u16 *)((u8 *)obj + 0x2E) = facing;
            if (g_EvICantSwim != 0xFF) {
                if (g_InvBananaJuice) {
                    obj->parent = Text_CreateDefault(2, 0x14, &pos);
                } else if (!g_X16EventFlagA) {
                    obj->parent = Text_CreateDefault(2, 0xD, &pos);
                    g_X16EventFlagA = 1;
                } else {
                    obj->parent = Text_CreateDefault(2, 0xE, &pos);
                }
                obj->substate2 = 1;
            } else if (!g_X16EventFlagB) {
                obj->parent = Text_CreateDefault(2, 0xA, &pos);
                g_X16EventFlagB = 1;
                obj->substate2 = 1;
            } else {
                obj->parent = Text_CreateDefault(2, 0xB, &pos);
                obj->substate2 = 3;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_GameState.eventLock = 0;
            g_Player.moveSpeed = 0;
            *(s16 *)((u8 *)obj + 0x20) = 4;
            sp_FadeLevel = 0;
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer) {
            obj->substate2 = 9;
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_GameState.eventLock = 0;
            g_Player.moveSpeed = 0;
            *(s16 *)((u8 *)obj + 0x20) = 4;
            sp_FadeLevel = 0;
            if (!g_EvWeNeedPower) {
                Audio_StartUncachedEntry(0x49, 1, 1);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 9:
        sp_FadeLevel = 0;
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        obj->anim = x16_objBoxes[obj->subtype].anims[0];
        Anim_Step(obj, 0);
        obj->dirFlags = *(u16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run three dialogue helpers in sequence, changing direction between them. */
void x16_RunThreeDialogHelpersIn(Obj *obj) {
    SPos pos;
    u16 facing, flags;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&obj->x;
        g_GameState.eventLock = 1;
        g_PlayerControlMode = 2;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->parent = Text_CreateDefault(2, 0x11, &pos);
        {
            u16 index = obj->dirFlags + 2;

            if ((s16)index != obj->lastAnimIndex) {
                obj->anim = x16_objBoxes[obj->subtype].anims[(s16)index];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = index;
            }
        }
        facing = obj->onFlaggedCell & 1;
        flags = obj->dirFlags;
        obj->substate2 = 1;
        *(u16 *)obj->padBC = flags;
        obj->dirFlags = facing;
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->dirFlags ^= 1;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 0x12, &pos);
            obj->anim = x16_objBoxes[obj->subtype].anims[5];
            Anim_Step(obj, 0);
            obj->timer = 120;
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->substate2++;
        break;
    case 3:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->dirFlags = obj->onFlaggedCell & 1;
            pos = *(SPos *)&obj->x;
            obj->anim = x16_objBoxes[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->parent = Text_CreateDefault(2, 0x13, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(0x8B, 1, 1);
            obj->substate2 = 9;
        }
        break;
    case 9:
        sp_FadeLevel = 0;
        g_GameState.eventLock = 0;
        g_GameState.itemUseActive = 0;
        g_Player.moveSpeed = 0;
        obj->anim = x16_objBoxes[obj->subtype].anims[0];
        Anim_Step(obj, 0);
        Inventory_Remove(3, 1);
        obj->dirFlags = *(u16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 10:
        if (--obj->timer <= 0) {
            obj->substate2 = 9;
        }
        break;
    }
}

/* Consume the event flag or respond to the object contact flag. */
void x16_ConsumeEventFlagRespondObj(Obj *obj) {
    if (g_ItemUseActive) {
        if (g_ActiveItemId == 3 && g_InvBananaJuice == 0) {
            obj->substate = 2;
            obj->substate2 = 0;
        }
        g_ItemUseActive = 0;
    } else if (obj->onFlaggedCell) {
        obj->substate = 1;
        obj->substate2 = 0;
    }
}

/* Check event and contact flags or run the selected event step. */
void x16_CheckEventContactFlagsRun(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_ItemUseActive) {
            if (g_ActiveItemId == 3 && g_InvBananaJuice == 0) {
                obj->substate = 2;
                obj->substate2 = 0;
            }
            g_ItemUseActive = 0;
        } else if (obj->onFlaggedCell) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        x16_SelectContactDialogRestoreIdle(obj);
        break;
    case 2:
        x16_RunThreeDialogHelpersIn(obj);
        break;
    }
}

/* Initialize the subtype and close the object when its progress flag is set. */
void x16_InitSubtypeCloseObjProg(Obj *obj) {
    u8 state, flags;

    obj->boxHalfW = x16_objBoxes[obj->subtype].box[0];
    obj->boxW = x16_objBoxes[obj->subtype].box[1];
    obj->boxHalfH = x16_objBoxes[obj->subtype].box[2];
    obj->boxH = x16_objBoxes[obj->subtype].box[3];
    obj->tpage = x16_objBoxes[obj->subtype].tpage;
    obj->model = sp_TexSlots[x16_objBoxes[obj->subtype].idx];
    obj->anim = x16_objBoxes[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    state = obj->state + 1;
    flags = obj->dispatchList | 0x80;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->drawMode = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList = flags;
    obj->state = state;
    if (g_EvWeNeedPower == 0xFF) {
        obj->state = 3;
    }
}

/* Initialize, run the event substates, advance, or release the object. */
void x16_InitRunEventSubstatesAdvance(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        x16_InitSubtypeCloseObjProg(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (g_ItemUseActive) {
                if (g_ActiveItemId == 3 && g_InvBananaJuice == 0) {
                    obj->substate = 2;
                    obj->substate2 = 0;
                }
                g_ItemUseActive = 0;
            } else if (obj->onFlaggedCell) {
                obj->substate = 1;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x16_SelectContactDialogRestoreIdle(obj);
            break;
        case 2:
            x16_RunThreeDialogHelpersIn(obj);
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
