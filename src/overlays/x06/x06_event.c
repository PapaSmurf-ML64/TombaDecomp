#include "common.h"

extern void *D_80121FA0[];

/* Set the subtype palette and draw the animation relative to the camera. */
void x06_SetSubtypePalDrawAnim(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->dirFlags = 1;
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 2;
            obj->anim = D_80121FA0[obj->variant];
            break;
        case 1:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 4;
            obj->anim = D_80121FA0[obj->variant];
            break;
        case 2:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 4;
            obj->anim = D_80121FA0[obj->variant];
            break;
        case 3:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 4;
            obj->anim = D_80121FA0[obj->variant];
            break;
        case 4:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 6;
            obj->anim = D_80121FA0[obj->variant];
            break;
        case 5:
            obj->unkD = 1;
            obj->unk8 = GetClut(144, 480);
            obj->unk1E = 8;
            obj->anim = D_80121FA0[obj->variant];
            break;
        case 6:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 510);
            obj->unk1E = 16;
            obj->anim = D_80121FA0[obj->variant];
            break;
        }
        obj->model = D_1F8002C8[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        /* The halfword store keeps the camera reads on opposite sides of X. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        obj->inView = 1;
        ObjList3_Push(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
