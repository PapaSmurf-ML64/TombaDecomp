#include "common.h"

/* Test whether the player reached the position threshold. */
inline s32 func_80135708(void) {
    return D_800A53D8[1] >= 0xD9;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80135708", func_80135728);

/* Set the object state to 3. */
inline void func_80135DD0(Obj *obj) {
    obj->unk4 = 3;
}

extern u8 D_8009C111;

/* Spawn a type-0x14 object at the position selected by progress flags. */
void func_80135DDC(Obj *obj) {
    u8 *state = (u8 *)obj + 0x1C;
    Obj *child;

    switch (D_8009C111) {
    case 0:
        child = func_80018354();
        if (child != NULL) {
            child->unk0 = 1;
            child->unk2 = 0x14;
            child->unk2E = 0;
            child->unk3 = 0;
            child->x.h.i = 2616;
            child->y.h.i = -292;
            child->z.h.i = -40;
            *(Obj **)(state + 4) = child;
        }
        break;
    case 0xFF:
        obj->unk4 = 3;
        return;
    default:
        child = func_80018354();
        if (child != NULL) {
            /* Halfword stores via byte offsets keep the flag read after setup. */
            child->unk0 = 1;
            child->unk2 = 0x14;
            *(u16 *)((u8 *)child + 0x2E) = 0;
            child->unk3 = 0;
            *(s16 *)((u8 *)child + 0x12) = 2616;
            *(s16 *)((u8 *)child + 0x16) = -292;
            *(s16 *)((u8 *)child + 0x1A) = -40;
            if (D_8009BCEC & 8) {
                if (D_8009BCEC & 16) {
                    child->unk0 = 1;
                    child->unk2 = 0x14;
                    child->unk2E = 0;
                    child->unk3 = 1;
                    child->x.h.i = 3113;
                    child->y.h.i = -739;
                    child->z.h.i = 90;
                }
            }
            *(Obj **)(state + 4) = child;
        }
        break;
    }
    obj->unk4 = 1;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80135708", func_80135F04);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80135708", func_80136024);

/* Set the object state to 3. */
inline void func_801366B0(Obj *obj) {
    obj->unk4 = 3;
}

extern u8 D_8009C225, D_8009C376;

/* Spawn the selected type-0x15 target while the progress count is below six. */
inline void func_801366BC(Obj *obj) {
    Obj **target = (Obj **)&obj->unk1C;
    Obj *child;

    if (D_8009C1B2 == 255) {
        obj->unk4 = 3;
    }
    if (D_8009C225 < 6) {
        child = func_80018354();
        if (child) {
            child->unk0 = 1;
            child->unk2 = 0x15;
            if (D_8009C376 == 0) {
                child->unk2E = 1;
                child->x.h.i = 320;
                child->y.h.i = -50;
                child->z.h.i = 0;
                child->unk3 = 99;
            } else {
                child->unk2E = 0;
                child->x.h.i = 312;
                child->y.h.i = -284;
                child->z.h.i = 0;
                child->unk3 = 0;
            }
            *target = child;
        }
        obj->unk4 = 1;
    } else {
        obj->unk4 = 3;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80135708", func_8013679C);

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80135708", func_80136AFC);

/* Set the object state to 3. */
inline void func_8013728C(Obj *obj) {
    obj->unk4 = 3;
}

void func_80135528(Obj *obj);
void func_80135728(Obj *obj);

/* Initialize the task and run its update once the player reaches the X threshold. */
void func_80137298(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80135528(obj);
        break;
    case 1:
        if ((s16)func_80135708()) {
            func_80135728(obj);
        }
        break;
    case 2:
        func_80135DD0(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

s16 func_80135F04(Obj *obj);
void func_80136024(Obj *obj);

/* Initialize the task, run the update when ready, or finish and release it. */
void func_8013734C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80135DDC(obj);
        break;
    case 1:
        if (func_80135F04(obj)) {
            func_80136024(obj);
        }
        break;
    case 2:
        func_801366B0(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

s16 func_8013679C(Obj *obj);
void func_80136AFC(Obj *obj);

/* Spawn the target, run the event when ready, or finish and release the task. */
void func_801373FC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801366BC(obj);
        break;
    case 1:
        if (func_8013679C(obj)) {
            func_80136AFC(obj);
        }
        break;
    case 2:
        func_8013728C(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_80135708", func_8013755C);
