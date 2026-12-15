#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011ED30", func_8011ED30);

extern void *D_8013A494, *D_8013A498;
void func_8011EAEC(Obj *);

/* Dispatch the paired event, then move left with a vertical oscillation. */
void func_8011F4B4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_8011EAEC(obj);
        break;
    case 1:
        func_8011ED30(obj);
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            obj->unk69 = 0;
            obj->unk88 = 0;
            obj->unk24 = D_8013A494;
            obj->unk7E = obj->y.h.i;
            func_800229FC(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            obj->unk40->h.i--;
            obj->y.h.i = obj->unk7C + func_8002293C(++obj->unk88 & 0xFF, 4);
            func_80022A50(obj);
            if (obj->unk40->h.i < 296) {
                obj->unk40->h.i = 296;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    }
}

/* Create the companion sprite and run the event while the object is visible. */
void func_8011F5F4(Obj *obj) {
    Obj *child;
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        switch (obj->unk5) {
        case 0:
            obj->unk6C = 20;
            obj->unk6E = 40;
            obj->unk70 = 12;
            obj->unk72 = 24;
            obj->unk3C = D_1F8002D4[0];
            obj->unk1E = 8;
            obj->unkD = 0;
            obj->unkA = 0;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unkF = 4;
            child = func_800183E4();
            if (child) {
                child->unk0 = 1;
                child->unk2 = 4;
                child->x.w = obj->x.w;
                child->y.w = obj->y.w + (16 << 16);
                child->z.w = obj->z.w;
                child->unk1E = obj->unk1E;
                child->unkF = -10;
                child->unkD = 0;
                child->unkA = 0;
                child->unk2E = 1;
                child->unk3C = D_1F8002D4[0];
                child->unk1D = obj->unk1D;
                child->unk24 = D_8013A498;
                func_800229FC(child);
                obj->unk90 = child;
                child->unk4 = 1;
            }
            obj->unk5++;
            break;
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk1) func_8011F4B4(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
