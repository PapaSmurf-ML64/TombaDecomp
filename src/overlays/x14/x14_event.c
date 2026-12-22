#include "agentS_obj.h"
#include "agentM5_x14.h"

s32 func_80052624(u8 *, u8 *);

/* Reflect a 16-way direction at the screen margins and play a bounce sound. */
u8 func_801189F4(Obj *obj, u8 direction) {
    u8 reflected;
    s32 offset;

    switch (direction) {
    case 0:
        if (obj->unk40->h.i > D_1F800176 + 300) {
            reflected = 8 - direction;
            direction = (reflected + (func_80022570() & 3)) & 15;
            func_8001FFE8(7);
        }
        break;
    case 1:
    case 2:
    case 3:
        if (obj->unk40->h.i > D_1F800176 + 300) {
            reflected = 8 - direction;
            offset = (func_80022570() & 3) - 2;
            direction = (reflected + offset) & 15;
            func_8001FFE8(7);
        } else if (obj->y.h.i < (s16)D_1F800186 - 200) {
            direction = (-direction) & 15;
            func_8001FFE8(7);
        }
        break;
    case 4:
        if (obj->y.h.i < (s16)D_1F800186 - 200) {
            reflected = -direction;
            direction = (reflected + (func_80022570() & 1)) & 15;
            func_8001FFE8(7);
        }
        break;
    case 5:
    case 6:
    case 7:
        if (obj->unk40->h.i < D_1F800176 + 20) {
            direction = (8 - direction) & 15;
            func_8001FFE8(7);
        } else if (obj->y.h.i < (s16)D_1F800186 - 200) {
            direction = (-direction) & 15;
            func_8001FFE8(7);
        }
        break;
    case 8:
        if (obj->unk40->h.i < D_1F800176 + 20) {
            reflected = 8 - direction;
            direction = (reflected + (func_80022570() & 1)) & 15;
            func_8001FFE8(7);
        }
        break;
    case 9:
    case 10:
    case 11:
        if (obj->unk40->h.i < D_1F800176 + 20) {
            reflected = 8 - direction;
            offset = (func_80022570() & 3) - 2;
            direction = (reflected + offset) & 15;
            func_8001FFE8(7);
        } else if (obj->y.h.i > (s16)D_1F800186 - 40) {
            direction = (-direction) & 15;
            func_8001FFE8(7);
        }
        break;
    case 12:
        if (obj->y.h.i > (s16)D_1F800186 - 40) {
            reflected = -direction;
            direction = (reflected + (func_80022570() & 16)) & 15;
            func_8001FFE8(7);
        }
        break;
    case 13:
    case 14:
    case 15:
        if (obj->unk40->h.i > D_1F800176 + 300) {
            direction = (8 - direction) & 15;
            func_8001FFE8(7);
        } else if (obj->y.h.i > (s16)D_1F800186 - 40) {
            direction = (-direction) & 15;
            func_8001FFE8(7);
        }
        break;
    }
    return direction;
}

/* Pull the other object closer until it is within 16 units. */
s32 func_80118C64(Obj *obj, Obj *other) {
    s32 dx = other->unk40->h.i - obj->unk40->h.i;
    s32 dy = other->y.h.i - obj->y.h.i;
    s32 angle;

    if (SquareRoot0(dx * dx + dy * dy) <= 16) {
        return 1;
    }
    obj->unk38 = func_80023168(dx, dy) & 0xFF;
    angle = (obj->unk38 + 128) & 0xFF;
    dy = obj->unk80 * D_8007D788[angle] >> 12;
    dx = obj->unk80 * D_8007DB88[angle] >> 12;
    other->unk40->w += dx << 8;
    other->y.w += dy << 8;
    if ((obj->unk80 -= 32) < 512) {
        obj->unk80 = 512;
    }
    return 0;
}

/* Check facing and distance before pulling in the other object. */
s32 func_80118D9C(Obj *obj, Obj *other) {
    s32 dx, dy;
    /* Keep the facing bit and the subsequent angle differences in v0.
     * Reuse a2 for the angle after testing the facing. */
    register s32 raw asm("v0");
    register s32 angle asm("a2");
    s32 rotation;

    if (!other) {
        goto fail;
    }
    if (!other->unk6A) {
        return 0;
    }
    {
        register s32 facing asm("a2") = 64;

        if (!(other->unk2E & 2)) {
            /* The local unsigned mask keeps the comparison unsigned.
             * A literal threshold changes GCC's choice of register. */
            u32 mask = 1;

            raw = other->unk2E & mask;
            facing = (raw < mask) << 7;
        }
        raw = facing - obj->unk8C;
    }
    if (((raw + 32) & 255U) > 64) {
        return 0;
    }
    dx = other->unk40->h.i - obj->unk40->h.i;
    dy = other->y.h.i - obj->y.h.i;
    raw = func_80023168(dx, dy);
    angle = raw;
    rotation = obj->unk8C;
    /* Separate the byte cast and mask so both use v1. */
    {
        register s32 facing asm("v1") = (u8)angle;

        obj->unkB0 = facing;
    }
    {
        register s32 direction asm("v1") = angle & 255;

        obj->unk38 = direction;
    }
    raw -= rotation;
    if (((raw + 32) & 255U) <= 64) {
        goto checkDistance;
    }
fail:
    return 0;

checkDistance:
    {
        /* Keep the products separate until the distance calculation. */
        register s32 xx asm("v0") = dx * dx;
        register s32 yy asm("v1") = dy * dy;

        return SquareRoot0(xx + yy) <= 40;
    }
}

extern s16 D_80124F84[], D_80124F94[];
extern u8 D_801249C8[], D_80124FA4[], D_80124FAC[];
extern void *D_80129324, *D_80129328, *D_80129334;
void func_80116C1C(Obj *parent, s16 x, s16 y, s16 z);

/* Pull in the linked object, bounce around the screen and set the area flag. */
void func_80118EA8(Obj *obj) {
    Obj *other = (Obj *)D_8009BCB0;
    s16 scale;
    /* Pin the camera offset and Y coordinate for the return velocity calculation. */
    register s32 offset asm("a0");
    u32 enlarged;
    register s32 y asm("v0");
    s32 bit;

    switch (obj->unk6) {
    case 0:
        if (func_80118D9C(obj, other)) {
            func_8001FFE8(D_80124F84[D_8009BCCA]);
            obj->unk80 = 1280;
            obj->unk6++;
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 4;
            other->unk6 = 0;
            other->unk7 = 0;
            obj->unk6A = 1;
        }
        break;
    case 1:
        {
            s32 angle = obj->unk8C;
            u32 delta = (*(u8 *)&obj->unk38 - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->unk8C++;
                    } else {
                        obj->unk8C += 2;
                    }
                } else if (delta < 255) {
                    obj->unk8C -= 2;
                } else {
                    obj->unk8C--;
                }
                obj->unk8C = *(u8 *)&obj->unk8C;
            }
        }
        if (func_80118C64(obj, other)) {
            obj->unkB = 1;
            obj->unkF = 4;
            obj->unk6++;
            D_8009BCA6 = 0;
            if (D_800A5436) {
                D_800A5436 = 0;
                D_800A539C = 5;
                D_800A539D = 0;
                D_800A539E = 0;
            }
            other->unk4 = 2;
            other->unk1 = 0;
            other->unk5 = 4;
            other->unk6 = 1;
            obj->unkA5 = 64;
            /* Group animation changes so GCC can share the final playback call. */
            do {
                obj->unk24 = D_80129324;
                func_800229FC(obj);
            } while (0);
        }
        break;
    case 2:
        enlarged = obj->unkA5 + 2;
        /* Signed byte stores keep the high-bit scale limits sign-extended. */
        if (enlarged >= 128) {
            *(s8 *)&obj->unkA5 = -128;
        } else {
            obj->unkA5 = enlarged;
        }
        {
            s32 angle = obj->unk8C;
            u32 delta = (*(u8 *)&obj->unk38 - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->unk8C++;
                    } else {
                        obj->unk8C += 2;
                    }
                } else if (delta < 255) {
                    obj->unk8C -= 2;
                } else {
                    obj->unk8C--;
                }
                obj->unk8C = *(u8 *)&obj->unk8C;
            }
        }
        if (func_80022A50(obj)) {
            obj->unk80 = 1280;
            *(s8 *)&obj->unkA5 = -128;
            obj->unk6++;
            obj->unkB0 = (obj->unkB0 + 128) & 255;
            do {
                obj->unk24 = D_80129334;
                func_800229FC(obj);
            } while (0);
        }
        if (D_800A5436) {
            D_800A5436 = 0;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        break;
    case 3:
        if (D_800A5436) {
            D_800A5436 = 0;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        enlarged = obj->unkA5 + 2;
        if (enlarged > 255) {
            *(s8 *)&obj->unkA5 = -1;
        } else {
            obj->unkA5 = enlarged;
        }
        func_80022A50(obj);
        obj->unk7E = obj->unk80 * D_8007D788[obj->unkB0] >> 12;
        obj->unk7C = obj->unk80 * D_8007DB88[obj->unkB0] >> 12;
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        if ((obj->unk80 += 64) > 5376) {
            obj->unk80 = 5376;
            obj->unk20 = 90;
            *(s8 *)&obj->unkA5 = -1;
            obj->unk6++;
        }
        obj->unkB0 = func_801189F4(obj, (u16)obj->unkB0 >> 4) << 4;
        break;
    case 4:
        func_80022A50(obj);
        obj->unk7E = obj->unk80 * D_8007D788[obj->unkB0] >> 12;
        obj->unk7C = obj->unk80 * D_8007DB88[obj->unkB0] >> 12;
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unkB0 = func_801189F4(obj, (u16)obj->unkB0 >> 4) << 4;
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 5:
        scale = obj->unkA5 - 1;
        if (scale <= 0) {
            obj->unkA5 = 0;
        } else {
            obj->unkA5 = scale;
        }
        func_80022A50(obj);
        obj->unk7E = obj->unk80 * D_8007D788[obj->unkB0] >> 12;
        obj->unk7C = obj->unk80 * D_8007DB88[obj->unkB0] >> 12;
        obj->unk40->w += obj->unk7C << 8;
        obj->y.w += obj->unk7E << 8;
        obj->unkB0 = func_801189F4(obj, (u16)obj->unkB0 >> 4) << 4;
        if ((obj->unk80 -= 64) < 1024) {
            obj->unk6++;
            /* Keep the two velocity calculations and the area lookup in order. */
            offset = D_1F80016A > D_1F8000EE ? -16 : 16;
            do {
                obj->unk80 = (D_1F800168 + offset - obj->unk40->w) >> 15;
            } while (0);
            offset = D_1F80016C;
            y = obj->y.w + 8;
            offset -= y;
            y = offset >> 15;
            obj->unk82 = y;
            obj->unk20 = 128;
            obj->unkB0 = 64;
            obj->unkF = -9;
            do {
                func_8001F158(D_801249C8[D_8009BCCA]);
            } while (0);
        }
        break;
    case 6:
        scale = obj->unkA5 - 2;
        if (scale <= 0) {
            obj->unkA5 = 0;
        } else {
            obj->unkA5 = scale;
        }
        {
            s32 angle = obj->unk8C;
            u32 delta = (*(u8 *)&obj->unkB0 - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->unk8C++;
                    } else {
                        obj->unk8C += 2;
                    }
                } else if (delta < 255) {
                    obj->unk8C -= 2;
                } else {
                    obj->unk8C--;
                }
                obj->unk8C = *(u8 *)&obj->unk8C;
            }
        }
        func_80022A50(obj);
        obj->unk40->w += obj->unk80 << 8;
        obj->y.w += obj->unk82 << 8;
        if (--obj->unk20 == 0) {
            obj->unk20 = 60;
            obj->unkA5 = 0;
            obj->unkA6 = 0;
            obj->unkA7 = 1;
            obj->unk6++;
#ifndef VERSION_JP
            func_80116C1C(obj, 0, 0, 0);
#endif
        }
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        break;
    case 7:
        enlarged = obj->unkA5 + 2;
        if (enlarged > 255) {
            *(s8 *)&obj->unkA5 = -1;
        } else {
            obj->unkA5 = enlarged;
        }
        obj->unkA6 = obj->unkA5;
        {
            s32 angle = obj->unk8C;
            u32 delta = (*(u8 *)&obj->unkB0 - angle) & 255;

            if (delta) {
                if (delta <= 128) {
                    if (delta < 2) {
                        obj->unk8C++;
                    } else {
                        obj->unk8C += 2;
                    }
                } else if (delta < 255) {
                    obj->unk8C -= 2;
                } else {
                    obj->unk8C--;
                }
                obj->unk8C = *(u8 *)&obj->unk8C;
            }
        }
        func_80022A50(obj);
        if (--obj->unk20 == 0) {
            func_8001FFE8(D_80124F94[D_8009BCCA]);
            obj->unk20 = 60;
            obj->unk6++;
            do {
                obj->unk24 = D_80129328;
                func_800229FC(obj);
            } while (0);
        }
        break;
    case 8:
        enlarged = obj->unkA5 + 2;
        if (enlarged > 255) {
            obj->unk24 = NULL;
            *(s8 *)&obj->unkA5 = -1;
        } else {
            obj->unkA5 = enlarged;
        }
        obj->unkA6 = obj->unkA5;
        if (--obj->unk20 == -1) {
            obj->unk24 = NULL;
            obj->unk6++;
            func_80020C00(1);
            bit = D_80124FAC[D_8009BCCA];
            D_800A38BD = 4;
            D_8009BCA0.unk98B |= 1 << bit;
            func_80029944(D_80124FA4[D_8009BCCA], 1);
        }
        break;
    case 9:
        obj->unk24 = NULL;
        break;
    }
}

extern volatile s16 D_80124FD4, D_80124FD6;
extern volatile s16 D_80124FD8, D_80124FDA;
extern volatile s16 D_80124FDC, D_80124FDE;

/* Move one pixel per update between the area's two height limits. */
void func_801197E8(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        switch (D_8009BCCA) {
        case 1:
            ((volatile Obj *)obj)->unk74 = D_80124FDC;
            obj->unk76 = D_80124FDE;
            break;
        case 5:
            ((volatile Obj *)obj)->unk74 = D_80124FD4;
            obj->unk76 = D_80124FD6;
            break;
        case 7:
            ((volatile Obj *)obj)->unk74 = D_80124FD8;
            obj->unk76 = D_80124FDA;
            break;
        }
        obj->unk7++;
        break;
    case 1:
        if (++obj->y.h.i > obj->unk74) {
            obj->y.h.i = obj->unk74;
            obj->unk7++;
        }
        break;
    case 2:
        if (--obj->y.h.i < obj->unk76) {
            obj->y.h.i = obj->unk76;
            obj->unk7 = 1;
        }
        break;
    }
}

extern s16 D_80124FB4[], D_80124FC4[];
extern volatile s16 D_80124FE0, D_80124FE2;
extern void *D_80129320;

/* Set up the area object and update its orbit, spin or movement between limits. */
void func_8011994C(Obj *obj) {
    Obj *other;
    s32 dx, dy, angle, next;
    u16 *area;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        area = &D_8009BCCA;
        obj->unk84 = 0;
        obj->unk88 = 0;
        angle = D_80124FC4[*area];
        obj->unk8C = angle;
        obj->unkA = 9;
        obj->unk1E = 8;
        obj->unkA6 = 0;
        obj->unkA5 = 0;
        obj->unkA7 = 0;
        obj->unk6A = 0;
        obj->unkD = 1;
        obj->unk38 = angle;
        obj->unk30 = obj->unk8C;
        obj->unk8 = D_80124FB4[*area] << 6 | 15;
        obj->unk3C = D_1F8002DC[0];
        obj->unk24 = D_80129320;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
#ifndef VERSION_JP
        if (D_8009BCA0.unk0) break;
#endif
        switch (D_8009BCCA) {
        case 0:
            other = (Obj *)D_8009BCBC;
            if (!obj->unk6A && other) {
                obj->unk8C = ((4096 - other->unk8C) >> 4) & 255;
                obj->unk40->h.i = other->x.h.i;
                obj->y.h.i = other->y.h.i;
            }
            break;
        case 2:
            other = (Obj *)D_8009BCBC;
            if (!obj->unk6A && other) {
                obj->unk30 = (obj->unk30 + 1) & 255;
                dx = D_8007DB88[obj->unk30];
                dy = D_8007D788[obj->unk30];
                obj->unk40->w = other->unk40->w + (dx * 7 << 8);
                obj->y.w = other->y.w + (dy * 7 << 8);
                obj->unk8C = (obj->unk30 + 128) & 255;
            }
            break;
        case 3:
            if (!obj->unk6A) obj->unk8C = (obj->unk8C - 1) & 255;
            break;
        case 4:
            if (!obj->unk6A) obj->unk8C = (obj->unk8C + 1) & 255;
            break;
        case 5:
            if (!obj->unk6A) {
                obj->unk8C = (obj->unk8C + 1) & 255;
                func_801197E8(obj);
            }
            break;
        case 6:
            if (obj->unk6A) break;
            obj->unk8C = (obj->unk8C + 1) & 255;
            switch (obj->unk7) {
            case 0:
                /* Store the first limit before fetching the second. */
                ((volatile Obj *)obj)->unk74 = D_80124FE0;
                obj->unk76 = D_80124FE2;
                obj->unk7++;
                break;
            case 1:
                if (++obj->x.h.i > obj->unk74) {
                    obj->x.h.i = obj->unk74;
                    next = obj->unk7 + 1;
                    goto setDirection;
                }
                break;
            case 2:
                if (--obj->x.h.i < obj->unk76) {
                    next = 1;
                    obj->x.h.i = obj->unk76;
setDirection:
                    obj->unk7 = next;
                }
                break;
            }
            break;
        case 1:
        case 7:
            if (!obj->unk6A) func_801197E8(obj);
            break;
        default:
            return;
        }
        func_80118EA8(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern void *D_8012933C;

/* Spin the model and set an offset from the player's distance and bearing. */
void func_80119D30(Obj *obj) {
    s16 dx, dy;
    /* Keep the object in s0 across the angle calculation. */
    register s32 distance asm("s1");
    u8 state;

    switch (obj->unk4) {
    case 0:
        obj->unk0 = 2;
        obj->unkA = 2;
        obj->unk1E = 16;
        obj->unkD = 128;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk20 = 20;
        obj->unk4++;
        D_8009BCBC = (s32)obj;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8012933C;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        obj->unk8C = (obj->unk8C + 2) & 255;
        state = obj->unk5;
        switch (state) {
        case 0:
            if (--obj->unk20 == -1) {
                obj->unk5++;
            }
            break;
        case 1:
            if (D_8009BCA2 == 1) {
                obj->unk5 = state + 1;
            }
            break;
        case 2:
            if (!D_8009BCA7) {
                dx = D_800A53D8[1] - obj->unk40->h.i;
                dy = D_800A53AE - obj->y.h.i;
                distance = SquareRoot0(dx * dx + dy * dy);
                if (distance > 10) {
                    if (distance > 160) {
                        distance = 160;
                    }
                    distance = 170 - distance;
                    obj->unk38 = func_80023168(dx, dy) & 255;
                    distance <<= 2;
                    D_8009BCAE = distance * D_8007D988[(obj->unk38 + 72) & 255] >> 12;
                    /* Reload the angle after storing the first component. */
                    do {
                        D_8009BCAC = distance * D_8007DB88[(obj->unk38 + 72) & 255] >> 12;
                    } while (0);
                    break;
                }
            }
            D_8009BCAC = 0;
            D_8009BCAE = 0;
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

extern u16 D_80124FE4[];
extern void *D_80129338;

/* Set the sprite bounds and animation, then update or release it. */
void func_80119FEC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 variant;
        u16 extent;
        void *animation;
        u32 model;

        obj->unk4 = state + 1;
        obj->unk6C = 2;
        obj->unk6E = 6;
        variant = obj->unkC;
        obj->unk70 = 56;
        extent = D_80124FE4[variant];
        obj->unk1E = 16;
        obj->unkD = 0;
        animation = D_80129338;
        obj->unk72 = extent;
        model = D_1F8002D4[0];
        obj->unk24 = animation;
        obj->unk3C = model;
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Set the smaller bounds and follow the parent at a rotated offset. */
void func_8011A0C8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkA = 16;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        *(s32 *)((u8 *)obj + 0xA0) = 0;
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 6;
        obj->unk72 = 12;
        break;
    case 1:
        {
            Obj *parent = obj->unk90;
            GteSVec offset;
            /* Pass the scratch matrix in a0 and a1 separately so GCC reloads
               its address for the product instead of saving it across the call. */
            register GteMatrix *init asm("a0");
            register GteMatrix *scratch asm("a1");
            GteMatrix *matrix = (GteMatrix *)obj->pad48;

            init = &D_1F800000;
            func_80024AEC(init);
            offset.x = obj->unk30 >> 16;
            offset.y = obj->unk34 >> 16;
            offset.z = obj->unk38 >> 16;
            scratch = &D_1F800000;
            MulMatrix0(parent->pad48, scratch, matrix);
            ApplyRotMatrix(&offset, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            func_80022E44(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Set the larger bounds and follow the parent at a rotated offset. */
void func_8011A22C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkA = 0;
        obj->unk24 = NULL;
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 10;
        obj->unk72 = 20;
        break;
    case 1:
        {
            Obj *parent = obj->unk90;
            GteSVec offset;
            /* Pass the scratch matrix in a0 and a1 separately so GCC reloads
               its address for the product instead of saving it across the call. */
            register GteMatrix *init asm("a0");
            register GteMatrix *scratch asm("a1");
            GteMatrix *matrix = (GteMatrix *)obj->pad48;

            init = &D_1F800000;
            func_80024AEC(init);
            offset.x = obj->unk30 >> 16;
            offset.y = obj->unk34 >> 16;
            offset.z = obj->unk38 >> 16;
            scratch = &D_1F800000;
            MulMatrix0(parent->pad48, scratch, matrix);
            ApplyRotMatrix(&offset, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            func_80022E44(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern void *D_801293C4[];

/* Set up a sprite and draw it at a quarter of its offset from the camera. */
void func_8011A38C(Obj *actor) {
    /* Keep the object in a3 so the state, X pointer and draw argument can
       reuse a0 in separate paths. Type and dx in v1 preserve load order. */
    register Obj *obj __asm__("a3") = actor;
    register Obj *draw __asm__("a0");
    register u8 type __asm__("v1");
    u32 model;
    s32 xpos;
    s32 ypos;
#ifdef VERSION_EU
    register u8 next __asm__("v0");
#else
    u8 next;
#endif
    register u8 state __asm__("a0") = obj->unk4;
    register Fix32 *x __asm__("a0");
    s16 cameraX;
    s16 cameraY;
    register s16 dx __asm__("v1");
    s16 dy;

    switch (state) {
    case 0:
#ifdef VERSION_EU
        obj->unkD = 0;
        obj->unk1E = 13;
        obj->y.h.i += 96;
        obj->unk24 = D_801293C4[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 3;
        obj->unk30 = obj->unk40->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk4++;
#else
        type = obj->unk3;
        obj->unk1E = 13;
        obj->unkD = 0;
        x = obj->unk40;
        obj->unk24 = D_801293C4[type];
        model = D_1F8002D4[0];
        /* Keep the priority store before the state reload. */
        *(volatile s8 *)&obj->unkF = 3;
        next = *(volatile u8 *)&obj->unk4;
        obj->unk3C = model;
        xpos = x->h.i;
        ypos = obj->y.h.i;
        obj->unk4 = next + 1;
        obj->unk30 = xpos;
        obj->unk34 = ypos;
#endif
        break;
    case 1:
        draw = obj;
        cameraX = D_1F800176;
#ifdef VERSION_EU
        cameraY = D_1F80017A[6];
#else
        cameraY = D_1F80017A[0];
#endif
        draw->unk1 = 1;
        dx = draw->unk30 - cameraX;
        dy = draw->unk34 - cameraY;
        draw->z.h.i = 0;
        draw->x.h.i = (s16)dx >> 2;
        draw->y.h.i = (s16)dy >> 2;
        func_80018D40(draw);
        break;
    case 2:
        next = state + 1;
        obj->unk4 = next;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern Obj *D_8009E454;

/* Flip facing and launch the player, then apply the area movement until landing. */
void func_8011A4B4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk7E = -1280;
        obj->unk2E = 1 - (obj->unk2E & 1);
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk8C = 0;
        if (obj->unk9E) {
            D_8009E454->unk6A = 0;
        }
        obj->unk9E = 0;
        obj->unkAA = 0;
        obj->unkA7 = 0;
        obj->padC3 = 0;
        obj->unkB0 = 0;
        D_8009B698[8] = 0;
        func_800EE1F0(obj);
        obj->unkF = -8;
        func_800FB464(obj);
        obj->unkA4 = 0;
        obj->unk69 = 0;
        obj->unk82 = 0;
        obj->unk28 = D_80077244;
        func_800EDEBC(obj, 57);
        obj->y.w += obj->unk7E << 8;
        func_80020058(35, 36);
        func_8001FFE8(31);
        obj->unk6++;
        break;
    case 2:
        func_80022A50(obj);
        if (!obj->unk69 && !(obj->unk2E & 2)) {
            func_80022618(obj, obj->unk2E ^ 1);
        }
        obj->unk40->w += D_8009BCA0.unkC << 8;
        obj->y.w += D_8009BCA0.unkE << 8;
        obj->unk7E += 64;
        obj->y.w += obj->unk7E << 8;
        if (obj->unk7E > 0) {
            func_800EDEBC(obj, 58);
            obj->unk9C = 2;
            obj->unk6++;
        }
        if (func_80042F20(obj)) {
            func_800EDEBC(obj, 58);
            obj->unk9C = 2;
            obj->unk7E = 0;
            obj->unk6 = 3;
        }
        break;
    case 3:
        func_80022A50(obj);
        if (!obj->unk69 && !(obj->unk2E & 2)) {
            func_80022618(obj, obj->unk2E ^ 1);
        }
        obj->unk40->w += D_8009BCA0.unkC << 8;
        obj->y.w += D_8009BCA0.unkE << 8;
        obj->y.w += obj->unk7E << 8;
        if ((obj->unk7E += 64) > 1664) {
            obj->unk7E = 1664;
        }
        if (obj->unk69 || func_800431CC(obj, 0, 0)) {
            func_800EE1F0(obj);
            func_800EDEBC(obj, 0);
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

void func_80102978(Obj *);

/* Align the player with the linked object, then release it on a button press. */
void func_8011A7C0(Obj *obj) {
    /* Keep the linked object in the argument register during both updates. */
    register Obj *linked asm("a0");
    s16 reached;

    switch (obj->unk6) {
    case 1:
        obj->unk20++;
        obj->y.h.i += 8;
        reached = 0;
        if (obj->y.h.i + D_8009C650->unk70 > D_8009C650->y.h.i) {
            obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
            reached = 1;
        }
        if (obj->unk7C < 0) {
            obj->unk40->h.i -= 8;
            if (obj->unk40->h.i <= D_8009C650->unk40->h.i) {
                obj->unk40->h.i = D_8009C650->unk40->h.i;
                if (reached) {
                    func_80102978(obj);
                    func_80102AC4(obj);
                }
            }
        } else {
            obj->unk40->h.i += 8;
            if (obj->unk40->h.i >= D_8009C650->unk40->h.i) {
                obj->unk40->h.i = D_8009C650->unk40->h.i;
                if (reached) {
                    func_80102978(obj);
                    func_80102AC4(obj);
                }
            }
        }
        if (obj->unk20 > 10) {
            func_80102978(obj);
            func_80102AC4(obj);
        }
        break;
    case 2:
        obj->unk40->w += D_8009BCA0.unkC << 8;
        obj->y.w += D_8009BCA0.unkE << 8;
#ifdef VERSION_JP
        if (D_8009C9D8[0] & 0x8000) {
            obj->unk2E = 1;
        }
        if (D_8009C9D8[0] & 0x2000) {
            obj->unk2E = 0;
        }
#else
        func_80042F20(obj);
        if (D_8009C9D8[0] & 0x80) {
            obj->unk2E = 1;
        }
        if (D_8009C9D8[0] & 0x20) {
            obj->unk2E = 0;
        }
#endif
        linked = D_8009C650;
        linked->unk2E = obj->unk2E & 1;
        linked->unk40->h.i = obj->unk40->h.i;
        linked->y.h.i = obj->y.h.i + linked->unk70;
        if (D_1F8001FC & D_1F8003C6) {
            obj->unk69 = 0;
            obj->unkB2 = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
#ifdef VERSION_JP
            if (D_8009C9D8[0] & 0x4000) {
#else
            if (D_8009C9D8[0] & 0x40) {
#endif
                ((Obj *)D_8009B698)->unk2C = 15;
            } else {
                ((Obj *)D_8009B698)->unk2C = 14;
            }
            if (((Obj *)D_8009B698)->unk2E != ((Obj *)D_8009B698)->unk2C) {
                D_8009C650->unk6 = 7;
                func_800EEF64(obj);
                func_800229FC(obj);
                ((Obj *)D_8009B698)->unk2E = ((Obj *)D_8009B698)->unk2C;
            }
            obj->unk9C = 0;
            obj->unk7E = 0;
            obj->unk6 = 3;
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            func_80020058(34, 35);
            obj->unk7E = 0;
            func_800EDEBC(obj, 29);
            obj->unk8C = 512;
            obj->unk6 = 4;
        } else {
            func_80104028(obj);
        }
        break;
    case 4:
        D_8009C650->unk4 = 2;
        D_8009C650->unk5 = 3;
        D_8009C650->unk6 = 0;
        linked = D_8009C650;
        linked->unk2E = obj->unk2E & 1;
#ifdef VERSION_JP
        if (D_8009C9D8[0] & 0x4000) {
#else
        if (D_8009C9D8[0] & 0x40) {
#endif
            linked->unk2E |= 2;
        }
        obj->unk9C = 0;
        obj->unkAC = 0;
        obj->unk5 = 62;
        obj->unk6 = 0;
        break;
    }
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} X14Quad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    s8 x, y;
} X14Part;

/* Shift the two products separately before adding them to the screen origin. */
#define X14_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Draw the rotated sprite using the raw texture colors. */
void func_8011AB74(Obj *obj) {
    X14Quad *quad;
    X14Part *part;
    /* Keep the frame in a1 and reload the base for the part offset. */
    register s16 *frame __asm__("a1");
    s32 screen;
    s16 x, y, width, height;
    s16 screenX, screenY;
    u16 angle, back;
    u32 scale;

    if (!obj->unk24) return;
    func_800459E0(obj, &D_1F800070, &D_1F800074);
    screen = D_1F800070;
    screenX = screen;
    screenY = screen >> 16;
    frame = (s16 *)obj->unk3C;
    frame += *(u16 *)obj->unk24 * 2;
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    part = (X14Part *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    D_1F800078 = frame[0];
    do {
        quad = (X14Quad *)D_1F800164;
        /* The signed tests and separate unsigned bytes keep the part pointer
           in its original stack slot and delay widening until the scale update. */
        if (*(s8 *)&obj->unkA5) {
            u8 amount = obj->unkA5;

            if (obj->unkA7) {
                scale = 256 - amount;
                if (!scale) continue;
            } else {
                scale = amount + 256;
            }
            x = part->x * scale >> 8;
            width = part->width * scale >> 8;
        } else {
            x = (s8)*(u8 *)&part->x;
            width = part->width;
        }
        if (*(s8 *)&obj->unkA6) {
            u8 amount = obj->unkA6;

            if (obj->unkA7) {
                scale = 256 - amount;
                if (!scale) continue;
            } else {
                scale = amount + 256;
            }
            y = part->y * scale >> 8;
            height = part->height * scale >> 8;
        } else {
            y = (s8)*(u8 *)&part->y;
            height = part->height;
        }
        if (obj->unk2E & 1) {
            quad->x0 = X14_PROJECT(screenX, D_8007DB88, -x, -y, back, 192);
            quad->y0 = X14_PROJECT(screenY, D_8007D988, -x, -y, back, 192);
            quad->x1 = X14_PROJECT(screenX, D_8007DB88, (x + width), -y, angle, 64);
            quad->y1 = X14_PROJECT(screenY, D_8007D988, (x + width), -y, angle, 64);
            quad->x2 = X14_PROJECT(screenX, D_8007DB88, -x, (y + height), back, 64);
            quad->y2 = X14_PROJECT(screenY, D_8007D988, -x, (y + height), back, 64);
            quad->x3 = X14_PROJECT(screenX, D_8007DB88, (x + width), (y + height), angle, 192);
            quad->y3 = X14_PROJECT(screenY, D_8007D988, (x + width), (y + height), angle, 192);
        } else {
            x = -(x + width);
            quad->x1 = X14_PROJECT(screenX, D_8007DB88, -x, -y, back, 192);
            quad->y1 = X14_PROJECT(screenY, D_8007D988, -x, -y, back, 192);
            quad->x0 = X14_PROJECT(screenX, D_8007DB88, (x + width), -y, angle, 64);
            quad->y0 = X14_PROJECT(screenY, D_8007D988, (x + width), -y, angle, 64);
            quad->x3 = X14_PROJECT(screenX, D_8007DB88, -x, (y + height), back, 64);
            quad->y3 = X14_PROJECT(screenY, D_8007D988, -x, (y + height), back, 64);
            quad->x2 = X14_PROJECT(screenX, D_8007DB88, (x + width), (y + height), angle, 192);
            quad->y2 = X14_PROJECT(screenY, D_8007D988, (x + width), (y + height), angle, 192);
        }
        if (func_80045AF8((u8 *)quad)) {
            quad->code = 0x2D;
            if (obj->unkD >> 7) {
                quad->code |= 2;
            } else {
                quad->code &= ~2;
            }
            quad->uv0 = part->uv0;
            quad->uv1 = part->uv1;
            quad->uv2 = part->uv2;
            quad->uv3 = part->uv3;
            ((u16 *)&quad->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) ((u16 *)&quad->uv0)[1] = obj->unk8;
            if (obj->unkB) {
                func_80045C00(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x09000000);
            } else {
                func_80045BA4(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x09000000);
            }
            D_1F800164 += sizeof(*quad);
        }
    } while (part++, --D_1F800078);
}

/* Double the scale adjustments and tint the texture with the object intensity. */
void func_8011B350(Obj *obj) {
    X14Quad *quad;
    X14Part *part;
    /* Keep the frame in a1 and reload the base for the part offset. */
    register s16 *frame __asm__("a1");
    s32 screen;
    s16 x, y, width, height;
    s16 screenX, screenY;
    u16 angle, back;
    u32 scale;
    s32 failed;

    if (!obj->unk24) return;
    func_800459E0(obj, &D_1F800070, &D_1F800074);
    screen = D_1F800070;
    screenX = screen;
    screenY = screen >> 16;
    frame = (s16 *)obj->unk3C;
    frame += *(u16 *)obj->unk24 * 2;
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    part = (X14Part *)(*(volatile s32 *)&obj->unk3C + frame[1]);
    D_1F800078 = frame[0];
    do {
        quad = (X14Quad *)D_1F800164;
        /* The signed tests and separate unsigned bytes keep the part pointer
           in its original stack slot and delay widening until the scale update. */
        if (*(s8 *)&obj->unkA5) {
            u8 amount = obj->unkA5;

            if (obj->unkA7) {
                scale = 256 - amount * 2;
                if (!scale) continue;
            } else {
                scale = amount * 2 + 256;
            }
            x = part->x * scale >> 8;
            width = part->width * scale >> 8;
        } else {
            x = (s8)*(u8 *)&part->x;
            width = part->width;
        }
        if (*(s8 *)&obj->unkA6) {
            u8 amount = obj->unkA6;

            if (obj->unkA7) {
                scale = 256 - amount * 2;
                if (!scale) continue;
            } else {
                scale = amount * 2 + 256;
            }
            y = part->y * scale >> 8;
            height = part->height * scale >> 8;
        } else {
            y = (s8)*(u8 *)&part->y;
            height = part->height;
        }
        if (obj->unk2E & 1) {
            quad->x0 = X14_PROJECT(screenX, D_8007DB88, -x, -y, back, 192);
            quad->y0 = X14_PROJECT(screenY, D_8007D988, -x, -y, back, 192);
            quad->x1 = X14_PROJECT(screenX, D_8007DB88, (x + width), -y, angle, 64);
            quad->y1 = X14_PROJECT(screenY, D_8007D988, (x + width), -y, angle, 64);
            quad->x2 = X14_PROJECT(screenX, D_8007DB88, -x, (y + height), back, 64);
            quad->y2 = X14_PROJECT(screenY, D_8007D988, -x, (y + height), back, 64);
            quad->x3 = X14_PROJECT(screenX, D_8007DB88, (x + width), (y + height), angle, 192);
            quad->y3 = X14_PROJECT(screenY, D_8007D988, (x + width), (y + height), angle, 192);
        } else {
            x = -(x + width);
            quad->x1 = X14_PROJECT(screenX, D_8007DB88, -x, -y, back, 192);
            quad->y1 = X14_PROJECT(screenY, D_8007D988, -x, -y, back, 192);
            quad->x0 = X14_PROJECT(screenX, D_8007DB88, (x + width), -y, angle, 64);
            quad->y0 = X14_PROJECT(screenY, D_8007D988, (x + width), -y, angle, 64);
            quad->x3 = X14_PROJECT(screenX, D_8007DB88, -x, (y + height), back, 64);
            quad->y3 = X14_PROJECT(screenY, D_8007D988, -x, (y + height), back, 64);
            quad->x2 = X14_PROJECT(screenX, D_8007DB88, (x + width), (y + height), angle, 192);
            quad->y2 = X14_PROJECT(screenY, D_8007D988, (x + width), (y + height), angle, 192);
        }
        if (func_80045AF8((u8 *)quad)) {
            quad->code = 0x2C;
            if (obj->unkD >> 7) {
                quad->code |= 2;
            } else {
                quad->code &= ~2;
            }
            quad->uv0 = part->uv0;
            quad->uv1 = part->uv1;
            quad->uv2 = part->uv2;
            quad->uv3 = part->uv3;
            ((u16 *)&quad->uv1)[1] += obj->unk1E;
            if (obj->unkD & 1) ((u16 *)&quad->uv0)[1] = obj->unk8;
            quad->r = quad->g = quad->b = *(u8 *)&obj->unk7C;
            if (obj->unkB) {
                failed = func_80045C00(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x09000000);
            } else {
                failed = func_80045BA4(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x09000000);
            }
            if (!failed) D_1F800164 += sizeof(*quad);
        }
    } while (part++, --D_1F800078);
}

#undef X14_PROJECT

/* Start the hit reaction and orient the first object toward the second. */
void func_8011BB50(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
#endif
        s32 otherX, x;

        obj->unk0 = 2;
        otherX = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk2E = x < otherX;
        func_800505B0((u8 *)obj, 2);
        D_1F80019E = 0;
    }
}

/* Apply the hit reaction to the object selected by the second object’s subtype. */
void func_8011BC04(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
#endif
        if (other->unk3 == 1) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        } else {
            s32 otherX, x;

            obj->unk0 = 2;
            otherX = other->unk40->h.i;
            x = obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = x < otherX;
            func_800505B0((u8 *)obj, 1);
        }
        D_1F80019E = 0;
    }
}

/* Gate the directional hit response on the game state flag. */
void func_8011BCE0(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
        s32 otherX, x;

        obj->unk0 = 2;
        otherX = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk2E = x < otherX;
        func_800505B0((u8 *)obj, 2);
        D_1F80019E = 0;
    }
#else
    if (!D_8009BCA7) {
        if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
            (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
            s32 otherX, x;

            obj->unk0 = 2;
            otherX = other->unk40->h.i;
            x = obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = x < otherX;
            func_800505B0((u8 *)obj, 2);
            D_1F80019E = 0;
        }
    }
#endif
}

/* Apply the area-specific contact reaction and reset the second object. */
void func_8011BDA4(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
#endif
        if (D_8009BCCA == 7) {
            s32 otherX, x;

            obj->unk0 = 2;
            otherX = other->unk40->h.i;
            x = obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = x < otherX;
            func_800505B0((u8 *)obj, 1);
        } else {
            if (obj->unk40->h.i > other->unk40->h.i) {
                obj->unk2E = 1;
                obj->unk7C = 512;
            } else {
                obj->unk2E = 0;
                obj->unk7C = -512;
            }
            D_8009B698[9] = 10;
            obj->unk4 = 6;
            obj->unk5 = 7;
            obj->unk6 = 0;
        }
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}

/* On overlap, run the contact reaction and reset the second object's state if hit. */
void func_8011BEE4(u8 *a, u8 *b) {
    if ((s16)func_80052624(a, b) >= 0) {
        if (func_80050BBC(a, b)) {
            Obj *obj = (Obj *)b;
            obj->unk0 = 2;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800322A4(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
        D_1F80019E = 0;
    }
}

s16 func_80044620(u8 *, s16, s16);

/* Select the contact test by area and subtype, then apply the hit reaction. */
void func_8011BF60(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2)) {
#else
    if (obj->unkAC != 2 && !(obj->unk0 & 2)) {
#endif
        if (other->unk3 == 1 && D_8009BCCA != 7) {
            if (func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i + obj->unk70) &&
                (s16)D_1F800284 == ((*(s16 *)&other->unkAC + 1) & 3)) {
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk2E &= 1;
                func_800505B0((u8 *)obj, 1);
                D_1F80019E = 0;
            }
#ifdef VERSION_JP
        } else if ((s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
        } else if ((s16)func_80050FE0((u8 *)obj, (u8 *)other) && !D_1F8001A4) {
#endif
            s32 otherX, x;

            obj->unk0 = 2;
            otherX = other->unk40->h.i;
            x = obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = x < otherX;
            func_800505B0((u8 *)obj, 3);
            D_1F80019E = 0;
        }
    }
}


/* Choose the scripted or normal reaction after contact. */
void func_8011C0B0(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
    if (D_1F8001A4 == 0 && obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#endif
        if (obj->unkAC >= 2) {
            u8 active = 2;

            obj->unk0 = active;
            obj->unk2E = 1;
            obj->unk4 = active;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        } else {
            obj->unkAC = 0;
            other->unk0 = 2;
            other->unk6A = 1;
            func_800EDDDC(obj, 16, 0);
            obj->unk0 = 6;
            obj->unk4 = 5;
            obj->unk5 = 101;
            obj->unk6 = 0;
        }
        D_1F80019E = 0;
    }
}


/* Trigger the nonzero-subtype object on contact and update the first object when allowed. */
void func_8011C1A8(u8 *a, u8 *b) {
    Obj *obj = (Obj *)a;
    Obj *other = (Obj *)b;

#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && other->unk3 && (s16)func_80050FE0(a, b)) {
        other->unk69 = 1;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        obj->unk0 = 2;
        obj->unk2E = 1;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        if (other->unk3 == 1) {
            func_800505B0(a, 2);
        } else {
            func_800505B0(a, 1);
        }
        D_1F80019E = 0;
    }
#else
    if (obj->unkAC != 2 && !(obj->unk0 & 2) && other->unk3 && (s16)func_80050FE0(a, b)) {
        other->unk69 = 1;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        if (D_1F8001A4 == 0) {
            obj->unk0 = 2;
            obj->unk2E = 1;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0(a, 1);
            D_1F80019E = 0;
        }
    }
#endif
}

/* Start the hit reaction and reset both objects’ substates. */
void func_8011C270(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
    if (obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other) && D_1F8001A4 == 0) {
#endif
        s32 otherX, x;

        obj->unk0 = 2;
        otherX = other->unk40->h.i;
        x = obj->unk40->h.i;
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk2E = x < otherX;
        func_800505B0((u8 *)obj, 2);
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}

/* Run the hit reaction and clear the scratch counter on overlap. */
void func_8011C334(u8 *a, u8 *b) {
    if ((s16)func_80052624(a, b) >= 0) {
        func_800508E4(a, b);
        D_1F80019E = 0;
    }
}

/* Choose the contact reaction and clear the script state before dispatch. */
void func_8011C384(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if (!(obj->unk0 & 2) && (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#else
    if (D_1F8001A4 == 0 && obj->unkAC != 2 && !(obj->unk0 & 2) &&
        (s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
#endif
        if (obj->unkAC >= 2) {
            u8 active = 2;

            obj->unk0 = active;
            obj->unk2E = 1;
            obj->unk4 = active;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        } else {
            other->unk0 = 2;
            other->unk6A = 1;
            obj->unkAC = 0;
            func_800EDDDC(obj, 16, 0);
            obj->unk0 = 6;
            obj->unk4 = 5;
            obj->unk5 = 101;
            obj->unk6 = 0;
        }
        D_1F80019E = 0;
    }
}

/* Link the second object or select a contact reaction by mode and relative X. */
void func_8011C47C(Obj *obj, Obj *other) {
    s16 hit = func_80051604(obj, other);

    if (hit == -1) return;
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            u8 active = 2;
            other->unk0 = 4;
            other->unk4 = active;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = active;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!(other->unk0 & 2) && !D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
            u8 active = 2;
            s32 x, otherX;
            obj->unk0 = active;
            otherX = other->unk40->h.i;
            x = obj->unk40->h.i;
            obj->unk4 = active;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = x < otherX;
            func_800505B0((u8 *)obj, 1);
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


/* Reset the second object on contact and spawn an effect for type 10. */
void func_8011C620(Obj *obj, Obj *other) {
    if ((s16)func_800526E4((u8 *)obj, (u8 *)other) != -1) {
        func_800508E4((u8 *)obj, (u8 *)other);
        if (obj->unk2 == 10) {
            func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
        other->unk0 = 2;
        other->unk4 = 1;
        other->unk5 = 0;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}


/* Select the contact response from the objects' relative horizontal positions. */
void func_8011C6B4(Obj *obj, Obj *other) {
    s16 hit = func_80051284(obj, other);

    if (hit && hit == 1) {
        if (obj->unk40->h.i > other->unk40->h.i) {
            obj->unkBE = 8;
            obj->unkB0 = 2;
        } else {
            obj->unkBE = 9;
            obj->unkB0 = -2;
        }
    }
}

/* Check the swept horizontal range and record the contacted object. */
void func_8011C73C(Obj *obj, Obj *other) {
    s16 extent;
    s16 x;
    u16 distance;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    extent = *(s16 *)&OBJ_PAD_E4(obj)[4] - obj->unk40->h.i;
    if (extent < 0) {
        extent = -extent;
    }
    x = *(s16 *)&OBJ_PAD_E4(obj)[4] - other->unk40->h.i;
    if (obj->unk2E & 1) {
        distance = x + (other->unk6C + extent);
    } else {
        distance = x + other->unk6C;
    }
    if (distance > other->unk6E + extent) {
        return;
    }
    /* Reuse the horizontal extent for the vertical range check. */
    extent = other->unk70 + (*(s16 *)&OBJ_PAD_E4(obj)[6] - other->y.h.i);
    if ((u16)extent > other->unk72) {
        return;
    }
    obj->unk9E = 3;
    obj->unk7E = 0;
    obj->unkB8 = 0;
    obj->unkBA = 0;
    other->unk69 = 2;
    D_1F80019E = 0;
    D_1F8003C0 = other;
}

/* On overlap, switch the first object to state 2 and trigger its effect. */
void func_8011C840(Obj *obj, Obj *other) {
    if (obj->unk2 == 0x47 && obj->unk3 >= 3) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    if ((u16)((obj->unk40->h.i - other->unk40->h.i) + (other->unk6C + obj->unk6C)) >
            other->unk6E + obj->unk6E) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->unk70 + other->unk70)) >
            obj->unk72 + other->unk72) {
        return;
    }
    obj->unk0 = 2;
    obj->unk4 = 2;
    obj->unk5 = 0;
    obj->unk6 = 0;
    func_800322A4(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}


/* Clamp the active coordinate at the outer bounds or probe 16 units ahead. */
s32 func_8011C948(Obj *obj) {
    s32 offset;

    if (obj->unk7A & 1) {
        offset = -16;
        if (obj->unk40->h.i < D_800A38E4 - 144) {
            obj->unk40->h.i = D_800A38E4 - 144;
            return 1;
        }
    } else {
        offset = 16;
        if (obj->unk40->h.i > D_800A38E6 + 144) {
            obj->unk40->h.i = D_800A38E6 + 144;
            return 1;
        }
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, obj->unk7A) != 0;
}

/* Clamp at the outer bounds, probe ahead, then check 18 units below the object. */
s32 func_8011CA00(Obj *obj) {
    s32 offset;

    if (obj->unk2E & 1) {
        offset = -16;
        if (obj->unk40->h.i < D_800A38E4 - 144) {
            obj->unk40->h.i = D_800A38E4 - 144;
            return 1;
        }
    } else {
        offset = 16;
        if (obj->unk40->h.i > D_800A38E6 + 144) {
            obj->unk40->h.i = D_800A38E6 + 144;
            return 1;
        }
    }
    if (!func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, obj->unk2E & 1)) {
        return func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 18) != 0;
    }
    return 1;
}

/* Clear the contact flag on landing, or probe both sides while still airborne. */
s32 func_8011CAF4(Obj *obj) {
    if (obj->unk69 == 1) {
        obj->unk69 = 0;
        return 1;
    }
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 18)) {
        obj->unk69 = 0;
        return 1;
    }
#ifdef VERSION_EU
    if (obj->y.h.i > D_800A38EA + 128) {
#else
    if (obj->y.h.i > D_800A38EA + 120) {
#endif
        return 1;
    }
    if (!func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i, 1)) {
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i, 0);
    }
    return 0;
}

/* Load the selected animation and its four bounding values. */
void func_8011CBD0(Obj *obj, s16 index) {
    u8 *bounds = (u8 *)obj->unk90;

    bounds += index * 4;
    obj->unk6C = *bounds++;
    obj->unk6E = *bounds++;
    obj->unk70 = *bounds++;
    obj->unk72 = *bounds;
    *(s16 *)&obj->unkAC = index;
    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[index];
    func_800229FC(obj);
}


/* Check whether the point is inside the camera bounds. */
s32 func_8011CC3C(s16 *point) {
    s32 visible = (u16)(point[0] - D_1F8000EE + 0xA0) < 0x141;

    if (visible) {
        return (u16)(point[1] - D_1F8000F2 + 0x6E) < 0xDD;
    }
    return 0;
}

extern s32 D_8012503C[];

/* Pick the animation and bounds from bits 1 to 3 of unkB8. */
void func_8011CC8C(Obj *obj) {
    s16 index = D_8012503C[(obj->unkB8 >> 1) & 7];
    u8 *bounds = (u8 *)obj->unk90 + index * 4;

    obj->unk6C = *bounds++;
    obj->unk6E = *bounds++;
    obj->unk70 = *bounds++;
    obj->unk72 = *bounds;
    *(s16 *)&obj->unkAC = index;
    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[index];
    func_800229FC(obj);
}

extern void **D_80125008[];
extern Obj *D_80125028[];
extern Obj *D_80125048[];

/* Initialize event tables and choose the area-seven level from entries equal to 0xFF. */
void func_8011CD14(Obj *obj) {
    s16 *work = (s16 *)((u8 *)obj + 0xB4);
    s32 i;
    s32 count;
    s32 model;

    *(s16 *)((u8 *)obj + 0xC0) = 0;
    *(s16 *)((u8 *)obj + 0xC2) = 0;
    *(s16 *)((u8 *)obj + 0xC4) = 0;
    *(s16 *)((u8 *)obj + 0xC6) = 0;
    *(s16 *)((u8 *)obj + 0x1E) = 4;
    model = D_1F8002D0;
    obj->unkB4 = 0;
    *(s16 *)((u8 *)obj + 0xAE) = 0;
    obj->unk84 = 0;
    obj->unk88 = 0;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk6A = 0;
    obj->unk3C = model;
    *(void ***)((u8 *)obj + 0xA8) = D_80125008[obj->unk2];
    obj->unk90 = D_80125028[obj->unk2];
    obj->unk94 = D_80125048[obj->unk2];
    *(void **)((u8 *)obj + 0x24) = **(void ***)((u8 *)obj + 0xA8);
    if (D_8009BCCA == 7) {
        i = 0;
        count = 0;
        for (; i < 256; i++) {
            if (D_8009C10C[i] == 255) {
                count++;
            }
        }
        if (count <= 50) {
            i = 7;
        } else if (count <= 60) {
            i = 6;
        } else if (count <= 70) {
            i = 5;
        } else if (count <= 80) {
            i = 4;
        } else if (count <= 90) {
            i = 3;
        } else if (count <= 100) {
            i = 2;
        } else if (count <= 110) {
            i = 1;
        } else {
            i = 0;
        }
        work[8] = i;
    }
}

extern u8 D_801250C4[];

/* Count down the current animation and switch to a nearby action if available. */
void func_8011CE54(Obj *obj) {
    s32 selected;
    X14Timing *table;
    s32 index;

    func_80022A50(obj);
    switch (obj->unk6) {
    case 0:
        table = (X14Timing *)obj->unk94;
        obj->unk8C = 0;
        index = *(s16 *)obj->padAE;
        table += index;
        obj->unk20 = table->delay;
        obj->unk6++;
        /* Fall through. */
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        if (D_8009BCCA != 7) {
            selected = 0;
            goto checkAction;
        }
        *(s16 *)&obj->unkC6 = 0;
        if ((u16)(obj->unk40->h.i - D_1F80016A + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if ((u16)(obj->y.h.i - D_1F80016E + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if (!D_801250C4[func_80022570() & 15]) {
            *(s16 *)&obj->unkC6 = 2;
        } else {
            *(s16 *)&obj->unkC6 = 1;
        }
        selected = 1;
checkAction:
        if (selected) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

void func_80116FA0(s16 subtype, s16 x, s16 y, s16 z);

/* Choose a visible destination and play the departure and arrival animations. */
void func_8011CFA0(Obj *obj) {
    /* Keep the work pointer in s0 and the destination index in a0. */
    register u16 *work asm("s0") = &obj->unkB4;
    s16 *point;
    s32 found, count, visible;
    s32 i;
    register s32 index asm("a0");

    switch (obj->unk6) {
    case 0:
        count = 0;
        point = (s16 *)obj->unk94;
        obj->unk8C = 0;
        obj->unkB0 = 0;
        for (index = 0; index < 16; index++) {
            if ((u16)(point[0] - D_1F8000EE + 0xA0) < 0x141) {
                found = (u16)(point[1] - D_1F8000F2 + 0x6E) < 0xDD;
            } else {
                found = 0;
            }
            count += found;
            point += 4;
            /* A scalar write keeps the camera reads inside the visibility loop. */
            *(s16 *)((u8 *)obj + 0xB0) |= found << index;
        }
        if (count) {
            found = 0;
            for (i = 0; i < 16; i++) {
                index = func_80022570() & 15;
                if ((obj->unkB0 >> index) & 1) {
                    *(s16 *)obj->padAE = index;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                for (i = 0; i < 16; i++) {
                    if ((obj->unkB0 >> i) & 1) {
                        *(s16 *)obj->padAE = i;
                        break;
                    }
                }
            }
        } else {
            *(s16 *)obj->padAE = 0;
        }
        obj->unkA7 = count;
        obj->unk6++;
#ifndef VERSION_JP
        func_80116FA0(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
        break;
    case 1:
        {
            u8 *bounds = (u8 *)obj->unk90;

            bounds += 12;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            *(s16 *)&obj->unkAC = 3;
            obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[3];
            func_800229FC(obj);
        }
        obj->unk0 = 2;
#ifdef VERSION_JP
        obj->unk20 = 10;
#else
        obj->unk20 = 30;
#endif
        obj->unk6++;
        if (work[7] == 1) {
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
            work[7] = 0;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 16;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 4;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[4];
                func_800229FC(obj);
            }
            obj->unk82 = -1024;
            obj->unk20 = 30;
            obj->unk6++;
        }
        if (D_1F8001F8 & 3) {
            obj->unk1 = 0;
        }
        break;
    case 3:
        if (D_1F8001F8 & 1) {
            obj->unk1 = 0;
        }
        func_80022A50(obj);
        obj->unk82 += 32;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > -512) {
            obj->unk1 = 0;
            obj->unk20 = 30;
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk1 = 0;
        if (--obj->unk20 == -1) {
            point = (s16 *)obj->unk94;
            point += *(s16 *)obj->padAE * 4;
            obj->x.h.i = point[0];
            obj->y.h.i = point[1];
            obj->unk3 = point[3];
            obj->unk6++;
            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 16;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 4;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[4];
                func_800229FC(obj);
            }
#ifdef VERSION_JP
            obj->unk20 = 40;
#else
            func_80116FA0(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            obj->unk20 = 60;
#endif
            func_80022474(obj);
        }
        break;
    case 5:
        func_80022A50(obj);
        if (D_1F8001F8 & 3) {
            obj->unk1 = 0;
        }
        if (--obj->unk20 == -1) {
            if (obj->unk3 == 1) {
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 0;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[0];
                    func_800229FC(obj);
                }
            } else {
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    bounds += 8;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 2;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[2];
                    func_800229FC(obj);
                }
            }
            if ((u16)(obj->unk40->h.i - D_1F800176 + 16) > 352) {
                visible = 0;
            } else {
                visible = (u16)(D_1F800186 - obj->y.h.i + 16) <= 256;
            }
            if (!visible) {
                obj->unk6 = 0;
                obj->unk1 = 0;
            } else {
                obj->unk1 = 1;
                obj->unk0 = 1;
                obj->unk6 = 0;
                obj->unk7 = 0;
                obj->unk5++;
            }
        }
        break;
    }
}

extern u8 D_8012500C[];
extern u8 D_80124FFC[];
extern u8 D_80124FEC[];
extern void (*D_8012501C[])(Obj *);
extern u16 D_80125154[];

/* Face the camera and cycle the area-seven actions or wait for the next choice. */
void func_8011D534(Obj *obj) {
    s32 selected;
    u16 *work = &obj->unkB4;
    u8 *table;
    s32 direction;

    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
        func_80022474(obj);
        if (!*(u16 *)&obj->unkC6) {
            if (obj->unkB4 < 1800) {
                table = D_8012500C;
            } else if (obj->unkB4 < 3600) {
                table = D_80124FFC;
            } else {
                table = D_80124FEC;
            }
            if (!table[func_80022570() & 15]) {
                obj->unk5++;
                obj->unk6 = 0;
                return;
            }
        }
        /* Preserve the area and angle load order as in func_8011D894. */
        *(s32 *)((u8 *)obj + 0x38) =
            func_80023168((s16)(D_1F80016A - obj->unk40->h.i), (s16)(D_1F80016E - obj->y.h.i)) & 255;
        obj->unkB6 = D_8009BCCA;
        direction = ((((volatile Obj *)obj)->unk38 + 8) & 255) >> 4;
        obj->unkB8 = direction;
#ifndef VERSION_JP
        obj->unk2E = ~((direction - 4) >> 3) & 1;
#endif
        obj->unk6++;
        if (work[9] < 2) {
            if (work[8]) {
                if (work[6] > work[8] - 1) work[6] = 0;
                work[1] = D_80125154[work[6]];
                work[6]++;
            } else if (D_80124FEC[func_80022570() & 15]) {
                work[1] = 7;
            } else {
                obj->unk6 = 2;
                obj->unk20 = 40;
                return;
            }
        } else {
            work[1] = 7;
            work[9] = 0;
        }
        /* Fall through. */
    case 1:
#ifndef VERSION_JP
        if (D_8009C618 == 3) break;
#endif
        D_8012501C[work[1]](obj);
        if (work[1] == 7 || *(s16 *)&obj->unkAC != 18) break;
        if (D_8009BCCA != 7) {
            selected = 0;
            goto checkAction;
        }
        *(s16 *)&obj->unkC6 = 0;
        if ((u16)(obj->unk40->h.i - D_1F80016A + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if ((u16)(obj->y.h.i - D_1F80016E + 64) > 128) {
            selected = 0;
            goto checkAction;
        }
        if (!D_801250C4[func_80022570() & 15]) {
            *(s16 *)&obj->unkC6 = 2;
        } else {
            *(s16 *)&obj->unkC6 = 1;
        }
        selected = 1;
checkAction:
        if (selected) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}


/* Choose an action, face the camera and run the area handler until its delay ends. */
void func_8011D894(Obj *obj) {
    u8 *table;
    s32 direction;

#ifndef VERSION_JP
    if (D_8009BCA0.unk0 || D_8009C618 == 3) {
        obj->unk5++;
        obj->unk6 = 0;
        return;
    }
#endif
    if (D_8009BCCA == 7) {
        func_8011D534(obj);
        return;
    }
    switch (obj->unk6) {
    case 0:
        func_80022474(obj);
        if (obj->unkB4 < 1800) {
            table = D_8012500C;
        } else if (obj->unkB4 < 3600) {
            table = D_80124FFC;
        } else {
            table = D_80124FEC;
        }
        if (!table[func_80022570() & 15]) {
            obj->unk5++;
            obj->unk6 = 0;
            return;
        }
        /* The scalar store and volatile reload preserve the area and angle load order. */
        *(s32 *)((u8 *)obj + 0x38) =
            func_80023168((s16)(D_1F80016A - obj->unk40->h.i), (s16)(D_1F80016E - obj->y.h.i)) & 255;
        obj->unkB6 = D_8009BCCA;
        direction = ((((volatile Obj *)obj)->unk38 + 8) & 255) >> 4;
        obj->unkB8 = direction;
#ifndef VERSION_JP
        obj->unk2E = ~((direction - 4) >> 3) & 1;
#endif
        obj->unk6++;
        /* fall through */
    case 1:
#ifdef VERSION_JP
        D_8012501C[D_8009BCCA](obj);
#else
        if (D_8009C618 != 3) {
            D_8012501C[D_8009BCCA](obj);
        }
#endif
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

void func_80115F60(Obj *parent);

/* Bounce twice, spinning on the second bounce, then wait after landing. */
void func_8011DAB0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk82 = -1024;
        obj->unk28 = D_80077214;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk9C = 1;
        obj->unk6++;
        {
            u8 *bounds = (u8 *)obj->unk90;

            bounds += 64;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            *(s16 *)&obj->unkAC = 16;
            obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[16];
            func_800229FC(obj);
        }
        break;
    case 1:
        func_80022A50(obj);
        func_80022618(obj, obj->unk7A);
        func_8011C948(obj);
        obj->unk82 += 48;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > 0) {
            obj->unk69 = 0;
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        if ((obj->unk82 += 48) > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 << 8;
        func_80022618(obj, obj->unk7A);
        func_8011C948(obj);
        if (func_8011CAF4(obj)) {
            obj->unk9C = 1;
            obj->unk82 = -512;
            obj->unk80 = 384;
            obj->unk6++;
            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 60;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 15;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[15];
                func_800229FC(obj);
            }
        }
        break;
    case 3:
        if (obj->unk7A & 1) {
            obj->unk40->w -= obj->unk80 << 8;
            obj->unk8C = (obj->unk8C + 20) & 255;
        } else {
            obj->unk40->w += obj->unk80 << 8;
            obj->unk8C = (obj->unk8C - 20) & 255;
        }
        if (func_8011C948(obj)) {
            obj->unk80 = 0;
        }
        if ((obj->unk82 += 32) > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011CAF4(obj)) {
                obj->unk20 = 240;
                obj->unk9C = 0;
                obj->unk8C = 0;
                obj->unk80 = 0;
                obj->unk2E &= 1;
                obj->unk6++;
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    bounds += 52;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 13;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[13];
                    func_800229FC(obj);
                }
#ifndef VERSION_JP
                func_80115F60(obj);
#endif
            }
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
#ifdef VERSION_JP
            obj->unk6++;
            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 56;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 14;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[14];
                func_800229FC(obj);
            }
#else
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unk7 = 0;
#endif
        }
        break;
#ifdef VERSION_JP
    case 5:
        if (func_80022A50(obj)) {
            obj->unk68 = 0;
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            obj->unk8C = 0;
        }
        break;
#endif
    }
}

/* Time the animation changes, then turn the player toward the object and reset. */
void func_8011DE4C(Obj *obj) {
    Obj *player;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        obj->unk20 = 8;
        obj->unk6++;
        {
            u8 *bounds = (u8 *)obj->unk90;

            bounds += 44;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            *(s16 *)&obj->unkAC = 11;
            obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[11];
            func_800229FC(obj);
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 48;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 12;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[12];
                func_800229FC(obj);
            }
            obj->unk20 = 8;
            obj->unk6++;
        }
        break;
    case 2:
        break;
    case 3:
        {
            u8 *bounds = (u8 *)obj->unk90;

            bounds += 48;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            *(s16 *)&obj->unkAC = 12;
            obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[12];
            func_800229FC(obj);
        }
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 4:
        if (--obj->unk20 == -1) {
            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 48;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 12;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[12];
                func_800229FC(obj);
            }
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 5:
        func_80022A50(obj);
        /* The original tests player before assigning it. */
        if (!(player->unk0 & 2) && --obj->unk20 == -1) {
            s32 x, playerX;

            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 56;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 14;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[14];
                func_800229FC(obj);
            }
            player = &D_800A5398;
            obj->unk6++;
            player->unk0 = 2;
            x = obj->unk40->h.i;
            playerX = D_800A5398.unk40->h.i;
            D_800A5398.unk4 = 2;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_800A5398.unk2E = playerX < x;
            func_800505B0((u8 *)player, 1);
        }
        break;
    case 6:
        if (func_80022A50(obj)) {
            obj->unk0 = 1;
            obj->unk68 = 0;
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            obj->unk8C = 0;
        }
        break;
    case 7:
        break;
    }
}

/* Track the falling object, play an impact effect, then bounce and settle. */
void func_8011E194(Obj *obj) {
    s32 hit;
    /* Holding X and the bounds pointer separately keeps the animation
       pointer load between the two tracking stores. */
    register s32 startX __asm__("v0");
    s32 startY;
    void **animations;
    register u8 *bounds __asm__("v1");

    switch (obj->unk6) {
    case 0:
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unk6 = 1;
        D_8009BCA0.unkA = 1;
        /* Struct accesses keep the position loads after these stores. */
        ((struct { u8 mode; } *)&D_800A38BB)->mode = 3;
        ((Fix32 *)&D_800A38D0)->w = 0;
        bounds = (u8 *)obj->unk90;
        startX = obj->unk40->w;
        startY = obj->y.w;
        D_1F800190 = startY;
        animations = *(void ***)obj->padA8;
        D_1F80018C = startX;
        obj->unk9C = 0;
        obj->unk6A = 1;
        obj->unk6++;
        bounds += 60;
        obj->unk6C = *bounds++;
        obj->unk6E = *bounds++;
        obj->unk70 = *bounds++;
        obj->unk72 = *bounds;
        *(s16 *)&obj->unkAC = 15;
        obj->unk24 = animations[15];
        func_800229FC(obj);
        obj->unk28 = D_8007728C;
        break;
    case 1:
        if (obj->unk2E & 2) {
            obj->y.w += 0x48000;
            hit = func_8011CAF4(obj);
        } else {
            func_80022684(obj);
            hit = func_8011CA00(obj);
        }
        if (hit) {
            /* Load all impact coordinates before advancing the state. */
            register s32 x __asm__("a1") = obj->x.h.i;
            register s32 y __asm__("a2") = obj->y.h.i;
            register s32 z __asm__("a3") = obj->z.h.i;
            obj->unk6A = 0;
            obj->unk6++;
            func_800224FC(1, x, y, z);
            func_8001FFE8(6);
        }
        if (obj->unk2E & 1) {
            obj->unk8C = (obj->unk8C + 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 20) & 255;
        }
        goto track;
    case 2:
        if (obj->unk2E & 2) obj->unk7A = obj->unk2E & 1;
        else obj->unk7A = ~obj->unk2E & 1;
        func_8001FFE8(7);
        obj->unk82 = -1024;
        obj->unk9C = 1;
        obj->unk6A = 0;
        obj->unk28 = D_8007722C;
        obj->unk6++;
        /* Fall through. */
    case 3:
        if (obj->unk7A) {
            obj->unk8C = (obj->unk8C + 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C - 20) & 255;
        }
        func_80022618(obj, obj->unk7A);
        func_8011C948(obj);
        if ((obj->unk82 += 64) > 1024) obj->unk82 = 1024;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_8011CAF4(obj)) {
                obj->unk9C = 0;
                obj->unk8C = 0;
                obj->unk6++;
                obj->unk2E &= 1;
            }
        }
track:
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        break;
    case 4:
        {
            u8 *bounds = (u8 *)obj->unk90;

            bounds += 52;
            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            *(s16 *)&obj->unkAC = 13;
            obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[13];
            func_800229FC(obj);
        }
        obj->unk20 = 60;
        obj->unk6++;
        D_1F80018C = obj->unk40->w;
        D_1F800190 = obj->y.w;
        D_800A38BB = 6;
#ifndef VERSION_JP
        func_80115F60(obj);
#endif
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk8C = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

extern u8 D_8009C273[];
extern s16 D_80125164[];

/* Play the area event once, wait for it to finish, then restore the animation. */
void func_8011E55C(Obj *obj) {
    SPos pos;
    Obj *event;

    func_80022E44(obj);
    func_80022A50(obj);
    switch (obj->unk6) {
    case 0:
        func_80022474(obj);
        D_8009BCA7 = 1;
        /* Keep the timer store ahead of the area lookup. */
        do {
            obj->unk20 = 60;
        } while (0);
        if (D_8009C273[D_8009BCCA] == 2) {
            obj->unk6 = 4;
        } else {
#ifndef VERSION_JP
            D_8009C377 = 2;
#endif
            D_8009C273[D_8009BCCA] = 2;
            obj->unk6++;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
            {
                u8 *bounds = (u8 *)obj->unk90;

                bounds += 76;
                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                *(s16 *)&obj->unkAC = 19;
                obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[19];
                func_800229FC(obj);
            }
#ifndef VERSION_JP
            D_8009C377 = 0;
#endif
        }
        break;
    case 2:
        pos = *(SPos *)&obj->x;
        *(Obj **)((u8 *)obj + 0xA0) = func_800307AC(2, D_80125164[D_8009BCCA], &pos);
        obj->unk6++;
        break;
    case 3:
        event = *(Obj **)((u8 *)obj + 0xA0);
        if (event->unk4 == 2) {
            event->unk4 = 3;
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            D_8009BCA7 = 0;
            obj->unk4++;
            obj->unk5 = 0;
            obj->unk6 = 0;
            if (!obj->unk3) {
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 0;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[0];
                    func_800229FC(obj);
                }
            } else {
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    bounds += 8;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 2;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[2];
                    func_800229FC(obj);
                }
            }
        }
        break;
    }
}

/* Initialize the area event and dispatch its active and hit reaction states. */
void func_8011E824(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            func_80022474(obj);
            func_8011CD14(obj);
            if (!obj->unk3) {
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 0;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[0];
                    func_800229FC(obj);
                }
            } else {
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    bounds += 8;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 2;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[2];
                    func_800229FC(obj);
                }
            }
            D_8009BCB0 = (u32)obj;
            obj->unk5++;
            break;
        case 1:
            if (D_8009BCA2) {
                func_8011E55C(obj);
            }
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_8011CFA0(obj);
            break;
        case 1:
            func_8011D894(obj);
            break;
        case 2:
            func_8011CE54(obj);
            break;
        }
        obj->unkB4++;
        break;
    case 2:
        if (*(u16 *)((u8 *)obj + 0xC2) == 1) {
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
            *(u16 *)((u8 *)obj + 0xC2) = 0;
        }
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_8011DAB0(obj);
            break;
        case 1:
            func_8011DE4C(obj);
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
#ifndef VERSION_JP
                func_80115F60(obj);
#endif
                obj->unk8C = 0;
                obj->unk6++;
                {
                    u8 *bounds = (u8 *)obj->unk90;

                    bounds += 56;
                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    *(s16 *)&obj->unkAC = 14;
                    obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[14];
                    func_800229FC(obj);
                }
                break;
            case 1:
                if (func_80022A50(obj)) {
                    obj->unk68 = 0;
                    obj->unk0 = 1;
                    obj->unk4 = 1;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                    obj->unk7 = 0;
                }
                break;
            }
            break;
        case 3:
            func_8011E194(obj);
            break;
        case 4:
            if (obj->unk6 == 1) {
                obj->unk1 = 0;
            }
            break;
        }
        obj->unkB4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s32 D_80125174[];

/* Play the sound selected by the current area. */
void func_8011EB94(void) {
    func_8001FFE8(D_80125174[D_8009BCCA]);
}

extern s32 D_80125194[];

/* Play the sound selected by the current area. */
void func_8011EBCC(void) {
    func_8001FFE8(D_80125194[D_8009BCCA]);
}
