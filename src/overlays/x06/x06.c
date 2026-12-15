#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011545C);

/* Rotate the view and set the camera translation from its position and offset. */
void func_801155A4(u8 *obj) {
    s32 *camera = (s32 *)&D_1F8000C0.h[8];

    *(s32 *)(obj + 8) = **(s32 **)(obj + 0x34) - (160 << 16);
    *(s32 *)(obj + 12) = *camera + (120 << 16);
    *(s32 *)(obj + 16) = **(s32 **)(obj + 0x38);
    func_80024AEC(&D_1F8000C0.mat);
    RotMatrixY(*(s32 *)(obj + 0x24) + (*(s32 *)(obj + 0x7C) << 4) / 360, &D_1F8000C0.mat);
    RotMatrixX(*(s32 *)(obj + 0x20), &D_1F8000C0.mat);
    D_1F8000C0.mat.t[0] = -D_1F8000C0.h[1];
    D_1F8000C0.mat.t[1] = -D_1F8000C0.h[3];
    D_1F8000C0.mat.t[2] = -D_1F8000C0.h[5];
    D_1F800060.x = -D_1F8000C0.h[7];
    D_1F800060.y = -D_1F8000C0.h[9];
    D_1F800060.z = -D_1F8000C0.h[11];
    ApplyMatrixSV(&D_1F8000C0.mat, &D_1F800060, &D_1F800068);
    D_1F8000C0.mat.t[0] += D_1F800068.x;
    D_1F8000C0.mat.t[1] += D_1F800068.y;
    D_1F8000C0.mat.t[2] += D_1F800068.z;
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80115708);

/* Update the NPC and select dialogue by area and player position. */
void func_8011590C(Obj *obj) {
    u8 state = obj->unk5;

    switch (state) {
    case 0:
        if (D_8009BCA2 != 0) {
            obj->unk5 = state + 1;
            obj->unk3 = 0;
        }
        func_8002A334(obj);
        ((Fix32 *)obj->unk38)->h.i = 0;
        break;
    case 1: {
        s32 area;

        D_8007C5D4[obj->unk3](obj);
        area = D_8009BCA0.unk2A;
        if (area == state) {
            goto area1;
        }
        if (area == 2) {
            goto area2;
        }
        break;
    area1:
        if ((u32)((u16)D_800A53AA - 0x2E7) < 0x80 && D_800A53B2 >= 91) {
            goto first_dialogue;
        }
        if (D_1F80016A >= 941 && D_1F80016E >= -59) {
            func_80029BD8((u8 *)obj, 1, 1);
        }
        break;
    area2:
        if (D_1F80016A < 30 && D_1F80016E >= -59) {
        first_dialogue:
            func_80029BD8((u8 *)obj, 1, 0);
        }
        break;
    }
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

void func_8011590C(Obj *obj);
void func_80115708(Obj *obj);

/* Dispatch the object update by area. */
void func_80115AB4(Obj *obj) {
    if (D_8009BCCA != 0) {
        func_8011590C(obj);
    } else {
        func_80115708(obj);
    }
}

extern u32 D_8009BCB0;
extern u8 D_8011E320[];

typedef struct {
    u8 pad0[3];
    u8 count;
    u8 *parts[88];
    u8 unk164;
    u8 done;
} X06ModelList;

/* Append fixed model parts and a range from the variable part list in area zero. */
void func_80115AF0(X06ModelList *out, u8 *file) {
    u8 count = *file;
    s32 *offsets = (s32 *)(file + 4);
    s16 i;
    s16 limit;
    /* Compare the original bound after copying it to the loop limit. */
    register s16 end asm("v0");
    u32 position;

    if (D_8009BCCA) {
        return;
    }
    position = D_8009BCB0;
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
        count = D_8011E320[i];
        if (count == 255) {
            out->done++;
            return;
        }
        out->parts[out->count] = file + offsets[count];
        out->count++;
    }
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80115D0C);

/* Set up the visible digits in a free display slot. Probably: a score popup. */
void func_801160A0(s32 value, s16 x, s16 y, s16 z, s16 mode) {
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

extern void *D_80121D50[];
extern void *D_8011E610[], *D_8011E624[];

/* Place the player and camera at an animated offset from the parent. */
void func_80116498(Obj *obj) {
    Obj *parent;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 1;
        obj->unkD = 0;
        *(s16 *)&obj->unkAC = 0;
        obj->unk3C = D_1F8002C8[6];
        obj->unkA = 3;
        obj->unk64 = 0xE80;
        obj->unkF = -4;
        obj->unk8C = 0;
        obj->unk2E = 0;
        obj->unk24 = D_80121D50[0];
        func_800229FC(obj);
        if (D_8009C26E || D_8009C36E) {
            func_8001745C(D_8011E610[4], 144, 496, 16, 1);
            func_8001745C(D_8011E624[4], 144, 497, 16, 1);
        } else {
            func_8001745C(D_8011E610[D_8009BCF8], 144, 496, 16, 1);
            func_8001745C(D_8011E624[D_8009C61B], 144, 497, 16, 1);
        }
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        parent = obj->unk90;
        func_80024AEC(&D_1F800000);
        D_1F800060.x = obj->unk30;
        D_1F800060.y = obj->unk34;
        D_1F800060.z = obj->unk38;
        MulMatrix0(parent->pad48, &D_1F800000, &D_1F800020);
        ApplyRotMatrix(&D_1F800060, D_1F800020.t);
        D_1F800020.t[0] += parent->x.h.i;
        D_1F800020.t[1] += parent->y.h.i;
        D_1F800020.t[2] += parent->z.h.i;
        obj->x.h.i = D_1F800020.t[0];
        obj->y.h.i = D_1F800020.t[1];
        obj->z.h.i = D_1F800020.t[2];
        obj->unk8C = ((4096 - obj->unk90->unk8C) & 4095) >> 4;
        D_800A5398.unk0 = 3;
        D_800A5398.unk6C = 24;
        D_800A5398.unk6E = 48;
        D_800A5398.unk70 = 24;
        D_800A5398.unk72 = 48;
        D_800A5398.x.w = obj->x.w;
        D_800A5398.y.w = obj->y.w;
        D_800A5398.z.w = obj->z.w;
        /* Reload each coordinate after copying the position to the player. */
        D_1F800168 = *(volatile s32 *)&obj->x.w;
        D_1F80016C = *(volatile s32 *)&obj->y.w;
        D_1F800170 = *(volatile s32 *)&obj->z.w;
        D_8009BCA0.unk2C = 0;
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
