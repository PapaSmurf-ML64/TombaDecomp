#include "common.h"
#include "agentS_obj.h"

s32 func_80052558(u8 *, u8 *);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011D098);

/* Run animation 0x42 for two timed phases, then restore the initial rotation. */
void func_8011D4F4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB2 = 0;
        obj->unkA2 = 1;
        func_800EDEBC(obj, 0x42);
        func_8001FFE8(0x20);
        obj->unkAB = 1;
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 2:
        func_800EDD9C(obj);
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unkB2 = 0;
            obj->unkAC = 0;
            obj->unkAB = 0;
            obj->unk8C = D_80114638[obj->unkB0];
            obj->unk4 = 1;
            obj->unk5 = 0x20;
            obj->unk6 = 0;
        }
        break;
    }
}

s32 func_80042F20(Obj *obj);
void func_800ED788(Obj *obj);

/* Run the reaction for a successful check and for a positive timer. */
void func_8011D620(Obj *obj) {
    if (func_80042F20(obj) != 0) {
        obj->unk9C = 2;
        obj->unkAC = 1;
        func_800ED788(obj);
        obj->unk5 = 2;
        obj->unk6 = 3;
    }
    if (obj->unk7E > 0) {
        obj->unk9C = 2;
        obj->unkAC = 1;
        func_800ED788(obj);
        obj->unk5 = 2;
        obj->unk6 = 3;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011D6A8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011DA00);

extern void func_800FB38C(Obj *);

/* Start the action, advance after a countdown, and rotate according to facing. */
void func_8011DE38(Obj *obj) {
    s32 angle;

    switch (obj->unk6) {
    case 0:
        func_800EDEBC(obj, 0x37);
        obj->unk20 = 8;
        func_800FB38C(obj);
        break;
    case 2:
        if (--obj->unk20 <= 0) {
            func_800EDEBC(obj, 0x10);
            obj->unk6++;
        }
        break;
    case 3:
        angle = obj->unk8C;
        {
            s32 next;

            if (!(obj->unk2E & 1)) {
                next = angle - 16;
            } else {
                next = angle + 16;
            }
            angle = next;
        }
        obj->unk8C = angle & 255;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011DF10);


/* Run the object-pair handler. */
void func_8011E660(Obj *obj, Obj *other) {
    func_80051A18(obj, other);
}

static inline void run_hit_and_copy_facing(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        func_800508E4((u8 *)obj, (u8 *)other);
        facing = obj->unk2E;
        D_1F80019E = 0;
        other->unk2E = facing & 1;
    }
}

/* Run the hit reaction, clear the scratch counter, and copy the facing flag. */
void func_8011E680(Obj *obj, Obj *other) {
    run_hit_and_copy_facing(obj, other);
}


/* Record the collision offset and the second object on contact. */
void func_8011E6DC(Obj *obj, Obj *other) {
    other->unk6A = 0;
    if ((s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        obj->unkB8 = offset;
    }
}

/* Run the object-pair handler. */
void func_8011E748(Obj *obj, Obj *other) {
    func_80051284(obj, other);
}

/* Run the hit reaction, clear the scratch counter, and copy the facing flag. */
void func_8011E768(Obj *obj, Obj *other) {
    run_hit_and_copy_facing(obj, other);
}


/* Record the contact offset and mark the linked object. */
void func_8011E7C4(Obj *obj, Obj *other) {
    if ((s16)func_80059638((u8 *)obj, (u8 *)other)) {
        Obj *linked;
        s16 height;
        u16 facing;

        obj->unk9E = 1;
        obj->unkB8 = D_1F8003BC;
        height = other->unk70;
        obj->unk7E = 0;
        obj->unkBA = -(height >> 1);
        linked = *(Obj **)((u8 *)other + 0x28);
        linked->unk69 = 1;
        facing = obj->unk2E;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        linked->unk2E = facing & 1;
    }
}


/* Start the contact reaction when the objects overlap and contact is enabled. */
void func_8011E858(Obj *obj, Obj *other) {
    s32 dx;
    s32 dy;
    s32 left;
    s32 top;
    s32 x;
    s32 otherX;

    if (obj->unk0 & 2) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    dx = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;
    left = (u16)other->unk6C + (u16)obj->unk6C;
    if ((u16)(dx + left) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    top = (u16)other->unk70 + (u16)obj->unk70;
    if ((u16)(dy + top) > obj->unk72 + other->unk72) {
        return;
    }
    if (*(u8 *)0x1F8001A4 == 0) {
        obj->unk0 = 2;
        otherX = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unkD1 = 1;
        obj->unk2E = x < otherX;
        func_800505B0((u8 *)obj, 2);
        *(s16 *)0x1F80019E = 0;
    }
}

/* NONMATCHING: 2/110 words differ in the state 2 comparison registers. */
INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011E984);

/* Select the hit state and facing for the second object on contact. */
void func_8011EB3C(Obj *obj, Obj *other) {
    s32 result;
    u16 facing;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        other->unk7A = obj->unk2E & 1;
        result = func_80050BBC((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 1) {
                if (other->unk3 == 0) {
                    other->unk0 = 2;
                } else {
                    other->unk0 = 3;
                }
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
            } else {
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
                other->unk2E = 1 - (facing & 1);
            }
        }
        D_1F80019E = 0;
    }
}

/* NONMATCHING: 2/104 words differ in the state 2 comparison registers. */
INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011EC1C);

extern u8 D_8009C12B;

/* Activate the second object on overlap and choose its next state from the progress flag. */
void func_8011EDBC(u8 *a, u8 *b) {
    if ((s16)func_80052624(a, b) != -1) {
        if (D_8009C12B != 0) {
            b[4] = 3;
        } else {
            b[6] = 2;
        }
        b[0] = 2;
    }
}

/* Mark the second object and spawn an effect when their collision boxes overlap. */
void func_8011EE24(Obj *obj, Obj *other) {
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    if ((u16)((obj->unk40->h.i - other->unk40->h.i) + (other->unk6C + obj->unk6C)) > other->unk6E + obj->unk6E) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->unk70 + other->unk70)) > obj->unk72 + other->unk72) {
        return;
    }
    other->unk0 = 2;
    other->unk6A = 1;
    func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

/* Select the contact code from the other object's subtype within reach. */
void func_8011EF08(Obj *obj, Obj *other) {
    u16 delta = obj->z.h.i - other->unk44->h.i + 60;

    if (delta > 120) {
        return;
    }
    delta = obj->x.h.i - other->unk40->h.i;
    if (delta > 90) {
        return;
    }
    if ((u16)(obj->y.h.i - other->y.h.i + 64) > 128) {
        return;
    }
    switch (other->unk3) {
    case 0:
        obj->padA8[0] = 1;
        break;
    case 4:
        obj->padA8[0] = 7;
        break;
    case 8:
        obj->padA8[0] = 11;
        break;
    case 10:
        obj->padA8[0] = 2;
        break;
    }
}

/* Start the hit reaction when neither the object nor scratch state blocks it. */
void func_8011EFD4(Obj *obj, Obj *other) {
    if (!(obj->unk0 & 2) && !D_1F8001A4 && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
        s32 other_x;
        s32 x;

        obj->unk0 = 2;
        other_x = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk2E = x < other_x;
        func_800505B0((u8 *)obj, 1);
    }
}

/* Set the timed reaction and its motion after a qualifying contact. */
void func_8011F070(Obj *obj, Obj *other) {
    other->unk69 = 0;
    if (obj->unk0 != 2 && obj->unk9E == 0 &&
        (s16)func_80051488(obj, other) == 3 && D_1F8001A4 == 0) {
        s16 velocity;

        func_80028A74(0, 0, 255, 4);
        other->unk69 = 1;
        obj->unk5 = 0x33;
        obj->unk4 = 1;
        obj->unk6 = 1;
        obj->unk20 = 20;
        if (other->unk3 == 0) {
            obj->unk7C = 0x200;
            velocity = -0x600;
        } else {
            obj->unk7C = 0x180;
            velocity = -0x980;
        }
        obj->unk7E = velocity;
        D_1F80019E = 0;
    }
}

extern void func_80051804(Obj *obj, Obj *other);

/* Run the object-pair handler when the second object has no child. */
void func_8011F158(Obj *obj, Obj *other) {
    if (other->unk94 == NULL) {
        func_80051804(obj, other);
    }
}

/* Record a contact and set up the linked object's facing and trigger. */
void func_8011F188(Obj *obj, Obj *other) {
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

/* Run the hit reaction and set the second object's facing on contact. */
void func_8011F218(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80052624((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;

        func_800508E4((u8 *)obj, (u8 *)other);
        if (obj->unk2 != 1) {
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

/* Choose the hit reaction by variant and reverse facing on a launch. */
void func_8011F2B4(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) == -1) {
        return;
    }
    other->unk7A = obj->unk2E & 1;
    if (other->unkB4) {
        if (other->unkB6) {
            hit = func_80050BBC((u8 *)obj, (u8 *)other);
            if (hit) {
                if (hit == 2) {
                    other->unk68 = 5;
                } else if (obj->unk2 == 0 || obj->unk2 == 5) {
                    if (obj->unk98 == 1) {
                        other->unk68 = 1;
                    } else {
                        other->unk68 = 2;
                    }
                } else {
                    other->unk68 = 2;
                }
                other->unk0 = 3;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
            }
        } else {
            hit = func_80050BBC((u8 *)obj, (u8 *)other);
            if (hit) {
                if (hit == 1) {
                    other->unk0 = 3;
                    other->unk4 = 2;
                    other->unk5 = 0;
                    other->unk6 = 0;
                } else {
                    u16 facing;

                    func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                    other->unk0 = 2;
                    facing = obj->unk2E;
                    other->unk4 = 2;
                    other->unk5 = 2;
                    other->unk6 = 0;
                    other->unk2E = 1 - (facing & 1);
                }
            }
        }
    } else if (func_80050D80((u8 *)obj, (u8 *)other) && !other->unk98 && other->unk0 != 5) {
        if (other->unk3 == 3) {
            u16 facing;

            func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
            other->unk0 = 2;
            facing = obj->unk2E;
            other->unk4 = 2;
            other->unk5 = 2;
            other->unk6 = 0;
            other->unk2E = 1 - (facing & 1);
        } else {
            other->unk0 = 3;
            other->unk68 = 0;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
    }
    D_1F80019E = 0;
}

/* NONMATCHING: 2/105 words differ in the state 2 comparison registers. */
INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011F490);

/* Run the hit reaction when the object-pair check succeeds. */
void func_8011F634(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

void func_80056804(Obj *, Obj *);

/* Select the object-pair handler by type when the second object has no child. */
void func_8011F67C(Obj *obj, Obj *other) {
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
void func_8011F6DC(Obj *obj, Obj *other) {
    if (other->unk94 == 0 && (s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void func_8011F720(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void func_8011F754(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

extern u8 D_80134E80[][4];

/* Read the current animation frame bounds and reset its duration. */
static inline void loadFrameBounds(Obj *obj) {
    u8 *box = D_80134E80[((Frame8 *)obj->unk24)->unk2];

    obj->unk6C = *box++;
    obj->unk6E = *box++;
    obj->unk70 = *box++;
    obj->unk72 = *box;
    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
}

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 func_8011F788(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            loadFrameBounds(obj);
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            loadFrameBounds(obj);
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            loadFrameBounds(obj);
            return 1;
        }
    }
    return 0;
}

static inline void applyFrameOffset(Obj *obj) {
    /* Keep the signed step in a1 and the unsigned magnitude in a2. */
    register s16 dx __asm__("a1");
    s16 dy;
    s32 amount;
    u16 offset;

    loadFrameBounds(obj);
    offset = ((Frame8 *)obj->unk24)->unk4;
    amount = offset & 255;
    dx = amount;
    dy = offset >> 8;
    if (obj->unk2E & 1) {
        dx = -amount;
    }
    obj->unk40->h.i += dx;
    obj->y.h.i += dy;
}

/* Step the frame and apply its offset, mirroring the horizontal component. */
s32 func_8011F8F4(Obj *obj) {
    Frame8 *frame;
    u16 flags;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        flags = frame->unk6;
        switch (flags & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            applyFrameOffset(obj);
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            applyFrameOffset(obj);
            break;
        case 0x8000:
        case 0xC000:
            obj->unk2C = flags & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Limit ground tilt to eight units and save the contact index. */
s32 func_8011FA40(Obj *obj) {
    struct { u8 pad[0xAE]; u16 contact; } *state = (void *)obj;
    s16 angle;
    s32 surface;

    if (obj->unk69 == 1) {
        obj->unk8C = 0;
        obj->unkB2 = 0;
        obj->unk69 = 0;
        *(s16 *)obj->padAE = -1;
        obj->unk9C = 0;
        return 1;
    }
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk69 = 0;
        angle = D_1F80027E;
        if (angle < 0) {
            angle = -angle;
        }
        if (angle > 8) {
            angle = 8;
        }
        if (D_1F80027E < 0) {
            angle = -angle;
        }
        obj->unk8C = -angle & 255;
        obj->unkB2 = angle;
        obj->unkB6 = (u8)((u16)-angle << 2);
        state->contact = D_1F800284;
        obj->unk9C = 0;
        surface = (D_1F800282 >> 5) & 15;
        if (surface >= 14) {
            obj->unk98 = 0;
        }
        return 1;
    }
    return 0;
}

/* Check the facing flag and probe at the rotated 16-unit offset. */
s32 func_8011FB5C(Obj *obj) {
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

extern u8 *D_80134FA0[];

/* Pick a random entry based on distance from the camera. */
s32 func_8011FC48(Obj *obj) {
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
    choices = D_80134FA0[row];
    return choices[func_80022570() & 15];
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8011FD48);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_801203F8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_801206E8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80120DD8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80121320);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_801219F0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80121F94);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80122104);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_801226DC);

extern u8 D_80134FAC[];
extern Frame8 *D_80137AAC[];
s32 func_8011FA40(Obj *);

/* Load the animation bounds and apply vertical motion until ground contact. */
void func_80122E70(Obj *obj) {
    u8 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        anim = D_80134FAC[obj->unkC];
        *(s16 *)&obj->unkAC = anim;
        obj->unk24 = D_80137AAC[anim];
        loadFrameBounds(obj);
        break;
    case 1:
        func_8011F788(obj);
        func_800226B0(obj);
        if (func_8011FA40(obj)) {
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_8011F788(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80122FB0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_801231F8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80123510);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80123708);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80123EC8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8012434C);


/* Set the sprite's bounds and texture before updating its animation. */
void func_80124514(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        /* Keep the setup stores before the texture load. */
        volatile Obj *sprite = obj;

        sprite->unkD = 0;
        sprite->unk1E = 8;
        sprite->unk6C = 8;
        sprite->unk6E = 16;
        sprite->unk70 = 8;
        sprite->unk72 = 16;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_801245BC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80124700);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_8012487C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80124A44);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80124B84);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8011D098", func_80124CFC);
