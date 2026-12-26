#include "common.h"


extern Pair16 g_MoveTableBounceA[];
extern void *x04_stateAnims[];

/* Move the effect through three rising phases, resetting its scale at each transition. */
void x04_MoveEffectThreeRisingPhases(Obj *obj) {
    s16 speed;

    switch (obj->substate) {
    case 0:
        obj->moveTable = g_MoveTableBounceA;
        obj->velY = 256;
        obj->velY2 = 4;
        obj->scale = 0x1000;
        obj->timer = 32;
        obj->substate++;
        /* fall through */
    case 1:
        Obj_MoveXByTable(obj, obj->dirFlags);
        obj->y.w -= obj->velY * 256;
        obj->scale += 32;
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    case 2:
        obj->substate++;
        obj->anim = x04_stateAnims[1];
        obj->scale = 0x1000;
        obj->timer = 64;
        /* fall through */
    case 3:
        Obj_MoveXByTable(obj, obj->dirFlags);
        obj->y.w -= obj->velY * 256;
        speed = obj->velY;
        if (speed > 0x4000) {
            obj->velY = speed - obj->velY2;
        }
        obj->scale += 32;
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    case 4:
        obj->moveTable = g_MoveTableBounceB;
        obj->substate++;
        obj->anim = x04_stateAnims[2];
        obj->scale = 0x1000;
        obj->timer = 160;
        /* fall through */
    case 5:
        Obj_MoveXByTable(obj, obj->dirFlags);
        obj->y.w -= 0x4000;
        obj->scale += 32;
        if (--obj->timer == -1) {
            obj->state = 3;
        }
        break;
    }
}

s32 x04_UseDepthRange90540(Obj *obj);

/* Spawn the rising effect every 64 ticks or update and release an existing effect. */
void x04_SpawnRisingEffect64Ticks(Obj *obj) {
    Obj *effect;
    u32 model;
    void *animation;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            if (!(sp_FrameCount & 63)) {
                effect = Actor_AllocEffect();
                if (effect != NULL) {
                    effect->active = 1;
                    effect->type = OBJ_EFFECT_X04_RISING_64;
                    effect->subtype = 1;
                    effect->variant = 0;
                    effect->dirFlags = 1;
                    effect->tpage = 8;
                    effect->renderFlags = 0x80;
                    model = sp_StageSpriteModels[0];
                    animation = x04_stateAnims[0];
                    effect->drawMode = 1;
                    effect->model = model;
                    effect->anim = animation;
                    effect->xRef->w = obj->xRef->w;
                    effect->y.w = obj->y.w + 0x100000;
                    effect->xRef2->w = obj->xRef2->w;
                }
            }
            break;
        case 1:
            obj->state++;
            obj->substate = 0;
            break;
        }
        break;
    case 1:
        x04_UseDepthRange90540(obj);
        x04_MoveEffectThreeRisingPhases(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x04_subtypeAnimsB[];

/* Set up the effect, optionally play the area sound and delay its animation. */
void x04_SetUpEffectPlayArea(Obj *obj) {
    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            obj->substate++;
            obj->tpage = 9;
            obj->renderFlags = 0x80;
            obj->model = sp_StageSpriteModels[0];
            obj->anim = x04_subtypeAnimsB[obj->subtype];
            Anim_ReloadCountdown(obj);
            obj->timer = Rand() & 3;
            if ((obj->dirFlags >> 1) & 1) {
                if (g_Area < 4) {
                    Sound_PlayGetChannel(0x7D);
                } else {
                    Sound_PlayGetChannel(0x85);
                }
            }
            break;
        case 1:
            if (--obj->timer == -1) {
                obj->state++;
                obj->substate = 0;
            }
            break;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x04_propAnimE;

/* Wait for progress or shrink the sprite until its timer expires. */
void x04_WaitProgShrinkSpriteTimer(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        if (obj->subtype == 0) {
            obj->tpage = 1;
            obj->depth = 2;
        } else {
            obj->tpage = 17;
            obj->drawMode = 1;
            obj->scale = 0x1400;
            obj->depth = -12;
        }
        obj->timer = 2;
        obj->renderFlags = 0x80;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x04_propAnimE;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype == 0) {
            if (g_FlowerGardenCount >= 23) {
                obj->state++;
            }
        } else {
            obj->scale -= 24;
            if (--obj->timer2 == -1) {
                obj->state = 3;
            }
        }
        if (Obj_DispatchIfVisible(obj)) {
            Anim_TickFixedDuration(obj);
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x04_actorAnimsF[];

/* Set the animation and refresh the timer for nonzero subtypes. */
void x04_SetAnimRefreshTimerNonzero(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        s32 model;
        s32 subtype;

        obj->state = state + 1;
        obj->tpage = 9;
        obj->renderFlags = 0;
        model = sp_TexSlots[3];
        subtype = obj->subtype;
        obj->model = model;
        if (subtype == 0) {
            obj->anim = x04_actorAnimsF[0];
        } else {
            obj->anim = x04_actorAnimsF[subtype];
        }
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->subtype != 0) {
            s32 substate = obj->substate;

            if (substate != state && substate < 2 && substate == 0) {
                obj->timer = 26;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Test the camera range, choose a rotation phase and update the angle. */
s32 x04_TestCamRangeChooseRot(Obj *obj) {
    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        if ((u16)(obj->xRef->h.i - sp_CameraX + 32) < 65 &&
#else
        if ((u16)(obj->xRef->h.i - sp_CameraX + 48) < 73 &&
#endif
            (u16)(obj->y.h.i - sp_CameraY + 32) < 65) {
            if (g_PlayerAreaFlag == 1) {
                return 1;
            }
            if (g_PlayerAreaFlag == 2) {
                obj->velY2 = 0;
                obj->substate2++;
                return 2;
            }
            if (!g_GameplayActive && g_PlayerControlMode < 3) {
                obj->substate2 = 3;
                obj->velY2 = 0xA00;
                obj->rotY += 0xA00;
                return 2;
            }
        }
        break;
    case 1:
        obj->rotY = (obj->rotY - 32) & 0xFFF;
        obj->velY2 = (obj->velY2 - 32) & 0xFFF;
        if (obj->velY2 <= 0xA00) {
            obj->substate2++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->rotY = (obj->rotY + 32) & 0xFFF;
        obj->velY2 = (obj->velY2 + 32) & 0xFFF;
        if (obj->velY2 == 0) {
            obj->substate2++;
        }
        break;
    case 4:
        if (g_GameplayActive) {
            obj->substate2 = 0;
        }
        break;
    }
    return 0;
}

/* Follow the parent state and rotate forward or back in 32-unit steps. */
void x04_FollowParentStateRotForward(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2 = obj->parent->substate2;
        if (obj->substate2 == 3) {
            obj->velY2 = 0x600;
            obj->rotY += 0x600;
        }
        break;
    case 1:
        obj->rotY = (obj->rotY + 32) & 0xFFF;
        obj->velY2 = (obj->velY2 + 32) & 0xFFF;
        if (obj->velY2 >= 0x600) {
            obj->substate2++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->rotY = (obj->rotY - 32) & 0xFFF;
        obj->velY2 = (obj->velY2 - 32) & 0xFFF;
        if (obj->velY2 == 0) {
            obj->substate2++;
        }
        break;
    case 4:
        obj->substate2 = obj->parent->substate2;
        break;
    }
}

/* Use the subtype-specific trigger range and slide 32 units in either direction. */
s32 x04_UseSubtypeSpecificTriggerRange(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->subtype == 12) {
#ifdef VERSION_JP
            if ((u16)(obj->xRef->h.i - sp_CameraX + 64) >= 129 ||
#else
            if ((u16)(obj->xRef->h.i - sp_CameraX + 64) >= 97 ||
#endif
                (u16)(obj->y.h.i - sp_CameraY + 48) >= 97) {
                return 0;
            }
#ifdef VERSION_JP
        } else if ((u16)(obj->xRef->h.i - sp_CameraX + 32) >= 65 ||
#else
        } else if ((u16)(obj->xRef->h.i - sp_CameraX + 48) >= 73 ||
#endif
                   (u16)(obj->y.h.i - sp_CameraY + 32) >= 65) {
            return 0;
        }
        if (g_PlayerAreaFlag == 1) {
            return 1;
        }
        if (g_PlayerAreaFlag == 2) {
            obj->originX = 0;
            obj->substate2++;
            return 2;
        }
        if (!g_GameplayActive && g_PlayerControlMode < 3) {
            obj->substate2 = 3;
            obj->originX = 0;
            obj->xRef->h.i -= 32;
            return 2;
        }
        break;
    case 1:
        obj->xRef->w -= 0x18000;
        obj->originX -= 0x18000;
        if ((obj->originX >> 16) <= -32) {
            obj->substate2++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->xRef->w += 0x18000;
        obj->originX += 0x18000;
        if ((obj->originX >> 16) >= 32) {
            obj->substate2++;
        }
        break;
    case 4:
        if (g_GameplayActive) {
            obj->substate2 = 0;
        }
        break;
    }
    return 0;
}

extern u8 g_CutsceneStage;

/* Move along the second axis, wait and return when the subtype trigger is active. */
void x04_MoveSecondAxisWaitReturn(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->subtype == 23) {
            if (g_CutsceneStage == 6 || g_CutsceneStage == 13) {
                obj->originZ = 0;
                obj->substate++;
            }
        } else if (g_CutsceneStage == 9 || g_CutsceneStage == 10) {
            obj->originZ = 0;
            obj->substate++;
        }
        break;
    case 1:
        switch (obj->variant) {
        case 0:
            obj->xRef2->h.i--;
            if (++obj->originZ >= 30) {
                obj->timer = 30;
                obj->substate++;
            }
            break;
        case 1:
            obj->xRef2->h.i--;
            if (++obj->originZ >= 20) {
                obj->timer = 40;
                obj->substate++;
            }
            break;
        case 2:
            obj->xRef2->h.i--;
            if (++obj->originZ >= 10) {
                obj->timer = 50;
                obj->substate++;
            }
            break;
        case 6:
            obj->xRef2->h.i++;
            if (++obj->originZ >= 10) {
                obj->timer = 50;
                obj->substate++;
            }
            break;
        case 5:
            obj->xRef2->h.i++;
            if (++obj->originZ >= 20) {
                obj->timer = 40;
                obj->substate++;
            }
            break;
        case 4:
            obj->xRef2->h.i++;
            if (++obj->originZ >= 30) {
                obj->timer = 30;
                obj->substate++;
            }
            break;
        case 3:
        case 7:
            break;
        }
        break;
    case 2:
        if (--obj->timer == -1) {
#ifdef VERSION_JP
            obj->originZ = 0;
#endif
            obj->substate++;
        }
        break;
    case 3:
        switch (obj->variant) {
        case 2:
            obj->xRef2->h.i++;
#ifdef VERSION_JP
            if (++obj->originZ >= 10) {
#else
            if (--obj->originZ <= 0) {
#endif
                obj->substate++;
            }
            break;
        case 1:
            obj->xRef2->h.i++;
#ifdef VERSION_JP
            if (++obj->originZ >= 20) {
#else
            if (--obj->originZ <= 0) {
#endif
                obj->substate++;
            }
            break;
        case 0:
            obj->xRef2->h.i++;
#ifdef VERSION_JP
            if (++obj->originZ >= 30) {
#else
            if (--obj->originZ <= 0) {
#endif
                obj->substate++;
            }
            break;
#ifdef VERSION_JP
        case 4:
            obj->xRef2->h.i--;
            if (++obj->originZ >= 30) {
                obj->substate++;
            }
            break;
        case 5:
            obj->xRef2->h.i--;
            if (++obj->originZ >= 20) {
                obj->substate++;
            }
            break;
        case 6:
            obj->xRef2->h.i--;
            if (++obj->originZ >= 10) {
                obj->substate++;
            }
            break;
#else
        case 4:
        case 5:
        case 6:
            obj->xRef2->h.i--;
            if (--obj->originZ <= 0) {
                obj->substate++;
            }
            break;
#endif
        case 3:
        case 7:
            break;
        }
        break;
    case 4:
#ifdef VERSION_JP
        obj->timer = 120;
        obj->substate++;
#else
        if (obj->subtype == 23) {
            if (g_CutsceneStage != 6 && g_CutsceneStage != 13) {
                obj->substate = 0;
            }
        } else if (g_CutsceneStage != 9 && g_CutsceneStage != 10) {
            obj->substate = 0;
        }
#endif
        break;
    case 5:
        if (--obj->timer == -1) {
            obj->substate = 0;
        }
        break;
    }
}

extern u8 g_EvCryBaby;

/* Update paired objects, play contact sounds and hold control during timed events. */
void x04_UpdatePairedObjsPlayContact(Obj *obj) {
    u8 state = obj->state;
    s32 contact;
    s16 *z;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->rotX = 0;
        obj->rot = 0;
        switch (obj->dirFlags) {
        case 0:
            obj->rotY = 0;
            break;
        case 1:
            obj->rotY = 1024;
            break;
        case 2:
            obj->rotY = 2048;
            break;
        }
#ifdef VERSION_JP
        if ((u32)(obj->subtype - 22) < 2) {
            obj->depth = -2;
        } else {
            obj->depth = 4;
        }
        break;
    case 1:
        if (obj->subtype < 22) {
            x04_SubmitVisible(obj);
        } else {
            obj->inView = 1;
            ObjList4_Push(obj);
        }
        switch (obj->subtype) {
        case 4:
            if (!(sp_FadeTarget & 1)) {
                contact = x04_TestCamRangeChooseRot(obj);
                if (contact == 1 && sp_CameraZ == 900) {
                    if (g_InvSmallKey) {
                        Audio_InvalidateAndRestart(51, 0);
                    } else {
                        Audio_StartUncachedEntry(51, 0, 0);
                        obj->substate2 = 0;
                    }
                } else if (contact == 2) {
                    Sound_PlayGetChannel(126);
                }
            }
            break;
        case 2:
        case 6:
        case 14:
        case 16:
        case 18:
        case 20:
            if (x04_TestCamRangeChooseRot(obj) == 2) {
                Sound_PlayGetChannel(126);
            }
            break;
        case 3:
        case 5:
        case 7:
        case 15:
        case 17:
        case 19:
        case 21:
            x04_FollowParentStateRotForward(obj);
            break;
        case 0:
            if (!(sp_FadeTarget & 1) && *(z = &sp_CameraZ) < 900) {
                contact = x04_UseSubtypeSpecificTriggerRange(obj);
                if (contact == 1 && *z == 810) {
                    if (g_PlayerScriptFlagB == 1) {
                        Audio_InvalidateAndRestart(41, 0);
                    } else {
                        Audio_StartUncachedEntry(41, 0, 0);
                        obj->substate2 = 0;
                    }
                } else if (contact == 2) {
                    Sound_PlayGetChannel(128);
                }
            }
            break;
        case 10:
            if (sp_FadeTarget & 1) {
                contact = x04_UseSubtypeSpecificTriggerRange(obj);
                if (contact == 1 && sp_CameraZ == 1350) {
                    if (g_PlayerScriptFlagB == 2) {
                        Audio_InvalidateAndRestart(42, 0);
                    } else {
                        Audio_StartUncachedEntry(42, 0, 0);
                        obj->substate2 = 0;
                    }
                } else if (contact == 2) {
                    Sound_PlayGetChannel(129);
                }
            }
            break;
        case 8:
            if (!(sp_FadeTarget & 1)) {
                contact = x04_UseSubtypeSpecificTriggerRange(obj);
                if (contact == 1 && sp_CameraZ == 450) {
                    if (g_InvBigKey) {
                        Audio_InvalidateAndRestart(55, 0);
                    } else {
                        Audio_StartUncachedEntry(55, 0, 0);
                        obj->substate2 = 0;
                    }
                } else if (contact == 2) {
                    Sound_PlayGetChannel(127);
                }
            }
            break;
        case 12:
            if (!(sp_FadeTarget & 1) && x04_UseSubtypeSpecificTriggerRange(obj) == 2) {
                Sound_PlayGetChannel(127);
            }
            break;
        case 1:
        case 9:
        case 11:
        case 13:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                obj->originX = 0;
                if (obj->substate2 == 3) {
                    obj->originX = 0;
                    obj->xRef->h.i += 32;
                }
                break;
            case 1:
                obj->xRef->w += 0x18000;
                obj->originX += 0x18000;
                if ((obj->originX >> 16) >= 32) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            case 3:
                obj->xRef->w -= 0x18000;
                obj->originX -= 0x18000;
                if ((obj->originX >> 16) <= -32) {
                    obj->substate2++;
                }
                break;
            case 4:
                obj->substate2 = obj->parent->substate2;
                break;
            }
            break;
        case 22:
        case 23:
            x04_MoveSecondAxisWaitReturn(obj);
            break;
        }
        break;
#else
        if ((u32)(obj->subtype - 22) < 2) {
            obj->depth = -2;
        } else {
            obj->depth = 4;
        }
        obj->brightness = 0;
        break;
    case 1:
        obj->inView = 1;
        ObjList4_Push(obj);
        switch (obj->subtype) {
        case 4:
            if (!(sp_FadeTarget & 1)) {
                contact = x04_TestCamRangeChooseRot(obj);
                if (g_InvSmallKey) {
                    if (contact != 2) {
                        break;
                    }
                    if (sp_CameraZ == 900) {
                        if (g_EvSmallKeyHole == 255) {
                            obj->brightness = 1;
                        } else {
                            obj->substate3 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 51;
                        }
                    }
                } else if (contact == 1 && sp_CameraZ == 900) {
                    obj->substate2 = 0;
                    if (!g_EvSmallKeyHole) {
                        obj->substate3 = 1;
                        *(s16 *)((u8 *)obj + 0xAC) = 51;
                    }
                }
                if (contact == 2 && obj->brightness == 1) {
                    Sound_PlayGetChannel(126);
                }
            }
            break;
        case 2:
        case 6:
        case 14:
        case 16:
        case 18:
            if (x04_TestCamRangeChooseRot(obj) == 2) {
                Sound_PlayGetChannel(126);
            }
            break;
        case 20:
            if (g_Area == 2 && x04_TestCamRangeChooseRot(obj) == 2) {
                Sound_PlayGetChannel(126);
            }
            break;
        case 3:
        case 5:
        case 7:
        case 15:
        case 17:
        case 19:
        case 21:
            x04_FollowParentStateRotForward(obj);
            break;
        case 0:
            if (!(sp_FadeTarget & 1) && *(z = &sp_CameraZ) < 900) {
                contact = x04_UseSubtypeSpecificTriggerRange(obj);
                if (contact == 1 && *z == 810) {
                    if (g_PlayerScriptFlagB == 1) {
                        if (g_EvSmile != 255) {
                            obj->substate3 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 41;
                        }
                    } else {
                        obj->substate2 = 0;
                        if (!g_EvSmile) {
                            obj->substate3 = 1;
                            *(s16 *)((u8 *)obj + 0xAC) = 41;
                        }
                    }
                } else if (contact == 2) {
                    Sound_PlayGetChannel(128);
                }
            }
            break;
        case 10:
            if (sp_FadeTarget & 1) {
                contact = x04_UseSubtypeSpecificTriggerRange(obj);
                if (contact == 1 && sp_CameraZ == 1350) {
                    if (g_PlayerScriptFlagB == 2) {
                        if (g_EvCryBaby != 255) {
                            obj->substate3 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 42;
                        }
                    } else {
                        obj->substate2 = 0;
                        if (!g_EvCryBaby) {
                            obj->substate3 = 1;
                            *(s16 *)((u8 *)obj + 0xAC) = 42;
                        }
                    }
                } else if (contact == 2) {
                    Sound_PlayGetChannel(129);
                }
            }
            break;
        case 8:
            if (!(sp_FadeTarget & 1)) {
                contact = x04_UseSubtypeSpecificTriggerRange(obj);
                if (g_InvBigKey) {
                    if (contact != 2) {
                        break;
                    }
                    if (sp_CameraZ == 450) {
                        if (g_EvLargeKeyHole == 255) {
                            obj->brightness = 1;
                        } else {
                            obj->substate3 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 55;
                        }
                    }
                } else if (contact == 1 && sp_CameraZ == 450) {
                    obj->substate2 = 0;
                    if (!g_EvLargeKeyHole) {
                        obj->substate3 = 1;
                        *(s16 *)((u8 *)obj + 0xAC) = 55;
                    }
                }
                if (contact == 2 && obj->brightness == 1) {
                    Sound_PlayGetChannel(127);
                }
            }
            break;
        case 12:
            if (!(sp_FadeTarget & 1) && x04_UseSubtypeSpecificTriggerRange(obj) == 2) {
                Sound_PlayGetChannel(127);
            }
            break;
        case 1:
        case 9:
        case 11:
        case 13:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                obj->originX = 0;
                if (obj->substate2 == 3) {
                    obj->originX = 0;
                    obj->xRef->h.i += 32;
                }
                break;
            case 1:
                obj->xRef->w += 0x18000;
                obj->originX += 0x18000;
                if ((obj->originX >> 16) >= 32) {
                    obj->substate2++;
                }
                break;
            case 2:
                break;
            case 3:
                obj->xRef->w -= 0x18000;
                obj->originX -= 0x18000;
                if ((obj->originX >> 16) <= -32) {
                    obj->substate2++;
                }
                break;
            case 4:
                obj->substate2 = obj->parent->substate2;
                break;
            }
            break;
        case 22:
        case 23:
            x04_MoveSecondAxisWaitReturn(obj);
            break;
        }
        switch (obj->substate3) {
        case 0:
            break;
        case 1:
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
            obj->timer = 300;
            obj->substate3++;
            Audio_StartUncachedEntry(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
            break;
        case 3:
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            obj->substate3 = 0;
            break;
        case 4:
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
            obj->timer = 300;
            obj->substate3++;
            Audio_InvalidateAndRestart(*(s16 *)((u8 *)obj + 0xAC), 0);
            break;
        case 2:
        case 5:
            if (--obj->timer == -1) {
                obj->substate3++;
            }
            break;
        case 6:
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            obj->substate3 = 0;
            obj->brightness = 1;
            break;
        }
        break;
#endif
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern u8 g_X04EventPhaseC;

/* Spawn a type 0x3C child and advance g_CamBoundMaxX by 320, or shrink the active child. */
void x04_SpawnShrinkSpriteChild(Obj *obj) {
    u8 state = obj->state;
    /* Separate pointers keep the two updates in their original branches. */
    s16 *limit, *nextLimit;
    Obj *child;

    switch (state) {
    case 0:
        if (g_X04EventPhaseC) {
            if (obj->subtype == 1) {
                obj->state = 3;
            } else {
                limit = &g_CamBoundMaxX;
                *limit += 320;
                obj->state = 3;
            }
            break;
        }
        obj->state++;
        if (obj->subtype == 1) {
            obj->active = 2;
        } else {
            obj->boxHalfW = 2;
            obj->boxW = 32;
            obj->boxHalfH = 130;
            obj->boxH = 160;
            *(s32 *)((u8 *)obj + 0xA0) = 0;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->subtype == 1) {
            switch (obj->substate) {
            case 0:
                if (g_X04EventPhaseC == 1) {
                    obj->substate++;
                }
                break;
            case 1:
                if (obj->variant == 1) {
                    obj->state = 3;
                } else {
                    obj->substate++;
                    obj->drawMode = 19;
                    obj->animIndex = 4096;
                    obj->animStartFrame = 4096;
                    obj->limitX = 4096;
                    obj->timer = 120;
                }
                break;
            case 2:
                obj->animIndex -= 16;
                obj->animStartFrame -= 16;
                obj->limitX -= 16;
                if (--obj->timer == -1) {
                    obj->state = 3;
                }
                break;
            }
        }
        break;
    case 2:
        if (!obj->subtype) {
            child = Actor_AllocEffect();
            if (child != NULL) {
                child->active = 1;
                child->type = OBJ_EFFECT_X04_SHRINK_SPRITE;
                child->subtype = 1;
                child->xRef->w = (obj->xRef->h.i - 8) * 65536;
                child->y.w = (obj->y.h.i + 16) * 65536;
                child->xRef2->w = obj->xRef2->h.i * 65536;
                child->timer2 = 140;
            }
            nextLimit = &g_CamBoundMaxX;
            *nextLimit += 320;
            g_X04EventPhaseC = 1;
            obj->state = 3;
        }
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

extern Pair16 x04_spawnCoords[];

/* Move between two endpoints on contact and restart after the camera passes. */
void x04_MoveTwoEndptsOnContact(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        /* Keep the camera comparison after all initialization stores. */
        do {
            obj->active = 1;
            obj->boxHalfW = 39;
            obj->boxW = 78;
            obj->boxHalfH = 8;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->boxH = 16;
            obj->hitFlag = 0;
            obj->scriptControl = 0;
        } while (0);
        if (sp_CameraX > obj->x.h.i) {
            obj->dirFlags = 1;
            obj->x.w = x04_spawnCoords[1].dx * 65536;
            obj->y.w = x04_spawnCoords[obj->dirFlags].dy * 65536;
        } else {
            obj->dirFlags = 0;
        }
        obj->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->hitFlag) {
                obj->timer = 8;
                obj->scriptControl = 0;
                obj->substate++;
                obj->eventFlag = Sound_PlayGetChannel(0x83);
            }
            break;
        case 1:
            if (--obj->timer == -1) {
                if (!obj->dirFlags) {
                    obj->velY = 128;
                    obj->velX = 128;
                    obj->substate = 2;
                } else {
                    obj->velY = -128;
                    obj->velX = -128;
                    obj->substate = 3;
                }
                obj->substate2 = 0;
                Obj_ApplyVelocity(obj);
            }
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                if (obj->x.h.i >= x04_spawnCoords[1].dx) {
                    obj->velY = 0;
                    obj->velX = 0;
                    obj->dirFlags = 1;
                    obj->x.w = x04_spawnCoords[1].dx * 65536;
                    /* Byte offsets keep the endpoint base first in both Y lookups. */
                    obj->y.w = *(s16 *)((u32)x04_spawnCoords + obj->dirFlags * 4 + 2) * 65536;
                    obj->substate2++;
                    obj->scriptControl = 1;
                    Sound_SendCommand1000(obj->eventFlag);
                    Sound_PlayGetChannel(0x84);
                }
                Obj_ApplyVelocity(obj);
                break;
            case 1:
                if (obj->x.h.i + obj->boxHalfW + 16 < sp_CameraX) {
                    obj->substate = 0;
                }
                break;
            }
            break;
        case 3:
            switch (obj->substate2) {
            case 0:
                if (obj->x.h.i <= x04_spawnCoords[0].dx) {
                    obj->dirFlags = 0;
                    obj->velY = 0;
                    obj->velX = 0;
                    obj->x.h.i = x04_spawnCoords[0].dx;
                    obj->y.h.i = *(s16 *)((u32)x04_spawnCoords + obj->dirFlags * 4 + 2);
                    obj->substate2++;
                    obj->scriptControl = 1;
                    Sound_SendCommand1000(obj->eventFlag);
                    Sound_PlayGetChannel(0x84);
                }
                Obj_ApplyVelocity(obj);
                break;
            case 1:
                if (sp_CameraX < obj->x.h.i - (obj->boxHalfW + 16)) {
                    obj->substate = 0;
                }
                break;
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

/* Set subtype bounds and restore one health point every 60 ticks of contact. */
void x04_SetSubtypeBoundsRestoreOne(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        if (!obj->subtype) {
            obj->boxHalfW = 48;
            obj->boxW = 92;
            obj->boxHalfH = 32;
            obj->boxH = 52;
        } else {
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 32;
            obj->boxH = 64;
            *(s32 *)((u8 *)obj + 0xA0) = 0;
        }
        obj->hitFlag = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!obj->subtype) {
            switch (obj->substate) {
            case 0:
                if (obj->hitFlag) {
                    obj->substate++;
                    obj->hitFlag = 0;
                    obj->timer = 0;
                }
                break;
            case 1:
                if (!obj->hitFlag) {
                    obj->substate = 0;
                }
                if (++obj->timer >= 60) {
                    s16 *health = &g_PlayerHealth;
                    /* Reset the timer before reading health. */
                    *(s16 *)((u8 *)obj + 0x20) = 0;
                    if (*health < g_MaxHealth) {
                        Sound_PlayGetChannel(9);
                        (*health)++;
                        g_PlayerPrevHealth = *health;
                        g_HudHealth = *health;
                    }
                }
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

/* Set the initial rotation and gate drawing by subtype, area and camera position. */
void x04_SetInitRotGateDrawing(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        switch (obj->subtype) {
        case 0:
            break;
        case 1:
            obj->rotX = 0;
            obj->rotY = 0xC00;
            obj->rot = 0;
            break;
        case 2:
            obj->rotX = 0;
            obj->rotY = 0x800;
            obj->rot = 0;
            break;
        }
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
#ifndef VERSION_JP
            if (!g_TransitionActive && g_Area == 1) {
                break;
            }
#endif
            if (sp_CameraZ == 810 && sp_CameraX < 146) {
                g_PlayerXRef[1] = 146;
            }
            goto draw;
        case 1:
            if (g_Area == 2 && sp_ViewLeft < 1110) {
                break;
            }
            /* fall through */
        case 2:
        draw:
            obj->inView = 1;
            ObjList4_Push(obj);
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

extern void *x04_propAnimB;

/* Initialize the object, run its update, advance its state, or release it. */
void x04_InitObjRunUpdateAdvance(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        volatile Obj *init = obj;
        s16 inset = 8;
        void *animation;
        s32 model;

        init->state = state + 1;
        init->renderFlags = 0;
        animation = x04_propAnimB;
        init->tpage = inset;
        init->dirFlags = 1;
        init->anim = animation;
        model = sp_TexSlots[3];
        init->boxHalfW = 4;
        init->boxHalfH = 0xA0;
        init->boxW = inset;
        init->boxH = 0xC4;
        obj->model = model;
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        Obj_DispatchIfVisibleMargin(obj, 0x60);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Test the player's overlap with the object when contact is enabled. */
s32 x04_TestPlayersOverlapObjContact(Obj *obj) {
    if (!g_GameplayActive) {
        goto miss;
    }
    if (g_InputLocked | g_ItemUseActive) {
        return 0;
    }
    if (g_Player.active == 2) {
        return 0;
    }
    if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) > 90) {
        return 0;
    }
    if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + (obj->boxHalfW + g_PlayerBoxHalfW)) >
        obj->boxW + g_PlayerBoxW) {
    miss:
        return 0;
    }
    return (u16)(g_PlayerY - obj->y.h.i + (g_PlayerBoxHalfH + obj->boxHalfH)) <= g_PlayerBoxH + obj->boxH;
}

extern u8 g_HudHidden, g_EvilPigGateX04;

/* Run the timed transition and activate two linked objects at full scale. */
void x04_RunTimedTransActivateTwo(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        g_FadeMode = 3;
        g_CamTargetOffset = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->xRef)->w;
        y = *(volatile s32 *)&obj->y.w;
        sp_CamTargetY = y;
        sp_CamTargetX = x;
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->animIndex += 128;
        if (obj->animIndex > 4096) {
            child = obj->child;
            obj->animIndex = 4096;
            obj->timer = 30;
            obj->active = 1;
            obj->substate2++;
            child->scriptControl = 1;
            child = child->child;
            child->scriptControl = 1;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
            obj->substate2 = 0;
            g_FadeMode = 6;
            g_EvilPigGateX04 = 1;
        }
        break;
    }
}

/* On player contact, start the transition and expand until the task can change. */
void x04_OnPlayerContactStartTrans(Obj *obj) {
    s32 x, y;
    /* Write the task state before the color bytes. */
    volatile STask *task;

    switch (obj->substate2) {
    case 0:
        if (obj->inView && x04_TestPlayersOverlapObjContact(obj)) {
            obj->substate2++;
            g_Player.active = 2;
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_EventLocked = 1;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
            /* Read positions after the flags, as in x04_RunTimedTransActivateTwo. */
            x = (*(Fix32 *volatile *)&obj->xRef)->w;
            y = *(volatile s32 *)&obj->y.w;
            sp_CamTargetY = y;
            sp_CamTargetX = x;
            obj->timer = 10;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            g_Player.active = 5;
            g_PlayerState = 5;
            g_HudHidden = 0;
            g_PlayerInView = 0;
            g_PlayerSubstate = 64;
            obj->timer = 20;
            obj->substate2++;
            g_NextStage = 14;
            g_NextArea = 3;
            g_NextEntry = 0;
        }
        break;
    case 2:
        if (!obj->timer) {
            g_GameState.areaTransitionState = 3;
            g_GameState.cameraTransitionFlag = 1;
#ifndef VERSION_JP
            sp_ScreenFlashFlag = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer--;
        }
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
            obj->substate2++;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        if (g_GameState.areaTransitionState == 1) {
            task = sp_CurThread;
            task->exitRequest = 7;
            task->step = 0;
            g_BgColorR0 = 255;
            g_BgColorG0 = 255;
            g_BgColorB0 = 255;
            g_BgColorR1 = 255;
            g_BgColorG1 = 255;
            g_BgColorB1 = 255;
        }
        break;
    }
}

typedef struct {
    s16 x, y, width, height;
} X04ImageRect;

extern u8 g_InvGreenEvilPigBag, x04_clutImage[];
extern s16 x04_variantRotY[];

/* Run the transition on the parent and rotate its two children in opposite directions. */
void x04_RunTransOnParentRot(Obj *obj) {
    X04ImageRect rect;
    Obj *parent;
    s32 dx, dy;
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (!g_InvGreenEvilPigBag || (g_EvilPigsDefeated & 4)) {
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->drawMode = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect.x = 128;
            rect.y = 510;
            rect.width = 16;
            rect.height = 2;
            LoadImage(&rect, x04_clutImage);
            obj->boxHalfW = 24;
            obj->boxW = 48;
            obj->boxHalfH = 24;
            obj->boxH = 50;
        } else {
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 14;
            obj->boxH = 54;
        }
        /* Finish setting the initial rotation before reading progress. */
        do {
            obj->rotX = 0;
            obj->rotY = x04_variantRotY[obj->variant];
            obj->rot = 0;
        } while (0);
        if (!g_EvilPigGateX04) {
            obj->substate = 0;
            obj->limitX = obj->animStartFrame = obj->animIndex = 2048;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            obj->limitX = obj->animStartFrame = obj->animIndex = 4096;
        }
        break;
    case 1:
        if (obj->variant) {
            parent = obj->parent;
            if (!parent->inView) {
                break;
            }
            obj->animIndex = parent->animIndex;
            obj->animStartFrame = parent->animStartFrame;
            obj->limitX = parent->limitX;
            dx = (obj->originX >> 16) * obj->animIndex * 16;
            dy = (obj->originY >> 16) * obj->animIndex * 16;
            obj->xRef->w = parent->xRef->w + dx;
            obj->y.w = parent->y.w + dy;
            obj->inView = 1;
            ObjList4_Push(obj);
            switch (obj->substate) {
            case 0:
                if (obj->scriptControl) {
                    obj->substate++;
                }
                break;
            case 1:
                if (obj->variant == 2) {
                    obj->rotY -= 32;
                    if (obj->rotY < -1592) {
                        obj->rotY = -1592;
                        obj->substate++;
                    }
                } else {
                    obj->rotY += 32;
                    if (obj->rotY > 1592) {
                        obj->rotY = 1592;
                        obj->substate++;
                    }
                }
                break;
            case 2:
                obj->active = 1;
                break;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            switch (obj->substate) {
            case 0: {
                s32 near;

                if (!g_GameplayActive) {
                    near = 0;
                } else if ((u16)(obj->xRef->h.i - sp_ViewLeft) > 300) {
                    near = 0;
                } else {
                    near = (u16)(sp_ViewBottom - (obj->y.h.i + 16)) <= 200;
                }
                if (near) {
                    obj->substate++;
                }
                break;
            }
            case 1:
                x04_RunTimedTransActivateTwo(obj);
                break;
            case 2:
                x04_OnPlayerContactStartTrans(obj);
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

/* Clamp the player near the object until contact, then slide right and delay release. */
void x04_ClampPlayerNearObjContact(Obj *obj) {
    Obj *player = &g_Player;
    u8 state = obj->state;

    switch (state) {
    case 0:
        /* Group the stores before reading the game state. */
        do {
            obj->state++;
            obj->boxHalfW = 24;
            obj->boxW = 48;
            obj->boxHalfH = 8;
            obj->rotX = 0;
            obj->rotY = 0;
            obj->rot = 0;
            obj->boxH = 16;
            obj->hitFlag = 0;
            obj->velX = 0;
        } while (0);
        if (g_AreaEntry != 11) {
            obj->state = 3;
        }
#ifndef VERSION_JP
        else {
            g_InputLocked = 1;
        }
#endif
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->hitFlag && g_GameplayActive == 1) {
                obj->substate++;
                obj->velX = 512;
#ifdef VERSION_JP
                g_InputLocked = 1;
#endif
            }
            if (player->xRef->h.i < obj->xRef->h.i - 8) {
                player->xRef->h.i = obj->xRef->h.i - 8;
            }
            if (player->y.h.i > obj->y.h.i - 4) {
                player->y.h.i = obj->y.h.i - 4;
            }
            break;
        case 1:
            obj->velX -= 8;
            if (obj->velX < 128) {
                obj->velX = 128;
            }
            obj->xRef->w += obj->velX * 256;
            if (obj->xRef->h.i > 176) {
#ifdef VERSION_JP
                obj->substate++;
                g_PlayerState = 1;
                g_InputLocked = 0;
                g_PlayerSubstate = 18;
                g_PlayerSubstate2 = 0;
#else
                obj->timer = 90;
                obj->substate++;
                g_PlayerState = 1;
                g_PlayerSubstate = 18;
                g_PlayerSubstate2 = 0;
#endif
            }
            break;
        case 2:
#ifndef VERSION_JP
            if (--obj->timer == -1) {
                obj->substate++;
                g_InputLocked = 0;
            }
#endif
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

extern void *x04_variantAnims[];
void x04_ImageSequence(Obj *obj);

/* Cycle the sprite's image and draw it at a wrapped, camera-relative position. */
void x04_CycleSpritesImageDrawWrapped(Obj *obj) {
    u8 state = obj->state;
    s16 x, y;

    switch (state) {
    case 0:
        obj->tpage = 10;
        obj->renderFlags = 0;
#ifdef VERSION_EU
        obj->y.h.i += 64;
#endif
        obj->anim = x04_variantAnims[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->brightness = 0;
        obj->dirFlags = 0;
        obj->timer = 232;
        obj->timer2 = 60;
        obj->state++;
        break;
    case 1:
        if (!(g_EvilPigsDefeated & 8) && obj->subtype) {
            x04_ImageSequence(obj);
            switch (obj->substate) {
            case 0:
                if (!g_GameState.areaTransitionState) {
                    g_GameState.cameraTransitionFlag = 1;
                    obj->animTimer = 380;
                    obj->dirFlags = 128;
                    obj->substate++;
                }
                break;
            case 1:
                Gfx_DrawScreenFade((s16)obj->dirFlags);
                obj->dirFlags = (obj->dirFlags - 16) & 255;
                if (!obj->dirFlags) {
                    Sound_PlayGetChannel(0x82);
                    obj->animTimer = 380;
                    obj->substate++;
                }
                if (g_GameState.areaTransitionState == 3) {
                    obj->substate = 3;
                }
                break;
            case 2:
                if (!obj->animTimer--) {
                    obj->dirFlags = 128;
                    obj->substate--;
                }
                if (g_GameState.areaTransitionState == 3) {
                    obj->substate = 3;
                }
                break;
            }
        }
        x = (u16)(obj->originX - sp_ViewLeft + (g_CamScrollMode >> 8) * 16) >> 2 & 511;
        if (x >= 384 && x <= 448) {
            break;
        }
        if (x > 448) {
            x = -((~x + 1) & 255);
        }
#ifdef VERSION_EU
        y = (s16)(obj->originY - sp_ViewBottom - (g_CamPitchOffset >> 8) * 8) >> 2;
#else
        y = (s16)(obj->originY - sp_ViewBottom - (g_CamPitchOffset >> 8) * 16) >> 2;
#endif
        obj->x.h.i = x;
        /* Keep both camera reads ahead of the Z store. */
        *(s16 *)((u8 *)obj + 0x1A) = 0;
        obj->y.h.i = y;
        obj->inView = 1;
        ObjList6_Push(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

extern u8 x04_imageSeqTimers[], x04_imageSeqFrames[], x04_imageSeqPixels[];

/* Advance the timed image sequence and upload its next frame. */
void x04_ImageSequence(Obj *obj) {
    X04ImageRect rect;
    u8 frame;

    if (--obj->timer2 != -1) {
        return;
    }
    if (++obj->brightness >= 7) {
        obj->brightness = 0;
    }
    frame = obj->brightness;
    obj->timer2 = x04_imageSeqTimers[frame];
    rect.x = 208;
    rect.y = 480;
    rect.width = 16;
    rect.height = 5;
    LoadImage(&rect, x04_imageSeqPixels + x04_imageSeqFrames[frame] * 160);
}

extern Obj *g_LinkedObj;
extern u8 g_EvRoadToBaccusLake;
void x04_SpawnAtPlayer(Obj *parent);

/* Set the starting state and spawn an effect when progress permits. */
void x04_SetStartingStateSpawnEffect(Obj *obj) {
    s32 area = g_GameState.area;
    u8 *progress;
    s32 ready;
    u8 current;

    g_LinkedObj = NULL;
    if (area == 2 && g_AreaEntry == area) {
        obj->state = 5;
        obj->substate = 9;
    }
    progress = &g_EvRoadToBaccusLake;
    current = *progress;
    ready = 1;
    if (current == ready) {
        x04_SpawnAtPlayer(obj);
    }
    if (*progress == 0xFF && g_EvDrinkForGrownups == ready && g_DrinkGrownupsCondA != 0 && g_DrinkGrownupsCondB != 0) {
        x04_SpawnAtPlayer(obj);
    }
}

/* Hold the event flag during animation 0x41. */
void x04_HoldEventFlagAnim41(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        obj->moveSpeed = 0;
        obj->slopeState = 1;
        common_SetHudAnimIfChanged(obj, 0x41);
        Sound_Play(0x25, 40);
        obj->statusFlags = 2;
        obj->timer = 120;
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 2:
        common_WrapTurnByteAngle(obj);
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            g_GameState.inputLocked = 0;
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            obj->moveSpeed = 0;
            obj->actionId = 0;
            obj->statusFlags = 0;
            obj->state = 1;
            obj->substate = 0x20;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Run animation 0x42 without changing the event flag. */
void x04_RunAnim42ChangingEvent(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->moveSpeed = 0;
        obj->slopeState = 1;
        common_SetHudAnimIfChanged(obj, 0x42);
        Sound_PlayGetChannel(0x20);
        obj->statusFlags = 1;
        obj->timer = 120;
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->timer = 60;
            obj->substate2++;
        }
        break;
    case 2:
        common_WrapTurnByteAngle(obj);
        Anim_Tick(obj);
        if (--obj->timer <= 0) {
            obj->moveSpeed = 0;
            obj->actionId = 0;
            obj->statusFlags = 0;
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            obj->state = 1;
            obj->substate = 0x20;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Shake the object as it falls, retry if the high nibble is 4, then restore its state. */
void x04_ShakeObjFallsRetryHigh(Obj *obj) {
    u8 saved;
    /* Keep the state constant separate from the flag read. */
    register s32 state asm("v1");

    switch (obj->substate2) {
    case 0:
        g_PlayerWork[6] = obj->active;
        g_PlayerWork[9] = 0;
        obj->velX2 = 90;
        obj->velY2 = 90;
        obj->depth = -8;
        obj->animIndex = 6;
        obj->rot = 0;
        obj->velY2 = 0;
        obj->groundState = 0;
        obj->wallFlags = 0;
        obj->contactState = 0;
        obj->pad9F[0] = 0;
        obj->ledgeFall = 0;
        obj->hitFlag = 0;
        obj->animStartFrame = 0;
        obj->dirFlags &= 1;
        state = 2;
        obj->active = state;
        obj->wallContact = state;
        obj->velY = 486;
        common_StartAnimAtFrame(obj, 25, 1);
        obj->substate2++;
        /* fall through */
    case 1:
        if (sp_FadeTarget & 1) {
            obj->xRef2->h.i += 3;
        } else {
            obj->xRef2->h.i -= 3;
        }
        obj->velX2 -= 3;
        obj->y.w += obj->velY * 256;
        obj->velY2 -= 3;
        if (obj->velX2 <= 0) {
            obj->substate2 = 9;
            common_SetHudAnimAndLatch(obj, 25, 2);
            if (Coll_ProbeGroundThreePoints(obj, obj->animIndex, obj->animStartFrame) && (obj->pad9F[1] >> 4) == 4) {
                obj->velX2 = 90;
                obj->velY2 = 90;
                obj->substate2 = 1;
                common_SetHudAnimAndLatch(obj, 25, 1);
            }
        }
        break;
    case 9:
        if (Anim_Tick(obj)) {
            obj->depth = -8;
            saved = g_PlayerWork[6];
            obj->groundState = 0;
            obj->actionFlag = 0;
            obj->actionId = 0;
            obj->active = saved;
            obj->moveSpeed = 0;
            obj->velX2 = 0;
            obj->velY2 = 0;
            *(s16 *)(g_PlayerWork + 32) = 0;
            obj->rot = common_slopeRotTable[obj->slopeAngle];
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u32 *x04_propAnimA;
s16 Coll_ProbeSideB(u8 *, s16, s16);

/* Spin and accelerate a dropped object until ground contact. */
void x04_SpinAccelDroppedObjGround(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (obj->dirFlags & 2) {
            obj->velY2 = 512;
        } else {
            obj->velY2 = -512;
        }
        *(u8 **)((u8 *)obj + 0x28) = g_MoveTableBounceK;
        obj->anim = x04_propAnimA;
        Anim_ReloadCountdown(obj);
        obj->substate++;
        /* fall through */
    case 1:
        if (obj->dirFlags & 1) {
            obj->rot = (u8)(obj->rot - 20);
        } else {
            obj->rot = (u8)(obj->rot + 20);
        }
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 80;
        if (obj->velY2 > 0) {
            obj->substate++;
        }
        break;
    case 2:
        if (obj->dirFlags & 1) {
            obj->rot = (u8)(obj->rot - 20);
        } else {
            obj->rot = (u8)(obj->rot + 20);
        }
        obj->y.w += obj->velY2 * 256;
        obj->velY2 += 32;
        if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            obj->state = 2;
            obj->substate = 0;
        }
        break;
    }
}

void PoolEC_Free(u8 *);

/* Initialize the container, update its fall and mark its subtype after opening. */
void x04_InitContainerUpdateFallMark(Obj *obj) {
    u8 *flags;
    s32 value;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 10;
        obj->boxW = 20;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        value = sp_StageSpriteModels[0];
        obj->drawMode = 2;
        obj->active = 2;
        *(s16 *)((u8 *)obj + 0x1E) = 10;
        obj->renderFlags = 0;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        obj->actionFlag = 1;
        *(s32 *)((u8 *)obj + 0x3C) = value;
        obj->anim = x04_propAnimA;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            x04_SpinAccelDroppedObjGround(obj);
        }
        break;
    case 2:
        if (Obj_DispatchIfVisible(obj)) {
            Sound_PlayGetChannel(0x34);
            common_SpawnSixOffsetEffects((u8 *)obj, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            do { flags = &g_VisitedStageMask; } while (0);
            *flags |= 1 << obj->subtype;
            obj->state = 3;
        }
        break;
    case 3:
        PoolEC_Free((u8 *)obj);
        break;
    }
}

typedef struct {
    s16 duration, x, y, unk6;
} X04OffsetFrame;

extern void *x04_stageAnimA, *x04_propAnimD;
extern u16 x04_childRemapTable[];
extern X04OffsetFrame x04_offsetFrames[];

/* Follow a linked object with a fixed offset or a timed sequence of offsets. */
void x04_FollowLinkedObjFixedOffset(Obj *obj) {
    Obj *child;
    X04OffsetFrame *frame;

    switch (obj->state) {
    case 0:
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->drawMode = 0;
        switch (obj->subtype) {
        case 0:
            obj->tpage = 11;
            obj->renderFlags = 1;
            obj->anim = x04_stageAnimA;
            obj->clut = 0x79CF;
            obj->model = sp_StageSpriteModels[0];
            break;
        case 1:
            obj->renderFlags = 0;
            obj->tpage = 8;
            obj->anim = x04_propAnimD;
            obj->model = sp_StageSpriteModels[0];
#ifdef VERSION_EU
            obj->workB = 0;
#endif
            break;
        }
        Anim_ReloadCountdown(obj);
        obj->state++;
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        child = obj->child;
        switch (obj->subtype) {
        case 0:
            /* Finish all three position updates before checking the flag. */
            do {
                obj->xRef->h.i = child->xRef->h.i + 12;
                obj->y.h.i = child->y.h.i;
                obj->xRef2->h.i = child->xRef2->h.i;
            } while (0);
            if (g_Inv100YearOldKey) {
                obj->state++;
            }
            break;
        case 1:
#ifdef VERSION_EU
        {
            X04OffsetFrame *table = x04_offsetFrames;

            frame = &table[(u16)obj->workB];
            obj->xRef->h.i = child->xRef->h.i + frame->x;
            obj->y.h.i = child->y.h.i + frame->y;
            obj->xRef2->h.i = child->xRef2->h.i;
            switch (obj->substate) {
            case 0:
                frame = &table[(u16)obj->workB];
                obj->timer2 = frame->duration;
                obj->substate++;
                break;
            case 1:
                if (obj->child->substate == 1) {
                    obj->substate++;
                    obj->workB = 2;
                    frame = &table[2];
                    obj->timer2 = frame->duration;
                }
                break;
            case 2:
                if (--obj->timer2 == 0) {
                    if (obj->child->substate == 2) {
                        obj->workB = 11;
                        obj->substate++;
                        frame = &table[11];
                        obj->timer2 = frame->duration;
                    } else {
                        obj->workB++;
                        frame = &table[(u16)obj->workB];
                        obj->timer2 = frame->duration;
                        if (obj->timer2 < 0) {
                            obj->workB = 2;
                            frame = &table[2];
                            obj->timer2 = frame->duration;
                        }
                    }
                }
                break;
            case 3:
                if (--obj->timer2 == 0) {
                    obj->workB++;
                    frame = &table[(u16)obj->workB];
                    obj->timer2 = frame->duration;
                }
                break;
            }
        }
#else
            switch (obj->substate) {
            case 0:
                obj->workB = x04_childRemapTable[(u16)child->workB];
                obj->timer2 = x04_offsetFrames[(u16)obj->workB].duration;
                obj->substate++;
                /* fall through */
            case 1:
                frame = &x04_offsetFrames[(u16)obj->workB];
                if (frame->duration == -2) {
                    obj->workB--;
                    frame = &x04_offsetFrames[(u16)obj->workB];
                }
                if (frame->duration == -1) {
                    obj->workB = x04_childRemapTable[(u16)child->workB];
                    frame = &x04_offsetFrames[(u16)obj->workB];
                }
                if (--obj->timer2 == 0) {
                    obj->workB++;
                    obj->timer2 = frame->duration;
                }
                obj->xRef->h.i = child->xRef->h.i + frame->x;
                obj->y.h.i = child->y.h.i + frame->y;
                obj->xRef2->h.i = child->xRef2->h.i;
                break;
            }
#endif
            if (g_Inv1000YearOldKey) {
                obj->state++;
            }
            break;
        }
        break;
    case 2:
        Sound_PlayGetChannel(9);
        obj->state++;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Spawn a type-7 effect at the supplied position and inherit its parent's timer. */
void x04_SpawnStageItemEffect(Obj *parent, s16 *position, s32 variant) {
    Obj *child = (Obj *)Actor_AllocItem();

    if (child != NULL) {
        child->active = 4;
        child->type = OBJ_ITEM_STAGE_DISPATCH;
        child->subtype = variant;
        child->variant = 0;
        child->depth = -10;
        child->dirFlags = 0;
        child->x.w = (u32)position[1] << 16;
        child->y.w = (u32)position[3] << 16;
        child->z.w = (u32)position[5] << 16;
        child->child = parent;
        child->animSelect = parent->workA;
    }
}

/* The overlay exports the slot bytes but lacks the corresponding array bases. */
extern u8 g_HudGaugeFlashFrame1, g_HudGaugeFlashTime1;
extern void *x04_actorAnimB;
s32 rcos(s32 angle);

/* Start a horizontally oscillating sprite for item 0x7E and reset the slot 1 counters. */
void x04_StartOscSpriteItem7E(Obj *obj) {
    u8 *active;

    switch (obj->state) {
    case 0:
        active = &g_ItemUseActive;
        if (*active) {
            if (g_ActiveItemId == 0x7E) {
                /* Keep the paired bounds and activation stores in order. */
                register s32 value asm("v1") = 8;

                *active = 0;
                obj->boxHalfW = value;
                obj->boxHalfH = value;
                value = 1;
                obj->active = value;
                obj->hitFlag = 0;
                obj->drawMode = 0;
                obj->renderFlags = value;
                obj->boxW = 16;
                obj->boxH = 16;
                obj->tpage = 9;
                obj->clut = 0x7A0E;
                obj->anim = x04_actorAnimB;
                obj->model = sp_StageSpriteModels[0];
                obj->originX = obj->x.h.i;
                obj->timer2 = 0;
                Anim_ReloadCountdown(obj);
                obj->state++;
            }
        } else {
            obj->active = 2;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        obj->x.h.i = obj->originX + (rcos(obj->timer2 & 0xFFF) >> 7);
        if ((obj->timer2 & 0xFFF) > 2048) {
            obj->dirFlags = 0;
        } else {
            obj->dirFlags = 1;
        }
        obj->timer2 += 16;
        break;
    case 2:
        Audio_InvalidateAndRestart(0x77, 0);
        Text_AllocObject(50, 2);
        g_BlueGemLevel = 9;
        g_GemExp[1] = 60;
#ifdef VERSION_JP
        g_HudGaugeFlashFrame1 = 1;
        g_HudGaugeCharge[1] = 0;
        g_HudGaugeFlashTime1 = 30;
#else
        g_HudGaugeCharge[1] = 60;
        g_HudGaugeFlashFrame1 = 1;
        g_HudGaugeFlashTime1 = 30;
#endif
        obj->state++;
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

typedef struct {
    s16 count;
    s16 offset;
} X04Frame;

/* Draw two sprite layers, raising the second by the object's vertical offset. */
void x04_DrawTwoSpriteLayersRaising(Obj *obj) {
    s32 i, count;
    s32 code;
    X04Frame *frame;
    u8 *part;
    s16 page;
    OptSprite *sprite;
    OptTag *mode;

    for (i = 0, code = 0x64; i < 2; i++) {
        frame = (X04Frame *)obj->model + ((u16 *)obj->anim)[i];
        count = frame->count;
        /* Reload the model base after reading the frame. */
        part = (u8 *)((volatile Obj *)obj)->model + frame->offset;
        page = *(s16 *)(part + 6);
        do {
            sprite = (OptSprite *)sp_NextPrim;
            sprite->w = part[10];
            sprite->h = part[11];
            sprite->x = obj->x.h.i + (s8)part[14];
            if (i) {
                sprite->y = obj->y.h.i + (s8)part[15] - obj->timer;
            } else {
                sprite->y = obj->y.h.i + (s8)part[15];
            }
#ifdef VERSION_EU
            if ((u16)sprite->y <= 256 || (u16)(sprite->y + sprite->h) <= 256) {
#else
            if ((u16)sprite->y <= 240 || (u16)(sprite->y + sprite->h) <= 240) {
#endif
                if ((u16)sprite->x <= 320 || (u16)(sprite->x + sprite->w) <= 320) {
                    sprite->tag.len = 4;
                    sprite->code = code;
                    if (obj->renderFlags >> 7) {
                        sprite->code = 0x66;
                    }
                    sprite->code |= 1;
                    *(u32 *)&sprite->u = *(u32 *)part;
                    if (obj->renderFlags & 1) {
                        sprite->clut = obj->clut;
                    }
                    sprite->tag.addr = ((OptTag *)sp_CurFrameBuffer)[804 + obj->depth].addr;
                    ((OptTag *)sp_CurFrameBuffer)[804 + obj->depth].addr = (u32)sprite;
                    sp_NextPrim += sizeof(*sprite);
                }
            }
            part += 16;
        } while (--count);
    }
    mode = (OptTag *)sp_NextPrim;
    SetDrawMode(mode, 0, 0, obj->tpage + page, NULL);
    mode->addr = ((OptTag *)sp_CurFrameBuffer)[804 + obj->depth].addr;
    ((OptTag *)sp_CurFrameBuffer)[804 + obj->depth].addr = (u32)mode;
    sp_NextPrim += 12;
}
