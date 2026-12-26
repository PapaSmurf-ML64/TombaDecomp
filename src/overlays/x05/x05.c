#include "common.h"

typedef struct {
    u8 unk0, unk1, unk2, unk3;
    u16 unk4;
    s16 unk6;
    void **animations;
} X05ObjectConfig;

extern u8 g_X05AreaFlagA;
extern X05ObjectConfig x05_subtypeConfig[];

/* Dispatch the area update and advance the sequence at the camera threshold. */
void x05_AreaUpdate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_GameplayActive) {
            obj->substate++;
        }
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        g_InfoObjHandlers[obj->subtype](obj);
        if (sp_CameraX < 20 && sp_CameraY >= -59) {
            Event_TryStart((u8 *)obj, 1, 0);
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

extern void *x05_subtypeAnims[];

/* Set up a subtype animation, then update it relative to the camera. */
void x05_SetUpSubtypeAnimUpdate(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->dirFlags = 1;
        obj->clut = GetClut(128, 511);
        obj->drawMode = 7;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->renderFlags = 0x81;
            obj->z.h.i = 130;
            obj->depth = 0;
            obj->tpage = 4;
            obj->anim = x05_subtypeAnims[obj->subtype];
            break;
        case 1:
            obj->renderFlags = 1;
            obj->z.h.i = 130;
            obj->depth = 0;
            obj->tpage = 4;
            obj->anim = x05_subtypeAnims[obj->subtype];
            break;
        case 2:
            obj->renderFlags = 1;
            obj->depth = 1;
            obj->z.h.i = 0;
            obj->tpage = 4;
            obj->anim = x05_subtypeAnims[obj->subtype];
            break;
        }
        obj->model = sp_TexSlots[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->inView = 1;
        /* The scalar X store keeps the camera Y load after it. */
        *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
        obj->y.h.i = obj->originY - sp_ViewBottom;
        ObjList3_Push(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x05_variantAnims[];

/* Initialize and animate the object when the progress counter reaches six. */
void x05_InitAnimObjProgCounter(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_X01EventPhaseB < 6) {
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->tpage = 7;
        obj->renderFlags = 0;
        obj->model = sp_TexSlots[10];
        obj->anim = x05_variantAnims[obj->variant];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u8 g_EvWheresBabyMouse, g_BaccusRoadNpcState;

/* Choose a contact helper, then handle its animation and release the player. */
void x05_ChooseContactHelperHandleAnim(Obj *obj) {
    SPos pos;
    u16 facing;
    u16 flags;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            if (g_EvDrinkForGrownups == 2) {
                if (g_DrinkGrownupsCondA && g_DrinkGrownupsCondB) {
                    obj->parent = Text_CreateDefault(2, 0x32, &pos);
                    obj->substate2 = 5;
                }
            } else if (g_EvDrinkForGrownups == 1) {
                obj->parent = Text_CreateDefault(2, 0x29, &pos);
                obj->substate2++;
            } else {
                switch (g_EvWheresBabyMouse) {
                case 0:
                case 1:
                    obj->parent = Text_CreateDefault(2, 0x27, &pos);
                    obj->substate2++;
                    break;
                case 2:
                    obj->parent = Text_CreateDefault(2, 0x28, &pos);
                    obj->substate2 = 2;
                    break;
                default:
                    obj->parent = Text_CreateDefault(2, 0x29, &pos);
                    obj->substate2++;
                    break;
                }
            }
            g_GameState.eventLock = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            facing = obj->onFlaggedCell & 1;
            flags = obj->dirFlags;
            *(u16 *)obj->padBC = flags;
            goto set_facing;
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            sp_FadeLevel = 0;
            g_GameState.eventLock = 0;
            g_Player.moveSpeed = 0;
            if (!g_GameState.inputLocked) {
                g_Player.state = 1;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
            }
            facing = *(u16 *)obj->padBC;
            obj->onFlaggedCell = 0;
            goto clear_step;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->dirFlags = 1;
            obj->active = 4;
            obj->anim = x05_subtypeConfig[obj->subtype].animations[1];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->w -= 0x20000;
        if (!obj->inView) {
            obj->substate2++;
        }
        break;
    case 4:
        Audio_InvalidateAndRestart(0x2E, 0);
        sp_FadeLevel = 0;
        g_BaccusRoadNpcState = 2;
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        if (!g_GameState.inputLocked) {
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
        }
        facing = *(u16 *)obj->padBC;
        obj->onFlaggedCell = 0;
        goto clear_step;
        break;
    case 5:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x05_subtypeConfig[obj->subtype].animations[0];
            Anim_ReloadCountdown(obj);
            Audio_InvalidateAndRestart(0x31, 0);
            obj->substate2++;
        }
        break;
    case 6:
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        g_GameState.inputLocked = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        facing = *(u16 *)obj->padBC;
        sp_FadeLevel = 0;
        obj->onFlaggedCell = 0;
clear_step:
        obj->substate = 0;
        obj->substate2 = 0;
set_facing:
        obj->dirFlags = facing;
        break;
    }
}

/* Spawn the helper when triggered and restore the saved flags when it finishes. */
void x05_SpawnHelperTriggerRestoreFlags(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 0x33, &pos);
            {
                u16 facing;
                u8 substate;
                u16 flags;

                g_GameState.eventLock = 1;
                g_PlayerControlMode = 2;
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                facing = obj->onFlaggedCell & 1;
                substate = obj->substate2 + 1;
                flags = obj->dirFlags;
                *(u16 *)obj->padBC = flags;
                obj->dirFlags = facing;
                obj->substate2 = substate;
            }
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                u16 flags;

                sp_FadeLevel = 0;
                g_GameState.eventLock = 0;
                g_Player.moveSpeed = 0;
                if (!g_GameState.inputLocked) {
                    g_Player.state = 1;
                    g_Player.substate = 0;
                    g_Player.substate2 = 0;
                }
                flags = *(u16 *)obj->padBC;
                obj->onFlaggedCell = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = flags;
            }
        }
        break;
    }
}

/* Select the contact helper from the mode bit and progress flag. */
void x05_SelectContactHelperModeBit(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            if (g_EvilPigsDefeated & 0x10) {
                obj->parent = Text_CreateDefault(2, 0x58, &pos);
            } else if (g_EvDrinkForGrownups == 0xFF) {
                obj->parent = Text_CreateDefault(2, 0x4E, &pos);
            } else {
                obj->parent = Text_CreateDefault(2, 0x3C, &pos);
            }
            {
                u16 facing;
                u8 substate;
                u16 flags;

                g_GameState.eventLock = 1;
                g_PlayerControlMode = 2;
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                facing = obj->onFlaggedCell & 1;
                substate = obj->substate2 + 1;
                flags = obj->dirFlags;
                *(u16 *)obj->padBC = flags;
                obj->dirFlags = facing;
                obj->substate2 = substate;
            }
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                u16 flags;

                sp_FadeLevel = 0;
                g_GameState.eventLock = 0;
                g_Player.moveSpeed = 0;
                if (!g_GameState.inputLocked) {
                    g_Player.state = 1;
                    g_Player.substate = 0;
                    g_Player.substate2 = 0;
                }
                flags = *(u16 *)obj->padBC;
                obj->onFlaggedCell = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = flags;
            }
        }
        break;
    }
}

extern u8 g_EvBreakTheMagicEgg;

/* Select the contact helper from the mode bit and two progress values. */
void x05_SelectContactHelperModeBit2(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            if (g_EvilPigsDefeated & 0x10) {
                obj->parent = Text_CreateDefault(2, 0x59, &pos);
            } else if (g_EvBreakTheMagicEgg == 0xFF) {
                obj->parent = Text_CreateDefault(2, 0x52, &pos);
            } else if (g_BaccusRoadNpcState >= 2) {
                obj->parent = Text_CreateDefault(2, 0x43, &pos);
            } else {
                obj->parent = Text_CreateDefault(2, 0x3D, &pos);
            }
            {
                u16 facing;
                u8 substate;
                u16 flags;

                g_GameState.eventLock = 1;
                g_PlayerControlMode = 2;
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                facing = obj->onFlaggedCell & 1;
                substate = obj->substate2 + 1;
                flags = obj->dirFlags;
                *(u16 *)obj->padBC = flags;
                obj->dirFlags = facing;
                obj->substate2 = substate;
            }
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            {
                u16 flags;

                sp_FadeLevel = 0;
                g_GameState.eventLock = 0;
                g_Player.moveSpeed = 0;
                if (!g_GameState.inputLocked) {
                    g_Player.state = 1;
                    g_Player.substate = 0;
                    g_Player.substate2 = 0;
                }
                flags = *(u16 *)obj->padBC;
                obj->onFlaggedCell = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = flags;
            }
        }
        break;
    }
}

/* Select a helper by the event flag and set the flag when the helper finishes. */
void x05_SelectHelperEventFlagSet(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            if (g_X05AreaFlagA) {
                obj->parent = Text_CreateDefault(2, 0x66, &pos);
            } else {
                obj->parent = Text_CreateDefault(2, 0x65, &pos);
            }
            {
                u16 facing;
                u8 substate;
                u16 flags;

                g_GameState.eventLock = 1;
                g_PlayerControlMode = 2;
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                facing = obj->onFlaggedCell & 1;
                substate = obj->substate2 + 1;
                flags = obj->dirFlags;
                *(u16 *)obj->padBC = flags;
                obj->dirFlags = facing;
                obj->substate2 = substate;
            }
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            u8 *flag = &g_X05AreaFlagA;

            obj->parent->state = 3;
            if (!*flag) {
                Inventory_Add(0x41, 1, 1);
                *flag = 1;
            }
            {
                u16 flags;

                sp_FadeLevel = 0;
                g_GameState.eventLock = 0;
                g_Player.moveSpeed = 0;
                if (!g_GameState.inputLocked) {
                    g_Player.state = 1;
                    g_Player.substate = 0;
                    g_Player.substate2 = 0;
                }
                flags = *(u16 *)obj->padBC;
                obj->onFlaggedCell = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = flags;
            }
        }
        break;
    }
}

extern u8 g_EvSafeMushroom;

/* Start helper 0x62 and play the cue on completion if its flag is clear. */
void x05_StartHelper62PlayCue(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 0x62, &pos);
            {
                u16 facing;
                u8 substate;
                u16 flags;

                g_GameState.eventLock = 1;
                g_PlayerControlMode = 2;
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                facing = obj->onFlaggedCell & 1;
                substate = obj->substate2 + 1;
                flags = obj->dirFlags;
                *(u16 *)obj->padBC = flags;
                obj->dirFlags = facing;
                obj->substate2 = substate;
            }
        }
        break;
    case 1:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_EvSafeMushroom) {
                Audio_StartUncachedEntry(0x73, 0, 0);
            }
            {
                u16 flags;

                sp_FadeLevel = 0;
                g_GameState.eventLock = 0;
                g_Player.moveSpeed = 0;
                if (!g_GameState.inputLocked) {
                    g_Player.state = 1;
                    g_Player.substate = 0;
                    g_Player.substate2 = 0;
                }
                flags = *(u16 *)obj->padBC;
                obj->onFlaggedCell = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->dirFlags = flags;
            }
        }
        break;
    }
}

/* Select the interaction handler from the spawn record's mode. */
void x05_SelectInteractHandlerSpawnRecords(Obj *obj) {
    switch (obj->workC) {
    case 0:
        x05_ChooseContactHelperHandleAnim(obj);
        break;
    case 1:
        x05_SelectContactHelperModeBit(obj);
        break;
    case 2:
        x05_SelectContactHelperModeBit2(obj);
        break;
    case 3:
        {
            SPos pos;

            switch (obj->substate2) {
            case 0:
                if (obj->onFlaggedCell) {
                    pos = *(SPos *)&obj->x;
                    obj->parent = Text_CreateDefault(2, 0x33, &pos);
                    {
                        u16 facing;
                        u8 substate;
                        u16 flags;

                        g_GameState.eventLock = 1;
                        g_PlayerControlMode = 2;
                        g_Player.state = 5;
                        g_Player.substate = 0;
                        g_Player.substate2 = 0;
                        facing = obj->onFlaggedCell & 1;
                        substate = obj->substate2 + 1;
                        flags = obj->dirFlags;
                        *(u16 *)obj->padBC = flags;
                        obj->dirFlags = facing;
                        obj->substate2 = substate;
                    }
                }
                break;
            case 1:
                if (obj->parent->state == 2) {
                    obj->parent->state = 3;
                    {
                        u16 flags;

                        sp_FadeLevel = 0;
                        g_GameState.eventLock = 0;
                        g_Player.moveSpeed = 0;
                        if (!g_GameState.inputLocked) {
                            g_Player.state = 1;
                            g_Player.substate = 0;
                            g_Player.substate2 = 0;
                        }
                        flags = *(u16 *)obj->padBC;
                        obj->onFlaggedCell = 0;
                        obj->substate = 0;
                        obj->substate2 = 0;
                        obj->dirFlags = flags;
                    }
                }
                break;
            }
        }
        break;
    case 5:
        x05_StartHelper62PlayCue(obj);
        break;
    case 6:
        x05_SelectHelperEventFlagSet(obj);
        break;
    }
}

/* Load the object's subtype configuration and start its selected animation. */
void x05_LoadObjsSubtypeCfgStart(Obj *obj) {
    u8 state, flags;

    obj->boxHalfW = x05_subtypeConfig[obj->subtype].unk0;
    obj->boxW = x05_subtypeConfig[obj->subtype].unk1;
    obj->boxHalfH = x05_subtypeConfig[obj->subtype].unk2;
    obj->boxH = x05_subtypeConfig[obj->subtype].unk3;
    obj->tpage = x05_subtypeConfig[obj->subtype].unk4;
    obj->model = sp_TexSlots[x05_subtypeConfig[obj->subtype].unk6];
    obj->anim = x05_subtypeConfig[obj->subtype].animations[obj->animSelect];
    Anim_ReloadCountdown(obj);
    state = obj->state + 1;
    flags = obj->dispatchList | 0x80;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->depth = 0;
    obj->dispatchList = flags;
    obj->state = state;
}

/* Initialize, animate, advance or remove the object according to its state. */
void x05_ObjLifecycle(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        x05_LoadObjsSubtypeCfgStart(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x05_SelectInteractHandlerSpawnRecords(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern SpawnRecord *x05_spawnList[];
extern u8 g_EvRedHiddenPowers;

/* Spawn the selected list and two additional contact objects. */
void x05_SpawnListTwoContactObjs(Obj *obj) {
    SpawnRecord *list = x05_spawnList[g_BaccusRoadNpcState];
    s16 i = 0;
    SpawnRecord *entry = &list[i];
    Obj *child;

    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        if (*(s16 *)&entry->workC == 3 && !g_InvSmallKey) {
            continue;
        }
        if (entry->flags & 0x80) {
            Obj *effect = Actor_AllocProp();
            if (!effect) {
                continue;
            }
            effect->active = 1;
            effect->type = OBJ_PROP_UNUSED_1A;
            effect->drawMode = 0x10;
            effect->dirFlags = entry->facing;
            effect->subtype = entry->subtype;
            effect->variant = entry->objVariant;
            effect->x.h.i = entry->x;
            effect->y.h.i = entry->y;
            effect->z.h.i = entry->z;
        } else {
            child = Actor_AllocEnemy();
            if (!child) {
                continue;
            }
            child->active = 3;
            child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
            child->drawMode = 0;
            child->dirFlags = entry->facing;
            child->subtype = entry->subtype;
            child->variant = entry->objVariant;
            child->x.h.i = entry->x;
            child->y.h.i = entry->y;
            child->z.h.i = entry->z;
            child->animSelect = entry->variant;
            child->workB = entry->workB;
            child->workC = entry->workC;
            child->animIndex = entry->animIndex;
            child->animStartFrame = entry->animStartFrame;
            child->limitX = entry->limitX;
            /* Scalar stores keep the mode test after the final parameter and link. */
            *(s16 *)((u8 *)child + 0x7A) = entry->limitY;
            *(Obj **)((u8 *)child + 0x90) = obj;
            if (g_EvilPigsDefeated & 0x10) {
                child->subtype += 2;
                child->y.h.i -= 12;
            }
        }
    }
    child = Actor_AllocEnemy();
    if (child) {
        child->active = 3;
        child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
        child->drawMode = 0;
        /* Scalar halfword stores preserve setup order before the mode check. */
        *(s16 *)((u8 *)child + 0x2E) = 1;
        child->subtype = 0;
        child->variant = 0;
        *(s16 *)((u8 *)child + 0x12) = 256;
        *(s16 *)((u8 *)child + 0x16) = -48;
        *(s16 *)((u8 *)child + 0x1A) = 0;
        *(s16 *)((u8 *)child + 0xB4) = 0;
        *(s16 *)((u8 *)child + 0xB8) = 0;
        *(s16 *)((u8 *)child + 0xBA) = 5;
        *(s16 *)((u8 *)child + 0x74) = 0;
        *(s16 *)((u8 *)child + 0x76) = 0;
        *(s16 *)((u8 *)child + 0x78) = 0;
        *(s16 *)((u8 *)child + 0x7A) = 0;
        *(Obj **)((u8 *)child + 0x90) = obj;
        if (g_EvilPigsDefeated & 0x10) {
            child->subtype += 2;
            child->y.h.i -= 12;
        }
        if (!g_EvRedHiddenPowers) {
            child->state = 2;
        }
    }
    child = Actor_AllocEnemy();
    if (child) {
        child->active = 3;
        child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
        child->drawMode = 0;
        /* Scalar halfword stores preserve setup order before the mode check. */
        *(s16 *)((u8 *)child + 0x2E) = 1;
        child->subtype = 0;
        child->variant = 0;
        *(s16 *)((u8 *)child + 0x12) = 242;
        *(s16 *)((u8 *)child + 0x16) = -144;
        *(s16 *)((u8 *)child + 0x1A) = 90;
        *(s16 *)((u8 *)child + 0xB4) = 0;
        *(s16 *)((u8 *)child + 0xB8) = 0;
        *(s16 *)((u8 *)child + 0xBA) = 6;
        *(s16 *)((u8 *)child + 0x74) = 0;
        *(s16 *)((u8 *)child + 0x76) = 0;
        *(s16 *)((u8 *)child + 0x78) = 0;
        *(s16 *)((u8 *)child + 0x7A) = 0;
        *((u8 *)child + 0x68) = 0;
        *(Obj **)((u8 *)child + 0x90) = obj;
        if (g_EvilPigsDefeated & 0x10) {
            child->subtype += 2;
            child->y.h.i -= 12;
        }
        if (!g_EvFoodForFuel) {
            child->state = 2;
        }
        if (g_X05AreaFlagA) {
            child->state = 2;
        }
    }
}

/* Return immediately. */
void x05_Nop(void) {
}

/* Set the object's state to 3. */
void x05_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Spawn the object's dependents, advance its state, or release it. */
void x05_SpawnObjsDependentsAdvanceState(Obj *obj) {
    switch (obj->state) {
    case 0:
        x05_SpawnListTwoContactObjs(obj);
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
