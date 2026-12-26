#include "common.h"

extern u8 g_X17IntroSeen;

/* Check area exits and scroll the camera through the scripted transition. */
void x17_AreaExits(Obj *obj) {
    Obj *player = &g_Player;
    s16 *y;

    switch (obj->substate) {
    case 0:
        if (g_GameplayActive) {
            obj->substate++;
        }
        Camera_ClampTrackedPos(obj);
        ((Fix32 *)obj->originZ)->h.i = 0;
        break;
    case 1:
        g_InfoObjHandlers[obj->subtype](obj);
        switch (g_Area) {
        case 1:
#ifdef VERSION_JP
            if (sp_CameraZ > 400) {
#else
            if (sp_CameraZ > 180) {
#endif
                u8 *seen = &g_X17IntroSeen;
                if (*seen) {
                    Event_TryStart((u8 *)obj, 1, 1);
                } else {
                    *seen = 1;
                    player->state = 5;
                    player->substate = 0x41;
                    player->inView = 0;
                    player->substate2 = 0;
                    obj->substate = 3;
                }
#ifdef VERSION_JP
            } else if (sp_CameraZ < -260) {
#else
            } else if (sp_CameraZ < -89) {
#endif
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        case 2:
            if ((u32)((u16)player->x.h.i - 54) < 64) {
                player->pad9F[1] = 1;
                player->padA8[0] = 8;
                if (player->z.h.i > 0) {
                    Player_ApproachAxisBy3(86);
                    if (player->z.h.i > 90) {
                        Event_TryStart((u8 *)obj, 1, 1);
                        break;
                    }
                }
            }
            if ((u32)((u16)player->x.h.i - 528) < 64) {
                player->pad9F[1] = 1;
                player->padA8[0] = 8;
                if (player->z.h.i > 0) {
                    Player_ApproachAxisBy3(560);
                    if (player->z.h.i > 90) {
                        Event_TryStart((u8 *)obj, 1, 3);
                        break;
                    }
                }
            }
            if ((u32)((u16)player->x.h.i - 272) < 96) {
                if (player->z.h.i > 0) {
                    Player_ApproachAxisBy3(320);
                    if (player->z.h.i > 90) {
                        Event_TryStart((u8 *)obj, 1, 2);
                    }
                } else if (player->z.h.i < 0) {
                    Player_ApproachAxisBy3(320);
                    if (player->z.h.i < -90) {
                        Event_TryStart((u8 *)obj, 1, 0);
                    }
                }
            }
            break;
        case 3:
            if (sp_CameraX < 20 && sp_CameraY >= -59) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        case 4:
            if (sp_CameraX > 300 && sp_CameraY >= -59) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        case 5:
            if (sp_CameraX > 300 && sp_CameraY >= -64) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    case 3:
        y = &sp_CamPosY;
        if (--*y < ((s16 *)&obj->originX)[0]) {
            sp_CamPosY32 = (u32)((s16 *)&obj->originX)[0] << 16;
            *(s16 *)obj->pad48 = 30;
            obj->substate++;
        }
        break;
    case 4:
        if (--*(s16 *)obj->pad48 == -1) {
            *(s16 *)obj->pad48 = 60;
            obj->substate++;
        }
        break;
    case 5:
        if (--*(s16 *)obj->pad48 == -1) {
            g_NextStage = 17;
            g_NextArea = 2;
            g_NextEntry = 0;
            g_GameState.cameraTransitionFlag = 0;
            g_GameState.areaTransitionState = 3;
            obj->substate++;
        }
        /* fall through */
    case 6:
        if (g_GameState.areaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        y = &sp_CamPosY;
        if (++*y > ((s16 *)&obj->originX)[1]) {
            sp_CamPosY32 = (u32)((s16 *)&obj->originX)[1] << 16;
        }
        break;
    }
}
