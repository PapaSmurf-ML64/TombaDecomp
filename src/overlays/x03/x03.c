#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801162C4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801167E4);

void func_801167E4(Obj *obj);

/* Run the object update. */
void func_80117114(Obj *obj) {
    func_801167E4(obj);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80117134);

extern u16 D_80134330[][16], D_801343F0[][16], D_801344D0[][16], D_801345D0[][16];
extern u16 D_801346F0[][16], D_80134830[][16], D_80134910[][16];
extern u8 D_801349F0[], D_80134A00[], D_80134A10[], D_80134A24[];
extern u8 D_80134A38[], D_80134A50[], D_80134A60[];

/* Advance seven independent palette sequences every eight ticks. */
void func_801175D4(u8 *ctx) {
    s16 rect[4];

    if (D_1F8001F8 & 7) return;

    rect[0] = 240;
    rect[1] = 490;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, D_801346F0[D_80134A38[ctx[0x169]]]);
    if (++ctx[0x169] >= 22) ctx[0x169] = 0;

    rect[0] = 240;
    rect[1] = 491;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, D_80134830[D_80134A50[ctx[0x16A]]]);
    if (++ctx[0x16A] >= 16) ctx[0x16A] = 0;

    rect[0] = 240;
    rect[1] = 501;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, D_80134910[D_80134A60[ctx[0x16B]]]);
    if (++ctx[0x16B] >= 16) ctx[0x16B] = 0;

    rect[0] = 144;
    rect[1] = 480;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, D_80134330[D_801349F0[ctx[0x165]]]);
    if (++ctx[0x165] >= 14) ctx[0x165] = 0;

    rect[0] = 144;
    rect[1] = 481;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, D_801343F0[D_80134A00[ctx[0x166]]]);
    if (++ctx[0x166] >= 16) ctx[0x166] = 0;

    rect[0] = 144;
    rect[1] = 482;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, D_801344D0[D_80134A10[ctx[0x167]]]);
    if (++ctx[0x167] >= 18) ctx[0x167] = 0;

    rect[0] = 144;
    rect[1] = 483;
    rect[2] = 16;
    rect[3] = 1;
    LoadImage(rect, D_801345D0[D_80134A24[ctx[0x168]]]);
    if (++ctx[0x168] >= 20) ctx[0x168] = 0;
}

extern s16 D_80134A5E[][9];
extern s16 *D_80134BD8[];

/* Animate the six digits and the trailing display element, then release the slot. */
void func_801178B8(ScoreDisplay *o) {
    s32 i;
    ScoreDigit *digit;
    s16 *motion;

    switch (o->obj.unk4) {
    case 0:
        if (--o->obj.unk20 == 0) {
            o->obj.unk4++;
        }
        break;
    case 1:
        if (!func_80022E44(o)) {
            o->obj.unk4++;
        }
        for (i = 0; i < 6; i++) {
            s32 offset = o->display.slot * sizeof(Unk3348);
            ScoreDigit *column = (ScoreDigit *)D_800A3348 + i;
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
                    motion = D_80134A5E[digit->active];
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
        digit = (ScoreDigit *)&D_800A3348[o->display.slot] + 6;
        switch (digit->active) {
        case 0:
            break;
        case 1:
            if (--digit->delay <= 0) {
                o->display.motion = D_80134BD8[o->obj.unk3];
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
                o->obj.unk4 = 2;
            }
            break;
        }
        break;
    case 2:
        D_800A3348[o->display.slot].unk0 = -1;
        o->obj.unk4++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void func_80117C4C(s32 value, s16 x, s16 y, s16 z, s16 mode) {
    ScoreDisplay *o;
    ScoreDigit *digit;
    s32 i, count;
    s16 pos, top;

    func_80029548(value);
    for (i = 7; i >= 0; i--) {
        if (D_800A3348[i].unk0 == -1) {
            break;
        }
    }
    if (i < 0) {
        return;
    }
    o = func_800183E4();
    if (!o) {
        return;
    }
    o->obj.unk2 = 0;
    o->obj.unk0 = 1;
    o->obj.unkA = 4;
    o->obj.unk3C = D_1F8002D8;
    o->obj.unk1E = 21;
    o->obj.unkF = 5;
    o->obj.x.w = (u32)x << 16;
    o->obj.y.w = (u32)y << 16;
    o->obj.z.w = (u32)z << 16;
    /* Keep these stores after the three coordinates. */
    *(volatile u16 *)&o->obj.unk2C = 0;
    *(volatile u16 *)&o->obj.unk20 = mode;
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
        o->obj.unk3 = 0;
    } else if (value < 10000) {
        o->obj.unk3 = 1;
    } else if (value < 20000) {
        o->obj.unk3 = 2;
    } else if (value < 50000) {
        o->obj.unk3 = 3;
    } else {
        o->obj.unk3 = 4;
    }
    o->display.clut = GetClut(528, 481);
    o->display.color = GetClut(528, 481 + o->obj.unk3);
    count = 0;
    pos = 0;
    top = 0;
    for (i = 0; i < 6; i++) {
        s32 offset = o->display.slot * sizeof(Unk3348);
        ScoreDigit *column = (ScoreDigit *)D_800A3348 + i;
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
    digit = (ScoreDigit *)&D_800A3348[o->display.slot] + 6;
    D_800A37D0[0] = D_80012260;
    D_800AFF10 = D_800123F8;
    digit->active = 1;
    digit->delay = (count << 2) | 1;
    digit->x = count * 400;
    digit->y = -3200;
    digit->endX = count * 400;
    digit->endY = -3200;
}

extern void *D_80138254[];

/* Select the sprite animation by subtype and progress, then update or release it. */
void func_80118044(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 state;
        s32 subtype;

        if (D_8009C62B & 2) {
            obj->unk3 += 2;
        }
        state = ((volatile Obj *)obj)->unk4;
        ((volatile Obj *)obj)->unk1E = 8;
        subtype = obj->unk3;
        obj->unkD = 0;
        ((volatile Obj *)obj)->unk4 = state + 1;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80138254[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
