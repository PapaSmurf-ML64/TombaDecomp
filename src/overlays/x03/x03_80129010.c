#include "common.h"

extern SBoxAttr D_80135108[];
extern u8 D_8009C12F;

/* The continuation phase occupies two bytes in this actor. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

#ifdef VERSION_JP
/* Run the JP area warp transition helper shared by x03 triggers. */
static void x03_jp_warp_80128ADC(Obj *obj, s32 a1) {
    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            func_8001F158((s16)a1);
            D_800A5398.state = 5;
            D_800A5398.substate = 98;
            D_8009BCA7 = 1;
            D_8009BCA0.unk3D = 3;
            obj->substate2++;
            break;
        case 1:
            if (D_8009BCA0.unk3D == 1) {
                D_1F8001CC = 1;
                D_1F8001CD = a1;
                D_1F8001C6 = 2;
                func_80020C00(0);
                func_80017154(1, D_8001F1C0);
                obj->substate = 10;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            D_8009BCA0.unk3D = 4;
            func_8002065C();
            obj->substate2++;
            /* fall through */
        case 1:
            if (!D_8009BCA0.unk3D) {
                D_800A5398.unkB2 = 0;
                D_800A5398.state = 1;
                D_800A5398.substate = 0;
                D_800A5398.substate2 = 0;
                D_8009BCA7 = 0;
                func_8001E31C(22, 0);
                obj->substate = 0;
            }
            break;
        }
        /* fall through */
    case 10:
        D_8009C0FC = 10;
        D_8009C0FE = 0;
        D_8009C108 = 0;
        D_1F8001D4->exitRequest = 7;
        D_1F8001D4->step = 0;
        break;
    }
}
#endif

/* Move the player onto the actor and run the departure sequence. */
void func_80129010(Obj *obj) {
    /* Preserve the unused stack space in this event handler. */
#ifdef VERSION_JP
    u8 unused[16];
#else
    u8 unused[16];
#endif
    s16 *playerY;
    s32 targetY;

    func_80022A50(obj);
    switch (obj->substate2) {
    case 0:
        D_800A5398.state = 5;
        D_800A5398.substate = 101;
        D_800A5398.substate2 = 0;
        D_800A5398.dirFlags = 0;
        D_800A5398.velY2 = -512;
        D_800A5398.unk9C = 1;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        D_800A5398.xRef->h.i = obj->xRef->h.i;
        func_800EDDDC(&D_800A5398, 20, 0);
        obj->timer = 120;
#else
        if (D_8009C12F != 0xFF) {
            func_800EDDDC(&D_800A5398, 20, 0);
            obj->timer = 120;
        } else {
            func_800EDDDC(&D_800A5398, 20, 0);
            obj->timer = 60;
        }
#endif
        obj->substate2 = 2;
        break;
    case 2:
        if (--obj->timer <= 0) {
#ifdef VERSION_JP
            func_800EDEBC(&D_800A5398, 21);
            obj->substate2++;
#else
            D_800A5398.velX = (obj->xRef->w - D_800A5398.xRef->w) >> 6;
            /* Keep the player offset on the subtrahend. */
            targetY = D_800A5398.y.w + 0x1600;
            D_800A5398.velY = (obj->y.w - targetY) >> 6;
            D_800A5398.velY2 = -0x480;
            obj->timer = 64;
            func_800EDEBC(&D_800A5398, 21);
            obj->substate2++;
#endif
        }
        break;
    case 3:
#ifdef VERSION_JP
        D_800A5398.y.w += D_800A5398.velY2 * 256;
        D_800A5398.velY2 += 16;
        if (D_800A5398.velY2 > 0) {
            D_800A5398.unk9C = 2;
            D_800A5398.velY2 = 0;
            obj->substate2++;
        }
#else
        D_800A5398.xRef->w += D_800A5398.velX;
        D_800A5398.y.w += D_800A5398.velY;
        D_800A5398.y.w += D_800A5398.velY2 * 256;
        D_800A5398.velY2 += 32;
        if (--obj->timer <= 0) {
            func_800EDDDC(&D_800A5398, 13, 0);
            D_800A5398.xRef->h.i = obj->xRef->h.i;
            D_800A5398.y.h.i = obj->y.h.i - 16;
            D_800A5398.velY2 = 0;
            obj->substate2++;
        }
#endif
        break;
    case 4:
#ifdef VERSION_JP
        D_800A5398.y.w += D_800A5398.velY2 * 256;
        D_800A5398.velY2 += 16;
        if (D_800A5398.y.h.i > obj->y.h.i - 16) {
            D_800A5398.y.h.i = obj->y.h.i - 16;
            D_800A5398.state = 5;
            D_800A5398.substate = 101;
            D_800A5398.substate2 = 0;
            D_800A5398.dirFlags = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.eventLock = 1;
            D_800A5398.xRef->h.i = obj->xRef->h.i;
            D_800A5398.y.h.i = obj->y.h.i - 16;
            func_800EDDDC(&D_800A5398, 13, 0);
            obj->substate2 = 10;
        }
#else
        /* Reuse the same coordinate address across both alignment stores. */
        playerY = &D_800A5398.y.h.i;
        *playerY = obj->y.h.i - 16;
        D_800A5398.state = 5;
        D_800A5398.substate = 101;
        D_800A5398.substate2 = 0;
        D_800A5398.dirFlags = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.eventLock = 1;
        D_800A5398.xRef->h.i = obj->xRef->h.i;
        *playerY = obj->y.h.i - 16;
        func_800EDDDC(&D_800A5398, 13, 0);
        obj->substate2 = 10;
#endif
        break;
    case 10:
        obj->substate2 = 70;
        break;
    case 50:
        func_8001E220(35, 0, 0);
#ifndef VERSION_JP
        obj->timer = 200;
#endif
        obj->substate2 = 120;
        NEXT_PHASE(obj) = 254;
        break;
    case 70:
        obj->unk69 = 0;
        if (D_8009C12F != 0xFF) {
            obj->substate2 = 71;
            obj->anim = D_80135108[obj->subtype].anims[1];
            func_80022A24(obj, 0);
        } else {
            obj->anim = D_80135108[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->timer = 60;
            obj->substate2 = 75;
        }
        break;
    case 71:
        obj->substate2++;
        break;
    case 72:
        obj->substate2++;
        break;
    case 73:
        obj->anim = D_80135108[obj->subtype].anims[0];
        func_80022A24(obj, 0);
        obj->timer = 100;
        obj->substate2++;
        break;
    case 74:
        if (--obj->timer == 0) {
            obj->anim = D_80135108[obj->subtype].anims[2];
            func_80022A24(obj, 0);
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 75:
        if (--obj->timer == 0) {
            obj->anim = D_80135108[obj->subtype].anims[3];
            func_80022A24(obj, 0);
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 76:
        if (--obj->timer == 0) {
            obj->anim = D_80135108[obj->subtype].anims[3];
            func_80022A24(obj, 0);
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 77:
        if (--obj->timer == 0) {
            obj->anim = D_80135108[obj->subtype].anims[3];
            func_80022A24(obj, 0);
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 78:
        if (--obj->timer == 0) {
            obj->anim = D_80135108[obj->subtype].anims[4];
            func_80022A24(obj, 0);
            obj->substate2++;
        }
        break;
    case 79:
        obj->timer = 100;
        obj->substate2++;
        /* fall through */
    case 80:
        D_800A5398.xRef->h.i = obj->xRef->h.i;
        D_800A5398.y.h.i = obj->y.h.i - 16;
        if (--obj->timer == 0) {
            obj->velY2 = -512;
            obj->anim = D_80135108[obj->subtype].anims[5];
            func_80022A24(obj, 0);
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 81:
        D_800A5398.xRef->h.i = obj->xRef->h.i;
        D_800A5398.y.h.i = obj->y.h.i - 16;
        if (--obj->timer == 0) {
            obj->dirFlags = 0;
            obj->anim = D_80135108[obj->subtype].anims[5];
            func_80022A24(obj, 0);
            obj->timer = 60;
            obj->velX2 = -80;
            obj->substate2++;
            obj->velX2 = (obj->dirFlags & 1) ? -160 : 160;
        } else {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        break;
    case 82:
        D_800A5398.xRef->h.i = obj->xRef->h.i;
        D_800A5398.y.h.i = obj->y.h.i - 16;
        if (!obj->inView) {
            if (D_8009C12F != 0xFF) {
                D_800A5398.inView = 0;
                func_8001E31C(35, 0);
#ifdef VERSION_JP
                obj->substate2 = 120;
#else
                obj->timer = 360;
#endif
            } else {
                D_800A5398.inView = 0;
#ifdef VERSION_JP
                obj->substate2 = 120;
#else
                obj->timer = 8;
#endif
            }
#ifndef VERSION_JP
            obj->substate2 = 120;
#endif
            NEXT_PHASE(obj) = 254;
        } else {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        break;
    case 90:
        obj->anim = D_80135108[obj->subtype].anims[1];
        func_80022A24(obj, 0);
        obj->substate2 = 91;
        break;
    case 91:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = D_80135108[obj->subtype].anims[1];
            func_80022A24(obj, 0);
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
#ifdef VERSION_JP
        obj->timer = 200;
#endif
        obj->substate2 = 121;
        break;
    case 121:
        if (--obj->timer == 0) {
            obj->substate2 = 122;
        }
        break;
    case 122:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA0.unk6 = 0;
        D_8009BCA8 = 0;
        D_800A5398.unk9C = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.state = 5;
        D_800A5398.substate = 101;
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
void func_80129A28(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135108[obj->subtype].box[0];
    obj->unk6E = D_80135108[obj->subtype].box[1];
    obj->unk70 = D_80135108[obj->subtype].box[2];
    obj->unk72 = D_80135108[obj->subtype].box[3];
    obj->unk1E = D_80135108[obj->subtype].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->model = D_1F8002C8[D_80135108[obj->subtype].idx];
    if (D_8009C12F != 0xFF) {
        obj->anim = D_80135108[obj->subtype].anims[1];
    } else {
        obj->anim = D_80135108[obj->subtype].anims[2];
    }
    func_800229FC(obj);
    flags = obj->dispatchList;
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

extern u8 D_8009C36C, D_8009C3FC;

/* Start the progress event and prepare the transition to stage 10. */
void func_80129BE0(Obj *obj) {
    u8 step;

    switch (obj->state) {
    case 0:
        func_80129A28(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->subtype != 0) break;
        switch (obj->substate) {
        case 0:
            if (!(D_8009C36C && D_8009C12F == 0xFF)) {
                s32 active = D_8009BCA8 == 1 && D_8009BCA9 == 0x42;
                if (!active) break;
            }
            {
                D_8009C36C = 0;
                if (D_8009C12F != 0xFF) func_80029944(0x42, 5);
                obj->substate++;
                obj->substate2 = 0;
            }
            break;
        case 1:
            func_80129010(obj);
            break;
        }
        break;
    case 2:
#ifdef VERSION_JP
        x03_jp_warp_80128ADC(obj, 7);
#else
        step = obj->substate;
        switch (step) {
        case 0:
            obj->substate++;
            obj->substate2 = 0;
            func_8001F158(7);
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                D_800A5398.state = 5;
                D_800A5398.substate = 98;
                D_8009BCA7 = 1;
                D_8009BCA0.unk3D = 3;
                obj->substate2++;
                break;
            case 1:
                if (D_8009BCA0.unk3D == 1) {
                    if (!D_8009C3FC) {
                        D_1F8003D0 = 0;
                        D_8009C3FC = 1;
                    } else {
                        D_1F8003D0 = 1;
                    }
                    D_1F8001CC = 1;
                    D_1F8001CD = 7;
                    D_1F8001C6 = 2;
                    func_80020C00(0);
                    func_80017154(1, D_8001F1C0);
                    obj->substate++;
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        case 2:
            D_8009C0FC = 10;
            D_8009C0FE = 0;
            D_8009C108 = 0;
            D_1F8001D4->exitRequest = 7;
            D_1F8001D4->step = 0;
            break;
        }
#endif
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

#ifdef VERSION_JP
/* Unused duplicate of the JP area warp helper emitted at the end of this TU. */
void func_80129974(Obj *obj, s32 a1) {
    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->substate2 = 0;
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            func_8001F158((s16)a1);
            D_800A5398.state = 5;
            D_800A5398.substate = 98;
            D_8009BCA7 = 1;
            D_8009BCA0.unk3D = 3;
            obj->substate2++;
            break;
        case 1:
            if (D_8009BCA0.unk3D == 1) {
                D_1F8001CC = 1;
                D_1F8001CD = a1;
                D_1F8001C6 = 2;
                func_80020C00(0);
                func_80017154(1, D_8001F1C0);
                obj->substate = 10;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            D_8009BCA0.unk3D = 4;
            func_8002065C();
            obj->substate2++;
            /* fall through */
        case 1:
            if (!D_8009BCA0.unk3D) {
                D_800A5398.unkB2 = 0;
                D_800A5398.state = 1;
                D_800A5398.substate = 0;
                D_800A5398.substate2 = 0;
                D_8009BCA7 = 0;
                func_8001E31C(22, 0);
                obj->substate = 0;
            }
            break;
        }
        /* fall through */
    case 10:
        D_8009C0FC = 10;
        D_8009C0FE = 0;
        D_8009C108 = 0;
        D_1F8001D4->exitRequest = 7;
        D_1F8001D4->step = 0;
        break;
    }
}
#endif
