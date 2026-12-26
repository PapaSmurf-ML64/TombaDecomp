#include "common.h"

void x00_SetUpThreeLinkedArea(Obj *obj);

extern Pair16 g_MoveTableBounceD[];
extern void *x00_eventAnimsA[], *x00_eventAnimA, *x00_eventAnimsB[];

/* Run two vertical motion cycles, wait, then reverse direction. */
void x00_RunTwoVertMotionCycles(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->brightness = 0;
        obj->moveTable = g_MoveTableBounceD;
        obj->velY = 128;
        obj->rotY = 0;
        obj->substate++;
        obj->anim = x00_eventAnimA;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
    case 4:
        if (obj->substate == 4 && !obj->brightness) {
            if (Anim_Tick(obj)) {
                obj->anim = x00_eventAnimA;
                Anim_ReloadCountdown(obj);
                obj->brightness = 1;
            }
        } else {
            Anim_Tick(obj);
        }
        Obj_MoveXByTable(obj, obj->dirFlags);
        obj->rotY = (obj->rotY + 1) & 0xFF;
        obj->y.w -= (g_CosTable256[obj->rotY] * obj->velY) >> 4;
        if (obj->rotY > 32) {
            obj->timer = 0;
            obj->timer2 = 0;
            obj->substate++;
        }
        break;
    case 2:
    case 5:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->dirFlags);
        if (sp_FrameCount & 1) {
            obj->rotY--;
        } else {
            obj->rotY++;
        }
        obj->rotY &= 0xFF;
        obj->y.w -= (g_CosTable256[obj->rotY] * obj->velY) >> 4;
        if (++obj->timer >= 24) obj->substate++;
        break;
    case 3:
    case 6:
        Anim_Tick(obj);
        Obj_MoveXByTable(obj, obj->dirFlags);
        obj->rotY = (obj->rotY + 1) & 0xFF;
        obj->y.w -= (g_CosTable256[obj->rotY] * obj->velY) >> 4;
        if (obj->rotY >= 128) {
            obj->rotY = 0;
            obj->timer = 16;
            obj->y.h.i = obj->originY;
            obj->anim = x00_eventAnimsB[0];
            Anim_ReloadCountdown(obj);
            obj->substate++;
        }
        break;
    case 7:
        Anim_Tick(obj);
        if (--obj->timer == -1) obj->substate++;
        break;
    case 8:
        obj->substate = 0;
        obj->dirFlags = 1 - obj->dirFlags;
        break;
    }
}

void x00_TurnTowardCamSteeringBack(Obj *obj);

/* Check progress, initialize the sprite and update it by subtype. */
void x00_CheckProgInitSpriteUpdate(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (g_EvICantSwim != 0xFF) {
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->active = 2;
        obj->boxHalfW = 24;
        obj->boxW = 48;
        obj->boxHalfH = 24;
        obj->boxH = 48;
        obj->model = sp_StageSpriteModels[0];
        obj->renderFlags = 0;
        if (!obj->subtype) {
            obj->tpage = 8;
            obj->anim = x00_eventAnimsA[0];
        } else {
            obj->tpage = 11;
            obj->originY = obj->y.h.i;
            obj->anim = x00_eventAnimA;
        }
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!obj->subtype) {
            Anim_Tick(obj);
            x00_TurnTowardCamSteeringBack(obj);
        } else {
            x00_RunTwoVertMotionCycles(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u8 g_X00IntroNpcMsgStep;

/* Set up three linked area objects unless progress has disabled the event. */
void x00_SetUpThreeLinkedArea(Obj *obj) {
    Obj *first, *second, *model;
    Obj **links = (Obj **)((u8 *)obj + 0x1C);

#ifndef VERSION_JP
    /* Access g_AbilityFlags via the game state so GCC reuses its address. */
    *(u32 *)((u8 *)&g_GameState + 0x4C) |= 8;
#endif
    if (g_EvICantSwim == 0xFF) {
        obj->state = 3;
        return;
    }
    if (g_X00IntroNpcMsgStep) return;
    g_PlayerBrightness = 0;
    g_Player.scriptControl = 0;

    first = Actor_AllocEffect();
    if (first) {
        first->active = 1;
        first->type = OBJ_EFFECT_X00_TWO_STEP_SPRITE;
        first->x.w = 2600 << 16;
        first->y.w = -(320 << 16);
        first->z.w = 678 << 16;
        first->depth = -7;
        first->drawMode = 0;
        first->dirFlags = 0;
        first->texSlot = 5;
        first->state = 0;
        first->substate = 0;
        first->substate2 = 0;
    }
    second = Actor_AllocProp();
    if (second) {
        second->active = 1;
        second->type = OBJ_PROP_X00_COMPANION_EVENT;
        second->x.w = 2630 << 16;
        second->y.w = -(268 << 16);
        second->z.w = 308 << 16;
        second->depth = -7;
        second->drawMode = 0;
        second->dirFlags = 0;
        second->texSlot = 5;
        second->state = 0;
        second->substate = 0;
        second->substate2 = 0;
    }
    model = Actor_AllocProp();
    if (model) {
        /* Preserve the two scratchpad reads for the offsets and data base. */
        u8 *volatile *base = &sp_ModelFile;
        s32 *offsets = (s32 *)*base;
        s32 displacement = offsets[1];
        u8 *data = *base + displacement;

        model->interactFlag = 1;
        model->active = 1;
        model->type = OBJ_PROP_X00_ROT_LOWER;
        model->x.w = 2538 << 16;
        model->y.w = -(289 << 16);
        model->z.w = 693 << 16;
        model->drawMode = 17;
        model->depth = -7;
        model->subtype = 0;
        model->variant = 0;
        model->dirFlags = 0;
        model->texSlot = 5;
        model->state = 0;
        model->substate = 0;
        model->substate2 = 0;
        *(u8 **)((u8 *)model + 0xA0) = data;
    }
    links[0] = first;
    links[1] = second;
    links[2] = model;
    obj->state = 1;
}
