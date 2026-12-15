#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801231EC", func_801231EC);

/* Check the ground below the object and probe both sides while in range. */
s32 func_801233D8(Obj *obj) {
    if (obj->unk69 == 1) {
        return 1;
    }
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 18)) {
        obj->unk69 = 0;
        return 1;
    }
    if (obj->y.h.i > D_800A38EA + 120) {
        return 1;
    }
    if (!func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i, 1)) {
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i, 0);
    }
    return 0;
}

/* Adjust horizontal speed according to the subtype and motion flags. */
void func_801234AC(Obj *obj) {
    switch (obj->unk3) {
    case 0:
        switch (obj->unk7C & 3) {
        case 0:
            obj->unk80 += 8;
            if (obj->unk80 > 0x180) {
                obj->unk80 = 0x180;
            }
            break;
        case 1:
            goto slow;
        case 2:
            obj->unk80 += 8;
            if (obj->unk80 > 0x80) {
                obj->unk80 = 0x80;
            }
            break;
        case 3:
            obj->unk80 -= 8;
            if (obj->unk80 < 0x40) {
                obj->unk80 = 0x40;
            }
            break;
        }
        break;
    case 1:
        switch (obj->unk7C & 3) {
        case 0:
            obj->unk80 += 8;
            if (obj->unk80 > 0x280) {
                obj->unk80 = 0x280;
            }
            break;
        case 1:
        slow:
            obj->unk80 -= 8;
            if (obj->unk80 < 0) {
                obj->unk80 = 0;
            }
            break;
        case 2:
            obj->unk80 += 8;
            if (obj->unk80 > 0x1C0) {
                obj->unk80 = 0x1C0;
            }
            break;
        case 3:
            obj->unk80 -= 8;
            if (obj->unk80 < 0x100) {
                obj->unk80 = 0x100;
            }
            break;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801231EC", func_80123690);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801231EC", func_80123D20);

/* Animate the falling sprite and rotate it according to its facing. */
void func_8012422C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk82 = -0x400;
        obj->unk28 = D_8007722C;
        *(s16 *)&obj->unkAC = 4;
        obj->unk8C = 0;
        obj->unk2E &= 1;
        obj->unk6++;
        obj->unk24 = (*(void ***)((u8 *)obj + 0xA8))[4];
        func_800229FC(obj);
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 0x40;
        if (obj->unk82 > 0x400) {
            obj->unk82 = 0x400;
        }
        obj->y.w += obj->unk82 * 256;
        break;
    }
    if (obj->unk2E & 1) {
        obj->unk8C = (obj->unk8C + 20) & 0xFF;
    } else {
        obj->unk8C = (obj->unk8C - 20) & 0xFF;
    }
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801231EC", func_80124360);
