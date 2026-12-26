#include "common.h"

extern SBoxAttr x10_objBoxesB[];
extern u8 g_X10AreaFlagA, g_Info2TakeOutSubPhase, g_EvTakeOut, g_InvYansLunchBox;

/* Handle contact, branch through the dialogue sequence, and bounce until inactive. */
void x10_HandleContactBranchDialogSeq(Obj *obj) {
    SPos pos;
    u8 *count;
    u16 facing;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_PlayerControlMode = 2;
            g_EventLocked = 1;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_X10AreaFlagA = 1;
            /* Read through the byte offset after writing the event flags. */
            *(u16 *)obj->padBC = *(u16 *)((u8 *)obj + 0x2E);
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->anim = x10_objBoxesB[obj->subtype].anims[1];
            Anim_ReloadCountdown(obj);
            if (g_EvTakeOut == 1) {
                obj->parent = Text_CreateDefault(3, 0, &pos);
                obj->substate2 = 10;
            } else {
                obj->parent = Text_CreateDefault(3, 0, &pos);
                obj->substate2 = 1;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesB[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->dirFlags = 1;
            obj->velX2 = -0x180;
            obj->velY2 = -0x600;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            obj->anim = x10_objBoxesB[obj->subtype].anims[0];
            Anim_ReloadCountdown(obj);
            obj->velX2 = -0x180;
            obj->velY2 = -0x600;
            obj->substate2 = 2;
        }
        if (!obj->inView) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_EventLocked = 0;
        g_PlayerMoveSpeed = 0;
        facing = *(u16 *)obj->padBC;
        /* Keep the counter address between the facing load and its restore. */
        do { count = &g_Info2TakeOutSubPhase; } while (0);
        sp_FadeLevel = 0;
        obj->dirFlags = facing;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        (*count)++;
        obj->onFlaggedCell = 0;
        obj->state = 3;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 10:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_InvYansLunchBox) {
                obj->anim = x10_objBoxesB[obj->subtype].anims[0];
                Anim_ReloadCountdown(obj);
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(3, 2, &pos);
                obj->substate2 = 11;
            } else {
                obj->anim = x10_objBoxesB[obj->subtype].anims[0];
                Anim_ReloadCountdown(obj);
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(3, 1, &pos);
                obj->substate2 = 12;
            }
        }
        break;
    case 11:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2 = 14;
        }
        break;
    case 12:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            Inventory_Add(0x37, 1, 1);
            Inventory_Add(0x37, 1, 1);
            obj->substate2 = 14;
        }
        break;
    case 14:
        obj->timer = 200;
        Audio_InvalidateAndRestart(0x97, 0);
        obj->substate2++;
        break;
    case 15:
        if (--obj->timer <= 0) {
            obj->substate2 = 1;
        }
        break;
    }
}

/* Wait for both progress conditions before activating the substate. */
void x10_WaitProgCondsActivateSubstate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_EvHideAndGoSeek == 1 && g_X10AreaFlagA == 0) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        x10_HandleContactBranchDialogSeq(obj);
        break;
    }
}

/* Initialize collision bounds, model and animation from the subtype table. */
void x10_InitCollBoundsModelAnim(Obj *obj) {
    obj->boxHalfW = x10_objBoxesB[obj->subtype].box[0];
    obj->boxW = x10_objBoxesB[obj->subtype].box[1];
    obj->boxHalfH = x10_objBoxesB[obj->subtype].box[2];
    obj->boxH = x10_objBoxesB[obj->subtype].box[3];
    obj->tpage = x10_objBoxesB[obj->subtype].tpage;
    obj->model = sp_TexSlots[x10_objBoxesB[obj->subtype].idx];
    obj->anim = x10_objBoxesB[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->renderFlags = 1;
    obj->clut = 0x780A;
    obj->active = 3;
    obj->rot = 0;
    obj->depth = 0;
    obj->drawMode = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Initialize, wait for the two progress flags, then run the active substate. */
void x10_InitWaitTwoProgFlags(Obj *obj) {
    switch (obj->state) {
    case 0:
        x10_InitCollBoundsModelAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (g_EvHideAndGoSeek == 1 && g_X10AreaFlagA == 0) {
                obj->substate = 1;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x10_HandleContactBranchDialogSeq(obj);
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

extern SpawnRecord *x10_spawnListB;

/* Spawn type-0x32 actors, skipping variant 0x28 when its progress flag is complete. */
void x10_SpawnOverlayActorsA(Obj *parent) {
    SpawnRecord *list = x10_spawnListB;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;
    volatile SPos pos;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        if ((s16)entry->objVariant == 0x28 && g_EvFindCharles == 0xFF) {
            continue;
        }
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
    /* The final position is written to the stack but never read here. */
    pos.x = 2546;
    pos.y = -300;
    pos.z = 0;
}

extern u8 g_EvJunglePigBag;

/* Start event 0xB7 and reset the player state after a 200-tick delay. */
void x10_StartEventB7ResetPlayer(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (!g_EvJunglePigBag) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            g_PlayerState = 5;
            g_PlayerSubstate = 100;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_GameState.hudHidden = 1;
            Audio_StartUncachedEntry(0xB7, 0, 0);
            obj->clut = 200;
            obj->substate2++;
            break;
        case 1:
            if (--obj->clut <= 0) {
                obj->substate2 = 15;
            }
            break;
        case 2:
            break;
        case 15:
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_GameState.hudHidden = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        break;
    }
}

/* Set the object state to 3. */
void x10_ObjClose3(Obj *obj) {
    obj->state = 3;
}

/* Initialize the task, update while the area is active, and release it. */
void x10_InitTaskUpdateAreaRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x10_SpawnOverlayActorsA(obj);
        obj->state++;
        break;
    case 1:
        if (g_GameplayActive) {
            x10_StartEventB7ResetPlayer(obj);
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

extern SpawnRecord *x10_spawnListC;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void x10_SpawnOverlayActorsB(Obj *parent) {
    SpawnRecord *list = x10_spawnListC;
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

/* Spawn the actor group and hold the player in the event state for a timed interval. */
void x10_SpawnActorGroupHoldPlayer(Obj *obj) {
    switch (obj->state) {
    case 0:
        x10_SpawnOverlayActorsB(obj);
        obj->state++;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
            case 1:
                if (--obj->clut <= 0) {
                    obj->substate2 = 15;
                }
                break;
            case 2:
                g_PlayerState = 5;
                g_PlayerSubstate = 100;
                g_PlayerSubstate2 = 0;
                g_InputLocked = 1;
                g_EventLocked = 1;
                g_GameState.hudHidden = 1;
                Audio_InvalidateAndRestart(0xB7, 0);
                obj->clut = 200;
                obj->substate2 = 1;
                break;
            case 15:
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_InputLocked = 0;
                g_EventLocked = 0;
                g_GameState.hudHidden = 0;
                obj->substate = 0;
                obj->substate2 = 0;
                break;
            }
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

extern s16 g_WindVelX, g_WindVelY;

/* Reset the vertical position and camera offsets for the area entrance. */
void x10_ResetEntrance(Obj *input) {
    /* Keep the branch tests and shared position store in the retail registers. */
    register Obj *obj __asm__("$4") = input;
    register s32 area __asm__("$3") = g_Area;
    register s32 y __asm__("$2");

    {
        register s32 entrance __asm__("$2") = 1;
        if (area == entrance) {
            y = -234;
            goto reset;
        }
    }
    y = g_EvilPigsDefeated;
    if (!(y &= 0x40)) {
        y = -952;
    } else {
        y = -80;
    }
reset:
    obj->y.w = y;
    g_WindVelX = 0;
    g_WindVelY = -64;
}

extern s16 g_PlayerSavedY;

/* Clamp the player height against the object and update the player substate. */
void x10_ClampPlayerHeightObjUpdate(Obj *obj) {
    Obj *player = &g_Player;

    switch (g_PlayerSubstate) {
    case 0x3E:
        if (g_PlayerY < obj->y.w) {
            g_PlayerY = obj->y.w;
            g_PlayerSubstate = 0x3D;
            g_PlayerSubstate2 = 0;
            g_PlayerSavedY = obj->y.w;
        }
        break;
    case 2:
    case 13:
        {
            s32 height;
            s32 player_y = player->y.h.i;
            s32 y = obj->y.w;

            if (y < player_y) {
                player->y.h.i = y;
                height = obj->y.w;
                player->substate = 0x3D;
                player->substate2 = 0;
                player->limitX = height;
            }
        }
        break;
    }
}

/* Set the object state to 3. */
void x10_ObjClose4(Obj *obj) {
    obj->state = 3;
}

/* Set the entrance height and camera offsets, then clamp the player until release. */
void x10_EntranceClamp(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_Area == 1) {
            obj->y.w = -234;
        } else if (g_EvilPigsDefeated & 0x40) {
            obj->y.w = -80;
        } else {
            obj->y.w = -952;
        }
        g_WindVelX = 0;
        g_WindVelY = -64;
        obj->state++;
        break;
    case 1:
        {
            Obj *player = &g_Player;

            switch (g_PlayerSubstate) {
            case 0x3E:
                if (g_PlayerY < obj->y.w) {
                    g_PlayerY = obj->y.w;
                    g_PlayerSubstate = 0x3D;
                    g_PlayerSubstate2 = 0;
                    g_PlayerSavedY = obj->y.w;
                }
                break;
            case 2:
            case 13:
                {
                    s32 height;
                    s32 player_y = player->y.h.i;
                    s32 y = obj->y.w;

                    if (y < player_y) {
                        player->y.h.i = y;
                        height = obj->y.w;
                        player->substate = 0x3D;
                        player->substate2 = 0;
                        player->limitX = height;
                    }
                }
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

/* Advance the state and clear both substates. */
void x10_AdvanceStateClearSubstates(Obj *obj) {
    u8 state = obj->state;

    obj->substate = 0;
    obj->substate2 = 0;
    obj->state = state + 1;
}

extern u8 g_EvUnderwaterPigBag;

/* Enter substate 1 when the progress flag is clear. */
void x10_EnterSubstate1ProgFlag(Obj *obj) {
    if (g_EvUnderwaterPigBag == 0) {
        obj->substate = 1;
        obj->substate2 = 0;
    }
}

/* Wait for area activation and hold the player for 200 ticks during event 0x7B. */
void x10_WaitAreaActivationHoldPlayer(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        break;
    case 1:
        if (g_GameplayActive) {
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
            obj->substate2++;
        }
        break;
    case 2:
        Audio_StartUncachedEntry(0x7B, 0, 0);
        obj->clut = 200;
        obj->substate2++;
        break;
    case 3:
        if (--obj->clut == 0) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        g_Player.active = 1;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Wait for the progress flag or run the active substate. */
void x10_WaitProgFlagRunSubstate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_EvUnderwaterPigBag == 0) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        x10_WaitAreaActivationHoldPlayer(obj);
        break;
    }
}

/* Set the object state to 3. */
void x10_ObjClose5(Obj *obj) {
    obj->state = 3;
}

/* Initialize the event task, wait for the progress flag, or finish and release it. */
void x10_InitEventTaskWaitProg(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (g_EvUnderwaterPigBag == 0) {
                obj->substate = 1;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x10_WaitAreaActivationHoldPlayer(obj);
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

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 x10_childDirFlags, x10_childSubtype, x10_childVariant, x10_childPosX, x10_childPosY, x10_childPosZ;

/* Spawn a type-0x32 object from the overlay defaults and advance the spawner. */
void x10_SpawnOverlayActorDefault(Obj *o) {
    u8 *child = Actor_AllocEnemy();

    if (child != NULL) {
        child[0] = 3;
        child[2] = OBJ_ENEMY_OVERLAY_DISPATCH;
        *(u16 *)(child + 0x2E) = x10_childDirFlags;
        child[3] = x10_childSubtype;
        child[0xC] = x10_childVariant;
        *(u16 *)(child + 0x12) = x10_childPosX;
        *(u16 *)(child + 0x16) = x10_childPosY;
        *(u16 *)(child + 0x1A) = x10_childPosZ;
    }
    o->state++;
    o->substate = 0;
    o->substate2 = 0;
}

/* Return immediately. */
void x10_Nop4(void) {
}

/* Set the object state to 3. */
void x10_ObjClose6(Obj *obj) {
    obj->state = 3;
}

/* Preserve the halfword loads for the child defaults, including the byte fields. */
extern volatile u16 x10_childDirFlags, x10_childSubtype, x10_childVariant;
extern volatile u16 x10_childPosX, x10_childPosY, x10_childPosZ;

/* Spawn the configured child and advance the spawner. */
void x10_SpawnCfgChildAdvanceSpawner(Obj *obj) {
    switch (obj->state) {
    case 0: {
        volatile Obj *child = Actor_AllocEnemy();
        u8 state;

        if (child != NULL) {
            child->active = 3;
            child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
            child->dirFlags = x10_childDirFlags;
            child->subtype = x10_childSubtype;
            child->variant = x10_childVariant;
            child->x.h.i = x10_childPosX;
            child->y.h.i = x10_childPosY;
            child->z.h.i = x10_childPosZ;
        }
        state = obj->state;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->state = state + 1;
        break;
    }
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
