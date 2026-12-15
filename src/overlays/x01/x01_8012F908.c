#include "common.h"

extern u8 D_8009C11A, D_8009C213, D_8009C426;

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_8012F908);

/* Follow the ceiling and change state at a wall, a gap or the end of the route. */
void func_801300FC(Obj *obj) {
    s16 facing;
    s32 offset;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_8007725C;
        obj->unkB6 = 1;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->y.h.i < -1493 && obj->unk40->h.i < 1829) {
            obj->unk5 = 4;
            obj->unk6 = 0;
            break;
        }
        func_80022618(obj, 1 - obj->unk2E);
        obj->y.h.i -= 3;
        facing = obj->unk2E;
        offset = 16;
        if (facing & 1) {
            offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 1;
        } else if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk8C = (-D_1F80027E * 4 + 128) & 255;
        } else {
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 0;
        }
        break;
    }
}


/* Advance the fall and enter the landing state on contact. */
void func_80130284(Obj *obj) {
    s32 hit;

    switch (obj->unk6) {
    case 0:
        obj->unkB6 = 0;
        obj->unk82 = 0;
        obj->unk6++;
        break;
    case 1:
        obj->unk8C += 8;
        if (obj->unk8C > 256) {
            obj->unk8C = 0;
            obj->unk6++;
        }
        /* Fall through. */
    case 2:
        func_80022A50(obj);
        obj->unk82 += 48;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            hit = 1;
            obj->unk84 = (-*(s16 *)0x1F80027E * 4) & 255;
        } else {
            hit = 0;
        }
        if (hit) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk2E = 1;
        }
        break;
    }
}

extern void *D_8013DAB8, *D_8013DAC4, *D_8013DAC8;

/* Read the slope beneath the object and convert it to a rotation. */
static inline void checkSlope(Obj *obj) {
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk84 = (-D_1F80027E * 4) & 255;
    }
}

/* Wait, climb into position and follow the slope to the stopping point. */
void func_801303D4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        /* Scalar stores keep each state change ahead of the animation read. */
        obj->unk40->h.i = 1346;
        *(s16 *)((u8 *)obj + 0x16) = -1557;
        *(s16 *)((u8 *)obj + 0x2E) = 1;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s16 *)((u8 *)obj + 0x20) = 10;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8013DAB8;
        func_800229FC(obj);
        /* fall through */
    case 1:
        if (--obj->unk20 == -1) {
            *(s16 *)&obj->unkAC = 4;
            obj->unk6++;
            obj->unk24 = D_8013DAC8;
            func_800229FC(obj);
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->y.h.i < -1757) {
            *(s16 *)((u8 *)obj + 0x16) = -1756;
            *(s16 *)&obj->unkAC = 3;
            obj->unk6++;
            obj->unk24 = D_8013DAC4;
            func_800229FC(obj);
        }
        break;
    case 3:
        func_80022A50(obj);
        func_80022644(obj);
        checkSlope(obj);
        if (obj->unk40->h.i < 1278) {
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk2E = 0;
        obj->y.h.i += 4;
        checkSlope(obj);
        *(s32 *)((u8 *)obj + 0x8C) = obj->unk84;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8013DAB8;
        func_800229FC(obj);
        {
            u8 *flag = &D_8009C247;
            *flag += 254;
        }
        break;
    case 5:
        break;
    }
}

/* NONMATCHING notes: state byte load scheduled after initial halfword writes, 4/185 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80130630);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80130914);

extern void *D_8013DA08;

/* Set the bounds, model and animation, then update or release the object. */
void func_80130C3C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unkD = 0;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 0;
        obj->unk72 = 12;
        obj->unk1E = 8;
        obj->unk24 = D_8013DA08;
        obj->unk3C = D_1F8002D4[0];
        obj->unk4++;
        func_800229FC(obj);
        break;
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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80130D00);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80130FDC);

extern s16 D_8013BCDC[];

/* Spawn the seven indexed objects, advancing the offset table on each successful allocation. */
void func_801319D0(x, y, z)
    s16 x;
    s16 y;
    s16 z;
{
    s16 *offsets = D_8013BCDC;
    s32 i = 0;

    for (; i < 7; i++) {
        Obj *obj = func_800183E4();
        if (obj != NULL) {
            s32 offset;

            obj->unk0 = 2;
            obj->unk2 = 0x21;
            obj->unk3 = i;
            offset = *offsets++;
            obj->unk40->w = (x + offset) * 65536;
            offset = *offsets++;
            obj->y.w = (y + offset) * 65536;
            obj->unk44->w = z * 65536;
        }
    }
}

extern s16 D_8013BCF8[][2];
extern void *D_8013DA5C[];

/* Spin and fall with the selected velocity, blinking for the last thirty ticks. */
void func_80131A98(Obj *obj) {
    s16 *params;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkF = -20;
        obj->unkA = 2;
        /* Keep the timer store before the subtype read. */
        *(volatile s16 *)&obj->unk20 = 60;
        obj->unk28 = D_80077214;
        obj->unk8C = 0;
        obj->unkD = 0;
        obj->unk2E = 0;
        params = D_8013BCF8[*(volatile u8 *)&obj->unk3];
        obj->unk22 = *params++;
        obj->unk82 = *params;
        obj->unk1E = 10;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013DA5C[obj->unk3];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk82 += 40;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk22 & 1) {
            obj->unk8C = (obj->unk8C + 8) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 8) & 255;
        }
        if (obj->unk22 != 2) {
            func_80022618(obj, obj->unk22);
        }
        if (obj->unk20 >= 30 || ((D_1F8001F8 + D_1F800198) & 1)) {
            func_80022E44(obj);
        }
        if (--obj->unk20 == -1) {
            obj->unk4 = 2;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Adjust the angle if byte 0x69 is set, otherwise run the collision probes. */
s32 func_80131C9C(Obj *obj) {
    u8 facing = (u32)obj->unk88 - 64 < 128;

    if (obj->unk69) {
        obj->unk88 = facing ? obj->unk88 - 16 : obj->unk88 + 16;
        obj->unk88 = (u8)obj->unk88;
        return 1;
    }
    if (obj->unk88 <= 128) {
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, facing)) {
            return 2;
        }
    } else {
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, facing)) {
            return 2;
        }
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
            return 1;
        }
    }
    return 0;
}

/* Oscillate the angle until it reaches the target after the delay. */
void func_80131D74(Obj *obj) {
    s32 unused; /* Preserve the local frame. */

    switch (obj->unk7) {
    case 0:
        obj->unk22 = 16;
        obj->unk7++;
        /* fall through */
    case 1:
        obj->unk84 = (obj->unk84 + 1) & 255;
        if (--obj->unk22 == -1) {
            obj->unk22 = 32;
            obj->unk7++;
        }
        break;
    case 2:
        obj->unk84 = (obj->unk84 - 1) & 255;
        if (--obj->unk22 == -1) {
            obj->unk22 = 32;
            obj->unk7--;
        }
        break;
    }
    if (obj->unk20) {
        obj->unk20--;
    } else if (obj->unk88 == obj->unk84) {
        obj->unk6++;
        obj->unk7 = 0;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80131E9C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80132814);

/* Follow the parent angle, limiting separation until the delay expires. */
void func_80132D5C(Obj *obj) {
    s32 unused[1]; /* Keep the original local frame. */
    Obj *settings = *(Obj **)&obj->padA8;
    s16 delay = settings->unk7A;
    s16 limit = settings->unk74;
    u8 delta = (obj->unk90->unk84 - obj->unk84) & 255;

    if (!delta) {
        obj->unk6 = 0;
    }
    switch (obj->unk6) {
    case 0:
        if (delta) {
            obj->unk6 = delta < 128u ? 1 : 2;
            obj->unk20 = delay;
        }
        break;
    case 1:
        if (delta >= 128u) {
            obj->unk6 = 2;
            obj->unk84 = (obj->unk84 - 1) & 255;
        } else if (obj->unk20) {
            obj->unk20--;
            if (delta > limit) {
                obj->unk84 = (obj->unk90->unk84 - limit) & 255;
                obj->unk20 = 0;
            }
        } else {
            obj->unk84 = (obj->unk84 + 1) & 255;
        }
        break;
    case 2:
        if (delta < 128u) {
            obj->unk6 = 1;
            obj->unk84 = (obj->unk84 + 1) & 255;
        } else if (obj->unk20) {
            obj->unk20--;
            if (delta < 256 - limit) {
                obj->unk84 = (obj->unk90->unk84 + limit) & 255;
                obj->unk20 = 0;
            }
        } else {
            obj->unk84 = (obj->unk84 - 1) & 255;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80132EDC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_801333A8);

extern void *D_8013E574;

/* Remove the linked pieces and spin the remaining piece under gravity. */
void func_80133834(Obj *obj) {
    Obj *link;
    void *animation;
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        animation = D_8013E574;
        obj->unk28 = D_8007722C;
        obj->unk82 = -1024;
        obj->unkA = 2;
        obj->unk2E &= 1;
        obj->unk24 = animation;
        obj->unkF -= 30;
        for (link = obj->unk90; link; link = link->unk90) {
            link->unk4 = 3;
        }
        for (link = obj->unk94; link; link = link->unk94) {
            link->unk4 = 3;
        }
        (*(s16 *)&((Obj *)D_8009BCB0)->unkA)--;
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_801339AC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80133C7C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80133F38);

extern s16 D_1F800238;
extern void *D_8013E4AC, *D_8013E534;

/* Allocate four or six linked pieces and give each a reference to the head. */
void func_80134220(Obj *obj) {
    Obj *parts[6];
    Obj *part;
    s16 count;
    s32 i;
    u8 type;

    if (obj->unkC) {
        return;
    }
    if (!obj->unk3) {
        count = 6;
    } else {
        count = 4;
    }
    if (D_1F800238 < count - 1) {
        obj->unk4 = 3;
        (*(s16 *)&((Obj *)D_8009BCB0)->unkA)--;
        return;
    }
    type = obj->unk3;
    parts[0] = obj;
    for (i = 1; i < count; i++) {
        parts[i] = func_80018354();
    }
    func_80023840(count, (u32 *)parts);
    obj = parts[0];
    /* Scalar 0x1E writes precede the model loads for both head and pieces. */
    obj->unk0 = 2;
    obj->unk2 = 19;
    *(s16 *)((u8 *)obj + 0x1E) = 1;
    obj->unkD = 0;
    obj->unk3C = D_1F8002E8;
    obj->unk24 = D_8013E4AC;
    obj->unk4 = 0;
    obj->unk5 = 1;
    obj->unk6 = 0;
    obj->unk3 = type;
    obj->unkC = 0;
    obj->unk6A = 0;
    obj->unk68 = 0;
    obj->unk69 = 0;
    obj->unk6B = 0;
    obj->unk98 = 2;
    obj->unk9A = 2;
    obj->unk2E = 0;
    obj->unk6C = 8;
    obj->unk6E = 16;
    obj->unk70 = 8;
    obj->unk72 = 16;
    obj->unk90 = NULL;
    obj->unk94 = parts[1];
    for (i = 1; i < count; i++) {
        part = parts[i];
        part->unk0 = 2;
        part->unk2 = 19;
        *(s16 *)((u8 *)part + 0x1E) = 1;
        part->unkD = 0;
        part->unk3C = D_1F8002E8;
        part->unk24 = D_8013E534;
        part->unk2E = 0;
        part->unk4 = 0;
        part->unk5 = 1;
        part->unk6 = 0;
        part->unk3 = obj->unk3;
        part->unkC = i;
        part->unkA = obj->unkA;
        part->unk6A = 0;
        part->unk68 = 0;
        part->unk69 = 0;
        part->unk98 = 2;
        part->unk9A = 2;
        part->x.w = obj->x.w;
        part->y.w = obj->y.w;
        part->z.w = obj->z.w;
        part->unk6C = 8;
        part->unk6E = 16;
        part->unk70 = 8;
        part->unk72 = 16;
        *(Obj **)part->padA8 = obj;
        part->unk90 = parts[i - 1];
        if (i == count - 1) {
            part->unk94 = NULL;
        } else {
            part->unk94 = parts[i + 1];
        }
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_8013449C);

extern void *D_8013D180, *D_8013D0C8;
extern void *D_8013D1B0, *D_8013D1AC, *D_8013D154, *D_8013D150;
extern volatile u32 D_1F8002E4;
extern u16 D_8009C628;

/* Select the area animation and retire both objects if the progress bit is set. */
void func_801349F8(Obj *obj) {
    /* Scalar bounds stores keep the stage read after the writes. */
    *(s16 *)((u8 *)obj + 0x6C) = 8;
    *(s16 *)((u8 *)obj + 0x6E) = 16;
    *(s16 *)((u8 *)obj + 0x70) = 8;
    *(s16 *)((u8 *)obj + 0x72) = 16;
    if (*(s32 *)&D_8009BCC8 == 0x20001) {
        obj->unk1E = 2;
    } else {
        obj->unk1E = 1;
    }
    if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
        obj->unk3C = D_1F8002D0;
        switch (obj->unk3) {
        case 2:
            obj->unk24 = D_8013D1B0;
            break;
        case 3:
            obj->unk24 = D_8013D1AC;
            break;
        default:
            obj->unk24 = D_8013D180;
            break;
        }
    } else {
        obj->unk3C = D_1F8002E4;
        switch (obj->unk3) {
        case 2:
            obj->unk24 = D_8013D154;
            break;
        case 3:
            obj->unk24 = D_8013D150;
            break;
        default:
            obj->unk24 = D_8013D0C8;
            break;
        }
    }
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    func_800229FC(obj);
    obj->unk4++;
    if ((D_8009C628 >> (obj->unkC - 1)) & 1) {
        obj->unk4 = 3;
        obj->unk94->unk4 = 3;
    }
}

extern u8 D_800771FC[];
extern void *D_8013D168, *D_8013D16C;

/* Walk for sixty ticks before turning, or face the player when interrupted. */
void func_80134B88(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            break;
        }
        switch (obj->unk6) {
        case 0:
            /* Keep both writes ahead of the animation pointer read. */
            *(s16 *)((u8 *)obj + 0x20) = 60;
            *(void **)((u8 *)obj + 0x28) = D_800771FC;
            obj->unk24 = D_8013D168;
            func_800229FC(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            func_80022A50(obj);
            func_80022684(obj);
            if (--obj->unk20 <= 0) {
                obj->unk24 = D_8013D16C;
                func_800229FC(obj);
                obj->unk6++;
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk6 = 0;
                obj->unk2E ^= 1;
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            break;
        }
        if (!obj->unk6) {
            obj->unk6B = obj->unk2E;
            /* Store facing before loading the turn animation. */
            *(s16 *)((u8 *)obj + 0x2E) = obj->unk40->h.i > D_800A53D8[1];
            obj->unk24 = D_8013D16C;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    }
}

extern u8 D_8009C229[], D_8009C234[], D_8009C235[];

/* Claim the first unused slot and replace references to this variant in the other slots. */
void func_80134D4C(Obj *obj) {
    s32 unused[4]; /* Keep the original local frame. */
    s16 i;

    for (i = 0; D_8009C229[i] && i < 7; i++) {
    }
    if (i >= 7) {
        D_8009C234[obj->unkC] = (func_80022570() & 1) - 100;
    } else {
        /* Assign the variant before marking the slot occupied. */
        *(volatile u8 *)&D_8009C234[obj->unkC] = i - 108;
        *(volatile u8 *)&D_8009C229[i] = 1;
    }
    for (i = 0; i < 7; i++) {
        if (D_8009C235[i] == obj->unkC + 147) {
            D_8009C235[i] = (func_80022570() & 1) - 100;
        }
    }
}

/* Record the variant, cap the progress counter and assign the next available slot. */
void func_80134E80(Obj *obj) {
    u8 *progress;
    u8 variant = obj->unkC;

    if (variant) {
        u16 *flags = &D_8009C628;
        *flags |= 1 << (variant - 1);
    }
    progress = &D_8009C11D;
    if (++(*progress) > 8) {
        *progress = 8;
    } else {
        func_80031124(*progress - 1, 2);
    }
    switch (obj->unkC) {
    case 1:
        D_8009C229[1] = 1;
        break;
    case 2:
        D_8009C229[0] = 1;
        break;
    case 3:
        D_8009C229[3] = 1;
        break;
    case 4:
        D_8009C229[2] = 1;
        break;
    case 5:
        D_8009C229[4] = 1;
        break;
    case 6:
        D_8009C229[5] = 1;
        break;
    case 7:
        D_8009C229[6] = 1;
        break;
    }
    func_80134D4C(obj);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_80134FC8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_8013549C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012F908", func_801357D4);


/* Spawn a numbered type 0x16 object if its progress bit is clear. */
Obj *func_80135A94(s16 flags, s16 value, s16 number, s16 x, s16 y, s16 z) {
    Obj *obj;

    if (number && !((D_8009C628 >> (number - 1)) & 1)) {
        obj = func_80018354();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x16;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->unk2E = flags & 1;
            obj->unk3 = (flags >> 1) + 1;
            obj->unk38 = value;
            /* Keep these scalar stores ahead of the stage check. */
            *(u16 *)((u8 *)obj + 0x1E) = 1;
            obj->unkC = number;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            obj->unkD = 0;
            obj->unkA = 2;
            if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
                obj->unk3C = *(s32 *)0x1F8002D0;
                obj->unk24 = D_8013D180;
            } else {
                obj->unk3C = *(s32 *)0x1F8002E4;
                obj->unk24 = D_8013D0C8;
            }
            func_800229FC(obj);
            return obj;
        }
    }
    return NULL;
}

extern void *D_8013D1B4, *D_8013D15C;

/* Spawn a type 0x16 object and select its model and animation by area. */
void func_80135C0C(s32 x, s32 y, s32 z) {
    Obj *obj = func_80018354();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0x16;
        /* Scalar stores preserve the order of the stage and animation reads. */
        *(s32 *)((u8 *)obj + 0x10) = (u32)x << 16;
        *(s32 *)((u8 *)obj + 0x14) = (u32)y << 16;
        *(s32 *)((u8 *)obj + 0x18) = (u32)z << 16;
        obj->unk3 = 0;
        *(s16 *)((u8 *)obj + 0x1E) = 1;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        if (D_8009BCC8 == 1 && D_8009BCCA < 2) {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002D0;
            obj->unk24 = D_8013D1B4;
        } else {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002E4;
            obj->unk24 = D_8013D15C;
        }
        obj->unkD = 0;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 2;
        obj->unk5 = 3;
        obj->unk6 = 0;
        obj->unk1C |= 0x80;
    }
}

extern void *D_8013D8E8;

/* Initialize the sprite only in progress modes 1 and 2. */
void func_80135D30(Obj *obj) {
    u32 mode = D_8009C213;

    if (mode && mode < 3) {
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 24;
        obj->unk72 = 32;
        obj->unk8C = 0;
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unk1C |= 0x80;
        /* Store the model before loading the animation. */
        *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D4[0];
        obj->unk24 = D_8013D8E8;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unkF = -10;
        obj->unk4 = 1;
    } else {
        obj->unk4 = 3;
    }
}

/* Occasionally play the area sound, with volume based on player height. */
void func_80135DE4(void) {
    if ((u32)((u16)D_800A53D8[1] - 0x8AE) < 0x200 && !(func_80022570() & 0x3F)) {
        s32 y = D_800A53AE;
        s32 volume;

        if (y < -400) {
            volume = 0x7F;
        } else {
            volume = 0x60;
            if (y < -200) {
                volume = 0x70;
            }
        }
        func_800200EC(0x41, volume);
    }
}

/* Advance the object animation. */
void func_80135E64(Obj *obj) {
    func_80022A50(obj);
}
