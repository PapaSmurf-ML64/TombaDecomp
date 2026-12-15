#include "common.h"

void func_80127448(Obj *obj);
extern void *D_8013EFEC, *D_8013F018;
extern u8 D_800771FC[];
extern u8 D_8013BB00[];

/* NONMATCHING notes: state and facing updates scheduled in reverse order, 4/727 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80127D64);

/* Detect a wall in the direction of travel or a flagged contact. */
static inline s32 checkWall(Obj *obj) {
    s16 *data = (s16 *)&obj->unkB4;
    s32 facing;
    s16 offset;

    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        data[3] = 1;
        return 1;
    }
    facing = obj->unk2E & 1;
    offset = 16;
    if ((u16)facing) {
        offset = -16;
    }
    if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
        data[3] = 0;
        return 1;
    }
    return 0;
}

extern void *D_8013EFFC, *D_8013EFF4;

/* Face the target and begin moving along the ceiling. */
static inline void finishCeilingTurn(Obj *obj) {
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
        checkWall(obj);
        break;
    case 8:
        obj->unk8C += 2;
        delta = obj->unk8C - (u16)obj->unkB2;
        if ((delta & 255u) < 128u) {
            finishCeilingTurn(obj);
        }
        break;
    case 9:
        obj->unk8C -= 2;
        delta = obj->unk8C - (u16)obj->unkB2;
        if ((delta & 255u) > 128u) {
            finishCeilingTurn(obj);
        }
        break;
    }
}

/* Apply gravity and record contact or a ground hit and slope. */
static inline s32 fallAndLand(Obj *obj) {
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
        return 1;
    } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk69 = 0;
        slope = D_1F80027E;
        obj->unkB2 = slope;
        *(s16 *)((u8 *)obj + 0xAE) = D_1F800284;
        obj->unkBA = 0;
        obj->unk8C = (-slope * 4) & 255;
        return 1;
    }
    return 0;
}

/* Rotate upright while falling and change state on landing or a scripted hit. */
void func_80128E64(Obj *obj) {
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
        if (fallAndLand(obj)) {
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

/* Turn onto the wall and select a direction from the target height. */
static inline void beginWallMove(Obj *obj, s16 *data, s32 angle) {
    obj->unk8C = angle;
    obj->unk5 = 2;
    obj->unk6 = 2;
    obj->unk9C = 0;
    if (angle == 64) {
        data[4] = 0;
    }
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
    if (angle != 64) {
        data[4] = 0;
    }
    /* Write the movement table before reading the animation. */
    *(void **)((u8 *)obj + 0x28) = D_800771FC;
    *(s16 *)&obj->unkAC = 1;
    obj->unk24 = D_8013EFEC;
    func_800229FC(obj);
}

/* Travel toward the target and turn when a ceiling or wall is detected. */
void func_801290E4(Obj *obj) {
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
        if (checkWall(obj)) {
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
            beginWallMove(obj, data, 64);
        }
        break;
    case 3:
        obj->unk8C = (obj->unk8C - 2) & 255;
        if (obj->unk8C < 192) {
            beginWallMove(obj, data, 192);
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
        if (fallAndLand(obj)) {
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

/* Offset the movement angle by half a turn when facing is zero. */
static inline void stepAtAngle(Obj *obj) {
    u16 angle = obj->unk8C;
    s16 speed = *(s16 *)obj->unk28;

    if (!obj->unk2E) {
        angle += 128;
    }
    angle &= 255;
    obj->unk40->w += (D_8007DB88[angle] * speed) >> 4;
    obj->y.w += (D_8007D788[angle] * speed) >> 4;
}

/* Follow the ceiling until a wall, gap or timeout changes the movement mode. */
void func_80129ACC(Obj *obj) {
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
            stepAtAngle(obj);
            obj->y.h.i -= 2;
        } else {
            func_80022684(obj);
            obj->y.h.i -= 3;
        }
        if (checkWall(obj)) {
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

/* NONMATCHING notes: launch facing and recovery timer scheduling, 17/392 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80129E9C);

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

/* NONMATCHING notes: initial bounds and final rotation scheduling, 31/529 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_8012A60C);

extern u8 D_8013BB38[][4];

/* Read the current animation frame bounds and reset its duration. */
static inline void loadFrameBounds(Obj *obj) {
    u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

    obj->unk6C = *box++;
    obj->unk6E = *box++;
    obj->unk70 = *box++;
    obj->unk72 = *box;
    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
}

/* Advance the animation and report a repeat or a flagged frame transition. */
s32 func_8012AE50(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            loadFrameBounds(obj);
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            loadFrameBounds(obj);
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            loadFrameBounds(obj);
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
        loadFrameBounds(obj);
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
        loadFrameBounds(obj);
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
