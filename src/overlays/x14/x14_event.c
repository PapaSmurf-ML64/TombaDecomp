#include "common.h"

s32 func_80052624(u8 *, u8 *);
s32 func_800508E4(u8 *, u8 *);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_801189F4);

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
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_80118D9C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_80118EA8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_801197E8);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011994C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_80119D30);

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

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011A38C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011A4B4);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011A7C0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011AB74);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011B350);

s32 func_80050FE0(u8 *, u8 *);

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

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011BCE0);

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

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011BF60);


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
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011C47C);

s32 func_800526E4(u8 *, u8 *);

/* Reset the second object on contact and spawn an effect for type 10. */
void func_8011C620(Obj *obj, Obj *other) {
    if ((s16)func_800526E4((u8 *)obj, (u8 *)other) != -1) {
        func_800508E4((u8 *)obj, (u8 *)other);
        if (obj->unk2 == 10) {
            func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
        other->unk0 = 2;
        other->unk4 = 1;
        other->unk5 = 0;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}

s16 func_80051284(void *, void *);

/* Select the contact response from the objects' relative horizontal positions. */
void func_8011C6B4(Obj *obj, Obj *other) {
    s16 hit = func_80051284(obj, other);

    if (hit && hit == 1) {
        if (obj->unk40->h.i > other->unk40->h.i) {
            obj->unkBE = 8;
            obj->unkB0 = 2;
        } else {
            obj->unkBE = 9;
            obj->unkB0 = -2;
        }
    }
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011C73C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011C840);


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

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011CAF4);

/* Load the selected animation and its four bounding values. */
void func_8011CBD0(Obj *obj, s16 index) {
    u8 *bounds = (u8 *)obj->unk90 + index * 4;

    obj->unk6C = *bounds++;
    obj->unk6E = *bounds++;
    obj->unk70 = *bounds++;
    obj->unk72 = *bounds;
    *(s16 *)&obj->unkAC = index;
    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[index];
    func_800229FC(obj);
}


/* Check whether the point is inside the camera bounds. */
s32 func_8011CC3C(s16 *point) {
    s32 visible = (u16)(point[0] - D_1F8000EE + 0xA0) < 0x141;

    if (visible) {
        return (u16)(point[1] - D_1F8000F2 + 0x6E) < 0xDD;
    }
    return 0;
}

extern s32 D_8012503C[];

/* Pick the animation and bounds from bits 1 to 3 of unkB8. */
void func_8011CC8C(Obj *obj) {
    s16 index = D_8012503C[(obj->unkB8 >> 1) & 7];
    u8 *bounds = (u8 *)obj->unk90 + index * 4;

    obj->unk6C = *bounds++;
    obj->unk6E = *bounds++;
    obj->unk70 = *bounds++;
    obj->unk72 = *bounds;
    *(s16 *)&obj->unkAC = index;
    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[index];
    func_800229FC(obj);
}

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011CD14);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011CE54);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011CFA0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011D534);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011D894);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011DAB0);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011DE4C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011E194);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011E55C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_event", func_8011E824);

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
