#include "common.h"

/* Rotate the first subtype or drop the others and signal their linked objects. */
void x10_RotFirstSubtypeDropOthers(Obj *obj) {
    if (obj->subtype == 0) {
        if (obj->substate == 0) {
            obj->rot += 32;
            if (obj->rot >= 0x400) {
                obj->substate++;
            }
        }
    } else {
        switch (obj->substate) {
        case 0:
            obj->substate++;
            if (obj->brightness == 1) {
                obj->timer = 4;
            } else {
                obj->substate = 2;
            }
            break;
        case 1:
            if (--obj->timer == -1) {
                obj->substate++;
            }
            break;
        case 2:
            obj->substate++;
            if (Rand() & 1) {
                obj->velX2 = 16;
            } else {
                obj->velX2 = -16;
            }
            /* fall through */
        case 3:
            obj->y.h.i += 3;
            obj->rotX = (obj->rotX + obj->velX2) & 0xFFF;
            if (obj->y.h.i - obj->originY >= 10) {
                switch (obj->health) {
                case 1:
                    obj->parent->health = 2;
                    obj->child->health = 3;
                    break;
                case 2:
                    obj->parent->health = 2;
                    break;
                case 3:
                    obj->child->health = 3;
                    break;
                }
                obj->substate++;
            }
            break;
        case 4:
            if (obj->inView == 0) {
                obj->state = 3;
            } else {
                obj->y.h.i += 2;
            }
            break;
        }
    }
}

extern u8 g_X10CameraEventPhase;

/* Initialize subtype bounds and start the action on contact or a camera trigger. */
void x10_InitSubtypeBoundsStartAction(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_X10CameraEventPhase) {
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->hitFlag = 0;
        obj->brightness = 0;
        obj->health = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->originY = obj->y.h.i;
        obj->rot = obj->dirFlags << 5;
        if (obj->subtype == 0) {
            obj->active = 2;
        } else if (obj->subtype == 1) {
#ifdef VERSION_JP
            obj->boxHalfW = 30;
            obj->boxW = 38;
#else
            obj->boxHalfW = 14;
            obj->boxW = 22;
#endif
            obj->boxHalfH = 4;
            obj->boxH = 8;
        } else {
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 4;
            obj->boxH = 8;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->hitFlag == 1) {
            obj->health = 1;
            obj->brightness = 1;
        }
        obj->hitFlag = 0;
        if (obj->health) {
            x10_RotFirstSubtypeDropOthers(obj);
        }
#ifndef VERSION_JP
        if (obj->subtype == 1 && !obj->health && sp_CameraX > 3200 && sp_CameraY >= -39) {
            obj->health = 1;
            obj->brightness = 1;
            x10_RotFirstSubtypeDropOthers(obj);
        }
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}


/* Initialize the object’s position and rotation, update it, or release it. */
void x10_InitObjsPosRotUpdate(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u8 next;

        if (g_EvilPigsDefeated & 0x40) {
            obj->y.h.i += 160;
        }
        next = obj->state;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->state = next + 1;
        break;
    }
    case 1:
#ifdef VERSION_JP
        Obj_DispatchIfVisible(obj);
#else
        Obj_DispatchIfVisibleMargin(obj, 0x80);
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
