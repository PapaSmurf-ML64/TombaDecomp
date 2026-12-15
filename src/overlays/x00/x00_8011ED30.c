#include "common.h"

extern void *D_8013A494, *D_8013A498, *D_8013A49C;

/* Carry the player between the two endpoints and animate the linked sprite. */
void func_8011ED30(Obj *obj) {
    Obj *child;
    s16 offset;

    switch (obj->unk6) {
    case 0:
        obj->unk88 = 0;
        obj->unk24 = D_8013A494;
        obj->unk80 = obj->unk40->h.i - D_800A5398.unk40->h.i;
        obj->unk82 = 0;
        func_800229FC(obj);
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk40->h.i++;
        D_800A5398.unk40->h.i = obj->unk40->h.i;
        child = obj->unk90;
        child->unk40->h.i = D_800A5398.unk40->h.i - 6;
        obj->y.h.i = obj->unk7C + func_8002293C((u8)(obj->unk88 += 4), 4);
        func_80022A50(obj);
        func_80022A50(child);
        if (obj->unk40->h.i > 566 && D_800A5398.unk5 != 4) {
            child = obj->unk90;
            child->unk24 = D_8013A498;
            func_800229FC(child);
            obj->unk40->h.i = 566;
            child->unk40->h.i = obj->unk40->h.i - 5;
            obj->unk69 = 0;
            obj->unk20 = 32;
            obj->unk6++;
            D_800A5398.unk2E = 0;
            D_8009B698[9] = 20;
            D_800A5398.unk9C = 1;
            D_800A5398.unk7C = 304;
            D_800A5398.unk4 = 6;
            D_800A5398.unk69 = 0;
            D_800A544A = 0;
            D_800A5398.unk80 = 0;
            D_800A5398.unk82 = 0;
            D_800A5398.unk7E = 0;
            D_800A5398.unk5 = 4;
            D_800A5398.unk6 = 0;
        }
        break;
    case 2:
        child = obj->unk90;
        func_80022A50(obj);
        func_80022A50(child);
        obj->y.h.i = obj->unk7C + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (D_800A5398.unk69) {
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk20 = 60;
            obj->unk6 = 3;
            obj->unk7C = obj->y.h.i;
        }
        break;
    case 3:
        child = obj->unk90;
        func_80022A50(obj);
        func_80022A50(child);
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        obj->unk7C++;
        if (--obj->unk20 > 0) {
            if (obj->unk20 == 20) {
                child = obj->unk90;
                child->unk24 = D_8013A49C;
                func_800229FC(child);
            }
        } else {
            child = obj->unk90;
            child->unkF = 30;
            obj->unk6++;
        }
        /* fall through */
    case 4:
        child = obj->unk90;
        func_80022A50(obj);
        func_80022A50(child);
        obj->y.h.i = obj->unk7C + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (D_800A5398.unk5 == 3) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 5:
        if (--obj->unk20 == 0) {
            child = obj->unk90;
            child->y.h.i += 4;
            obj->unk20 = 58;
            obj->unk6++;
        }
        break;
    case 6:
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        obj->unk7C--;
        if (--obj->unk20 > 0) {
            if (obj->unk20 == 40) {
                func_8001E220(8, 0, 0);
                D_800A5398.unk4 = 5;
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
            }
            if (obj->unk20 == 20) {
                child = obj->unk90;
                child->unk24 = D_8013A498;
                func_800229FC(child);
                child->unkF = -10;
            }
        } else {
            D_800A547C->unk4 = 3;
            obj->unk6++;
        }
        break;
    case 7:
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        obj->y.h.i = obj->unk7C + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (D_8009C227 == 3) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 8:
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        obj->y.h.i = obj->unk7C + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (--obj->unk20 == 0) {
            D_800A5398.unk2E ^= 1;
            child = obj->unk90;
            child->unk2E ^= 1;
            obj->unk6++;
        }
        break;
    case 9:
        func_80022A50(obj->unk90);
        func_80022A50(obj);
        obj->unk40->h.i--;
        D_800A5398.unk40->h.i = obj->unk40->h.i;
        child = obj->unk90;
        child->unk40->h.i = D_800A5398.unk40->h.i + 6;
        obj->y.h.i = obj->unk7C + func_8002293C((u8)(obj->unk88 += 4), 4);
        if (obj->unk40->h.i <= 296) {
            D_800A5398.unk2E = 1;
            D_8009B698[9] = 14;
            D_800A5398.unk9C = 1;
            D_800A5398.unk7C = -256;
            D_800A5398.unk4 = 6;
            D_800A5398.unk69 = 0;
            D_800A5398.unk7E = 0;
            D_800A5398.unk5 = 4;
            D_800A5398.unk6 = 0;
            obj->unk20 = 64;
            obj->unk6++;
        }
        break;
    case 10:
        child = obj->unk90;
        func_80022A50(obj);
        func_80022A50(child);
        offset = func_8002293C((u8)(obj->unk88 += 4), 4);
        obj->y.h.i = obj->unk7C + offset;
        obj->unk7C++;
        if (--obj->unk20 > 0) {
            if (obj->unk20 == 20) {
                child = obj->unk90;
                child->unk24 = D_8013A49C;
                func_800229FC(child);
            }
        } else {
            child = obj->unk90;
            child->unk4 = 2;
            obj->unk4 = 2;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA7 = 0;
        }
        break;
    }
}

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
