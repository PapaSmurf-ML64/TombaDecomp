#include "common.h"

extern void *x06_eventAnims[];

/* Set the subtype palette and draw the animation relative to the camera. */
void x06_SetSubtypePalDrawAnim(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->dirFlags = 1;
        obj->drawMode = 7;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->tpage = 2;
            obj->anim = x06_eventAnims[obj->variant];
            break;
        case 1:
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->tpage = 4;
            obj->anim = x06_eventAnims[obj->variant];
            break;
        case 2:
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->tpage = 4;
            obj->anim = x06_eventAnims[obj->variant];
            break;
        case 3:
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->tpage = 4;
            obj->anim = x06_eventAnims[obj->variant];
            break;
        case 4:
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 511);
            obj->tpage = 6;
            obj->anim = x06_eventAnims[obj->variant];
            break;
        case 5:
            obj->renderFlags = 1;
            obj->clut = GetClut(144, 480);
            obj->tpage = 8;
            obj->anim = x06_eventAnims[obj->variant];
            break;
        case 6:
            obj->renderFlags = 1;
            obj->clut = GetClut(128, 510);
            obj->tpage = 16;
            obj->anim = x06_eventAnims[obj->variant];
            break;
        }
        obj->model = sp_TexSlots[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        /* The halfword store keeps the camera reads on opposite sides of X. */
        *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
        obj->y.h.i = obj->originY - sp_ViewBottom;
        obj->inView = 1;
        ObjList3_Push(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
