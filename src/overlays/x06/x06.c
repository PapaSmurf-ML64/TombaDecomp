#include "common.h"
#include "agentS_obj.h"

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

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801167B8);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80116A00);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011712C);

typedef struct {
    s16 variant, x, y, pad;
} X06Spawn;

extern X06Spawn *D_8011E710[];

/* Spawn type 0x56 objects at the offsets in the selected list. */
void func_80117654(s16 index, s16 x, s16 y) {
    X06Spawn *entry = D_8011E710[index];

    for (; entry->variant != -1; entry++) {
        Obj *obj = func_800183E4();

        if (obj != NULL) {
            obj->unk0 = 1;
            obj->unk2 = 0x56;
            obj->unk40->w = (x + entry->x) << 16;
            obj->y.w = (y + entry->y) << 16;
            obj->unk44->w = 0;
            obj->unk3 = index;
            obj->unkC = entry->variant;
        }
    }
}

/* NONMATCHING: GCC shares a base for two path points, 8/64 words differ. */
INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117740);

/* NONMATCHING: backward path update shares a point base, 8/95 words differ. */
INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117840);

/* Select the motion offset, then apply falling or oscillating motion. */
void func_801179BC(Obj *obj) {
    s32 mode = obj->unk7A & 3;
    u16 oldY = obj->y.h.i;
    s16 *motion = (s16 *)((u8 *)obj + 0xB4);
    s32 limit;

    switch (mode) {
    case 0:
        obj->unk74 = 0;
        break;
    case 1:
        obj->unk74 = func_80022570() & 3;
        if (motion[1] == 0) {
            obj->unk74 = 2;
        }
        break;
    case 2:
        obj->unk74 = (func_80022570() & 3) + 2;
        if (motion[1] != 0) {
            break;
        }
        /* Fall through. */
    case 3:
        obj->unk74 = 4;
        break;
    }

    {
        s32 base = obj->unk34;
        u16 step = obj->unk74;
        limit = step + base;
    }
    if ((s16)limit <= (s16)oldY) {
        obj->unk69 = 1;
        obj->y.h.i += limit - oldY;
    } else {
        obj->unk69 = 0;
    }
    if (obj->unk69 == 0) {
        obj->unk82 += 0x28;
        if (obj->unk82 > 0x600) {
            obj->unk82 = 0x600;
        }
        obj->y.w += obj->unk82 * 256;
    } else {
        s32 wave = rsin(motion[3]);

        obj->y.w += (wave * motion[1]) >> 4;
        obj->y.h.i++;
        obj->unk82 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117B60);

/* NONMATCHING: height comparison register, 2/301 words differ. */
INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117FBC);

/* NONMATCHING: height comparison register, 2/375 words differ. */
INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80118470);

/* Reduce speed by the angle difference and set the upward velocity. */
void func_80118A4C(Obj *obj) {
    s16 *motion = (s16 *)&obj->unkB4;
    s16 angle;

    obj->unk5 = 5;
    obj->unk6 = 0;
    obj->unk82 = 512;
    angle = (obj->unk8C - motion[3]) & 0xFFF;
    if (angle == 0) {
        obj->unk82 += motion[1] / 4;
    } else {
        if ((u16)angle < 2048) {
            if (angle >= 512) {
                motion[1] /= 2;
            } else if (angle >= 256) {
                motion[1] -= motion[1] / 4;
            } else {
                motion[1] -= motion[1] / 6;
            }
            obj->unk82 += motion[1] / 2;
        } else {
            if (angle <= 3584) {
                motion[1] -= motion[1] / 4;
            } else if (angle <= 3840) {
                motion[1] -= motion[1] / 6;
            } else {
                motion[1] -= motion[1] / 8;
            }
            obj->unk82 += motion[1] / 3;
        }
        if (motion[1] < 0) {
            motion[1] = 0;
        }
    }
    obj->unk82 = -obj->unk82;
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80118C40);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80119A8C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80119BCC);


/* Initialize the task, advance its animation, or release it. */
void func_8011A238(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 next;
        u16 direction;

        obj->unk0 = 2;
        next = obj->unk4 + 1;
        direction = obj->unk2E;
        obj->unk84 = 0;
        obj->unk8C = 0;
        obj->unk88 = direction * 256;
        obj->unk4 = next;
        break;
    }
    case 1:
        func_80022C08(obj, 0x80);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Resolve the object's model pointer through its table offset. */
void func_8011A2D4(Obj *obj) {
    /* Reuse the index register for the base address and read the table twice. */
    u8 *volatile *table = &D_1F800334;
    s32 *entry = (s32 *)*table;
    u32 address = *(s16 *)&obj->unkAC;

    entry += (s32)address;
    address = (u32)*table;
    address += entry[1];

    *(u8 **)((u8 *)obj + 0xA0) = (u8 *)address;
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A304);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A588);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A8B0);

extern void *D_801221D4[];
extern s32 D_800A38D8;

/* Position the sprite relative to the camera and draw it within the visible range. */
void func_8011ABF4(Obj *obj) {
    u8 state = obj->unk4;
    s16 x, y;

    switch (state) {
    case 0:
        obj->unkD = 0;
        obj->unk1E = 14;
        obj->unk24 = D_801221D4[obj->unk3];
        obj->unkF = 3;
        obj->unk3C = D_1F8002C8[3];
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk4++;
        break;
    case 1:
        x = (s16)(obj->unk30 - D_1F800176 + ((D_800A38DC >> 8) * 4)) >> 3;
        y = (s16)(obj->unk34 - D_1F80017A[0] - ((D_800A38D8 >> 8) * 8)) >> 2;
        /* The scalar Z store keeps both camera reads ahead of the position writes. */
        *(s16 *)((u8 *)obj + 0x1A) = 0;
        obj->x.h.i = x;
        obj->y.h.i = y;
        if (obj->x.h.i - 64 <= 320 && obj->x.h.i + 64 >= 0) {
            if (obj->unk3 != 5 || (u32)((u16)D_1F8000EE - 2000) <= 900) {
                obj->unk1 = 1;
                func_80018D40(obj);
            }
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

s32 func_8011DF14(Obj *);
extern u8 D_8007DD88[];
extern void (*D_8007DE28[])(Obj *);

/* Initialize, animate, dispatch, or release the item according to its state. */
void func_8011AD80(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 state;
        func_8003FDD4(obj);
        state = obj->unk4;
        obj->unk0 = 2;
        obj->unk4 = state + 1;
        break;
    }
    case 1:
        if (func_8011DF14(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

typedef struct {
    u32 tag;
    u8 red, green, blue, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} X06Sprite8;

void SetSprt8(void *);

/* Allocate and submit an eight-pixel sprite using the selected palette. */
void func_8011AE68(s16 x, s16 y, u8 u, u8 v, s32 palette) {
    X06Sprite8 *sprite = (X06Sprite8 *)D_1F800164;

    SetSprt8(sprite);
    sprite->code |= 1;
    SetSemiTrans(sprite, 0);
    sprite->x = x;
    sprite->y = y;
    sprite->u = u;
    sprite->v = v;
    sprite->clut = GetClut(0x170, 0x1F0 + (s16)palette);
    AddPrim(D_1F8001E0 + 4, sprite);
    D_1F800164 += sizeof(*sprite);
}

/* Reset the event counters and arm the update. */
void func_8011AF40(void) {
    D_800B0770[0] = 1;
    D_800B0770[2] = 0;
    D_800B0770[3] = 0;
    *(s16 *)(D_800B0770 + 0x4C) = 1;
    *(s16 *)(D_800B0770 + 0x4A) = 0;
}

extern s16 D_800B0778;
void func_8011AFF0(u8 *context);

/* Reset the countdown while paused and draw when the event is ready. */
void func_8011AF78(void) {
    u8 *context = D_800B0770;

    if (D_8009BCA0.unk2 != 0) {
        if (D_8009BCA0.unk7 != 0) {
            D_800B0778 = 120;
        }
        if (D_800B0778 == 0 && (context[0] & 1)) {
            func_8011AFF0(context);
        }
    }
}

extern u32 D_1F8002D4[];
void func_8011B084(u8 *, s16, s16);
void func_8011B7F0(u8 *, s16, s16);
void func_8011BF5C(u8 *, s32, s16, s16);
void func_8011C0BC(u8 *, s16, s16);

/* Draw the event HUD using separate sprite banks for the gauge and counter. */
void func_8011AFF0(u8 *context) {
    DrawEnvBuf env;

    GetDrawEnv(&env);
    func_8004F24C((u16)env.tpage, 1);
    *(u32 *)(context + 0x18) = D_1F8002D4[0];
    func_8011B084(context, 16, 16);
    func_8011B7F0(context, 16, 26);
    func_8011BF5C(context, 0, 136, 208);
    *(u32 *)(context + 0x18) = D_1F8002D8;
    func_8011C0BC(context, 24, 208);
}

/* NONMATCHING: timer digit arithmetic and register spills, 285/481 words differ. */
INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011B084);

/* NONMATCHING: timer digit arithmetic and register spills, 228/478 words differ. */
INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011B7F0);

extern u16 D_8011F5AC[];
extern u16 D_8011F5AE[];
extern u16 *D_801221C0;

/* Animate the icon at zero and draw the gauge over its background. */
void func_8011BF5C(u8 *context, s32 unused, s16 x, s16 y) {
    Obj *task = D_8009BCB4;
    TileRect rect;
    u16 icon;

    if (*(u16 *)((u8 *)task + 0xD0) == 0) {
        if (--*(s16 *)(context + 0x4C) == 0) {
            if (++*(s16 *)(context + 0x4A) >= 3) {
                *(s16 *)(context + 0x4A) = 0;
            }
            *(s16 *)(context + 0x4C) = D_8011F5AC[*(s16 *)(context + 0x4A) * 2];
        }
        icon = D_8011F5AE[*(s16 *)(context + 0x4A) * 2];
    } else {
        icon = *D_801221C0;
    }
    func_8004F3DC(context, x, y, icon);
    func_8004F24C(7, 1);
    rect.x = x - 64;
    rect.y = y - 4;
    rect.w = *(u16 *)((u8 *)task + 0xD0);
    rect.h = 8;
    func_8004F510(&rect, 255, 255, 0);
    rect.x = x - 64;
    rect.y = y - 4;
    rect.w = 128;
    rect.h = 8;
    func_8004F510(&rect, 32, 32, 32);
}

extern u16 *D_8001225C[];

/* Draw one or two counter digits and the accompanying icon. */
void func_8011C0BC(u8 *context, s16 x, s16 y) {
    u8 *count = &D_8009BCE8;
    s32 icon;

    if (*count - 1 >= 10) {
        icon = *D_80012260[(*count - 1) / 10];
        func_8004F2CC(context, x - 5, y, icon);
        func_8004F2CC(context, x + 5, y, *D_80012260[(*count - 1) % 10]);
    } else {
        icon = *D_8001225C[*count];
        func_8004F2CC(context, x, y, icon);
    }
    func_8004F2CC(context, x, y - 4, D_80012650);
    func_8004F24C(21, 1);
}

/* NONMATCHING: width and vertex scheduling, 6/179 words differ. */
INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C234);

typedef struct {
    u32 tag, color;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} X06Quad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    s8 x, y;
} X06Part;

/* Insert a textured quad into the frame ordering table when its depth fits. */
static inline s32 x06Submit(X06Quad *quad, u8 *ot, s32 depth, u32 flag) {
    s32 offset = depth * 4;
    /* Keep the table base in v0 for the offset-first addition. */
    register u32 start asm("v0") = (u32)ot;
    u32 *entry;
    u32 previous;

    if (offset < 0) {
        offset = 0;
    }
    entry = (u32 *)(offset + start);
    if ((u32)((u8 *)entry - D_1F8001E0) >= 0xCA0) {
        return 1;
    }
    previous = *entry;
    *entry = (u32)quad;
    quad->tag = previous | flag;
    return 0;
}

/* Set texture coordinates, palette and depth for a visible sprite part. */
static inline void x06DrawPart(Obj *obj, X06Quad *quad, X06Part *part) {
    s32 failed;
    /* Load depth before the signed layer. */
    register s32 z asm("v1");

    if (func_80045AF8((u8 *)quad)) {
        ((u8 *)quad)[7] = 0x2D;
        SetSemiTrans(quad, obj->unkD >> 7);
        quad->uv0 = part->uv0;
        quad->uv1 = part->uv1;
        quad->uv2 = part->uv2;
        quad->uv3 = part->uv3;
        ((u16 *)&quad->uv1)[1] += obj->unk1E;
        if (obj->unkD & 1) {
            ((u16 *)&quad->uv0)[1] = obj->unk8;
        }
        if (obj->unkB) {
            failed = x06Submit(quad, D_1F8001E0 + 16, obj->unkF, 0x09000000);
        } else {
            z = D_1F800074;
            failed = x06Submit(quad, D_1F8001E0 + 16, obj->unkF + z, 0x09000000);
        }
        if (!failed) {
            D_1F800164 += sizeof(*quad);
        }
    }
}

/* Scale the animation frame and draw its visible parts with optional mirroring. */
void func_8011C500(Obj *obj) {
    X06Quad *quad;
    X06Part *part;
    s16 *frame;
    /* Keep the frame base live across the scale load. */
    register s16 *base asm("v1");
    s32 count;
    u32 width, scale;

    if (!obj->unk24) {
        return;
    }
    func_800459E0(obj, &D_1F800070, &D_1F800074);
    base = (s16 *)obj->unk3C;
    scale = obj->unk64 >> 4;
    frame = base + *(s16 *)obj->unk24 * 2;
    count = frame[0];
    /* Reload the part base after reading the frame header. */
    part = (X06Part *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    do {
        quad = (X06Quad *)D_1F800164;
        if (obj->unk2E & 1) {
            quad->x0 = D_1F800070 + (part->x * scale >> 8);
            quad->y0 = (D_1F800070 >> 16) + (part->y * scale >> 8);
            width = part->width * scale >> 8;
            quad->x2 = quad->x0;
            quad->y1 = quad->y0;
            quad->x1 = quad->x0 + width;
        } else {
            quad->x0 = D_1F800070 - (part->x * scale >> 8);
            quad->y0 = (D_1F800070 >> 16) + (part->y * scale >> 8);
            width = part->width * scale >> 8;
            quad->x2 = quad->x0;
            quad->y1 = quad->y0;
            quad->x1 = quad->x0 - width;
        }
        quad->y2 = quad->y0 + (part->height * scale >> 8);
        quad->x3 = quad->x1;
        /* Finish the last vertex before passing the quad for clipping. */
        *(volatile s16 *)&quad->y3 = quad->y2;
        x06DrawPart(obj, quad, part);
        part++;
    } while (--count);
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C824);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CF38);

extern s16 D_8009C34A;

/* Classify the current value against the three thresholds. */
s16 func_8011D6A8(void) {
    s32 value = D_8009C34A;
    s32 result;

    if (D_8009C33C < value) {
        result = -1;
    } else if (D_8009C33A < value) {
        result = 2;
    } else {
        result = D_8009C338 < value;
    }
    return result;
}


static inline s32 x06_overlap(Obj *obj, Obj *other) {
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 0x14) >= 0x29) {
        return 0;
    }
    if ((u16)((obj->unk40->h.i - other->unk40->h.i) + (obj->unk6C + other->unk6C)) > obj->unk6E + other->unk6E) {
        return 0;
    }
    return (u16)((obj->y.h.i - other->y.h.i) + (obj->unk70 + other->unk70)) <= obj->unk72 + other->unk72;
}

/* Trigger the contact reaction and decrement the linked task counter. */
void func_8011D6F8(Obj *obj, Obj *other) {
    if (D_8009BCA2 && x06_overlap(obj, other) && D_1F8001A4 == 0) {
        Obj *task;
        Fix32 *otherX = other->unk40;
        Fix32 *x;
        s32 px, py;
        s32 firstX, secondX;

        other->unk0 = 2;
        x = obj->unk40;
        px = other->x.h.i;
        py = other->y.h.i;
        secondX = otherX->h.i;
        firstX = x->h.i;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        other->unk2E = secondX < firstX;
        func_800224FC(0, px, py, other->z.h.i);
        task = D_8009BCB4;
        task->unk5 = 4;
        task->unk6 = 0;
        if ((*(s16 *)((u8 *)task + 0xD0) -= 0x10) < 0) {
            *(s16 *)((u8 *)task + 0xD0) = 0;
        }
        D_1F80019E = 0;
    }
}

extern void func_80055A44(Obj *obj);
extern void func_8005548C(Obj *obj);

/* Run both player update routines. */
void func_8011D858(void) {
    Obj *player = &D_800A5398;

    func_80055A44(player);
    func_8005548C(player);
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011D890);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011DF14);

extern void *D_80122360[];

/* Animate the object, then spin through an arc and release it offscreen. */
void func_8011E068(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unkD = 0;
        obj->unk1E = 3;
        obj->unkF = 0xF0;
        obj->unkA = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_80122360[obj->unkC];
        func_800229FC(obj);
        break;
    case 1:
        func_8011DF14(obj);
        func_80022A50(obj);
        break;
    case 2:
        func_8011DF14(obj);
        switch (obj->unk5) {
        case 0:
            obj->unkB = 1;
            obj->unkF = 4;
            obj->unk0 = 2;
            obj->unk82 = -1024;
            obj->unk28 = D_8007722C;
            obj->unk5++;
            obj->unk24 = D_80122360[3];
            func_800229FC(obj);
            break;
        case 1:
            if (obj->unk82 > 0) {
                obj->unk24 = D_80122360[1];
                func_800229FC(obj);
                obj->unk5++;
            }
            /* Fall through. */
        case 2:
            func_80022A50(obj);
            func_80022618(obj, 1 - obj->unk2E);
            obj->unk82 += 64;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 << 8;
            if (!obj->unk1) {
                obj->unk4++;
            }
            break;
        }
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 20) & 255;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
