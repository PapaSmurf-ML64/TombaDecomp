#include "common.h"

extern void (*D_8007C5B8[])(Obj *);

/* Run the current callback and request a transition below the height limit. */
void x08_AreaUpdate(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (D_8009BCA2 != 0) {
            obj->substate = state + 1;
        }
        Camera_TrackAndClampPlayer((u8 *)obj);
        break;
    case 1:
        D_8007C5B8[obj->subtype](obj);
        if (D_1F800172 < -89) {
            Event_TryStart((u8 *)obj, 1, 0);
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}
