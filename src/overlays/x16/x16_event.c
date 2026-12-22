#include "common.h"
#include "agentS_obj.h"

/* Advance the object's state and clear both substates. */
void func_801167F0(Obj *obj) {
    u8 state = obj->unk4;

    obj->unk5 = 0;
    obj->unk6 = 0;
    obj->unk4 = state + 1;
}

/* Start the player helper and optionally wait for the timed cue before release. */
void func_80116808(Obj *obj) {
    SPos pos;
    u8 next;

    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        break;
    case 1:
        D_8009BCA0.unk6 = 1;
        obj->unk6++;
        break;
    case 2:
        pos = *(SPos *)&D_800A5398.x;
        D_800A5398.unk90 = func_800307AC(4, 0, &pos);
        obj->unk6++;
        break;
    case 3:
        if (D_800A5398.unk90->unk4 == 2) {
            D_800A5398.unk90->unk4 = 3;
            if (!D_8009C16E) {
                func_8001E220(0x62, 0, 0);
                next = obj->unk6 + 1;
                obj->unk8 = 200;
                obj->unk6 = next;
            } else {
                obj->unk6 = 15;
            }
        }
        break;
    case 4:
        if (--obj->unk8 <= 0) {
            obj->unk6 = 15;
        }
        break;
    case 15:
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

extern u8 D_8009C44A;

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

extern u8 D_8009C497;

/* Advance the event when the player is in range and a trigger is active. */
void func_80116B00(Obj *obj) {
    u8 state;

    if (D_8009C16D == 0xFF || (u32)((u16)D_800A53D8[1] - 0x82) >= 0x28 || D_800A53AE != -0x3D) {
        return;
    }
    if (D_8009BCA8 && D_8009BCA9 == 0x3E) {
        state = 2;
    } else {
#ifdef VERSION_JP
        if (!(D_8009C9D8[0] & 0x1000) || !(D_1F8001FC & 0x20)) {
#else
        if (!(D_8009C9D8[0] & 0x10) || !(D_1F8001FC & 0x2000)) {
#endif
            return;
        }
        D_8009BCA0.unk6 = 1;
        state = 1;
    }
    obj->unk5 = state;
    obj->unk6 = 0;
}

/* Check the player range or run the active event step. */
void func_80116BC0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        {
            u8 state;

            if (D_8009C16D == 0xFF || (u32)((u16)D_800A53D8[1] - 0x82) >= 0x28 || D_800A53AE != -0x3D) {
                break;
            }
            if (D_8009BCA8 && D_8009BCA9 == 0x3E) {
                state = 2;
            } else {
#ifdef VERSION_JP
                if (!(D_8009C9D8[0] & 0x1000) || !(D_1F8001FC & 0x20)) {
#else
                if (!(D_8009C9D8[0] & 0x10) || !(D_1F8001FC & 0x2000)) {
#endif
                    break;
                }
                D_8009BCA0.unk6 = 1;
                state = 1;
            }
            obj->unk5 = state;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_80116808(obj);
        break;
    case 2:
        func_801169CC(obj);
        break;
    }
}

/* Set the object's state to 3. */
void func_80116CE8(Obj *obj) {
    obj->unk4 = 3;
}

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
            {
                u8 state;

                if (D_8009C16D == 0xFF || (u32)((u16)D_800A53D8[1] - 0x82) >= 0x28 || D_800A53AE != -0x3D) {
                    break;
                }
                if (D_8009BCA8 && D_8009BCA9 == 0x3E) {
                    state = 2;
                } else {
#ifdef VERSION_JP
                    if (!(D_8009C9D8[0] & 0x1000) || !(D_1F8001FC & 0x20)) {
#else
                    if (!(D_8009C9D8[0] & 0x10) || !(D_1F8001FC & 0x2000)) {
#endif
                        break;
                    }
                    D_8009BCA0.unk6 = 1;
                    state = 1;
                }
                obj->unk5 = state;
                obj->unk6 = 0;
            }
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

extern SBoxAttr D_80118064[];

/* Start the contact animation, wait for the helper and restore the player. */
void func_80116E90(Obj *obj) {
    SPos pos;
    u16 flags;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_800A5398.unk4 = 5;
            D_8009BCA0.unkA = 1;
            D_8009BCA0.unk7 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009C618 = 2;
            *(u16 *)obj->padBC = obj->unk2E;
            obj->unk24 = D_80118064[obj->unk3].anims[2];
            func_800229FC(obj);
            obj->unk2E = obj->unk68 & 1;
            obj->unk90 = func_800307AC(2, 12, &pos);
            obj->unk6 = 1;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80118064[obj->unk3].anims[0];
            func_800229FC(obj);
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk7 = 0;
        D_800A5398.unkB2 = 0;
        flags = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        obj->unk2E = flags;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Limit the player value and activate the object's substate when triggered. */
void func_80117084(Obj *obj) {
    /* Preserve the retail leaf function's stack frame. */
    u8 frame[1];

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

/* Check the trigger or run the active substate. */
void func_801170D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        {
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
        break;
    case 1:
        func_80116E90(obj);
        break;
    }
}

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

/* Initialize the contact object, dispatch its active step or release it. */
void func_801172B0(Obj *obj) {
    u8 state = obj->unk4;
    u8 frame[1]; /* Preserve the original stack frame. */

    switch (state) {
    case 0:
        func_80117154(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            {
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
            break;
        case 1:
            func_80116E90(obj);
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

extern SBoxAttr D_8011807C[];

/* Start the selected directional animation only when its index changes. */
void func_801173C4(Obj *obj, s16 anim, s16 frame) {
    u16 index = obj->unk2E + anim;

    if ((s16)index != obj->unkD2) {
        obj->unk24 = D_8011807C[obj->unk3].anims[(s16)index];
        func_80022A24(obj, frame);
        obj->unkD2 = index;
    }
}

extern u8 D_8009C3DE, D_8009C3DF;

/* Select the contact dialogue, then restore the idle animation and facing. */
void func_8011744C(Obj *obj) {
    SPos pos;
    u16 facing, flags;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk24 = D_8011807C[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            facing = obj->unk68 & 1;
            flags = obj->unk2E;
            *(u16 *)obj->padBC = flags;
            *(u16 *)((u8 *)obj + 0x2E) = facing;
            if (D_8009C114 != 0xFF) {
                if (D_8009C497) {
                    obj->unk90 = func_800307AC(2, 0x14, &pos);
                } else if (!D_8009C3DE) {
                    obj->unk90 = func_800307AC(2, 0xD, &pos);
                    D_8009C3DE = 1;
                } else {
                    obj->unk90 = func_800307AC(2, 0xE, &pos);
                }
                obj->unk6 = 1;
            } else if (!D_8009C3DF) {
                obj->unk90 = func_800307AC(2, 0xA, &pos);
                D_8009C3DF = 1;
                obj->unk6 = 1;
            } else {
                obj->unk90 = func_800307AC(2, 0xB, &pos);
                obj->unk6 = 3;
            }
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_8009BCA0.unkA = 0;
            D_800A5398.unkB2 = 0;
            *(s16 *)((u8 *)obj + 0x20) = 4;
            D_1F8001C6 = 0;
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20) {
            obj->unk6 = 9;
        }
        break;
    case 3:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            D_8009BCA0.unkA = 0;
            D_800A5398.unkB2 = 0;
            *(s16 *)((u8 *)obj + 0x20) = 4;
            D_1F8001C6 = 0;
            if (!D_8009C155) {
                func_8001E220(0x49, 1, 1);
                obj->unk20 = 200;
            }
            obj->unk6 = 2;
        }
        break;
    case 9:
        D_1F8001C6 = 0;
        D_8009BCA0.unkA = 0;
        D_800A5398.unkB2 = 0;
        obj->unk24 = D_8011807C[obj->unk3].anims[0];
        func_80022A24(obj, 0);
        obj->unk2E = *(u16 *)obj->padBC;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Run three dialogue helpers in sequence, changing direction between them. */
void func_801177A8(Obj *obj) {
    SPos pos;
    u16 facing, flags;

    switch (obj->unk6) {
    case 0:
        pos = *(SPos *)&obj->x;
        D_8009BCA0.unkA = 1;
        D_8009C618 = 2;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk90 = func_800307AC(2, 0x11, &pos);
        {
            u16 index = obj->unk2E + 2;

            if ((s16)index != obj->unkD2) {
                obj->unk24 = D_8011807C[obj->unk3].anims[(s16)index];
                func_80022A24(obj, 0);
                obj->unkD2 = index;
            }
        }
        facing = obj->unk68 & 1;
        flags = obj->unk2E;
        obj->unk6 = 1;
        *(u16 *)obj->padBC = flags;
        obj->unk2E = facing;
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk2E ^= 1;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 0x12, &pos);
            obj->unk24 = D_8011807C[obj->unk3].anims[5];
            func_80022A24(obj, 0);
            obj->unk20 = 120;
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->unk6++;
        break;
    case 3:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk2E = obj->unk68 & 1;
            pos = *(SPos *)&obj->x;
            obj->unk24 = D_8011807C[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk90 = func_800307AC(2, 0x13, &pos);
            obj->unk6++;
        }
        break;
    case 4:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80029788(0x8B, 1, 1);
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_1F8001C6 = 0;
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk8 = 0;
        D_800A5398.unkB2 = 0;
        obj->unk24 = D_8011807C[obj->unk3].anims[0];
        func_80022A24(obj, 0);
        func_80029944(3, 1);
        obj->unk2E = *(u16 *)obj->padBC;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 10:
        if (--obj->unk20 <= 0) {
            obj->unk6 = 9;
        }
        break;
    }
}

/* Consume the event flag or respond to the object contact flag. */
void func_80117B74(Obj *obj) {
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

/* Check event and contact flags or run the selected event step. */
void func_80117BE8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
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
        break;
    case 1:
        func_8011744C(obj);
        break;
    case 2:
        func_801177A8(obj);
        break;
    }
}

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
