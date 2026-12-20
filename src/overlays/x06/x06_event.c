#include "common.h"
#include "agentS_obj.h"

extern void *D_80121FA0[];

/* Set the subtype palette and draw the animation relative to the camera. */
void func_801167B8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk2E = 1;
        obj->unkA = 7;
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        switch (obj->unk3) {
        case 0:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 2;
            obj->unk24 = D_80121FA0[obj->unkC];
            break;
        case 1:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 4;
            obj->unk24 = D_80121FA0[obj->unkC];
            break;
        case 2:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 4;
            obj->unk24 = D_80121FA0[obj->unkC];
            break;
        case 3:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 4;
            obj->unk24 = D_80121FA0[obj->unkC];
            break;
        case 4:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 511);
            obj->unk1E = 6;
            obj->unk24 = D_80121FA0[obj->unkC];
            break;
        case 5:
            obj->unkD = 1;
            obj->unk8 = GetClut(144, 480);
            obj->unk1E = 8;
            obj->unk24 = D_80121FA0[obj->unkC];
            break;
        case 6:
            obj->unkD = 1;
            obj->unk8 = GetClut(128, 510);
            obj->unk1E = 16;
            obj->unk24 = D_80121FA0[obj->unkC];
            break;
        }
        obj->unk3C = D_1F8002C8[3];
        func_800229FC(obj);
        break;
    case 1:
        /* The halfword store keeps the camera reads on opposite sides of X. */
        *(s16 *)((u8 *)obj + 0x12) = obj->unk30 - D_1F800176;
        obj->y.h.i = obj->unk34 - D_1F800186;
        obj->unk1 = 1;
        func_80018C40(obj);
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
