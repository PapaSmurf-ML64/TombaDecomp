#include "common.h"

typedef struct {
    u8 unk00[3];
    u8 state;
    const u8 *data;
} X13DataState;

typedef struct {
    s32 unk00;
    s32 dataOffset;
} X13DataHeader;

extern void (*g_AreaObjHandlers[])(Obj *);

/* Update area zero and run the timed transition to stage 1, area 4. */
void x13_UpdateAreaZeroRunTimed(Obj *obj) {
    switch (obj->substate) {
    case 0: {
        u8 *flag = &g_TransitionActive;

        if (*flag) {
            if (Player_DecaySpeed24((u8 *)obj) & Player_DecayOffset20AndClear((u8 *)obj)) {
                *flag = 0;
            }
        } else {
            obj->subtype = 0;
            obj->substate++;
        }
        break;
    }
    case 1:
        if (g_GameplayActive) {
            obj->substate++;
        }
        Camera_TrackPlayerX((u8 *)obj);
        Camera_TrackPlayerY((u8 *)obj);
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_MovementDispatch((u8 *)obj);
        g_AreaEntry = 0;
        break;
    case 2:
        g_AreaObjHandlers[obj->subtype](obj);
        if (g_PlayerAreaFlag == 2) {
            Player_ApproachAxisBy3(160);
#ifdef VERSION_JP
            if (sp_CameraZ >= 90) {
#else
            if (sp_CameraZ >= 80) {
#endif
                g_Player.state = 5;
                g_Player.inView = 0;
                g_Player.substate = 0x41;
                g_Player.substate2 = 0;
                obj->substate++;
            }
        }
        break;
    case 3:
        *(s16 *)obj->pad48 = 45;
        obj->substate++;
        g_PlayerVelY2 = 0;
        break;
    case 4:
        if (--*(s16 *)obj->pad48 == -1) {
            g_NextStage = 1;
            g_NextArea = 4;
            g_NextEntry = 4;
            g_GameState.cameraTransitionFlag = 0;
            g_GameState.areaTransitionState = 3;
            obj->substate++;
        }
        /* Fall through. */
    case 5: {
        s16 *speed = &g_PlayerVelY2;
        /* Keep the scratchpad base for both the read and the write. */
        volatile s32 *y;

        if ((*speed += 32) > 1280) {
            *speed = 1280;
        }
        y = &sp_CamPosY32;
        *y += *speed * 256;
        if (g_GameState.areaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        break;
    }
    }
}

/* Clamp both copied coordinates to the object's bounds. */
void x13_ClampPlayerCoords(Obj *obj) {
    Fix32 *x;
    Obj *player;

    ((Fix32 *)obj->originY)->w = *(s32 *)g_PlayerXRef;
    player = &g_Player;
    x = (Fix32 *)obj->originY;
    if (x->h.i > *(s16 *)&obj->dirFlags) {
        x->w = *(s16 *)&obj->dirFlags << 16;
    } else if (x->h.i < *(s16 *)&obj->animTimer) {
        x->w = *(s16 *)&obj->animTimer << 16;
    }

    /* Volatile stores keep the scratchpad address in one register here. */
    *(volatile s32 *)&sp_CamPosY32 = player->y.w;
    if (((Fix32 *)&sp_CamPosY32)->h.i > *(s16 *)((u8 *)obj + 0x32)) {
        *(volatile s32 *)&sp_CamPosY32 = *(s16 *)((u8 *)obj + 0x32) << 16;
    } else if (((Fix32 *)&sp_CamPosY32)->h.i < (s16)obj->originX) {
        *(volatile s32 *)&sp_CamPosY32 = (s16)obj->originX << 16;
    }
}

/* Run the area-zero update or clamp player coordinates to the object's bounds. */
void x13_RunAreaZeroUpdateClamp(Obj *obj) {
    if (g_Area == 0) {
        x13_UpdateAreaZeroRunTimed(obj);
    } else {
        Fix32 *x;
        Obj *player;

        ((Fix32 *)obj->originY)->w = *(s32 *)g_PlayerXRef;
        player = &g_Player;
        x = (Fix32 *)obj->originY;
        if (x->h.i > *(s16 *)&obj->dirFlags) {
            x->w = *(s16 *)&obj->dirFlags << 16;
        } else if (x->h.i < *(s16 *)&obj->animTimer) {
            x->w = *(s16 *)&obj->animTimer << 16;
        }

        /* A scalar bound load keeps it after the scratchpad copy. */
        sp_CamPosY32 = player->y.w;
        if (((Fix32 *)&sp_CamPosY32)->h.i > *(s16 *)((u8 *)obj + 0x32)) {
            sp_CamPosY32 = *(s16 *)((u8 *)obj + 0x32) << 16;
        } else if (((Fix32 *)&sp_CamPosY32)->h.i < (s16)obj->originX) {
            sp_CamPosY32 = (s16)obj->originX << 16;
        }
    }
}

/* Move the player with the object until landing, then run the timed dismount. */
void x13_MovePlayerObjLandingRun(Obj *obj) {
    Obj *player;

    Obj_DispatchIfVisible(obj);
    player = &g_Player;
    switch (obj->substate2) {
    case 0:
        if ((*(u32 *)&player->state & 0xFFFFFF) == 0x30405) {
            obj->xRef->h.i = player->xRef->h.i;
            player->xRef->h.i = obj->xRef->h.i;
            player->y.h.i = obj->y.h.i - 20;
            obj->depth = -10;
            player->active = 5;
            player->inView = 1;
            player->state = 5;
            player->substate = 0x41;
            player->substate2 = 0;
            common_SetHudAnimAndLatch(player, 44, 0);
            Anim_SetFromTableA8((u8 *)obj, 1);
            obj->velY = 1280;
            obj->substate2++;
        }
        break;
    case 1:
        if ((obj->velY -= 8) < 256) {
            obj->velY = 256;
        }
        obj->y.w += obj->velY * 256;
        player->y.w += obj->velY * 256;
        if (obj->y.h.i >= *(s16 *)(OBJ_PAD_E4(player) + 14) - 30 &&
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->timer = 30;
            obj->substate2++;
            Anim_SetFromTableA8((u8 *)obj, 0);
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 3:
        player->y.w += 0x8000;
        if (Coll_ProbeSideA((u8 *)player, player->xRef->h.i, player->y.h.i + 20)) {
            obj->substate2++;
            Anim_SetFromTableA8((u8 *)obj, 0);
        }
        break;
    case 4:
        obj->timer = 30;
        player->dirFlags = 1;
        common_SetHudAnimAndLatch(player, 1, 0);
        obj->substate2++;
        g_TransitionEventFlag = 0;
        obj->active = 2;
        break;
    case 5:
        Anim_Tick(player);
        player->xRef->h.i--;
        if (--obj->timer == -1) {
            obj->timer = 30;
            obj->substate2++;
            player->dirFlags = 1;
            common_SetHudAnimAndLatch(player, 0, 0);
        }
        break;
    case 6:
        if (--obj->timer == -1) {
            obj->substate2++;
            g_PlayerControlMode = 0;
            player->state = 5;
            player->substate = 0x65;
            player->substate2 = 0;
        }
        break;
    case 7:
        if (g_GameState.areaTransitionState == 1) {
            obj->state = 3;
        }
        break;
    }
}

/* Set the state to 1 and resolve the data pointer from the header. */
void x13_ResolveHeaderPtr(X13DataState *state, const X13DataHeader *header) {
    s32 offset = header->dataOffset;

    state->state = 1;
    state->data = (const u8 *)header + offset;
}

extern void *x13_actorAnimA, *x13_actorAnimB, *x13_actorVariantAnims[], *x13_actorAnimC;
extern void *x13_actorAnimD, *x13_actorAnimE, *x13_actorAnimF;
extern void *x13_endingAnimA, *x13_endingAnimE, *x13_endingAnimB, *x13_endingAnimF;
extern void *x13_endingAnimC, *x13_endingAnimG, *x13_endingAnimD, *x13_endingAnimH;

/* Initialize a sprite, then position it relative to the camera and update its animation. */
void x13_InitSpritePosRelCam(Obj *obj) {
    u8 state = obj->state;
    u8 index;
    void *animation;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->renderFlags = 0x80;
        obj->dirFlags = 1;
        obj->tpage = 11;
        obj->drawMode = 7;
        obj->z.h.i = 200;
        obj->depth = 0;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->model = sp_TexSlots[3];
        switch (obj->subtype) {
        case 0:
            obj->anim = x13_actorAnimA;
            break;
        case 1:
            obj->renderFlags = 1;
            obj->timer = 10;
            obj->timer2 = 0;
            obj->anim = x13_actorAnimB;
            break;
        case 2:
            obj->anim = x13_actorVariantAnims[obj->variant];
            break;
        case 3:
            obj->renderFlags = 0x81;
            obj->timer = 10;
            obj->timer2 = 0;
            obj->anim = x13_actorAnimC;
            break;
        case 5:
            obj->z.h.i = 0;
            animation = x13_actorAnimD;
            obj->renderFlags = 1;
            obj->anim = animation;
            obj->clut = GetClut(128, 511);
            obj->dirFlags = 1;
            obj->tpage = 7;
            obj->depth = 10;
            break;
        case 6:
            /* A scalar Z store keeps this setup separate from subtype 5. */
            *(s16 *)((u8 *)obj + 0x1A) = 0;
            animation = x13_actorAnimE;
            obj->renderFlags = 1;
            obj->anim = animation;
            obj->clut = GetClut(128, 511);
            obj->dirFlags = 1;
            obj->tpage = 7;
            obj->depth = 10;
            break;
        case 7:
            animation = x13_actorAnimF;
            obj->renderFlags = 1;
            obj->anim = animation;
            obj->clut = GetClut(128, 511);
            obj->dirFlags = 1;
            obj->tpage = 7;
            break;
        case 8:
            obj->tpage = 1;
            obj->renderFlags = 1;
            obj->dirFlags = 0;
            obj->clut = GetClut(192, 480);
            obj->anim = x13_endingAnimA;
            obj->model = sp_TexSlots[3];
            break;
        case 9:
            obj->renderFlags = 0;
            obj->tpage = 9;
            obj->dirFlags = 1;
            obj->anim = x13_endingAnimB;
            obj->model = sp_TexSlots[5];
            break;
        case 10:
            obj->renderFlags = 0;
            obj->tpage = 10;
            obj->dirFlags = 1;
            obj->anim = x13_endingAnimC;
            obj->model = sp_TexSlots[6];
            break;
        case 11:
            obj->renderFlags = 0;
            obj->tpage = 12;
            obj->dirFlags = 1;
            obj->anim = x13_endingAnimD;
            obj->model = sp_TexSlots[7];
            break;
        }
        Anim_ReloadCountdown(obj);
        break;
    case 1: {
        u8 *updated;
        u8 *flags = &g_FlagEndingHidden;

        if (*flags == 0xFF) {
            break;
        }
        obj->inView = 1;
        /* Keep the scalar X store before the camera Y load. */
        *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
        obj->y.h.i = obj->originY - sp_ViewBottom;
        ObjList3_Push(obj);
        index = *flags & 15;
        switch (obj->subtype) {
        case 1:
            if (--obj->timer == 0) {
                obj->timer = 10;
                obj->timer2 ^= 1;
                obj->clut = GetClut(208, obj->timer2 + 493);
            }
            break;
        case 3:
            if (--obj->timer == 0) {
                obj->timer = 10;
                obj->timer2 ^= 1;
                obj->clut = GetClut(224, obj->timer2 + 493);
            }
            break;
        case 8:
            if (obj->x.h.i + 32 < g_PlayerX) {
                obj->dirFlags = 0;
            }
            if (!(g_FlagEndingHidden & 0x10)) {
                if (index == 0) {
                    obj->anim = x13_endingAnimE;
                } else {
                    obj->anim = x13_endingAnimA;
                }
                updated = &g_FlagEndingHidden;
                *updated |= 0x10;
                Anim_ReloadCountdown(obj);
            }
            break;
        case 9:
            if (!g_PlayerDirFlags && obj->x.h.i + 32 < g_PlayerX) {
                obj->dirFlags = 0;
            }
            if (!(g_FlagEndingHidden & 0x20)) {
                if (index == 1) {
                    obj->anim = x13_endingAnimF;
                } else {
                    obj->anim = x13_endingAnimB;
                }
                updated = &g_FlagEndingHidden;
                *updated |= 0x20;
                Anim_ReloadCountdown(obj);
            }
            break;
        case 10:
            if (obj->x.h.i + 32 < g_PlayerX) {
                obj->dirFlags = 0;
            }
            if (!(g_FlagEndingHidden & 0x40)) {
                if (index == 2) {
                    obj->anim = x13_endingAnimG;
                } else {
                    obj->anim = x13_endingAnimC;
                }
                updated = &g_FlagEndingHidden;
                *updated |= 0x40;
                Anim_ReloadCountdown(obj);
            }
            break;
        case 11:
            if (obj->x.h.i + 32 < g_PlayerX) {
                obj->dirFlags = 0;
            }
            if (!(g_FlagEndingHidden & 0x80)) {
                if (index == 3) {
                    obj->anim = x13_endingAnimH;
                } else {
                    obj->anim = x13_endingAnimD;
                }
                updated = &g_FlagEndingHidden;
                *updated |= 0x80;
                Anim_ReloadCountdown(obj);
            }
            break;
        }
        Anim_Tick(obj);
        break;
    }
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern u8 g_HudGaugeFlashTime[], g_HudGaugeFlashFrame[];
extern void *x13_endingAnimK, *x13_endingAnimJ, *x13_endingAnimI;

/* Set up the item by subtype and update the stage counters on collection. */
void x13_SetUpItemSubtypeUpdate(Obj *obj) {
    s32 slot;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0: {
            u8 *pending = &g_ItemUseActive;

            if (*pending) {
                if (g_ActiveItemId == 0x7E) {
                    *pending = 0;
                    /* Scalar stores keep the bounds ahead of the activation flag. */
                    *(s16 *)((u8 *)obj + 0x6C) = 8;
                    *(s16 *)((u8 *)obj + 0x6E) = 16;
                    *(s16 *)((u8 *)obj + 0x70) = 8;
                    *(s16 *)((u8 *)obj + 0x72) = 16;
                    obj->active = 1;
                    obj->hitFlag = 0;
                    obj->drawMode = 0;
                    switch (g_Stage) {
                    case 0:
                        obj->renderFlags = 1;
                        obj->tpage = 6;
                        obj->clut = 0x7C0F;
                        obj->anim = x13_endingAnimK;
                        obj->model = sp_TexSlots[3];
                        break;
                    case 4:
                        obj->renderFlags = 1;
                        obj->tpage = 9;
                        obj->clut = 0x7A0E;
                        obj->anim = x13_endingAnimJ;
                        obj->model = sp_TexSlots[3];
                        break;
                    case 10:
                        obj->renderFlags = 1;
                        obj->tpage = 12;
                        obj->clut = 0x7ACC;
                        obj->anim = x13_endingAnimI;
                        obj->model = sp_TexSlots[3];
                        break;
                    }
                    Anim_ReloadCountdown(obj);
                    obj->state++;
                }
            } else {
                obj->active = 2;
            }
            break;
        }
        case 1: {
            /* Reuse the width register for the activation flag after both stores. */
            register s32 width asm("v1") = 8;

            *(s16 *)((u8 *)obj + 0x6C) = width;
            *(s16 *)((u8 *)obj + 0x70) = width;
            obj->active = 1;
            obj->hitFlag = 0;
            obj->drawMode = 0;
            obj->boxW = 16;
            obj->boxH = 16;
            obj->renderFlags = 1;
            obj->tpage = 6;
            obj->clut = 0x7C0F;
            obj->anim = x13_endingAnimK;
            obj->model = sp_TexSlots[3];
            Anim_ReloadCountdown(obj);
            break;
        }
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        if (!obj->subtype) {
            Audio_InvalidateAndRestart(0x77, 0);
            /* The original leaves slot unset outside these four stages. */
            switch (g_Stage) {
            case 0:
                slot = 0;
                break;
            case 10:
                slot = 2;
                break;
            case 4:
            case 12:
                slot = 1;
                break;
            }
            g_GemLevels[slot] = 9;
            g_GemExp[slot] = 60;
#ifdef VERSION_JP
            g_HudGaugeFlashFrame[slot] = 1;
            g_HudGaugeCharge[slot] = 0;
            g_HudGaugeFlashTime[slot] = 30;
#else
            g_HudGaugeCharge[slot] = 60;
            g_HudGaugeFlashFrame[slot] = 1;
            g_HudGaugeFlashTime[slot] = 30;
#endif
            obj->state++;
        }
        /* Fall through. */
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}
