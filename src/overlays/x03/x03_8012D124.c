#include "common.h"
#include "agentS_obj.h"

extern void *D_80139A4C[];

/* The animation index spans the two bytes at unkAC and unkAD. */
#define ANIMATION(obj) (*(s16 *)((u8 *)(obj) + 0xAC))

extern u8 D_801351B0[];
extern u16 D_801351B8[];

#ifdef VERSION_JP
#define JP_PROBE_AHEAD(obj, hit) \
    do { \
        u8 _flags = (obj)->unk9D; \
        if ((_flags & 2) && (obj)->unk2E == (_flags & 1)) { \
            (hit) = 1; \
        } else { \
            s16 _facing = (obj)->unk2E; \
            s32 _step = (_facing & 1) ? -16 : 16; \
            (hit) = func_80043AB0((u8 *)(obj), (obj)->unk40->h.i + _step, (obj)->y.h.i, _facing) != 0; \
        } \
    } while (0)
#else
s32 func_8012C9BC(Obj *obj);
#endif

/* Patrol between limits, turn on contact and alternate between attack choices. */
void func_8012D124(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk7C = obj->unk2E << 2;
        obj->unk6++;
        obj->unk20 = D_801351B8[func_80022570() & 7];
        ANIMATION(obj) = 1;
        obj->unk24 = D_80139A4C[1];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk2E) {
            obj->x.h.i--;
        } else {
            obj->x.h.i++;
        }
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            ANIMATION(obj) = 4;
            obj->unk6++;
            obj->unk24 = D_80139A4C[4];
            func_800229FC(obj);
        } else {
            s32 outside;
#ifdef VERSION_JP
            {
                s32 hit;
                JP_PROBE_AHEAD(obj, hit);
                if (hit) {
                    goto turnAfterPause;
                }
            }
#else
            if (func_8012C9BC(obj)) {
                goto turnAfterPause;
            }
#endif
            if (obj->unk2E & 1) {
                if (obj->x.h.i < (s16)obj->unkB6) {
                    outside = 1;
                    goto checkPauseBounds;
                }
#ifndef VERSION_JP
            } else if (obj->y.h.i < -1130) {
                if (obj->x.h.i > obj->unkB8 - 20) {
                    outside = 1;
                    goto checkPauseBounds;
                }
#endif
            } else if (obj->x.h.i > obj->unkB8) {
                outside = 1;
                goto checkPauseBounds;
            }
            outside = 0;
        checkPauseBounds:
            if (outside) {
            turnAfterPause:
                obj->unkA5 = obj->unk6;
                obj->unkB0 = 1;
                obj->unk6 = 4;
                obj->unk7 = 0;
            }
        }
        break;
    case 2:
        if (obj->unk2E) {
            obj->x.w -= 0x8000;
        } else {
            obj->x.w += 0x8000;
        }
        {
#ifdef VERSION_JP
            u8 _flags = obj->unk9D;
#endif
            obj->unkA7 += 2;
            obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
            {
                s32 outside;
#ifdef VERSION_JP
                {
                    s32 hit;
                    if ((_flags & 2) && obj->unk2E == (_flags & 1)) {
                        hit = 1;
                    } else {
                        s16 _facing = obj->unk2E;
                        s32 _step = (_facing & 1) ? -16 : 16;
                        hit = func_80043AB0((u8 *)obj, obj->unk40->h.i + _step, obj->y.h.i, _facing) != 0;
                    }
                    if (hit) {
                        goto turnAfterWalk;
                    }
                }
#else
                if (func_8012C9BC(obj)) {
                    goto turnAfterWalk;
                }
#endif
                if (obj->unk2E & 1) {
                    if (obj->x.h.i < (s16)obj->unkB6) {
                        outside = 1;
                        goto checkWalkBounds;
                    }
#ifndef VERSION_JP
                } else if (obj->y.h.i < -1130) {
                    if (obj->x.h.i > obj->unkB8 - 20) {
                        outside = 1;
                        goto checkWalkBounds;
                    }
#endif
                } else if (obj->x.h.i > obj->unkB8) {
                    outside = 1;
                    goto checkWalkBounds;
                }
                outside = 0;
            checkWalkBounds:
                if (outside) {
                turnAfterWalk:
                    obj->unkA5 = obj->unk6;
                    obj->unkB0 = 4;
                    obj->unk6 = 4;
                    obj->unk7 = 0;
                    break;
                }
            }
        }
        if (obj->unk20) {
            obj->unk20--;
        }
        if (func_80022A50(obj) && !obj->unk20) {
            obj->unk20 = 60;
            obj->unk6++;
            obj->unkA6 = (obj->unkA6 + 1) & 1;
        }
        break;
    case 3:
        if (obj->unk2E) {
            obj->x.w -= 0x8000;
        } else {
            obj->x.w += 0x8000;
        }
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        if (func_80022A50(obj)) {
            if (*(s8 *)&obj->unkA6) {
                if ((func_80022570() & 3) == 1) {
                    obj->unk5++;
                    obj->unk6 = 0;
                    break;
                }
            } else if (D_801351B0[func_80022570() & 7] == 1) {
                obj->unk5 = 3;
                obj->unk6 = 0;
                obj->unk80 = 128;
                break;
            }
            if (!obj->unk20) {
                obj->unk6 = 0;
                break;
            }
        }
        {
            s32 outside;
#ifdef VERSION_JP
            {
                s32 hit;
                JP_PROBE_AHEAD(obj, hit);
                if (hit) {
                    goto turnAfterArc;
                }
            }
#else
            if (func_8012C9BC(obj)) {
                goto turnAfterArc;
            }
#endif
            if (obj->unk2E & 1) {
                if (obj->x.h.i < (s16)obj->unkB6) {
                    outside = 1;
                    goto checkArcBounds;
                }
#ifndef VERSION_JP
            } else if (obj->y.h.i < -1130) {
                if (obj->x.h.i > obj->unkB8 - 20) {
                    outside = 1;
                    goto checkArcBounds;
                }
#endif
            } else if (obj->x.h.i > obj->unkB8) {
                outside = 1;
                goto checkArcBounds;
            }
            outside = 0;
        checkArcBounds:
            if (outside) {
            turnAfterArc:
                obj->unkA5 = obj->unk6;
                obj->unkB0 = 4;
                obj->unk6 = 4;
                obj->unk7 = 0;
            } else if (obj->unk20) {
                obj->unk20--;
            }
        }
        break;
    case 4:
        switch (obj->unk7) {
        case 0:
            obj->unk7++;
            ANIMATION(obj) = 6;
            obj->unk24 = D_80139A4C[6];
            func_800229FC(obj);
            break;
        case 1:
            if (func_80022A50(obj)) {
                u8 phase;
                u16 animation;

                obj->unk2E = 1 - obj->unk2E;
                phase = obj->unkA5;
                animation = obj->unkB0;
                obj->unk7C = obj->unk2E << 2;
                ANIMATION(obj) = animation;
                obj->unk6 = phase;
                obj->unk24 = D_80139A4C[(s16)animation];
                func_800229FC(obj);
            }
            break;
        }
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        break;
    }
}

s32 func_8012C868(Obj *obj);

/* Turn toward the player, then accelerate diagonally until blocked or timed out. */
void func_8012D6C8(Obj *obj) {
    s32 direction;
    s32 angle;
    s16 dx, dy;
    s16 facing;

    switch (obj->unk6) {
    case 0:
        obj->unk7C = obj->unk2E << 2;
        facing = func_800224B0(obj);
        if (obj->unk2E == facing) {
            obj->unk6 = 2;
            ANIMATION(obj) = 3;
        } else {
            ANIMATION(obj) = 6;
            obj->unk6++;
        }
        obj->unk24 = D_80139A4C[ANIMATION(obj)];
        func_800229FC(obj);
        break;
    case 1:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        if (func_80022A50(obj)) {
            ANIMATION(obj) = 3;
            obj->unk6++;
            obj->unk2E = 1 - obj->unk2E;
            obj->unk7C = obj->unk2E << 2;
            obj->unk24 = D_80139A4C[3];
            func_800229FC(obj);
        }
        break;
    case 2:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 3:
        if ((u16)(D_1F80016E - obj->y.h.i + 96) < 192) {
            direction = 0;
        } else if (D_1F80016E > obj->y.h.i) {
            direction = 6;
        } else {
            direction = 2;
        }
        if (direction) {
            obj->unk20 = 100;
            obj->unk80 = 0;
            obj->unk6++;
            if (direction & 4) {
                ANIMATION(obj) = 2;
                if (obj->unk2E) {
                    obj->unk7C = 5;
                } else {
                    obj->unk7C = 7;
                }
            } else {
                ANIMATION(obj) = 0;
                if (obj->unk2E) {
                    obj->unk7C = 3;
                } else {
                    obj->unk7C = 1;
                }
            }
            obj->unk24 = D_80139A4C[ANIMATION(obj)];
            func_800229FC(obj);
        } else {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    case 4:
        func_80022A50(obj);
        angle = (u8)(obj->unk7C * 32);
        dx = (obj->unk80 * D_8007DB88[angle]) >> 12;
        dy = (obj->unk80 * D_8007D988[angle]) >> 12;
        obj->x.w += dx * 256;
        obj->y.w += dy * 256;
        if (func_8012C868(obj)) {
            obj->unk20 = 0;
        }
        obj->unk80 += 32;
        if (obj->unk80 > 384) {
            obj->unk80 = 384;
        }
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

extern u8 D_801351C8[], D_801351D0[], D_801351E0[];

/* Rotate toward a random heading and back, spawning children at two rates. */
void func_8012DA00(Obj *obj) {
    s16 delta;

    switch (obj->unk6) {
    case 0:
        if (obj->unk2E) {
            obj->unk7E = D_801351E0[func_80022570() & 15];
        } else {
            obj->unk7E = D_801351D0[func_80022570() & 15];
        }
        obj->unk7C = obj->unk2E << 2;
        delta = ((u16)obj->unk7E - (u16)obj->unk7C) & 7;
        if (delta) {
            if ((u32)delta < 4) {
                obj->unk82 = 1;
            } else {
                obj->unk82 = -1;
            }
        } else {
            obj->unk82 = 0;
        }
        obj->unk20 = 30;
        obj->unk22 = 5;
        ANIMATION(obj) = 15;
        obj->unk6++;
        obj->unk24 = D_80139A4C[15];
        func_800229FC(obj);
        break;
    case 1:
    case 4:
        if (--obj->unk22 == -1) {
            obj->unk22 = 5;
            {
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 2;
                    child->unk2 = 0x39;
                    child->unk3 = 0;
                    child->unk8C = (obj->unk7C * 32) & 0xF0;
                    if (obj->unk2E) {
                        child->x.h.i = obj->x.h.i - 14;
                    } else {
                        child->x.h.i = obj->x.h.i + 14;
                    }
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->unk90 = obj;
                }
            }
        }
        if (--obj->unk20 == -1) {
            obj->unk20 = 30;
            if (obj->unk7C == obj->unk7E) {
                if (obj->unk6 == 4) {
                    obj->unk20 = 10;
                    obj->unk6 = 5;
                } else {
                    obj->unk22 = 2;
                    obj->unk20 = 120;
                    ANIMATION(obj) = D_801351C8[obj->unk7C];
                    obj->unk6++;
                }
            } else {
                obj->unk7C = (obj->unk7C + obj->unk82) & 7;
                ANIMATION(obj) = D_801351C8[obj->unk7C];
            }
            obj->unk24 = D_80139A4C[ANIMATION(obj)];
            func_800229FC(obj);
        }
        break;
    case 2:
        if (--obj->unk22 == -1) {
            obj->unk22 = 2;
            {
                /* Keep the second subtype live across allocation. */
                register s32 subtype asm("s1") = 1;
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 2;
                    child->unk2 = 0x39;
                    child->unk3 = subtype;
                    child->unk8C = (obj->unk7C * 32) & 0xF0;
                    if (obj->unk2E) {
                        child->x.h.i = obj->x.h.i - 14;
                    } else {
                        child->x.h.i = obj->x.h.i + 14;
                    }
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->unk90 = obj;
                }
            }
        }
        if (--obj->unk20 == -1) {
            obj->unk20 = 30;
            obj->unk22 = 5;
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk6++;
        obj->unk7E = obj->unk2E << 2;
        if (obj->unk82) {
            if (obj->unk82 < 0) {
                obj->unk82 = 1;
            } else {
                obj->unk82 = -1;
            }
        }
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
    func_80022A50(obj);
    obj->unkA7 += 2;
    obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
    obj->unk80 -= 8;
    if (obj->unk80 < 64) {
        obj->unk80 = 64;
    }
    if (obj->unk2E) {
        obj->x.w -= obj->unk80 * 256;
    } else {
        obj->x.w += obj->unk80 * 256;
    }
}

/* Follow a jump arc, rise from the landing point and hover before resuming. */
void func_8012DE7C(Obj *obj) {
    /* Keep the phase in v1 so it is incremented before the facing is reversed. */
    register u8 phase asm("v1");
    u16 facing;

    switch (obj->unk6) {
    case 0:
        phase = obj->unk6;
        facing = obj->unk7A;
        obj->unk82 = -1024;
        obj->unk28 = D_80077208;
        obj->unk9C = 1;
        ANIMATION(obj) = 7;
        obj->unk8C = 0;
        phase++;
        obj->unk2E = 1 - facing;
        obj->unk6 = phase;
        obj->unk24 = D_80139A4C[7];
        func_800229FC(obj);
        break;
    case 1:
        {
            s32 step;

            func_80022A50(obj);
            func_80022618(obj, obj->unk7A);
#ifdef VERSION_JP
            step = (obj->unk7A & 1) ? -16 : 16;
#else
            step = (obj->unk7A & 1) ? -14 : 14;
#endif
            func_80043AB0((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i, obj->unk7A);
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        if (obj->unk82 > 0 || func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16))) {
            obj->unk82 = 0;
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        {
            s32 step;

            func_80022A50(obj);
            func_80022618(obj, obj->unk7A);
#ifdef VERSION_JP
            step = (obj->unk7A & 1) ? -16 : 16;
#else
            step = (obj->unk7A & 1) ? -14 : 14;
#endif
            func_80043AB0((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i, obj->unk7A);
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        {
            s32 onGround;
            {
                if (obj->unk69 == 1) {
                    obj->unk69 = 0;
                    onGround = 1;
                    goto landingChecked;
                }
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                    obj->unk69 = 0;
                    onGround = 1;
                    goto landingChecked;
                }
                onGround = 0;
            }
        landingChecked:
            if (onGround || obj->unk82 > 1408) {
                obj->unk9C = 0;
                obj->unk6++;
#ifndef VERSION_JP
                func_8002E404((u8 *)obj);
#endif
            }
        }
        break;
    case 3:
        obj->unk20 = 64;
        ANIMATION(obj) = 8;
        obj->unk6++;
        obj->unk24 = D_80139A4C[8];
        func_800229FC(obj);
        break;
    case 4:
        func_80022A50(obj);
        obj->y.w -= 0x8000;
        if (func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16)) ||
            --obj->unk20 == -1) {
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 5:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            ANIMATION(obj) = 9;
            obj->unk6++;
            obj->unk24 = D_80139A4C[9];
            func_800229FC(obj);
        }
        break;
    case 6:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

/* Reverse vertical motion, then hover while tracking the player's facing. */
void func_8012E28C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        func_80029734(1, 6);
        obj->unkF = -7;
        obj->unk82 = 768;
        obj->unk28 = D_800771F0;
        obj->unk68 = 0;
        obj->unk8C = 0;
        ANIMATION(obj) = 10;
        obj->unk6++;
        obj->unk24 = D_80139A4C[10];
        func_800229FC(obj);
        func_80022618(obj, obj->unk7A);
        break;
    case 1:
        obj->unk6++;
        obj->unk82 -= 32;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk69 = 0;
        }
        func_80022618(obj, obj->unk7A);
        break;
    case 2:
        obj->unk6++;
        D_800A5398.unk6 = 2;
        D_800A5444 = 3;
        D_800A5398.unk9C = 0;
        /* fall through */
    case 3:
        obj->unk82 -= 32;
        if (obj->unk82 < 0) {
            obj->unk6++;
        }
        obj->y.w += obj->unk82 * 256;
        if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk69 = 0;
        }
        func_80022A50(obj);
        obj->unk2E = D_800A5398.unk2E & 1;
        func_80022684(obj);
#ifdef VERSION_JP
        {
            u8 flags = obj->unk9D;
            if (!((flags & 2) && obj->unk2E == (flags & 1))) {
                s16 facing = obj->unk2E;
                s32 step = (facing & 1) ? -16 : 16;
                func_80043AB0((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i, facing);
            }
        }
#else
        func_8012C9BC(obj);
#endif
        break;
    case 4:
        obj->unk82 -= 32;
        if (obj->unk82 < -768) {
            obj->unk82 = -768;
            obj->unk6++;
        }
        obj->y.w += obj->unk82 * 256;
        func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 32));
        func_80022A50(obj);
        obj->unk2E = D_800A5398.unk2E & 1;
        func_80022684(obj);
#ifdef VERSION_JP
        {
            u8 flags = obj->unk9D;
            if (!((flags & 2) && obj->unk2E == (flags & 1))) {
                s16 facing = obj->unk2E;
                s32 step = (facing & 1) ? -16 : 16;
                func_80043AB0((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i, facing);
            }
        }
#else
        func_8012C9BC(obj);
#endif
        break;
    case 5:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        obj->unk2E = D_800A5398.unk2E & 1;
        func_80022684(obj);
#ifdef VERSION_JP
        {
            u8 flags = obj->unk9D;
            if (!((flags & 2) && obj->unk2E == (flags & 1))) {
                s16 facing = obj->unk2E;
                s32 step = (facing & 1) ? -16 : 16;
                func_80043AB0((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i, facing);
            }
        }
#else
        func_8012C9BC(obj);
#endif
        break;
    case 6:
        obj->unk2E = D_800A5398.unk2E & 1;
        ANIMATION(obj) = 11;
        obj->unk6++;
        obj->unk24 = D_80139A4C[11];
        func_800229FC(obj);
        break;
    case 7:
        break;
    }
}

#undef ANIMATION

/* Start the falling animation and update the player mode on the second step. */
void func_8012E584(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_80029734(1, 6);
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk82 = 0;
        *(s16 *)&obj->unkAC = 29;
        obj->unk6++;
        obj->unk24 = D_80139A4C[29];
        func_800229FC(obj);
        break;
    case 1:
        obj->unk6++;
        obj->unk82 += 32;
        if (obj->unk82 > 768) obj->unk82 = 768;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk69 = 0;
        }
        break;
    case 2:
        obj->unk6++;
        D_800A5398.unk6 = 2;
        D_800A5444 = 3;
        /* fall through */
    case 3:
        obj->unk82 += 32;
        if (obj->unk82 > 768) obj->unk82 = 768;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk69 = 0;
        }
        break;
    case 4:
        obj->unk6++;
        break;
    case 5:
        break;
    }
}

/* Start the subtype animation, then accelerate and spin by facing direction. */
void func_8012E700(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk8C = 0;
        obj->unk2E = obj->unk7A & 1;
        if (obj->unk5 == 0) {
            obj->unk82 = 0;
        } else {
            obj->unk82 = -1024;
        }
        obj->unk28 = D_8007722C;
        obj->unk6++;
        if (obj->unk3 == 0) {
            *(s16 *)&obj->unkAC = 28;
        } else {
            *(s16 *)&obj->unkAC = 11;
        }
        obj->unk24 = D_80139A4C[*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk5 == 2) func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 32;
        if (obj->unk82 > 1024) obj->unk82 = 1024;
        obj->y.w += obj->unk82 << 8;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 0xFF;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 0xFF;
    }
}

void func_8012CA90(Obj *);
void func_8012CC64(Obj *);
void func_8012CDB8(Obj *);
void func_8012CFFC(Obj *);

typedef struct {
    s16 delay;
    s16 left;
    s16 right;
    s16 x, y, z;
} PatrolHome;

/* Dispatch both patrol variants and restore the spawn position after a delay. */
void func_8012E874(Obj *obj) {
    s32 model;
    s32 phase;
    PatrolHome *home = (PatrolHome *)((u8 *)obj + 0xB4);

    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            obj->unk0 = 2;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unkA6 = 0;
            obj->unk7C = 0;
            obj->unkA7 = 0;
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 8;
            obj->unk72 = 16;
            model = D_1F8002DC[0];
            obj->unk1E = 1;
            obj->unkD = 0;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unkF = -9;
            obj->unk8C = 0;
            obj->unk24 = 0;
            obj->unk3C = model;
            obj->unk5++;
            home->delay = 0;
            home->x = obj->x.h.i;
            home->y = obj->y.h.i;
            home->z = obj->z.h.i;
            home->left = 1523;
#ifdef VERSION_JP
            home->right = 2575;
#else
            home->right = 2550;
#endif
            break;
        case 1:
            if (!D_8009BCAA) {
                func_8012CA90(obj);
            }
            break;
        }
        break;
    case 1:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        if (!obj->unk9E) {
            switch (obj->unk3) {
            case 0:
                switch (obj->unk5) {
                case 0:
                    func_8012CC64(obj);
                    break;
                case 1:
                    func_8012CDB8(obj);
                    break;
                }
                break;
            case 1:
                switch (obj->unk5) {
                case 0:
                    func_8012CFFC(obj);
                    break;
                case 1:
                    func_8012D124(obj);
                    break;
                case 2:
                    func_8012D6C8(obj);
                    break;
                case 3:
                    func_8012DA00(obj);
                    break;
                }
                break;
            }
            if (((D_1F8001F8 + D_1F800198) & 15) == 0) {
                func_80023020(obj);
            }
        } else if (!obj->pad9F[0]) {
            obj->unkD2 = obj->unk40->h.i;
            obj->pad9F[0] = 15;
        } else {
            s32 jitter = func_80022570() & 3;
            s32 base = obj->unkD2 - 2;

            obj->unk40->h.i = base + jitter;
            if (--obj->pad9F[0] == 0) {
                obj->unk9E = 0;
                obj->unk40->h.i = obj->unkD2;
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        switch (obj->unk3) {
        /* Both subtypes share the spin path for phase 2. Subtype 0
         * also spins immediately when its phase is zero. */
        case 0:
            phase = obj->unk5;
            if (phase != 1) {
                if (phase >= 2) {
                    goto checkSpin;
                }
                if (!phase) {
                    goto spin;
                }
                break;
            }
            func_8012E584(obj);
            func_80022E44(obj);
            break;
        case 1:
            phase = obj->unk5;
            if (phase == 1) {
                goto rise;
            }
            if (phase < 2) {
                if (!phase) {
                    goto jump;
                }
                break;
            }
        checkSpin:
            if (phase == 2) {
                goto spin;
            }
            break;
        jump:
            func_8012DE7C(obj);
            func_80022E44(obj);
            break;
        rise:
            func_8012E28C(obj);
            func_80022E44(obj);
            break;
        spin:
            func_8012E700(obj);
            if (!func_80022E44(obj)) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 3:
        obj->unk20 = 600;
        obj->unkB = 0;
        obj->unkF = -9;
        obj->unk8C = 0;
        obj->unk4++;
        break;
    case 4:
        if (--obj->unk20 == -1) {
            home->delay = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk7C = 0;
            obj->unkA7 = 0;
            obj->x.h.i = home->x;
            obj->y.h.i = home->y;
            obj->z.h.i = home->z;
            obj->unk4 = 0;
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

extern s8 D_801351F0[], D_80135200[];

/* Move a sprite relative to its parent using angular offsets and a subtype speed. */
void func_8012ECF0(Obj *obj) {
    Obj *parent;
    s8 *offset;
    s32 x, y, dx, dy;
    u8 subtype;
    s32 mode = obj->unk4;
    u8 state;

    switch (mode) {
    case 0:
        obj->unk6E = 16;
        obj->unk72 = 16;
        state = obj->unk4;
        mode = 8;
        obj->unk6C = mode;
        obj->unk70 = mode;
        obj->unk2E = 1;
        obj->unk1E = 1;
        subtype = obj->unk3;
        obj->unk4 = state + 1;
        obj->unk3C = D_1F8002DC[0];
        obj->unkF = -10;
        obj->unkD = 0x80;
        obj->unkA = 0;
        obj->unk30 = 0;
        obj->unk34 = 0;
        if (subtype == 0) {
            obj->unk80 = 128;
            *(s16 *)&obj->unkAC = 25;
        } else {
            obj->unk0 = 1;
            obj->unk80 = 1152;
            *(s16 *)&obj->unkAC = 18;
        }
        obj->unk24 = D_80139A4C[*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        break;
    case 1:
        parent = obj->unk90;
        if (parent->unk2E) {
            offset = &D_80135200[(obj->unk8C >> 4) & 14];
        } else {
            offset = &D_801351F0[(obj->unk8C >> 4) & 14];
        }
        dx = (obj->unk80 * D_8007DB88[obj->unk8C & 0xF0]) >> 4;
        dy = (obj->unk80 * D_8007D988[obj->unk8C & 0xF0]) >> 4;
        x = offset[0] << 16;
        y = offset[1] << 16;
        obj->unk30 += dx;
        obj->unk34 += dy;
        obj->x.w = parent->x.w + obj->unk30 + x;
        obj->y.w = parent->y.w + obj->unk34 + y;
        if (func_80022A50(obj)) obj->unk4++;
        func_80022E44(obj);
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}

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
