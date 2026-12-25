#include "common.h"

extern SBoxAttr D_80135138[];
extern u8 D_8009C12D;

/* The continuation field spans unkC2 and padC3. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

/* Run trigger 41's dialogue and movement sequence and restore control. */
void func_8012B35C(Obj *obj) {
    SPos pos;
    s32 progress;
    s32 ready;

    switch (obj->substate2) {
    case 0:
        D_800A5398.state = 5;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->dirFlags = obj->onFlaggedCell & 1;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
        D_8009BCA0.unk6 = 1;
        obj->substate2 = 10;
        break;
    case 10:
        progress = D_8009C12D;
        if (progress != 0xFF) {
            ready = 0;
            if (D_8009BCCA == 5) {
                /* Read D_8009C12D again through game state for this separate test. */
                ready = ((u8 *)&D_8009BCA0)[0x48D] == 1;
            }
            if (ready) {
                pos = *(SPos *)&obj->x;
                obj->parent = func_800307AC(2, 3, &pos);
                obj->substate2 = 90;
                NEXT_PHASE(obj) = 70;
                break;
            }
            if (!progress) {
                obj->substate2 = 30;
                break;
            }
        }
        pos = *(SPos *)&obj->x;
        obj->parent = func_800307AC(2, 3, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 122;
        break;
    case 30:
        pos = *(SPos *)&obj->x;
        obj->parent = func_800307AC(2, 0, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 31;
        break;
    case 31:
        pos = *(SPos *)&obj->x;
        obj->parent = func_800307AC(2, 1, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 50;
        break;
    case 50:
        func_8001E220(33, 0, 0);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 51;
        break;
    case 51:
        pos = *(SPos *)&obj->x;
        obj->parent = func_800307AC(2, 2, &pos);
        obj->substate2 = 90;
        NEXT_PHASE(obj) = 52;
        break;
    case 70:
        obj->dirFlags = 1;
        obj->velX2 = -160;
        obj->unk69 = 0;
        obj->substate2 = 71;
        obj->anim = D_80135138[obj->subtype].anims[6];
        func_80022A24(obj, 0);
        break;
    case 71:
        obj->xRef->w += obj->velX2 * 256;
        if (func_80043AB0((u8 *)obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags) == 2) {
            obj->substate2 = 72;
        }
        break;
    case 72:
        func_8001E31C(33, 0);
        obj->anim = D_80135138[obj->subtype].anims[4];
        func_80022A24(obj, 0);
        /* fall through */
    case 52:
        obj->substate2 = 122;
        NEXT_PHASE(obj) = 251;
        break;
    case 90:
        obj->anim = D_80135138[obj->subtype].anims[1];
        func_80022A24(obj, 0);
        obj->substate2 = 91;
        break;
    case 91:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (D_8009C12D != 0xFF) {
                obj->anim = D_80135138[obj->subtype].anims[5];
                func_80022A24(obj, 0);
            } else {
                obj->anim = D_80135138[obj->subtype].anims[4];
                func_80022A24(obj, 0);
            }
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 110:
        obj->timer = 200;
        obj->substate2 = 111;
        break;
    case 111:
        if (--obj->timer == 0) {
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 100:
        D_8009BCA0.unk3D = 4;
        obj->substate2 = NEXT_PHASE(obj);
        break;
    case 101:
        D_8009BCA0.unk3D = 3;
        obj->substate2 = NEXT_PHASE(obj);
        break;
    case 102:
        D_8009BCA0.unk3D = 4;
        obj->substate2 = 104;
        break;
    case 103:
        D_8009BCA0.unk3D = 3;
        obj->substate2 = 104;
        break;
    case 104:
        if (D_8009BCA0.unk3D != 3 && D_8009BCA0.unk3D != 4) {
            obj->substate2 = NEXT_PHASE(obj);
        }
        break;
    case 120:
        obj->dirFlags = 1;
        obj->timer = 200;
        obj->substate2 = 121;
        break;
    case 121:
        if (--obj->timer == 0) {
            obj->substate2 = 122;
        }
        break;
    case 122:
        obj->dirFlags = 1;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.eventLock = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.state = 1;
        D_800A5398.substate = 0;
        D_800A5398.substate2 = 0;
        obj->onFlaggedCell = 0;
        switch (NEXT_PHASE(obj)) {
        case 240:
            obj->substate2 = 240;
            break;
        case 250:
            obj->substate2 = 250;
            break;
        case 252:
            obj->substate++;
            obj->substate2 = 0;
            break;
        case 253:
            obj->state = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        case 254:
            obj->state++;
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        default:
            obj->substate = 0;
            obj->substate2 = 0;
            break;
        }
        break;
    case 240:
        obj->anim = 0;
        break;
    case 250:
        obj->state = 2;
        break;
    }
}

#undef NEXT_PHASE


/* Initialize the object bounds and choose its animation from the progress flag. */
void func_8012B9DC(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135138[obj->subtype].box[0];
    obj->unk6E = D_80135138[obj->subtype].box[1];
    obj->unk70 = D_80135138[obj->subtype].box[2];
    obj->unk72 = D_80135138[obj->subtype].box[3];
    obj->unk1E = D_80135138[obj->subtype].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->model = D_1F8002C8[D_80135138[obj->subtype].idx];
    if (D_8009C12D != 0xFF) {
        obj->anim = D_80135138[obj->subtype].anims[5];
        func_80022A24(obj, 0);
    } else {
        obj->anim = D_80135138[obj->subtype].anims[4];
        func_80022A24(obj, 0);
#ifdef VERSION_JP
        obj->xRef->h.i -= 32;
#else
        obj->xRef->h.i = 3149;
#endif
    }
    flags = obj->dispatchList;
    obj->dirFlags = 1;
    obj->unkA = 2;
    state = obj->state;
    obj->rot = 0;
    obj->unkD = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList = flags | 0x80;
    layer = D_800A53A7;
    obj->state = state + 1;
    obj->depth = layer + 1;
}


/* Update the trigger at index 41 and advance active animations. */
void func_8012BBA8(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_8012B9DC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->variant == 41) {
            switch (obj->substate) {
            case 0:
                if (obj->onFlaggedCell) {
                    obj->substate++;
                }
                break;
            case 1:
                func_8012B35C(obj);
                break;
            }
        }
        if (obj->anim && obj->active) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern u8 D_8009C26B;

extern void *D_80138D88;
extern void *D_80138D8C;

/* Use halfword offsets for the timers and velocities so their stores stay
 * ahead of the animation changes. The animation index spans unkAC and unkAD. */
/* Move the player with the falling actor and wait briefly after landing. */
void func_8012BCCC(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (D_8009C62B & 2) {
            obj->substate = 4;
            obj->x.h.i = 2114;
            obj->y.h.i = -910;
            break;
        }
        obj->scriptControl = 0;
        obj->active = 1;
        obj->substate2++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->scriptControl) {
            D_8009C26B = 1;
            *(s16 *)((u8 *)obj + 0x20) = 1;
            obj->unk69 = 0;
            *(s16 *)((u8 *)obj + 0x82) = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 12;
            obj->substate2++;
            obj->anim = D_80138D8C;
            func_800229FC(obj);
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.eventLock = 1;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->x.w += 0x14000;
        D_800A5398.x.w += 0x14000;
        obj->velY += 32;
        if (obj->velY > 1280) {
            obj->velY = 1280;
        }
        obj->y.w += obj->velY * 256;
        {
            s32 ground;
            {
                if (func_800436CC((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i + 16)) {
                    ground = 1;
                    goto groundChecked;
                }
                ground = func_800436CC((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i + 16) != 0;
            }
        groundChecked:
            if (ground) {
                *(s16 *)((u8 *)obj + 0x20) = 10;
                obj->unk69 = 0;
                *(s16 *)((u8 *)obj + 0xAC) = 11;
                obj->substate2++;
                obj->anim = D_80138D88;
                func_800229FC(obj);
            }
        }
        break;
    case 3:
        func_80022A50(obj);
        if (--obj->timer == 0) {
            obj->substate++;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *D_80138D70;
extern void *D_80138D80;

/* Use halfword facing stores to keep the state and animation updates ordered. */
/* On contact, turn toward the player and wait for message 5 to finish. */
void func_8012BF60(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->substate2) {
    case 0:
        *(u16 *)((u8 *)obj + 0x2E) = 1;
        obj->onFlaggedCell = 0;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        obj->substate2++;
        obj->anim = D_80138D80;
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        if (obj->onFlaggedCell) {
            D_800A5398.state = 5;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.eventLock = 1;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 5;
            obj->substate2++;
            *(u16 *)((u8 *)obj + 0x2E) = obj->onFlaggedCell & 1;
            obj->anim = D_80138D70;
            func_800229FC(obj);
            D_8009C26B = 2;
            obj->parent = func_800307AC(6, 5, &pos);
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifdef VERSION_JP
            D_800A5398.state = 1;
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.eventLock = 0;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->substate = 2;
            obj->substate2 = 0;
#else
            obj->substate = 2;
            obj->substate2 = 1;
            obj->onFlaggedCell = 1;
#endif
        }
        break;
    }
}

/* Advance on event state 3 or show message 6 and release the player. */
void func_8012C110(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->substate2) {
    case 0:
        obj->onFlaggedCell = 0;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        obj->substate2++;
        obj->anim = D_80138D80;
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        if (D_8009C26B == 3) {
            obj->substate++;
            obj->substate2 = 0;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.eventLock = 1;
        } else if (obj->onFlaggedCell) {
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.eventLock = 1;
            /* Keep the message pointer store ahead of the animation change. */
            *(Obj **)((u8 *)obj + 0x90) = func_800307AC(6, 6, &pos);
            *(s16 *)((u8 *)obj + 0xAC) = 5;
            obj->substate2++;
            *(u16 *)((u8 *)obj + 0x2E) = obj->onFlaggedCell & 1;
            obj->anim = D_80138D70;
            func_800229FC(obj);
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->onFlaggedCell = 0;
            obj->substate2 = 0;
            D_800A5398.state = 1;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.eventLock = 0;
            func_8001E220(173, 0, 1);
        }
        break;
    }
}
