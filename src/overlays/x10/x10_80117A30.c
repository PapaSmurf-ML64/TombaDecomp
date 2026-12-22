#include "common.h"
#include "agentS_obj.h"

extern u8 D_8009BCC0[], D_8009BCA6;
s16 func_80045310(Obj *, s32, s32);

/* Accelerate from the saved position and reset after reaching the end of the path. */
void func_80117A30(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (!obj->unk6A) {
            break;
        }
        switch (obj->unkC) {
        case 5:
        case 7:
            obj->unk74 = 0x300;
            obj->unk76 = 0x300;
            obj->unk7C = 24;
            obj->unk7E = 24;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk5++;
            func_8001FFE8(0xA2);
            break;
        case 6:
            obj->unk74 = 0x300;
            obj->unk76 = 0x260;
            obj->unk7C = 24;
            obj->unk7E = 19;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk5++;
            func_8001FFE8(0xA2);
            break;
        case 8:
            obj->unk74 = 0x400;
            obj->unk76 = 0x180;
            obj->unk7C = 32;
            obj->unk7E = 11;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk5++;
            func_8001FFE8(0xA2);
            break;
        }
        break;
    case 1:
        obj->unk80 += obj->unk7C;
        obj->unk82 += obj->unk7E;
        if (obj->unk80 >= obj->unk74) {
            obj->unk80 = obj->unk74;
            obj->unk5++;
        }
        obj->unk40->w += obj->unk80 << 8;
        obj->y.w += obj->unk82 << 8;
        break;
    case 2:
        if (D_8009C62B & 0x20) {
            if (obj->unkC == 8) {
                if (obj->x.h.i > 2670) {
                    obj->y.w += obj->unk82 << 8;
                    if (func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 8))) {
                        obj->unk5++;
                    }
                } else {
                    obj->unk40->w += obj->unk80 << 8;
                    obj->y.w += obj->unk82 << 8;
                }
                break;
            }
        } else if (obj->unkC == 8) {
            if (obj->x.h.i > 2760) {
                if (obj->unk6A) {
                    D_8009C26E = 0;
                    D_8009BCA7 = 1;
                    D_8009BCA0.unk0 = 1;
                    D_8009BCA6 = 1;
                    D_8009BCC0[0]++;
                }
#ifndef VERSION_JP
                obj->unk0 = 2;
#endif
                obj->unk5++;
            } else {
                obj->unk40->w += obj->unk80 << 8;
                obj->y.w += obj->unk82 << 8;
            }
            break;
        }
        obj->unk40->w += obj->unk80 << 8;
        obj->y.w += obj->unk82 << 8;
        if (func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 8))) {
#ifndef VERSION_JP
            obj->unk0 = 2;
#endif
            obj->unk5++;
        }
        break;
    case 3:
#ifndef VERSION_JP
        if (obj->unkC == 8 && !obj->unk6A) {
            obj->unk0 = 2;
        }
#endif
        if (!obj->unk1) {
#ifdef VERSION_JP
            obj->unk0 = 2;
#endif
            obj->unk5++;
            obj->unk40->w = obj->unk30;
            obj->y.w = obj->unk34;
            if (obj->unkC == 8) {
                D_8009BCC0[0] = 0;
            }
        }
        break;
    case 4:
        if (!obj->unk1) {
            obj->unk5 = 0;
            obj->unk0 = 1;
        } else {
            obj->unk1 = 0;
        }
        break;
    }
}

/* Set the bounds and save the starting coordinates, then animate and update. */
void func_80117DC8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unk69 = 0;
        obj->unk6A = 0;
        obj->unk30 = obj->unk40->w;
        obj->unk34 = obj->y.w;
        break;
    case 1:
        func_80022E44(obj);
        func_80117A30(obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
