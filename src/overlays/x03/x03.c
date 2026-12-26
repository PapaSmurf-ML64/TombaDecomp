#include "common.h"

typedef struct {
    u8 pad[0x32];
    s16 limit;
    Fix32 *position;
} X03Profile;

/* Interpolate the vertical limit along each area's horizontal profile. */
void x03_HeightProfile(u8 *obj) {
    X03Profile *profile = (X03Profile *)obj;
    s16 x = profile->position->h.i;
    u16 area = g_Area;

    if (area == 0 || area == 4) {
        if (x < 250) {
            profile->limit = -120;
        } else if (x <= 440) {
            profile->limit = (s16)(x - 250) * -248 / 190 - 120;
        } else if (x <= 1284) {
            profile->limit = (s16)(x - 440) * -245 / 844 - 368;
        } else if (x < 1888) {
            profile->limit = (s16)(x - 1284) * -108 / 603 - 613;
        } else if (x <= 2500) {
            profile->limit = (s16)(x - 1888) * -279 / 612 - 721;
        } else {
            profile->limit = -1000;
        }
    } else if (area == 1 || area == 5) {
        if (x < 3108) {
            profile->limit = -1050;
        } else if (x <= 3370) {
            profile->limit = (s16)(x - 3108) * -130 / 262 - 1050;
        } else if (x <= 3649) {
            profile->limit = (s16)(x - 3370) * -182 / 279 - 1180;
        } else if (x <= 4030) {
            profile->limit = (s16)(x - 3649) * -238 / 381 - 1362;
        } else if (x <= 4273) {
            profile->limit = (s16)(x - 4030) * 170 / 243 - 1600;
        } else if (x <= 4711) {
            profile->limit = (s16)(x - 4273) * -470 / 438 - 1430;
        } else if (x <= 4995) {
            profile->limit = (s16)(x - 4711) * -270 / 284 - 1900;
        } else if (x <= 5447) {
            profile->limit = (s16)(x - 4995) * -145 / 452 - 2170;
        } else {
            profile->limit = -2315;
        }
    } else if (area == 2) {
        if (x <= 600) {
            profile->limit = -360;
        } else if (x <= 900) {
            profile->limit = (s16)(x - 600) * -150 / 300 - 360;
        } else if (x <= 1000) {
            profile->limit = (s16)(x - 900) * -70 / 100 - 510;
        } else if (x <= 1600) {
            profile->limit = (s16)(x - 1000) * -30 / 600 - 580;
        } else {
            profile->limit = -610;
        }
    }
}

extern u8 g_EvWhereDidIComeFrom, g_EvTheFamousDigger, g_EvMasterOfTheSkies, g_EvWhatsAFunga, g_DrinkForGrownupsSub;

/* Run the area callback, check exits and handle player transitions. */
void x03_AreaUpdate(Obj *obj) {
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
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_MovementDispatch((u8 *)obj);
        break;
    case 2:
        g_AreaObjHandlers[obj->subtype](obj);
        /* Retain a separate transition pointer for each area. */
        switch (g_Area) {
        case 0:
        case 4: {
            u16 *transition = &g_AreaEntry;

            switch (*transition) {
            case 0:
                if (sp_CameraX < 20 && sp_CameraY >= -89) {
                    if (g_DrinkForGrownupsSub) {
                        Event_TryStart((u8 *)obj, 1, 0);
                    }
                } else if (sp_CameraX < 167 && sp_CameraZ < -90) {
                    Event_TryStart((u8 *)obj, 1, 1);
                } else if (sp_CameraX >= 3009 && sp_CameraY >= -1161) {
                    Event_TryStart((u8 *)obj, 1, 2);
                }
                if (g_EvWhatsAFunga == 0xFF && (u32)((u16)sp_CameraX - 1912) < 24 &&
                    (u16)(sp_CameraY + 1386) < 16) {
                    g_PlayerCamLock = 1;
                    g_PlayerCarryTimer = 10;
                    if (sp_CameraZ > 0) {
                        Player_ApproachAxisBy3(1924);
                    }
                }
                break;
            case 4:
                if (g_EvWhereDidIComeFrom != 0xFF) {
                    Audio_InvalidateAndRestart(31, 0);
                }
                *transition = 0;
                break;
            default:
                g_AreaEntry = 0;
                break;
            }
            break;
        }
        case 1:
        case 5: {
            u16 *transition = &g_AreaEntry;
            u8 *event;

            if (!*transition) {
                if (g_PlayerAreaFlag) {
                    if ((u32)((u16)sp_CameraX - 3244) < 96) {
                        Player_ApproachAxisBy3(3292);
                    } else if ((u32)((u16)sp_CameraX - 4829) < 96) {
                        Player_ApproachAxisBy3(4877);
                    } else if ((u32)((u16)sp_CameraX - 5467) < 96) {
                        Player_ApproachAxisBy3(5515);
                    }
                }
                if (g_PlayerAreaFlag == 2 && (u32)((u16)sp_CameraX - 4218) < 64 &&
                    (u16)(sp_CameraY + 1934) < 32) {
                    Player_ApproachAxisBy3(4250);
                }
                if (g_EvTheFamousDigger == 0xFF && (u32)((u16)sp_CameraX - 3186) < 20 &&
                    (u16)(sp_CameraY + 1598) < 16) {
                    g_PlayerCamLock = 1;
                    g_PlayerCarryTimer = 12;
                    if (sp_CameraZ > 0) {
                        Player_ApproachAxisBy3(3196);
                    }
                }
                if ((u32)((u16)sp_CameraX - 4257) < 16 && (u16)(sp_CameraY + 1460) < 16) {
                    g_PlayerCamLock = 1;
                    if (sp_CameraZ > 0) {
                        Player_ApproachAxisBy3(4265);
                        if (sp_CameraZ > 80) {
                            obj->substate = 6;
                            g_Player.active = 5;
                            g_Player.state = 5;
                            g_Player.inView = 0;
                            g_Player.substate = 64;
                            g_InputLocked = 1;
                            break;
                        }
                    }
                }
                event = &g_EvMasterOfTheSkies;
                if (*event == 2) {
                    *event = 3;
                    Sound_KeyOffAll();
                    Seq_PrepareStage(1);
                    obj->substate = 4;
                    g_GameState.areaTransitionState = 3;
                    g_InputLocked = 1;
                    break;
                }
                if (!sp_CameraZ && sp_CameraX < 2965 && sp_CameraY >= -1157) {
                    Event_TryStart((u8 *)obj, 1, 0);
                } else if (sp_CameraY < -2438) {
                    if ((u32)((u16)sp_CameraX - 5430) < 53 && sp_CameraZ > 0) {
                        Player_ApproachAxisBy3(5456);
                        if (sp_CameraZ > 45) {
                            Event_TryStart((u8 *)obj, 1, 1);
                        }
                    }
                } else if (sp_CameraY >= -2359 && (u32)((u16)sp_CameraX - 5438) < 29 &&
                           sp_CameraZ >= -89) {
                    Player_ApproachAxisBy3(5453);
                    if (sp_CameraZ >= -44) {
                        Event_TryStart((u8 *)obj, 1, 2);
                    }
                }
            } else {
                *transition = 0;
            }
            break;
        }
        case 2: {
            u16 *transition = &g_AreaEntry;

            if (!*transition) {
                if (sp_CameraX < 34) {
                    if ((u16)(sp_CameraY + 365) < 32) {
                        Event_TryStart((u8 *)obj, 1, 0);
                    }
                } else if (sp_CameraX >= 2816 && sp_CameraY >= -1221) {
                    Event_TryStart((u8 *)obj, 1, 1);
                } else if (sp_CameraY < -1840 && (u32)((u16)sp_CameraX - 1459) < 192) {
                    Event_TryStart((u8 *)obj, 1, 2);
                }
            } else {
                *transition = 0;
            }
            break;
        }
        case 3: {
            u16 *transition = &g_AreaEntry;

            switch (*transition) {
            case 0:
                if (sp_CameraX < 32 && (u16)(sp_CameraY + 616) < 32) {
                    Event_TryStart((u8 *)obj, 1, 0);
                }
                break;
            case 1:
                *transition = 0;
                break;
            }
            break;
        }
        }
        break;
    case 3:
        g_AreaObjHandlers[obj->subtype](obj);
        break;
    case 4:
        if (g_GameState.areaTransitionState == 1) {
            obj->substate++;
            sp_MainState = 1;
            sp_MovieId = 6;
            sp_FadeLevel = 2;
            Sound_StopAll();
            Thread_Open(1, Movie_Thread);
        }
        break;
    case 5:
        if (!sp_MainState) {
            obj->subtype = 1;
            obj->substate = 3;
            g_AreaEntry = 3;
            g_TransitionActive = 1;
        }
        break;
    case 6: {
        s16 *y = &g_PlayerY;

        *y -= 2;
        g_PlayerZ -= 2;
        if (g_PlayerZ < 0) {
            g_PlayerZ = 0;
        }
        if (*y < -1934) {
            *y = -2030;
            g_Player.inView = 1;
#ifndef VERSION_JP
            g_Player.active = 2;
#endif
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate++;
        }
        Camera_UpdateAndClamp((u8 *)obj);
        break;
    }
    case 7:
        if (g_PlayerY >= -1927) {
            g_Player.active = 1;
            g_PlayerZ = 0;
            g_InputLocked = 0;
            obj->substate = 2;
        }
        Camera_UpdateAndClamp((u8 *)obj);
        break;
    }
}

/* Run the object update. */
void x03_RunObjUpdate(Obj *obj) {
    x03_AreaUpdate(obj);
}

typedef struct {
    u8 pad[3];
    u8 count;
    void *part[88];
    u8 copied;
} X03PartList;

typedef struct {
    u8 count;
    u8 pad[3];
    s32 offset[1];  /* File contains count offsets. */
} X03PartFile;

void x03_CyclePalettes(u8 *ctx);

/* Select visible model columns and update the area-specific graphics. */
void x03_SelectVisModelColsUpdate(X03PartList *list, X03PartFile *file) {
    u8 count = file->count;
    s32 *offsets = file->offset;
    s16 start, end, i;
    TileRect rect;

    switch (g_Area) {
    case 0:
    case 4:
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 320) / 80;
            end = start + 8;
        } else {
            s32 delta = Math_CameraAngleBias() + 320;
            start = (sp_ViewLeft + delta) / 80;
            end = start + 9;
        }
        if (start < 0) {
            start = 0;
        }
        if (end >= count) {
            end = count - 1;
        }
        for (i = start; i <= end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    case 1:
    case 5:
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft - 2600) / 80;
            end = start + 8;
        } else {
            s32 delta = Math_CameraAngleBias() - 2600;
            start = (sp_ViewLeft + delta) / 80;
            end = start + 9;
        }
#ifndef VERSION_JP
        if (sp_ViewLeft > 4800) {
            start--;
        }
#endif
        if (start < 0) {
            start = 0;
        }
        if (end >= count) {
            end = count - 1;
        }
        for (i = start; i <= end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    case 2:
        start = (sp_ViewLeft + Math_CameraAngleBias()) / 80;
        for (i = 0; i < 11; i++) {
            if (start + i >= count) {
                break;
            }
            if (start + i >= 0) {
                list->part[i] = (u8 *)file + offsets[start + i];
                list->count++;
            }
        }
        x03_CyclePalettes((u8 *)list);
        break;
    case 3:
#ifndef VERSION_JP
        if ((g_EvilPigsDefeated & 2) && !list->copied) {
            rect.x = 160;
            rect.y = 480;
            rect.w = 16;
            rect.h = 32;
            MoveImage(&rect, 144, 480);
            rect.x = 640;
            rect.y = 0;
            rect.w = 64;
            rect.h = 224;
            MoveImage(&rect, 128, 256);
            list->copied++;
        }
#endif
        start = (sp_ViewLeft + Math_CameraAngleBias()) / 80;
        for (i = 0; i < 11; i++) {
            if (start + i >= count) {
                break;
            }
            if (start + i >= 0) {
                list->part[i] = (u8 *)file + offsets[start + i];
                list->count++;
            }
        }
        break;
    }
}

extern u16 x03_palTable0[][16], x03_palTable1[][16], x03_palTable2[][16], x03_palTable3[][16];
extern u16 x03_palTable4[][16], x03_palTable5[][16], x03_palTable6[][16];
extern u8 x03_palIndex0[], x03_palIndex1[], x03_palIndex2[], x03_palIndex3[];
extern u8 x03_palIndex4[], x03_palIndex5[], x03_palIndex6[];

/* Advance seven independent palette sequences every eight ticks. */
void x03_CyclePalettes(u8 *ctx) {
    s16 rect[4];
#ifdef VERSION_JP
#define X03_PAL_BASE 0x105
#else
#define X03_PAL_BASE 0x165
#endif

    if (sp_FrameCount & 7) return;

    rect[0] = 240;
    rect[1] = 490;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, x03_palTable4[x03_palIndex4[ctx[X03_PAL_BASE + 4]]]);
    if (++ctx[X03_PAL_BASE + 4] >= 22) ctx[X03_PAL_BASE + 4] = 0;

    rect[0] = 240;
    rect[1] = 491;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, x03_palTable5[x03_palIndex5[ctx[X03_PAL_BASE + 5]]]);
    if (++ctx[X03_PAL_BASE + 5] >= 16) ctx[X03_PAL_BASE + 5] = 0;

    rect[0] = 240;
    rect[1] = 501;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, x03_palTable6[x03_palIndex6[ctx[X03_PAL_BASE + 6]]]);
    if (++ctx[X03_PAL_BASE + 6] >= 16) ctx[X03_PAL_BASE + 6] = 0;

    rect[0] = 144;
    rect[1] = 480;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, x03_palTable0[x03_palIndex0[ctx[X03_PAL_BASE + 0]]]);
    if (++ctx[X03_PAL_BASE + 0] >= 14) ctx[X03_PAL_BASE + 0] = 0;

    rect[0] = 144;
    rect[1] = 481;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, x03_palTable1[x03_palIndex1[ctx[X03_PAL_BASE + 1]]]);
    if (++ctx[X03_PAL_BASE + 1] >= 16) ctx[X03_PAL_BASE + 1] = 0;

    rect[0] = 144;
    rect[1] = 482;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, x03_palTable2[x03_palIndex2[ctx[X03_PAL_BASE + 2]]]);
    if (++ctx[X03_PAL_BASE + 2] >= 18) ctx[X03_PAL_BASE + 2] = 0;

    rect[0] = 144;
    rect[1] = 483;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, x03_palTable3[x03_palIndex3[ctx[X03_PAL_BASE + 3]]]);
    if (++ctx[X03_PAL_BASE + 3] >= 20) ctx[X03_PAL_BASE + 3] = 0;
#undef X03_PAL_BASE
}

extern s16 x03_scoreDigitMotions[][9];
extern s16 *x03_scoreDisplayMotions[];

/* Animate the six digits and the trailing display element, then release the slot. */
void x03_ScorePopupUpdate(ScoreDisplay *o) {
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
                    motion = x03_scoreDigitMotions[digit->active];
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
                o->display.motion = x03_scoreDisplayMotions[o->obj.subtype];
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
void x03_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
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

extern void *x03_subtypeAnims[];

/* Select the sprite animation by subtype and progress, then update or release it. */
void x03_SelectSpriteAnimSubtypeProg(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u8 state;
        s32 subtype;

#ifdef VERSION_JP
        if (g_Area >= 4) {
#else
        if (g_EvilPigsDefeated & 2) {
#endif
            obj->subtype += 2;
        }
        state = ((volatile Obj *)obj)->state;
        ((volatile Obj *)obj)->tpage = 8;
        subtype = obj->subtype;
        obj->renderFlags = 0;
        ((volatile Obj *)obj)->state = state + 1;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x03_subtypeAnims[subtype];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        if (Obj_DispatchIfVisible(obj) != 0) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
