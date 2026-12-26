#include "common.h"

/* Run the area callback and select exits from the player coordinates. */
void x11_AreaExits(Obj *obj) {
    u8 state = obj->substate;

    switch (state) {
    case 0:
        if (g_GameplayActive != 0) {
            obj->substate = state + 1;
        }
        ((Fix32 *)obj->originZ)->h.i = 0;
        Camera_ClampTrackedPos(obj);
        break;
    case 1: {
        s32 area;

        g_InfoObjHandlers[obj->subtype](obj);
        area = g_GameState.area;
        if (area == state) {
            goto area1;
        }
        if (area == 2) {
            goto area2;
        }
        break;
    area1:
        /* Read scratchpad X again for the second exit check. */
        if (*(s16 *)0x1F80016A < 20 && sp_CameraY >= -59) {
            goto first_exit;
        }
        if (sp_CameraX >= 291 && sp_CameraY >= -59 && sp_CameraZ >= 91) {
            Event_TryStart((u8 *)obj, 1, 1);
        }
        break;
    area2:
        if (sp_CameraX < 103 && sp_CameraY >= -59) {
        first_exit:
            Event_TryStart((u8 *)obj, 1, 0);
        }
        break;
    }
    case 2:
        Area_ApplyTransition(obj);
        break;
    }
}

extern void *x11_variantAnims[], *x11_variantAnimsB[];

/* Configure the sprite by subtype and apply camera offsets except for subtype 1. */
void x11_ConfigureSpriteSubtypeApplyCam(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        obj->dirFlags = 1;
        obj->clut = GetClut(128, 511);
        obj->drawMode = 7;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->z.h.i = 200;
            obj->depth = 2;
            obj->anim = x11_variantAnims[obj->variant];
            break;
        case 1:
            obj->renderFlags = 0x81;
            obj->tpage = 4;
            obj->z.h.i = 100;
            obj->depth = 10;
            obj->anim = x11_variantAnims[obj->variant];
            break;
        case 2:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->z.h.i = 100;
            obj->depth = 50;
            obj->anim = x11_variantAnims[obj->variant];
            break;
        case 3:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->z.h.i = 100;
            obj->depth = -10;
            obj->anim = x11_variantAnimsB[obj->variant];
            break;
        }
        obj->model = *(s32 *)0x1F8002D4;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype != state) {
            obj->inView = 1;
            /* Store X before reading the Y offset. */
            *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
            obj->y.h.i = obj->originY - sp_ViewBottom;
            ObjList3_Push(obj);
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

s32 x11_BlendThreeModelPairsOvershoot(Obj *obj);
s32 x11_RevThreeModelTransSelect(Obj *obj);

/* Run the model transitions and move left when the interaction finishes. */
void x11_RunModelTransMoveLeft(Obj *obj) {
    u8 state = obj->state;
    u8 *event;

    switch (state) {
    case 0:
        if (g_EvFoodForFuel == 0xFF) {
            obj->state = 2;
            break;
        }
        obj->state = state + 1;
        g_X11EventPhase = 0;
#ifdef VERSION_JP
        obj->rotX = 0;
        obj->rotY = 1024;
        obj->rot = 0;
        obj->onFlaggedCell = 0;
        if (!obj->variant) {
            *(u8 **)((u8 *)obj + 0xA0) = NULL;
            obj->active = 2;
        } else if (obj->variant == 1) {
            obj->interactFlag = 0;
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 4;
            obj->boxH = 8;
        } else {
            obj->active = 2;
        }
#else
        obj->onFlaggedCell = 0;
        if (!obj->variant) {
            *(u8 **)((u8 *)obj + 0xA0) = NULL;
            obj->active = 2;
        } else if (obj->variant == 1) {
            obj->rotX = 0;
            obj->rotY = -1024;
            obj->rot = 0;
            obj->interactFlag = 0;
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 4;
            obj->boxH = 8;
        } else {
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->active = 2;
        }
#endif
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        if (obj->variant != 1) {
            if (g_X11EventPhase == 4) {
#ifdef VERSION_JP
                obj->velX2 = -512;
                obj->x.w -= 0x20000;
#else
                obj->velX2 = -384;
                obj->x.w -= 0x18000;
                obj->rot += 128;
#endif
            }
            break;
        }
        switch (obj->substate) {
        case 0:
            if (obj->onFlaggedCell) {
                obj->onFlaggedCell = 0;
                obj->substate3 = 0;
                obj->substate++;
            }
            break;
        case 1:
            if (x11_BlendThreeModelPairsOvershoot(obj)) {
                obj->timer = 30;
                obj->substate++;
                g_X11EventPhase = 1;
            }
            break;
        case 2:
            event = &g_X11EventPhase;
            if (*event == 2) {
                obj->substate++;
            }
            if (*event == 4) {
#ifdef VERSION_JP
                obj->velX2 = -512;
#else
                obj->velX2 = -384;
#endif
                obj->timer = 60;
                obj->substate = 5;
            }
            break;
        case 3:
            if (x11_RevThreeModelTransSelect(obj)) {
                g_X11EventPhase = 3;
                obj->substate = 4;
            }
            break;
        case 4:
            break;
        case 5:
            obj->x.w += obj->velX2 << 8;
            if (!--obj->timer) {
                obj->substate = 4;
                g_X11EventPhase = 5;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u8 *sp_StageMesh0, *sp_StageMesh1, *sp_StageMesh2;
extern u8 g_ModelBlendBuf[];

typedef struct {
    u8 pad00[0xA0];
    u8 *source;
    u8 padA4[4];
    u8 *current;
    s16 index;
    u8 padAE[10];
    u8 *work;
    u8 *target;
    u8 padC0[12];
    s16 amount;
} X11Model;

/* The caller supplies header, source and target so the setup cases share locals.
   Scalar stores and separate file views preserve both model base reads.
   Binding the target keeps the source read between the two target reads. */
#define SETUP_MODEL_PAIR(obj, idx, rate, file, bank) { \
    ((X11Model *)obj)->index = (idx); \
    obj->substate3++; \
    *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)sp_ModelFile)[(idx) + 1] + (u8 *)sp_StageModels[15]; \
    obj->velX = (rate); \
    obj->velY = 0; \
    obj->drawMode = 18; \
    header = (file); \
    source = ((X11Model *)obj)->source; \
    target = (u8 *)sp_StageModels[bank]; \
    ((X11Model *)obj)->target = ((s32 *)header)[1] + target; \
    ((X11Model *)obj)->work = g_ModelBlendBuf; \
    ((X11Model *)obj)->current = g_ModelBlendBuf; \
    Model_CopyVertexBlocks(source, ((X11Model *)obj)->work); \
}

/* Blend three model pairs, overshoot the last, then restore the first model. */
s32 x11_BlendThreeModelPairsOvershoot(Obj *obj) {
    u8 *header;
    register u8 *target asm("v1");
    u8 *source;

    switch (obj->substate3) {
    case 0:
        SETUP_MODEL_PAIR(obj, 3, 96, sp_StageMesh2, 8);
        break;
    case 2:
        SETUP_MODEL_PAIR(obj, 2, 256, sp_StageMesh1, 7);
        break;
    case 4:
        SETUP_MODEL_PAIR(obj, 1, 512, sp_StageMesh0, 6);
        break;
    case 5:
        obj->velY += obj->velX;
        if (obj->velY > 4096) {
            obj->velX = -640;
            obj->substate3++;
        }
        goto blend;
    case 6:
        obj->velY += obj->velX;
        if (obj->velY < 2048) {
            obj->velX = 640;
            obj->substate3++;
        }
        goto blend;
    case 1:
    case 3:
    case 7:
        obj->velY += obj->velX;
        if (obj->velY > 4096) {
            obj->velY = 4096;
            obj->substate3++;
        }
    blend:
        ((X11Model *)obj)->amount = obj->velY;
        Model_CopyVertexBlocks(((X11Model *)obj)->source, ((X11Model *)obj)->work);
        Model_ApplyVertexDeltas(((X11Model *)obj)->work, ((X11Model *)obj)->target, ((X11Model *)obj)->amount);
        break;
    case 8:
        obj->substate3 = 0;
        obj->drawMode = 17;
        *(s16 *)((u8 *)obj + 0xAC) = 0;
        *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)sp_ModelFile)[1] + (u8 *)sp_StageModels[15];
        return 1;
    }
    return 0;
}

/* Reverse the three model transitions and select the fourth model. */
s32 x11_RevThreeModelTransSelect(Obj *obj) {
    u8 *header;
    register u8 *target asm("v1");
    u8 *source;

    switch (obj->substate3) {
    case 0:
        SETUP_MODEL_PAIR(obj, 0, 128, sp_StageMesh0, 6);
        break;
    case 2:
        SETUP_MODEL_PAIR(obj, 1, 128, sp_StageMesh1, 7);
        break;
    case 4:
        SETUP_MODEL_PAIR(obj, 2, 128, sp_StageMesh2, 8);
        break;
    case 1:
    case 3:
    case 5:
        obj->velY -= obj->velX;
        if (obj->velY < -4096) {
            obj->velY = -4096;
            obj->substate3++;
        }
        ((X11Model *)obj)->amount = obj->velY;
        Model_CopyVertexBlocks(((X11Model *)obj)->source, ((X11Model *)obj)->work);
        Model_ApplyVertexDeltas(((X11Model *)obj)->work, ((X11Model *)obj)->target, ((X11Model *)obj)->amount);
        break;
    case 6:
        obj->substate3 = 0;
        obj->drawMode = 17;
        *(s16 *)((u8 *)obj + 0xAC) = 3;
        *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)sp_ModelFile)[4] + (u8 *)sp_StageModels[15];
        return 1;
    }
    return 0;
}

#undef SETUP_MODEL_PAIR

/* Launch the item and update its arc for 60 active frames. */
void x11_LaunchItem(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        Item_InitFromDesc(obj);
        obj->velX = -128;
        obj->velY = 213;
        obj->originX = 60 * 65536;
        obj->originY = -80 * 65536;
        obj->originZ = 0;
        obj->xRef->w = obj->originX;
        obj->y.w = obj->originY;
        obj->xRef2->w = obj->originZ;
        obj->velY2 = -1280;
        obj->timer = 60;
        obj->drawMode = 0;
        obj->depth = 0;
        obj->active = 4;
        obj->state++;
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            obj->originX += obj->velX * 256;
            obj->originY += obj->velY * 256;
            obj->originY += obj->velY2 * 256;
            obj->xRef->w = obj->originX;
            obj->y.w = obj->originY;
            obj->xRef2->w = obj->originZ;
            if (obj->velY2 < 2048) {
                obj->velY2 += 40;
            }
            if (obj->velY2 > 0) {
                obj->active = 1;
            }
            if (--obj->timer == 0) {
                obj->state++;
            }
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

extern u8 g_InvRaft;

/* Load the model if enabled, update the object and trigger event 92 before release. */
void x11_LoadModelEnabledUpdateObj(Obj *obj) {
    /* Keep both model file reads before the next state load. */
    register u8 *volatile *base asm("v1");

    switch (obj->state) {
    case 0:
        if (g_InvRaft || !g_EvLetsRideTheRaft) {
            obj->state = 3;
            break;
        }
        base = &sp_ModelFile;
        *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)*base)[8] + *base;
        obj->interactFlag = 0;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->active = 1;
        obj->rotX = 128;
        obj->hitFlag = 0;
        obj->state++;
        break;
    case 1:
#ifdef VERSION_JP
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
#else
        Obj_DispatchIfVisible(obj);
#endif
        break;
    case 2:
        if (!g_InvRaft) {
            Inventory_Add(92, 1, 1);
        }
        obj->state++;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

extern void *x11_stageAnims[];
extern s16 g_MoveTableBounceI[];

/* Move vertically through two cycles, moving horizontally on the first, then turn. */
void x11_MoveTwoCyclesMoveOn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->moveTable = g_MoveTableBounceI;
        obj->rotY = 0;
        obj->velY = 96;
        *(s16 *)&obj->actionId = 0;
        obj->anim = x11_stageAnims[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->dirFlags);
        goto move;
    case 2:
        Anim_Tick(obj);
    move:
        obj->y.w -= (g_CosTable256[(u8)obj->rotY] * obj->velY) >> 4;
        obj->rotY = (obj->rotY + 1) & 0xFF;
        if (obj->rotY == 0) {
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->dirFlags = 1 - obj->dirFlags;
        obj->substate2 = 1;
        break;
    }
}

extern s32 sp_AreaSpriteModels[];

/* Set up the object's dimensions and animation, update it, or release it. */
void x11_SetUpObjsDimensionsAnim(Obj *obj) {
    s32 model;
    void *anim;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        obj->renderFlags = 1;
        obj->clut = 0x7952;
        obj->tpage = 9;
        model = sp_AreaSpriteModels[0];
        anim = x11_stageAnims[0];
        obj->model = model;
        obj->anim = anim;
        *(s16 *)&obj->actionId = 0;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x11_MoveTwoCyclesMoveOn(obj);
        break;
    case 2:
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
