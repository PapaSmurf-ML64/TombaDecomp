#include "common.h"

/* Spawn a type 0x31 object at a random offset from the parent. */
static inline void spawnOffsetObject(Obj *parent) {
    Obj *obj;
    u16 random;
    s32 angle;
    s32 radius;

    obj = func_800183E4();
    if (obj != NULL) {
        obj->unk0 = 1;
        obj->unk2 = 0x31;
        obj->unk3 = 1;
        obj->unkC = 0;
        random = func_80022570();
        obj->unk40->w = parent->unk40->w;
        obj->y.w = parent->y.w;
        obj->unk44->w = parent->unk44->w;
        radius = ((random & 1) << 11) + 0x800;
        angle = random & 0xF0;
        obj->unk40->w += (D_8007DB88[angle] * radius) >> 4;
        obj->y.w += (D_8007D988[angle] * radius) >> 4;
    }
}

/* Try spawning on alternate ticks and report 90 attempts. */
s32 func_80118AA0(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        spawnOffsetObject(parent);
        return ++parent->unk20 >= 90;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80118BC4);

/* Try spawning on alternate ticks and report 120 attempts. */
s32 func_80118E20(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        spawnOffsetObject(parent);
        return ++parent->unk20 >= 120;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80118F44);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011923C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80119510);

extern void (*D_8013B784[])(Obj *);
extern void (*D_8013B798[])(Obj *);

/* Update the primary object and its linked part, then draw the part if needed. */
void func_80119878(Obj *obj) {
    if (obj->unk3 == 0) {
        D_8013B784[obj->unk5](obj);
        D_8013B798[obj->unk5](obj->unk94);
        obj->unk94->unk6 = obj->unk6;
        if (obj->unk94->unk1 == 0) {
            obj->unk94->unk1 = 1;
            func_80018C8C(obj->unk94);
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011992C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80119A7C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80119BAC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011A24C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011A4B4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011A7E8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011A974);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011AA9C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011ACA8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011AE2C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011AFBC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011B0D4);

extern u16 D_8013B7BC, D_8013B7BE, D_8013B7C0, D_8013B7C2;


/* Initialize collision bounds and update the sprite while its progress flags permit. */
void func_8011B4A8(u8 *obj) {
    u8 state = obj[4];
    s16 left;
    s16 top;
    u16 height;

    switch (state) {
    case 0:
        left = -D_8013B7BC;
        *(s16 *)(obj + 0x6C) = left;
        *(s16 *)(obj + 0x6E) = left + D_8013B7BE;
        top = -D_8013B7C0;
        *(s16 *)(obj + 0x70) = top;
        height = D_8013B7C2;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        *(s16 *)(obj + 0x72) = top + height;
        if (D_8009C1B0 != 0) {
            goto close;
        }
        obj[4] = 1;
        break;
    case 1:
        if (D_8009C3E9 >= 4) {
        close:
            obj[4] = 3;
        } else {
            func_80022C08((Obj *)obj, 0x92);
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

/* Set subtype bounds, update the object, or release it. */
void func_8011B5C4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 subtype = obj->unk3;

        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        if (subtype == 0) {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 68;
            obj->unk72 = 96;
        } else {
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 0;
            obj->unk72 = 80;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011B6A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011B8C4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011C218);

extern s16 D_800A37F2[][17];

/* Negate the selected table angle and wrap it to 12 bits. */
s32 func_8011C5B4(s32 index) {
    return -D_800A37F2[index][0] & 0xFFF;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011C5DC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011C820);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011CA8C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011CDD8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011CEAC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011D0E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011D424);

void func_8011D874(Obj *obj, s16 offset);

/* Clear the per-entry flags, then update the object with its camera offset. */
void func_8011D75C(Obj *obj) {
    u8 *flags;
    s16 count;

    switch (obj->unk4) {
    case 0:
        flags = &obj->unkA5;
        count = (*(u16 **)((u8 *)obj + 0xA0))[2];
        do {
            *flags++ = 0;
        } while (--count);
        obj->unk68 = 0;
        obj->unk6B = 0;
        obj->unk6A = 0;
        obj->unk82 = 0;
        obj->unk34 = 0;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        if (D_1F8000EE < 1200) {
            obj->unk1 = 1;
            func_80018C8C(obj);
        }
        func_8011D874(obj, (s16)(D_1F80016A - obj->x.h.i) >> 4);
        obj->unk68 = 0;
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
