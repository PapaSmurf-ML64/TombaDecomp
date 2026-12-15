#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80124AC8);

extern void *D_801338C8, *D_801338DC;
extern u16 D_801303D0[];

/* Restart the animation on a timer and choose the next action by player distance. */
void func_80125714(Obj *obj) {
    s16 near;
    s32 trigger;
    s32 dy;

    switch (obj->unk7) {
    case 0:
        obj->unk20 = obj->unkB4 ? 160 : 200;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (!--obj->unk22) {
            /* Store the animation number before reading the table. */
            if (!obj->unkB4) {
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                obj->unk24 = D_801338C8;
                func_800229FC(obj);
                obj->unk22 = 50;
            } else {
                *(u16 *)((u8 *)obj + 0xAC) = 7;
                obj->unk24 = D_801338DC;
                func_800229FC(obj);
                obj->unk22 = 40;
            }
        }
        if (!--obj->unk20) {
            if (obj->unk44->h.i != D_800A53DC[1]) {
                trigger = 0;
            } else {
                near = 0;
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128 && (s16)(func_80022570() & 15) < 12) {
                    near = 1;
                } else if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (s16)(func_80022570() & 15) < 6) {
                    near = 1;
                }
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                trigger = near == 1 && (u16)dy < 248;
            }
            if (trigger) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unk7 = 0;
            } else {
                u16 action = D_801303D0[func_80022570() & 15];
                obj->unk7 = 0;
                obj->unk6 = action;
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80125938);

extern void *D_80133920;

/* Initialize the bounds or restart animation 24 in the active substates. */
void func_80125F00(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6C = 20;
        obj->unk6E = 40;
        obj->unk70 = 0;
        obj->unk72 = 20;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        func_80029734(2, 6);
        obj->unk6++;
        break;
    /* Explicit idle cases retain the eight-entry switch table. */
    case 1:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
    case 4:
    case 7:
        *(u16 *)((u8 *)obj + 0xAC) = 24;
        obj->unk24 = D_80133920;
        func_800229FC(obj);
        break;
    }
}

void func_801246D0(Obj *obj);
void func_80124804(Obj *obj);
void func_80124958(Obj *obj);
void func_80124AC8(Obj *obj);

/* Switch to action 3 if the probe below the actor fails. */
static inline void checkGround(Obj *obj) {
    if (!func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 24))) {
        obj->unk6 = 3;
        obj->unk7 = 0;
    }
}

/* Approach the selected depth, snapping to it for the last small step. */
static inline void approachDepth(Obj *obj, u16 target) {
    s32 step;

    if (target != obj->unk44->h.i) {
        step = (target - obj->unk44->h.i) >> 4;
        if ((u32)(step + 1) < 3) {
            obj->unk44->h.i = target;
        } else {
            obj->unk44->h.i += step;
        }
    }
}

/* Dispatch the current action and ease toward one of two depths. */
void func_80125FB4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_801246D0(obj);
        checkGround(obj);
        break;
    case 1:
        func_80124804(obj);
        checkGround(obj);
        break;
    case 2:
        func_80124958(obj);
        checkGround(obj);
        break;
    case 3:
        func_80124AC8(obj);
        break;
    case 4:
        func_80125714(obj);
        break;
    }
    if (!*(s16 *)&D_1F8001C8) {
        approachDepth(obj, *(u16 *)obj->padC8);
    } else {
        approachDepth(obj, obj->unkC4);
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_80124AC8", func_80126104);

extern u8 D_8009C264[];

/* Read the selected progress flag bit (flag IDs are nonnegative). */
s32 func_8012672C(s32 flag) {
    s32 index = flag / 8;
    s32 shift = flag % 8;
    return D_8009C264[index] & (1U << shift);
}

/* Set the selected progress bit in the flag table. */
void func_80126760(s32 flag) {
    s32 index = flag / 8 + 0x58;
    s32 shift = flag % 8;
    D_8009C20C[index] = D_8009C20C[index] | (1U << shift);
}
