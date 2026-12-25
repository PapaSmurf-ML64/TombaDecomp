#include "common.h"

void func_801170C0(Obj *obj);
void func_80117378(Obj *obj);

/* Select an interaction on contact and dispatch the active dialogue. */
void func_801175FC(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->onFlaggedCell) {
            switch (obj->variant) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                obj->substate = 2;
                obj->substate2 = 0;
                break;
            case 7:
                obj->substate = 1;
                obj->substate2 = 0;
                break;
            case 6:
            case 8:
                break;
            }
        }
        break;
    case 1:
        func_801170C0(obj);
        break;
    case 2:
        func_80117378(obj);
        break;
    }
}

extern SBoxAttr D_8011BA98[];

/* Initialize bounds, animation and subtype-specific palette, then advance the state. */
void func_801176BC(Obj *obj) {
    u8 flags, state;

    obj->unk6C = D_8011BA98[obj->subtype].box[0];
    obj->unk6E = D_8011BA98[obj->subtype].box[1];
    obj->unk70 = D_8011BA98[obj->subtype].box[2];
    obj->unk72 = D_8011BA98[obj->subtype].box[3];
    obj->unk1E = D_8011BA98[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_8011BA98[obj->subtype].idx];
    obj->anim = D_8011BA98[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->unkD = 0;
    if (obj->subtype == 9) {
        obj->unkD = 1;
        obj->unk8 = GetClut(144, 496);
    }
    if (obj->subtype == 1) {
        obj->unkD = 0x81;
        obj->unk8 = GetClut(128, 505);
        obj->model = D_1F8002C8[15];
    }
    if (obj->subtype != 0) {
        obj->active = 2;
    }
    flags = obj->dispatchList;
    state = obj->state + 1;
    obj->unkA = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList = flags | 0x80;
    obj->state = state;
}

/* Initialize the actor and update its contact dialogue while active. */
void func_80117884(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        func_801176BC(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->onFlaggedCell) {
                switch (obj->variant) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    obj->substate = 2;
                    obj->substate2 = 0;
                    break;
                case 7:
                    obj->substate = 1;
                    obj->substate2 = 0;
                    break;
                case 6:
                case 8:
                    break;
                }
            }
            break;
        case 1:
            func_801170C0(obj);
            break;
        case 2:
            func_80117378(obj);
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeType2(obj);
        break;
    }
}
