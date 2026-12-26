#include "common.h"

extern s16 x17_scoreDigitMotions[][9];
extern s16 *x17_scoreDisplayMotions[];

/* Animate the six digits and the trailing display element, then release the slot. */
void x17_ScorePopupUpdate(ScoreDisplay *o) {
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
                    motion = x17_scoreDigitMotions[digit->active];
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
                o->display.motion = x17_scoreDisplayMotions[o->obj.subtype];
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
void x17_ScorePopupInit(s32 value, s16 x, s16 y, s16 z, s16 mode) {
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
