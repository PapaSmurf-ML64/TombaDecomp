#include "common.h"

typedef struct {
    s16 command;
    s16 argument;
} X04Command;

extern Pair16 g_MoveTableBounceA[];
extern X04Command *x04_motionCommands[];
extern void *x04_actorAnimC, *x04_actorAnimD, *x04_actorAnimE, *x04_actorAnimF;
extern u8 g_X04MovementFlag;
extern volatile u32 sp_CommonSpriteModel;

/* Select an event script from progress and execute one command per update. */
void x04_SelectEventScriptProgExecute(Obj *obj) {
    X04Command *cmd;
    s16 pos[6];

    switch (obj->state) {
    case 0:
        if (g_FlowerGardenCount >= 23) {
            if (g_EvBreakTheMagicEgg == 0xFF) {
                if (g_Inv1000YearOldKey) {
#ifdef VERSION_JP
                    obj->animSelect = 3;
#else
                    if (g_HudHealth >= g_MaxHealth) {
                        obj->animSelect = 3;
                    } else {
                        obj->animSelect = 5;
                    }
#endif
                } else {
                    obj->animSelect = 2;
                }
            } else {
                obj->animSelect = 4;
            }
        } else if (!g_EvBreakTheMagicEgg) {
            obj->animSelect = 0;
        } else {
            obj->animSelect = 1;
        }
        obj->active = 2;
        obj->workA = 0;
        obj->tpage = 2;
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x04_actorAnimC;
        Anim_ReloadCountdown(obj);
        obj->drawMode = 0;
        obj->depth = 0;
        obj->dirFlags = 0;
        obj->moveTable = g_MoveTableBounceA;
        obj->timer = 0;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        cmd = x04_motionCommands[obj->animSelect];
        cmd += obj->workA;
        switch (cmd->command) {
        case 0:
            break;
#ifdef VERSION_JP
        case 23:
#else
        case 24:
#endif
            obj->substate = 0;
            obj->state = 0;
            break;
        case 1:
            if (!obj->timer) {
                obj->timer = cmd->argument;
            } else if (!--obj->timer) {
                obj->workA++;
            }
            break;
        case 2:
            switch (obj->substate) {
            case 0:
                obj->anim = x04_actorAnimD;
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* fall through */
            case 1:
                if (obj->xRef->h.i < 224) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 288) {
                    obj->dirFlags = 1;
                }
                Obj_MoveXByTable(obj, obj->dirFlags);
                if (g_PlayerXRef[1] > 108) {
                    g_PlayerXRef[1] = 108;
                }
#ifdef VERSION_JP
                if (g_PlayerXRef[1] > 104 && (sp_PadPressed & sp_BtnCancel)) {
#else
                if (g_PlayerControlMode != 3 && g_PlayerXRef[1] > 104 && (sp_PadPressed & sp_BtnConfirm)) {
#endif
                    g_PlayerXRef[1] = 104;
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->substate) {
            case 0:
                obj->anim = x04_actorAnimD;
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* fall through */
            case 1:
                if (obj->xRef->h.i < 196) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 244) {
                    obj->dirFlags = 1;
                }
                Obj_MoveXByTable(obj, obj->dirFlags);
                if (g_PlayerXRef[1] > 148) {
                    g_PlayerXRef[1] = 148;
                }
#ifdef VERSION_JP
                if (g_PlayerXRef[1] > 144 && (sp_PadPressed & sp_BtnCancel)) {
#else
                if (g_PlayerControlMode != 3 && g_PlayerXRef[1] > 144 && (sp_PadPressed & sp_BtnConfirm)) {
#endif
                    g_PlayerXRef[1] = 144;
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 4:
            switch (obj->substate) {
            case 0:
                obj->anim = x04_actorAnimD;
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* fall through */
            case 1:
                if (obj->xRef->h.i < 196) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 244) {
                    obj->dirFlags = 1;
                }
                Obj_MoveXByTable(obj, obj->dirFlags);
#ifdef VERSION_JP
                if ((u16)(g_PlayerXRef[1] - obj->x.h.i + 32) < 64 &&
                    (sp_PadPressed & sp_BtnCancel)) {
#else
                if (g_PlayerControlMode != 3 && (u16)(g_PlayerXRef[1] - obj->x.h.i + 32) < 64 &&
                    (sp_PadPressed & sp_BtnConfirm)) {
#endif
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 5:
            obj->anim = x04_actorAnimE;
            if (g_Player.x.h.i < obj->x.h.i) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            Anim_ReloadCountdown(obj);
            obj->parent = Text_CreateAtPos(2, cmd->argument, 220, 156);
            obj->workA++;
            break;
        case 6:
            obj->anim = x04_actorAnimC;
            if (g_Player.x.h.i < obj->x.h.i) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            Anim_ReloadCountdown(obj);
            obj->parent = Text_CreateAtPos(2, cmd->argument, 220, 156);
            obj->workA++;
            break;
        case 7:
            if (obj->parent->state >= 2) {
                obj->anim = x04_actorAnimC;
                Anim_ReloadCountdown(obj);
                obj->parent->state++;
                obj->workA++;
            }
            break;
        case 8:
            Audio_StartUncachedEntry(cmd->argument, 0, 0);
            obj->workA++;
            break;
        case 9:
            Audio_InvalidateAndRestart(cmd->argument, 0);
            obj->workA++;
            break;
        case 10:
            switch (obj->substate) {
            case 0:
                if (g_EventFlags[cmd->argument] != 0xFF) {
                    Audio_InvalidateAndRestart(cmd->argument, 0);
                    obj->timer = 300;
                    obj->substate++;
                } else {
                    obj->workA++;
                }
                break;
            case 1:
                if (!--obj->timer) {
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 11:
            g_GameState.areaTransitionState = 3;
            obj->workA++;
            break;
        case 12:
            if (g_GameState.areaTransitionState == 1) {
                obj->workA++;
            }
            break;
        case 13:
            g_GameState.areaTransitionState = 4;
            obj->workA++;
            break;
        case 14:
            if (!g_GameState.areaTransitionState) {
                obj->workA++;
            }
            break;
        case 15:
            sp_MainState = 1;
            sp_MovieId = 3;
            sp_FadeLevel = 2;
            Seq_PrepareStage(0);
            Thread_Open(1, Movie_Thread);
            obj->workA++;
            break;
        case 16:
            Seq_StartStageDefault();
            obj->workA++;
            break;
        case 17:
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 1;
            obj->workA++;
            break;
        case 18:
            g_Player.moveSpeed = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_GameState.inputLocked = 0;
            obj->workA++;
            break;
        case 19:
            if (g_PlayerXRef[1] > 104) {
                g_PlayerXRef[1] = 104;
            }
            obj->workA++;
            break;
        /* Scalar stores in commands 20 and 21 keep the facing change before
           the animation load and the animation change before the flag. */
        case 20:
            switch (obj->substate) {
            case 0:
                *(u16 *)((u8 *)obj + 0x2E) = 0;
                obj->anim = x04_actorAnimD;
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceA;
                obj->substate++;
                /* fall through */
            case 1:
                Obj_MoveXByTable(obj, 0);
                if (obj->x.h.i > 260) {
                    *(void **)((u8 *)obj + 0x24) = x04_actorAnimC;
                    g_X04MovementFlag = 1;
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 60;
                    obj->workB = 0;
                    obj->substate++;
                }
                break;
            case 2:
                if (!--obj->timer2) {
                    pos[1] = obj->xRef->h.i;
                    pos[3] = obj->y.h.i;
                    pos[5] = obj->xRef2->h.i;
                    Stage_DispatchItemOverlayB(obj, pos, 1);
                    obj->substate = 0;
                    obj->dirFlags = 1;
                    obj->workA++;
                }
                break;
            }
            break;
        case 21:
            switch (obj->substate) {
            case 0:
                *(u16 *)((u8 *)obj + 0x2E) = 1;
                obj->anim = x04_actorAnimD;
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceA;
                obj->workB = 1;
                obj->substate++;
                /* fall through */
            case 1:
                Obj_MoveXByTable(obj, 1);
                if (obj->x.h.i < 176) {
                    obj->anim = x04_actorAnimF;
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 60;
                    obj->workB = 2;
                    obj->substate++;
                }
                break;
            case 2:
                if (!--obj->timer2) {
                    obj->substate = 0;
                    obj->dirFlags = 1;
                    obj->workA++;
                }
                break;
            }
            break;
        case 22:
            Inventory_Add(0x24, 1, 1);
            obj->workA++;
            break;
#ifndef VERSION_JP
        case 23:
            g_HudHealth = g_PlayerPrevHealth = g_PlayerHealth = g_MaxHealth;
            Sound_PlayGetChannel(10);
            obj->workA++;
            break;
#endif
#ifdef VERSION_JP
        case 24:
#else
        case 25:
#endif
            obj->workA++;
            obj->substate = 0;
            obj->workC = obj->workA;
            break;
#ifdef VERSION_JP
        case 25:
#else
        case 26:
#endif
            obj->workA = obj->workC;
            break;
        }
        if (Obj_DispatchIfVisible(obj)) {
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

/* Initialize the sprite, update its animation, or release it. */
void x04_InitSpriteUpdateAnimRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        /* Keep the two setup stores before the scratchpad texture load. */
        ((volatile Obj *)obj)->tpage = 1;
        ((volatile Obj *)obj)->renderFlags = 0;
        *(u32 *)((u8 *)obj + 0x3C) = sp_CommonSpriteModel;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
