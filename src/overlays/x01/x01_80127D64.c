#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80127D64);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_801288C0);

extern void *D_8013EFFC;
void func_80127448(Obj *obj);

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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_801290E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_801295C8);

extern void *D_8013F000;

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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80129ACC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_80129E9C);


/* NONMATCHING notes: initial facing mask and state increment scheduled differently, 12/84 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80127D64", func_8012A4BC);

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
