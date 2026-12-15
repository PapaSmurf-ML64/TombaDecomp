#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012B424);

extern Frame8 *D_8013CE64;
s32 func_8012AE50(Obj *obj);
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

/* Play the waiting animation for 90 ticks and switch to state 8. */
void func_8012BC24(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        /* Start the timer before advancing the animation state. */
        *(volatile s16 *)&obj->unk20 = 90;
        obj->unk9D = 0;
        *(s16 *)&obj->unkAC = 1;
        obj->unk7++;
        obj->unk24 = D_8013CE64;
        loadFrameBounds(obj);
        break;
    case 1:
        if (!--obj->unk20) {
            obj->unk7++;
        }
        func_8012AE50(obj);
        break;
    case 2:
        obj->unk6 = 8;
        obj->unk7 = 0;
        break;
    }
}

extern Frame8 *D_8013CE84;

/* Launch the object, then spin it while applying gravity. */
void func_8012BD40(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk0 = 2;
        /* Set velocity and the movement table before advancing the state. */
        *(volatile s16 *)&obj->unk82 = -1024;
        *(void *volatile *)&obj->unk28 = D_8007722C;
        *(s16 *)&obj->unkAC = 9;
        obj->unk6++;
        obj->unk24 = D_8013CE84;
        loadFrameBounds(obj);
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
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

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012BEB0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012C7E4);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012D2D0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012DE20);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012E2FC);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012E780);

void func_8012ECC0(Obj *obj);

/* Run the object update. */
void func_8012ECA0(Obj *obj) {
    func_8012ECC0(obj);
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_8012B424", func_8012ECC0);

/* The eight choices are in rodata despite the generated symbol name. */
typedef struct MoveChoices {
    u8 state[8];
} MoveChoices;

extern MoveChoices func_801155A8;
extern void *D_8013DAB8, *D_8013DAC4;

/* Choose between waiting and walking, turning at the ends of the range. */
void func_8012F284(Obj *obj) {
    MoveChoices choices = func_801155A8;
    s32 speed;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unk6++;
        /* fall through */
    case 1:
        switch (choices.state[func_80022570() & 7]) {
        case 0:
            obj->unk24 = D_8013DAB8;
            func_800229FC(obj);
            obj->unk20 = 30;
            obj->unk6 = 2;
            break;
        case 1:
            obj->unk24 = D_8013DAC4;
            func_800229FC(obj);
            obj->unk2E = func_80022570() & 1;
            speed = 512;
            if (obj->unk2E & 1) {
                speed = -512;
            }
            obj->unk7C = speed;
            obj->unk20 = 120;
            obj->unk6 = 3;
            break;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        if ((u32)((u16)obj->unk40->h.i - 1240) >= 209) {
            obj->unk2E ^= 1;
            obj->unk7C = -obj->unk7C;
            obj->unk40->w += obj->unk7C * 256;
        }
        /* fall through */
    case 2:
        if (--obj->unk20 <= 0) {
            obj->unk6 = 1;
        }
        break;
    }
}

/* Move left and bounce when the object contacts the ground. */
void func_8012F44C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        /* Set facing before looking up the animation. */
        *(volatile u16 *)&obj->unk2E = 1;
        obj->unk24 = D_8013DAC4;
        func_800229FC(obj);
        obj->unk7C = -512;
        obj->unk7E = -768;
        obj->unk0 = 2;
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 48;
        if (obj->unk7E > 0) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 48;
        if (obj->unk69 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + obj->unk72 - obj->unk70)) {
            obj->unk7E = -768;
            obj->unk6 = 1;
        }
        break;
    }
    if (!obj->unk1) {
        obj->unk4 = 3;
    }
}

/* Move down and record the ground angle on contact. */
static inline void sampleSlope(Obj *obj) {
    obj->y.h.i += 4;
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk84 = (-D_1F80027E * 4) & 255;
    }
}

/* Follow the ground until visible and advance when the camera passes. */
void func_8012F5D0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E = 1;
        sampleSlope(obj);
        /* Clear rotation and mode before advancing the state. */
        *(volatile s32 *)&obj->unk8C = 0;
        *(volatile s16 *)&obj->unkB0 = 0;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8013DAB8;
        func_800229FC(obj);
        /* fall through */
    case 1:
        sampleSlope(obj);
        if (obj->unk1) {
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk40->h.i < D_1F80016A) {
            obj->unk6 = 0;
            obj->unk2E = 0;
            obj->unk5++;
        }
        break;
    }
}

extern u8 D_8007725C[];

/* Follow the slope and distinguish a blocked path from a missing floor. */
void func_8012F758(Obj *obj) {
    s16 *work = (s16 *)&obj->unkB4;
    s16 facing;
    s32 offset;
    s32 ground;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 1;
        /* Install the movement table before the animation. */
        *(void *volatile *)&obj->unk28 = D_8007725C;
        *(s16 *)&obj->unkAC = 3;
        obj->unk24 = D_8013DAC4;
        func_800229FC(obj);
        obj->unkB6 = 0;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        func_80022644(obj);
        facing = obj->unk2E;
        offset = 16;
        if (facing & 1) {
            offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
            work[1] = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 0;
            break;
        }
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            ground = 1;
            obj->unk84 = (-D_1F80027E * 4) & 255;
        } else {
            ground = 0;
        }
        if (!ground) {
            work[1] = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 1;
        }
        obj->unk8C = obj->unk84;
        break;
    }
    if (obj->y.h.i < -1538 && obj->unk40->h.i < 1347) {
        obj->unk5 = 5;
        obj->unk6 = 0;
    }
}
