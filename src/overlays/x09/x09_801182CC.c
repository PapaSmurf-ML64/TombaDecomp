#include "common.h"

/* Second source file in the x09 overlay's own code: its rodata starts a new
 * object at 0x80115274 (x09_WaitStartFlagSetUp's jump table). The text boundary is
 * provisional: the file starts after x09_CountDown60SpawnTwo, at or before x09_WaitStartFlagSetUp. */

extern void (*g_AreaObjHandlers[])(Obj *);
extern void (*g_SubtypeObjHandlers[])(Obj *);
void x09_Area0Update(Obj *obj);
void x09_AreaUpdate(Obj *obj);
void x09_CameraArea6(u8 *obj);
void x09_OscRotRevAccelTwo(Obj *obj);
void x09_DispatchMoveUpdateSubstate(Obj *obj);
void x09_SpawnChildGroupSubtypeRetaining(Obj *obj);
void x09_PlayRequestedSfxPairMove(Obj *obj);
void x09_MoveDownTimedIntervalSelect(Obj *obj);
void x09_MoveUpTimedIntervalSelect(Obj *obj);
Obj *x09_SpawnParentLinkedActor(Obj *parent, s32 index);
extern void *x09_actorAnims[];

extern u8 g_X09EventFlagA;

/* Wait for the start flag, set up the collision boxes and pose, then hand over to the sprite update. */
void x09_WaitStartFlagSetUp(Obj *obj) {
    s16 *box;

    switch (obj->substate) {
    case 0:
        if (g_X09EventFlagA) {
            obj->timer = 16;
            obj->substate++;
        }
        if (obj->subtype != 1) {
            Obj_DispatchIfVisible(obj);
        }
        return;
    case 1:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        if (obj->subtype != 1) {
            Obj_DispatchIfVisible(obj);
        }
        return;
    case 2:
        if (obj->subtype == 0) {
            box = (s16 *)&obj->animSelect;
            box[0] = -0x35;
            box[1] = -0x2C;
            box[2] = 0;
            box[4] = 0x34;
            box[5] = -0x2C;
            box[6] = 0;
            box[8] = -0x35;
            box[9] = 0x14;
            box[10] = 0;
            box[12] = 0x34;
            box[13] = 0x14;
            box[14] = 0;
            obj->anim = x09_actorAnims[11];
        }
        obj->timer = 8;
        obj->substate++;
        Obj_DispatchIfVisible(obj);
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 4:
        obj->tpage = 1;
        obj->substate++;
        if (obj->subtype == 0) {
            obj->subtype = 0;
            obj->variant = 0;
            obj->anim = x09_actorAnims[0];
            x09_CopyFourCoordPairsFrame(obj);
        } else {
            obj->subtype = 1;
            obj->variant = 3;
            obj->anim = x09_actorAnims[3];
            Anim_ReloadCountdown(obj);
            x09_CopyFourCoordPairsFrame(obj);
            g_GameState.itemUseActive = 0;
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            g_GameState.hudHidden = 0;
            Inventory_Remove(0x8A, 1);
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 5:
        if (obj->subtype == 1) {
            Anim_Tick(obj);
            x09_CountDown60SpawnTwo(obj);
        }
        Obj_DispatchIfVisible(obj);
        break;
    }
}

void x09_WaitStartFlagSetUp(Obj *obj);
void x09_SwitchThreePosesLinkedObjs(Obj *obj);

/* Initialize and update the sprite pair, resuming from state 2 in mode 32. */
void x09_InitUpdateSpritePairResuming(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u8 step = obj->substate;

        switch (step) {
        case 0:
            obj->substate = step + 1;
            break;
        case 1:
            obj->state = state + 1;
            obj->substate = 0;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->auxWork32 = obj->x.h.i;
            *(s32 *)obj->pad60 = obj->y.h.i;
            obj->scale = obj->z.h.i;
            if (obj->dirFlags & 0x80) {
                x09_SetUpTwoSpritesPals(obj);
            } else {
                x09_SetUpAnimObjAllocate(obj);
            }
            break;
        }
        break;
    }
    case 1:
        if (g_GameState.depthLayerCur != 32 && g_GameplayActive == 1) {
            obj->state = state + 1;
            break;
        }
        x09_ApplyParentMatrix(obj);
        if (obj->dirFlags & 0x80) {
            x09_WaitStartFlagSetUp(obj);
        } else {
            Obj_DispatchIfVisible(obj);
            if (obj->subtype != 0) {
                x09_SwitchThreePosesLinkedObjs(obj);
            }
        }
        break;
    case 2:
        if (g_GameState.depthLayerCur == 32) {
            obj->state = state - 1;
        }
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Switch between three poses as the linked object's mode changes, playing a cue every 240 ticks. */
void x09_SwitchThreePosesLinkedObjs(Obj *obj) {
    u8 mode;

    switch (obj->substate) {
    case 0:
        switch (obj->substate2) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->scriptControl;
            if (mode == 1) {
                obj->substate2 = 1;
                obj->variant = 4;
                obj->anim = x09_actorAnims[4];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            } else if (mode == 2) {
                obj->substate2 = 2;
                obj->variant = 9;
                obj->anim = x09_actorAnims[9];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->variant = 2;
                obj->anim = x09_actorAnims[2];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        case 2:
            if (Anim_Tick(obj)) {
                obj->substate = 2;
                obj->substate2 = 0;
                obj->variant = 3;
                obj->anim = x09_actorAnims[3];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        }
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->scriptControl;
            if (mode == 1) {
                if (obj->inView) {
                    Anim_Tick(obj);
                    if (++obj->timer % 240 == 0) {
                        Sound_PlayGetChannel(0x91);
                    }
                }
            } else if (mode == 3) {
                obj->substate2 = 1;
                obj->variant = 5;
                obj->anim = x09_actorAnims[5];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            } else if (mode == 2) {
                obj->substate2 = 2;
                obj->variant = 6;
                obj->anim = x09_actorAnims[6];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->substate = 0;
                obj->substate2 = 0;
                obj->variant = 1;
                obj->anim = x09_actorAnims[1];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        case 2:
            if (Anim_Tick(obj)) {
                obj->substate = 2;
                obj->substate2 = 0;
                obj->variant = 3;
                obj->anim = x09_actorAnims[3];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        }
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            if ((*(Obj **)((u8 *)obj + 0xA8))->scriptControl == 2 && obj->inView) {
                Anim_Tick(obj);
                if (++obj->timer % 240 == 0) {
                    Sound_PlayGetChannel(0x92);
                }
            }
            mode = (*(Obj **)((u8 *)obj + 0xA8))->scriptControl;
            if (mode == 3) {
                obj->substate2 = 1;
                obj->variant = 8;
                obj->anim = x09_actorAnims[8];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            } else if (mode == 1) {
                obj->substate2 = 2;
                obj->variant = 7;
                obj->anim = x09_actorAnims[7];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        case 1:
            if (Anim_Tick(obj)) {
                obj->substate = 0;
                obj->substate2 = 0;
                obj->variant = 1;
                obj->anim = x09_actorAnims[1];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        case 2:
            if (Anim_Tick(obj)) {
                obj->substate = 1;
                obj->substate2 = 0;
                obj->variant = 2;
                obj->anim = x09_actorAnims[2];
                Anim_ReloadCountdown(obj);
                x09_CopyFourCoordPairsFrame(obj);
            }
            break;
        }
        break;
    }
}

extern void **x09_subtypeAnimTables[];
extern u16 x09_subtypeClutX[], x09_subtypeClutY[];

/* Decode scale and rotation from the two nibbles of the sprite parameter. */
void x09_DecodeScaleRotTwoNibbles(Obj *obj) {
    u8 state = obj->state;
    u32 scale, rotation;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->tpage = 10;
        obj->renderFlags = 1;
        obj->clut = ((x09_subtypeClutY[obj->subtype] + obj->variant) << 6) |
                    ((x09_subtypeClutX[obj->subtype] >> 4) & 0x3F);
        obj->model = sp_TexSlots[3];
        obj->anim = x09_subtypeAnimTables[obj->subtype][0];
        scale = *(u8 *)&obj->boxHalfW >> 4;
        if (scale < 12) {
            obj->scale = 0x1000 + scale * 1024;
        } else {
            obj->scale = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->boxHalfW & 15;
        if (rotation < 8) {
            obj->rot = rotation * 4;
        } else {
            obj->rot = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        break;
    case 1:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleMargin(obj, 200);
#else
        Obj_DispatchIfVisibleX(obj, 200);
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
