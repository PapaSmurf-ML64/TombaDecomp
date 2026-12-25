#include "common.h"

extern void (*g_SubtypeObjHandlers[])(Obj *);

/* Run the current callback and request a transition below the height limit. */
void x08_AreaUpdate(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (g_GameplayActive != 0) {
            obj->substate = state + 1;
        }
        Camera_TrackAndClampPlayer((u8 *)obj);
        break;
    case 1:
        g_SubtypeObjHandlers[obj->subtype](obj);
        if (sp_CameraZ < -89) {
            Event_TryStart((u8 *)obj, 1, 0);
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}
