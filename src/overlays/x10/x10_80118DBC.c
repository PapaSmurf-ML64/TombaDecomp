#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80118DBC", func_80118DBC);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80118DBC", func_80119124);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80118DBC", func_801192A8);

extern void *D_80131010[];
extern void (*D_8012E5B8[])(Obj *);

/* Initialize the sprite and run its subtype handler on each update. */
void func_80119410(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk69 = 0;
        obj->unk1E = 12;
        obj->unkD = 0;
        obj->unk24 = D_80131010[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 == 3) {
            obj->unk1 = 1;
            func_80018C8C(obj);
        } else {
            func_80022E44(obj);
        }
        D_8012E5B8[obj->unk3](obj);
        obj->unk69 = 0;
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Return immediately. */
void func_80119528(void) {
}

/* Position the object relative to its parent. */
void func_80119530(Obj *obj) {
    obj->unk0 = 2;
    obj->unk1 = obj->unk90->unk1;
    obj->x.w = obj->unk90->x.w + obj->unk30;
    obj->y.w = obj->unk90->y.w + obj->unk34;
}


/* Check player overlap while the event is active and the player can interact. */
s32 func_80119574(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->unk40->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((D_800A53AE - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80118DBC", func_80119688);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80118DBC", func_80119818);

INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_80118DBC", func_80119AC8);
