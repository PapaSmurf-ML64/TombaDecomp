#include "common.h"

extern u8 g_EvWhatIsThis;

typedef struct {
    s16 flags;
    u16 unk2;
    u16 animation;
    s16 unk6, unk8, unkA, unkC;
    u16 unkE;
    s16 unk10;
    s16 x, y, z;
    s16 subtype, variant;
} X17Spawn;

extern X17Spawn *x17_spawnEntries;

/* Spawn the actor list and apply the release flags to linked actors. */
void x17_SpawnActorListApplyRelease(Obj *parent) {
    X17Spawn *list = x17_spawnEntries;
    X17Spawn *entry;
    Obj *obj;
    s16 i;
    u8 *flags;
    s32 active;

    i = 0;
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    active = 1;
    flags = &g_EvSevenFriends;
    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj != NULL) {
                obj->type = OBJ_PROP_UNUSED_1A;
                obj->active = active;
                obj->drawMode = 0x10;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj != NULL) {
                obj->active = 3;
                obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                obj->drawMode = 0;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->animSelect = entry->animation;
                obj->workB = entry->unk10;
                obj->workC = entry->unkE;
                obj->animIndex = entry->unk6;
                obj->animStartFrame = entry->unk8;
                obj->limitX = entry->unkA;
                obj->limitY = entry->unkC;
                obj->parent = parent;
                if (obj->workC == active) {
                    if (flags[0] != obj->workC) {
                        obj->state = 2;
                    }
                    if (flags[0x1A0]) {
                        obj->state = 2;
                    }
                }
            }
        }
    }
}

/* Clear byte 0x1E of g_PlayerWork when the player value is in range. */
void x17_ClearByte1ED8009b698(void) {
    if ((u32)((u16)g_PlayerXRef[1] - 0x100) < 0x90 && g_X17AreaEventFlagA == 0) {
        g_PlayerWork[0x1E] = 0;
    }
}

/* Set the object's state to 3. */
void x17_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Initialize the object, apply its range check, advance or release it. */
void x17_InitObjApplyRangeCheck(Obj *obj) {
    switch (obj->state) {
    case 0:
        x17_SpawnActorListApplyRelease(obj);
        obj->state++;
        break;
    case 1:
        if ((u32)((u16)g_PlayerXRef[1] - 0x100) < 0x90 && g_X17AreaEventFlagA == 0) {
            g_PlayerWork[0x1E] = 0;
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

extern X17Spawn *x17_spawnList;

/* Spawn each list entry, registering type-0x32 actors in the script slots. */
void x17_SpawnActorList(Obj *parent) {
    X17Spawn *list = x17_spawnList;
    X17Spawn *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Reload the flags separately from the terminator check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = Actor_AllocProp();
            if (obj != NULL) {
                obj->type = OBJ_PROP_UNUSED_1A;
                obj->active = 1;
                obj->drawMode = 0x10;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = Actor_AllocEnemy();
            if (obj != NULL) {
                obj->active = 3;
                obj->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                obj->drawMode = 0;
                obj->dirFlags = entry->unk2;
                obj->subtype = entry->subtype;
                obj->variant = entry->variant;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->animSelect = entry->animation;
                obj->workB = entry->unk10;
                obj->workC = entry->unkE;
                obj->animIndex = entry->unk6;
                obj->animStartFrame = entry->unk8;
                obj->limitX = entry->unkA;
                obj->limitY = entry->unkC;
                g_ScriptObjSlots[i] = obj;
                /* Keep the parent store ahead of the position override check. */
                *(Obj *volatile *)&obj->parent = parent;
                if (g_EvLetsRideTheRaft) {
                    switch (obj->subtype) {
                    case 0:
                        obj->x.h.i = 100;
                        obj->dirFlags = 0;
                        break;
                    case 1:
                        obj->x.h.i = 160;
                        obj->dirFlags = 0;
                        break;
                    }
                }
            }
        }
    }
}

extern u8 g_SharedObjAnimA[];
void x17_SelectObjsAnimSecondTbl(Obj *obj, u16 animation, s16 frame);

/* Sequence the player movement, movie and two actors' interactions. */
void x17_SeqPlayerMoveMovieTwo(Obj *obj) {
    Obj *first = g_ScriptObjSlots[0];
    Obj *second = g_ScriptObjSlots[1];
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (!g_EvLetsRideTheRaft && g_GameplayActive) {
            g_GameState.inputLocked = 1;
            g_GameState.eventLock = 1;
            g_Player.state = 5;
            g_Player.substate = 100;
            g_Player.substate2 = 0;
            g_Player.anim = g_SharedObjAnimA;
            Anim_ReloadCountdown(&g_Player);
            obj->substate2++;
        }
        break;
    case 1:
        g_Player.xRef->w -= 0x12800;
        if (g_Player.xRef->h.i < 74) {
            common_SetHudAnimAndLatch(&g_Player, 0, 0);
            obj->clut = 20;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->clut <= 0) {
            g_Player.dirFlags = 1;
            g_PlayerWork[9] = 5;
            g_Player.groundState = 1;
            g_Player.state = 6;
            g_Player.hitFlag = 0;
            g_Player.moveSpeed = 0;
            g_Player.velX = 0;
            g_Player.velY = 0;
            g_Player.velX2 = 0;
            g_Player.velY2 = 0;
            g_Player.substate = 4;
            g_Player.substate2 = 0;
            obj->substate2++;
        }
        break;
    case 3:
        if (g_Player.hitFlag) {
            g_Player.state = 5;
            g_Player.substate = 100;
            g_Player.substate2 = 0;
            common_SetHudAnimAndLatch(&g_Player, 0, 0);
            obj->clut = 30;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->clut <= 0) {
            g_Player.dirFlags = 0;
            g_Player.anim = g_SharedObjAnimA;
            Anim_ReloadCountdown(&g_Player);
            g_Player.state = 5;
            g_Player.substate = 100;
            g_Player.substate2 = 0;
            obj->substate2++;
        }
        break;
    case 5:
        g_Player.xRef->w += 0x12800;
        if (g_Player.xRef->h.i > 120) {
            common_SetHudAnimAndLatch(&g_Player, 0, 0);
            obj->clut = 30;
            obj->substate2++;
        }
        break;
    case 6:
        if (--obj->clut <= 0) {
            obj->substate2 = 10;
        }
        break;
    case 10:
        Movie_SeekAndStartCd(11);
        g_Player.state = 5;
        g_Player.substate = 98;
        g_GameState.inputLocked = 1;
        g_GameState.areaTransitionState = 3;
        obj->substate2++;
        break;
    case 11:
        if (g_GameState.areaTransitionState == 1) {
            sp_MainState = 1;
            sp_MovieId = 12;
            sp_FadeLevel = 2;
            Seq_PrepareStage(0);
            Thread_Open(1, Movie_Thread);
            obj->substate2++;
        }
        break;
    case 12:
        g_GameState.areaTransitionState = 4;
        Seq_StartStageDefault();
        g_EvCivilizationMachine = 0xFF;
        obj->substate2++;
        /* fall through */
    case 13:
        if (!g_GameState.areaTransitionState) {
            obj->clut = 300;
            Audio_InvalidateAndRestart(0x49, 0);
            obj->substate2++;
        }
        break;
    case 14:
        if (--obj->clut <= 0) {
            obj->clut = 1;
            obj->substate2 = 15;
        }
        break;
    case 15:
        if (--obj->clut <= 0) {
            x17_SelectObjsAnimSecondTbl(first, 1, 0);
            x17_SelectObjsAnimSecondTbl(second, 1, 0);
            first->substate = 0;
            second->substate = 0;
            obj->clut = first->xRef->h.i - 192;
            obj->substate2++;
        }
        break;
    case 16:
        first->xRef->h.i--;
        second->xRef->h.i--;
        if (--obj->clut <= 0) {
            x17_SelectObjsAnimSecondTbl(first, 0, 0);
            x17_SelectObjsAnimSecondTbl(second, 0, 0);
            obj->clut = 80;
            obj->substate2++;
        }
        break;
    case 17:
        if (--obj->clut <= 0) {
            x17_SelectObjsAnimSecondTbl(first, 1, 0);
            obj->clut = 16;
            obj->substate2++;
        }
        break;
    case 18:
        first->xRef->h.i--;
        if (--obj->clut <= 0) {
            x17_SelectObjsAnimSecondTbl(first, 0, 0);
            obj->clut = 30;
            obj->substate2++;
        }
        break;
    case 19:
        if (--obj->clut <= 0) {
            obj->substate2++;
        }
        break;
    case 20:
        pos = *(SPos *)&first->x;
        first->parent = Text_CreateDefault(2, 0x20, &pos);
        x17_SelectObjsAnimSecondTbl(first, 2, 0);
        obj->substate2++;
        break;
    case 21:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            pos = *(SPos *)&first->x;
            first->parent = Text_CreateDefault(2, 0x23, &pos);
            obj->substate2++;
        }
        break;
    case 22:
        if (first->parent->state == 2) {
            first->parent->state = 3;
            Audio_StartUncachedEntry(0x76, 0, 0);
            x17_SelectObjsAnimSecondTbl(first, 0, 0);
            obj->clut = 300;
            obj->substate2++;
        }
        break;
    case 23:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 0x26, &pos);
            x17_SelectObjsAnimSecondTbl(second, 2, 0);
            obj->substate2++;
        }
        break;
    case 24:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            Inventory_Add(0x9B, 1, 1);
            x17_SelectObjsAnimSecondTbl(second, 0, 0);
            obj->clut = 120;
            obj->substate2++;
        }
        break;
    case 25:
        if (--obj->clut <= 0) {
            pos = *(SPos *)&second->x;
            second->parent = Text_CreateDefault(2, 0x27, &pos);
            x17_SelectObjsAnimSecondTbl(second, 2, 0);
            obj->substate2++;
        }
        break;
    case 26:
        if (second->parent->state == 2) {
            second->parent->state = 3;
            Audio_StartUncachedEntry(0x96, 0, 0);
            x17_SelectObjsAnimSecondTbl(second, 0, 0);
            obj->clut = 300;
            obj->substate2 = 99;
        }
        break;
    case 99:
        if (--obj->clut <= 0) {
            sp_FadeLevel = 0;
            g_GameState.hudHidden = 0;
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            first->substate = 1;
            second->substate = 1;
            g_Player.state = 1;
            g_Player.dirFlags = 0;
            g_Player.moveSpeed = 0;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->state = 3;
        }
        break;
    }
}

/* Set the object's state to 3. */
void x17_ObjClose3(Obj *obj) {
    obj->state = 3;
}

/* Manage the object list through initialization, update and release. */
void x17_ManageObjListInitializationUpdate(Obj *obj) {
    switch (obj->state) {
    case 0:
        x17_SpawnActorList(obj);
        obj->state++;
        if (g_EvWhatIsThis != 0xFF) {
            goto done;
        }
        goto release_next_update;
    case 1:
        x17_SeqPlayerMoveMovieTwo(obj);
        break;
    case 2:
    release_next_update:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
done:
    return;
}
