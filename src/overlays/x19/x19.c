#include "common.h"

/* Run the current callback and select a transition from player or camera coordinates. */
void x19_AreaUpdate(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (g_GameplayActive != 0) {
            obj->substate = state + 1;
        }
        ((Fix32 *)obj->originZ)->h.i = 0;
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        g_InfoObjHandlers[obj->subtype](obj);
        if (g_PlayerX < 30 && g_PlayerY >= -59) {
            Event_TryStart((u8 *)obj, 1, 0);
        } else if (sp_CameraZ == 90 && sp_CameraX < 17 && sp_CameraY >= -77) {
            Event_TryStart((u8 *)obj, 1, 1);
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}
