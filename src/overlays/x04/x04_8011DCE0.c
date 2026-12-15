#include "common.h"
#include "agentS_obj.h"


INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011DCE0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011DF28);

/* Select a contact reaction for an overlapping subtype. */
void func_8011E170(Obj *obj, Obj *other) {
    s32 delta;
    s32 reaction;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i) >= 65) {
        return;
    }
    delta = (u16)obj->y.h.i - (u16)other->y.h.i;
    if ((u16)((u16)obj->unk70 + (delta + 32)) > obj->unk72 + 64) {
        return;
    }
    switch (other->unk3) {
    case 0:
        reaction = 1;
        break;
    case 4:
        reaction = 5;
        break;
    case 8:
        reaction = 6;
        break;
    case 10:
        reaction = 2;
        break;
    default:
        return;
    }
    obj->padA8[0] = reaction;
}

/* Set the contact reaction according to the object mode and hit result. */
void func_8011E254(Obj *obj, Obj *other) {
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

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011E3E4);

/* Keep the first object's leading edge from passing the second object's near edge. */
void func_8011E67C(Obj *obj, Obj *other) {
    s16 extent = obj->unk6C;
    Fix32 *x = obj->unk40;
    Fix32 *otherX = other->unk40;
    s16 otherExtent = other->unk6C;
    s16 position = otherX->h.i;

    if (x->h.i + extent > position - otherExtent) {
        x->h.i = position - otherExtent - extent;
    }
}

s32 func_800509F4(Obj *, Obj *);

/* Select the sound and effect for a successful contact. */
void func_8011E6CC(Obj *obj, Obj *other) {
    if ((s16)func_80052558((u8 *)obj, (u8 *)other) >= 0) {
        s32 hit = func_800509F4(obj, other);

        if (hit != 0) {
            if (hit == 7 && obj->unk3 == 0) {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                func_8001FFE8(7);
                func_800224FC(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            } else {
                func_8001FFE8(5);
                func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
        D_1F80019E = 0;
    }
}


/* Apply the second object's velocity when the contact check succeeds. */
void func_8011E78C(Obj *obj, Obj *other) {
    if (obj->unk9E == 0) {
        other->unk69 = 0;
        if (func_80051284(obj, other) == 1) {
            Fix32 *x = obj->unk40;
            s32 dx = other->unk80 * 0x100;

            D_1F80019E = 0;
            x->w += dx;
            obj->y.w += other->unk82 * 0x100;
        }
    }
}

s32 func_80052558(u8 *, u8 *);
s32 func_800508E4(u8 *, u8 *);

/* Run the hit reaction and clear the scratch counter when the object-pair check succeeds. */
void func_8011E818(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
        D_1F80019E = 0;
    }
}

/* Run the object-pair handler after clearing the second object flag. */
void func_8011E868(Obj *obj, Obj *other) {
    other->unk69 = 0;
    func_80051284(obj, other);
}


/* Record a contact with the target's facing-side boundary. */
void func_8011E888(Obj *obj, Obj *other) {
    u16 extent = other->unk70;
    u16 distance;
    s32 delta;

    if ((u16)(extent + (*(u16 *)((u8 *)obj + 0xEA) - (u16)other->y.h.i)) > (s16)extent) {
        return;
    }
    delta = *(u16 *)((u8 *)obj + 0xE8) - (u16)other->unk40->h.i;
    distance = delta;
    if ((s16)delta > 0) {
        if (!(obj->unk2E & 1)) {
            return;
        }
    } else {
        if (obj->unk2E & 1) {
            return;
        }
        distance = -delta;
    }
    if ((u16)(other->unk6C - distance) < 17) {
        obj->unk9E = 9;
        if (obj->unk2E & 1) {
            obj->unkB8 = other->unk6C;
        } else {
            obj->unkB8 = -other->unk6C;
        }
        obj->unkBA = 10;
        obj->unk7E = 0;
        D_1F80019E = 0;
        D_1F8003C0 = other;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011E978);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011EAF4);

/* Run the hit reaction on overlap when the second object has variant zero. */
void func_8011EC28(u8 *a, u8 *b) {
    if (b[0xC] == 0 && (s16)func_80052558(a, b) != -1) {
        func_800508E4(a, b);
        D_1F80019E = 0;
    }
}

/* Start the marked reaction on a successful object-pair check. */
void func_8011EC90(Obj *obj, Obj *other) {
    if (other->unkC == 0) {
        s32 hit = (s16)func_80051090(obj, other);

        if (hit != 0) {
            s32 state = obj->unkAC;

            if (state == 1 && hit == state) {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk5 = 1;
                other->unk6 = 0;
                other->unk69 = 0;
                *(Obj **)((u8 *)obj + 0xE4) = other;
                obj->unkAC = 2;
            }
            D_1F80019E = 0;
        }
    }
}

s32 func_80056284(Obj *, Obj *);

/* Move the first object by the second object's velocity on a successful collision check. */
void func_8011ED24(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        Fix32 *x = obj->unk40;
        s32 delta = other->unk80 * 256;
        D_1F80019E = 0;
        x->w += delta;
        obj->y.w += other->unk82 * 256;
    }
}

extern s32 func_800566E4(u8 *obj, u8 *other);

/* Clear the scratch counter on a successful object-pair check. */
void func_8011ED98(u8 *obj, u8 *other) {
    if ((s16)func_800566E4(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011EDCC);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011EF38);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011F084);

/* Check the facing flag and probe at the rotated 16-unit offset. */
s32 func_8011F1A0(Obj *obj) {
    typedef struct { u16 unk0, angle; s16 offset; } Probe;
    Probe *work = (Probe *)&obj->unkB4;
    s16 dx, dy;

    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->unk2E) {
        work->offset = -16;
    } else {
        work->offset = 16;
    }
    if (work->angle) {
        dy = (work->offset * D_8007D788[(u8)work->angle]) >> 12;
        dx = (work->offset * D_8007DB88[(u8)work->angle]) >> 12;
    } else {
        dy = 0;
        dx = work->offset;
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + dx, obj->y.h.i + dy, (s16)obj->unk2E) != 0;
}

extern u8 *D_80130384[];

/* Pick a random entry based on distance from the camera. */
s32 func_8011F28C(Obj *obj) {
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
    choices = D_80130384[row];
    return choices[func_80022570() & 15];
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011F38C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011FA3C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8011FD2C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8012041C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80120964);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80120FF4);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_801215BC);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_8012172C);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80121D04);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80122480);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_801225C0);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80122808);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80122A00);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80122E44);

void func_80123394(Obj *);
void func_801234D8(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_80123320(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_80123394(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_801234D8(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80123394);

/* Copy the parent’s low rotation byte into the object. */
void func_801234D8(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80123560(Obj *);
void func_80123A88(Obj *);
void func_80123C04(Obj *);

/* Update the object and propagate its substate to the two distinct child parts. */
void func_801234EC(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_80123560(obj);
        part = obj->unk94;
        func_80123A88(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_80123C04(part);
        part->unk6 = obj->unk6;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80123560);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80123A88);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80123C04);

void func_80123DFC(Obj *);
void func_801240B0(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_80123D88(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_80123DFC(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_801240B0(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80123DFC);

/* Copy the parent’s low rotation byte into the object. */
void func_801240B0(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80124138(Obj *);

/* Run the same update on the object and both child parts. */
void func_801240C4(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_80124138(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80124138(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_8011DCE0", func_80124138);

extern void *D_8013A44C;

typedef struct X04Position {
    Fix32 x, y, z;
} X04Position;

/* Animate the object, spawn a child at its position, and release it. */
void func_801244F8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        u8 next;

        obj->unk6C = 20;
        obj->unk6E = 40;
        obj->unk70 = 24;
        /* Keep the bounds initialization ahead of the model and state loads. */
        *(volatile s16 *)&obj->unk72 = 48;
        model = *(u32 *)0x1F8002D4;
        next = obj->unk4;
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unkF = 0;
        obj->unk3C = model;
        obj->unk4 = next + 1;
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        func_80022E44(obj);
        if (!obj->unk1) {
            break;
        }
        switch (obj->unk5) {
        case 0:
            obj->unk24 = D_8013A44C;
            func_800229FC(obj);
            obj->unk5++;
            break;
        case 1:
            break;
        case 2: {
            Obj *child = func_80018248();

            if (child != NULL) {
                child->unk0 = 1;
                child->unk2 = 2;
                child->unk2E = (obj->unk2E & 1) | 2;
                *(X04Position *)&child->x = *(X04Position *)&obj->x;
                child->unk3 = obj->unk3;
                child->unkC = obj->unkC;
                child->unk6B = obj->unk6B;
                child->unk1D = obj->unk1D;
            }
            obj->unk4 = 3;
            break;
        }
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern void *D_801338E8, *D_801338C0, *D_801338EC;
extern u16 D_801303D0[];

/* Select a random action when the timer expires, overriding it near the player. */
static inline void choose_action(Obj *obj) {
    s32 dx;
    s32 dy;

    if (--obj->unk20 == 0) {
        u16 action = D_801303D0[func_80022570() & 15];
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
}

/* Start animation 10 and select the next action after 112 updates. */
void func_801246D0(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        /* Keep the timer and animation stores ahead of the table load. */
        *(volatile s16 *)&obj->unk20 = 112;
        *(volatile u16 *)&obj->unkB4 = 0;
        *(u16 *)&obj->unkAC = 10;
        obj->unk24 = D_801338E8;
        func_800229FC(obj);
        obj->unk7++;
        /* Fall through. */
    case 1:
        choose_action(obj);
        break;
    }
}

/* Restart the animation every 46 updates until the action timer expires. */
void func_80124804(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 138;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk22 == 0) {
            *(u16 *)&obj->unkAC = 0;
            obj->unk24 = D_801338C0;
            func_800229FC(obj);
            obj->unk22 = 46;
        }
        choose_action(obj);
        break;
    }
}

/* Restart animation 11 every 46 updates, playing its cue when enabled. */
void func_80124958(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        obj->unk20 = 116;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (--obj->unk22 == 0) {
            *(u16 *)&obj->unkAC = 11;
            obj->unk24 = D_801338EC;
            func_800229FC(obj);
            if (*(u16 *)((u8 *)obj + 0xCA)) {
                func_8001FFE8(19);
            }
            obj->unk22 = 46;
        }
        choose_action(obj);
        break;
    }
}
