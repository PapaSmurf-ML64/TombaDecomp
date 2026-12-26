#include "common.h"

/* Move the vertical camera toward the target outside its tracking band. */
void x06_CameraMoveY(Obj *obj) {
    typedef union {
        Fix32 fixed;
        float copy;
    } Speed;
    /* Keep the displacement in v1 across the two band adjustments in v0 and a0. */
    u8 above;
    register s32 delta __asm__("$3");
    register s32 shift __asm__("$2");
    Speed speed;
    register s32 offset __asm__("$4");

    above = 0;
#ifdef VERSION_EU
    shift = -(128 << 16);
#else
    shift = -(120 << 16);
#endif
    delta = sp_CamTargetY;
    delta += shift;
    delta -= sp_CamPosY32;
    offset = 80 << 16;
    delta += offset;
    shift = 52 << 16;
    if (delta < 0) {
        delta += shift;
        above = 1;
        if (delta >= 0) {
            obj->z.w = 0;
            return;
        }
    }
    if (!above) {
        if (delta > 0x10000) {
            if (delta < obj->z.w) {
                if (delta >= 0x40000) {
                    obj->z.w = 0x40000;
                } else {
                    obj->z.w = delta;
                }
            } else {
                if (obj->z.w < 0) {
                    obj->z.w = 0;
                }
                /* Keep the speed reload separate from the reset above. */
                do {
                    shift = obj->z.w;
                    speed.fixed.w = shift + 0x8000;
                } while (0);
                goto accelerate;
            }
        } else {
#ifdef VERSION_EU
            sp_CamPosY32 = sp_CamTargetY + offset - (128 << 16);
#else
            sp_CamPosY32 = sp_CamTargetY + offset - (120 << 16);
#endif
            return;
        }
    } else if (delta < -0x40000) {
        if (obj->z.w < delta) {
            /* The original repeats this limit test even though delta is already below it. */
            if (delta > -0x40000) {
                obj->z.w = delta;
            } else {
                obj->z.w = -0x40000;
            }
        } else {
            if (obj->z.w > 0) {
                obj->z.w = 0;
            }
            speed.fixed.w = obj->z.w - 0x4000;
accelerate:
            /* Bit copy only. An integer store merges with the positive speed cap. */
            ((Speed *)&obj->z)->copy = speed.copy;
        }
    } else {
        obj->z.w = delta;
    }
    {
        s32 *camera = &sp_CamPosY32;
        *camera += obj->z.w;
    }
}

/* Rotate the view and set the camera translation from its position and offset. */
void x06_CameraRotate(u8 *obj) {
    s32 *camera = (s32 *)&sp_ViewCam.h[8];

    *(s32 *)(obj + 8) = **(s32 **)(obj + 0x34) - (160 << 16);
#ifdef VERSION_EU
    *(s32 *)(obj + 12) = *camera + (128 << 16);
#else
    *(s32 *)(obj + 12) = *camera + (120 << 16);
#endif
    *(s32 *)(obj + 16) = **(s32 **)(obj + 0x38);
    Gte_CopyBaseCameraMatrix(&sp_ViewCam.mat);
    RotMatrixY(*(s32 *)(obj + 0x24) + (*(s32 *)(obj + 0x7C) << 4) / 360, &sp_ViewCam.mat);
    RotMatrixX(*(s32 *)(obj + 0x20), &sp_ViewCam.mat);
    sp_ViewCam.mat.t[0] = -sp_ViewCam.h[1];
    sp_ViewCam.mat.t[1] = -sp_ViewCam.h[3];
    sp_ViewCam.mat.t[2] = -sp_ViewCam.h[5];
    sp_GteVecIn.x = -sp_ViewCam.h[7];
    sp_GteVecIn.y = -sp_ViewCam.h[9];
    sp_GteVecIn.z = -sp_ViewCam.h[11];
    ApplyMatrixSV(&sp_ViewCam.mat, &sp_GteVecIn, &sp_GteVecOut);
    sp_ViewCam.mat.t[0] += sp_GteVecOut.x;
    sp_ViewCam.mat.t[1] += sp_GteVecOut.y;
    sp_ViewCam.mat.t[2] += sp_GteVecOut.z;
}

void x06_SpawnClockDigitList(s16 index, s16 x, s16 y);

/* Track the camera, spawn a group and update the task after a delay. */
void x06_TrackCamSpawnGroupUpdate(Obj *obj) {
    Obj *target = g_StageTaskObj;

    switch (obj->substate) {
    case 0:
        obj->substate++;
        x06_CameraMoveY(obj);
        break;
    case 1:
        if (g_GameplayActive) {
            obj->substate++;
        }
    track:
        x06_CameraMoveY(obj);
        break;
    case 2:
        if (target->animTimer >= 176) {
            obj->substate++;
        }
        goto track;
    case 3:
        *(s32 *)&obj->velX2 += 0x100;
        if (*(s32 *)&obj->velX2 >= 0) {
            *(s32 *)&obj->velX2 = 0;
            obj->substate++;
        }
        goto track;
    case 4:
        if (target->animTimer >= 193) {
            x06_SpawnClockDigitList(5, 100, 70);
            Sound_PlayGetChannel(259);
            obj->substate++;
            g_InputLocked = 1;
            g_GameState.hudHidden = 1;
            g_GameState.bossIntroFlag = 3;
        }
        goto track;
    case 5:
        if (target->animTimer >= 200) {
            g_GameState.bossIntroFlag = 0;
            *(s16 *)&obj->pad48[2] = 110;
            obj->substate++;
        }
        goto track;
    case 6:
        if (--*(s16 *)&obj->pad48[2] == -1) {
            obj->substate++;
            g_NextStage = 6;
            g_NextArea = 1;
            g_NextEntry = 0;
            g_GameState.cameraTransitionFlag = 0;
            g_GameState.areaTransitionState = 3;
        }
        goto track;
    case 7:
        if (g_GameState.areaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    default:
        return;
    }
    x06_CameraRotate((u8 *)obj);
}

/* Update the NPC and select dialogue by area and player position. */
void x06_NpcUpdate(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (g_GameplayActive != 0) {
            obj->substate = state + 1;
            obj->subtype = 0;
        }
        Camera_ClampTrackedPos(obj);
        ((Fix32 *)obj->originZ)->h.i = 0;
        break;
    case 1: {
        s32 area;

        g_InfoObjHandlers[obj->subtype](obj);
        area = g_GameState.area;
        if (area == state) {
            goto area1;
        }
        if (area == 2) {
            goto area2;
        }
        break;
    area1:
        if ((u32)((u16)g_PlayerX - 0x2E7) < 0x80 && g_PlayerZ >= 91) {
            goto first_dialogue;
        }
        if (sp_CameraX >= 941 && sp_CameraY >= -59) {
            Event_TryStart((u8 *)obj, 1, 1);
        }
        break;
    area2:
        if (sp_CameraX < 30 && sp_CameraY >= -59) {
        first_dialogue:
            Event_TryStart((u8 *)obj, 1, 0);
        }
        break;
    }
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

/* Dispatch the object update by area. */
void x06_DispatchObjUpdateArea(Obj *obj) {
    if (g_Area != 0) {
        x06_NpcUpdate(obj);
    } else {
        x06_TrackCamSpawnGroupUpdate(obj);
    }
}

extern u32 g_ActiveTargetObj;
extern u8 x06_digitCounts[];

typedef struct {
    u8 pad0[3];
    u8 count;
#ifdef VERSION_JP
    u8 *parts[64];
#else
    u8 *parts[88];
#endif
    u8 unk164;
    u8 done;
} X06ModelList;

/* Append fixed model parts and a range from the variable part list in area zero. */
void x06_AppendFixedModelPartsRange(X06ModelList *out, u8 *file) {
    u8 count = *file;
    s32 *offsets = (s32 *)(file + 4);
    s16 i;
    s16 limit;
    /* Compare the original bound after copying it to the loop limit. */
    register s16 end asm("v0");
    u32 position;

    if (g_Area) {
        return;
    }
    position = g_ActiveTargetObj;
    if (position - 3862 < 1801) {
        for (i = 4; i < 9; i++) {
            out->parts[out->count] = file + offsets[i];
            out->count++;
        }
    }
    for (i = 0; i < 4; i++) {
        out->parts[out->count] = file + offsets[i];
        out->count++;
    }
    if (position < 1222) {
        i = position / 170;
        if (i < 0) {
            i = 0;
        }
        end = i + 6;
    } else if (position < 4096) {
        i = position / 180;
        if (i < 0) {
            i = 0;
        }
        end = i + 9;
    } else {
        i = position / 170;
        if (i < 0) {
            i = 0;
        }
        end = i + 8;
    }
    limit = end;
    if (end >= count) {
        limit = count - 1;
    }
    for (; i < limit; i++) {
        count = x06_digitCounts[i];
        if (count == 255) {
            out->done++;
            return;
        }
        out->parts[out->count] = file + offsets[count];
        out->count++;
    }
}

extern s16 x06_scoreDigitMotions[][9];
extern s16 *x06_scoreDisplayMotions[];

/* Animate the six digits and the trailing display element, then release the slot. */
void x06_ScorePopupUpdate(ScoreDisplay *o) {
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
                    motion = x06_scoreDigitMotions[digit->active];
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
                o->display.motion = x06_scoreDisplayMotions[o->obj.subtype];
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
void x06_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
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

extern void *x06_actorAnimsA[];
extern void *x06_clutImagesA[], *x06_clutImagesB[];

/* Place the player and camera at an animated offset from the parent. */
void x06_PlacePlayerCamAnimOffset(Obj *obj) {
    Obj *parent;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 1;
        obj->renderFlags = 0;
        *(s16 *)&obj->actionId = 0;
        obj->model = sp_TexSlots[6];
        obj->drawMode = 3;
        obj->scale = 0xE80;
        obj->depth = -4;
        obj->rot = 0;
        obj->dirFlags = 0;
        obj->anim = x06_actorAnimsA[0];
        Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
        if (g_MouseFormActive) {
#else
        if (g_MouseFormActive || g_PsychicFishActive) {
#endif
            Gfx_LoadImageXYWH(x06_clutImagesA[4], 144, 496, 16, 1);
            Gfx_LoadImageXYWH(x06_clutImagesB[4], 144, 497, 16, 1);
        } else {
            Gfx_LoadImageXYWH(x06_clutImagesA[g_PlayerOutfit], 144, 496, 16, 1);
            Gfx_LoadImageXYWH(x06_clutImagesB[g_EquippedPants], 144, 497, 16, 1);
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        parent = obj->parent;
        Gte_CopyBaseCameraMatrix(&sp_WorkMatrix);
        sp_GteVecIn.x = obj->originX;
        sp_GteVecIn.y = obj->originY;
        sp_GteVecIn.z = obj->originZ;
        MulMatrix0(parent->pad48, &sp_WorkMatrix, &sp_WorkMatrix2);
        ApplyRotMatrix(&sp_GteVecIn, sp_WorkMatrix2.t);
        sp_WorkMatrix2.t[0] += parent->x.h.i;
        sp_WorkMatrix2.t[1] += parent->y.h.i;
        sp_WorkMatrix2.t[2] += parent->z.h.i;
        obj->x.h.i = sp_WorkMatrix2.t[0];
        obj->y.h.i = sp_WorkMatrix2.t[1];
        obj->z.h.i = sp_WorkMatrix2.t[2];
        obj->rot = ((4096 - obj->parent->rot) & 4095) >> 4;
        g_Player.active = 3;
        g_Player.boxHalfW = 24;
        g_Player.boxW = 48;
        g_Player.boxHalfH = 24;
        g_Player.boxH = 48;
        g_Player.x.w = obj->x.w;
        g_Player.y.w = obj->y.w;
        g_Player.z.w = obj->z.w;
        /* Reload each coordinate after copying the position to the player. */
        sp_CameraX32 = *(volatile s32 *)&obj->x.w;
        sp_CameraY32 = *(volatile s32 *)&obj->y.w;
        sp_CameraZ32 = *(volatile s32 *)&obj->z.w;
        g_GameState.depthLayerCur = 0;
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
