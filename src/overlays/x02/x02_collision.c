#include "common.h"
#include "agentS_obj.h"

void func_801170C0(Obj *obj);
void func_80117378(Obj *obj);

/* Select an interaction on contact and dispatch the active dialogue. */
void func_801175FC(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk68) {
            switch (obj->unkC) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                obj->unk5 = 2;
                obj->unk6 = 0;
                break;
            case 7:
                obj->unk5 = 1;
                obj->unk6 = 0;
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

    obj->unk6C = D_8011BA98[obj->unk3].box[0];
    obj->unk6E = D_8011BA98[obj->unk3].box[1];
    obj->unk70 = D_8011BA98[obj->unk3].box[2];
    obj->unk72 = D_8011BA98[obj->unk3].box[3];
    obj->unk1E = D_8011BA98[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8011BA98[obj->unk3].idx];
    obj->unk24 = D_8011BA98[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 0;
    if (obj->unk3 == 9) {
        obj->unkD = 1;
        obj->unk8 = GetClut(144, 496);
    }
    if (obj->unk3 == 1) {
        obj->unkD = 0x81;
        obj->unk8 = GetClut(128, 505);
        obj->unk3C = D_1F8002C8[15];
    }
    if (obj->unk3 != 0) {
        obj->unk0 = 2;
    }
    flags = obj->unk1C;
    state = obj->unk4 + 1;
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C = flags | 0x80;
    obj->unk4 = state;
}

/* Initialize the actor and update its contact dialogue while active. */
void func_80117884(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_801176BC(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (obj->unk68) {
                switch (obj->unkC) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    obj->unk5 = 2;
                    obj->unk6 = 0;
                    break;
                case 7:
                    obj->unk5 = 1;
                    obj->unk6 = 0;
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
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
