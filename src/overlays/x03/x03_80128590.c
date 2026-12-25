#include "common.h"

extern u8 D_8009C258;
extern SBoxAttr D_801350CC[];

/* Move left and down to a fixed point, then wait twice and set the event flag. */
void func_80128590(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags = 0;
        obj->unk30 = obj->xRef->h.i;
        obj->unk34 = obj->y.h.i;
        obj->velX2 = -384;
        obj->velY2 = 32;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->subtype = 1;
        obj->model = D_1F8002C8[D_801350CC[obj->subtype].idx];
        obj->substate2++;
        break;
    case 1:
        func_80022A50(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->unk84 = (obj->unk84 + 4) & 0xFFF;
        obj->y.h.i = func_8002293C(obj->rot, 64) + obj->unk34;
        if (obj->xRef->h.i < 4860) {
            obj->xRef->h.i = 4860;
            obj->velY2 = 64;
            obj->substate2++;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 8;
        if (obj->velY2 > 384) {
            obj->velY2 = 384;
        }
        if (obj->y.h.i > -2402) {
            obj->y.h.i = -2402;
            obj->velY2 = 0;
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->timer <= 0) {
            obj->substate = 0;
            obj->substate2 = 0;
            D_8009C258 = 1;
        }
        break;
    }
}

extern u8 D_8009C12F;

/* Move upward with the player held 16 units above the actor. */
void func_80128780(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX2 = 128;
        obj->velY2 = -16;
        obj->dirFlags = 0;
        obj->unk34 = obj->y.w;
        D_8009BCA0.unk1 = 1;
        obj->anim = D_801350CC[obj->subtype].anims[5];
        func_800229FC(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->unk84 = (obj->unk84 + 4) & 0xFFF;
        obj->y.w = obj->unk34 + ((u32)func_8002293C(obj->rot, 64) << 16);
        obj->unk34 += obj->velY2 * 256;
        obj->velY2 -= 16;
        if (obj->velY2 < -384) {
            obj->velY2 = -384;
        }
        D_800A53D8[1] = obj->xRef->h.i;
        D_800A53AE = obj->y.h.i - 16;
        if (obj->inView == 0) {
            D_8009C12F = 2;
            obj->state = 3;
        }
        break;
    }
}

/* Select the update for the current substate. */
void func_80128900(Obj *obj) {
    switch (obj->substate) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_80128590(obj);
        break;
    case 2:
        func_80128780(obj);
        break;
    }
}

/* Show message 15 on interaction and restore the player when it finishes. */
void func_8012897C(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            s32 facing;

            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            pos = *(SPos *)&obj->x;
            obj->parent = func_800307AC(2, 15, &pos);
            obj->anim = D_801350CC[obj->subtype].anims[9];
            func_80022A24(obj, 0);
#ifdef VERSION_JP
            D_800A53C6 = 0;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->substate2++;
#else
            obj->dirFlags = obj->onFlaggedCell & 1;
            facing = obj->xRef->h.i < D_800A5398.xRef->h.i;
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_800A53C6 = facing;
            obj->substate2++;
#endif
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->dirFlags = 1;
#endif
            obj->anim = D_801350CC[obj->subtype].anims[0];
            func_80022A24(obj, 0);
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA0.unk6 = 0;
            D_800A544A = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->onFlaggedCell = 0;
            obj->substate2 = 0;
        }
        break;
    }
    if (!obj->inView) {
        obj->state = 3;
    }
}

/* Animate or run the active substate. */
void func_80128B68(Obj *obj) {
    switch (obj->substate) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_8012897C(obj);
        break;
    }
}

void func_80127D6C(Obj *obj);
void func_80127F58(Obj *obj);
void func_80128148(Obj *obj);
void func_801282F0(Obj *obj);

/* Dispatch the actor variant and restrict player movement for variant 4. */
void func_80128BB8(Obj *obj) {
    switch (obj->unkBA) {
    case 0:
        switch (obj->substate) {
        case 0:
            func_80127D6C(obj);
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            func_80128148(obj);
            break;
        }
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            func_80127F58(obj);
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            func_801282F0(obj);
            break;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            func_80022A50(obj);
            break;
        case 1:
            func_80128590(obj);
            break;
        case 2:
            func_80128780(obj);
            break;
        }
        break;
    case 3:
        switch (obj->substate) {
        case 0:
            func_80022A50(obj);
            break;
        case 1:
            func_8012897C(obj);
            break;
        }
        break;
    case 4:
        if (!(D_8009C62B & 4) && D_800A53D8[1] > 160) {
            D_800A53D8[1] = 160;
        }
        func_80022A50(obj);
        break;
    }
}

/* Set subtype bounds, model and animation, then apply the area 2 override. */
void func_80128D7C(Obj *obj) {
    obj->unk6C = D_801350CC[obj->subtype].box[0];
    obj->unk6E = D_801350CC[obj->subtype].box[1];
    obj->unk70 = D_801350CC[obj->subtype].box[2];
    obj->unk72 = D_801350CC[obj->subtype].box[3];
    obj->unk1E = D_801350CC[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_801350CC[obj->subtype].idx];
    obj->anim = D_801350CC[obj->subtype].anims[obj->animSelect];
    func_800229FC(obj);
    /* Reset rotation before the area check. */
    *(volatile s32 *)&obj->rot = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    if (D_8009BCCA == 2) {
        obj->anim = D_801350CC[obj->subtype].anims[0];
        func_800229FC(obj);
        obj->active = 10;
        obj->unkD = 1;
        obj->unk8 = 0x784E;
    }
    obj->onFlaggedCell = 0;
    obj->depth = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Update the actor and wait for variant 3 to finish animating before release. */
void func_80128F34(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_80128D7C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128BB8(obj);
        break;
    case 2:
        if (obj->unkBA == 3) {
            func_80022E44(obj);
            func_80022A50(obj);
            if (obj->inView == 0) {
                obj->state = 3;
            }
        } else {
            obj->state++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
