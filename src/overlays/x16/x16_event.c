#include "common.h"

/* Advance the object's state and clear both substates. */
void func_801167F0(Obj *obj) {
    u8 state = obj->state;

    obj->substate = 0;
    obj->substate2 = 0;
    obj->state = state + 1;
}

/* Start the player helper and optionally wait for the timed cue before release. */
void func_80116808(Obj *obj) {
    SPos pos;
    u8 next;

    switch (obj->substate2) {
    case 0:
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
        D_8009BCA0.unk6 = 1;
        obj->substate2++;
        break;
    case 2:
        pos = *(SPos *)&D_800A5398.x;
        D_800A5398.parent = func_800307AC(4, 0, &pos);
        obj->substate2++;
        break;
    case 3:
        if (D_800A5398.parent->state == 2) {
            D_800A5398.parent->state = 3;
            if (!D_8009C16E) {
                func_8001E220(0x62, 0, 0);
                next = obj->substate2 + 1;
                obj->unk8 = 200;
                obj->substate2 = next;
            } else {
                obj->substate2 = 15;
            }
        }
        break;
    case 4:
        if (--obj->unk8 <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

extern u8 D_8009C44A;

/* Lock the player for the timed event, then restore the player state. */
void func_801169CC(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        obj->substate2++;
        break;
    case 1: {
        u8 next;
        D_8009BCA0.unk6 = 1;
        func_8001E31C(0x61, 0);
        func_80029944(0x3E, D_8009C44A);
        next = obj->substate2 + 1;
        obj->unk8 = 200;
        obj->substate2 = next;
        break;
    }
    case 2:
        if (--obj->unk8 <= 0) {
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.eventLock = 0;
            D_8009BCA0.unk6 = 0;
            D_800A5398.unkB2 = 0;
            D_800A5398.state = 1;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->substate = 0;
            obj->substate2 = 0;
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
    obj->substate = state;
    obj->substate2 = 0;
}

/* Check the player range or run the active event step. */
void func_80116BC0(Obj *obj) {
    switch (obj->substate) {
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
            obj->substate = state;
            obj->substate2 = 0;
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
    obj->state = 3;
}

/* Advance the range-gated event through its active substates. */
void func_80116CF4(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate) {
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
                obj->substate = state;
                obj->substate2 = 0;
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
        obj->state = 3;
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

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_800A5398.state = 5;
            D_8009BCA0.eventLock = 1;
            D_8009BCA0.unk7 = 1;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009C618 = 2;
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->anim = D_80118064[obj->subtype].anims[2];
            func_800229FC(obj);
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->parent = func_800307AC(2, 12, &pos);
            obj->substate2 = 1;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80118064[obj->subtype].anims[0];
            func_800229FC(obj);
            obj->substate2 = 9;
        }
        break;
    case 9:
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk7 = 0;
        D_800A5398.unkB2 = 0;
        flags = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        obj->dirFlags = flags;
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Limit the player value and activate the object's substate when triggered. */
void func_80117084(Obj *obj) {
    /* Preserve the retail leaf function's stack frame. */
    u8 frame[1];

    s16 bound = obj->xRef->h.i;
    s16 *value = D_800A53D8;

    if (bound < value[1]) {
        value[1] = bound;
    }
    if (obj->onFlaggedCell) {
        obj->substate = 1;
        obj->substate2 = 0;
    }
}

/* Check the trigger or run the active substate. */
void func_801170D0(Obj *obj) {
    switch (obj->substate) {
    case 0:
        {
            s16 bound = obj->xRef->h.i;
            s16 *value = D_800A53D8;

            if (bound < value[1]) {
                value[1] = bound;
            }
            if (obj->onFlaggedCell) {
                obj->substate = 1;
                obj->substate2 = 0;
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

    obj->unk6C = D_80118064[obj->subtype].box[0];
    obj->unk6E = D_80118064[obj->subtype].box[1];
    obj->unk70 = D_80118064[obj->subtype].box[2];
    obj->unk72 = D_80118064[obj->subtype].box[3];
    obj->unk1E = D_80118064[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_80118064[obj->subtype].idx];
    obj->anim = D_80118064[obj->subtype].anims[obj->animSelect];
    func_800229FC(obj);
    state = obj->state + 1;
    flags = obj->dispatchList | 0x80;
    obj->rot = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList = flags;
    obj->state = state;
}

/* Initialize the contact object, dispatch its active step or release it. */
void func_801172B0(Obj *obj) {
    u8 state = obj->state;
    u8 frame[1]; /* Preserve the original stack frame. */

    switch (state) {
    case 0:
        func_80117154(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->substate) {
        case 0:
            {
                s16 bound = obj->xRef->h.i;
                s16 *value = D_800A53D8;

                if (bound < value[1]) {
                    value[1] = bound;
                }
                if (obj->onFlaggedCell) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            }
            break;
        case 1:
            func_80116E90(obj);
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SBoxAttr D_8011807C[];

/* Start the selected directional animation only when its index changes. */
void func_801173C4(Obj *obj, s16 anim, s16 frame) {
    u16 index = obj->dirFlags + anim;

    if ((s16)index != obj->lastAnimIndex) {
        obj->anim = D_8011807C[obj->subtype].anims[(s16)index];
        func_80022A24(obj, frame);
        obj->lastAnimIndex = index;
    }
}

extern u8 D_8009C3DE, D_8009C3DF;

/* Select the contact dialogue, then restore the idle animation and facing. */
void func_8011744C(Obj *obj) {
    SPos pos;
    u16 facing, flags;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.eventLock = 1;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->anim = D_8011807C[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            facing = obj->onFlaggedCell & 1;
            flags = obj->dirFlags;
            *(u16 *)obj->padBC = flags;
            *(u16 *)((u8 *)obj + 0x2E) = facing;
            if (D_8009C114 != 0xFF) {
                if (D_8009C497) {
                    obj->parent = func_800307AC(2, 0x14, &pos);
                } else if (!D_8009C3DE) {
                    obj->parent = func_800307AC(2, 0xD, &pos);
                    D_8009C3DE = 1;
                } else {
                    obj->parent = func_800307AC(2, 0xE, &pos);
                }
                obj->substate2 = 1;
            } else if (!D_8009C3DF) {
                obj->parent = func_800307AC(2, 0xA, &pos);
                D_8009C3DF = 1;
                obj->substate2 = 1;
            } else {
                obj->parent = func_800307AC(2, 0xB, &pos);
                obj->substate2 = 3;
            }
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_8009BCA0.eventLock = 0;
            D_800A5398.unkB2 = 0;
            *(s16 *)((u8 *)obj + 0x20) = 4;
            D_1F8001C6 = 0;
            obj->substate2 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->timer) {
            obj->substate2 = 9;
        }
        break;
    case 3:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            D_8009BCA0.eventLock = 0;
            D_800A5398.unkB2 = 0;
            *(s16 *)((u8 *)obj + 0x20) = 4;
            D_1F8001C6 = 0;
            if (!D_8009C155) {
                func_8001E220(0x49, 1, 1);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 9:
        D_1F8001C6 = 0;
        D_8009BCA0.eventLock = 0;
        D_800A5398.unkB2 = 0;
        obj->anim = D_8011807C[obj->subtype].anims[0];
        func_80022A24(obj, 0);
        obj->dirFlags = *(u16 *)obj->padBC;
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run three dialogue helpers in sequence, changing direction between them. */
void func_801177A8(Obj *obj) {
    SPos pos;
    u16 facing, flags;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&obj->x;
        D_8009BCA0.eventLock = 1;
        D_8009C618 = 2;
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->parent = func_800307AC(2, 0x11, &pos);
        {
            u16 index = obj->dirFlags + 2;

            if ((s16)index != obj->lastAnimIndex) {
                obj->anim = D_8011807C[obj->subtype].anims[(s16)index];
                func_80022A24(obj, 0);
                obj->lastAnimIndex = index;
            }
        }
        facing = obj->onFlaggedCell & 1;
        flags = obj->dirFlags;
        obj->substate2 = 1;
        *(u16 *)obj->padBC = flags;
        obj->dirFlags = facing;
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->dirFlags ^= 1;
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(2, 0x12, &pos);
            obj->anim = D_8011807C[obj->subtype].anims[5];
            func_80022A24(obj, 0);
            obj->timer = 120;
            obj->substate2 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->substate2++;
        break;
    case 3:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->dirFlags = obj->onFlaggedCell & 1;
            pos = *(SPos *)&obj->x;
            obj->anim = D_8011807C[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->parent = func_800307AC(2, 0x13, &pos);
            obj->substate2++;
        }
        break;
    case 4:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            func_80029788(0x8B, 1, 1);
            obj->substate2 = 9;
        }
        break;
    case 9:
        D_1F8001C6 = 0;
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk8 = 0;
        D_800A5398.unkB2 = 0;
        obj->anim = D_8011807C[obj->subtype].anims[0];
        func_80022A24(obj, 0);
        func_80029944(3, 1);
        obj->dirFlags = *(u16 *)obj->padBC;
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 10:
        if (--obj->timer <= 0) {
            obj->substate2 = 9;
        }
        break;
    }
}

/* Consume the event flag or respond to the object contact flag. */
void func_80117B74(Obj *obj) {
    if (D_8009BCA8) {
        if (D_8009BCA9 == 3 && D_8009C497 == 0) {
            obj->substate = 2;
            obj->substate2 = 0;
        }
        D_8009BCA8 = 0;
    } else if (obj->onFlaggedCell) {
        obj->substate = 1;
        obj->substate2 = 0;
    }
}

/* Check event and contact flags or run the selected event step. */
void func_80117BE8(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (D_8009BCA8) {
            if (D_8009BCA9 == 3 && D_8009C497 == 0) {
                obj->substate = 2;
                obj->substate2 = 0;
            }
            D_8009BCA8 = 0;
        } else if (obj->onFlaggedCell) {
            obj->substate = 1;
            obj->substate2 = 0;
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

    obj->unk6C = D_8011807C[obj->subtype].box[0];
    obj->unk6E = D_8011807C[obj->subtype].box[1];
    obj->unk70 = D_8011807C[obj->subtype].box[2];
    obj->unk72 = D_8011807C[obj->subtype].box[3];
    obj->unk1E = D_8011807C[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_8011807C[obj->subtype].idx];
    obj->anim = D_8011807C[obj->subtype].anims[obj->animSelect];
    func_800229FC(obj);
    state = obj->state + 1;
    flags = obj->dispatchList | 0x80;
    obj->rot = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList = flags;
    obj->state = state;
    if (D_8009C155 == 0xFF) {
        obj->state = 3;
    }
}

/* Initialize, run the event substates, advance, or release the object. */
void func_80117E38(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        func_80117CC4(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->substate) {
        case 0:
            if (D_8009BCA8) {
                if (D_8009BCA9 == 3 && D_8009C497 == 0) {
                    obj->substate = 2;
                    obj->substate2 = 0;
                }
                D_8009BCA8 = 0;
            } else if (obj->onFlaggedCell) {
                obj->substate = 1;
                obj->substate2 = 0;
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
        obj->state = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
