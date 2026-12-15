#include "common.h"
#include "agentS_obj.h"

/* Run the current area callback and select an exit from player or camera coordinates. */
void func_801156A8(Obj *obj) {
    u8 state = obj->unk5;

    switch (state) {
    case 0:
        if (D_8009BCA2) {
            obj->unk5 = state + 1;
            obj->unk3 = 0;
        }
        ((Fix32 *)obj->unk38)->h.i = 0;
        func_8002A334(obj);
        break;
    case 1:
        D_8007C5D4[obj->unk3](obj);
        switch (D_8009BCCA) {
        case 1:
            if (D_1F800172 == 0) {
                if (D_800A53AA < 30 && D_800A53AE >= -59) {
                    func_80029BD8((u8 *)obj, 1, 0);
                }
            } else if (D_1F80016A < 30 && D_1F80016E >= -77) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
            break;
        case 2:
            if (D_1F80016A < 30 && D_1F80016E >= -59) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        case 4:
            if (D_1F80016A < 28 && D_1F80016E >= -87) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        case 5:
            if (D_1F80016A >= 296 && D_1F80016E >= -59) {
                func_80029BD8((u8 *)obj, 1, 0);
            } else if (D_1F800172 > 700) {
                func_80029BD8((u8 *)obj, 1, 2);
            }
            break;
        }
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x02/nonmatchings/x02", func_8011592C);
