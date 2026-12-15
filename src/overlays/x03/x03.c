#include "common.h"
#include "agentS_obj.h"

extern s32 func_80056284(Obj *obj, Obj *other);
s32 func_80052558(u8 *, u8 *);
s32 func_80052624(u8 *, u8 *);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801167E4);

void func_801167E4(Obj *obj);

/* Run the object update. */
void func_80117114(Obj *obj) {
    func_801167E4(obj);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80117134);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801175D4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801178B8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80117C4C);

extern void *D_80138254[];

/* Select the sprite animation by subtype and progress, then update or release it. */
void func_80118044(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 state;
        s32 subtype;

        if (D_8009C62B & 2) {
            obj->unk3 += 2;
        }
        state = ((volatile Obj *)obj)->unk4;
        ((volatile Obj *)obj)->unk1E = 8;
        subtype = obj->unk3;
        obj->unkD = 0;
        ((volatile Obj *)obj)->unk4 = state + 1;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_80138254[subtype];
        func_800229FC(obj);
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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80118148);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011828C);

extern void *D_8013827C[];

/* Initialize the subtype animation, update the sprite, or release it. */
void func_8011845C(u8 *obj) {
    u8 state = obj[4];
    u8 index;
    u32 model;

    switch (state) {
    case 0:
        obj[4] = state + 1;
        *(s16 *)(obj + 0x1E) = 9;
        index = obj[0xC];
        obj[0xD] = 0;
        model = *(u32 *)0x1F8002D4;
        *(u32 *)(obj + 0x3C) = model;
        *(void **)(obj + 0x24) = D_8013827C[index];
        func_800229FC((Obj *)obj);
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80118514);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80118720);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80118A48);

extern void *D_8013828C[];

/* Set up and update the sprite while its event flag allows it. */
void func_80118B88(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C62B & 4) {
            obj->unk4 = 3;
        } else {
            u32 model;
            void *animation;

            obj->unk4 = state + 1;
            obj->unk1E = 14;
            obj->unkD = 0x81;
            obj->unk8 = 0x7C0E;
            model = D_1F8002D4[0];
            animation = D_8013828C[0];
            obj->unk3C = model;
            obj->unk24 = animation;
            func_800229FC(obj);
        }
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80118C7C);

/* Reset motion and record the object’s position relative to its parent. */
void func_80118F9C(Obj *obj) {
    u8 unused[0x48]; /* Preserve the original stack frame. */
    Obj *parent = obj->unk90;

    obj->unk0 = 2;
    obj->unk84 = 0;
    obj->unk88 = 0;
    obj->unk8C = 0;
    obj->unk7C = 0;
    if (parent != NULL) {
        obj->unk30 = (s32)((u32)obj->x.w - (u32)parent->x.w);
        obj->unk34 = (s32)((u32)obj->y.w - (u32)parent->y.w);
        obj->unk38 = (s32)((u32)obj->z.w - (u32)parent->z.w);
        if (obj->unk94 == NULL) {
            obj->unk6C = 20;
            obj->unk6E = 40;
            obj->unk70 = 15;
            obj->unk72 = 30;
            obj->unk0 = 1;
        }
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80119038);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80119158);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801192E0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80119894);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80119A14);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80119BC4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011A124);

extern u8 D_80134DBC[][3];
void func_8011A124(Obj *obj);

/* Set bounds from the subtype table and clear the hit flag after each update. */
void func_8011A318(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = D_80134DBC[obj->unk3][0];
        obj->unk6E = D_80134DBC[obj->unk3][1];
        obj->unk72 = obj->unk70 = D_80134DBC[obj->unk3][2];
        break;
    case 1:
        func_80022E44(obj);
        func_8011A124(obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Trigger a diminishing rotation on contact and reset after the final swing. */
void func_8011A408(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        /* fall through */
    case 1:
        if (obj->unk68) {
            obj->unk80 = 0x800;
            obj->unk74 = 0x800;
            obj->unk7C = -0x200;
            obj->unk20 = 4;
            obj->unk5++;
        }
        break;
    case 2:
        if (obj->unk68) {
            if (obj->unk20 < 2) {
                obj->unk5 = 0;
            }
            break;
        }
        if (obj->unk2E & 1) {
            obj->unk8C += obj->unk80 >> 4;
        } else {
            obj->unk8C -= obj->unk80 >> 4;
        }
        obj->unk8C &= 0xFFF;
        obj->unk80 += obj->unk7C;
        if (obj->unk80 == obj->unk74) {
            if (--obj->unk20 == 0) {
                obj->unk5++;
            } else {
                obj->unk7C *= -1;
                obj->unk80 -= 0x100;
                obj->unk7C += 0x40;
                obj->unk74 = obj->unk80;
            }
        } else if (obj->unk80 == -obj->unk74) {
            obj->unk7C *= -1;
        }
        break;
    case 3:
        obj->unk5 = 0;
        obj->unk8C = 0;
        break;
    }
}

/* Set the bounds and update the swing before clearing the contact flag. */
void func_8011A5C0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 13;
        obj->unk6E = 28;
        obj->unk70 = 0;
        obj->unk72 = 46;
        obj->unk68 = 0;
        break;
    case 1:
        func_80022E44(obj);
        func_8011A408(obj);
        obj->unk68 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011A674);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011A7B0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011A8D8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011AA44);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011ABC0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011AD84);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011B018);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011B3A0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011B728);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011BB4C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011BDC0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011BFDC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011C174);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011C3CC);

/* Check player overlap while the event is active and the player can interact. */
s32 func_8011C648(Obj *obj) {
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

extern u8 D_8009BCA6, D_8009C276;

/* Run the timed transition and activate two linked objects at full scale. */
void func_8011C75C(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->unk40)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk74 += 128;
        if (obj->unk74 > 4096) {
            child = obj->unk94;
            obj->unk74 = 4096;
            obj->unk20 = 30;
            obj->unk0 = 1;
            obj->unk6++;
            child->unk6A = 1;
            child = child->unk94;
            child->unk6A = 1;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A38BB = 6;
            D_8009C276 = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011C8EC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011CB9C);

/* Return immediately. */
void func_8011CF94(void) {
}

extern Obj *D_8009E454;
extern u8 D_8009C12B, D_8009C62A;

/* Select the object's starting state from the current area and progress. */
void func_8011CF9C(Obj *obj) {
    s32 area = D_8009BCA0.unk2A;
    u8 *trigger;

    D_8009E454 = NULL;
    if ((area == 1 || area == 5) && D_8009BCEA == 1) {
        obj->unk4 = 5;
        obj->unk5 = 9;
    }
    area = D_8009BCA0.unk2A;
    if ((area == 0 || area == 4) && D_8009C12B != 0xFF && D_8009BCEA == 4) {
        D_8009BCA2 = 1;
        D_8009C618 = 0;
        obj->unk0 = 1;
        obj->unk4 = 1;
        obj->unk5 = 2;
        obj->unk6 = 3;
        obj->unk7 = 0;
    }
    trigger = &D_8009C62A;
    if (*trigger == 1) {
        obj->unk0 = 5;
        obj->unk4 = 5;
        obj->unk5 = 0x40;
        obj->unk1 = 0;
        D_8009BCA2 = 1;
        *trigger = 2;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011D098);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011D6A8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011DA00);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011DF10);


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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011E984);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011EC1C);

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

/* NONMATCHING notes: The Z and X range checks use different temporaries (12/51 words differ). */
INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011EF08);

extern s32 func_80050FE0(u8 *, u8 *);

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

s32 func_80051488(Obj *, Obj *);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011F2B4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011F490);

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

/* NONMATCHING: 4/83 words differ in the temporary registers for the horizontal offset. */
INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011F8F4);

/* NONMATCHING: 15/71 words differ in signed angle handling and ground attribute stores. */
INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011FA40);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8011FD48);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801203F8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801206E8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80120DD8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80121320);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801219F0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80121F94);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80122104);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801226DC);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80122FB0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801231F8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80123510);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80123708);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80123EC8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012434C);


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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801245BC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80124700);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012487C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80124A44);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80124B84);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80124CFC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80125048);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012567C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80125EB8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80126068);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80126174);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80126288);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012659C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801267DC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80127098);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801273B0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012754C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80127B48);

extern SAnimSet D_801350D4[];

/* Select the animation and starting frame for the object subtype. */
void func_80127D18(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_801350D4[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C257;

/* Move the sprite into position and advance the paired-object event on contact. */
void func_80127D6C(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -512;
        state = obj->unk6;
        obj->unk7E = 2048;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1:
        if (D_8009C257 == 0) {
            break;
        }
        obj->unk24 = D_801350D4[obj->unk3].anims[1];
        func_800229FC(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        position = obj->unk40;
        if (position->h.i < 500) {
            position->h.i = 500;
        }
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->unk40->h.i <= 500) {
            progress = &D_8009C257;
            obj->unk2E = 0;
            (*progress)++;
        advance:
            obj->unk6++;
        }
        break;
    }
    case 3:
        if (D_8009C257 == 4) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Animate and move the second sprite into position for the paired-object event. */
void func_80127F58(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -512;
        state = obj->unk6;
        obj->unk7E = 2048;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1:
        func_80022A50(obj);
        if (D_8009C257 == 0) {
            break;
        }
        obj->unk24 = D_801350D4[obj->unk3].anims[1];
        func_800229FC(obj);
        goto advance;
    case 2: {
        Fix32 *position;
        /* GCC 2.7.2 keeps the progress address in v0 on this path. */
        register u8 *progress __asm__("$2");

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        position = obj->unk40;
        if (position->h.i < 536) {
            position->h.i = 536;
        }
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            break;
        }
        if (obj->unk40->h.i <= 536) {
            progress = &D_8009C257;
            (*progress)++;
        advance:
            obj->unk6++;
        }
        break;
    }
    case 3:
        if (D_8009C257 == 4) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    }
}


/* Animate the object as it descends and rebounds on contact. */
void func_80128148(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -0x300;
        state = obj->unk6;
        obj->unk7E = 0x300;
        obj->unk6 = state + 1;
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->unk6;

            obj->unk7C = -0x80;
            obj->unk7E = 0;
            obj->unk6 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        speed = obj->unk7E;
        position = obj->unk40;
        bottom = obj->y.h.i;
        obj->unk7E = speed + 0x40;
        if (func_800436CC((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->unk7C = -0x300;
            obj->unk7E = 0x400;
            obj->unk6 = 1;
        }
        break;
    }
    }
}

/* Animate the rebound variant with a faster horizontal drift. */
void func_801282F0(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_801350D4[subtype].anims[1];
        func_800229FC(obj);
        obj->unk7C = -0x300;
        state = obj->unk6;
        obj->unk7E = 0x300;
        obj->unk6 = state + 1;
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16) == 0) {
            u8 state = obj->unk6;

            obj->unk7C = -0x100;
            obj->unk7E = 0;
            obj->unk6 = state + 1;
        }
        break;
    case 2: {
        u16 speed;
        Fix32 *position;
        s16 bottom;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        speed = obj->unk7E;
        position = obj->unk40;
        bottom = obj->y.h.i;
        obj->unk7E = speed + 0x40;
        if (func_800436CC((u8 *)obj, position->h.i, bottom + 16) != 0) {
            obj->unk7C = -0x300;
            obj->unk7E = 0x400;
            obj->unk6 = 1;
        }
        break;
    }
    }
}

void func_80127D6C(Obj *);
void func_80128148(Obj *);

/* Select the update for the current substate. */
void func_80128498(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80127D6C(obj);
        break;
    case 1:
        func_80022A50(obj);
        break;
    case 2:
        func_80128148(obj);
        break;
    }
}

void func_80127F58(Obj *);
void func_801282F0(Obj *);

/* Select the update for the current substate. */
void func_80128514(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80127F58(obj);
        break;
    case 1:
        func_80022A50(obj);
        break;
    case 2:
        func_801282F0(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80128590);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80128780);

void func_80128590(Obj *);
void func_80128780(Obj *);

/* Select the update for the current substate. */
void func_80128900(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_80128590(obj);
        break;
    case 2:
        func_80128780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012897C);

void func_8012897C(Obj *obj);

/* Animate or run the active substate. */
void func_80128B68(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_8012897C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80128BB8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80128D7C);

void func_80128D7C(Obj *obj);
void func_80128BB8(Obj *obj);

/* Update the actor and wait for variant 3 to finish animating before release. */
void func_80128F34(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128D7C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128BB8(obj);
        break;
    case 2:
        if (obj->unkBA == 3) {
            func_80022E44(obj);
            func_80022A50(obj);
            if (obj->unk1 == 0) {
                obj->unk4 = 3;
            }
        } else {
            obj->unk4++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80129010);

extern SBoxAttr D_80135108[];
extern u8 D_8009C12F, D_800A53A7;

/* Initialize the object bounds and choose its animation from the progress flag. */
void func_80129A28(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135108[obj->unk3].box[0];
    obj->unk6E = D_80135108[obj->unk3].box[1];
    obj->unk70 = D_80135108[obj->unk3].box[2];
    obj->unk72 = D_80135108[obj->unk3].box[3];
    obj->unk1E = D_80135108[obj->unk3].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->unk3C = D_1F8002C8[D_80135108[obj->unk3].idx];
    if (D_8009C12F != 0xFF) {
        obj->unk24 = D_80135108[obj->unk3].anims[1];
    } else {
        obj->unk24 = D_80135108[obj->unk3].anims[2];
    }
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
    obj->unkF = layer + 1;
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80129BE0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80129EAC);

extern SBoxAttr D_80135114[];
extern u8 D_800A53A7;

/* Initialize bounds and select the starting animation frame. */
void func_8012A634(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135114[obj->unk3].box[0];
    obj->unk6E = D_80135114[obj->unk3].box[1];
    obj->unk70 = D_80135114[obj->unk3].box[2];
    obj->unk72 = D_80135114[obj->unk3].box[3];
    obj->unk1E = D_80135114[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80135114[obj->unk3].idx];
    func_800229FC(obj);
    obj->unk24 = D_80135114[obj->unk3].anims[4];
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

void func_80129EAC(Obj *obj);
extern u8 D_8009C36B;

/* Test the alternate trigger for event 0x7D. */
static inline s32 has_event_7d(void) {
    return D_8009BCA8 == 1 && D_8009BCA9 == 0x7D;
}

/* Start the interaction on contact or event 0x7D and animate the active sprite. */
void func_8012A7A4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012A634(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 40) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68) {
                    obj->unk5++;
                } else if (has_event_7d()) {
                    D_8009BCA8 = 0;
                    if (!D_8009C36B) {
                        D_8009C36B = 1;
                    }
                    obj->unk5++;
                }
                break;
            case 1:
                func_80129EAC(obj);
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

extern u8 D_8009C1C5;

/* Advance on contact or initialize the active substate when progress is complete. */
inline void func_8012A92C(Obj *obj) {
    if (obj->unk68) {
        obj->unk5++;
    }
    if (D_8009C1C5 == 0xFF && obj->unk5 == 0) {
        obj->unk88 = 1;
        obj->unk5 = 1;
        obj->unk6 = 0x46;
    }
}

/* Check both progress flags. */
s16 func_8012A98C(void) {
    if (D_8009C430 && D_8009C1C5 != 0xFF) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012A9BC);

void func_8012A9BC(Obj *obj);

/* Advance the trigger and run its active substate for index 40. */
inline void func_8012B008(Obj *obj) {
    if (obj->unkC == 40) {
        switch (obj->unk5) {
        case 0:
            func_8012A92C(obj);
            break;
        case 1:
            func_8012A9BC(obj);
            break;
        }
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012B0AC);

void func_8012B0AC(Obj *obj);

/* Initialize the trigger, dispatch its active update and release it. */
void func_8012B22C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012B0AC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012B008(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012B35C);

extern SBoxAttr D_80135138[];
extern u8 D_8009C12D, D_800A53A7;

/* Initialize the object bounds and choose its animation from the progress flag. */
void func_8012B9DC(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135138[obj->unk3].box[0];
    obj->unk6E = D_80135138[obj->unk3].box[1];
    obj->unk70 = D_80135138[obj->unk3].box[2];
    obj->unk72 = D_80135138[obj->unk3].box[3];
    obj->unk1E = D_80135138[obj->unk3].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->unk3C = D_1F8002C8[D_80135138[obj->unk3].idx];
    if (D_8009C12D != 0xFF) {
        obj->unk24 = D_80135138[obj->unk3].anims[5];
        func_80022A24(obj, 0);
    } else {
        obj->unk24 = D_80135138[obj->unk3].anims[4];
        func_80022A24(obj, 0);
        obj->unk40->h.i = 3149;
    }
    flags = obj->unk1C;
    obj->unk2E = 1;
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

void func_8012B35C(Obj *obj);

/* Update the trigger at index 41 and advance active animations. */
void func_8012BBA8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012B9DC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 41) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68) {
                    obj->unk5++;
                }
                break;
            case 1:
                func_8012B35C(obj);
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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012BCCC);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012BF60);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012C110);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012C330);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012C5D0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012C868);

/* Test facing and probe ahead at the current height and four units above. */
s32 func_8012C9BC(Obj *obj) {
    u8 flags = obj->unk9D;
    s16 facing;
    s32 step;
    u8 *record;
    s16 x;
    s16 y;

    if ((flags & 2) && obj->unk2E == (flags & 1)) {
        return 1;
    }
    facing = obj->unk2E;
    step = 14;
    if (facing & 1) {
        step = -14;
    }
    x = obj->unk40->h.i + step;
    y = obj->y.h.i;
    if (!func_80043AB0((u8 *)obj, x, y, facing)) {
        record = (u8 *)obj;
        y = obj->y.h.i - 4;
        facing = obj->unk2E;
        x = obj->unk40->h.i + step;
            return func_80043AB0(record, x, y, facing) != 0;
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012CA90);

extern void *D_80139ABC;
extern u16 D_80135190[];

/* Run the timed animation and select the next delay. */
void func_8012CC64(Obj *obj) {
    u8 phase;
    s16 timer;

    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 != -1) {
            break;
        }
        obj->unk0 = 3;
        obj->unk20 = 120;
        *(s16 *)&obj->unkAC = 28;
        obj->unk6++;
        goto animate;
    case 1:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 != -1) {
            break;
        }
        phase = obj->unk5;
        obj->unk0 = 1;
        obj->unk6 = 0;
        obj->unk5 = phase + 1;
        func_80022474(obj);
        timer = D_80135190[func_80022570() & 15];
        obj->unk20 = timer;
        if (timer == 0) {
            obj->unkB4 = 0;
        } else {
            obj->unkB4 = 1;
        }
        *(s16 *)&obj->unkAC = 28;
    animate:
        obj->unk24 = D_80139ABC;
        func_800229FC(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012CDB8);

extern void *D_80139A50[];

/* Start a timed animation, oscillate vertically and advance to the next phase. */
void func_8012CFFC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 == -1) {
            obj->unk0 = 3;
            obj->unk20 = 120;
            *(s16 *)&obj->unkAC = 26;
            obj->unk6++;
            obj->unk24 = D_80139A50[25];
            func_800229FC(obj);
        }
        break;
    case 1:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            u8 phase = obj->unk5;

            obj->unk0 = 1;
            obj->unk6 = 0;
            obj->unk5 = phase + 1;
            func_80022474(obj);
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_80139A50[0];
            func_800229FC(obj);
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012D124);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012D6C8);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012DA00);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012DE7C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012E28C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012E584);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012E700);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012E874);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012ECF0);

extern u32 D_1F8002DC[];
extern void *D_80139AB8[];

/* Initialize the sprite, advance its animation, or release it. */
void func_8012EF14(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;

        obj->unk4 = state + 1;
        obj->unk1E = 1;
        model = D_1F8002DC[0];
        obj->unkF = -11;
        obj->unkD = 0x80;
        *(u16 *)&obj->unkAC = 27;
        obj->unk3C = model;
        obj->unk24 = D_80139AB8[0];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (func_80022A50(obj)) {
            obj->unk4++;
        }
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_80018780(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012EFFC);

extern void *D_8013838C[];
void func_8012EFFC(Obj *obj);

/* Set the bounds, palette and animation before running the sprite update. */
void func_8012F400(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk0 = 3;
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unk1E = 4;
        obj->unkD = 1;
        obj->unk8 = GetClut(160, 481);
        *(s16 *)&obj->unkAC = 6;
        obj->unk24 = D_8013838C[0];
        obj->unk3C = D_1F8002F8[2];
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012EFFC(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern u8 D_8009C372;
extern void *D_8013971C, *D_8013972C, *D_8013975C, *D_80139768;

static inline void release_player(void) {
    D_8009BCA7 = 0;
    D_8009BCAA = 0;
    D_800A5398.unk4 = 1;
    D_800A5398.unk5 = 0;
    D_800A5398.unk6 = 0;
}

/* Keep the substate reload and the helper, contact and facing accesses in order. */
static inline void update_contact(Obj *obj, s32 event, s32 second, void **active, void **idle) {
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
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        *(Obj *volatile *)&obj->unk90 = func_800307AC(2, event, &obj->x);
        {
            u8 contact = *(volatile u8 *)&obj->unk68;

            *(u16 *)((u8 *)obj + 0xAC) = second ? 3 : 4;
            *(volatile u16 *)&obj->unk2E = contact & 1;
        }
        obj->unk24 = *active;
        func_800229FC(obj);
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == substate) {
            obj->unk90->unk4 = 3;
            if (event == 14) {
                release_player();
            }
            *(u16 *)((u8 *)obj + 0xAC) = 0;
            obj->unk24 = *idle;
            obj->unk6 = 0;
            if (event == 13) {
                /* Check the shared flag after restoring the idle animation. */
                if (*(volatile u8 *)&D_8009C372) {
                    release_player();
                } else {
                    *(volatile u8 *)&D_8009C372 = 1;
                }
            }
        }
        break;
    }
}

/* Mark the first completion and restore the player on subsequent completions. */
void func_8012F510(Obj *obj) {
    update_contact(obj, 13, 0, &D_8013972C, &D_8013971C);
}

/* Run the contact animation and restore the player on completion. */
void func_8012F69C(Obj *obj) {
    update_contact(obj, 14, 0, &D_8013972C, &D_8013971C);
}

/* Mark the first completion and restore the player on subsequent completions. */
void func_8012F808(Obj *obj) {
    update_contact(obj, 13, 1, &D_80139768, &D_8013971C);
}

/* Run the contact animation and restore the player on completion. */
void func_8012F994(Obj *obj) {
    update_contact(obj, 14, 1, &D_80139768, &D_8013975C);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012FB00);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8012FCE0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8013018C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8013058C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80130900);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80130C34);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80131194);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8013133C);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80131564);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80131CB0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_801320D0);

void func_80131194(Obj *obj);
void func_80131564(Obj *obj);
void func_8013133C(Obj *obj);
void func_80131CB0(Obj *obj);
void func_801320D0(Obj *obj);

/* Dispatch the event update by area and substate. */
void func_8013254C(Obj *obj) {
    if (D_8009BCCA == 0) {
        switch (obj->unk5) {
        case 0:
            func_80131194(obj);
            break;
        case 1:
            func_80131564(obj);
            break;
        case 2:
            func_8013133C(obj);
            break;
        }
    } else if (D_8009BCCA == 1) {
        if (obj->unk5 == 0) {
            func_80131CB0(obj);
        }
    } else {
        func_801320D0(obj);
    }
}

/* Set the object state to 3. */
void func_80132610(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_8013261C);

extern u8 D_8009C335;
extern SpawnRecord *D_801353BC;

/* Spawn type 0x1A and 0x32 objects when the progress flags permit. */
void func_80132798(Obj *parent) {
    SpawnRecord *list;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    /* Separate exits keep the parent and list in their original registers. */
    if (!D_8009C113) {
        parent->unk4 = 3;
        return;
    }
    if (D_8009C335) {
        parent->unk4 = 3;
        return;
    }
    list = D_801353BC;
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x1A;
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
                obj->unk0 = 1;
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
                obj->unk68 = 0;
                obj->unk90 = parent;
            }
        }
    }
}

/* Return immediately. */
void func_801329A4(void) {
}

/* Set the object state to 3. */
void func_801329AC(Obj *obj) {
    obj->unk4 = 3;
}


static inline void run_idle_task(Obj *obj, void (*initialize)(Obj *)) {
    switch (obj->unk4) {
    case 0:
        initialize(obj);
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

/* Initialize, advance, or release the object according to its state. */
void func_801329B8(Obj *obj) {
    run_idle_task(obj, func_80132798);
}

/* Return immediately. */
void func_80132A50(void) {
}

extern u8 D_8009C1B6;

/* Advance the event when the player reaches the trigger position. */
inline void func_80132A58(Obj *obj) {
    s32 enabled = D_800A543A;

    if (enabled == 1 && (u32)((u16)D_800A53D8[1] - 0xC8E) < 40 && D_800A53AE == -1979) {
        u8 state = D_8009C1B6;

        switch (state) {
        case 0:
            obj->unk5 = 1;
            obj->unk6 = 0;
            break;
        case 1:
            if (D_8009C62B & 2) {
                obj->unk5 = 1;
                obj->unk6 = 2;
            }
            break;
        }
    }
}

/* Set the player state and shared flags for event 0xAA. */
static inline void beginEventAA(void) {
    D_800A539C = 5;
    D_800A539D = 100;
    D_800A539E = 0;
    D_8009BCA7 = 1;
    D_8009BCAA = 1;
    D_8009BCA6 = 1;
}

/* Start or finish event 0xAA and restore the player state after 200 ticks. */
void func_80132B04(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        beginEventAA();
        func_8001E220(0xAA, 0, 0);
        obj->unk8 = 200;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk8 <= 0) {
            obj->unk6 = 15;
        }
        break;
    case 2:
        beginEventAA();
        func_8001E31C(0xAA, 0);
        obj->unk8 = 200;
        obj->unk6 = 1;
        break;
    case 15:
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA6 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Check the trigger position or run the active event timer. */
inline void func_80132C88(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80132A58(obj);
        break;
    case 1:
        func_80132B04(obj);
        break;
    }
}

/* Set the object state to 3. */
void func_80132D70(Obj *obj) {
    obj->unk4 = 3;
}

/* Update event 0xAA while enabled and release the task when finished. */
void func_80132D7C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        break;
    case 1:
        if (D_8009BCA2) {
            func_80132C88(obj);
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

/* Return immediately. */
void func_80132EE4(void) {
}

extern u8 D_8009C1B7;

/* Advance the substates when both progress conditions hold. */
inline void func_80132EEC(Obj *obj) {
    if (D_8009C1B7 != 0xFF && D_8009C44E >= 5) {
        obj->unk5 = 1;
        obj->unk6 = 2;
    }
}

/* Run the event countdown and clear its flags when the task ends. */
inline void func_80132F2C(Obj *obj) {
    u8 active;

    switch (obj->unk6) {
    case 1:
        if (--obj->unk8 <= 0) {
            obj->unk6 = 15;
        }
        break;
    case 2:
        active = 1;
        D_8009BCA7 = active;
        D_8009BCAA = active;
        D_8009BCA6 = active;
        obj->unk8 = 300;
        func_8001E31C(0xAB, 0);
        obj->unk6 = active;
        break;
    case 15:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA6 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 0:
        break;
    }
}

/* Check the progress conditions or run the countdown for event 0xAB. */
void func_80133004(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80132EEC(obj);
        break;
    case 1:
        func_80132F2C(obj);
        break;
    }
}

/* Set the object state to 3. */
void func_80133138(Obj *obj) {
    obj->unk4 = 3;
}


/* Start the task, update while the event flag is set, or finish and release it. */
void func_80133144(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        break;
    case 1:
        if (D_8009BCA2) {
            func_80133004(obj);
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

extern SpawnRecord *D_801353F8;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_801331E4(Obj *parent) {
    SpawnRecord *list = D_801353F8;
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

/* Return immediately. */
void func_801333BC(void) {
}

/* Set the object state to 3. */
void func_801333C4(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize, advance, or release the object according to its state. */
void func_801333D0(Obj *obj) {
    run_idle_task(obj, func_801331E4);
}

extern u8 D_8009C130;
extern SpawnRecord *D_80135434;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_80133468(Obj *parent) {
    SpawnRecord *list = D_80135434;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    if (D_8009C130 == 0xFF) {
        parent->unk4 = 3;
        return;
    }
    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* The original compares the boolean slot test against 40. */
        s32 selector = (s16)entry->unk1A == 40;

        if (selector == 40 && D_8009C130 == 0xFF) {
            continue;
        }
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

/* Initialize, advance, or release the object according to its state. */
void func_8013368C(Obj *obj) {
    run_idle_task(obj, func_80133468);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80133724);

/* Return immediately. */
void func_8013396C(void) {
}

/* Set the object state to 3. */
void func_80133974(Obj *obj) {
    obj->unk4 = 3;
}

void func_80133724(Obj *);

/* Initialize, advance, or release the object according to its state. */
void func_80133980(Obj *obj) {
    run_idle_task(obj, func_80133724);
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03", func_80133A18);

void func_80133A18(Obj *obj);

/* Start the active substate when progress permits and update it thereafter. */
inline void func_80133FD4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C113 == 1 && !D_8009C335) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_80133A18(obj);
        break;
    }
}

extern SBoxAttr D_80135490[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_80134048(Obj *obj) {
    obj->unk6C = D_80135490[obj->unk3].box[0];
    obj->unk6E = D_80135490[obj->unk3].box[1];
    obj->unk70 = D_80135490[obj->unk3].box[2];
    obj->unk72 = D_80135490[obj->unk3].box[3];
    obj->unk1E = D_80135490[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80135490[obj->unk3].idx];
    obj->unk24 = D_80135490[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unkD = 1;
    obj->unk8 = 0x780A;
    obj->unk8C = 0;
    obj->unkF = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Initialize the actor, start its active substate when progress permits, or finish and release it. */
void func_801341B0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80134048(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80133FD4(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
