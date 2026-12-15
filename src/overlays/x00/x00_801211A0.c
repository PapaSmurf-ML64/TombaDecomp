#include "common.h"

extern s32 func_80056284(Obj *obj, Obj *other);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801211A0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80121330);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80121468);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801216BC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80121810);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80121A74);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80121C00);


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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80121D5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80121F54);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80122258);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80122538);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80122688);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80122A34);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80122D60);

/* Spawn a type 0xC object at the supplied integer coordinates. */
void func_80122EA8(Fix32 *position) {
    Obj *obj = (Obj *)func_80018504();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0xC;
        obj->unk3 = 8;
        obj->unkC = 0x80;
        obj->unkF = D_8007E6E4[D_8007E61C[22]][3];
        obj->unk2E = 0;
        obj->unk40->w = (u32)position[0].h.i << 16;
        obj->y.w = (u32)position[1].h.i << 16;
        /* Keep the last coordinate store ahead of the area read. */
        *(volatile s32 *)&obj->unk44->w = (u32)position[2].h.i << 16;
        obj->unk1D = D_8009BCCA;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80122F64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80123148);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80123314);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80123AC4);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80123DC8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80123F00);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80124054);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80124338);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801245FC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801248A0);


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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80124DF0);

s32 func_80052624(u8 *, u8 *);

/* Activate the second object on overlap unless the first has type 8. */
void func_80124F60(Obj *obj, Obj *other) {
    if (other->unk4 == 0 && (s16)func_80052624((u8 *)obj, (u8 *)other) >= 0 &&
        obj->unk2 != 8) {
        other->unk4 = 1;
        other->unk5 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80124FC8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801250E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80125274);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80125584);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801257A8);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80125E94);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801260C0);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80126330);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80126558);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801266C4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80126810);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80126928);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80126B64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801271F4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801274D4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80127BFC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801282F0);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80128840);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80128EF4);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801292F8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_801299E8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_80129B64);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012A160);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012A914);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012ADD8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012B60C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012B8DC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012BC30);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012BE28);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012C03C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012C5D8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012CB40);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012CC5C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012CD40);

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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012D220);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012D3FC);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012D504);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012D808);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_801211A0", func_8012DC08);
