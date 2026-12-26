#include "common.h"

/* Interpolate the height for each sloped section of the current area. */
void x01_LerpHeightSlopeSectionArea(u8 *obj) {
    s16 x = (*(Fix32 **)(obj + 0x34))->h.i;

    if (g_Area == 0) {
        if (x < 1697) {
            ((Fix32 *)(obj + 0x30))->h.i = x * 170 / 1696 - 170;
        } else if (x < 2628) {
            ((Fix32 *)(obj + 0x30))->h.i = 0;
        } else if (x < 2728) {
            x -= 2628;
            x = x * -290 / 99;
            ((Fix32 *)(obj + 0x30))->h.i = x;
        } else {
            ((Fix32 *)(obj + 0x30))->h.i = -290;
        }
    } else if (g_Area == 1) {
        if (g_EvilPigsDefeated & 1) {
            ((Fix32 *)(obj + 0x30))->h.i = -237;
        }
    } else if (g_Area == 2) {
        if (g_EvWhatsUnderwater == 255) {
            if (x < 280) {
                ((Fix32 *)(obj + 0x30))->h.i = -258;
            } else if (x < 320) {
                x -= 280;
                ((Fix32 *)(obj + 0x30))->h.i = x * 208 / 40 - 258;
            } else if (x < 1809) {
                ((Fix32 *)(obj + 0x30))->h.i = -50;
            } else if (x < 1842) {
                x -= 1809;
                ((Fix32 *)(obj + 0x30))->h.i = x * -208 / 33 - 50;
            } else {
                ((Fix32 *)(obj + 0x30))->h.i = -258;
            }
        }
    } else if (g_Area == 3) {
        if (x < 900) {
            ((Fix32 *)(obj + 0x30))->h.i = -418;
        } else if (x < 1141) {
            x -= 900;
            ((Fix32 *)(obj + 0x30))->h.i = x * -155 / 240 - 418;
        } else if (x < 1401) {
            ((Fix32 *)(obj + 0x30))->h.i = -573;
        } else if (x < 1741) {
            x -= 1400;
            ((Fix32 *)(obj + 0x30))->h.i = x * -127 / 340 - 573;
        } else if (x < 2061) {
            ((Fix32 *)(obj + 0x30))->h.i = -700;
        } else if (x < 2371) {
            x -= 2060;
            ((Fix32 *)(obj + 0x30))->h.i = x * 160 / 310 - 700;
        } else if (x < 2800) {
            x -= 2370;
            ((Fix32 *)(obj + 0x30))->h.i = x * 28 / 390 - 540;
        }
    } else if (g_Area == 4) {
        if (x < 1761) {
            ((Fix32 *)(obj + 0x30))->h.i = -710;
        } else if (x < 2216) {
            x -= 1760;
            ((Fix32 *)(obj + 0x30))->h.i = x * 230 / 455 - 710;
        }
    }
}

extern u8 g_EvWhereBarrelRolls;

/* Run the area callback, check exits and manage the timed player transitions. */
void x01_AreaUpdate(Obj *obj) {
    switch (obj->substate) {
    case 0: {
        u8 *flag = &g_TransitionActive;

        if (*flag) {
            if (Player_DecaySpeed24((u8 *)obj) & Player_DecayOffset20AndClear((u8 *)obj)) {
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
        *(u8 *)&obj->model = 0;
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_MovementDispatch((u8 *)obj);
        break;
    case 2:
        g_AreaObjHandlers[obj->subtype](obj);
        /* Separate transition pointers keep the address local to each area. */
        switch (g_Area) {
        case 0: {
            u16 *transition = &g_AreaEntry;

            if (*transition == 0) {
                if (sp_CameraX >= 2926 && sp_CameraY < -470) {
                    Stage_MarkCurrentAreaFlag();
                    g_Area = 1;
                    *transition = 0;
                } else if (sp_CameraX >= 2928 && sp_CameraY >= -280) {
                    if (g_EvSaveTheDwarves) {
                        Event_TryStart((u8 *)obj, 1, 1);
                    }
                } else if (sp_CameraX < 117 && sp_CameraY >= -199) {
                    Event_TryStart((u8 *)obj, 1, 0);
                }
            } else {
                *transition = 0;
            }
            break;
        }
        case 1: {
            u16 *transition = &g_AreaEntry;

            if (*transition == 0) {
                if (sp_CameraX < 2925) {
                    g_Area = 0;
                    Stage_MarkCurrentAreaFlag();
                    *transition = 0;
                } else if (sp_CameraX >= 4251 && sp_CameraY >= -377) {
                    Event_TryStart((u8 *)obj, 1, 2);
                } else if (g_EvSaveTheDwarves && g_PlayerAreaFlag == 2 &&
                           (u32)((u16)sp_CameraX - 4143) < 96) {
                    Player_ApproachAxisBy3(4191);
                    if (sp_CameraZ >= 81) {
                        Event_TryStart((u8 *)obj, 1, 1);
                    }
                }
            } else {
                *transition = 0;
            }
            break;
        }
        case 2: {
            u16 *transition = &g_AreaEntry;

            if (*transition == 0) {
                if (sp_CameraX < 101) {
                    Event_TryStart((u8 *)obj, 1, 0);
                } else if (sp_CameraX >= 1913 && sp_CameraY >= -454) {
                    Event_TryStart((u8 *)obj, 1, 1);
                } else if (g_EvWhereBarrelRolls && sp_CameraX >= 1763 && (u16)(sp_CameraY + 70) < 30) {
                    Event_TryStart((u8 *)obj, 1, 2);
                }
            } else {
                *transition = 0;
            }
            break;
        }
        case 3: {
            u16 *transition;
            u16 phase;

            transition = &g_AreaEntry;
            phase = *transition;

            switch (phase) {
            case 0:
                if (sp_CameraY < -1500 && (u32)((u16)sp_CameraX - 1295) < 96 && g_PlayerAreaFlag) {
                    Player_ApproachAxisBy3(1343);
                } else if (g_EvCivilizationMachine == 255 && (u32)((u16)sp_CameraX - 1692) < 19 &&
                           sp_CameraY >= -669) {
                    obj->substate = 4;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
#ifndef VERSION_JP
                    g_BucketEquipped = 0;
#endif
                    g_PlayerControlMode = 0;
                    g_Player.active = 5;
                    g_PlayerState = 5;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                } else if (sp_CameraX < 382 && sp_CameraY >= -399) {
                    Event_TryStart((u8 *)obj, 1, 0);
                } else if (sp_CameraX >= 2044 && sp_CameraY >= -659) {
                    Event_TryStart((u8 *)obj, 1, 1);
                } else if (sp_CameraX >= 2081) {
                    g_AreaEntry = 2;
                }
                break;
            case 1:
                *transition = 0;
                break;
            case 2:
                if (sp_CameraX < 2080) {
                    *transition = 0;
                } else if (sp_CameraX >= 2891 && sp_CameraY >= -469) {
                    Event_TryStart((u8 *)obj, 1, (u8)phase);
                }
                break;
            default:
                g_AreaEntry = 0;
                break;
            }
            break;
        }
        case 4: {
            u16 *transition = &g_AreaEntry;

            if (*transition == 0) {
                if ((u32)g_AdventurePoints >= 1000000 && g_EvTheFlowerTower &&
                    (u32)((u16)sp_CameraX - 2908) < 32) {
                    g_PlayerCarryTimer = 8;
                    g_PlayerCamLock = 33;
                    if (sp_CameraZ >= 2177) {
                        Player_ApproachAxisBy3(2924);
                        if (sp_CameraZ >= 2257) {
                            obj->substate = 8;
                            g_PlayerState = 5;
                            g_PlayerInView = 0;
                            g_PlayerSubstate = 65;
                            g_PlayerSubstate2 = 0;
                            break;
                        }
                    }
                }
                if (sp_CameraX >= 4011 && sp_CameraY >= -459) {
                    Event_TryStart((u8 *)obj, 1, 0);
                    break;
                }
                if ((u32)((u16)sp_CameraX - 1838) < 32 && sp_CameraZ >= 2177) {
                    Player_ApproachAxisBy3(1854);
                    if (sp_CameraZ >= 2197) {
                        Event_TryStart((u8 *)obj, 1, 2);
                        break;
                    }
                }
                if ((u32)((u16)sp_CameraX - 2856) < 128 && sp_CameraZ < 2176) {
                    Player_ApproachAxisBy3(2920);
                    if (sp_CameraZ < 2060) {
                        Event_TryStart((u8 *)obj, 1, 1);
                    }
                }
                if (sp_CameraZ < 2170) {
                    s16 *cameraY = &sp_CamPosY;

                    *cameraY += 2;
                    if (*cameraY > ((Fix32 *)&obj->originX)->h.i) {
                        *cameraY = ((Fix32 *)&obj->originX)->h.i;
                    }
                }
            } else {
                *transition = 0;
            }
            break;
        }
        }
        break;
    case 3:
        if (!g_InputLocked) {
            g_AreaObjHandlers[obj->subtype](obj);
        }
        break;
    case 4: {
        u8 *step = &g_Player.substate2;

        if (*step == 2) {
            common_SetHudAnimAndLatch(&g_Player, 1, 0);
            g_PlayerState = 5;
            g_PlayerSubstate = 65;
            *step = 0;
            g_PlayerDirFlags = 1;
            if (g_GameState.evWhatIsThis == 255) {
                obj->substate = 6;
                *(s16 *)&obj->pad48[2] = 0;
            } else {
                obj->substate++;
            }
        }
        Camera_TrackAndClampPlayer((u8 *)obj);
        break;
    }
    case 5:
        Anim_Tick(&g_Player);
        /* Using both views reloads player X after the step in cases 5 and 6. */
        g_PlayerXRef[1]--;
        if (g_Player.xRef->h.i < 1710) {
            obj->substate++;
            Audio_InvalidateAndRestart(24, 0);
            *(s16 *)&obj->pad48[2] = 340;
        }
        Camera_TrackAndClampPlayer((u8 *)obj);
        break;
    case 6:
        if (*(s16 *)&obj->pad48[2] == 0) {
            Anim_Tick(&g_Player);
            g_PlayerXRef[1]--;
            if (g_Player.xRef->h.i < 1660) {
                obj->substate++;
                common_SetHudAnimAndLatch(&g_Player, 0, 0);
                *(s16 *)&obj->pad48[2] = 60;
            }
            Camera_TrackAndClampPlayer((u8 *)obj);
        } else {
            (*(s16 *)&obj->pad48[2])--;
        }
        break;
    case 7:
        g_PlayerInView = 0;
        if (--*(s16 *)&obj->pad48[2] == -1) {
            Event_TryStart((u8 *)obj, 1, 3);
            obj->substate = 3;
            g_InputLocked = 0;
        }
        break;
    case 8:
        *(s16 *)obj->pad48 = 60;
        obj->substate++;
        break;
    case 9:
        if (--*(s16 *)obj->pad48 == -1) {
            g_NextStage = 13;
            g_NextArea = 0;
            g_NextEntry = 0;
            g_GameState.cameraTransitionFlag = 0;
            g_GameState.areaTransitionState = 3;
            obj->substate++;
        }
        /* fall through */
    case 10: {
        s16 *cameraY;

        if (g_GameState.areaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        cameraY = &sp_CamPosY;
        *cameraY -= 2;
        if (*cameraY < *(s16 *)&obj->originX) {
            sp_CamPosY32 = *(s16 *)&obj->originX << 16;
        }
        break;
    }
    }
}

/* Run the object update. */
void x01_RunObjUpdate(Obj *obj) {
    x01_AreaUpdate(obj);
}
