#include "common.h"

extern void *D_8013EE08[];

/* Start the first event variant with animation 16. */
void func_801381B4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkF = -6;
        *(s16 *)&obj->unkAC = 16;
        obj->unk6++;
        obj->unk2E = 1 - obj->unk2E;
        obj->unk24 = D_8013EE08[16];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unkF = -6;
        *(s16 *)&obj->unkAC = 8;
        obj->unk6++;
        obj->unk2E = 1 - obj->unk2E;
        obj->unk24 = D_8013EE08[8];
        func_800229FC(obj);
        break;
    case 3:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        if (!obj->unk2E) {
            obj->unk40->w += 0x4000;
        } else {
            obj->unk40->w -= 0x4000;
        }
        break;
    case 4:
        *(s16 *)&obj->unkAC = 14;
        obj->unk6++;
        obj->unk24 = D_8013EE08[14];
        func_800229FC(obj);
        break;
    case 5:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        if (!obj->unk2E) {
            obj->unk40->w += 0x8000;
        } else {
            obj->unk40->w -= 0x8000;
        }
        break;
    case 6:
        *(s16 *)&obj->unkAC = 9;
        obj->unk6++;
        obj->unk24 = D_8013EE08[9];
        func_800229FC(obj);
        break;
    case 7:
        if (func_80022A50(obj)) {
            obj->unk6++;
        } else if (!obj->unk2E) {
            obj->unk40->w += 0x10000;
        } else {
            obj->unk40->w -= 0x10000;
        }
        break;
    case 8:
        *(s16 *)&obj->unkAC = 12;
        obj->unk6++;
        obj->unk24 = D_8013EE08[12];
        func_800229FC(obj);
        break;
    case 9:
        func_80022A50(obj);
        if (!obj->unk1) {
            obj->unk6++;
        } else {
            if (!obj->unk2E) {
                obj->unk40->w += 0x10000;
            } else {
                obj->unk40->w -= 0x10000;
            }
            obj->y.w -= 0x28000;
        }
        break;
    case 10:
        obj->unk6 = 0;
        obj->unk5++;
        break;
    }
}

/* Start the second event variant with animation 13. */
void func_801384AC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkF = -6;
        *(s16 *)&obj->unkAC = 13;
        obj->unk6++;
        obj->unk2E = 1 - obj->unk2E;
        obj->unk24 = D_8013EE08[13];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unkF = -6;
        *(s16 *)&obj->unkAC = 8;
        obj->unk6++;
        obj->unk2E = 1 - obj->unk2E;
        obj->unk24 = D_8013EE08[8];
        func_800229FC(obj);
        break;
    case 3:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        if (!obj->unk2E) {
            obj->unk40->w += 0x4000;
        } else {
            obj->unk40->w -= 0x4000;
        }
        break;
    case 4:
        *(s16 *)&obj->unkAC = 14;
        obj->unk6++;
        obj->unk24 = D_8013EE08[14];
        func_800229FC(obj);
        break;
    case 5:
        if (func_80022A50(obj)) {
            obj->unk6++;
        }
        if (!obj->unk2E) {
            obj->unk40->w += 0x8000;
        } else {
            obj->unk40->w -= 0x8000;
        }
        break;
    case 6:
        *(s16 *)&obj->unkAC = 9;
        obj->unk6++;
        obj->unk24 = D_8013EE08[9];
        func_800229FC(obj);
        break;
    case 7:
        if (func_80022A50(obj)) {
            obj->unk6++;
        } else if (!obj->unk2E) {
            obj->unk40->w += 0x10000;
        } else {
            obj->unk40->w -= 0x10000;
        }
        break;
    case 8:
        *(s16 *)&obj->unkAC = 12;
        obj->unk6++;
        obj->unk24 = D_8013EE08[12];
        func_800229FC(obj);
        break;
    case 9:
        func_80022A50(obj);
        if (!obj->unk1) {
            obj->unk6++;
        } else {
            if (!obj->unk2E) {
                obj->unk40->w += 0x10000;
            } else {
                obj->unk40->w -= 0x10000;
            }
            obj->y.w -= 0x28000;
        }
        break;
    case 10:
        obj->unk6 = 0;
        obj->unk5++;
        break;
    }
}

/* Alternate animation frames, time the event and dispatch its two variants. */
void func_801387A4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C3E9 == 1) {
            obj->unk20 = 0;
            obj->unk5++;
        }
        break;
    case 1:
        if (!((D_1F8001F8 + D_1F800198) & 3)) {
            *(s16 *)&obj->unkAC += 4;
            obj->unk24 = D_8013EE08[*(s16 *)&obj->unkAC];
            obj->unk5++;
        }
        break;
    case 2:
        if (!((D_1F8001F8 + D_1F800198) & 3)) {
            if (++obj->unk20 >= 16) {
                obj->unk5++;
                switch (*(s16 *)&obj->unkAC) {
                case 4:
                    *(s16 *)&obj->unkAC = 10;
                    obj->unk24 = D_8013EE08[10];
                    func_800229FC(obj);
                    break;
                case 5:
                    *(s16 *)&obj->unkAC = 11;
                    obj->unk24 = D_8013EE08[11];
                    func_800229FC(obj);
                    break;
                case 6:
                    /* Preserve the three-way dispatch for the animation index. */
                    break;
                }
            } else {
                *(s16 *)&obj->unkAC -= 4;
                obj->unk24 = D_8013EE08[*(s16 *)&obj->unkAC];
                obj->unk5--;
            }
        }
        break;
    case 3:
        func_8001E31C(27, 0);
        obj->unk20 = 180;
        obj->unk5++;
        break;
    case 4:
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            obj->unk5++;
            D_8009C3E9 = 2;
        }
        break;
    case 5:
        func_80022A50(obj);
        if (D_8009C3E9 >= 5) {
            obj->unk5++;
        }
        break;
    case 6:
        switch (obj->unkC) {
        case 0:
            obj->unk6 = 0;
            obj->unk5++;
            break;
        case 1:
            func_801381B4(obj);
            break;
        case 2:
            func_801384AC(obj);
            break;
        }
        break;
    case 7:
        if (obj->unkC == 2) {
            D_8009C3E9 = 6;
            D_8009BCA8 = 0;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA0.unk6 = 0;
        }
        obj->unk5++;
        break;
    case 8:
        if (obj->unkC) {
            obj->unk4 = 3;
        } else {
            obj->unk6B = 1;
        }
        break;
    }
}
