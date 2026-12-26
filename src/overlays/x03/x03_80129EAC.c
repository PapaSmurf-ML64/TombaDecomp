#include "common.h"

extern SBoxAttr x03_objBoxesE[];
extern u8 g_EvWhatsAFunga, g_X03AreaFlagC;

/* The trigger stores a halfword continuation across unkC2 and padC3. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

/* Face the player, run the dialogue and jump sequence, then restore control. */
void x03_FacePlayerRunDialogJump(Obj *obj) {
    SPos pos;
    s32 progress;
    s32 ready;

    switch (obj->substate2) {
    case 0:
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = g_Player.xRef->h.i < obj->xRef->h.i;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
        g_GameState.hudHidden = 1;
        obj->substate2 = 10;
        break;
    case 10:
        progress = g_EvWhatsAFunga;
        if (progress != 0xFF) {
            ready = 0;
            if (g_X03AreaFlagC) {
                /* Read g_EvWhatsAFunga again through game state to preserve the separate flag check. */
                ready = ((u8 *)&g_GameState)[0x490] != 0xFF;
            }
            if (ready) {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(3, 1, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 70;
            } else if (!progress) {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(3, 0, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 50;
            } else {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(3, 2, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 122;
            }
        } else {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(3, 3, &pos);
            obj->substate2 = 90;
            NEXT_PHASE(obj) = 122;
        }
        break;
    case 50:
        Audio_StartUncachedEntry(36, 0, 0);
        obj->substate2 = 120;
        NEXT_PHASE(obj) = 251;
        break;
    case 51:
        break;
    case 70:
        obj->dirFlags ^= 1;
        obj->velX2 = (obj->dirFlags & 1) ? -160 : 160;
        obj->velY2 = -1536;
        obj->hitFlag = 0;
        obj->substate2 = 71;
        obj->anim = x03_objBoxesE[obj->subtype].anims[1];
        Anim_Step(obj, 0);
        break;
    case 71:
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
        if (obj->velY2 > 0) {
            obj->substate2 = 72;
        }
        break;
    case 72:
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i) || obj->velY2 > 1536) {
            obj->substate2 = 73;
        }
        break;
    case 73:
        Audio_InvalidateAndRestart(36, 0);
        obj->dirFlags ^= 1;
        obj->anim = x03_objBoxesE[obj->subtype].anims[4];
        Anim_Step(obj, 0);
        obj->substate2 = 120;
        NEXT_PHASE(obj) = 251;
        break;
    case 90:
        obj->anim = x03_objBoxesE[obj->subtype].anims[5];
        Anim_Step(obj, 0);
        obj->substate2 = 91;
        break;
    case 91:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x03_objBoxesE[obj->subtype].anims[4];
            Anim_Step(obj, 0);
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 110:
        obj->timer = 200;
        obj->substate2 = 111;
        break;
    case 111:
        if (--obj->timer == 0) {
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 100:
        g_GameState.areaTransitionState = 4;
        obj->substate2 = NEXT_PHASE(obj);
        break;
    case 101:
        g_GameState.areaTransitionState = 3;
        obj->substate2 = NEXT_PHASE(obj);
        break;
    case 102:
        g_GameState.areaTransitionState = 4;
        obj->substate2 = 104;
        break;
    case 103:
        g_GameState.areaTransitionState = 3;
        obj->substate2 = 104;
        break;
    case 104:
        if (g_GameState.areaTransitionState != 3 && g_GameState.areaTransitionState != 4) {
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 120:
        obj->timer = 200;
        obj->substate2 = 121;
        break;
    case 121:
        if (--obj->timer == 0) {
            obj->substate2 = 122;
        }
        break;
    case 122:
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.hudHidden = 0;
        g_Player.moveSpeed = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        switch (NEXT_PHASE(obj)) {
        case 240:
            obj->substate2 = 240;
            break;
        case 250:
            obj->substate2 = 250;
            break;
        case 252:
            obj->substate++;
            obj->substate2 = 0;
            break;
        case 253:
            obj->state = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        case 254:
            obj->state++;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        default:
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        break;
    case 240:
        obj->anim = 0;
        break;
    case 250:
        obj->state = 2;
        break;
    }
}


/* Initialize bounds and select the starting animation frame. */
void x03_InitBoundsSelectStartingAnim(Obj *obj) {
    u8 flags, state, layer;

    obj->boxHalfW = x03_objBoxesE[obj->subtype].box[0];
    obj->boxW = x03_objBoxesE[obj->subtype].box[1];
    obj->boxHalfH = x03_objBoxesE[obj->subtype].box[2];
    obj->boxH = x03_objBoxesE[obj->subtype].box[3];
    obj->tpage = x03_objBoxesE[obj->subtype].tpage;
    obj->model = sp_TexSlots[x03_objBoxesE[obj->subtype].idx];
    Anim_ReloadCountdown(obj);
    obj->anim = x03_objBoxesE[obj->subtype].anims[4];
    Anim_Step(obj, 0);
    flags = obj->dispatchList;
    obj->drawMode = 2;
    state = obj->state;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList = flags | 0x80;
    layer = g_PlayerDepth;
    obj->state = state + 1;
    obj->depth = layer + 1;
}

/* Start the interaction on contact or event 0x7D and animate the active sprite. */
void x03_StartInteractOnContactEvent(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_InitBoundsSelectStartingAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->variant == 40) {
            switch (obj->substate) {
            case 0:
                if (obj->onFlaggedCell) {
                    obj->substate++;
                } else {
                    s32 active = g_ItemUseActive == 1 && g_ActiveItemId == 0x7D;
                    if (!active) break;
                    g_ItemUseActive = 0;
                    if (!g_X03AreaFlagC) {
                        g_X03AreaFlagC = 1;
                    }
                    obj->substate++;
                }
                break;
            case 1:
                x03_FacePlayerRunDialogJump(obj);
                break;
            }
        }
        if (obj->anim && obj->active) {
            Anim_Tick(obj);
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

extern u8 g_EvPreciousTreasureChest;

/* Advance on contact or initialize the active substate when progress is complete. */
void x03_AdvanceOnContactInitSubstate(Obj *obj) {
    if (obj->onFlaggedCell) {
        obj->substate++;
    }
    if (g_EvPreciousTreasureChest == 0xFF && obj->substate == 0) {
#ifndef VERSION_JP
        obj->rotY = 1;
#endif
        obj->substate = 1;
        obj->substate2 = 0x46;
    }
}

/* Check both progress flags. */
s16 x03_CheckProgFlags(void) {
    if (g_Inv1000YearOldKey && g_EvPreciousTreasureChest != 0xFF) {
        return 1;
    }
    return 0;
}

extern SBoxAttr x03_objBoxesF[];

/* Handle interaction, dialogue, jumping and player release for trigger 40. */
void x03_HandleInteractDialogJumpingPlayer(Obj *obj) {
    SPos pos;
    s32 progress;
    s32 ready;

    Anim_Tick(obj);
    switch (obj->substate2) {
    case 0:
        if (g_EvPreciousTreasureChest == 0xFF) {
            obj->onFlaggedCell = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = obj->onFlaggedCell & 1;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
        g_GameState.hudHidden = 1;
        obj->substate2 = 10;
        break;
    case 10:
        progress = g_EvPreciousTreasureChest;
        if (progress != 0xFF) {
            ready = 0;
            if (g_Inv1000YearOldKey) {
                /* Read g_EvPreciousTreasureChest again through game state to preserve the separate flag check. */
                ready = ((u8 *)&g_GameState)[0x525] != 0xFF;
            }
            if (ready) {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(4, 1, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 70;
            } else if (!progress) {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(4, 0, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 50;
            } else {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(4, 0, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 122;
            }
        } else {
            obj->substate2 = 90;
            NEXT_PHASE(obj) = 122;
        }
        break;
    case 50:
        Audio_StartUncachedEntry(185, 0, 0);
        obj->substate2 = 120;
        break;
    case 51:
        break;
    case 70:
        obj->anim = x03_objBoxesF[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->velX2 = 256;
        obj->velY2 = -1024;
        obj->dirFlags = 0;
        obj->hitFlag = 0;
        obj->substate2 = 71;
        break;
    case 71:
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
        if (obj->velY2 > 0) {
            obj->substate2 = 72;
        }
        if (!obj->inView) {
            obj->substate2 = 73;
        }
        break;
    case 72:
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 64;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            obj->substate2 = 70;
        }
        if (!obj->inView) {
            obj->substate2 = 73;
        }
        break;
    case 73:
        Audio_InvalidateAndRestart(185, 0);
        obj->substate2 = 120;
        NEXT_PHASE(obj) = 250;
        break;
    case 90:
        obj->anim = x03_objBoxesF[obj->subtype].anims[1];
        Anim_Step(obj, 0);
        obj->substate2 = 91;
        break;
    case 91:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x03_objBoxesF[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 110:
        obj->timer = 200;
        obj->substate2 = 111;
        break;
    case 111:
        if (--obj->timer == 0) {
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 123:
        if (obj->timer <= 0) {
            obj->timer = 4;
        }
        obj->substate2 = 121;
        break;
    case 120:
        obj->timer = 200;
        obj->substate2 = 121;
        break;
    case 121:
        if (--obj->timer == 0) {
            obj->substate2 = 122;
        }
        break;
    case 122:
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.hudHidden = 0;
#ifdef VERSION_JP
        g_Player.moveSpeed = 0;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
#else
        if (!obj->rotY) {
            g_Player.moveSpeed = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
        }
#endif
        obj->onFlaggedCell = 0;
        if (NEXT_PHASE(obj) == 240) {
            obj->substate2 = 240;
        } else if (NEXT_PHASE(obj) == 250) {
            obj->substate2 = 250;
        } else {
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        break;
    case 240:
        obj->anim = 0;
        break;
    case 250:
        obj->state = 2;
        break;
    }
}

#undef NEXT_PHASE

/* Advance the trigger and run its active substate for index 40. */
void x03_AdvanceTriggerRunSubstateIdx(Obj *obj) {
    if (obj->variant == 40) {
        switch (obj->substate) {
        case 0:
            if (obj->onFlaggedCell) {
                obj->substate++;
            }
            if (g_EvPreciousTreasureChest == 0xFF && obj->substate == 0) {
#ifndef VERSION_JP
                obj->rotY = 1;
#endif
                obj->substate = 1;
                obj->substate2 = 0x46;
            }
            break;
        case 1:
            x03_HandleInteractDialogJumpingPlayer(obj);
            break;
        }
    }
}

/* Set the trigger bounds and animation, then retire completed triggers. */
void x03_SetTriggerBoundsAnimRetire(Obj *obj) {
    u8 flags, state, layer;

    obj->boxHalfW = x03_objBoxesF[obj->subtype].box[0];
    obj->boxW = x03_objBoxesF[obj->subtype].box[1];
    obj->boxHalfH = x03_objBoxesF[obj->subtype].box[2];
    obj->boxH = x03_objBoxesF[obj->subtype].box[3];
    obj->tpage = x03_objBoxesF[obj->subtype].tpage;
    obj->model = sp_TexSlots[x03_objBoxesF[obj->subtype].idx];
    obj->anim = x03_objBoxesF[obj->subtype].anims[0];
    Anim_ReloadCountdown(obj);
    flags = obj->dispatchList;
    obj->drawMode = 2;
    state = obj->state;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList = flags | 0x80;
    layer = g_PlayerDepth;
    obj->state = state + 1;
#ifndef VERSION_JP
    /* Keep this clear after the layer read and state update. */
    *(s32 *)((u8 *)obj + 0x88) = 0;
#endif
    obj->depth = layer + 1;
    if (g_EvPreciousTreasureChest == 0xFF) {
        obj->state = 3;
    }
}

/* Initialize the trigger, dispatch its active update and release it. */
void x03_InitTriggerDispatchUpdateRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_SetTriggerBoundsAnimRetire(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->variant == 40) {
            switch (obj->substate) {
            case 0:
                if (obj->onFlaggedCell) {
                    obj->substate++;
                }
                if (g_EvPreciousTreasureChest == 0xFF && obj->substate == 0) {
#ifndef VERSION_JP
                    obj->rotY = 1;
#endif
                    obj->substate = 1;
                    obj->substate2 = 0x46;
                }
                break;
            case 1:
                x03_HandleInteractDialogJumpingPlayer(obj);
                break;
            }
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

#ifdef VERSION_JP
/* Unused duplicate of the JP area warp helper emitted at the end of this TU. */
void x03_UnusedDuplicateJpAreaWarp2(Obj *obj, s32 a1) {
    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            Movie_SeekAndStartCd((s16)a1);
            g_Player.state = 5;
            g_Player.substate = 98;
            g_InputLocked = 1;
            g_GameState.areaTransitionState = 3;
            obj->substate2++;
            break;
        case 1:
            if (g_GameState.areaTransitionState == 1) {
                sp_MainState = 1;
                sp_MovieId = a1;
                sp_FadeLevel = 2;
                Seq_PrepareStage(0);
                Thread_Open(1, Movie_Thread);
                obj->substate = 10;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            g_GameState.areaTransitionState = 4;
            Seq_StartStageDefault();
            obj->substate2++;
            /* fall through */
        case 1:
            if (!g_GameState.areaTransitionState) {
                g_Player.moveSpeed = 0;
                g_Player.state = 1;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                g_InputLocked = 0;
                Audio_InvalidateAndRestart(22, 0);
                obj->substate = 0;
            }
            break;
        }
        /* fall through */
    case 10:
        g_NextStage = 10;
        g_NextArea = 0;
        g_NextEntry = 0;
        sp_CurThread->exitRequest = 7;
        sp_CurThread->step = 0;
        break;
    }
}
#endif
