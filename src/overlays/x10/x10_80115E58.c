#include "common.h"

typedef struct {
    u8 pad[3];
    u8 count;
    void *part[88];
    u8 pad164;
    u8 frame;
} X10PartList;

typedef struct {
    u8 count;
    u8 pad[3];
    s32 offsets[1];
} X10PartFile;

extern u16 x10_areaPalCycle[][16];

/* Append visible model parts and cycle the palette in areas one and five. */
void x10_AppendVisModelPartsCycle(X10PartList *list, X10PartFile *file) {
    u8 count = file->count;
    s32 *offsets = file->offsets;
    s16 start, end, lo, hi, i;
#ifndef VERSION_JP
    s16 j;
    s16 rect[4];
#endif

    /* Keep the range clamps in each arm so GCC shares the comparison tails. */
    switch (g_Area) {
    case 0:
    case 4:
#ifdef VERSION_JP
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 80) / 80;
            end = start + 10;
            lo = start + 44;
            hi = start + 54;
            if (start < 0) {
                start = 0;
            }
            if (end > 43) {
                end = 43;
            }
            if (lo < 44) {
                lo = 44;
            }
            if (hi >= count) {
                hi = count - 1;
            }
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() + 80) / 80;
            end = start + 12;
            lo = start + 44;
            hi = start + 54;
            if (start < 0) {
                start = 0;
            }
            if (end > 43) {
                end = 43;
            }
            if (lo < 44) {
                lo = 44;
            }
            if (hi >= count) {
                hi = count - 1;
            }
        }
#else
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 160) / 80;
            end = start + 5;
            lo = start + 48;
            hi = lo + 7;
            if (start < 0) {
                start = 0;
            }
            if (end > 43) {
                end = 43;
            }
            if (lo < 44) {
                lo = 44;
            }
            if (hi >= count) {
                hi = count - 1;
            }
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() + 160) / 80;
            end = start + 7;
            lo = start + 48;
            hi = lo + 9;
            if (start < 0) {
                start = 0;
            }
            if (end > 43) {
                end = 43;
            }
            if (lo < 44) {
                lo = 44;
            }
            if (hi >= count) {
                hi = count - 1;
            }
        }
#endif
        if (!g_GameState.depthLayerCur) {
            for (i = start; i <= end; i++) {
                list->part[list->count] = (u8 *)file + offsets[i];
                list->count++;
            }
        }
        for (i = lo; i <= hi; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    case 1:
    case 5:
#ifdef VERSION_JP
        for (i = 0; i < 64 && i < count; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
#else
        for (i = 0; i < 64; i++) {
            if (i >= count) {
                break;
            }
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        if (!(sp_FrameCount & 7)) {
            list->frame = (list->frame + 1) & 3;
            rect[0] = 304;
            rect[1] = 511;
            rect[2] = 16;
            rect[3] = 1;
            LoadImage(rect, x10_areaPalCycle[list->frame]);
        }
#endif
        break;
    case 2:
    case 6:
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft - 260) / 80;
#ifdef VERSION_JP
            end = start + 10;
#else
            end = start + 9;
#endif
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() - 260) / 80;
#ifdef VERSION_JP
            end = start + 12;
#else
            end = start + 10;
#endif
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
#ifdef VERSION_JP
    case 3:
    case 7:
        if (!g_CamScrollMode) {
            start = (sp_ViewLeft + 80) / 80;
            end = start + 10;
        } else {
            start = (sp_ViewLeft + Math_CameraAngleBias() + 80) / 80;
            end = start + 12;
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
#else
    case 3:
        if (sp_ViewLeft < 500) {
            start = (sp_ViewLeft - 37) / 160;
            end = start + 6;
            if (start < 0) {
                start = 0;
            }
            if (end > 14) {
                end = 14;
            }
            lo = ((s16)sp_ViewBottom + 975) / 160;
            hi = lo + 5;
            if (lo < 0) {
                lo = 0;
            }
            if (hi > 9) {
                hi = 9;
            }
        } else {
            start = (sp_ViewLeft + 23) / 160;
            end = start + 5;
            if (start < 0) {
                start = 0;
            }
            if (end > 14) {
                end = 14;
            }
            lo = ((s16)sp_ViewBottom + 1055) / 160;
            hi = lo + 4;
            if (lo < 0) {
                lo = 0;
            }
            if (hi > 9) {
                hi = 9;
            }
        }
        for (i = start; i <= end; i++) {
            for (j = lo; j <= hi; j++) {
                /* GCC hoists the column base out of the row loop. */
                s32 *column = (s32 *)(i * (10 * sizeof(s32)) + (u32)offsets);
                if (list->count >= 88) {
                    return;
                }
                list->part[list->count] = (u8 *)file + column[j];
                list->count++;
            }
        }
        break;
    case 7:
        if (sp_ViewLeft < 820) {
            start = (sp_ViewLeft - 37) / 160;
            end = start + 6;
            if (start < 0) {
                start = 0;
            }
            if (end > 14) {
                end = 14;
            }
            if (!g_CamPitchOffset) {
                lo = ((s16)sp_ViewBottom + 975) / 160;
                hi = lo + 5;
                if (lo < 0) {
                    lo = 0;
                }
                if (hi > 9) {
                    hi = 9;
                }
            } else {
                lo = ((s16)sp_ViewBottom + 895) / 160;
                hi = lo + 6;
                if (lo < 0) {
                    lo = 0;
                }
                if (hi > 9) {
                    hi = 9;
                }
            }
        } else {
            start = (sp_ViewLeft + 103) / 160;
            end = start + 5;
            if (start < 0) {
                start = 0;
            }
            if (end > 14) {
                end = 14;
            }
            lo = ((s16)sp_ViewBottom + 1055) / 160;
            hi = lo + 4;
            if (lo < 0) {
                lo = 0;
            }
            if (hi > 9) {
                hi = 9;
            }
        }
        for (i = start; i <= end; i++) {
            for (j = lo; j <= hi; j++) {
                /* GCC hoists the column base out of the row loop. */
                s32 *column = (s32 *)(i * (10 * sizeof(s32)) + (u32)offsets);
                if (list->count >= 88) {
                    return;
                }
                list->part[list->count] = (u8 *)file + column[j];
                list->count++;
            }
        }
        break;
#endif
    }
}

void x10_AltVCoordsFourPolygon(Obj *obj);

/* Select the active subtypes and finish the texture animation on its even frame. */
void x10_SelectSubtypesFinishTexAnim(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        switch (obj->subtype) {
        case 0:
        case 5:
            break;
        case 1:
#ifndef VERSION_JP
            Sound_PlayGetChannel(177);
#endif
            break;
        case 2:
            if (g_EvilPigsDefeated & 0x40) {
                obj->state = 3;
            }
            break;
        case 3:
        case 4:
            if (!(g_EvilPigsDefeated & 0x40)) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 1:
        obj->inView = 1;
        ObjList7_Push(obj);
        if (g_GameState.paused) {
            obj->state = 2;
            obj->substate = 0;
            break;
        }
        switch (obj->subtype) {
        case 0:
            if (sp_ViewLeft <= 2760) {
                break;
            }
            /* fall through */
#ifdef VERSION_JP
        case 2:
        case 5:
            x10_AltVCoordsFourPolygon(obj);
            break;
        case 3:
        case 4:
            break;
        case 1:
            if (!(sp_FrameCount & 0x1F)) {
                Sound_PlayGetChannel(0xAF);
            }
            x10_AltVCoordsFourPolygon(obj);
            break;
#else
        case 1:
        case 2:
        case 4:
        case 5:
            x10_AltVCoordsFourPolygon(obj);
            break;
#endif
        }
        break;
    case 2:
        obj->inView = 1;
        ObjList7_Push(obj);
        if (!obj->substate) {
            if (obj->timer2 & 1) {
                obj->timer = 1;
                x10_AltVCoordsFourPolygon(obj);
            }
            obj->substate++;
        }
        break;
    case 3:
        PoolD4b_Free((PoolObj *)obj);
        break;
    }
}

/* Alternate the V coordinates of four polygon groups by 96 texels. */
void x10_AltVCoordsFourPolygon(Obj *obj) {
    u8 state = obj->substate2;
    s16 count;
    s16 nextV0, nextV1, nextV2;
    u16 *offset;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
#ifdef VERSION_JP
        obj->timer = 10;
#else
        obj->timer = 6;
#endif
        obj->timer2 = 0;
        break;
    case 1:
        if (--obj->timer != 0) {
            break;
        }
        offset = *(u16 **)((u8 *)obj + 0xA0);
        obj->timer = 10;
        obj->timer2++;

#ifdef VERSION_JP
        count = *(s32 *)offset;
        offset += 2;
        while (count) {
            offset += 20;
            count--;
        }
        count = *(u16 *)offset;
        offset += 2;
        do {
            u16 uv0, uv1, uv2, uv3;
            u16 v0, v1, v2, v3;
            s16 nextV3;

            uv0 = offset[2];
            uv1 = offset[4];
            uv2 = offset[6];
            uv3 = offset[8];
            offset[2] = uv0 & 255;
            offset[4] = uv1 & 255;
            offset[6] = uv2 & 255;
            offset[8] = uv3 & 255;
            v0 = uv0 >> 8;
            v1 = uv1 >> 8;
            v2 = uv2 >> 8;
            v3 = uv3 >> 8;
            if (obj->timer2 & 1) {
                nextV0 = v0 + 96;
                nextV1 = v1 + 96;
                nextV2 = v2 + 96;
                nextV3 = v3 + 96;
            } else {
                nextV0 = v0 - 96;
                nextV1 = v1 - 96;
                nextV2 = v2 - 96;
                nextV3 = v3 - 96;
            }
            offset[2] |= (u16)nextV0 << 8;
            offset[4] |= (u16)nextV1 << 8;
            offset[6] |= (u16)nextV2 << 8;
            offset[8] |= (u16)nextV3 << 8;
            offset += 26;
        } while (--count);
#else
        count = *(s32 *)offset;
        offset += 2;
        while (count) {
            s16 uv0, uv1, uv2;
            s16 v0, v1, v2;

            uv0 = offset[7];
            uv1 = offset[11];
            uv2 = offset[15];
            offset[7] = uv0 & 255;
            offset[11] = uv1 & 255;
            offset[15] = uv2 & 255;
            v0 = uv0 >> 8;
            v1 = uv1 >> 8;
            v2 = uv2 >> 8;
            if (obj->timer2 & 1) {
                nextV0 = v0 + 96;
                nextV1 = v1 + 96;
                nextV2 = v2 + 96;
            } else {
                nextV0 = v0 - 96;
                nextV1 = v1 - 96;
                nextV2 = v2 - 96;
            }
            offset[7] |= (u16)nextV0 << 8;
            offset[11] |= (u16)nextV1 << 8;
            offset[15] |= (u16)nextV2 << 8;
            offset += 16;
            count--;
        }
        count = *(s32 *)offset;
        offset += 2;
        while (count) {
            s16 uv0, uv1, uv2, uv3;
            s16 v0, v1, v2, v3;
            s16 nextV3;

            uv0 = offset[7];
            uv1 = offset[11];
            uv2 = offset[15];
            uv3 = offset[19];
            offset[7] = uv0 & 255;
            offset[11] = uv1 & 255;
            offset[15] = uv2 & 255;
            offset[19] = uv3 & 255;
            v0 = uv0 >> 8;
            v1 = uv1 >> 8;
            v2 = uv2 >> 8;
            v3 = uv3 >> 8;
            if (obj->timer2 & 1) {
                nextV0 = v0 + 96;
                nextV1 = v1 + 96;
                nextV2 = v2 + 96;
                nextV3 = v3 + 96;
            } else {
                nextV0 = v0 - 96;
                nextV1 = v1 - 96;
                nextV2 = v2 - 96;
                nextV3 = v3 - 96;
            }
            offset[7] |= (u16)nextV0 << 8;
            offset[11] |= (u16)nextV1 << 8;
            offset[15] |= (u16)nextV2 << 8;
            offset[19] |= (u16)nextV3 << 8;
            offset += 20;
            count--;
        }
        count = *(s32 *)offset;
        offset += 2;
        while (count) {
            s16 uv0, uv1, uv2;
            s16 v0, v1, v2;

            uv0 = offset[11];
            uv1 = offset[15];
            uv2 = offset[19];
            offset[11] = uv0 & 255;
            offset[15] = uv1 & 255;
            offset[19] = uv2 & 255;
            v0 = uv0 >> 8;
            v1 = uv1 >> 8;
            v2 = uv2 >> 8;
            if (obj->timer2 & 1) {
                nextV0 = v0 + 96;
                nextV1 = v1 + 96;
                nextV2 = v2 + 96;
            } else {
                nextV0 = v0 - 96;
                nextV1 = v1 - 96;
                nextV2 = v2 - 96;
            }
            offset[11] |= (u16)nextV0 << 8;
            offset[15] |= (u16)nextV1 << 8;
            offset[19] |= (u16)nextV2 << 8;
            offset += 20;
            count--;
        }
        count = *(s32 *)offset;
        offset += 2;
        while (count) {
            s16 uv0, uv1, uv2, uv3;
            s16 v0, v1, v2, v3;
            s16 nextV3;

            uv0 = offset[13];
            uv1 = offset[17];
            uv2 = offset[21];
            uv3 = offset[25];
            offset[13] = uv0 & 255;
            offset[17] = uv1 & 255;
            offset[21] = uv2 & 255;
            offset[25] = uv3 & 255;
            v0 = uv0 >> 8;
            v1 = uv1 >> 8;
            v2 = uv2 >> 8;
            v3 = uv3 >> 8;
            if (obj->timer2 & 1) {
                nextV0 = v0 + 96;
                nextV1 = v1 + 96;
                nextV2 = v2 + 96;
                nextV3 = v3 + 96;
            } else {
                nextV0 = v0 - 96;
                nextV1 = v1 - 96;
                nextV2 = v2 - 96;
                nextV3 = v3 - 96;
            }
            offset[13] |= (u16)nextV0 << 8;
            offset[17] |= (u16)nextV1 << 8;
            offset[21] |= (u16)nextV2 << 8;
            offset[25] |= (u16)nextV3 << 8;
            offset += 26;
            count--;
        }
#endif
        break;
    }
}

extern s16 x10_scoreDigitMotions[][9];
extern s16 *x10_scoreDisplayMotions[];

/* Animate the six digits and the trailing display element, then release the slot. */
void x10_ScorePopupUpdate(ScoreDisplay *o) {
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
                    motion = x10_scoreDigitMotions[digit->active];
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
                o->display.motion = x10_scoreDisplayMotions[o->obj.subtype];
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
void x10_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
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

extern void *x10_propAnimsA[];

/* Initialize the sprite and its layer, then update or release it. */
void x10_InitSpriteLayerUpdateRelease(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->state = state + 1;
        obj->tpage = 12;
        obj->renderFlags = 0x80;
        model = sp_StageSpriteModels[0];
        animation = x10_propAnimsA[0];
        obj->model = model;
        obj->anim = animation;
        Anim_ReloadCountdown(obj);
        obj->depth = 4;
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

extern void *x10_variantAnimsC[], *x10_variantAnims[];

/* Choose the sprite palette and oscillate subtype two horizontally. */
void x10_ChooseSpritePalOscSubtype(Obj *obj) {
    u8 state = obj->state;
    s16 offset;

    switch (state) {
    case 0:
        obj->state++;
        obj->dirFlags = 1;
        obj->clut = GetClut(128, 511);
        obj->drawMode = 7;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->tpage = 4;
            obj->anim = x10_variantAnimsC[obj->variant];
            break;
        case 1:
            obj->renderFlags = 0x81;
            obj->clut = GetClut(144, 480);
            obj->tpage = 6;
            obj->anim = x10_variantAnims[obj->variant];
            break;
        case 2:
            obj->renderFlags = 1;
            obj->clut = GetClut(144, 480);
            obj->tpage = 6;
            obj->anim = x10_variantAnims[obj->variant];
            obj->timer = Rand() & 7;
            obj->timer2 = 0;
            break;
        }
        obj->model = sp_ExtraSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype == 2) {
            offset = Math_SinTableScale(obj->timer2, 2);
            obj->x.h.i = offset + (obj->originX - sp_ViewLeft);
            obj->timer2 = (obj->timer2 + obj->timer) & 0xFF;
            obj->y.h.i = obj->originY - sp_ViewBottom;
            if (offset < 0) {
                obj->dirFlags = 0;
            } else {
                obj->dirFlags = 1;
            }
        } else {
            /* Finish X before loading the vertical camera offset. */
            do {
                obj->x.h.i = obj->originX - sp_ViewLeft;
            } while (0);
            obj->y.h.i = obj->originY - sp_ViewBottom;
        }
        obj->inView = 1;
        ObjList3_Push(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Rotate when the object is near the camera position and reset on a full turn. */
void x10_RotObjNearCamPos(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        if ((u16)(obj->xRef->h.i - sp_CameraX + 32) <= 64 &&
            (u16)(obj->y.h.i - sp_CameraY + 48) <= 96 && g_PlayerAreaFlag != 1) {
            if (g_PlayerAreaFlag == 2) {
                obj->substate2 = state + 1;
                obj->velY2 = 0;
            } else if (!g_GameplayActive) {
                obj->substate2 = 3;
                obj->rotY = 0xA00;
            }
        }
        break;
    case 1:
        obj->rotY = (obj->rotY - 32) & 0xFFF;
        if (obj->rotY <= 0xA00) {
            obj->substate2++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->rotY = (obj->rotY + 32) & 0xFFF;
        if (!obj->rotY) {
            obj->substate2 = 0;
        }
        break;
    }
}

/* Update the main object or rotate its child in the opposite direction. */
void x10_UpdateMainObjRotChild(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            x10_RotObjNearCamPos(obj);
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                if (obj->substate2 == 3) {
                    obj->rotY = 0x600;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY + 32) & 0xFFF;
                if (obj->rotY >= 0x600) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            case 3:
                obj->rotY = (obj->rotY - 32) & 0xFFF;
                if (!obj->rotY) {
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
