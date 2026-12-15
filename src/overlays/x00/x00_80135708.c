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

/* Check the player against the active target and latch the interaction. */
s16 func_80135F04(Obj *obj) {
    Obj *target = *(Obj **)&obj->unk20;
    s16 ready = 0;

    if (target->y.h.i < -500) {
        if (D_800A53AE == -739 && D_800A53D8[1] >= 3065) {
            if (*(u16 *)&obj->unk1C) {
                ready = 1;
            } else if (D_8009C618 == 1 && (D_1F8001FC & D_1F8003C4)) {
                D_800A5458 = 0;
                *(u16 *)&obj->unk1C = 1;
                ready = 1;
            }
        }
    } else if (D_800A539C != 5 && D_800A53AE >= -299 &&
               (u16)(D_800A53D8[1] - 2586) < 40) {
        if (*(u16 *)&obj->unk1C) {
            ready = 1;
        } else if (D_8009C618 == 1 && (D_1F8001FC & D_1F8003C4)) {
            D_800A5458 = 0;
            *(u16 *)&obj->unk1C = 1;
            ready = 1;
        }
    }
    return ready;
}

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

/* Count available event triggers and remember the type-0x15 target. */
s16 func_8013679C(Obj *obj) {
    s16 ready = 0;
    Obj **target = (Obj **)&obj->unk1C;

    if (D_8009BCCA == 0) {
        if (D_8009C1B2 != 255) {
            if (D_800A53AE < -290 && D_800A5398.unk69 &&
                (u16)(D_800A53D8[1] - 328) < 16 && D_8009C618 == 1 &&
                (D_1F8001FC & D_1F8003C4) && !D_8009BCA8) {
                D_800A5458 = 1;
                D_8009BCAA = 0;
                *(s16 *)&obj->unk24 = 1;
                ready++;
            }
            if (D_8009C40C[3]) {
                if (!D_8009C225) {
                    if (D_800A53AE < -272) {
                        if (D_800A5444 == 3) {
                            if (D_800A547C->unk2 == 0x15) {
                                ready++;
                                D_8009BCAA = 0;
                                D_800A5458 = 0;
                                *target = D_800A547C;
                                *(s16 *)&obj->unk24 = 0;
                            }
                        } else if (D_8009BCA8 && D_8009BCA9 == 3) {
                            ready++;
                            D_8009BCAA = 1;
                            D_800A5458 = 1;
                            *(s16 *)&obj->unk24 = 0;
                        }
                    }
                } else if (D_800A53AE < -272 && D_800A53D8[1] < 380 && D_800A5398.unk69) {
                    /* Keep a single address for both writes to the event flag. */
                    u8 *active = &D_8009BCAA;

                    ready++;
                    *active = 0;
                    D_800A5458 = 0;
                    *(s16 *)&obj->unk24 = 0;
                    if (D_8009BCA8 && D_8009BCA9 == 3) {
                        *active = 1;
                        D_800A5458 = 1;
                        *(s16 *)&obj->unk24 = 0;
                    }
                }
            } else if (!D_8009C225) {
                if (D_800A53AE < -272 && D_800A5444 == 3 && D_800A547C->unk2 == 0x15) {
                    ready++;
                    D_8009BCAA = 0;
                    D_800A5458 = 0;
                    *target = D_800A547C;
                    *(s16 *)&obj->unk24 = 0;
                }
            } else if (D_800A53AE < -272 && D_800A53D8[1] < 380 && D_800A5398.unk69) {
                ready++;
                D_8009BCAA = 0;
                D_800A5458 = 0;
                *(s16 *)&obj->unk24 = 0;
            }
        } else {
            if (D_8009C375) ready++;
            if (!(D_8009BCEC & 0x40) || D_8009C363) ready++;
            if (!ready) obj->unk4 = 2;
        }
    }
    return ready;
}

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

extern u8 D_8009C36D;
void func_8011A800(Obj *obj);

/* Trigger two delayed type-0x59 spawns and release the event task. */
void func_8013755C(Obj *obj) {
    Obj *child;
    u8 *progress;

    switch (obj->unk3) {
    case 0:
        progress = &D_8009C36D;
        switch (*progress) {
        case 0:
            switch (obj->unk5) {
            case 0:
                if (D_800A5436 == 3) {
                    obj->unk5++;
                    obj->unk8 = 15;
                }
                break;
            case 1:
                if (--obj->unk8 == 0) {
                    obj->unk5 = 0;
                    if (!*progress) *progress = 1;
                    D_8009BCA7 = 1;
                    D_8009BCA6 = 1;
                    child = func_800183E4();
                    if (child) {
                        child->unk0 = 2;
                        child->unk2 = 0x59;
                    }
                }
                break;
            }
            break;
        case 1:
            switch (obj->unk5) {
            case 0:
                if (D_800A5436 == 3 && (s16)D_800A544A == 4) {
                    obj->unk8 = 15;
                    obj->unk5++;
                }
                break;
            case 1:
                if (--obj->unk8 == 0) {
                    obj->unk5 = 0;
                    *progress = 2;
                    D_8009BCA7 = 1;
                    D_8009BCA6 = 1;
                    child = func_800183E4();
                    if (child) {
                        child->unk0 = 2;
                        child->unk2 = 0x59;
                    }
                }
                break;
            }
            break;
        case 2:
            func_8001891C((s32 *)obj);
            break;
        }
        break;
    case 1:
        func_8011A800(obj);
        break;
    }
}
