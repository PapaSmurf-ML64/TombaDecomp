#include "common.h"

/* Set rotation and subtype bounds, update the object, or release it. */
void x10_SetRotSubtypeBoundsUpdate(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->rotX = 24;
        obj->rotY = 0;
        obj->rot = obj->dirFlags << 4;
        switch (obj->subtype) {
        case 0:
        case 3:
        case 4:
        case 9:
        case 10:
        case 11:
            obj->boxHalfW = 20;
            obj->boxW = 40;
            obj->boxHalfH = 24;
            obj->boxH = 48;
            break;
        case 1:
        case 7:
            obj->boxHalfW = 36;
            obj->boxW = 54;
            obj->boxHalfH = 38;
            obj->boxH = 70;
            break;
        case 2:
            obj->boxHalfW = 16;
            obj->boxW = 44;
            obj->boxHalfH = 32;
            obj->boxH = 62;
            break;
        case 5:
            obj->boxHalfW = 16;
            obj->boxW = 40;
            obj->boxHalfH = 32;
            obj->boxH = 64;
            break;
        case 6:
        case 8:
            obj->boxHalfW = 22;
            obj->boxW = 44;
            obj->boxHalfH = 20;
            obj->boxH = 40;
            break;
        case 12:
            obj->boxHalfW = 28;
            obj->boxW = 38;
            obj->boxHalfH = 32;
            obj->boxH = 54;
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Move down in the subtype's camera range, then play a sound. */
void x10_MoveDownInSubtypesCam(Obj *obj) {
    u8 state = obj->substate2;
    u8 *busy;

    switch (state) {
    case 0:
        if (*(s16 *)0x1F800172 == 90 && *(s16 *)0x1F80016E >= -84) {
#ifndef VERSION_JP
            busy = &g_InputLocked;
            if (*busy) {
                break;
            }
#endif
            if (obj->subtype == 0) {
                if ((u32)(*(u16 *)0x1F80016A - 1675) > 68) {
                    break;
                }
            } else if ((u32)(*(u16 *)0x1F80016A - 2739) > 68) {
                break;
            }
            obj->substate2 = state + 1;
            obj->timer = 16;
            g_MouseFormActive = 0;
#ifdef VERSION_JP
            g_InputLocked = 1;
#else
            *busy = 1;
#endif
            g_GameState.paused = 1;
            g_GameState.hudHidden = 1;
        }
        break;
    case 1:
        obj->y.h.i += 3;
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->substate2 = state + 1;
        Sound_PlayGetChannel(0xA3);
        break;
    }
}

extern u8 g_BossIntroFlag;

/* Update the moving object and run the delayed sound for subtype 1. */
void x10_UpdateMoveObjRunDelay(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->rotX = 0;
        obj->rotY = 0x400;
        obj->rot = 0;
        obj->active = 2;
        break;
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 0x80);
        if (!(g_EvilPigsDefeated & 0x20) && obj->variant) {
            switch (obj->subtype) {
            case 1:
                switch (obj->substate) {
                case 0:
                    if (g_BossIntroFlag == 1) {
                        obj->substate++;
                        obj->timer = 16;
                    }
                    break;
                case 1:
                    obj->y.h.i += 3;
                    if (--obj->timer == -1) {
                        obj->substate++;
                    }
                    break;
                case 2:
                    obj->substate++;
                    Sound_PlayGetChannel(0xA3);
                    break;
                }
                if (obj->substate) {
                    break;
                }
                /* fall through */
            case 0:
                x10_MoveDownInSubtypesCam(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}


/* Initialize the object bounds by variant, then update or release it. */
void x10_InitObjBoundsVariantUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u8 variant = obj->variant;

        obj->state = state + 1;
        if (variant == 0) {
            s16 *height = &obj->y.h.i;
            s32 y = *height;
            volatile Obj *bounds = obj;

            bounds->boxHalfW = 16;
            bounds->boxW = 32;
            bounds->boxHalfH = 432;
            bounds->boxH = 432;
            bounds->originZ = 400;
            bounds->onFlaggedCell = 0;
            obj->originY = y - 24;
        } else {
            obj->active = 2;
        }
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        break;
    }
    case 1:
        Obj_DispatchIfVisibleX(obj, 64);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
