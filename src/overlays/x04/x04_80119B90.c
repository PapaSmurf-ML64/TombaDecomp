#include "common.h"
#include "agentS_obj.h"


extern Pair16 D_800771FC[];
extern void *D_80134024[];

/* Move the effect through three rising phases, resetting its scale at each transition. */
void func_80119B90(Obj *obj) {
    s16 speed;

    switch (obj->unk5) {
    case 0:
        obj->unk28 = D_800771FC;
        obj->unk82 = 256;
        obj->unk7E = 4;
        obj->unk64 = 0x1000;
        obj->unk20 = 32;
        obj->unk5++;
        /* fall through */
    case 1:
        func_80022618(obj, obj->unk2E);
        obj->y.w -= obj->unk82 * 256;
        obj->unk64 += 32;
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk5++;
        obj->unk24 = D_80134024[1];
        obj->unk64 = 0x1000;
        obj->unk20 = 64;
        /* fall through */
    case 3:
        func_80022618(obj, obj->unk2E);
        obj->y.w -= obj->unk82 * 256;
        speed = obj->unk82;
        if (speed > 0x4000) {
            obj->unk82 = speed - obj->unk7E;
        }
        obj->unk64 += 32;
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 4:
        obj->unk28 = D_80077214;
        obj->unk5++;
        obj->unk24 = D_80134024[2];
        obj->unk64 = 0x1000;
        obj->unk20 = 160;
        /* fall through */
    case 5:
        func_80022618(obj, obj->unk2E);
        obj->y.w -= 0x4000;
        obj->unk64 += 32;
        if (--obj->unk20 == -1) {
            obj->unk4 = 3;
        }
        break;
    }
}

void func_8011DF28(Obj *obj);

/* Spawn the rising effect every 64 ticks or update and release an existing effect. */
void func_80119D8C(Obj *obj) {
    Obj *effect;
    u32 model;
    void *animation;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            if (!(D_1F8001F8 & 63)) {
                effect = func_800183E4();
                if (effect != NULL) {
                    effect->unk0 = 1;
                    effect->unk2 = 0x2A;
                    effect->unk3 = 1;
                    effect->unkC = 0;
                    effect->unk2E = 1;
                    effect->unk1E = 8;
                    effect->unkD = 0x80;
                    model = D_1F8002D4[0];
                    animation = D_80134024[0];
                    effect->unkA = 1;
                    effect->unk3C = model;
                    effect->unk24 = animation;
                    effect->unk40->w = obj->unk40->w;
                    effect->y.w = obj->y.w + 0x100000;
                    effect->unk44->w = obj->unk44->w;
                }
            }
            break;
        case 1:
            obj->unk4++;
            obj->unk5 = 0;
            break;
        }
        break;
    case 1:
        func_8011DF28(obj);
        func_80119B90(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_80134030[];

/* Set up the effect, optionally play the area sound and delay its animation. */
void func_80119EF0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            obj->unk1E = 9;
            obj->unkD = 0x80;
            obj->unk3C = D_1F8002D4[0];
            obj->unk24 = D_80134030[obj->unk3];
            func_800229FC(obj);
            obj->unk20 = func_80022570() & 3;
            if ((obj->unk2E >> 1) & 1) {
                if (D_8009BCCA < 4) {
                    func_8001FFE8(0x7D);
                } else {
                    func_8001FFE8(0x85);
                }
            }
            break;
        case 1:
            if (--obj->unk20 == -1) {
                obj->unk4++;
                obj->unk5 = 0;
            }
            break;
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801340D4;

/* Wait for progress or shrink the sprite until its timer expires. */
void func_8011A074(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        if (obj->unk3 == 0) {
            obj->unk1E = 1;
            obj->unkF = 2;
        } else {
            obj->unk1E = 17;
            obj->unkA = 1;
            obj->unk64 = 0x1400;
            obj->unkF = -12;
        }
        obj->unk20 = 2;
        obj->unkD = 0x80;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_801340D4;
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 == 0) {
            if (D_8009C263 >= 23) {
                obj->unk4++;
            }
        } else {
            obj->unk64 -= 24;
            if (--obj->unk22 == -1) {
                obj->unk4 = 3;
            }
        }
        if (func_80022E44(obj)) {
            func_80022B34(obj);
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

extern void *D_8013406C[];

/* Set the animation and refresh the timer for nonzero subtypes. */
void func_8011A1EC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 model;
        s32 subtype;

        obj->unk4 = state + 1;
        obj->unk1E = 9;
        obj->unkD = 0;
        model = D_1F8002C8[3];
        subtype = obj->unk3;
        obj->unk3C = model;
        if (subtype == 0) {
            obj->unk24 = D_8013406C[0];
        } else {
            obj->unk24 = D_8013406C[subtype];
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        if (obj->unk3 != 0) {
            s32 substate = obj->unk5;

            if (substate != state && substate < 2 && substate == 0) {
                obj->unk20 = 26;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Test the camera range, choose a rotation phase and update the angle. */
s32 func_8011A2F8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if ((u16)(obj->unk40->h.i - D_1F80016A + 48) < 73 &&
            (u16)(obj->y.h.i - D_1F80016E + 32) < 65) {
            if (D_800A543A == 1) {
                return 1;
            }
            if (D_800A543A == 2) {
                obj->unk7E = 0;
                obj->unk6++;
                return 2;
            }
            if (!D_8009BCA2 && D_8009C618 < 3) {
                obj->unk6 = 3;
                obj->unk7E = 0xA00;
                obj->unk88 += 0xA00;
                return 2;
            }
        }
        break;
    case 1:
        obj->unk88 = (obj->unk88 - 32) & 0xFFF;
        obj->unk7E = (obj->unk7E - 32) & 0xFFF;
        if (obj->unk7E <= 0xA00) {
            obj->unk6++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->unk88 = (obj->unk88 + 32) & 0xFFF;
        obj->unk7E = (obj->unk7E + 32) & 0xFFF;
        if (obj->unk7E == 0) {
            obj->unk6++;
        }
        break;
    case 4:
        if (D_8009BCA2) {
            obj->unk6 = 0;
        }
        break;
    }
    return 0;
}

/* Follow the parent state and rotate forward or back in 32-unit steps. */
void func_8011A488(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6 = obj->unk90->unk6;
        if (obj->unk6 == 3) {
            obj->unk7E = 0x600;
            obj->unk88 += 0x600;
        }
        break;
    case 1:
        obj->unk88 = (obj->unk88 + 32) & 0xFFF;
        obj->unk7E = (obj->unk7E + 32) & 0xFFF;
        if (obj->unk7E >= 0x600) {
            obj->unk6++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->unk88 = (obj->unk88 - 32) & 0xFFF;
        obj->unk7E = (obj->unk7E - 32) & 0xFFF;
        if (obj->unk7E == 0) {
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk6 = obj->unk90->unk6;
        break;
    }
}

/* Use the subtype-specific trigger range and slide 32 units in either direction. */
s32 func_8011A568(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk3 == 12) {
            if ((u16)(obj->unk40->h.i - D_1F80016A + 64) >= 97 ||
                (u16)(obj->y.h.i - D_1F80016E + 48) >= 97) {
                return 0;
            }
        } else if ((u16)(obj->unk40->h.i - D_1F80016A + 48) >= 73 ||
                   (u16)(obj->y.h.i - D_1F80016E + 32) >= 65) {
            return 0;
        }
        if (D_800A543A == 1) {
            return 1;
        }
        if (D_800A543A == 2) {
            obj->unk30 = 0;
            obj->unk6++;
            return 2;
        }
        if (!D_8009BCA2 && D_8009C618 < 3) {
            obj->unk6 = 3;
            obj->unk30 = 0;
            obj->unk40->h.i -= 32;
            return 2;
        }
        break;
    case 1:
        obj->unk40->w -= 0x18000;
        obj->unk30 -= 0x18000;
        if ((obj->unk30 >> 16) <= -32) {
            obj->unk6++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->unk40->w += 0x18000;
        obj->unk30 += 0x18000;
        if ((obj->unk30 >> 16) >= 32) {
            obj->unk6++;
        }
        break;
    case 4:
        if (D_8009BCA2) {
            obj->unk6 = 0;
        }
        break;
    }
    return 0;
}

extern u8 D_800A38BD;

static inline void moveOut(Obj *obj, s32 step, s32 distance) {
    obj->unk44->h.i += step;
    if (++obj->unk38 >= distance) {
        obj->unk20 = 60 - distance;
        obj->unk5++;
    }
}

static inline void moveBack(Obj *obj, s32 step) {
    obj->unk44->h.i += step;
    if (--obj->unk38 <= 0) {
        obj->unk5++;
    }
}

/* Move along the second axis, wait and return when the subtype trigger is active. */
void func_8011A788(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk3 == 23) {
            if (D_800A38BD == 6 || D_800A38BD == 13) {
                obj->unk38 = 0;
                obj->unk5++;
            }
        } else if (D_800A38BD == 9 || D_800A38BD == 10) {
            obj->unk38 = 0;
            obj->unk5++;
        }
        break;
    case 1:
        switch (obj->unkC) {
        case 0:
            moveOut(obj, -1, 30);
            break;
        case 1:
            moveOut(obj, -1, 20);
            break;
        case 2:
            moveOut(obj, -1, 10);
            break;
        case 6:
            moveOut(obj, 1, 10);
            break;
        case 5:
            moveOut(obj, 1, 20);
            break;
        case 4:
            moveOut(obj, 1, 30);
            break;
        case 3:
        case 7:
            break;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 3:
        switch (obj->unkC) {
        case 2:
            moveBack(obj, 1);
            break;
        case 1:
            moveBack(obj, 1);
            break;
        case 0:
            moveBack(obj, 1);
            break;
        case 4:
        case 5:
        case 6:
            moveBack(obj, -1);
            break;
        case 3:
        case 7:
            break;
        }
        break;
    case 4:
        if (obj->unk3 == 23) {
            if (D_800A38BD != 6 && D_800A38BD != 13) {
                obj->unk5 = 0;
            }
        } else if (D_800A38BD != 9 && D_800A38BD != 10) {
            obj->unk5 = 0;
        }
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011AB14);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011B260);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011B508);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011B890);

/* Set the initial rotation and gate drawing by subtype, area and camera position. */
void func_8011BA58(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        switch (obj->unk3) {
        case 0:
            break;
        case 1:
            obj->unk84 = 0;
            obj->unk88 = 0xC00;
            obj->unk8C = 0;
            break;
        case 2:
            obj->unk84 = 0;
            obj->unk88 = 0x800;
            obj->unk8C = 0;
            break;
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            if (!D_8009C10A && D_8009BCCA == 1) {
                break;
            }
            if (D_1F800172 == 810 && D_1F80016A < 146) {
                D_800A53D8[1] = 146;
            }
            goto draw;
        case 1:
            if (D_8009BCCA == 2 && D_1F800176 < 1110) {
                break;
            }
            /* fall through */
        case 2:
        draw:
            obj->unk1 = 1;
            func_80018C8C(obj);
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

extern void *D_8013408C;

/* Initialize the object, run its update, advance its state, or release it. */
void func_8011BBE0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile Obj *init = obj;
        s16 inset = 8;
        void *animation;
        s32 model;

        init->unk4 = state + 1;
        init->unkD = 0;
        animation = D_8013408C;
        init->unk1E = inset;
        init->unk2E = 1;
        init->unk24 = animation;
        model = D_1F8002C8[3];
        init->unk6C = 4;
        init->unk70 = 0xA0;
        init->unk6E = inset;
        init->unk72 = 0xC4;
        obj->unk3C = model;
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022C08(obj, 0x60);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011BCBC);

extern u8 D_8009BCA6, D_8009C279;

/* Run the timed transition and activate two linked objects at full scale. */
void func_8011BDD0(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->unk40)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk74 += 128;
        if (obj->unk74 > 4096) {
            child = obj->unk94;
            obj->unk74 = 4096;
            obj->unk20 = 30;
            obj->unk0 = 1;
            obj->unk6++;
            child->unk6A = 1;
            child = child->unk94;
            child->unk6A = 1;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A38BB = 6;
            D_8009C279 = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011BF60);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011C210);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011C608);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011C894);

typedef struct {
    s16 x, y, width, height;
} X04ImageRect;

extern u8 D_801301AC[], D_801301B4[], D_8012FFCC[];

/* Advance the timed image sequence and upload its next frame. */
void func_8011CB48(Obj *obj) {
    X04ImageRect rect;
    u8 frame;

    if (--obj->unk22 != -1) {
        return;
    }
    if (++obj->unk6B >= 7) {
        obj->unk6B = 0;
    }
    frame = obj->unk6B;
    obj->unk22 = D_801301AC[frame];
    rect.x = 208;
    rect.y = 480;
    rect.width = 16;
    rect.height = 5;
    LoadImage(&rect, D_8012FFCC + D_801301B4[frame] * 160);
}

extern Obj *D_8009E454;
extern u8 D_8009C13E;
void func_8012A638(Obj *parent);

/* Set the starting state and spawn an effect when progress permits. */
void func_8011CC08(Obj *obj) {
    s32 area = D_8009BCA0.unk2A;
    u8 *progress;
    s32 ready;
    u8 current;

    D_8009E454 = NULL;
    if (area == 2 && D_8009BCEA == area) {
        obj->unk4 = 5;
        obj->unk5 = 9;
    }
    progress = &D_8009C13E;
    current = *progress;
    ready = 1;
    if (current == ready) {
        func_8012A638(obj);
    }
    if (*progress == 0xFF && D_8009C13D == ready && D_8009C268 != 0 && D_8009C26C != 0) {
        func_8012A638(obj);
    }
}

/* Run the two timed animation phases and restore the initial rotation. */
static inline void runTimedAnimation(Obj *obj, s32 mode) {
    switch (obj->unk6) {
    case 0:
        if (mode == 2) {
            D_8009BCA7 = 1;
        }
        obj->unkB2 = 0;
        obj->unkA2 = 1;
        if (mode == 2) {
            func_800EDEBC(obj, 0x41);
            func_80020058(0x25, 40);
            obj->unkAB = 2;
        } else {
            func_800EDEBC(obj, 0x42);
            func_8001FFE8(0x20);
            obj->unkAB = 1;
        }
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 2:
        func_800EDD9C(obj);
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            if (mode == 2) {
                D_8009BCA0.unk7 = 0;
                obj->unk8C = D_80114638[obj->unkB0];
            }
            obj->unkB2 = 0;
            obj->unkAC = 0;
            obj->unkAB = 0;
            if (mode == 1) {
                obj->unk8C = D_80114638[obj->unkB0];
            }
            obj->unk4 = 1;
            obj->unk5 = 0x20;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Hold the event flag during animation 0x41. */
void func_8011CCE8(Obj *obj) {
    runTimedAnimation(obj, 2);
}

/* Run animation 0x42 without changing the event flag. */
void func_8011CE24(Obj *obj) {
    runTimedAnimation(obj, 1);
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011CF50);

extern u32 *D_8013A44C;
s16 func_80044620(u8 *, s16, s16);

static inline void spinAndMove(Obj *obj) {
    if (obj->unk2E & 1) {
        obj->unk8C = (u8)(obj->unk8C - 20);
    } else {
        obj->unk8C = (u8)(obj->unk8C + 20);
    }
    obj->y.w += obj->unk7E * 256;
}

/* Spin and accelerate a dropped object until ground contact. */
void func_8011D1A4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk2E & 2) {
            obj->unk7E = 512;
        } else {
            obj->unk7E = -512;
        }
        *(u8 **)((u8 *)obj + 0x28) = D_80077274;
        obj->unk24 = D_8013A44C;
        func_800229FC(obj);
        obj->unk5++;
        /* fall through */
    case 1:
        spinAndMove(obj);
        obj->unk7E += 80;
        if (obj->unk7E > 0) {
            obj->unk5++;
        }
        break;
    case 2:
        spinAndMove(obj);
        obj->unk7E += 32;
        if (func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    }
}

void func_800186E0(u8 *);

/* Initialize the container, update its fall and mark its subtype after opening. */
void func_8011D33C(Obj *obj) {
    u8 *flags;
    s32 value;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 16;
        obj->unk72 = 32;
        value = D_1F8002D4[0];
        obj->unkA = 2;
        obj->unk0 = 2;
        *(s16 *)((u8 *)obj + 0x1E) = 10;
        obj->unkD = 0;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        obj->unkA5 = 1;
        *(s32 *)((u8 *)obj + 0x3C) = value;
        obj->unk24 = D_8013A44C;
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_8011D1A4(obj);
        }
        break;
    case 2:
        if (func_80022E44(obj)) {
            func_8001FFE8(0x34);
            func_800E98A4((u8 *)obj, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            do { flags = &D_8009C616; } while (0);
            *flags |= 1 << obj->unk3;
            obj->unk4 = 3;
        }
        break;
    case 3:
        func_800186E0((u8 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011D498);

/* Spawn a type-7 effect at the supplied position and inherit its parent's timer. */
void func_8011D79C(Obj *parent, s16 *position, s32 variant) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 4;
        child->unk2 = 7;
        child->unk3 = variant;
        child->unkC = 0;
        child->unkF = -10;
        child->unk2E = 0;
        child->x.w = (u32)position[1] << 16;
        child->y.w = (u32)position[3] << 16;
        child->z.w = (u32)position[5] << 16;
        child->unk94 = parent;
        child->unkB4 = parent->unkB6;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011D844);

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80119B90", func_8011DA28);
