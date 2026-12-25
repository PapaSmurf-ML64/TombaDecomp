#include "common.h"

/* Copy all three aligned fixed-point coordinates together. */
typedef struct {
    Fix32 x, y, z;
} X00Position;

/* Motion fields beginning at Obj offset 0xB4. */
typedef struct {
    s16 phase[3];
    s16 step[3];
    u16 radius[3];
    u16 initial[3];
    u16 timer;
    u16 sound;
    u16 startX, startY;
} X00Motion;

#define MOTION(o) ((X00Motion *)&(o)->unkB4)

void func_80118BB4(Obj *obj);
void func_80118CD8(Obj *obj);

/* Initialize and draw the type-9 group until the event ends. */
void func_80118944(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 9;
        obj->unkA = 1;
        obj->unk2E = 1;
        obj->unk3C = D_1F8002D4[0];
        obj->unk5C = 4096;
        *(s32 *)&obj->pad60[0] = 4096;
        obj->unk64 = 4096;
        obj->unk20 = 0;
        MOTION(obj)->phase[0] = 0;
        MOTION(obj)->phase[1] = 0;
        MOTION(obj)->phase[2] = 0;
        MOTION(obj)->timer = 120;
        switch (obj->unk3) {
        case 0:
#ifdef VERSION_JP
            D_800A5398.unk0 = 4;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 1;
            D_8009BC98[0] = 1;
            MOTION(obj)->sound = func_8001FFE8(0x36);
        case 1:
            obj->unkD = 128;
            obj->unk5 = 0;
#else
        case 1:
            obj->unkD = 128;
            obj->unk5 = 10;
#endif
            break;
        case 2:
        case 3:
            /* Keep each radius read after its reset when saving the initial values. */
            MOTION(obj)->radius[0] = 0;
            MOTION(obj)->initial[0] = *(volatile u16 *)&MOTION(obj)->radius[0];
            MOTION(obj)->radius[1] = 0;
            MOTION(obj)->initial[1] = *(volatile u16 *)&MOTION(obj)->radius[1];
            MOTION(obj)->radius[2] = 0;
            MOTION(obj)->initial[2] = *(volatile u16 *)&MOTION(obj)->radius[2];
            obj->unkD = 128;
            obj->unk5 = 7;
            break;
        case 4:
            obj->unkD = 0;
            break;
        case 6:
            D_8009BC98[0] = 2;
            /* fall through */
        case 7:
            MOTION(obj)->radius[0] = 0;
            MOTION(obj)->initial[0] = *(volatile u16 *)&MOTION(obj)->radius[0];
            MOTION(obj)->radius[1] = 0;
            MOTION(obj)->initial[1] = *(volatile u16 *)&MOTION(obj)->radius[1];
            MOTION(obj)->radius[2] = 0;
            MOTION(obj)->initial[2] = *(volatile u16 *)&MOTION(obj)->radius[2];
            obj->unkD = 128;
            obj->unk5 = 5;
            break;
        }
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 != 4) {
            func_80118CD8(obj);
            if (obj->unk3 == 1) obj->unkF = D_800A5398.unkF + 10;
            else obj->unkF = D_800A5398.unkF - 2;
        } else {
            func_80118BB4(obj);
            obj->unkF = D_800A5398.unkF;
        }
        func_80022A50(obj);
        if (obj->unk90->unk5 != 5) func_80022E44(obj);
        if (!D_8009BC98[0]) obj->unk4++;
        break;
    case 2:
        if (obj->unk3 == 0 || obj->unk3 == 6) {
            func_80029944(4, 1);
            func_8002059C(MOTION(obj)->sound);
        }
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Follow the parent with three independent oscillations. */
void func_80118BB4(Obj *obj) {
    Obj *parent = obj->unk90;
    X00Motion *motion = MOTION(obj);

    *(X00Position *)&obj->x = *(X00Position *)&parent->x;
    obj->unk40->w += func_8002299C(motion->phase[0], motion->radius[0]) << 16;
    obj->y.w += func_800229CC(motion->phase[1], motion->radius[1]) << 16;
    obj->unk44->w += func_800229CC(motion->phase[2], motion->radius[2]) << 16;
    motion->phase[0] = (motion->phase[0] + motion->step[0]) & 0xFF;
    motion->phase[1] = (motion->phase[1] + motion->step[1]) & 0xFF;
    motion->phase[2] = (motion->phase[2] + motion->step[2]) & 0xFF;
    obj->unk64 = parent->unk64;
    if (parent->unk4 >= 2) obj->unk4++;
}

void func_80119498(s16 x, s16 y, s16 z, u8 subtype);

/* Move the type-9 group through the event, or mirror the parent's motion.
 * Scalar stores preserve the ordering of the scratchpad reads and flag changes. */
void func_80118CD8(Obj *obj) {
    Obj *parent;
    s32 i;
    s32 delta;

    if (obj->unk3 == 0 || obj->unk3 == 2 || obj->unk3 == 6) {
        MOTION(obj)->phase[0] = (MOTION(obj)->phase[0] + MOTION(obj)->step[0]) & 0xFF;
        MOTION(obj)->phase[1] = (MOTION(obj)->phase[1] + MOTION(obj)->step[1]) & 0xFF;
        MOTION(obj)->phase[2] = (MOTION(obj)->phase[2] + MOTION(obj)->step[2]) & 0xFF;
        switch (obj->unk5) {
        case 0:
            if (MOTION(obj)->timer) {
                obj->unk38 += 1 << 16;
                if (--MOTION(obj)->timer == 0) {
                    *(u16 *)((u8 *)obj + 0xCC) = 120;
                    MOTION(obj)->startX = (s16)(obj->unk30 >> 16);
                    MOTION(obj)->startY = (s16)(obj->unk34 >> 16);
                    obj->unk5++;
                }
            }
            break;
        case 1:
            *(s32 *)((u8 *)obj + 0x30) += (D_1F800168 - obj->unk30) >> 3;
            *(s32 *)((u8 *)obj + 0x34) += (D_1F80016C - obj->unk34) >> 3;
            obj->unk38 += (D_1F800170 - obj->unk38) >> 3;
            if (MOTION(obj)->radius[0]) MOTION(obj)->radius[0]--;
            if (MOTION(obj)->radius[1]) MOTION(obj)->radius[1]--;
            if (MOTION(obj)->radius[2]) MOTION(obj)->radius[2] -= 2;
            if (--MOTION(obj)->timer == 0) obj->unk5++;
#ifndef VERSION_JP
            if (!(D_1F8001F8 & 7)) func_80028A74(0, 0, 224, 4);
#endif
            break;
        case 2:
            obj->unk30 += ((MOTION(obj)->startX << 16) - obj->unk30) >> 5;
            obj->unk34 += ((MOTION(obj)->startY << 16) - obj->unk34) >> 5;
            if (obj->unk30 >= (MOTION(obj)->startX << 16) - (22 << 16) &&
                obj->unk30 <= (MOTION(obj)->startX << 16) + (22 << 16)) {
                D_8009BCA1 = 1;
                MOTION(obj)->phase[0] = 0;
                MOTION(obj)->phase[1] = 0;
                MOTION(obj)->phase[2] = 0;
                *(u16 *)((u8 *)obj + 0xCC) = 140;
                obj->unk5++;
            }
            *(X00Position *)&D_800A5398.x = *(X00Position *)&obj->x;
#ifndef VERSION_JP
            if (!(D_1F8001F8 & 7)) func_80028A74(0, 0, 208, 4);
#endif
            break;
        case 3:
            obj->unk30 += ((MOTION(obj)->startX << 16) - obj->unk30) / 8;
            obj->unk34 += ((MOTION(obj)->startY << 16) - obj->unk34) / 8;
            if (MOTION(obj)->radius[0] < MOTION(obj)->initial[0]) MOTION(obj)->radius[0] += 4;
            if (MOTION(obj)->radius[1] < MOTION(obj)->initial[1]) MOTION(obj)->radius[1] += 2;
            if (MOTION(obj)->radius[2] < MOTION(obj)->initial[2]) MOTION(obj)->radius[2] += 4;
            if (--MOTION(obj)->timer == 0) {
#ifndef VERSION_JP
                func_80028A74(0, 1, 255, 20);
#endif
                *(u16 *)((u8 *)obj + 0xC0) = 0;
                *(u16 *)((u8 *)obj + 0xC2) = 0;
                *(u16 *)((u8 *)obj + 0xC4) = 0;
                *(u16 *)((u8 *)obj + 0xCC) = 120;
                D_8009BCA1 = 0;
                obj->unk5++;
            }
            *(X00Position *)&D_800A5398.x = *(X00Position *)&obj->x;
#ifndef VERSION_JP
            if (!(D_1F8001F8 & 7)) func_80028A74(0, 0, 208, 4);
#endif
            break;
        case 4:
            if (D_800A53DC[1] > 0) {
#ifndef VERSION_JP
                func_80028A74(0, 1, 255, 20);
#endif
                D_800A53DC[1] -= 4;
            } else {
                if (!obj->unk3) func_80029788(4, 1, 1);
                D_1F8001C6 = 0;
                *(s32 *)D_800A53DC = 0;
                D_800A5398.unk0 = 1;
                D_800A539C = 1;
                D_8009BC98[0] = 2;
                D_800A539D = 0;
                D_800A539E = 0;
                D_8009BCAA = 0;
                D_8009BCA7 = 0;
                *(u16 *)((u8 *)obj + 0xCC) = 120;
                MOTION(obj)->startX = 0;
                obj->unk5 = 9;
            }
            *(X00Position *)&obj->unk30 = *(X00Position *)&D_1F800168;
            break;
        case 5:
            *(X00Position *)&obj->unk30 = *(X00Position *)&D_1F800168;
            if (D_8009BC98[0] == 4) {
                MOTION(obj)->sound = func_8001FFE8(0x36);
                obj->unk5++;
            }
            break;
        case 6:
#ifdef VERSION_JP
            func_80119498(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 2);
            func_80119498(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 2);
            func_80119498(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 2);
#endif
            func_80119498(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 2);
            func_80119498(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 2);
            func_80119498(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 2);
            MOTION(obj)->sound = func_8001FFE8(0x36);
            obj->unk5++;
            break;
        case 7:
            MOTION(obj)->timer = 300;
            obj->unk5++;
            /* fall through */
        case 8:
            delta = (func_80022570() & 3) - 1;
            MOTION(obj)->radius[0] += delta;
            delta = (func_80022570() & 7) - 1;
            MOTION(obj)->radius[1] += delta;
            MOTION(obj)->radius[2] += func_80022570() & 7;
            obj->unk30 += (func_80022570() & 3) << 16;
            obj->unk34 -= ((func_80022570() & 15) - 8) << 14;
            obj->unk64 = (MOTION(obj)->radius[2] << 6) + 4096;
            break;
        case 9:
            *(X00Position *)&obj->unk30 = *(X00Position *)&D_1F800168;
            obj->unk64 -= 32;
            if (--MOTION(obj)->timer == 0) {
                func_8002059C(MOTION(obj)->sound);
                obj->unk5 = 5;
            }
            break;
#ifndef VERSION_JP
        case 10:
            if (D_8009BCEC & 1) {
                MOTION(obj)->step[0] = 6;
                MOTION(obj)->step[1] = 2;
                MOTION(obj)->step[2] = 6;
                MOTION(obj)->timer = 128;
                D_800A5398.unk0 = 4;
                D_800A539C = 5;
                D_800A539D = 0;
                D_800A539E = 0;
                D_8009BCA7 = 1;
                D_8009BC98[0] = 1;
                MOTION(obj)->sound = func_8001FFE8(0x36);
                obj->unk5 = 0;
            }
            break;
#endif
        }
        obj->unk40->w = obj->unk30;
        obj->y.w = obj->unk34;
        obj->unk44->w = obj->unk38;
    } else {
        parent = obj->unk90;
        for (i = 0; i < 12; i++) {
            ((s16 *)&obj->unkB4)[i] = ((s16 *)&parent->unkB4)[i];
        }
        obj->unk40->w = parent->unk30;
        obj->y.w = parent->unk34;
        obj->unk44->w = parent->unk38;
        obj->unk64 = parent->unk64;
    }
    obj->unk40->w += func_8002299C(MOTION(obj)->phase[0], MOTION(obj)->radius[0]) << 16;
    obj->y.w += func_800229CC(MOTION(obj)->phase[1], MOTION(obj)->radius[1]) << 16;
    obj->unk44->w += func_800229CC(MOTION(obj)->phase[2], MOTION(obj)->radius[2]) << 16;
}

extern void *D_8013A4FC, *D_8013A500[];
void func_80119648(Obj *parent, s32 subtype);

/* Spawn the main type-9 object, its companion and four orbiting sprites. */
void func_80119498(s16 x, s16 y, s16 z, u8 subtype) {
    Obj *parent, *child;
    X00Motion *motion;

#ifdef VERSION_JP
    if (!(D_8009BCEC & 1)) return;
#endif
    if (D_8009BCCE >= 3) return;
    parent = func_800183E4();
    if (!parent) return;
    parent->unk0 = 1;
    parent->unk2 = 9;
    parent->unk3 = subtype;
    parent->x.w = x << 16;
#ifdef VERSION_JP
    parent->y.w = y << 16;
    if (subtype == 0) {
        parent->z.w = (z - 128) << 16;
    } else {
        parent->z.w = z << 16;
    }
#else
    if (subtype == 0) {
        parent->y.w = (y - 16) << 16;
        parent->z.w = (z - 104) << 16;
    } else {
        parent->y.w = y << 16;
        parent->z.w = z << 16;
    }
#endif
    *(s8 *)&parent->unk1D = -1;
    *(X00Position *)&parent->unk30 = *(X00Position *)&parent->x;
    parent->unk24 = D_8013A500[0];
    parent->unk90 = parent;
    motion = MOTION(parent);
#ifdef VERSION_JP
    motion->step[0] = 6;
    motion->step[1] = 2;
    motion->step[2] = 6;
#else
    motion->step[0] = 0;
    motion->step[1] = 0;
    motion->step[2] = 0;
#endif
    motion->radius[0] = 40;
    motion->radius[1] = 4;
    motion->radius[2] = 128;
    motion->initial[0] = motion->radius[0];
    motion->initial[1] = motion->radius[1];
    motion->initial[2] = motion->radius[2];
    motion->timer = 128;

    child = func_800183E4();
    if (child) {
        child->unk0 = 1;
        child->unk2 = 9;
        child->unk3 = subtype + 1;
        *(X00Position *)&child->x = *(X00Position *)&parent->x;
        *(s8 *)&child->unk1D = -1;
        *(X00Position *)&child->unk30 = *(X00Position *)&child->x;
        child->unk24 = D_8013A4FC;
        parent->unk94 = child;
        child->unk90 = parent;
    }
    func_80119648(parent, 4);
}

extern void *D_8013A504[];

/* Spawn four oscillating sprites with progressively larger X and Y radii. */
void func_80119648(Obj *parent, s32 subtype) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Obj *child = func_800183E4();

        if (child) {
            X00Motion *motion = MOTION(child);

            child->unk0 = 1;
            child->unk2 = 9;
            child->unk3 = subtype;
            *(X00Position *)&child->x = *(X00Position *)&parent->x;
            *(s8 *)&child->unk1D = -1;
            child->unk24 = D_8013A504[i];
            child->unk90 = parent;
            child->unk94 = NULL;
            motion->step[0] = 5 + i * 2;
            motion->step[1] = 2 + i;
            motion->step[2] = 5 + i * 2;
            motion->radius[0] = 16 + i * 4;
            motion->radius[1] = 4 + i * 4;
            motion->radius[2] = 1;
            motion->initial[0] = motion->radius[0];
            motion->initial[1] = motion->radius[1];
            motion->initial[2] = motion->radius[2];
            motion->timer = 0;
        }
    }
}

extern void *D_8013A55C[];

/* Animate in range, attempt a type-2 spawn, then wait before the next attempt. */
void func_80119768(Obj *obj) {
    Obj *child;

    switch (obj->unk5) {
    case 0:
        if (obj->unk9A == 0 && !(D_1F8001F8 & 3)) {
            s32 inRange;

            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
                inRange = 0;
            } else {
                inRange = (u16)(obj->unk40->h.i - D_1F80016A + 96) <= 192;
            }
            if (inRange) {
                obj->unk20 = 41;
                obj->unk5++;
            }
        }
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            child = func_80018354();
            if (child) {
                child->unk0 = 2;
                child->unk2 = 2;
                child->unk40->w = obj->unk40->h.i << 16;
                child->y.w = obj->y.h.i << 16;
                child->unk44->w = 90 << 16;
                child->unk3 = 5;
                child->unk1D = obj->unk1D;
                child->unk2E = 0;
                obj->unk9A++;
                /* The link points to the active count for this spawn. */
                *(s16 **)&child->unk94 = &obj->unk9A;
            }
            obj->unk20 = 2000;
            obj->unk5++;
            obj->unk98--;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            if (obj->unk98 == 0) {
                obj->unk5++;
            } else {
                obj->unk5 = 0;
            }
            obj->unk24 = D_8013A55C[obj->unk3];
            func_800229FC(obj);
        }
        break;
    }
}

/* Set the subtype animation and run the subtype-zero update while active. */
void func_8011998C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk98 = 10;
        obj->unk9A = 0;
        obj->unk1E = 12;
        obj->unkF = -5;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk2E = 0;
        obj->unk4++;
        obj->unk24 = D_8013A55C[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj) && obj->unk3 == 0) {
            func_80119768(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_8013A58C[];

/* After a delay, move the sprite upward and alternate its drift and rotation. */
void func_80119A94(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (obj->unk20 == 0) {
            obj->unk4++;
            obj->unk1E = 9;
            obj->unkA = 3;
            obj->unk64 = 0xAC8;
            obj->unkD = 0;
            obj->unkF = -10;
            obj->unk24 = D_8013A58C[obj->unkC];
            obj->unk3C = D_1F8002D4[0];
            obj->unk2E = func_80022570() & 1;
            switch (obj->unk3) {
            case 0:
                obj->unk8C = 64;
                obj->unk84 = -2;
                obj->unk80 = 256;
                obj->unk7C = -8;
                obj->unk82 = 256;
                break;
            case 1:
                obj->unk8C = -64;
                obj->unk84 = 2;
                obj->unk80 = -256;
                obj->unk7C = 8;
                obj->unk82 = 192;
                break;
            case 2:
                obj->unk8C = -96;
                obj->unk84 = 2;
                obj->unk80 = 256;
                obj->unk7C = -8;
                obj->unk82 = 128;
                break;
            case 3:
                obj->unk8C = 96;
                obj->unk84 = -2;
                obj->unk80 = -256;
                obj->unk7C = 8;
                obj->unk82 = 128;
                break;
            }
            func_800229FC(obj);
        } else {
            obj->unk20--;
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            obj->y.w += obj->unk82 << 8;
            obj->unk40->w += obj->unk80 << 8;
            obj->unk80 += obj->unk7C;
            /* Multiplication keeps the signed step in the original register. */
            if (obj->unk7C < 0 && obj->unk80 <= -256) {
                obj->unk7C = obj->unk7C * -1;
            } else if (obj->unk7C > 0 && obj->unk80 >= 256) {
                obj->unk7C = obj->unk7C * -1;
            }
            obj->unk8C += obj->unk84;
            switch (obj->unk3) {
            case 0:
            case 1:
                if (obj->unk8C >= 64 || obj->unk8C <= -64) obj->unk84 = -obj->unk84;
                break;
            case 2:
            case 3:
                if (obj->unk8C >= 96 || obj->unk8C <= -96) obj->unk84 = -obj->unk84;
                break;
            }
            if (++obj->unk20 >= 120) obj->unk4 = 3;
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

/* Attempt three type-0xB spawns along a diagonal with random variants and timers. */
void func_80119D80(s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Obj *obj = func_800183E4();

        if (obj != NULL) {
            obj->unk0 = 1;
            obj->unk2 = 0xB;
            obj->unk40->w = (x + i * 24 - 24) << 16;
            obj->y.w = (y + (i - 1) * 16) << 16;
            obj->unk44->w = z << 16;
            obj->unk3 = func_80022570() & 3;
            obj->unkC = func_80022570() & 1;
            obj->unk20 = func_80022570() & 31;
        }
    }
}

extern void *D_8013A460;

/* Restart the sprite animation when the player state matches its variant. */
void func_80119E60(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk4 = state + 1;
        obj->unk2E = 0;
        obj->unk1E = 12;
        model = D_1F8002D4[0];
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unkF = -7;
        animation = D_8013A460;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(obj);
        break;
    }
    case 1: {
        u8 substate;

        func_80022E44(obj);
        substate = obj->unk5;
        if (substate == 0) {
            goto restart;
        }
        if (substate == state) {
            goto animate;
        }
        break;
    restart:
        if (D_8009B698[0xA] == obj->unkC) {
            obj->unk24 = D_8013A460;
            func_800229FC(obj);
            obj->unk5++;
        }
        break;
    animate:
        if (func_80022A50(obj) != 0) {
            obj->unk5 = 0;
        }
        break;
    }
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
