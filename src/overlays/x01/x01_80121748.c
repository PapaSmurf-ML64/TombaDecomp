#include "common.h"

s32 func_80052558(u8 *, u8 *);
extern s16 func_80051090(void *, void *);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80121748);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80121FF4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_8012228C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80122B1C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80122E68);

/* Spawn item 19 at the supplied integer coordinates with the requested X velocity. */
void func_80123188(Fix32 *position, u8 variant, s16 velocity) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 1;
        child->unk2 = 6;
        child->unk3 = 19;
        child->unkC = 0x80;
        child->unkF = D_8007E6E4[D_8007E61C[child->unk3]][3];
        child->unk2E = 0;
        child->unk6B = variant;
        child->unk40->w = position[0].h.i * 65536;
        child->y.w = position[1].h.i * 65536;
        child->unk44->w = position[2].h.i * 65536;
        child->unk80 = velocity;
    }
}

/* NONMATCHING: 7/77 differ in model table and bounds register allocation. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_8012325C);

/* Set the first object's state and the second object's flag when the pair check succeeds. */
void func_80123390(u8 *a, u8 *b) {
    b[0x69] = 0;
    if ((s16)func_80050FE0(a, b)) {
        a[0xA0] = 0x35;
        b[0x69] = 1;
    }
}

/* Link a contacted object, apply its hit reaction or award points based on player state. */
void func_801233E0(Obj *obj, Obj *other) {
    s16 hit = func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            if (other->unk3 == 8) {
                if ((*(u32 *)&other->unk4 & 0xFFFFFF) == 0x80301 && other->unk7 < 4) {
                    other->unk5 = 3;
                    other->unk6 = 0;
                    goto link;
                }
                if (!other->unkC) {
                    (*(s16 *)other->unk94)--;
                }
                /* Keep the state writes in their subtype branches for scheduling. */
                other->unk3 = 0;
                other->unk5 = 1;
            } else {
                other->unk5 = 1;
            }
            other->unk6 = 0;
            other->unk69 = 0;
        link:
            other->unk0 = 4;
            other->unk4 = 2;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)obj->padE4 = other;
            obj->unkAC = 2;
            break;
        }
        /* fall through */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
            other->unk69 = 8;
            if (!D_1F8001A4 && !(obj->unk0 & 2)) {
                obj->unk0 = 2;
                obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        func_8001FFE8(7);
        func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
        other->unk7A = obj->unk40->h.i > other->unk40->h.i;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 2;
        other->unk6 = 0;
        other->unk69 = 0;
        break;
    }
}

/* Set the second object's hit state and facing after the collision check. */
void func_801235F8(Obj *obj, Obj *other) {
    if (other->unk3 != 0) {
        s32 hit = (s16)func_80051604(obj, other);

        if (hit != -1 && hit < 3) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk6A = 0;
            other->unk5 = 3;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
        }
    }
}

/* Set the hit state and start the subtype-zero message when applicable. */
void func_80123680(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit != -1 && hit < 3) {
        u8 subtype = other->unk3;

        other->unk0 = 2;
        other->unk4 = 2;
        other->unk6A = 0;
        other->unk5 = 3;
        other->unk6 = 0;
        if (subtype == 0) {
            func_80031124(0x12, 2);
        }
        other->unk2E = obj->unk2E & 1;
    }
}

/* Store whether the object-pair check succeeded in byte 0x6A. */
void func_8012370C(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)func_80050FE0(a, b)) {
        b[0x6A] = 1;
    }
}

/* Start the marked hit reaction when the first object is ready. */
void func_80123748(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit != -1 && hit < 3 && obj->unkAC == 1) {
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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_801237D8);

void func_801237D8(Obj *, Obj *, s32, s32);

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void func_80123EE0(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_801237D8(first, second, 0, second->unk8C);
    } else {
        func_801237D8(first, second, subtype, second->unk8C);
        func_801237D8(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80123F58);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_8012416C);


/* Run the object-pair handler when the second object has subtype zero. */
void func_8012437C(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        func_80051A18(obj, other);
    }
}

/* Run the object-pair handler when the second object has subtype zero. */
void func_801243AC(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        func_80051090(obj, other);
    }
}

s32 func_80123F58(Obj *obj, Obj *other);

/* On contact, face the other object and start the hit response. */
void func_801243DC(Obj *obj, Obj *other) {
    s16 contact;

    if (obj->unk5 != 0x22) {
        if (other->unk3 == 7) {
            contact = func_80051A18(obj, other);
        } else {
            contact = func_80123F58(obj, other);
        }
        if (contact == 1 && !D_1F8001A4 && !(obj->unk0 & 2) && !(other->unk0 & 2)) {
            obj->unk0 = 2;
            if (other->unk40->h.i > obj->unk40->h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
            D_1F80019E = 0;
        }
    }
}

/* Separate side hits and adjust vertical position on the upper and lower edges. */
void func_801244E8(Obj *a, Obj *b) {
    s32 pad[1]; /* Preserve the local frame used for the overlap test. */
    s16 dx, dy, x, top, originalX;
    s16 bx, ax, bw, aw;
    s16 width;
    s32 height;
    u16 test;

    if (a->unk0 == 4 || b->unk3 != 6) {
        return;
    }
    if ((u16)(a->unk44->h.i - b->unk38 + 45) >= 91) {
        return;
    }
    dx = a->unk40->h.i - b->unk30;
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return;
    }
    dy = (s16)(a->y.h.i - 16) - b->unk34;
    test = dy + (b->unk70 + a->unk70);
    if (test > a->unk72 + b->unk72) {
        return;
    }
    originalX = dx;
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->unk40->h.i = b->unk30 + width;
        return;
    }
    if (dy <= 0) {
        if (!(a->unk9C & 1)) {
            top = b->unk34 - (s16)(b->unk70 + a->unk70 - 16);
            a->unk69 = 1;
            a->y.h.frac = 0;
            a->y.h.i = top;
            if (originalX >= 0) {
                a->unkBE = 8;
                a->unkB0 = 2;
            } else {
                a->unkBE = 9;
                a->unkB0 = -2;
            }
        }
    } else {
        height = ((u16)b->unk72 - (u16)b->unk70) + ((u16)a->unk72 - (u16)a->unk70) + 16;
        a->y.h.i = b->unk34 + height;
        if (a->unk7E < 0) {
            a->unk7E = 0;
        }
    }
}

void func_8012416C(Obj *obj, Obj *other);

/* Run the object-pair handler after clearing the second object flag. */
void func_801246C4(Obj *obj, Obj *other) {
    other->unk69 = 0;
    func_8012416C(obj, other);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_801246E4);

s32 func_801246E4(Obj *, Obj *, s32, s32);

/* Retry a failed check at a perpendicular angle for nonzero subtypes. */
void func_80124BA0(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_801246E4(first, second, 0, second->unk8C);
    } else if (!func_801246E4(first, second, subtype, second->unk8C)) {
        func_801246E4(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

static inline void react_to_subtype_zero(u8 *a, u8 *b) {
    if (b[3] == 0 && (s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void func_80124C1C(u8 *a, u8 *b) {
    react_to_subtype_zero(a, b);
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void func_80124C74(u8 *a, u8 *b) {
    react_to_subtype_zero(a, b);
}

/* NONMATCHING notes: vertical bounds and profile lookup registers, 16/84 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80124CCC);

/* Record the reaction strength and choose the affected object's facing. */
void func_80124E1C(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        s32 contact = func_8005242C((u8 *)obj, (u8 *)other);
        s16 direction = contact;

        if (direction >= 0) {
            u16 facing;

            other->unk9A = (s16)func_800508E4((u8 *)obj, (u8 *)other) >> 1;
            if (direction == 2) {
                facing = (u32)contact << 1;
            } else {
                facing = (obj->unk2E & 1) << 1;
            }
            other->unk2E = facing;
            D_1F80019E = 0;
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80124EC0);

s32 func_80052624(u8 *, u8 *);
s32 func_80050D80(Obj *, Obj *);

/* Reset script control on contact and advance the affected object on a hit. */
void func_8012523C(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        if (other->unk6A == 2) {
            D_800A5398.unk0 = 1;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        other->unk6A = 0;
        other->unk7A = obj->unk2E & 1;
        if (func_80050D80(obj, other)) {
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
        D_1F80019E = 0;
    }
}

/* Run the hit reaction when the object-pair check succeeds. */
void func_801252F4(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

extern u8 D_8009C218;
void func_801319D0(s32 x, s32 y, s32 z);

/* Respond to a hit by reducing the counter or starting the removal effects. */
void func_8012533C(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)func_80052558((u8 *)obj, (u8 *)other) < 0) {
        return;
    }
    if (D_8009C218) {
        func_800508E4((u8 *)obj, (u8 *)other);
        return;
    }
    hit = func_800509F4((u8 *)obj, (u8 *)other);
    if (hit == 0) {
        return;
    }
    if (hit >= 3) {
        if (hit != 6) {
            func_8001FFE8(5);
        }
        func_800224FC(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        func_801319D0(other->unk40->h.i, other->y.h.i, other->unk44->h.i);
        func_800322A4(0, other->unk40->h.i, other->y.h.i, other->unk44->h.i);
    } else {
        if (hit == 2) {
            /* Keep each effect call in its own branch for the shared tail. */
            other->unk98 = 0;
            func_8001FFE8(5);
            func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        } else {
            if (--other->unk98 <= 0) {
                other->unk98 = 0;
            }
            func_8001FFE8(5);
            func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Classify contact against the secondary bounds, allowing an extra horizontal margin. */
s32 func_80125484(Obj *a, Obj *b) {
    s32 pad[1]; /* Preserve the local frame used for the overlap test. */
    s16 dx, dy, x, y;
    s16 bx, bw, width, height;
    s16 margin, depth;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return -1;
    }
    bx = ((s16 *)b->pad48)[0];
    margin = a->unkAC == 1;
    width = margin + (bx + a->unk6C);
    dx = a->unk40->h.i - b->unk40->h.i;
    bw = ((s16 *)b->pad48)[1];
    if ((u16)(dx + width) > bw + a->unk6E + margin * 2) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    height = ((s16 *)b->pad48)[3] + a->unk70;
    if ((u16)(dy + height) > a->unk72 + ((s16 *)b->pad48)[4]) {
        return -1;
    }
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        width = margin + ((bw - bx) + (a->unk6E - a->unk6C));
    }
    depth = width - dx;
    y = dy;
    if (dy < 0) {
        dy = -dy;
    } else {
        height = (a->unk72 - a->unk70) + (((s16 *)b->pad48)[4] - ((s16 *)b->pad48)[3]);
    }
    dy = height - dy;
    if (y <= 8) {
        if (depth < dy) {
            return x >= 0;
        }
        return 2;
    }
    if (depth >= dy) {
        return 3;
    }
    return x >= 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80125630);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_8012589C);

/* Face away from the contact and start a hit reaction unless already reacting. */
static inline void reactToHit(Obj *obj, Obj *other) {
    if (!D_1F8001A4 && !(obj->unk0 & 2)) {
        obj->unk0 = 2;
        if (other->unk40->h.i > obj->unk40->h.i) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        func_800505B0((u8 *)obj, 1);
        D_1F80019E = 0;
    }
}

/* Handle contact by selecting a side, linking the other object or reacting to a hit. */
void func_80125BB4(Obj *obj, Obj *other) {
    u8 state;
    s16 hit;

    if (obj->unk9E) {
        return;
    }
    state = other->unk0;
    if (state == 5) {
        return;
    }
    if (!(state & 2)) {
        hit = func_80051284(obj, other);
        if (!hit) {
            return;
        }
        if (hit == 1) {
            if (obj->unkAC != 1) {
                if ((s16)(obj->unk40->h.i - other->unk40->h.i) >= 0) {
                    obj->unkBE = 8;
                    obj->unkB0 = 2;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -2;
                }
            } else {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                other->unk69 = 0;
                *(Obj **)obj->padE4 = other;
                obj->unkAC = 2;
            }
        } else if (!other->unk3) {
            reactToHit(obj, other);
            return;
        }
        D_1F80019E = 0;
    } else if ((s16)func_80051C98((u8 *)obj, (u8 *)other) && !other->unk3) {
        reactToHit(obj, other);
    }
}

extern u8 D_8009C234[];

/* Handle contact, trigger event 0xB1 once and start the hit response. */
void func_80125DA8(Obj *obj, Obj *other) {
    if (obj->unkAC != 2 && (s16)func_80050FE0((u8 *)obj, (u8 *)other) &&
        !D_1F8001A4 && !(obj->unk0 & 2)) {
        obj->unk0 = 2;
        if (obj->unkAC == 1) {
            obj->unkAC = 0;
        }
        if (obj->unk98 != 1 && !D_8009C234[0]) {
            func_8001E220(0xB1, 0, 1);
            D_8009C234[0] = 1;
        }
        if (other->unk40->h.i > obj->unk40->h.i) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unkD1 = 1;
        func_800505B0((u8 *)obj, 1);
        D_1F80019E = 0;
    }
}

/* Run the object-pair handler. */
void func_80125ED4(Obj *obj, Obj *other) {
    func_80051090(obj, other);
}


/* Set the contact reaction or copy the script mode to the affected object. */
void func_80125EF4(Obj *obj, Obj *other) {
    other->unk6A = 0;
    if (func_80051284(obj, other) && D_8009C218 == 0) {
        if (other->unk98 != 0) {
            if (D_1F8001A4 == 0 && !(obj->unk0 & 2)) {
                s32 otherX, x;

                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                if (x < otherX) {
                    obj->unk2E = 1;
                } else {
                    obj->unk2E = 0;
                }
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
                D_1F80019E = 0;
            }
        } else if (((u8 *)obj)[0xC3] != 0) {
            other->unk6A = obj->unkA6;
        }
    }
}


/* Copy the contact byte on collision result 2 when the first object's flag is set. */
void func_80125FFC(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)func_80051284(a, b) == 2 && a[0xC3] != 0) {
        b[0x6A] = a[0xA6];
    }
}

/* NONMATCHING notes: local frame, contact profile and facing branch allocation, best 60/88 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80126064);

/* Record the contact and relative offsets for a subtype-six object. */
void func_801261C4(Obj *obj, Obj *other) {
    s32 otherY;
    u16 positionY;

    if (other->unk3 != 6) {
        return;
    }
    if ((u16)((u32)obj->unk44->h.i - (u32)other->unk38 + 45) >= 91) {
        return;
    }
    if ((u16)((u32)*(u16 *)((u8 *)obj + 0xE8) - (u32)other->unk30 + other->unk6C) > other->unk6E) {
        return;
    }
    if ((u16)((u32)*(u16 *)((u8 *)obj + 0xEA) - (u32)other->unk34 + other->unk70) > other->unk72) {
        return;
    }
    obj->unk9E = 3;
    obj->unkB8 = (s16)((u32)other->unk30 - (u32)other->unk40->h.i);
    otherY = other->unk34;
    positionY = other->y.h.i;
    obj->unk7E = 0;
    obj->unkBA = (u16)((u32)otherY - positionY);
    other->unk69 = 1;
    D_1F80019E = 0;
    D_1F8003C0 = other;
}


/* Record the collision offset and mark the nonzero-subtype object on contact. */
void func_8012629C(Obj *obj, Obj *other) {
    if (other->unk3 != 0 && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk68 = 1;
        D_1F8003C0 = other;
    }
}

/* Record contact with a subtype-zero object and copy the facing as bit 1. */
void func_8012631C(Obj *obj, Obj *other) {
    if (other->unk3 == 0 && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk6A = 1;
        facing = obj->unk2E;
        D_1F8003C0 = other;
        other->unk2E = (facing & 1) * 2;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_801263AC);

s32 func_801263AC(Obj *, Obj *, s32, s32);

/* Return the pair check result, retrying at a right angle for nonzero subtypes. */
s32 func_801269B4(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        return func_801263AC(first, second, 0, second->unk8C);
    }
    if (func_801263AC(first, second, subtype, second->unk8C)) {
        return 1;
    }
    return func_801263AC(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
}

/* NONMATCHING notes: vertical overlap and slope calculation registers, 24/99 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80126A38);

extern s32 func_80055ED4(Obj *obj, Obj *other);

/* Clear the scratch counter on a successful object-pair check. */
void func_80126BC4(Obj *obj, Obj *other) {
    if ((s16)func_80055ED4(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80126BF8);

void func_80126BF8(Obj *, Obj *, s32, s32);

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void func_80127314(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_80126BF8(first, second, 0, second->unk8C);
    } else {
        func_80126BF8(first, second, subtype, second->unk8C);
        func_80126BF8(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

/* Advance both objects and play a sound on the eligible overlap. */
void func_8012738C(Obj *obj, Obj *other) {
    if (obj->unk2 == 0 && obj->unkC == 1 && (s16)func_80056284(obj, other)) {
        obj->unk0 = 2;
        obj->unk4 = 2;
        obj->unk5 = 2;
        obj->unk6 = 0;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        func_8001FFE8(7);
    }
}

s32 func_80126A38(Obj *obj, Obj *other);

/* Clear the scratch counter on a successful object-pair check. */
void func_80127414(Obj *obj, Obj *other) {
    if ((s16)func_80126A38(obj, other)) {
        D_1F80019E = 0;
    }
}

/* NONMATCHING notes: camera x and object position load order, 4/112 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80127448);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_80127608);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80121748", func_8012791C);
