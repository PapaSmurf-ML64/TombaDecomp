#include "common.h"


typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[2];
    u8 state;
    u8 step;
    u8 pad8[0x20 - 8];
    s32 tilt;           /* 0x20 */
    s32 angle;          /* 0x24 */
    u8 pad28[0x3F - 0x28];
    u8 reverse;         /* 0x3F */
    u8 pad40[0x4A - 0x40];
    s16 unk4A;
    u8 pad4C[0x5A - 0x4C];
    s16 done;           /* 0x5A: target x before the turn, completion flag during it */
    s16 unk5C;
    s16 turn;           /* 0x5E */
    s16 speed;          /* 0x60 */
    s16 pitch;          /* 0x62 */
    u8 pad64[4];
    u8 *area;           /* 0x68 */
    u8 entries[4];      /* 0x6C */
    u8 pad70[0x7C - 0x70];
    s32 unk7C;
} X04Turn;

/* Turn through 90 degrees and adjust the tilt as the turn progresses. */
s32 x04_Turn90DegreesAdjustTilt(X04Turn *ctx) {
    s32 complete = 0;

    switch (ctx->step) {
    case 0:
        ctx->pitch = 0;
        ctx->turn = 0;
        ctx->speed = 0;
        ctx->unk4A = 0;
        ctx->done = 0;
        ctx->step++;
        break;
    case 1:
        ctx->speed = 256;
        if (!ctx->reverse) {
            ctx->turn += ctx->speed;
            if (ctx->turn >= 90 * 256) {
                ctx->turn = 90 * 256;
                ctx->done++;
            }
            if (ctx->turn <= 45 * 256) {
                ctx->pitch += 128;
                if (ctx->pitch > 18 * 256) {
                    ctx->pitch = 18 * 256;
                }
            } else if (ctx->turn >= 70 * 256) {
                ctx->pitch -= 128;
                if (ctx->pitch <= 10 * 256) {
                    ctx->pitch = 10 * 256;
                }
            }
        } else {
            ctx->turn -= ctx->speed;
            if (ctx->turn <= -90 * 256) {
                ctx->turn = -90 * 256;
                ctx->done++;
            }
            if (ctx->turn >= -45 * 256) {
                ctx->pitch += 128;
                if (ctx->pitch > 18 * 256) {
                    ctx->pitch = 18 * 256;
                }
            } else if (ctx->turn <= -28 * 256) {
                /* The reverse path uses -28 even though it has already passed -45. */
                ctx->pitch -= 128;
                if (ctx->pitch <= 10 * 256) {
                    ctx->pitch = 10 * 256;
                }
            }
        }
        ctx->angle = ctx->turn;
        ctx->tilt = ctx->pitch;
        if (ctx->done) {
            ctx->step++;
        }
        break;
    case 2:
        complete = 1;
        break;
    }
    return complete;
}

void Obj_AssignAxisPointers(void);

/* Wait for both updates, turn, then switch the active axis and restore the area. */
void x04_WaitUpdatesTurnSwitchAxis(X04Turn *ctx) {
    s32 ready;

    if (g_GameState.paused) {
        Camera_UpdateAndClamp((u8 *)ctx);
        return;
    }
    switch (ctx->state) {
    case 0:
        ready = Player_DecaySpeed24((u8 *)ctx) & Camera_DecayLookAndOffset((u8 *)ctx);
        if (ready) {
            ctx->step = 0;
            ctx->state++;
        }
        break;
    case 1:
        ctx->state++;
        g_TransitionActive = 1;
        break;
    case 2:
        if (x04_Turn90DegreesAdjustTilt(ctx)) {
            ctx->state++;
#ifdef VERSION_JP
            g_TransitionActive = 0;
#endif
        }
        break;
    case 3:
#ifndef VERSION_JP
        g_TransitionActive = 0;
#endif
        if (!ctx->reverse) {
            sp_FadeTarget = (sp_FadeTarget + 1) & 1;
        } else {
            sp_FadeTarget = (sp_FadeTarget - 1) & 1;
        }
        Obj_AssignAxisPointers();
        ctx->unk7C = (s16)sp_FadeTarget * (90 * 256);
        ctx->angle = 0;
        ctx->unk3 = 0;
        ctx->state = 0;
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.area = ctx->area[6];
        g_GameState.areaEntry = ctx->area[7];
        break;
    }
}

extern u8 g_PlayerScriptFlagA;

/* Select entry 7 at the right boundary or entry 8 on input in the second range. */
void x04_SelectEntry7RightBound(u8 *ctx) {
    if (sp_CameraX >= 1744 && sp_CameraZ == 360) {
        if (Event_TryStart(ctx, 1, 7)) {
            g_PlayerControlMode = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
        }
    } else {
        s32 blocked;

#ifdef VERSION_JP
        if (g_PlayerActionId > 1 ||
            (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 0x1000)) {
#else
        if (g_PlayerActionId > 1 || !g_PlayerHitFlag ||
            (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 16)) {
#endif
            blocked = 1;
        } else {
            blocked = 0;
        }
        if (!blocked && sp_CameraX < 650 && sp_CameraZ == 540) {
            if (Event_TryStart(ctx, 1, 8)) {
                g_PlayerControlMode = 0;
                g_InputLocked = 1;
                g_EventLocked = 1;
            }
        }
    }
}

/* Select entry 0 at the left boundary or entry 2 on input in the exit range. */
void x04_SelectEntry0LeftBound(u8 *ctx) {
    if (sp_CameraX < 120 && sp_CameraZ == 1350) {
        if (Event_TryStart(ctx, 1, 0)) {
            g_PlayerControlMode = 0;
            g_InputLocked = 1;
            g_EventLocked = 1;
        }
    } else {
        s32 blocked;

#ifdef VERSION_JP
        if (g_PlayerActionId > 1 ||
            (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 0x1000)) {
#else
        if (g_PlayerActionId > 1 || !g_PlayerHitFlag ||
            (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 16)) {
#endif
            blocked = 1;
        } else {
            blocked = 0;
        }
        if (!blocked && sp_CameraZ == 1260 && (u16)(sp_CameraX - 1032) < 96) {
            if (Event_TryStart(ctx, 1, 2)) {
                g_PlayerControlMode = 0;
                g_InputLocked = 1;
                g_EventLocked = 1;
            }
        }
    }
}

#ifdef VERSION_JP
#define X04_TURN_W 96
#define X04_TURN_IN(x) ((u32)((u16)sp_CameraX - ((x) - 16)) < 96)
#else
#define X04_TURN_W 64
#define X04_TURN_IN(x) ((u32)((u16)sp_CameraX - (x)) < 64)
#endif

extern u8 *x04_areaTurnTables[];

/* Handle area exits, turns and the vertical ride between the two levels. */
void x04_AreaExits(Obj *obj) {
    Obj *player = &g_Player;
    s32 ready;

    switch (obj->substate) {
    case 0: {
        u8 *flag = &g_TransitionActive;

        if (*flag) {
            ready = Player_DecaySpeed24((u8 *)obj) & Player_DecayOffset20AndClear((u8 *)obj);
            if (ready) {
                *flag = 0;
            }
        } else {
            obj->subtype = 0;
            obj->substate++;
        }
        break;
    }
    case 1:
        if (g_GameplayActive) {
            obj->substate++;
        }
        Camera_TrackPlayerX((u8 *)obj);
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_MovementDispatch((u8 *)obj);
        break;
    case 2:
        g_AreaObjHandlers[obj->subtype](obj);
        switch (g_Area) {
        case 0:
            if (sp_CameraY < -1010) {
                g_Player.depth = 0;
            } else if (sp_CameraY < -949) {
                g_Player.depth = -8;
            }
            if (sp_CameraZ == 990 && (u16)(sp_CameraY + 1064) < 16 &&
                (u32)((u16)sp_CameraX - 891) < 18) {
                if (Event_TryStart((u8 *)obj, 1, 11)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
                break;
            }
            if (player->slopeState == 2) {
                if (sp_CameraY >= -389) {
                    if ((u32)((u16)sp_CameraX - 586) < 96) {
                        Player_ApproachAxisBy3(634);
                        if (sp_CameraZ >= 856) {
                            if (Event_TryStart((u8 *)obj, 1, 1)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                            break;
                        }
                    }
                    if ((u32)((u16)sp_CameraX - 854) < 96) {
                        Player_ApproachAxisBy3(902);
                        if (sp_CameraZ >= 406) {
                            if (Event_TryStart((u8 *)obj, 1, 2)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    } else if ((u32)((u16)sp_CameraX - 944) < 96) {
                        Player_ApproachAxisBy3(992);
                        if (sp_CameraZ >= 406) {
                            if (Event_TryStart((u8 *)obj, 1, 3)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                } else if (sp_CameraY >= -479) {
                    if ((u32)((u16)sp_CameraX - 494) < 96) {
                        Player_ApproachAxisBy3(542);
                        if (sp_CameraZ >= 856) {
                            if (Event_TryStart((u8 *)obj, 1, 4)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    } else if ((u32)((u16)sp_CameraX - 854) < 96) {
                        Player_ApproachAxisBy3(902);
                        if (sp_CameraZ >= 496) {
                            if (Event_TryStart((u8 *)obj, 1, 5)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                } else if (sp_CameraY >= -749) {
                    if ((u32)((u16)sp_CameraX - 854) < 96) {
                        Player_ApproachAxisBy3(902);
                        if (sp_CameraZ >= 856) {
                            if (Event_TryStart((u8 *)obj, 1, 6)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    } else if ((u32)((u16)sp_CameraX - 944) < 96) {
                        Player_ApproachAxisBy3(992);
                        if (sp_CameraZ >= 946) {
                            if (Event_TryStart((u8 *)obj, 1, 7)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                }
            } else {
                s32 blocked;

#ifdef VERSION_JP
                if (g_PlayerActionId > 1 ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 0x1000)) {
#else
                if (g_PlayerActionId > 1 || !g_PlayerHitFlag ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 16)) {
#endif
                    blocked = 1;
                } else {
                    blocked = 0;
                }
                if (!blocked) {
                    if (X04_TURN_IN(418)) {
                        if (sp_CameraZ == 900) {
                            if (Event_TryStart((u8 *)obj, 1, 9)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                            break;
                        }
                        if (sp_CameraZ == 810) {
                            if (Event_TryStart((u8 *)obj, 1, 10)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                            break;
                        }
                    }
                    if (X04_TURN_IN(778) && sp_CameraZ == 360) {
                        if (Event_TryStart((u8 *)obj, 2, 8)) {
                            ((X04Turn *)obj)->done = 810;
                            obj->substate = 4;
                            g_PlayerControlMode = 0;
                            g_InputLocked = 1;
                            g_EventLocked = 1;
                        }
                        break;
                    }
                    if (X04_TURN_IN(868) && sp_CameraZ == 540) {
                        if (Event_TryStart((u8 *)obj, 2, 8)) {
                            ((X04Turn *)obj)->done = 900;
                            obj->substate = 4;
                            g_PlayerControlMode = 0;
                            g_InputLocked = 1;
                            g_EventLocked = 1;
                        }
                        break;
                    }
                    if (X04_TURN_IN(1228)) {
                        if (sp_CameraZ == 810) {
                            if (Event_TryStart((u8 *)obj, 2, 8)) {
                                ((X04Turn *)obj)->done = 1260;
                                obj->substate = 4;
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                            break;
                        }
                        if (sp_CameraZ == 900) {
                            if (Event_TryStart((u8 *)obj, 2, 8)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 1260;
                                obj->substate = 4;
                            }
                            break;
                        }
                    }
                    if (X04_TURN_IN(1318) && sp_CameraZ == 810) {
                        if (Event_TryStart((u8 *)obj, 2, 8)) {
                            g_InputLocked = 1;
                            g_EventLocked = 1;
                            g_PlayerControlMode = 0;
                            *(s16 *)((u8 *)obj + 0x5A) = 1350;
                            obj->substate = 4;
                        }
                    }
                }
            }
            break;
        case 1:
            if (sp_CameraY < -1010) {
                g_Player.depth = 0;
            } else if (sp_CameraY < -949) {
                g_Player.depth = -8;
            }
            if (!(g_EvilPigsDefeated & 8) && g_EvDrinkForGrownups != 255) {
                x04_SelectEntry0LeftBound((u8 *)obj);
                break;
            }
            if (sp_CameraX >= 1619 && sp_CameraZ == 1260 && sp_CameraY >= -549) {
                if (Event_TryStart((u8 *)obj, 1, 5)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                    g_X04ToX09Trigger = 1;
                }
            }
            if (player->slopeState == 2) {
                if (sp_CameraY >= -299 && (u32)((u16)sp_CameraX - 673) < 96) {
                    Player_ApproachAxisBy3(721);
                    if (sp_CameraZ < 1305) {
                        if (Event_TryStart((u8 *)obj, 1, 1)) {
                            g_PlayerControlMode = 0;
                            g_InputLocked = 1;
                            g_EventLocked = 1;
                        }
                    }
                }
            } else if (sp_CameraX < 120 && sp_CameraZ == 1350) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            } else {
                s32 blocked;

#ifdef VERSION_JP
                if (g_PlayerActionId > 1 ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 0x1000)) {
#else
                if (g_PlayerActionId > 1 || !g_PlayerHitFlag ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 16)) {
#endif
                    blocked = 1;
                } else {
                    blocked = 0;
                }
                if (!blocked) {
                    switch (sp_CameraZ) {
                    case 810:
                        if (X04_TURN_IN(508)) {
                            if (Event_TryStart((u8 *)obj, 2, 3)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 540;
                                obj->substate = 4;
                            }
                        }
                        break;
                    case 900:
                        if (X04_TURN_IN(328)) {
                            if (Event_TryStart((u8 *)obj, 2, 3)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 360;
                                obj->substate = 4;
                            }
                        } else if (X04_TURN_IN(508)) {
                            if (Event_TryStart((u8 *)obj, 2, 3)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 540;
                                obj->substate = 4;
                            }
                        } else if (X04_TURN_IN(778)) {
                            if (Event_TryStart((u8 *)obj, 2, 3)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 810;
                                obj->substate = 4;
                            }
                        }
                        break;
                    case 1170:
                        if (X04_TURN_IN(778)) {
                            if (Event_TryStart((u8 *)obj, 2, 3)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 810;
                                obj->substate = 4;
                            }
                        } else if (X04_TURN_IN(868)) {
                            if (Event_TryStart((u8 *)obj, 2, 3)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 900;
                                obj->substate = 4;
                            }
                        }
                        break;
                    case 1260:
#ifdef VERSION_JP
                        if (X04_TURN_IN(778) && sp_CameraY < -430) {
#else
                        if (X04_TURN_IN(778) && sp_CameraY < -450 && player->y.h.i >= -477) {
#endif
                            if (Event_TryStart((u8 *)obj, 2, 3)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 810;
                                obj->substate = 4;
                            }
                            break;
                        }
                        if (X04_TURN_IN(1048) && sp_CameraY < -500) {
                            if (Event_TryStart((u8 *)obj, 1, 2)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                            break;
                        }
                        if (X04_TURN_IN(1228)) {
                            if (Event_TryStart((u8 *)obj, 1, 4)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                        break;
                    }
                }
            }
            break;
        case 2:
            if (sp_CameraY < -1010) {
                g_Player.depth = 0;
            } else if (sp_CameraY < -949) {
                g_Player.depth = -8;
            }
            if (!(g_EvilPigsDefeated & 8) && g_EvDrinkForGrownups != 255) {
                x04_SelectEntry7RightBound((u8 *)obj);
                break;
            }
#ifdef VERSION_JP
            if (sp_CameraZ == 630 && (u16)(sp_CameraY + 1043) < 12 && (u32)((u16)sp_CameraX - 979) < 18) {
#else
            if (sp_CameraZ == 630 && (u16)(sp_CameraY + 1045) < 12 && (u32)((u16)sp_CameraX - 979) < 18) {
#endif
                if (Event_TryStart((u8 *)obj, 1, 10)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
                break;
            }
            if (player->slopeState == 2) {
                if (sp_CameraY >= -389) {
                    if ((u32)((u16)sp_CameraX - 1125) < 96) {
                        Player_ApproachAxisBy3(1173);
                        if (sp_CameraZ >= 406) {
                            if (Event_TryStart((u8 *)obj, 1, 1)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    } else if ((u32)((u16)sp_CameraX - 850) < 96) {
                        Player_ApproachAxisBy3(898);
                        if (sp_CameraZ >= 406) {
                            if (Event_TryStart((u8 *)obj, 1, 2)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                } else if (sp_CameraY >= -479) {
                    if ((u32)((u16)sp_CameraX - 944) < 96) {
                        Player_ApproachAxisBy3(992);
                        if (sp_CameraZ >= 496) {
                            if (Event_TryStart((u8 *)obj, 1, 3)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                } else if (sp_CameraY >= -569) {
                    if (player->substate == 32) {
                        if ((u32)((u16)sp_CameraX - 1080) < 96) {
                            Player_ApproachAxisBy3(1128);
                            if (sp_CameraZ >= 496) {
                                if (Event_TryStart((u8 *)obj, 1, 4)) {
                                    g_PlayerControlMode = 0;
                                    g_InputLocked = 1;
                                    g_EventLocked = 1;
                                }
                            }
                        } else if ((u32)((u16)sp_CameraX - 855) < 96) {
                            Player_ApproachAxisBy3(903);
                            if (sp_CameraZ >= 586) {
                                if (Event_TryStart((u8 *)obj, 1, 5)) {
                                    g_PlayerControlMode = 0;
                                    g_InputLocked = 1;
                                    g_EventLocked = 1;
                                }
                            }
                        }
                    }
                } else if (sp_CameraY >= -659) {
                    if ((u32)((u16)sp_CameraX - 763) < 96) {
                        Player_ApproachAxisBy3(811);
                        if (sp_CameraZ >= 586) {
                            if (Event_TryStart((u8 *)obj, 1, 6)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                }
            } else if (sp_CameraX >= 1744 && sp_CameraZ == 360) {
                if (Event_TryStart((u8 *)obj, 1, 7)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            } else {
                s32 blocked;

#ifdef VERSION_JP
                if (g_PlayerActionId > 1 ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 0x1000)) {
#else
                if (g_PlayerActionId > 1 || !g_PlayerHitFlag ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 16)) {
#endif
                    blocked = 1;
                } else {
                    blocked = 0;
                }
                if (!blocked) {
                    if (sp_CameraX < 650 && sp_CameraZ == 540) {
                        if (Event_TryStart((u8 *)obj, 1, 8)) {
                            g_PlayerControlMode = 0;
                            g_InputLocked = 1;
                            g_EventLocked = 1;
                        }
                        break;
                    }
                    if (X04_TURN_IN(1408)) {
                        if (sp_CameraZ == 360) {
                            if (Event_TryStart((u8 *)obj, 2, 9)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 1440;
                                obj->substate = 4;
                            }
                        } else if (sp_CameraZ == 450) {
                            if (Event_TryStart((u8 *)obj, 2, 9)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 1440;
                                obj->substate = 4;
                            }
                        } else if (sp_CameraZ == 540) {
                            if (Event_TryStart((u8 *)obj, 2, 9)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 1440;
                                obj->substate = 4;
                            }
                        }
                        break;
                    }
                    if (X04_TURN_IN(1318) && sp_CameraZ == 540) {
                        if (Event_TryStart((u8 *)obj, 2, 9)) {
                            g_InputLocked = 1;
                            g_EventLocked = 1;
                            g_PlayerControlMode = 0;
                            *(s16 *)((u8 *)obj + 0x5A) = 1350;
                            obj->substate = 4;
                        }
                        break;
                    }
                    if (X04_TURN_IN(598) && sp_CameraY >= -384 && sp_CameraZ == 360) {
                        if (Event_TryStart((u8 *)obj, 1, 11)) {
                            g_PlayerControlMode = 0;
                            g_InputLocked = 1;
                            g_EventLocked = 1;
                        }
                    }
                }
            }
            break;
        case 3:
            if (sp_CameraY < -1010) {
                g_Player.depth = 0;
            } else if (sp_CameraY < -949) {
                g_Player.depth = -8;
            }
            if (player->slopeState == 2) {
                if (sp_CameraY >= -389) {
                    if ((u32)((u16)sp_CameraX - 494) < 96) {
                        Player_ApproachAxisBy3(542);
                        if (sp_CameraZ < 1395) {
                            if (Event_TryStart((u8 *)obj, 1, 1)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                } else if (player->y.h.i < -640 && sp_CameraY >= -659) {
                    if ((u32)((u16)sp_CameraX - 584) < 96) {
                        Player_ApproachAxisBy3(632);
                        if (sp_CameraZ < 1215) {
                            if (Event_TryStart((u8 *)obj, 1, 2)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                    }
                }
            } else {
                s32 blocked;

#ifdef VERSION_JP
                if (g_PlayerActionId > 1 ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 0x1000)) {
#else
                if (g_PlayerActionId > 1 || !g_PlayerHitFlag ||
                    (g_PlayerGroundState | g_PlayerContactState | g_PlayerScriptFlagA | g_ItemUseActive) || !(sp_PadPressed & 16)) {
#endif
                    blocked = 1;
                } else {
                    blocked = 0;
                }
                if (!blocked) {
                    switch (sp_CameraZ) {
                    case 1350:
                        if (X04_TURN_IN(508)) {
                            if (Event_TryStart((u8 *)obj, 2, 5)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 540;
                                obj->substate = 4;
                            }
                        } else if (X04_TURN_IN(778)) {
                            if (Event_TryStart((u8 *)obj, 1, 4)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                        break;
                    case 1440:
                        if (X04_TURN_IN(328)) {
                            if (Event_TryStart((u8 *)obj, 2, 5)) {
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                                g_PlayerControlMode = 0;
                                *(s16 *)((u8 *)obj + 0x5A) = 360;
                                obj->substate = 4;
                            }
                        } else if (X04_TURN_IN(778)) {
                            if (Event_TryStart((u8 *)obj, 1, 3)) {
                                g_PlayerControlMode = 0;
                                g_InputLocked = 1;
                                g_EventLocked = 1;
                            }
                        }
                        break;
                    }
                }
            }
            break;
        case 6:
            if (sp_CameraX < 20 && sp_CameraY >= -123) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        case 7:
            if (sp_CameraX < 20 && sp_CameraY >= -89) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        case 8:
            if (sp_CameraX < 20 && sp_CameraY >= -355) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        case 9:
            if (sp_CameraX < 20 && sp_CameraY >= -107) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        case 11: {
            s8 *mode;
            /* A field read preserves the camera reload after setting the height. */
            struct Height { s16 value; } *y = (struct Height *)&sp_CameraY;

            if (y->value < -500) {
                *(s16 *)((u8 *)obj + 0x30) = *(s16 *)((u8 *)obj + 0x32) = -940;
                if (sp_CameraX < 20 && y->value >= -879) {
                    if (Event_TryStart((u8 *)obj, 1, 0)) {
                        g_PlayerControlMode = 0;
                        g_InputLocked = 1;
                        g_EventLocked = 1;
                    }
                    break;
                }
                if (sp_CameraX >= 287 && sp_CameraY >= -879 &&
                    *(mode = &g_PlayerControlMode) != 3 && g_EvCivilizationMachine == 255) {
                    obj->substate = 6;
                    *mode = 0;
                    g_Player.active = 3;
                    g_PlayerState = 5;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                }
            } else {
                *(s16 *)((u8 *)obj + 0x30) = *(s16 *)((u8 *)obj + 0x32) = -100;
                if (sp_CameraX < 20 && y->value >= -39) {
                    if (Event_TryStart((u8 *)obj, 1, 1)) {
                        g_PlayerControlMode = 0;
                        g_InputLocked = 1;
                        g_EventLocked = 1;
                    }
                    break;
                }
                if (sp_CameraX >= 287 && sp_CameraY >= -39 && *(mode = &g_PlayerControlMode) != 3) {
                    obj->substate = 10;
                    *mode = 0;
                    g_Player.active = 3;
                    g_PlayerState = 5;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                }
            }
            break;
        }
        case 13:
            if (sp_CameraX < 20 && sp_CameraY >= -365) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
                break;
            }
            if (sp_CameraX >= 621 && sp_CameraY >= -61) {
                if (Event_TryStart((u8 *)obj, 1, 1)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        case 10:
        case 19:
            if (sp_CameraZ < -60) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        case 14:
            if (sp_CameraY < -250) {
#ifdef VERSION_JP
                if (Event_TryStart((u8 *)obj, 1, 1)) {
#else
                if (Event_TryStart((u8 *)obj, 1, *(u8 *)&g_AreaEntry & 1)) {
#endif
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        case 4:
        case 5:
        case 12:
        case 15:
        case 16:
        case 17:
        case 18:
            if (sp_CameraX < 20 && sp_CameraY >= -69) {
                if (Event_TryStart((u8 *)obj, 1, 0)) {
                    g_PlayerControlMode = 0;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        }
        break;
    case 3:
        g_EventLocked = 1;
        g_AreaObjHandlers[obj->subtype](obj);
        break;
    case 4:
        if (player->active == 2 || player->actionId > 1) {
            obj->subtype = 0;
            obj->substate = 2;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_TransitionActive = 0;
            break;
        }
        g_InputLocked = 1;
        g_EventLocked = 1;
        ((X04Turn *)obj)->area = x04_areaTurnTables[g_Area] + g_AreaEntry * 8;
        ((X04Turn *)obj)->reverse = ((X04Turn *)obj)->area[4];
        if (!((X04Turn *)obj)->reverse) {
            player->dirFlags = 0;
        } else {
            player->dirFlags = 1;
        }
        player->state = 5;
#ifdef VERSION_JP
        player->substate = 100;
        player->substate2 = 0;
        common_StartAnimAtFrame(player, 2, 0);
#else
        player->substate = 65;
        player->substate2 = 0;
        common_StartAnimAtFrame(player, 0, 0);
#endif
        if (Player_ApproachAxisBy3(((X04Turn *)obj)->done)) {
            obj->substate++;
        }
        break;
    case 5:
        g_AreaObjHandlers[obj->subtype](obj);
        if (!obj->subtype) {
            obj->substate = 2;
            Stage_MarkCurrentAreaFlag();
            g_InputLocked = 0;
            g_HudHidden = 0;
            player->state = 1;
            player->substate = 0;
            player->substate2 = 0;
            Stage_CopyAreaBoundsToObj((u16 *)obj);
            ((X04Turn *)obj)->entries[0] = 0;
            ((X04Turn *)obj)->entries[1] = 1;
            ((X04Turn *)obj)->entries[2] = 2;
            ((X04Turn *)obj)->entries[3] = 10;
        }
        break;
    case 8: {
        s16 *height = &sp_CamPosY;

        *height += 2;
        if (*height > -100) {
            *height = -100;
            *(s16 *)((u8 *)obj + 0x30) = *(s16 *)((u8 *)obj + 0x32) = -100;
            obj->substate++;
            g_Player.y.h.i = -34;
            common_SetHudAnimAndLatch(&g_Player, 1, 0);
            g_PlayerDirFlags = 1;
        }
        break;
    }
    case 9:
        g_Player.xRef->h.i -= 2;
        if (g_Player.xRef->h.i < 276) {
#ifdef VERSION_JP
            g_Player.active = 1;
#else
            g_PlayerInvincTimer = 90;
            g_Player.active = 3;
#endif
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_Player.substate2 = 0;
            obj->substate = 2;
        } else {
            Anim_Tick(&g_Player);
        }
        break;
    case 6:
    case 10:
        if (g_Player.substate2 == 2) {
            obj->substate++;
            common_SetHudAnimAndLatch(&g_Player, 1, 0);
            g_PlayerState = 5;
            g_PlayerSubstate = 101;
            g_Player.substate2 = 0;
            g_PlayerDirFlags = 0;
        }
        break;
    case 7:
    case 11:
        Anim_Tick(&g_Player);
        g_Player.xRef->h.i++;
        if (g_Player.xRef->h.i >= 441) {
            obj->substate++;
        }
        break;
    case 12: {
        s16 *height = &sp_CamPosY;

        *height -= 2;
        if (*height < -940) {
            *height = -940;
            *(s16 *)((u8 *)obj + 0x30) = *(s16 *)((u8 *)obj + 0x32) = -940;
            obj->substate++;
            g_Player.y.h.i = -874;
            common_SetHudAnimAndLatch(&g_Player, 1, 0);
            g_PlayerDirFlags = 1;
        }
        break;
    }
    case 13:
        g_Player.xRef->h.i -= 2;
        if (g_Player.xRef->h.i < 276) {
#ifdef VERSION_JP
            g_Player.active = 1;
#else
            g_PlayerInvincTimer = 90;
            g_Player.active = 3;
#endif
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_Player.substate2 = 0;
            obj->substate = 2;
        } else {
            Anim_Tick(&g_Player);
        }
        break;
    }
}

/* Forward the object to the state dispatcher. */
void x04_ForwardObjStateDispatcher(Obj *obj) {
    x04_AreaExits(obj);
}

#ifndef VERSION_JP
typedef struct {
    s32 x, y, z, pad;
} X04Point;

extern X04Point x04_viewPlaneCorners[][4];

/* Build the four corners of a view plane at the specified depth. */
void x04_ViewCorners(s16 distance, s32 plane) {
    /* Retain the second point slot for the original stack size. */
    X04Point p, unused[1];
    s32 z = distance + 544;
    s32 x = z * 220 / 544;
    /* Keep the height product and both edge values distinct from the corner base. */
    register s32 height asm("a2") = z * 180;
    s32 left = -x;
    register s32 bottom asm("t1") = height / 544;
    register s32 top asm("t2") = -bottom;

    p.x = left;
    p.y = top;
    p.z = z;
    {
        X04Point *out = &x04_viewPlaneCorners[plane][0];
        SViewCam *view = &sp_ViewCam;

        out->x = p.x - view->mat.t[0];
        out->y = p.y - view->mat.t[1];
        out->z = p.z - view->mat.t[2];
    }
    p.x = x;
    p.y = top;
    p.z = z;
    {
        X04Point *out = &x04_viewPlaneCorners[plane][1];
        SViewCam *view = &sp_ViewCam;

        out->x = p.x - view->mat.t[0];
        out->y = p.y - view->mat.t[1];
        out->z = p.z - view->mat.t[2];
    }
    p.x = left;
    p.y = bottom;
    p.z = z;
    {
        X04Point *out = &x04_viewPlaneCorners[plane][2];
        SViewCam *view = &sp_ViewCam;

        out->x = p.x - view->mat.t[0];
        out->y = p.y - view->mat.t[1];
        out->z = p.z - view->mat.t[2];
    }
    p.x = x;
    p.y = bottom;
    p.z = z;
    {
        X04Point *out = &x04_viewPlaneCorners[plane][3];
        SViewCam *view = &sp_ViewCam;

        out->x = p.x - view->mat.t[0];
        out->y = p.y - view->mat.t[1];
        out->z = p.z - view->mat.t[2];
    }
}

/* Test the depth and horizontal limits of the view with a 45-unit margin. */
s32 x04_TestDepthHorizLimitsView(X04Point *point) {
    X04Point edge;

    if (point->z + 45 < x04_viewPlaneCorners[0][0].z && point->z + 45 < x04_viewPlaneCorners[0][1].z &&
        point->z + 45 < x04_viewPlaneCorners[0][2].z && point->z + 45 < x04_viewPlaneCorners[0][3].z) {
        return 0;
    }
    if (point->z - 45 > x04_viewPlaneCorners[1][0].z && point->z - 45 > x04_viewPlaneCorners[1][1].z &&
        point->z - 45 > x04_viewPlaneCorners[1][2].z && point->z - 45 > x04_viewPlaneCorners[1][3].z) {
        return 0;
    }
    {
        X04Point *near = &x04_viewPlaneCorners[0][0];
        X04Point *far = &x04_viewPlaneCorners[1][0];

        edge.x = near->x + (near->x - far->x) * (point->z - near->z) / (near->z - far->z);
    }
    if (point->x + 45 < edge.x) {
        {
            X04Point *near = &x04_viewPlaneCorners[0][2];
            X04Point *far = &x04_viewPlaneCorners[1][2];

            edge.x = near->x + (near->x - far->x) * (point->z - near->z) / (near->z - far->z);
        }
        if (point->x + 45 < edge.x) {
            return 0;
        }
    }
    {
        X04Point *near = &x04_viewPlaneCorners[0][1];
        X04Point *far = &x04_viewPlaneCorners[1][1];

        edge.x = near->x + (near->x - far->x) * (point->z - near->z) / (near->z - far->z);
    }
    if (point->x - 45 > edge.x) {
        {
            X04Point *near = &x04_viewPlaneCorners[0][3];
            X04Point *far = &x04_viewPlaneCorners[1][3];

            edge.x = near->x + (near->x - far->x) * (point->z - near->z) / (near->z - far->z);
        }
        if (point->x - 45 > edge.x) {
            return 0;
        }
    }
    return 1;
}
#endif

extern s16 sp_ViewZ;
#ifdef VERSION_JP
extern u8 x04_jpVisGridA[13][20], x04_jpVisLimitsA[20];
extern u8 x04_jpVisGridB[13][20], x04_jpVisLimitsB[20];
#else
extern u8 x04_areaVisibleListA[][3], x04_areaVisibleListB[][3];
#endif

typedef struct {
    u8 pad[3], count;
    u8 *items[88];
} X04Visible;

/* Append visible area entries in camera order, stopping at 88 pointers. */
void x04_AppendVisible(X04Visible *out, u8 *base) {
#ifdef VERSION_JP
    u32 *offsets = (u32 *)(base + 4);
    s16 x, z, i, j;
    u8 idx;

    switch (g_Area) {
    case 0:
        if (g_TransitionActive) {
            z = (sp_ViewZ - 90) / 90 - 4;
            if (z < 0) {
                z = 0;
            }
            if (z >= 20) {
                z = 19;
            }
            x = (sp_ViewLeft - 450) / 90 - 2;
            if (x < 0) {
                x = 0;
            }
            if (x >= 13) {
                x = 12;
            }
            for (i = x; i < x + 8 && i < 13; i++) {
                for (j = z; j < x04_jpVisLimitsA[z] + 2; j++) {
                    idx = x04_jpVisGridA[i][j];
                    if (idx != 0xFF) {
                        out->items[out->count] = base + offsets[idx];
                        out->count++;
                        if (out->count >= 64) {
                            return;
                        }
                    }
                }
            }
        } else {
            z = (sp_ViewZ - 90) / 90 - 2;
            if (z < 0) {
                z = 0;
            }
            if (z >= 20) {
                z = 19;
            }
            x = (sp_ViewLeft - 450) / 90;
            if (x < 0) {
                x = 0;
            }
            if (x >= 13) {
                x = 12;
            }
            for (i = x; i < x + 8 && i < 13; i++) {
                for (j = z; j < x04_jpVisLimitsA[z]; j++) {
                    idx = x04_jpVisGridA[i][j];
                    if (idx != 0xFF) {
                        out->items[out->count] = base + offsets[idx];
                        out->count++;
                        if (out->count >= 64) {
                            return;
                        }
                    }
                }
            }
        }
        break;
    case 1:
        if (g_TransitionActive) {
            x = (sp_ViewLeft - 90) / 90;
            if (x < 0) {
                x = 0;
            }
            if (x >= 20) {
                x = 19;
            }
            z = 14 - (1350 - sp_ViewZ) / 90;
            if (z < 0) {
                z = 0;
            }
            if (z >= 13) {
                z = 12;
            }
            for (j = x; j < x + 10 && j < 20; j++) {
                for (i = z; i > z - 8 && i > 0; i--) {
                    idx = x04_jpVisGridA[i][j];
                    if (idx != 0xFF) {
                        out->items[out->count] = base + offsets[idx];
                        out->count++;
                        if (out->count >= 64) {
                            return;
                        }
                    }
                }
            }
        } else {
            x = (sp_ViewLeft - 90) / 90 - 1;
            if (x < 0) {
                x = 0;
            }
            if (x >= 20) {
                x = 19;
            }
            z = 12 - (1350 - sp_ViewZ) / 90;
            if (z < 0) {
                z = 0;
            }
            if (z >= 13) {
                z = 12;
            }
            for (j = x; j < x + 10 && j < 20; j++) {
                for (i = z; i > 0; i--) {
                    idx = x04_jpVisGridA[i][j];
                    if (idx != 0xFF) {
                        out->items[out->count] = base + offsets[idx];
                        out->count++;
                        if (out->count >= 64) {
                            return;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        z = (sp_ViewZ + 90) / 90 - 2;
        if (z < 0) {
            z = 0;
        }
        if (z >= 20) {
            z = 19;
        }
        x = (sp_ViewLeft - 582) / 90;
        if (x < 0) {
            x = 0;
        }
        if (x >= 13) {
            x = 12;
        }
        for (i = x; i < x + 8 && i < 13; i++) {
            for (j = z; j < x04_jpVisLimitsB[z]; j++) {
                idx = x04_jpVisGridB[i][j];
                if (idx != 0xFF) {
                    out->items[out->count] = base + offsets[idx];
                    out->count++;
                    if (out->count >= 64) {
                        return;
                    }
                }
            }
        }
        break;
    case 3:
        x = (sp_ViewLeft - 90) / 90;
        if (x < 0) {
            x = 0;
        }
        if (x >= 20) {
            x = 19;
        }
        z = 14 - (1350 - sp_ViewZ) / 90;
        if (z < 0) {
            z = 0;
        }
        if (z >= 13) {
            z = 12;
        }
        for (j = x; j < x + 8 && j < 20; j++) {
            for (i = z; i >= 6; i--) {
                idx = x04_jpVisGridB[i][j];
                if (idx != 0xFF) {
                    out->items[out->count] = base + offsets[idx];
                    out->count++;
                    if (out->count >= 64) {
                        return;
                    }
                }
            }
        }
        break;
    default:
        out->items[0] = base + offsets[0];
        out->count = 1;
        break;
    }
#else
    GteSVec in;
    GteMatrix matrix;
    s16 near, far, delta;
    u8 count = *base;
    u32 *offsets = (u32 *)(base + 4);
    s16 i, index;
    s16 x, y, z;

    if (g_GameState.area < 4) {
        SetRotMatrix(&sp_ViewCam.mat);
        SetTransMatrix(&sp_ViewCam.mat);
        switch (g_GameState.area) {
        case 0:
            delta = 540 - sp_ViewZ;
            if (delta > 0) {
                far = delta + 450;
            } else {
                far = 450;
            }
            near = -270;
            break;
        case 1:
            far = 360;
            near = -270;
            break;
        case 2:
            far = 450;
            if ((u16)(sp_ViewLeft - 691) < 409) {
                far = 360;
            }
            near = -180;
            break;
        case 3:
            far = 450;
            if (sp_ViewLeft >= 261) {
                far = 360;
            }
            near = -180;
            break;
        }
        if (g_GameState.transitionActive) {
            far = 540;
        }
        x04_ViewCorners(near, 0);
        x04_ViewCorners(far, 1);
        for (i = 0; i < count; i++) {
            if (out->count >= 88) {
                break;
            }
            switch (g_GameState.area) {
            case 0:
                index = i;
                if (x04_areaVisibleListA[index][1] & 8) {
                    continue;
                }
                if (!g_GameState.transitionActive && (x04_areaVisibleListA[index][1] & 1)) {
                    continue;
                }
                x = x04_areaVisibleListA[index][0] * 90 + 450;
                y = sp_CamPosY;
                z = x04_areaVisibleListA[index][2] * 90 + 90;
                break;
            case 1:
                index = count - 1 - i;
                if (x04_areaVisibleListA[index][1] & 8) {
                    continue;
                }
                if (!g_GameState.transitionActive && (x04_areaVisibleListA[index][1] & 2)) {
                    continue;
                }
                x = x04_areaVisibleListA[index][0] * 90 + 450;
                y = sp_CamPosY;
                z = x04_areaVisibleListA[index][2] * 90 + 20;
                break;
            case 2:
                index = i;
                if (x04_areaVisibleListB[index][1] & 8) {
                    continue;
                }
                if (!g_GameState.transitionActive && (x04_areaVisibleListB[index][1] & 1)) {
                    continue;
                }
                x = x04_areaVisibleListB[index][0] * 90 + 540;
                y = sp_CamPosY;
                z = x04_areaVisibleListB[index][2] * 90 + 264;
                break;
            case 3:
                index = count - 1 - i;
                if (x04_areaVisibleListB[index][1] & 8) {
                    continue;
                }
                if (!g_GameState.transitionActive && (x04_areaVisibleListB[index][1] & 2)) {
                    continue;
                }
                x = x04_areaVisibleListB[index][0] * 90 + 540;
                y = sp_CamPosY;
                z = x04_areaVisibleListB[index][2] * 90 + 219;
                break;
            }
            Gte_CopyBaseCameraMatrix(&matrix);
            in.x = x;
            in.y = y;
            in.z = z;
            ApplyRotMatrix(&in, matrix.t);
            /* The corner test reads x and z from the rotated vector. */
            if (x04_TestDepthHorizLimitsView((X04Point *)matrix.t)) {
                out->items[out->count] = base + offsets[index];
                out->count++;
            }
        }
    } else {
        out->items[0] = base + offsets[0];
        out->count = 1;
    }
#endif
}

void x04_ShiftQuadsTexCoordsUpdates(Obj *obj);
void x04_ScrollQuads(Obj *obj);
void x04_ScrollPolys(Obj *obj);

/* Draw visible models, update texture coordinates and request a final adjustment on exit. */
void x04_DrawModels(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        if (obj->dirFlags == 1) {
            obj->rotX = 0;
            obj->rotY = 2048;
            obj->rot = 0;
        }
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
            if (g_GameState.paused) {
                obj->state = 2;
                obj->substate = 0;
                break;
            }
            if (!g_Area && (u16)(sp_ViewLeft - 469) <= 400) {
                break;
            }
            if (g_Area == 1 && (u16)(sp_ViewLeft - 401) <= 518 && (s16)sp_ViewBottom < -160) {
                break;
            }
            obj->inView = 1;
            ObjList7_Push(obj);
            x04_ShiftQuadsTexCoordsUpdates(obj);
            break;
        case 1:
            if (g_GameState.paused) {
                obj->state = 2;
                obj->substate = 0;
                break;
            }
            if (!g_Area && sp_ViewLeft < 780) {
                break;
            }
            if (g_Area == 1 && sp_ViewLeft > 512) {
                break;
            }
            obj->inView = 1;
            ObjList7_Push(obj);
            x04_ScrollQuads(obj);
            break;
        case 2:
            if (g_GameState.paused) {
                obj->state = 2;
                obj->substate = 0;
                break;
            }
            obj->inView = 1;
            ObjList7_Push(obj);
            x04_ScrollPolys(obj);
            break;
        }
        break;
    case 2:
        obj->inView = 1;
        ObjList7_Push(obj);
        if (obj->substate) {
            break;
        }
        switch (obj->subtype) {
        case 0:
            if (obj->timer2 & 1) {
                obj->timer = 1;
                x04_ShiftQuadsTexCoordsUpdates(obj);
            }
            break;
        case 1:
            if (obj->timer2 & 3) {
                obj->substate2 = 2;
                x04_ScrollQuads(obj);
            }
            break;
        case 2:
            if (obj->timer2 & 3) {
                obj->substate2 = 2;
                x04_ScrollPolys(obj);
            }
            break;
        default:
            return;
        }
        obj->substate++;
        break;
    case 3:
        PoolD4b_Free((PoolObj *)obj);
        break;
    }
}

/* Shift each quad's texture coordinates every ten updates, stopping after the first U shift. */
void x04_ShiftQuadsTexCoordsUpdates(Obj *obj) {
#ifdef VERSION_JP
    u32 *p;
    u8 *data;
    u8 *poly;
    s16 count;

    p = *(u32 **)((u8 *)obj + 0xA0);
    p++;
    count = *(u16 *)p++;
    data = (u8 *)p;
    poly = data;
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->timer = 10;
        obj->timer2 = 0;
        do {
            if (data[4] == 208 || data[4] == 255) {
                *(s16 *)(poly + 26) = 0;
            } else {
                *(s16 *)(poly + 26) = 1;
            }
            poly += 52;
            data += 52;
        } while (--count);
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 10;
            obj->timer2++;
            do {
                u16 *uv = (u16 *)(data + 4);

                switch (*(s16 *)(poly + 26)) {
                case 0: {
                    s16 a, b, c, d;
                    u16 t0 = uv[0], t1 = uv[2], t2 = uv[4], t3 = uv[6];

                    uv[0] = t0 & 255;
                    uv[2] = t1 & 255;
                    uv[4] = t2 & 255;
                    uv[6] = t3 & 255;
                    a = t0 >> 8;
                    b = t1 >> 8;
                    c = t2 >> 8;
                    d = t3 >> 8;
                    if (obj->timer2 & 1) {
                        a += 96;
                        b += 96;
                        c += 96;
                        d += 96;
                    } else {
                        a -= 96;
                        b -= 96;
                        c -= 96;
                        d -= 96;
                    }
                    uv[0] |= a << 8;
                    uv[2] |= b << 8;
                    uv[4] |= c << 8;
                    uv[6] |= d << 8;
                    break;
                }
                case 1: {
                    s16 a, b, c, d;
                    u16 t0 = uv[0], t1 = uv[2], t2 = uv[4], t3 = uv[6];

                    uv[0] = t0 & 0xFF00;
                    uv[2] = t1 & 0xFF00;
                    uv[4] = t2 & 0xFF00;
                    uv[6] = t3 & 0xFF00;
                    a = t0 & 255;
                    b = t1 & 255;
                    c = t2 & 255;
                    d = t3 & 255;
                    if (obj->timer2 & 1) {
                        a += 48;
                        b += 48;
                        c += 48;
                        d += 48;
                    } else {
                        a -= 48;
                        b -= 48;
                        c -= 48;
                        d -= 48;
                    }
                    uv[0] |= a;
                    uv[2] |= b;
                    uv[4] |= c;
                    uv[6] |= d;
                    break;
                }
                }
                poly += 52;
                data += 52;
            } while (--count);
        }
        break;
    }
#else
    u8 *data;
    s16 *uv;
    s16 count;
    /* Preserve the low byte separately while testing the packed coordinate. */
    register s16 low asm("a3");

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->timer = 10;
        obj->timer2 = 0;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 10;
            obj->timer2++;
            data = *(u8 **)((u8 *)obj + 0xA0);
            data += 4;
            count = *(u16 *)data;
            uv = (s16 *)(data + 4);
            do {
                low = uv[7] & 255;
                if ((uv[7] & 255) == 208 || (uv[7] & 255) == 255) {
                    s16 a, b, c, d;

                    a = uv[7] >> 8;
                    uv[7] = low;
                    b = uv[11] >> 8;
                    uv[11] &= 255;
                    c = uv[15] >> 8;
                    uv[15] &= 255;
                    d = uv[19] >> 8;
                    uv[19] &= 255;
                    if (obj->timer2 & 1) {
                        a += 96;
                        b += 96;
                        c += 96;
                        d += 96;
                    } else {
                        a -= 96;
                        b -= 96;
                        c -= 96;
                        d -= 96;
                    }
                    uv[7] |= (u32)a << 8;
                    uv[11] |= (u32)b << 8;
                    uv[15] |= (u32)c << 8;
                    uv[19] |= (u32)d << 8;
                } else {
                    s16 a, b, c, d;

                    a = low;
                    uv[7] &= 0xFF00;
                    b = uv[11] & 255;
                    uv[11] &= 0xFF00;
                    c = uv[15] & 255;
                    uv[15] &= 0xFF00;
                    d = uv[19] & 255;
                    uv[19] &= 0xFF00;
                    if (obj->timer2 & 1) {
                        a += 48;
                        b += 48;
                        c += 48;
                        d += 48;
                    } else {
                        a -= 48;
                        b -= 48;
                        c -= 48;
                        d -= 48;
                    }
                    uv[7] |= a;
                    uv[11] |= b;
                    uv[15] |= c;
                    uv[19] |= d;
                    break;
                }
                uv += 20;
            } while (--count);
        }
        break;
    }
#endif
}

/* Update two groups of textured quads, undoing the first group's offset in state 2. */
void x04_ScrollQuads(Obj *obj) {
#ifdef VERSION_JP
    u32 *p;
    u8 *data;
    s16 count;

    p = *(u32 **)((u8 *)obj + 0xA0);
    p++;
    count = *(u16 *)p++;
    data = (u8 *)p;
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->timer = 10;
        obj->timer2 = 0;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 10;
            obj->timer2++;
            do {
                u16 *uv = (u16 *)(data + 4);
                s16 a, b, c, d;
                u16 t0 = uv[0], t1 = uv[2], t2 = uv[4], t3 = uv[6];

                uv[0] = t0 & 0xFF00;
                uv[2] = t1 & 0xFF00;
                uv[4] = t2 & 0xFF00;
                uv[6] = t3 & 0xFF00;
                a = t0 & 255;
                b = t1 & 255;
                c = t2 & 255;
                d = t3 & 255;
                if (obj->timer2 & 3) {
                    a -= 48;
                    b -= 48;
                    c -= 48;
                    d -= 48;
                } else {
                    a += 144;
                    b += 144;
                    c += 144;
                    d += 144;
                }
                uv[0] |= a;
                uv[2] |= b;
                uv[4] |= c;
                uv[6] |= d;
                data += 52;
            } while (--count);
        }
        break;
    case 2:
        do {
            u16 *uv = (u16 *)(data + 4);
            s16 a, b, c, d;
            u16 t0 = uv[0], t1 = uv[2], t2 = uv[4], t3 = uv[6];

            uv[0] = t0 & 0xFF00;
            uv[2] = t1 & 0xFF00;
            uv[4] = t2 & 0xFF00;
            uv[6] = t3 & 0xFF00;
            a = t0 & 255;
            b = t1 & 255;
            c = t2 & 255;
            d = t3 & 255;
            a += (obj->timer2 & 3) * 48;
            b += (obj->timer2 & 3) * 48;
            c += (obj->timer2 & 3) * 48;
            d += (obj->timer2 & 3) * 48;
            uv[0] |= a;
            uv[2] |= b;
            uv[4] |= c;
            uv[6] |= d;
            data += 52;
        } while (--count);
        break;
    }
#else
    u8 *data;
    s16 count;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->timer = 10;
        obj->timer2 = 0;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 10;
            obj->timer2++;
            data = *(u8 **)((u8 *)obj + 0xA0);
            data += 4;
            count = *(u16 *)data;
            data += 4;
            do {
                {
                    s16 *uv = (s16 *)(data + 14);
                    s16 a, b, c, d;

                    a = uv[0] & 255;
                    uv[0] &= 0xFF00;
                    b = uv[4] & 255;
                    uv[4] &= 0xFF00;
                    c = uv[8] & 255;
                    uv[8] &= 0xFF00;
                    d = uv[12] & 255;
                    uv[12] &= 0xFF00;
                    if (obj->timer2 & 3) {
                        a -= 48;
                        b -= 48;
                        c -= 48;
                        d -= 48;
                    } else {
                        a += 144;
                        b += 144;
                        c += 144;
                        d += 144;
                    }
                    uv[0] |= a;
                    uv[4] |= b;
                    uv[8] |= c;
                    uv[12] |= d;
                }
                data += 40;
            } while (--count);
            data += 4;
            count = *(u16 *)data;
            data += 4;
            do {
                {
                    s16 *uv = (s16 *)(data + 26);
                    s16 a, b, c, d;

                    a = uv[0] & 255;
                    uv[0] &= 0xFF00;
                    b = uv[4] & 255;
                    uv[4] &= 0xFF00;
                    c = uv[8] & 255;
                    uv[8] &= 0xFF00;
                    d = uv[12] & 255;
                    uv[12] &= 0xFF00;
                    if (obj->timer2 & 3) {
                        a -= 48;
                        b -= 48;
                        c -= 48;
                        d -= 48;
                    } else {
                        a += 144;
                        b += 144;
                        c += 144;
                        d += 144;
                    }
                    uv[0] |= a;
                    uv[4] |= b;
                    uv[8] |= c;
                    uv[12] |= d;
                }
                data += 52;
            } while (--count);
        }
        break;
    case 2:
        data = *(u8 **)((u8 *)obj + 0xA0);
        data += 4;
        count = *(u16 *)data;
        data += 4;
        do {
            {
                s16 *uv = (s16 *)(data + 14);
                s16 a, b, c, d;

                a = uv[0] & 255;
                uv[0] &= 0xFF00;
                b = uv[4] & 255;
                uv[4] &= 0xFF00;
                c = uv[8] & 255;
                uv[8] &= 0xFF00;
                d = uv[12] & 255;
                uv[12] &= 0xFF00;
                a += (obj->timer2 & 3) * 48;
                b += (obj->timer2 & 3) * 48;
                c += (obj->timer2 & 3) * 48;
                d += (obj->timer2 & 3) * 48;
                uv[0] |= a;
                uv[4] |= b;
                uv[8] |= c;
                uv[12] |= d;
            }
            data += 40;
        } while (--count);
        data += 4;
        count = *(u16 *)data;
        data += 4;
        do {
            {
                s16 *uv = (s16 *)(data + 26);
                s16 a, b, c, d;

                a = uv[0] & 255;
                uv[0] &= 0xFF00;
                b = uv[4] & 255;
                uv[4] &= 0xFF00;
                c = uv[8] & 255;
                uv[8] &= 0xFF00;
                d = uv[12] & 255;
                uv[12] &= 0xFF00;
                if (obj->timer2 & 3) {
                    a -= 48;
                    b -= 48;
                    c -= 48;
                    d -= 48;
                } else {
                    a += 144;
                    b += 144;
                    c += 144;
                    d += 144;
                }
                uv[0] |= a;
                uv[4] |= b;
                uv[8] |= c;
                uv[12] |= d;
            }
            data += 52;
        } while (--count);
        break;
    }
#endif
}

/* Scroll the four polygon groups every five updates, then restore their U coordinates. */
void x04_ScrollPolys(Obj *obj) {
#ifdef VERSION_JP
    s16 a, b, c, d;
    u8 *data;
    s16 count;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->timer = 5;
        obj->timer2 = 0;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 5;
            obj->timer2++;
            data = *(u8 **)((u8 *)obj + 0xA0);
            count = *(u16 *)data;
            data += 4;
            do {
                u16 *uv = (u16 *)(data + 4);
                u16 t0 = uv[0], t1 = uv[2], t2 = uv[4];

                uv[0] = t0 & 0xFF00;
                uv[2] = t1 & 0xFF00;
                uv[4] = t2 & 0xFF00;
                a = t0 & 255;
                b = t1 & 255;
                c = t2 & 255;
                if (obj->timer2 & 3) {
                    a -= 48;
                    b -= 48;
                    c -= 48;
                } else {
                    a += 144;
                    b += 144;
                    c += 144;
                }
                uv[0] |= a;
                uv[2] |= b;
                uv[4] |= c;
                data += 40;
            } while (--count);
            count = *(u16 *)data;
            data += 4;
            do {
                u16 *uv = (u16 *)(data + 4);
                u16 t0 = uv[0], t1 = uv[2], t2 = uv[4], t3 = uv[6];

                uv[0] = t0 & 0xFF00;
                uv[2] = t1 & 0xFF00;
                uv[4] = t2 & 0xFF00;
                uv[6] = t3 & 0xFF00;
                a = t0 & 255;
                b = t1 & 255;
                c = t2 & 255;
                d = t3 & 255;
                if (obj->timer2 & 3) {
                    a -= 48;
                    b -= 48;
                    c -= 48;
                    d -= 48;
                } else {
                    a += 144;
                    b += 144;
                    c += 144;
                    d += 144;
                }
                uv[0] |= a;
                uv[2] |= b;
                uv[4] |= c;
                uv[6] |= d;
                data += 52;
            } while (--count);
        }
        break;
    case 2:
        data = *(u8 **)((u8 *)obj + 0xA0);
        count = *(u16 *)data;
        data += 4;
        do {
            u16 *uv = (u16 *)(data + 4);
            u16 t0 = uv[0], t1 = uv[2], t2 = uv[4];

            uv[0] = t0 & 0xFF00;
            uv[2] = t1 & 0xFF00;
            uv[4] = t2 & 0xFF00;
            a = t0 & 255;
            b = t1 & 255;
            c = t2 & 255;
            a += (obj->timer2 & 3) * 48;
            b += (obj->timer2 & 3) * 48;
            c += (obj->timer2 & 3) * 48;
            uv[0] |= a;
            uv[2] |= b;
            uv[4] |= c;
            data += 40;
        } while (--count);
        count = *(u16 *)data;
        data += 4;
        do {
            u16 *uv = (u16 *)(data + 4);
            u16 t0 = uv[0], t1 = uv[2], t2 = uv[4], t3 = uv[6];

            uv[0] = t0 & 0xFF00;
            uv[2] = t1 & 0xFF00;
            uv[4] = t2 & 0xFF00;
            uv[6] = t3 & 0xFF00;
            a = t0 & 255;
            b = t1 & 255;
            c = t2 & 255;
            d = t3 & 255;
            a += (obj->timer2 & 3) * 48;
            b += (obj->timer2 & 3) * 48;
            c += (obj->timer2 & 3) * 48;
            d += (obj->timer2 & 3) * 48;
            uv[0] |= a;
            uv[2] |= b;
            uv[4] |= c;
            uv[6] |= d;
            data += 52;
        } while (--count);
        break;
    }
#else
    /* Share three U coordinates across the triangle and quad loops. */
    s16 u0, u1, u2;
    u8 *data;
    s16 count;

    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->timer = 5;
        obj->timer2 = 0;
        break;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 5;
            obj->timer2++;
            data = *(u8 **)((u8 *)obj + 0xA0);
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    {
                        s16 *uv = (s16 *)(data + 14);
                        s16 b, c;

                        u0 = uv[0] & 255;
                        uv[0] &= 0xFF00;
                        b = uv[4] & 255;
                        uv[4] &= 0xFF00;
                        c = uv[8] & 255;
                        uv[8] &= 0xFF00;
                        if (obj->timer2 & 3) {
                            u0 -= 48;
                            u1 = b - 48;
                            u2 = c - 48;
                        } else {
                            u0 += 144;
                            u1 = b + 144;
                            u2 = c + 144;
                        }
                        uv[0] |= u0;
                        uv[4] |= u1;
                        uv[8] |= u2;
                    }
                    data += 32;
                } while (--count);
            }
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    {
                        s16 *uv = (s16 *)(data + 14);
                        s16 b, c, d;

                        u0 = uv[0] & 255;
                        uv[0] &= 0xFF00;
                        b = uv[4] & 255;
                        uv[4] &= 0xFF00;
                        c = uv[8] & 255;
                        uv[8] &= 0xFF00;
                        d = uv[12] & 255;
                        uv[12] &= 0xFF00;
                        if (obj->timer2 & 3) {
                            u0 -= 48;
                            u1 = b - 48;
                            u2 = c - 48;
                            d -= 48;
                        } else {
                            u0 += 144;
                            u1 = b + 144;
                            u2 = c + 144;
                            d += 144;
                        }
                        uv[0] |= u0;
                        uv[4] |= u1;
                        uv[8] |= u2;
                        uv[12] |= d;
                    }
                    data += 40;
                } while (--count);
            }
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    {
                        s16 *uv = (s16 *)(data + 22);
                        s16 b, c;

                        u0 = uv[0] & 255;
                        uv[0] &= 0xFF00;
                        b = uv[4] & 255;
                        uv[4] &= 0xFF00;
                        c = uv[8] & 255;
                        uv[8] &= 0xFF00;
                        if (obj->timer2 & 3) {
                            u0 -= 48;
                            u1 = b - 48;
                            u2 = c - 48;
                        } else {
                            u0 += 144;
                            u1 = b + 144;
                            u2 = c + 144;
                        }
                        uv[0] |= u0;
                        uv[4] |= u1;
                        uv[8] |= u2;
                    }
                    data += 40;
                } while (--count);
            }
            count = *(s32 *)data;
            data += 4;
            if (count) {
                do {
                    {
                        s16 *uv = (s16 *)(data + 26);
                        s16 b, c, d;

                        u0 = uv[0] & 255;
                        uv[0] &= 0xFF00;
                        b = uv[4] & 255;
                        uv[4] &= 0xFF00;
                        c = uv[8] & 255;
                        uv[8] &= 0xFF00;
                        d = uv[12] & 255;
                        uv[12] &= 0xFF00;
                        if (obj->timer2 & 3) {
                            u0 -= 48;
                            u1 = b - 48;
                            u2 = c - 48;
                            d -= 48;
                        } else {
                            u0 += 144;
                            u1 = b + 144;
                            u2 = c + 144;
                            d += 144;
                        }
                        uv[0] |= u0;
                        uv[4] |= u1;
                        uv[8] |= u2;
                        uv[12] |= d;
                    }
                    data += 52;
                } while (--count);
            }
        }
        break;
    case 2:
        data = *(u8 **)((u8 *)obj + 0xA0);
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                {
                    s16 *uv = (s16 *)(data + 14);
                    s16 a, b, c;

                    a = uv[0] & 255;
                    uv[0] &= 0xFF00;
                    b = uv[4] & 255;
                    uv[4] &= 0xFF00;
                    c = uv[8] & 255;
                    uv[8] &= 0xFF00;
                    a += (obj->timer2 & 3) * 48;
                    b += (obj->timer2 & 3) * 48;
                    c += (obj->timer2 & 3) * 48;
                    uv[0] |= a;
                    uv[4] |= b;
                    uv[8] |= c;
                }
                data += 32;
            } while (--count);
        }
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                {
                    s16 *uv = (s16 *)(data + 14);
                    s16 a, b, c, d;

                    a = uv[0] & 255;
                    uv[0] &= 0xFF00;
                    b = uv[4] & 255;
                    uv[4] &= 0xFF00;
                    c = uv[8] & 255;
                    uv[8] &= 0xFF00;
                    d = uv[12] & 255;
                    uv[12] &= 0xFF00;
                    a += (obj->timer2 & 3) * 48;
                    b += (obj->timer2 & 3) * 48;
                    c += (obj->timer2 & 3) * 48;
                    d += (obj->timer2 & 3) * 48;
                    uv[0] |= a;
                    uv[4] |= b;
                    uv[8] |= c;
                    uv[12] |= d;
                }
                data += 40;
            } while (--count);
        }
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                {
                    s16 *uv = (s16 *)(data + 22);
                    s16 a, b, c;

                    a = uv[0] & 255;
                    uv[0] &= 0xFF00;
                    b = uv[4] & 255;
                    uv[4] &= 0xFF00;
                    c = uv[8] & 255;
                    uv[8] &= 0xFF00;
                    a += (obj->timer2 & 3) * 48;
                    b += (obj->timer2 & 3) * 48;
                    c += (obj->timer2 & 3) * 48;
                    uv[0] |= a;
                    uv[4] |= b;
                    uv[8] |= c;
                }
                data += 40;
            } while (--count);
        }
        count = *(s32 *)data;
        data += 4;
        if (count) {
            do {
                {
                    s16 *uv = (s16 *)(data + 26);
                    s16 a, b, c, d;

                    a = uv[0] & 255;
                    uv[0] &= 0xFF00;
                    b = uv[4] & 255;
                    uv[4] &= 0xFF00;
                    c = uv[8] & 255;
                    uv[8] &= 0xFF00;
                    d = uv[12] & 255;
                    uv[12] &= 0xFF00;
                    a += (obj->timer2 & 3) * 48;
                    b += (obj->timer2 & 3) * 48;
                    c += (obj->timer2 & 3) * 48;
                    d += (obj->timer2 & 3) * 48;
                    uv[0] |= a;
                    uv[4] |= b;
                    uv[8] |= c;
                    uv[12] |= d;
                }
                data += 52;
            } while (--count);
        }
        break;
    }
#endif
}

extern s16 x04_scoreDigitMotions[][9];
extern s16 *x04_scoreDisplayMotions[];

/* Animate the six digits and the trailing display element, then release the slot. */
void x04_ScorePopupUpdate(ScoreDisplay *o) {
    s32 i;
    ScoreDigit *digit;
    s16 *motion;

    switch (o->obj.state) {
    case 0:
        if (--o->obj.timer == 0) {
            o->obj.state++;
        }
        break;
    case 1:
        if (!Obj_DispatchIfVisible(o)) {
            o->obj.state++;
        }
        for (i = 0; i < 6; i++) {
            s32 offset = o->display.slot * sizeof(ScorePopupSlot);
            ScoreDigit *column = (ScoreDigit *)g_ScorePopupPool + i;
            digit = (ScoreDigit *)(offset + (u32)column);
            switch (digit->active) {
            case 0:
            case 6:
                break;
            case 2:
            case 3:
                if (digit->speedY <= 0) {
                    digit->accelY = 0;
                }
                if (digit->endSpeedY <= 0) {
                    digit->endAccelY = 0;
                }
                /* fall through */
            case 1:
            case 4:
            case 5:
                digit->y -= digit->speedY;
                digit->endY -= digit->endSpeedY;
                digit->speedY += digit->accelY;
                digit->endSpeedY += digit->endAccelY;
                if (--digit->delay <= 0) {
                    motion = x04_scoreDigitMotions[digit->active];
                    digit->delay = *motion++;
                    digit->speedY = *motion++;
                    digit->accelY = *motion++;
                    digit->endSpeedY = *motion++;
                    digit->endAccelY = *motion;
                    digit->active++;
                }
                break;
            }
        }
        digit = (ScoreDigit *)&g_ScorePopupPool[o->display.slot] + 6;
        switch (digit->active) {
        case 0:
            break;
        case 1:
            if (--digit->delay <= 0) {
                o->display.motion = x04_scoreDisplayMotions[o->obj.subtype];
                digit->delay = 18;
                digit->active++;
            }
            break;
        case 2:
            motion = o->display.motion;
            digit->x += motion[0];
            digit->y += motion[1];
            digit->endX -= motion[0];
            digit->endY -= motion[1];
            o->display.motion = motion + 2;
            if (--digit->delay <= 0) {
                digit->delay = 30;
                digit->active++;
            }
            break;
        case 3:
            if (--digit->delay <= 0) {
                o->obj.state = 2;
            }
            break;
        }
        break;
    case 2:
        g_ScorePopupPool[o->display.slot].active = -1;
        o->obj.state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void x04_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
    ScoreDisplay *o;
    ScoreDigit *digit;
    s32 i, count;
    s16 pos, top;

    Score_Update(value);
    for (i = 7; i >= 0; i--) {
        if (g_ScorePopupPool[i].active == -1) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    o = Actor_AllocEffect();
    if (!o) {
        return;
    }
    o->obj.type = 0;
    o->obj.active = 1;
    o->obj.drawMode = 4;
    o->obj.model = sp_CommonEffectModel;
    o->obj.tpage = 21;
    o->obj.depth = 5;
    o->obj.x.w = (u32)x << 16;
    o->obj.y.w = (u32)y << 16;
    o->obj.z.w = (u32)z << 16;
    /* Keep these stores after the three coordinates. */
    *(volatile u16 *)&o->obj.animTimer = 0;
    *(volatile u16 *)&o->obj.timer = mode;
    *(volatile u16 *)&o->display.slot = i;
    o->display.digits[0] = value / 100000 % 10;
    o->display.digits[1] = value / 10000 % 10;
    o->display.digits[2] = value / 1000 % 10;
    o->display.digits[3] = value / 100 % 10;
    o->display.digits[4] = value / 10 % 10;
    o->display.digits[5] = value % 10;
    if (mode == 1) {
        o->display.mode = 0;
    } else {
        o->display.mode = 1;
    }
    if (value < 1000) {
        o->obj.subtype = 0;
    } else if (value < 10000) {
        o->obj.subtype = 1;
    } else if (value < 20000) {
        o->obj.subtype = 2;
    } else if (value < 50000) {
        o->obj.subtype = 3;
    } else {
        o->obj.subtype = 4;
    }
    o->display.clut = GetClut(528, 481);
    o->display.color = GetClut(528, 481 + o->obj.subtype);
    count = 0;
    pos = 0;
    top = 0;
    for (i = 0; i < 6; i++) {
        s32 offset = o->display.slot * sizeof(ScorePopupSlot);
        ScoreDigit *column = (ScoreDigit *)g_ScorePopupPool + i;
        digit = (ScoreDigit *)(offset + (u32)column);
        digit->active = 0;
        if (o->display.digits[i] || count) {
            digit->delay = count * 4 + 1;
            digit->active = 1;
            digit->x = pos * 100;
            digit->y = top * 100;
            digit->endX = (pos + 8) * 100;
            digit->endY = (top + 8) * 100;
            digit->speedY = 0;
            digit->accelY = 0;
            digit->endSpeedY = 0;
            digit->endAccelY = 0;
            pos += 8;
            count++;
        }
    }
    digit = (ScoreDigit *)&g_ScorePopupPool[o->display.slot] + 6;
    g_Pool214Stack[0] = g_HudDigitAnims;
    g_HudGaugeSpritePtr = g_HudGaugeSprites;
    digit->active = 1;
    digit->delay = (count << 2) | 1;
    digit->x = count * 400;
    digit->y = -3200;
    digit->endX = count * 400;
    digit->endY = -3200;
}
