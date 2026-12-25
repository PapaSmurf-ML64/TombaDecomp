#include "common.h"
#include "agentS_obj.h"


extern s16 D_1F80017E;

/* Use the depth range from -180 through 450. */
s32 func_8011DCE0(Obj *obj) {
    s32 scale;
    s32 pad;

    if (!obj->unk0) {
        return 0;
    }
    obj->unk1 = 0;
    /* Read the axis as signed and reuse the depth temporary for the scale. */
    if (*(s16 *)&D_1F8001C8) {
        scale = D_1F80017E - obj->unk44->h.i;
    } else {
        scale = obj->unk44->h.i - D_1F80017E;
    }
    scale += 180;
    if ((u32)scale > 630) {
        return 0;
    }
    if (*(s16 *)&D_1F8001C8) {
        scale = D_1F80017E * 256 / obj->unk44->h.i;
    } else {
        scale = obj->unk44->h.i * 256 / D_1F80017E;
    }
    pad = ((scale * 320 >> 8) - 320) / 2;
    if ((u16)(obj->unk40->h.i - D_1F800176 + 64 + pad) > pad * 2 + 448) {
        return 0;
    }
    pad = ((scale * 240 >> 8) - 240) / 2;
    if ((u16)(D_1F800186 - obj->y.h.i + 64 + pad) > pad * 2 + 368) {
        return 0;
    }
    obj->unk1++;
    switch (obj->unk1C & 0x7F) {
    case 1:
        func_80018BC8(obj);
        break;
    case 2:
        func_80018C04(obj);
        break;
    case 3:
        func_80018C40(obj);
        break;
    case 4:
        func_80018C8C(obj);
        break;
    case 5:
        func_80018D04(obj);
        break;
    case 7:
        func_80018D40(obj);
        break;
    case 8:
        func_80018CC8(obj);
        break;
    }
    return 1;
}

/* Use the depth range from -90 through 540. */
s32 func_8011DF28(Obj *obj) {
    s32 scale;
    s32 pad;

    if (!obj->unk0) {
        return 0;
    }
    obj->unk1 = 0;
    /* Read the axis as signed and reuse the depth temporary for the scale. */
    if (*(s16 *)&D_1F8001C8) {
        scale = D_1F80017E - obj->unk44->h.i;
    } else {
        scale = obj->unk44->h.i - D_1F80017E;
    }
    scale += 90;
    if ((u32)scale > 630) {
        return 0;
    }
    if (*(s16 *)&D_1F8001C8) {
        scale = D_1F80017E * 256 / obj->unk44->h.i;
    } else {
        scale = obj->unk44->h.i * 256 / D_1F80017E;
    }
    pad = ((scale * 320 >> 8) - 320) / 2;
    if ((u16)(obj->unk40->h.i - D_1F800176 + 64 + pad) > pad * 2 + 448) {
        return 0;
    }
    pad = ((scale * 240 >> 8) - 240) / 2;
    if ((u16)(D_1F800186 - obj->y.h.i + 64 + pad) > pad * 2 + 368) {
        return 0;
    }
    obj->unk1++;
    switch (obj->unk1C & 0x7F) {
    case 1:
        func_80018BC8(obj);
        break;
    case 2:
        func_80018C04(obj);
        break;
    case 3:
        func_80018C40(obj);
        break;
    case 4:
        func_80018C8C(obj);
        break;
    case 5:
        func_80018D04(obj);
        break;
    case 7:
        func_80018D40(obj);
        break;
    case 8:
        func_80018CC8(obj);
        break;
    }
    return 1;
}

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
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
            other->unk69 = 8;
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (*(u8 *)0x1F8001A4 == 0 && !(obj->unk0 & 2)) {
#endif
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

/* Separate the pair on contact or activate the linked objects when hit from above. */
void func_8011E3E4(Obj *obj, Obj *other) {
    s16 dx, dy, x, width, side;
    u16 test;
    Obj *parent, *child;

    if (!other->unk3) {
        func_80051C98((u8 *)obj, (u8 *)other);
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    dx = obj->unk40->h.i - other->unk40->h.i;
    x = other->unk6C + obj->unk6C;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->unk70 + obj->unk70);
    if (test > obj->unk72 + other->unk72) {
        return;
    }
    width = x;
    side = dx;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = width = (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C);
    }
    if ((u16)(width - dx) < 5) {
        obj->unk40->h.i = other->unk40->h.i + x;
        return;
    }
    if (dy <= 0) {
        if (obj->unkAC == 2) {
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
            return;
        }
        if (!(obj->unk0 & 2) && other->unk6A) {
#ifndef VERSION_JP
            if (!D_1F8001A4)
#endif
            {
                parent = other->unk90;
                child = other->unk94;
                other->unk6A = 0;
                other->unk69 = 1;
                parent->unk69 = 1;
                child->unk69 = 1;
                other->unk0 = 2;
                parent->unk0 = 2;
                child->unk0 = 2;
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 1;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
            }
        } else {
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
            if (!obj->unkA6) {
                if (side >= 0) {
                    obj->unkBE = 8;
                    obj->unkB0 = 2;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -2;
                }
            }
        }
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
    }
}

/* Keep the first object's leading edge from passing the second object's near edge. */
void func_8011E67C(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    func_80051284(obj, other);
#else
    s16 extent = obj->unk6C;
    Fix32 *x = obj->unk40;
    Fix32 *otherX = other->unk40;
    s16 otherExtent = other->unk6C;
    s16 position = otherX->h.i;

    if (x->h.i + extent > position - otherExtent) {
        x->h.i = position - otherExtent - extent;
    }
#endif
}

s32 func_800509F4(u8 *, u8 *);

/* Select the sound and effect for a successful contact. */
void func_8011E6CC(Obj *obj, Obj *other) {
    if ((s16)func_80052558((u8 *)obj, (u8 *)other) >= 0) {
        s32 hit = func_800509F4((u8 *)obj, (u8 *)other);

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

    if ((u16)(extent + (*(u16 *)(OBJ_PAD_E4(obj) + 6) - (u16)other->y.h.i)) > (s16)extent) {
        return;
    }
    delta = *(u16 *)(OBJ_PAD_E4(obj) + 4) - (u16)other->unk40->h.i;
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
#ifdef VERSION_JP
    if (other->unk6C - (s16)distance < 17) {
#else
    if ((u16)(other->unk6C - distance) < 17) {
#endif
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

/* Link the hit object and spawn effect 2, or update the contact response by mode. */
void func_8011E978(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!(other->unk0 & 2) && !D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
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
        break;
    case 2:
        if (other->unk0 != 3) {
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
        break;
    }
}

/* Apply the selected reaction, subtracting two health points for type 6. */
void func_8011EAF4(Obj *obj, Obj *other) {
    s32 facing;
    s32 hit;
    s32 dir;
    /* Reuse the comparison constant for both facing reversals. */
    s32 one;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        hit = (s16)func_80050BBC((u8 *)obj, (u8 *)other);
        one = 1;
        if (hit) {
            if (hit == one) {
#ifdef VERSION_JP
                other->unk0 = 3;
                dir = obj->unk2E & 1;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                other->unk2E = dir;
                if (obj->unk2 == 6) {
                    other->unk98 -= 2;
                    if (other->unk98 <= 0) {
                        other->unk98 = 0;
                        func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                        other->unk0 = 2;
                        facing = obj->unk2E & 1;
                        other->unk4 = 2;
                        other->unk5 = 2;
                        other->unk6 = 0;
                        facing = one - facing;
                        other->unk2E = facing;
                    }
                }
#else
                if (obj->unk2 == 6) {
                    other->unk98 -= 2;
                    if (other->unk98 <= 0) {
                        other->unk98 = 0;
                        func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                        other->unk0 = 2;
                        facing = obj->unk2E & 1;
                        other->unk4 = 2;
                        other->unk5 = 2;
                        other->unk6 = 0;
                        facing = one - facing;
                        other->unk2E = facing;
                        goto done;
                    }
                }
                other->unk0 = 3;
                dir = obj->unk2E & 1;
                dir = one - dir;
                other->unk2E = dir;
                if (other->unk4 != 2) {
                    func_8002E404((u8 *)other);
                }
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
#endif
            } else {
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
#ifdef VERSION_JP
                {
                    s32 f2 = obj->unk2E & 1;
                    other->unk4 = 2;
                    other->unk5 = 2;
                    other->unk6 = 0;
                    f2 = one - f2;
                    other->unk2E = f2;
                }
#else
                facing = obj->unk2E & 1;
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
                facing = one - facing;
                other->unk2E = facing;
#endif
            }
        }
    done:
        D_1F80019E = 0;
    }
}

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
                *(Obj **)OBJ_PAD_E4(obj) = other;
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

#ifndef VERSION_JP
extern s32 func_800566E4(u8 *obj, u8 *other);
#endif

/* Clear the scratch counter on a successful object-pair check. */
void func_8011ED98(u8 *obj, u8 *other) {
#ifdef VERSION_JP
    if ((s16)func_80055ED4((void *)obj, (void *)other)) {
#else
    if ((s16)func_800566E4(obj, other)) {
#endif
        D_1F80019E = 0;
    }
}

extern u8 D_8013027C[][4];

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 func_8011EDCC(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            return 1;
        }
    }
    return 0;
}

/* Move on ordinary frames and report completion on either end marker. */
s32 func_8011EF38(Obj *obj) {
    u16 move;
    s16 magnitude;
    /* Keep the signed displacement separate from the packed magnitude. */
    register s16 dx asm("a1");
    s16 dy;

    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            move = ((Frame8 *)obj->unk24)->unk4;
            magnitude = move & 255;
            dx = magnitude;
            dy = move >> 8;
            if (obj->unk2E & 1) {
                dx = -magnitude;
            }
            obj->unk40->h.i += dx;
            obj->y.h.i += dy;
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            move = ((Frame8 *)obj->unk24)->unk4;
            magnitude = move & 255;
            dx = magnitude;
            dy = move >> 8;
            if (obj->unk2E & 1) {
                dx = -magnitude;
            }
            obj->unk40->h.i += dx;
            obj->y.h.i += dy;
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        /* Separate cases preserve the duration mask in each branch. */
        case 0xC000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Update the ground flag and clamp the signed slope to eight units. */
s32 func_8011F084(Obj *obj) {
    s16 slope, type;
    u16 surface;

    if (obj->unk69 == 1) {
        obj->unk8C = 0;
        obj->unkB2 = 0;
        obj->unk69 = 0;
        *(s16 *)obj->padAE = -1;
        obj->unk9C = 0;
        return 1;
    }
    if (!func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        return 0;
    }
    obj->unk69 = 0;
    slope = D_1F80027E;
    if (slope < 0) {
        slope = -slope;
    }
    if (slope > 8) {
        slope = 8;
    }
    if (D_1F80027E < 0) {
        slope = -slope;
    }
    obj->unkB2 = slope;
    obj->unk8C = -obj->unkB2 & 255;
    obj->unkB6 = ((u16)-slope << 2) & 255;
    surface = D_1F800284;
    obj->unk9C = 0;
    type = (D_1F800282 >> 5) & 15;
    *(u16 *)obj->padAE = surface;
    if (type >= 13) {
        obj->unk98 = 0;
    }
    return 1;
}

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

extern Pair16 D_800771FC[];
extern Frame8 *D_80132E68[];

typedef struct {
    u8 unk0, repeats;
    u16 angle;
    s16 offset;
    u16 unk6, unk8;
    u8 action, step;
    s16 rotation;
    s16 missed;
} X04Jump;

/* Fall and rebound twice, rotating with the facing direction before resuming the saved action. */
void func_8011F38C(Obj *obj) {
    Obj *effect;
    X04Jump *work = (X04Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9C = 2;
        work->rotation = obj->unk8C;
        work->missed = 0;
        obj->unk69 = 0;
        obj->unk82 = 0;
        obj->unk7++;
        if (!obj->unk28) {
            obj->unk28 = D_80077214;
        }
        break;
    case 1:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011F1A0(obj);
#endif
        obj->unk82 += 32;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        work->rotation += 8;
        if (work->rotation >= 51) {
            obj->unk69 = 0;
            obj->unk7++;
            work->rotation = 192;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_80132E68[30];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 2:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011F1A0(obj);
#endif
        obj->unk82 += 32;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        work->rotation += 5;
        if (work->rotation >= 256) {
            work->rotation = 256;
        }
        if (func_8011F084(obj)) {
            if (!(obj->unk69 & 8)) {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 16;
                    effect->unk3 = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->unk69 = 0;
            work->rotation = 256;
            obj->unk28 = D_800771FC;
            obj->unk20 = 2;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 29;
            obj->unk24 = D_80132E68[29];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            obj->unk69 = 0;
            work->rotation = 0;
            obj->unk82 = -768;
            obj->unk9C = 1;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_80132E68[30];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 4:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011F1A0(obj);
#endif
        obj->unk82 += 64;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011F084(obj)) {
                if (!(obj->unk69 & 8)) {
                    effect = func_800183E4();
                    if (effect) {
                        effect->unk0 = 1;
                        effect->unk2 = 16;
                        effect->unk3 = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
                obj->unk20 = 2;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 29;
                obj->unk24 = D_80132E68[29];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            work->rotation = 0;
            obj->unk9C = 1;
            obj->unk82 = -512;
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_80132E68[30];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 6:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011F1A0(obj);
#endif
        obj->unk82 += 64;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (!obj->unk20) {
            work->rotation += 2;
            if (work->rotation >= 22) {
                work->rotation = 224;
                obj->unk20 = 1;
                *(u16 *)&obj->unkAC = 31;
                obj->unk24 = D_80132E68[31];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        } else {
            work->rotation += 4;
            if (work->rotation >= 256) {
                work->rotation = 256;
            }
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011F084(obj)) {
                if (!(obj->unk69 & 8)) {
                    effect = func_800183E4();
                    if (effect) {
                        effect->unk0 = 1;
                        effect->unk2 = 16;
                        effect->unk3 = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
                obj->unk69 = 0;
                work->rotation = 0;
                obj->unk20 = 20;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 23;
                obj->unk24 = D_80132E68[23];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = work->action;
            obj->unk7 = work->step;
            obj->unk68 = 0;
        }
        break;
    }
    if (obj->unk2E) {
        obj->unk8C = (u8)work->rotation;
    } else {
        obj->unk8C = -work->rotation & 255;
    }
}

/* Jump, spawn a landing effect on unflagged surfaces and restore the saved action. */
void func_8011FA3C(Obj *obj) {
    Obj *effect;
    X04Jump *work = (X04Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        work->rotation = obj->unk8C;
        work->missed = 0;
        obj->unk28 = D_800771FC;
        obj->unk82 = -640;
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 22;
        obj->unk24 = D_80132E68[22];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        func_80022684(obj);
#ifndef VERSION_JP
        func_8011F1A0(obj);
#endif
        func_8011EDCC(obj);
        obj->unk82 += 32;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
        }
        obj->unk69 = 0;
        obj->unk20 = 0;
        obj->unk7++;
        break;
    case 3:
        if (obj->unk82 < 1024) {
            func_80022684(obj);
#ifndef VERSION_JP
            func_8011F1A0(obj);
#endif
        }
        func_8011EDCC(obj);
        obj->unk82 += 32;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_8011F084(obj)) {
            if (!(obj->unk69 & 8)) {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 16;
                    effect->unk3 = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->unk7++;
        } else if (obj->unk20++ >= 53) {
            obj->unk6 = 7;
            obj->unk7 = 1;
        }
        break;
    case 4:
        obj->unk20 = 30;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 23;
        obj->unk24 = D_80132E68[23];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 5:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = work->action;
            obj->unk7 = work->step;
            obj->unk68 = 0;
        }
        break;
    }
}

/* Recoil, rebound while moving backward and play the recovery sequence on landing. */
void func_8011FD2C(Obj *obj) {
    X04Jump *work = (X04Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        func_8001FFE8(7);
        obj->unk20 = 4;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 32;
        obj->unk24 = D_80132E68[32];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk9C = 1;
        /* Fall through. */
    case 1:
        func_8011EDCC(obj);
        {
            X04Jump *step = (X04Jump *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk7++;
        }
        break;
    case 2:
        func_8011EDCC(obj);
        {
            X04Jump *step = (X04Jump *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (func_8011F084(obj)) {
            if (!obj->unk28) {
                obj->unk8C = work->angle;
                obj->unk7 = 4;
#ifdef VERSION_JP
                obj->unk20 = 60;
#else
                obj->unk20 = 30;
#endif
                *(u16 *)&obj->unkAC = 34;
                obj->unk24 = D_80132E68[34];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk9C = 1;
                obj->unk82 = -640;
                obj->unk8C = 0;
                obj->unk28 = D_80077214;
                obj->unk7++;
                work->repeats = 1;
                *(u16 *)&obj->unkAC = 33;
                obj->unk24 = D_80132E68[33];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 3:
        if (obj->unk2E) {
            obj->unk8C = (obj->unk8C - 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C + 20) & 255;
        }
        {
            X04Jump *step = (X04Jump *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->unk82 += 48;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011F084(obj)) {
                if (!obj->unk28) {
                    obj->unk8C = work->angle;
                    obj->unk7 = 4;
#ifdef VERSION_JP
                    obj->unk20 = 60;
#else
                    obj->unk20 = 30;
#endif
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_80132E68[34];
                    {
                        u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                } else if (work->repeats--) {
                    obj->unk82 -= 128;
                    /* Negate after narrowing the reduced speed to a halfword. */
                    obj->unk82 = ~obj->unk82 + 1;
                    if (obj->unk82 < 0) {
                        obj->unk9C = 1;
                    }
                    obj->unk28 = D_800771FC;
                } else {
                    obj->unk8C = work->angle;
#ifdef VERSION_JP
                    obj->unk20 = 60;
#else
                    obj->unk20 = 30;
#endif
                    obj->unk7++;
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_80132E68[34];
                    {
                        u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            obj->unk7++;
            *(u16 *)&obj->unkAC = 42;
            obj->unk24 = D_80132E68[42];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 5:
        if (func_8011EDCC(obj)) {
#ifdef VERSION_JP
            obj->unk0 = 1;
#endif
            obj->unk20 = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 43;
            obj->unk24 = D_80132E68[43];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 6:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 44;
            obj->unk24 = D_80132E68[44];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 7:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk69 = 0;
            obj->unk6 = 0;
            obj->unk7 = 6;
            obj->unk68 = 0;
            obj->unk9C = 0;
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    }
}

/* Move along the facing direction, increasing speed before braking and turning back. */
void func_8012041C(Obj *obj) {
    s32 passed;
    X04Jump *work = (X04Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        work->missed = 0;
        obj->unk7++;
        func_80022474(obj);
        obj->unk20 = 40;
        *(u16 *)&obj->unkAC = 9;
        obj->unk24 = D_80132E68[9];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_8011F084(obj);
        break;
    case 1:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk68 = 1;
            obj->unk80 = 640;
            obj->unk28 = D_8007725C;
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 17;
            obj->unk24 = D_80132E68[17];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        } else {
            obj->y.h.i += 2;
            func_8011F084(obj);
        }
        break;
    case 2:
        func_8011EDCC(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        if (!func_8011F084(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (func_8011F1A0(obj)) {
            obj->unk6 = 4;
            obj->unk7 = 0;
            break;
        }
        if (obj->unk2E) {
            if (obj->unk40->h.i < D_1F80016A - 48) {
                passed = 1;
                goto checkTurn;
            }
        } else {
            if (obj->unk40->h.i > D_1F80016A + 48) {
                passed = 1;
                goto checkTurn;
            }
        }
        passed = 0;
    checkTurn:
        if (passed) {
            obj->unk7 = 3;
            work->missed = 0;
        }
        obj->unk80 += 16;
        if (obj->unk80 > 768) {
            obj->unk80 = 768;
        }
        break;
    case 3:
        obj->unk80 = 512;
        obj->unk68 = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 18;
        obj->unk24 = D_80132E68[18];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* Fall through. */
    case 4:
        func_8011EDCC(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        func_8011F1A0(obj);
        if (!func_8011F084(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        obj->unk80 -= 16;
        if (obj->unk80 < 0) {
            obj->unk20 = 40;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 19;
            obj->unk24 = D_80132E68[19];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 90;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 39;
            obj->unk24 = D_80132E68[39];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 6:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk7 = 6;
            obj->unk6 = 0;
            obj->unk2E = 1 - obj->unk2E;
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    }
}

extern u8 D_8013024C[];

/* Alternate short forward and reverse steps while in range, then choose the next action. */
void func_80120964(Obj *obj) {
    s32 inRange;
    X04Jump *work = (X04Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        work->missed = 0;
        work->repeats = 0;
        obj->unk20 = 60;
        obj->unk7++;
        func_80022474(obj);
        obj->unk28 = D_80077214;
        *(u16 *)&obj->unkAC = 15;
        obj->unk24 = D_80132E68[15];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* Fall through. */
    case 1:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
                inRange = 0;
            } else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) {
                inRange = 0;
            } else {
                inRange = (u16)(obj->unk40->h.i - D_1F80016A + 128) <= 256;
            }
            if (inRange) {
                obj->unk20 = 8;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 16;
                obj->unk24 = D_80132E68[16];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 2:
        func_8011EDCC(obj);
        func_80022644(obj);
        if (!func_8011F084(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (--obj->unk20 == -1 || func_8011F1A0(obj)) {
            obj->unk20 = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 15;
            obj->unk24 = D_80132E68[15];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
                inRange = 0;
            } else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) {
                inRange = 0;
            } else {
                inRange = (u16)(obj->unk40->h.i - D_1F80016A + 128) <= 256;
            }
            if (inRange) {
                obj->unk7++;
                work->missed = 0;
                obj->unk20 = 8;
                *(u16 *)&obj->unkAC = 16;
                obj->unk24 = D_80132E68[16];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 4:
        func_8011EDCC(obj);
        func_800225B0(obj, 1 - obj->unk2E);
        if (!func_8011F084(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
            obj->unk20 = 0;
        }
        if (obj->unk2E == 1) {
            work->offset = 16;
        } else {
            work->offset = -16;
        }
        if (func_80044694(obj, obj->unk40->h.i + work->offset, obj->y.h.i)) {
            obj->unk20 = 0;
        }
        if (--obj->unk20 == -1) {
            obj->unk7++;
            func_80022474(obj);
            obj->unk20 = 60;
            *(u16 *)&obj->unkAC = 15;
            obj->unk24 = D_80132E68[15];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        func_8011EDCC(obj);
        if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
            inRange = 0;
        } else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) {
            inRange = 0;
        } else {
            inRange = (u16)(obj->unk40->h.i - D_1F80016A + 128) <= 256;
        }
        if (inRange) {
            if (--obj->unk20 == -1) {
                obj->unk7++;
            }
        } else {
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 6:
        obj->y.h.i += 2;
        func_8011F084(obj);
        if (work->repeats == 2 || !D_8013024C[func_80022570() & 15]) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        } else {
            obj->unk7 = 2;
            work->repeats++;
            obj->unk20 = 8;
            *(u16 *)&obj->unkAC = 16;
            obj->unk24 = D_80132E68[16];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    }
}

extern u8 D_8013025C[], D_8013026C[];

/* Cycle idle animations and choose an action by proximity or a failed ground probe. */
void func_80120FF4(Obj *obj) {
    u16 anim;
    s32 done;
    s16 cue;

    /* Keep the work pointer in s2 across calls so the frame result uses s1. */
    register X04Jump *work asm("s2") = (X04Jump *)&obj->unkB4;
    u8 action;

    switch (obj->unk7) {
    case 12:
        obj->unk2E = 1 - obj->unk2E;
        obj->unk7 = 0;
        /* Fall through. */
    case 0:
        obj->unk28 = D_80077214;
        work->repeats = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        work->missed = 0;
        obj->unk69 = 0;
        obj->unk9D = 0;
        obj->unk20 = 56;
        obj->unk7++;
        if (D_8013025C[func_80022570() & 15]) {
            obj->unk20 = 96;
        }
        *(u16 *)&obj->unkAC = 7;
        obj->unk24 = D_80132E68[7];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            obj->unk7++;
        }
        func_8011EF38(obj);
        obj->y.h.i += 4;
        if (!func_8011F084(obj) && work->missed++ >= 4) {
            work->step = 6;
            work->action = 0;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (func_8011F1A0(obj)) {
            obj->unk7 = 8;
            break;
        }
        action = func_8011F28C(obj);
        if (action != 255) {
            obj->unk6 = action;
            obj->unk7 = 0;
        }
        break;
    case 3:
        if (work->repeats == 3) {
            obj->unk7 = 6;
            break;
        }
        work->repeats++;
        obj->unk7++;
        work->unk0 = 0;
        anim = D_8013026C[func_80022570() & 15];
        *(u16 *)&obj->unkAC = anim;
        obj->unk24 = D_80132E68[anim];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_800226B0(obj);
        func_8011F084(obj);
        if (obj->unk2C == 1) {
            done = func_8011EDCC(obj);
            cue = ((Frame8 *)obj->unk24)->unk4;
            if (cue) {
                func_80020058(cue >> 8, cue & 255);
            }
        } else {
            done = func_8011EDCC(obj);
        }
        if (done) {
            if (!work->unk0) {
                action = func_8011F28C(obj);
                if (action != 255) {
                    obj->unk6 = action;
                    obj->unk7 = 0;
                } else {
                    obj->unk7 = 1;
                }
            } else {
                *(s16 *)&obj->unkAC = 3;
                obj->unk7++;
                if (work->unk0 == 1) {
                    *(s16 *)&obj->unkAC = 5;
                }
                obj->unk24 = D_80132E68[*(s16 *)&obj->unkAC];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        func_800226B0(obj);
        func_8011F084(obj);
        if (obj->unk2C == 1) {
            done = func_8011EDCC(obj);
            cue = ((Frame8 *)obj->unk24)->unk4;
            if (cue) {
                func_80020058(cue >> 8, cue & 255);
            }
        } else {
            done = func_8011EDCC(obj);
        }
        if (done) {
            action = func_8011F28C(obj);
            if (action != 255) {
                obj->unk6 = action;
                obj->unk7 = 0;
            } else {
                obj->unk7 = 1;
            }
        }
        break;
    case 6:
        obj->unk20 = 90;
#ifdef VERSION_JP
        obj->unk9D = 0;
        obj->unk9C = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 10;
        obj->unk24 = D_80132E68[10];
#else
        *(s16 *)&obj->unkAC = 10;
        obj->unk28 = D_80077214;
        obj->unk9D = 0;
        obj->unk9C = 0;
        obj->unk7++;
        obj->unk24 = D_80132E68[*(s16 *)&obj->unkAC];
#endif
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 7:
        if (--obj->unk20 == -1) {
            func_80022474(obj);
            obj->unk6 = 0;
            obj->unk7 = 0;
            action = func_8011F28C(obj);
            if (action == 255) {
                break;
            }
            obj->unk6 = action;
        }
        func_8011EDCC(obj);
        func_800226B0(obj);
        func_8011F084(obj);
        break;
    case 8:
        obj->unk7++;
        *(u16 *)&obj->unkAC = 6;
        obj->unk24 = D_80132E68[6];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 9:
        if (obj->unk2C == 1) {
            done = func_8011EDCC(obj);
            cue = ((Frame8 *)obj->unk24)->unk4;
            if (cue) {
                func_80020058(cue >> 8, cue & 255);
            }
        } else {
            done = func_8011EDCC(obj);
        }
        if (done) {
            obj->unk7++;
        }
        func_800226B0(obj);
        func_8011F084(obj);
        break;
    case 10:
        obj->unk20 = 60;
        obj->unk9D = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 10;
        obj->unk24 = D_80132E68[10];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 11:
        if (--obj->unk20 == -1) {
            obj->unk7 = 12;
            action = func_8011F28C(obj);
            if (action == 255) {
                break;
            }
            obj->unk6 = action;
            obj->unk7 = 0;
        }
        func_8011EDCC(obj);
        func_800226B0(obj);
        func_8011F084(obj);
        break;
    }
}

/* Start the spinning animation and increase vertical speed up to the fall limit. */
void func_801215BC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk0 = 2;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 38;
        obj->unk24 = D_80132E68[38];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80022618(obj, (u16)(1 - obj->unk2E));
        obj->unk82 += 64;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 255;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 255;
    }
}

/* Apply gravity, cycle the reaction frames and offset an effect according to facing. */
void func_8012172C(Obj *obj) {
    s16 slope, type;
    u16 surface;
    Obj *effect;
    s32 offset;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        func_80029734(0, 6);
        obj->unk28 = D_80077214;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk82 = 0;
        obj->unk6++;
        /* Fall through. */
    case 1:
        obj->unk82 += 64;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        if (func_8011F084(obj)) {
            obj->unk82 = 0;
        }
        break;
    case 2:
        D_800A539E = 2;
        obj->unk20 = 4;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 35;
        obj->unk24 = D_80132E68[35];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011F084(obj);
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk20 = 8;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 36;
            obj->unk24 = D_80132E68[36];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            effect = func_800183E4();
            if (effect) {
                effect->unk0 = 1;
                effect->unk2 = 16;
                effect->unk3 = 0;
                offset = obj->unk2E & 1 ? 16 : -16;
                effect->x.h.i = obj->x.h.i + offset;
                effect->y.h.i = obj->y.h.i;
                effect->z.h.i = obj->z.h.i;
                effect->unk2E = obj->unk2E & 1;
            }
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011F084(obj);
        break;
    case 4:
        if (--obj->unk20 == -1) {
            *(u16 *)&obj->unkAC = 37;
            obj->unk24 = D_80132E68[37];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
            obj->unk20 = 14;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011F084(obj);
        break;
    case 5:
        func_80022684(obj);
        obj->y.h.i += 3;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        if (func_8011F084(obj)) {
            slope = D_1F80027E;
            if (slope < 0) {
                slope = -slope;
            }
            if (slope > 8) {
                slope = 8;
            }
            if (D_1F80027E < 0) {
                slope = -slope;
            }
            obj->unkB2 = slope;
            obj->unk8C = -obj->unkB2 & 255;
            obj->unkB6 = ((u16)-slope << 2) & 255;
            surface = D_1F800284;
            obj->unk9C = 0;
            type = (D_1F800282 >> 5) & 15;
            *(u16 *)obj->padAE = surface;
            if (type >= 13) {
                obj->unk98 = 0;
            }
        }
        if (--obj->unk20 == -1) {
            D_800A5444 = 3;
            *(u16 *)&obj->unkAC = 35;
            obj->unk24 = D_80132E68[35];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
        }
        break;
    case 6:
        *(u16 *)&obj->unkAC = 35;
        obj->unk24 = D_80132E68[35];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_8011F084(obj);
        break;
    case 7:
        *(u16 *)&obj->unkAC = 38;
        obj->unk24 = D_80132E68[38];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk6++;
        break;
    case 8:
        break;
    }
}

/* Apply a spinning recoil, wait on the ground and return the actor to its active state. */
void func_80121D04(Obj *obj) {
    X04Jump *work = (X04Jump *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        func_8001FFE8(15);
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->unk8C = 0;
        obj->unk2E = 1 - obj->unk7A;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 41;
        obj->unk24 = D_80132E68[41];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* Fall through. */
    case 1:
        {
            X04Jump *step = (X04Jump *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        {
            X04Jump *step = (X04Jump *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (func_8011F084(obj)) {
            if (!obj->unk28) {
                obj->unk8C = work->angle;
                obj->unk6 = 4;
                obj->unk20 = 360;
                *(u16 *)&obj->unkAC = 34;
                obj->unk24 = D_80132E68[34];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
#ifndef VERSION_JP
                func_8002E404((u8 *)obj);
#endif
            } else {
                obj->unk9C = 1;
                obj->unk0 = 3;
                obj->unk82 = -640;
                obj->unk8C = 0;
                obj->unk28 = D_80077214;
                obj->unk6++;
                work->repeats = 1;
                obj->unk69 = 0;
                *(u16 *)&obj->unkAC = 33;
                obj->unk24 = D_80132E68[33];
                {
                    u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 3:
        if (obj->unk2E) {
            obj->unk8C = (obj->unk8C - 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C + 20) & 255;
        }
        {
            X04Jump *step = (X04Jump *)&obj->unkB4;

            if (obj->unk28) {
                func_80022618(obj, 1 - obj->unk2E);
            }
            if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
                obj->unk28 = 0;
            }
            if (obj->unk2E == 1) {
                step->offset = 16;
            } else {
                step->offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->offset, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = 0;
            }
        }
        obj->unk82 += 48;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011F084(obj)) {
                if (!obj->unk28) {
                    obj->unk8C = work->angle;
                    obj->unk6 = 4;
                    obj->unk20 = 360;
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_80132E68[34];
                    {
                        u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
#ifndef VERSION_JP
                    func_8002E404((u8 *)obj);
#endif
                } else if (work->repeats--) {
                    obj->unk82 -= 128;
                    /* Negate after narrowing the reduced speed to a halfword. */
                    obj->unk82 = ~obj->unk82 + 1;
                    if (obj->unk82 < 0) {
                        obj->unk9C = 1;
                    }
                    obj->unk28 = D_800771FC;
                } else {
                    obj->unk8C = work->angle;
                    obj->unk20 = 360;
                    obj->unk6++;
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_80132E68[34];
                    {
                        u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *box++;
                        obj->unk6E = *box++;
                        obj->unk70 = *box++;
                        obj->unk72 = *box;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
#ifndef VERSION_JP
                    func_8002E404((u8 *)obj);
#endif
                }
            }
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            obj->unk6++;
            *(u16 *)&obj->unkAC = 42;
            obj->unk24 = D_80132E68[42];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 5:
        if (func_8011EDCC(obj)) {
#ifdef VERSION_JP
            obj->unk0 = 1;
#endif
            obj->unk20 = 120;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 43;
            obj->unk24 = D_80132E68[43];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 6:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 44;
            obj->unk24 = D_80132E68[44];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    case 7:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unkF = -9;
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 6;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unk9C = 0;
        }
        obj->y.h.i += 2;
        func_8011F084(obj);
        break;
    }
}

extern u8 D_80130390[];

/* Select the variant's animation, then update motion until the object lands. */
void func_80122480(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        *(u16 *)&obj->unkAC = D_80130390[obj->unkC];
        obj->unk24 = D_80132E68[*(u16 *)&obj->unkAC];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_8011EDCC(obj);
        func_800226B0(obj);
        if (func_8011F084(obj)) {
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_8011EDCC(obj);
        break;
    }
}

/* Wait in range, run the timed animation, then finish the sequence. */
void func_801225C0(Obj *obj) {
    typedef struct { u16 unk0, angle; } Rotation;
    Rotation *work = (Rotation *)&obj->unkB4;
    u16 dx, dz;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 45;
        obj->unk24 = D_80132E68[45];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_8011EDCC(obj);
        func_800226B0(obj);
        if (func_8011F084(obj)) {
            obj->unk8C = work->angle;
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_8011EDCC(obj);
        dx = obj->unk40->h.i - *(u16 *)0x1F80016A + 160;
        dz = obj->unk44->h.i - *(u16 *)0x1F800172 + 45;
        if (dx > 320) {
            obj->unk20 = 0;
        } else if (obj->unk20++ >= 60 && dz < 90) {
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk20 = 180;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 48;
        obj->unk24 = D_80132E68[48];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk6++;
            *(u16 *)&obj->unkAC = 66;
            obj->unk24 = D_80132E68[66];
            {
                u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        if (func_8011EDCC(obj)) {
            obj->unk6 = 0;
            obj->unk5++;
        }
        break;
    }
}

/* Wait in range after landing, then switch to mode 1 after a short delay. */
void func_80122808(Obj *obj) {
    u16 dx, dz;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 15;
        obj->unk24 = D_80132E68[15];
        {
            u8 *box = D_8013027C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_8011EDCC(obj);
        func_800226B0(obj);
        if (func_8011F084(obj)) {
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_8011EDCC(obj);
        dx = obj->unk40->h.i - *(u16 *)0x1F80016A + 96;
        dz = obj->unk44->h.i - *(u16 *)0x1F800172 + 45;
        if (dz > 90 || dx > 192) {
            obj->unk20 = 0;
        } else if (obj->unk20++ >= 70) {
            obj->unk20 = 10;
            obj->unk6++;
        }
        break;
    case 3:
        func_8011EDCC(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 6;
            obj->unk69 = 0;
            obj->unk68 = 0;
        }
        break;
    }
}

extern void (*D_80130394[])(Obj *);

/* Initialize the actor, dispatch visible actions and handle hit reactions and removal. */
void func_80122A00(Obj *obj) {
    u8 *work = (u8 *)&obj->unkB4;
    s32 dx, model;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 16;
            obj->unk72 = 32;
            obj->unk2E &= 1;
            if (obj->unk2E) {
                obj->unkB8 = -16;
            } else {
                obj->unkB8 = 16;
            }
            model = D_1F8002D0;
            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unkF = -9;
            obj->unk3C = model;
            work[1] = 0;
            obj->unk8C = 0;
            obj->unk98 = 3;
            obj->unk5++;
            break;
        case 1:
            if (func_80022F6C(obj)) {
                obj->unk5 = 0;
                obj->unk4++;
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        if (!obj->unk9E) {
            switch (obj->unk5) {
            case 0:
                if (func_80022E44(obj)) {
                    D_80130394[obj->unk3](obj);
                    if (!obj->unk98) {
                        obj->unk0 = 2;
                        obj->unk4 = 2;
                        obj->unk5 = 2;
                        obj->unk6 = 0;
                    }
                }
                break;
            case 1:
                if (func_80022E44(obj)) {
                    switch (obj->unk6) {
                    case 0:
                        func_80120FF4(obj);
                        break;
                    case 1:
                    case 2:
                        func_80120964(obj);
                        break;
                    case 3:
                        func_8012041C(obj);
                        break;
                    case 4:
                        func_8011FD2C(obj);
                        break;
                    case 5:
                    case 6:
                        func_8011FA3C(obj);
                        break;
                    case 7:
                        func_8011F38C(obj);
                        break;
                    case 8:
                    case 9:
                        break;
                    }
                    if (!obj->unk98) {
                        obj->unk0 = 2;
                        obj->unk4 = 2;
                        obj->unk5 = 2;
                        obj->unk6 = 0;
                    }
                }
                break;
            }
#ifdef VERSION_EU
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 160 < obj->y.h.i) {
#else
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 152 < obj->y.h.i) {
#endif
                obj->unk4 = 3;
            }
        } else {
            func_80022E44(obj);
            if (!obj->pad9F[0]) {
                obj->unkD2 = obj->unk40->h.i;
                obj->pad9F[0] = 15;
            } else {
                dx = func_80022570() & 3;
                obj->unk40->h.i = (s16)(obj->unkD2 - 2) + dx;
                if (!--obj->pad9F[0]) {
                    obj->unk9E = 0;
                    obj->unk40->h.i = obj->unkD2;
                }
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            if (D_8009BCAA) {
                func_80022E44(obj);
                break;
            }
            func_80121D04(obj);
            func_80022E44(obj);
            if (!obj->unk98) {
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
#ifdef VERSION_EU
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 160 < obj->y.h.i) {
#else
            if (!((D_1F8001F8 + D_1F800198) & 15) && D_800A38EA + 152 < obj->y.h.i) {
#endif
                obj->unk4 = 3;
            }
            break;
        case 1:
            func_8012172C(obj);
            func_80022E44(obj);
            break;
        case 2:
            func_801215BC(obj);
            if (!func_80022E44(obj)) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern Frame8 *D_80134044[];
extern s16 D_801303B0[][4];
s32 func_8012672C(s32);
void func_80123320(Obj *);
void func_801234EC(Obj *);
void func_80123D88(Obj *);
void func_801240C4(Obj *);

/* Set up each linked part and choose a motion from player proximity and contact. */
void func_80122E44(Obj *obj) {
    s32 canBounce;
    s16 bounceY;
    s16 *bounds;
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (!(D_8009C62B & 8) && D_8009BCCA < 4) {
            if (!func_8012672C(obj->unkC)) {
                break;
            }
            obj->unk5 = 4;
            obj->unk6 = 0;
            obj->unk4++;
        } else {
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        obj->unk1E = 8;
        if (obj->unkC == 1) {
            obj->unk98 = obj->unk6B;
        }
        obj->unk2E = 1;
        obj->unkD = 0;
        obj->unkA = 2;
        obj->unk24 = D_80134044[obj->unk3];
        bounds = D_801303B0[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        obj->unk6C = *bounds++;
        obj->unk6E = *bounds++;
        obj->unk70 = *bounds++;
        obj->unk72 = *bounds;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6B = 0;
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk68 = 0;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            obj->unk7A = 2;
            break;
        case 1:
            obj->unk7A = -2;
            break;
        case 2:
            obj->unk7A = -1;
            obj->unk0 = 2;
            break;
        }
        obj->unkF = obj->unk7A;
        break;
    case 1:
        if (D_8009BCCA < 4) {
            func_8011DF28(obj);
        } else {
            func_80022E44(obj);
        }
        if (!obj->unk5) {
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
                canBounce = 0;
            } else {
                bounceY = D_1F80016E - obj->y.h.i;
                if (bounceY >= -31 || (u16)(bounceY + 172) >= 173) {
                    canBounce = 0;
                } else {
                    canBounce = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
                }
            }
            if (canBounce) {
                if (D_800A5398.unk0 == 1) {
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                }
            } else if (obj->unk68) {
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
        }
        switch (obj->unk5) {
        case 0:
            func_80123320(obj);
            if (obj->unkC == 7 && !obj->unk3) {
                obj->unk1 = 0;
            }
            break;
        case 1:
            func_801234EC(obj);
            break;
        case 2:
            func_80123D88(obj);
            if (obj->unkC == 7 && !obj->unk3) {
                obj->unk1 = 0;
            }
            break;
        case 3:
            func_801240C4(obj);
            break;
        case 4:
            if (obj->unkC == 7 && !obj->unk3) {
                obj->unk1 = 0;
            }
            switch (obj->unk6) {
            case 0:
                obj->unk6++;
                obj->unk20 = 32;
                if (obj->unkC == 7) {
                    obj->y.h.i += 28;
                } else {
                    obj->y.h.i += 48;
                }
                break;
            case 1:
                if (--obj->unk20 == -1) {
                    obj->unk6++;
                    if (obj->unkC == 7) {
                        obj->unk20 = 56;
                    } else {
                        obj->unk20 = 96;
                    }
                }
                break;
            case 2:
                obj->y.w -= 32768;
                if (--obj->unk20 == -1) {
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                }
                break;
            }
            break;
        }
        obj->unk68 = 0;
        obj->unk69 = 0;
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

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

/* Swing the parent back and forth, slowing at the extremes and speeding up on return. */
void func_80123394(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk80 = 128;
        obj->unk7C = 4;
        obj->unk8C = 0;
        obj->unk7E = 0;
        obj->unk20 = 1 - obj->unk6B;
        obj->unk6++;
        break;
    case 1:
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) {
            obj->unk7E -= obj->unk80;
        } else {
            obj->unk7E += obj->unk80;
        }
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) {
            obj->unk7E += obj->unk80;
        } else {
            obj->unk7E -= obj->unk80;
        }
        obj->unk8C = (u16)obj->unk7E >> 8;
        if (obj->unk80 >= 128) {
            obj->unk80 = 128;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
        }
        break;
    }
}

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

typedef struct {
    s16 x, y, z, pad;
} X04Corner;

/* Bounce the linked parent, adjusting its four corners and disabling contact on landing. */
void func_80123560(Obj *obj) {
    s32 canBounce;
    s16 bounceY;
    X04Corner *a = (X04Corner *)&obj->unkB4;
    X04Corner *b = (X04Corner *)obj->padBC;
    X04Corner *c = (X04Corner *)&obj->unkC4;
    X04Corner *d = (X04Corner *)&obj->unkCC;
    Obj *part;

    switch (obj->unk6) {
    case 0:
        obj->unk69 = 0;
        obj->unk82 = -2048;
        obj->unk8C = 0;
        obj->unk7E = 128;
        obj->unk20 = 0;
        obj->unk22 = 0;
        if (D_1F8001C8 & 1) {
            a->z = -4;
            a->y = 0;
            a->x = 0;
            b->z = 4;
            b->y = 0;
            b->x = 0;
            c->z = -4;
            c->y = 32;
            c->x = 0;
            d->z = 4;
            d->y = 32;
            d->x = 0;
        } else {
            a->x = -4;
            a->y = 0;
            a->z = 0;
            b->x = 4;
            b->y = 0;
            b->z = 0;
            c->x = -4;
            c->y = 32;
            c->z = 0;
            d->x = 4;
            d->y = 32;
            d->z = 0;
        }
        obj->unkA = 4;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            if (D_8009BCCA < 4) {
                func_8001FFE8(0xF8);
            } else {
                func_8001FFE8(0xFA);
            }
            break;
        }
        obj->y.w += obj->unk82 * 256;
        obj->unk82 += obj->unk7E;
        c->y -= obj->unk82 >> 9;
        d->y -= obj->unk82 >> 9;
        if (obj->unk82 >= 0) {
            obj->unk6 = 2;
            obj->unk20 = 0;
            obj->unk22 = 0;
            obj->unk82 = 0;
            obj->unk7E = 48;
            obj->unk24 = D_80134044[3];
        }
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 6) & 255;
            if (++obj->unk22 >= 4) {
                obj->unk2E = 3;
            }
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 6) & 255;
            if (--obj->unk22 < -3) {
                obj->unk2E = 1;
            }
            break;
        }
        break;
    case 2:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            if (D_8009BCCA < 4) {
                func_8001FFE8(0xF8);
            } else {
                func_8001FFE8(0xFA);
            }
            break;
        }
        obj->y.w += obj->unk82 * 256;
        obj->unk82 += obj->unk7E;
        c->y -= obj->unk82 >> 10;
        d->y -= obj->unk82 >> 10;
        if (obj->unk82 >= 512) {
            obj->unk24 = D_80134044[obj->unk3];
        }
        if (obj->unk34 - obj->y.h.i < 25) {
            obj->unk6 = 3;
        }
        break;
    case 3:
        if (obj->unk69 == 1) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            if (D_8009BCCA < 4) {
                func_8001FFE8(0xF8);
            } else {
                func_8001FFE8(0xFA);
            }
            break;
        }
        obj->y.w += obj->unk82 * 256;
        obj->unk82 += obj->unk7E;
        if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
            canBounce = 0;
        } else {
            bounceY = D_1F80016E - obj->y.h.i;
            if (bounceY >= -31 || (u16)(bounceY + 172) >= 173) {
                canBounce = 0;
            } else {
                canBounce = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
            }
        }
        if (canBounce) {
            obj->unk82 = -1792;
            obj->unk6 = 1;
            obj->unk7E = 128;
            if (D_1F8001C8 & 1) {
                a->z = -4;
                a->y = 0;
                a->x = 0;
                b->z = 4;
                b->y = 0;
                b->x = 0;
                c->z = -4;
                c->y = 32;
                c->x = 0;
                d->z = 4;
                d->y = 32;
                d->x = 0;
            } else {
                a->x = -4;
                a->y = 0;
                a->z = 0;
                b->x = 4;
                b->y = 0;
                b->z = 0;
                c->x = -4;
                c->y = 32;
                c->z = 0;
                d->x = 4;
                d->y = 32;
                d->z = 0;
            }
        }
        if (obj->y.h.i >= obj->unk34) {
            part = obj->unk94;
            obj->unk6A = 0;
            obj->unk6++;
            part->unk6A = 0;
            part = part->unk94;
            part->unk6A = 0;
        }
        break;
    case 4:
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unkA = 2;
        obj->y.w = obj->unk34 << 16;
        break;
    }
}

/* Follow the parent height and change the first part's rotation and contact bounds. */
void func_80123A88(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        break;
    case 1:
        obj->unk6A = 1;
        obj->unk70 = 10;
        obj->unk72 = 10;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk22;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) {
            obj->unk8C = (obj->unk8C + 6) & 255;
        }
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 8) & 255;
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) {
                obj->unk8C = 0;
            } else {
                obj->unk8C = (obj->unk8C - 6) & 255;
            }
        }
        break;
    case 3:
        if (obj->unk90->unk6 == 4) {
            obj->unk6A = 0;
        }
        break;
    case 4:
        obj->unk8C = 0;
        obj->unk70 = 32;
        obj->unk72 = 32;
        break;
    }
}

/* Turn the second part in the opposite direction and play a cue when it stops. */
void func_80123C04(Obj *obj) {
    obj->y.w = obj->unk90->y.w;
    switch (obj->unk6) {
    case 0:
        obj->unk8C = *(u8 *)&obj->unk90->unk8C;
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        break;
    case 1:
        obj->unk20 = obj->unk90->unk20;
        obj->unk22 = obj->unk90->unk20;
        obj->unk2E = obj->unk90->unk2E;
        if (obj->unk20 < 10) {
            obj->unk8C = (obj->unk8C - 6) & 255;
        }
        switch (obj->unk2E) {
        case 1:
            obj->unk8C = (obj->unk8C + 8) & 255;
            break;
        case 3:
            obj->unk8C = (obj->unk8C - 8) & 255;
            break;
        }
        break;
    case 2:
        if (obj->unk8C) {
            if ((u32)(obj->unk8C - 6) > 244) {
                obj->unk8C = 0;
            } else {
                obj->unk8C = (obj->unk8C + 6) & 255;
            }
            if (!obj->unk8C) {
                if (D_8009BCCA < 4) {
                    func_8001FFE8(0xF8);
                } else {
                    func_8001FFE8(0xFA);
                }
            }
        }
        break;
    case 3:
        break;
    case 4:
        obj->unk8C = 0;
        break;
    }
}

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

/* Rock back and forth, reducing the angular speed on each cycle. */
void func_80123DFC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
        obj->unk20 = 1;
        obj->unk6B = obj->unk68 & 1;
        if (obj->unk6B) {
            obj->unk80 = 160;
            obj->unk7C = -32;
            obj->unk6 = 1;
        } else {
            obj->unk80 = -160;
            obj->unk7C = 32;
            obj->unk6 = 2;
        }
        obj->unk68 = 0;
        break;
    case 1:
        if (obj->unk68) {
            obj->unk6 = 0;
        }
        if (obj->unk20 < 5) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 255;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 < 0) {
                if (obj->unk6B) {
                    obj->unk20++;
                }
                obj->unk8C = 0;
                obj->unk80 = -160 / obj->unk20;
                obj->unk7C = 32 / obj->unk20;
                obj->unk6 = 2;
            }
        }
        if (obj->unk20 >= 5) {
            obj->unk6 = 3;
        }
        break;
    case 2:
        if (obj->unk68) {
            obj->unk6 = 0;
        }
        if (obj->unk20 < 5) {
            obj->unk8C = (obj->unk8C + (obj->unk80 >> 4)) & 255;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 > 0) {
                if (!obj->unk6B) {
                    obj->unk20++;
                }
                obj->unk8C = 0;
                obj->unk80 = 160 / obj->unk20;
                obj->unk7C = -32 / obj->unk20;
                obj->unk6 = 1;
            }
        }
        if (obj->unk20 >= 5) {
            obj->unk6 = 3;
        }
        break;
    case 3:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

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

/* Rock the player and linked parts together, then return each part to its resting height. */
void func_80124138(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        switch (obj->unk3) {
        case 0:
            obj->unk88 = 0;
            break;
        case 1:
            obj->unk88 = 16;
            D_800A53D8[1] = obj->unk40->h.i;
            D_800A53AE = obj->y.h.i - 10;
            obj->unkF = D_800A5398.unkF + obj->unk7A;
            break;
        case 2:
            obj->unk88 = -16;
            obj->unkF = D_800A5398.unkF + obj->unk7A;
            break;
        }
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk6B = D_800A5398.unk2E & 1;
        obj->unk80 = 1024;
        obj->unk7C = 64;
        obj->unk20 = 1 - obj->unk6B;
        obj->unk6++;
        obj->unk22 = 0;
        obj->unk7E = 0;
        break;
    case 1:
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) {
            obj->unk7E -= obj->unk80;
        } else {
            obj->unk7E += obj->unk80;
        }
        obj->unk8C = ((obj->unk7E >> 8) + obj->unk88) & 255;
        D_800A5398.unk8C = obj->unk8C;
        if (obj->unk80 <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
            if (obj->unk20) {
                obj->unk22++;
            }
        }
        if (obj->unk22 >= 3) {
            obj->unk6 = 3;
        }
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) {
            obj->unk7E += obj->unk80;
        } else {
            obj->unk7E -= obj->unk80;
        }
        obj->unk8C = ((obj->unk7E >> 8) + obj->unk88) & 255;
        D_800A5398.unk8C = obj->unk8C;
        if (obj->unk80 >= 1024) {
            obj->unk80 = 1024;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
            if (!obj->unk20) {
                obj->unk22++;
            }
        }
        if (obj->unk22 >= 3) {
            obj->unk6 = 3;
        }
        break;
    case 3:
        if (!D_8009BCD8) {
            obj->unk6 = 6;
            D_800A5398.unk6++;
            break;
        }
        if (obj->unk3 == 1) {
            D_800A5398.unk6++;
            D_800A5398.unk2E = 1 - obj->unk6B;
        }
        obj->unk6++;
        break;
    case 4:
        switch (obj->unk3) {
        case 0:
            obj->unk24 = D_80134044[0];
            obj->unk8C = 0;
            obj->unkA = 2;
            break;
        case 1:
            obj->unk8C = 0;
            obj->unk6A = 0;
            obj->unk70 = 32;
            obj->unk72 = 32;
            break;
        case 2:
            obj->unk8C = 0;
            break;
        }
        obj->unk6++;
        break;
    case 5:
        obj->y.h.i += 2;
        if (obj->y.h.i >= obj->unk34) {
            obj->y.w = obj->unk34 << 16;
            obj->unk5 = 0;
            obj->unk6 = 0;
            if (obj->unk3 != 2) {
                obj->unk0 = 1;
            }
        }
        obj->unkF = obj->unk7A;
        break;
    case 6:
        break;
    }
}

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

/* Start animation 10 and select the next action after 112 updates. */
void func_801246D0(Obj *obj) {
    s32 dx;
    s32 dy;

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
        break;
    }
}

/* Restart the animation every 46 updates until the action timer expires. */
void func_80124804(Obj *obj) {
    s32 dx;
    s32 dy;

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
        break;
    }
}

/* Restart animation 11 every 46 updates, playing its cue when enabled. */
void func_80124958(Obj *obj) {
    s32 dx;
    s32 dy;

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
        break;
    }
}
