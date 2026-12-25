#include "common.h"

#ifdef VERSION_JP
#define X01_HOLD_PTR(o) (*(Obj **)((u8 *)(o) + 0xD4))
#define X01_PROJ_X(o) (*(s16 *)((u8 *)(o) + 0xD8))
#define X01_PROJ_Y(o) (*(s16 *)((u8 *)(o) + 0xDA))
#define X01_PROJ_XU(o) (*(u16 *)((u8 *)(o) + 0xD8))
#define X01_PROJ_YU(o) (*(u16 *)((u8 *)(o) + 0xDA))
#define X01_BTN_UD 0x5000
#define X01_BTN_UP 0x1000
#define X01_BTN_DOWN 0x4000
#define X01_BTN_LEFT 0x8000
#define X01_BTN_RIGHT 0x2000
#else
#define X01_HOLD_PTR(o) (*(Obj **)(o)->padE4)
#define X01_PROJ_X(o) (*(s16 *)&(o)->padE4[4])
#define X01_PROJ_Y(o) (*(s16 *)&(o)->padE4[6])
#define X01_PROJ_XU(o) (*(u16 *)((u8 *)(o) + 0xE8))
#define X01_PROJ_YU(o) (*(u16 *)((u8 *)(o) + 0xEA))
#define X01_BTN_UD 0x50
#define X01_BTN_UP 0x10
#define X01_BTN_DOWN 0x40
#define X01_BTN_LEFT 0x80
#define X01_BTN_RIGHT 0x20
#endif

s32 func_80052558(u8 *, u8 *);
extern s16 func_80051090(void *, void *);

typedef struct {
    s16 value[12];
} LinkSteps;
void func_801215FC(Obj *);
extern LinkSteps D_801153C0;

/* Follow a rotating link, move up or down and switch sides on input. */
void func_80121748(Obj *obj) {
    LinkSteps steps = D_801153C0;
    Obj *other, *source;
    Obj *child, *first;
    /* Keep the link in a2 and the divisor multiplier in a1 in case 4. */
    register Obj *link __asm__("$6");
    u8 *state;

    D_8009B698[7] = obj->unk2E;
    switch (obj->unk6) {
    case 0:
        func_800200EC(4, 127);
        obj->unk6++;
        /* fall through */
    case 1:
        state = D_8009B698;
        source = D_8009E454;
        *(s16 *)&obj->unkB6 = -0x420;
        *(s16 *)(state + 0xE) = 0;
        *(s16 *)(state + 2) = 16;
        obj->unkB2 = source->unk6E;
        obj->unk2E &= 1;
        state[6] = source->unk0;
        obj->unkA4 = 0;
        D_8009B698[9] = 0;
        *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
        *(u16 *)(D_8009B698 + 0x28) = 0xFFFF;
        *(u16 *)(D_8009B698 + 0x2A) = 0xFFFF;
        *(s16 *)(D_8009B698 + 0xC) = 0;
        obj->padA8[1] = 1;
        other = D_8009E454;
        obj->unk40->h.i = obj->unkB8 + (other->unk40->h.i + other->unk30);
        obj->y.h.i = other->y.h.i + obj->unkBA;
        obj->unk80 = other->unk40->h.i - obj->unk40->h.i;
        obj->unk82 = other->y.h.i - obj->y.h.i;
        obj->unk7C = obj->unkB8;
        obj->unkB0 = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        *(s16 *)(D_8009B698 + 0x10) = other->unk40->h.i + obj->unkB8;
        *(s16 *)(D_8009B698 + 0x12) = other->y.h.i + obj->unkBA;
        obj->unk24 = D_80010EC8;
        func_80022A24(obj, 0);
        obj->unk20 = 10;
        obj->unk6++;
        /* fall through */
    case 2:
        {
            s32 angle = ((u32)D_8009E454->unk8C + 1024) & 4095;
            s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
            s32 sine = rsin(angle);
            s32 y = sine * (s16)obj->unkBA;
            Obj *reference = D_8009E454;

            obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
            obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
        }
        if (--obj->unk20 == 0) {
            obj->unk6++;
        }
        func_801215FC(obj);
        break;
    case 3:
        func_80022A50(obj);
        if (!(D_8009C9D8[0] & X01_BTN_UD)) {
#ifdef VERSION_JP
            obj->unk24 = D_80010EC8;
            func_80022A24(obj, 0);
            *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
            *(u16 *)(D_8009B698 + 0x28) = 0xFFFF;
            *(u16 *)(D_8009B698 + 0x2A) = 0xFFFF;
            obj->unk7E = 0;
            if (obj->unk2E & 1) {
                if (D_1F8001FC & X01_BTN_LEFT) {
                    D_8009B698[4] = 1;
                    D_8009E454->unk69 = 4;
                    func_80020058(30, 8);
                    *(s16 *)(D_8009B698 + 0x10) = -((D_8009E454->unk6E << 8) / 24);
                    obj->unk6++;
                }
            } else if (D_1F8001FC & X01_BTN_RIGHT) {
                D_8009B698[4] = 1;
                D_8009E454->unk69 = 4;
                func_80020058(30, 8);
                *(s16 *)(D_8009B698 + 0x10) = (D_8009E454->unk6E << 8) / 24;
                obj->unk6++;
            }
        } else {
            if (!(D_1F8001F8 & 15)) {
                func_80020058(29, 0);
            }
            func_800EDEBC(obj, 37);
            if (D_8009C9D8[0] & X01_BTN_UP) {
                if (D_8009E454->y.h.i - D_8009E454->unk38 - 16 < obj->y.h.i) {
                    obj->y.w -= 0x18000;
                }
            } else {
                obj->y.w += 0x28000;
            }
        }
#else
            switch (*(u16 *)obj->unk24) {
            case 0x75:
            case 0x149:
            case 0x14A:
            case 0x14B:
                break;
            default:
                obj->unk24 = D_80010EC8;
                func_80022A24(obj, 0);
                *(u16 *)(D_8009B698 + 0x2E) = 0xFFFF;
                *(u16 *)(D_8009B698 + 0x28) = 0xFFFF;
                *(u16 *)(D_8009B698 + 0x2A) = 0xFFFF;
                break;
            }
            obj->unk7E = 0;
            if (obj->unk2E & 1) {
                if (D_1F8001FC & 0x80) {
                    obj->unk24 = D_80010F0C;
                    func_80022A24(obj, 0);
                    D_8009B698[4] = 1;
                    D_8009E454->unk69 = 4;
                    func_80020058(30, 8);
                    *(s16 *)(D_8009B698 + 0x10) = -((D_8009E454->unk6E << 8) / 24);
                    obj->unk6++;
                }
            } else if (D_1F8001FC & 0x20) {
                obj->unk24 = D_80010F0C;
                func_80022A24(obj, 0);
                D_8009B698[4] = 1;
                D_8009E454->unk69 = 4;
                func_80020058(30, 8);
                *(s16 *)(D_8009B698 + 0x10) = (D_8009E454->unk6E << 8) / 24;
                obj->unk6++;
            }
        } else {
            if (!(D_1F8001F8 & 15)) {
                func_80020058(29, 0);
            }
            if (D_8009C9D8[0] & 0x10) {
                func_800EDEBC(obj, 37);
                if (D_8009E454->y.h.i - D_8009E454->unk38 - 16 < obj->y.h.i) {
                    obj->y.w -= 0x18000;
                }
            } else {
                func_800EDEBC(obj, 74);
                obj->y.w += 0x28000;
            }
        }
#endif
        /* Clear the contact state before preparing the probe arguments. */
        do {
            obj->unk9E = 0;
        } while (0);
#ifdef VERSION_JP
        {
            register Obj *found asm("a0") = (Obj *)func_80059B58(obj, 0);

            if (!found) {
                obj->padA8[1] = 0;
                first = D_8009E454->unk94;
                if (first) {
                    child = first;
                    goto checkChild;
nextChild:
                    child->unk0 = 3;
                    child = child->unk94;
checkChild:
                    if (child->unk94) {
                        goto nextChild;
                    }
                    child->unk0 = 1;
                }
                D_8009E454 = found;
                obj->unk9C = 2;
                obj->unk80 = 0;
                obj->unk82 = 0;
                obj->unk7C = 0;
                obj->unk7E = 0;
                obj->unk84 = 0;
                obj->unk88 = (obj->unk2E & 1) ? 240 : 16;
                obj->unk8C = 0;
                obj->unk20 = 10;
                D_8009B698[4] = 0;
                obj->unk5 = 2;
                obj->unk6 = 3;
                break;
            }
            D_8009E454 = found;
            {
                s32 angle = ((u32)found->unk8C + 1024) & 4095;
                s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
                s32 sine = rsin(angle);
                s32 y = sine * (s16)obj->unkBA;
                Obj *reference = D_8009E454;

                obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
                obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
            }
        }
#else
        other = (Obj *)func_80059B58(obj, 0);
        if (!other) {
            obj->padA8[1] = 0;
            first = D_8009E454->unk94;
            if (first) {
                child = first;
                /* A shared test avoids duplicating the first link check. */
                goto checkChild;
nextChild:
                child->unk0 = 3;
                child = child->unk94;
checkChild:
                if (child->unk94) {
                    goto nextChild;
                }
                child->unk0 = 1;
            }
            D_8009E454 = other;
            obj->unk9C = 2;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            func_800ED788(obj);
            D_8009B698[4] = 0;
            obj->unk5 = 2;
            obj->unk6 = 3;
            break;
        }
        D_8009E454 = other;
        {
            s32 angle = ((u32)D_8009E454->unk8C + 1024) & 4095;
            s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
            s32 sine = rsin(angle);
            s32 y = sine * (s16)obj->unkBA;
            Obj *reference = D_8009E454;

            obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
            obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
        }
#endif
        obj->unk88 = 0;
        func_8010D678(obj, 2);
        func_801215FC(obj);
        break;
    case 4:
        func_80022A50(obj);
        {
            s32 angle = ((u32)D_8009E454->unk8C + 1024) & 4095;
            s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
            s32 sine = rsin(angle);
            s32 y = sine * (s16)obj->unkBA;
            Obj *reference = D_8009E454;

            obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
            obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
            link = reference;
        }
        obj->unkB8 += (*(s16 *)(D_8009B698 + 0x10) * steps.value[obj->unk88 % 12]) >> 8;
        if (++obj->unk88 >= 12) {
            obj->unk2E ^= 1;
            if (obj->unk2E & 1) {
                obj->unkB8 = obj->unk7C + obj->unkB2;
            } else {
                obj->unkB8 = obj->unk7C - obj->unkB2;
            }
            /* Finish the position stores before setting up the animation. */
            do {
                {
                    s32 angle = ((u32)link->unk8C + 1024) & 4095;
                    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
                    s32 sine = rsin(angle);
                    s32 y = sine * (s16)obj->unkBA;
                    Obj *reference = D_8009E454;

                    obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
                    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
                }
            } while (0);
            {
                /* Set both arguments before loading the animation address. */
                register Obj *target __asm__("$4") = obj;
                register s32 index __asm__("$5") = 0;
                obj->unk24 = D_80010EC8;
                func_80022A24(target, index);
            }
            obj->unk6 = 1;
            obj->unk7E = 0;
            obj->unk84 = 0;
            obj->unk88 = 0;
            D_8009B698[4] = 0;
        }
        break;
    }
}

#ifndef VERSION_JP
/* Select an offset from the held object's angle and report contact. */
s16 func_80121FF4(Obj *obj) {
    /* Keep the selected angle in s0 across both trig calls, separate from opposite. */
    register s32 angle __asm__("$16") = D_8009E454->unk8C;
    s32 opposite = (angle + 2048) & 4095;
    s32 contact = 0;

    switch (D_8009E454->unk7A) {
    case 0:
        if (obj->unk2E & 1) {
            angle &= 4095;
            obj->unkB8 = rcos(angle) * (D_8009E454->unk6C - 12) >> 12;
            obj->unkBA = -(rsin(angle) * (D_8009E454->unk6C - 12)) >> 12;
            if (opposite < 1536) {
                obj->unk69 = 1;
                contact = 1;
            }
        } else {
            angle = opposite;
            obj->unkB8 = rcos(angle) * (D_8009E454->unk6C - 12) >> 12;
            obj->unkBA = -(rsin(angle) * (D_8009E454->unk6C - 12)) >> 12;
            if (angle > 2560) {
                obj->unk69 = 1;
                contact = 1;
            }
        }
        break;
    case 1:
        angle &= 4095;
        obj->unkB8 = rcos(angle) * (D_8009E454->unk6C - 12) >> 12;
        obj->unkBA = -(rsin(angle) * (D_8009E454->unk6C - 12)) >> 12;
        break;
    case 2:
        angle = (angle + 1024) & 4095;
        obj->unkB8 = rcos(angle) * (D_8009E454->unk6C - 12) >> 12;
        obj->unkBA = -(rsin(angle) * (D_8009E454->unk6C - 12)) >> 12;
        if (opposite > 3584) {
            obj->unk69 = 1;
            contact = 1;
        }
        break;
    }
    D_8009E454->unk69 = 1;
    return contact;
}
#endif

s32 func_801237D8(Obj *, Obj *, u8, s32);
s32 func_801269B4(Obj *, Obj *);

/* Climb a rotating segment and release on contact loss or a button press. */
void func_8012228C(Obj *obj) {
    /* The segment mode must be 0, 1 or 2 to initialize both coordinates. */
    s16 y, bound;
    s32 x;
    /* Preserve the offsets across the sine and cosine calls, with the
     * current sine result in v0 until the next projection starts. */
    register s32 dx asm("s0");
    register s32 offset asm("s2");
    register s32 sine asm("v0");
    s32 sideY;
    register Obj *pivot asm("v1");
    register s32 trigAngle asm("a0");
    s32 cosine;
    s32 side;
    register s32 direction asm("s1");
    s32 initial;
    s32 center;
    s32 angle;
    s32 shifted;
    s32 oppositeX;
    s32 oppositeY;
    register s32 phase asm("v1");
    Obj *other, *target;
    u16 pressed;

    switch (obj->unk6) {
    case 0:
        func_800EDEBC(obj, 10);
        obj->unk8C = 0;
        obj->unkB6 = 0;
        *(s16 *)(D_8009B698 + 2) = 0;
        obj->unkAA = 1;
        obj->unkB2 = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        center = D_8009E454->unk40->h.i + obj->unkB8;
        obj->unk40->h.i = center + ((obj->unk2E & 1) ? 8 : -8);
        obj->y.h.i = D_8009E454->y.h.i + obj->unkBA + 8;
        func_800200EC(4, 127);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        switch (D_8009E454->unk7A) {
        case 0:
        case 1:
            initial = D_8009E454->unk8C;
            if (initial < 2048) {
                y = rsin(initial & 4095) * (D_8009E454->unk6C - 36) >> 12;
            } else {
                y = -(rsin(initial & 4095) * (D_8009E454->unk6C - 36)) >> 12;
            }
            break;
        case 2:
            initial = (D_8009E454->unk8C + 1024) & 4095;
            if (initial < 2048) {
                y = rsin(initial) * (D_8009E454->unk6C - 36) >> 12;
            } else {
                y = -(rsin(initial) * (D_8009E454->unk6C - 36)) >> 12;
            }
            break;
        }
        if (*(s16 *)(D_8009B698 + 2)) {
            obj->y.w += 0x10000;
        }
        *(s16 *)(D_8009B698 + 2) = 1;
        if (!(D_8009C9D8[0] & X01_BTN_UD)) {
            func_800EDEBC(obj, 12);
        } else if (D_8009C9D8[0] & X01_BTN_UP) {
            func_800EDEBC(obj, 45);
            obj->y.w -= 0x18000;
            func_80043D2C((u8 *)obj, (s16)(obj->unk40->h.i + ((obj->unk2E & 1) ? -4 : 4)),
                          (s16)(obj->y.h.i - 21));
            if (!(D_1F8001F8 & 15)) {
                func_80020058(29, 0);
            }
        } else if (D_8009C9D8[0] & X01_BTN_DOWN) {
            func_800EDEBC(obj, 12);
            if (!(D_1F8001F8 & 15)) {
                func_80020058(29, 0);
            }
            obj->y.w += 0x18000;
        }
        switch (D_8009E454->unk7A) {
        case 1:
            func_801237D8(obj, D_8009E454, 2, (D_8009E454->unk8C + 1024) & 4095);
            break;
        case 2:
            func_801237D8(obj, D_8009E454, 1, D_8009E454->unk8C);
            break;
        }
        if (obj->unk69 || func_800436CC((u8 *)obj, obj->unk40->h.i + ((obj->unk2E & 1) ? 9 : -9),
                                        obj->y.h.i + 16)) {
            obj->unk8C = D_80114638[obj->unkB0];
            *(s16 *)(D_8009B698 + 2) = 0;
            obj->unkAA = 0;
            obj->unk9E = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
        bound = D_8009E454->y.h.i - y;
        if (obj->y.h.i <= bound) {
            obj->y.h.i = bound;
        }
        /* Keep the two facing paths separate through the angle adjustment.
         * Narrowing the angle after the X step preserves the load order. */
        pivot = D_8009E454;
        switch (pivot->unk7A) {
        case 0:
        case 1:
            angle = pivot->unk8C;
            if (obj->unk2E & 1) {
                obj->unk40->h.i -= 4;
                do {
                    x = (s16)angle;
                } while (0);
                if (x >= 2048) {
                    obj->unk8C = ((x + 1024) >> 4) & 255;
                    side = x + 3072;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
                    cosine = rcos(side);
                    trigAngle = side;
                    dx = cosine * 8;
                    dx >>= 12;
                    sine = rsin(trigAngle);
                    phase = angle & 4095;
                    direction -= phase;
                    trigAngle = direction;
                    offset = sine * 8;
                    offset >>= 12;
                    x = dx + (-(rcos(trigAngle) * 8) >> 12);
                    y = offset + (-(rsin(direction) * 8) >> 12);
                    break;
                } else {
                    obj->unk8C = ((x + 3072) >> 4) & 255;
                    side = x + 1024;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
                    goto projectOpposite;
                }
            } else {
                obj->unk40->h.i += 4;
                do {
                    x = (s16)angle;
                } while (0);
                if (x > 2048) {
                    direction = 4096;
                    dx = x + 1024;
                    obj->unk8C = (dx >> 4) & 255;
                    dx &= 4095;
                    side = direction - dx;
                    cosine = rcos(side);
                    trigAngle = side;
                    dx = cosine * 8;
                    dx >>= 12;
                    sine = rsin(trigAngle);
                    phase = angle & 4095;
                    direction -= phase;
                    trigAngle = direction;
                    offset = sine * 8;
                    offset >>= 12;
                    x = dx + (-(rcos(trigAngle) * 8) >> 12);
                    y = offset + (-(rsin(direction) * 8) >> 12);
                    break;
                } else {
                    goto lowAngle;
                }
            }
        case 2:
            shifted = (pivot->unk8C + 1024) & 4095;
            if (obj->unk2E & 1) {
                obj->unk40->h.i -= 4;
                x = shifted;
                if (x >= 2048) {
                    obj->unk8C = ((x + 1024) >> 4) & 255;
                    side = x + 3072;
                    goto projectPerpendicular;
                } else {
                    obj->unk8C = ((x + 3072) >> 4) & 255;
                    side = shifted + 1024;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
                    goto projectOpposite;
                }
            } else {
                obj->unk40->h.i += 4;
                x = shifted;
                if (x <= 2048) {
lowAngle:
                    dx = x + 3072;
                    obj->unk8C = (dx >> 4) & 255;
                    side = dx;
                    side &= 4095;
                    direction = 4096;
                    side = direction - side;
projectOpposite:
                    cosine = rcos(side);
                    trigAngle = side;
                    offset = cosine * 8;
                    offset >>= 12;
                    sideY = (rsin(trigAngle) * 8) >> 12;
                    direction -= ((x + 2048) & 4095);
                    oppositeX = -(rcos(direction) * 8) >> 12;
                    x = offset + oppositeX;
                    oppositeY = -(rsin(direction) * 8) >> 12;
                    y = sideY + oppositeY;
                    break;
                }
                dx = x + 1024;
                obj->unk8C = (dx >> 4) & 255;
                side = dx;
            }
projectPerpendicular:
            side &= 4095;
            direction = 4096;
            side = direction - side;
            cosine = rcos(side);
            trigAngle = side;
            dx = cosine * 8;
            dx >>= 12;
            sine = rsin(trigAngle);
            direction -= x;
            trigAngle = direction;
            offset = sine * 8;
            offset >>= 12;
            x = dx + (-(rcos(trigAngle) * 8) >> 12);
            y = offset + (-(rsin(direction) * 8) >> 12);
            break;
        }
        /* Keep the projected X pointer in v0 and the release pointer in a0. */
        target = D_8009E454;
        {
            register Fix32 *projectPos asm("v0") = obj->unk40;
            X01_PROJ_X(obj) = projectPos->h.i + x;
            X01_PROJ_Y(obj) = obj->y.h.i + y;
        }
        if (!func_801269B4(obj, target)) {
            obj->unk40->h.i += (obj->unk2E & 1) ? 4 : -4;
            obj->unk9E = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            obj->unkB2 = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            *(s16 *)(D_8009B698 + 2) = 0;
            obj->unkAA = 0;
            obj->unkAC = 1;
#ifdef VERSION_JP
            obj->unk84 = 0;
            obj->unk88 = (obj->unk2E & 1) ? 240 : 16;
            obj->unk20 = 10;
            obj->unk5 = 2;
            obj->unk8C = 0;
            obj->unk6 = 3;
#else
            func_800ED788(obj);
            obj->unk5 = 2;
            obj->unk6 = 3;
#endif
            break;
        }
        other = D_8009E454;
        obj->unk40->h.i = other->unk40->h.i + obj->unkB8 - x;
        obj->y.h.i = other->y.h.i + obj->unkBA - y;
        break;
    }
    pressed = D_1F8001FC;
    if (pressed & D_1F8003C6) {
#ifndef VERSION_JP
        D_8009C618 = 0;
#endif
        obj->unkAA = 0;
        obj->unk9C = 1;
        obj->unk9E = 0;
        *(s16 *)(D_8009B698 + 2) = 0;
        {
            register Fix32 *pos asm("a0") = obj->unk40;
            s32 current = pos->h.i;
            s32 dest = (obj->unk2E & 1) ? current + 16 : current - 16;
            /* Store the release position before testing the other buttons. */
            do {
                pos->h.i = dest;
            } while (0);
        }
        if ((D_8009BCEC & 64) && (D_8009C9D8[0] & D_1F8003C4)) {
            obj->unkA7 = 1;
        }
        obj->unk5 = 2;
        obj->unk6 = 0;
    }
}

/* Check for a launch input, then return to movement as speed falls or contact changes. */
void func_80122B1C(Obj *obj) {
    u16 pressed;

    switch (obj->unk6) {
    case 0:
        func_8010664C(obj);
        /* fall through */
    case 1:
        func_80106710(obj);
        func_8010FAB0(obj);
        func_800EDD2C(obj);
        if (!obj->unkBE) {
            if (D_8009B698[8] == obj->unk2E) {
                obj->unk9C = 1;
                obj->unk88 = -512;
#ifndef VERSION_JP
                obj->unk5 = 30;
#endif
                obj->unkA4 = 0;
                obj->unk6 = 2;
            } else {
                D_8009B698[8] = 0;
                obj->unk9C = 0;
                obj->unk88 = 0;
                obj->unkA4 = 0;
                obj->unk5 = 1;
                obj->unk6 = 0;
            }
        } else if (obj->unkA6 >= 2) {
            obj->unk9C = 1;
            obj->unk88 = -256;
            obj->unkA4 = 0;
            if (obj->unkA6 & 6) {
                obj->unkB2 = 0;
                obj->unk80 = 0;
                obj->unk82 = 0;
                obj->unk7C = 0;
                obj->unk7E = 0;
            }
#ifndef VERSION_JP
            obj->unk5 = 30;
#endif
            obj->unk6 = 2;
        }
        func_800EF40C(obj);
        pressed = D_1F8001FC;
        if (pressed & D_1F8003C6) {
#ifndef VERSION_JP
            /* Finish the input reset before checking the speed limits. */
            do {
                D_8009C618 = 0;
            } while (0);
#endif
            if (obj->unkB2 > 512) {
                obj->unkB2 = 512;
            }
            if (obj->unkB2 < -512) {
                obj->unkB2 = -512;
            }
            obj->unkA4 = 0;
            obj->unk9C = 1;
            if ((D_8009BCEC & 64) && (D_8009C9D8[0] & D_1F8003C4)) {
                obj->unkA7 = 1;
            }
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        if (((Obj *)D_8009B698)->unk2C < 4) {
            obj->unk8C = (-obj->unkB0 * 4) & 255;
        }
        if (obj->unkA4) {
#ifndef VERSION_JP
            if (!(D_1F8001F8 & 3)) {
                func_80028A74(0, 0, 255, 2);
            }
#endif
            if (!(D_1F8001F8 & 7)) {
                func_800EA16C(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 0);
            }
        }
        break;
    case 2:
        func_8010DCCC(obj);
        func_800227A4(obj, (s16)obj->unkB6, obj->unkB2);
        func_80022874(obj);
        if (!obj->unkB2) {
            D_8009B698[8] = 0;
            obj->unk9C = 0;
            obj->unk88 = 0;
            obj->unkA4 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        if (obj->unkBE) {
            obj->unk28 = D_80077214;
#ifndef VERSION_JP
            obj->unk5 = 30;
#endif
            obj->unkAC = 0;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            obj->unk6B = 0;
            obj->unk6 = 1;
        }
        func_800EF40C(obj);
        break;
    }
    func_800ED840(obj, 1);
}

/* Follow the falling item with the camera and scatter effects until landing. */
void func_80122E68(Obj *obj) {
    Obj *effect;

    switch (obj->unk4) {
    case 0:
        func_8003FDD4(obj);
        obj->unk82 = 0;
        if (obj->unk80) {
            obj->unk5 = 2;
        } else {
            obj->unk5 = 0;
        }
        obj->unk4++;
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk82 += 16;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 * 256;
            D_1F80018C = obj->unk40->w;
            D_1F800190 = obj->y.w;
            if (obj->unk69 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                obj->unk20 = 30;
                obj->unk5++;
            } else {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 49;
                    effect->unk3 = 1;
                    effect->unkC = ((u8)D_1F8001F8 + D_1F800198) & 3;
                    effect->unk40->w = obj->unk40->w;
                    effect->y.w = obj->y.w;
                    effect->unk44->w = obj->unk44->w;
                    if (D_1F8001F8 & 1) {
                        effect->unk40->w += (func_80022570() & 15) << 16;
                    } else {
                        effect->unk40->w -= (func_80022570() & 15) << 16;
                    }
                }
            }
            break;
        case 1:
            if (!--obj->unk20) {
                D_800A38BB = 4;
                obj->unk5++;
            }
            break;
        case 2:
            if (obj->unk1) {
                obj->y.h.i += 2;
                func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8);
            }
            break;
        }
        break;
    case 2:
        func_80023794(obj->unk6B);
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Spawn item 19 at the supplied integer coordinates with the requested X velocity. */
void func_80123188(Fix32 *position, u8 variant, s16 velocity) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 1;
        child->unk2 = 6;
        child->unk3 = 19;
        child->unkC = 0x80;
        child->unkF = D_8007E6E4[D_8007E61C[child->unk3]][3];
        child->unk2E = 0;
        child->unk6B = variant;
        child->unk40->w = position[0].h.i * 65536;
        child->y.w = position[1].h.i * 65536;
        child->unk44->w = position[2].h.i * 65536;
        child->unk80 = velocity;
    }
}

/* Set up the model and bounds, then play the sound and add item 11 on activation. */
void func_8012325C(Obj *obj) {
    /* Read the model pointer twice and keep its base and offset apart from
       the bounds constants until the final pointer store. */
    register u8 *table asm("v0");
    u8 *volatile *model;
    u8 *base;
    s32 offset;

    switch (obj->unk4) {
    case 0:
        if (!D_8009C122) {
            model = (u8 *volatile *)&D_1F800334;
            table = *model;
            base = *model;
            offset = ((s32 *)table)[9];
            obj->unkA4 = 0;
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 8;
            obj->unk72 = 16;
            obj->unk0 = 1;
            obj->unk69 = 0;
            obj->unk4++;
            *(u8 **)((u8 *)obj + 0xA0) = base + offset;
        } else {
            obj->unk4 = 3;
        }
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        if (!D_8009C122) {
#ifdef VERSION_JP
            func_8001E220(22, 0, 1);
#else
            func_8001E220(22, 0, 0);
#endif
            func_80029788(11, 1, 1);
        }
        obj->unk4++;
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

#ifndef VERSION_JP
/* Set the first object's state and the second object's flag when the pair check succeeds. */
void func_80123390(u8 *a, u8 *b) {
    b[0x69] = 0;
    if ((s16)func_80050FE0(a, b)) {
        a[0xA0] = 0x35;
        b[0x69] = 1;
    }
}
#endif

/* Link a contacted object, apply its hit reaction or award points based on player state. */
void func_801233E0(Obj *obj, Obj *other) {
    s16 hit = func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            if (other->unk3 == 8) {
                if ((*(u32 *)&other->unk4 & 0xFFFFFF) == 0x80301 && other->unk7 < 4) {
                    other->unk5 = 3;
                    other->unk6 = 0;
                    goto link;
                }
                if (!other->unkC) {
                    (*(s16 *)other->unk94)--;
                }
                /* Keep the state writes in their subtype branches for scheduling. */
                other->unk3 = 0;
                other->unk5 = 1;
            } else {
                other->unk5 = 1;
            }
            other->unk6 = 0;
            other->unk69 = 0;
        link:
            other->unk0 = 4;
            other->unk4 = 2;
            other->unk2E = obj->unk2E & 1;
            X01_HOLD_PTR(obj) = other;
            obj->unkAC = 2;
            break;
        }
        /* fall through */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
            other->unk69 = 8;
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (!D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
                obj->unk0 = 2;
                obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        func_8001FFE8(7);
        func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
        other->unk7A = obj->unk40->h.i > other->unk40->h.i;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 2;
        other->unk6 = 0;
        other->unk69 = 0;
        break;
    }
}

/* Set the second object's hit state and facing after the collision check. */
void func_801235F8(Obj *obj, Obj *other) {
    if (other->unk3 != 0) {
        s32 hit = (s16)func_80051604(obj, other);

        if (hit != -1 && hit < 3) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk6A = 0;
            other->unk5 = 3;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
        }
    }
}

/* Set the hit state and start the subtype-zero message when applicable. */
void func_80123680(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit != -1 && hit < 3) {
        u8 subtype = other->unk3;

        other->unk0 = 2;
        other->unk4 = 2;
        other->unk6A = 0;
        other->unk5 = 3;
        other->unk6 = 0;
        if (subtype == 0) {
            func_80031124(0x12, 2);
        }
        other->unk2E = obj->unk2E & 1;
    }
}

/* Store whether the object-pair check succeeded in byte 0x6A. */
void func_8012370C(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)func_80050FE0(a, b)) {
        b[0x6A] = 1;
    }
}

/* Start the marked hit reaction when the first object is ready. */
void func_80123748(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit != -1 && hit < 3 && obj->unkAC == 1) {
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        other->unk69 = 0;
        X01_HOLD_PTR(obj) = other;
        obj->unkAC = 2;
        func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
}

/* Separate the object from a rotating segment and record contact. */
s32 func_801237D8(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Widen the offsets into v1 for the projection multiplies. */
    s16 dx, dy;
    register s32 delta __asm__("$3");
    s16 rx, ry;
#ifdef VERSION_JP
    u32 vx;
    s16 vy, ax, ay, distance, x, y;
    s16 axis;
    s16 otherX;
    s16 step, gap;
    u32 edge;
    u32 base;
#else
    /* Preserve the projected width in s6 for the edge tests. */
    register u32 vx __asm__("$22");
    s16 vy, ax, ay, distance, x, y;
    s16 axis;
    s16 otherX;
    s16 step, gap;
    /* Keep the unsigned base in v0 and the endpoint in a2. Otherwise
       GCC reloads the base into the endpoint register. */
    register u32 edge __asm__("$6");
    register u32 base __asm__("$2");
#endif
    s16 current;
    /* A local keeps the padding grouped with the projected height. */
    s32 pad;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return 0;
    }
    rx = obj->unk40->h.i - other->unk40->h.i;
    ay = other->unk6C;
    ax = ay + rx;
    dx = rx;
    if ((u16)ax > other->unk6E) {
        return 0;
    }
    ry = obj->y.h.i - other->y.h.i;
    ay += ry;
    dy = ry;
    if ((u16)ay > other->unk6E) {
        return 0;
    }

    /* Only modes zero through two supply the segment vector. */
    switch (mode) {
#ifdef VERSION_JP
    case 0:
        vx = (u32)(rcos(angle) * other->unk6C) >> 12;
        vy = (rsin(angle) * other->unk6C) >> 12;
        break;
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 1;
        }
        vx = (u32)(rcos(angle) * other->unk6C) >> 12;
        vy = (rsin(angle) * other->unk6C) >> 12;
        break;
#else
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 1;
        }
        /* fall through */
    case 0:
        vx = (u32)(rcos(angle) * other->unk6C) >> 12;
        vy = (rsin(angle) * other->unk6C) >> 12;
        break;
#endif
    }

    ax = vx;
    ay = vy;
    if ((s16)vx < 0) {
        ax = -vx;
    }
    if (ay < 0) {
        ay = -ay;
    }
    axis = ax < ay;
    if (!ax) {
        axis = 3;
    } else if (!ay) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        delta = dx;
        y = delta * vy / (s16)vx;
        break;
    case 1:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        delta = dy;
        x = delta * (s16)vx / -vy;
        break;
    case 2:
        y = 0;
        break;
    case 3:
        x = 0;
        break;
    }
    if (!(axis & 1)) {
        if (obj->y.h.i < other->y.h.i - y) {
            pad = 4;
            if (other->y.h.i - (y + pad) > obj->y.h.i + obj->unk70) {
                return 3;
            }
            if (D_1F8001D2) {
                if (dx > 0) {
                    obj->unk40->h.i = other->unk40->h.i + vx;
                } else {
                    obj->unk40->h.i = other->unk40->h.i - vx;
                }
                return 3;
            }
            obj->y.h.i = other->y.h.i - (y + pad) - obj->unk70;
            obj->y.h.frac = 0;
            obj->unk7E = 0;
            obj->unk69 = 1;
            if (obj->unk9E) {
                return 3;
            }
            other->unk7C = dx;
            other->unk69 = 1;
            if ((angle > 1024 && angle <= 2048) || angle > 3072) {
                step = ((~angle + 1) & 1023U) >> 6;
                if (step > 8) {
                    step = 8;
                }
                obj->unkB0 = step;
            } else {
                step = (angle & 1023U) >> 6;
                if (step > 8) {
                    step = 8;
                }
                step = -step;
                obj->unkB0 = step;
            }
        } else {
#ifndef VERSION_JP
            if (obj->unk4 == 1 && obj->unk5 < 2) {
                if (dy < 0) {
                    distance = -dy;
                } else {
                    distance = dy;
                }
                if (distance < 8) {
                    pad = 4;
                    if (other->y.h.i - (y - pad) < obj->y.h.i - (obj->unk72 - obj->unk70)) {
                        return 3;
                    }
                    obj->y.h.i = other->y.h.i - (y - pad) + (obj->unk72 - obj->unk70);
                    if (dx < 0) {
                        obj->unk40->h.i -= y;
                    } else {
                        obj->unk40->h.i += y;
                    }
                    return 3;
                }
            }
#endif
            pad = 4;
            if (other->y.h.i - (y - pad) < obj->y.h.i - (obj->unk72 - obj->unk70)) {
                return 3;
            }
            if (D_1F8001D2) {
                gap = obj->y.h.i - (other->y.h.i - (y - pad) + (obj->unk72 - obj->unk70));
                if (dx > 0) {
                    base = *(u16 *)&other->unk40->h.i;
                    edge = base + vx;
                    current = obj->unk40->h.i;
                    ay = edge - current + 2;
                    if ((u16)ay >= 8) {
                        obj->unk40->h.i = current + gap;
                    } else {
                        obj->unk40->h.i = edge;
                    }
                } else {
                    base = *(u16 *)&other->unk40->h.i;
                    edge = base - vx;
                    current = obj->unk40->h.i;
                    ay = current - edge + 2;
                    if ((u16)ay >= 8) {
                        obj->unk40->h.i = current - gap;
                    } else {
                        obj->unk40->h.i = edge;
                    }
                }
                return 3;
            }
            obj->y.h.i = other->y.h.i - (y - pad) + (obj->unk72 - obj->unk70);
            if (obj->unk7E < 0) {
                obj->unk7E = 0;
            }
        }
    } else {
#ifdef VERSION_JP
        otherX = other->unk40->h.i;
        if (otherX + x < obj->unk40->h.i) {
            if (otherX + 12 + x < obj->unk40->h.i - (obj->unk6E - obj->unk6C)) {
                return 3;
            }
            obj->unk40->h.i = x + (otherX + 12) + (obj->unk6E - obj->unk6C);
            if (obj->unk7E > 0x300) {
                obj->unk7E = 0x300;
            }
        } else {
            if (otherX - 12 + x > obj->unk40->h.i + obj->unk6C) {
                return 3;
            }
            obj->unk40->h.i = x + (otherX - 12) - obj->unk6C;
            if (obj->unk7E > 0x300) {
                obj->unk7E = 0x300;
            }
        }
#else
        y = 16;
        if (obj->unk69) {
            if (dx < 0) {
                distance = -dx;
            } else {
                distance = dx;
            }
            if (distance < 10) {
                y = 4;
            }
        }
        otherX = other->unk40->h.i;
        if (otherX + x < obj->unk40->h.i) {
            if (otherX + y + x < obj->unk40->h.i - (obj->unk6E - obj->unk6C)) {
                return 3;
            }
            obj->unk40->h.i = x + (otherX + y) + (obj->unk6E - obj->unk6C);
            if (obj->unk7E > 0x300) {
                obj->unk7E = 0x300;
            }
        } else {
            if (otherX - y + x > obj->unk40->h.i + obj->unk6C) {
                return 3;
            }
            obj->unk40->h.i = x + (otherX - y) - obj->unk6C;
            if (obj->unk7E > 0x300) {
                obj->unk7E = 0x300;
            }
        }
#endif
    }
    /* The caller ignores the return value on contact. */
}

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void func_80123EE0(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_801237D8(first, second, 0, second->unk8C);
    } else {
        func_801237D8(first, second, subtype, second->unk8C);
        func_801237D8(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

extern s16 *D_8013B9DC[];

/* Separate side hits using a height-indexed offset, or land on top. */
s32 func_80123F58(Obj *a, Obj *b) {
    s16 dy, dx, height, index, shift, offset, width;
    s16 bx, ax, bw, aw;
    s16 *table;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) > 90) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    /* Reuse the height test temporary for the profile offset to keep its register. */
    offset = dy + (b->unk70 + a->unk70);
    if ((u16)offset > a->unk72 + b->unk72) {
        return 0;
    }
    height = -dy;
    index = height - 24;
    table = D_8013B9DC[b->unk3];
    if (index < 0) {
        index = 0;
    }
    offset = table[index >> 3];
    dx = a->unk40->h.i - (b->unk40->h.i + offset);
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return 0;
    }
    if (dx < 0) {
        shift = -width;
    } else {
        shift = (bw - bx) + (aw - ax);
    }
    if ((u16)(b->unk70 + a->unk70) - height > 8) {
        a->unk40->h.i = shift + (b->unk40->h.i + offset);
        if (shift < 0) {
            a->unkA6 = 2;
        } else {
            a->unkA6 = 3;
        }
        return 2;
    }
    if (a->unk9C & 1) {
        a->unk40->h.i = shift + (b->unk40->h.i + offset);
        return 2;
    }
    a->y.h.i = b->y.h.i - (b->unk70 + a->unk70);
    a->y.h.frac = 0;
    a->unk69 = 1;
    b->unk69 = 1;
    if (shift >= 0) {
        a->unkBE = 8;
        a->unkB0 = 2;
    } else {
        a->unkBE = 9;
        a->unkB0 = -2;
    }
    return 1;
}

/* Resolve contact with the slope and limit the horizontal push to eight. */
s32 func_8012416C(Obj *a, Obj *b) {
    s16 dx, dy, width, height, rise;
    s16 speed;
    s16 at, bt, ah, bh;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) > 90) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    if ((u16)(b->unk6C + dx) > b->unk6E) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    at = a->unk70;
    bt = b->unk70;
    ah = a->unk72;
    bh = b->unk72;
    if ((u16)(dy + (at + bt)) > ah + bh) {
        return 0;
    }
    if (dy <= 24) {
        width = b->unk30 - b->unk40->h.i;
        height = b->unk34 - b->y.h.i;
        if (dx <= 0) {
            rise = 0;
        } else {
            rise = dx * height / width;
        }
        if (b->y.h.i + rise > a->y.h.i + a->unk70) {
            return 0;
        }
        a->y.h.i = b->y.h.i + rise - a->unk70;
        a->y.h.frac = 0;
        a->unk7E = 0;
        a->unk69 = 1;
#ifdef VERSION_JP
        b->unk69 = 1;
#else
        if (a->unkAC != 3) {
            b->unk69 = 1;
        }
#endif
        if (b->unk8C > 2048) {
            speed = ((u32)-b->unk8C & 4095) >> 6;
            if (speed > 8) {
                speed = 8;
            }
        } else {
            speed = (b->unk8C >> 6) & 255;
            if (speed > 8) {
                speed = 8;
            }
            speed = -speed;
        }
        a->unkB0 = speed;
        return 1;
    }
    /* This path leaves the return value unspecified. The caller ignores it. */
    a->y.h.i = b->y.h.i + ((bh - bt) + (ah - at));
    if (a->unk7E < 0) {
        a->unk7E = 0;
    }
}

/* Run the object-pair handler when the second object has subtype zero. */
void func_8012437C(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        func_80051A18(obj, other);
    }
}

/* Run the object-pair handler when the second object has subtype zero. */
void func_801243AC(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        func_80051090(obj, other);
    }
}

/* On contact, face the other object and start the hit response. */
void func_801243DC(Obj *obj, Obj *other) {
    s16 contact;

    if (obj->unk5 != 0x22) {
        if (other->unk3 == 7) {
            contact = func_80051A18(obj, other);
        } else {
            contact = func_80123F58(obj, other);
        }
#ifdef VERSION_JP
        if (contact == 1 && !(obj->unk0 & 2) && !(other->unk0 & 2)) {
#else
        if (contact == 1 && !D_1F8001A4 && !(obj->unk0 & 2) && !(other->unk0 & 2)) {
#endif
            obj->unk0 = 2;
            if (other->unk40->h.i > obj->unk40->h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
            D_1F80019E = 0;
        }
    }
}

/* Separate side hits and adjust vertical position on the upper and lower edges. */
void func_801244E8(Obj *a, Obj *b) {
    s32 pad[1]; /* Preserve the local frame used for the overlap test. */
    s16 dx, dy, x, top, originalX;
    s16 bx, ax, bw, aw;
    s16 width;
    s32 height;
    u16 test;

#ifdef VERSION_JP
    if (a->unk0 == 3 || b->unk3 != 6) {
#else
    if (a->unk0 == 4 || b->unk3 != 6) {
#endif
        return;
    }
    if ((u16)(a->unk44->h.i - b->unk38 + 45) >= 91) {
        return;
    }
    dx = a->unk40->h.i - b->unk30;
    bx = b->unk6C;
    ax = a->unk6C;
    width = bx + ax;
    bw = b->unk6E;
    aw = a->unk6E;
    if ((u16)(dx + width) > bw + aw) {
        return;
    }
    dy = (s16)(a->y.h.i - 16) - b->unk34;
    test = dy + (b->unk70 + a->unk70);
    if (test > a->unk72 + b->unk72) {
        return;
    }
    originalX = dx;
    x = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (bw - bx) + (aw - ax);
        x = width;
    }
    if ((u16)(x - dx) < 4) {
        a->unk40->h.i = b->unk30 + width;
        return;
    }
    if (dy <= 0) {
        if (!(a->unk9C & 1)) {
            top = b->unk34 - (s16)(b->unk70 + a->unk70 - 16);
            a->unk69 = 1;
            a->y.h.frac = 0;
            a->y.h.i = top;
            if (originalX >= 0) {
                a->unkBE = 8;
                a->unkB0 = 2;
            } else {
                a->unkBE = 9;
                a->unkB0 = -2;
            }
        }
    } else {
        height = ((u16)b->unk72 - (u16)b->unk70) + ((u16)a->unk72 - (u16)a->unk70) + 16;
        a->y.h.i = b->unk34 + height;
        if (a->unk7E < 0) {
            a->unk7E = 0;
        }
    }
}

/* Run the object-pair handler after clearing the second object flag. */
void func_801246C4(Obj *obj, Obj *other) {
    other->unk69 = 0;
    func_8012416C(obj, other);
}

extern u8 D_8013BAE8[];

/* Test contact against a rotated segment and set the direction and strength of its response. */
s32 func_801246E4(Obj *a, Obj *b, s32 subtype, s32 angle) {
    /* Keep the angle in s3 and subtype in s6 across the two trig calls. */
    register s32 theta asm("s3") = angle;
    register s32 kind asm("s6") = subtype;
    s16 dx, dy;
    s16 x, y, width, height, distance;
    s32 base;
    /* Use v0 for the angle shift and subtype mask so the saved values stay intact. */
    register s32 scaled asm("v0");
    s16 offset;
    s16 axis;
    s32 result;
    u16 direction;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) > 90) {
        return 0;
    }
    dx = a->unk40->h.i - b->unk40->h.i;
    width = b->unk6C + dx;
    if ((u16)width > b->unk6E) {
        return 0;
    }
    dy = a->y.h.i - b->y.h.i;
    height = b->unk6C + dy;
    if ((u16)height > b->unk6E) {
        return 0;
    }
    /* Only subtypes 0 through 2 initialize the projected coordinates. */
    switch ((u8)kind) {
    case 1:
    case 2:
        /* Reuse width for the quadrant to preserve the register used by the bounds tests. */
        base = dy < 0 ? 3072 : 0;
        width = base;
        if (dx > 0) {
            width = base - 1024;
            if (!base) {
                width = 1024;
            }
        }
        if ((u32)(((u16)(theta - width) & 4095) - 1536) > 1792) {
            return 0;
        }
        /* fall through */
    case 0:
        x = rcos(theta) * b->unk6C >> 12;
        y = rsin(theta) * b->unk6C >> 12;
        break;
    }
    width = x;
    height = y;
    if (width < 0) {
        width = -width;
    }
    if (height < 0) {
        height = -height;
    }
    axis = width < height;
    if (width == 0) {
        axis = 3;
    } else if (height == 0) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        distance = dx;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance > width) {
            return 0;
        }
        offset = b->y.h.i - dx * y / x;
        offset = a->y.h.i - offset + 6;
        height = a->unk70 + offset;
        if ((u16)height > a->unk72 + 12) {
            return 0;
        }
        break;
    case 1:
        distance = dy;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance > height) {
            return 0;
        }
        offset = b->unk40->h.i - dy * x / y;
        offset = a->unk40->h.i - offset + 6;
        width = a->unk6C + offset;
        if ((u16)width > a->unk6E + 12) {
            return 0;
        }
        break;
    case 2:
        offset = a->y.h.i - b->y.h.i + 6;
        height = a->unk70 + offset;
        if ((u16)height > a->unk72 + 12) {
            return 0;
        }
        break;
    case 3:
        offset = a->unk40->h.i - b->unk40->h.i + 6;
        width = a->unk6C + offset;
        if ((u16)width > a->unk6E + 12) {
            return 0;
        }
        break;
    }
    scaled = theta >> 4;
    direction = scaled & 255;
    scaled = (u8)kind;
    if (!scaled) {
        if (axis & 1) {
            if (y <= 0) {
                if (dy < 0) {
                    direction = (direction + 128) & 255;
                }
            } else if (dy > 0) {
                direction = (direction + 128) & 255;
            }
        } else {
            if (x > 0) {
                if (dx < 0) {
                    direction = (direction + 128) & 255;
                }
            } else if (dx > 0) {
                direction = (direction + 128) & 255;
            }
        }
    }
    if ((u8)(D_8013BAE8[a->unk2E & 7] - direction) < 128) {
        b->unk80 = 1536;
    } else {
        b->unk80 = -1536;
    }
    result = func_800509F4((u8 *)a, (u8 *)b);
    if (result) {
        if (result >= 4) {
            if (b->unk80 > 0) {
                b->unk80 += 1024;
            } else {
                b->unk80 -= 1024;
            }
        } else if (result >= 2) {
            if (b->unk80 > 0) {
                b->unk80 += 512;
            } else {
                b->unk80 -= 512;
            }
        }
        func_8001FFE8(5);
        func_800224FC(1, a->x.h.i, a->y.h.i, a->z.h.i);
    }
    D_1F80019E = 0;
    return 1;
}

/* Retry a failed check at a perpendicular angle for nonzero subtypes. */
void func_80124BA0(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_801246E4(first, second, 0, second->unk8C);
    } else if (!func_801246E4(first, second, subtype, second->unk8C)) {
        func_801246E4(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void func_80124C1C(u8 *a, u8 *b) {
    if (b[3] == 0 && (s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

/* Run the hit reaction on a successful check when the second subtype is zero. */
void func_80124C74(u8 *a, u8 *b) {
    if (b[3] == 0 && (s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

/* Check a height-dependent contact profile and copy the facing on a hit. */
void func_80124CCC(Obj *a, Obj *b) {
    s16 dy, dx, index, offset, width;
    s16 *table;

    if (b->unk0 & 4) {
        return;
    }
    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) > 90) {
        return;
    }
    dy = a->y.h.i - b->y.h.i;
    /* Keep the height test and profile lookup in the same register. */
    offset = dy + (b->unk70 + a->unk70);
    if ((u16)offset > a->unk72 + b->unk72) {
        return;
    }
    index = -dy - 24;
    table = D_8013B9DC[b->unk3];
    if (index < 0) {
        index = 0;
    }
    offset = table[index >> 3];
    dx = a->unk40->h.i - (b->unk40->h.i + offset);
    width = b->unk6C + a->unk6C;
    if ((u16)(dx + width) > b->unk6E + a->unk6E) {
        return;
    }
    if (func_800508E4((u8 *)a, (u8 *)b)) {
        b->unk2E = a->unk2E & 1;
    }
    D_1F80019E = 0;
}

/* Record the reaction strength and choose the affected object's facing. */
void func_80124E1C(Obj *obj, Obj *other) {
    if (other->unk3 == 0) {
        s32 contact = func_8005242C((u8 *)obj, (u8 *)other);
        s16 direction = contact;

        if (direction >= 0) {
            u16 facing;

            other->unk9A = (s16)func_800508E4((u8 *)obj, (u8 *)other) >> 1;
            if (direction == 2) {
                facing = (u32)contact << 1;
            } else {
                facing = (obj->unk2E & 1) << 1;
            }
            other->unk2E = facing;
            D_1F80019E = 0;
        }
    }
}

s32 func_80052624(u8 *, u8 *);

/* Propagate the hit response along the linked pieces in both directions. */
void func_80124EC0(Obj *obj, Obj *other) {
    Obj *piece;
    s32 result;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) < 0) {
        return;
    }
    if (!other->unkC) {
        result = func_80050C94((u8 *)obj, (u8 *)other);
        if (result) {
            if (result == 2) {
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
            }
            if (other->unk0 != 3) {
                if (result == 2) {
                    other->unk0 = 2;
                } else {
                    other->unk0 = 3;
#ifndef VERSION_JP
                    if (other->unk4 != 2) {
                        func_8002E404((u8 *)other);
                    }
#endif
                }
                other->unk2E = (obj->unk2E & 1) + 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                for (piece = other->unk94; piece; piece = piece->unk94) {
                    if (result == 2) {
                        piece->unk0 = 2;
                    } else {
                        piece->unk0 = 3;
                    }
                    piece->unk2E = (obj->unk2E & 1) + 2;
                    piece->unk4 = 2;
                    piece->unk5 = 0;
                    piece->unk6 = 0;
                }
            }
        }
    } else {
        switch (func_80050BBC((u8 *)obj, (u8 *)other)) {
        case 0:
            piece = *(Obj **)other->padA8;
            piece->unk68 = 0;
            piece->unk9E = 1;
            piece->pad9F[0] = 0;
            break;
        case 2:
            if (!(other->unk0 & 2)) {
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                piece = *(Obj **)other->padA8;
                piece->unk98 = 0;
                other->unk2E = (obj->unk2E & 1) + 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                for (piece = other->unk90; piece; piece = piece->unk90) {
                    piece->unk0 = 2;
                    piece->unk2E = (obj->unk2E & 1) + 2;
                    piece->unk4 = 2;
                    piece->unk5 = 0;
                    piece->unk6 = 0;
                }
                for (piece = other->unk94; piece; piece = piece->unk94) {
                    piece->unk0 = 2;
                    piece->unk2E = (obj->unk2E & 1) + 2;
                    piece->unk4 = 2;
                    piece->unk5 = 0;
                    piece->unk6 = 0;
                }
            }
            break;
        case 1:
            if (!(other->unk0 & 2)) {
                other->unk0 = 3;
                piece = *(Obj **)other->padA8;
                piece->unk68 = 1;
                piece->unk9E = 0;
                other->unk2E = (obj->unk2E & 1) + 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                for (piece = other->unk90; piece; piece = piece->unk90) {
                    piece->unk0 = other->unk0;
                    piece->unk2E = (obj->unk2E & 1) + 2;
#ifndef VERSION_JP
                    if (!piece->unkC && piece->unk4 != 2) {
                        func_8002E404((u8 *)piece);
                    }
#endif
                    piece->unk4 = 2;
                    piece->unk5 = 0;
                    piece->unk6 = 0;
                }
                for (piece = other->unk94; piece; piece = piece->unk94) {
                    piece->unk0 = other->unk0;
                    piece->unk2E = (obj->unk2E & 1) + 2;
                    piece->unk4 = 2;
                    piece->unk5 = 0;
                    piece->unk6 = 0;
                }
            }
            break;
        }
    }
    D_1F80019E = 0;
}

/* Reset script control on contact and advance the affected object on a hit. */
void func_8012523C(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        if (other->unk6A == 2) {
            D_800A5398.unk0 = 1;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        other->unk6A = 0;
        other->unk7A = obj->unk2E & 1;
        if (func_80050D80((u8 *)obj, (u8 *)other)) {
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
        D_1F80019E = 0;
    }
}

/* Run the hit reaction when the object-pair check succeeds. */
void func_801252F4(u8 *a, u8 *b) {
    if ((s16)func_80052558(a, b) >= 0) {
        func_800508E4(a, b);
    }
}

extern u8 D_8009C218;
void func_801319D0(s32 x, s32 y, s32 z);

/* Respond to a hit by reducing the counter or starting the removal effects. */
void func_8012533C(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)func_80052558((u8 *)obj, (u8 *)other) < 0) {
        return;
    }
    if (D_8009C218) {
        func_800508E4((u8 *)obj, (u8 *)other);
        return;
    }
    hit = func_800509F4((u8 *)obj, (u8 *)other);
    if (hit == 0) {
        return;
    }
    if (hit >= 3) {
        if (hit != 6) {
            func_8001FFE8(5);
        }
        func_800224FC(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        func_801319D0(other->unk40->h.i, other->y.h.i, other->unk44->h.i);
        func_800322A4(0, other->unk40->h.i, other->y.h.i, other->unk44->h.i);
    } else {
        if (hit == 2) {
            /* Keep each effect call in its own branch for the shared tail. */
            other->unk98 = 0;
            func_8001FFE8(5);
            func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        } else {
            if (--other->unk98 <= 0) {
                other->unk98 = 0;
            }
            func_8001FFE8(5);
            func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Classify contact against the secondary bounds, allowing an extra horizontal margin. */
s32 func_80125484(Obj *a, Obj *b) {
    s32 pad[1]; /* Preserve the local frame used for the overlap test. */
    s16 dx, dy, x, y;
    s16 bx, bw, width, height;
    s16 margin, depth;

    if ((u16)(a->unk44->h.i - b->unk44->h.i + 45) >= 91) {
        return -1;
    }
    bx = ((s16 *)b->pad48)[0];
    margin = a->unkAC == 1;
    width = margin + (bx + a->unk6C);
    dx = a->unk40->h.i - b->unk40->h.i;
    bw = ((s16 *)b->pad48)[1];
    if ((u16)(dx + width) > bw + a->unk6E + margin * 2) {
        return -1;
    }
    dy = a->y.h.i - b->y.h.i;
    height = ((s16 *)b->pad48)[3] + a->unk70;
    if ((u16)(dy + height) > a->unk72 + ((s16 *)b->pad48)[4]) {
        return -1;
    }
    x = dx;
    if (dx < 0) {
        dx = -dx;
    } else {
        width = margin + ((bw - bx) + (a->unk6E - a->unk6C));
    }
    depth = width - dx;
    y = dy;
    if (dy < 0) {
        dy = -dy;
    } else {
        height = (a->unk72 - a->unk70) + (((s16 *)b->pad48)[4] - ((s16 *)b->pad48)[3]);
    }
    dy = height - dy;
    if (y <= 8) {
        if (depth < dy) {
            return x >= 0;
        }
        return 2;
    }
    if (depth >= dy) {
        return 3;
    }
    return x >= 0;
}

/* Link the contacted object or trigger a reaction according to the contact side. */
void func_80125630(Obj *obj, Obj *other) {
    u8 state;
    s32 mode;
    s32 side = func_80125484(obj, other);

    if ((s16)side == -1) {
        return;
    }
    state = obj->unkAC;
    if (state != 2 && *(s16 *)&other->unkAC == 19) {
        mode = 0;
    } else {
        mode = state;
    }
    switch ((s16)mode) {
    case 1:
        if ((s16)side < 3) {
            other->unk0 = 2;
            other->unk6A = 0;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
            X01_HOLD_PTR(obj) = other;
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!(other->unk0 & 2) && !D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
            if ((s16)side == 3 && other->unk6A == 1) {
                if (obj->unkAC == 1) {
                    obj->unkAC = 0;
                }
                other->unk0 = 4;
                other->unk6A = 2;
                obj->unk0 = 2;
                obj->unk4 = 1;
                obj->unk5 = 64;
                obj->unk6 = 0;
                obj->unk7 = 0;
            } else {
                obj->unk0 = 2;
                obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            other->unk0 = 3;
            if (other->unk6A == 2) {
                D_800A5398.unk0 = 1;
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
            }
            other->unk6A = 0;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk7A = obj->unk40->h.i > other->unk40->h.i;
        }
        break;
    }
}

/* Propagate contact and release in both directions along the linked pieces. */
void func_8012589C(Obj *obj, Obj *other) {
    s16 side = func_80051604(obj, other);
    Obj *part;

    if (side == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (side < 3) {
            if (!other->unk6A) {
#ifdef VERSION_JP
                if (!(obj->unk0 & 2)) {
#else
                if (!D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
                    obj->unkAC = 0;
                    obj->unk0 = 2;
                    obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
                    obj->unk4 = 2;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                    func_800505B0((u8 *)obj, 1);
                }
            } else {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk69 = 0;
                other->unk5 = 1;
                other->unk6 = 0;
                for (part = other->unk90; part; part = part->unk90) {
                    part->unk0 = 2;
                    part->unk69 = 0;
                    part->unk4 = 2;
                    part->unk5 = 3;
                    part->unk6 = 0;
                }
                for (part = other->unk94; part; part = part->unk94) {
                    part->unk0 = 2;
                    part->unk69 = 0;
                    part->unk4 = 2;
                    part->unk5 = 3;
                    part->unk6 = 0;
                }
                X01_HOLD_PTR(obj) = other;
                obj->unkAC = 2;
                func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!(other->unk0 & 2) && !D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
            obj->unk0 = 2;
            obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            other->unk0 = 3;
            other->unk68 = 1;
            other->unk2E = obj->unk40->h.i > other->unk40->h.i ? 3 : 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            for (part = other->unk90; part; part = part->unk90) {
                part->unk0 = 3;
                part->unk68 = 1;
                part->unk2E = obj->unk40->h.i > other->unk40->h.i ? 3 : 2;
                part->unk4 = 2;
                part->unk5 = 0;
                part->unk6 = 0;
            }
            for (part = other->unk94; part; part = part->unk94) {
                part->unk0 = 3;
                part->unk68 = 1;
                part->unk2E = obj->unk40->h.i > other->unk40->h.i ? 3 : 2;
                part->unk4 = 2;
                part->unk5 = 0;
                part->unk6 = 0;
            }
        }
        break;
    }
}

/* Handle contact by selecting a side, linking the other object or reacting to a hit. */
void func_80125BB4(Obj *obj, Obj *other) {
    u8 state;
    s16 hit;

    if (obj->unk9E) {
        return;
    }
    state = other->unk0;
    if (state == 5) {
        return;
    }
    if (!(state & 2)) {
        hit = func_80051284(obj, other);
        if (!hit) {
            return;
        }
        if (hit == 1) {
            if (obj->unkAC != 1) {
                if ((s16)(obj->unk40->h.i - other->unk40->h.i) >= 0) {
                    obj->unkBE = 8;
                    obj->unkB0 = 2;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -2;
                }
            } else {
                other->unk0 = 2;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                other->unk69 = 0;
                X01_HOLD_PTR(obj) = other;
                obj->unkAC = 2;
            }
        } else if (!other->unk3) {
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (!D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
                obj->unk0 = 2;
                if (other->unk40->h.i > obj->unk40->h.i) {
                    obj->unk2E = 1;
                } else {
                    obj->unk2E = 0;
                }
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
                D_1F80019E = 0;
            }
            return;
        }
        D_1F80019E = 0;
    } else if ((s16)func_80051C98((u8 *)obj, (u8 *)other) && !other->unk3) {
#ifdef VERSION_JP
        if (!(obj->unk0 & 2)) {
#else
        if (!D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
            obj->unk0 = 2;
            if (other->unk40->h.i > obj->unk40->h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
            D_1F80019E = 0;
        }
    }
}

extern u8 D_8009C234[];

/* Handle contact, trigger event 0xB1 once and start the hit response. */
void func_80125DA8(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    if ((s16)func_80050FE0((u8 *)obj, (u8 *)other) && !(obj->unk0 & 2)) {
#else
    if (obj->unkAC != 2 && (s16)func_80050FE0((u8 *)obj, (u8 *)other) &&
        !D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
        obj->unk0 = 2;
        if (obj->unkAC == 1) {
            obj->unkAC = 0;
        }
        if (obj->unk98 != 1 && !D_8009C234[0]) {
            func_8001E220(0xB1, 0, 1);
            D_8009C234[0] = 1;
        }
        if (other->unk40->h.i > obj->unk40->h.i) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        obj->unk4 = 2;
        obj->unk5 = 0;
        obj->unk6 = 0;
#ifndef VERSION_JP
        obj->unkD1 = 1;
#endif
        func_800505B0((u8 *)obj, 1);
        D_1F80019E = 0;
    }
}

/* Run the object-pair handler. */
void func_80125ED4(Obj *obj, Obj *other) {
    func_80051090(obj, other);
}


/* Set the contact reaction or copy the script mode to the affected object. */
void func_80125EF4(Obj *obj, Obj *other) {
    other->unk6A = 0;
    if (func_80051284(obj, other) && D_8009C218 == 0) {
        if (other->unk98 != 0) {
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (D_1F8001A4 == 0 && !(obj->unk0 & 2)) {
#endif
                s32 otherX, x;

                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                if (x < otherX) {
                    obj->unk2E = 1;
                } else {
                    obj->unk2E = 0;
                }
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
                D_1F80019E = 0;
            }
        } else if (((u8 *)obj)[0xC3] != 0) {
            other->unk6A = obj->unkA6;
        }
    }
}


/* Copy the contact byte on collision result 2 when the first object's flag is set. */
void func_80125FFC(u8 *a, u8 *b) {
    b[0x6A] = 0;
    if ((s16)func_80051284(a, b) == 2 && a[0xC3] != 0) {
        b[0x6A] = a[0xA6];
    }
}

/* Snap a contacting object to the facing edge of the vertical profile. */
void func_80126064(Obj *obj, Obj *other) {
    u8 subtype = other->unk3;
    s16 dx, offset, width;
    /* Reuse a0 for the edge after the vertical delta has selected the row. */
    register s16 edge asm("a0");
    register s32 dy asm("a0");
    /* Preserve the signed height for the overlap comparison. */
    register s32 height asm("v0");
    register s16 *table asm("v1");
    s16 index;

    if (subtype == 7) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    dy = other->unk34;
    dy = X01_PROJ_YU(obj) - dy;
    height = other->unk38;
    offset = dy + height;
    if ((u16)offset > height) {
        return;
    }
    {
        /* Reuse v1 for the scaled subtype and its row so GCC scales before negating dy. */
        register s32 slot asm("v1") = subtype * sizeof(*D_8013B9DC);
        table = *(s16 **)((u8 *)D_8013B9DC + slot);
    }
    index = (s16)-dy;
    offset = table[index >> 3];
    edge = other->unk6C;
    dx = edge + (X01_PROJ_XU(obj) - (other->unk40->h.i + offset));
    other->unk30 = offset;
    width = other->unk6E;
    if ((u16)dx > width) {
        return;
    }
    if (!(obj->unk2E & 1)) {
        edge = -edge;
    } else {
        edge = width - edge;
    }
    obj->unk40->h.i = edge + (other->unk40->h.i + offset);
    obj->unk9E = 7;
    obj->unkB8 = edge;
    obj->unkBA = obj->y.h.i - other->y.h.i;
    D_1F80019E = 0;
    D_1F8003C0 = other;
    obj->unk7E = 0;
    if (!((u8 *)obj)[0xA9]) {
        other->unk68 = 2;
        other->unk2E = obj->unk2E & 1;
    }
}

/* Record the contact and relative offsets for a subtype-six object. */
void func_801261C4(Obj *obj, Obj *other) {
    s32 otherY;
    u16 positionY;

    if (other->unk3 != 6) {
        return;
    }
    if ((u16)((u32)obj->unk44->h.i - (u32)other->unk38 + 45) >= 91) {
        return;
    }
    if ((u16)((u32)X01_PROJ_XU(obj) - (u32)other->unk30 + other->unk6C) > other->unk6E) {
        return;
    }
    if ((u16)((u32)X01_PROJ_YU(obj) - (u32)other->unk34 + other->unk70) > other->unk72) {
        return;
    }
    obj->unk9E = 3;
    obj->unkB8 = (s16)((u32)other->unk30 - (u32)other->unk40->h.i);
    otherY = other->unk34;
    positionY = other->y.h.i;
    obj->unk7E = 0;
    obj->unkBA = (u16)((u32)otherY - positionY);
    other->unk69 = 1;
    D_1F80019E = 0;
    D_1F8003C0 = other;
}


/* Record the collision offset and mark the nonzero-subtype object on contact. */
void func_8012629C(Obj *obj, Obj *other) {
    if (other->unk3 != 0 && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk68 = 1;
        D_1F8003C0 = other;
    }
}

/* Record contact with a subtype-zero object and copy the facing as bit 1. */
void func_8012631C(Obj *obj, Obj *other) {
    if (other->unk3 == 0 && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->unk9E = 4;
        offset = D_1F8003BC;
        obj->unkBA = 0;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk6A = 1;
        facing = obj->unk2E;
        D_1F8003C0 = other;
        other->unk2E = (facing & 1) * 2;
    }
}

/* Test contact with the rotating segment and save the attachment offsets. */
s32 func_801263AC(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Preserve the offsets in s3 and s6 across the trig calls. Widen them
       into v1 for multiplication so GCC keeps the original offsets. */
    register s16 dx __asm__("$19"), dy __asm__("$22");
    register s32 delta __asm__("$3");
    /* Keep the quotient in v0 before saving the point in s7. Reuse v0
       for the final offset so the adjustment leaves the point intact. */
    register s32 x __asm__("$2");
    register s16 offset __asm__("$2");
    register s16 point __asm__("$23");
    s16 rx, ry, ay;
    s16 vx, vy, ax, distance, y;
    s16 axis;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return 0;
    }
    rx = X01_PROJ_X(obj) - other->unk40->h.i;
    ay = other->unk6C;
    ax = ay + rx;
    dx = rx;
    if ((u16)ax > other->unk6E) {
        return 0;
    }
    ry = X01_PROJ_Y(obj) - other->y.h.i;
    ay += ry;
    dy = ry;
    if ((u16)ay > other->unk6E) {
        return 0;
    }

    /* Only modes zero through two supply the segment vector. */
    switch (mode) {
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 0;
        }
        /* fall through */
    case 0:
        vx = (rcos(angle) * other->unk6C) >> 12;
        vy = (rsin(angle) * other->unk6C) >> 12;
        break;
    }

    ax = vx;
    ay = vy;
    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    axis = ax < ay;
    if (!ax) {
        axis = 3;
    } else if (!ay) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        delta = dx;
        y = delta * vy / vx;
        break;
    case 1:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        delta = dy;
        x = delta * vx / -vy;
        point = x;
        break;
    case 2:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        y = 0;
        break;
    case 3:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        point = 0;
        break;
    }
    if (!(axis & 1)) {
        ay = X01_PROJ_Y(obj) - (other->y.h.i - y) + 4;
        if ((u16)ay > 8) {
            return 0;
        }
        distance = ax - distance;
        if ((u16)distance > 28) {
            return 0;
        }
        switch (mode) {
        case 0:
            if (dx < 0) {
                if (obj->unk2E & 1) {
                    return 0;
                }
            } else if (!(obj->unk2E & 1)) {
                return 0;
            }
            break;
        case 1:
        case 2:
            if (vx < 0) {
                if (obj->unk2E & 1) {
                    return 0;
                }
            } else if (!(obj->unk2E & 1)) {
                return 0;
            }
            break;
        }
        obj->unk9E = 9;
        if (!mode && dx <= 0) {
            obj->unkB8 = -vx;
        } else {
            obj->unkB8 = vx;
        }
        obj->unkBA = -y + 16;
        obj->unk7E = 0;
        other->unk7C = dx;
        other->unk69 = 1;
        other->unk7A = mode;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        return 1;
    }
    ax = (obj->unk2E & 1) ? 8 : -8;
    if (obj->unk40->h.i + ax > other->unk40->h.i + point) {
        if (obj->unk9E == 8) {
            ax = X01_PROJ_X(obj) - (other->unk40->h.i + point) + 19;
            if ((u16)ax >= 36) {
                return 0;
            }
            distance = ay - distance;
            if ((u16)distance < 8) {
                return 0;
            }
        } else {
            ax = X01_PROJ_X(obj) - (other->unk40->h.i + point) + 11;
            if ((u16)ax >= 20) {
                return 0;
            }
            distance = ay - distance;
            if ((u16)distance < 16) {
                return 0;
            }
        }
        offset = point + 8;
    } else {
        if (obj->unk9E == 8) {
            ax = X01_PROJ_X(obj) - (other->unk40->h.i + point) + 16;
            if ((u16)ax >= 36) {
                return 0;
            }
        } else {
            ax = X01_PROJ_X(obj) - (other->unk40->h.i + point) + 8;
            if ((u16)ax >= 20) {
                return 0;
            }
        }
        distance = ay - distance;
        if ((u16)distance < 8) {
            return 0;
        }
        offset = point - 8;
    }
    /* Keep the vertical offset store ahead of the horizontal one. */
    do {
        obj->unkBA = dy;
    } while (0);
    obj->unkB8 = offset;
    other->unk69 = 1;
    if (dx > 0) {
        dx += 10;
    } else if (dx < 0) {
        dx -= 10;
    }
    other->unk7C = dx;
    other->unk7A = mode;
    obj->unk7E = 0;
    obj->unk9E = 8;
    D_1F80019E = 0;
    D_1F8003C0 = other;
    return 1;
}

/* Return the pair check result, retrying at a right angle for nonzero subtypes. */
s32 func_801269B4(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        return func_801263AC(first, second, 0, second->unk8C);
    }
    if (func_801263AC(first, second, subtype, second->unk8C)) {
        return 1;
    }
    return func_801263AC(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
}

/* Snap the object to a sloped surface and carry over its angle. */
s32 func_80126A38(Obj *obj, Obj *other) {
    s16 x, left, y, extent;
    s16 bottom, dx, dy, width, rise;
    s16 base, top;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return 0;
    }
    x = obj->unk40->h.i;
    left = other->unk40->h.i;
    extent = other->unk6C;
    if ((u16)(extent + (x - left)) > other->unk6E) {
        return 0;
    }
    top = obj->y.h.i;
    y = other->y.h.i;
    dy = top - y;
    bottom = obj->unk72 - obj->unk70;
    dy += bottom + other->unk70;
    if ((u16)dy > obj->unk72 + other->unk72 + 64) {
        return 0;
    }
    width = other->unk30 - left;
    rise = other->unk34 - y;
    dx = x - (left - extent);
    if (dx <= 0) {
        width = 0;
    } else {
        width = (dx * rise) / width;
    }
    base = other->y.h.i;
    if (base + width > obj->y.h.i + bottom) {
        return 0;
    }
    obj->y.h.i = base + width - bottom;
    obj->y.h.frac = 0;
    obj->unk69 = 1;
    obj->unk38 = other->unk8C;
    return 1;
}

extern s32 func_80055ED4(Obj *obj, Obj *other);

/* Clear the scratch counter on a successful object-pair check. */
void func_80126BC4(Obj *obj, Obj *other) {
    if ((s16)func_80055ED4(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Align an object with a rotating segment and set its contact angle. */
s32 func_80126BF8(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Widen the offsets into v1 for the projection multiplies. */
    s16 dx, dy;
    register s32 delta __asm__("$3");
    s16 rx, ry;
    /* Keep the cosine projection in s3 across the sine call. */
    register u32 vx __asm__("$19");
    u32 vy;
    /* Sign-extend the projection in v0 so the saved width stays intact. */
    register s32 width __asm__("$2");
    s16 ax, ay, distance, x, y;
    s16 axis;
    s32 pad, rotation;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return 0;
    }
    rx = obj->unk40->h.i - other->unk40->h.i;
    ay = other->unk6C;
    ax = ay + rx;
    dx = rx;
    if ((u16)ax > other->unk6E) {
        return 0;
    }
    ry = obj->y.h.i - other->y.h.i;
    ay += ry;
    dy = ry;
    if ((u16)ay > other->unk6E) {
        return 0;
    }

    /* Only modes zero through two supply the segment vector. */
    switch (mode) {
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 1;
        }
        /* fall through */
    case 0:
        vx = (u32)(rcos(angle) * other->unk6C) >> 12;
        vy = (u32)(rsin(angle) * other->unk6C) >> 12;
        break;
    }

    ax = vx;
    ay = vy;
    if ((s16)vx < 0) {
        ax = -vx;
    }
    if ((s16)vy < 0) {
        ay = -vy;
    }
    axis = ax < ay;
    if (!ax) {
        axis = 3;
    } else if (!ay) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        delta = dx;
        width = (s16)vx;
        y = delta * (s16)vy / width;
        break;
    case 1:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        delta = dy;
        width = (s16)vx;
        x = delta * width / -(s16)vy;
        break;
    case 2:
        y = 0;
        break;
    case 3:
        x = 0;
        break;
    }
    if (!(axis & 1)) {
        pad = 4;
        if (obj->y.h.i < other->y.h.i - y) {
            if (other->y.h.i - (y + pad) > obj->y.h.i + obj->unk72 - obj->unk70) {
                return 3;
            }
            obj->y.h.i = other->y.h.i - (y + pad) - (obj->unk72 - obj->unk70);
            obj->unk69 = 1;
            if (obj->unk1C == 2 && !obj->unk9C && (obj->unk2 || obj->unk5 != 2)) {
                if ((angle > 1024 && angle < 2048) || angle > 3072) {
                    rotation = (angle & 1023) + 3072;
                } else {
                    rotation = angle & 1023;
                }
                obj->unk8C = (u32)rotation >> 4;
            }
        } else {
            if (other->y.h.i - (y - pad) < obj->y.h.i - obj->unk70) {
                return 3;
            }
            obj->y.h.i = other->y.h.i - (y - pad) + obj->unk70;
            if (obj->unk1C == 2) {
                obj->unk69 = 4;
                if (obj->unk9C == 1) {
                    if (obj->unk82 < 0) {
                        obj->unk82 = 0;
                    }
                } else if (!obj->unk9C && (obj->unk2 || obj->unk5 != 2)) {
                    if ((angle > 1024 && angle < 2048) || angle > 3072) {
                        rotation = (angle & 1023) + 3072;
                    } else {
                        rotation = angle & 1023;
                    }
                    obj->unk8C = (((u32)rotation >> 4) + 128) & 255;
                }
            }
        }
    } else {
        pad = 12;
        if (obj->unk1C == 2 && obj->unk2) {
            /* Keep the x pointer in a2 for both side tests. */
            register Fix32 *position __asm__("$6") = obj->unk40;
            if (other->unk40->h.i + x < position->h.i) {
                if (other->unk40->h.i + (x + pad) < position->h.i) {
                    return 3;
                }
                position->h.i = other->unk40->h.i + (x + pad);
                obj->unk9D = 3;
                if (angle < 2048) {
                    obj->unk8C = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->unk8C = angle >> 4;
                }
            } else {
                if (other->unk40->h.i + (x - pad) > position->h.i) {
                    return 3;
                }
                position->h.i = other->unk40->h.i + (x - pad);
                obj->unk9D = 2;
                if (angle >= 2048) {
                    obj->unk8C = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->unk8C = angle >> 4;
                }
            }
            return 3;
        }
        pad = 12;
        if (other->unk40->h.i + x < obj->unk40->h.i) {
            if (other->unk40->h.i + (x + pad) < obj->unk40->h.i - obj->unk6C) {
                return 3;
            }
            obj->unk40->h.i = other->unk40->h.i + (x + pad) + obj->unk6C;
            obj->unk9D = 3;
            if (obj->unk1C == 2 && !obj->unk9C && (obj->unk2 || obj->unk5 != 2 || obj->unk6 == 2)) {
                if (angle < 2048) {
                    obj->unk8C = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->unk8C = angle >> 4;
                }
            }
        } else {
            if (other->unk40->h.i + (x - pad) > obj->unk40->h.i + (obj->unk6E - obj->unk6C)) {
                return 3;
            }
            obj->unk40->h.i = other->unk40->h.i + (x - pad) - (obj->unk6E - obj->unk6C);
            obj->unk9D = 2;
            if (obj->unk1C == 2 && !obj->unk9C && (obj->unk2 || obj->unk5 != 2 || obj->unk6 == 2)) {
                if (angle >= 2048) {
                    obj->unk8C = ((angle + 2048) & 4095) >> 4;
                } else {
                    obj->unk8C = angle >> 4;
                }
            }
        }
    }
    /* The caller ignores the result after contact. */
}

/* Use the original angle and add a perpendicular check for nonzero subtypes. */
void func_80127314(Obj *first, Obj *second) {
    u8 subtype = second->unk3;

    if (!subtype) {
        func_80126BF8(first, second, 0, second->unk8C);
    } else {
        func_80126BF8(first, second, subtype, second->unk8C);
        func_80126BF8(first, second, 2, ((u32)second->unk8C + 0x400) & 0xFFF);
    }
}

/* Advance both objects and play a sound on the eligible overlap. */
void func_8012738C(Obj *obj, Obj *other) {
    if (obj->unk2 == 0 && obj->unkC == 1 && (s16)func_80056284(obj, other)) {
        obj->unk0 = 2;
        obj->unk4 = 2;
        obj->unk5 = 2;
        obj->unk6 = 0;
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        func_8001FFE8(7);
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void func_80127414(Obj *obj, Obj *other) {
    if ((s16)func_80126A38(obj, other)) {
        D_1F80019E = 0;
    }
}

extern u8 D_8013BB18[], D_8013BB28[];

/* Turn toward the saved position outside its bounds, or choose a nearby action. */
void func_80127448(Obj *obj) {
    s16 *data = (s16 *)&obj->unkB4;
    s32 outside;

    if ((u16)(obj->y.h.i - data[1] + 200) > 400) {
        outside = 2;
    } else {
        outside = (u16)(obj->unk40->h.i - data[0] + 240) > 480;
    }
    if (outside) {
        obj->unk22 = 1;
        obj->unk2E = obj->unk40->h.i > data[0];
        obj->unk5 = 1;
        if (outside == 2) {
            if (obj->y.h.i > data[1] || data[4] == 1) {
                obj->unk5 = 3;
            } else {
                obj->unk22 = 2;
            }
        }
    } else {
        /* Keep the axis in v1 and finish the state writes before loading camera X. */
        register Fix32 *axis asm("v1");

        do {
            axis = obj->unk40;
            obj->unk22 = 0;
            obj->unk5 = 0;
        } while (0);
        if ((u16)(D_1F80016A - axis->h.i + 240) <= 480 &&
            (u16)(D_1F80016E - obj->y.h.i + 160) <= 320) {
            if (obj->unkA7) {
                obj->unk5 = D_8013BB18[func_80022570() & 15];
            } else {
                obj->unk5 = D_8013BB28[func_80022570() & 15];
            }
            if (!obj->unk5) {
                obj->unk5++;
            }
            obj->unk2E = D_1F80016A < obj->unk40->h.i;
        }
    }
}

extern u8 D_8013BAF0[], D_8013BB00[];
extern void *D_8013F028, *D_8013F030;

/* Track the ground until the timer expires, then turn and choose the next action. */
void func_80127608(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        obj->unkB0 = 0;
        if (!D_8013BAF0[func_80022570() & 15]) {
            obj->unk20 = 192;
        } else {
            obj->unk20 = 384;
        }
        /* Keep the pointer store ahead of the state increment. */
        *(void **)((u8 *)obj + 0x28) = D_80077208;
        *(s16 *)&obj->unkAC = 16;
        obj->unk6++;
        obj->unk24 = D_8013F028;
        func_800229FC(obj);
        /* fall through */
    case 1:
        if (obj->unk1) {
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk8C != 64 && obj->unk8C != 192) {
            func_800226B0(obj);
            if (obj->unk69 == 1) {
                *(s16 *)obj->padAE = -1;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                obj->unkBA = 1;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i + 16))) {
                obj->unk69 = 0;
                obj->unkB2 = D_1F80027E;
                *(s16 *)obj->padAE = D_1F800284;
                obj->unk8C = (-(D_1F80027E << 2)) & 255;
                obj->unkBA = 0;
            }
        }
        if (--obj->unk20 == -1) {
            obj->unk20 = 128;
            obj->unk6++;
            if (obj->unk22) {
                s32 x = obj->unk40->h.i;
                obj->unk2E = (s16)obj->unkB4 < x;
            } else {
                s32 camera = D_1F80016A;
                obj->unk2E = camera < obj->unk40->h.i;
            }
            *(s16 *)&obj->unkAC = 18;
            obj->unk24 = D_8013F030;
            func_800229FC(obj);
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            s32 action;

            obj->unk6 = 0;
            switch (obj->unk98) {
            case 0:
            case 1:
                /* Keep the table result and the selected action in the same register. */
                action = D_8013BAF0[func_80022570() & 15];
                if (action) {
                    action = 3;
                } else {
                    action = 1;
                }
                goto setAction;
            case 2:
                if (D_8013BB00[func_80022570() & 15]) {
                    obj->unk5 = 1;
                    break;
                }
                goto action3;
            case 3:
                if (D_8013BAF0[func_80022570() & 15]) {
                    action = 1;
                } else {
                action3:
                    action = 3;
                }
            setAction:
                obj->unk5 = action;
                break;
            }
        }
        break;
    }
}

extern u8 D_8013BB10[];
extern void *D_8013EFEC;

/* Follow the ground until a wall, gap or timeout changes the movement mode. */
void func_8012791C(Obj *obj) {
    s32 atWall;
    s32 landed;
    s16 *data = (s16 *)&obj->unkB4;
    u16 angle;
    s16 speed;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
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
        *(s16 *)&obj->unkAC = 1;
        obj->unk24 = D_8013EFEC;
        func_800229FC(obj);
        obj->unk6++;
        data[4] = 0;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk20 = 128;
            obj->unk6++;
            break;
        }
        func_80022A50(obj);
        if (obj->unk1 && !((D_1F8001F8 + D_1F800198) & 15)) {
            func_8001FFE8(94);
        }
        if (data[3]) {
            angle = obj->unk8C;
            speed = *(s16 *)obj->unk28;
            if (obj->unk2E) {
                angle += 128;
            }
            angle &= 255;
            obj->unk40->w += (D_8007DB88[angle] * speed) >> 4;
            obj->y.w += (D_8007D788[angle] * speed) >> 4;
            obj->y.h.i += 2;
            {
                /* Use a local base for the wall flag writes. */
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
            if (atWall && !data[3]) {
                data[4] = 0;
                obj->unk5 = 2;
                obj->unk6 = 0;
                obj->unkB0 = 0;
                break;
            }
        } else {
            obj->unk9C = 1;
            func_80022644(obj);
            {
                /* Use a local base for the wall flag writes. */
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
                data[4] = 0;
                obj->unk5 = 2;
                obj->unk6 = 0;
                obj->unkB0 = 0;
                break;
            }
        }
        if (obj->unk69 == 1) {
            *(s16 *)obj->padAE = -1;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            obj->unkBA = 1;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk69 = 0;
            obj->unkB2 = D_1F80027E;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkBA = 0;
            obj->unk8C = (-D_1F80027E * 4) & 255;
            landed = 1;
        } else {
            landed = 0;
        }
        if (!landed) {
            data[4] = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 1;
        }
        break;
    case 2:
        func_80127448(obj);
        obj->unk6 = 0;
        obj->unkA7 = 0;
        break;
    }
}
