#include "common.h"
#include "script.h"

extern u8 g_PlayerHitFlag, g_PlayerUsedItemId;
/* game state block at 0x8009BCA0 (stores must go through the struct so
   GCC's alias analysis orders them like the original) */
extern void info2_CharTaskA(void);
extern void info2_CharTaskE(void);
extern void info2_CharTaskF(void);
extern void info2_CharTaskG(void);
extern void info2_CharTaskH(void);
extern void info2_CharTaskPadCycle(void);
extern void info2_CharTaskI(void);

extern void *bzero(void *, s32);
extern void Sound_PlayWithParams(s32, s32, s32);
extern void common_StartAnimFromTypeTable(Obj *);
extern void info_ObjStartStoredAnim(Obj *);
extern void info_StartStoredAnim(Obj *);
extern void info_SpawnChild19(Obj *, s32);
extern void (*g_ThrownObjHandlers[])(void *);
extern void info_MapCellFlag(void *, s32, s32);


/* Initialize the selected object kind and publish it in the script slot. */
void ScriptOp_Spawn(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 slot = ctx->arg0;
    s32 kind = ctx->arg1;
    s32 subtype = ctx->arg2;
    s32 x = ctx->arg3;
    s32 y = ctx->arg4;
    s32 z = ctx->arg5;

    /* Separate object locals keep the three allocation tails distinct. */
    switch (kind) {
    case 2:
    case 9:
    case 10: {
        Obj *obj = Actor_AllocEnemy();
        if (obj) {
            obj->active = kind == 9 ? 1 : 2;
            obj->type = kind == 9 ? 0x19 : 0x18;
            obj->dirFlags = 0;
            obj->subtype = subtype;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->variant = slot;
            obj->renderFlags = 0;
            obj->onFlaggedCell = 0;
            obj->brightness = 0x80;
            obj->groundState = 0;
            obj->depthLayer = 0;
            obj->depth = 0;
            obj->animIndex = 0;
            obj->animStartFrame = 0;
            obj->child = NULL;
            switch (kind) {
            case 9:
                obj->drawMode = 13;
                info_SpawnChild19(obj, 1);
                break;
            case 10:
                obj->drawMode = 16;
                *(s32 *)((u8 *)obj + 0xA0) = 0;
                break;
            case 2:
                obj->drawMode = 2;
                break;
            }
            obj->state = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            g_ScriptObjSlots[slot] = obj;
        }
        break;
    }
    case 3: {
        Obj *obj = Actor_AllocEffect();
        if (obj) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_INFO_SPRITE;
            obj->dirFlags = 0;
            obj->subtype = subtype;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->variant = slot;
            obj->renderFlags = 0;
            obj->onFlaggedCell = 0;
            obj->brightness = 0x80;
            obj->depth = 0;
            obj->depthLayer = 0;
            obj->animIndex = 0;
            obj->animStartFrame = 0;
            obj->child = NULL;
            obj->drawMode = 16;
            obj->state = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            g_ScriptObjSlots[slot] = obj;
        }
        break;
    }
    case 4: {
        Obj *obj = Actor_AllocProp();
        if (obj) {
            obj->active = 1;
            obj->type = OBJ_PROP_X04_SHRINK_SPAWNER;
            obj->dirFlags = 0;
            obj->subtype = subtype;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->variant = slot;
            obj->renderFlags = 0;
            obj->onFlaggedCell = 0;
            obj->brightness = 1;
            obj->depth = 0;
            obj->child = NULL;
            obj->drawMode = 2;
            obj->state = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            g_ScriptObjSlots[slot] = obj;
        }
        break;
    }
    }
    ctx->pc++;
}

/* Script op: set object[var0] unk74/unk76 from var1/var2 and call its type-specific update. */
void ScriptOp_SetObjAnim(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    s32 y;
    s32 x;
    x = ctx->arg1;
    y = ctx->arg2;
    if (obj != NULL) {
        obj->animIndex = x;
        obj->animStartFrame = y;
        switch (obj->type & 0x7F) {
        case 0x18:
            common_StartAnimFromTypeTable(obj);
            break;
        case 0x19:
            info_ObjStartStoredAnim(obj);
            break;
        case 0x2E:
            info_StartStoredAnim(obj);
            break;
        }
    }
    ctx->pc++;
}

/* Script op: kill object var0 (and its child unk94), clear its slot. */
void ScriptOp_Kill(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj **slot = (Obj **)&g_ScriptObjSlots[ctx->arg0];
    Obj *obj = *slot;
    if (obj != NULL) {
        obj->state = 3;
        if (obj->child != NULL) {
            obj->child->state = 3;
        }
        *slot = NULL;
    }
    ctx->pc++;
}

/* Script op: set player position-ish fields (unk40->unk2, unk16, unk44->unk2) from var0..2. */
void ScriptOp_SetPlayerPos(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    g_Player.xRef->h.i = ctx->arg0;
    g_Player.y.h.i = ctx->arg1;
    g_Player.xRef2->h.i = ctx->arg2;
    ctx->pc++;
}

/* Script op: read player fields (unk40->unk2, unk16, unk44->unk2) into var0..2. */
void ScriptOp_GetPlayerPos(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_Player.xRef->h.i;
    ctx->arg1 = g_Player.y.h.i;
    ctx->arg2 = g_Player.xRef2->h.i;
    ctx->pc++;
}


/* Set the mode and parameters of the selected script object. */
void ScriptOp_SetMode(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    s32 mode = ctx->arg1;
    FixPos pos;

    if (obj) {
        switch (mode) {
        case 1:
            obj->scriptControl = 1;
            obj->timer = ctx->arg2;
            /* fall through */
        case 0:
        case 9:
            obj->scriptControl = 0;
            obj->substate = mode;
            obj->substate2 = 0;
            break;
        case 2:
            obj->timer = ctx->arg2;
            obj->velX2 = ctx->arg3;
            obj->scriptControl = 1;
            obj->substate = mode;
            obj->substate2 = 0;
            break;
        case 3:
            obj->timer = ctx->arg2;
            obj->originX = ctx->arg3;
            obj->originY = ctx->arg4;
            obj->health = ctx->arg5;
            obj->displayHealth = ctx->arg6;
            obj->scriptControl = 1;
            obj->substate = mode;
            obj->substate2 = 0;
            break;
        case 8:
            pos.x = ctx->arg5;
            pos.y = ctx->arg6;
            pos.z = ctx->arg7;
            /* fall through */
        case 4:
            if (mode == 4) {
                pos = *(FixPos *)&obj->x;
            }
            obj->parent = Text_CreateDefault(ctx->arg2, ctx->arg3, &pos);
            switch (obj->type & 0x7F) {
            case 0x18:
                obj->animIndex = ctx->arg4;
                obj->animStartFrame = 0;
                common_StartAnimFromTypeTable(obj);
                g_GameState.lockMode = 2;
                g_GameState.inputLocked = 1;
                g_Player.state = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                break;
            case 0x19:
                obj->onFlaggedCell = 2;
                g_Player.actionId = 3;
                g_GameState.lockMode = 2;
                g_GameState.inputLocked = 1;
                if (ctx->arg4 & 0x80) {
                    obj->animIndex = obj->dirFlags + (ctx->arg4 & 0x7F);
                } else {
                    obj->dirFlags = obj->hitFlag - 1;
                    obj->animIndex = obj->dirFlags + ctx->arg4;
                }
                obj->animStartFrame = 0;
                info_ObjStartStoredAnim(obj);
                g_Player.state = 1;
                g_PlayerSubstate = 2;
                g_PlayerSubstate2 = 0;
                /* Keep the flag read after the player state write. */
                *(volatile u16 *)&g_PlayerDirFlags |= 8;
                break;
            }
            g_EventLocked = 1;
            obj->scriptControl = 1;
            obj->substate = 4;
            obj->substate2 = 0;
            break;
        case 5:
            /* Explicit jumps here and in mode 7 keep both kind tests. */
            switch (obj->type & 0x7F) {
            case 0x18:
                goto pair;
            case 0x19:
            pair:
                obj->velX2 = ctx->arg2;
                obj->velY2 = ctx->arg3;
                break;
            }
            obj->scriptControl = 1;
            obj->substate = mode;
            obj->substate2 = 0;
            break;
        case 6:
            obj->scriptControl = 0;
            obj->substate = mode;
            obj->substate2 = 0;
            break;
        case 7:
            switch (obj->type & 0x7F) {
            case 0x18:
                goto triple;
            case 0x19:
            triple:
                obj->velX2 = ctx->arg2;
                obj->velY2 = ctx->arg3;
                obj->limitX = ctx->arg4;
                break;
            }
            obj->scriptControl = 1;
            obj->substate = mode;
            obj->substate2 = 0;
            break;
        }
    }
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk6A. */
void ScriptOp_GetObjScriptControl(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        ctx->arg0 = obj->scriptControl;
    }
    ctx->pc++;
}

/* Script op: read object[var0] position-ish fields into var0..2. */
void ScriptOp_GetObjPos(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        ctx->arg0 = obj->xRef->h.i;
        ctx->arg1 = obj->y.h.i;
        ctx->arg2 = obj->xRef2->h.i;
    }
    ctx->pc++;
}

/* Script op: write object[var0] position-ish fields from var1..3. */
void ScriptOp_SetObjPos(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        obj->xRef->h.i = ctx->arg1;
        obj->y.h.i = ctx->arg2;
        obj->xRef2->h.i = ctx->arg3;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk2E = var1. */
void ScriptOp_SetObjDirFlags(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        obj->dirFlags = ctx->arg1;
    }
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk2E. */
void ScriptOp_GetObjDirFlags(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        ctx->arg0 = obj->dirFlags;
    }
    ctx->pc++;
}

/* Script op: var0 = (object[var0]->state == 2). */
void ScriptOp_IsObjState2(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        ctx->arg0 = obj->state == 2;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk0 = var1. */
void ScriptOp_SetObjActive(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        obj->active = ctx->arg1;
    }
    ctx->pc++;
}

/* Script op: call Obj_DispatchIfVisible(object[var0]); var0 = object->unk1. */
void ScriptOp_CheckObjVisible(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        Obj_DispatchIfVisible(obj);
        ctx->arg0 = obj->inView;
    }
    ctx->pc++;
}

/* Script op: flag table g_EventFlags[var0] = var1. */
void ScriptOp_SetEventFlag(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    g_EventFlags[ctx->arg0] = ctx->arg1;
    ctx->pc++;
}

/* Script op: var0 = flag table g_EventFlags[var0]. */
void ScriptOp_GetEventFlag(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_EventFlags[ctx->arg0];
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk68 for object types 0x18/0x19; 0 if no object. */
void ScriptOp_GetObjOnFlaggedCell(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        s32 t = obj->type & 0x7F;
        if (t == 0x18) {
            ctx->arg0 = obj->onFlaggedCell;
        } else if (t == 0x19) {
            ctx->arg0 = obj->onFlaggedCell;
        }
    } else {
        ctx->arg0 = 0;
    }
    ctx->pc++;
}

/* Script op: var0 = flag table g_EventFlags2[var0]. */
void ScriptOp_GetEventFlag2(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_EventFlags2[ctx->arg0];
    ctx->pc++;
}

/* Script op: flag table g_EventFlags2[var0] = var1. */
void ScriptOp_SetEventFlag2(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    g_EventFlags2[ctx->arg0] = ctx->arg1;
    ctx->pc++;
}

/* Script op: unless g_PlayerControlMode == 3, call info_MapCellFlag on the player; var0 = player unk68. */
void ScriptOp_CheckPlayerFlaggedCell(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    if (g_PlayerControlMode != 3) {
        info_MapCellFlag(&g_Player, g_Player.xRef->h.i, g_Player.y.h.i);
    }
    ctx->arg0 = g_Player.onFlaggedCell;
    ctx->pc++;
}

/* Script op: unless g_PlayerControlMode == 3, set player unk6B to 0/1/2 from var0. */
void ScriptOp_SetPlayerBrightness(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    if (g_PlayerControlMode != 3) {
        switch (ctx->arg0) {
        case 0:
            g_Player.brightness = 0;
            break;
        case 1:
            g_Player.brightness = 1;
            break;
        default:
            g_Player.brightness = 2;
            break;
        }
    }
    ctx->pc++;
}

/* Script op: write var1 to the selected object's byte 0x6B when player mode allows it. */
void ScriptOp_SetObjBrightness(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];

    /* Separate writes let GCC share the store with the expected register order. */
    if (g_PlayerControlMode == 3) {
        if (g_Player.brightness == 1 && obj != NULL) {
            obj->brightness = ctx->arg1;
        }
    } else if (obj != NULL) {
        obj->brightness = ctx->arg1;
    }
    ctx->pc++;
}

/* Script op: set object[var0] unkE/unkF (type-dependent) from var1. */
void ScriptOp_SetObjDepth(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        switch (obj->type & 0x7F) {
        case 0x18:
            obj->depth = ctx->arg1;
            break;
        case 0x19:
        case 0x2E:
            obj->depthLayer = ctx->arg1;
            switch (obj->depthLayer) {
            case 1:
                obj->depth = -0xB;
                break;
            case 2:
                obj->depth = 0x10;
                break;
            }
            break;
        }
    }
    ctx->pc++;
}

/* Script op: set player mode bytes (unk4/unk5) from var0/var1 with mode-specific extras. */
void ScriptOp_SetPlayerState(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 a = ctx->arg0;
    s32 b;
    g_Player.state = a;
    b = ctx->arg1;
    g_Player.substate2 = 0;
    g_Player.substate = b;
    switch ((u8)a) {
    case 1:
        g_GameState.inputLocked = 0;
        g_Player.active = 1;
        g_Player.contactState = 0;
        break;
    case 4:
        switch ((u8)b) {
        case 2:
            g_Player.moveSpeed = ctx->arg4;
        case 1:
            g_Player.dirFlags = ctx->arg2;
            g_Player.timer = ctx->arg3;
        }
        g_GameState.inputLocked = 1;
        break;
    }
}

/* Script op: set player mode (like ScriptOp_SetPlayerState) when g_EntrySoundEvent bit 1 is set, otherwise handle
   mode 9 (toggles game state unk6) / modes 1,5. Does nothing (not even pc++) if game state unk2 == 0. */
void ScriptOp_SetPlayerStateOrLock(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 a;
    s32 b;
    if (g_GameState.gameplayActive == 0) {
        return;
    }
    {
        if (g_EntrySoundEvent & 2) {
            s32 m = ctx->arg0;
            s32 n;
            g_Player.state = m;
            n = ctx->arg1;
            g_Player.substate2 = 0;
            g_Player.substate = n;
            switch ((u8)m) {
            case 1:
                g_GameState.inputLocked = 0;
                g_Player.active = 1;
                g_Player.contactState = 0;
                break;
            case 4:
                switch ((u8)n) {
                case 2:
                    g_Player.moveSpeed = ctx->arg4;
                case 1:
                    g_Player.dirFlags = ctx->arg2;
                    g_Player.timer = ctx->arg3;
                }
                g_GameState.inputLocked = 1;
                break;
            }
        } else {
            a = ctx->arg0;
            b = ctx->arg1;
            if (a == 9) {
                if (b == 8) {
                    g_GameState.hudHidden = 0;
                }
                if (b == a) {
                    g_GameState.hudHidden = 1;
                }
            } else {
                g_Player.state = a;
                if ((u8)a == 5) {
                    g_GameState.inputLocked = 1;
                }
                if ((u8)a == 1) {
                    g_GameState.inputLocked = 0;
#ifndef VERSION_JP
                    if (g_GameState.stage != 0 || g_Player.invulnTimer == 0) {
                        g_Player.active = 1;
                    }
#else
                    g_Player.active = 1;
#endif
                }
                g_Player.substate = b;
                g_Player.substate2 = 0;
            }
        }
    }
    ctx->pc++;
}

/* Script op: player unk2E = var0. */
void ScriptOp_SetPlayerDirFlags(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    g_Player.dirFlags = ctx->arg0;
    ctx->pc++;
}

/* Run the scripted transition with a Boolean flag from var1. */
void ScriptOp_RunTransition(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 value = ctx->arg1;
    s32 index = ctx->arg0;

    if (value != 0) {
        Audio_CheckCacheStatus(index, 1, 0);
    } else {
        Audio_CheckCacheStatus(index, 0, 0);
    }
    ctx->pc++;
}

/* Script op: game state unkA = var0. */
void ScriptOp_SetEventLock(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    g_GameState.eventLock = ctx->arg0;
    ctx->pc++;
}

/* Script op: call Sound_PlayWithParams(var0, var1, var2). */
void ScriptOp_PlaySoundParams(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Sound_PlayWithParams(ctx->arg0, ctx->arg1, ctx->arg2);
    ctx->pc++;
}

/* Script op: call Text_AllocObject(var0, 2) (probably plays a sound). */
void ScriptOp_ShowTextA(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Text_AllocObject(ctx->arg0, 2);
    ctx->pc++;
}

/* Script op: var0 = g_PlayerHitFlag. */
void ScriptOp_GetPlayerField401(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_PlayerHitFlag;
    ctx->pc++;
}

/* Script op: var0 = player unk9E. */
void ScriptOp_GetPlayerField9E(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_Player.contactState;
    ctx->pc++;
}

/* Script op: detach (var1 == 0) or call info_SpawnChild19 on object[var0] of type 0x19. */
void ScriptOp_DetachOrSpawnInfoChild(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    s32 arg = ctx->arg1;
    if (obj != NULL && obj->type == 0x19) {
        if (arg == 0) {
            obj->child->state = 3;
            obj->child = NULL;
        } else {
            info_SpawnChild19(obj, 1);
        }
    }
    ctx->pc++;
}

/* Script op: call Text_AllocObject(var0, 2) (duplicate of ScriptOp_ShowTextA). */
void ScriptOp_ShowTextB(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Text_AllocObject(ctx->arg0, 2);
    ctx->pc++;
}

/* Script op: game state unk3D = 0x10, unk4 = var0, unk3E = var1. */
void ScriptOp_SetGameState3D(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 a = ctx->arg0;
    s32 b = ctx->arg1;
    g_GameState.areaTransitionState = 0x10;
    g_GameState.cameraTransitionFlag = a;
    g_GameState.screenFadeAlpha = b;
    ctx->pc++;
}

/* Script op: var0 < 0 -> optional sound + Health_Refill(); else Inventory_Add(var0, var1, var2). */
void ScriptOp_GiveItemOrHeal(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 a0 = ctx->arg0;
    s32 a1 = ctx->arg1;
    s32 a2 = ctx->arg2;
    if (a0 < 0) {
        if (a2 != 0) {
            Text_AllocObject(0x15, 3);
            Sound_PlayGetChannel(10);
        }
        Health_Refill();
    } else {
        Inventory_Add(a0, a1, a2);
    }
    ctx->pc++;
}

/* Script op: var0 = object[var0]->unk69. */
void ScriptOp_GetObjField69(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        ctx->arg0 = obj->hitFlag;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk69 = var1. */
void ScriptOp_SetObjField69(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        obj->hitFlag = ctx->arg1;
    }
    ctx->pc++;
}

/* Script op: object[var0]->unk9C = var1. */
void ScriptOp_SetObjField9C(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    Obj *obj = g_ScriptObjSlots[ctx->arg0];
    if (obj != NULL) {
        obj->groundState = ctx->arg1;
    }
    ctx->pc++;
}

/* Script op: call common_StartAnimAtFrame(&player, (s16)var0, (s16)var1). */
void ScriptOp_CallPlayerHelper(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    common_StartAnimAtFrame(&g_Player, (s16)ctx->arg0, (s16)ctx->arg1);
    ctx->pc++;
}

/* Script op: var0 = g_MushroomEffect. */
void ScriptOp_GetGlobalC619(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_MushroomEffect;
    ctx->pc++;
}

/* Script op: var0 = g_PlayerUsedItemId. */
void ScriptOp_GetPlayerField47A(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_PlayerUsedItemId;
    ctx->pc++;
}

/* Script op: add var0 to player unk98 clamped to game state unk39 (probably health/max); var0 = 1 if already full. */
void ScriptOp_AddHealth(void) {
    s16 *p = &g_Player.health;
    u8 max = g_GameState.healthMax;
    ScriptCtx *ctx = g_ScriptCtx;
    s16 v = *p;
    s32 add = ctx->arg0;
    if (v < max) {
        *p = v + add;
        if (*p > max) {
            *p = max;
        }
        g_Player.displayHealth = *p;
        g_GameState.hudHealth = *p;
        ctx->arg0 = 0;
    } else {
        ctx->arg0 = 1;
    }
    ctx->pc++;
}

/* Script op: var0 = game state unk34. */
void ScriptOp_GetGameState34(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    ctx->arg0 = g_GameState.adventurePoints;
    ctx->pc++;
}

/* Script op: no-op (just advance pc). */
void ScriptOp_Nop(void) {
    g_ScriptCtx->pc++;
}

/* Run an extended opcode and return whether execution should continue. */
s32 Script_ExecExtOp(u8 op) {
    s32 result = 0;

    switch (op) {
    case 0xAB: {
        g_ScriptCtx->pc++;
        result = 0;
        break;
    }
    case 0x80:
        ScriptOp_Spawn();
        result = 1;
        break;
    case 0x81: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        s32 y;
        s32 x;
        x = ctx->arg1;
        y = ctx->arg2;
        if (obj != NULL) {
            obj->animIndex = x;
            obj->animStartFrame = y;
            switch (obj->type & 0x7F) {
            case 0x18:
                common_StartAnimFromTypeTable(obj);
                break;
            case 0x19:
                info_ObjStartStoredAnim(obj);
                break;
            case 0x2E:
                info_StartStoredAnim(obj);
                break;
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x82: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj **slot = (Obj **)&g_ScriptObjSlots[ctx->arg0];
        Obj *obj = *slot;
        if (obj != NULL) {
            obj->state = 3;
            if (obj->child != NULL) {
                obj->child->state = 3;
            }
            *slot = NULL;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x83: {
        ScriptCtx *ctx = g_ScriptCtx;
        g_Player.xRef->h.i = ctx->arg0;
        g_Player.y.h.i = ctx->arg1;
        g_Player.xRef2->h.i = ctx->arg2;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x84: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_Player.xRef->h.i;
        ctx->arg1 = g_Player.y.h.i;
        ctx->arg2 = g_Player.xRef2->h.i;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x85:
        ScriptOp_SetMode();
        result = 1;
        break;
    case 0x86: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            ctx->arg0 = obj->scriptControl;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x87: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            obj->xRef->h.i = ctx->arg1;
            obj->y.h.i = ctx->arg2;
            obj->xRef2->h.i = ctx->arg3;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x88: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            ctx->arg0 = obj->xRef->h.i;
            ctx->arg1 = obj->y.h.i;
            ctx->arg2 = obj->xRef2->h.i;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x89: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            obj->dirFlags = ctx->arg1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8A: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            ctx->arg0 = obj->dirFlags;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8B: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            ctx->arg0 = obj->state == 2;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8C: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            obj->active = ctx->arg1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8D: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            Obj_DispatchIfVisible(obj);
            ctx->arg0 = obj->inView;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8F: {
        ScriptCtx *ctx = g_ScriptCtx;
        g_EventFlags[ctx->arg0] = ctx->arg1;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x8E: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_EventFlags[ctx->arg0];
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x90: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            s32 t = obj->type & 0x7F;
            if (t == 0x18) {
                ctx->arg0 = obj->onFlaggedCell;
            } else if (t == 0x19) {
                ctx->arg0 = obj->onFlaggedCell;
            }
        } else {
            ctx->arg0 = 0;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x91: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_EventFlags2[ctx->arg0];
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x92: {
        ScriptCtx *ctx = g_ScriptCtx;
        g_EventFlags2[ctx->arg0] = ctx->arg1;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x93: {
        ScriptCtx *ctx = g_ScriptCtx;
        if (g_PlayerControlMode != 3) {
            info_MapCellFlag(&g_Player, g_Player.xRef->h.i, g_Player.y.h.i);
        }
        ctx->arg0 = g_Player.onFlaggedCell;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x94: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];

        /* Separate writes let GCC share the store with the expected register order. */
        if (g_PlayerControlMode == 3) {
            if (g_Player.brightness == 1 && obj != NULL) {
                obj->brightness = ctx->arg1;
            }
        } else if (obj != NULL) {
            obj->brightness = ctx->arg1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x95: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            switch (obj->type & 0x7F) {
            case 0x18:
                obj->depth = ctx->arg1;
                break;
            case 0x19:
            case 0x2E:
                obj->depthLayer = ctx->arg1;
                switch (obj->depthLayer) {
                case 1:
                    obj->depth = -0xB;
                    break;
                case 2:
                    obj->depth = 0x10;
                    break;
                }
                break;
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x96: {
        ScriptCtx *ctx = g_ScriptCtx;
        if (g_PlayerControlMode != 3) {
            switch (ctx->arg0) {
            case 0:
                g_Player.brightness = 0;
                break;
            case 1:
                g_Player.brightness = 1;
                break;
            default:
                g_Player.brightness = 2;
                break;
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x98: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_Player.contactState;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x99: {
        ScriptCtx *ctx = g_ScriptCtx;
        g_Player.dirFlags = ctx->arg0;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9A: {
        ScriptCtx *ctx = g_ScriptCtx;
        s32 value = ctx->arg1;
        s32 index = ctx->arg0;

        if (value != 0) {
            Audio_CheckCacheStatus(index, 1, 0);
        } else {
            Audio_CheckCacheStatus(index, 0, 0);
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9B: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_PlayerHitFlag;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9C: {
        ScriptCtx *ctx = g_ScriptCtx;
        g_GameState.eventLock = ctx->arg0;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9D: {
        ScriptCtx *ctx = g_ScriptCtx;
        Text_AllocObject(ctx->arg0, 2);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9E: {
        ScriptCtx *ctx = g_ScriptCtx;
        Sound_PlayWithParams(ctx->arg0, ctx->arg1, ctx->arg2);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x9F: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        s32 arg = ctx->arg1;
        if (obj != NULL && obj->type == 0x19) {
            if (arg == 0) {
                obj->child->state = 3;
                obj->child = NULL;
            } else {
                info_SpawnChild19(obj, 1);
            }
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA0: {
        ScriptCtx *ctx = g_ScriptCtx;
        s32 a = ctx->arg0;
        s32 b = ctx->arg1;
        g_GameState.areaTransitionState = 0x10;
        g_GameState.cameraTransitionFlag = a;
        g_GameState.screenFadeAlpha = b;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA1: {
        ScriptCtx *ctx = g_ScriptCtx;
        Text_AllocObject(ctx->arg0, 2);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA2: {
        ScriptCtx *ctx = g_ScriptCtx;
        s32 a0 = ctx->arg0;
        s32 a1 = ctx->arg1;
        s32 a2 = ctx->arg2;
        if (a0 < 0) {
            if (a2 != 0) {
                Text_AllocObject(0x15, 3);
                Sound_PlayGetChannel(10);
            }
            Health_Refill();
        } else {
            Inventory_Add(a0, a1, a2);
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA3: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            ctx->arg0 = obj->hitFlag;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA4: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            obj->hitFlag = ctx->arg1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA5: {
        ScriptCtx *ctx = g_ScriptCtx;
        Obj *obj = g_ScriptObjSlots[ctx->arg0];
        if (obj != NULL) {
            obj->groundState = ctx->arg1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA6: {
        ScriptCtx *ctx = g_ScriptCtx;
        common_StartAnimAtFrame(&g_Player, (s16)ctx->arg0, (s16)ctx->arg1);
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA7: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_MushroomEffect;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA8: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_PlayerUsedItemId;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xA9: {
        /* Use direct health symbols to avoid caching the player field address. */
        u8 max = g_GameState.healthMax;
        ScriptCtx *ctx = g_ScriptCtx;
        s16 v = g_PlayerHealth;
        s32 add = ctx->arg0;
        if (v < max) {
            g_PlayerHealth = v + add;
            if (g_PlayerHealth > max) {
                g_PlayerHealth = max;
            }
            g_PlayerPrevHealth = g_PlayerHealth;
            g_GameState.hudHealth = g_PlayerHealth;
            ctx->arg0 = 0;
        } else {
            ctx->arg0 = 1;
        }
        ctx->pc++;
        result = 1;
        break;
    }
    case 0xAA: {
        ScriptCtx *ctx = g_ScriptCtx;
        ctx->arg0 = g_GameState.adventurePoints;
        ctx->pc++;
        result = 1;
        break;
    }
    case 0x97:
        if (g_GameplayActive) {
            ScriptOp_SetPlayerStateOrLock();
            result = 1;
        } else {
            result = 0;
        }
        break;
    }
    return result;
}

extern u8 g_LzBitIndex;
extern u16 g_LzFlags;
void *bcopy(void *src, void *dst, s32 count);

/* Decode literal bytes and distance/count pairs, low flag bit first. */
void Lz_Decompress(void *src, void *dst) {
    u8 *out = dst;
    u8 *p = src;
    u8 distance, count;
    s32 reload;

    p += 4;
    /* Both bytes 1 and 3 contribute to bits 8 through 15. */
    sp_ProjXY = ((p[1] << 8) | p[0]) | ((p[3] << 8) | (p[2] << 16));
    p += 4;
    g_LzFlags = (p[1] << 8) | p[0];
    p += 2;
    g_LzBitIndex = 0;
    sp_ProjZ = 0;
    do {
        if ((g_LzFlags >> g_LzBitIndex) & 1) {
            distance = *p++;
            count = *p++;
            bcopy(out - distance, out, count);
            out += count;
            sp_ProjZ += count;
        } else {
            *out++ = *p++;
            sp_ProjZ++;
        }
        if (++g_LzBitIndex < 16U) {
            reload = 0;
        } else {
            /* Keep the reload branch by materializing its result in v0. */
            register s32 complete asm("v0") = 1;
            reload = complete;
        }
        if (reload) {
            g_LzFlags = (p[1] << 8) | p[0];
            p += 2;
            g_LzBitIndex = 0;
        }
    } while (sp_ProjXY > sp_ProjZ);
}

/* Clear buffer a1 (size a2), then Lz_Decompress(a0, a1). */
void Lz_DecompressClear(void *a0, void *a1, s32 a2) {
    bzero(a1, a2);
    Lz_Decompress(a0, a1);
}

/* Per-stage update: dispatch to the overlay routine for the current stage (g_Stage). */
void Stage_Update(void) {
    switch (g_GameState.stage) {
    case 5: info2_CharTaskA(); break;
    case 8: info2_CharTaskE(); break;
    case 11: info2_CharTaskF(); break;
    case 16: info2_CharTaskG(); break;
    case 17: info2_CharTaskH(); break;
    case 18: info2_CharTaskPadCycle(); break;
    case 19: info2_CharTaskI(); break;
    }
}

/* Run the 4 entries of g_PoolEC (0xEC bytes each) through handler table g_ThrownObjHandlers by type byte [2]. */
void PoolEC_Update(void) {
    u8 *p = (u8 *)&g_PoolEC;
    void (**tbl)(void *) = g_ThrownObjHandlers;
    sp_LoopIdx = 0;
    do {
        if (p[0] != 0) {
            tbl[p[2]](p);
        }
        p += 0xEC;
    } while (++sp_LoopIdx < 4);
}

extern u8 g_ItemPickupSfxIds[];
extern u8 g_MoveTableBounceA[];

#define F_U8(o, x) (*(u8 *)((o) + (x)))
#define F_S8(o, x) (*(s8 *)((o) + (x)))
#define F_U16(o, x) (*(u16 *)((o) + (x)))
#define F_S16(o, x) (*(s16 *)((o) + (x)))
#define F_S32(o, x) (*(s32 *)((o) + (x)))
#define F_PTR(o, x) (*(u8 **)((o) + (x)))

/* Probably a popping/launched object (e.g. a released item): on start play
   sound g_ItemPickupSfxIds[id] and effect 0x1F4, pick an animation by flag bit 1,
   then each frame turn it (Obj_MoveXByTable) and accelerate it vertically
   (0x82 up to 0x400). Always spins unk8C by +-0x18 by flag bit 0. */
void Item_SpinAndFall(u8 *o) {
    switch (F_U8(o, 6)) {
    case 0:
        Sound_PlayGetChannel(g_ItemPickupSfxIds[F_U8(o, 3)]);
        common_SpawnStageScoreDisplay(0x1F4, F_S16(o, 0x12), F_S16(o, 0x16), F_S16(o, 0x1A));
        F_U8(o, 0xA5) = 0;
        if (F_U8(o, 3) != 0xD) {
            F_U8(o, 0xB) = 1;
            F_U8(o, 0xF) = 4;
        }
        F_S16(o, 0x82) = -0x400;
        F_PTR(o, 0x28) = g_MoveTableBounceC;
        if (F_U16(o, 0x2E) & 2) {
            F_PTR(o, 0x28) = g_MoveTableBounceA;
        }
        F_U8(o, 6)++;
        break;
    case 1:
        if (F_U16(o, 0x2E) & 2) {
            Obj_MoveXByTable((Obj *)o, F_U16(o, 0x2E) & 1);
        } else {
            Obj_MoveXByTable((Obj *)o, 1 - F_U16(o, 0x2E));
        }
        F_S16(o, 0x82) += 0x40;
        if (F_S16(o, 0x82) > 0x400) {
            F_S16(o, 0x82) = 0x400;
        }
        F_S32(o, 0x14) += F_S16(o, 0x82) << 8;
        break;
    }
    if (F_U16(o, 0x2E) & 1) {
        F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 0x18);
    } else {
        F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 0x18);
    }
}

extern u8 g_MoveTableBounceK[];
extern u32 *g_X00EffectAnim;
extern u32 *g_X04EffectAnim;

typedef struct {
    u8 bounds[4];
    u8 page;
    u8 variant;
    s16 bank;
    u8 **animations;
} DropDescriptor;

extern DropDescriptor g_DropDescs[];
extern u8 *g_X10EffectVariantAnims[];
extern u8 g_MoveTableBounceL[];
void x00_UploadTexture(s32, s32);
void PoolEC_Free(u8 *);

/* Set up a dropped item, update its motion and release it after animation. */
void Item_DropUpdate(u8 *o) {
    u8 state = F_U8(o, 4);

    switch (state) {
    case 0: {
        u8 kind = F_U8(o, 3);

        F_U8(o, 4) = state + 1;
        F_S16(o, 0x6C) = g_DropDescs[F_U8(o, 3)].bounds[0];
        F_S16(o, 0x6E) = g_DropDescs[F_U8(o, 3)].bounds[1];
        F_S16(o, 0x70) = g_DropDescs[F_U8(o, 3)].bounds[2];
        F_S16(o, 0x72) = g_DropDescs[F_U8(o, 3)].bounds[3];
        F_S16(o, 0x1E) = g_DropDescs[F_U8(o, 3)].page;
        F_S32(o, 0x3C) = sp_TexSlots[g_DropDescs[F_U8(o, 3)].bank];
        F_S16(o, 0xA6) = g_DropDescs[F_U8(o, 3)].variant;
        F_PTR(o, 0x24) = g_DropDescs[kind].animations[F_S16(o, 0xA6)];
        switch (F_U8(o, 3)) {
        case 1:
            x00_UploadTexture(14, 0);
            F_U8(o, 0xD) = 1;
            F_S16(o, 8) = GetClut(224, 496);
            F_S16(o, 0x1E) = GetTPage(0, 0, 448, 0);
            break;
        case 4:
            if (F_U8(o, 0xD)) {
                F_S16(o, 8) = GetClut(288, 493);
            }
            break;
        case 9:
            F_U8(o, 0xD) = 1;
            F_S16(o, 8) = GetClut(224, 496);
            break;
        case 13:
            F_PTR(o, 0x24) = g_X10EffectVariantAnims[F_U8(o, 0xC)];
            Anim_ReloadCountdown((Obj *)o);
            break;
        }
        F_S16(o, 0x98) = 3;
        F_PTR(o, 0x28) = g_MoveTableBounceL;
        F_U8(o, 0xA5) = 1;
        F_U8(o, 0xA) = 2;
        F_S32(o, 0x8C) = 0;
        Anim_ReloadCountdown((Obj *)o);
        break;
    }
    case 1:
        if (F_U8(o, 3) == 3) {
            if (F_U16(o, 0x2E) & 1) {
                F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 32);
            } else {
                F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 32);
            }
        } else if (F_U16(o, 0x2E) & 1) {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 20);
        } else {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 20);
        }
        if (F_U16(o, 0x2E) & 2) {
            F_S32(o, 0x14) += 0x50000;
        } else {
            Obj_MoveXByFacingTable((Obj *)o);
        }
        if (Coll_ProbeSideB(o, F_S16(F_PTR(o, 0x40), 2), F_S16(o, 0x16))) {
            F_U8(o, 0) = 2;
            F_U8(o, 0xA5) = 0;
            F_S32(o, 0x8C) = (u8)(-sp_GroundSlope * 4);
            F_U8(o, 4) = 2;
            F_U8(o, 5) = 0;
            F_U8(o, 6) = 0;
        }
        if (!Obj_DispatchIfVisible(o)) {
            F_U8(o, 4) = 3;
        }
        break;
    case 2:
        Item_SpinAndFall(o);
        if (!Obj_DispatchIfVisible(o)) {
            F_U8(o, 4) = 3;
        }
        break;
    case 3:
        PoolEC_Free(o);
        break;
    }
}

/* Spin and accelerate a dropped object until it hits the ground. */
void Item_Bounce(u8 *o) {
    s32 velocity;

    switch (F_U8(o, 5)) {
    case 0:
        if (F_U16(o, 0x2E) & 2) {
            F_S16(o, 0x7E) = 0x200;
        } else {
            F_S16(o, 0x7E) = -0x200;
        }
        F_PTR(o, 0x28) = g_MoveTableBounceK;
        F_U8(o, 5)++;
        if (g_GameState.stage == 0) {
            F_PTR(o, 0x24) = (u8 *)g_X00EffectAnim;
        } else {
            F_PTR(o, 0x24) = (u8 *)g_X04EffectAnim;
        }
        Anim_ReloadCountdown((Obj *)o);
        /* fall through */
    case 1:
        if (F_U16(o, 0x2E) & 1) {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 20);
        } else {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 20);
        }
        if (!(F_U16(o, 0x2E) & 2)) {
            Obj_MoveXByFacingTable((Obj *)o);
        }
        F_S32(o, 0x14) += F_S16(o, 0x7E) * 256;
        velocity = F_S16(o, 0x7E) + ((F_U16(o, 0x2E) & 2) ? 0x50 : 0x20);
        F_S16(o, 0x7E) = velocity;
        if ((s16)velocity > 0) {
            F_U8(o, 5)++;
        }
        break;
    case 2:
        if (F_U16(o, 0x2E) & 1) {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) - 20);
        } else {
            F_S32(o, 0x8C) = (u8)(F_S32(o, 0x8C) + 20);
        }
        if (!(F_U16(o, 0x2E) & 2)) {
            Obj_MoveXByFacingTable((Obj *)o);
        }
        F_S32(o, 0x14) += F_S16(o, 0x7E) * 256;
        F_S16(o, 0x7E) += 0x20;
        if (Coll_ProbeSideB(o, F_S16(F_PTR(o, 0x40), 2), (s16)(F_S16(o, 0x16) + 20))) {
            F_U8(o, 4) = 2;
            F_U8(o, 5) = 0;
        }
        break;
    }
}

extern u8 g_VisitedStageMask;
extern void x04_SetProgressBit(u8);
extern void common_SpawnSixOffsetEffects(u8 *, s32, s32, s32);


typedef struct {
    s32 x, y, z;
} ContainerPosition;

/* Update the container and release its contents when it opens. */
void Container_UpdateAndOpen(u8 *obj) {
    switch (F_U8(obj, 4)) {
    case 0: {
        s16 width = 10;

        F_U8(obj, 0) = 2;
        F_U8(obj, 0xA) = 2;
        F_U8(obj, 0xA5) = 1;
        F_U8(obj, 0xD) = 0;
        F_S32(obj, 0x8C) = 0;
        F_S16(obj, 0x6C) = width;
        F_S16(obj, 0x6E) = 0x14;
        F_S16(obj, 0x70) = 0x10;
        F_S16(obj, 0x72) = 0x20;
        F_U8(obj, 4)++;
        F_S32(obj, 0x3C) = sp_StageSpriteModels[0];
        if (g_Stage == 0) {
            F_S16(obj, 0x1E) = width;
            F_PTR(obj, 0x24) = (u8 *)g_X00EffectAnim;
        } else {
            F_S16(obj, 0x1E) = 8;
            F_PTR(obj, 0x24) = (u8 *)g_X04EffectAnim;
        }
        Anim_ReloadCountdown((Obj *)obj);
#ifndef VERSION_JP
        Obj_DispatchIfVisible(obj);
#endif
        break;
    }
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Item_Bounce(obj);
        }
        break;
    case 2:
        if (Obj_DispatchIfVisible(obj)) {
            s32 sound;

            if (g_Stage == 4) {
                g_FlowerGardenCount++;
                x04_SetProgressBit(F_U8(obj, 3));
                sound = g_Area < 4 ? 0xF7 : 0xF9;
            } else {
                sound = 0x34;
            }
            Sound_PlayGetChannel(sound);
            common_SpawnSixOffsetEffects(obj, F_S16(obj, 0x12), F_S16(obj, 0x16), F_S16(obj, 0x1A));
            if (g_Stage == 0) {
                u8 *child;

                g_VisitedStageMask |= 1U << F_U8(obj, 3);
                child = Actor_AllocEnemy();
                if (child != NULL) {
                    F_U8(child, 0) = 1;
                    F_U8(child, 2) = 3;
                    F_U8(child, 3) = F_U8(obj, 3);
                    F_U8(child, 0xC) = F_U8(obj, 0xC);
                    *(ContainerPosition *)(child + 0x10) = *(ContainerPosition *)(obj + 0x10);
                    F_U8(child, 0x6B) = F_U8(obj, 0x6B);
                    F_U8(child, 0x1D) = F_U8(obj, 0x1D);
                    F_S16(child, 0x7A) = 0;
                    F_U8(child, 4) = 0;
                    F_U8(child, 5) = 0;
                    F_U8(child, 6) = 0;
                }
            }
            F_U8(obj, 4) = 3;
        }
        break;
    case 3:
        PoolEC_Free(obj);
        break;
    }
}
