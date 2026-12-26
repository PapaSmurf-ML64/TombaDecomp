#include "common.h"

typedef struct {
    s16 command;
    s16 value;
} X00Command;

extern X00Command *x00_bossCommands[];
extern void *x00_bossAnimA, *x00_bossAnimB, *x00_bossAnimE, *x00_bossAnimC;
extern void *x00_bossAnimF, *x00_bossAnimD, *x00_bossAnimG;
extern u8 g_MoveTableBounceA[], g_EvInsideKokkaEggs, g_PlayerHitFlag;
#ifdef VERSION_JP
extern u16 sp_BtnCancel;
#endif

void Obj_MoveYByTable(Obj *, u16);
void x00_TurnTowardCamSteeringBack(Obj *obj);

/* Run the area interaction script, including dialogue and health recovery. */
void x00_InteractionScript(Obj *obj) {
    u8 state = obj->state;
    X00Command *cmd;
    SPos pos;
    Obj *child;

    /* Volatile index reads keep the command advance after the state changes. */
    switch (state) {
    case 0:
        if (g_EvWiseMan100 != 255) {
            g_InputLocked = 1;
            switch (g_InventoryCounts[0]) {
            case 0:
                obj->animSelect = 0;
                break;
            case 1:
            case 2:
            case 3:
                obj->animSelect = 1;
                break;
            case 4:
                obj->animSelect = 2;
                break;
            }
        } else if (g_EvInsideKokkaEggs != 255) {
            g_InputLocked = 1;
            switch (g_InventoryCounts[0]) {
            case 0:
                obj->animSelect = 3;
                break;
            case 1:
            case 2:
            case 3:
                obj->animSelect = 4;
                break;
            case 4:
                obj->animSelect = 5;
                break;
            }
#ifndef VERSION_JP
        } else if (g_GameState.hudHealth < g_GameState.healthMax) {
            obj->animSelect = 7;
#endif
        } else {
            obj->animSelect = 6;
        }
        obj->active = 2;
        obj->workA = 0;
        obj->tpage = 1;
        obj->renderFlags = 1;
        obj->clut = GetClut(192, 480);
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x00_bossAnimA;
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
        cmd = x00_bossCommands[obj->animSelect];
        cmd += obj->workA;
        switch (cmd->command) {
        case 0:
            break;
        case 1:
            if (!obj->timer) {
                obj->timer = cmd->value;
            } else if (--obj->timer == 0) {
                obj->workA++;
            }
            break;
        case 2:
            switch (obj->substate) {
            case 0:
                obj->anim = x00_bossAnimF;
                Anim_ReloadCountdown(obj);
                obj->xRef->w = 136 << 16;
                obj->y.w = -0x3C0000;
                obj->substate++;
                break;
            case 1:
#ifdef VERSION_JP
                if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 32) < 64 &&
                    (sp_PadPressed & sp_BtnCancel) && g_PlayerHitFlag && g_PlayerState == 1) {
                    if (g_PlayerXRef[1] - obj->xRef->h.i > 0) {
                        obj->dirFlags = 0;
                    } else {
                        obj->dirFlags = 1;
                    }
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    obj->anim = x00_bossAnimD;
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 60;
                    obj->substate++;
                }
#else
                if (g_PlayerControlMode != 3 && (u16)(g_PlayerXRef[1] - obj->xRef->h.i + 32) < 64 &&
                    (sp_PadPressed & sp_BtnConfirm) && g_PlayerHitFlag && g_PlayerState == 1) {
                    if (g_PlayerXRef[1] - obj->xRef->h.i > 0) {
                        obj->dirFlags = 0;
                    } else {
                        obj->dirFlags = 1;
                    }
                    g_PlayerState = 5;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    obj->anim = x00_bossAnimD;
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 60;
                    obj->substate++;
                }
#endif
                break;
            case 2:
                if (--obj->timer2 == 0) {
                    obj->workA++;
                }
                break;
            }
            break;
        case 3:
#ifdef VERSION_JP
            if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 32) < 64 &&
                (sp_PadPressed & sp_BtnCancel) && g_PlayerHitFlag && g_PlayerState == 1) {
                if (g_PlayerXRef[1] - obj->xRef->h.i > 0) {
                    obj->dirFlags = 0;
                } else {
                    obj->dirFlags = 1;
                }
                g_PlayerControlMode = 0;
                g_InputLocked = 1;
                obj->workA = *(volatile u16 *)&obj->workA + 1;
            }
#else
            if (g_PlayerControlMode != 3 && (u16)(g_PlayerXRef[1] - obj->xRef->h.i + 32) < 64 &&
                (sp_PadPressed & sp_BtnConfirm) && g_PlayerHitFlag && g_PlayerState == 1) {
                if (g_PlayerXRef[1] - obj->xRef->h.i > 0) {
                    obj->dirFlags = 0;
                } else {
                    obj->dirFlags = 1;
                }
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_PlayerControlMode = 0;
                g_InputLocked = 1;
                obj->workA = *(volatile u16 *)&obj->workA + 1;
            }
#endif
            break;
        case 4:
            switch (obj->substate) {
            case 0:
                obj->anim = x00_bossAnimB;
                Anim_ReloadCountdown(obj);
                obj->substate++;
                /* fall through */
            case 1:
                if (obj->xRef->h.i < 40) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 160) {
                    obj->dirFlags = 1;
                }
                Obj_MoveXByTable(obj, obj->dirFlags);
#ifdef VERSION_JP
                if (g_PlayerXRef[1] < 180) {
#else
                if (g_PlayerXRef[1] < 180 || g_PlayerState == 1) {
#endif
                    g_PlayerXRef[1] = 180;
                    g_PlayerState = 5;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    g_GameplayActive = 1;
                    /* Keep the event flag update together after setting player state. */
                    *(volatile u32 *)&g_AbilityFlags |= 16;
                    obj->substate = 0;
                    obj->workA = *(volatile u16 *)&obj->workA + 1;
                }
                break;
            }
            break;
        case 5:
            switch (obj->substate) {
            case 0:
                if (!obj->dirFlags) {
                    obj->substate = 2;
                } else {
                    obj->anim = x00_bossAnimG;
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 21;
                    obj->substate++;
                }
                break;
            case 1:
                if (--obj->timer2 == 0) {
                    obj->dirFlags = 0;
                    obj->substate++;
                }
                break;
            case 2:
                Obj_MoveXByTable(obj, obj->dirFlags);
                if (obj->xRef->h.i > 120) {
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 6:
            obj->anim = x00_bossAnimE;
            Anim_ReloadCountdown(obj);
            /* fall through */
        case 7:
            obj->parent = Text_CreateAtPos(1, cmd->value, 120, 156);
            obj->workA++;
            break;
        case 8:
            if (obj->parent->state >= 2) {
                obj->anim = x00_bossAnimA;
                Anim_ReloadCountdown(obj);
                obj->parent->state++;
                obj->workA++;
            }
            break;
        case 9:
            Audio_StartUncachedEntry(cmd->value, 0, 0);
            obj->workA++;
            break;
        case 10:
            Audio_InvalidateAndRestart(cmd->value, 0);
            obj->workA++;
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
            if (g_GameState.areaTransitionState == 0) {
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
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            /* Read the position pointer after resetting the player substates. */
            g_PlayerDirFlags = g_PlayerXRef[1] > (*(Fix32 *volatile *)&obj->xRef)->h.i;
            g_InputLocked = 1;
            obj->workA = *(volatile u16 *)&obj->workA + 1;
            break;
        case 18:
            g_PlayerMoveSpeed = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 0;
            obj->workA = *(volatile u16 *)&obj->workA + 1;
            break;
        case 19:
            g_PlayerState = 5;
            g_PlayerSubstate = 3;
            g_PlayerSubstate2 = 0;
            obj->workA = *(volatile u16 *)&obj->workA + 1;
            break;
        case 20:
            g_NextArea = 2;
            g_NextEntry = 1;
            g_NextStage = 0;
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
            obj->workA = *(volatile u16 *)&obj->workA + 1;
            break;
        case 21:
            child = obj->child;
            child->substate = 1;
            child->substate2 = 0;
            obj->workA++;
            break;
        case 22:
            child = obj->child;
            child->substate = 6;
            child->substate2 = 0;
            obj->workA++;
            break;
        case 23:
            switch (obj->substate) {
            case 0:
                /* Set facing before fetching the animation. */
                *(volatile u16 *)&obj->dirFlags = 1;
                obj->anim = x00_bossAnimB;
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceA;
                obj->substate++;
                /* fall through */
            case 1:
                Obj_MoveYByTable(obj, 0);
                if (obj->y.h.i >= -51) {
                    obj->substate++;
                }
                break;
            case 2:
                Obj_MoveXByTable(obj, obj->dirFlags);
                if (obj->xRef->h.i < 110) {
                    obj->anim = x00_bossAnimC;
                    Anim_ReloadCountdown(obj);
                    g_GameState.pad3 = 1;
                    obj->timer2 = 60;
                    obj->substate++;
                }
                break;
            case 3:
                if (--obj->timer2 == 0) {
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 24:
            switch (obj->substate) {
            case 0:
                /* Set facing before fetching the animation. */
                *(volatile u16 *)&obj->dirFlags = 1;
                obj->anim = x00_bossAnimC;
                Anim_ReloadCountdown(obj);
                obj->timer2 = 60;
                obj->substate++;
                break;
            case 1:
                if (--obj->timer2 == 0) {
                    pos.x = obj->xRef->h.i;
                    pos.y = obj->y.h.i;
                    pos.z = obj->xRef2->h.i;
                    Stage_DispatchItemOverlayB(obj, (s16 *)&pos, 0);
                    obj->dirFlags = 1;
                    obj->substate++;
                }
                break;
            case 2:
                Obj_MoveXByTable(obj, 0);
                if ((u16)(g_PlayerX - obj->xRef->h.i) < 32) {
                    obj->substate++;
                }
                break;
            case 3:
                if (--obj->y.h.i < -56) {
                    obj->substate = 0;
                    obj->dirFlags = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 25:
            Inventory_Add(6, 1, 1);
            obj->workA++;
            break;
        case 26: {
#ifdef VERSION_JP
            g_PauseMenuMode[0] = 255;
            obj->workA++;
#else
            s32 health = g_GameState.healthMax;
            g_PlayerHealth = health;
            g_PlayerPrevHealth = health;
            g_GameState.hudHealth = health;
            Sound_PlayGetChannel(10);
            obj->workA++;
#endif
            break;
        }
        case 27:
            obj->workB = ++obj->workA;
            break;
        case 28:
            obj->workA = obj->workB;
            break;
        }
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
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

/* Turn toward the camera, steering back toward a fixed point outside the bounds. */
void x00_TurnTowardCamSteeringBack(Obj *obj) {
    SVec2 from, to;
    u32 delta;

    switch (obj->substate) {
    case 0:
        obj->rotX = 128;
        obj->rotY = 0;
        obj->rot = 0;
        obj->drawMode = 2;
        obj->velX = 128;
        obj->dirFlags = 1;
        obj->substate++;
        break;
    case 1:
        from.x = obj->xRef->h.i;
        from.y = obj->y.h.i;
        to.x = sp_CameraX;
        to.y = sp_CameraY;
        obj->rotY = Math_AngleBetween(from, to);
        obj->timer = 120;
        obj->substate++;
        break;
    case 2:
        delta = (obj->rotX - obj->rotY) & 255;
        if (delta) {
            if (delta < 128) {
                obj->rotX = (obj->rotX - 1) & 255;
            } else {
                obj->rotX = (obj->rotX + 1) & 255;
            }
        }
        if ((u8)(obj->rotX - 64) < 128) {
            obj->dirFlags = 0;
            obj->rot = (obj->rotX + 128) & 255;
        } else {
            obj->dirFlags = 1;
            obj->rot = obj->rotX;
        }
        obj->xRef->w += g_CosTable256[(u8)obj->rotX] * obj->velX >> 4;
        obj->y.w += g_SinTable[(u8)obj->rotX] * obj->velX >> 4;
        if (--obj->timer == -1) {
            obj->substate = 1;
        }
        if ((u16)obj->xRef->h.i < 333 || (u16)obj->xRef->h.i > 600) {
            obj->substate++;
        } else if (obj->y.h.i < -200 || obj->y.h.i > -85) {
            obj->substate++;
        }
        break;
    case 3:
        from.x = obj->xRef->h.i;
        from.y = obj->y.h.i;
        to.x = 492;
        to.y = -135;
        obj->rotY = Math_AngleBetween(from, to);
        obj->timer = 120;
        obj->substate--;
        break;
    }
}
