#include "common.h"

/* Run the current area callback and select an exit from player or camera coordinates. */
void x02_AreaExits(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (g_GameplayActive) {
            obj->substate = state + 1;
            obj->subtype = 0;
        }
        ((Fix32 *)obj->originZ)->h.i = 0;
        Camera_ClampTrackedPos(obj);
        break;
    case 1:
        g_InfoObjHandlers[obj->subtype](obj);
        switch (g_Area) {
        case 1:
            if (sp_CameraZ == 0) {
                if (g_PlayerX < 30 && g_PlayerY >= -59) {
                    Event_TryStart((u8 *)obj, 1, 0);
                }
            } else if (sp_CameraX < 30 && sp_CameraY >= -77) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
            break;
        case 2:
            if (sp_CameraX < 30 && sp_CameraY >= -59) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        case 4:
            if (sp_CameraX < 28 && sp_CameraY >= -87) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        case 5:
            if (sp_CameraX >= 296 && sp_CameraY >= -59) {
                Event_TryStart((u8 *)obj, 1, 0);
            } else if (sp_CameraZ > 700) {
                Event_TryStart((u8 *)obj, 1, 2);
            }
            break;
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

extern void *x02_subtypeAnimsA[], *x02_stageAnimDefault;

/* Set the sprite palette and animation, then animate subtypes other than 4. */
void x02_SetSpritePalAnimSubtypes(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->renderFlags = 1;
        obj->dirFlags = 1;
        obj->drawMode = 0;
        switch (obj->subtype) {
        case 0:
            obj->tpage = 4;
            obj->clut = GetClut(128, 511);
            obj->anim = x02_subtypeAnimsA[obj->subtype];
            obj->depth = -10;
            break;
        case 1:
            obj->tpage = 4;
            obj->clut = GetClut(128, 511);
            obj->anim = x02_subtypeAnimsA[obj->subtype];
            obj->depth = 0;
            obj->renderFlags = 0x81;
            break;
        case 2:
        case 3:
            obj->tpage = 4;
            obj->clut = GetClut(128, 511);
            obj->anim = x02_subtypeAnimsA[obj->subtype];
            obj->depth = 0;
            break;
        case 4:
            obj->tpage = 10;
            obj->clut = GetClut(128, 510);
            obj->depth = 0;
            obj->anim = x02_stageAnimDefault;
            break;
        }
        obj->model = sp_TexSlots[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype != 4 && Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
