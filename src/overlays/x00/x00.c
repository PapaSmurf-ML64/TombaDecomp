#include "common.h"

/* Adjust the offset by position in area one or by a flag in area five. */
void x00_AdjustOffsetPosInArea(u8 *obj) {
    s16 delta;

    if (g_Area == 1) {
        delta = (*(Fix32 **)(obj + 0x34))->h.i - 2376;
        if ((u16)delta > 104) {
            if (delta >= 0) *(s16 *)(obj + 0x32) = -340;
        } else if (delta) {
            *(s16 *)(obj + 0x32) += delta * -190 / 104;
        }
    } else if (g_Area == 5 && g_EvWhatsUnderwater == 255) {
        *(s16 *)(obj + 0x32) = -84;
    }
}

extern u8 g_X00FogIntroSeen, g_AreaTransitionState;

typedef struct {
    u8 unk0, returning, unk2, callback;
    u8 unk4, unk5, phase;
    u8 pad7[0x14 - 7];
    s32 step;
    u8 pad18[0x2C - 0x18];
    s16 low, high;
    u8 pad30[4];
    Fix32 *position;
    u8 pad38[0x40 - 0x38];
    s16 savedLow, savedHigh;
    u8 pad44[4];
    s16 delay;
    u8 pad4A[0x70 - 0x4A];
    u8 flags[4];
} X00Pan;

/* Trigger the area-zero event and pan out and back in timed phases. */
void x00_TriggerAreaZeroEventPan(X00Pan *pan) {
    Obj *player = &g_Player;
    Obj *child;

    switch (pan->phase) {
    case 0:
        Camera_UpdateAndClamp((u8 *)pan);
        if (g_Area != 0) break;
        if (player->x.h.i >= pan->high) player->x.h.i = pan->high;
        if (!g_GameState.paused && player->x.h.i >= 1182 && player->y.h.i < -231) {
            g_FogClearPhase = 1;
            pan->phase++;
            Audio_StartUncachedEntry(2, 0, 1);
#ifndef VERSION_JP
            if (!g_X00FogIntroSeen) {
                child = ObjPool10_Alloc();
                if (child) {
                    child->active = 1;
                    child->type = 13;
                    child->subtype = 1;
                    if (!g_PlayerTempFlags[3]) {
                        g_InputLocked = 1;
                        g_EventLocked = 1;
                        g_PlayerControlMode = 0;
                        child->inView = 0;
                    } else {
                        child->inView = 1;
                    }
                    g_X00FogIntroSeen = 1;
                }
            }
#endif
        }
        break;
    case 1:
        Camera_UpdateAndClamp((u8 *)pan);
        if (player->x.h.i >= pan->high) player->x.h.i = pan->high;
        if (!g_GameState.paused) {
            if ((g_AbilityFlags & 1) && g_PlayerTempFlags[0] == 3) {
                player->dirFlags = 0;
                pan->high = 1326;
                pan->step = 1 << 16;
                pan->delay = 0;
                g_InputLocked = 1;
                g_EventLocked = 1;
                Sound_KeyOffAll();
                Seq_PrepareStage(1);
                Movie_SeekAndStartCd(2);
                pan->phase++;
            } else if (player->x.h.i < 1182) {
                g_FogClearPhase = 2;
                pan->phase--;
            }
        }
        break;
    case 2:
        if (pan->delay) {
            pan->delay--;
            break;
        }
        pan->position->w += pan->step;
        if (pan->step > 0) {
            if (pan->position->h.i > pan->high) {
                pan->position->w = pan->high << 16;
                pan->step = 0;
            }
        } else {
            if (pan->position->h.i < pan->low) {
                pan->position->w = pan->low << 16;
                pan->step = 0;
            }
        }
        Player_MovementDispatch((u8 *)pan);
        if (!pan->step) {
            if (!pan->returning) {
                g_PlayerTempFlags[0] = 4;
                pan->phase = 4;
                pan->high = 1454;
                pan->step = 2 << 16;
                pan->delay = 120;
            } else {
                g_HudHidden = 0;
                g_InputLocked = 0;
                g_EventLocked = 0;
                pan->low = 160;
                pan->high = pan->savedHigh;
                pan->phase++;
            }
        }
        break;
    case 3:
        pan->callback = 0;
        pan->phase = 0;
        break;
    case 4:
        if (pan->delay) {
            if (--pan->delay < 80) {
                pan->position->w += pan->step;
                if (pan->step > 0) {
                    if (pan->position->h.i > pan->high) {
                        pan->position->w = pan->high << 16;
                        pan->step = 0;
                    }
                } else {
                    if (pan->position->h.i < pan->low) {
                        pan->position->w = pan->low << 16;
                        pan->step = 0;
                    }
                }
            }
            if (pan->delay == 60) {
                g_AreaTransitionState = 3;
                g_CameraTransitionFlag = 1;
            }
        } else {
            g_FogClearPhase = 3;
            g_PlayerTempFlags[0] = 0;
            sp_FadeLevel = 2;
            Sound_StopAll();
            pan->phase++;
            sp_MainState = 1;
            sp_MovieId = 2;
            Thread_Open(1, Movie_Thread);
        }
        break;
    case 5:
        if (!sp_MainState) {
            pan->high = 1326;
            sp_FadeLevel = 0;
            /* Scalar stores keep both resets ahead of the phase flags. */
            *(s32 *)pan->position = 1326 << 16;
            *(s32 *)((u8 *)pan + 0x14) = 0;
            g_AreaTransitionState = 4;
            g_CameraTransitionFlag = 0;
            pan->phase = 2;
            pan->low = 1216;
            pan->step = -65536;
            pan->returning = 1;
            Seq_StartStageDefault();
            Audio_InvalidateAndRestart(2, 0);
        }
        break;
    }
}

extern void (*x00_panCallbacks[])(X00Pan *);
extern u8 x00_areaObjFlags[];

/* Update area callbacks, camera limits and exits for the current phase. */
void x00_AreaUpdate(X00Pan *obj) {
    switch (obj->unk5) {
    case 0:
        obj->savedHigh = obj->high;
        obj->savedLow = obj->low;
        obj->high = 1200;
        obj->returning = 0;
        obj->flags[0] = 0;
        obj->flags[1] = 0;
        obj->flags[2] = 0;
        obj->flags[3] = 0;
        obj->unk5++;
        /* fall through */
    case 1: {
        u8 *flag = &g_TransitionActive;

        if (*flag) {
            if (Player_DecaySpeed24((u8 *)obj) & Player_DecayOffset20AndClear((u8 *)obj)) {
                *flag = 0;
            }
        } else {
            obj->callback = 1;
            obj->unk5++;
            if (g_FogClearPhase == 3 || g_EvClearTheFog == 255) {
                obj->callback = 0;
                obj->high = obj->savedHigh;
            } else if (g_FogClearPhase == 1) {
                g_FogClearPhase = 2;
            }
        }
        break;
    }
    case 2:
        if (g_GameplayActive) obj->unk5++;
        Camera_TrackPlayerX((u8 *)obj);
        *((u8 *)obj + 0x3C) = 0;
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_MovementDispatch((u8 *)obj);
        break;
    case 3:
        obj->unk5 = x00_areaObjFlags[g_Area];
        obj->phase = 0;
        break;
    case 4: {
        u16 *transition;

        x00_panCallbacks[obj->callback](obj);
        transition = &g_AreaEntry;
        switch (*transition) {
        case 0:
        case 1:
#ifdef VERSION_JP
            if (g_EvTheCuteWitch && g_PlayerAreaFlag == 2 && (u32)((u16)sp_CameraX - 1012) < 48) {
                Player_ApproachAxisBy3(1036);
                if (sp_CameraZ >= 46) {
                    if (Event_TryStart((u8 *)obj, 2, 2)) {
                        obj->unk5 = 8;
                    }
                    break;
                }
            }
            if (sp_CameraX >= 1186 && sp_CameraY >= -60) {
                if (Event_TryStart((u8 *)obj, 2, 0)) {
                    obj->unk5 = 8;
                    obj->phase = 0;
                }
            } else if (obj->callback != 1 && sp_CameraX >= 1261 && sp_CameraY < -149) {
#else
            if (g_EvTheCuteWitch && g_PlayerAreaFlag == 2 && (u32)((u16)sp_CameraX - 1024) < 24) {
                Player_ApproachAxisBy3(1036);
                if (sp_CameraZ >= 46) {
                    if (Event_TryStart((u8 *)obj, 2, 2)) {
                        g_Player.scale = 1;
                        obj->unk5 = 8;
                    }
                    break;
                }
            }
            if (sp_CameraX >= 1186 && sp_CameraY >= -60) {
                if (Event_TryStart((u8 *)obj, 2, 0)) {
                    g_Player.scale = 1;
                    obj->unk5 = 8;
                    obj->phase = 0;
                }
            } else if (obj->callback != 1 && sp_CameraX >= 1261 && sp_CameraY < -149) {
#endif
                g_Area = 1;
                Stage_MarkCurrentAreaFlag();
                obj->unk5++;
                obj->phase = 0;
            }
            break;
        case 2:
            if (g_EvFamiliarMansion == 1) Audio_InvalidateAndRestart(28, 0);
            *transition = 0;
            break;
        default:
            g_AreaEntry = 0;
            break;
        }
        break;
    }
    case 5:
        g_AreaEntry = 0;
        x00_panCallbacks[obj->callback](obj);
        if (sp_CameraX < 1260) {
            obj->unk5--;
            obj->phase = 0;
            g_Area = 0;
            Stage_MarkCurrentAreaFlag();
        } else if (sp_CameraX >= 2630 && sp_CameraY >= -290) {
            if (Event_TryStart((u8 *)obj, 2, 0)) obj->unk5 = 8;
        } else if (sp_CameraX >= 2525 && sp_CameraY < -399) {
            g_Area = 2;
            obj->unk5++;
        } else if (g_Info3ToX00Trigger == 1 && sp_CameraX >= 2360 && sp_CameraY >= -100) {
            if (Event_TryStart((u8 *)obj, 2, 1)) {
#ifndef VERSION_JP
                g_Player.scale = 1;
#endif
                obj->unk5 = 8;
            }
        }
        break;
    case 6:
        Camera_UpdateAndClamp((u8 *)obj);
        if (sp_CameraY < -749) {
            g_AreaEntry = 2;
            obj->unk5++;
        } else if (sp_CameraX < 2524) {
            g_Area = 1;
            Stage_MarkCurrentAreaFlag();
            obj->unk5--;
        }
        break;
    case 7:
        Camera_UpdateAndClamp((u8 *)obj);
        if (sp_CameraY < -1369 && sp_CameraZ == 450 && sp_CameraX < 2188) {
            if (Event_TryStart((u8 *)obj, 2, 1)) {
                obj->unk5 = 8;
                obj->phase = 0;
            }
        } else if (sp_CameraY >= -749) {
            g_AreaEntry = 0;
            obj->unk5--;
        }
        break;
    case 8:
        Area_ApplyTransition((Obj *)obj);
        break;
    case 9:
        x00_panCallbacks[obj->callback](obj);
        if (g_GameState.paused) break;
        if (sp_CameraX < 120) {
            if (Event_TryStart((u8 *)obj, 2, 0)) obj->unk5 = 8;
        } else if ((u16)(sp_CameraX - 240) < 60) {
            if (sp_CameraY >= -64 && !g_EventFlags[4]) {
                g_InputLocked = 1;
                Seq_PrepareStage(1);
                g_AreaTransitionState = 3;
                g_CameraTransitionFlag = 0;
                obj->unk5 = 11;
            }
        } else if (sp_CameraX >= 400) {
            if (Event_TryStart((u8 *)obj, 2, 1)) obj->unk5 = 8;
        }
        break;
    case 10:
        x00_panCallbacks[obj->callback](obj);
        if (sp_CameraX < 41 && sp_CameraY >= -294) {
            if (Event_TryStart((u8 *)obj, 2, 0)) {
                obj->unk5 = 8;
                obj->phase = 0;
            }
        } else if (g_InvKeyToOlPond) {
            if (sp_CameraX >= 884 && sp_CameraY >= -359) {
                if (Event_TryStart((u8 *)obj, 2, 1)) obj->unk5 = 8;
            }
#ifdef VERSION_JP
        } else if (sp_CameraX >= 883) {
#else
        } else if (g_PlayerControlMode != 3 && sp_CameraX >= 883) {
#endif
            g_PlayerXRef[1] = 883;
        }
        break;
    case 11:
        if (g_AreaTransitionState == 1) {
            g_EventFlags[4] = 255;
            sp_FadeLevel = 2;
            Sound_StopAll();
            obj->unk5++;
            sp_MainState = 1;
            sp_MovieId = 4;
            Thread_Open(1, Movie_Thread);
        }
        break;
    case 12:
        if (!sp_MainState) {
            sp_FadeLevel = 0;
            g_AreaTransitionState = 4;
            Seq_StartStageDefault();
            obj->unk5++;
        }
        break;
    case 13:
        if (!g_AreaTransitionState) {
            g_InputLocked = 0;
            g_HudHidden = 0;
            g_EventLocked = 0;
            obj->unk5 = 9;
        }
        break;
    }
}

/* Choose the area-three path by position or run the default update. */
void x00_ChooseAreaThreePathPos(Obj *obj) {
    if (g_Area == 3) {
        switch (obj->substate) {
        case 0:
            if (g_GameplayActive) obj->substate++;
            Camera_TrackAndClampPlayer((u8 *)obj);
            break;
        case 1:
            if (sp_CameraY < -219 && sp_CameraX >= 299) {
                Event_TryStart((u8 *)obj, 2, 1);
            } else if (sp_CameraX >= 343 && sp_CameraY >= -56) {
                Event_TryStart((u8 *)obj, 2, 0);
            }
            Camera_TrackAndClampPlayer((u8 *)obj);
            break;
        case 2:
            Area_ApplyTransition(obj);
            break;
        }
    } else {
        x00_AreaUpdate((X00Pan *)obj);
    }
}

typedef struct {
    u8 pad[3];
    u8 count;
    void *part[1];
} X00PartList;

typedef struct {
    u8 count;
    u8 pad[3];
    s32 offsets[1];
} X00PartFile;

/* Append visible model columns for the current area. */
void x00_AppendModelColumns(X00PartList *list, X00PartFile *file) {
    u8 count = file->count;
    s32 *offsets = file->offsets;
    s16 start, end, i;

    /* Computing end in each branch keeps the division tails shared. */
    switch (g_Area) {
    case 0:
        if (g_TransitionActive) {
            start = (sp_ViewLeft + 140) / 80;
            end = start + 8;
        } else if (!g_CamScrollMode) {
#ifdef VERSION_JP
            start = (sp_ViewLeft + 140) / 80;
#else
            start = (sp_ViewLeft + 100) / 80;
#endif
            end = start + 8;
        } else {
#ifdef VERSION_JP
            start = (sp_ViewLeft + Math_CameraAngleBias() + 140) / 80;
#else
            start = (sp_ViewLeft + Math_CameraAngleBias() + 100) / 80;
#endif
            end = start + 8;
        }
        if (start <= 0) start = 1;
        if (end >= count) end = count - 1;
        for (i = start; i <= end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    case 1:
        if (g_TransitionActive) {
            start = (sp_ViewLeft + 60) / 80;
            end = start + 9;
        } else if (!g_CamScrollMode) {
#ifdef VERSION_JP
            start = (sp_ViewLeft + 140) / 80;
            end = start + 8;
#else
            start = (sp_ViewLeft + 60) / 80;
            end = start + 9;
#endif
        } else {
#ifdef VERSION_JP
            start = (sp_ViewLeft + Math_CameraAngleBias() + 140) / 80;
            end = start + 8;
#else
            start = (sp_ViewLeft + Math_CameraAngleBias() + 60) / 80;
            end = start + 9;
#endif
        }
        if (start <= 0) start = 1;
        if (end >= count) end = count - 1;
        for (i = start; i <= end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    case 2:
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 140) / 80;
            end = start + 8;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() + 140) / 80;
            end = start + 8;
        }
        if (start <= 0) start = 1;
        if (end > 41) end = 41;
        for (i = start; i <= end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
#ifdef VERSION_JP
        start = ((s16)sp_ViewBottom + 1400) / 80;
#else
        start = ((s16)sp_ViewBottom + 1360) / 80;
#endif
        if (start < 0) start = 0;
        start += 42;
        end = start + 7;
        if (end >= count) end = count - 1;
        for (i = start; i <= end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
#ifdef VERSION_JP
    case 4:
        for (i = 0; i < count; i++) {
            list->part[i] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    case 5:
        for (i = 0; i < count; i++) {
            list->part[i] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
#else
    case 4:
    case 5:
        /* The original leaves the append range unset on the all-parts path. */
        if (g_TransitionActive) {
            for (i = 0; i < count; i++) {
                list->part[i] = (u8 *)file + offsets[i];
                list->count++;
            }
        } else if (!g_CamScrollMode) {
            start = sp_ViewLeft / 80;
            end = start + 8;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias()) / 80;
            end = start + 8;
        }
        if (start < 0) start = 0;
        if (end >= count) end = count - 1;
        for (i = start; i <= end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
#endif
    }
}

extern s16 x00_scoreDigitMotions[][9];
extern s16 *x00_scoreDisplayMotions[];

/* Animate the six digits and the trailing display element, then release the slot. */
void x00_ScorePopupUpdate(ScoreDisplay *o) {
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
                    motion = x00_scoreDigitMotions[digit->active];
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
                o->display.motion = x00_scoreDisplayMotions[o->obj.subtype];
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
void x00_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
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

typedef struct {
    s16 x, y, z, pad;
} X00Vertex;

#define VERTICES(obj) ((X00Vertex *)&(obj)->animSelect)

extern s16 sp_ViewZ;
extern void *x00_subtypeAnimsC[];
extern Pair16 x00_quadVertsA[][4];

void x00_AltVtxOffsetsRevHoriz(Obj *obj);
void x00_SlideSpriteLeftEventReturn(Obj *obj);

/* Load the four sprite vertices and dispatch the subtype motion. */
void x00_LoadFourSpriteVtxDispatch(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 9;
        obj->renderFlags = 129;
        obj->clut = GetClut(192, 496 + obj->subtype);
        obj->drawMode = 17;
        obj->anim = x00_subtypeAnimsC[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        VERTICES(obj)[0].x = x00_quadVertsA[obj->subtype][0].dx;
        VERTICES(obj)[0].y = x00_quadVertsA[obj->subtype][0].dy;
        VERTICES(obj)[0].z = 0;
        VERTICES(obj)[1].x = x00_quadVertsA[obj->subtype][1].dx;
        VERTICES(obj)[1].y = x00_quadVertsA[obj->subtype][1].dy;
        VERTICES(obj)[1].z = 0;
        VERTICES(obj)[2].x = x00_quadVertsA[obj->subtype][2].dx;
        VERTICES(obj)[2].y = x00_quadVertsA[obj->subtype][2].dy;
        VERTICES(obj)[2].z = 0;
        VERTICES(obj)[3].x = x00_quadVertsA[obj->subtype][3].dx;
        VERTICES(obj)[3].y = x00_quadVertsA[obj->subtype][3].dy;
        VERTICES(obj)[3].z = 0;
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
            x00_AltVtxOffsetsRevHoriz(obj);
            break;
        case 1:
            obj->xRef2->h.i = sp_ViewZ;
            x00_SlideSpriteLeftEventReturn(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Alternate the vertex offsets and reverse horizontal acceleration at the speed limits. */
void x00_AltVtxOffsetsRevHoriz(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->substate = Rand() & 1;
        obj->timer = 160;
        obj->velX = 128;
        obj->depthLayer = 0;
        obj->timer2 = 0;
        obj->velX2 = -2;
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            if (--obj->timer == -1) {
                obj->timer = 320;
                obj->substate++;
            } else {
                if (obj->timer & 1) {
                    VERTICES(obj)[0].x--;
                    VERTICES(obj)[1].x--;
                    VERTICES(obj)[2].x++;
                    VERTICES(obj)[3].x++;
                }
                /* Multiplication preserves the signed load when reversing the step. */
                obj->xRef->w += obj->velX << 8;
                obj->velX += obj->velX2;
                if (obj->velX < -128 || obj->velX > 128) obj->velX2 = obj->velX2 * -1;
            }
        }
        break;
    case 2:
        if (Obj_DispatchIfVisible(obj)) {
            if (--obj->timer == -1) {
                obj->timer = 320;
                obj->substate--;
            } else {
                if (obj->timer & 1) {
                    VERTICES(obj)[0].x++;
                    VERTICES(obj)[1].x++;
                    VERTICES(obj)[2].x--;
                    VERTICES(obj)[3].x--;
                }
                obj->xRef->w += obj->velX << 8;
                obj->velX += obj->velX2;
                if (obj->velX < -128 || obj->velX > 128) obj->velX2 = obj->velX2 * -1;
            }
        }
        break;
    }
}

/* Offset the four vertices vertically, then move their X coordinates in pairs. */
void x00_OffsetFourVtxMoveX(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velY = 128;
        obj->velY2 = -8;
        obj->timer2 = 0;
        VERTICES(obj)[0].y += obj->variant * 72;
        VERTICES(obj)[1].y += obj->variant * 72;
        VERTICES(obj)[2].y += obj->variant * 72;
        VERTICES(obj)[3].y += obj->variant * 72;
        obj->substate2 = (obj->variant & 1) + 1;
        break;
    case 1:
        VERTICES(obj)[0].x--;
        VERTICES(obj)[1].x--;
        VERTICES(obj)[2].x++;
        VERTICES(obj)[3].x++;
        if (++obj->timer2 >= 80) obj->substate2++;
        break;
    case 2:
        VERTICES(obj)[0].x++;
        VERTICES(obj)[1].x++;
        VERTICES(obj)[2].x--;
        VERTICES(obj)[3].x--;
        if (--obj->timer2 <= -80) obj->substate2--;
        break;
    }
}

/* Slide the sprite left during the event and return to its saved position. */
void x00_SlideSpriteLeftEventReturn(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_FogClearPhase == 3 || g_EvClearTheFog == 255) {
            obj->state = 3;
            break;
        }
        obj->depthLayer = 1;
        obj->fixedDepth = 1;
        obj->depth = 100;
        obj->originX = obj->xRef->w;
        obj->originY = obj->y.w;
        obj->substate++;
        /* fall through */
    case 1:
        switch (g_FogClearPhase) {
        case 0:
            break;
        case 1:
            obj->substate = 2;
            break;
        case 2:
            obj->substate = 3;
            break;
        case 3:
            obj->state = 3;
            break;
        }
        break;
    case 2:
        if (obj->xRef->h.i >= 1241) obj->xRef->w -= 0x18000;
        x00_OffsetFourVtxMoveX(obj);
        obj->inView = 1;
        ObjList3_Push(obj);
        switch (g_FogClearPhase) {
        case 0:
        case 1:
            break;
        case 2:
            obj->substate = 3;
            break;
        case 3:
            obj->state = 3;
            break;
        }
        break;
    case 3:
        if (obj->xRef->w >= obj->originX) {
            obj->xRef->w = obj->originX;
            obj->y.w = obj->originY;
            obj->substate = 0;
            break;
        }
        switch (g_FogClearPhase) {
        case 0:
            break;
        case 1:
            obj->substate = 2;
            break;
        case 3:
            obj->state = 3;
            break;
        }
        obj->xRef->w += 0x18000;
        x00_OffsetFourVtxMoveX(obj);
        obj->inView = 1;
        ObjList3_Push(obj);
        break;
    }
}

extern u8 g_MoveTableBounceA[];
extern Pair16 x00_subtypeConfigs[];
extern void *x00_variantAnimsB[];

/* Set the subtype motion and animation, then fall until ground contact. */
void x00_SetSubtypeMotionAnimFall(Obj *obj) {
    Pair16 *config;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->velY = -1024;
        obj->moveTable = (obj->subtype & 1) ? (void *)g_MoveTableBounceA : (void *)g_MoveTableBounceB;
        config = &x00_subtypeConfigs[obj->subtype];
        obj->dirFlags = config->dx;
        obj->variant = config->dy;
        obj->anim = x00_variantAnimsB[obj->variant];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            obj->state = 3;
            break;
        }
        switch (obj->substate) {
        case 0:
            obj->velY += 64;
            obj->y.w += obj->velY << 8;
            if (obj->velY > 0) obj->substate++;
            break;
        case 1:
            obj->velY += 64;
            obj->y.w += obj->velY << 8;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) obj->state = 3;
            break;
        }
        Obj_MoveXByFacingTable(obj);
        Anim_Tick(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Spawn six type-2 sprites, staggering every other sprite vertically. */
void x00_SpawnSixFallingSprites(Obj *parent, s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 6; i++) {
        Obj *obj = Actor_AllocEffect();

        if (obj) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_X00_FALLING_SPRITE;
            obj->x.w = (x - i * 2) << 16;
            obj->y.w = (y - (i % 2) * 8) << 16;
            obj->z.w = z << 16;
            obj->tpage = parent->tpage;
            obj->renderFlags = 0;
            obj->drawMode = 0;
            obj->subtype = i;
            obj->depth = -2;
            obj->model = parent->model;
        }
    }
}

/* In stage zero, switch the first type-2 subtype-1 object to state 2 if nearby. */
void x00_InStageZeroSwitchFirst(Obj *obj) {
    Obj *other;
    s16 count;
    /* Keep the list in a3 so the remaining count stays in a2. */
    register void **cursor asm("a3");
    u16 test;
    s32 state;
    u32 type;

    if (g_Stage) return;
    cursor = sp_VisList;
    sp_ScanIdx = sp_VisListCount;
    if (!sp_ScanIdx) return;
    state = 2;
scan:
    other = *cursor++;
    type = *(u32 *)other;
    count = --sp_ScanIdx;
    if ((type & 0xFFFF0000) == 0x1020000) {
        if (!(other->active & 1) || other->state != 1) return;
        test = other->x.h.i;
        test = other->boxHalfW + (obj->x.h.i - test + 64);
        if (test > other->boxW + 96) return;
        test = other->y.h.i;
        test = other->boxHalfH + (obj->y.h.i - test + 44);
        if (test > other->boxH + 24) return;
        other->active = state;
        other->state = state;
        other->substate = 3;
        other->substate2 = 0;
        return;
    }
    if (count) goto scan;
}

extern void *x00_subtypeAnimsA[];

/* Initialize the type-3 sprite, adjust its counters and check variant-one contact. */
void x00_InitCounterSpriteAdjust(Obj *obj) {
    s16 step;

    switch (obj->state) {
    case 0:
        obj->animSelect = 1;
        obj->workA = 128;
        obj->workB = 0;
        obj->workC = 0;
#ifdef VERSION_EU
        obj->tpage = 42;
#elif defined(VERSION_JP)
        if (!obj->subtype) {
            obj->tpage = (GetGraphType() == 1 || GetGraphType() == 2) ? 10 : 10;
        } else {
            obj->tpage = (GetGraphType() == 1 || GetGraphType() == 2) ? 138 : 42;
        }
#else
        obj->tpage = (GetGraphType() == 1 || GetGraphType() == 2) ? 138 : 42;
#endif
        obj->clut = GetClut(224, 480);
        obj->renderFlags = 128;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x00_subtypeAnimsA[obj->subtype];
        Anim_ReloadCountdown(obj);
        obj->timer = 56;
        obj->timer2 = 0;
        obj->state++;
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            obj->state = 3;
            break;
        }
#ifdef VERSION_JP
        if (obj->subtype == 1) {
            if (--obj->timer == 0) {
                obj->timer++;
                if (obj->workA) obj->workA--;
                obj->timer2 += 2;
                step = obj->timer2 / 10;
                if (step > 0) {
                    obj->timer2 %= 10;
                    obj->workB++;
                    obj->workC++;
                }
            }
            if (obj->subtype == 1 && obj->variant == 1) x00_InStageZeroSwitchFirst(obj);
        }
#else
        if (--obj->timer == 0) {
            obj->timer++;
            if (obj->workA) obj->workA--;
            obj->timer2 += 2;
            step = obj->timer2 / 10;
            if (step > 0) {
                obj->timer2 %= 10;
                obj->workB++;
                obj->workC++;
            }
        }
        if (obj->subtype == 1 && obj->variant == 1) x00_InStageZeroSwitchFirst(obj);
#endif
        if (Anim_Tick(obj)) obj->state++;
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Spawn the two type 3 variants at the same position. */
void x00_SpawnTwoCounterSprites(s16 mode, s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Obj *obj = Actor_AllocEffect();

        if (obj) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_X00_COUNTER_SPRITE;
            obj->subtype = i;
            obj->drawMode = 5;
            obj->animTimer = 0;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            if (mode == 0) {
                obj->variant = 1;
            } else {
                obj->variant = 0;
            }
        }
    }
}

extern void *x00_stageAnimE;

/* Initialize the sprite and play its sound, then update or release it. */
void x00_InitSpritePlaySfxUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->tpage = 8;
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->subtype = 0;
        obj->depth = -8;
        obj->dirFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x00_stageAnimE;
        Anim_ReloadCountdown(obj);
        Sound_PlayGetChannel(0x30);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj) == 0 || Anim_Tick(obj) != 0) {
            obj->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern s16 x00_variantClutY[];
extern void *x00_subtypeAnimsD[];

/* Set the sprite palette and animation, then update or release it. */
void x00_SetSpritePalAnimUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        s32 subtype;

        obj->state = state + 1;
        obj->tpage = 9;
        obj->clut = GetClut(0xC0, x00_variantClutY[obj->variant]);
        obj->renderFlags = 1;
        obj->depth = -20;
        subtype = obj->subtype;
        obj->drawMode = 0;
        obj->dirFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x00_subtypeAnimsD[subtype];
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

extern u8 x00_stageAnimF[];

/* Initialize the sprite, advance its animation and release it when done. */
void x00_InitSpriteAdvanceAnimRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 10;
        obj->clut = GetClut(224, 484);
        obj->renderFlags = 1;
        obj->drawMode = 0;
        obj->subtype = 0;
        obj->depth = -13;
        obj->dirFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x00_stageAnimF;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            Obj_CullOffscreen(obj);
        }
        if (Anim_Tick(obj)) {
            obj->state++;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Spawn a type 8 object at the supplied integer coordinates. */
void x00_SpawnAnimReleaseEffect(s32 unused, s32 x, s32 y, s32 z) {
    Obj *obj = Actor_AllocEffect();

    if (obj != 0) {
        obj->active = 1;
        obj->type = OBJ_EFFECT_X00_ANIM_RELEASE;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
}
