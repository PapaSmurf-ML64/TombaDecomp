#include "common.h"

/* Spawn a type 0x31 object at a random offset from the parent. */
static inline void spawnOffsetObject(Obj *parent) {
    Obj *obj;
    u16 random;
    s32 angle;
    s32 radius;

    obj = func_800183E4();
    if (obj != NULL) {
        obj->unk0 = 1;
        obj->unk2 = 0x31;
        obj->unk3 = 1;
        obj->unkC = 0;
        random = func_80022570();
        obj->unk40->w = parent->unk40->w;
        obj->y.w = parent->y.w;
        obj->unk44->w = parent->unk44->w;
        radius = ((random & 1) << 11) + 0x800;
        angle = random & 0xF0;
        obj->unk40->w += (D_8007DB88[angle] * radius) >> 4;
        obj->y.w += (D_8007D988[angle] * radius) >> 4;
    }
}

/* Try spawning on alternate ticks and report 90 attempts. */
s32 func_80118AA0(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        spawnOffsetObject(parent);
        return ++parent->unk20 >= 90;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80118BC4);

/* Try spawning on alternate ticks and report 120 attempts. */
s32 func_80118E20(Obj *parent) {
    if ((D_1F8001F8 + D_1F800198) & 1) {
        spawnOffsetObject(parent);
        return ++parent->unk20 >= 120;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80118F44);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011923C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80119510);

extern void (*D_8013B784[])(Obj *);
extern void (*D_8013B798[])(Obj *);

/* Update the primary object and its linked part, then draw the part if needed. */
void func_80119878(Obj *obj) {
    if (obj->unk3 == 0) {
        D_8013B784[obj->unk5](obj);
        D_8013B798[obj->unk5](obj->unk94);
        obj->unk94->unk6 = obj->unk6;
        if (obj->unk94->unk1 == 0) {
            obj->unk94->unk1 = 1;
            func_80018C8C(obj->unk94);
        }
    }
}

/* Restore the saved position and clear both movement axes. */
static inline void resetMotion(Obj *obj) {
    obj->y.w = obj->unk34;
    obj->unk40->w = obj->unk30;
    obj->unk80 = 0;
    obj->unk82 = 0;
    obj->unk7C = 0;
    obj->unk7E = 0;
    obj->unk84 = 0;
    obj->unk88 = 0;
    obj->unk74 = 0;
}

extern void *D_8013D934[];

/* Set the four corners of the strip joining this part to its parent. */
static inline void initStrip(Obj *obj, s32 setAnimation) {
    GteSVec *v = (GteSVec *)&obj->unkB4;
    Obj *parent;
    s16 dx, dy;

    if (setAnimation) {
        obj->unk24 = D_8013D934[0];
    }
    parent = obj->unk90;
    dy = parent->y.h.i - obj->y.h.i;
    dx = parent->unk40->h.i - obj->unk40->h.i;
    if (D_1F8001C8 & 1) {
        v[0].y = 0;
        v[0].x = 0;
        v[1].y = 0;
        v[1].x = 0;
        v[2].y = dy;
        v[2].x = 0;
        v[3].y = dy;
        v[3].x = 0;
        v[0].z = dx - obj->unk6C;
        v[1].z = dx + obj->unk6E;
        v[2].z = dx - obj->unk6C;
        v[3].z = dx + obj->unk6E;
    } else {
        v[0].y = 0;
        v[0].z = 0;
        v[1].y = 0;
        v[1].z = 0;
        v[2].y = dy;
        v[2].z = 0;
        v[3].y = dy;
        v[3].z = 0;
        v[0].x = dx - obj->unk6C;
        v[1].x = dx + obj->unk6E;
        v[2].x = dx - obj->unk6C;
        v[3].x = dx + obj->unk6E;
    }
}

/* Restore the starting position and initialize the strip on the linked part. */
void func_8011992C(Obj *obj) {
    if (!obj->unk6) {
        resetMotion(obj);
        if (obj->unk3) {
            initStrip(obj, 1);
        }
        obj->unk6++;
    }
}

/* Oscillate around the saved x position and halve the swing at each full cycle. */
s32 func_80119A7C(Obj *obj) {
    /* Multiplication by -1 keeps both acceleration loads signed. */
    obj->unk40->w = obj->unk30 + D_8007D988[(obj->unk84 >> 8) & 255] * (s8)obj->unkA6 * 16;
    obj->unk84 += obj->unk80;
    obj->unk80 += obj->unk7C;
    if (obj->unk80 == obj->unk74) {
        if (--obj->unk20 == -1) {
            obj->unk74 = 0;
            obj->unk80 = 0;
            obj->unk7C = 0;
            obj->unk84 = 0;
            return 1;
        }
        obj->unk7C = obj->unk7C * -1;
        obj->unk80 /= 2;
        obj->unk74 /= 2;
        obj->unk7C /= 2;
    } else if (obj->unk80 == -obj->unk74) {
        obj->unk7C = obj->unk7C * -1;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_80119BAC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011A24C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011A4B4);

/* Move the far end of the strip as the parent moves. */
static inline void updateStrip(Obj *obj) {
    GteSVec *v = (GteSVec *)&obj->unkB4;
    Obj *parent = obj->unk90;
    s16 dy = parent->y.h.i - obj->y.h.i;
    s16 dx = parent->unk40->h.i - obj->unk40->h.i;

    if (D_1F8001C8 & 1) {
        v[2].y = dy;
        v[3].y = dy;
        v[2].z = dx - obj->unk6C;
        v[3].z = dx + obj->unk6E;
    } else {
        v[2].y = dy;
        v[3].y = dy;
        v[2].x = dx - obj->unk6C;
        v[3].x = dx + obj->unk6E;
    }
}

/* Initialize the strip once, then update its far end. */
void func_8011A7E8(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        initStrip(obj, 1);
        break;
    case 1:
        updateStrip(obj);
        break;
    case 2:
        break;
    }
}

/* Move through a vertical arc and return to the saved position. */
void func_8011A974(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        resetMotion(obj);
        obj->unk82 = 512;
        break;
    case 1:
        obj->unk88 += 4;
        if (obj->unk88 & 128) {
            obj->unk6++;
        } else {
            obj->y.w -= (D_8007DB88[obj->unk88 & 255] * obj->unk82) >> 4;
        }
        break;
    case 2:
        obj->unk5 = 0;
        obj->unk6 = 0;
        resetMotion(obj);
        break;
    }
}

/* Update the strip and select its animation from the current state. */
void func_8011AA9C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        *(s16 *)&obj->unkAC = 3;
        obj->unk6++;
        initStrip(obj, 0);
        break;
    case 1:
        *(s16 *)&obj->unkAC = 3;
        updateStrip(obj);
        break;
    case 2:
        *(s16 *)&obj->unkAC = 0;
        updateStrip(obj);
        break;
    }
    obj->unk24 = D_8013D934[*(s16 *)&obj->unkAC];
}

/* Apply one cycle of vertical motion, stopping early on contact. */
void func_8011ACA8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        resetMotion(obj);
        obj->unk82 = 512;
        obj->unk7E = -128;
        obj->unk20 = 0;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk20 > 0) {
            obj->unk6 = 2;
            break;
        }
        obj->unk88 += 4;
        if (!(obj->unk88 & 255)) {
            obj->unk82 += obj->unk7E;
            obj->y.w = obj->unk34;
            obj->unk20++;
        }
        obj->y.w += (D_8007DB88[obj->unk88 & 255] * obj->unk82) >> 4;
        if (obj->unk6A == 1) {
            obj->unk6++;
        }
        break;
    case 2:
        resetMotion(obj);
        obj->unk20 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Clear the animation index when starting this strip. */
void func_8011AE2C(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        *(s16 *)&obj->unkAC = 0;
        initStrip(obj, 1);
        break;
    case 1:
        updateStrip(obj);
        break;
    case 2:
        break;
    }
}

/* Rotate the linked pair near the camera and reset once both parts leave view. */
void func_8011AFBC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        switch (D_8009BCCA) {
        case 0:
        case 1:
            obj->unk6++;
            break;
        case 2:
            obj->unk88 = 2048;
            obj->unk6 = 4;
            break;
        }
        break;
    case 1:
        if (D_1F80016E >= -320 && (u32)((u16)D_1F80016A - 2851) < 149) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk88 = (obj->unk88 + 8) & 0xFFF;
        if (obj->unk88 >= 1536) {
            obj->unk6++;
        }
        break;
    case 3:
        if (!obj->unk1 && !obj->unk94->unk1) {
            obj->unk88 = 0;
            obj->unk6 = 1;
        }
        break;
    case 4:
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011B0D4);

extern u16 D_8013B7BC, D_8013B7BE, D_8013B7C0, D_8013B7C2;


/* Initialize collision bounds and update the sprite while its progress flags permit. */
void func_8011B4A8(u8 *obj) {
    u8 state = obj[4];
    s16 left;
    s16 top;
    u16 height;

    switch (state) {
    case 0:
        left = -D_8013B7BC;
        *(s16 *)(obj + 0x6C) = left;
        *(s16 *)(obj + 0x6E) = left + D_8013B7BE;
        top = -D_8013B7C0;
        *(s16 *)(obj + 0x70) = top;
        height = D_8013B7C2;
        *(s32 *)(obj + 0x84) = 0;
        *(s32 *)(obj + 0x88) = 0;
        *(s32 *)(obj + 0x8C) = 0;
        *(s16 *)(obj + 0x72) = top + height;
        if (D_8009C1B0 != 0) {
            goto close;
        }
        obj[4] = 1;
        break;
    case 1:
        if (D_8009C3E9 >= 4) {
        close:
            obj[4] = 3;
        } else {
            func_80022C08((Obj *)obj, 0x92);
        }
        break;
    case 2:
        obj[4] = state + 1;
        break;
    case 3:
        func_800187D4((Obj *)obj);
        break;
    }
}

/* Set subtype bounds, update the object, or release it. */
void func_8011B5C4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 subtype = obj->unk3;

        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        if (subtype == 0) {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 68;
            obj->unk72 = 96;
        } else {
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 0;
            obj->unk72 = 80;
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011B6A4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011B8C4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011C218);

extern s16 D_800A37F2[][17];

/* Negate the selected table angle and wrap it to 12 bits. */
s32 func_8011C5B4(s32 index) {
    return -D_800A37F2[index][0] & 0xFFF;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011C5DC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011C820);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011CA8C);

/* Initialize the bounds and scale the original facing value into the motion field. */
static inline void initWideObject(Obj *obj, s32 width, s32 byteFacing) {
    obj->unk6C = 118;
    obj->unk6E = width;
    obj->unk70 = 4;
    obj->unk72 = 8;
    obj->unkA = 17;
    obj->unk84 = 0;
    obj->unk88 = 0;
    obj->unk8C = 0;
    if (byteFacing) {
        obj->unk7A = 0;
    }
    obj->unk80 = 0;
    obj->unk82 = 0;
    obj->unk7C = 0;
    obj->unk38 = (byteFacing ? (s8)obj->unk2E : obj->unk2E) * 4096;
    obj->unk2E = 2;
    obj->unk69 = 0;
    obj->unk4++;
}

/* The wider variant uses only the signed low byte of the initial facing. */
void func_8011CDD8(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        initWideObject(obj, 238, 1);
        break;
    case 1:
        initWideObject(obj, 236, 0);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011CEAC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011D0E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80118AA0", func_8011D424);

void func_8011D874(Obj *obj, s16 offset);

/* Clear the per-entry flags, then update the object with its camera offset. */
void func_8011D75C(Obj *obj) {
    u8 *flags;
    s16 count;

    switch (obj->unk4) {
    case 0:
        flags = &obj->unkA5;
        count = (*(u16 **)((u8 *)obj + 0xA0))[2];
        do {
            *flags++ = 0;
        } while (--count);
        obj->unk68 = 0;
        obj->unk6B = 0;
        obj->unk6A = 0;
        obj->unk82 = 0;
        obj->unk34 = 0;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        if (D_1F8000EE < 1200) {
            obj->unk1 = 1;
            func_80018C8C(obj);
        }
        func_8011D874(obj, (s16)(D_1F80016A - obj->x.h.i) >> 4);
        obj->unk68 = 0;
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
