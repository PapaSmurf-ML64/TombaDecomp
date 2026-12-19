#include "common.h"

extern u8 D_8009C116;

/* Count down the event and restore the player's movement state. */
void func_80119FA8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
    case 2:
    case 3:
    case 4:
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            obj->unk20 = 240;
            obj->unk6++;
            /* fall through */
        case 1:
            obj->unk34++;
            if (--obj->unk20 == 0) {
                u8 *state;

                obj->unk5 = 2;
                obj->unk6 = 0;
                state = &D_800A539C;
                if (*state != 1) {
                    D_800A53C6 = 0;
                    *state = 1;
                    D_800A539D = 0;
                    D_800A539E = 0;
                    D_8009BCA7 = 0;
                }
            }
            break;
        }
        break;
    case 5:
        if (D_8009C116 == 255 && D_800A53AE >= -199 && D_800A5398.unk69 && D_800A539C != 1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 6:
        obj->unk34 = 84;
        break;
    }
}

extern void *D_8013A5EC[];

/* Position the sprite relative to the camera and cycle the palettes for types 1 and 3. */
void func_8011A0E8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkD = 0x80;
        obj->unk2E = 1;
        obj->unk1E = 11;
        obj->unkA = 7;
        obj->z.h.i = 200;
        obj->unkF = 0;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            obj->unk24 = D_8013A5EC[0];
            break;
        case 1:
            obj->unkD = 1;
            obj->unk24 = D_8013A5EC[1];
            obj->unk20 = 10;
            obj->unk22 = 0;
            break;
        case 2:
            obj->unk24 = D_8013A5EC[2 + obj->unkC];
            break;
        case 3:
            obj->unkD = 0x81;
            obj->unk24 = D_8013A5EC[5];
            obj->unk20 = 10;
            obj->unk22 = 0;
            break;
        case 4:
            obj->unk24 = D_8013A5EC[6];
            obj->unk1E = 9;
            obj->unkD = 0;
            obj->unk20 = 10;
            obj->unk22 = 0;
            obj->unk2E = 1;
            obj->unk6 = 0;
            break;
        case 5:
            obj->unk24 = D_8013A5EC[7];
            obj->z.h.i = 0;
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            obj->unkF = 10;
            break;
        case 6:
            obj->z.h.i = 0;
            obj->unk24 = D_8013A5EC[8];
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            obj->unkF = 10;
            break;
        case 7:
            obj->unk24 = D_8013A5EC[9];
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk2E = 1;
            obj->unk1E = 7;
            break;
        }
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk1 = 1;
        /* Finish the X update before loading the Y offset. */
        do {
            obj->x.h.i = obj->unk30 - D_1F800176;
        } while (0);
        obj->y.h.i = obj->unk34 - D_1F800186;
        func_80018C40(obj);
        switch (obj->unk3) {
        case 1:
            if (--obj->unk20 == 0) {
                obj->unk20 = 10;
                obj->unk22 ^= 1;
                obj->unk8 = GetClut(208, 493 + obj->unk22);
            }
            break;
        case 3:
            if (--obj->unk20 == 0) {
                obj->unk20 = 10;
                obj->unk22 ^= 1;
                obj->unk8 = GetClut(224, 493 + obj->unk22);
            }
            break;
        case 4:
            func_80119FA8(obj);
            break;
        }
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013A464;

/* Animate the enlarged sprite until its timer expires or it leaves view. */
void func_8011A424(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkA = 1;
        obj->unk64 = 0x1400;
        obj->unk2E = 1;
        obj->unkD = 0;
        obj->unk1E = 12;
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 0;
        obj->unk24 = D_8013A464;
        func_800229FC(obj);
        obj->unk20 = 60;
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
            if (--obj->unk20 == -1) obj->unk4 = 3;
        } else {
            obj->unk4 = 3;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013A478;

/* Initialize the sprite in two steps, then update or release it. */
void func_8011A530(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 substate = obj->unk5;

        switch (substate) {
        case 0: {
            u32 model = D_1F8002E8;
            void *animation = D_8013A478;
            u8 next = ((volatile Obj *)obj)->unk5;

            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unkF = 5;
            obj->unk2E = 0;
            obj->unk3C = model;
            obj->unk24 = animation;
            obj->unk5 = next + 1;
            break;
        }
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern s16 D_801379D4[], D_801379DC[], D_801379E4[];
extern void **D_801379C4[];

/* Decode the subtype palette, scale and angle, then update its display. */
void func_8011A638(Obj *obj) {
    u8 scale, angle;
    s32 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 7;
        obj->unkD = 0;
        if (D_801379DC[obj->unk3]) {
            obj->unkD = 1;
            obj->unk8 = GetClut(D_801379D4[obj->unk3], D_801379DC[obj->unk3] + obj->unkC);
        }
        obj->unk3C = D_1F8002D4[4];
        obj->unk24 = *D_801379C4[obj->unk3];
        /* Volatile stores keep the scale adjustment in each branch. */
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 4096 + (scale << 10);
            *(volatile s16 *)&obj->unk74 = (u8)scale;
        } else {
            obj->unk64 = 4096 - ((scale - 11) << 9);
            *(volatile s16 *)&obj->unk74 = -((scale - 11) >> 1);
        }
        angle = *(u8 *)&obj->unk6C & 15;
        if (angle < 8) obj->unk8C = angle << 2;
        else obj->unk8C = (-((angle - 7) << 5) / 8) & 255;
        break;
    case 1:
        offset = obj->unk74 << 5;
        func_80022C08(obj, (s16)(D_801379E4[obj->unk3] + offset));
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Open the event message, wait for it to finish and release the task. */
void func_8011A800(Obj *obj) {
    Obj **message = (Obj **)&obj->unk1C;

    switch (obj->unk5) {
    case 0:
        if (obj->unk1) obj->unk5++;
        else obj->unk5 = 2;
        break;
    case 1:
        if (!D_8009BC98[3]) {
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009C618 = 0;
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk5++;
        *message = func_80030734(10, 0, 100, 236);
        break;
    case 3:
        if ((*message)->unk4 == 2) {
            (*message)->unk4 = 3;
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
            func_8001891C((s32 *)obj);
        }
        break;
    }
}

extern s16 D_801379EC[];

static inline void x00_ShowMessage(Obj *obj, s32 first) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        if (D_1F80016A > D_1F800176 + 160) obj->x.h.i = 80;
        else obj->x.h.i = 240;
        if (D_1F80016E > D_1F80017A[0] - 120) obj->y.h.i = 120;
        else obj->y.h.i = 216;
        obj->unk90 = func_80030734(9, first ? 0 : D_801379EC[D_8009E744], obj->x.h.i, obj->y.h.i);
        break;
    case 1:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            func_80018780(obj);
        }
        break;
    }
}

/* Display the indexed message on the side away from the player. */
void func_8011A92C(Obj *obj) {
    x00_ShowMessage(obj, 0);
}

/* Use message zero for the first event stage, otherwise use the indexed message. */
void func_8011AA30(Obj *obj) {
    if (D_8009C36D == 1) x00_ShowMessage(obj, 1);
    else func_8011A92C(obj);
}

extern void *D_8013A4B0[];

/* Initialize the sprite when its event flag permits, update it, or release it. */
void func_8011AB40(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C114 != 0xFF) {
            obj->unk4 = 3;
        } else {
            u32 model;
            u8 variant;

            obj->unk4 = state + 1;
            obj->unk1E = 8;
            model = D_1F8002D4[0];
            variant = obj->unkC;
            obj->unkD = 0;
            obj->unk3C = model;
            obj->unk24 = D_8013A4B0[variant];
        }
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

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011AC10);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011B2B8);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011BB54);

extern u16 (*D_80137EB4[])[8];
extern void (*D_80137EC0[])(Obj *), (*D_80137ECC[])(Obj *), (*D_80137EDC[])(Obj *);

/* Initialize the configured object and dispatch its update by subtype and variant. */
void func_8011C360(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile u16 *config = D_80137EB4[obj->unk3][obj->unkC];
        u8 next;
        u16 velocity;

        obj->unk6C = *config++;
        obj->unk6E = *config++;
        obj->unk70 = *config++;
        obj->unk7C = *config;
        obj->unk72 = *config++;
        obj->unkA5 = *config++;
        obj->unkA6 = *config++;
        obj->unk2C = *config;
        /* Keep the state read ahead of the last configuration halfword. */
        next = *(volatile u8 *)&obj->unk4;
        velocity = config[1];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk2E = 128;
        obj->unk20 = 0;
        obj->unk69 = 0;
        obj->unk4 = next + 1;
        obj->unk7E = velocity;
        break;
    }
    case 1: {
        s32 subtype;
        void (*update)(Obj *);

        if (!func_80022E44(obj)) {
            break;
        }
        subtype = obj->unk3;
        if (subtype == state) {
            goto subtypeOne;
        }
        if (subtype >= 2) {
            goto upperSubtype;
        }
        if (subtype == 0) {
            goto subtypeZero;
        }
        break;
    upperSubtype:
        if (subtype == 2) {
            goto subtypeTwo;
        }
        break;
    subtypeZero:
        update = D_80137EC0[obj->unkC];
        goto dispatch;
    subtypeOne:
        update = D_80137ECC[obj->unkC];
        goto dispatch;
    subtypeTwo:
        update = D_80137EDC[obj->unkC];
    dispatch:
        update(obj);
        break;
    }
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Direct stores in the angle helpers keep GCC from merging the separate
   contact cases when it inlines them. */
/* Move the flags value one step toward 0x80. */
inline void func_8011C554(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x80) {
        if (value <= 0x80) {
            obj->unk2E = value + 1;
        } else {
            obj->unk2E = value - 1;
        }
    }
}

/* Increase the flags value unless it is already 0x8F. */
void func_8011C580(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x8F) {
        obj->unk2E = value + 1;
    }
}

/* Move the flags value one step toward 0x87. */
inline void func_8011C5A0(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x87) {
        if (value < 0x87) {
            obj->unk2E = value + 1;
        } else {
            obj->unk2E = value - 1;
        }
    }
}

/* Move the flags value one step toward 0x83. */
inline void func_8011C5CC(Obj *obj) {
    u16 value = obj->unk2E;

    if (value != 0x83) {
        if (value < 0x83) {
            obj->unk2E = value + 1;
        } else {
            obj->unk2E = value - 1;
        }
    }
}

/* Increase the flags value by two, capped at 0x8F. */
inline void func_8011C5F8(Obj *obj) {
    if ((obj->unk2E += 2) > 0x8F) {
        obj->unk2E = 0x8F;
    }
}

/* Increase the flags value by two, capped at 0x87. */
inline void func_8011C624(Obj *obj) {
    if ((obj->unk2E += 2) > 0x87) {
        obj->unk2E = 0x87;
    }
}

/* Adjust three angles starting at the second child according to contact and time. */
void func_8011C650(Obj *obj) {
    Obj *first, *child, *tip;
    u8 contacts;

    switch (obj->unk5) {
    case 0:
        obj->unk20 = 0;
        obj->unk6B = 0;
        obj->unk5++;
        /* fall through */
    case 1:
        first = obj->unk94->unk94;
        child = first->unk94;
        tip = child->unk94;
        contacts = first->unk69 | ((tip->unk69 << 2) | (child->unk69 << 1));
        switch (contacts) {
        case 0:
            obj->unk20 = 0;
            func_8011C554(first);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 1:
            obj->unk20 = 0;
            func_8011C5A0(first);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 2:
            obj->unk20++;
            func_8011C5A0(first);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 3:
            obj->unk20++;
            func_8011C5A0(first);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (obj->unk20++ < 10) {
                func_8011C5F8(first);
                func_8011C5F8(child);
                func_8011C5F8(tip);
            } else {
                func_8011C5A0(first);
                func_8011C5A0(child);
                func_8011C5A0(tip);
            }
            break;
        }
        break;
    }
}

/* Adjust three child angles according to their contacts and the elapsed timer. */
void func_8011C9C0(Obj *obj) {
    Obj *first, *child, *tip;
    u8 contacts;

    switch (obj->unk5) {
    case 0:
        obj->unk20 = 0;
        obj->unk6B = 0;
        obj->unk5++;
        /* fall through */
    case 1:
        first = obj->unk94;
        child = first->unk94;
        tip = child->unk94;
        contacts = first->unk69 | ((tip->unk69 << 2) | (child->unk69 << 1));
        switch (contacts) {
        case 0:
            obj->unk20 = 0;
            func_8011C554(first);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 1:
            obj->unk20 = 0;
            func_8011C5CC(first);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 2:
        case 6:
            obj->unk20++;
            func_8011C5CC(first);
            func_8011C5CC(child);
            func_8011C554(tip);
            break;
        case 3:
            obj->unk20++;
            func_8011C5CC(first);
            func_8011C5CC(child);
            func_8011C554(tip);
            break;
        case 4:
        case 5:
        case 7:
            if (obj->unk20++ < 10) {
                func_8011C624(first);
                func_8011C624(child);
                func_8011C624(tip);
            } else {
                func_8011C5CC(first);
                func_8011C5CC(child);
                func_8011C5CC(tip);
            }
            break;
        }
        break;
    }
}

/* Adjust the three linked angles according to contact and the elapsed timer. */
void func_8011CD28(Obj *obj) {
    Obj *child, *tip;
    u8 contacts;

    switch (obj->unk5) {
    case 0:
        obj->unk20 = 0;
        obj->unk6B = 0;
        obj->unk5++;
        /* fall through */
    case 1:
        child = obj->unk94;
        tip = child->unk94;
        contacts = obj->unk69 | ((tip->unk69 << 2) | (child->unk69 << 1));
        switch (contacts) {
        case 0:
            obj->unk20 = 0;
            func_8011C554(obj);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 1:
            obj->unk20 = 0;
            func_8011C554(obj);
            func_8011C554(child);
            func_8011C554(tip);
            break;
        case 2:
            obj->unk20++;
            func_8011C5A0(obj);
            func_8011C5A0(child);
            func_8011C554(tip);
            break;
        case 3:
            obj->unk20++;
            func_8011C5A0(obj);
            func_8011C5A0(child);
            func_8011C554(tip);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (obj->unk20++ < 10) {
                func_8011C5F8(obj);
                func_8011C5F8(child);
                func_8011C5F8(tip);
            } else {
                func_8011C5A0(obj);
                func_8011C5A0(child);
                func_8011C5A0(tip);
            }
            break;
        }
        break;
    }
}

/* Separate signed shifts and the repeated store preserve the extent calculation. */
static inline void x00_ProjectionBounds(Obj *obj, s32 x, s32 y) {
    obj->unk6E = x < 0 ? -x >> 16 : x >> 16;
    obj->unk6C = obj->unk6E = obj->unk6E;
    obj->unk72 = obj->unk7C + (y < 0 ? -y >> 16 : y >> 16);
}

/* Place the child along the rotation and update the bounds. */
static inline void x00_PositionChild(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E]) << 4;
    x = (distance * D_8007DB88[obj->unk2E]) << 4;
    child = obj->unk94;
    child->y.w = obj->y.w + y + (obj->unk7E << 16);
    obj->unk34 = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->unk30 = child->x.h.i;
    x00_ProjectionBounds(obj, x, y);
}


/* Position the child before dispatching the subtype update. */
void func_8011D080(Obj *obj) {
    x00_PositionChild(obj);
    switch (obj->unk3) {
    case 0:
        func_8011CD28(obj);
        break;
    case 1:
        func_8011C9C0(obj);
        break;
    case 2:
        func_8011C650(obj);
        break;
    }
}

/* Position the child and update the bounds. */
void func_8011D1D4(Obj *obj) {
    x00_PositionChild(obj);
}

/* Apply the horizontal offset and vertical oscillation to the child. */
void func_8011D2B0(Obj *obj) {
    Obj *child;
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E + 12]) << 4;
    x = distance << 16;
    child = obj->unk94;
    child->y.w = obj->y.w + y + (obj->unk7E << 16);
    obj->unk34 = child->y.h.i;
    child->x.w = obj->x.w + x;
    obj->unk30 = child->x.h.i;
    x00_ProjectionBounds(obj, x, y);
}

/* Project the signed distance two steps ahead of the rotation and update the bounds. */
void func_8011D378(Obj *obj) {
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E + 2]) << 4;
    x = (distance * D_8007DB88[obj->unk2E + 2]) << 4;
    obj->unk34 = (obj->y.w + y) >> 16;
    obj->unk30 = (obj->x.w + x) >> 16;
    x00_ProjectionBounds(obj, x, y);
}

/* Project the signed distance along the rotation and update the bounds. */
void func_8011D43C(Obj *obj) {
    s32 x, y;
    s8 distance;

    obj->unk8C = (128 - obj->unk2E) << 4;
    distance = obj->unkA5;
    y = (distance * D_8007D788[obj->unk2E]) << 4;
    x = (distance * D_8007DB88[obj->unk2E]) << 4;
    obj->unk34 = (obj->y.w + y) >> 16;
    obj->unk30 = (obj->x.w + x) >> 16;
    x00_ProjectionBounds(obj, x, y);
}

/* Turn within the trigger region and reset once the event flag is set. */
void func_8011D500(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if ((u32)((u16)D_1F80016A - 1024) < 24 &&
            (u16)(obj->y.h.i - D_1F80016E + 48) <= 96 &&
            D_800A543A != 1) {
            if (D_800A543A == 2) {
                obj->unk88 = 0;
                obj->unk6++;
            } else if (!D_8009BCA2 && D_8009C618 < 3 && D_1F800172 > 0) {
                obj->unk6 = 3;
                obj->unk88 = 0xA00;
            }
        }
        break;
    case 1:
        obj->unk88 = (obj->unk88 - 32) & 0xFFF;
        if (obj->unk88 <= 0xA00) obj->unk6++;
        break;
    case 2:
        break;
    case 3:
        obj->unk88 = (obj->unk88 + 32) & 0xFFF;
        if (!obj->unk88) obj->unk6++;
        break;
    case 4:
        if (D_8009BCA2) obj->unk6 = 0;
        break;
    }
}

/* Keep separate subtype dispatch entries for the same parent-driven rotation. */
static inline void x00_FollowParentTurn(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6 = obj->unk90->unk6;
        if (obj->unk6 == 3) obj->unk88 = 0x600;
        break;
    case 1:
        obj->unk88 = (obj->unk88 + 32) & 0xFFF;
        if (obj->unk88 >= 0x600) obj->unk6++;
        break;
    case 2:
        break;
    case 3:
        obj->unk88 = (obj->unk88 - 32) & 0xFFF;
        if (!obj->unk88) obj->unk6 = 0;
        break;
    }
}

/* Rotate each subtype through its trigger sequence while visible. */
void func_8011D65C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkA4 = 0;
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        switch (obj->unk3) {
        case 0:
            switch (obj->unk6) {
            case 0:
                if (D_1F80016E >= -120 && (u16)(obj->unk40->h.i - D_1F80016A + 64) < 128) {
                    obj->unk6++;
                }
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 16) & 0xFFF;
                if (obj->unk88 <= 0xC00) obj->unk6++;
                break;
            case 2:
                break;
            }
            break;
        case 1:
            if (D_8009C173) {
                func_8011D500(obj);
            }
            break;
        case 2:
            x00_FollowParentTurn(obj);
            break;
        case 3:
            if (D_8009C355 == 1) {
                switch (obj->unk6) {
                case 0:
                    if ((u16)(obj->unk40->h.i - D_1F80016A + 32) <= 64 &&
                        (u16)(obj->y.h.i - D_1F80016E + 48) <= 96) {
                        obj->unk6++;
                    }
                    break;
                case 1:
                    obj->unk88 = (obj->unk88 + 16) & 0xFFF;
                    if (obj->unk88 >= 0x400) obj->unk6++;
                    break;
                case 2:
                    if (!obj->unk1) {
                        obj->unk88 = 0;
                        obj->unk6 = 0;
                    }
                    break;
                }
            }
            break;
        case 4:
            switch (obj->unk6) {
            case 0:
                if (*(u16 *)&D_800A539C == 0x300) obj->unk6++;
                break;
            case 1:
                obj->unk88 = (obj->unk88 + 32) & 0xFFF;
                if (obj->unk88 >= 0x600) obj->unk6++;
                break;
            case 2:
                obj->unk6++;
                D_800A539C = 5;
                D_800A539D = 2;
                D_800A539E = 0;
                D_800A539F = 0;
                break;
            }
            break;
        case 5:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                break;
            case 1:
                obj->unk88 = (obj->unk88 - 32) & 0xFFF;
                if (obj->unk88 <= 0xA00) obj->unk6++;
                break;
            case 2:
                break;
            }
            break;
        case 6:
            if (D_8009C4A7) {
                switch (obj->unk6) {
                case 0:
                    if ((u16)(obj->unk40->h.i - D_1F80016A + 32) <= 64) {
                        /* Finish both stores before the event flag check. */
                        do {
                            obj->unk88 = 0;
                            obj->unk6 = 1;
                        } while (0);
                        if (!D_8009BCA2) {
                            obj->unk6 = 3;
                            obj->unk88 = 0xA00;
                        }
                    }
                    break;
                case 1:
                    obj->unk88 = (obj->unk88 - 32) & 0xFFF;
                    if (obj->unk88 <= 0xA00) obj->unk6++;
                    break;
                case 2:
                    break;
                case 3:
                    obj->unk88 = (obj->unk88 + 32) & 0xFFF;
                    if (!obj->unk88) obj->unk6 = 0;
                    break;
                }
            }
            break;
        case 7:
            x00_FollowParentTurn(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

typedef struct {
    u16 bend, target;
    s16 initialX;
    u16 initialY;
    s32 dx, dy, dz;
} X00Link;

/* Link data occupies the object fields from 0xBC through 0xCF. */
#define LINK_DATA(part) ((X00Link *)(part)->padBC)

extern s16 D_80137EF0[];
extern u16 D_80137F0C[];

/* Store link offsets and rotate the chain from the parent in response to contact. */
void func_8011DB88(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    GteMatrix matrix, *transform;
    Obj *part, *prev;
    s32 x, y, z, delta;
    /* Otherwise GCC gives s2 to Y and shifts both coordinate registers. */
    register s32 angle __asm__("s2");
    s32 divisor;
    s32 step;
    s32 index;

    switch (obj->unk4) {
    case 0:
        if (obj->unkC == 0) {
            part = obj;
            prev = obj->unk90;
            divisor = 0;
            x = prev->x.w - 23 * 65536;
            y = prev->y.w + 16 * 65536;
            z = prev->z.w;
            prev->unk94 = NULL;
            prev = part;
            for (;;) {
                part->unkB4 = 0;
                part->unkB6 = 0;
                part->unkB8 = D_80137EF0[divisor++];
                LINK_DATA(part)->bend = 4096;
                LINK_DATA(part)->target = 4096;
                LINK_DATA(part)->initialX = part->x.h.i;
                LINK_DATA(part)->initialY = part->y.h.i;
                if (part->unk94) {
                    part = part->unk94;
                    LINK_DATA(prev)->dx = part->x.w - x;
                    LINK_DATA(prev)->dy = part->y.w - y;
                    LINK_DATA(prev)->dz = part->z.w - z;
                    prev->unk6C = part->x.h.i;
                    prev->unk70 = part->y.h.i;
                    x = part->x.w;
                    y = part->y.w;
                    z = part->z.w;
                    prev = part;
                } else {
                    part->x.h.i -= 30;
                    LINK_DATA(part)->dx = part->x.w - x;
                    LINK_DATA(part)->dy = part->y.w - y;
                    LINK_DATA(part)->dz = part->z.w - z;
                    part->unk6C = part->x.h.i;
                    part->unk70 = part->y.h.i;
                    break;
                }
            }
        }
        obj->unk4++;
        break;
    case 1:
        if (obj->unkC == 0) {
            /* Separate initialization so GCC keeps the first link in the scan loop. */
            do {
                part = obj;
                obj->unkB4 = 0;
            } while (0);
            index = 0;
            while (1) {
                if (part->unk69) {
                    obj->unkB4 = index;
                    part->unk69 = 0;
                    break;
                }
                if (part->unk68) {
                    obj->unkB4 = index;
                    part->unk68 = 0;
                    break;
                }
                part = part->unk94;
                index++;
                if (part == NULL) {
                    break;
                }
            }
            step = obj->y.h.i - LINK_DATA(obj)->initialY;
            if (obj->unkB4 != obj->unkB6) {
                obj->unkB6 = obj->unkB4;
                LINK_DATA(obj)->target = D_80137F0C[obj->unkB4];
            }
            if (LINK_DATA(obj)->bend != LINK_DATA(obj)->target) {
                delta = LINK_DATA(obj)->target - LINK_DATA(obj)->bend;
                if ((u32)(delta + 1) < 3) {
                    LINK_DATA(obj)->bend = LINK_DATA(obj)->target;
                } else {
                    LINK_DATA(obj)->bend += delta / 4;
                }
            }
            part = obj;
            transform = &matrix;
            angle = 0;
            prev = obj->unk90;
            x = prev->x.w - 23 * 65536;
            y = prev->y.w + 16 * 65536;
            z = prev->z.w;
            part->x.w = x;
            part->y.w = y;
            part->z.w = z;
            for (;;) {
                /* Round toward zero like division by four, testing the original angle. */
                s32 rounded = angle;

                rotation[0] = 0;
                rotation[1] = 0;
                if (angle < 0) {
                    rounded = angle + 3;
                }
                rotation[2] = (rounded >> 2) + ((s16)LINK_DATA(obj)->bend - 4096) / part->unkB8;
                RotMatrix(rotation, transform);
                part->unk84 = rotation[0];
                part->unk88 = rotation[1];
                part->unk8C = rotation[2];
                in[0] = LINK_DATA(part)->dx;
                in[1] = LINK_DATA(part)->dy;
                in[2] = LINK_DATA(part)->dz;
                ApplyMatrixLV(transform, in, out);
                x += out[0];
                y += out[1];
                z += out[2];
                if (!part->unk94) {
                    break;
                }
                prev = part;
                part = part->unk94;
                part->x.w = x;
                part->y.w = y;
                part->z.w = z;
                prev->unk6C = part->x.h.i;
                prev->unk70 = part->y.h.i;
                angle += step;
            }
            part->unk6C = x >> 16;
            part->unk70 = y >> 16;
        }
        if (obj->unkC < 9) {
            func_80022E44(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

#undef LINK_DATA

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011DFB8);

/* NONMATCHING notes: The repeated model table loads and offset use different registers (7/46 words differ). */
INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80119FA8", func_8011E520);


/* Lower the sprite over 240 updates and restore the player's movement state. */
void func_8011E5D8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unkA = 0;
        obj->unkF = D_800A53A7 + 1;
        obj->unk24 = D_8013A5EC[6];
        obj->unk3C = D_1F8002D4[0];
        obj->unk1E = 9;
        obj->unkD = 0;
        obj->unk20 = 10;
        obj->unk22 = 0;
        obj->x.w = 240 * 65536;
        obj->y.w = -388 * 65536;
        obj->z.w = 0;
        obj->unk2E = 1;
        obj->unk69 = 0;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 88;
        obj->unk72 = 136;
        func_800229FC(obj);
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
        case 2:
        case 3:
        case 4:
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
                obj->unk20 = 240;
                obj->unk6++;
                /* fall through */
            case 1:
                obj->y.h.i++;
                if (--obj->unk20 == 0) {
                    u8 *state;

                    obj->unk5 = 2;
                    obj->unk6 = 0;
                    state = &D_800A539C;
                    if (*state != 1) {
                        D_800A53C6 = 0;
                        *state = 1;
                        D_800A539D = 0;
                        D_800A539E = 0;
                    }
                }
                break;
            }
            break;
        case 5:
            if (D_8009C116 == 255 && D_800A53AE >= -199 && D_800A5401 && D_800A539C != 1) {
                obj->unk5 = 1;
                obj->unk6 = 0;
            }
            break;
        case 6:
            obj->y.w = -148 * 65536;
            break;
        }
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Set subtype-zero bounds and align the sprite with the player. */
inline void func_8011E850(Obj *obj) {
    u8 layer;

    if (obj->unk3 != 0) return;
    /* Scalar bounds and volatile clears preserve the player layer load order. */
    *(s16 *)((u8 *)obj + 0x6C) = 88;
    *(s16 *)((u8 *)obj + 0x6E) = 96;
    *(s16 *)((u8 *)obj + 0x70) = 4;
    *(s16 *)((u8 *)obj + 0x72) = 8;
    *(u8 *)((u8 *)obj + 0xA) = 17;
    layer = D_800A53A7;
    *(volatile s32 *)&obj->unk84 = 0;
    *(volatile s32 *)&obj->unk88 = 0;
    *(volatile s32 *)&obj->unk8C = 0;
    *(s8 *)((u8 *)obj + 0xF) = layer + 1;
    obj->unk44->h.i = D_800A53DC[1];
    obj->unk4++;
}

/* Start a 128-tick rotation and descent when the player enters substate 5. */
inline void func_8011E8D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_800A5398.unk5 == 5) {
            obj->unk20 = 128;
            obj->unk5++;
        }
        break;
    case 1:
        obj->unk8C += 32;
        obj->y.h.i += 2;
        if (--obj->unk20 == 0) {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    }
}

/* Initialize the sprite, then rotate and lower it before release. */
void func_8011E958(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8011E850(obj);
        break;
    case 1:
        func_80022C08(obj, 90);
        func_8011E8D0(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern void *D_8013A494, *D_8013A498;
extern u8 D_800A5401;

/* Animate the paired objects and advance the event once the player is ready. */
void func_8011EAEC(Obj *obj) {
    s16 offset;

    switch (obj->unk6) {
    case 0: {
        Obj *child;
        s16 start;
        s16 end;
        Fix32 *position;

        obj->unk69 = 0;
        obj->unk24 = D_8013A494;
        func_800229FC(obj);
        child = *(Obj *volatile *)&obj->unk90;
        start = *(volatile s16 *)&obj->y.h.i;
        end = *(volatile s16 *)&obj->y.h.i;
        position = *(Fix32 *volatile *)&obj->unk40;
        obj->unk88 = 256;
        obj->unk7C = start;
        obj->unk7E = end;
        child->unk40->h.i = position->h.i - 6;
        obj->unk6++;
        /* Fall through. */
    }
    case 1:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        if (*(u16 *)&D_800A5398.unk4 == 5 && D_800A5401 && D_800A5403) {
            obj->unk6 = 2;
            obj->unk20 = 40;
        }
        break;
    case 2:
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        func_80022A50(obj);
        func_80022A50(obj->unk90);
        if (obj->unk69) {
            /* Retain the child pointer until the animation call. */
            register Obj *child __asm__("$6") = obj->unk90;

            child->unk24 = D_8013A498;
            func_800229FC(child);
            D_800A5403 = 0;
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 3: {
        /* Keep the position sum in v0 for the store before the bounds check. */
        register s16 y __asm__("$2");
        s16 next;
        s16 limit;

        func_80022A50(obj);
        if ((obj->unk88 += 4) > 512) {
            obj->unk88 = 512;
        }
        offset = func_8002293C((u8)obj->unk88, 4);
        if (offset < 0) {
            offset = -offset;
        }
        y = *(volatile s16 *)&obj->unk7C + offset;
        next = *(volatile s16 *)&obj->unk7C + 1;
        obj->unk7C = next;
        *(volatile s16 *)&obj->y.h.i = y;
        limit = obj->unk7E;
        if (next < limit) {
            y = *(volatile s16 *)&obj->y.h.i;
            obj->unk7C = limit;
            obj->unk6 = 2;
            obj->unk7E = y + 16;
        }
        break;
    }
    }
}
