#include "common.h"

void x02_ChooseInteractProgTriggerEvent(Obj *obj);
void x02_RandomInteraction(Obj *obj);

/* Select an interaction on contact and dispatch the active dialogue. */
void x02_SelectInteractOnContactDispatch(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->onFlaggedCell) {
            switch (obj->variant) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                obj->substate = 2;
                obj->substate2 = 0;
                break;
            case 7:
                obj->substate = 1;
                obj->substate2 = 0;
                break;
            case 6:
            case 8:
                break;
            }
        }
        break;
    case 1:
        x02_ChooseInteractProgTriggerEvent(obj);
        break;
    case 2:
        x02_RandomInteraction(obj);
        break;
    }
}

extern SBoxAttr x02_objBoxes[];

/* Initialize bounds, animation and subtype-specific palette, then advance the state. */
void x02_InitBoundsAnimSubtypeSpecific(Obj *obj) {
    u8 flags, state;

    obj->boxHalfW = x02_objBoxes[obj->subtype].box[0];
    obj->boxW = x02_objBoxes[obj->subtype].box[1];
    obj->boxHalfH = x02_objBoxes[obj->subtype].box[2];
    obj->boxH = x02_objBoxes[obj->subtype].box[3];
    obj->tpage = x02_objBoxes[obj->subtype].tpage;
    obj->model = sp_TexSlots[x02_objBoxes[obj->subtype].idx];
    obj->anim = x02_objBoxes[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->renderFlags = 0;
    if (obj->subtype == 9) {
        obj->renderFlags = 1;
        obj->clut = GetClut(144, 496);
    }
    if (obj->subtype == 1) {
        obj->renderFlags = 0x81;
        obj->clut = GetClut(128, 505);
        obj->model = sp_TexSlots[15];
    }
    if (obj->subtype != 0) {
        obj->active = 2;
    }
    flags = obj->dispatchList;
    state = obj->state + 1;
    obj->drawMode = 0;
    obj->depth = 0;
    obj->substate = 0;
    obj->dispatchList = flags | 0x80;
    obj->state = state;
}

/* Initialize the actor and update its contact dialogue while active. */
void x02_InitActorUpdateContactDialog(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        x02_InitBoundsAnimSubtypeSpecific(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->onFlaggedCell) {
                switch (obj->variant) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    obj->substate = 2;
                    obj->substate2 = 0;
                    break;
                case 7:
                    obj->substate = 1;
                    obj->substate2 = 0;
                    break;
                case 6:
                case 8:
                    break;
                }
            }
            break;
        case 1:
            x02_ChooseInteractProgTriggerEvent(obj);
            break;
        case 2:
            x02_RandomInteraction(obj);
            break;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
