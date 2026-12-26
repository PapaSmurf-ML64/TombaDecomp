#include "common.h"

extern SAnimSet x17_animsA[];
extern SAnimSet x17_animsB[];
extern u8 g_EvWiseMan10000, g_X17AreaFlagB, g_InvKeyToOlPond;

extern void *x17_eventAnimA;
extern void *x17_eventAnimB;
extern void *x17_eventAnimC;
extern void *x17_eventAnimD;
extern void *x17_eventVariantAnimsA[];
extern void *x17_eventAnimE;
extern void *x17_eventAnimF;
extern void *x17_eventVariantAnimsB[];
extern void *x17_eventAnimG;
extern void *x17_eventVariantAnimsC[];
extern void *x17_eventAnimH;
extern void *x17_eventAnimI;
extern void *x17_eventVariantAnimsD[];
extern void *x17_eventAnimJ;
extern void *x17_eventAnimK;
extern void *x17_eventAnimL;
extern void *x17_eventAnimM;

/* Set up a scenery sprite by subtype and update its camera-relative position. */
void x17_SetUpScenerySpriteSubtype(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->substate = 0;
        obj->dirFlags = 1;
        obj->state++;
        obj->clut = GetClut(128, 511);
        obj->drawMode = 7;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        switch (obj->subtype) {
        case 0:
            obj->renderFlags = 1;
            /* Scalar stores keep layer and depth before priority in each case. */
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            if (g_X17AreaEventFlagA) {
                obj->anim = x17_eventAnimB;
            } else {
                obj->anim = x17_eventAnimA;
            }
            break;
        case 1:
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = x17_eventAnimC;
            break;
        case 2:
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 8;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = x17_eventAnimD;
            break;
        case 3:
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 2;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = x17_eventVariantAnimsA[obj->variant];
            break;
        case 4:
            obj->renderFlags = 1;
            obj->tpage = 2;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = x17_eventAnimE;
            break;
        case 5:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = x17_eventAnimF;
            break;
        case 6:
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 4;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = x17_eventVariantAnimsB[obj->variant];
            break;
        case 7:
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 4;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = x17_eventVariantAnimsC[obj->variant];
            break;
        case 8:
            obj->renderFlags = 1;
            obj->tpage = 6;
            obj->depth = -10;
            obj->z.h.i = 100;
            obj->anim = x17_eventAnimH;
            break;
        case 9:
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 100;
            obj->depth = -10;
            obj->anim = x17_eventAnimI;
            break;
        case 10:
            obj->renderFlags = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 6;
            *(s16 *)((u8 *)obj + 0x1A) = 200;
            obj->depth = 2;
            obj->anim = x17_eventVariantAnimsD[obj->variant];
            break;
        case 11:
            obj->renderFlags = 1;
            obj->tpage = 6;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = x17_eventAnimK;
            break;
        case 12:
            obj->renderFlags = 1;
            obj->tpage = 6;
            obj->depth = 2;
            obj->z.h.i = 300;
            obj->anim = x17_eventAnimL;
            break;
        case 13:
            obj->renderFlags = 1;
            obj->tpage = 6;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = x17_eventAnimM;
            break;
        }
        obj->model = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->inView = 1;
        /* Scalar stores keep each coordinate update with its camera load. */
        *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
        *(s16 *)((u8 *)obj + 0x16) = obj->originY - sp_ViewBottom;
        ObjList3_Push(obj);
        if (g_Area == 5) {
            switch (obj->substate) {
            case 0:
                if (g_EvCivilizationMachine == 0xFF) {
                    switch (obj->subtype) {
                    case 6:
                        obj->anim = x17_eventAnimG;
                        Anim_ReloadCountdown(obj);
                        break;
                    case 10:
                        obj->anim = x17_eventAnimJ;
                        Anim_ReloadCountdown(obj);
                        break;
                    }
                    obj->substate++;
                }
                break;
            case 1:
                Anim_Tick(obj);
                break;
            }
        } else {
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

/* Select the object's animation and set its starting frame. */
void x17_SelectObjsAnimSetStarting(Obj *obj, u16 animation, s16 frame) {
    obj->anim = x17_animsA[obj->subtype].anims[animation];
    Anim_Step(obj, frame);
}

/* Run the contact interaction or switch to walking on the pending event. */
void x17_RunContactInteractSwitchWalking(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_GameState.eventLock = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->anim = x17_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->parent = Text_CreateDefault(2, 0x2C, &pos);
            obj->substate2++;
        } else if (g_GameState.itemUseActive) {
            if (g_GameState.activeItemId == 60 && g_EvBreakTheRustyDoor == 1) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
            g_GameState.itemUseActive = 0;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x17_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            g_GameState.eventLock = 0;
            g_Player.moveSpeed = 0;
            /* Keep the initial timer store before the flag check. */
            *(volatile s16 *)&obj->timer = 4;
            sp_FadeLevel = 0;
            if (g_EvBreakTheRustyDoor == 0) {
                Audio_StartUncachedEntry(0x66, 1, 1);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        sp_FadeLevel = 0;
        obj->anim = x17_animsA[obj->subtype].anims[0];
        Anim_Step(obj, 0);
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Run one of two contact interactions and restore the actor and player. */
void x17_RunOneTwoContactInteract(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_GameState.eventLock = 1;
            g_GameState.inputLocked = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->anim = x17_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            *(u16 *)obj->padBC = obj->dirFlags;
            /* Keep the facing store before the interaction flag check. */
            *(volatile u16 *)&obj->dirFlags = obj->onFlaggedCell & 1;
            if (g_EvWiseMan10000 == 1) {
                obj->parent = Text_CreateDefault(2, 0x26, &pos);
                obj->substate2 = 3;
            } else {
                obj->parent = Text_CreateDefault(2, 0x23, &pos);
                obj->substate2++;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            sp_FadeLevel = 0;
            g_GameState.inputLocked = 0;
            g_GameState.eventLock = 0;
            g_Player.moveSpeed = 0;
            obj->timer = 4;
            obj->anim = x17_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 3:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            sp_FadeLevel = 0;
            g_GameState.eventLock = 0;
            g_GameState.inputLocked = 0;
            g_Player.moveSpeed = 0;
            obj->timer = 4;
            obj->anim = x17_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            if (!g_InvKeyToOlPond) {
                Inventory_Add(0x9B, 1, 1);
                obj->timer = 200;
            }
            obj->substate2 = 2;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
        g_GameState.inputLocked = 0;
        g_Player.moveSpeed = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        sp_FadeLevel = 0;
        obj->anim = x17_animsA[obj->subtype].anims[0];
        Anim_Step(obj, 0);
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Walk left, switching the player state after 60 updates. */
void x17_WalkLeft(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        g_GameState.eventLock = 1;
        g_GameState.inputLocked = 1;
        g_PlayerControlMode = 2;
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->anim = x17_animsA[obj->subtype].anims[1];
        Anim_Step(obj, 0);
        obj->dirFlags = 1;
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        obj->xRef->h.i -= 2;
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            Inventory_Remove(60, 1);
            g_X17AreaEventFlagA = 1;
            g_Player.state = 1;
            g_Player.substate = 0x31;
            g_Player.substate2 = 0;
            Inventory_Remove(60, 1);
            obj->substate2++;
        }
        break;
    case 2:
        obj->xRef->h.i -= 2;
        Anim_Tick(obj);
        break;
    }
}

/* Start a scripted interaction on contact and restore the actor and player afterward. */
void x17_StartScriptedInteractOnContact(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_PlayerControlMode = 2;
            g_GameState.eventLock = 1;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            obj->anim = x17_animsA[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            /* Keep the pointer store before the flag check. */
            *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 0x30, &pos);
            if (!g_X17AreaFlagB) {
                g_X17AreaFlagB = 1;
                g_Info2DialogClearCount++;
            }
            Text_AllocObject(g_Info2DialogClearCount + 0x32, 2);
            obj->substate2++;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x17_animsA[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2 = 2;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer != 0) {
            obj->substate2 = 9;
        }
        break;
    case 9:
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        obj->dirFlags = *(u16 *)obj->padBC;
        sp_FadeLevel = 0;
        obj->anim = x17_animsA[obj->subtype].anims[0];
        Anim_Step(obj, 0);
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Dispatch actor interactions and handle the timed player state change. */
void x17_DispatchActorInteractHandleTimed(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_GameState.itemUseActive) {
            if (g_GameState.activeItemId == 60 && g_EvBreakTheRustyDoor == 1) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
            g_GameState.itemUseActive = 0;
            break;
        }
        if (obj->onFlaggedCell && obj->workC == 1) {
            obj->substate = 5;
            obj->substate2 = 0;
        }
        if (g_EvBreakTheRustyDoor != 0xFF) {
            if (g_X17AreaEventFlagA == 1) {
                obj->substate = 4;
            } else {
                obj->substate = 1;
            }
            obj->substate2 = 0;
        }
        break;
    case 1:
        x17_RunContactInteractSwitchWalking(obj);
        break;
    case 2:
        x17_RunOneTwoContactInteract(obj);
        break;
    case 3:
        x17_WalkLeft(obj);
        break;
    case 4:
        switch (obj->substate2) {
        case 0:
            if (g_GameState.gameplayActive) {
                g_GameState.eventLock = 1;
                g_GameState.inputLocked = 1;
                g_PlayerControlMode = 2;
                g_Player.state = 5;
                g_Player.substate = 0;
                g_Player.substate2 = 0;
                Audio_InvalidateAndRestart(0x66, 0);
                obj->timer = 300;
                obj->substate2++;
            }
            break;
        case 1:
            if (--obj->timer <= 0) {
                g_X17AreaEventFlagA = 1;
                g_Player.state = 1;
                g_Player.substate = 0x20;
                g_Player.substate2 = 0;
                obj->substate2++;
            }
            break;
        }
        break;
    case 5:
        x17_StartScriptedInteractOnContact(obj);
        break;
    }
}

typedef struct {
    u8 bounds[4];
    s16 unk4;
    s16 texture;
    void **anims;
} X17Setup;

extern X17Setup x17_objBoxesA[];

/* Initialize bounds and animation, then request release if unkBA is zero and the flag is 0xFF. */
void x17_InitBoundsAnimRequestRelease(Obj *obj) {
    obj->boxHalfW = x17_objBoxesA[obj->subtype].bounds[0];
    obj->boxW = x17_objBoxesA[obj->subtype].bounds[1];
    obj->boxHalfH = x17_objBoxesA[obj->subtype].bounds[2];
    obj->boxH = x17_objBoxesA[obj->subtype].bounds[3];
    obj->tpage = x17_objBoxesA[obj->subtype].unk4;
    obj->model = sp_TexSlots[x17_objBoxesA[obj->subtype].texture];
    obj->anim = x17_animsA[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->depth = 0;
    obj->drawMode = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (obj->workC == 0 && g_EvWeNeedPower == 0xFF) {
        obj->state = 3;
    }
}

/* Initialize, update or release the actor according to its lifecycle state. */
void x17_InitUpdateReleaseActorLifecycle(Obj *obj) {
    switch (obj->state) {
    case 0:
        x17_InitBoundsAnimRequestRelease(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x17_DispatchActorInteractHandleTimed(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Select the object's animation from the second table and set its starting frame. */
void x17_SelectObjsAnimSecondTbl(Obj *obj, u16 animation, s16 frame) {
    obj->anim = x17_animsB[obj->subtype].anims[animation];
    Anim_Step(obj, frame);
}

/* Start the subtype's interaction, wait for completion and restore the actor's facing. */
void x17_StartSubtypesInteractWaitCompletion(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        if (obj->onFlaggedCell) {
            pos = *(SPos *)&obj->x;
            g_GameState.eventLock = 1;
            g_PlayerControlMode = 2;
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->anim = x17_animsB[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            *(u16 *)obj->padBC = obj->dirFlags;
            obj->dirFlags = obj->onFlaggedCell & 1;
            switch (obj->subtype) {
            case 0:
                obj->parent = Text_CreateDefault(2, 0x23, &pos);
                break;
            case 1:
                obj->parent = Text_CreateDefault(2, 0x27, &pos);
                break;
            }
            obj->substate2 = 1;
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2 = 9;
        }
        break;
    case 9:
        sp_FadeLevel = 0;
        g_GameState.eventLock = 0;
        g_Player.moveSpeed = 0;
        obj->anim = x17_animsB[obj->subtype].anims[0];
        Anim_Step(obj, 0);
        obj->dirFlags = *(u16 *)obj->padBC;
        g_Player.state = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->onFlaggedCell = 0;
        obj->substate = 1;
        obj->substate2 = 0;
        break;
    }
}

/* Return immediately. */
void x17_Nop(void) {
}

/* Advance the animation or run the secondary state handler. */
void x17_AdvanceAnimRunSecondaryState(Obj *obj) {
    switch (obj->substate) {
    case 0:
        Anim_Tick(obj);
        break;
    case 1:
        x17_StartSubtypesInteractWaitCompletion(obj);
        break;
    }
}

extern X17Setup x17_objBoxesB[];

/* Initialize the second actor type and choose its starting substate. */
void x17_InitSecondActorTypeChoose(Obj *obj) {
    obj->boxHalfW = x17_objBoxesB[obj->subtype].bounds[0];
    obj->boxW = x17_objBoxesB[obj->subtype].bounds[1];
    obj->boxHalfH = x17_objBoxesB[obj->subtype].bounds[2];
    obj->boxH = x17_objBoxesB[obj->subtype].bounds[3];
    obj->tpage = x17_objBoxesB[obj->subtype].unk4;
    obj->model = sp_TexSlots[x17_objBoxesB[obj->subtype].texture];
    obj->anim = x17_animsB[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    /* Keep the rotation reset before the substate flag load. */
    *(volatile s32 *)&obj->rot = 0;
    obj->renderFlags = 0;
    obj->depth = 0;
    obj->drawMode = 0;
    obj->substate = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (g_EvWiseMan10000) {
        obj->substate = 1;
    }
}

/* Initialize, update or release the actor using the second animation table. */
void x17_InitUpdateReleaseActorSecond(Obj *obj) {
    switch (obj->state) {
    case 0:
        x17_InitSecondActorTypeChoose(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            Anim_Tick(obj);
            break;
        case 1:
            x17_StartSubtypesInteractWaitCompletion(obj);
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Return immediately. */
void x17_Nop2(void) {
}

extern u8 g_X17AreaEventDoneA;

/* Shake the camera, switch player animations and move the player right. */
void x17_CameraShake(Obj *obj) {
    s32 jitter;
    s16 base;
    s16 *cameraX;

#ifdef VERSION_JP
    switch (obj->substate2) {
    case 0:
        if (g_AreaEntry) {
            if (g_PlayerZRef[1] < 0x50) {
                common_SetHudAnimIfChanged(&g_Player, 0x2C);
                g_PlayerState = 5;
                g_PlayerSubstate = 0x65;
                g_PlayerSubstate2 = 0;
                obj->substate2 = 1;
                if (g_X17AreaEventFlagA && !g_X17AreaEventDoneA) {
                    *(s16 *)((u8 *)obj + 8) = 30;
                    *(s32 *)((u8 *)obj + 0x10) = sp_CamPosX;
                    obj->y.w = sp_CamPosY;
                    g_GameState.cameraLocked = 1;
                    Sound_Play2(0x28, 0x7F);
                    obj->substate2 = 3;
                    g_X17AreaEventDoneA = 1;
                }
                g_GameplayActive = 1;
            }
        } else {
            if (g_PlayerZRef[1] < 0x64) {
                common_SetHudAnimIfChanged(&g_Player, 0x2B);
                g_PlayerState = 5;
                g_PlayerSubstate = 0x65;
                g_GameplayActive = 1;
                g_PlayerSubstate2 = 0;
                obj->substate2 = 2;
            }
        }
        break;
    case 1:
        g_PlayerZRef[1] -= 3;
        break;
    case 2:
        g_PlayerZRef[1] += 3;
        break;
    case 3:
        jitter = Rand();
        base = obj->x.w - 4;
        cameraX = &sp_CamPosX;
        *cameraX = base + (jitter & 7);
        jitter = Rand();
        base = obj->y.w - 2;
        sp_CamPosY = base + (jitter & 3);
        if (--*(s16 *)((u8 *)obj + 8) <= 0) {
            *cameraX = *(s32 *)((u8 *)obj + 0x10);
            sp_CamPosY = obj->y.w;
            g_GameState.cameraLocked = 0;
            obj->substate2 = 1;
        }
        break;
    }
#else
    switch (obj->substate2) {
    case 0:
        if (g_AreaEntry) {
            if (g_PlayerZRef[1] < 100) {
                obj->substate2 = 2;
                if (g_X17AreaEventFlagA && !g_X17AreaEventDoneA) {
                    g_PlayerState = 5;
                    g_PlayerSubstate = 100;
                    g_PlayerSubstate2 = 0;
                    g_PlayerInteractHit = 2;
                    /* Scalar accesses preserve the order of timer and camera stores. */
                    *(s16 *)((u8 *)obj + 8) = 30;
                    *(s32 *)((u8 *)obj + 0x10) = sp_CamPosX;
                    obj->y.w = sp_CamPosY;
                    g_GameState.cameraLocked = 1;
                    Sound_Play2(0x28, 0x7F);
                    obj->substate2 = 3;
                    g_X17AreaEventDoneA = 1;
                    g_InputLocked = 1;
                    g_EventLocked = 1;
                }
            }
            break;
        }
        /* fall through */
    case 1:
    case 2:
        g_PlayerCarryTimer = 8;
        break;
    case 3:
        jitter = Rand();
        base = obj->x.w - 4;
        cameraX = &sp_CamPosX;
        *cameraX = base + (jitter & 7);
        jitter = Rand();
        base = obj->y.w - 2;
        sp_CamPosY = base + (jitter & 3);
        /* Keep the timer and saved X accesses after the scratchpad writes. */
        if (--*(s16 *)((u8 *)obj + 8) <= 0) {
            g_PlayerInteractHit = 0;
            *cameraX = *(s32 *)((u8 *)obj + 0x10);
            sp_CamPosY = obj->y.w;
            g_GameplayActive = 1;
            g_GameState.cameraLocked = 0;
            obj->substate2 = 4;
            *(s16 *)((u8 *)obj + 8) = 60;
        }
        break;
    case 4:
        if (--obj->clut <= 0) {
            common_SetHudAnimAndLatch(&g_Player, 0x24, 0);
            obj->clut = 60;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->clut <= 0) {
            common_SetHudAnimIfChanged(&g_Player, 0x2B);
            obj->substate2++;
        }
        break;
    case 6:
        g_PlayerZRef[1] += 3;
        break;
    }
#endif
}

/* Set the object's state to 3. */
void x17_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Advance the task, run its update in state 1 and release it in state 3. */
void x17_AdvanceTaskRunUpdateIn(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        x17_CameraShake(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
