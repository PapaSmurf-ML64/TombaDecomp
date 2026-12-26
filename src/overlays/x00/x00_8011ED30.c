#include "common.h"

extern void *x00_parentActorAnim, *x00_childActorAnim, *x00_childActorAnimB;

/* Carry the player between the two endpoints and animate the linked sprite. */
void x00_CarryPlayerTwoEndptsAnim(Obj *obj) {
    Obj *child;
    s16 offset;

    switch (obj->substate2) {
    case 0:
        obj->rotY = 0;
        obj->anim = x00_parentActorAnim;
        obj->velX = obj->xRef->h.i - g_Player.xRef->h.i;
        obj->velY = 0;
        Anim_ReloadCountdown(obj);
        obj->substate2++;
        /* fall through */
    case 1:
        obj->xRef->h.i++;
        g_Player.xRef->h.i = obj->xRef->h.i;
        child = obj->parent;
        child->xRef->h.i = g_Player.xRef->h.i - 6;
        obj->y.h.i = obj->velX2 + Math_SinScale((u8)(obj->rotY += 4), 4);
        Anim_Tick(obj);
        Anim_Tick(child);
        if (obj->xRef->h.i > 566 && g_Player.substate != 4) {
            child = obj->parent;
            child->anim = x00_childActorAnim;
            Anim_ReloadCountdown(child);
            obj->xRef->h.i = 566;
            child->xRef->h.i = obj->xRef->h.i - 5;
            obj->hitFlag = 0;
            obj->timer = 32;
            obj->substate2++;
            g_Player.dirFlags = 0;
            g_PlayerWork[9] = 20;
            g_Player.groundState = 1;
            g_Player.velX2 = 304;
            g_Player.state = 6;
            g_Player.hitFlag = 0;
            g_PlayerMoveSpeed = 0;
            g_Player.velX = 0;
            g_Player.velY = 0;
            g_Player.velY2 = 0;
            g_Player.substate = 4;
            g_Player.substate2 = 0;
        }
        break;
    case 2:
        child = obj->parent;
        Anim_Tick(obj);
        Anim_Tick(child);
        obj->y.h.i = obj->velX2 + Math_SinScale((u8)(obj->rotY += 4), 4);
        if (g_Player.hitFlag) {
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->timer = 60;
            obj->substate2 = 3;
            obj->velX2 = obj->y.h.i;
        }
        break;
    case 3:
        child = obj->parent;
        Anim_Tick(obj);
        Anim_Tick(child);
        offset = Math_SinScale((u8)(obj->rotY += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        obj->velX2++;
        if (--obj->timer > 0) {
            if (obj->timer == 20) {
                child = obj->parent;
                child->anim = x00_childActorAnimB;
                Anim_ReloadCountdown(child);
            }
        } else {
            child = obj->parent;
            child->depth = 30;
            obj->substate2++;
        }
        /* fall through */
    case 4:
        child = obj->parent;
        Anim_Tick(obj);
        Anim_Tick(child);
        obj->y.h.i = obj->velX2 + Math_SinScale((u8)(obj->rotY += 4), 4);
        if (g_Player.substate == 3) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer == 0) {
            child = obj->parent;
            child->y.h.i += 4;
            obj->timer = 58;
            obj->substate2++;
        }
        break;
    case 6:
        Anim_Tick(obj->parent);
        Anim_Tick(obj);
        offset = Math_SinScale((u8)(obj->rotY += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        obj->velX2--;
        if (--obj->timer > 0) {
            if (obj->timer == 40) {
                Audio_StartUncachedEntry(8, 0, 0);
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
            }
            if (obj->timer == 20) {
                child = obj->parent;
                child->anim = x00_childActorAnim;
                Anim_ReloadCountdown(child);
                child->depth = -10;
            }
        } else {
            g_PlayerThrownObj->state = 3;
            obj->substate2++;
        }
        break;
    case 7:
        Anim_Tick(obj->parent);
        Anim_Tick(obj);
        obj->y.h.i = obj->velX2 + Math_SinScale((u8)(obj->rotY += 4), 4);
        if (g_X00IntroNpcMsgStep == 3) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 8:
        Anim_Tick(obj->parent);
        Anim_Tick(obj);
        obj->y.h.i = obj->velX2 + Math_SinScale((u8)(obj->rotY += 4), 4);
        if (--obj->timer == 0) {
            g_Player.dirFlags ^= 1;
            child = obj->parent;
            child->dirFlags ^= 1;
            obj->substate2++;
        }
        break;
    case 9:
        Anim_Tick(obj->parent);
        Anim_Tick(obj);
        obj->xRef->h.i--;
        g_Player.xRef->h.i = obj->xRef->h.i;
        child = obj->parent;
        child->xRef->h.i = g_Player.xRef->h.i + 6;
        obj->y.h.i = obj->velX2 + Math_SinScale((u8)(obj->rotY += 4), 4);
        if (obj->xRef->h.i <= 296) {
            g_Player.dirFlags = 1;
            g_PlayerWork[9] = 14;
            g_Player.groundState = 1;
            g_Player.velX2 = -256;
            g_Player.state = 6;
            g_Player.hitFlag = 0;
            g_Player.velY2 = 0;
            g_Player.substate = 4;
            g_Player.substate2 = 0;
            obj->timer = 64;
            obj->substate2++;
        }
        break;
    case 10:
        child = obj->parent;
        Anim_Tick(obj);
        Anim_Tick(child);
        offset = Math_SinScale((u8)(obj->rotY += 4), 4);
        obj->y.h.i = obj->velX2 + offset;
        obj->velX2++;
        if (--obj->timer > 0) {
            if (obj->timer == 20) {
                child = obj->parent;
                child->anim = x00_childActorAnimB;
                Anim_ReloadCountdown(child);
            }
        } else {
            child = obj->parent;
            child->state = 2;
            obj->state = 2;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            g_InputLocked = 0;
        }
        break;
    }
}

void x00_AnimPairedObjsAdvanceEvent(Obj *);

/* Dispatch the paired event, then move left with a vertical oscillation. */
void x00_DispatchPairedEventMoveLeft(Obj *obj) {
    switch (obj->substate) {
    case 0:
        x00_AnimPairedObjsAdvanceEvent(obj);
        break;
    case 1:
        x00_CarryPlayerTwoEndptsAnim(obj);
        break;
    case 2:
        switch (obj->substate2) {
        case 0:
            obj->hitFlag = 0;
            obj->rotY = 0;
            obj->anim = x00_parentActorAnim;
            obj->velY2 = obj->y.h.i;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
            /* fall through */
        case 1:
            obj->xRef->h.i--;
            obj->y.h.i = obj->velX2 + Math_SinScale(++obj->rotY & 0xFF, 4);
            Anim_Tick(obj);
            if (obj->xRef->h.i < 296) {
                obj->xRef->h.i = 296;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    }
}

/* Create the companion sprite and run the event while the object is visible. */
void x00_CreateCompSpriteRunEvent(Obj *obj) {
    Obj *child;
    u8 state = obj->state;

    switch (state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->boxHalfW = 20;
            obj->boxW = 40;
            obj->boxHalfH = 12;
            obj->boxH = 24;
            obj->model = sp_StageSpriteModels[0];
            obj->tpage = 8;
            obj->renderFlags = 0;
            obj->drawMode = 0;
            obj->hitFlag = 0;
            obj->onFlaggedCell = 0;
            obj->depth = 4;
            child = Actor_AllocEffect();
            if (child) {
                child->active = 1;
                child->type = OBJ_EFFECT_ANIM_ONCE;
                child->x.w = obj->x.w;
                child->y.w = obj->y.w + (16 << 16);
                child->z.w = obj->z.w;
                child->tpage = obj->tpage;
                child->depth = -10;
                child->renderFlags = 0;
                child->drawMode = 0;
                child->dirFlags = 1;
                child->model = sp_StageSpriteModels[0];
                child->texSlot = obj->texSlot;
                child->anim = x00_childActorAnim;
                Anim_ReloadCountdown(child);
                obj->parent = child;
                child->state = 1;
            }
            obj->substate++;
            break;
        case 1:
            obj->state = state + 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->inView) x00_DispatchPairedEventMoveLeft(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
