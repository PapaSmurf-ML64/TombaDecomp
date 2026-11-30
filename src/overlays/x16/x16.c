#include "common.h"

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

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_801169CC);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116B00);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116BC0);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116C78);

/* Set the object's state to 3. */
void func_80116CE8(Obj *obj) {
    obj->unk4 = 3;
}

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80116CF4);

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

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117154);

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

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117B74);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117BE8);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117C4C);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117C60);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117CC4);

INCLUDE_ASM("asm/overlays/x16/nonmatchings/x16", func_80117E38);
