#include "common.h"

extern SBoxAttr x03_objBoxesB[];
extern u8 g_EvTheFamousDigger;

/* The continuation field spans unkC2 and padC3. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

/* Run trigger 41's dialogue and movement sequence and restore control. */
void x03_RunTrigger41sDialogMove(Obj *obj) {
    SPos pos;
    s32 progress;
    s32 ready;

    switch (obj->substate2) {
    case 0:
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
        progress = g_EvTheFamousDigger;
        if (progress != 0xFF) {
            ready = 0;
            if (g_Area == 5) {
                /* Read g_EvTheFamousDigger again through game state for this separate test. */
                ready = ((u8 *)&g_GameState)[0x48D] == 1;
            }
            if (ready) {
                pos = *(SPos *)&obj->x;
                obj->parent = Text_CreateDefault(2, 3, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 70;
                break;
            }
            if (!progress) {
                obj->substate2 = 30;
                break;
            }
        }
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(2, 3, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 122;
        break;
    case 30:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(2, 0, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 31;
        break;
    case 31:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(2, 1, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 50;
        break;
    case 50:
        Audio_StartUncachedEntry(33, 0, 0);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 51;
        break;
    case 51:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(2, 2, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 52;
        break;
    case 70:
        obj->dirFlags = 1;
        obj->velX2 = -160;
        obj->hitFlag = 0;
        obj->substate2 = 71;
        obj->anim = x03_objBoxesB[obj->subtype].anims[6];
        Anim_Step(obj, 0);
        break;
    case 71:
        obj->xRef->w += obj->velX2 * 256;
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags) == 2) {
            obj->substate2 = 72;
        }
        break;
    case 72:
        Audio_InvalidateAndRestart(33, 0);
        obj->anim = x03_objBoxesB[obj->subtype].anims[4];
        Anim_Step(obj, 0);
        /* fall through */
    case 52:
        obj->substate2 = 122;
        NEXT_PHASE(obj) = 251;
        break;
    case 90:
        obj->anim = x03_objBoxesB[obj->subtype].anims[1];
        Anim_Step(obj, 0);
        obj->substate2 = 91;
        break;
    case 91:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (g_EvTheFamousDigger != 0xFF) {
                obj->anim = x03_objBoxesB[obj->subtype].anims[5];
                Anim_Step(obj, 0);
            } else {
                obj->anim = x03_objBoxesB[obj->subtype].anims[4];
                Anim_Step(obj, 0);
            }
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
        obj->dirFlags = 1;
        obj->timer = 200;
        obj->substate2 = 121;
        break;
    case 121:
        if (--obj->timer == 0) {
            obj->substate2 = 122;
        }
        break;
    case 122:
        obj->dirFlags = 1;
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

#undef NEXT_PHASE


/* Initialize the object bounds and choose its animation from the progress flag. */
void x03_InitObjBoundsChooseAnim2(Obj *obj) {
    u8 flags, state, layer;

    obj->boxHalfW = x03_objBoxesB[obj->subtype].box[0];
    obj->boxW = x03_objBoxesB[obj->subtype].box[1];
    obj->boxHalfH = x03_objBoxesB[obj->subtype].box[2];
    obj->boxH = x03_objBoxesB[obj->subtype].box[3];
    obj->tpage = x03_objBoxesB[obj->subtype].tpage;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->model = sp_TexSlots[x03_objBoxesB[obj->subtype].idx];
    if (g_EvTheFamousDigger != 0xFF) {
        obj->anim = x03_objBoxesB[obj->subtype].anims[5];
        Anim_Step(obj, 0);
    } else {
        obj->anim = x03_objBoxesB[obj->subtype].anims[4];
        Anim_Step(obj, 0);
#ifdef VERSION_JP
        obj->xRef->h.i -= 32;
#else
        obj->xRef->h.i = 3149;
#endif
    }
    flags = obj->dispatchList;
    obj->dirFlags = 1;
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


/* Update the trigger at index 41 and advance active animations. */
void x03_UpdateTriggerIdx41Advance(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_InitObjBoundsChooseAnim2(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->variant == 41) {
            switch (obj->substate) {
            case 0:
                if (obj->onFlaggedCell) {
                    obj->substate++;
                }
                break;
            case 1:
                x03_RunTrigger41sDialogMove(obj);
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

extern u8 g_TearsFlowerState;

extern void *x03_actorAnimK;
extern void *x03_actorAnimL;

/* Use halfword offsets for the timers and velocities so their stores stay
 * ahead of the animation changes. The animation index spans unkAC and unkAD. */
/* Move the player with the falling actor and wait briefly after landing. */
void x03_UseHalfwordOffsetsTimersVel(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (g_EvilPigsDefeated & 2) {
            obj->substate = 4;
            obj->x.h.i = 2114;
            obj->y.h.i = -910;
            break;
        }
        obj->scriptControl = 0;
        obj->active = 1;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->scriptControl) {
            g_TearsFlowerState = 1;
            *(s16 *)((u8 *)obj + 0x20) = 1;
            obj->hitFlag = 0;
            *(s16 *)((u8 *)obj + 0x82) = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 12;
            obj->substate2++;
            obj->anim = x03_actorAnimL;
            Anim_ReloadCountdown(obj);
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 1;
            g_GameState.eventLock = 1;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->x.w += 0x14000;
        g_Player.x.w += 0x14000;
        obj->velY += 32;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        {
            s32 ground;
            {
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 16)) {
                    ground = 1;
                    goto groundChecked;
                }
                ground = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 16) != 0;
            }
        groundChecked:
            if (ground) {
                *(s16 *)((u8 *)obj + 0x20) = 10;
                obj->hitFlag = 0;
                *(s16 *)((u8 *)obj + 0xAC) = 11;
                obj->substate2++;
                obj->anim = x03_actorAnimK;
                Anim_ReloadCountdown(obj);
            }
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (--obj->timer == 0) {
            obj->substate++;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *x03_actorAnimA;
extern void *x03_actorAnimG;

/* Use halfword facing stores to keep the state and animation updates ordered. */
/* On contact, turn toward the player and wait for message 5 to finish. */
void x03_UseHalfwordFacingStoresState(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->substate2) {
    case 0:
        *(u16 *)((u8 *)obj + 0x2E) = 1;
        obj->onFlaggedCell = 0;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        obj->substate2++;
        obj->anim = x03_actorAnimG;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->onFlaggedCell) {
            g_Player.state = 5;
            g_GameState.inputLocked = 1;
            g_GameState.eventLock = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 5;
            obj->substate2++;
            *(u16 *)((u8 *)obj + 0x2E) = obj->onFlaggedCell & 1;
            obj->anim = x03_actorAnimA;
            Anim_ReloadCountdown(obj);
            g_TearsFlowerState = 2;
            obj->parent = Text_CreateDefault(6, 5, &pos);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifdef VERSION_JP
            g_Player.state = 1;
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate = 2;
            obj->substate2 = 0;
#else
            obj->substate = 2;
            obj->substate2 = 1;
            obj->onFlaggedCell = 1;
#endif
        }
        break;
    }
}

/* Advance on event state 3 or show message 6 and release the player. */
void x03_AdvanceOnEventState3(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->substate2) {
    case 0:
        obj->onFlaggedCell = 0;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        obj->substate2++;
        obj->anim = x03_actorAnimG;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        if (g_TearsFlowerState == 3) {
            obj->substate++;
            obj->substate2 = 0;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 1;
            g_GameState.eventLock = 1;
        } else if (obj->onFlaggedCell) {
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 1;
            g_GameState.eventLock = 1;
            /* Keep the message pointer store ahead of the animation change. */
            *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(6, 6, &pos);
            *(s16 *)((u8 *)obj + 0xAC) = 5;
            obj->substate2++;
            *(u16 *)((u8 *)obj + 0x2E) = obj->onFlaggedCell & 1;
            obj->anim = x03_actorAnimA;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->onFlaggedCell = 0;
            obj->substate2 = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            Audio_StartUncachedEntry(173, 0, 1);
        }
        break;
    }
}
