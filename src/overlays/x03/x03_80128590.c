#include "common.h"

extern u8 g_DrinkForGrownupsSub;
extern SBoxAttr x03_objBoxesC[];

/* Move left and down to a fixed point, then wait twice and set the event flag. */
void x03_MoveLeftDownFixedPt(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags = 0;
        obj->originX = obj->xRef->h.i;
        obj->originY = obj->y.h.i;
        obj->velX2 = -384;
        obj->velY2 = 32;
        obj->tpage = 1;
        obj->rotX = 0;
        obj->subtype = 1;
        obj->model = sp_TexSlots[x03_objBoxesC[obj->subtype].idx];
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->rotX = (obj->rotX + 4) & 0xFFF;
        obj->y.h.i = Math_SinScale(obj->rot, 64) + obj->originY;
        if (obj->xRef->h.i < 4860) {
            obj->xRef->h.i = 4860;
            obj->velY2 = 64;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 8;
        if (obj->velY2 > 384) {
            obj->velY2 = 384;
        }
        if (obj->y.h.i > -2402) {
            obj->y.h.i = -2402;
            obj->velY2 = 0;
            obj->timer = 30;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 4:
        if (--obj->timer <= 0) {
            obj->substate = 0;
            obj->substate2 = 0;
            g_DrinkForGrownupsSub = 1;
        }
        break;
    }
}

extern u8 g_EvMasterOfTheSkies;

/* Move upward with the player held 16 units above the actor. */
void x03_MoveUpwardPlayerHeld16(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX2 = 128;
        obj->velY2 = -16;
        obj->dirFlags = 0;
        obj->originY = obj->y.w;
        g_GameState.cameraLocked = 1;
        obj->anim = x03_objBoxesC[obj->subtype].anims[5];
        Anim_ReloadCountdown(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 * 256;
        obj->rotX = (obj->rotX + 4) & 0xFFF;
        obj->y.w = obj->originY + ((u32)Math_SinScale(obj->rot, 64) << 16);
        obj->originY += obj->velY2 * 256;
        obj->velY2 -= 16;
        if (obj->velY2 < -384) {
            obj->velY2 = -384;
        }
        g_PlayerXRef[1] = obj->xRef->h.i;
        g_PlayerY = obj->y.h.i - 16;
        if (obj->inView == 0) {
            g_EvMasterOfTheSkies = 2;
            obj->state = 3;
        }
        break;
    }
}

/* Select the update for the current substate. */
void x03_SelectUpdateSubstate3(Obj *obj) {
    switch (obj->substate) {
    case 0:
        Anim_Tick(obj);
        break;
    case 1:
        x03_MoveLeftDownFixedPt(obj);
        break;
    case 2:
        x03_MoveUpwardPlayerHeld16(obj);
        break;
    }
}

/* Show message 15 on interaction and restore the player when it finishes. */
void x03_ShowMsg15OnInteract(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            s32 facing;

            g_InputLocked = 1;
            g_EventLocked = 1;
            pos = *(SPos *)&obj->x;
            obj->parent = Text_CreateDefault(2, 15, &pos);
            obj->anim = x03_objBoxesC[obj->subtype].anims[9];
            Anim_Step(obj, 0);
#ifdef VERSION_JP
            g_PlayerDirFlags = 0;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate2++;
#else
            obj->dirFlags = obj->onFlaggedCell & 1;
            facing = obj->xRef->h.i < g_Player.xRef->h.i;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_PlayerDirFlags = facing;
            obj->substate2++;
#endif
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
#ifndef VERSION_JP
            obj->dirFlags = 1;
#endif
            obj->anim = x03_objBoxesC[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_GameState.hudHidden = 0;
            g_PlayerMoveSpeed = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->onFlaggedCell = 0;
            obj->substate2 = 0;
        }
        break;
    }
    if (!obj->inView) {
        obj->state = 3;
    }
}

/* Animate or run the active substate. */
void x03_AnimRunSubstate(Obj *obj) {
    switch (obj->substate) {
    case 0:
        Anim_Tick(obj);
        break;
    case 1:
        x03_ShowMsg15OnInteract(obj);
        break;
    }
}

void x03_MoveSpritePosAdvancePaired(Obj *obj);
void x03_AnimMoveSecondSpritePos(Obj *obj);
void x03_AnimObjDescendsReboundOn(Obj *obj);
void x03_AnimReboundVariantFasterHoriz(Obj *obj);

/* Dispatch the actor variant and restrict player movement for variant 4. */
void x03_DispatchActorVariantRestrictPlayer(Obj *obj) {
    switch (obj->workC) {
    case 0:
        switch (obj->substate) {
        case 0:
            x03_MoveSpritePosAdvancePaired(obj);
            break;
        case 1:
            Anim_Tick(obj);
            break;
        case 2:
            x03_AnimObjDescendsReboundOn(obj);
            break;
        }
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            x03_AnimMoveSecondSpritePos(obj);
            break;
        case 1:
            Anim_Tick(obj);
            break;
        case 2:
            x03_AnimReboundVariantFasterHoriz(obj);
            break;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            Anim_Tick(obj);
            break;
        case 1:
            x03_MoveLeftDownFixedPt(obj);
            break;
        case 2:
            x03_MoveUpwardPlayerHeld16(obj);
            break;
        }
        break;
    case 3:
        switch (obj->substate) {
        case 0:
            Anim_Tick(obj);
            break;
        case 1:
            x03_ShowMsg15OnInteract(obj);
            break;
        }
        break;
    case 4:
        if (!(g_EvilPigsDefeated & 4) && g_PlayerXRef[1] > 160) {
            g_PlayerXRef[1] = 160;
        }
        Anim_Tick(obj);
        break;
    }
}

/* Set subtype bounds, model and animation, then apply the area 2 override. */
void x03_SetSubtypeBoundsModelAnim(Obj *obj) {
    obj->boxHalfW = x03_objBoxesC[obj->subtype].box[0];
    obj->boxW = x03_objBoxesC[obj->subtype].box[1];
    obj->boxHalfH = x03_objBoxesC[obj->subtype].box[2];
    obj->boxH = x03_objBoxesC[obj->subtype].box[3];
    obj->tpage = x03_objBoxesC[obj->subtype].tpage;
    obj->model = sp_TexSlots[x03_objBoxesC[obj->subtype].idx];
    obj->anim = x03_objBoxesC[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    /* Reset rotation before the area check. */
    *(volatile s32 *)&obj->rot = 0;
    obj->renderFlags = 0;
    obj->drawMode = 0;
    if (g_Area == 2) {
        obj->anim = x03_objBoxesC[obj->subtype].anims[0];
        Anim_ReloadCountdown(obj);
        obj->active = 10;
        obj->renderFlags = 1;
        obj->clut = 0x784E;
    }
    obj->onFlaggedCell = 0;
    obj->depth = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Update the actor and wait for variant 3 to finish animating before release. */
void x03_UpdateActorWaitVariant3(Obj *obj) {
    switch (obj->state) {
    case 0:
        x03_SetSubtypeBoundsModelAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x03_DispatchActorVariantRestrictPlayer(obj);
        break;
    case 2:
        if (obj->workC == 3) {
            Obj_DispatchIfVisible(obj);
            Anim_Tick(obj);
            if (obj->inView == 0) {
                obj->state = 3;
            }
        } else {
            obj->state++;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
