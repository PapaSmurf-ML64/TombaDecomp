#include "common.h"

s32 func_80052624(u8 *, u8 *);
s32 func_800508E4(u8 *, u8 *);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011552C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801155A8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80115608);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011570C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801158DC);

void func_8011570C(Obj *obj);

/* Run the object update. */
void func_80115BF0(Obj *obj) {
    func_8011570C(obj);
}

extern s32 func_8002B06C(u8 *);
extern void func_8002A9FC(u8 *);
extern void func_8002ABC0(u8 *);

/* Run the four movement update routines for the object. */
void func_80115C10(u8 *obj) {
    func_8002AF44(obj);
    func_8002B06C(obj);
    func_8002A9FC(obj);
    func_8002ABC0(obj);
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80115C50);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80115C70);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80115D0C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80115D60);

/* Spawn a child carrying the parent state and position. */
void func_80115F60(Obj *parent) {
    Obj *child = func_800183E4();

    if (child != 0) {
        s8 layer;

        child->unk0 = 1;
        child->unk2 = 0x15;
        child->unkC = parent->unk5;
        layer = parent->unkF;
        child->unk90 = parent;
        child->unkF = layer - 1;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
        *(u16 *)&child->unkAC = *(u16 *)&parent->unkAC;
    }
}

/* Spawn a child at the parent position with its substate and a lower draw priority. */
void func_80115FEC(Obj *parent) {
    Obj *child = func_800183E4();

    if (child != 0) {
        s8 layer;

        child->unk0 = 1;
        child->unk2 = 0x60;
        child->unkC = parent->unk5;
        layer = parent->unkF;
        child->unk90 = parent;
        child->unkF = layer - 2;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011606C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801160A0);

extern u16 D_80124EB4[];
extern s8 *D_80124F44[];
extern u8 D_80129558[];

/* Initialize the sprite, then animate it at its parent's table-selected offset. */
void func_80116210(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile u16 *area = &D_8009BCCA;
        u16 palette;
        u8 currentState;
        u32 model;

        *(volatile s16 *)&obj->unk1E = 1;
        *(volatile u8 *)&obj->unkD = 0x81;
        palette = D_80124EB4[*area];
        *(volatile u16 *)&obj->unk2E = 0;
        obj->unk24 = D_80129558;
        *(volatile s16 *)&obj->unk8 = (palette << 6) | 11;
        /* Keep the offset table lookup ahead of the state and model loads. */
        *(Obj *volatile *)&obj->unk94 = (Obj *)D_80124F44[*area];
        currentState = obj->unk4;
        model = *(u32 *)0x1F8002DC;
        obj->unk4 = currentState + 1;
        obj->unk3C = model;
        func_800229FC(obj);
        obj->unk20 = 9;
        break;
    }
    case 1:
        switch (obj->unk5) {
        case 0:
            if (--obj->unk20 == -1) {
                obj->unk5++;
            }
            break;
        case 1: {
            Obj *parent = obj->unk90;
            s8 *offset = (s8 *)obj->unk94 + (parent->unkB8 & 0xE);

            obj->x.h.i = parent->x.h.i + offset[0];
            {
                s32 dy = *(volatile s8 *)(offset + 1);
                u16 parentY = parent->y.h.i;

                obj->y.h.i = dy + parentY;
            }
            if (func_80022A50(obj)) {
                obj->unk4++;
            }
            func_80022E44(obj);
            break;
        }
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* NONMATCHING notes: GCC fills the allocation branch delay slot, shifting the following stores (22/30 words differ). */
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801163EC);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116464);

extern void *D_801293B8;

/* Move the sprite horizontally until the timer expires, pausing during events. */
void func_8011662C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkF = 0;
        obj->unkA = 0;
        obj->unkD = 128;
        obj->unk3C = D_1F8002C8[5];
        obj->unk20 = 40;
        obj->unk80 = 256;
        if (obj->unk2E) {
            obj->unk80 = -256;
        }
        {
            void *animation = D_801293B8;

            *(s16 *)&obj->unkAC = 0;
            obj->unk24 = animation;
        }
        func_800229FC(obj);
        break;
    case 1:
        if (!D_8009BCAA) {
            obj->x.w += obj->unk80 << 8;
            func_80022A50(obj);
            if (--obj->unk20 == -1) {
                obj->unk4++;
            }
        }
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

/* NONMATCHING notes: GCC fills the allocation branch delay slot and shifts the remaining stores (20/26 words differ). */
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116778);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801167E0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116814);

extern void *D_80129340;
extern u32 D_1F8002D4[];
extern u8 D_8009BCDD;
void func_8004FB54(s32);

/* Initialize the sprite and update its animation and triggered substate. */
void func_801168F0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk1E = 16;
        obj->unkD = 0;
        model = D_1F8002D4[0];
        animation = D_80129340;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        {
            s32 subtype = obj->unk3;
            s32 substate;

            if (subtype != state) {
                break;
            }
            substate = obj->unk5;
            if (substate == subtype) {
                goto active;
            }
            if (substate >= 2 || substate != 0) {
                break;
            }
            if (D_8009BCDD == 0) {
                D_8009BCA0.unk4 = 2;
                obj->unk2E = 0x60;
                func_8004FB54(0x60);
                obj->unk5++;
            }
            break;
        active:
            func_8004FB54((s16)obj->unk2E);
            if (D_8009BCDD == 3) {
                obj->unk5--;
            }
            break;
        }
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801293C0;

/* Set up the scaled sprite, activate it, or release it. */
void func_80116A60(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk64 = 0x6000;
        obj->unk1E = 13;
        obj->unkD = 0x80;
        model = D_1F8002D4[0];
        animation = D_801293C0;
        obj->unk3C = model;
        obj->unk24 = animation;
        break;
    }
    case 1:
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801293D0[];

/* Set up the subtype animation, update it, or release the sprite. */
void func_80116B14(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype = obj->unk3;

        obj->unk4 = state + 1;
        obj->unk1E = 12;
        obj->unk7C = 0x80;
        if (subtype == 0) {
            obj->unkA5 = 0;
            obj->unkA6 = 0x40;
        } else {
            *(s8 *)&obj->unkA5 = -80;
            obj->unkA6 = 0;
        }
        subtype = ((volatile Obj *)obj)->unk3;
        obj->unk8C = 0;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_801293D0[subtype];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116C1C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116C78);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116DF8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116FA0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80116FFC);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011700C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801170E4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801172E8);

/* Return immediately. */
void func_80117390(void) {
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117398);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801173FC);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117664);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011767C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801176E0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117790);

extern s16 D_1F80017E[];

/* Spawn a type-0x61 object near the camera position. */
void func_8011781C(void) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *x = obj->unk40;
        Fix32 *z;
        s16 y;

        obj->unk0 = 1;
        obj->unk2 = 0x61;
        obj->unk3 = 5;
        x->h.i = D_1F800176;
        y = D_1F80017A[0];
        z = obj->unk44;
        obj->y.h.i = y - 0x104;
        z->h.i = D_1F80017E[0];
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117894);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801178B8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117AB0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117C4C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117C60);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80117D3C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011812C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80118420);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011855C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80118694);


/* Initialize, update, or release the object according to its state. */
void func_80118960(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk0 = 2;
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801189F4);

/* Pull the other object closer until it is within 16 units. */
s32 func_80118C64(Obj *obj, Obj *other) {
    s32 dx = other->unk40->h.i - obj->unk40->h.i;
    s32 dy = other->y.h.i - obj->y.h.i;
    s32 angle;

    if (SquareRoot0(dx * dx + dy * dy) <= 16) {
        return 1;
    }
    obj->unk38 = func_80023168(dx, dy) & 0xFF;
    angle = (obj->unk38 + 128) & 0xFF;
    dy = obj->unk80 * D_8007D788[angle] >> 12;
    dx = obj->unk80 * D_8007DB88[angle] >> 12;
    other->unk40->w += dx << 8;
    other->y.w += dy << 8;
    if ((obj->unk80 -= 32) < 512) {
        obj->unk80 = 512;
    }
    return 0;
}

/* NONMATCHING notes: 9/67 words differ in angle registers and rotation load scheduling. */
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80118D9C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80118EA8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80119404);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80119798);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801197E8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011994C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80119D30);

extern u16 D_80124FE4[];
extern void *D_80129338;

/* Set the sprite bounds and animation, then update or release it. */
void func_80119FEC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 variant;
        u16 extent;
        void *animation;
        u32 model;

        obj->unk4 = state + 1;
        obj->unk6C = 2;
        obj->unk6E = 6;
        variant = obj->unkC;
        obj->unk70 = 56;
        extent = D_80124FE4[variant];
        obj->unk1E = 16;
        obj->unkD = 0;
        animation = D_80129338;
        obj->unk72 = extent;
        model = D_1F8002D4[0];
        obj->unk24 = animation;
        obj->unk3C = model;
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Rotate the local offset and add the parent's position. */
static inline void x14UpdateOffset(Obj *obj) {
    Obj *parent = obj->unk90;
    GteSVec offset;
    GteMatrix *matrix = (GteMatrix *)obj->pad48;

    func_80024AEC(&D_1F800000);
    offset.x = obj->unk30 >> 16;
    offset.y = obj->unk34 >> 16;
    offset.z = obj->unk38 >> 16;
    MulMatrix0(parent->pad48, &D_1F800000, matrix);
    ApplyRotMatrix(&offset, matrix->t);
    matrix->t[0] += parent->x.h.i;
    matrix->t[1] += parent->y.h.i;
    matrix->t[2] += parent->z.h.i;
    obj->x.h.i = matrix->t[0];
    obj->y.h.i = matrix->t[1];
    obj->z.h.i = matrix->t[2];
    func_80022E44(obj);
}

/* Set the smaller bounds and follow the parent at a rotated offset. */
void func_8011A0C8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkA = 16;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        *(s32 *)((u8 *)obj + 0xA0) = 0;
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 6;
        obj->unk72 = 12;
        break;
    case 1:
        x14UpdateOffset(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Set the larger bounds and follow the parent at a rotated offset. */
void func_8011A22C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkA = 0;
        obj->unk24 = NULL;
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 10;
        obj->unk72 = 20;
        break;
    case 1:
        x14UpdateOffset(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011A38C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011A4B4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011A650);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011A7C0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011AAF4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011AB74);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011B1CC);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011B350);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011B91C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011BA78);

s32 func_80050FE0(u8 *, u8 *);
extern u8 D_1F8001A4;

/* Start the hit reaction and orient the first object toward the second. */
void func_8011BB50(Obj *obj, Obj *other) {
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
        s32 otherX, x;

        obj->unk0 = 2;
        otherX = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk2E = x < otherX;
        func_800505B0((u8 *)obj, 2);
        D_1F80019E = 0;
    }
}

/* Apply the hit reaction to the object selected by the second object’s subtype. */
void func_8011BC04(Obj *obj, Obj *other) {
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
        if (other->unk3 == 1) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        } else {
            s32 otherX, x;

            obj->unk0 = 2;
            otherX = other->unk40->h.i;
            x = obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = x < otherX;
            func_800505B0((u8 *)obj, 1);
        }
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011BCE0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011BD20);

/* Apply the area-specific contact reaction and reset the second object. */
void func_8011BDA4(Obj *obj, Obj *other) {
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
        if (D_8009BCCA == 7) {
            s32 otherX, x;

            obj->unk0 = 2;
            otherX = other->unk40->h.i;
            x = obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = x < otherX;
            func_800505B0((u8 *)obj, 1);
        } else {
            if (obj->unk40->h.i > other->unk40->h.i) {
                obj->unk2E = 1;
                obj->unk7C = 512;
            } else {
                obj->unk2E = 0;
                obj->unk7C = -512;
            }
            D_8009B698[9] = 10;
            obj->unk4 = 6;
            obj->unk5 = 7;
            obj->unk6 = 0;
        }
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}

s32 func_80050BBC(u8 *, u8 *);
void func_800322A4(u8, s32, s32, s32);

/* On overlap, run the contact reaction and reset the second object's state if hit. */
void func_8011BEE4(u8 *a, u8 *b) {
    if ((s16)func_80052624(a, b) >= 0) {
        if (func_80050BBC(a, b)) {
            Obj *obj = (Obj *)b;
            obj->unk0 = 2;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800322A4(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011BF60);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011BFF8);


/* Choose the scripted or normal reaction after contact. */
void func_8011C0B0(Obj *obj, Obj *other) {
    if (D_1F8001A4 == 0 && obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
        if (obj->unkAC >= 2) {
            u8 active = 2;

            obj->unk0 = active;
            obj->unk2E = 1;
            obj->unk4 = active;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        } else {
            obj->unkAC = 0;
            other->unk0 = 2;
            other->unk6A = 1;
            func_800EDDDC(obj, 16, 0);
            obj->unk0 = 6;
            obj->unk4 = 5;
            obj->unk5 = 101;
            obj->unk6 = 0;
        }
        D_1F80019E = 0;
    }
}


/* Trigger the nonzero-subtype object on contact and update the first object when allowed. */
void func_8011C1A8(u8 *a, u8 *b) {
    Obj *obj = (Obj *)a;
    Obj *other = (Obj *)b;

    if (obj->unkAC != 2 && !(obj->unk0 & 2) && other->unk3 && (s16)func_80050FE0(a, b)) {
        other->unk69 = 1;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        if (D_1F8001A4 == 0) {
            obj->unk0 = 2;
            obj->unk2E = 1;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0(a, 1);
            D_1F80019E = 0;
        }
    }
}

/* Start the hit reaction and reset both objects’ substates. */
void func_8011C270(Obj *obj, Obj *other) {
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
        s32 otherX, x;

        obj->unk0 = 2;
        otherX = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk2E = x < otherX;
        func_800505B0((u8 *)obj, 2);
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}

/* Run the hit reaction and clear the scratch counter on overlap. */
void func_8011C334(u8 *a, u8 *b) {
    if ((s16)func_80052624(a, b) >= 0) {
        func_800508E4(a, b);
        D_1F80019E = 0;
    }
}

/* Choose the contact reaction and clear the script state before dispatch. */
void func_8011C384(Obj *obj, Obj *other) {
    if (D_1F8001A4 == 0 && obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
        if (obj->unkAC >= 2) {
            u8 active = 2;

            obj->unk0 = active;
            obj->unk2E = 1;
            obj->unk4 = active;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        } else {
            other->unk0 = 2;
            other->unk6A = 1;
            obj->unkAC = 0;
            func_800EDDDC(obj, 16, 0);
            obj->unk0 = 6;
            obj->unk4 = 5;
            obj->unk5 = 101;
            obj->unk6 = 0;
        }
        D_1F80019E = 0;
    }
}

/* NONMATCHING notes: 2/105 words differ in the register used to test the second object's flags in case 2. */
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C47C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C620);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C678);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C6B4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C730);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C73C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C840);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011C914);

extern s16 D_800A38E4, D_800A38E6;

/* Clamp the active coordinate at the outer bounds or probe 16 units ahead. */
s32 func_8011C948(Obj *obj) {
    s32 offset;

    if (obj->unk7A & 1) {
        offset = -16;
        if (obj->unk40->h.i < D_800A38E4 - 144) {
            obj->unk40->h.i = D_800A38E4 - 144;
            return 1;
        }
    } else {
        offset = 16;
        if (obj->unk40->h.i > D_800A38E6 + 144) {
            obj->unk40->h.i = D_800A38E6 + 144;
            return 1;
        }
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, obj->unk7A) != 0;
}

/* Clamp at the outer bounds, probe ahead, then check 18 units below the object. */
s32 func_8011CA00(Obj *obj) {
    s32 offset;

    if (obj->unk2E & 1) {
        offset = -16;
        if (obj->unk40->h.i < D_800A38E4 - 144) {
            obj->unk40->h.i = D_800A38E4 - 144;
            return 1;
        }
    } else {
        offset = 16;
        if (obj->unk40->h.i > D_800A38E6 + 144) {
            obj->unk40->h.i = D_800A38E6 + 144;
            return 1;
        }
    }
    if (!func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, obj->unk2E & 1)) {
        return func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 18) != 0;
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CAF4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CB24);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CBD0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CC08);

extern s16 D_1F8000EE;

/* Check whether the point is inside the camera bounds. */
s32 func_8011CC3C(s16 *point) {
    s32 visible = (u16)(point[0] - D_1F8000EE + 0xA0) < 0x141;

    if (visible) {
        return (u16)(point[1] - D_1F8000F2 + 0x6E) < 0xDD;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CC8C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CCE8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CD14);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CE24);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CE54);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CF50);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CF9C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011CFA0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D098);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D1A8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D41C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D4F4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D534);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D6A8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D894);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011D9CC);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011DA00);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011DAB0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011DE38);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011DE4C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011E194);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011E55C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011E824);

extern s32 D_80125174[];

/* Play the sound selected by the current area. */
void func_8011EB94(void) {
    func_8001FFE8(D_80125174[D_8009BCCA]);
}

extern s32 D_80125194[];

/* Play the sound selected by the current area. */
void func_8011EBCC(void) {
    func_8001FFE8(D_80125194[D_8009BCCA]);
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011EC04);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011ED78);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011EEE4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011F158);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011F2C4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011F4A4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011F674);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011F7E0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011F97C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8011FA04);

extern s16 D_801258F4[];

/* Spawn three objects with the selected facing, offsets and initial speeds. */
void func_8011FF98(Obj *parent, s32 flags) {
    s32 offset, facing, i;

    if ((flags & 3) == 2) {
        offset = -36;
        facing = 1;
    } else {
        offset = 36;
        facing = 0;
    }
    for (i = 0; i < 3; i++) {
        Obj *obj = func_80018354();

        if (obj) {
            obj->unk0 = 2;
            obj->unk2 = 0x46;
            obj->unk3 = i + 1;
            obj->unk2E = facing;
            obj->unk80 = D_801258F4[i * 2];
            if ((flags & 3) == 1) {
                obj->unk80 = -obj->unk80;
            }
            obj->unk82 = D_801258F4[i * 2 + 1];
            if (!(flags & 4)) {
                obj->x.h.i = parent->x.h.i + offset;
                obj->unkC = 0;
            } else {
                obj->unk82 -= 512;
                obj->unkC = 1;
                obj->x.h.i = parent->x.h.i;
            }
            obj->y.h.i = parent->y.h.i;
            obj->z.h.i = parent->z.h.i;
        }
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801200E4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801204B4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120534);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801205D8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120708);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120738);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801208F4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120AB0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120AC8);

/* Spawn six type 0x47 objects with the parent's appearance and position. */
void func_80120BA0(Obj *parent, u8 subtype) {
    s32 i;

    for (i = 0; i < 6; i++) {
        Obj *child = func_80018354();

        if (child) {
            child->unk0 = 2;
            child->unk2 = 0x47;
            child->unk3 = subtype;
            child->unkC = i + 1;
            child->unk4 = 2;
            child->unkA = parent->unkA;
            child->unk1E = parent->unk1E;
            child->unkD = parent->unkD;
            child->unk3C = parent->unk3C;
            child->unkF = parent->unkF;
            child->x.w = parent->x.h.i << 16;
            child->y.w = parent->y.h.i << 16;
            child->z.w = parent->z.h.i << 16;
        }
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120C90);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120E90);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80120ECC);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8012104C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801210A4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801212D4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8012137C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121468);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121748);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8012175C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121B04);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121B90);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121C00);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121CD4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121D5C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121DF0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121F54);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80121FF4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8012212C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80122258);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8012225C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8012228C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801222E4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80122538);

/* Spawn a type-0x4B object eight units to the side of its parent. */
void func_801229DC(Obj *parent) {
    Obj *child = func_80018354();

    if (child != NULL) {
        s32 offset;

        child->unk0 = 2;
        child->unk2 = 0x4B;
        child->unkF = -12;
        child->unkA = 2;
        child->unk8C = 0;
        child->unk3 = 1;
        child->unkC = 2;
        offset = parent->unk2E ? -8 : 8;
        child->x.h.i = parent->x.h.i + offset;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80122A74);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80122B1C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80122DF0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80122E44);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80123038);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801230A8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801234A0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80123760);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80123814);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80123B8C);

/* Clamp at the outer bounds or probe eight units in the direction of travel. */
s32 func_80123C60(Obj *obj) {
    s32 offset;
    s32 facing;

    if (obj->unk80 < 0) {
        offset = -8;
        facing = 1;
        if (obj->unk40->h.i < D_800A38E4 - 152) {
            obj->unk40->h.i = D_800A38E4 - 152;
            return 1;
        }
    } else {
        offset = 8;
        facing = 0;
        if (obj->unk40->h.i > D_800A38E6 + 152) {
            obj->unk40->h.i = D_800A38E6 + 152;
            return 1;
        }
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing) != 0;
}

extern u8 D_80125A3C[], D_80125A4C[];

/* Test a square centered on the camera. */
static inline s32 inCameraRange(Obj *obj, s32 radius) {
    s32 width = 2 * radius;

    if ((u16)(obj->unk40->h.i - D_1F80016A + radius) > width) {
        return 0;
    }
    return (u16)(obj->y.h.i - D_1F80016E + radius) <= width;
}

/* Choose a random entry from the near or far table, or zero outside both. */
s32 func_80123D14(Obj *obj) {
    if (inCameraRange(obj, 64)) {
        return D_80125A3C[func_80022570() & 15];
    }
    if (inCameraRange(obj, 128)) {
        return D_80125A4C[func_80022570() & 15];
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_80123E14);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_8012426C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14", func_801244F8);
