#include "common.h"

extern SAnimSet x18_animSetsB[], x18_animSets[];
void x18_LoadSubtypeCfgCloseObj(Obj *obj);
void x18_SpawnList1(Obj *obj);

/* Update the starting frame when the requested animation changes. */
void x18_UpdateStartingFrameRequestedAnim(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->lastAnimIndex) {
        obj->anim = x18_animSetsB[obj->subtype].anims[animation];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = animation;
    }
}

extern u8 g_X18AreaFlagA;

/* In the interaction handlers, volatile keeps the timer write after the player
 * reset and the saved facing read before the scratchpad reset. */
/* The local animation index stays in a saved register across the frame call. */
/* Trigger dialogue by variant and restore player control and facing afterward. */
void x18_InInteractHandlersVolatileTimer(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_PlayerControlMode = 2;
            g_GameState.eventLock = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            {
                s16 requested = 2;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSetsB[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            *(s16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            if (!obj->workC) {
                obj->parent = Text_CreateDefault(3, 23, &pos);
                obj->substate2++;
            } else {
                /* Keep the helper store ahead of the progress check. */
                *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 13, &pos);
                if (!g_X18AreaFlagA) {
                    g_X18AreaFlagA = 1;
                    g_Info2DialogClearCount++;
                }
                Text_AllocObject(g_Info2DialogClearCount + 50, 2);
                obj->substate2 = 8;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (obj->lastAnimIndex != 0) {
                obj->anim = x18_animSetsB[obj->subtype].anims[0];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = 0;
            }
            g_PlayerMoveSpeed = 0;
            *(volatile s16 *)&obj->timer = 4;
            if (!g_EvTheCuteWitch) {
                Audio_StartUncachedEntry(0x67, 0, 0);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer) {
            obj->substate2 = 9;
        }
        break;
    case 8:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (obj->lastAnimIndex != 0) {
                obj->anim = x18_animSetsB[obj->subtype].anims[0];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = 0;
            }
            g_PlayerMoveSpeed = 0;
            obj->substate2 = 9;
        }
        break;
    case 9: {
        s16 facing;

        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        facing = *(volatile s16 *)obj->padBC;
        sp_FadeLevel = 0;
        *(volatile s16 *)&obj->dirFlags = facing;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    }
}

/* Run the secondary handler while the substate is zero. */
void x18_RunSecondaryHandlerSubstateZero(Obj *obj) {
    if (obj->substate == 0) {
        x18_InInteractHandlersVolatileTimer(obj);
    }
}

extern SBoxAttr x18_objBoxesA[];

/* Load the subtype configuration and close the object if its progress flag is unset. */
void x18_LoadSubtypeCfgCloseObj(Obj *obj) {
    u8 state, flags;

    obj->boxHalfW = x18_objBoxesA[obj->subtype].box[0];
    obj->boxW = x18_objBoxesA[obj->subtype].box[1];
    obj->boxHalfH = x18_objBoxesA[obj->subtype].box[2];
    obj->boxH = x18_objBoxesA[obj->subtype].box[3];
    obj->tpage = x18_objBoxesA[obj->subtype].tpage;
    obj->model = sp_TexSlots[x18_objBoxesA[obj->subtype].idx];
    obj->anim = x18_objBoxesA[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    state = obj->state + 1;
#ifndef VERSION_JP
    obj->depth = -4;
#endif
    flags = obj->dispatchList | 0x80;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->drawMode = 0;
#ifdef VERSION_JP
    obj->depth = 0;
#endif
    obj->substate = 0;
    obj->dispatchList = flags;
    obj->state = state;
    if (g_EvWeNeedPower != 0xFF) {
        obj->state = 3;
    }
}

/* Dispatch object initialization, animation, state advance and removal. */
void x18_DispatchObjInitializationAnimState(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        x18_LoadSubtypeCfgCloseObj(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->substate == 0) {
            x18_InInteractHandlersVolatileTimer(obj);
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

extern SpawnRecord *x18_spawnList1;

/* Spawn the list and close selected children based on progress flags. */
void x18_SpawnList1(Obj *parent) {
    SpawnRecord *list = x18_spawnList1;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 one;
    u8 *flags;

    /* Check the sentinel before GCC reserves the flag base and constant. */
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    one = 1;
    flags = &g_EvSevenFriends;

    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj) {
                obj->type = OBJ_PROP_UNUSED_1A;
                obj->active = one;
                obj->drawMode = 0x10;
                obj->dirFlags = entry->facing;
                obj->subtype = entry->subtype;
                obj->variant = entry->objVariant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj) {
                obj->active = 3;
                obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                obj->drawMode = 0;
                obj->dirFlags = entry->facing;
                obj->subtype = entry->subtype;
                obj->variant = entry->objVariant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->animSelect = entry->variant;
                obj->workB = entry->workB;
                obj->workC = entry->workC;
                obj->animIndex = entry->animIndex;
                obj->animStartFrame = entry->animStartFrame;
                obj->limitX = entry->limitX;
                obj->limitY = entry->limitY;
                obj->parent = parent;
            }
            /* The original checks the new slot even if allocation failed. */
            if (obj->workC == one) {
                if (flags[0] != obj->workC) {
                    obj->state = 2;
                }
                if (*(u8 *)((u32)flags + 0x19F)) {
                    obj->state = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void x18_Nop(void) {
}

/* Set the object's state to 3. */
void x18_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Initialize the object, advance its state, or release it. */
void x18_InitObjAdvanceStateRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x18_SpawnList1(obj);
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern SpawnRecord *x18_spawnList2;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void x18_SpawnList2(Obj *parent) {
    SpawnRecord *list = x18_spawnList2;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj) {
                obj->active = 1;
                obj->type = OBJ_PROP_X10_EVENT_5C_GATE;
                obj->drawMode = 0x10;
                obj->dirFlags = entry->facing;
                obj->subtype = entry->subtype;
                obj->variant = entry->objVariant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj) {
                obj->active = 3;
                obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                obj->drawMode = 0;
                obj->dirFlags = entry->facing;
                obj->subtype = entry->subtype;
                obj->variant = entry->objVariant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->animSelect = entry->variant;
                obj->workB = entry->workB;
                obj->workC = entry->workC;
                obj->animIndex = entry->animIndex;
                obj->animStartFrame = entry->animStartFrame;
                obj->limitX = entry->limitX;
                obj->limitY = entry->limitY;
                obj->parent = parent;
            }
        }
    }
}

extern u8 g_EvWhatTheWitchLost, g_EvPowerUpForTools;
extern u8 g_X18SwitchFlagA, g_X18SwitchFlagB;

/* Initialize the task and set two progress flags, or advance its closing state. */
void x18_InitTaskSetTwoProg(Obj *obj) {
    switch (obj->state) {
    case 0:
        x18_SpawnList2(obj);
        if (g_EvWhatTheWitchLost == 0xFF) {
            g_X18SwitchFlagA = 1;
        } else {
            g_X18SwitchFlagA = 0;
        }
        if (g_EvPowerUpForTools == 0xFF) {
            g_X18SwitchFlagB = 1;
        } else {
            g_X18SwitchFlagB = 0;
        }
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

/* Update the starting frame when the requested animation changes. */
void x18_UpdateStartingFrameRequestedAnim2(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->lastAnimIndex) {
        obj->anim = x18_animSets[obj->subtype].anims[animation];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = animation;
    }
}

extern u8 g_EvLetsMakeCandy;

/* Run messages 0 and 14 with a delay after each completed message. */
void x18_RunMsgs014Delay(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_PlayerControlMode = 2;
            g_InputLocked = 1;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 0, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            g_PlayerMoveSpeed = 0;
            *(volatile s16 *)&obj->timer = 4;
            if (g_EvTheCuteWitch != 0xFF) {
                Audio_InvalidateAndRestart(0x67, 0);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 14, &pos);
            obj->substate2 = 3;
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            g_PlayerMoveSpeed = 0;
            *(volatile s16 *)&obj->timer = 4;
            if (!g_EvLetsMakeCandy) {
                Audio_StartUncachedEntry(0x78, 0, 0);
                obj->timer = 200;
            }
            obj->substate2 = 8;
        }
        break;
    case 8:
        if (--obj->timer > 0) {
            break;
        }
        obj->substate2 = 9;
        break;
    case 9:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            obj->dirFlags = facing;
        }
        {
            s16 requested = 1;
            if (requested != obj->lastAnimIndex) {
                obj->anim = x18_animSets[obj->subtype].anims[requested];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = requested;
            }
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run messages 2 and 3, then wait before restoring the interaction. */
void x18_RunMsgs23Wait(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 2, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 3, &pos);
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            g_PlayerMoveSpeed = 0;
            *(volatile s16 *)&obj->timer = 4;
            if (!g_EvWhatTheWitchLost) {
                Audio_StartUncachedEntry(0x72, 0, 0);
                obj->timer = 200;
            }
            obj->substate2 = 8;
        }
        break;
    case 8:
        if (--obj->timer > 0) {
            break;
        }
        obj->substate2 = 9;
        break;
    case 9:
        g_EventLocked = 0;
        g_InputLocked = 0;
        g_PlayerMoveSpeed = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            obj->dirFlags = facing;
        }
        {
            s16 requested = 1;
            if (requested != obj->lastAnimIndex) {
                obj->anim = x18_animSets[obj->subtype].anims[requested];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = requested;
            }
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 g_InvThreeCrystalBalls, g_InvDirtyMirror;

/* Choose dialogue 3 or 4 and wait for the timed event after dialogue 4. */
void x18_ChooseDialog34Wait(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            if (g_InvThreeCrystalBalls && g_InvDirtyMirror) {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(3, 4, &pos);
                obj->substate2 = 2;
            } else {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(3, 3, &pos);
                obj->substate2++;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            goto finish;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 200;
            Inventory_Remove(0x8E, 1);
            Inventory_Remove(0x13, 1);
            Audio_InvalidateAndRestart(0x72, 0);
            obj->substate2 = 8;
        }
        break;
    case 8:
        if (--obj->timer > 0) {
            break;
        }
    finish:
        obj->substate2 = 9;
        break;
    case 9:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            obj->dirFlags = facing;
        }
        {
            s16 requested = 1;
            if (requested != obj->lastAnimIndex) {
                obj->anim = x18_animSets[obj->subtype].anims[requested];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = requested;
            }
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run message 5 and restore the animation and facing during cleanup. */
void x18_RunMsg5RestoreAnim(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 5, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            goto finish;
        }
        break;
    case 8:
        if (--obj->timer > 0) {
            break;
        }
    finish:
        obj->substate2 = 9;
        break;
    case 9:
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        /* Keep the player reset before the animation check and the facing restore before the state reset. */
        g_Player.moveSpeed = 0;
        sp_FadeLevel = 0;
        {
            s16 requested = 1;
            if (requested != obj->lastAnimIndex) {
                obj->anim = x18_animSets[obj->subtype].anims[requested];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = requested;
            }
        }
        *(volatile u16 *)&obj->dirFlags = *(u16 *)obj->padBC;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Sequence four messages, changes of facing and two animation waits. */
void x18_SeqFourMsgsChangesFacing(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 6, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            Inventory_Add(0x38, 1, 1);
            Audio_InvalidateAndRestart(0xB6, 0);
            obj->timer = 200;
            obj->substate2 = 2;
        }
        break;
    case 2:
        if (--obj->timer <= 0) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 8, &pos);
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 2;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->timer = 30;
            obj->dirFlags ^= 1;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer <= 0) {
            obj->dirFlags ^= 1;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 9, &pos);
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            obj->substate2++;
        }
        break;
    case 6:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 7, &pos);
            obj->substate2++;
        }
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 8;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            Audio_InvalidateAndRestart(0x74, 0);
            obj->substate2++;
        }
        break;
    case 8:
        if (Anim_Tick(obj)) {
            {
                s16 requested = 7;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            obj->substate2++;
        }
        break;
    case 9:
        if (Anim_Tick(obj)) {
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            Inventory_Add(0x22, 1, 1);
            obj->timer = 200;
            obj->substate2 = 98;
        }
        break;
    case 98:
        if (--obj->timer <= 0) {
            obj->substate2 = 99;
        }
        break;
    case 99:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        {
            /* Read the animation before clearing the scratchpad halfword. */
            u16 previous = *(u16 *)((u8 *)obj + 0xD2);

            sp_FadeLevel = 0;
            {
                s16 requested = 1;
                if (requested != previous) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
        }
        *(volatile u16 *)&obj->dirFlags = *(u16 *)obj->padBC;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run the interaction and finish it when the helper or timer completes. */
void x18_RunInteractFinishHelperTimer(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 10, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            goto finish;
        }
        break;
    case 8:
        if (--obj->timer > 0) {
            break;
        }
    finish:
        obj->substate2 = 9;
        break;
    case 9: {
        s16 facing;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        facing = *(volatile s16 *)obj->padBC;
        sp_FadeLevel = 0;
        *(volatile s16 *)&obj->dirFlags = facing;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    }
}

extern u8 g_EvTakeTwoOfThese;

/* Run the interaction and finish it when the helper or timer completes. */
void x18_RunInteractFinishHelperTimer2(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 11, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            *(volatile s16 *)&obj->timer = 4;
            if (!g_EvTakeTwoOfThese) {
                Audio_StartUncachedEntry(0x84, 0, 0);
                obj->timer = 200;
            }
            obj->substate2 = 8;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
        }
        break;
    case 8:
        if (--obj->timer > 0) {
            break;
        }
        obj->substate2 = 9;
        break;
    case 9: {
        s16 facing;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        facing = *(volatile s16 *)obj->padBC;
        sp_FadeLevel = 0;
        *(volatile s16 *)&obj->dirFlags = facing;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    }
}

/* Run dialogue 12, trigger the timed event and restore facing and control. */
void x18_RunDialog12TriggerTimed(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&obj->x;
        g_EventLocked = 1;
        g_InputLocked = 1;
        g_PlayerControlMode = 2;
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        /* Save facing before loading the two coordinates. */
        *(s16 *)obj->padBC = *(volatile u16 *)&obj->dirFlags;
        obj->dirFlags = g_PlayerXRef[1] < obj->xRef->h.i;
        {
            s16 requested = 4;
            if (requested != obj->lastAnimIndex) {
                obj->anim = x18_animSets[obj->subtype].anims[requested];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = requested;
            }
        }
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 12, &pos);
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 200;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer <= 0) {
            if (g_EvTakeTwoOfThese != 0xFF) {
                Audio_InvalidateAndRestart(0x84, 0);
            }
            Health_Refill();
            Text_AllocObject(0x15, 3);
            Inventory_Remove(0x99, 1);
            obj->timer = 80;
            obj->substate2 = 8;
        }
        break;
    case 8:
        if (--obj->timer <= 0) {
            obj->substate2 = 9;
        }
        break;
    case 9: {
        s16 facing;

        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        facing = *(volatile s16 *)obj->padBC;
        sp_FadeLevel = 0;
        *(volatile s16 *)&obj->dirFlags = facing;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    }
}

/* Run the object interaction and restore its saved orientation when it ends. */
void x18_RunObjInteractRestoreOrientation(Obj *obj) {
    SPos pos;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_PlayerControlMode = 2;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            {
                u8 facing = obj->onFlaggedCell;
                *(s16 *)obj->padBC = obj->dirFlags;
                obj->dirFlags = facing & 1;
            }
            {
                s16 requested = 4;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 13, &pos);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                s16 requested = 1;
                if (requested != obj->lastAnimIndex) {
                    obj->anim = x18_animSets[obj->subtype].anims[requested];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = requested;
                }
            }
            obj->substate2 = 9;
        }
        break;
    case 9: {
        s16 facing;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        facing = *(volatile s16 *)obj->padBC;
        sp_FadeLevel = 0;
        *(volatile s16 *)&obj->dirFlags = facing;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    }
}

extern u8 g_X18EventFlags[];

/* Track six event flags and select the message for the first missing one. */
void x18_PickMissingFlagMsg(Obj *obj) {
    SPos pos;
    s16 i;
    s32 state = obj->substate2;

    switch (state) {
    case 0:
        pos = *(SPos *)&obj->x;
        g_EventLocked = 1;
        g_PlayerControlMode = 2;
        g_InputLocked = 1;
        g_GameState.hudHidden = 1;
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        /* Save facing before loading the two coordinates. */
        *(s16 *)obj->padBC = *(volatile u16 *)&obj->dirFlags;
        obj->dirFlags = g_PlayerXRef[1] < obj->xRef->h.i;
        {
            s16 requested = 4;
            if (requested != obj->lastAnimIndex) {
                obj->anim = x18_animSets[obj->subtype].anims[requested];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = requested;
            }
        }
        pos = *(SPos *)&obj->x;
        switch (g_ActiveItemId) {
        case 8:
            g_X18EventFlags[0] = 1;
            break;
        case 102:
            g_X18EventFlags[1] = 1;
            break;
        case 103:
            g_X18EventFlags[2] = 1;
            break;
        case 104:
            g_X18EventFlags[3] = 1;
            break;
        case 105:
            g_X18EventFlags[4] = 1;
            break;
        case 106:
            g_X18EventFlags[5] = 1;
            break;
        }
        Inventory_Remove(g_ActiveItemId, 1);
        /* The first pass only advances the counter. */
        for (i = 0; i < 6; i++) {
        }
        for (i = 0; i < 6; i++) {
            if (!g_X18EventFlags[i]) {
                break;
            }
        }
#ifdef VERSION_JP
        if (i == 6) {
            obj->substate2 = 96;
        } else {
            obj->parent = Text_CreateDefault(3, 15, &pos);
            obj->substate2 = 97;
        }
#else
        if (i == 6) {
            if (g_ActiveItemId == 8) {
                obj->timer = 300;
                obj->substate2 = 101;
                Audio_InvalidateAndRestart(0xA9, 0);
            } else {
                obj->substate2 = 96;
            }
        } else if (g_ActiveItemId == 8) {
            obj->timer = 300;
            obj->substate2 = 100;
            Audio_InvalidateAndRestart(0xA9, 0);
        } else {
            obj->parent = Text_CreateDefault(3, 15, &pos);
            obj->substate2 = 97;
        }
#endif
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2 = 99;
        }
        break;
    case 2:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 16, &pos);
        obj->lastAnimIndex = 1;
        obj->substate2 = 9;
        break;
    case 3:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 17, &pos);
        obj->lastAnimIndex = 2;
        obj->substate2 = 9;
        break;
    case 4:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 18, &pos);
        obj->lastAnimIndex = 3;
        obj->substate2 = 9;
        break;
    case 5:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 19, &pos);
        obj->lastAnimIndex = 4;
        obj->substate2 = 9;
        break;
    case 6:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 20, &pos);
        obj->lastAnimIndex = 5;
        obj->substate2 = 9;
        break;
    case 7:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 21, &pos);
        obj->lastAnimIndex = 6;
        obj->substate2 = 9;
        break;
    case 8:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(3, 22, &pos);
        obj->dirFlags = g_PlayerXRef[1] < obj->xRef->h.i;
        {
            s16 requested = 4;
            if (requested != obj->lastAnimIndex) {
                obj->anim = x18_animSets[obj->subtype].anims[requested];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = requested;
            }
        }
        obj->substate2 = 1;
        break;
    case 9:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 22, &pos);
            obj->substate2 = 1;
        }
        break;
    case 96:
        Audio_InvalidateAndRestart(0x78, 0);
        Inventory_Add(0x73, 1, 1);
#ifdef VERSION_JP
        obj->timer = 200;
#else
        obj->timer = 300;
#endif
        obj->substate2 = 98;
        break;
    case 97:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            for (i = 0; i < 6; i++) {
                if (!g_X18EventFlags[i]) {
                    break;
                }
            }
            if (i != 6) {
                pos = *(SPos *)&obj->x;
                {
                    s16 requested = 4;
                    if (requested != obj->lastAnimIndex) {
                        obj->anim = x18_animSets[obj->subtype].anims[requested];
                        Anim_Step(obj, 0);
                        obj->lastAnimIndex = requested;
                    }
                }
                obj->timer = 0;
                obj->substate2 = i + 2;
            }
        }
        break;
    case 98:
        if (--obj->timer <= 0) {
            obj->substate2 = 99;
        }
        break;
    case 99:
        if (obj->lastAnimIndex != 0) {
            obj->anim = x18_animSets[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = 0;
        }
        g_ItemUseActive = 0;
        g_GameState.hudHidden = 0;
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        {
            s16 facing = *(volatile s16 *)obj->padBC;
            sp_FadeLevel = 0;
            *(volatile s16 *)&obj->dirFlags = facing;
        }
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
#ifndef VERSION_JP
    case 100:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 15, &pos);
            obj->substate2 = 97;
        }
        break;
    case 101:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 96;
        }
        break;
#endif
    }
}


/* Choose an interaction from progress flags on contact or consume a pending event. */
void x18_ChooseInteractProgFlagsOn(Obj *obj) {
    if (obj->onFlaggedCell) {
        if (g_EvTakeTwoOfThese == 0xFF) {
            obj->substate = 9;
        } else if (g_EvPowerUpForTools == 0xFF) {
            if (g_X18SwitchFlagB) {
                obj->substate = 7;
            } else {
                obj->substate = 6;
            }
        } else if (!g_EvLetsMakeCandy) {
            obj->substate = 1;
        } else if (!g_EvWhatTheWitchLost) {
            obj->substate = 2;
        } else if (g_EvWhatTheWitchLost != 0xFF) {
            obj->substate = 3;
        } else if (g_X18SwitchFlagA) {
            obj->substate = 5;
        } else {
            obj->substate = 4;
        }
        obj->substate2 = 0;
#ifdef VERSION_JP
    } else if (g_ItemUseActive) {
        switch (g_ActiveItemId) {
        case 0x99:
            if (g_EvPowerUpForTools == 0xFF && g_X18SwitchFlagB && g_EvTakeTwoOfThese != 0xFF) {
                obj->substate = 8;
                obj->substate2 = 0;
            }
            break;
        case 8:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            if (g_EvTheCuteWitch && g_EvLetsMakeCandy != 0xFF) {
                obj->substate = 10;
                obj->substate2 = 0;
            }
            break;
        }
        g_ItemUseActive = 0;
    }
#else
    } else if (g_GameState.itemUseActive) {
        g_GameState.itemUseActive = 0;
        switch (g_GameState.activeItemId) {
        case 0x99:
            if (g_EvPowerUpForTools == 0xFF && g_X18SwitchFlagB && g_EvTakeTwoOfThese != 0xFF) {
                obj->substate = 8;
                obj->substate2 = 0;
            }
            break;
        case 8:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            if (g_EvTheCuteWitch && g_EvLetsMakeCandy != 0xFF) {
                obj->substate = 10;
                obj->substate2 = 0;
            }
            break;
        }
    }
#endif
}

extern SBoxAttr x18_objBoxesB[];

/* Initialize subtype collision bounds, animation and layer. */
void x18_InitSubtypeCollBoundsAnim(Obj *obj) {
    u8 flags, state;

    obj->boxHalfW = x18_objBoxesB[obj->subtype].box[0];
    obj->boxW = x18_objBoxesB[obj->subtype].box[1];
    obj->boxHalfH = x18_objBoxesB[obj->subtype].box[2];
    obj->boxH = x18_objBoxesB[obj->subtype].box[3];
    obj->tpage = x18_objBoxesB[obj->subtype].tpage;
    obj->model = sp_TexSlots[x18_objBoxesB[obj->subtype].idx];
    obj->anim = x18_objBoxesB[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    flags = obj->dispatchList | 0x80;
    obj->renderFlags = 1;
    obj->clut = 0x780C;
    state = obj->state;
    obj->drawMode = 2;
    obj->rot = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList = flags;
    obj->depth = g_PlayerDepth + 1;
    obj->state = state + 1;
}

/* Initialize the object and dispatch the active interaction by substate. */
void x18_InitObjDispatchInteractSubstate(Obj *obj) {
    switch (obj->state) {
    case 0:
        x18_InitSubtypeCollBoundsAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x18_ChooseInteractProgFlagsOn(obj);
            break;
        case 1:
            x18_RunMsgs014Delay(obj);
            break;
        case 2:
            x18_RunMsgs23Wait(obj);
            break;
        case 3:
            x18_ChooseDialog34Wait(obj);
            break;
        case 4:
            x18_RunMsg5RestoreAnim(obj);
            break;
        case 5:
            x18_SeqFourMsgsChangesFacing(obj);
            break;
        case 6:
            x18_RunInteractFinishHelperTimer(obj);
            break;
        case 7:
            x18_RunInteractFinishHelperTimer2(obj);
            break;
        case 8:
            x18_RunDialog12TriggerTimed(obj);
            break;
        case 9:
            x18_RunObjInteractRestoreOrientation(obj);
            break;
        case 10:
            x18_PickMissingFlagMsg(obj);
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
