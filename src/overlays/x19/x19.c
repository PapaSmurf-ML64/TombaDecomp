#include "common.h"

/* Run the current callback and select a transition from player or camera coordinates. */
void func_801151F8(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (D_8009BCA2 != 0) {
            obj->substate = state + 1;
        }
        ((Fix32 *)obj->unk38)->h.i = 0;
        func_8002A334(obj);
        break;
    case 1:
        D_8007C5D4[obj->subtype](obj);
        if (D_800A53AA < 30 && D_800A53AE >= -59) {
            func_80029BD8((u8 *)obj, 1, 0);
        } else if (D_1F800172 == 90 && D_1F80016A < 17 && D_1F80016E >= -77) {
            func_80029BD8((u8 *)obj, 1, 1);
        }
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}
