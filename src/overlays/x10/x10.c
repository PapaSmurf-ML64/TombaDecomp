#include "common.h"

extern void (*g_AreaObjHandlers[])(Obj *);
extern u8 g_X10CameraEventPhase, g_HudHidden;

/* Run the current area callback and select an exit from the camera and player state. */
void x10_AreaExits(Obj *obj) {
    Obj *player = &g_Player;
    u8 state = obj->substate;

    switch (state) {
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
            obj->substate = state + 1;
        }
        Camera_TrackPlayerX((u8 *)obj);
        Camera_TrackPlayerY((u8 *)obj);
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_MovementDispatch((u8 *)obj);
        break;
    case 2:
#ifndef VERSION_JP
        if (g_Area == 8) {
            Camera_ClampTrackedPos(obj);
        } else {
            g_AreaObjHandlers[obj->subtype](obj);
        }
#else
        g_AreaObjHandlers[obj->subtype](obj);
#endif
        switch (g_Area) {
        case 0:
        case 4:
            if (player->slopeState == 2) {
                s16 *z = &sp_CameraZ;
                if (*z >= 90 && (u32)((u16)sp_CameraX - 1390) < 96) {
                    Player_ApproachAxisBy3(1438);
                    if (*z >= 136) {
                        Event_TryStart((u8 *)obj, 1, 0);
                    }
                }
            } else if (g_X10CameraEventPhase >= 2 && sp_CameraX >= 3211 && sp_CameraY >= -96) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
            break;
        case 1:
        case 5:
            if (g_PlayerAreaFlag == 2) {
                if (sp_CameraZ < -70) {
#ifdef VERSION_JP
                    if (sp_CameraX < 500) {
                        Event_TryStart((u8 *)obj, 1, 0);
                    } else if (sp_CameraX >= 801) {
                        Event_TryStart((u8 *)obj, 1, 1);
                    }
#else
                    if (sp_CameraX < 540) {
                        Event_TryStart((u8 *)obj, 1, 0);
                    } else if (sp_CameraX >= 781) {
                        Event_TryStart((u8 *)obj, 1, 1);
                    }
#endif
                }
            } else if (g_EvilPigsDefeated & 0x40) {
                if (sp_CameraX >= 1159 && sp_CameraY >= -369) {
                    Event_TryStart((u8 *)obj, 1, 2);
                }
            } else if (sp_CameraX > 1100) {
                g_PlayerXRef[1] = 1100;
            }
            break;
        case 2:
        case 6:
            if (sp_CameraX <= 128 && sp_CameraY >= -64 && Event_TryStart((u8 *)obj, 1, 0)) {
                g_HudHidden = 1;
            }
            break;
        case 3:
        case 7:
            if ((u32)((u16)sp_CameraX - 1343) < 64) {
                if (g_EvilPigsDefeated & 0x40) {
                    if ((u16)(sp_CameraY + 914) < 30) {
                        Event_TryStart((u8 *)obj, 1, 1);
                        break;
                    }
                } else if ((u16)(sp_CameraY + 1076) < 30) {
                    Event_TryStart((u8 *)obj, 1, 1);
                    break;
                }
            }
            if (sp_CameraX < 20 && sp_CameraY >= -1039) {
                Event_TryStart((u8 *)obj, 1, 0);
            } else if (sp_CameraX >= 1986) {
                if ((u16)(sp_CameraY + 1018) < 100) {
                    Event_TryStart((u8 *)obj, 1, 2);
                } else if (sp_CameraX >= 1991 && (u16)(sp_CameraY + 232) < 80) {
                    Event_TryStart((u8 *)obj, 1, 3);
                }
            }
            break;
        case 8:
            if (sp_CameraX < 58 && sp_CameraY >= -59) {
                if (g_EvilPigsDefeated & 0x40) {
                    Event_TryStart((u8 *)obj, 1, 1);
                } else {
                    Event_TryStart((u8 *)obj, 1, 0);
                }
            }
            break;
        }
        break;
    case 3:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Run the object update. */
void x10_RunObjUpdate(Obj *obj) {
    x10_AreaExits(obj);
}
