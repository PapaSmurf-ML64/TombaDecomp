#include "common.h"

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801155A4);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801155A8);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80115608);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80115708);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801158DC);

extern u8 D_8009BCA2;
extern s16 D_800A53AA, D_800A53B2, D_1F80016E;
extern void (*D_8007C5D4[])(Obj *);
void func_8002A334(Obj *);
void func_80029BD8(Obj *, s32, s32);
void func_8002CFF4(Obj *);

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
            func_80029BD8(obj, 1, 1);
        }
        break;
    area2:
        if (D_1F80016A < 30 && D_1F80016E >= -59) {
        first_dialogue:
            func_80029BD8(obj, 1, 0);
        }
        break;
    }
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

extern u16 D_8009BCCA;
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

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80115AF0);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80115C70);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80115D0C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801160A0);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80116498);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801167B8);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80116814);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80116A00);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80116C78);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80116FFC);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011700C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011712C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801172E8);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117390);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801173FC);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117654);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011767C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117740);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117790);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117840);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_801178B8);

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

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117C4C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117C60);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80117FBC);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80118470);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80118A4C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80118C40);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80119404);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80119798);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80119A8C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_80119BCC);

void func_80022C08(Obj *, s32);
void func_800187D4(Obj *);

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

extern u8 *D_1F800334;

/* Resolve the object's model pointer through its table offset. */
void func_8011A2D4(Obj *obj) {
    /* Keep the original table register and two separate base reads. */
    register u8 *volatile *table __asm__("$5") = &D_1F800334;
    register s32 index __asm__("$3") = *(s16 *)&obj->unkAC;
    register s32 *entry __asm__("$2") = (s32 *)*table;
    register u8 *base __asm__("$3");

    entry += index;
    base = *table;

    *(u8 **)((u8 *)obj + 0xA0) = base + entry[1];
}

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A304);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A4B4);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A588);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A650);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A7C0);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011A8B0);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011AAF4);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011ABF4);

void func_8003FDD4(Obj *);
s32 func_8011DF14(Obj *);
void func_8001887C(void *);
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
void SetSemiTrans(void *, s32);
void AddPrim(void *, void *);
extern u16 GetClut(s32, s32);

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

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011AFF0);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011B084);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011B1CC);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011B7F0);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011B91C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011BA78);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011BD20);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011BF5C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011BFF8);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C0BC);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C234);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C500);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C678);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C730);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C824);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011C914);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CB24);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CC08);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CCE8);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CE24);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CF38);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CF50);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011CF9C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011D098);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011D1A8);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011D41C);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011D4F4);

extern s16 D_8009C34A, D_8009C33C, D_8009C33A, D_8009C338;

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

extern u8 D_8009BCA2, D_1F8001A4;
extern Obj *D_8009BCB4;
extern s16 D_1F80019E;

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

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011D9CC);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011DA00);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011DE38);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011DF14);

INCLUDE_ASM("asm/overlays/x06/nonmatchings/x06", func_8011E068);
