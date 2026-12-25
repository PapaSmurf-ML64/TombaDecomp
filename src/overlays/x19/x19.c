#include "common.h"

/* Run the current callback and select a transition from player or camera coordinates. */
void x19_AreaUpdate(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (D_8009BCA2 != 0) {
            obj->substate = state + 1;
        }
        ((Fix32 *)obj->originZ)->h.i = 0;
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        D_8007C5D4[obj->subtype](obj);
        if (g_PlayerX < 30 && g_PlayerY >= -59) {
            Event_TryStart((u8 *)obj, 1, 0);
        } else if (D_1F800172 == 90 && sp_CameraX < 17 && D_1F80016E >= -77) {
            Event_TryStart((u8 *)obj, 1, 1);
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}
