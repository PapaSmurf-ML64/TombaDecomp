#include "common.h"

extern SBoxAttr x03_objBoxesA[];
extern u8 g_EvMasterOfTheSkies;

/* The continuation phase occupies two bytes in this actor. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

#ifdef VERSION_JP
/* Run the JP area warp transition helper shared by x03 triggers. */
static void x03_jp_warp_80128ADC(Obj *obj, s32 a1) {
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

/* Move the player onto the actor and run the departure sequence. */
void x03_MovePlayerActorRunDeparture(Obj *obj) {
    /* Preserve the unused stack space in this event handler. */
#ifdef VERSION_JP
    u8 unused[16];
#else
    u8 unused[16];
#endif
    s16 *playerY;
    s32 targetY;

    Anim_Tick(obj);
    switch (obj->substate2) {
    case 0:
        g_Player.state = 5;
        g_Player.substate = 101;
        g_Player.substate2 = 0;
        g_Player.dirFlags = 0;
        g_Player.velY2 = -512;
        g_Player.groundState = 1;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        g_Player.xRef->h.i = obj->xRef->h.i;
        common_SetHudAnimAndLatch(&g_Player, 20, 0);
        obj->timer = 120;
#else
        if (g_EvMasterOfTheSkies != 0xFF) {
            common_SetHudAnimAndLatch(&g_Player, 20, 0);
            obj->timer = 120;
        } else {
            common_SetHudAnimAndLatch(&g_Player, 20, 0);
            obj->timer = 60;
        }
#endif
        obj->substate2 = 2;
        break;
    case 2:
        if (--obj->timer <= 0) {
#ifdef VERSION_JP
            common_SetHudAnimIfChanged(&g_Player, 21);
            obj->substate2++;
#else
            g_Player.velX = (obj->xRef->w - g_Player.xRef->w) >> 6;
            /* Keep the player offset on the subtrahend. */
            targetY = g_Player.y.w + 0x1600;
            g_Player.velY = (obj->y.w - targetY) >> 6;
            g_Player.velY2 = -0x480;
            obj->timer = 64;
            common_SetHudAnimIfChanged(&g_Player, 21);
            obj->substate2++;
#endif
        }
        break;
    case 3:
#ifdef VERSION_JP
        g_Player.y.w += g_Player.velY2 * 256;
        g_Player.velY2 += 16;
        if (g_Player.velY2 > 0) {
            g_Player.groundState = 2;
            g_Player.velY2 = 0;
            obj->substate2++;
        }
#else
        g_Player.xRef->w += g_Player.velX;
        g_Player.y.w += g_Player.velY;
        g_Player.y.w += g_Player.velY2 * 256;
        g_Player.velY2 += 32;
        if (--obj->timer <= 0) {
            common_SetHudAnimAndLatch(&g_Player, 13, 0);
            g_Player.xRef->h.i = obj->xRef->h.i;
            g_Player.y.h.i = obj->y.h.i - 16;
            g_Player.velY2 = 0;
            obj->substate2++;
        }
#endif
        break;
    case 4:
#ifdef VERSION_JP
        g_Player.y.w += g_Player.velY2 * 256;
        g_Player.velY2 += 16;
        if (g_Player.y.h.i > obj->y.h.i - 16) {
            g_Player.y.h.i = obj->y.h.i - 16;
            g_Player.state = 5;
            g_Player.substate = 101;
            g_Player.substate2 = 0;
            g_Player.dirFlags = 0;
            g_GameState.inputLocked = 1;
            g_GameState.eventLock = 1;
            g_Player.xRef->h.i = obj->xRef->h.i;
            g_Player.y.h.i = obj->y.h.i - 16;
            common_SetHudAnimAndLatch(&g_Player, 13, 0);
            obj->substate2 = 10;
        }
#else
        /* Reuse the same coordinate address across both alignment stores. */
        playerY = &g_Player.y.h.i;
        *playerY = obj->y.h.i - 16;
        g_Player.state = 5;
        g_Player.substate = 101;
        g_Player.substate2 = 0;
        g_Player.dirFlags = 0;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        g_Player.xRef->h.i = obj->xRef->h.i;
        *playerY = obj->y.h.i - 16;
        common_SetHudAnimAndLatch(&g_Player, 13, 0);
        obj->substate2 = 10;
#endif
        break;
    case 10:
        obj->substate2 = 70;
        break;
    case 50:
        Audio_StartUncachedEntry(35, 0, 0);
#ifndef VERSION_JP
        obj->timer = 200;
#endif
        obj->substate2 = 120;
        NEXT_PHASE(obj) = 254;
        break;
    case 70:
        obj->hitFlag = 0;
        if (g_EvMasterOfTheSkies != 0xFF) {
            obj->substate2 = 71;
            obj->anim = x03_objBoxesA[obj->subtype].anims[1];
            Anim_Step(obj, 0);
        } else {
            obj->anim = x03_objBoxesA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->timer = 60;
            obj->substate2 = 75;
        }
        break;
    case 71:
        obj->substate2++;
        break;
    case 72:
        obj->substate2++;
        break;
    case 73:
        obj->anim = x03_objBoxesA[obj->subtype].anims[0];
        Anim_Step(obj, 0);
        obj->timer = 100;
        obj->substate2++;
        break;
    case 74:
        if (--obj->timer == 0) {
            obj->anim = x03_objBoxesA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 75:
        if (--obj->timer == 0) {
            obj->anim = x03_objBoxesA[obj->subtype].anims[3];
            Anim_Step(obj, 0);
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 76:
        if (--obj->timer == 0) {
            obj->anim = x03_objBoxesA[obj->subtype].anims[3];
            Anim_Step(obj, 0);
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 77:
        if (--obj->timer == 0) {
            obj->anim = x03_objBoxesA[obj->subtype].anims[3];
            Anim_Step(obj, 0);
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 78:
        if (--obj->timer == 0) {
            obj->anim = x03_objBoxesA[obj->subtype].anims[4];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 79:
        obj->timer = 100;
        obj->substate2++;
        /* fall through */
    case 80:
        g_Player.xRef->h.i = obj->xRef->h.i;
        g_Player.y.h.i = obj->y.h.i - 16;
        if (--obj->timer == 0) {
            obj->velY2 = -512;
            obj->anim = x03_objBoxesA[obj->subtype].anims[5];
            Anim_Step(obj, 0);
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 81:
        g_Player.xRef->h.i = obj->xRef->h.i;
        g_Player.y.h.i = obj->y.h.i - 16;
        if (--obj->timer == 0) {
            obj->dirFlags = 0;
            obj->anim = x03_objBoxesA[obj->subtype].anims[5];
            Anim_Step(obj, 0);
            obj->timer = 60;
            obj->velX2 = -80;
            obj->substate2++;
            obj->velX2 = (obj->dirFlags & 1) ? -160 : 160;
        } else {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        break;
    case 82:
        g_Player.xRef->h.i = obj->xRef->h.i;
        g_Player.y.h.i = obj->y.h.i - 16;
        if (!obj->inView) {
            if (g_EvMasterOfTheSkies != 0xFF) {
                g_Player.inView = 0;
                Audio_InvalidateAndRestart(35, 0);
#ifdef VERSION_JP
                obj->substate2 = 120;
#else
                obj->timer = 360;
#endif
            } else {
                g_Player.inView = 0;
#ifdef VERSION_JP
                obj->substate2 = 120;
#else
                obj->timer = 8;
#endif
            }
#ifndef VERSION_JP
            obj->substate2 = 120;
#endif
            NEXT_PHASE(obj) = 254;
        } else {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        break;
    case 90:
        obj->anim = x03_objBoxesA[obj->subtype].anims[1];
        Anim_Step(obj, 0);
        obj->substate2 = 91;
        break;
    case 91:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x03_objBoxesA[obj->subtype].anims[1];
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
#ifdef VERSION_JP
        obj->timer = 200;
#endif
        obj->substate2 = 121;
        break;
    case 121:
        if (--obj->timer == 0) {
            obj->substate2 = 122;
        }
        break;
    case 122:
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        g_ItemUseActive = 0;
        g_Player.groundState = 0;
        g_Player.moveSpeed = 0;
        g_Player.state = 5;
        g_Player.substate = 101;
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

#undef NEXT_PHASE


/* Initialize the object bounds and choose its animation from the progress flag. */
void x03_InitObjBoundsChooseAnim(Obj *obj) {
    u8 flags, state, layer;

    obj->boxHalfW = x03_objBoxesA[obj->subtype].box[0];
    obj->boxW = x03_objBoxesA[obj->subtype].box[1];
    obj->boxHalfH = x03_objBoxesA[obj->subtype].box[2];
    obj->boxH = x03_objBoxesA[obj->subtype].box[3];
    obj->tpage = x03_objBoxesA[obj->subtype].tpage;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->model = sp_TexSlots[x03_objBoxesA[obj->subtype].idx];
    if (g_EvMasterOfTheSkies != 0xFF) {
        obj->anim = x03_objBoxesA[obj->subtype].anims[1];
    } else {
        obj->anim = x03_objBoxesA[obj->subtype].anims[2];
    }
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
    obj->depth = layer + 1;
}

extern u8 g_MasterSkiesFlag, g_X03AreaFlagE;

/* Start the progress event and prepare the transition to stage 10. */
void x03_StartProgEventPrepareTrans(Obj *obj) {
    u8 step;

    switch (obj->state) {
    case 0:
        x03_InitObjBoundsChooseAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->subtype != 0) break;
        switch (obj->substate) {
        case 0:
            if (!(g_MasterSkiesFlag && g_EvMasterOfTheSkies == 0xFF)) {
                s32 active = g_ItemUseActive == 1 && g_ActiveItemId == 0x42;
                if (!active) break;
            }
            {
                g_MasterSkiesFlag = 0;
                if (g_EvMasterOfTheSkies != 0xFF) Inventory_Remove(0x42, 5);
                obj->substate++;
                obj->substate2 = 0;
            }
            break;
        case 1:
            x03_MovePlayerActorRunDeparture(obj);
            break;
        }
        break;
    case 2:
#ifdef VERSION_JP
        x03_jp_warp_80128ADC(obj, 7);
#else
        step = obj->substate;
        switch (step) {
        case 0:
            obj->substate++;
            obj->substate2 = 0;
            Movie_SeekAndStartCd(7);
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                g_Player.state = 5;
                g_Player.substate = 98;
                g_InputLocked = 1;
                g_GameState.areaTransitionState = 3;
                obj->substate2++;
                break;
            case 1:
                if (g_GameState.areaTransitionState == 1) {
                    if (!g_X03AreaFlagE) {
                        sp_AreaExitRequest = 0;
                        g_X03AreaFlagE = 1;
                    } else {
                        sp_AreaExitRequest = 1;
                    }
                    sp_MainState = 1;
                    sp_MovieId = 7;
                    sp_FadeLevel = 2;
                    Seq_PrepareStage(0);
                    Thread_Open(1, Movie_Thread);
                    obj->substate++;
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        case 2:
            g_NextStage = 10;
            g_NextArea = 0;
            g_NextEntry = 0;
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
            break;
        }
#endif
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

#ifdef VERSION_JP
/* Unused duplicate of the JP area warp helper emitted at the end of this TU. */
void x03_UnusedDuplicateJpAreaWarp(Obj *obj, s32 a1) {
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
