#include "agentM5_x14.h"

typedef struct {
    u8 pad0[0xA0];
    void *model; /* 0xA0 */
} X14ModelObject;

void func_80115C50(s16, s16);
void func_80117664(s16, s16, s16);

/* Move to the chosen height, spawn paired effects, then alternate palettes. */
void func_80121DF0(Obj *obj) {
    s32 i;

    if (D_8009BCAA == 1) {
        if (obj->unk1) {
            func_80022E44(obj);
        }
        return;
    }
    switch (obj->unk6) {
    case 0:
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk1 = 1;
            obj->unk20 = 8;
            obj->unk82 = ((obj->unk7E << 16) - obj->y.w) >> 11;
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk88 = (obj->unk88 + 128) & 0xFFF;
        obj->y.w += obj->unk82 << 8;
        if (--obj->unk20 == 0) {
            obj->unk6++;
            if (D_8009BCCA == 7) {
                obj->unk20 = 60;
            } else {
                obj->unk20 = 30;
            }
            for (i = 0; i < 2; i++) {
                Obj *child = func_800183E4();

                if (child) {
                    child->unk0 = 2;
                    child->unk2 = 0x25;
#ifdef VERSION_JP
                    child->unk2E = i;
#else
                    child->unk2E = i & 1;
#endif
                    child->x.w = obj->x.w;
                    child->y.w = obj->y.w;
                    child->z.w = obj->z.w;
                }
            }
#ifndef VERSION_JP
            func_80117664(obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
            if (D_8009BCCA == 7) {
                func_8001FFE8(246);
            } else {
                func_8001FFE8(234);
            }
        }
        break;
    case 3:
        obj->unk88 = (obj->unk88 + 128) & 0xFFF;
        if (D_1F8001F8 & 1) {
            obj->unk1 = 1;
        } else {
            obj->unk1 = 0;
        }
        if (--obj->unk20 == 0) {
            if (D_8009BCCA == 7) {
                obj->unk6 = 5;
            } else {
                obj->unk20 = 60;
                obj->unk6++;
            }
        }
        break;
    case 4:
        obj->unk3 = 1;
        obj->unk1 = 1;
        ((X14ModelObject *)obj)->model = NULL;
        if (D_1F8001F8 & 1) {
            func_80115C50(*(s16 *)&obj->unkAC, 0);
        } else {
            func_80115C50(*(s16 *)&obj->unkAC, 1);
        }
        if (--obj->unk20 == 0) {
            obj->unk6++;
        }
        break;
    case 5:
        obj->unk1 = 0;
        if (D_8009BCCA != 7) {
            func_80115C50(*(s16 *)&obj->unkAC, 0);
        }
        obj->unk0 = 2;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    }
    if (obj->unk1) {
        func_80022E44(obj);
    }
}

void func_80121B90(Obj *);

/* Initialize the area model and dispatch the two phases of the effect. */
void func_8012212C(Obj *obj) {
    /* Preserve the two reads of the model file pointer. */
    u8 *volatile *base;
    s32 *offsets;

    switch (obj->unk4) {
    case 0:
        base = &D_1F800334;
        offsets = (s32 *)*base;
        offsets++;
        if (D_8009BCCA == 7) {
            ((X14ModelObject *)obj)->model = *base + offsets[5];
        } else {
            ((X14ModelObject *)obj)->model = *base + offsets[0];
        }
        obj->unkA4 = 1;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 320;
        obj->unk72 = 320;
        obj->unkA = 17;
        obj->unkF = 0;
        obj->unkC = 0;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            func_80121B90(obj);
            break;
        case 1:
            func_80121DF0(obj);
            break;
        }
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn type 0x49 at the parent's integer coordinates. */
s32 func_8012225C(Obj *obj) {
    Obj *child = func_80018354();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->unk0 = 1;
        child->unk2 = 0x49;
        child->unkA = 2;
        child->unk3 = obj->unk2E;
        child->unkB4 = obj->unkB8;
        child->x.h.i = obj->x.h.i;
        child->y.h.i = obj->y.h.i;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

extern void *D_80129344[];

/* Draw the player toward the object, spin and lift them, then release. */
void func_801222E4(Obj *obj) {
    s16 clamped;
    Obj *player = &D_800A5398;
    u8 state = obj->unk4;
    s16 dx;
    s16 dy;
    s32 angle;
    u8 level;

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
        /* Scalar stores keep both timers and speed ahead of the area lookup. */
        *(s16 *)((u8 *)obj + 0x20) = 20;
        *(s16 *)((u8 *)obj + 0x80) = 384;
        *(s16 *)((u8 *)obj + 0x22) = 0;
        func_8001FFE8(D_8009BCCA == 7 ? 239 : 202);
        obj->unk22++;
        break;
    case 1:
        if (D_8009BCAA == 1) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        func_80022A50(obj);
        switch (obj->unk5) {
        case 0:
            if (!(obj->unk22 & 127)) {
                func_8001FFE8(D_8009BCCA == 7 ? 239 : 202);
            }
            obj->unk22++;
            if (obj->unk6A) {
                obj->unk20 = 300;
                obj->unk5++;
                break;
            }
            if (!obj->unk20) {
                obj->unkA5 += 2;
                if (obj->unkA5 >= 192) {
                    *(s8 *)&obj->unkA5 = (s8)192;
                }
                level = obj->unkA5;
                obj->unkA5 = level;
                obj->unkA6 = level;
            } else {
                obj->unk20--;
            }
            angle = (obj->unkB4 << 4) & 255;
            dx = (obj->unk80 * D_8007DB88[angle]) >> 12;
            dy = (obj->unk80 * D_8007D788[angle]) >> 12;
            obj->unk40->w += dx << 8;
            obj->y.w += dy << 8;
            if (obj->unk3 & 1) {
                if (obj->unk40->h.i < D_800A38E4 - 144) {
                    obj->unk40->h.i = D_800A38E4 - 144;
                    clamped = 1;
                    goto checked;
                }
            } else {
                if (obj->unk40->h.i > D_800A38E6 + 144) {
                    obj->unk40->h.i = D_800A38E6 + 144;
                    clamped = 1;
                    goto checked;
                }
            }
            clamped = 0;
checked:
            if (clamped) {
                obj->unk0 = 2;
                obj->unk4++;
            } else {
                func_800230BC(obj, 80);
            }
            break;
        case 1:
            if (!(obj->unk22 & 127)) {
                func_8001FFE8(D_8009BCCA == 7 ? 239 : 202);
            }
            obj->unk22++;
            obj->unkA5++;
            if (obj->unkA5 >= 240) {
                *(s8 *)&obj->unkA5 = (s8)240;
            }
            level = obj->unkA5;
            obj->unkA5 = level;
            obj->unkA6 = level;
            {
                s16 target = obj->unk40->h.i;
                s16 position = player->unk40->h.i;

                if (target != position) {
                    if (target <= position) {
                        dx = -1;
                    } else {
                        dx = 1;
                    }
                } else {
                    dx = 0;
                }
            }
            player->unk40->h.i += dx;
            {
                s16 target = obj->y.h.i - 32;
                s16 position = player->y.h.i;

                if (target != position) {
                    if (target <= position) {
                        dy = -1;
                    } else {
                        dy = 1;
                    }
                } else {
                    dy = 0;
                }
            }
            player->y.h.i += dy;
            if (obj->unk3) {
                player->unk8C += 16;
            } else {
                player->unk8C -= 16;
            }
            player->unk8C = *(u8 *)&player->unk8C;
            player->unk0 = 6;
            if ((!dx && !dy) || --obj->unk20 == -1) {
                obj->unk82 = 0;
                obj->unk20 = 30;
                obj->unk5++;
            }
            break;
        case 2:
            if (!(obj->unk22 & 127)) {
                func_8001FFE8(D_8009BCCA == 7 ? 239 : 202);
            }
            obj->unk22++;
            player->unk0 = 6;
            if (obj->unk3) {
                player->unk8C += 20;
            } else {
                player->unk8C -= 20;
            }
            player->unk8C = *(u8 *)&player->unk8C;
            obj->unk82 += 64;
            if (obj->unk82 > 768) {
                obj->unk82 = 768;
            }
            player->y.w -= obj->unk82 << 8;
            if (--obj->unk20 == 0) {
                obj->unk5++;
            }
            obj->unk7C -= 2;
            if (obj->unk7C < 0) {
                obj->unk7C = 0;
            }
            break;
        case 3:
            obj->unk7C -= 2;
            if (obj->unk7C < 0) {
                obj->unk7C = 0;
            }
            player->unk0 = 1;
            D_800A539D = 71;
            D_800A53C6 = 2;
            D_800A5424 = 0;
            D_800A539C = 1;
            D_800A539E = 1;
            D_800A5416 = 512;
            obj->unk0 = 2;
            obj->unk4++;
            break;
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
            D_8009BCC0 = 1;
        } else {
            func_800230BC(obj, 80);
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn a type-0x4B object eight units to the side of its parent. */
void func_801229DC(Obj *parent) {
    Obj *child = func_80018354();

    if (child != NULL) {
        s32 offset;

        child->unk0 = 2;
        child->unk2 = 0x4B;
        child->unkF = -12;
        child->unkA = 2;
        child->unk8C = 0;
        child->unk3 = 1;
        child->unkC = 2;
        offset = parent->unk2E ? -8 : 8;
        child->x.h.i = parent->x.h.i + offset;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

/* Aim both groups inward near the edges and split them in the middle. */
void func_80122A74(Obj *parent) {
    if (parent->x.h.i < 160) {
        {
            s16 speed = 176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 0x4B;
                    child->unkF = parent->unkF + 1;
                    child->unk3 = 2;
                    child->unkC = i + 2;
                    child->unkA = 0;
                    child->unk6B = i;
                    child->unk80 = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
        {
            s16 speed = 176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 0x4B;
                    child->unkF = parent->unkF + 1;
                    child->unk3 = 2;
                    child->unkC = i + 5;
                    child->unkA = 0;
                    child->unk6B = i + 3;
                    child->unk80 = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
    } else if (parent->x.h.i > 540) {
        {
            s16 speed = -176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 0x4B;
                    child->unkF = parent->unkF + 1;
                    child->unk3 = 2;
                    child->unkC = i + 2;
                    child->unkA = 0;
                    child->unk6B = i;
                    child->unk80 = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
        {
            s16 speed = -176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 0x4B;
                    child->unkF = parent->unkF + 1;
                    child->unk3 = 2;
                    child->unkC = i + 5;
                    child->unkA = 0;
                    child->unk6B = i + 3;
                    child->unk80 = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
    } else {
        {
            s16 speed = 176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 0x4B;
                    child->unkF = parent->unkF + 1;
                    child->unk3 = 2;
                    child->unkC = i + 2;
                    child->unkA = 0;
                    child->unk6B = i;
                    child->unk80 = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
        {
            s16 speed = -176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 0x4B;
                    child->unkF = parent->unkF + 1;
                    child->unk3 = 2;
                    child->unkC = i + 5;
                    child->unkA = 0;
                    child->unk6B = i;
                    child->unk80 = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
    }
}

extern s16 D_80125A18[];

/* Launch the object and test for contact on the downward part of the arc. */
void func_80122DF0(Obj *obj) {
    s16 hit, outside;
    s32 contact;
    s16 side;

    func_80022E44(obj);
    switch (obj->unk5) {
    case 0:
        if (obj->unk80 < 0) {
            obj->unk80 = obj->unk80 - obj->unk6B * 224 - 128;
        } else {
            obj->unk80 = obj->unk80 + obj->unk6B * 224 + 128;
        }
        obj->unk82 = -(obj->unk6B * 192) - 0x500;
        obj->unk5++;
        break;
    case 1:
        {
            s16 dy = obj->unk82 + D_80125A18[obj->unk6B];

            obj->x.w += obj->unk80 << 8;
            obj->unk82 = dy;
        }
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > 0) {
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk82 += D_80125A18[obj->unk6B];
        if (obj->unk82 > 1024) {
            obj->unk82 = 1024;
        }
        obj->y.w += obj->unk82 << 8;
        obj->x.w += obj->unk80 << 8;
        side = 2;
        if (((obj->unk38 - 64) & 255) > 128) {
            side = 1;
        }
        hit = func_80044694(obj, obj->unk40->h.i, obj->y.h.i);

        if (hit && side == hit && !*(s16 *)&D_1F800284) {
            contact = side + 1;
        } else if (func_80045310(obj, obj->unk40->h.i, obj->y.h.i) && !*(s16 *)&D_1F800284) {
            contact = 1;
        } else {
            contact = 0;
        }
        if (contact) {
            obj->unk0 = 2;
            obj->unk4++;
        }
        break;
    }
    if (obj->unk40->h.i < D_800A38E4 - 158) {
        outside = 1;
    } else if (obj->unk40->h.i > D_800A38E6 + 158) {
        outside = 1;
    } else {
#ifdef VERSION_EU
        outside = obj->y.h.i > D_800A38EA + 128;
#else
        outside = obj->y.h.i > D_800A38EA + 120;
#endif
    }
    if (outside) {
        obj->unk0 = 2;
        obj->unk4 = 3;
    }
}

/* The struct access preserves both reads of the bottom of the camera bounds. */
typedef struct {
    s16 left, right, top, bottom; /* 0x00 through 0x06 */
} X14CameraBounds;

extern void *D_80129350;
extern s16 D_80125A24[];

/* Relaunch above the camera and move a child along with the object until contact. */
void func_801230A8(Obj *obj) {
    s16 hit, outside;
    s32 contact;
    Obj *child;
    s16 dx;
    s16 dy;
    s16 side;

    switch (obj->unk5) {
    case 0:
        func_80022E44(obj);
        obj->y.h.i -= 4;
        if (!obj->unk1) {
            obj->unk20 = 30;
            obj->unk5++;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            Obj *effect;

            obj->unk5++;
            obj->unk24 = D_80129350;
            func_800229FC(obj);
            obj->unk80 = 0x480;
            /* Scalar stores preserve the camera reloads before the angle calculation. */
            *(s16 *)((u8 *)obj->unk40 + 2) = D_1F800176 + D_80125A24[func_80022570() & 7];
            *(s16 *)((u8 *)obj + 0x16) = D_1F80017A[0] - 240;
            *(s16 *)((u8 *)obj->unk44 + 2) = D_1F800172;
            obj->unk38 = func_80023168((s16)(D_1F80016A - obj->unk40->h.i),
                                       (s16)(D_1F80016E - obj->y.h.i));
            obj->unk8C = (obj->unk38 + 64) & 0xFF;
            obj->unk38 = *(u8 *)&obj->unk38;
            effect = func_80018354();
            if (effect) {
                effect->unk0 = 2;
                effect->unk2 = 0x4B;
                effect->unkF = obj->unkF - 4;
                effect->unkA = 10;
                effect->unk3 = 0;
                effect->unkC = 0;
                effect->unkA5 = 0;
                effect->unkA6 = 0;
                effect->unkA7 = 0;
                effect->unk7C = 80;
                effect->unk8C = obj->unk8C;
                effect->x.h.i = obj->x.h.i;
                effect->y.h.i = obj->y.h.i - 10;
                effect->z.h.i = obj->z.h.i;
                obj->unk94 = effect;
            }
            obj->unk0 = 1;
        }
        break;
    case 2:
        func_80022E44(obj);
        dx = (obj->unk80 * D_8007DB88[obj->unk38]) >> 12;
        dy = (obj->unk80 * D_8007D788[obj->unk38]) >> 12;
        child = obj->unk94;
        obj->unk40->w += dx << 8;
        obj->y.w += dy << 8;
        child->unk40->h.i = obj->unk40->h.i;
        child->y.h.i = obj->y.h.i - 10;
        side = 2;
        if (((obj->unk38 - 64) & 255) > 128) {
            side = 1;
        }
        hit = func_80044694(obj, obj->unk40->h.i, obj->y.h.i);

        if (hit && side == hit && !*(s16 *)&D_1F800284) {
            contact = side + 1;
        } else if (func_80045310(obj, obj->unk40->h.i, obj->y.h.i) && !*(s16 *)&D_1F800284) {
            contact = 1;
        } else {
            contact = 0;
        }
        if ((obj->unk69 = contact) != 0) {
            obj->unk0 = 2;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
        } else {
#ifdef VERSION_EU
            if (obj->y.h.i > ((X14CameraBounds *)&D_800A38E4)->bottom + 160) {
#else
            if (obj->y.h.i > ((X14CameraBounds *)&D_800A38E4)->bottom + 152) {
#endif
                goto remove;
            }
            if (obj->unk40->h.i < D_800A38E4 - 158) {
                outside = 1;
            } else if (obj->unk40->h.i > D_800A38E6 + 158) {
                outside = 1;
            } else {
#ifdef VERSION_EU
                outside = obj->y.h.i > D_800A38EA + 128;
#else
                outside = obj->y.h.i > D_800A38EA + 120;
#endif
            }
            if (!outside) {
                break;
            }
remove:
            obj->unk0 = 2;
            obj->unk4 = 3;
            child->unk4 = 3;
        }
        break;
    }
}

extern u8 D_80125A34[][2];
extern void *D_8012934C[];

/* Initialize type 0x4B and dispatch its sprite, falling and fragment variants. */
void func_801234A0(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u8 *bounds = D_80125A34[obj->unk3];

        obj->unk4++;
        obj->unk6C = bounds[0];
        obj->unk6E = obj->unk6C * 2;
        obj->unk70 = bounds[1];
        obj->unk72 = obj->unk70 * 2;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        if (obj->unkC == 1) {
            obj->unkD = 0;
            /* Keep the timer clear ahead of the area lookup. */
            *(s16 *)((u8 *)obj + 0x22) = 0;
            func_8001FFE8(D_8009BCCA == 7 ? 242 : 218);
            obj->unk22++;
        } else {
            obj->unkD = 128;
        }
        obj->unk3C = D_1F8002DC[0];
        obj->unk24 = D_8012934C[obj->unkC];
        func_800229FC(obj);
        break;
    }
    case 1:
        switch (obj->unk3) {
        case 0:
            if (D_8009BCAA == 1) {
                func_80022E44(obj);
                break;
            }
            func_80022E44(obj);
            func_80022A50(obj);
            break;
        case 1:
            if (D_8009BCAA == 1) {
                func_80022E44(obj);
                break;
            }
            if (!(obj->unk22 & 63)) {
                func_8001FFE8(D_8009BCCA == 7 ? 242 : 218);
            }
            obj->unk22++;
            func_801230A8(obj);
            break;
        case 2:
            func_80122DF0(obj);
            break;
        }
        break;
    case 2:
        if (!obj->unk3) {
            func_80022E44(obj);
            if (!D_8009BCAA) {
                func_80022A50(obj);
                obj->unk7C -= 4;
                if (obj->unk7C <= 0) {
                    obj->unk7C = 0;
                    obj->unk4++;
                }
            }
        } else if (obj->unk3 != 1) {
            obj->unk4++;
        } else {
            obj->unk4++;
            obj->unk94->unk4 = 2;
            func_80122A74(obj);
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn type 0x4F beside the parent and set its direction. */
s32 func_80123760(Obj *obj, u8 angle) {
    Obj *child = func_80018354();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->unk0 = 1;
        child->unk2 = 0x4F;
        child->unk3 = 0;
        child->unkC = 0;
        if (obj->unk2E & 1) {
            child->x.w = (u32)(obj->x.h.i - 16) << 16;
        } else {
            child->x.w = (u32)(obj->x.h.i + 16) << 16;
        }
        child->y.w = (u32)(obj->y.h.i - 4) << 16;
        z = (u32)obj->z.h.i << 16;
        child->z.w = z;
        child->unk8C = angle;
    }
    return z;
}

s16 func_80044620(u8 *, s16, s16);
extern void *D_80129398;

/* Accelerate along the starting angle and emit effects at random intervals. */
void func_80123814(Obj *obj) {
    u8 state = obj->unk4;
    s16 dx;
    s16 dy;
    s16 variant;

    switch (state) {
    case 0: {
        void *animation;

        obj->unk4 = state + 1;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unkF = -9;
        obj->unkA = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk1E = 1;
        obj->unk2E = 1;
        obj->unkD = 0;
        obj->unk3C = D_1F8002DC[0];
        animation = D_80129398;
        *(s16 *)&obj->unkAC = 0;
        obj->unk24 = animation;
        func_800229FC(obj);
        break;
    }
    case 1:
        if (D_8009BCAA == 1) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk80 = 128;
            obj->unk7C = 8;
            obj->unk5++;
            if (D_8009BCCA != 7) {
                func_801163EC(obj, 1);
            }
            obj->unk20 = 6;
            break;
        case 1:
            if (--obj->unk20 == -1) {
                obj->unk20 = (func_80022570() & 3) + 6;
                variant = func_80022570() & 3;
                if (!variant) {
                    variant = 2;
                }
                if (D_8009BCCA != 7) {
                    func_801163EC(obj, variant);
                }
            }
            dx = (obj->unk80 * D_8007DB88[obj->unk8C]) >> 12;
            dy = (obj->unk80 * D_8007D988[obj->unk8C]) >> 12;
            obj->unk40->w += dx << 8;
            obj->y.w += dy << 8;
            obj->unk80 += obj->unk7C;
            if (obj->unk80 > 0x300) {
                obj->unk80 = 0x300;
            }
            if (obj->unk80 > 0x140) {
                obj->unk7C = 16;
            }
            if (func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
            } else {
                s16 outside;

                if (obj->unk40->h.i < D_800A38E4 - 160) {
                    outside = 1;
                } else if (obj->unk40->h.i > D_800A38E6 + 160) {
                    outside = 1;
#ifdef VERSION_EU
                } else if (obj->y.h.i > D_800A38EA + 128) {
                    outside = 1;
                } else {
                    outside = obj->y.h.i < D_800A38E8 - 128;
                }
#else
                } else if (obj->y.h.i > D_800A38EA + 120) {
                    outside = 1;
                } else {
                    outside = obj->y.h.i < D_800A38E8 - 120;
                }
#endif
                if (outside) {
                    obj->unk0 = 2;
                    obj->unk4 = 3;
                }
            }
            break;
        }
        func_80022A50(obj);
        break;
    case 2:
        func_801163EC(obj, 0);
        obj->unk4++;
        func_80022E44(obj);
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn type 0x50 beside the parent and set its direction. */
s32 func_80123B8C(Obj *obj, u8 mode, u8 index) {
    Obj *child = func_80018354();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 facing asm("v0") = (s32)child;

    if (child) {
        child->unk0 = 1;
        child->unk2 = 0x50;
        child->unk3 = mode;
        child->unkC = 0;
        child->unkB4 = index;
        if (obj->unk2E & 1) {
            child->x.w = (u32)(obj->x.h.i - 32) << 16;
        } else {
            child->x.w = (u32)(obj->x.h.i + 32) << 16;
        }
        child->y.w = (u32)(obj->y.h.i - 4) << 16;
        child->z.w = (u32)obj->z.h.i << 16;
        facing = obj->unk2E & 1;
        child->unk2E = facing;
    }
    return facing;
}

/* Clamp at the outer bounds or probe eight units in the direction of travel. */
s32 func_80123C60(Obj *obj) {
    s32 offset;
    s32 facing;

    if (obj->unk80 < 0) {
        offset = -8;
        facing = 1;
        if (obj->unk40->h.i < D_800A38E4 - 152) {
            obj->unk40->h.i = D_800A38E4 - 152;
            return 1;
        }
    } else {
        offset = 8;
        facing = 0;
        if (obj->unk40->h.i > D_800A38E6 + 152) {
            obj->unk40->h.i = D_800A38E6 + 152;
            return 1;
        }
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing) != 0;
}

extern u8 D_80125A3C[], D_80125A4C[];

/* Choose a random entry from the near or far table, or zero outside both. */
s32 func_80123D14(Obj *arg) {
    /* Keep the object in a0 and both widths in a1 across the range tests.
       Reuse v0 for the second horizontal delta and each test result. */
    register Obj *obj asm("a0") = arg;
    register s32 inside asm("v0");
    register s32 width asm("a1");

    width = 128;
    if ((u16)(obj->unk40->h.i - D_1F80016A + 64) > width) {
        inside = 0;
    } else {
        inside = (u16)(obj->y.h.i - D_1F80016E + 64) <= width;
    }
    if (inside) {
        return D_80125A3C[func_80022570() & 15];
    }
    width = 256;
    inside = (u16)(obj->unk40->h.i - D_1F80016A + 128);
    if (inside > width) {
        inside = 0;
    } else {
        inside = (u16)(obj->y.h.i - D_1F80016E + 128) <= width;
    }
    {
        /* A separate final test lets GCC clear v0 on the exit branch. */
        s32 inOuterRange = inside;

        if (!inOuterRange) {
            return 0;
        }
        return D_80125A4C[func_80022570() & 15];
    }
}

extern s16 D_80125A5C[][2];

/* Launch the object, roll along slopes and slow it when it leaves the floor. */
void func_80123E14(Obj *obj) {
    s32 floorHit;
    s16 *speed;
    /* Keep the table base separate from the selected speed row. */
    register s16 (*table)[2] asm("v1");
    register u8 phase asm("a0");

    switch (obj->unk5) {
    case 0:
        table = D_80125A5C;
        speed = table[obj->unkB4];
        phase = obj->unk5;
        obj->unk5 = phase + 1;
        obj->unk80 = speed[0];
        obj->unk82 = speed[1];
        if (obj->unk2E) {
            obj->unk80 = -obj->unk80;
        }
        break;
    case 1:
        obj->x.w += obj->unk80 << 8;
        if (func_80123C60(obj)) {
            obj->unk80 = 0;
        }
        obj->unk82 += 32;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > 0) {
            obj->unk69 = 0;
            obj->unk9C = 2;
            obj->unk5++;
        }
        break;
    case 4:
        if (obj->unk80 < 0) {
            obj->unk80 += 48;
            if (obj->unk80 >= 0) {
                obj->unk80 = 0;
            }
        } else {
            obj->unk80 -= 48;
            if (obj->unk80 <= 0) {
                obj->unk80 = 0;
            }
        }
        /* fall through */
    case 2:
        obj->x.w += obj->unk80 << 8;
        if (func_80123C60(obj)) {
            obj->unk80 = 0;
        }
        obj->unk82 += 32;
        if (obj->unk82 > 0x500) {
            obj->unk82 = 0x500;
        }
        obj->y.w += obj->unk82 << 8;
        obj->unkB2 = 0;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 10)) {
            s16 flags = D_1F800284;
            s16 slope = D_1F80027E;

            *(s16 *)obj->padAE = flags;
            obj->unkB2 = slope;
            floorHit = 1;
        } else {
            if (!func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i, 1)) {
                func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i, 0);
            }
            floorHit = 0;
        }
        if (floorHit) {
            if (*(s16 *)obj->padAE != 1 && !func_80123D14(obj) && D_8009BCCA != 7) {
                obj->unk5 = 3;
                obj->unk80 = 0;
                obj->unk82 = 0;
            } else {
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    case 3:
        obj->y.h.i += 3;
        obj->unkB2 = 0;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 10)) {
            s16 flags = D_1F800284;
            s16 slope = D_1F80027E;

            *(s16 *)obj->padAE = flags;
            obj->unkB2 = slope;
            floorHit = 1;
        } else {
            if (!func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i, 1)) {
                func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i, 0);
            }
            floorHit = 0;
        }
        if (floorHit) {
            if (obj->unkB2 != 0) {
                if (obj->unkB2 > 0) {
                    obj->unk80 += 56;
                    if (obj->unk80 > 1024) {
                        obj->unk80 = 1024;
                    }
                } else {
                    obj->unk80 -= 56;
                    if (obj->unk80 < -1024) {
                        obj->unk80 = -1024;
                    }
                }
            }
            obj->x.w += obj->unk80 << 8;
            if (func_80123C60(obj)) {
                obj->unk80 = 0;
            }
        } else {
            obj->unk5 = 4;
            obj->y.h.i -= 3;
        }
        break;
    }
    if (obj->unk80 < 0) {
        obj->unk8C += 16;
    } else {
        obj->unk8C -= 16;
    }
    obj->unk8C = *(u8 *)&obj->unk8C;
}

extern s16 D_80125A6C[][4], D_80125A9C[][4];

/* Animate the two variants, then expand them for a fixed time before release. */
void func_8012426C(Obj *obj) {
    u32 level;

    switch (obj->unk5) {
    case 0:
        if (obj->unkC) {
            {
                /* Reuse v0 for the first bound so v1 can advance through the row. */
                register u32 offset __asm__("v0") = 0;
                register s16 *row __asm__("v1") = (s16 *)(offset + (u8 *)D_80125A9C);
                register s16 first __asm__("v0") = *row++;

                obj->unk6C = first;
                obj->unk6E = *row++;
                obj->unk70 = *row++;
                obj->unk72 = *row;
            }
        }
        func_8001FFE8(D_8009BCCA == 7 ? 244 : 228);
        obj->unk5++;
        /* Fall through. */
    case 1:
        if (obj->unkC) {
            obj->unk1 = 0;
            obj->y.h.i--;
        } else {
            {
                /* Reuse v0 for the first bound so v1 can advance through the row. */
                register u32 offset __asm__("v0") = ((u16 *)obj->unk24)[1] * sizeof(*D_80125A6C);
                register s16 *row __asm__("v1") = (s16 *)(offset + (u8 *)D_80125A6C);
                register s16 first __asm__("v0") = *row++;

                obj->unk6C = first;
                obj->unk6E = *row++;
                obj->unk70 = *row++;
                obj->unk72 = *row;
            }
            obj->unk1 = 1;
        }
        if (func_80022A50(obj)) {
            obj->unk20 = 60;
            obj->unk5++;
        }
        break;
    case 2:
        if (obj->unkC) {
            level = obj->unkA5 + 4;
            obj->unk1 = 1;
            obj->y.h.i--;
            obj->unk24 = NULL;
            if (level > 255) {
                *(s8 *)&obj->unkA5 = -1;
            } else {
                obj->unkA5 = level;
            }
            {
                /* Reuse v0 for the first bound so v1 can advance through the row. */
                register u32 offset __asm__("v0") = (obj->unkA5 >> 4) * sizeof(*D_80125A9C);
                register s16 *row __asm__("v1") = (s16 *)(offset + (u8 *)D_80125A9C);
                register s16 first __asm__("v0") = *row++;

                obj->unk6C = first;
                obj->unk6E = *row++;
                obj->unk70 = *row++;
                obj->unk72 = *row;
            }
        } else {
            obj->unk0 = 2;
            obj->unk1 = 1;
            if ((obj->unk7C -= 2) <= 0) {
                obj->unk7C = 0;
            }
            level = obj->unkA5 + 4;
            if (level > 255) {
                *(s8 *)&obj->unkA5 = -1;
            } else {
                obj->unkA5 = level;
            }
            obj->unkA6 = obj->unkA5;
        }
        if (--obj->unk20 == -1) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_801293AC[];

/* Dispatch the type 0x50 animation, rolling object and paired effects. */
void func_801244F8(Obj *obj) {
    /* Keep the next state live across the second allocation. */
    s32 next;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            obj->unk0 = 1;
            obj->unk6C = 16;
            obj->unk6E = 32;
            obj->unk70 = 16;
            obj->unk72 = 32;
            obj->unkA = 0;
            obj->unkD = 128;
            break;
        case 1:
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 10;
            obj->unk72 = 20;
            obj->unkA = 2;
            obj->unkD = 0;
            break;
        case 2:
            obj->unk0 = 1;
            obj->unk6C = 16;
            obj->unk6E = 24;
            obj->unk70 = 4;
            obj->unk72 = 8;
            obj->unkA = 10;
            obj->unk7C = 192;
            obj->unkA5 = 0;
            obj->unkA6 = 0;
            obj->unkA7 = 0;
            obj->unkD = 128;
            break;
        }
        obj->unkF = -12;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk1E = 1;
        obj->unk4++;
        obj->unk3C = D_1F8002DC[0];
        obj->unk24 = D_801293AC[obj->unk3];
        func_800229FC(obj);
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            if (D_8009BCAA != 1 && func_80022A50(obj)) {
                obj->y.h.i += 8;
                {
                    u8 subtype = 2;
                    Obj *child = func_80018354();

                    if (child) {
                        child->unk0 = 2;
                        child->unk2 = 0x50;
                        child->unk3 = subtype;
                        child->unkC = 0;
                        child->x.w = obj->x.h.i << 16;
                        child->y.w = obj->y.h.i << 16;
                        child->z.w = obj->z.h.i << 16;
                        child->unk2E = obj->unk2E & 1;
                    }
                }
                next = 3;
                {
                    u8 subtype = 2;
                    Obj *child = func_80018354();

                    if (child) {
                        child->unk0 = 2;
                        child->unk2 = 0x50;
                        child->unk3 = subtype;
                        child->unkC = 1;
                        child->x.w = obj->x.h.i << 16;
                        child->y.w = obj->y.h.i << 16;
                        child->z.w = obj->z.h.i << 16;
                        child->unk2E = obj->unk2E & 1;
                    }
                }
                obj->y.h.i -= 8;
                obj->unk4 = next;
            }
            func_80022E44(obj);
            break;
        case 1:
            if (D_8009BCAA != 1) {
                func_80123E14(obj);
            }
            func_80022E44(obj);
            break;
        case 2:
            if (D_8009BCAA == 1) {
                if (obj->unk1 == 1) {
                    func_80022E44(obj);
                }
                break;
            }
            func_8012426C(obj);
            if (obj->unk1 == 1) {
                func_80022E44(obj);
            }
            break;
        }
        break;
    case 2:
        if (D_8009BCAA == 1) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        if (obj->unk3 == 1) {
            {
                u8 subtype = 0;
                Obj *child = func_80018354();

                if (child) {
                    child->unk0 = 2;
                    child->unk2 = 0x50;
                    child->unk3 = subtype;
                    child->unkC = 0;
                    child->x.w = obj->x.h.i << 16;
                    child->y.w = obj->y.h.i << 16;
                    child->z.w = obj->z.h.i << 16;
                    child->unk2E = obj->unk2E & 1;
                }
            }
            obj->unk4++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
