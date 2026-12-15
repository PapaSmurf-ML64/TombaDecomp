#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118148);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011828C);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118514);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118720);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118A48);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80118C7C);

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

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119038);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119158);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_801192E0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119894);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119A14);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_80119BC4);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80118148", func_8011A124);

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

/* Pull the player toward the object with increasing speed until within 16 units. */
s32 func_8011A674(Obj *obj) {
    s32 dx = D_1F80016A - obj->unk40->h.i;
    s32 dy = D_1F80016E - obj->y.h.i;
    s32 angle;

    if (SquareRoot0(dx * dx + dy * dy) > 16) {
        obj->unkB0 = func_80023168(dx, dy) & 255;
        angle = (obj->unkB0 + 128) & 255;
        dy = obj->unk80 * D_8007D788[angle] >> 12;
        dx = obj->unk80 * D_8007DB88[angle] >> 12;
        D_800A5398.unk40->w += dx * 256;
        D_800A5398.y.w += dy * 256;
        if ((obj->unk80 += 128) > 2048) {
            obj->unk80 = 2048;
        }
        return 0;
    }
    return 1;
}

/* Check player eligibility, depth, approach angle and distance. */
s32 func_8011A7B0(Obj *obj) {
    s32 dx;
    s32 dy;
    s32 angle;

    if (!D_1F8001A4) {
        if (D_800A5398.unk0 != 1 || D_800A5444 == 2 || D_8009BCA8) {
            return 0;
        }
        dx = D_1F800172 - obj->unk44->h.i + 45;
        if ((u16)dx > 90) {
            return 0;
        }
        dx = D_1F80016A - obj->unk40->h.i;
        dy = D_1F80016E - obj->y.h.i;
        angle = func_80023168(dx, dy);
        obj->unkB0 = angle & 255;
        if ((u8)(angle - obj->unk38 + 48) > 96) {
            return 0;
        }
    } else {
        return 0;
    }
    return SquareRoot0(dx * dx + dy * dy) <= 40;
}

extern u8 D_80134DC8[];

/* Turn toward the chosen angle in steps of at most two, respecting both limits. */
s32 func_8011A8D8(Obj *obj, s32 mode, s32 angle) {
    s32 target;
    u8 delta;
    u8 threshold;

    if (!mode) {
        target = func_80023168(D_1F80016A - obj->unk40->h.i, D_1F80016E - obj->y.h.i);
    } else if (mode == 1) {
        if (obj->unk3 & 2) {
            target = (obj->unk3 & 1) << 7;
        } else {
            target = (D_800A53D8[1] < obj->unk40->h.i) << 7;
        }
    } else {
        target = angle;
    }
    delta = target - obj->unk38;
    threshold = D_80134DC8[(obj->unk38 & 255) >> 4];
    if (!delta) {
        goto done;
    }
    if (delta <= threshold) {
        if (delta >= 2) {
            delta = 2;
        }
        if ((u8)obj->unk38 > 192) {
            obj->unk38 += delta;
        } else {
            obj->unk38 += delta;
            if ((u8)obj->unk38 >= 160) {
                obj->unk38 = 160;
            }
        }
    } else {
        if (delta < 255) {
            delta = 254;
        }
        if ((u8)obj->unk38 < 192) {
            obj->unk38 += delta;
        } else {
            obj->unk38 += delta;
            if ((u8)obj->unk38 <= 224) {
                obj->unk38 = 224;
            }
        }
    }
    obj->unk38 = (u8)obj->unk38;
    return 0;
done:
    return 1;
}

extern void *D_80138C18[];

static inline s32 inPlayerRange(Obj *obj, s32 width, s32 height) {
    u16 offset;

    if (D_800A5398.unk0 == 2) {
        return 0;
    }
    offset = D_1F800172 - obj->unk44->h.i + 45;
    if (offset > 90) {
        return 0;
    }
    offset = D_1F80016A - obj->unk40->h.i + width;
    if (offset > width * 2) {
        return 0;
    }
    return (u16)(D_1F80016E - obj->y.h.i + height) <= height + 64;
}

static inline void updateOscillation(Obj *obj) {
    s32 sample;

    if ((obj->unkA7 += 2) > 128) {
        obj->unkA7 = 0;
    }
    /* Keep the unsigned load and sign extension separate before shifting. */
    sample = (u16)D_8007D788[obj->unkA7];
    sample = (s16)sample;
    sample >>= 6;
    obj->unkA6 = sample;
}

/* Idle and face the player until the player enters range. */
void func_8011AA44(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkA7 = 0;
        obj->unkA = 7;
        *(u16 *)((u8 *)obj + 0xAC) = 0;
        obj->unk6++;
        obj->unk24 = D_80138C18[0];
        func_800229FC(obj);
        break;
    case 1:
        func_8011A8D8(obj, 1, 0);
        if (inPlayerRange(obj, 96, 110)) {
            obj->unk5++;
            obj->unk6 = 0;
        }
        updateOscillation(obj);
        break;
    }
}

/* Track the player, start pulling on contact or return to idle out of range. */
void func_8011ABC0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        *(u16 *)((u8 *)obj + 0xAC) = 0;
        obj->unk24 = D_80138C18[0];
        func_800229FC(obj);
        break;
    case 1:
        updateOscillation(obj);
        func_8011A8D8(obj, 0, 0);
        if (func_8011A7B0(obj)) {
            obj->unkA = 2;
            obj->unk80 = 128;
            D_800A539C = 1;
            D_8009C618 = 0;
            D_800A5398.unk0 = 2;
            D_800A539D = 54;
            D_800A539E = 0;
            obj->unk5++;
            obj->unk6 = 0;
        } else if (!inPlayerRange(obj, 100, 120)) {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_80138C20[];

static inline void moveAtAngle(Obj *obj) {
    obj->unk7E = obj->unk82 * D_8007D788[*(u8 *)&obj->unk8C] >> 12;
    obj->unk7C = obj->unk82 * D_8007DB88[*(u8 *)&obj->unk8C] >> 12;
    if (!obj->unk2E) {
        obj->unk7C = -obj->unk7C;
        obj->unk7E = -obj->unk7E;
    }
    obj->unk40->w += obj->unk7C * 256;
    obj->y.w += obj->unk7E * 256;
}

/* Pull the player in, then move forward and reverse to the stored position. */
void func_8011AD84(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_8011A8D8(obj, 0, 0);
        if (func_8011A674(obj)) {
            obj->unk6++;
            D_800A5398.unk0 = 5;
            D_800A539C = 5;
            D_800A539D = 64;
            D_800A5399 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            obj->unk24 = D_80138C20[0];
            func_800229FC(obj);
            obj->unk82 = 3584;
            moveAtAngle(obj);
        }
        break;
    case 1:
        func_8001FFE8(112);
        obj->unk82 = 896;
        obj->unk6++;
        /* fall through */
    case 2:
        moveAtAngle(obj);
        if (obj->unk82 < 0) {
            if ((obj->unk82 -= 80) < -1024) {
                obj->unk82 = -1024;
                obj->unk5++;
                obj->unk6 = 0;
                obj->unk40->h.i = obj->unk30;
                obj->y.h.i = obj->unkB4;
            }
        } else {
            obj->unk82 -= 64;
        }
        func_80022A50(obj);
        break;
    }
}
