#include "common.h"
#include "agentS_obj.h"

extern void func_8001891C(s32 *obj);
void func_801161B0(Obj *obj);
void func_801162D8(Obj *obj);
void func_80116578(Obj *obj);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801152D8);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801155A8);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80115608);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80115620);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_8011585C);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801158DC);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80115970);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80115B00);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80115C70);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80115D0C);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80115DB0);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801160A0);

/* Return immediately. */
void func_801161A8(void) {
}

extern u8 D_800A5440;
extern s16 *D_800A53DC;

/* Set the player mode or adjust the player coordinate by one. */
void func_801161B0(Obj *obj) {
    /* Preserve the retail leaf function's stack frame. */
    u8 frame[16];

    switch (obj->unk6) {
    case 0:
        D_800A5440 = 8;
        break;
    case 1:
        D_800A53DC[1]--;
        break;
    case 2:
        D_800A53DC[1]++;
        break;
    }
}

/* Set the object's state to 3. */
void func_80116240(Obj *obj) {
    obj->unk4 = 3;
}

/* Advance, update or release the object according to its state. */
void func_8011624C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        break;
    case 1:
        func_801161B0(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801162D8);

/* Return immediately. */
void func_801164CC(void) {
}

/* Set the object's state to 3. */
void func_801164D4(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, advance its state or release it. */
void func_801164E0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801162D8(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116578);

/* Return immediately. */
void func_80116744(void) {
}

/* Set the object's state to 3. */
void func_8011674C(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, advance its state or release it. */
void func_80116758(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80116578(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* Advance the object's state and clear both substates. */
void func_801167F0(Obj *obj) {
    u8 state = obj->unk4;

    obj->unk5 = 0;
    obj->unk6 = 0;
    obj->unk4 = state + 1;
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116808);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116814);

extern u8 D_8009C44A;
void func_8001E31C(s32, s32);
void func_80029944(s32, s32);

/* Lock the player for the timed event, then restore the player state. */
void func_801169CC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        break;
    case 1: {
        u8 next;
        D_8009BCA0.unk6 = 1;
        func_8001E31C(0x61, 0);
        func_80029944(0x3E, D_8009C44A);
        next = obj->unk6 + 1;
        obj->unk8 = 200;
        obj->unk6 = next;
        break;
    }
    case 2:
        if (--obj->unk8 <= 0) {
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk6 = 0;
            D_800A5398.unkB2 = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern u8 D_8009C16D, D_8009BCA6, D_8009BCA8, D_8009BCA9, D_8009C497;
extern volatile u16 D_8009C9D8[];
extern u16 D_1F8001FC;

/* Advance the event when the player is in range and a trigger is active. */
static inline void check_event_trigger(Obj *obj) {
    u8 state;

    if (D_8009C16D == 0xFF || (u32)((u16)D_800A53D8[1] - 0x82) >= 0x28 || D_800A53AE != -0x3D) {
        return;
    }
    if (D_8009BCA8 && D_8009BCA9 == 0x3E) {
        state = 2;
    } else {
        if (!(D_8009C9D8[0] & 0x10) || !(D_1F8001FC & 0x2000)) {
            return;
        }
        D_8009BCA6 = 1;
        state = 1;
    }
    obj->unk5 = state;
    obj->unk6 = 0;
}

void func_80116B00(Obj *obj) {
    check_event_trigger(obj);
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116BC0);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116C78);

/* Set the object's state to 3. */
void func_80116CE8(Obj *obj) {
    obj->unk4 = 3;
}

void func_80116808(Obj *obj);

/* Advance the range-gated event through its active substates. */
void func_80116CF4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            check_event_trigger(obj);
            break;
        case 1:
            func_80116808(obj);
            break;
        case 2:
            func_801169CC(obj);
            break;
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116E90);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116FFC);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_8011700C);

static inline void clamp_player_and_check_trigger(Obj *obj) {
    s16 bound = obj->unk40->h.i;
    s16 *value = D_800A53D8;

    if (bound < value[1]) {
        value[1] = bound;
    }
    if (obj->unk68) {
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
}

/* Limit the player value and activate the object's substate when triggered. */
void func_80117084(Obj *obj) {
    /* Preserve the retail leaf function's stack frame. */
    u8 frame[1];

    clamp_player_and_check_trigger(obj);
}

void func_80116E90(Obj *obj);

/* Check the trigger or run the active substate. */
void func_801170D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        clamp_player_and_check_trigger(obj);
        break;
    case 1:
        func_80116E90(obj);
        break;
    }
}

extern SBoxAttr D_80118064[];

/* Load the subtype collision box, model, and animation, then advance the state. */
void func_80117154(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_80118064[obj->unk3].box[0];
    obj->unk6E = D_80118064[obj->unk3].box[1];
    obj->unk70 = D_80118064[obj->unk3].box[2];
    obj->unk72 = D_80118064[obj->unk3].box[3];
    obj->unk1E = D_80118064[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80118064[obj->unk3].idx];
    obj->unk24 = D_80118064[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801172B0);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801172E8);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117390);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801173C4);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801173FC);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_8011744C);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_8011767C);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117790);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801177A8);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801178B8);

/* Consume the event flag or respond to the object contact flag. */
static inline void update_event_trigger(Obj *obj) {
    if (D_8009BCA8) {
        if (D_8009BCA9 == 3 && D_8009C497 == 0) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        D_8009BCA8 = 0;
    } else if (obj->unk68) {
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
}

void func_80117B74(Obj *obj) {
    update_event_trigger(obj);
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117BE8);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117C4C);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117C60);

extern SBoxAttr D_8011807C[];
extern u8 D_8009C155;

/* Initialize the subtype and close the object when its progress flag is set. */
void func_80117CC4(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_8011807C[obj->unk3].box[0];
    obj->unk6E = D_8011807C[obj->unk3].box[1];
    obj->unk70 = D_8011807C[obj->unk3].box[2];
    obj->unk72 = D_8011807C[obj->unk3].box[3];
    obj->unk1E = D_8011807C[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8011807C[obj->unk3].idx];
    obj->unk24 = D_8011807C[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
    if (D_8009C155 == 0xFF) {
        obj->unk4 = 3;
    }
}

void func_8011744C(Obj *obj);
void func_801177A8(Obj *obj);

/* Initialize, run the event substates, advance, or release the object. */
void func_80117E38(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_80117CC4(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            update_event_trigger(obj);
            break;
        case 1:
            func_8011744C(obj);
            break;
        case 2:
            func_801177A8(obj);
            break;
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
