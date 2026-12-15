#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011B1CC);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011BA78);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011BD20);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011BFF8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011C914);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011CD70);

s32 func_80052624(u8 *, u8 *);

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

/* NONMATCHING notes: 33/43 words differ. GCC folds the first case into the subtype dispatch and reloads the arguments differently. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011B1CC", func_8011DC04);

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
