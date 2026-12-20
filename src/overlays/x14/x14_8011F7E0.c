#include "agentM5_x14.h"

extern u8 D_8009BCA6;

/* Spawn type 0x4F and reset the animation state when the timer expires. */
void func_8011F7E0(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk0 = 2;
        D_8009C618 = 0;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        func_8011CBD0(obj, 20);
        obj->unk7++;
        func_8011EB94();
        break;
    case 1:
        if (func_80022A50(obj)) {
            func_8011CBD0(obj, 21);
            obj->unk7++;
        }
        break;
    case 2:
        if (func_80022A50(obj)) {
            func_80116778(obj);
            D_8009BCC0 = 0;
            func_8011CC8C(obj);
            func_80115FEC(obj);
            obj->unk7++;
            func_8011EBCC();
        }
        break;
    case 3:
        if (func_80022A50(obj)) {
            X14Timing *timing = (X14Timing *)obj->unk94;
            s32 index = *(s16 *)obj->padAE;

            obj->unk7++;
            timing += index;
            obj->unk20 = timing->delay;
            func_8011CBD0(obj, 18);
        }
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            work->unkE = 1;
        }
        break;
    }
}

/* Spawn type 0x43 at the parent's integer coordinates. */
s32 func_8011F97C(Obj *obj) {
    Obj *child = func_80018354();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->unk0 = 1;
        child->unk2 = 0x43;
        child->unk3 = obj->unk2E & 1;
        child->unkB4 = obj->unk2E & 1;
        child->x.h.i = obj->x.h.i;
        child->y.h.i = obj->y.h.i;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

s16 func_80044620(u8 *, s16, s16);
extern void *D_80129344[];

/* Check the camera bounds, optionally allowing entry from above. */
static inline s16 x14OutsideCamera(Obj *obj, s32 checkTop) {
    if (obj->unk40->h.i < D_800A38E4 - 160) {
        return 1;
    }
    if (obj->unk40->h.i > D_800A38E6 + 160) {
        return 1;
    }
    if (!checkTop) {
        return obj->y.h.i > D_800A38EA + 120;
    }
    if (obj->y.h.i > D_800A38EA + 120) {
        return 1;
    }
    return obj->y.h.i < D_800A38E8 - 120;
}

/* Limit the horizontal adjustment to three units per update. */
static inline s16 x14AdjustX(s16 target, s16 x) {
    s16 dx;

    if (target != x) {
        if (target > x) {
            dx = target - x;
            if (dx > 3) {
                return 3;
            }
            return dx;
        }
        dx = target - x;
        if (dx < -3) {
            return -3;
        }
        return dx;
    }
    return 0;
}

/* Check player overlap with an extra 64 units of vertical range. */
static inline s16 x14OverlapsPlayer(Obj *obj, Obj *player) {
    if ((u16)((player->unk40->h.i - obj->unk40->h.i) + (obj->unk6C + player->unk6C)) >
            obj->unk6E + player->unk6E) {
        return 0;
    }
    return (u16)((player->y.h.i - obj->y.h.i) + (obj->unk70 + player->unk70)) <=
           player->unk72 + obj->unk72 + 64;
}

/* Carry and rotate the player, then release on contact or separation. */
void func_8011FA04(Obj *obj) {
    Obj *player = &D_800A5398;
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk6C = 24;
        obj->unk6E = 48;
        obj->unk70 = 64;
        obj->unk72 = 112;
        obj->unkF = -16;
        obj->unk7C = 128;
        obj->unkA = 10;
        obj->unk1E = 1;
        obj->unkD = 128;
        obj->unk6A = 0;
        obj->unkA5 = 0;
        obj->unkA6 = 0;
        obj->unkA7 = 0;
        obj->unk2E = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk3C = D_1F8002DC[0];
        obj->unk24 = D_80129344[obj->unk3];
        func_800229FC(obj);
        obj->unk20 = 20;
        if (obj->unkB4) {
            obj->unk80 = -512;
        } else {
            obj->unk80 = 512;
        }
        obj->unk82 = 0;
        obj->unk22 = 0;
        break;
    case 1:
        if (D_8009BCAA == 1) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        func_80022A50(obj);
        if (obj->unk5 != 0) {
            break;
        }
        if (!obj->unk20) {
            u8 value;

            /* Keep the signed byte clamp and the separate write to each channel. */
            obj->unkA5 += 2;
            if (obj->unkA5 >= 192) {
                *(s8 *)&obj->unkA5 = (s8)192;
            }
            value = obj->unkA5;
            obj->unkA5 = value;
            obj->unkA6 = value;
            obj->unk82 += 8;
            if (obj->unk82 > 256) {
                obj->unk82 = 256;
            }
            if (obj->unk80 < 0) {
                obj->unk80 += 8;
                if (obj->unk80 >= -256) {
                    obj->unk80 = -256;
                }
            } else {
                obj->unk80 -= 8;
                if (obj->unk80 <= 256) {
                    obj->unk80 = 256;
                }
            }
        } else {
            obj->unk20--;
        }
        obj->unk40->w += obj->unk80 << 8;
        obj->y.w -= obj->unk82 << 8;
        if (func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
            obj->unk0 = 2;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
        } else if (x14OutsideCamera(obj, 1)) {
            obj->unk0 = 2;
            obj->unk4 = 3;
        }
        if (obj->unk6A) {
            s16 dx;

            player->unk40->w += obj->unk80 << 8;
            player->y.w -= obj->unk82 << 8;
            player->unk0 = 6;
            if (obj->unk3) {
                player->unk8C += 20;
            } else {
                player->unk8C -= 20;
            }
            player->unk8C = *(u8 *)&player->unk8C;
            dx = x14AdjustX(obj->unk40->h.i, player->unk40->h.i);
            player->unk40->h.i += dx;
            player->y.h.i += 6;
            if (func_80044620((u8 *)player, player->unk40->h.i, player->y.h.i)) {
                player->y.h.i -= 6;
                obj->unk4 = 2;
            }
            if (!x14OverlapsPlayer(obj, player) || obj->unk4 != 1) {
                player->unk0 = 1;
                player->unk4 = 1;
                player->unk5 = 62;
                player->unk6 = 0;
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk6A = 0;
            }
        }
        break;
    case 2:
        if (D_8009BCAA == 1) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        func_80022A50(obj);
        obj->unk7C -= 4;
        if (obj->unk7C < 0) {
            obj->unk7C = 0;
            obj->unk4++;
        } else {
            func_800230BC(obj, 80);
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s16 D_801258F4[];

/* Spawn three objects with the selected facing, offsets and initial speeds. */
inline void func_8011FF98(Obj *parent, s32 flags) {
    s32 offset, facing, i;

    if ((flags & 3) == 2) {
        offset = -36;
        facing = 1;
    } else {
        offset = 36;
        facing = 0;
    }
    for (i = 0; i < 3; i++) {
        Obj *obj = func_80018354();

        if (obj) {
            obj->unk0 = 2;
            obj->unk2 = 0x46;
            obj->unk3 = i + 1;
            obj->unk2E = facing;
            obj->unk80 = D_801258F4[i * 2];
            if ((flags & 3) == 1) {
                obj->unk80 = -obj->unk80;
            }
            obj->unk82 = D_801258F4[i * 2 + 1];
            if (!(flags & 4)) {
                obj->x.h.i = parent->x.h.i + offset;
                obj->unkC = 0;
            } else {
                obj->unk82 -= 512;
                obj->unkC = 1;
                obj->x.h.i = parent->x.h.i;
            }
            obj->y.h.i = parent->y.h.i;
            obj->z.h.i = parent->z.h.i;
        }
    }
}

/* Bounce off a wall, scatter fragments and report ground contact. */
s32 func_801200E4(Obj *obj) {
    s32 side;
    s32 dx;
    s16 collision;

    if (obj->unk38 < 192) {
        side = 2;
        dx = -36;
    } else {
        side = 1;
        dx = 36;
    }
    if (obj->unk38 != 192) {
        collision = func_80044694(obj, obj->unk40->h.i + dx, obj->y.h.i);
        if (collision && side == collision && !*(s16 *)&D_1F800284) {
            obj->unk38 = (128 - obj->unk38) & 255;
            func_800224FC(1, obj->x.h.i + dx, obj->y.h.i, obj->z.h.i);
            func_8011FF98(obj, side);
            func_800322A4(0, (s16)(obj->x.h.i + dx), obj->y.h.i, obj->z.h.i);
            obj->unk82 -= obj->unk82 >> 2;
        }
    }
    if (func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 36)) && !*(s16 *)&D_1F800284) {
        func_8011FF98(obj, 5);
        func_8011FF98(obj, 6);
        func_800322A4(2, obj->x.h.i, (s16)(obj->y.h.i + 36), obj->z.h.i);
        return 1;
    }
    return 0;
}

/* Spawn type 0x46 at a camera offset using the parent's integer Z. */
s32 func_801204B4(Obj *obj) {
    Obj *child = func_80018354();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->unk0 = 1;
        child->unk2 = 0x46;
        child->unk3 = 0;
        child->unkC = 0;
        child->x.h.i = D_1F800176 + 160;
        child->y.h.i = D_1F80017A[0] - 240;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

extern s16 D_801258D4[];
extern s16 D_801258E4[];

/* Start above the camera, accelerate and spin until ground contact. */
void func_80120534(Obj *obj) {
    s16 dx;
    s16 dy;

    switch (obj->unk5) {
    case 0:
        obj->unk40->h.i = D_1F800176 + D_801258D4[func_80022570() & 7];
        obj->y.h.i = D_1F80017A[0] - 240;
        obj->unk38 = D_801258E4[func_80022570() & 7];
        obj->unk80 = 0;
        obj->unk5++;
        if (D_8009BCCA == 7) {
            func_8001FFE8(240);
        } else {
            func_8001FFE8(207);
        }
        break;
    case 1:
        dx = (obj->unk80 * D_8007DB88[obj->unk38]) >> 12;
        dy = (obj->unk80 * D_8007D788[obj->unk38]) >> 12;
        obj->unk40->w += dx << 8;
        obj->y.w += dy << 8;
        obj->unk80 += 32;
        if (obj->unk80 > 0x480) {
            obj->unk80 = 0x480;
        }
        if (((obj->unk38 - 64) & 255) > 128) {
            obj->unk8C = (obj->unk8C + 64) & 0xFFF;
        } else {
            obj->unk8C = (obj->unk8C - 64) & 0xFFF;
        }
        if (func_801200E4(obj)) {
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    }
}

extern u8 D_80125900[];

/* Move and spin a type 0x46 fragment, then blink near the end of its timer. */
void func_80120738(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unk20 = (func_80022570() & 0x30) + 90;
        obj->unk5++;
        obj->unk7E = D_80125900[obj->unk3];
        if (obj->unkC) {
            if (obj->unk80 < 0) {
                obj->unk80 -= 128;
            } else {
                obj->unk80 += 128;
            }
        }
        break;
    case 1:
        obj->unk1 = 1;
        obj->unk40->w += obj->unk80 * 256;
        obj->unk82 += obj->unk7E;
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk2E) {
            obj->unk8C = (obj->unk8C + 128) & 0xFFF;
        } else {
            obj->unk8C = (obj->unk8C - 128) & 0xFFF;
        }
        if (obj->unk20 < 40) {
            if ((D_1F8001F8 + D_1F800198) & 1) {
                obj->unk1 = 1;
            } else {
                obj->unk1 = 0;
            }
        }
        if (--obj->unk20 == -1) {
            obj->unk4++;
        }
        break;
    }
    if (obj->unk1) {
        func_80022E44(obj);
    }
}

/* Select the model and bounds for the falling object or its fragments. */
void func_801208F4(Obj *obj) {
    /* Keep both model file loads and the offset table increment separate. */
    u8 *volatile *base;
    s32 *offsets;

    switch (obj->unk4) {
    case 0:
        if (!obj->unk3) {
            base = &D_1F800334;
            offsets = (s32 *)*base;
            offsets++;
            if (D_8009BCCA == 7) {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[2];
            } else {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[1];
            }
            obj->unkA4 = 1;
            obj->unk6C = 28;
            obj->unk6E = 56;
            obj->unk70 = 28;
            obj->unk72 = 56;
        } else {
            base = &D_1F800334;
            offsets = (s32 *)*base;
            offsets++;
            if (D_8009BCCA == 7) {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[1];
            } else {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[0];
            }
            obj->unkA4 = 1;
            obj->unk6C = 6;
            obj->unk6E = 12;
            obj->unk70 = 6;
            obj->unk72 = 12;
        }
        obj->unkA = 17;
        obj->unkF = 0;
        obj->unkC = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk4++;
        break;
    case 1:
        if (D_8009BCAA == 1) {
            func_80022E44(obj);
        } else if (!obj->unk3) {
            func_80022E44(obj);
            func_80120534(obj);
        } else {
            func_80120738(obj);
        }
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn type 0x47 beside the parent and set its direction. */
s32 func_80120AB0(Obj *obj, u8 index) {
    Obj *child = func_80018354();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 angle asm("v0") = (s32)child;
    s16 x, dx, dy;

    if (child) {
        child->unk0 = 1;
        child->unk2 = 0x47;
        child->unk3 = index;
        child->unkC = 0;
        if (obj->unk2E & 1) {
            child->x.w = (u32)(obj->x.h.i - 32) << 16;
        } else {
            child->x.w = (u32)(obj->x.h.i + 32) << 16;
        }
        child->y.w = (u32)(obj->y.h.i - 4) << 16;
        x = child->x.h.i;
        /* Keep the Z store ahead of the direction inputs. */
        *(volatile s32 *)&child->z.w = (u32)obj->z.h.i << 16;
        dx = D_1F80016A - x;
        dy = D_1F80016E - child->y.h.i;
        angle = func_80023168(dx, dy) & 255;
        child->unk38 = angle;
    }
    return angle;
}

/* Spawn six type 0x47 objects with the parent's appearance and position. */
inline void func_80120BA0(Obj *parent, u8 subtype) {
    s32 i;

    for (i = 0; i < 6; i++) {
        Obj *child = func_80018354();

        if (child) {
            child->unk0 = 2;
            child->unk2 = 0x47;
            child->unk3 = subtype;
            child->unkC = i + 1;
            child->unk4 = 2;
            child->unkA = parent->unkA;
            child->unk1E = parent->unk1E;
            child->unkD = parent->unkD;
            child->unk3C = parent->unk3C;
            child->unkF = parent->unkF;
            child->x.w = parent->x.h.i << 16;
            child->y.w = parent->y.h.i << 16;
            child->z.w = parent->z.h.i << 16;
        }
    }
}

/* Place a type 0x43 child at the chosen offset with Z reduced by 90. */
static inline void x14SpawnChild(Obj *parent, s32 x, s32 y) {
    Obj *child = func_80018474();

    if (child) {
        child->unk0 = 1;
        child->unk2 = 0x43;
        child->unk3 = 0;
        child->unk30 = x * 65536;
        child->unk34 = y * 65536;
        child->unk38 = -90 * 65536;
        child->unk40->w = parent->unk40->w + child->unk30;
        child->y.w = parent->y.w + child->unk34;
        child->unk44->w = parent->unk44->w + child->unk38;
        child->unk90 = parent;
    }
}

/* Spawn one of two pairs of children at fixed offsets. */
void func_80120C90(Obj *parent, s32 variant) {
    switch ((s16)variant) {
    case 0:
        x14SpawnChild(parent, -53, -25);
        x14SpawnChild(parent, -3, 68);
        break;
    case 1:
        x14SpawnChild(parent, 19, -43);
        x14SpawnChild(parent, -18, 42);
        break;
    }
}

/* Check the requested side, falling back to the ground probe. */
static inline s16 x14HitSide(Obj *obj, s16 side) {
    s16 collision = func_80044694(obj, obj->unk40->h.i, obj->y.h.i);

    if (collision) {
        if (side != collision) {
            return 0;
        }
        return 1;
    }
    if (func_80045310(obj, obj->unk40->h.i, obj->y.h.i)) {
        return 1;
    }
    return 0;
}

/* Move along a fixed angle until contact or leaving the camera bounds. */
void func_80120E90(Obj *obj) {
    s16 dx;
    s16 dy;
    s16 side;

    switch (obj->unk5) {
    case 0:
        obj->unk80 = 0x500;
        obj->unk5++;
        break;
    case 1:
        dx = (obj->unk80 * D_8007DB88[obj->unk38]) >> 12;
        dy = (obj->unk80 * D_8007D988[obj->unk38]) >> 12;
        obj->unk40->w += dx << 8;
        obj->y.w += dy << 8;
        side = 2;
        if (((obj->unk38 - 64) & 255) > 128) {
            side = 1;
        }
        if (x14HitSide(obj, side)) {
            obj->unk0 = 2;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
        } else if (x14OutsideCamera(obj, 0)) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_80129374[][3];
extern s16 D_80125908[];

/* Split into six children, then move and blink each one until its timer expires. */
void func_8012104C(Obj *obj) {
    u8 state = obj->unk5;
    s16 dx;
    s16 dy;

    switch (state) {
    case 0:
        if (!obj->unkC) {
            func_80120BA0(obj, obj->unk3);
            obj->unk4 = 3;
            obj->unk0 = 2;
        } else {
            obj->unk5 = state + 1;
            *(s16 *)&obj->unkAC = obj->unk3 * 3 + 1;
            obj->unk24 = ((void **)D_80129374)[*(s16 *)&obj->unkAC];
            func_800229FC(obj);
            obj->unk38 = D_80125908[obj->unkC];
            obj->unk20 = 18;
            obj->unk80 = 512;
        }
        func_80022E44(obj);
        break;
    case 1:
        if (D_8009BCAA == 1) {
            func_80022E44(obj);
            break;
        }
        func_80022A50(obj);
        dx = (obj->unk80 * D_8007DB88[obj->unk38]) >> 12;
        dy = (obj->unk80 * D_8007D788[obj->unk38]) >> 12;
        obj->unk40->w += dx << 8;
        obj->y.w += dy << 8;
        if ((D_1F8001F8 + D_1F800198) & 1) {
            func_80022E44(obj);
        }
        if (--obj->unk20 == -1) {
            obj->unk4++;
            obj->unk5 = 0;
        }
        break;
    }
}
