#include "common.h"

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80138AA8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80138C4C);

typedef struct {
    u8 pad[4];
    u8 state;
    u8 pad5[0x17];
    Obj *target;
    Obj *partner;
    u16 armed;
} X01Trigger;

extern u8 D_8009C11A, D_8009C213, D_8009C426;
void func_80139C04(Obj *obj);
void func_80139610(Obj *obj);
void func_801397E8(Obj *obj);
s16 func_8013999C(Obj *obj);
void func_80138F88(X01Trigger *trigger);

extern u8 D_800A5401;

/* Spawn the target of the area trigger while progress permits. */
inline void func_80138DB8(X01Trigger *trigger) {
    Obj *obj;

    if (D_8009C11A < 2 && !(D_8009BCEC & 0x100)) {
        obj = func_80018354();
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x16;
            obj->unkA = 2;
            obj->x.h.i = 4187;
            obj->y.h.i = -1286;
            obj->unk2E = 0;
            obj->unk3 = 0;
            obj->unkC = 0;
            obj->z.h.i = 1146;
            trigger->target = obj;
        }
        trigger->state = 1;
    } else {
        trigger->state = 3;
    }
}

/* Arm the area event when the player is near its target and presses the required input. */
s32 func_80138E64(X01Trigger *trigger) {
    u32 mode = D_8009C11A;
    Obj *target = trigger->target;
    s32 success = 0;
    u8 phase;
    u16 pressed;

    if (mode >= 2) {
        return 0;
    }
    if (D_8009BCEC & 0x100) {
        goto done;
    }
    phase = D_800A539C;
    if (phase != 1 || D_800A5401 == 0) {
        goto done;
    }
    if ((u16)(D_800A53AE + 1290) >= 16) {
        goto done;
    }
    if ((u16)(D_800A53D8[1] - target->unk40->h.i + 48) >= 96) {
        goto done;
    }
    if (trigger->armed) {
        success = 1;
    } else {
        if (D_8009C618 != phase) {
            goto done;
        }
        pressed = *(u16 *)0x1F8001FC;
        if (pressed & *(u16 *)0x1F8003C4) {
            success = 1;
            trigger->armed = 1;
            D_8009BCAA = 1;
            D_800A5458 = 1;
        }
    }
done:
    return success;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80138F88);

/* Set the object state to 3. */
void func_80139404(Obj *obj) {
    obj->unk4 = 3;
}

extern u8 D_8009C362, D_8009C41A;

/* Spawn the trigger target and link a second object to it in modes 1 and 2. */
void func_80139410(X01Trigger *trigger) {
    Obj *target;
    Obj *partner;

    if (!D_8009C362 && !D_8009C41A && D_8009C213 && D_8009C213 != 0xFF && D_8009C213 < 3) {
        target = func_80018354();
        if (target) {
            target->unk0 = 1;
            target->unk2 = 0x16;
            target->unkA = 2;
            target->x.h.i = 2765;
            target->unk2E = 0;
            target->unk3 = 0;
            target->unkC = 0;
            target->y.h.i = -266;
            target->z.h.i = 0;
            trigger->target = target;
        }
        partner = func_80018354();
        if (partner) {
            partner->unk0 = 1;
            partner->unk2 = 0x17;
            partner->unkA = 2;
            partner->x.h.i = 2472;
            partner->unk2E = 0;
            partner->unk3 = 0;
            partner->unkC = 0;
            partner->y.h.i = -512;
            partner->z.h.i = 0;
            trigger->partner = partner;
            partner->unk90 = target;
        }
        trigger->state = 1;
    } else {
        trigger->state = 3;
    }
}

/* Enable the area event when the player is in range and presses the required input. */
inline s32 func_8013952C(Obj *obj) {
    u32 mode = D_8009C213;
    s32 success = 0;
    u16 pressed;

    if (mode == 0) {
        goto done;
    }
    if (mode >= 4) {
        goto done;
    }
    if (D_800A5401 == 0 || (u32)((u16)D_800A53D8[1] - 2733) >= 64 || D_800A53AE < -271) {
        goto done;
    }
    if (obj->unk2C != 0) {
        success = 1;
        goto done;
    }
    if (D_8009C618 == 1) {
        pressed = *(u16 *)0x1F8001FC;
        if (pressed & *(u16 *)0x1F8003C4) {
            success = 1;
            D_8009BCAA = 1;
            D_800A5458 = 1;
            obj->unk2C = 1;
        }
    }
done:
    return success;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80139610);

/* Set the object state to 3. */
inline void func_801397DC(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_801397E8);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013999C);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80139C04);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80139DF0);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013A248);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013A42C);

extern u8 D_8009C1C1, D_8009C246;
void func_80139DF0(Obj *obj);
void func_8013A248(Obj *obj);
void func_8013A42C(Obj *obj);

/* Select the event handler from the two progress bytes. */
inline void func_8013A58C(Obj *obj) {
    switch (D_8009C1C1) {
    case 1:
        switch (D_8009C246) {
        case 0:
            func_80139C04(obj);
            break;
        case 1:
            func_80139DF0(obj);
            break;
        }
        break;
    case 2:
        if (D_8009C246 == 0) {
            func_8013A248(obj);
        }
        break;
    case 3:
        if (D_8009C246 == 0) {
            func_8013A42C(obj);
        }
        break;
    case 0xFF:
        func_80139DF0(obj);
        break;
    }
}

/* Set the object state to 3. */
inline void func_8013A670(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013A67C);

extern u8 D_8009C1BE;

/* Test whether the progress flag is below 0xFF. */
inline s32 func_8013A83C(void) {
    return D_8009C1BE != 0xFF;
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013A854);

/* Set the object state to 3. */
inline void func_8013ACB0(Obj *obj) {
    obj->unk4 = 3;
}


/* Initialize the first input trigger, run its armed event or release the task. */
void func_8013ACBC(X01Trigger *trigger) {
    switch (trigger->state) {
    case 0:
        func_80138DB8(trigger);
        break;
    case 1:
        if ((s16)func_80138E64(trigger)) {
            func_80138F88(trigger);
        }
        break;
    case 2:
        trigger->state = 3;
        break;
    case 3:
        func_8001891C((s32 *)trigger);
        break;
    }
}

void func_80139610(Obj *obj);

/* Initialize the second input trigger, run its armed event or release the task. */
void func_8013ADE8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80139410((X01Trigger *)obj);
        break;
    case 1:
        if ((s16)func_8013952C(obj)) {
            func_80139610(obj);
        }
        break;
    case 2:
        func_801397DC(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

void func_801397E8(Obj *obj);
s16 func_8013999C(Obj *obj);

/* Initialize, dispatch the selected event when ready, or release the task. */
void func_8013AF5C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801397E8(obj);
        break;
    case 1:
        if (func_8013999C(obj)) {
            func_8013A58C(obj);
        }
        break;
    case 2:
        func_8013A670(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

void func_8013A67C(Obj *obj);
void func_8013A854(Obj *obj);

/* Initialize the task, update while progress is incomplete, or finish and release it. */
void func_8013B0D8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8013A67C(obj);
        break;
    case 1:
        if (func_8013A83C()) {
            func_8013A854(obj);
        }
        break;
    case 2:
        func_8013ACB0(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013B180);

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013B360);
