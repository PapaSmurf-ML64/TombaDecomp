#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80115930);

void func_80115930(Obj *obj);

/* Run the object update. */
void func_80115E38(Obj *obj) {
    func_80115930(obj);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80115E58);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801166B4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011687C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80116C78);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011700C);

extern void *D_80130FE4[];

/* Initialize the sprite and its layer, then update or release it. */
void func_80117404(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk1E = 12;
        obj->unkD = 0x80;
        model = D_1F8002D4[0];
        animation = D_80130FE4[0];
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        obj->unkF = 4;
        break;
    }
    case 1:
        if (func_80022E44(obj) != 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801174D8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80117768);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801178A8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80117A30);

void func_80117A30(Obj *obj);

/* Set the bounds and save the starting coordinates, then animate and update. */
void func_80117DC8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk69 = 0;
        obj->unk6A = 0;
        obj->unk30 = obj->unk40->w;
        obj->unk34 = obj->y.w;
        break;
    case 1:
        func_80022E44(obj);
        func_80117A30(obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80117E90);

/* Move down in the subtype's camera range, then play a sound. */
void func_80118024(Obj *obj) {
    u8 state = obj->unk6;
    u8 *busy;

    switch (state) {
    case 0:
        if (*(s16 *)0x1F800172 == 90 && *(s16 *)0x1F80016E >= -84) {
            busy = &D_8009BCA7;
            if (*busy) {
                break;
            }
            if (obj->unk3 == 0) {
                if ((u32)(*(u16 *)0x1F80016A - 1675) > 68) {
                    break;
                }
            } else if ((u32)(*(u16 *)0x1F80016A - 2739) > 68) {
                break;
            }
            obj->unk6 = state + 1;
            obj->unk20 = 16;
            D_8009C26E = 0;
            *busy = 1;
            D_8009BCA0.unk0 = 1;
            D_8009BCA0.unk6 = 1;
        }
        break;
    case 1:
        obj->y.h.i += 3;
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk6 = state + 1;
        func_8001FFE8(0xA3);
        break;
    }
}

extern u8 D_8009BCC0;

/* Update the moving object and run the delayed sound for subtype 1. */
void func_8011817C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0x400;
        obj->unk8C = 0;
        obj->unk0 = 2;
        break;
    case 1:
        func_80022C08(obj, 0x80);
        if (!(D_8009C62B & 0x20) && obj->unkC) {
            switch (obj->unk3) {
            case 1:
                switch (obj->unk5) {
                case 0:
                    if (D_8009BCC0 == 1) {
                        obj->unk5++;
                        obj->unk20 = 16;
                    }
                    break;
                case 1:
                    obj->y.h.i += 3;
                    if (--obj->unk20 == -1) {
                        obj->unk5++;
                    }
                    break;
                case 2:
                    obj->unk5++;
                    func_8001FFE8(0xA3);
                    break;
                }
                if (obj->unk5) {
                    break;
                }
                /* fall through */
            case 0:
                func_80118024(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Initialize the object bounds by variant, then update or release it. */
void func_80118334(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 variant = obj->unkC;

        obj->unk4 = state + 1;
        if (variant == 0) {
            s16 *height = &obj->y.h.i;
            s32 y = *height;
            volatile Obj *bounds = obj;

            bounds->unk6C = 16;
            bounds->unk6E = 32;
            bounds->unk70 = 432;
            bounds->unk72 = 432;
            bounds->unk38 = 400;
            bounds->unk68 = 0;
            obj->unk34 = y - 24;
        } else {
            obj->unk0 = 2;
        }
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        break;
    }
    case 1:
        func_80022D3C(obj, 64);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011840C);

/* Adjust angular speed by the signed offset or slow it toward zero. */
void func_801186C4(Obj *obj) {
    obj->unk2E = 2;
    if (obj->unk69) {
        obj->unk69 = 0;
        if ((u16)(obj->unk7C + 8) < 16) {
            obj->unk2E = 2;
        } else {
            obj->unk2E = 0;
            if (obj->unk7C <= 0) {
                obj->unk2E = 1;
            }
        }
    }
    switch (obj->unk2E) {
    case 0:
        obj->unk80 += obj->unk7C >> 1;
        if (obj->unk80 > 0xC00) {
            obj->unk80 = 0xC00;
        }
        break;
    case 1:
        obj->unk80 += obj->unk7C >> 1;
        if (obj->unk80 < -0xC00) {
            obj->unk80 = -0xC00;
        }
        break;
    case 2:
        if (obj->unk80) {
            if (obj->unk80 > 0) {
                obj->unk80 -= 16;
                if (obj->unk80 < 0) {
                    obj->unk80 = 0;
                }
            } else {
                obj->unk80 += 16;
                if (obj->unk80 > 0) {
                    obj->unk80 = 0;
                }
            }
        }
        break;
    }
    obj->unk38 += obj->unk80;
    obj->unk8C = (obj->unk38 >> 8) & 0xFFF;
}

extern s16 D_8012E5A4[][2];

/* Initialize the bounds and select driven or constant rotation. */
void func_80118830(Obj *obj) {
    u8 state = obj->unk4;
    s16 *bounds;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        bounds = D_8012E5A4[obj->unk3];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk80 = 0;
        obj->unk38 = 0;
        obj->unk7C = 0;
        obj->unk6C = *bounds;
        obj->unk70 = *bounds++;
        obj->unk6E = *bounds;
        obj->unk72 = *bounds;
        if (D_8009BCA0.unk2A == 7) {
            D_8009C62B |= 0x40;
        }
        break;
    case 1:
        func_80022C08(obj, 0x88);
        if (D_8009C62B & 0x40) {
            func_801186C4(obj);
        } else if (obj->unk3 < 2) {
            obj->unk8C = (obj->unk8C - 2) & 0xFFF;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80118998);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80118C48);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80118DBC);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80119124);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801192A8);

extern void *D_80131010[];
extern void (*D_8012E5B8[])(Obj *);

/* Initialize the sprite and run its subtype handler on each update. */
void func_80119410(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk69 = 0;
        obj->unk1E = 12;
        obj->unkD = 0;
        obj->unk24 = D_80131010[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 == 3) {
            obj->unk1 = 1;
            func_80018C8C(obj);
        } else {
            func_80022E44(obj);
        }
        D_8012E5B8[obj->unk3](obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Return immediately. */
void func_80119528(void) {
}

/* Position the object relative to its parent. */
void func_80119530(Obj *obj) {
    obj->unk0 = 2;
    obj->unk1 = obj->unk90->unk1;
    obj->x.w = obj->unk90->x.w + obj->unk30;
    obj->y.w = obj->unk90->y.w + obj->unk34;
}


/* Check player overlap while the event is active and the player can interact. */
s32 func_80119574(Obj *obj) {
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

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80119688);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80119818);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80119AC8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80119EC0);

extern u8 D_8009C3E0;
void func_80119EC0(Obj *obj);

/* Initialize subtype bounds and start the action on contact or a camera trigger. */
void func_8011A0A4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009C3E0) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unk69 = 0;
        obj->unk6B = 0;
        obj->unk98 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk34 = obj->y.h.i;
        obj->unk8C = obj->unk2E << 5;
        if (obj->unk3 == 0) {
            obj->unk0 = 2;
        } else if (obj->unk3 == 1) {
            obj->unk6C = 14;
            obj->unk6E = 22;
            obj->unk70 = 4;
            obj->unk72 = 8;
        } else {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 4;
            obj->unk72 = 8;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk69 == 1) {
            obj->unk98 = 1;
            obj->unk6B = 1;
        }
        obj->unk69 = 0;
        if (obj->unk98) {
            func_80119EC0(obj);
        }
        if (obj->unk3 == 1 && !obj->unk98 && D_1F80016A > 3200 && D_1F80016E >= -39) {
            obj->unk98 = 1;
            obj->unk6B = 1;
            func_80119EC0(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Initialize the object’s position and rotation, update it, or release it. */
void func_8011A270(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 next;

        if (D_8009C62B & 0x40) {
            obj->y.h.i += 160;
        }
        next = obj->unk4;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk4 = next + 1;
        break;
    }
    case 1:
        func_80022C08(obj, 0x80);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011A328);

/* NONMATCHING notes: 16/70 words differ solely in the object pointer register with camera locals and an ordered animation store. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011A538);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011A650);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011AAF4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011ADC0);

extern Obj *D_8009E454;

/* Position the object at its rotated offset from the reference object. */
void func_8011AFCC(Obj *obj) {
    s32 angle = ((u32)D_8009E454->unk8C + 0x400) & 0xFFF;
    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
    s32 sine = rsin(angle);
    s32 y = sine * (s16)obj->unkBA;
    Obj *reference = D_8009E454;

    obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011B07C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011B1CC);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011BA78);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011BD20);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011BFF8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011C914);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011CD70);

s32 func_80052624(u8 *, u8 *);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011CF54);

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

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011D320);

/* NONMATCHING notes: 33/43 words differ. GCC folds the first case into the subtype dispatch and reloads the arguments differently. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011DC04);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011DCB0);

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

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011E37C);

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

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011E964);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011F884);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011FA14);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011FC7C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8011FFA8);

/* Run the hit reaction when the object is within the target bounds and radius. */
void func_801202E0(Obj *obj, Obj *other) {
    if ((u16)((u16)obj->unk44->h.i - (u16)other->unk44->h.i + 45) < 91) {
        s32 dx = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;

        if ((u16)(other->unk6C + dx) <= other->unk6E) {
            s32 dy = (u16)obj->y.h.i - (u16)other->y.h.i;

            if ((u16)(other->unk70 + dy) <= other->unk72) {
                s32 x = (s16)dx;
                s32 y = (s16)dy;
                s32 distance = SquareRoot0((u32)(x * x) + (u32)(y * y));

                if (distance <= other->unk6C) {
                    func_800508E4((u8 *)obj, (u8 *)other);
                }
            }
        }
    }
}

extern s32 func_80056284(Obj *obj, Obj *other);

/* Clear the scratch counter when the object-pair check succeeds. */
void func_801203D4(Obj *obj, Obj *other) {
    if (func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80120404);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801205F4);

extern s16 D_8012E618[];

/* Check the height-dependent contact bounds and copy the facing bit on a hit. */
void func_80120710(Obj *obj, Obj *other) {
    s16 height;
    s32 dy;
    s32 distance;
    s16 dx;
    s16 *offset;

    if (other->unk0 & 4) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    distance = dy + ((u16)other->unk70 + (u16)obj->unk70);
    if ((u16)distance > obj->unk72 + other->unk72) {
        return;
    }
    height = -dy - 24;
    offset = D_8012E618;
    if (height < 0) {
        height = 0;
    }
    distance = (u16)offset[height >> 3];
    dx = obj->unk40->h.i - (other->unk40->h.i + distance) +
         (other->unk6C + obj->unk6C);
    if ((u16)dx <= other->unk6E + obj->unk6E) {
        if (func_800508E4((u8 *)obj, (u8 *)other)) {
            other->unk2E = obj->unk2E & 1;
        }
        D_1F80019E = 0;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80120854);

/* NONMATCHING notes: 33/43 words differ in subtype dispatch and argument reloads, as in func_8011DC04. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80120CB4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80120D60);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80120ECC);

void func_8012124C(Obj *);
void func_80121390(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_801211D8(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_8012124C(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121390(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012124C);

/* Copy the parent’s low rotation byte into the object. */
void func_80121390(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80121418(Obj *);
void func_8012184C(Obj *);
void func_801219C8(Obj *);

/* Update the object and propagate its substate to the two distinct child parts. */
void func_801213A4(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_80121418(obj);
        part = obj->unk94;
        func_8012184C(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_801219C8(part);
        part->unk6 = obj->unk6;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80121418);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012184C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801219C8);

void func_80121B98(Obj *);
void func_80121E4C(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_80121B24(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_80121B98(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121E4C(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80121B98);

/* Copy the parent’s low rotation byte into the object. */
void func_80121E4C(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80121ED4(Obj *);

/* Run the same update on the object and both child parts. */
void func_80121E60(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;

        func_80121ED4(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121ED4(part);
            part->unk6 = obj->unk6;
        }
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80121ED4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80122268);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801223F0);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80122650);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801227E8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80122A28);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80123038);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801231EC);

/* Check the ground below the object and probe both sides while in range. */
s32 func_801233D8(Obj *obj) {
    if (obj->unk69 == 1) {
        return 1;
    }
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 18)) {
        obj->unk69 = 0;
        return 1;
    }
    if (obj->y.h.i > D_800A38EA + 120) {
        return 1;
    }
    if (!func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i, 1)) {
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i, 0);
    }
    return 0;
}

/* Adjust horizontal speed according to the subtype and motion flags. */
void func_801234AC(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        switch (obj->unk7C & 3) {
        case 0:
            obj->unk80 += 8;
            if (obj->unk80 > 0x180) {
                obj->unk80 = 0x180;
            }
            break;
        case 1:
            goto slow;
        case 2:
            obj->unk80 += 8;
            if (obj->unk80 > 0x80) {
                obj->unk80 = 0x80;
            }
            break;
        case 3:
            obj->unk80 -= 8;
            if (obj->unk80 < 0x40) {
                obj->unk80 = 0x40;
            }
            break;
        }
        break;
    case 1:
        switch (obj->unk7C & 3) {
        case 0:
            obj->unk80 += 8;
            if (obj->unk80 > 0x280) {
                obj->unk80 = 0x280;
            }
            break;
        case 1:
        slow:
            obj->unk80 -= 8;
            if (obj->unk80 < 0) {
                obj->unk80 = 0;
            }
            break;
        case 2:
            obj->unk80 += 8;
            if (obj->unk80 > 0x1C0) {
                obj->unk80 = 0x1C0;
            }
            break;
        case 3:
            obj->unk80 -= 8;
            if (obj->unk80 < 0x100) {
                obj->unk80 = 0x100;
            }
            break;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80123690);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80123D20);

/* Animate the falling sprite and rotate it according to its facing. */
void func_8012422C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk82 = -0x400;
        obj->unk28 = D_8007722C;
        *(s16 *)&obj->unkAC = 4;
        obj->unk8C = 0;
        obj->unk2E &= 1;
        obj->unk6++;
        obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[4];
        func_800229FC(obj);
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 0x40;
        if (obj->unk82 > 0x400) {
            obj->unk82 = 0x400;
        }
        obj->y.w += obj->unk82 * 256;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 0xFF;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 0xFF;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80124360);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801246CC);

extern SBoxAttr D_8012E6D0[];
extern u8 D_800A53A7;

/* Initialize bounds and select the first animation frame. */
void func_80124E00(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_8012E6D0[obj->unk3].box[0];
    obj->unk6E = D_8012E6D0[obj->unk3].box[1];
    obj->unk70 = D_8012E6D0[obj->unk3].box[2];
    obj->unk72 = D_8012E6D0[obj->unk3].box[3];
    obj->unk1E = D_8012E6D0[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E6D0[obj->unk3].idx];
    func_800229FC(obj);
    obj->unk24 = D_8012E6D0[obj->unk3].anims[0];
    func_80022A24(obj, 0);
    flags = obj->unk1C;
    obj->unkA = 2;
    state = obj->unk4;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C = flags | 0x80;
    layer = D_800A53A7;
    obj->unk4 = state + 1;
    obj->unkF = layer + 1;
}

void func_801246CC(Obj *obj);

/* Check for the alternate event trigger. */
static inline s32 hasEventTrigger(void) {
    return D_8009BCA8 == 1 && D_8009BCA9 == 0x9F;
}

/* Run the variant 0x28 interaction and animate active objects. */
void func_80124F70(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80124E00(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 0x28) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68 || hasEventTrigger()) {
                    obj->unk5++;
                }
                break;
            case 1:
                func_801246CC(obj);
                break;
            }
        }
        if (obj->unk24 && obj->unk0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_8012E6E4[];

/* Select the animation and its starting frame for the object subtype. */
void func_801250CC(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_8012E6E4[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80125120);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801252D4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801257D4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80125BF4);

void func_80125120(Obj *obj);
void func_80125BF4(Obj *obj);
void func_801252D4(Obj *obj);
void func_801257D4(Obj *obj);

/* Dispatch the current substate, then advance the animation. */
inline void func_801261C0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80125120(obj);
        break;
    case 1:
        func_80125BF4(obj);
        break;
    case 2:
        func_801252D4(obj);
        break;
    case 3:
        func_801257D4(obj);
        break;
    }
    func_80022A50(obj);
}

extern SBoxAttr D_8012E6DC[];

/* Initialize bounds and animation and offset the layer from the player. */
void func_80126268(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_8012E6DC[obj->unk3].box[0];
    obj->unk6E = D_8012E6DC[obj->unk3].box[1];
    obj->unk70 = D_8012E6DC[obj->unk3].box[2];
    obj->unk72 = D_8012E6DC[obj->unk3].box[3];
    obj->unk1E = D_8012E6DC[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E6DC[obj->unk3].idx];
    obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
    func_800229FC(obj);
    flags = obj->unk1C;
    obj->unkA = 2;
    state = obj->unk4;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C = flags | 0x80;
    layer = D_800A53A7;
    obj->unk4 = state + 1;
    obj->unkF = layer + 10;
}

/* Initialize, update the animation and substate, or release the object. */
void func_801263CC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80126268(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_801261C0(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801264F8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012668C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80126E98);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80127128);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012741C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012787C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80127A84);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80128098);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80128368);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_801284E4);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80128AF8);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012929C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80129984);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80129E04);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_80129F68);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012AA08);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012ABE0);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012AD64);

extern void *D_80131678;

/* Lock control, play animation 5 and wait for the dialogue task. */
static inline void x10Dialogue(Obj *obj, s32 message, s32 advanceFirst) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        func_80022474(obj);
        D_800A539C = 5;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        *(s16 *)&obj->unkAC = 5;
        obj->unk24 = D_80131678;
        func_800229FC(obj);
        obj->unk90 = func_800307AC(2, message, &obj->x);
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (advanceFirst) {
                obj->unk6++;
            }
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            if (!advanceFirst) {
                obj->unk6++;
            }
        }
        break;
    case 2:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Run dialogue 7. */
void func_8012B104(Obj *obj) {
    x10Dialogue(obj, 7, 0);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012B244);

/* Run dialogue 10. */
void func_8012B3FC(Obj *obj) {
    x10Dialogue(obj, 10, 1);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012B540);

/* Run dialogue 40. */
void func_8012B8CC(Obj *obj) {
    x10Dialogue(obj, 40, 0);
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012BA0C);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012BBC0);

extern void *D_80131710;

/* Start the contact sequence, wait for its child, and reset for the next contact. */
void func_8012BE70(Obj *obj) {
    u8 substate = obj->unk6;

    switch (substate) {
    case 0: {
        obj->unk68 = 0;
        obj->unk6 = *(volatile u8 *)&obj->unk6 + 1;
        break;
    }
    case 1:
        if (obj->unk68 == 0) {
            break;
        }
        obj->unk6++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 2, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = 31;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = D_80131710;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            u8 next;
            void *animation;

            obj->unk90->unk4 = 3;
            D_800A539C = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A539D = 0;
            D_800A539E = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 31;
            next = obj->unk6;
            animation = D_80131710;
            obj->unk24 = animation;
            obj->unk6 = next + 1;
        }
        break;
    case 3:
        obj->unk6B = func_80022570() & 1;
        obj->unk6 = 0;
        break;
    }
}

extern void *D_8013170C;

/* Start the contact sequence, wait for its child, and reset for the next contact. */
void func_8012C008(Obj *obj) {
    u8 substate = obj->unk6;

    switch (substate) {
    case 0: {
        obj->unk68 = 0;
        obj->unk6 = *(volatile u8 *)&obj->unk6 + 1;
        break;
    }
    case 1:
        if (obj->unk68 == 0) {
            break;
        }
        obj->unk6++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 3, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = 31;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = D_80131710;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            u8 next;
            void *animation;

            obj->unk90->unk4 = 3;
            D_800A539C = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A539D = 0;
            D_800A539E = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 30;
            next = obj->unk6;
            animation = D_8013170C;
            obj->unk24 = animation;
            obj->unk6 = next + 1;
        }
        break;
    case 3:
        obj->unk6B = func_80022570() & 1;
        obj->unk6 = 0;
        break;
    }
}

extern void *D_80131694[];

/* Initialize the contact object and run one of its two random sequences. */
void func_8012C1A0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6B = func_80022570() & 1;
        obj->unk0 = 3;
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 32;
        obj->unk72 = 58;
        obj->unk1E = 1;
        *(s16 *)&obj->unkAC = 30;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_80131694[*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        func_80022E44(obj);
        switch (obj->unk6B) {
        case 0:
            func_8012BE70(obj);
            break;
        case 1:
            func_8012C008(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012C2EC);

void func_8012C2EC(Obj *obj);

/* Run the update for subtype 0 in area 0. */
void func_8012C4DC(Obj *obj) {
    if (obj->unk3 == 0 && D_8009BCCA == 0) {
        func_8012C2EC(obj);
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012C520);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012C6D8);

/* Return immediately. */
void func_8012C8E4(void) {
}

/* Set the object state to 3. */
void func_8012C8EC(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012C6D8(Obj *);

/* Initialize and advance the object, or close and release it. */
void func_8012C8F8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012C6D8(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Return immediately. */
void func_8012C990(void) {
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012C998);

/* Set the object state to 3. */
void func_8012CB6C(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012C998(Obj *);

/* Advance, run, close, or release the event object. */
void func_8012CB78(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        break;
    case 1:
        func_8012C998(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012CC04);

extern u8 D_8009C334;
void func_8012CC04(Obj *);

/* Wait for both progress conditions before activating the substate. */
void func_8012D14C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C113 == 1 && D_8009C334 == 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012CC04(obj);
        break;
    }
}

extern SBoxAttr D_8012E850[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012D1C0(Obj *obj) {
    obj->unk6C = D_8012E850[obj->unk3].box[0];
    obj->unk6E = D_8012E850[obj->unk3].box[1];
    obj->unk70 = D_8012E850[obj->unk3].box[2];
    obj->unk72 = D_8012E850[obj->unk3].box[3];
    obj->unk1E = D_8012E850[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E850[obj->unk3].idx];
    obj->unk24 = D_8012E850[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkD = 1;
    obj->unk8 = 0x780A;
    obj->unk0 = 3;
    obj->unk8C = 0;
    obj->unkF = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize, wait for the two progress flags, then run the active substate. */
void func_8012D330(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012D1C0(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (D_8009C113 == 1 && D_8009C334 == 0) {
                obj->unk5 = 1;
                obj->unk6 = 0;
            }
            break;
        case 1:
            func_8012CC04(obj);
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012D434);

extern u8 D_8009C1C3;

/* Start event 0xB7 and reset the player state after a 200-tick delay. */
void func_8012D648(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (!D_8009C1C3) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            D_800A539C = 5;
            D_800A539D = 100;
            D_800A539E = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA0.unk6 = 1;
            func_8001E220(0xB7, 0, 0);
            obj->unk8 = 200;
            obj->unk6++;
            break;
        case 1:
            if (--obj->unk8 <= 0) {
                obj->unk6 = 15;
            }
            break;
        case 2:
            break;
        case 15:
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA0.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
        break;
    }
}

/* Set the object state to 3. */
void func_8012D7A8(Obj *obj) {
    obj->unk4 = 3;
}

void func_8012D434(Obj *obj);

/* Initialize the task, update while the area is active, and release it. */
void func_8012D7B4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012D434(obj);
        obj->unk4++;
        break;
    case 1:
        if (D_8009BCA2) {
            func_8012D648(obj);
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern SpawnRecord *D_8012E8B4;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_8012D870(Obj *parent) {
    SpawnRecord *list = D_8012E8B4;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0x10;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                obj->unk2E = entry->facing;
                obj->unk3 = entry->subtype;
                obj->unkC = entry->unk1A;
                obj->x.h.i = entry->x;
                obj->y.h.i = entry->y;
                obj->z.h.i = entry->z;
                obj->unkB4 = entry->variant;
                obj->unkB8 = entry->unk10;
                obj->unkBA = entry->unk0E;
                obj->unk74 = entry->unk06;
                obj->unk76 = entry->unk08;
                obj->unk78 = entry->unk0A;
                obj->unk7A = entry->unk0C;
                obj->unk90 = parent;
            }
        }
    }
}

/* Spawn the actor group and hold the player in the event state for a timed interval. */
void func_8012DA48(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012D870(obj);
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
            case 1:
                if (--obj->unk8 <= 0) {
                    obj->unk6 = 15;
                }
                break;
            case 2:
                D_800A539C = 5;
                D_800A539D = 100;
                D_800A539E = 0;
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA0.unk6 = 1;
                func_8001E31C(0xB7, 0);
                obj->unk8 = 200;
                obj->unk6 = 1;
                break;
            case 15:
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
                D_8009BCA7 = 0;
                D_8009BCAA = 0;
                D_8009BCA0.unk6 = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern s16 D_8009BCAC, D_8009BCAE;

/* Reset the vertical position and camera offsets for the area entrance. */
void func_8012DBE8(Obj *input) {
    /* Keep the branch tests and shared position store in the retail registers. */
    register Obj *obj __asm__("$4") = input;
    register s32 area __asm__("$3") = D_8009BCCA;
    register s32 y __asm__("$2");

    {
        register s32 entrance __asm__("$2") = 1;
        if (area == entrance) {
            y = -234;
            goto reset;
        }
    }
    y = D_8009C62B;
    if (!(y &= 0x40)) {
        y = -952;
    } else {
        y = -80;
    }
reset:
    obj->y.w = y;
    D_8009BCAC = 0;
    D_8009BCAE = -64;
}

extern s16 D_800A5410;

/* Clamp the player height against the object and update the player substate. */
inline void func_8012DC38(Obj *obj) {
    Obj *player = &D_800A5398;

    switch (D_800A539D) {
    case 0x3E:
        if (D_800A53AE < obj->y.w) {
            D_800A53AE = obj->y.w;
            D_800A539D = 0x3D;
            D_800A539E = 0;
            D_800A5410 = obj->y.w;
        }
        break;
    case 2:
    case 13:
        {
            s32 height;
            s32 player_y = player->y.h.i;
            s32 y = obj->y.w;

            if (y < player_y) {
                player->y.h.i = y;
                height = obj->y.w;
                player->unk5 = 0x3D;
                player->unk6 = 0;
                player->unk78 = height;
            }
        }
        break;
    }
}

/* Set the object state to 3. */
inline void func_8012DCF4(Obj *obj) {
    obj->unk4 = 3;
}

/* Set the entrance height and camera offsets, then clamp the player until release. */
void func_8012DD00(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (D_8009BCCA == 1) {
            obj->y.w = -234;
        } else if (D_8009C62B & 0x40) {
            obj->y.w = -80;
        } else {
            obj->y.w = -952;
        }
        D_8009BCAC = 0;
        D_8009BCAE = -64;
        obj->unk4++;
        break;
    case 1:
        func_8012DC38(obj);
        break;
    case 2:
        func_8012DCF4(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Advance the state and clear both substates. */
void func_8012DE84(Obj *obj) {
    u8 state = obj->unk4;

    obj->unk5 = 0;
    obj->unk6 = 0;
    obj->unk4 = state + 1;
}

extern u8 D_8009C187;

/* Enter substate 1 when the progress flag is clear. */
void func_8012DE9C(Obj *obj) {
    if (D_8009C187 == 0) {
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10", func_8012DEC0);

void func_8012DEC0(Obj *obj);
/* Wait for the progress flag or run the active substate. */
inline void func_8012DFF8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C187 == 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_8012DEC0(obj);
        break;
    }
}

/* Set the object state to 3. */
inline void func_8012E058(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the event task, wait for the progress flag, or finish and release it. */
void func_8012E064(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        func_8012DFF8(obj);
        break;
    case 2:
        func_8012E058(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Keep the default halfword loads interleaved with the child stores. */
extern volatile u16 D_8012E8B8, D_8012E8BA, D_8012E8BC, D_8012E8BE, D_8012E8C0, D_8012E8C2;

/* Spawn a type-0x32 object from the overlay defaults and advance the spawner. */
void func_8012E138(Obj *o) {
    u8 *child = func_80018354();

    if (child != NULL) {
        child[0] = 3;
        child[2] = 0x32;
        *(u16 *)(child + 0x2E) = D_8012E8B8;
        child[3] = D_8012E8BA;
        child[0xC] = D_8012E8BC;
        *(u16 *)(child + 0x12) = D_8012E8BE;
        *(u16 *)(child + 0x16) = D_8012E8C0;
        *(u16 *)(child + 0x1A) = D_8012E8C2;
    }
    o->unk4++;
    o->unk5 = 0;
    o->unk6 = 0;
}

/* Return immediately. */
void func_8012E1EC(void) {
}

/* Set the object state to 3. */
void func_8012E1F4(Obj *obj) {
    obj->unk4 = 3;
}

/* Preserve the halfword loads for the child defaults, including the byte fields. */
extern volatile u16 D_8012E8B8, D_8012E8BA, D_8012E8BC;
extern volatile u16 D_8012E8BE, D_8012E8C0, D_8012E8C2;

/* Spawn the configured child and advance the spawner. */
void func_8012E200(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        volatile Obj *child = func_80018354();
        u8 state;

        if (child != NULL) {
            child->unk0 = 3;
            child->unk2 = 0x32;
            child->unk2E = D_8012E8B8;
            child->unk3 = D_8012E8BA;
            child->unkC = D_8012E8BC;
            child->x.h.i = D_8012E8BE;
            child->y.h.i = D_8012E8C0;
            child->z.h.i = D_8012E8C2;
        }
        state = obj->unk4;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk4 = state + 1;
        break;
    }
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
