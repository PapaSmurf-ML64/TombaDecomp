#include "common.h"

typedef struct {
    s16 command;
    s16 argument;
} X06Command;

extern X06Command *D_8011F6C0[];
extern void *D_80121FBC[];
extern u8 D_800771FC[];
#if defined(VERSION_EU) || defined(VERSION_JP)
s32 func_eu0_x06_8011DE20(void);
#define func_8011D6A8 func_eu0_x06_8011DE20
#else
s32 func_8011D6A8(void);
#endif

/* Choose the result script and advance its dialogue and player-control commands. */
void func_8011D890(Obj *obj) {
    X06Command *step;
    void *anim;
    s32 model;
    s32 unused[4]; /* Keep the 56-byte frame. */

    switch (obj->state) {
    case 0:
        obj->animSelect = 6;
        switch (func_8011D6A8()) {
        case 0:
            if (D_8009C40C[0x59]) {
                obj->animSelect = 5;
            } else {
                obj->animSelect = 4;
            }
            break;
        case 1:
            if (D_8009C40C[0x58]) {
                obj->animSelect = 3;
            } else {
                obj->animSelect = 2;
            }
            break;
        case 2:
            if (D_8009C40C[0x57]) {
                obj->animSelect = 1;
            } else {
                obj->animSelect = 0;
            }
            break;
        default:
            if (D_8009C40C[0x57]) {
                obj->animSelect = 1;
            }
            if (D_8009C40C[0x58]) {
                obj->animSelect = 3;
            }
            if (D_8009C40C[0x59]) {
                obj->animSelect = 5;
            }
            break;
        }
        obj->active = 2;
        obj->unk1E = 8;
        obj->unkB6 = 0;
        obj->unkD = 1;
        obj->unk8 = GetClut(144, 480);
        /* Load both resources before storing either pointer. */
        model = D_1F8002C8[3];
        anim = D_80121FBC[0];
        obj->model = model;
        obj->anim = anim;
        func_800229FC(obj);
        obj->unkA = 0;
        obj->depth = 0;
        obj->dirFlags = 0;
        obj->unk28 = D_800771FC;
        obj->timer = 0;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
        step = D_8011F6C0[obj->animSelect];
        step += obj->unkB6;
        switch (step->command) {
        case 0:
            break;
        case 1:
            if (!obj->timer) {
                obj->timer = step->argument;
            } else if (--obj->timer == 0) {
                obj->unkB6++;
            }
            break;
        case 2:
            switch (obj->substate) {
            case 0:
                obj->anim = D_80121FBC[1];
                func_800229FC(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* Fall through. */
            case 1:
                if (D_8009BCA2 == 1) {
                    obj->substate = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->substate) {
            case 0:
                obj->anim = D_80121FBC[1];
                func_800229FC(obj);
                obj->dirFlags = 1;
                obj->substate++;
                /* Fall through. */
            case 1:
                if (obj->xRef->h.i < 196) {
                    obj->dirFlags = 0;
                }
                if (obj->xRef->h.i > 244) {
                    obj->dirFlags = 1;
                }
                func_80022618(obj, obj->dirFlags);
                if (D_800A5398.xRef->h.i > 144) {
                    D_800A5398.xRef->h.i = 144;
                    obj->substate = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 4:
            obj->anim = D_80121FBC[2];
            obj->dirFlags = 1;
            func_800229FC(obj);
            obj->parent = func_80030734(2, step->argument, 220, 126);
            obj->unkB6++;
            break;
        case 5:
            obj->anim = D_80121FBC[0];
            obj->dirFlags = 1;
            func_800229FC(obj);
            obj->parent = func_80030734(2, step->argument, 220, 126);
            obj->unkB6++;
            break;
        case 6:
            if (obj->parent->state >= 2) {
                obj->anim = D_80121FBC[0];
                func_800229FC(obj);
                obj->parent->state++;
                obj->unkB6++;
            }
            break;
        case 7:
            func_80029788(step->argument, 1, 1);
            obj->unkB6++;
            break;
        case 8:
            func_80029A84();
            func_80031124(step->argument, 3);
            obj->unkB6++;
            break;
        case 9:
            func_8001E220(step->argument, 0, 0);
            obj->unkB6++;
            break;
        case 10:
            switch (obj->substate) {
            case 0:
                if (D_8009C40C[step->argument]) {
                    obj->unkB6++;
                    break;
                }
                switch (step->argument) {
                case 0x57:
                    func_8001E220(0x85, 0, 1);
                    break;
                case 0x58:
                    func_8001E220(0x86, 0, 1);
                    break;
                case 0x59:
                    func_8001E220(0x87, 0, 1);
                    break;
                }
                obj->timer = 360;
                obj->substate++;
                break;
            case 1:
                if (--obj->timer == 0) {
                    obj->substate = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 11:
            func_8001E31C(step->argument, 0);
            obj->unkB6++;
            break;
        case 12:
            switch (obj->substate) {
            case 0:
                if (D_8009C10C[step->argument] == 0xFF) {
                    obj->unkB6++;
                    break;
                }
                func_8001E31C(step->argument, 0);
                obj->timer = 360;
                obj->substate++;
                break;
            case 1:
                if (--obj->timer == 0) {
                    obj->substate = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 13:
            D_800A5398.state = 5;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009BCA0.unk7 = 1;
            obj->unkB6++;
            break;
        case 14:
            D_800A5398.unkB2 = 0;
            D_800A5398.state = 1;
            D_800A5398.substate = 0;
            D_800A5398.substate2 = 0;
            D_8009BCA0.unk7 = 0;
            obj->unkB6++;
            break;
        case 15:
            if (D_800A5398.xRef->h.i > 104) {
                D_800A5398.xRef->h.i = 104;
            }
            break;
        }
        if (obj->animSelect != 6 && func_80022E44(obj)) {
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

#ifndef VERSION_JP
extern s16 D_1F80017E;

/* Test camera-relative bounds and submit visible objects by draw type. */
s32 func_8011DF14(Obj *obj) {
    if (!obj->active) {
        return 0;
    }
    obj->inView = 0;
    if ((u16)(obj->xRef2->h.i - D_1F80017E + 400) > 800) {
        return 0;
    }
    if ((u16)(obj->xRef->h.i - D_1F800176 + 200) > 900) {
        return 0;
    }
    if ((u16)(D_1F800186 - obj->y.h.i + 160) > 560) {
        return 0;
    }
    obj->inView = 1;
    switch (obj->dispatchList & 0x7F) {
    case 1:
        func_80018BC8(obj);
        break;
    case 2:
        func_80018C04(obj);
        break;
    case 3:
        func_80018C40(obj);
        break;
    case 4:
        func_80018C8C(obj);
        break;
    case 5:
        func_80018D04(obj);
        break;
    case 7:
        func_80018D40(obj);
        break;
    case 8:
        func_80018CC8(obj);
        break;
    }
    return 1;
}
#endif

extern void *D_80122360[];

/* Animate the object, then spin through an arc and release it offscreen. */
void func_8011E068(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->unkD = 0;
        obj->unk1E = 3;
        obj->depth = 0xF0;
        obj->unkA = 2;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->rot = 0;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->model = D_1F8002C8[2];
        obj->anim = D_80122360[obj->variant];
        func_800229FC(obj);
        break;
    case 1:
#ifdef VERSION_JP
        func_80022C08(obj, 160);
#else
        func_8011DF14(obj);
#endif
        func_80022A50(obj);
        break;
    case 2:
#ifdef VERSION_JP
        func_80022C08(obj, 160);
#else
        func_8011DF14(obj);
#endif
        switch (obj->substate) {
        case 0:
            obj->unkB = 1;
            obj->depth = 4;
            obj->active = 2;
            obj->velY = -1024;
            obj->unk28 = D_8007722C;
            obj->substate++;
            obj->anim = D_80122360[3];
            func_800229FC(obj);
            break;
        case 1:
            if (obj->velY > 0) {
                obj->anim = D_80122360[1];
                func_800229FC(obj);
                obj->substate++;
            }
            /* Fall through. */
        case 2:
            func_80022A50(obj);
            func_80022618(obj, 1 - obj->dirFlags);
            obj->velY += 64;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY << 8;
            if (!obj->inView) {
                obj->state++;
            }
            break;
        }
        if (obj->dirFlags & 1) {
            obj->rot = (obj->rot + 20) & 255;
        } else {
            obj->rot = (obj->rot - 20) & 255;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
