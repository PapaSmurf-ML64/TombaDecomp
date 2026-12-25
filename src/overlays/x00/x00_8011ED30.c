#include "common.h"

extern void *D_8013A494, *D_8013A498, *D_8013A49C;

/* Carry the player between the two endpoints and animate the linked sprite. */
void func_8011ED30(Obj *obj) {
    Obj *child;
    s16 offset;

    switch (obj->substate2) {
    case 0:
        obj->unk88 = 0;
        obj->anim = D_8013A494;
        obj->velX = obj->xRef->h.i - D_800A5398.xRef->h.i;
        obj->velY = 0;
        func_800229FC(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->xRef->h.i++;
        D_800A5398.xRef->h.i = obj->xRef->h.i;
        child = obj->parent;
        child->xRef->h.i = D_800A5398.xRef->h.i - 6;
        obj->y.h.i = obj->velX2 + func_8002293C((u8)(obj->unk88 += 4), 4);
        func_80022A50(obj);
        func_80022A50(child);
        if (obj->xRef->h.i > 566 && D_800A5398.substate != 4) {
            child = obj->parent;
            child->anim = D_8013A498;
            func_800229FC(child);
            obj->xRef->h.i = 566;
            child->xRef->h.i = obj->xRef->h.i - 5;
            obj->unk69 = 0;
            obj->timer = 32;
            obj->substate2++;
            D_800A5398.dirFlags = 0;
            D_8009B698[9] = 20;
            D_800A5398.unk9C = 1;
            D_800A5398.velX2 = 304;
            D_800A5398.state = 6;
            D_800A5398.unk69 = 0;
            D_800A544A = 0;
            D_800A5398.velX = 0;
            D_800A5398.velY = 0;
            D_800A5398.velY2 = 0;
            D_800A5398.substate = 4;
            D_800A5398.substate2 = 0;
        }
        break;
    case 2:
        child = obj->parent;
        func_80022A50(obj);
        func_80022A50(child);
        obj->y.h.i = obj->velX2 + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (D_800A5398.unk69) {
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            obj->timer = 60;
            obj->substate2 = 3;
            obj->velX2 = obj->y.h.i;
        }
        break;
    case 3:
        child = obj->parent;
        func_80022A50(obj);
        func_80022A50(child);
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        obj->velX2++;
        if (--obj->timer > 0) {
            if (obj->timer == 20) {
                child = obj->parent;
                child->anim = D_8013A49C;
                func_800229FC(child);
            }
        } else {
            child = obj->parent;
            child->depth = 30;
            obj->substate2++;
        }
        /* fall through */
    case 4:
        child = obj->parent;
        func_80022A50(obj);
        func_80022A50(child);
        obj->y.h.i = obj->velX2 + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (D_800A5398.substate == 3) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer == 0) {
            child = obj->parent;
            child->y.h.i += 4;
            obj->timer = 58;
            obj->substate2++;
        }
        break;
    case 6:
        func_80022A50(obj->parent);
        func_80022A50(obj);
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        obj->velX2--;
        if (--obj->timer > 0) {
            if (obj->timer == 40) {
                func_8001E220(8, 0, 0);
                D_800A5398.state = 5;
                D_800A5398.substate = 0;
                D_800A5398.substate2 = 0;
            }
            if (obj->timer == 20) {
                child = obj->parent;
                child->anim = D_8013A498;
                func_800229FC(child);
                child->depth = -10;
            }
        } else {
            D_800A547C->state = 3;
            obj->substate2++;
        }
        break;
    case 7:
        func_80022A50(obj->parent);
        func_80022A50(obj);
        obj->y.h.i = obj->velX2 + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (D_8009C227 == 3) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 8:
        func_80022A50(obj->parent);
        func_80022A50(obj);
        obj->y.h.i = obj->velX2 + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (--obj->timer == 0) {
            D_800A5398.dirFlags ^= 1;
            child = obj->parent;
            child->dirFlags ^= 1;
            obj->substate2++;
        }
        break;
    case 9:
        func_80022A50(obj->parent);
        func_80022A50(obj);
        obj->xRef->h.i--;
        D_800A5398.xRef->h.i = obj->xRef->h.i;
        child = obj->parent;
        child->xRef->h.i = D_800A5398.xRef->h.i + 6;
        obj->y.h.i = obj->velX2 + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (obj->xRef->h.i <= 296) {
            D_800A5398.dirFlags = 1;
            D_8009B698[9] = 14;
            D_800A5398.unk9C = 1;
            D_800A5398.velX2 = -256;
            D_800A5398.state = 6;
            D_800A5398.unk69 = 0;
            D_800A5398.velY2 = 0;
            D_800A5398.substate = 4;
            D_800A5398.substate2 = 0;
            obj->timer = 64;
            obj->substate2++;
        }
        break;
    case 10:
        child = obj->parent;
        func_80022A50(obj);
        func_80022A50(child);
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        obj->velX2++;
        if (--obj->timer > 0) {
            if (obj->timer == 20) {
                child = obj->parent;
                child->anim = D_8013A49C;
                func_800229FC(child);
            }
        } else {
            child = obj->parent;
            child->state = 2;
            obj->state = 2;
            D_800A5398.state = 1;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009BCA7 = 0;
        }
        break;
    }
}

void func_8011EAEC(Obj *);

/* Dispatch the paired event, then move left with a vertical oscillation. */
void func_8011F4B4(Obj *obj) {
    switch (obj->substate) {
    case 0:
        func_8011EAEC(obj);
        break;
    case 1:
        func_8011ED30(obj);
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            obj->unk69 = 0;
            obj->unk88 = 0;
            obj->anim = D_8013A494;
            obj->velY2 = obj->y.h.i;
            func_800229FC(obj);
            obj->substate2++;
            /* fall through */
        case 1:
            obj->xRef->h.i--;
            obj->y.h.i = obj->velX2 + func_8002293C(++obj->unk88 & 0xFF, 4);
            func_80022A50(obj);
            if (obj->xRef->h.i < 296) {
                obj->xRef->h.i = 296;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    }
}

/* Create the companion sprite and run the event while the object is visible. */
void func_8011F5F4(Obj *obj) {
    Obj *child;
    u8 state = obj->state;

    switch (state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->unk6C = 20;
            obj->unk6E = 40;
            obj->unk70 = 12;
            obj->unk72 = 24;
            obj->model = D_1F8002D4[0];
            obj->unk1E = 8;
            obj->unkD = 0;
            obj->unkA = 0;
            obj->unk69 = 0;
            obj->onFlaggedCell = 0;
            obj->depth = 4;
            child = func_800183E4();
            if (child) {
                child->active = 1;
                child->type = 4;
                child->x.w = obj->x.w;
                child->y.w = obj->y.w + (16 << 16);
                child->z.w = obj->z.w;
                child->unk1E = obj->unk1E;
                child->depth = -10;
                child->unkD = 0;
                child->unkA = 0;
                child->dirFlags = 1;
                child->model = D_1F8002D4[0];
                child->unk1D = obj->unk1D;
                child->anim = D_8013A498;
                func_800229FC(child);
                obj->parent = child;
                child->state = 1;
            }
            obj->substate++;
            break;
        case 1:
            obj->state = state + 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->unk7 = 0;
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->inView) func_8011F4B4(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
