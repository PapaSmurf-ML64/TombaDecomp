#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011AE5C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011B328);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011B65C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011B7E4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011B91C);


/* Check player overlap while the event is active and the player can interact. */
s32 func_8011BB80(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->unk40->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((D_800A53AE - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011BC94);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011BE24);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011C0D4);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011C4CC);

void func_80033FF0(s32 kind, s16 x, s16 y, s16 z);

/* Clear the event flag and trigger the positional effect when enabled. */
void func_8011C678(Obj *obj) {
    u8 enabled = D_8009C360;

    D_8009C25F = 0;
    if (enabled != 0) {
        func_80033FF0(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

extern Obj *D_8009C650;

/* Clear motion, update the linked object's rotation, and enter substate 3. */
void func_8011C6BC(Obj *obj) {
    obj->unk69 = 0;
    obj->unkAC = 3;
    obj->unk9C = 0;
    obj->unk7C = 0;
    obj->unk7E = 0;
    obj->unk80 = 0;
    obj->unk82 = 0;
    obj->unkB2 = 0;
    func_800EDD9C(obj);
    D_8009C650->unk8C = (0x100 - (u32)obj->unk8C) & 0xFF;
    obj->unk6 = 3;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011C730);

extern Obj *D_8009E454;

/* Move the rotation center, position the sprite and update its phase. */
void func_8011C9C4(Obj *obj, s32 unused, s32 angle) {
    Obj *center = D_8009E454;
    s32 phase;
    u16 flags;
    u8 *state;
    s32 initial;

    obj->unk30 += center->unk7C;
    flags = obj->unk2E;
    obj->unk34 += center->unk7E;
    if (flags & 1) {
        phase = (0x1BF - angle) & 0xFF;
        obj->unk40->h.i = func_800229CC(phase, D_8009B698[1]) + obj->unk30;
        obj->y.h.i = func_8002299C(phase, D_8009B698[1]) + obj->unk34;
        obj->unk84 = 0;
        obj->unk8C = 256 - (u8)angle;
    } else {
        phase = (angle + 0xC0) & 0xFF;
        obj->unk40->h.i = func_800229CC(phase, D_8009B698[1]) + obj->unk30;
        obj->y.h.i = func_8002299C(phase, D_8009B698[1]) + obj->unk34;
        obj->unk84 = 0;
        obj->unk8C = (u8)angle;
    }
    state = D_8009B698;
    initial = *(s16 *)(state + 14);
    if (state[8]) {
        phase = initial - *(s16 *)(state + 2);
    } else {
        phase = initial + *(s16 *)(state + 2);
    }
    *(s16 *)(state + 14) = phase;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011CB24);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011D1A8);

extern u8 D_80010DB0[];

/* Play the cue, select the animation, and advance the substate. */
void func_8011D3A8(Obj *obj) {
    s32 index;
    u8 state;
    u8 rotation;

    func_800200EC(0x1C, 0x7F);
    obj->unk9C = 0;
    obj->unk24 = D_80010DB0;
    func_80022A24(obj, 4);
    index = obj->unkB0;
    state = obj->unk6;
    obj->unkAA = 0;
    obj->unk88 = 0;
    rotation = D_80114638[index];
    obj->unk6 = state + 1;
    obj->unk8C = rotation;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011D41C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011D9CC);

/* NONMATCHING notes: type-0x1C collision queue scan, 1/98 words differ in the order of the two X offset operands. */
INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011E00C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011E194);

extern u8 D_8009C481, D_8007DD88[];
extern void (*D_8007DE28[])(Obj *);

/* Initialize or release the item and dispatch its subtype-specific action. */
void func_8011E46C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C481 != 0 || D_8009C26E != 0) {
            obj->unk4 = 3;
        } else {
            func_8003FDD4(obj);
            obj->unk0 = 2;
            obj->unk4++;
        }
        break;
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011E584);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011ECB0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011EE90);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011F108);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011F324);

u8 *func_8011ECB0(void *, void *);
u8 *func_8011EE90(void *, void *);
u8 *func_8011F108(void *, void *);
u8 *func_8011F324(void *, void *);
u8 *func_8002564C(void *, void *, void *);
u8 *func_80025810(void *, void *, void *);
u8 *func_80025A38(void *, void *, void *);

/* Submit each primitive group from the model to the ordering table. */
void func_8011F5C4(void *model, void *ot) {
    u8 *group = func_8011ECB0(model, ot);

    group = func_8011EE90(group, ot);
    group = func_8011F108(group, ot);
    group = func_8011F324(group, ot);
    group = func_8002564C(group, group + 4, ot);
    group = func_80025810(group, group + 4, ot);
    group = func_80025A38(group, group + 4, ot);
    func_80025C14(group, group + 4, ot);
}

extern u8 D_8009C356;

/* Set the first object's reaction fields on overlap with a subtype-zero object. */
void func_8011F650(Obj *obj, Obj *other) {
    if (other->unk3 != 0) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i) >= 33) {
        return;
    }
    if ((u16)(obj->unk70 + (obj->y.h.i - other->y.h.i + 32)) <= obj->unk72 + 64 &&
        D_8009C356 == 1) {
        ((u8 *)obj)[0xA8] = 8;
        ((u8 *)obj)[0xA0] = 1;
    }
}

extern u8 D_8009C132;

/* Link the objects and trigger the contact effect when the progress flag permits. */
void func_8011F710(Obj *obj, Obj *other) {
    s16 hit = func_80051284(obj, other);
    u8 progress;

    if (hit == 0) {
        return;
    }
    progress = D_8009C132;
    if (progress != 1 || hit >= 3 || obj->unkAC != progress) {
        return;
    }
    other->unk0 = 2;
    other->unk4 = 2;
    other->unk5 = 0;
    other->unk6 = 0;
    other->unk69 = 0;
    other->unkF = obj->unkF + 1;
    *(Obj **)((u8 *)obj + 0xE4) = other;
    obj->unkAC = 2;
    func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011F7C0);

s16 func_80120974(void *, s32, s32, s32);

/* Probe the overlapping object and mark contact for ground attribute bit 1. */
void func_8011FC08(Obj *obj, Obj *other) {
    s16 x, y;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) return;
    x = obj->unk40->h.i - other->unk40->h.i + (obj->unk6C + other->unk6C);
    if ((u16)x >= other->unk6E + obj->unk6E) return;
    if ((u16)(obj->y.h.i - other->y.h.i +
              (other->unk70 + obj->unk70)) >= other->unk72 + obj->unk72) return;
    x = obj->unk40->h.i - (other->unk40->h.i - other->unk6C);
    if ((u16)x >= other->unk6E) return;
    y = obj->y.h.i - (other->y.h.i + (other->unk72 - other->unk70));
    if (func_80120974(obj, x, y, other->unk3)) {
        if ((!func_800508E4((u8 *)obj, (u8 *)other) || obj->unk2 == 9) &&
            (D_1F800282 & 2)) {
            obj->unk69 = 1;
            D_8009BC9C = 0;
        }
        D_1F80019E = 0;
    }
}

s32 func_80052624(u8 *, u8 *);

/* Select a contact response and spawn the type-0x1C effect when needed. */
void func_8011FD70(Obj *obj, Obj *other) {
    s32 result;
    Obj *effect;
    u16 facing;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        other->unk7A = obj->unk2E & 1;
        result = func_80050BBC((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 1) {
                if (!(other->unk0 & 2)) {
                    other->unk0 = 3;
                    other->unk4 = 2;
                    other->unk5 = 0;
                    other->unk6 = 0;
                }
            } else if (other->unkB4 != 3) {
                if (obj->unk2 == 1) {
                    if (obj->unk3 == 4 && (obj->unkD | other->unkD)) {
                        effect = func_80018354();
                        if (effect) {
                            effect->unk0 = 1;
                            effect->unk2 = 0x1C;
                            effect->unk3 = 4;
                            effect->unkC = 4;
                            effect->x.h.i = other->x.h.i;
                            effect->y.h.i = other->y.h.i;
                            effect->z.h.i = other->z.h.i;
                        }
                    }
                }
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
                other->unk2E = ~facing & 1;
            }
        }
        D_1F80019E = 0;
    }
}

s32 func_80050AD0(Obj *obj, Obj *other);

/* Apply the contact reaction and restore the player on a marked hit. */
void func_8011FEE4(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        if (func_80050AD0(obj, other)) {
            if (!(other->unk0 & 2)) {
                u16 facing;

                other->unk0 = 6;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                other->unk2E = facing & 1;
            }
            if (other->unk6A == 2) {
                D_800A5398.unk0 = 1;
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
            }
            other->unk6A = 0;
        }
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8011FFAC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80120278);

/* Select the contact reaction and clear the scratchpad contact flag. */
void func_801204C4(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051090(obj, other);

    if (hit != 0) {
        u8 mode = obj->unkAC;

        if (mode == 1 && hit == mode) {
            if (other->unk0 == 5) {
                s32 x = obj->unk40->h.i;
                s32 otherX = other->unk40->h.i;

                if (otherX < x) {
                    obj->unkBE = 8;
                    obj->unkB0 = 1;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -1;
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
        }
        D_1F80019E = 0;
    }
}

/* On contact, reset the object and record the other participant. */
void func_80120598(Obj *obj, Obj *other) {
    if ((s16)func_80059514((u8 *)obj, (u8 *)other)) {
        obj->unk9E = 4;
        obj->unkB8 = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        other->unkA7 = 1;
        D_1F8003C0 = other;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80120608);

extern u16 *D_1F800278;
u16 *func_80042610(s16, u8);
s16 func_80043740(void *, s32, s32, s32);

/* Select the collision stream and probe using the supplied mode and flag. */
s16 func_80120778(Obj *obj, s16 x, s16 y, s32 flag, u8 mode) {
    D_1F800278 = func_80042610(x, mode);
    return (s16)func_80043740(obj, x, y, (s16)((mode << 8) | (flag & 1)));
}

s16 func_80043B3C(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 func_80120814(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    return func_80043B3C(obj, column, (s16)y);
}

s16 func_80044B0C(void *, s32, s32, s32);

/* Select the collision stream and pass its mode to the probe. */
s16 func_80120884(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    /* The explicit mask keeps GCC from sharing the first call's byte conversion. */
    return func_80044B0C(obj, column, (s16)y, mode & 0xFF);
}

s16 func_8004339C(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 func_80120904(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    return func_8004339C(obj, column, (s16)y);
}

s16 func_800443CC(void *, s32, s32);

/* Select the collision stream and run the probe. */
s16 func_80120974(void *obj, s32 x, s32 y, s32 mode) {
    s16 column = (s16)x;
    D_1F800278 = func_80042610(column, (u8)mode);
    return func_800443CC(obj, column, (s16)y);
}

/* Carry the object by the platform displacement after a successful probe. */
void func_801209E4(Obj *obj, Obj *other) {
    s16 x, y;

    if (obj->unk0 == 7 || (obj->unk9C & 1)) return;
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) return;
    if ((u16)(obj->unk40->h.i - other->unk40->h.i + other->unk6C) >= other->unk6E) return;
    if ((u16)(obj->y.h.i - other->y.h.i + other->unk70) >= other->unk72) return;
    x = obj->unk40->h.i - (other->unk40->h.i - other->unk6C);
    y = obj->y.h.i - (other->y.h.i + (other->unk72 - other->unk70));
    y += obj->unk72;
    y -= obj->unk70;
    if (func_80120904(obj, x, y, other->unk3)) {
        obj->unk69 = 1;
        obj->unk40->h.i += other->unk7C;
        obj->y.h.i += other->unk7E;
        obj->y.h.frac = 0;
        D_1F80019E = 0;
    }
}

/* Move both objects into reaction step 5 when a type-0x21 object overlaps its peer. */
void func_80120B3C(Obj *obj, Obj *other) {
    if (obj->unk2 != 0x21 || obj == other || other->unk0 == 2 ||
        obj->unk0 == 2 || obj->unk9A == 0) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i +
              (other->unk6C + (obj->unk6E - obj->unk6C))) > other->unk6E + obj->unk6E) {
        return;
    }
    if ((u16)(obj->y.h.i - other->y.h.i +
              (other->unk70 + (obj->unk72 - obj->unk70))) > obj->unk72 + other->unk72) {
        return;
    }
    other->unk0 = 2;
    other->unk4 = 2;
    other->unk5 = 5;
    other->unk6 = 0;
    obj->unk0 = 2;
    obj->unk4 = 2;
    obj->unk5 = 5;
    obj->unk6 = 0;
    D_1F80019E = 0;
}

extern s32 func_80056284(Obj *obj, Obj *other);

/* Run the object-pair check except for objects of type 0x1C. */
void func_80120C78(Obj *obj, Obj *other) {
    if (obj->unk2 != 0x1C) {
        func_80056284(obj, other);
    }
}

/* Test the facing-side limit and snap to it for small overshoots. */
s32 func_80120CA8(Obj *obj) {
    s16 *bounds = (s16 *)&obj->unkB4;

    if ((obj->unk3 & 0x7F) == 0) {
        Obj *parent = obj->unk90;

        if (obj->unk2E & 1) {
            bounds[4] = parent->x.h.i - parent->unk6C + 20;
        } else {
            bounds[5] = parent->x.h.i + (parent->unk6E - parent->unk6C) - 20;
        }
    }
    if (obj->unk2E & 1) {
        if (obj->x.h.i < bounds[4]) {
            if ((s16)(bounds[4] - obj->x.h.i) < 5) {
                obj->unk40->h.i = bounds[4];
            }
            return 1;
        }
    } else if (obj->x.h.i > bounds[5]) {
        if ((s16)(obj->x.h.i - bounds[5]) < 5) {
            obj->unk40->h.i = bounds[5];
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80120D9C);

extern void *D_8012DDA4[];

static inline s32 x09_CheckStep(Obj *obj) {
    if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk69 = 0;
        return 1;
    }
    return 0;
}

/* Start the movement script and apply its Y step if the path is clear. */
void func_80121070(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk0 = 1;
        obj->unk6A = 1;
        obj->unk20 = 60;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8012DDA4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk1) obj->unk6++;
        break;
    case 2:
        if (obj->unk1) {
            obj->unk6 = 0;
            obj->unk5++;
            if (!x09_CheckStep(obj)) func_800226B0(obj);
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_801211A0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80121410);

extern u8 D_8012A61C[];

/* Pick the next timed action based on camera range and the progress flag. */
void func_801217F0(Obj *obj) {
    s16 kind = obj->unkB4;
    s32 mismatch;
    s32 inRange;
    Fix32 *x;

    if (kind == 3) {
        mismatch = 0;
    } else {
        mismatch = kind != D_8009C619;
    }
    if (mismatch) {
        obj->unk5 = 3;
        goto reset;
    }
    if (obj->unk20 != 0) {
        return;
    }
    x = obj->unk40;
    obj->unk20 = 180;
    if (!((u16)(*(u16 *)0x1F80016A - (u16)x->h.i + 100) < 241)) {
        inRange = 0;
    } else {
        inRange = (u16)(*(u16 *)0x1F80016E - (u16)obj->y.h.i + 80) < 201;
    }
    if (inRange) {
        if (D_8012A61C[func_80022570() & 7] != 0) {
            return;
        }
        obj->unk5 = 7;
    } else {
        if (D_8012A61C[func_80022570() & 7] != 0) {
            return;
        }
        obj->unk5 = 2;
    }
reset:
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80121900);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80121CF0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_8012224C);

extern void *D_8012DDEC[];

/* Play the animation and wait 120 ticks before changing modes. */
void func_801225D8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB4 = 3;
        obj->unk6A = 1;
        obj->unk28 = D_80077214;
        *(s16 *)&obj->unkAC = 18;
        obj->unk6++;
        obj->unk24 = D_8012DDEC[0];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022A50(obj)) {
            obj->unk20 = 120;
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk20 == 0) {
            obj->unk5 = 3;
            obj->unk6 = 0;
        }
        break;
    }
    if (obj->unk1) {
        s32 hit;

        if (obj->unk69 == 1) {
            obj->unk69 = 0;
            hit = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk69 = 0;
            hit = 1;
        } else {
            hit = 0;
        }
        if (!hit) func_800226B0(obj);
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80122734);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80122B6C);

/* Accelerate vertically up to the speed limit and spin by facing direction. */
void func_8012302C(Obj *obj) {
    s32 type = obj->unk6;

    switch (type) {
    case 0:
        type = 2;
        obj->unk0 = type;
        obj->unkA = type;
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk8C = 0;
        obj->unk88 = 0;
        obj->unk84 = 0;
        *(s16 *)&obj->unkAC = 0;
        obj->unk2E &= 1;
        obj->unk6++;
        obj->unk24 = D_8012DDA4[0];
        func_800229FC(obj);
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 64;
        if (obj->unk82 > 1024) obj->unk82 = 1024;
        obj->y.w += obj->unk82 << 8;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 0xFF;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 0xFF;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80123168);

/* Advance the animation while substate 6 is zero. */
void func_80123870(Obj *obj) {
    if (obj->unk6 == 0) {
        func_80022A50(obj);
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_801238A0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80123A14);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80123C18);

/* Lower the object, wait, then raise it and reset its active state. */
void func_80123FB4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unkA7 == 1) {
            obj->unk34 += 28 << 16;
            func_80116814(obj);
        } else {
            obj->x.w = obj->unk30;
            obj->y.w = obj->unk34 + (28 << 16);
            obj->z.w = obj->unk38;
        }
        obj->unk20 = 1200;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk0 = 5;
            obj->unk20 = 56;
            obj->unk6++;
            if (obj->unkA7 == 1) {
                func_80116814(obj);
            }
        }
        break;
    case 2:
        func_80022E44(obj);
        if (obj->unkA7 == 1) {
            obj->unk34 -= 0x8000;
            func_80116814(obj);
        } else {
            obj->y.w -= 0x8000;
        }
        if (--obj->unk20 == -1) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk0 = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_event", func_80124148);
