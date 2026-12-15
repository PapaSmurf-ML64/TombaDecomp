#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80117E90", func_80117E90);

/* Move down in the subtype's camera range, then play a sound. */
void func_80118024(Obj *obj) {
    u8 state = obj->unk6;
    u8 *busy;

    switch (state) {
    case 0:
        if (*(s16 *)0x1F800172 == 90 && *(s16 *)0x1F80016E >= -84) {
            busy = &D_8009BCA7;
            if (*busy) {
                break;
            }
            if (obj->unk3 == 0) {
                if ((u32)(*(u16 *)0x1F80016A - 1675) > 68) {
                    break;
                }
            } else if ((u32)(*(u16 *)0x1F80016A - 2739) > 68) {
                break;
            }
            obj->unk6 = state + 1;
            obj->unk20 = 16;
            D_8009C26E = 0;
            *busy = 1;
            D_8009BCA0.unk0 = 1;
            D_8009BCA0.unk6 = 1;
        }
        break;
    case 1:
        obj->y.h.i += 3;
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk6 = state + 1;
        func_8001FFE8(0xA3);
        break;
    }
}

extern u8 D_8009BCC0;

/* Update the moving object and run the delayed sound for subtype 1. */
void func_8011817C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk84 = 0;
        obj->unk88 = 0x400;
        obj->unk8C = 0;
        obj->unk0 = 2;
        break;
    case 1:
        func_80022C08(obj, 0x80);
        if (!(D_8009C62B & 0x20) && obj->unkC) {
            switch (obj->unk3) {
            case 1:
                switch (obj->unk5) {
                case 0:
                    if (D_8009BCC0 == 1) {
                        obj->unk5++;
                        obj->unk20 = 16;
                    }
                    break;
                case 1:
                    obj->y.h.i += 3;
                    if (--obj->unk20 == -1) {
                        obj->unk5++;
                    }
                    break;
                case 2:
                    obj->unk5++;
                    func_8001FFE8(0xA3);
                    break;
                }
                if (obj->unk5) {
                    break;
                }
                /* fall through */
            case 0:
                func_80118024(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Initialize the object bounds by variant, then update or release it. */
void func_80118334(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 variant = obj->unkC;

        obj->unk4 = state + 1;
        if (variant == 0) {
            s16 *height = &obj->y.h.i;
            s32 y = *height;
            volatile Obj *bounds = obj;

            bounds->unk6C = 16;
            bounds->unk6E = 32;
            bounds->unk70 = 432;
            bounds->unk72 = 432;
            bounds->unk38 = 400;
            bounds->unk68 = 0;
            obj->unk34 = y - 24;
        } else {
            obj->unk0 = 2;
        }
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        break;
    }
    case 1:
        func_80022D3C(obj, 64);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
