#include "common.h"
extern u8 g_FogClearPhase, g_EvClearTheFog, g_HudHidden;
extern void Camera_ApproachY(u8 *);
typedef struct { u8 pad[0x6C]; s8 unk6C, unk6D, unk6E, unk6F; } TurnA;
extern s16 sp_CamRotY;
extern void Camera_ApproachX(u8 *);
extern void Camera_AdvanceY(u8 *);
extern u8 g_PoolD4b[];
extern void (*g_SceneObjHandlers[])(u8 *);

extern s32 g_PopupEffectActive;
extern u8 g_EffectAltAnim[], g_EffectDefaultAnim[];
extern void info2_AreaTrigger2(void);
extern void x11_AreaExits(void);
extern void info2_AreaTrigger3(void);
extern void x16_AreaExits(void);
extern void info2_AreaTrigger4(void);
extern void x17_AreaExits(void);
extern void x13_ClampPlayerCoords(void);
extern void x18_AreaExits(void);
extern void AreaOverlay_Entry(void);
extern void info2_AreaNpcSelect(void);
extern void info2_AreaTrigger0(void);
extern void x05_AreaUpdate(void);
extern void info2_AreaTrigger1(void);

/* Update the camera speed from the player's state and facing. */
void Player_MovementSetup(u8 *o)
{
    Obj *player;

    if (g_InputLocked) {
        s32 v = *(s32 *)(o + 0x24);

        if (v != 0) {
            if (v > 0) *(s32 *)(o + 0x24) = v - 0x80;
            else *(s32 *)(o + 0x24) = v + 0x80;
        } else {
            o[0x71] = 0;
            o[0x72] = 0;
            o[0x73] = 0;
        }
        return;
    }
    player = &g_Player;
    switch ((s8)o[0x70]) {
    case 0:
        if (player->interactFlag) {
            o[0x70] = 5;
            if (!(player->dirFlags & 1)) {
                o[0x71] = 1;
                o[0x73] = 10;
            } else {
                o[0x71] = 0;
                ((s8 *)o)[0x73] = -10;
            }
        } else {
            switch (player->contactState) {
            case 2:
            case 3:
            case 5:
            case 6:
            case 8:
            case 9:
                o[0x70] = 1;
                if (player->dirFlags & 1) {
                    o[0x71] = 1;
                    o[0x73] = 10;
                } else {
                    o[0x71] = 0;
                    ((s8 *)o)[0x73] = -10;
                }
                break;
            }
        }
        break;
    case 1:
        if ((player->dirFlags & 1) != (s8)o[0x71]) {
            o[0x71] = player->dirFlags & 1;
            o[0x73] = -o[0x73];
        }
        {
            s32 *v = (s32 *)(o + 0x24);
            s32 reached;
            switch ((s8)o[0x71]) {
            case 0:
                if (((s8)o[0x73] << 8) < *v) {
                    *v -= 0x80;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x73] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x80;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) o[0x70] = 2;
        }
        /* fall through */
    case 2:
        switch (player->contactState) {
        case 0:
        case 1:
        case 4:
        case 7:
        case 10:
        case 11:
        case 12:
            o[0x70] = 3;
            o[0x71] = 0;
            break;
        case 2:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
            if ((player->dirFlags & 1) != (s8)o[0x71]) {
                o[0x70] = 1;
                o[0x71] = player->dirFlags & 1;
                o[0x73] = -o[0x73];
            }
            break;
        }
        break;
    case 3:
        {
            s32 v = *(s32 *)(o + 0x24);
            s32 stopped;

            if (v != 0) {
                if (v > 0) *(s32 *)(o + 0x24) = v - 0x80;
                else *(s32 *)(o + 0x24) = v + 0x80;
                stopped = 0;
            } else {
                o[0x71] = 0;
                o[0x72] = 0;
                o[0x73] = 0;
                stopped = 1;
            }
            if (stopped) o[0x70] = 0;
        }
        break;
    case 4:
        {
            s32 *v = (s32 *)(o + 0x24);
            s32 reached;
            switch ((s8)o[0x71]) {
            case 0:
                if (((s8)o[0x73] << 8) < *v) {
                    *v -= 0x80;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x73] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x80;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) o[0x70] = 0;
        }
        break;
    case 5:
        {
            s32 *v = (s32 *)(o + 0x24);
            s32 reached;
            switch ((s8)o[0x71]) {
            case 0:
                if (((s8)o[0x73] << 8) < *v) {
                    *v -= 0x80;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x73] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x80;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) o[0x70]++;
        }
        /* fall through */
    case 6:
        if (!player->interactFlag) o[0x70]++;
        break;
    case 7:
        {
            s32 v = *(s32 *)(o + 0x24);
            s32 stopped;

            if (v != 0) {
                if (v > 0) *(s32 *)(o + 0x24) = v - 0x80;
                else *(s32 *)(o + 0x24) = v + 0x80;
                stopped = 0;
            } else {
                o[0x71] = 0;
                o[0x72] = 0;
                o[0x73] = 0;
                stopped = 1;
            }
            if (stopped) o[0x70] = 0;
        }
        break;
    }
}

#ifdef VERSION_JP
#define CAM_PAD_UP   0x1000
#define CAM_PAD_DOWN 0x4000
#define CAM_PAD_LR   0x000C
#else
#define CAM_PAD_UP   0x0010
#define CAM_PAD_DOWN 0x0040
#define CAM_PAD_LR   0x0C00
#endif

/* Probably starts a left/right turn from the pad state (sp_PadPressed bits 0x10/0x40) via +0x6C..0x6F; returns 1 when nothing new was started. */
s32 Player_StartTurnFromPad(TurnA *o) {
    if ((sp_PadPressed & CAM_PAD_UP) && g_PlayerCamLock != 4) {
        if (o->unk6E == 1) return 1;
        if (o->unk6E == 0) {
            o->unk6C = 7;
            o->unk6E = 1;
            o->unk6D = 0;
            o->unk6F = -10;
        } else {
            o->unk6C = 7;
            o->unk6D = 0;
            o->unk6E = 0;
            o->unk6F = 0;
        }
        return 0;
    } else if (sp_PadPressed & CAM_PAD_DOWN) {
        if (o->unk6E == 2) return 1;
        if (o->unk6E == 0) {
            o->unk6C = 7;
            o->unk6D = 1;
            o->unk6E = 2;
            o->unk6F = 10;
        } else {
            o->unk6C = 7;
            o->unk6D = 1;
            o->unk6E = 0;
            o->unk6F = 0;
        }
        return 0;
    }
    return 1;
}

extern u8 g_DepthLayerCur, g_DepthLayerPrev;
extern void Camera_UpdateVerticalLook(u8 *, s32);

/* Update turn movement and apply the current stage's camera limits. */
void Player_MovementDispatch(u8 *o) {
    u8 *player = (u8 *)&g_Player;
    s32 moving;

    switch ((s8)o[0x6C]) {
    case 0:
        if (!g_GameplayActive) {
            break;
        }
        if (g_InputLocked) {
            o[0x6C] = 6;
            break;
        }
        if (!(player[0xA0] & 1) && player[0xA2] >= 2) {
            o[0x6C] = 8;
            o[0x6E] = 1;
            o[0x6D] = 0;
            ((s8 *)o)[0x6F] = -10;
            break;
        }
        if ((*(u32 *)(player + 0xA0) & 0xFF000002) == 0x02000000) {
            o[0x6C] = 4;
            o[0x6D] = 1;
            o[0x6E] = 2;
            o[0x6F] = 10;
            break;
        }
        switch (player[0x9E]) {
        case 0:
            if (player[0xA0] & 0x12) {
                if (g_PadHeld[0] & CAM_PAD_LR) {
                    if ((sp_PadPressed & CAM_PAD_UP) && g_PlayerCamLock != 4) {
                        if ((s8)o[0x6E] != 1) {
                            o[0x6C] = 7;
                            o[0x6E] = 1;
                            o[0x6D] = 0;
                            ((s8 *)o)[0x6F] = -10;
                        }
                    } else if (sp_PadPressed & CAM_PAD_DOWN) {
                        if ((s8)o[0x6E] != 2) {
                            o[0x6C] = 7;
                            o[0x6D] = 1;
                            o[0x6E] = 2;
                            o[0x6F] = 10;
                        }
                    }
                    Camera_UpdateVerticalLook(o, 0);
                } else if (player[0xA0] == 0x12) {
                    if (Player_StartTurnFromPad((TurnA *)o)) {
                        if (sp_CamRotY != 0) {
                            if (sp_CamRotY > 0) {
                                sp_CamRotY -= 2;
                                if (sp_CamRotY < 0) {
                                    sp_CamRotY = 0;
                                }
                            } else {
                                sp_CamRotY += 2;
                                if (sp_CamRotY > 0) {
                                    sp_CamRotY = 0;
                                }
                            }
                        }
                    }
                } else if (player[0xA0] & 0x10) {
                    {
                        s32 unchanged;

                        do {
                            if ((sp_PadPressed & CAM_PAD_UP) && g_PlayerCamLock != 4) {
                                if (!((TurnA *)o)->unk6E) {
                                    unchanged = 1;
                                    break;
                                }
                                ((TurnA *)o)->unk6C = 7;
                                ((TurnA *)o)->unk6D = 0;
                                ((TurnA *)o)->unk6E = 0;
                                ((TurnA *)o)->unk6F = 0;
                                unchanged = 0;
                                break;
                            } else if (sp_PadPressed & CAM_PAD_DOWN) {
                                if (((TurnA *)o)->unk6E == 2) {
                                    unchanged = 1;
                                    break;
                                }
                                if (!((TurnA *)o)->unk6E) {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6D = 1;
                                    ((TurnA *)o)->unk6E = 2;
                                    ((TurnA *)o)->unk6F = 10;
                                } else {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6D = 1;
                                    ((TurnA *)o)->unk6E = 0;
                                    ((TurnA *)o)->unk6F = 0;
                                }
                                unchanged = 0;
                                break;
                            }
                            unchanged = 1;
                        } while (0);
                        if (unchanged) {
                            if (sp_CamRotY != 0) {
                                if (sp_CamRotY > 0) {
                                    sp_CamRotY -= 2;
                                    if (sp_CamRotY < 0) {
                                        sp_CamRotY = 0;
                                    }
                                } else {
                                    sp_CamRotY += 2;
                                    if (sp_CamRotY > 0) {
                                        sp_CamRotY = 0;
                                    }
                                }
                            }
                        }
                    }
                } else if (player[0xA0] & 2) {
                    if (player[0xA0] & 1) {
                        break;
                    }
                    {
                        s32 unchanged;

                        do {
                            if ((sp_PadPressed & CAM_PAD_UP) && g_PlayerCamLock != 4) {
                                if (((TurnA *)o)->unk6E == 1) {
                                    unchanged = 1;
                                    break;
                                }
                                if (!((TurnA *)o)->unk6E) {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6E = 1;
                                    ((TurnA *)o)->unk6D = 0;
                                    ((TurnA *)o)->unk6F = -10;
                                } else {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6D = 0;
                                    ((TurnA *)o)->unk6E = 0;
                                    ((TurnA *)o)->unk6F = 0;
                                }
                                unchanged = 0;
                                break;
                            } else if (sp_PadPressed & CAM_PAD_DOWN) {
                                if (!((TurnA *)o)->unk6E) {
                                    unchanged = 1;
                                    break;
                                }
                                ((TurnA *)o)->unk6C = 7;
                                ((TurnA *)o)->unk6D = 1;
                                ((TurnA *)o)->unk6E = 0;
                                ((TurnA *)o)->unk6F = 0;
                                unchanged = 0;
                                break;
                            }
                            unchanged = 1;
                        } while (0);
                        if (unchanged) {
                            if (sp_CamRotY != 0) {
                                if (sp_CamRotY > 0) {
                                    sp_CamRotY -= 2;
                                    if (sp_CamRotY < 0) {
                                        sp_CamRotY = 0;
                                    }
                                } else {
                                    sp_CamRotY += 2;
                                    if (sp_CamRotY > 0) {
                                        sp_CamRotY = 0;
                                    }
                                }
                            }
                        }
                    }
                }
            } else if (g_PadHeld[0] & CAM_PAD_LR) {
                Player_StartTurnFromPad((TurnA *)o);
                Camera_UpdateVerticalLook(o, 0);
            } else {
                if (sp_CamRotY != 0) {
                    if (sp_CamRotY > 0) {
                        sp_CamRotY -= 2;
                        if (sp_CamRotY < 0) {
                            sp_CamRotY = 0;
                        }
                    } else {
                        sp_CamRotY += 2;
                        if (sp_CamRotY > 0) {
                            sp_CamRotY = 0;
                        }
                    }
                }
            }
            break;
        case 2:
            o[0x75] = o[0x6D];
            o[0x76] = o[0x6E];
            o[0x77] = o[0x6F];
            o[0x6C] = 1;
            o[0x6D] = 1;
            o[0x6F] = 10;
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
        default:
            if ((player[0xA0] & 0x12) || (g_PadHeld[0] & CAM_PAD_LR)) {
                Camera_UpdateVerticalLook(o, 1);
            } else {
                if (sp_CamRotY != 0) {
                    if (sp_CamRotY > 0) {
                        sp_CamRotY -= 2;
                        if (sp_CamRotY < 0) {
                            sp_CamRotY = 0;
                        }
                    } else {
                        sp_CamRotY += 2;
                        if (sp_CamRotY > 0) {
                            sp_CamRotY = 0;
                        }
                    }
                }
            }
            break;
        }
        break;
    case 1:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C] = 2;
            }
        }
        /* fall through */
    case 2:
        if (player[0x9E] != 2) {
            o[0x6C] = 3;
            o[0x6D] = o[0x75];
            o[0x6F] = o[0x77];
            if (!o[0x6F]) {
                o[0x6D] = 0;
            }
        }
        if (sp_CamRotY != 0) {
            if (sp_CamRotY > 0) {
                sp_CamRotY -= 2;
                if (sp_CamRotY < 0) {
                    sp_CamRotY = 0;
                }
            } else {
                sp_CamRotY += 2;
                if (sp_CamRotY > 0) {
                    sp_CamRotY = 0;
                }
            }
        }
        break;
    case 3:
        if (sp_CamRotY != 0) {
            if (sp_CamRotY > 0) {
                sp_CamRotY -= 2;
                if (sp_CamRotY < 0) {
                    sp_CamRotY = 0;
                }
            } else {
                sp_CamRotY += 2;
                if (sp_CamRotY > 0) {
                    sp_CamRotY = 0;
                }
            }
            moving = 1;
        } else {
            moving = 0;
        }
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached && !moving) {
                o[0x6C] = 0;
                o[0x6E] = o[0x76];
            }
        }
        break;
    case 4:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C]++;
            }
        }
        {
            s16 base = sp_CamPosY;
            s32 sum = base + sp_CamRotY;
            /* Separate signed bounds avoid reloading each one for subtraction. */
            s16 low = *(s16 *)(o + 0x30);

            if (sum < low) {
                sp_CamRotY = low - base;
            } else {
                s16 high = *(s16 *)(o + 0x32);

                if (sum > high) {
                    sp_CamRotY = high - base;
                }
            }
        }
        break;
    case 5:
        {
            s16 base = sp_CamPosY;
            s32 sum = base + sp_CamRotY;
            /* Separate signed bounds avoid reloading each one for subtraction. */
            s16 low = *(s16 *)(o + 0x30);

            if (sum < low) {
                sp_CamRotY = low - base;
            } else {
                s16 high = *(s16 *)(o + 0x32);

                if (sum > high) {
                    sp_CamRotY = high - base;
                }
            }
        }
        if (!player[0xA3]) {
            if (((player[0xA0] & 0x10) && (g_PadHeld[0] & CAM_PAD_DOWN)) ||
                g_DepthLayerCur > g_DepthLayerPrev) {
                o[0x6C] = 0;
            } else {
                o[0x6C] = 7;
                o[0x6D] = 0;
                o[0x6E] = 0;
                o[0x6F] = 0;
            }
        }
        break;
    case 6:
        {
            s32 v = *(s32 *)(o + 0x20);
            s32 moving, offsetMoving, stopped;

            if (v) {
                if (v > 0) {
                    v -= 0x100;
                } else {
                    v += 0x100;
                }
                *(s32 *)(o + 0x20) = v;
                moving = 1;
            } else {
                moving = 0;
            }
            /* Always update both components, even while turning. */
            if (sp_CamRotY != 0) {
                if (sp_CamRotY > 0) {
                    sp_CamRotY -= 2;
                    if (sp_CamRotY < 0) {
                        sp_CamRotY = 0;
                    }
                } else {
                    sp_CamRotY += 2;
                    if (sp_CamRotY > 0) {
                        sp_CamRotY = 0;
                    }
                }
                offsetMoving = 1;
            } else {
                offsetMoving = 0;
            }
            if (moving | offsetMoving) {
                stopped = 0;
            } else {
                o[0x6E] = 0;
                o[0x6F] = 0;
                stopped = 1;
            }
            if (stopped) {
                o[0x6C] = 10;
            }
        }
        break;
    case 7:
        Camera_UpdateVerticalLook(o, 0);
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C] = 0;
            }
        }
        break;
    case 8:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C]++;
            }
        }
        {
            s16 base = sp_CamPosY;
            s32 sum = base + sp_CamRotY;
            /* Separate signed bounds avoid reloading each one for subtraction. */
            s16 low = *(s16 *)(o + 0x30);

            if (sum < low) {
                sp_CamRotY = low - base;
            } else {
                s16 high = *(s16 *)(o + 0x32);

                if (sum > high) {
                    sp_CamRotY = high - base;
                }
            }
        }
        break;
    case 9:
        if (!player[0xA2]) {
            if ((player[0xA0] & 2) && (g_PadHeld[0] & CAM_PAD_UP)) {
                if (!(player[0xA0] & 1)) {
                    o[0x6C] = 0;
                }
            } else {
                o[0x6C] = 7;
                o[0x6D] = 1;
                o[0x6E] = 2;
                o[0x6F] = 10;
            }
        }
        break;
    case 10:
        if (!g_InputLocked) {
            /* The turn direction check reads this flag as a signed halfword. */
            if (!*(s16 *)&sp_FadeTarget ? g_DepthLayerCur > g_DepthLayerPrev : g_DepthLayerCur < g_DepthLayerPrev) {
                o[0x6D] = 1;
                o[0x6E] = 2;
                o[0x6F] = 10;
                o[0x6C]++;
            } else {
                o[0x6C] = 0;
            }
        }
        break;
    case 11:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C] = 0;
            }
        }
        break;
    }
    Stage_CopyAreaBound3ToObj((u16 *)o);
    switch (g_Stage) {
    case 0:
        x00_AdjustOffsetPosInArea(o);
        break;
    case 1:
    case 7:
        x01_LerpHeightSlopeSectionArea(o);
        break;
    case 3:
        x03_HeightProfile(o);
        break;
    }
    if (sp_CamPosY > *(s16 *)(o + 0x32)) {
        sp_CamPosY32 = *(s16 *)(o + 0x32) << 16;
    }
}

extern s16 sp_CamAngleZ;

/* Update the camera according to player state and clamp the player's position. */
void Camera_UpdateAndClamp(u8 *o) {
    Obj *player = &g_Player;
    u8 c;
    Obj *pl;

    if (!g_CameraLocked) {
        switch (g_PlayerContactState) {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            goto updateBoth;
        case 4:
            if (g_Stage == 10 || ((u8 *)player)[0xA9]) {
            updateBoth:
                Camera_TrackPlayerX(o);
                Camera_TrackPlayerY(o);
                o[0x3C] = o[0x3D] = 0;
            } else {
                if ((player->dirFlags & 1) != *(u16 *)(o + 0x58)) {
                    *(u16 *)(o + 0x58) = player->dirFlags & 1;
                    o[0x3C] = o[0x3D] = 0;
                }
                if (!o[0x3C]) Camera_TrackPlayerX(o);
                Camera_TrackPlayerY(o);
                o[0x3D] = 0;
            }
            break;
        case 3:
            if ((player->dirFlags & 1) != *(u16 *)(o + 0x58)) {
                *(u16 *)(o + 0x58) = player->dirFlags & 1;
                o[0x3D] = 0;
            }
            Camera_TrackPlayerX(o);
            if (!o[0x3D]) Camera_TrackPlayerY(o);
            break;
        case 1:
        case 2:
        case 5:
            if ((player->dirFlags & 1) != *(u16 *)(o + 0x58)) {
                *(u16 *)(o + 0x58) = player->dirFlags & 1;
                o[0x3C] = o[0x3D] = 0;
            }
            if (!o[0x3C]) Camera_TrackPlayerX(o);
            if (!o[0x3D]) Camera_TrackPlayerY(o);
            break;
        }
        (*(s16 **)(o + 0x38))[1] = g_PlayerZRef[1];
    }
    Player_MovementSetup(o);
    Player_MovementDispatch(o);
    sp_CamAngleZ = -*(s32 *)(o + 0x24) >> 6;
    c = g_Player.active;
    /* As in Camera_TrackAndClampPlayer, keep the player pointer separate from the class load. */
    pl = (Obj *)((u8 *)&g_PlayerXRef - 0x40);
#ifdef VERSION_JP
    if (c < 4) {
#else
    if (c < 4 || c == 7) {
#endif
        s16 v;
        s16 cx;
        s16 *q;
        cx = *(s16 *)(*(u8 **)(o + 0x34) + 2);
        q = g_PlayerXRef;
        v = cx - 0x90;
        if (q[1] < v) {
            q[1] = v;
        } else {
            v = cx + 0x90;
            if (v < q[1]) q[1] = v;
        }
        if (*(s32 *)&g_Stage == 0x2000E) {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x5C) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x5C;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x54) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x54;
            }
#endif
        } else {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x90) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x90;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x88) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x88;
            }
#endif
        }
    }
}

/* Probably the player's slide/stop step: decays speed +0x24 (clearing +0x71..0x73 at rest), +0x20 and sp_CamRotY toward zero (inlined Player_DecayOffset20/Camera_DecayPitchOffset); when both were already zero clears +0x6E/0x6F; then Camera_ApproachX and Camera_ApproachY. */
void Player_SlideStopStep(u8 *o) {
    s32 v;
    s32 a;
    s32 b;
    v = *(s32 *)(o + 0x24);
    if (v != 0) {
        if (v > 0) {
            *(s32 *)(o + 0x24) = v - 0x80;
        } else {
            *(s32 *)(o + 0x24) = v + 0x80;
        }
    } else {
        o[0x71] = 0;
        o[0x72] = 0;
        o[0x73] = 0;
    }
    v = *(s32 *)(o + 0x20);
    if (v != 0) {
        if (v > 0) {
            v -= 0x100;
        } else {
            v += 0x100;
        }
        *(s32 *)(o + 0x20) = v;
        a = 1;
    } else {
        a = 0;
    }
    if (sp_CamRotY != 0) {
        if (sp_CamRotY > 0) {
            sp_CamRotY -= 2;
            if (sp_CamRotY < 0) sp_CamRotY = 0;
        } else {
            sp_CamRotY += 2;
            if (sp_CamRotY > 0) sp_CamRotY = 0;
        }
        b = 1;
    } else {
        b = 0;
    }
    if (!(a | b)) {
        o[0x6E] = 0;
        o[0x6F] = 0;
    }
    Camera_ApproachX(o);
    Camera_ApproachY(o);
}

/* Probably the player's idle/recover step: decays sp_CamRotY by 2 and speed +0x24 by 0x80 toward zero (clearing +0x71..0x73 once stopped), then Camera_ApproachX and Camera_AdvanceY. */
void Player_IdleRecoverStep(u8 *o) {
    s32 v;
    if (sp_CamRotY != 0) {
        if (sp_CamRotY > 0) {
            sp_CamRotY -= 2;
            if (sp_CamRotY < 0) sp_CamRotY = 0;
        } else {
            sp_CamRotY += 2;
            if (sp_CamRotY > 0) sp_CamRotY = 0;
        }
    }
    v = *(s32 *)(o + 0x24);
    if (v != 0) {
        if (v > 0) {
            *(s32 *)(o + 0x24) = v - 0x80;
        } else {
            *(s32 *)(o + 0x24) = v + 0x80;
        }
    } else {
        o[0x71] = 0;
        o[0x72] = 0;
        o[0x73] = 0;
    }
    Camera_ApproachX(o);
    Camera_AdvanceY(o);
}

/* Probably the "near the camera target" check: clears +0x44, decays sp_CamRotY, runs Camera_TrackPlayerX/Camera_TrackPlayerY, then if the object is within range of the camera (sp_CameraX/sp_CameraY) or flagged in +0x44 sets +3 (unless g_FogClearPhase == 3 or g_EvClearTheFog == 0xFF) and clears g_HudHidden/A7/AA. */
void Camera_CheckNearTarget(u8 *o) {
    *(u16 *)(o + 0x44) = 0;
    if (sp_CamRotY != 0) {
        if (sp_CamRotY > 0) {
            sp_CamRotY -= 2;
            if (sp_CamRotY < 0) sp_CamRotY = 0;
        } else {
            sp_CamRotY += 2;
            if (sp_CamRotY > 0) sp_CamRotY = 0;
        }
    }
    Camera_TrackPlayerX(o);
    Camera_TrackPlayerY(o);
    if ((u16)(*(u16 *)(*(u8 **)(o + 0x34) + 2) - sp_CameraX + 0x8C) < 0x118 || (*(u16 *)(o + 0x44) & 3)) {
        if ((u16)(sp_CamPosY - *(u16 *)&sp_CameraY + 0xB4) < 0x168 || (*(u16 *)(o + 0x44) & 0xC)) {
            o[3] = 1;
            if (g_FogClearPhase == 3 || g_EvClearTheFog == 0xFF) {
                o[3] = 0;
            }
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
        }
    }
}

/* Variant of Camera_CheckNearTarget with a tighter range: also saves the camera position sp_CameraX32/16C into sp_CamTargetX/190 and uses Camera_ApproachX/Camera_ApproachY. */
void Camera_CheckNearTargetTight(u8 *o) {
    *(u16 *)(o + 0x44) = 0;
    if (sp_CamRotY != 0) {
        if (sp_CamRotY > 0) {
            sp_CamRotY -= 2;
            if (sp_CamRotY < 0) sp_CamRotY = 0;
        } else {
            sp_CamRotY += 2;
            if (sp_CamRotY > 0) sp_CamRotY = 0;
        }
    }
    sp_CamTargetX = sp_CameraX32;
    sp_CamTargetY = sp_CameraY32;
    Camera_ApproachX(o);
    Camera_ApproachY(o);
    if ((u16)(*(u16 *)(*(u8 **)(o + 0x34) + 2) - sp_CameraX + 0x40) < 0x80 || (*(u16 *)(o + 0x44) & 3)) {
        if ((u16)(sp_CamPosY - *(u16 *)&sp_CameraY + 0x5A) < 0xB4 || (*(u16 *)(o + 0x44) & 0xC)) {
            o[3] = 1;
            if (g_FogClearPhase == 3 || g_EvClearTheFog == 0xFF) {
                o[3] = 0;
            }
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
        }
    }
}

/* Probably the camera/player clamp step: runs Camera_TrackPlayerX/Camera_TrackPlayerY, then (player class < 4 or 7) keeps the player's x within +-0x90 of the camera target and its y above a stage-dependent limit. */
void Camera_TrackAndClampPlayer(u8 *o) {
    u8 c;
    Obj *pl;
    Camera_TrackPlayerX(o);
    Camera_TrackPlayerY(o);
    c = g_Player.active;
    pl = (Obj *)((u8 *)&g_PlayerXRef - 0x40); /* same as &g_Player; a different symbol stops GCC sharing the lui with the class load */
#ifdef VERSION_JP
    if (c < 4) {
#else
    if (c < 4 || c == 7) {
#endif
        s16 v;
        s16 cx;
        s16 *q;
        cx = *(s16 *)(*(u8 **)(o + 0x34) + 2);
        q = g_PlayerXRef;
        v = cx - 0x90;
        if (q[1] < v) {
            q[1] = v;
        } else {
            v = cx + 0x90;
            if (v < q[1]) q[1] = v;
        }
        if (*(s32 *)&g_Stage == 0x2000E) {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x5C) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x5C;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x54) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x54;
            }
#endif
        } else {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x90) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x90;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x88) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x88;
            }
#endif
        }
    }
}

typedef struct {
    u16 x, y;
    u8 mode, stage, area, entry;
} AreaTransition;

extern AreaTransition **g_StageAreaTransitions[];
#ifdef VERSION_JP
extern u8 g_JpStageStopBgmOnExit[];
#endif
extern s32 Camera_TurnQuarter(Obj *);

/* Keep each access based on the object so GCC reloads the pointer after stores. */
#define AREA_RECORD(obj) (*(AreaTransition **)((u8 *)(obj) + 0x68))

/* Apply an area transition and notify the current task when ready. */
void Area_ApplyTransition(Obj *obj)
{
    Obj *player = &g_Player;
    u16 *stage;

    if (g_GameState.paused) {
#ifdef VERSION_EU
        g_TransitionActive = 0;
#endif
        Camera_UpdateAndClamp((u8 *)obj);
        return;
    }
    switch (obj->substate2) {
    case 0:
        {
            s32 v = *(s32 *)((u8 *)obj + 0x24);
            s32 stopped = 1;
            s32 turnMoving;
            s32 offsetMoving;
            s32 idle;

            if (v) {
                if (v > 0) v -= 0x80;
                else v += 0x80;
                *(s32 *)((u8 *)obj + 0x24) = v;
                stopped = 0;
            } else {
                ((u8 *)obj)[0x71] = 0;
                ((u8 *)obj)[0x72] = 0;
                ((u8 *)obj)[0x73] = 0;
            }
            v = *(s32 *)((u8 *)obj + 0x20);
            if (v) {
                if (v > 0) v -= 0x100;
                else v += 0x100;
                *(s32 *)((u8 *)obj + 0x20) = v;
                turnMoving = 1;
            } else {
                turnMoving = 0;
            }
            if (sp_CamRotY != 0) {
                if (sp_CamRotY > 0) {
                    sp_CamRotY -= 2;
                    if (sp_CamRotY < 0) sp_CamRotY = 0;
                } else {
                    sp_CamRotY += 2;
                    if (sp_CamRotY > 0) sp_CamRotY = 0;
                }
                offsetMoving = 1;
            } else {
                offsetMoving = 0;
            }
            if (turnMoving | offsetMoving) {
                idle = 0;
            } else {
                ((u8 *)obj)[0x6E] = 0;
                ((u8 *)obj)[0x6F] = 0;
                idle = 1;
            }
            if (stopped & idle) obj->substate2++;
        }
        break;
    case 1:
        AREA_RECORD(obj) = &g_StageAreaTransitions[g_Stage][g_Area][g_AreaEntry];
        obj->substate3 = 0;
        obj->substate2++;
        *(u16 *)((u8 *)obj + 0x4C) = AREA_RECORD(obj)->x;
        *(u16 *)((u8 *)obj + 0x50) = AREA_RECORD(obj)->y;
        g_TransitionActive = 1;
        ((u8 *)obj)[0x3F] = AREA_RECORD(obj)->mode;
        if (((u8 *)obj)[0x3F] == 2) {
            g_TransitionActive = 0;
            obj->substate2 = 3;
            g_GameState.cameraTransitionFlag = 0;
            g_GameState.areaTransitionState = 3;
        } else if (((u8 *)obj)[0x3F] == 3) {
            g_TransitionActive = 0;
            obj->substate2 = 4;
        }
        stage = &g_NextStage;
        *stage = AREA_RECORD(obj)->stage;
        g_NextArea = AREA_RECORD(obj)->area;
        g_NextEntry = AREA_RECORD(obj)->entry;
#ifdef VERSION_JP
        if (g_JpStageStopBgmOnExit[*stage] != 0) Seq_PrepareStage(1);
#else
        if (*stage != g_Stage) Seq_PrepareStage(1);
#endif
        switch (g_Stage) {
        case 1:
            switch (g_Area) {
            case 2:
                if (g_NextArea == 4) {
                    player->inView = 1;
                    player->state = 5;
                    player->substate = 10;
                    player->substate2 = 0;
                    player->timer = 30;
                    player->dirFlags = 0;
                } else {
                    player->state = 5;
                    player->inView = 0;
                    player->substate = 0x40;
                    player->substate2 = 0;
                }
                break;
            case 4:
                if (g_NextArea != 2) {
                    player->state = 5;
                    player->inView = 0;
                    player->substate = 0x40;
                    player->substate2 = 0;
                }
                break;
            default:
                player->state = 5;
                player->inView = 0;
                player->substate = 0x40;
                player->substate2 = 0;
                break;
            }
            break;
        case 9:
            if (g_Area == 0) {
                if (*stage != 1) {
                    player->state = 5;
                    player->inView = 0;
                    player->substate = 0x40;
                    player->substate2 = 0;
                }
            } else {
                player->state = 5;
                player->inView = 0;
                player->substate = 0x40;
                player->substate2 = 0;
            }
            break;
        case 3:
            if (g_Area == 0 || g_Area == 4) {
                if (*stage != 9) {
                    player->state = 5;
                    player->inView = 0;
                    player->substate = 0x40;
                    player->substate2 = 0;
                }
            } else {
                player->state = 5;
                player->inView = 0;
                player->substate = 0x40;
                player->substate2 = 0;
            }
            break;
        case 4:
            if (!player->slopeState) {
                player->state = 5;
                player->substate = 0x41;
                player->substate2 = 0;
            }
            break;
        default:
            switch (sp_CurThread->exitRequest) {
            case 1:
            case 2:
                player->state = 5;
                player->inView = 0;
                player->substate = 0x41;
                player->substate2 = 0;
                break;
            case 4:
            case 5:
            case 6:
                player->state = 4;
                player->inView = 0;
                player->substate = 7;
                break;
            }
            break;
        }
        break;
    case 2:
        if (Camera_TurnQuarter(obj)) obj->substate2++;
        break;
    case 3:
        if (g_GameState.areaTransitionState != 1) break;
        /* fall through */
    case 4:
        sp_CurThread->exitRequest = 7;
        sp_CurThread->step = 0;
        break;
    }
}

#undef AREA_RECORD

extern void info_AreaEventUpdate(Obj *);
extern void info3_AreaUpdate(Obj *);
extern void x02_AreaExits(Obj *);

/* Route objects in the first six areas to the active overlay. */
void Area_Dispatch6(Obj *obj)
{
    switch (g_Area) {
    case 0:
        info_AreaEventUpdate(obj);
        break;
    case 3:
        info3_AreaUpdate(obj);
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        x02_AreaExits(obj);
        break;
    }
}

/* Dispatch on g_Area (probably current area/mode): 0/2 -> info2_AreaTrigger0, 1/3 -> x05_AreaUpdate (overlay code). */
void Area_DispatchSlot0(void) {
    switch (g_Area) {
    case 0:
    case 2:
        info2_AreaTrigger0();
        break;
    case 1:
    case 3:
        x05_AreaUpdate();
        break;
    }
}

/* Dispatch on g_Area (probably current area/mode): 0/2 -> info2_AreaTrigger1, 1/3 -> AreaOverlay_Entry (overlay code). */
void Area_DispatchSlot1(void) {
    switch (g_Area) {
    case 0:
    case 2:
        info2_AreaTrigger1();
        break;
    case 1:
    case 3:
        AreaOverlay_Entry();
        break;
    }
}

/* Dispatch on g_Area (probably current area/mode): 0 -> info2_AreaTrigger2, else x11_AreaExits (overlay code). */
void Area_DispatchSlot2(void) {
    if (g_Area == 0) {
        info2_AreaTrigger2();
    } else {
        x11_AreaExits();
    }
}

/* Dispatch on g_Area (probably current area/mode): 0 -> info2_AreaTrigger3, else x16_AreaExits (overlay code). */
void Area_DispatchSlot3(void) {
    if (g_Area == 0) {
        info2_AreaTrigger3();
    } else {
        x16_AreaExits();
    }
}

/* Dispatch on g_Area (probably current area/mode): 0 -> info2_AreaTrigger4, else x17_AreaExits (overlay code). */
void Area_DispatchSlot4(void) {
    if (g_Area == 0) {
        info2_AreaTrigger4();
    } else {
        x17_AreaExits();
    }
}

/* Dispatch on g_Area (probably current area/mode): 0 -> x13_ClampPlayerCoords, else x18_AreaExits (overlay code). */
void Area_DispatchSlot5(void) {
    if (g_Area == 0) {
        x13_ClampPlayerCoords();
    } else {
        x18_AreaExits();
    }
}

/* Dispatch on g_Area (probably current area/mode): 1 -> AreaOverlay_Entry, 0/2 -> info2_AreaNpcSelect (overlay code). */
void Area_DispatchSlot6(void) {
    switch (g_Area) {
    case 1:
        AreaOverlay_Entry();
        break;
    case 0:
    case 2:
        info2_AreaNpcSelect();
        break;
    }
}

extern void (*g_StageObjHandlers[])(u8 *);
extern s32 sp_ViewX32, sp_ViewY32, sp_ViewZ32, sp_ViewBiasX32, sp_ViewBiasY32, sp_CamOffsetY;
#ifdef VERSION_JP
extern u8 sp_DebugFreeCam, sp_CamFollowMode;
extern s32 sp_RandSeed;
#endif

/* Initialize the camera or run the stage callback and publish its coordinates. */
void Camera_UpdateController(u8 *obj) {
    u16 flags;

    switch (obj[4]) {
    case 0:
        obj[0x3C] = 0;
        obj[0x3D] = 0;
        obj[0x3E] = 0;
        flags = g_PlayerDirFlags;
        obj[3] = 0;
        obj[0x70] = 0;
        obj[0x71] = 0;
        obj[0x72] = 0;
        obj[0x73] = 0;
        obj[0x6C] = 10;
        obj[0x6D] = 0;
        obj[0x6E] = 0;
        obj[0x6F] = 0;
        obj[0x74] = 0;
        obj[0x75] = 0;
        obj[0x76] = 0;
        obj[0x77] = 0;
        sp_CamAngleZ = 0;
        *(u16 *)(obj + 0x58) = flags;
        obj[4]++;
        if (*(s32 *)&g_Stage == 6) {
            obj[4] = 2;
            SetGeomScreen(0x220);
            break;
        }
        if (*(s32 *)&g_Stage == 0x60009) {
            obj[4] = 2;
            g_BgColorR0 = 0;
            g_BgColorG0 = 0;
            g_BgColorB0 = 0;
            g_BgColorR1 = 0;
            g_BgColorG1 = 0;
            g_BgColorB1 = 0;
            break;
        }
        SetGeomScreen(0x220);
        break;
    case 1:
        g_StageObjHandlers[g_Stage](obj);
        Camera_SetMatrix(obj);
        goto publish;
    case 2:
        g_StageObjHandlers[g_Stage](obj);
    publish:
        sp_ViewX32 = *(s32 *)(obj + 8);
        sp_ViewY32 = *(s32 *)(obj + 12);
        sp_ViewZ32 = *(s32 *)(obj + 16);
        sp_ViewBiasY32 = sp_CamOffsetY + sp_ViewY32;
        sp_ViewBiasX32 = *(s32 *)(obj + 8);
        break;
#ifdef VERSION_JP
    case 3:
        switch (obj[5]) {
        case 0:
            g_Player.active = 5;
            g_Player.state = 5;
            g_Player.inView = 0;
            g_Player.substate = 0x40;
            obj[5]++;
            break;
        case 1:
            if (g_PadHeld[0] & 0x10) {
                obj[5]++;
                sp_CamFollowMode = 2;
            }
            break;
        case 2:
            if (g_PadHeld[1] & 0x20) {
                obj[5]++;
            }
            break;
        case 3:
            if (sp_CurBufIdx == 0) {
                sp_CamFollowMode = 1;
                sp_FrameCount = 0;
                sp_RandSeed = 0x45;
                obj[5]++;
            }
            break;
        case 4:
            if (sp_CurBufIdx == 0) {
                sp_CamFollowMode = 0;
                obj[5]++;
            }
            break;
        case 5:
            if (g_PadHeld[0] & 0x10) {
                obj[5]++;
            }
            break;
        case 6:
            sp_CamFollowMode = 2;
            break;
        }
        sp_ViewX32 = *(s32 *)(obj + 8);
        sp_ViewY32 = *(s32 *)(obj + 12);
        sp_ViewZ32 = *(s32 *)(obj + 16);
        sp_ViewBiasY32 = sp_CamOffsetY + sp_ViewY32;
        sp_ViewBiasX32 = *(s32 *)(obj + 8);
        if (sp_DebugFreeCam == 0) {
            obj[4] = 1;
            obj[5] = 0;
        }
        break;
#endif
    }
}


/* Scaled table lookup of g_CamScrollMode (8.8 fixed, wrapped by 360); result
   *567/4096, biased by -20 when positive, +20 otherwise. */
s32 Math_CameraAngleBias(void) {
    s32 t = g_CamScrollMode;
    s32 v = g_SinTable[(t >> 8) / 360] * 567 >> 12;
    if (t > 0) {
        v -= 20;
    } else {
        v += 20;
    }
    return (s16)v;
}

/* Table lookup g_SinTable[(g_CamScrollMode >> 8) / 360] scaled by 1027/4096 (probably a sine/angle table). */
s32 Math_CameraAngleSin(void) {
    return (g_SinTable[(g_CamScrollMode >> 8) / 360] * 1027) >> 12;
}

