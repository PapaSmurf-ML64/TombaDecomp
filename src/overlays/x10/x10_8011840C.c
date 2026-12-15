#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011840C", func_8011840C);

/* Adjust angular speed by the signed offset or slow it toward zero. */
void func_801186C4(Obj *obj) {
    obj->unk2E = 2;
    if (obj->unk69) {
        obj->unk69 = 0;
        if ((u16)(obj->unk7C + 8) < 16) {
            obj->unk2E = 2;
        } else {
            obj->unk2E = 0;
            if (obj->unk7C <= 0) {
                obj->unk2E = 1;
            }
        }
    }
    switch (obj->unk2E) {
    case 0:
        obj->unk80 += obj->unk7C >> 1;
        if (obj->unk80 > 0xC00) {
            obj->unk80 = 0xC00;
        }
        break;
    case 1:
        obj->unk80 += obj->unk7C >> 1;
        if (obj->unk80 < -0xC00) {
            obj->unk80 = -0xC00;
        }
        break;
    case 2:
        if (obj->unk80) {
            if (obj->unk80 > 0) {
                obj->unk80 -= 16;
                if (obj->unk80 < 0) {
                    obj->unk80 = 0;
                }
            } else {
                obj->unk80 += 16;
                if (obj->unk80 > 0) {
                    obj->unk80 = 0;
                }
            }
        }
        break;
    }
    obj->unk38 += obj->unk80;
    obj->unk8C = (obj->unk38 >> 8) & 0xFFF;
}

extern s16 D_8012E5A4[][2];

/* Initialize the bounds and select driven or constant rotation. */
void func_80118830(Obj *obj) {
    u8 state = obj->unk4;
    s16 *bounds;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        bounds = D_8012E5A4[obj->unk3];
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk80 = 0;
        obj->unk38 = 0;
        obj->unk7C = 0;
        obj->unk6C = *bounds;
        obj->unk70 = *bounds++;
        obj->unk6E = *bounds;
        obj->unk72 = *bounds;
        if (D_8009BCA0.unk2A == 7) {
            D_8009C62B |= 0x40;
        }
        break;
    case 1:
        func_80022C08(obj, 0x88);
        if (D_8009C62B & 0x40) {
            func_801186C4(obj);
        } else if (obj->unk3 < 2) {
            obj->unk8C = (obj->unk8C - 2) & 0xFFF;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011840C", func_80118998);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_8011840C", func_80118C48);
