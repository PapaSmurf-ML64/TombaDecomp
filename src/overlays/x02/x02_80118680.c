#include "common.h"

extern void *x02_subtypeAnimsB[];
void x02_AdvanceObjEventFlagsAnim(Obj *obj);

/* Set a subtype-specific delay and update motion until the object closes. */
void x02_SetSubtypeSpecificDelayUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (g_EvSevenFriends) {
            obj->state = 2;
            break;
        }
        obj->tpage = 7;
        obj->renderFlags = 0;
        obj->model = sp_TexSlots[2];
        obj->anim = x02_subtypeAnimsB[obj->subtype];
        Anim_ReloadCountdown(obj);
        if (obj->subtype >= 4) {
            obj->dirFlags = 1;
        }
        switch (obj->subtype) {
        case 0:
            obj->timer = 120;
            break;
        case 1:
            obj->timer = 180;
            break;
        case 2:
            obj->timer = 60;
            break;
        case 3:
            obj->timer = 240;
            break;
        case 4:
            obj->timer = 30;
            break;
        case 5:
            obj->timer = 0;
            break;
        case 6:
            obj->timer = 150;
            break;
        }
        obj->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x02_AdvanceObjEventFlagsAnim(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
