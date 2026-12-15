#include "common.h"

extern s32 func_80056284(Obj *obj, Obj *other);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80115B68);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80115C70);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80115D0C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116064);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801160A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116814);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801168F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116A28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116C78);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80116FFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011700C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801172E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117390);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801173FC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011767C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117788);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117790);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801178B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117988);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117B5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117C4C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117C60);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117CEC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80117F10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801180DC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801181C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801182E0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80118500);

extern u32 D_1F8002D4[];
extern void *D_8013A538;

/* Initialize the sprite and play its sound, then update or release it. */
void func_801185BC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 8;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk3 = 0;
        obj->unkF = -8;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A538;
        func_800229FC(obj);
        func_8001FFE8(0x30);
        break;
    case 1:
        if (func_80022E44(obj) == 0 || func_80022A50(obj) != 0) {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern s16 D_801379C0[];
extern void *D_8013A53C[];

/* Set the sprite palette and animation, then update or release it. */
void func_801186AC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 subtype;

        obj->unk4 = state + 1;
        obj->unk1E = 9;
        obj->unk8 = GetClut(0xC0, D_801379C0[obj->unkC]);
        obj->unkD = 1;
        obj->unkF = -20;
        subtype = obj->unk3;
        obj->unkA = 0;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A53C[subtype];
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

extern u8 D_8013AB58[];

/* Initialize the sprite, advance its animation and release it when done. */
void func_801187B8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 10;
        obj->unk8 = GetClut(224, 484);
        obj->unkD = 1;
        obj->unkA = 0;
        obj->unk3 = 0;
        obj->unkF = -13;
        obj->unk2E = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013AB58;
        func_800229FC(obj);
        break;
    case 1:
        if (!func_80022E44(obj)) {
            func_80023020(obj);
        }
        if (func_80022A50(obj)) {
            obj->unk4++;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type 8 object at the supplied integer coordinates. */
void func_801188D4(s32 unused, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != 0) {
        obj->unk0 = 1;
        obj->unk2 = 8;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80118944);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80118BB4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80118CD8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80119404);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80119498);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80119648);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80119768);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80119798);

extern void *D_8013A55C[];
void func_80119768(Obj *obj);

/* Set the subtype animation and run the subtype-zero update while active. */
void func_8011998C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk98 = 10;
        obj->unk9A = 0;
        obj->unk1E = 12;
        obj->unkF = -5;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk2E = 0;
        obj->unk4++;
        obj->unk24 = D_8013A55C[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj) && obj->unk3 == 0) {
            func_80119768(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80119A94);

/* Attempt three type-0xB spawns along a diagonal with random variants and timers. */
void func_80119D80(s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Obj *obj = func_800183E4();

        if (obj != NULL) {
            obj->unk0 = 1;
            obj->unk2 = 0xB;
            obj->unk40->w = (x + i * 24 - 24) << 16;
            obj->y.w = (y + (i - 1) * 16) << 16;
            obj->unk44->w = z << 16;
            obj->unk3 = func_80022570() & 3;
            obj->unkC = func_80022570() & 1;
            obj->unk20 = func_80022570() & 31;
        }
    }
}

extern void *D_8013A460;

/* Restart the sprite animation when the player state matches its variant. */
void func_80119E60(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk2E = 0;
        obj->unk1E = 12;
        model = D_1F8002D4[0];
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unkF = -7;
        animation = D_8013A460;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        break;
    }
    case 1: {
        u8 substate;

        func_80022E44(obj);
        substate = obj->unk5;
        if (substate == 0) {
            goto restart;
        }
        if (substate == state) {
            goto animate;
        }
        break;
    restart:
        if (D_8009B698[0xA] == obj->unkC) {
            obj->unk24 = D_8013A460;
            func_800229FC(obj);
            obj->unk5++;
        }
        break;
    animate:
        if (func_80022A50(obj) != 0) {
            obj->unk5 = 0;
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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80119FA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A0E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A424);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A4B4);

extern void *D_8013A478;

/* Initialize the sprite in two steps, then update or release it. */
void func_8011A530(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 substate = obj->unk5;

        switch (substate) {
        case 0: {
            u32 model = D_1F8002E8;
            void *animation = D_8013A478;
            u8 next = ((volatile Obj *)obj)->unk5;

            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unkF = 5;
            obj->unk2E = 0;
            obj->unk3C = model;
            obj->unk24 = animation;
            obj->unk5 = next + 1;
            break;
        }
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A638);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A650);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A7C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A800);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011A92C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011AA30);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011AAF4);

extern void *D_8013A4B0[];

/* Initialize the sprite when its event flag permits, update it, or release it. */
void func_8011AB40(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C114 != 0xFF) {
            obj->unk4 = 3;
        } else {
            u32 model;
            u8 variant;

            obj->unk4 = state + 1;
            obj->unk1E = 8;
            model = D_1F8002D4[0];
            variant = obj->unkC;
            obj->unkD = 0;
            obj->unk3C = model;
            obj->unk24 = D_8013A4B0[variant];
        }
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011AC10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011B1CC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011B2B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011B91C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011BA78);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011BB54);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011BD20);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011BFF8);

extern u16 (*D_80137EB4[])[8];
extern void (*D_80137EC0[])(Obj *), (*D_80137ECC[])(Obj *), (*D_80137EDC[])(Obj *);

/* Initialize the configured object and dispatch its update by subtype and variant. */
void func_8011C360(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile u16 *config = D_80137EB4[obj->unk3][obj->unkC];
        u8 next;
        u16 velocity;

        obj->unk6C = *config++;
        obj->unk6E = *config++;
        obj->unk70 = *config++;
        obj->unk7C = *config;
        obj->unk72 = *config++;
        obj->unkA5 = *config++;
        obj->unkA6 = *config++;
        obj->unk2C = *config;
        /* Keep the state read ahead of the last configuration halfword. */
        next = *(volatile u8 *)&obj->unk4;
        velocity = config[1];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk2E = 128;
        obj->unk20 = 0;
        obj->unk69 = 0;
        obj->unk4 = next + 1;
        obj->unk7E = velocity;
        break;
    }
    case 1: {
        s32 subtype;
        void (*update)(Obj *);

        if (!func_80022E44(obj)) {
            break;
        }
        subtype = obj->unk3;
        if (subtype == state) {
            goto subtypeOne;
        }
        if (subtype >= 2) {
            goto upperSubtype;
        }
        if (subtype == 0) {
            goto subtypeZero;
        }
        break;
    upperSubtype:
        if (subtype == 2) {
            goto subtypeTwo;
        }
        break;
    subtypeZero:
        update = D_80137EC0[obj->unkC];
        goto dispatch;
    subtypeOne:
        update = D_80137ECC[obj->unkC];
        goto dispatch;
    subtypeTwo:
        update = D_80137EDC[obj->unkC];
    dispatch:
        update(obj);
        break;
    }
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Move the flags value one step toward 0x80. */
void func_8011C554(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x80) {
        u16 next;

        if (value <= 0x80) {
            next = value + 1;
        } else {
            next = value - 1;
        }
        obj->unk2E = next;
    }
}

/* Increase the flags value unless it is already 0x8F. */
void func_8011C580(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x8F) {
        obj->unk2E = value + 1;
    }
}

/* Move the flags value one step toward 0x87. */
void func_8011C5A0(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x87) {
        u16 next;

        if (value < 0x87) {
            next = value + 1;
        } else {
            next = value - 1;
        }
        obj->unk2E = next;
    }
}

/* Move the flags value one step toward 0x83. */
void func_8011C5CC(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x83) {
        u16 next;

        if (value < 0x83) {
            next = value + 1;
        } else {
            next = value - 1;
        }
        obj->unk2E = next;
    }
}

/* Increase the flags value by two, capped at 0x8F. */
void func_8011C5F8(Obj *obj) {
    if ((obj->unk2E += 2) > 0x8F) {
        obj->unk2E = 0x8F;
    }
}

/* Increase the flags value by two, capped at 0x87. */
void func_8011C624(Obj *obj) {
    if ((obj->unk2E += 2) > 0x87) {
        obj->unk2E = 0x87;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011C650);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011C678);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011C730);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011C914);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011C9C0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011CB24);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011CC08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011CCE8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011CD28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011CE24);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011CF50);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011CF9C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D098);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D1A8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D1D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D2B0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D378);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D41C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D43C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D4F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D500);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D65C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D6A8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011D9CC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011DA00);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011DB88);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011DE38);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011DFB8);

/* NONMATCHING notes: The repeated model table loads and offset use different registers (7/46 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011E520);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011E5D8);

extern volatile u8 D_800A53A7;

/* Set subtype-zero bounds and align the sprite with the player. */
void func_8011E850(Obj *obj) {
    /* Reuse v0 for initialization constants and the player layer. */
    register s32 value __asm__("$2");

    if (obj->unk3 != 0) {
        return;
    }
    value = 0x58;
    obj->unk6C = value;
    value = 0x60;
    obj->unk6E = value;
    value = 4;
    obj->unk70 = value;
    value = 8;
    obj->unk72 = value;
    value = 0x11;
    obj->unkA = value;
    value = D_800A53A7;
    *(volatile s32 *)&obj->unk84 = 0;
    *(volatile s32 *)&obj->unk88 = 0;
    *(volatile s32 *)&obj->unk8C = 0;
    obj->unkF = value + 1;
    obj->unk44->h.i = D_800A53DC[1];
    obj->unk4++;
}

/* Start a 128-tick rotation and descent when the player enters substate 5. */
void func_8011E8D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_800A5398.unk5 == 5) {
            obj->unk20 = 128;
            obj->unk5++;
        }
        break;
    case 1:
        obj->unk8C += 32;
        obj->y.h.i += 2;
        if (--obj->unk20 == 0) {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011E958);

extern void *D_8013A494, *D_8013A498;
extern u8 D_800A5401;

/* Animate the paired objects and advance the event once the player is ready. */
void func_8011EAEC(Obj *obj) {
    s16 offset;

    switch (obj->unk6) {
    case 0: {
        Obj *child;
        s16 start;
        s16 end;
        Fix32 *position;

        obj->unk69 = 0;
        obj->unk24 = D_8013A494;
        func_800229FC(obj);
        child = *(Obj *volatile *)&obj->unk90;
        start = *(volatile s16 *)&obj->y.h.i;
        end = *(volatile s16 *)&obj->y.h.i;
        position = *(Fix32 *volatile *)&obj->unk40;
        obj->unk88 = 256;
        obj->unk7C = start;
        obj->unk7E = end;
        child->unk40->h.i = position->h.i - 6;
        obj->unk6++;
        /* Fall through. */
    }
    case 1:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        if (*(u16 *)&D_800A5398.unk4 == 5 && D_800A5401 && D_800A5403) {
            obj->unk6 = 2;
            obj->unk20 = 40;
        }
        break;
    case 2:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj);
        func_80022A50(obj->unk90);
        if (obj->unk69) {
            /* Retain the child pointer until the animation call. */
            register Obj *child __asm__("$6") = obj->unk90;

            child->unk24 = D_8013A498;
            func_800229FC(child);
            D_800A5403 = 0;
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 3: {
        /* Keep the position sum in v0 for the store before the bounds check. */
        register s16 y __asm__("$2");
        s16 next;
        s16 limit;

        func_80022A50(obj);
        if ((obj->unk88 += 4) > 512) {
            obj->unk88 = 512;
        }
        offset = func_8002293C((u8)obj->unk88, 4);
        if (offset < 0) {
            offset = -offset;
        }
        y = *(volatile s16 *)&obj->unk7C + offset;
        next = *(volatile s16 *)&obj->unk7C + 1;
        obj->unk7C = next;
        *(volatile s16 *)&obj->y.h.i = y;
        limit = obj->unk7E;
        if (next < limit) {
            y = *(volatile s16 *)&obj->y.h.i;
            obj->unk7C = limit;
            obj->unk6 = 2;
            obj->unk7E = y + 16;
        }
        break;
    }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011ED30);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011F4B4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011F5F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011F7E4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011FA84);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011FBE0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8011FF1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120054);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120474);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801205CC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801205D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120708);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012095C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120A6C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120AC8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120BC0);

/* Spawn a type 0x44 object at the supplied integer coordinates. */
Obj *func_80120DAC(u8 variant, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        obj->unkC = variant;
        obj->unk0 = 1;
        obj->unk2 = 0x44;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
    return obj;
}

typedef struct {
    u8 pad[0xB4];
    Obj *parts[6];
} X00PartController;

/* Enter state 2 on the six objects referenced by the controller. */
void func_80120E30(X00PartController *controller) {
    controller->parts[0]->unk4 = 2;
    controller->parts[1]->unk4 = 2;
    controller->parts[2]->unk4 = 2;
    controller->parts[3]->unk4 = 2;
    controller->parts[4]->unk4 = 2;
    controller->parts[5]->unk4 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120E78);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120E90);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80120ECC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801210A4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801211A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121330);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012137C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121468);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801216BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121748);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121810);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121A74);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121C00);


/* Set the timer when the area and progress conditions hold. */
void func_80121CD4(Obj *obj) {
    if (D_8009BCCA == 3 && D_8009C10D == 0xFF && D_8009BCEA == 0) {
        obj->unk20 = 0x8C;
    }
}


/* Play the object effect and trigger the effect at its position. */
void func_80121D1C(Obj *obj) {
    func_800EDEBC(obj, 0xD);
    func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121D5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121F54);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80121FF4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122258);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012228C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122538);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122688);

/* Spawn a type-7 effect at the supplied position and inherit its parent's timer. */
void func_8012298C(Obj *parent, s16 *position, s32 variant) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 4;
        child->unk2 = 7;
        child->unk3 = variant;
        child->unkC = 0;
        child->unkF = -10;
        child->unk2E = 0;
        child->x.w = (u32)position[1] << 16;
        child->y.w = (u32)position[3] << 16;
        child->z.w = (u32)position[5] << 16;
        child->unk94 = parent;
        child->unkB4 = parent->unkB6;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122A34);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122B1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122D60);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122E44);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122EA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80122F64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80123038);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80123148);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80123314);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80123AC4);

/* Mark contact with an overlapping subtype-one object. */
void func_80123D24(Obj *obj, Obj *other) {
    if (other->unk3 != 1) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i) >= 91) {
        return;
    }
    if ((u16)(obj->unk70 + (obj->y.h.i - other->y.h.i + 32)) <= obj->unk72 + 64) {
        obj->padA8[0] = 4;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80123DC8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80123F00);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80124054);

s16 func_80051090(void *, void *);
s32 func_80051C98(u8 *, u8 *);

/* Select the object-pair handler based on whether the second object has a child. */
void func_80124200(Obj *obj, Obj *other) {
    if (other->unk94 == 0) {
        func_80051090(obj, other);
    } else {
        func_80051C98((u8 *)obj, (u8 *)other);
    }
}

extern s16 func_80051284(void *, void *);

/* Run the object-pair handler. */
void func_80124240(Obj *obj, Obj *other) {
    func_80051284(obj, other);
}

/* Run the object-pair handler. */
void func_80124260(Obj *obj, Obj *other) {
    func_80051284(obj, other);
}


/* Select the second object's facing from the contact result. */
void func_80124280(Obj *obj, Obj *other) {
    if (other->unk94 == NULL) {
        s32 contact = (s16)func_80051A18(obj, other);
        u16 facing;

        if (contact > 0) {
            if (contact == 1) {
                facing = 2;
            } else if (contact == 3) {
                facing = 3;
            } else {
                return;
            }
            other->unk2E = facing;
        }
    }
}

extern void func_80051804(Obj *obj, Obj *other);

/* Run the object-pair handler when the second object has no child. */
void func_801242E8(Obj *obj, Obj *other) {
    if (other->unk94 == NULL) {
        func_80051804(obj, other);
    }
}

/* Run the object-pair handler. */
void func_80124318(Obj *obj, Obj *other) {
    func_80051A18(obj, other);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80124338);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801245FC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801248A0);


/* Set the contact reaction according to the object mode and hit result. */
void func_80124B38(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            other->unk0 = 4;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)obj->padE4 = other;
            obj->unkAC = 2;
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
            other->unk69 = 8;
            if (*(u8 *)0x1F8001A4 == 0 && !(obj->unk0 & 2)) {
                s32 x, otherX;

                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk2E = x < otherX;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            s32 x, otherX;

            x = obj->unk40->h.i;
            otherX = other->unk40->h.i;
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk7A = otherX < x;
        }
        break;
    }
}

/* Run the contact reaction and update facing for eligible object types. */
void func_80124CC8(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80052624((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        u8 type;

        func_800508E4((u8 *)obj, (u8 *)other);
        type = obj->unk2;
        if (type == 10) {
            return;
        }
        if (type != 1) {
            u16 flags = obj->unk2E;

            if (flags < 4) {
                facing = flags & 1;
            } else {
                facing = 3;
            }
        } else {
            facing = obj->unk2E & 1;
        }
        other->unk2E = facing;
        D_1F80019E = 0;
    }
}

extern s32 func_8005242C(u8 *, u8 *);
extern s32 func_800508E4(u8 *, u8 *);

/* On a hit, copy facing and frame information to the affected object. */
void func_80124D6C(Obj *obj, Obj *other) {
    if ((s16)func_8005242C((u8 *)obj, (u8 *)other) >= 0 &&
        func_800508E4((u8 *)obj, (u8 *)other)) {
        Obj *target = other;
        u16 frame;

        if (target->unk2C != 0) {
            target = *(Obj **)((u8 *)target + 0x28);
        }
        target->unk2E = obj->unk2E & 1;
        frame = other->unk2C;
        target->unk68 = 1;
        target->unk6B = frame;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80124DF0);

s32 func_80052624(u8 *, u8 *);

/* Activate the second object on overlap unless the first has type 8. */
void func_80124F60(Obj *obj, Obj *other) {
    if (other->unk4 == 0 && (s16)func_80052624((u8 *)obj, (u8 *)other) >= 0 &&
        obj->unk2 != 8) {
        other->unk4 = 1;
        other->unk5 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80124FC8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801250E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80125274);

s32 func_80051488(Obj *, Obj *);

/* Link the target or start the contact reaction according to the hit result. */
void func_80125354(Obj *obj, Obj *other) {
    s32 hit = func_80051488(obj, other);

    if ((s16)hit == -1) {
        return;
    }
    if ((s16)hit == 3 && obj->unkAC == 1) {
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        other->unk69 = 0;
        *(Obj **)((u8 *)obj + 0xE4) = other;
        obj->unkAC = 2;
    } else if (!(other->unk0 & 2) && !(obj->unk0 & 2) && obj->unk9C == 0 && (s16)hit < 2) {
        obj->unk0 = 2;
        obj->unk4 = 1;
        obj->unk2E = hit;
        obj->unk5 = 0x35;
        obj->unk6 = 0;
    }
}


/* Link the affected object and advance both objects' reaction states. */
void func_8012543C(Obj *obj, Obj *other) {
    if (other->unk2 != 0x12 || other->unk4 != 0) {
        s16 hit = func_80051488(obj, other);

        if (hit != -1 && hit == 3 && obj->unkAC == 1) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            *(Obj **)((u8 *)obj + 0xE4) = other;
            obj->unkAC = 2;
        }
    }
}

/* Update the collision flags and start an effect on an eligible hit. */
void func_801254DC(Obj *obj, Obj *other) {
    s16 hit = func_80051284(obj, other);

    if (hit != 0) {
        u8 flags = obj->unkA6;

        if (flags & 2) {
            obj->unkA6 = flags + 2;
        }
        if (hit == 1 && obj->unkAC == hit) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            *(Obj **)((u8 *)obj + 0xE4) = other;
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80125584);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801257A8);

/* Record the side of contact when the two collision boxes overlap. */
void func_801259DC(Obj *obj, Obj *other) {
    s32 x;

    other->unk69 = 0;
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    x = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;
    if ((u16)(x + (obj->unk6C + other->unk6C)) > obj->unk6E + other->unk6E) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->unk70 + other->unk70)) > obj->unk72 + other->unk72) {
        return;
    }
    other->unk69 = (s16)x > 0 ? 3 : 2;
    obj->unk69 = 2;
    D_1F80019E = 0;
}


/* Resolve contact with the sloped floor or the lower wall. */
void func_80125AB4(Obj *obj) {
    s16 z = obj->unk44->h.i;

    if (z > 180) {
        return;
    }
    if (z == 180) {
        s16 y = obj->y.h.i;

        if (y >= -934) {
            s16 delta = obj->unk40->h.i - 3126;

            if (delta >= 0) {
                s32 slope = -132 * delta / 138;

                if ((s16)slope - 803 < y) {
                    u8 flags = obj->unk0;

                    obj->y.h.i = slope - 803;
                    obj->y.h.frac = 0;
                    obj->unk7E = 0;
                    if (flags & 2) {
                        obj->unkBE = 9;
                        obj->unkB0 = -2;
                        obj->unk69 = 1;
                        return;
                    }
                    if (D_1F8001A4) {
                        return;
                    }
                    obj->unk0 = 2;
                    obj->unk2E = 1;
                    obj->unk4 = 2;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                    func_800505B0((u8 *)obj, 1);
                }
            }
        }
    }
    if (obj->unk44->h.i < 91) {
        Fix32 *x = obj->unk40;

        if (x->h.i >= 3125 && (u16)(-575 - obj->y.h.i) < 251) {
            x->h.i = 3125;
            if (!(obj->unk0 & 2) && !D_1F8001A4) {
                obj->unk0 = 2;
                obj->unk2E = 1;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
            }
        }
    }
}


/* Record a contact and set up the linked object’s facing and trigger. */
void func_80125C84(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->unk9E = 4;
        offset = D_1F8003BC;
        /* This contact state uses the field as a signed sentinel. */
        *(s16 *)&obj->unkBA = -3;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk68 = 2;
        facing = obj->unk2E;
        D_1F8003C0 = other;
        other->unk2E = facing & 1;
    }
}


/* Record contact and set the linked object's reaction and facing. */
void func_80125D14(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80059638((u8 *)obj, (u8 *)other)) {
        Obj *linked;
        u16 offset;
        u16 facing;

        obj->unk9E = 1;
        offset = D_1F8003BC;
        obj->unkBA = 12;
        obj->unk7E = 0;
        obj->unkB8 = offset;
        linked = *(Obj **)((u8 *)other + 0x28);
        linked->unk69 = 1;
        facing = obj->unk2E;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        linked->unk2E = facing & 1;
    }
}

/* Record the contact when the target lies within the facing-side bounds. */
void func_80125DA8(Obj *obj, Obj *other) {
    if (other->unkC == 0 && other->unk3 != 2 &&
        (u16)(obj->unk44->h.i - other->unk44->h.i + 45) < 91 &&
        (u16)(other->unk6C + (*(u16 *)((u8 *)obj + 0xE8) - other->unk40->h.i)) < 19 &&
        (u16)(other->unk70 + (*(u16 *)((u8 *)obj + 0xEA) - other->y.h.i + 2)) <= other->unk72 &&
        !(obj->unk2E & 1)) {
        u16 extent;

        obj->unk9E = 2;
        extent = other->unk6C;
        obj->unkBA = 20;
        obj->unk7E = 0;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        obj->unkB8 = -extent;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80125E94);

static inline void clear_counter_on_unlinked_hit(Obj *obj, Obj *other) {
    if (other->unk94 == 0 && (s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void func_80125FA4(Obj *obj, Obj *other) {
    clear_counter_on_unlinked_hit(obj, other);
}

void func_80056804(Obj *, Obj *);

/* Select the object-pair handler by type when the second object has no child. */
void func_80125FE8(Obj *obj, Obj *other) {
    if (other->unk94 == 0) {
        u8 type = obj->unk1C;
        if (type == 2 && obj->unk2 == type) {
            func_80056804(obj, other);
        } else {
            func_80056284(obj, other);
        }
    }
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void func_80126048(Obj *obj, Obj *other) {
    clear_counter_on_unlinked_hit(obj, other);
}

/* Clear the scratch counter on a successful object-pair check. */
void func_8012608C(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801260C0);

s32 func_80056F94(u8 *, u8 *);

/* On overlap, update the linked objects and trigger the second object's state. */
void func_801262AC(void *a, void *b) {
    Obj *obj = a;
    Obj *other = b;

    if ((s16)func_80056F94(a, b)) {
        Obj *parent = obj->unk90;
        Obj *child = obj->unk94;

        obj->unk6A = 1;
        obj->unk69 = 2;
        parent->unk69 = 2;
        child->unk69 = 2;
        obj->unk0 = 2;
        parent->unk0 = 2;
        child->unk0 = 2;
        other->unk0 = 4;
        other->unk4 = 2;
        other->unk5 = 1;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80126330);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80126558);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801266C4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80126810);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80126928);

extern u8 *D_80138424[];

/* Pick a random entry based on distance from the camera. */
s32 func_80126A64(Obj *obj) {
    s32 dx;
    s16 distance;
    s32 innerBucket;
    s32 row;
    u8 *choices;

    if ((u16)(obj->unk44->h.i - *(s16 *)0x1F800172 + 45) > 90) {
        return 0xFF;
    }
    if ((u16)(obj->y.h.i - *(s16 *)0x1F80016E + 70) > 110) {
        return 0xFF;
    }
    dx = (u16)obj->unk40->h.i - *(u16 *)0x1F80016A;
    if ((u16)(dx + 128) > 256) {
        return 0xFF;
    }
    distance = dx;
    if (distance < 0) {
        distance = -dx;
    }
    innerBucket = distance >= 66;
    row = (s8)innerBucket;
    if (distance >= 82) {
        row = innerBucket + 1;
    }
    choices = D_80138424[row];
    return choices[func_80022570() & 15];
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80126B64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801271F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801274D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80127BFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801282F0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80128840);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80128EF4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801292F8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801299E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80129B64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012A160);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012A914);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012ADD8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012B60C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012B8DC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012BC30);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012BE28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012C03C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012C5D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012C75C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012CB40);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012CC5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012CD40);

extern u8 D_800771FC[];
extern void *D_8013A5B4;

/* Initialize the vertical motion, then advance it until the collision check succeeds. */
void func_8012D040(Obj *obj) {
    s16 x;
    u16 random;
    u8 kind;
    void *animation;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unk28 = D_800771FC;
        random = func_80022570();
        animation = D_8013A5B4;
        kind = obj->unkC;
        obj->unk2E = random & 1;
        *(u16 *)&obj->unkAC = 0;
        obj->unk24 = animation;
        if (kind == 0) {
            obj->unk7E = -1024;
        } else {
            obj->unk7E = 128;
        }
        x = obj->unk40->h.i;
        obj->unk82 = obj->y.h.i;
        obj->unk80 = x;
        func_800229FC(obj);
        obj->unk6 = 1;
        break;
    case 1:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)((u16)obj->y.h.i + 16 - (u16)(obj->unkC * 16)))) {
            if (obj->unk7A == 0) {
                obj->unk0 = 1;
            }
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk69 = 0;
        }
        break;
    }
}

/* Initialize the vertical motion, then advance it until the collision check succeeds. */
void func_8012D040(Obj *);
void func_8012CD40(Obj *);

/* Dispatch the update for substates 0 and 1. */
void func_8012D1D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_8012D040(obj);
        break;
    case 1:
        func_8012CD40(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012D220);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012D3D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012D3FC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012D504);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012D808);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012DC08);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012E0A4);

static inline void update_child_parts(Obj *obj, void (*update)(Obj *), void (*update_part)(Obj *)) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        update(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            update_part(part);
            part->unk6 = obj->unk6;
        }
    }
}

void func_8012E56C(Obj *);
void func_8012E6B0(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012E4F8(Obj *obj) {
    update_child_parts(obj, func_8012E56C, func_8012E6B0);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012E56C);

/* Copy the parent’s low rotation byte into the object. */
void func_8012E6B0(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012E738(Obj *);
void func_8012EBA8(Obj *);
void func_8012ED24(Obj *);

/* Update the subtype-zero object and its two distinct child parts. */
void func_8012E6C4(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_8012E738(obj);
        part = obj->unk94;
        func_8012EBA8(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_8012ED24(part);
        part->unk6 = obj->unk6;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012E738);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012EBA8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012ED24);

void func_8012EEF4(Obj *);
void func_8012F1C8(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012EE80(Obj *obj) {
    update_child_parts(obj, func_8012EEF4, func_8012F1C8);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012EEF4);

/* Copy the parent’s low rotation byte into the object. */
void func_8012F1C8(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_8012F250(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F1DC(Obj *obj) {
    update_child_parts(obj, func_8012F250, func_8012F250);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012F250);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012F400);

void func_8012F658(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_8012F5E4(Obj *obj) {
    update_child_parts(obj, func_8012F658, func_8012F658);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012F658);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012FA34);

extern void *D_8013A078;
extern u16 D_80138584[];

/* Choose the next action when the animation timer expires. */
void func_8012FAE4(Obj *obj) {
    s32 dx;
    s32 dy;

    switch (obj->unk7) {
    case 0:
        *(volatile s16 *)&obj->unk20 = 112;
        *(volatile u16 *)&obj->unkB4 = 0;
        *(u16 *)&obj->unkAC = 0;
        obj->unk24 = D_8013A078;
        func_800229FC(obj);
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk20 == 0) {
            u16 action = D_80138584[func_80022570() & 15];
            obj->unk7 = 0;
            obj->unk6 = action;
            if (obj->unk44->h.i == D_800A53DC[1]) {
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                dx = (u16)D_800A53D8[1] - (u16)obj->unk40->h.i;
                if ((u16)(dx + 128) < 256 && (u16)dy < 248) {
                    obj->unk6 = 4;
                    obj->unk7 = 0;
                }
            }
        }
        break;
    }
    func_80022A50(obj);
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012FC1C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012FD7C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8012FEF4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80130B28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80130D14);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801313EC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801314B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80131BF8);

/* Return immediately. */
void func_80131EF4(void) {
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80131EFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80132114);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801322C4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80132598);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801327B8);

/* NONMATCHING notes: The model and layer stores use different scheduling and registers (4/51 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80133408);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801334D4);

extern void *D_8013A5B8;

/* Launch the sprite and accelerate it downward until it becomes inactive. */
void func_8013364C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_8013A5B8;
        func_800229FC(obj);
        obj->unk2E = 0;
        obj->unk7C = 0x200;
        obj->unk7E = -0x400;
        obj->unk8 = GetClut(256, 496);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 0x40;
        if (obj->unk7E > 0x780) {
            obj->unk7E = 0x780;
        }
        if (!obj->unk1) {
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80133748);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80133A04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80133CC4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80133F64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80134000);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801341A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80134E50);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801350F4);

extern void *D_8013A4A4[], *D_8013A4E4;
void func_80134E50(Obj *obj);
void func_801350F4(Obj *obj);

/* Check progress, initialize the sprite and update it by subtype. */
void func_801353D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C114 != 0xFF) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unk0 = 2;
        obj->unk6C = 24;
        obj->unk6E = 48;
        obj->unk70 = 24;
        obj->unk72 = 48;
        obj->unk3C = D_1F8002D4[0];
        obj->unkD = 0;
        if (!obj->unk3) {
            obj->unk1E = 8;
            obj->unk24 = D_8013A4A4[0];
        } else {
            obj->unk1E = 11;
            obj->unk34 = obj->y.h.i;
            obj->unk24 = D_8013A4E4;
        }
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unk3) {
            func_80022A50(obj);
            func_80134E50(obj);
        } else {
            func_801350F4(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80135528);

/* Test whether the player reached the position threshold. */
inline s32 func_80135708(void) {
    return D_800A53D8[1] >= 0xD9;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80135728);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80135A94);

/* Set the object state to 3. */
inline void func_80135DD0(Obj *obj) {
    obj->unk4 = 3;
}

extern u8 D_8009C111;

/* Spawn a type-0x14 object at the position selected by progress flags. */
void func_80135DDC(Obj *obj) {
    u8 *state = (u8 *)obj + 0x1C;
    Obj *child;

    switch (D_8009C111) {
    case 0:
        child = func_80018354();
        if (child != NULL) {
            child->unk0 = 1;
            child->unk2 = 0x14;
            child->unk2E = 0;
            child->unk3 = 0;
            child->x.h.i = 2616;
            child->y.h.i = -292;
            child->z.h.i = -40;
            *(Obj **)(state + 4) = child;
        }
        break;
    case 0xFF:
        obj->unk4 = 3;
        return;
    default:
        child = func_80018354();
        if (child != NULL) {
            /* Halfword stores via byte offsets keep the flag read after setup. */
            child->unk0 = 1;
            child->unk2 = 0x14;
            *(u16 *)((u8 *)child + 0x2E) = 0;
            child->unk3 = 0;
            *(s16 *)((u8 *)child + 0x12) = 2616;
            *(s16 *)((u8 *)child + 0x16) = -292;
            *(s16 *)((u8 *)child + 0x1A) = -40;
            if (D_8009BCEC & 8) {
                if (D_8009BCEC & 16) {
                    child->unk0 = 1;
                    child->unk2 = 0x14;
                    child->unk2E = 0;
                    child->unk3 = 1;
                    child->x.h.i = 3113;
                    child->y.h.i = -739;
                    child->z.h.i = 90;
                }
            }
            *(Obj **)(state + 4) = child;
        }
        break;
    }
    obj->unk4 = 1;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80135F04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80136024);

/* Set the object state to 3. */
inline void func_801366B0(Obj *obj) {
    obj->unk4 = 3;
}

extern u8 D_8009C225, D_8009C376;

/* Spawn the selected type-0x15 target while the progress count is below six. */
inline void func_801366BC(Obj *obj) {
    Obj **target = (Obj **)&obj->unk1C;
    Obj *child;

    if (D_8009C1B2 == 255) {
        obj->unk4 = 3;
    }
    if (D_8009C225 < 6) {
        child = func_80018354();
        if (child) {
            child->unk0 = 1;
            child->unk2 = 0x15;
            if (D_8009C376 == 0) {
                child->unk2E = 1;
                child->x.h.i = 320;
                child->y.h.i = -50;
                child->z.h.i = 0;
                child->unk3 = 99;
            } else {
                child->unk2E = 0;
                child->x.h.i = 312;
                child->y.h.i = -284;
                child->z.h.i = 0;
                child->unk3 = 0;
            }
            *target = child;
        }
        obj->unk4 = 1;
    } else {
        obj->unk4 = 3;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8013679C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_80136AFC);

/* Set the object state to 3. */
inline void func_8013728C(Obj *obj) {
    obj->unk4 = 3;
}

void func_80135528(Obj *obj);
void func_80135728(Obj *obj);

/* Initialize the task and run its update once the player reaches the X threshold. */
void func_80137298(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80135528(obj);
        break;
    case 1:
        if ((s16)func_80135708()) {
            func_80135728(obj);
        }
        break;
    case 2:
        func_80135DD0(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

s16 func_80135F04(Obj *obj);
void func_80136024(Obj *obj);

/* Initialize the task, run the update when ready, or finish and release it. */
void func_8013734C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80135DDC(obj);
        break;
    case 1:
        if (func_80135F04(obj)) {
            func_80136024(obj);
        }
        break;
    case 2:
        func_801366B0(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

s16 func_8013679C(Obj *obj);
void func_80136AFC(Obj *obj);

/* Spawn the target, run the event when ready, or finish and release the task. */
void func_801373FC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801366BC(obj);
        break;
    case 1:
        if (func_8013679C(obj)) {
            func_80136AFC(obj);
        }
        break;
    case 2:
        func_8013728C(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_8013755C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00", func_801376D4);
