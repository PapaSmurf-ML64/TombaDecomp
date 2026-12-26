#include "common.h"

void x16_SetPlayerModeAdjustPlayer(Obj *obj);
void x16_SpawnList1(Obj *obj);
void x16_SpawnList2(Obj *obj);

extern u8 g_X16IntroSeen;

/* Dispatch area exits and run the timed camera movement on the first transition. */
void x16_AreaExits(Obj *obj) {
    Obj *player = &g_Player;
    s16 *cameraY;

    switch (obj->substate) {
    case 0:
        if (g_GameplayActive) {
            obj->substate++;
        }
        Camera_ClampTrackedPos(obj);
#ifndef VERSION_JP
        ((s16 *)obj->originZ)[1] = 0;
#endif
        break;
    case 1:
        g_InfoObjHandlers[obj->subtype](obj);
        switch (g_Area) {
        case 1:
        case 4:
            if (sp_CameraZ > 200) {
                u8 *flag = &g_X16IntroSeen;
                if (!*flag) {
                    *flag = 1;
                    player->state = 5;
                    player->substate = 0x41;
                    player->inView = 0;
                    player->substate2 = 0;
                    obj->substate = 3;
                } else {
                    Event_TryStart((u8 *)obj, 1, 0);
                }
#ifdef VERSION_JP
            } else if (sp_CameraZ < -260) {
#else
            } else if (sp_CameraZ < -89) {
#endif
                Event_TryStart((u8 *)obj, 1, 1);
            }
            break;
        case 2:
        case 5:
            if (sp_CameraX < 70 && sp_CameraY >= -29) {
                Event_TryStart((u8 *)obj, 1, 0);
            } else if (sp_CameraX > 250 && sp_CameraY < -216) {
                Event_TryStart((u8 *)obj, 1, 1);
            }
            break;
        case 3:
        case 6:
            if (sp_CameraX > 260 && sp_CameraY >= -29) {
                Event_TryStart((u8 *)obj, 1, 0);
            }
            break;
        }
        break;
    case 2:
        Area_ApplyTransition(obj);
        break;
    case 3:
        cameraY = &sp_CamPosY;
        *cameraY -= 2;
        if (*cameraY < (s16)obj->originX) {
            sp_CamPosY32 = (s16)obj->originX << 16;
            *(s16 *)obj->pad48 = 30;
            obj->substate++;
        }
        break;
    case 4:
        if (--*(s16 *)obj->pad48 == -1) {
            *(s16 *)obj->pad48 = 60;
            obj->substate++;
        }
        break;
    case 5:
        if (--*(s16 *)obj->pad48 == -1) {
            g_NextStage = 16;
            g_NextArea = 5;
            g_NextEntry = 0;
            g_GameState.cameraTransitionFlag = 0;
            g_GameState.areaTransitionState = 3;
            obj->substate++;
        }
        /* fall through */
    case 6:
        if (g_GameState.areaTransitionState == 1) {
            sp_CurThread->exitRequest = 7;
            sp_CurThread->step = 0;
        }
        cameraY = &sp_CamPosY;
        *cameraY += 2;
        if (*cameraY > *(s16 *)((u8 *)obj + 0x32)) {
            sp_CamPosY32 = *(s16 *)((u8 *)obj + 0x32) << 16;
        }
        break;
    }
}

extern void *x16_variantAnims[], *x16_variantAnimsB[], *x16_variantAnimsC[];

/* Set up the subtype animation and draw it relative to the camera. */
void x16_SetUpSubtypeAnimDraw(Obj *obj) {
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
        case 1:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->depth = 2;
            obj->anim = x16_variantAnims[obj->variant];
            break;
        case 2:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->depth = 2;
            obj->z.h.i = 200;
            obj->anim = x16_variantAnims[obj->variant];
            break;
        case 3:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->depth = 2;
            obj->anim = x16_variantAnimsB[obj->variant];
            break;
        case 4:
            obj->renderFlags = 1;
            obj->tpage = 4;
            obj->depth = 2;
            obj->anim = x16_variantAnimsC[obj->variant];
            break;
        }
        obj->model = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype != 2 || g_EvSlot61 == 0xFF) {
            obj->inView = 1;
            /* A scalar X store keeps GCC from moving the camera Y read before it. */
            *(s16 *)((u8 *)obj + 0x12) = obj->originX - sp_ViewLeft;
            obj->y.h.i = obj->originY - sp_ViewBottom;
            ObjList3_Push(obj);
            Anim_Tick(obj);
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

/* Check player overlap while the event is active and interaction is allowed. */
s32 x16_PlayerOverlaps(Obj *obj) {
    if (!g_GameplayActive) {
        return 0;
    }
    if ((g_InputLocked | g_ItemUseActive) != 0 || g_Player.active == 2) {
        return 0;
    }
    if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((g_PlayerXRef[1] - obj->xRef->h.i) + (obj->boxHalfW + g_PlayerBoxHalfW)) <= obj->boxW + g_PlayerBoxW) {
        return (u16)((g_PlayerY - obj->y.h.i) + (g_PlayerBoxHalfH + obj->boxHalfH)) <= g_PlayerBoxH + obj->boxH;
    }
    return 0;
}

extern u8 g_HudHidden, g_EvilPigGateX16;

/* Run the timed transition and activate two linked objects at full scale. */
void x16_RunTimedTransActivateTwo(Obj *obj) {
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
            g_EvilPigGateX16 = 1;
        }
        break;
    }
}

/* Start the stage 14 area 2 transition when the player touches the object. */
void x16_StartStage14Area2(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->inView && x16_PlayerOverlaps(obj)) {
            s32 x;
            s32 y;

            obj->substate2++;
            g_Player.active = 2;
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_EventLocked = 1;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
            /* Keep the position reads after the event setup. */
            x = (*(Fix32 *volatile *)&obj->xRef)->w;
            y = *(volatile s32 *)&obj->y.w;
            sp_CamTargetY = y;
            obj->timer = 10;
            sp_CamTargetX = x;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            u8 next;

            g_Player.active = 5;
            g_Player.state = 5;
            g_HudHidden = 0;
            g_Player.inView = 0;
            g_Player.substate = 64;
            next = obj->substate2;
            obj->timer = 20;
            obj->substate2 = next + 1;
            g_NextStage = 14;
            g_NextArea = 2;
            g_NextEntry = 0;
        }
        break;
    case 2: {
        s16 timer = obj->timer;
        s16 scale;
        s16 secondScale;

        if (timer == 0) {
            g_GameState.areaTransitionState = 3;
            g_GameState.cameraTransitionFlag = 1;
#ifndef VERSION_JP
            sp_ScreenFlashFlag = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer = timer - 1;
        }
        if ((obj->animIndex += 128) > 0x4000) {
            u8 next = obj->substate2;

            obj->animIndex = 0x4000;
            obj->substate2 = next + 1;
        }
        scale = obj->animIndex;
        /* Keep both scale reads and the order of the coordinate writes. */
        secondScale = *(volatile s16 *)&obj->animIndex;
        *(volatile s16 *)&obj->animStartFrame = scale;
        obj->limitX = secondScale;
        break;
    }
    case 3: {
        s16 scale;
        s16 secondScale;

        if ((obj->animIndex += 128) > 0x4000) {
            obj->animIndex = 0x4000;
        }
        scale = obj->animIndex;
        /* Keep both scale reads and the order of the coordinate writes. */
        secondScale = *(volatile s16 *)&obj->animIndex;
        *(volatile s16 *)&obj->animStartFrame = scale;
        *(volatile s16 *)&obj->limitX = secondScale;
        if (g_GameState.areaTransitionState == 1) {
            volatile STask *task = sp_CurThread;

            task->exitRequest = 7;
            task->step = 0;
            g_BgColorR0 = 0xFF;
            g_BgColorG0 = 0xFF;
            g_BgColorB0 = 0xFF;
            g_BgColorR1 = 0xFF;
            g_BgColorG1 = 0xFF;
            g_BgColorB1 = 0xFF;
        }
        break;
    }
    }
}

extern u8 g_InvYellowEvilPigBag;
extern u16 x16_clutImage[];
extern s16 x16_variantRotY[];

/* Animate the linked parts and dispatch the main object's transition. */
void x16_AnimLinkedPartsDispatchMain(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    u8 state = obj->state;
    s16 scale;
    s32 dx, dy;

    switch (state) {
    case 0:
        if (!g_InvYellowEvilPigBag || (g_EvilPigsDefeated & 0x40)) {
            obj->state = 3;
            break;
        }
        obj->state = state + 1;
        obj->drawMode = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect[0] = 128;
            rect[1] = 508;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, x16_clutImage);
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
        /* Scalar stores keep the progress flag load after all three writes. */
        *(s32 *)((u8 *)obj + 0x84) = 0;
        *(s32 *)((u8 *)obj + 0x88) = x16_variantRotY[obj->variant];
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        if (!g_EvilPigGateX16) {
            obj->substate = 0;
            scale = 0x800;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            scale = 0x1000;
        }
        obj->animIndex = scale;
        obj->animStartFrame = scale;
        obj->limitX = scale;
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
                    if ((obj->rotY -= 32) < -0x638) {
                        *(s32 *)((u8 *)obj + 0x88) = -0x638;
                        obj->substate++;
                    }
                } else if ((obj->rotY += 32) > 0x638) {
                    *(s32 *)((u8 *)obj + 0x88) = 0x638;
                    obj->substate++;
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
                s32 inView;
                if (!g_GameplayActive || (u16)(obj->xRef->h.i - sp_ViewLeft) > 300) {
                    inView = 0;
                } else {
                    inView = (u16)(sp_ViewBottom - (obj->y.h.i + 16)) <= 200;
                }
                if (inView) {
                    obj->substate++;
                }
                break;
            }
            case 1:
                x16_RunTimedTransActivateTwo(obj);
                break;
            case 2:
                x16_StartStage14Area2(obj);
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

/* Return immediately. */
void x16_Nop(void) {
}

/* Set the player mode or adjust the player coordinate by one. */
void x16_SetPlayerModeAdjustPlayer(Obj *obj) {
#ifdef VERSION_JP
    switch (obj->substate2) {
    case 0:
        if (g_AreaEntry) {
            if (g_PlayerZRef[1] < 0x50) {
                common_SetHudAnimIfChanged(&g_Player, 0x2C);
                g_Player.state = 5;
                g_Player.substate = 0x65;
                g_Player.substate2 = 0;
                g_GameplayActive = 1;
                obj->substate2 = 1;
            }
        } else {
            if (g_PlayerZRef[1] < 0x64) {
                common_SetHudAnimIfChanged(&g_Player, 0x2B);
                g_Player.state = 5;
                g_Player.substate = 0x65;
                g_GameplayActive = 1;
                g_Player.substate2 = 0;
                obj->substate2 = 2;
            }
        }
        break;
    case 1:
        g_PlayerZRef[1]--;
        break;
    case 2:
        g_PlayerZRef[1]++;
        break;
    }
#else
    /* Preserve the retail leaf function's stack frame. */
    u8 frame[16];

    switch (obj->substate2) {
    case 0:
        g_PlayerCarryTimer = 8;
        break;
    case 1:
        g_PlayerZRef[1]--;
        break;
    case 2:
        g_PlayerZRef[1]++;
        break;
    }
#endif
}

/* Set the object's state to 3. */
void x16_ObjClose(Obj *obj) {
    obj->state = 3;
}

/* Advance, update or release the object according to its state. */
void x16_AdvanceUpdateReleaseObjState(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        break;
    case 1:
        x16_SetPlayerModeAdjustPlayer(obj);
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

extern SpawnRecord *x16_spawnListA, *x16_spawnListB;

/* Spawn the first list only when the progress flag is set. */
void x16_SpawnList1(Obj *obj) {
    SpawnRecord *list;
    s16 i;
    SpawnRecord *entry;

    if (g_EvWeNeedPower != 0xFF) {
        obj->state = 2;
        return;
    }
    list = x16_spawnListA;
    i = 0;
    entry = &list[i];
    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        /* Scoping the child after the sentinel check keeps the pool flag reload. */
        {
            Obj *child;

            if (entry->flags & 0x80) {
                child = Actor_AllocProp();
                if (!child) {
                    continue;
                }
                child->active = 1;
                child->type = OBJ_PROP_UNUSED_1A;
                child->drawMode = 0x10;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            } else {
                child = Actor_AllocEnemy();
                if (!child) {
                    continue;
                }
                child->active = 3;
                child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                child->drawMode = 0;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
                child->animSelect = entry->variant;
                child->workB = entry->workB;
                child->workC = entry->workC;
                child->animIndex = entry->animIndex;
                child->animStartFrame = entry->animStartFrame;
                child->limitX = entry->limitX;
                child->limitY = entry->limitY;
                child->parent = obj;
            }
        }
    }
}

/* Return immediately. */
void x16_Nop2(void) {
}

/* Set the object's state to 3. */
void x16_ObjClose2(Obj *obj) {
    obj->state = 3;
}

/* Initialize the object, advance its state or release it. */
void x16_InitObjAdvanceStateRelease(Obj *obj) {
    switch (obj->state) {
    case 0:
        x16_SpawnList1(obj);
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}

/* Spawn objects from the second list until its sentinel. */
void x16_SpawnList2(Obj *obj) {
    SpawnRecord *list = x16_spawnListB;
    s16 i = 0;
    SpawnRecord *entry = list;

    for (;; entry = &list[++i]) {
        if (entry->flags == 0xFF) {
            break;
        }
        /* Scoping the child after the sentinel check keeps the pool flag reload. */
        {
            Obj *child;

            if (entry->flags & 0x80) {
                child = Actor_AllocProp();
                if (!child) {
                    continue;
                }
                child->active = 1;
                child->type = OBJ_PROP_UNUSED_1A;
                child->drawMode = 0x10;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
            } else {
                child = Actor_AllocEnemy();
                if (!child) {
                    continue;
                }
                child->active = 3;
                child->type = OBJ_ENEMY_OVERLAY_DISPATCH;
                child->drawMode = 0;
                child->dirFlags = entry->facing;
                child->subtype = entry->subtype;
                child->variant = entry->objVariant;
                child->x.h.i = entry->x;
                child->y.h.i = entry->y;
                child->z.h.i = entry->z;
                child->animSelect = entry->variant;
                child->workB = entry->workB;
                child->workC = entry->workC;
                child->animIndex = entry->animIndex;
                child->animStartFrame = entry->animStartFrame;
                child->limitX = entry->limitX;
                child->limitY = entry->limitY;
                child->parent = obj;
            }
        }
    }
}

/* Return immediately. */
void x16_Nop3(void) {
}

/* Set the object's state to 3. */
void x16_ObjClose3(Obj *obj) {
    obj->state = 3;
}

/* Initialize the object, advance its state or release it. */
void x16_InitObjAdvanceStateRelease2(Obj *obj) {
    switch (obj->state) {
    case 0:
        x16_SpawnList2(obj);
        obj->state++;
        break;
    case 1:
        break;
    case 2:
        obj->state = 3;
        break;
    case 3:
        ObjPool10_Free((s32 *)obj);
        break;
    }
}
