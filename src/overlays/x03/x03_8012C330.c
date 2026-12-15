#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012C330", func_8012C330);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012C330", func_8012C5D0);

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012C330", func_8012C868);

/* Test facing and probe ahead at the current height and four units above. */
s32 func_8012C9BC(Obj *obj) {
    u8 flags = obj->unk9D;
    s16 facing;
    s32 step;
    u8 *record;
    s16 x;
    s16 y;

    if ((flags & 2) && obj->unk2E == (flags & 1)) {
        return 1;
    }
    facing = obj->unk2E;
    step = 14;
    if (facing & 1) {
        step = -14;
    }
    x = obj->unk40->h.i + step;
    y = obj->y.h.i;
    if (!func_80043AB0((u8 *)obj, x, y, facing)) {
        record = (u8 *)obj;
        y = obj->y.h.i - 4;
        facing = obj->unk2E;
        x = obj->unk40->h.i + step;
            return func_80043AB0(record, x, y, facing) != 0;
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012C330", func_8012CA90);

extern void *D_80139ABC;
extern u16 D_80135190[];

/* Run the timed animation and select the next delay. */
void func_8012CC64(Obj *obj) {
    u8 phase;
    s16 timer;

    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 != -1) {
            break;
        }
        obj->unk0 = 3;
        obj->unk20 = 120;
        *(s16 *)&obj->unkAC = 28;
        obj->unk6++;
        goto animate;
    case 1:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 != -1) {
            break;
        }
        phase = obj->unk5;
        obj->unk0 = 1;
        obj->unk6 = 0;
        obj->unk5 = phase + 1;
        func_80022474(obj);
        timer = D_80135190[func_80022570() & 15];
        obj->unk20 = timer;
        if (timer == 0) {
            obj->unkB4 = 0;
        } else {
            obj->unkB4 = 1;
        }
        *(s16 *)&obj->unkAC = 28;
    animate:
        obj->unk24 = D_80139ABC;
        func_800229FC(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_8012C330", func_8012CDB8);

extern void *D_80139A50[];

/* Start a timed animation, oscillate vertically and advance to the next phase. */
void func_8012CFFC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 == -1) {
            obj->unk0 = 3;
            obj->unk20 = 120;
            *(s16 *)&obj->unkAC = 26;
            obj->unk6++;
            obj->unk24 = D_80139A50[25];
            func_800229FC(obj);
        }
        break;
    case 1:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            u8 phase = obj->unk5;

            obj->unk0 = 1;
            obj->unk6 = 0;
            obj->unk5 = phase + 1;
            func_80022474(obj);
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_80139A50[0];
            func_800229FC(obj);
        }
        break;
    }
}
