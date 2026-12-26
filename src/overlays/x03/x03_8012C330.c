#include "common.h"

extern void *x03_actorAnimA, *x03_actorAnimH, *x03_actorAnimI;

/* Sequence three effects, award item 20 if missing, then release the player and move left. */
void x03_SeqThreeEffectsAwardItem(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->substate2) {
    case 0:
        Obj_SetFacingByX(obj);
        *(s16 *)&obj->actionId = 5;
        obj->anim = x03_actorAnimA;
        Anim_ReloadCountdown(obj);
        obj->parent = Text_CreateDefault(6, 7, &pos);
        obj->substate2++;
        break;
    case 1:
    case 5:
    case 9:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
        }
        break;
    case 2:
        Audio_InvalidateAndRestart(173, 0);
        obj->timer = 300;
        obj->substate2++;
        break;
    case 3:
    case 7:
        if (!--obj->timer) {
            obj->substate2++;
        }
        break;
    case 4:
        obj->parent = Text_CreateDefault(6, 8, &pos);
        obj->substate2++;
        break;
    case 6:
#ifdef VERSION_JP
        Inventory_Add(20, 1, 1);
        obj->timer = 80;
        obj->substate2++;
#else
        obj->substate2++;
        if (!g_InventoryCounts[20]) {
            Inventory_Add(20, 1, 1);
            obj->timer = 80;
            obj->timer2 = 1;
        } else {
            obj->timer = 1;
            obj->timer2 = 0;
        }
#endif
        break;
    case 8:
        *(s16 *)&obj->actionId = 6;
        obj->anim = x03_actorAnimH;
        Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
        obj->parent = Text_CreateDefault(6, 9, &pos);
        obj->substate2++;
#else
        /* Keep the phase change ahead of the effect arguments. */
        do {
            obj->substate2++;
        } while (0);
        obj->parent = Text_CreateDefault(6, 9, &pos);
#endif
        break;
    case 10: {
        /* Separate player and actor writes. GCC otherwise reorders the stores
           and puts the reused value in v1 instead of v0. */
        register s32 value __asm__("v0");
        do {
            value = 1;
            g_PlayerState = value;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 0;
            g_EventLocked = 0;
            value = -512;
        } while (0);
        do {
            obj->velY = value;
            value = 1;
            obj->dirFlags = value;
            value = obj->substate2;
            *(s16 *)&obj->actionId = 7;
            obj->substate2 = value + 1;
        } while (0);
        obj->anim = x03_actorAnimI;
        Anim_ReloadCountdown(obj);
    }
        /* fall through */
    case 11:
        Anim_Tick(obj);
        obj->x.h.i -= 4;
        obj->velY += 16;
        if (obj->velY > 768) {
            obj->velY = 768;
        }
        obj->y.w += obj->velY << 8;
        if (!obj->inView) {
            obj->state = 3;
        }
        break;
    }
}

extern u8 g_EvCharlesPants;
extern u8 g_TearsFlowerState;
extern void *volatile x03_actorAnimJ;

void x03_UseHalfwordOffsetsTimersVel(Obj *);
void x03_AdvanceOnEventState3(Obj *);
void x03_UseHalfwordFacingStoresState(Obj *);

/* Initialize the actor and dispatch its current event phase. */
void x03_InitActorDispatchEventPhase(Obj *obj) {
    /* Preserve initialization order across the scratchpad model read. */
    volatile Obj *init = obj;
    s32 model;

    switch (obj->state) {
    case 0:
        if (g_EvCharlesPants == 0xFF) {
            obj->state = 3;
            break;
        }
        init->active = 2;
        init->boxHalfW = 10;
        init->boxW = 20;
        init->boxHalfH = 16;
        init->boxH = 32;
        init->dirFlags = 1;
        model = sp_CommonSpriteModel;
        init->tpage = 1;
        init->depth = -9;
        init->renderFlags = 0;
#ifndef VERSION_JP
        init->timer2 = 0;
#endif
        init->scriptControl = 0;
        init->drawMode = 0;
        init->hitFlag = 0;
        init->onFlaggedCell = 0;
        init->rot = 0;
        *(volatile s16 *)&init->actionId = 8;
        init->model = model;
        obj->anim = x03_actorAnimJ;
        Anim_ReloadCountdown(obj);
        obj->state++;
        obj->substate = g_TearsFlowerState;
        if (obj->substate == 2) {
            obj->x.h.i = 2114;
            obj->y.h.i = -910;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            x03_UseHalfwordOffsetsTimersVel(obj);
            break;
        case 1:
            {
                SPos pos;
                /* Finish the copy before taking its address for the effect. */
                do {
                    pos = *(SPos *)&obj->x;
                } while (0);

                switch (obj->substate2) {
                case 0:
                    Obj_SetFacingByX(obj);
                    *(s16 *)&obj->actionId = 5;
                    obj->substate2++;
                    obj->anim = x03_actorAnimA;
                    Anim_ReloadCountdown(obj);
                    g_TearsFlowerState = 2;
                    obj->parent = Text_CreateDefault(6, 4, &pos);
                    break;
                case 1:
                    Anim_Tick(obj);
                    if (obj->parent->state == 2) {
                        obj->parent->state = 3;
#ifdef VERSION_JP
                        g_InputLocked = 0;
                        g_EventLocked = 0;
                        g_PlayerState = 1;
                        g_PlayerSubstate = 0;
                        g_PlayerSubstate2 = 0;
                        obj->substate2 = 0;
#else
                        obj->substate2 = 1;
                        obj->onFlaggedCell = 1;
#endif
                        obj->substate++;
                    }
                    break;
                }
            }
            break;
        case 2:
            x03_AdvanceOnEventState3(obj);
            break;
        case 3:
            x03_SeqThreeEffectsAwardItem(obj);
            break;
        case 4:
            x03_UseHalfwordFacingStoresState(obj);
            break;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Test the vertical probes and the horizontal movement limits. */
s32 x03_TestVertProbesHorizMove(Obj *obj) {
    u32 hit;

    switch (obj->velX2 & 7) {
    case 1:
    case 3:
        /* Test only the low half of the probe result without sign extension. */
        hit = (u32)Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16)) << 16;
        break;
    case 5:
    case 7:
        if (obj->hitFlag == 1) {
            obj->hitFlag = 0;
            hit = 1;
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->hitFlag = 0;
            hit = 1;
        } else {
            hit = 0;
        }
        break;
    default:
        goto bounds;
    }
    if (hit) {
        return 1;
    }
bounds:
    if (obj->dirFlags & 1) {
        if (obj->x.h.i < (s16)obj->workA) {
            return 1;
        }
#ifndef VERSION_JP
    } else if (obj->y.h.i < -1130) {
        if (obj->x.h.i > obj->workB - 20) {
            return 1;
        }
#endif
    } else if (obj->x.h.i > obj->workB) {
        return 1;
    }
    return 0;
}

#ifndef VERSION_JP
/* Test facing and probe ahead at the current height and four units above. */
s32 x03_TestFacingProbeAheadHeight(Obj *obj) {
    u8 flags = obj->wallFlags;
    s16 facing;
    s32 step;
    u8 *record;
    s16 x;
    s16 y;

    if ((flags & 2) && obj->dirFlags == (flags & 1)) {
        return 1;
    }
    facing = obj->dirFlags;
    step = 14;
    if (facing & 1) {
        step = -14;
    }
    x = obj->xRef->h.i + step;
    y = obj->y.h.i;
    if (!Coll_ProbeCeiling((u8 *)obj, x, y, facing)) {
        record = (u8 *)obj;
        y = obj->y.h.i - 4;
        facing = obj->dirFlags;
        x = obj->xRef->h.i + step;
            return Coll_ProbeCeiling(record, x, y, facing) != 0;
    }
    return 1;
}
#endif

extern u16 x03_randTimerTableB[];

/* Start a random delay near the camera, then select bounds and spawn an effect. */
void x03_StartRandDelayNearCam(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (((sp_FrameCount + sp_LoopIdx) & 3) == 0) {
            {
                s32 inRange;
                {
                    if ((u16)(obj->x.h.i - sp_ViewLeft + 100) > 520) {
                        inRange = 0;
                        goto cameraChecked;
                    }
                    inRange = (u16)(sp_ViewBottom - obj->y.h.i + 128) <= 480;
                }
            cameraChecked:
                if (inRange) {
                    obj->timer = x03_randTimerTableB[Rand() & 15];
                    obj->substate2++;
                }
            }
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            u8 subtype = Rand() & 1;

            obj->subtype = subtype;
            if (subtype == 0) {
                obj->boxHalfW = 8;
                obj->boxW = 16;
                obj->boxHalfH = 8;
                obj->boxH = 16;
            } else {
                obj->boxHalfW = 12;
                obj->boxW = 28;
                obj->boxHalfH = 12;
                obj->boxH = 24;
            }
            obj->timer = 28;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            obj->anim = 0;
            obj->state++;
            if (Camera_IsPointVisible(obj->x.h.i, obj->y.h.i)) {
                Obj *effect = Actor_AllocEffect();

                if (effect) {
                    effect->active = 2;
                    effect->type = OBJ_EFFECT_X03_ANIM_RELEASE;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
        }
        break;
    }
}

extern void *x03_actorAnimM;
extern u16 x03_randTimerTableC[];

/* Run the timed animation and select the next delay. */
void x03_RunTimedAnimSelectNext(Obj *obj) {
    u8 phase;
    s16 timer;

    switch (obj->substate2) {
    case 0:
        if (--obj->timer != -1) {
            break;
        }
        obj->active = 3;
        obj->timer = 120;
        *(s16 *)&obj->actionId = 28;
        obj->substate2++;
        goto animate;
    case 1:
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        Anim_Tick(obj);
        if (--obj->timer != -1) {
            break;
        }
        phase = obj->substate;
        obj->active = 1;
        obj->substate2 = 0;
        obj->substate = phase + 1;
        Obj_SetFacingByX(obj);
        timer = x03_randTimerTableC[Rand() & 15];
        obj->timer = timer;
        if (timer == 0) {
            obj->animSelect = 0;
        } else {
            obj->animSelect = 1;
        }
        *(s16 *)&obj->actionId = 28;
    animate:
        obj->anim = x03_actorAnimM;
        Anim_ReloadCountdown(obj);
        break;
    }
}

/* Patrol with vertical oscillation, then spawn an effect and reset the bounds. */
void x03_PatrolVertOscSpawnEffect(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->animSelect) {
            obj->substate2 = 1;
        } else {
            obj->substate2 = 2;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2 = 3;
            obj->active = 3;
        }
        /* fall through */
    case 2:
        if (obj->dirFlags) {
            obj->x.h.i -= 2;
        } else {
            obj->x.h.i += 2;
        }
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        Anim_Tick(obj);
        {
            s32 outside;
#ifdef VERSION_JP
            {
                u8 flags = obj->wallFlags;
                s32 blocked;
                if ((flags & 2) && obj->dirFlags == (flags & 1)) {
                    blocked = 1;
                } else {
                    s16 facing = obj->dirFlags;
                    s32 step = (facing & 1) ? -16 : 16;
                    blocked = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + step, obj->y.h.i, facing) != 0;
                }
                if (blocked) {
                    goto turnAfterDirection;
                }
            }
#else
            if (x03_TestFacingProbeAheadHeight(obj)) {
                goto turnAfterDirection;
            }
#endif
            if (obj->dirFlags & 1) {
                if (obj->x.h.i < (s16)obj->workA) {
                    outside = 1;
                    goto checkDirectionBounds;
                }
#ifndef VERSION_JP
            } else if (obj->y.h.i < -1130) {
                if (obj->x.h.i > obj->workB - 20) {
                    outside = 1;
                    goto checkDirectionBounds;
                }
#endif
            } else if (obj->x.h.i > obj->workB) {
                outside = 1;
                goto checkDirectionBounds;
            }
            outside = 0;
        checkDirectionBounds:
            if (outside) {
            turnAfterDirection:
                obj->dirFlags = 1 - obj->dirFlags;
            }
        }
        break;
    case 3:
        if (obj->inView) {
            Obj *effect = Actor_AllocEffect();

            if (effect) {
                effect->active = 2;
                effect->type = OBJ_EFFECT_X03_ANIM_RELEASE;
                effect->x.h.i = obj->x.h.i;
                effect->y.h.i = obj->y.h.i + 16;
                effect->z.h.i = obj->z.h.i;
            }
        }
        obj->timer = 28;
        obj->subtype = 1;
        obj->boxHalfW = 12;
        obj->boxW = 28;
        obj->boxHalfH = 12;
        obj->anim = 0;
        obj->boxH = 24;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
        obj->velX2 = obj->dirFlags;
        break;
    }
}

extern void *x03_sceneAnims[];

/* Start a timed animation, oscillate vertically and advance to the next phase. */
void x03_StartTimedAnimOscAdvance(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (--obj->timer == -1) {
            obj->active = 3;
            obj->timer = 120;
            *(s16 *)&obj->actionId = 26;
            obj->substate2++;
            obj->anim = x03_sceneAnims[25];
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        obj->eventFlag += 2;
        obj->y.w += (s16)((u16)g_SinTable[obj->eventFlag] * 4);
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            u8 phase = obj->substate;

            obj->active = 1;
            obj->substate2 = 0;
            obj->substate = phase + 1;
            Obj_SetFacingByX(obj);
            *(s16 *)&obj->actionId = 1;
            obj->anim = x03_sceneAnims[0];
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}
