#include "common.h"

void x10_SelectInteractSubstatesContactBit(Obj *obj);

extern SBoxAttr x10_objBoxesC[];
extern u8 g_InvMinersHat;

#ifdef VERSION_JP
extern void Movie_SeekAndStartCd(s16);
extern void Seq_PrepareStage(s32);
extern void Movie_Thread(void);
extern void Thread_Open(s32, void *);
extern void Seq_StartStageDefault(void);

/* JP-only transition sequence handler for stage exit/fade and event 22. */
void x10_JpTransSeqHandlerStageJp(Obj *obj, s32 arg) {
    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            Movie_SeekAndStartCd((s16)arg);
            g_PlayerState = 5;
            g_PlayerSubstate = 98;
            g_InputLocked = 1;
            g_GameState.areaTransitionState = 3;
            obj->substate2++;
            break;
        case 1:
            if (g_GameState.areaTransitionState == 1) {
                *(u8 *)0x1F8001CC = 1;
                *(u8 *)0x1F8001CD = arg;
                *(s16 *)0x1F8001C6 = 2;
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
                g_PlayerMoveSpeed = 0;
                g_PlayerState = 1;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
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

/* This overlay stores its 16-bit continuation state across info3's unkC2 and padC3. */
#define X10_NEXT_STATE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

/* Run the event dialogue, timed movement and player release for variant 0x28. */
void x10_OverlayStores16BitContinuation(Obj *obj) {
    SPos pos;
    u8 progress;
    s32 available;
    s32 trigger;

    switch (obj->substate2) {
    case 0:
        g_PlayerState = 5;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        /* The byte-offset view keeps this store ahead of the event flags. */
        *(u16 *)((u8 *)obj + 0x2E) = obj->onFlaggedCell & 1;
        g_InputLocked = 1;
        g_EventLocked = 1;
        obj->substate2++;
        break;
    case 1:
        g_GameState.hudHidden = 1;
        obj->substate2 = 10;
        break;
    case 10:
        progress = g_EvFindCharles;
        if (progress == 0xFF) {
            break;
        }
        trigger = (g_ItemUseActive == 1 && g_ActiveItemId == 0x9F);
        available = 0;
        if (trigger) {
            /* Read g_EvFindCharles through the progress table so GCC reloads it. */
            available = g_EventFlags[0x4E] != 0xFF;
        }
        if (available) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 3, &pos);
            Inventory_Remove(0x9F, 1);
            g_ItemUseActive = 0;
            obj->substate2 = 90;
            X10_NEXT_STATE(obj) = 70;
        } else if (!progress) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 0, &pos);
            obj->substate2 = 90;
            X10_NEXT_STATE(obj) = 50;
        } else if (obj->onFlaggedCell && g_InvMinersHat) {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 2, &pos);
            obj->substate2 = 90;
            X10_NEXT_STATE(obj) = 122;
        } else {
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(4, 1, &pos);
            obj->substate2 = 90;
            X10_NEXT_STATE(obj) = 122;
        }
        break;
    case 50:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(4, 1, &pos);
        obj->substate2 = 90;
        X10_NEXT_STATE(obj) = 51;
        break;
    case 51:
        if (!g_EvFindCharles) {
            Audio_StartUncachedEntry(0x4E, 0, 0);
        }
        obj->substate2 = 120;
        X10_NEXT_STATE(obj) = 251;
        break;
    case 70:
        obj->dirFlags = 1;
        obj->velX2 = 0x600;
        obj->substate2 = 71;
        obj->hitFlag = 0;
        obj->timer = 200;
        obj->anim = x10_objBoxesC[obj->subtype].anims[1];
        Anim_Step(obj, 0);
        Audio_InvalidateAndRestart(0x4E, 0);
        break;
    case 71:
        obj->xRef2->w += obj->velX2 * 256;
        if (--obj->timer == 0) {
            obj->substate2 = 120;
            X10_NEXT_STATE(obj) = 250;
        }
        break;
    /* Distinct empty cases preserve the switch comparisons. */
    case 72:
        break;
    case 73:
        break;
    case 90:
        obj->anim = x10_objBoxesC[obj->subtype].anims[2];
        Anim_Step(obj, 0);
        obj->substate2 = 91;
        break;
    case 91:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x10_objBoxesC[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2 = X10_NEXT_STATE(obj);
        }
        break;
    case 110:
        obj->timer = 200;
        obj->substate2 = 111;
        break;
    case 111:
        if (--obj->timer == 0) {
            obj->substate2 = X10_NEXT_STATE(obj);
        }
        break;
    case 100:
        g_GameState.areaTransitionState = 4;
        obj->substate2 = X10_NEXT_STATE(obj);
        break;
    case 101:
        g_GameState.areaTransitionState = 3;
        obj->substate2 = X10_NEXT_STATE(obj);
        break;
    case 103:
        g_GameState.areaTransitionState = 3;
        obj->substate2 = 104;
        break;
    case 102:
        g_GameState.areaTransitionState = 4;
        obj->substate2 = 104;
        break;
    case 104:
        if (g_GameState.areaTransitionState != 3 && g_GameState.areaTransitionState != 4) {
            obj->substate2 = X10_NEXT_STATE(obj);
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
        g_InputLocked = 0;
        g_EventLocked = 0;
        g_GameState.hudHidden = 0;
        g_PlayerMoveSpeed = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        obj->onFlaggedCell = 0;
        switch (X10_NEXT_STATE(obj)) {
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
        obj->anim = NULL;
        break;
    case 250:
        obj->state = 2;
        break;
    }
}

#undef X10_NEXT_STATE


/* Initialize bounds and select the first animation frame. */
void x10_InitBoundsSelectFirstAnim(Obj *obj) {
    u8 flags, state, layer;

    obj->boxHalfW = x10_objBoxesC[obj->subtype].box[0];
    obj->boxW = x10_objBoxesC[obj->subtype].box[1];
    obj->boxHalfH = x10_objBoxesC[obj->subtype].box[2];
    obj->boxH = x10_objBoxesC[obj->subtype].box[3];
    obj->tpage = x10_objBoxesC[obj->subtype].tpage;
    obj->model = sp_TexSlots[x10_objBoxesC[obj->subtype].idx];
    Anim_ReloadCountdown(obj);
    obj->anim = x10_objBoxesC[obj->subtype].anims[0];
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

/* Run the variant 0x28 interaction and animate active objects. */
void x10_RunVariant28InteractAnim(Obj *obj) {
    switch (obj->state) {
    case 0:
        x10_InitBoundsSelectFirstAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->variant == 0x28) {
            switch (obj->substate) {
            case 0:
                if (!obj->onFlaggedCell) {
                    s32 trigger = g_ItemUseActive == 1 && g_ActiveItemId == 0x9F;

                    if (!trigger) {
                        break;
                    }
                }
                obj->substate++;
                break;
            case 1:
                x10_OverlayStores16BitContinuation(obj);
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

extern SAnimSet x10_animSets[];

/* Select the animation and its starting frame for the object subtype. */
void x10_SelectAnimStartingFrameObj(Obj *obj, s16 anim, s16 frame) {
    obj->anim = x10_animSets[obj->subtype].anims[anim];
    Anim_Step(obj, frame);
}

extern u8 g_InvMathBead1[];
extern u8 g_EvSourceOfEvilMagic, g_EvFiveGoldenItems;
extern u8 g_InvGoldMedal, g_InvGoldenLeafButterfly, g_InvGoldenFruit, g_InvGoldFlower, g_InvGoldCandy;

/* Select the interaction substates from the contact bit and progress flags. */
void x10_SelectInteractSubstatesContactBit(Obj *obj) {
    s16 i;
    s16 count;
    s8 complete;
    s32 state;

    if (obj->onFlaggedCell) {
        obj->dirFlags = obj->onFlaggedCell & 1;
        complete = 1;
        for (i = 0; i < 10; i++) {
            if (!g_InvMathBead1[i]) {
                complete = 0;
            }
        }
        if (g_EvTenMathBeads && complete) {
            state = 2;
            goto reset;
        } else if (g_EvTenMathBeads != 0xFF) {
            state = 1;
            goto reset;
        } else if (g_EvSourceOfEvilMagic && g_EvPowerUpForTools == 0xFF) {
            count = 0;
            if (g_InvGoldMedal) {
                count++;
            }
            if (g_InvGoldenLeafButterfly) {
                count++;
            }
            if (g_InvGoldenFruit) {
                count++;
            }
            if (g_InvGoldFlower) {
                count++;
            }
            if (g_InvGoldCandy) {
                count++;
            }
            if (count == 5) {
                obj->substate = 3;
                obj->substate2 = 5;
            } else {
                switch (g_EvFiveGoldenItems) {
                case 0:
                    state = 3;
                    goto reset;
                case 0xFF:
                    obj->substate = 3;
                    obj->substate2 = 11;
                    break;
                default:
                    obj->substate = 3;
                    obj->substate2 = 4;
                    break;
                }
            }
        } else {
            obj->substate = 2;
            obj->substate2 = 8;
        }
        goto done;
    reset:
        obj->substate = state;
        obj->substate2 = 0;
    done:
        obj->onFlaggedCell = 0;
    }
}
