#include "common.h"

void func_80127448(Obj *obj);
extern void *D_8013EFEC, *D_8013F018;
extern u8 D_800771FC[];
extern u8 D_8013BB00[];

extern void *D_8013EFE8[];

extern void *D_8013EFF0, *D_8013F03C, *D_8013F040;

/* Follow a wall, turn at corners and resume movement on the floor or ceiling. */
void func_80127D64(Obj *obj) {
    s32 atWall;
    s16 *data = (s16 *)&obj->unkB4;
    s32 dx, dy;
    s16 slope;
    /* Use a0 and v0 at the shared animation call. Cases 7 and 10 set
       a0 first to keep their updates separate from cases 1 and 6.
       D_8013EFEC is entry 1 of D_8013EFE8. */
    register Obj *target asm("a0");
    register void *animation asm("v0");

    if (obj->unk1 && !((D_1F8001F8 + D_1F800198) & 15)) {
        func_8001FFE8(94);
    }
    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        if (data[4]) {
            if (!obj->unkB0) {
                if (obj->unk2E & 1) {
                    obj->unk8C = 64;
                } else {
                    obj->unk8C = 192;
                }
                obj->unk28 = D_800771FC;
                if (data[3]) {
                    obj->unk6 = 10;
                } else {
                    obj->unk6 = 7;
                }
                *(s16 *)&obj->unkAC = 22;
            } else {
                *(s16 *)&obj->unkAC = 2;
                obj->unk6++;
                obj->unk2E = 1 - obj->unk2E;
            }
        } else if (!obj->unkB0) {
            *(s16 *)&obj->unkAC = 2;
            obj->unk6++;
        } else {
            if (obj->unk2E & 1) {
                obj->unk8C = 64;
            } else {
                obj->unk8C = 192;
            }
            obj->unk28 = D_800771FC;
            obj->unk2E = 1 - obj->unk2E;
            if (data[3]) {
                obj->unk6 = 10;
            } else {
                obj->unk6 = 7;
            }
            *(s16 *)&obj->unkAC = 22;
        }
        animation = D_8013EFE8[*(s16 *)&obj->unkAC];
        goto setAnimation;
    case 1:
        if (func_80022A50(obj)) {
            if (data[4]) {
                obj->unk2E = 1 - obj->unk2E;
                data[4] = 0;
            }
            obj->unk6++;
            if (obj->unk2E & 1) {
                obj->unk8C = 192;
            } else {
                obj->unk8C = 64;
            }
            *(s16 *)&obj->unkAC = 1;
            animation = D_8013EFE8[1];
            goto setAnimation;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk8C & 128) {
            if (!obj->unkB0) {
                dy = -128;
                obj->unk2E = 1;
            } else {
                dy = 128;
                obj->unk2E = 0;
            }
            dx = -768;
        } else {
            if (!obj->unkB0) {
                dy = -128;
                obj->unk2E = 0;
            } else {
                dy = 128;
                obj->unk2E = 1;
            }
            dx = 768;
        }
        obj->y.w += dy * 256;
        obj->unk40->w += dx * 256;
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->unkB4;
            s16 facing;
            s16 offset;

            if (obj->unk8C & 128) {
                offset = -16;
                facing = 1;
            } else {
                offset = 16;
                facing = 0;
            }
            if ((obj->unk9D & 2) && facing == (obj->unk9D & 1)) {
                wall[3] = 1;
                atWall = 1;
            } else if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
                wall[3] = 0;
                atWall = 1;
            } else {
                atWall = 0;
            }
        }
        if (!atWall) {
            if (obj->unkB0 & 1) {
                if (data[3]) {
                    obj->unk6 = 13;
                } else {
                    obj->unk6 = 11;
                }
            } else {
                if (data[3]) {
                    obj->unk6 = 8;
                } else {
                    obj->unk6 = 3;
                }
            }
            break;
        }
        if (obj->unkB0 & 1) {
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                data[4] = 0;
                obj->unk6 = 5;
                break;
            }
        } else if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            data[4] = 1;
            obj->unk6 = 5;
            break;
        }
        if (--obj->unk20 == -1) {
            obj->unk20 = 128;
            func_80127448(obj);
            if (obj->unk5 == 1) {
                obj->unk5 = 2;
                obj->unkA7 = 0;
                if (obj->unk22 == 2) {
                    if (obj->y.h.i > (s16)obj->unkB6) {
                        obj->unkB0 = 0;
                    } else {
                        obj->unkB0 = 1;
                    }
                }
            } else {
                obj->unk6 = 0;
                obj->unkA7 = 0;
            }
        }
        break;
    case 3:
    case 8:
        obj->unk28 = D_80077208;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s16 *)&obj->unkAC = 21;
        obj->unk6++;
        animation = D_8013F03C;
        goto setAnimation;
    case 4:
        func_80022684(obj);
        obj->y.w -= 0xC000;
        if (func_80022A50(obj)) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->y.w += 0x40000;
            {
                s16 slope;

                if (obj->unk69 == 1) {
                    *(s16 *)((u8 *)obj + 0xAE) = -1;
                    obj->unkB2 = 0;
                    obj->unk69 = 0;
                    obj->unkBA = 1;
                } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                    obj->unk69 = 0;
                    slope = D_1F80027E;
                    obj->unkB2 = slope;
                    *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                    obj->unkBA = 0;
                    obj->unk8C = (-slope * 4) & 255;
                }
            }
        }
        break;
    case 5:
        if (data[4]) {
            if (obj->unk2E & 1) {
                obj->unk8C = 192;
            } else {
                obj->unk8C = 64;
            }
        }
        obj->unk28 = D_80077208;
        obj->unk69 = 0;
        *(s16 *)&obj->unkAC = 2;
        obj->unk6++;
        animation = D_8013EFF0;
        goto setAnimation;
    case 6:
        if (data[4]) {
            func_80022618(obj, 1 - obj->unk2E);
            obj->y.w -= 0x8000;
            if (func_80022A50(obj)) {
                obj->unk6 = 0;
                if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
                    obj->unk8C = (-D_1F80027E * 4 + 128) & 255;
                    data[3] = 0;
                    obj->unk5 = 8;
                    *(s16 *)&obj->unkAC = 1;
                    *(u16 *)((u8 *)obj + 0x2E) = 1 - obj->unk2E;
                    animation = D_8013EFEC;
                    goto setAnimation;
                } else {
                    data[4] = 0;
                    obj->unk5 = 7;
                }
            } else {
                func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16));
            }
        } else {
            func_80022684(obj);
            obj->y.w += 0x8000;
            if (func_80022A50(obj)) {
                obj->unk6 = 0;
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                    slope = D_1F80027E;
                    obj->unkB2 = slope;
                    *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                    obj->unk8C = (-slope * 4) & 255;
                    data[3] = 0;
                    obj->unk5 = 1;
                    *(s16 *)&obj->unkAC = 1;
                    animation = D_8013EFEC;
                    goto setAnimation;
                } else {
                    obj->unk5 = 7;
                }
            } else {
                func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
            }
        }
        break;
    case 7:
        if (data[4]) {
            func_80022684(obj);
            obj->y.h.i--;
        } else {
            func_80022618(obj, 1 - obj->unk2E);
            obj->y.h.i++;
        }
        if (func_80022A50(obj)) {
            if (data[4]) {
                data[4] = 0;
                obj->unk2E = 1 - obj->unk2E;
            } else if (obj->unk2E & 1) {
                obj->unk8C = 192;
                obj->unk2E = 0;
            } else {
                obj->unk8C = 64;
                obj->unk2E = 1;
            }
            obj->unk6 = 2;
            *(s16 *)&obj->unkAC = 1;
            do {
                target = obj;
            } while (0);
            animation = D_8013EFEC;
            goto applyAnimation;
        }
        break;
    case 9:
        func_80022684(obj);
        if (func_80022A50(obj)) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->y.h.i += 4;
        }
        break;
    case 10:
        if (data[4]) {
            obj->y.h.i--;
        } else {
            obj->y.h.i++;
        }
        if (func_80022A50(obj)) {
            if (data[4]) {
                data[4] = 0;
                if (obj->unk2E & 1) {
                    obj->unk2E = 0;
                    obj->unk8C = 64;
                } else {
                    /* Preserve the rotation store before the facing change. */
                    *(volatile s32 *)&obj->unk8C = 192;
                    obj->unk2E = 1;
                }
            } else if (obj->unk2E & 1) {
                obj->unk8C = 192;
                obj->unk2E = 0;
                obj->unk40->h.i -= 3;
            } else {
                obj->unk8C = 64;
                obj->unk2E = 1;
                obj->unk40->h.i += 3;
            }
            obj->unk6 = 2;
            *(s16 *)&obj->unkAC = 1;
            do {
                target = obj;
            } while (0);
            animation = D_8013EFE8[1];
            goto applyAnimation;
        }
        break;
    case 11:
    case 13:
        {
            /* Advance the phase in v1 before reversing the facing in v0. */
            register u32 phase asm("v1") = obj->unk6;
            obj->unk8C = 128;
            *(void **)((u8 *)obj + 0x28) = D_80077208;
            *(s16 *)&obj->unkAC = 22;
            obj->unk69 = 0;
            phase++;
            *(u16 *)((u8 *)obj + 0x2E) = 1 - obj->unk2E;
            obj->unk6 = phase;
        }
        animation = D_8013F040;
setAnimation:
        target = obj;
applyAnimation:
        target->unk24 = animation;
        func_800229FC(target);
        break;
    case 12:
        func_80022684(obj);
        obj->y.w += 0x5000;
        if (func_80022A50(obj)) {
            obj->unk6 = 0;
            obj->y.h.i -= 4;
            if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
                obj->unk8C = (-D_1F80027E * 4 + 128) & 255;
                data[3] = 0;
                obj->unk5 = 8;
            } else {
                obj->unk5 = 7;
            }
        }
        break;
    case 14:
        func_80022684(obj);
        if (func_80022A50(obj)) {
            obj->unk69 = 0;
            obj->y.h.i -= 3;
            obj->unk6++;
        }
        break;
    case 15:
        obj->unk6 = 0;
        if (obj->unk69 == 4) {
            data[3] = 1;
            obj->unk69 = 0;
            obj->unk5 = 8;
        } else if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk69 = 0;
            obj->unk8C = (-D_1F80027E * 4 + 128) & 255;
            data[3] = 0;
            obj->unk5 = 8;
        } else {
            obj->unk5 = 7;
        }
        break;
    }
}

extern void *D_8013EFFC, *D_8013EFF4;

/* Jump toward the ceiling, slow sideways motion and rotate into alignment. */
void func_801288C0(Obj *obj) {
    s16 *data = (s16 *)&obj->unkB4;
    s16 delta;

    switch (obj->unk6) {
    case 0:
        obj->unk69 = 0;
        obj->unk9C = 0;
        *(s16 *)&obj->unkAC = 5;
        obj->unk6++;
        obj->unk24 = D_8013EFFC;
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk9C = 1;
        *(s16 *)&obj->unkAC = 3;
        obj->unk24 = D_8013EFF4;
        func_800229FC(obj);
        obj->unk28 = D_80077214;
        if ((u32)(obj->unk8C - 33) < 192) {
            obj->unk80 = 768;
            obj->unk6 = 7;
            if (obj->unk8C & 128) {
                obj->unk2E = 0;
            } else {
                obj->unk2E = 1;
            }
        } else {
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->unk8C = 0;
        obj->unk82 = -1024;
        obj->unk6++;
        /* fall through */
    case 4:
        func_80022A50(obj);
        obj->unk82 += 32;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 1;
            obj->unk6++;
        } else if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk82 = 0;
        }
        break;
    case 5:
        obj->unk8C = 0;
        if (obj->unk22) {
            obj->unk82 = -1280;
            goto setJump; /* Keep the fixed speed path separate from the random choice. */
        }
        if (D_8013BB00[func_80022570() & 15]) {
            obj->unk82 = -1280;
        } else {
            obj->unk82 = -1024;
        }
    setJump:
        obj->unk9C = 1;
        obj->unk69 = 0;
        *(s16 *)&obj->unkAC = 12;
        obj->unk6++;
        obj->unk24 = D_8013F018;
        func_800229FC(obj);
        break;
    case 6:
        func_80022A50(obj);
        if (obj->unk22) {
            s32 reached = obj->y.h.i <= (s16)obj->unkB6;

            if (reached) {
                obj->unk82 += 64;
            } else if (obj->unk82 > -256) {
                obj->unk82 = -256;
            }
        } else {
            obj->unk82 += 64;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk5 = 5;
            obj->unk6 = 0;
            break;
        }
        if (obj->unk69 == 4 || func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk82 = 0;
            if (obj->unk69 == 4) {
                data[3] = 1;
                obj->unkB2 = 128;
            } else {
                obj->unkB2 = (-(u16)D_1F80027E * 4 + 128) & 255;
                data[3] = 0;
            }
            delta = obj->unk8C - (u16)obj->unkB2;
            if ((delta & 255u) > 128u) {
                obj->unk6 = 8;
            } else {
                obj->unk6 = 9;
            }
        }
        break;
    case 7:
        obj->unk80 -= 16;
        if (obj->unk80 < 0) {
            obj->unk80 = 0;
            obj->unk6 = 3;
        }
        if (obj->unk2E & 1) {
            if (obj->unk8C) {
                obj->unk8C--;
            }
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            if (obj->unk8C) {
                obj->unk8C++;
            }
            obj->unk40->w += obj->unk80 * 256;
        }
        obj->unk8C &= 255;
        obj->y.w -= 32768;
        func_80022A50(obj);
        func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16));
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->unkB4;
            s32 facing;
            s16 offset;

            if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
                wall[3] = 1;
            } else {
                facing = obj->unk2E & 1;
                offset = 16;
                if ((u16)facing) {
                    offset = -16;
                }
                if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
                    wall[3] = 0;
                }
            }
        }
        break;
    case 8:
        obj->unk8C += 2;
        delta = obj->unk8C - (u16)obj->unkB2;
        if ((delta & 255u) < 128u) {
            if (obj->unk22) {
                obj->unk2E = obj->unk40->h.i > (s16)obj->unkB4;
            } else {
                obj->unk2E = D_1F80016A < obj->unk40->h.i;
            }
            /* Write rotation before selecting the animation. */
            *(s32 *)((u8 *)obj + 0x8C) = obj->unkB2;
            obj->unk5 = 8;
            obj->unk6 = 0;
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_8013EFEC;
            func_800229FC(obj);
        }
        break;
    case 9:
        obj->unk8C -= 2;
        delta = obj->unk8C - (u16)obj->unkB2;
        if ((delta & 255u) > 128u) {
            if (obj->unk22) {
                obj->unk2E = obj->unk40->h.i > (s16)obj->unkB4;
            } else {
                obj->unk2E = D_1F80016A < obj->unk40->h.i;
            }
            /* Write rotation before selecting the animation. */
            *(s32 *)((u8 *)obj + 0x8C) = obj->unkB2;
            obj->unk5 = 8;
            obj->unk6 = 0;
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_8013EFEC;
            func_800229FC(obj);
        }
        break;
    }
}

/* Rotate upright while falling and change state on landing or a scripted hit. */
void func_80128E64(Obj *obj) {
    s32 landed;
    switch (obj->unk6) {
    case 0:
        obj->unk9C = 2;
        if (!obj->unk8C) {
            obj->unk6 = 3;
        } else if (obj->unk8C >= 128) {
            obj->unk6 = 1;
        } else {
            obj->unk6 = 2;
        }
        break;
    case 1:
        obj->unk8C += 4;
        if (obj->unk8C >= 256) {
            obj->unk6 = 3;
            obj->unk8C = 0;
        }
        obj->unk82 += 8;
        obj->y.w += obj->unk82 * 256;
        break;
    case 2:
        obj->unk8C -= 4;
        if (obj->unk8C <= 0) {
            obj->unk6 = 3;
            obj->unk8C = 0;
        }
        obj->unk82 += 8;
        obj->y.w += obj->unk82 * 256;
        break;
    case 3:
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk69 = 0;
        obj->unk6A = 1;
        obj->unk6++;
        /* fall through */
    case 4:
        if (obj->unk6A == 2) {
            obj->unkF = -11;
            func_8001FFE8(95);
            /* Set both bounds before selecting the next animation. */
            *(volatile s16 *)&obj->unk6C = 12;
            *(volatile s16 *)&obj->unk6E = 24;
            obj->unk5 = 6;
            obj->unk6 = 0;
            *(s16 *)&obj->unkAC = 5;
            obj->unk24 = D_8013EFFC;
            func_800229FC(obj);
            break;
        }
        {
            s16 slope;

            func_80022A50(obj);
            obj->unk82 += 16;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 * 256;
            if (obj->unk69 == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                obj->unkBA = 1;
                landed = 1;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk69 = 0;
                slope = D_1F80027E;
                obj->unkB2 = slope;
                *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                obj->unkBA = 0;
                obj->unk8C = (-slope * 4) & 255;
                landed = 1;
            } else {
                landed = 0;
            }
        }
        if (landed) {
            obj->unk6C = 12;
            obj->unk6E = 24;
            obj->unk9C = 0;
            obj->unk6A = 0;
            obj->unk69 &= 1;
            func_80127448(obj);
            obj->unk6 = 0;
        }
        break;
    }
}

extern u8 D_80077220[];

/* Travel toward the target and turn when a ceiling or wall is detected. */
void func_801290E4(Obj *obj) {
    s32 atWall;
    s16 delta;
    s16 *data = (s16 *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
        obj->unk9C = 1;
        if (obj->unk22) {
            obj->unk28 = D_80077220;
            obj->unk20 = 500;
        } else {
            if (D_8013BB00[func_80022570() & 15]) {
                obj->unk28 = D_80077214;
            } else {
                obj->unk28 = D_80077220;
            }
            if (!D_8013BB00[func_80022570() & 15]) {
                obj->unk20 = 60;
            } else {
                obj->unk20 = 120;
            }
        }
        obj->unk6++;
        if (obj->unk22) {
            obj->unk2E = obj->unk40->h.i > (s16)obj->unkB4;
        } else {
            obj->unk2E = D_1F80016A < obj->unk40->h.i;
        }
        break;
    case 1:
        func_80022A50(obj);
        func_80022684(obj);
        if (!obj->unk22) {
            if (obj->unk2E) {
                if (obj->unk40->h.i <= D_1F80016A) {
                    obj->unk6 = 0;
                    obj->unk5 = 4;
                    break;
                }
            } else if (D_1F80016A <= obj->unk40->h.i) {
                obj->unk6 = 0;
                obj->unk5 = 4;
                break;
            }
        } else {
            s32 facing = obj->unk40->h.i > data[0];

            if (facing != obj->unk2E) {
                obj->unk6 = 0;
                obj->unk5 = 4;
                break;
            }
        }
        if (obj->unk69 == 4 || func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk82 = 0;
            if (obj->unk69 == 4) {
                data[3] = 1;
                obj->unkB2 = 128;
            } else {
                obj->unkB2 = (-(u16)D_1F80027E * 4 + 128) & 255;
                data[3] = 0;
            }
            delta = obj->unk8C - (u16)obj->unkB2;
            obj->unk5 = 3;
            if ((delta & 255u) > 128u) {
                obj->unk6 = 8;
            } else {
                obj->unk6 = 9;
            }
            break;
        }
        if (--obj->unk20 == -1) {
            obj->unk20 = 128;
            obj->unk6 = 0;
            obj->unk5 = 4;
            break;
        }
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->unkB4;
            s32 facing;
            s16 offset;

            if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
                wall[3] = 1;
                atWall = 1;
            } else {
                facing = obj->unk2E & 1;
                offset = 16;
                if ((u16)facing) {
                    offset = -16;
                }
                if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
                    wall[3] = 0;
                    atWall = 1;
                } else {
                    atWall = 0;
                }
            }
        }
        if (atWall) {
            if (obj->unk2E) {
                obj->unk6 = 3;
            } else {
                obj->unk6 = 2;
            }
        }
        break;
    case 2:
        obj->unk8C = (obj->unk8C + 2) & 255;
        if (obj->unk8C > 64) {
            obj->unk8C = 64;
            obj->unk5 = 2;
            obj->unk6 = 2;
            obj->unk9C = 0;
            data[4] = 0;
            if (obj->unk22) {
                if (obj->y.h.i > (s16)obj->unkB6) {
                    obj->unkB0 = 0;
                } else {
                    obj->unkB0 = 1;
                }
            } else if (obj->y.h.i > D_1F80016E) {
                obj->unkB0 = 0;
            } else {
                obj->unkB0 = 1;
            }
            /* Write the movement table before reading the animation. */
            *(void **)((u8 *)obj + 0x28) = D_800771FC;
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_8013EFEC;
            func_800229FC(obj);
        }
        break;
    case 3:
        obj->unk8C = (obj->unk8C - 2) & 255;
        if (obj->unk8C < 192) {
            obj->unk8C = 192;
            obj->unk5 = 2;
            obj->unk6 = 2;
            obj->unk9C = 0;
            if (obj->unk22) {
                if (obj->y.h.i > (s16)obj->unkB6) {
                    obj->unkB0 = 0;
                } else {
                    obj->unkB0 = 1;
                }
            } else if (obj->y.h.i > D_1F80016E) {
                obj->unkB0 = 0;
            } else {
                obj->unkB0 = 1;
            }
            data[4] = 0;
            /* Write the movement table before reading the animation. */
            *(void **)((u8 *)obj + 0x28) = D_800771FC;
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_8013EFEC;
            func_800229FC(obj);
        }
        break;
    }
}

extern void *D_8013F000, *D_8013F004, *D_8013F044;

/* Lift the player, release them near the top of the jump and resume movement. */
void func_801295C8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk9C = 1;
        obj->unk6++;
        /* fall through */
    case 1:
        if (func_80022A50(obj)) {
            /* Keep velocity ahead of the animation state change. */
            *(s16 *)((u8 *)obj + 0x82) = -1024;
            *(s16 *)&obj->unkAC = 6;
            obj->unk6++;
            obj->unk24 = D_8013F000;
            func_800229FC(obj);
        }
        D_800A5398.unk69 = 1;
        D_800A53D8[1] = obj->unk40->h.i;
        {
            s16 baseY = D_800A5398.y.h.i - 24;
            obj->unk7E = obj->y.h.i - baseY;
        }
        if (obj->unk7E) {
            if (obj->unk7E < 0) {
                D_800A53AE--;
            } else {
                D_800A53AE++;
            }
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->unk82 += 16;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk6++;
        } else if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk82 = 0;
        }
        D_800A5398.unk69 = 1;
        D_800A53D8[1] = obj->unk40->h.i;
        D_800A53AE = obj->y.h.i + (D_800A540A - D_800A5398.unk70);
        break;
    case 3:
        obj->unkF = -9;
        obj->unk6A = 0;
        D_800A53C6 = 2;
        D_800A5416 = 0;
        D_800A5398.unk0 = 2;
        D_800A539C = 2;
        D_800A539D = 0;
        D_800A539E = 1;
        func_800505B0((u8 *)&D_800A5398, 1);
        D_800A5416 = 512;
        *(s16 *)&obj->unkAC = 7;
        obj->unk6++;
        obj->unk24 = D_8013F004;
        func_800229FC(obj);
        break;
    case 4:
        if (func_80022A50(obj)) {
            obj->unk0 = 1;
            obj->unk6++;
        }
        break;
    case 5:
        obj->unk6++;
        if (!D_8013BB00[func_80022570() & 15]) {
            obj->unk20 = 50;
        } else {
            obj->unk20 = 80;
        }
        *(s16 *)&obj->unkAC = 23;
        obj->unk24 = D_8013F044;
        func_800229FC(obj);
        break;
    case 6:
        func_80022684(obj);
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 128;
            obj->unk5 = 7;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Fall until contact, then align with the ground and choose the facing direction. */
void func_80129904(Obj *obj) {
    s32 landed;
    switch (obj->unk6) {
    case 0:
        obj->unk9C = 2;
        obj->unk69 = 0;
        obj->unk6A = 0;
        /* Keep the reset before the animation change. */
        *(volatile s32 *)&obj->unk8C = 0;
        *(volatile s16 *)&obj->unk82 = 0;
        *(s16 *)&obj->unkAC = 6;
        obj->unk6++;
        obj->unk24 = D_8013F000;
        func_800229FC(obj);
        break;
    case 1:
        {
            s16 slope;

            func_80022A50(obj);
            obj->unk82 += 16;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 * 256;
            if (obj->unk69 == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                obj->unkBA = 1;
                landed = 1;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk69 = 0;
                slope = D_1F80027E;
                obj->unkB2 = slope;
                *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                obj->unkBA = 0;
                obj->unk8C = (-slope * 4) & 255;
                landed = 1;
            } else {
                landed = 0;
            }
        }
        if (landed) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk69 &= 1;
            if (obj->unk22) {
                obj->unk2E = obj->unk40->h.i > (s16)obj->unkB4;
            } else {
                obj->unk2E = D_1F80016A < obj->unk40->h.i;
            }
        }
        break;
    }
}

extern u8 D_8013BB10[];

/* Follow the ceiling until a wall, gap or timeout changes the movement mode. */
void func_80129ACC(Obj *obj) {
    s32 atWall;
    s16 *data = (s16 *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        /* Scalar writes keep the state fields ahead of each animation load. */
        *(s16 *)((u8 *)obj + 0xBC) = 1;
        *(s16 *)&obj->unkAC = 1;
        obj->unk6++;
        obj->unk24 = D_8013EFEC;
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk1 && !((D_1F8001F8 + D_1F800198) & 15)) {
            func_8001FFE8(94);
        }
        func_80022A50(obj);
        if (data[3]) {
            {
                u16 angle = obj->unk8C;
                s16 speed = *(s16 *)obj->unk28;

                if (!obj->unk2E) {
                    angle += 128;
                }
                angle &= 255;
                obj->unk40->w += (D_8007DB88[angle] * speed) >> 4;
                obj->y.w += (D_8007D788[angle] * speed) >> 4;
            }
            obj->y.h.i -= 2;
        } else {
            func_80022684(obj);
            obj->y.h.i -= 3;
        }
        {
            /* A local base keeps the wall flag writes relative to the object. */
            s16 *wall = (s16 *)&obj->unkB4;
            s32 facing;
            s16 offset;

            if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
                wall[3] = 1;
                atWall = 1;
            } else {
                facing = obj->unk2E & 1;
                offset = 16;
                if ((u16)facing) {
                    offset = -16;
                }
                if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
                    wall[3] = 0;
                    atWall = 1;
                } else {
                    atWall = 0;
                }
            }
        }
        if (atWall) {
            data[4] = 1;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 1;
            break;
        }
        if (obj->unk69 == 4) {
            data[3] = 1;
            obj->unk69 = 0;
        } else if (!func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            data[4] = 1;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 0;
            break;
        } else {
            obj->unk69 = 0;
            obj->unk8C = (-D_1F80027E * 4 + 128) & 255;
            data[3] = 0;
        }
        if (--obj->unk20 == -1) {
            obj->unk20 = 128;
            obj->unk6++;
        }
        break;
    case 2:
        func_80127448(obj);
        obj->unk6 = 0;
        if (obj->unk5 == 1) {
            if (D_8013BB00[func_80022570() & 15]) {
                obj->unk28 = D_80077208;
            } else {
                obj->unk28 = D_80077214;
            }
            if (D_8013BB10[func_80022570() & 7]) {
                obj->unk20 = 300;
                obj->unkA7 = 0;
            } else {
                obj->unk20 = 200;
                obj->unkA7 = 1;
            }
            obj->unk5 = 8;
            obj->unk6 = 1;
        } else if (obj->unk5 == 3) {
            obj->unk5 = 4;
            *(s16 *)((u8 *)obj + 0x82) = 0;
            obj->unk6 = 0;
            *(s16 *)&obj->unkAC = 12;
            obj->unk24 = D_8013F018;
            func_800229FC(obj);
        }
        break;
    }
}

extern void *D_8013F034, *D_8013F038;

/* Launch the object, slide to a stop on landing and wait for recovery. */
void func_80129E9C(Obj *obj) {
    s32 wallHit;
    s32 landed;
    /* Keep the phase in v1 and facing in a0 to load the phase first.
       Reuse v1 for the recovery timer so the phase can advance in v0. */
    register u32 phase asm("v1");
    register u32 facing asm("a0");
    register s32 timer asm("v1");

    switch (obj->unk6) {
    case 0:
        if (!obj->unk98) {
            obj->unk0 = 2;
            obj->unk5 = 2;
            obj->unk2E = obj->unk7A;
            func_800E92D4(500, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        phase = obj->unk6;
        obj->unk9C = 1;
        facing = (u16)obj->unk7A;
        *(s16 *)((u8 *)obj + 0x82) = -1024;
        *(void **)((u8 *)obj + 0x28) = D_8007722C;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        obj->unk6 = phase + 1;
        obj->unk2E = 1 - facing;
        if (*(s16 *)&obj->unkAC == 13 || *(s16 *)&obj->unkAC == 19) {
            *(s16 *)&obj->unkAC = 15;
        } else {
            *(s16 *)&obj->unkAC = 13;
        }
        obj->unk24 = D_8013EFE8[*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk7A);
        {
            s32 facing = obj->unk7A & 1;
            s16 offset = 16;

            if (facing) {
                offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
                obj->unkBA = 0;
            }
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk82 = 0;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        func_80022618(obj, obj->unk7A);
        {
            s32 facing = obj->unk7A & 1;
            s16 offset = 16;

            if (facing) {
                offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
                obj->unkBA = 0;
            }
        }
        {
            s16 slope;

            if (obj->unk69 == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                obj->unkBA = 1;
                landed = 1;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk69 = 0;
                slope = D_1F80027E;
                obj->unkB2 = slope;
                *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                obj->unkBA = 0;
                obj->unk8C = (-slope * 4) & 255;
                landed = 1;
            } else {
                landed = 0;
            }
        }
        if (landed) {
            obj->unk80 = 384;
            obj->unk6++;
        }
        break;
    case 3:
        func_800226B0(obj);
        {
            s16 slope;

            if (obj->unk69 == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                obj->unkBA = 1;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk69 = 0;
                slope = D_1F80027E;
                obj->unkB2 = slope;
                *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                obj->unkBA = 0;
                obj->unk8C = (-slope * 4) & 255;
            }
        }
        if (obj->unk7A & 1) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        {
            s32 facing = obj->unk7A & 1;
            s16 offset = 16;

            if (facing) {
                offset = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
                obj->unkBA = 0;
                wallHit = 1;
            } else {
                wallHit = 0;
            }
        }
        if (wallHit) {
            obj->unk80 = 0;
        }
        obj->unk80 -= 32;
        if (obj->unk80 < 0) {
            timer = 120;
            obj->unk20 = timer;
            /* Keep the reset before the phase change. */
            *(volatile s16 *)&obj->unk80 = 0;
            obj->unk6++;
            if (*(s16 *)&obj->unkAC == 13) {
                *(s16 *)((u8 *)obj + 0x50) = 12;
                obj->unk0 = 1;
                *(s16 *)((u8 *)obj + 0x4E) = 0;
                *(s16 *)&obj->unkAC = 19;
                obj->unk24 = D_8013F034;
                func_800229FC(obj);
            }
#ifndef VERSION_JP
            else {
                func_8002E404((u8 *)obj);
            }
#endif
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 128;
            obj->unk6++;
            if (*(s16 *)&obj->unkAC == 19) {
                *(s16 *)((u8 *)obj + 0x4E) = 7;
                *(s16 *)((u8 *)obj + 0x50) = 14;
                *(s16 *)&obj->unkAC = 20;
                obj->unk24 = D_8013F038;
                func_800229FC(obj);
            }
        }
        func_800226B0(obj);
        {
            s16 slope;

            if (obj->unk69 == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                obj->unkBA = 1;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk69 = 0;
                slope = D_1F80027E;
                obj->unkB2 = slope;
                *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                obj->unkBA = 0;
                obj->unk8C = (-slope * 4) & 255;
            }
        }
        break;
    case 5:
        if (func_80022A50(obj)) {
            *(s16 *)((u8 *)obj + 0x6C) = 12;
            *(s16 *)((u8 *)obj + 0x6E) = 24;
            obj->unk0 = 1;
            obj->unk68 = 0;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk9C = 0;
        }
        func_800226B0(obj);
        {
            s16 slope;

            if (obj->unk69 == 1) {
                *(s16 *)((u8 *)obj + 0xAE) = -1;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                obj->unkBA = 1;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                obj->unk69 = 0;
                slope = D_1F80027E;
                obj->unkB2 = slope;
                *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                obj->unkBA = 0;
                obj->unk8C = (-slope * 4) & 255;
            }
        }
        break;
    }
}

extern void *D_8013F00C;

/* Launch the sprite, accelerate it downward and spin it according to facing. */
void func_8012A4BC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unkB = 1;
        obj->unkF = 4;
        /* Scalar writes keep the facing mask after the animation index. */
        *(s16 *)((u8 *)obj + 0x82) = -1024;
        *(void **)((u8 *)obj + 0x28) = D_8007722C;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        *(u16 *)((u8 *)obj + 0x2E) &= 1;
        obj->unk6++;
        obj->unk24 = D_8013F00C;
        func_800229FC(obj);
        break;
    case 1:
        if (!obj->unk98) {
            func_80022684(obj);
        } else {
            func_80022618(obj, 1 - obj->unk2E);
        }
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

void func_80127608(Obj *);
void func_8012791C(Obj *);
extern void *D_8013F008, *D_8013F028;

/* Dispatch movement and hit reactions, reset offscreen and follow a scripted jump. */
void func_8012A60C(Obj *obj) {
    s32 landed;
    s16 *data = (s16 *)&obj->unkB4;
    s32 model;
    s32 jitter;
    s16 base;
    /* Keep both repeated bounds available while v0 advances the state. */
    register s32 width asm("a0");
    register s32 diameter asm("v1");

    switch (obj->unk4) {
    case 0:
        if (!obj->unk5) {
            data[3] = 0;
            data[0] = obj->unk40->h.i;
            data[1] = obj->y.h.i;
            /* Save the depth before loading the model. */
            do {
                data[2] = obj->unk44->h.i;
                width = 12;
            } while (0);
            model = D_1F8002D0;
            obj->unk1E = 1;
            obj->unk22 = 0;
            obj->unkD = 0;
            obj->unk68 = 0;
            obj->unkA7 = 0;
            obj->unk3C = model;
            data[4] = 0;
            /* Scalar stores preserve the order of the bounds and state updates. */
            *(s16 *)((u8 *)obj + 0x4E) = 7;
            *(s16 *)((u8 *)obj + 0x50) = 14;
            *(s16 *)((u8 *)obj + 0x70) = 16;
            diameter = 24;
            *(s16 *)((u8 *)obj + 0x4A) = diameter;
            *(s16 *)((u8 *)obj + 0x6E) = diameter;
            *(s16 *)((u8 *)obj + 0x48) = width;
            *(s16 *)((u8 *)obj + 0x6C) = width;
            *(s16 *)((u8 *)obj + 0x72) = 32;
            obj->unk5++;
        } else {
            obj->unk0 = 1;
            obj->unkF = -9;
            obj->unk6A = 0;
            obj->unk9E = 0;
            obj->unk69 = 0;
            *(s16 *)((u8 *)obj + 0xB0) = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s32 *)((u8 *)obj + 0x88) = 0;
            *(s32 *)((u8 *)obj + 0x84) = 0;
            *(s16 *)((u8 *)obj + 0x22) = 0;
            obj->unk5 = 0;
            *(s16 *)((u8 *)obj + 0x98) = 3;
            *(s16 *)((u8 *)obj + 0x9A) = 3;
            *(void **)((u8 *)obj + 0x24) = NULL;
            obj->unk4++;
        }
        break;
    case 1:
        if (obj->unkC == 1 && D_8009C216 == 1) {
            obj->unk4 = 5;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
        }
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        if (!obj->unk9E) {
            switch (obj->unk5) {
            case 0:
                func_80127608(obj);
                break;
            case 1:
                func_8012791C(obj);
                break;
            case 2:
                func_80127D64(obj);
                break;
            case 3:
                func_801288C0(obj);
                break;
            case 4:
                func_80128E64(obj);
                break;
            case 5:
                func_801290E4(obj);
                break;
            case 6:
                func_801295C8(obj);
                break;
            case 7:
                func_80129904(obj);
                break;
            case 8:
                func_80129ACC(obj);
                break;
            }
            if (!((D_1F8001F8 + D_1F800198) & 7)) {
#ifdef VERSION_EU
                if (obj->y.h.i > D_800A38EA + 160 ||
#else
                if (obj->y.h.i > D_800A38EA + 152 ||
#endif
                    (u16)(obj->unk40->h.i + 170 - D_800A38E4) > D_800A38E6 + 176) {
                    obj->unk4 = 3;
                    obj->unk0 = 2;
                    obj->unk1 = 0;
                }
            }
        } else if (!obj->pad9F[0]) {
            obj->unkD2 = obj->unk40->h.i;
            obj->pad9F[0] = 15;
        } else {
            jitter = func_80022570() & 3;
            /* Narrow the base before adding the random displacement. */
            base = obj->unkD2 - 2;
            obj->unk40->h.i = base + jitter;
            if (!--obj->pad9F[0]) {
                obj->unk9E = 0;
                obj->unk40->h.i = obj->unkD2;
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            func_80129E9C(obj);
            func_80022E44(obj);
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
                obj->unk9C = 0;
                func_80029734(1, 6);
                *(s16 *)((u8 *)obj + 0x70) = 4;
                *(s16 *)((u8 *)obj + 0x72) = 20;
                *(s16 *)&obj->unkAC = 8;
                obj->unk6++;
                obj->unk24 = D_8013F008;
                func_800229FC(obj);
                break;
            case 1:
                break;
            case 2:
                obj->unk6++;
                *(s16 *)&obj->unkAC = 9;
                obj->unk24 = D_8013F00C;
                func_800229FC(obj);
                break;
            }
            func_80022E44(obj);
            break;
        case 2:
            func_8012A4BC(obj);
            if (!func_80022E44(obj)) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 3:
        obj->unkF = -9;
        obj->unkB = 0;
        obj->unk40->h.i = data[0];
        obj->y.h.i = data[1];
        obj->unk44->h.i = data[2];
        obj->unk4++;
        break;
    case 4:
        if (obj->unkC == 1 && D_8009C216 == 1) {
            obj->unk4 = 5;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
        }
        if (!((D_1F8001F8 + D_1F800198) & 15) && !func_80022F6C(obj)) {
            *(s16 *)((u8 *)obj + 0x70) = 16;
            *(s16 *)((u8 *)obj + 0x72) = 32;
            obj->unk4 = 0;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    case 5:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk40->h.i = 772;
            *(s16 *)((u8 *)obj + 0x16) = -474;
            obj->unk44->h.i = data[2];
            obj->unk0 = 3;
            obj->unkF = -9;
            *(s16 *)((u8 *)obj + 0x70) = 16;
            *(s16 *)((u8 *)obj + 0x72) = 32;
            obj->unk9E = 0;
            obj->unk6A = 0;
            obj->unk69 = 0;
            *(s16 *)((u8 *)obj + 0xB0) = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            obj->unk5++;
            data[4] = 0;
            *(s16 *)&obj->unkAC = 16;
            obj->unk24 = D_8013F028;
            func_800229FC(obj);
            break;
        case 1:
            func_80022A50(obj);
            if (D_8009C216 == 2) {
                obj->unk5++;
            }
            break;
        case 2:
            func_80022A50(obj);
            if (D_8009C216 == 3) {
                obj->unk5++;
            }
            D_1F80018C = obj->unk40->w;
            D_1F800190 = obj->y.w;
            break;
        case 3:
            func_80022A50(obj);
            obj->y.h.i -= 4;
            if (obj->y.h.i < -940) {
                obj->unk82 = -1024;
                obj->unk5++;
            }
            obj->unk8C = (obj->unk8C - 6) & 255;
            D_1F80018C = obj->unk40->w;
            D_1F800190 = obj->y.w;
            break;
        case 4:
            func_80022A50(obj);
            obj->unk82 += 16;
            obj->y.w += obj->unk82 * 256;
            if (obj->unk82 > 0) {
                obj->unk69 = 0;
                obj->unk5++;
            }
            obj->unk8C = (obj->unk8C - 6) & 255;
            D_1F80018C = obj->unk40->w;
            D_1F800190 = obj->y.w;
            break;
        case 5:
            func_80022A50(obj);
            obj->unk82 += 16;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 * 256;
            obj->unk8C = (obj->unk8C - 6) & 255;
            D_1F80018C = obj->unk40->w;
            D_1F800190 = obj->y.w;
            {
                s16 slope;

                if (obj->unk69 == 1) {
                    *(s16 *)((u8 *)obj + 0xAE) = -1;
                    obj->unkB2 = 0;
                    obj->unk69 = 0;
                    obj->unkBA = 1;
                    landed = 1;
                } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                    obj->unk69 = 0;
                    slope = D_1F80027E;
                    obj->unkB2 = slope;
                    *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
                    obj->unkBA = 0;
                    obj->unk8C = (-slope * 4) & 255;
                    landed = 1;
                } else {
                    landed = 0;
                }
            }
            if (landed) {
                obj->unk5++;
            }
            break;
        case 6:
            func_80022A50(obj);
            break;
        }
        break;
    }
}

extern u8 D_8013BB38[][4];

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 func_8012AE50(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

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
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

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
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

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

/* Check the facing flag, then probe at the rotated 16-unit offset. */
s32 func_8012AFBC(Obj *obj) {
    s16 *work = (s16 *)&obj->unkB4;
    s16 dx, dy;

    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->unk2E) {
        work[2] = -16;
    } else {
        work[2] = 16;
    }
    work[1] = (u8)work[1];
    if (work[1]) {
        dy = (work[2] * D_8007D788[work[1]]) >> 12;
        dx = (work[2] * D_8007DB88[work[1]]) >> 12;
    } else {
        dy = 0;
        dx = work[2];
    }
    return func_80044694(obj, obj->unk40->h.i + dx, obj->y.h.i + dy) != 0;
}

extern Frame8 *D_8013CE60, *D_8013CE64;

/* Optionally pause, follow the ground, and emit a pair of effects at the edge. */
void func_8012B0A4(Obj *obj) {
    s32 pause;
    s16 slope;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        pause = func_80022570() & 1;
        if (!obj->unkC) {
            pause = 0;
        }
        if (!pause) {
            obj->unk7 = 2;
            func_80022474(obj);
            break;
        }
        /* Set the timer before advancing the state. */
        *(volatile s16 *)&obj->unk20 = 60;
        *(s16 *)&obj->unkAC = 1;
        obj->unk7++;
        obj->unk24 = D_8013CE64;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        func_8012AE50(obj);
        if (--obj->unk20 != -1) {
            break;
        }
        obj->unk7++;
        func_80022474(obj);
        /* fall through */
    case 2:
        /* Install the movement table before advancing the state. */
        *(void *volatile *)&obj->unk28 = D_8007722C;
        *(s16 *)&obj->unkAC = 0;
        obj->unk7++;
        obj->unk24 = D_8013CE60;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 3:
        func_80022644(obj);
        func_8012AE50(obj);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)((u8 *)obj + 0xAE) = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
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
            obj->unk8C = -slope & 255;
            obj->unkB2 = slope;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
            obj->unk9C = 0;
        }
        if (obj->unk40->h.i > 2370) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            if (obj->unk1) {
                func_800EA16C((s16)(obj->unk40->h.i + 10), 46, obj->unk44->h.i, 1);
                func_800EA16C((s16)(obj->unk40->h.i - 10), 46, obj->unk44->h.i, 1);
            }
        }
        if (obj->unk2E) {
            if (obj->unkB2 <= 0) {
                obj->unk6 = 8;
                obj->unk7 = 0;
            }
        } else if (obj->unkB2 >= 0) {
            obj->unk6 = 8;
            obj->unk7 = 0;
        }
        break;
    }
}
