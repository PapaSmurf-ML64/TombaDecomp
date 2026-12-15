#include "common.h"

/* NONMATCHING notes: signed versus unsigned facing load before message selection, 1/105 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80138AA8);

extern void *D_8013EE08[], *D_8013EE30;
extern u8 D_8009C127;
void func_801387A4(Obj *obj);
void func_80138AA8(Obj *obj);

/* Initialize the variant and select its interaction handler from the progress flag. */
void func_80138C4C(Obj *obj) {
    u8 state = obj->unk4;
    s32 variant;

    switch (state) {
    case 0:
        obj->unk6C = 8;
        obj->unk4 = state + 1;
        obj->unk70 = 8;
        obj->unk0 = 2;
        obj->unkF = -6;
        obj->unk6E = 16;
        obj->unk72 = 16;
        obj->unk1E = 5;
        variant = obj->unkC;
        obj->unkD = 0;
        /* Keep the facing read and animation store ahead of the progress check. */
        obj->unk98 = *(volatile u16 *)&obj->unk2E;
        obj->unk3C = D_1F8002F0[0];
        *(s16 *)&obj->unkAC = variant;
        *(void *volatile *)&obj->unk24 = D_8013EE08[variant];
        obj->unk6B = 0;
        if (D_8009C127 == 255) {
            if (obj->unkC) {
                obj->unk4 = 3;
            } else {
                *(s16 *)&obj->unkAC = 10;
                obj->unk24 = D_8013EE30;
                func_800229FC(obj);
                obj->unk6B = 1;
            }
        }
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unk6B) {
            func_801387A4(obj);
        } else {
            func_80138AA8(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

typedef struct {
    u8 pad[4];
    u8 state;
    u8 pad5[0x17];
    Obj *target;
    Obj *partner;
    u16 armed;
} X01Trigger;

extern u8 D_8009C1C1, D_8009C246, D_8009C247;
extern u8 D_8009C11A, D_8009C426;
void func_80139C04(Obj *obj);
void func_80139610(Obj *obj);
void func_801397E8(Obj *obj);
s16 func_8013999C(Obj *obj);
void func_80138F88(X01Trigger *trigger);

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

/* NONMATCHING notes: player and target coordinate loads scheduled after player state stores, 8/115 words differ. */
INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80139610);

/* Set the object state to 3. */
inline void func_801397DC(Obj *obj) {
    obj->unk4 = 3;
}

/* Set the trigger target position for this progress state. */
static inline void initTriggerTarget(Obj *obj, s16 y, s16 z) {
    obj->unk0 = 1;
    obj->unk2 = 13;
    obj->unk2E = 1;
    obj->unkA = 2;
    obj->x.h.i = 4187;
    obj->y.h.i = y;
    obj->unk3 = 0;
    obj->unkC = 0;
    obj->z.h.i = z;
}

/* Activate the trigger only if the target could be spawned. */
void func_801397E8(Obj *obj) {
    Obj **target = &((X01Trigger *)obj)->target;
    Obj *child;
    u8 *progress;

    obj->unk4 = 3;
    switch (D_8009C1C1) {
    case 1:
    case 3:
        progress = &D_8009C246;
        if (*progress == 1) {
            child = func_80018354();
            if (child) {
                initTriggerTarget(child, -376, 618);
                *target = child;
                D_8009C1C1 = 3;
                *progress = 0;
                D_8009C247 = 0;
                obj->unk4 = 1;
            }
        } else {
            child = func_80018354();
            if (child) {
                initTriggerTarget(child, -376, 618);
                *target = child;
                obj->unk4 = 1;
            }
        }
        break;
    case 2:
        child = func_80018354();
        if (child) {
            initTriggerTarget(child, -1748, 1340);
            ((X01Trigger *)obj)->target = child;
            obj->unk4 = 1;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_8013999C);

/* Move the player to the event position and wait for the message to close. */
void func_80139C04(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    Obj *message;

    switch (obj->unk5) {
    case 0:
        D_8009BCAA = 1;
        D_8009BCA7 = 1;
        /* Set facing before switching the player state. */
        *(volatile u16 *)&D_800A5398.unk2E = 0;
        D_800A539C = 5;
        D_800A539D = 100;
        D_800A539E = 0;
        func_800EDE44(&D_800A5398, 2, 0);
        obj->unk5++;
        /* fall through */
    case 1:
        D_800A5398.unk40->w += 65536;
        D_800A5398.y.w += 5 * 65536;
        func_800431CC(&D_800A5398, 0, 0);
        if (D_800A5398.unk40->h.i >= 633) {
            target->unk2E = 0;
            D_800A5398.unk90 = func_80030734(2, 25, 128, 108);
            func_800EDE44(&D_800A5398, 0, 0);
            obj->unk5++;
        }
        break;
    case 2:
        message = D_800A5398.unk90;
        if (message->unk4 == 2) {
            message->unk4 = 3;
            D_8009BCA2 = 1;
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
            D_8009C246 = 1;
            D_800A5458 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            target->unk3 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x01/nonmatchings/x01_80138AA8", func_80139DF0);

/* Turn the player and target toward each other, show a message and reload the area. */
void func_8013A248(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    Obj *message;

    switch (obj->unk5) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A5398.unk24 = D_800108A8;
        func_800229FC(&D_800A5398);
        D_800A53C6 = 0;
        target->unk4 = 1;
        target->unk5 = 0;
        target->unk6 = 0;
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        D_800A5398.unk90 = func_80030734(2, 30, 128, 108);
        D_800A5398.unk2E = D_800A53D8[1] > target->unk40->h.i;
        target->unk2E = D_800A53D8[1] < target->unk40->h.i;
        obj->unk5++;
        /* fall through */
    case 1:
        message = D_800A5398.unk90;
        if (message->unk4 == 2) {
            message->unk4 = 3;
            D_8009BCA0.unk3D = 3;
            obj->unk5++;
        }
        break;
    case 2:
        if (D_8009BCA0.unk3D == 1) {
            D_8009C1C1 = 1;
            D_8009C246 = 0;
            D_8009C247 = 0;
            D_8009C0FC = D_8009BCC8;
            D_8009C0FE = D_8009BCCA;
            D_8009C108 = 0;
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        break;
    }
}

/* Show the event message, then return control to the player and reset the target. */
void func_8013A42C(Obj *obj) {
    Obj *target = ((X01Trigger *)obj)->target;
    Obj *message;

    switch (obj->unk5) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A5398.unk24 = D_800108A8;
        func_800229FC(&D_800A5398);
        target->unk2E = 0;
        D_800A53C6 = 0;
        D_800A5398.unk90 = func_80030734(2, 25, 128, 108);
        func_800EDE44(&D_800A5398, 0, 0);
        obj->unk5++;
        break;
    case 1:
        message = D_800A5398.unk90;
        if (message->unk4 == 2) {
            message->unk4 = 3;
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
            D_8009C1C1 = 1;
            D_8009C246 = 1;
            D_800A5458 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            target->unk3 = 1;
            target->unk5 = 1;
            target->unk6 = 0;
            target->unk2E = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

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

extern s16 D_8013BD38[];

/* Start the spawn timer on a 32-unit boundary and track up to two children. */
void func_8013B180(Obj *obj) {
    s16 *work = (s16 *)&obj->unk1C;
    Obj *child;
    u16 position;

    switch (obj->unk4) {
    case 0:
        work[0] = 0;
        work[1] = 0;
        work[2] = 0;
        /* Set the delay before checking the progress flag. */
        *(volatile s16 *)&obj->unk8 = D_8013BD38[func_80022570() & 7];
        if (D_8009C11D) {
            obj->unk4++;
        } else {
            obj->unk4 = 3;
        }
        break;
    case 1:
        position = D_1F800176;
        if ((u32)(position - 1000) >= 1181 || work[0] >= 2) {
            break;
        }
        if (!(position & 31)) {
            work[1] = 1;
            if (--obj->unk8 != -1) {
                break;
            }
        } else {
            if (work[1] != 1 || --obj->unk8 != -1) {
                break;
            }
            work[1] = 0;
        }
        obj->unk8 = D_8013BD38[func_80022570() & 7];
        child = func_80018354();
        if (child) {
            child->unk0 = 2;
            child->unk2 = 2;
            /* Initialize facing and x before reading the camera position. */
            *(volatile u16 *)&child->unk2E = 0;
            child->unk3 = 8;
            child->unkC = 0;
            *(volatile s16 *)&child->x.h.i = 0;
            child->y.h.i = D_1F80016E;
            child->z.h.i = 0;
            (*(s16 *)&obj->unk1C)++;
            child->unk94 = (Obj *)work;
        }
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

extern struct { s32 x, y, z; } D_1F8000EC;
extern Pair16 D_8013BD48[];
extern s16 D_8013BD58[];

/* Spawn up to two objects with randomized delays and positions. */
void func_8013B360(Obj *obj) {
    Obj *child;
    s32 index;

    switch (obj->unk4) {
    case 0:
        /* Start the timer before publishing the spawner. */
        *(volatile s16 *)&obj->unk8 = 600;
        *(s16 *)&obj->unkA = 0;
        D_8009BCB0 = (u32)obj;
        obj->unk4++;
        break;
    case 1:
        if (*(s16 *)&obj->unkA < 2 && --obj->unk8 == -1) {
            obj->unk8 = D_8013BD58[func_80022570() & 3];
            child = func_80018354();
            if (child) {
                child->unk0 = 2;
                child->unk2 = 19;
                child->unk3 = (*(u8 *)&D_1F8001F8 + D_1F800198) & 1;
                child->unkC = 0;
                index = func_80022570() & 3;
                child->x.w = D_1F8000EC.x;
                child->y.w = D_8013BD48[index].unk2 * 65536;
                /* Store z before reloading the spawner to increment its count. */
                *(volatile s32 *)&child->z.w = D_8013BD48[index].unk0 * 65536;
                (*(s16 *)&((Obj *)D_8009BCB0)->unkA)++;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
