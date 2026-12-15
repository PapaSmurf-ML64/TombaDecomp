#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011B1CC);

void func_80102978(Obj *obj);
void func_8010300C(Obj *obj);

/* Advance the appropriate contact sequence once the heights agree. */
static inline void alignLink(Obj *obj, s16 aligned, s32 carry) {
    if (aligned) {
        if (carry) {
            func_80102978(obj);
            func_80102AC4(obj);
        } else {
            func_800EDEBC(obj, 13);
        }
    }
}

/* Approach the linked object from either side and react when both axes line up. */
static inline void approachLink(Obj *obj, s16 aligned, s32 carry) {
    if (obj->unk7C < 0) {
        obj->unk40->h.i -= 8;
        if (obj->unk40->h.i <= D_8009C650->unk40->h.i) {
            obj->unk40->h.i = D_8009C650->unk40->h.i;
            alignLink(obj, aligned, carry);
        }
    } else {
        obj->unk40->h.i += 8;
        if (obj->unk40->h.i >= D_8009C650->unk40->h.i) {
            obj->unk40->h.i = D_8009C650->unk40->h.i;
            alignLink(obj, aligned, carry);
        }
    }
}

/* Move toward the linked object and keep following it until a button press. */
void func_8011BA78(Obj *obj) {
    s16 aligned;

    switch (obj->unk6) {
    case 1:
        obj->unk20++;
        func_8010DE48(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->unk7E += 8;
        if (obj->unk7E > 0x680) {
            obj->unk7E = 0x680;
        }
        if (obj->unk7E < -0x680) {
            obj->unk7E = -0x680;
        }
        func_80022924(obj);
        aligned = 0;
        obj->y.h.i += 8;
        if (obj->y.h.i + D_8009C650->unk70 >= D_8009C650->y.h.i) {
            obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
            aligned = 1;
        }
        approachLink(obj, aligned, 0);
        if (obj->unk69 || func_800431CC(obj, (s16)(D_8009C650->y.h.i - obj->y.h.i - obj->unk70), 1)
            || obj->unk20 > 10) {
            func_8010300C(obj);
        }
        break;
    case 2:
        if (D_8009C9D8[0] & 0x80) {
            obj->unk2E = 1;
        }
        if (D_8009C9D8[0] & 0x20) {
            obj->unk2E = 0;
        }
        obj->unk40->h.i = D_8009C650->unk40->h.i;
        obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
        if (D_1F8001FC & D_1F8003C6) {
            obj->unk9C = 0;
            obj->unk69 = 0;
            obj->unkAC = 0;
            obj->unkB2 = 0;
            D_8009C650->unk5 = 1;
            obj->unk5 = 62;
            obj->unk6 = 0;
        }
        break;
    }
}

/* NONMATCHING notes: 173/182 words differ because GCC folds the copy of the opposite angle and saves fewer registers. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011BD20);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011BFF8);

/* Carry the linked object, play the release animation and spawn its replacement. */
void func_8011C914(Obj *obj) {
    s16 aligned;
    Obj *child;

    switch (obj->unk6) {
    case 1:
        obj->unk20++;
        obj->y.h.i += 8;
        aligned = 0;
        if (obj->y.h.i + D_8009C650->unk70 > D_8009C650->y.h.i) {
            obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
            aligned = 1;
        }
        approachLink(obj, aligned, 1);
        if (obj->unk20 > 10) {
            func_80102978(obj);
            func_80102AC4(obj);
        }
        break;
    case 2:
        /* Read the vertical camera offset after changing X. */
        *(s32 *)obj->unk40 += D_8009BCAC * 256;
        obj->y.w += D_8009BCAE * 256;
        func_80042F20(obj);
        if (D_8009C9D8[0] & 0x80) {
            obj->unk2E = 1;
        }
        if (D_8009C9D8[0] & 0x20) {
            obj->unk2E = 0;
        }
        D_8009C650->unk2E = obj->unk2E & 1;
        D_8009C650->unk40->h.i = obj->unk40->h.i;
        D_8009C650->y.h.i = obj->y.h.i + D_8009C650->unk70;
        if (D_1F8001FC & D_1F8003C6) {
            obj->unk69 = 0;
            obj->unkB2 = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            if (D_8009C9D8[0] & 0x40) {
                *(u16 *)(D_8009B698 + 0x2C) = 15;
            } else {
                *(u16 *)(D_8009B698 + 0x2C) = 14;
            }
            if (*(u16 *)(D_8009B698 + 0x2E) != *(u16 *)(D_8009B698 + 0x2C)) {
                func_800EEF64(obj);
                func_800229FC(obj);
                *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
            }
            obj->unk9C = 0;
            obj->unk7E = 0;
            obj->unk6 = 3;
        }
        if (obj->y.h.i < obj->unk56 + 16) {
            obj->y.h.i = obj->unk56 + 16;
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            child = func_80018248();
            if (child) {
                child->unk0 = 1;
                child->unk2 = 1;
                child->unk3 = 13;
                child->unkC = D_8009C650->unk3;
                child->unk2E = obj->unk2E & 1;
                if (D_8009C9D8[0] & 0x40) {
                    child->unk2E |= 2;
                }
                child->x.h.i = obj->x.h.i;
                child->y.h.i = obj->y.h.i;
                child->z.h.i = obj->z.h.i;
                child->unk40->h.i += obj->unk2E & 1 ? -16 : 16;
            }
            obj->unk7E = 0;
            func_80020058(34, 35);
            obj->unk7E = 0;
            func_800EDEBC(obj, 29);
            obj->unk8C = 512;
            obj->unk6 = 4;
        } else {
            func_80104028(obj);
        }
        break;
    case 4:
        D_8009C650->unk4 = 3;
        D_8009C650->unk2E = obj->unk2E & 1;
        if (D_8009C9D8[0] & 0x40) {
            D_8009C650->unk2E |= 2;
        }
        obj->unk9C = 0;
        obj->unkAC = 0;
        obj->unk5 = 62;
        obj->unk6 = 0;
        break;
    }
}

/* NONMATCHING notes: 6/121 words differ in the register for initial bounds and sprite flags. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011CD70);

s32 func_80052624(u8 *, u8 *);

/* NONMATCHING notes: 2/99 words differ in register choice for the second object's state comparison. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011CF54);

/* On a hit, start the reaction and face the second object away from the first. */
void func_8011D0E0(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        if (func_80050BBC((u8 *)obj, (u8 *)other)) {
            u16 facing;

            func_800E92D4(0x1F4, other->x.h.i, other->y.h.i, other->z.h.i);
            other->unk0 = 2;
            facing = obj->unk2E;
            other->unk4 = 2;
            other->unk5 = 2;
            other->unk6 = 0;
            other->unk2E = ~facing & 1;
        }
        D_1F80019E = 0;
    }
}

/* On contact, reset and link the other object and spawn effect 2. */
void func_8011D178(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit != -1 && hit < 3 && obj->unkAC == 1) {
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        other->unk69 = 0;
        *(Obj **)obj->padE4 = other;
        obj->unkAC = 2;
        func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

extern s16 func_80051090(void *, void *);

/* Set the event flag when the object-pair check succeeds. */
void func_8011D208(Obj *obj, Obj *other) {
    if (func_80051090(obj, other)) {
        D_8009BCA0.unk7 = 1;
    }
}


/* Run the object-pair handler. */
void func_8011D23C(Obj *obj, Obj *other) {
    func_80051A18(obj, other);
}


/* Run the hit reaction and clear the scratch counter when the object-pair check succeeds. */
void func_8011D25C(u8 *a, u8 *b) {
    if ((s16)func_80052624(a, b) >= 0) {
        func_800508E4(a, b);
        D_1F80019E = 0;
    }
}


/* Record the collision offset and mark the second object on contact. */
void func_8011D2AC(Obj *obj, Obj *other) {
    other->unk6A = 0;
    if ((s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        obj->unkB8 = offset;
        other->unk6A = 1;
        D_1F80019E = 0;
        D_1F8003C0 = other;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011D320);

void func_8011D320(Obj *, Obj *, s32, s32);

/* Process the current angle and also its perpendicular for subtypes one and two. */
void func_8011DC04(Obj *first, Obj *second) {
    /* A byte view keeps the subtype argument separate from the switch load. */
    switch (((u8 *)second)[3]) {
    case 0:
        func_8011D320(first, second, 0, second->unk30);
        return;
    case 1:
    case 2:
        func_8011D320(first, second, second->unk3, second->unk30);
        func_8011D320(first, second, 2, (second->unk30 + 0x400) & 0xFFF);
        return;
    }
    func_8011D320(first, second, 2, second->unk30);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011DCB0);

s32 func_8011DCB0(Obj *first, Obj *second, s32 mode, s32 angle);

/* Gate the subtype check on progress and retry at a quarter turn if needed. */
s32 func_8011E2B8(Obj *first, Obj *second) {
    if (!(D_8009C62B & 0x40)) {
        return 0;
    }
    switch (second->unk3) {
    case 0:
        return func_8011DCB0(first, second, 0, second->unk30);
    case 1:
    case 2:
        if (func_8011DCB0(first, second, 1, second->unk30)) {
            return 1;
        }
        return func_8011DCB0(first, second, 2, (second->unk30 + 0x400) & 0xFFF);
    default:
        return func_8011DCB0(first, second, 2, second->unk30);
    }
}

/* NONMATCHING notes: 4/303 words differ in the registers used for absolute horizontal and vertical distance. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011E37C);

s32 func_8011E37C(Obj *first, Obj *second, s32 mode, s32 angle);

/* Try the quarter-turn check only when the first check returns zero. */
void func_8011E838(Obj *first, Obj *second) {
    switch (second->unk3) {
    case 0:
        func_8011E37C(first, second, 0, second->unk30);
        break;
    case 1:
    case 2:
        if (!func_8011E37C(first, second, second->unk3, second->unk30)) {
            func_8011E37C(first, second, 2, (second->unk30 + 0x400) & 0xFFF);
        }
        break;
    default:
        func_8011E37C(first, second, 2, second->unk30);
        break;
    }
}

s32 func_80052558(u8 *, u8 *);

/* Run the hit reaction when the object-pair check succeeds. */
void func_8011E8D4(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

/* Choose the next substate and reset the secondary substate for state 10. */
void func_8011E91C(Obj *obj) {
    u8 state = obj->unk5;
    u8 next;

    if (state == 4 || state == 0x41) {
        next = 0x41;
    } else if (state == 10) {
        obj->unk5 = 4;
        obj->unk6 = 3;
        return;
    } else {
        next = 0x3F;
    }
    obj->unk5 = next;
}
