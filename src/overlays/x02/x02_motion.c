#include "common.h"

extern void *x02_motionSubtypeAnims[];
extern u8 g_X02MotionPhase;

typedef struct {
    s16 command;
    s16 value;
} X02Command;

extern X02Command *x02_motionCommands[];
extern void *x02_motionAnimA, *x02_motionAnimsB[], *x02_motionAnimC, *x02_motionAnimD;
extern u8 g_MoveTableBounceA[], g_EvMillionYearOldWish;

/* Run the area command list for movement, dialogue, fades and health recovery. */
void x02_CommandList(Obj *obj) {
    u8 state = obj->state;
    X02Command *cmd;
    Obj *player;
    SPos pos;

    switch (state) {
    case 0:
        if (g_EvSevenFriends) {
            obj->state = 3;
            break;
        }
        if (!g_EvMillionYearOldWish) {
            obj->animSelect = 0;
#ifdef VERSION_JP
        } else {
            obj->animSelect = 1;
        }
#else
        } else if (g_GameState.hudHealth < g_GameState.healthMax) {
            obj->animSelect = 2;
        } else {
            obj->animSelect = 1;
        }
#endif
        obj->active = 2;
        obj->workA = 0;
        obj->tpage = 7;
        obj->renderFlags = 0;
        obj->model = sp_TexSlots[3];
        obj->anim = x02_motionAnimA;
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
        cmd = x02_motionCommands[obj->animSelect];
        cmd += obj->workA;
        player = &g_Player;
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
                obj->anim = x02_motionAnimsB[0];
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 1;
                g_InputLocked = 1;
                player->state = 5;
                player->substate = 100;
                player->substate2 = 0;
                player->dirFlags = 0;
                player->velX2 = 256;
                player->velY2 = 1024;
                common_SetHudAnimAndLatch(player, 1, 0);
                obj->substate++;
                /* fall through */
            case 1:
                if (obj->xRef->h.i < 200) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 240) {
                    obj->dirFlags = 1;
                }
                Obj_MoveXByTable(obj, obj->dirFlags);
                player->x.w += player->velX2 * 256;
                player->y.w += player->velX2 * 256;
                Coll_ProbeGroundThreePoints(player, 0, 0);
                if (obj->xRef->h.i - g_PlayerXRef[1] < 40) {
                    g_GameState.gameplayActive = 1;
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->substate) {
            case 0:
                obj->anim = x02_motionAnimsB[0];
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* fall through */
            case 1:
                if (obj->xRef->h.i < 200) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 240) {
                    obj->dirFlags = 1;
                }
                Obj_MoveXByTable(obj, obj->dirFlags);
#ifdef VERSION_JP
                if (obj->xRef->h.i - player->xRef->h.i < 40 &&
                    (sp_PadPressed & sp_BtnCancel)) {
#else
                if (g_PlayerControlMode != 3 && obj->xRef->h.i - player->xRef->h.i < 40 &&
                    (sp_PadPressed & sp_BtnConfirm)) {
#endif
                    obj->substate = 0;
                    obj->workA++;
                }
                break;
            }
            break;
        case 4:
            /* Both message cases store the animation before reading player X. */
            *(void *volatile *)&obj->anim = x02_motionAnimC;
            if (g_PlayerX < obj->x.h.i) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            goto message;
        case 5:
            *(void *volatile *)&obj->anim = x02_motionAnimA;
            if (g_PlayerX < obj->x.h.i) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
        message:
            Anim_ReloadCountdown(obj);
            obj->parent = Text_CreateAtPos(7, cmd->value, 220, 156);
            obj->workA++;
            break;
        case 6:
            if (obj->parent->state >= 2) {
                obj->anim = x02_motionAnimA;
                Anim_ReloadCountdown(obj);
                obj->parent->state++;
                obj->workA++;
            }
            break;
        case 7:
            Audio_StartUncachedEntry(cmd->value, 0, 0);
            obj->workA++;
            break;
        case 8:
            Audio_InvalidateAndRestart(cmd->value, 0);
            obj->workA++;
            break;
        case 9:
            g_GameState.areaTransitionState = 3;
            obj->workA++;
            break;
        case 10:
            if (g_GameState.areaTransitionState == 1) {
                obj->workA++;
            }
            break;
        case 11:
            g_GameState.areaTransitionState = 4;
            obj->workA++;
            break;
        case 12:
            if (g_GameState.areaTransitionState == 0) {
                obj->workA++;
            }
            break;
        case 13:
            sp_MainState = 1;
            sp_MovieId = 3;
            sp_FadeLevel = 2;
            Seq_PrepareStage(0);
            Thread_Open(1, Movie_Thread);
            obj->workA++;
            break;
        case 14:
            Seq_StartStageDefault();
            obj->workA++;
            break;
        case 15:
            /* Read the command index after changing control in cases 15 and 16. */
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            obj->workA = *(volatile u16 *)&obj->workA + 1;
            break;
        case 16:
            g_PlayerMoveSpeed = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 0;
            obj->workA = *(volatile u16 *)&obj->workA + 1;
            break;
        case 17:
            if (g_PlayerXRef[1] > 104) {
                g_PlayerXRef[1] = 104;
            }
            break;
        case 18:
            switch (obj->substate) {
            case 0:
                obj->dirFlags = 0;
                obj->anim = x02_motionAnimsB[0];
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceA;
                obj->substate++;
                /* fall through */
            case 1:
                Obj_MoveXByTable(obj, 0);
                if (obj->x.h.i > 260) {
                    obj->anim = x02_motionAnimA;
                    g_GameState.pad3 = 1;
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 60;
                    obj->workB = 0;
                    obj->substate++;
                }
                break;
            case 2:
                if (--obj->timer2 == 0) {
                    pos.x = obj->xRef->h.i;
                    pos.y = obj->y.h.i;
                    pos.z = obj->xRef2->h.i;
                    Stage_DispatchItemOverlayB(obj, (s16 *)&pos, 1);
                    obj->substate = 0;
                    obj->dirFlags = 1;
                    obj->workA++;
                }
                break;
            }
            break;
        case 19:
            switch (obj->substate) {
            case 0:
                obj->dirFlags = 1;
                obj->anim = x02_motionAnimsB[0];
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceA;
                obj->workB = 1;
                obj->substate++;
                /* fall through */
            case 1:
                Obj_MoveXByTable(obj, 1);
                if (obj->x.h.i < 176) {
                    obj->anim = x02_motionAnimD;
                    Anim_ReloadCountdown(obj);
                    obj->timer2 = 60;
                    obj->workB = 2;
                    obj->substate++;
                }
                break;
            case 2:
                if (--obj->timer2 == 0) {
                    obj->substate = 0;
                    obj->dirFlags = 1;
                    obj->workA++;
                }
                break;
            }
            break;
        case 20:
            Inventory_Add(0x2D, 1, 1);
            obj->workA++;
            break;
#ifdef VERSION_JP
        case 21:
            obj->workA++;
            /* Reload the updated index when saving the loop point. */
            obj->workC = *(volatile u16 *)&obj->workA;
            obj->substate = 0;
            break;
        case 22:
            obj->workA = obj->workC;
            break;
#else
        case 21: {
            s32 health = g_GameState.healthMax;
            g_PlayerHealth = health;
            g_PlayerPrevHealth = health;
            g_GameState.hudHealth = health;
            Sound_PlayGetChannel(10);
            obj->workA++;
            break;
        }
        case 22:
            obj->workA++;
            /* Reload the updated index when saving the loop point. */
            obj->workC = *(volatile u16 *)&obj->workA;
            obj->substate = 0;
            break;
        case 23:
            obj->workA = obj->workC;
            break;
#endif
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

/* Start the subtype animation, then wait for the event to advance the state. */
void x02_StartSubtypeAnimWaitEvent(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->anim = x02_motionSubtypeAnims[obj->subtype];
        Anim_ReloadCountdown(obj);
        obj->substate2++;
        break;
    case 1:
        if (g_X02MotionPhase == 2) {
            obj->substate = 2;
            obj->substate2 = 0;
        }
        break;
    }
}

extern Obj *g_LinkedStageObjs[];

/* Wait for the timer, then move vertically and signal the linked object. */
void x02_WaitTimerMoveSignalLinked(Obj *obj) {
    Obj *linked = g_LinkedStageObjs[obj->subtype];

    switch (obj->substate2) {
    case 0:
        if (--obj->timer <= 0) {
            obj->velY2 = 0;
            obj->substate2++;
        }
        break;
    case 1: {
        s16 velocity = obj->velY2;

        obj->y.w += velocity * 256;
        if ((obj->velY2 -= 0x10) == -0x80) {
            x02_SelectSubtypeAnimSetLayer(linked, 1, 0);
        }
        if (obj->velY2 < -0x600) {
            obj->velY2 = -0x600;
        }
        if (obj->inView == 0) {
            obj->state = 3;
        }
        break;
    }
    }
}

/* Advance the object through the event flags, animation, and vertical motion. */
void x02_AdvanceObjEventFlagsAnim(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_X02MotionPhase == 1) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            obj->anim = x02_motionSubtypeAnims[obj->subtype];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
            break;
        case 1:
            if (g_X02MotionPhase == 2) {
                obj->substate = 2;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 2:
        {
            Obj *linked = g_LinkedStageObjs[obj->subtype];

            switch (obj->substate2) {
            case 0:
                if (--obj->timer <= 0) {
                    obj->velY2 = 0;
                    obj->substate2++;
                }
                break;
            case 1: {
                s16 velocity = obj->velY2;

                obj->y.w += velocity * 256;
                if ((obj->velY2 -= 0x10) == -0x80) {
                    x02_SelectSubtypeAnimSetLayer(linked, 1, 0);
                }
                if (obj->velY2 < -0x600) {
                    obj->velY2 = -0x600;
                }
                if (obj->inView == 0) {
                    obj->state = 3;
                }
                break;
            }
            }
        }
        break;
    }
}

#ifndef VERSION_JP
/* In retail, x02_SetSubtypeSpecificDelayUpdate is a separate TU (exposed in JP by 4-byte .rodata alignment). */
extern void *x02_subtypeAnimsB[];

/* Set a subtype-specific delay and update motion until the object closes. */
void x02_SetSubtypeSpecificDelayUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (g_EvSevenFriends) {
            obj->state = 2;
            break;
        }
        obj->tpage = 7;
        obj->renderFlags = 0;
        obj->model = sp_TexSlots[2];
        obj->anim = x02_subtypeAnimsB[obj->subtype];
        Anim_ReloadCountdown(obj);
        if (obj->subtype >= 4) {
            obj->dirFlags = 1;
        }
        switch (obj->subtype) {
        case 0:
            obj->timer = 120;
            break;
        case 1:
            obj->timer = 180;
            break;
        case 2:
            obj->timer = 60;
            break;
        case 3:
            obj->timer = 240;
            break;
        case 4:
            obj->timer = 30;
            break;
        case 5:
            obj->timer = 0;
            break;
        case 6:
            obj->timer = 150;
            break;
        }
        obj->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x02_AdvanceObjEventFlagsAnim(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
#endif
