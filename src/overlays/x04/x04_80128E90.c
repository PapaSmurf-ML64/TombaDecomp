#include "common.h"

extern SAnimSet x04_animsC[];

/* Start the contact event, wait for its helper and restore the player. */
void x04_StartContactEventWaitHelper(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = obj->onFlaggedCell & 1;
        g_GameState.inputLocked = 1;
        g_GameState.eventLock = 1;
        obj->substate2++;
        break;
    case 1:
#ifdef VERSION_JP
        g_GameState.hudHidden = 1;
#endif
        pos = *(SPos *)&obj->x;
        /* Store the helper before reading the subtype for the animation. */
        ((volatile Obj *)obj)->parent = Text_CreateDefault(2, 1, &pos);
        obj->anim = x04_animsC[((volatile Obj *)obj)->subtype].anims[3];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->anim = x04_animsC[obj->subtype].anims[0];
            Anim_Step(obj, 0);
            obj->substate2 = 15;
            if (!g_EvPaintingOfBigKey) {
                obj->substate2 = 3;
                obj->timer = 200;
                Audio_StartUncachedEntry(0x38, 0, 0);
            }
        }
        break;
    case 3:
        if (!--obj->timer) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        g_Player.state = 1;
        g_GameState.inputLocked = 0;
        g_GameState.eventLock = 0;
        g_GameState.hudHidden = 0;
        g_Player.moveSpeed = 0;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = 1;
        obj->onFlaggedCell = 0;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Move toward the target coordinates and clear the flag after both axes stop. */
void x04_MoveTowardTargetCoordsClear(Obj *obj) {
    if (*(s32 *)&obj->velX != 0) {
        if (obj->velX != 0) {
            if (obj->xRef->h.i < obj->velX2) {
                if (obj->xRef->h.i + obj->velX >= obj->velX2) {
                    obj->xRef->h.i = obj->velX2;
                    obj->velX = 0;
                } else {
                    obj->xRef->h.i += obj->velX;
                }
            } else if (obj->xRef->h.i - obj->velX <= obj->velX2) {
                obj->xRef->h.i = obj->velX2;
                obj->velX = 0;
            } else {
                obj->xRef->h.i -= obj->velX;
            }
        }
        if (obj->velY != 0) {
            if (obj->y.h.i - obj->velY <= obj->velY2) {
                obj->y.h.i = obj->velY2;
                obj->velY = 0;
            } else {
                obj->y.h.i -= obj->velY;
            }
        }
        if (obj->xRef2->h.i < 28) {
            obj->xRef2->h.i += 2;
        }
        if (*(s32 *)&obj->velX == 0) {
            g_X04EventFlagA = 0;
        }
    }
}

/* Dispatch the subtype update, waiting for the trigger in subtype zero. */
void x04_DispatchSubtypeUpdateWaitingTrigger(Obj *obj) {
    switch (obj->subtype) {
    case 0:
        switch (obj->substate) {
        case 0:
            if (obj->onFlaggedCell) {
                obj->substate++;
            }
            break;
        case 1:
            x04_StartContactEventWaitHelper(obj);
            break;
        case 3:
            Anim_Tick(obj);
            break;
        }
        break;
    case 1:
        x04_MoveTowardTargetCoordsClear(obj);
        break;
    }
}

extern SBoxAttr x04_objBoxesC[];

/* Initialize the object from its subtype and brightness-selected animation. */
void x04_InitObjSubtypeBrightnessAnim(Obj *obj) {
    obj->boxHalfW = x04_objBoxesC[obj->subtype].box[0];
    obj->boxW = x04_objBoxesC[obj->subtype].box[1];
    obj->boxHalfH = x04_objBoxesC[obj->subtype].box[2];
    obj->boxH = x04_objBoxesC[obj->subtype].box[3];
    obj->tpage = x04_objBoxesC[obj->subtype].tpage;
    obj->model = sp_TexSlots[x04_objBoxesC[obj->subtype].idx];
    obj->anim = x04_objBoxesC[obj->subtype].anims[obj->brightness];
    Anim_ReloadCountdown(obj);
    obj->drawMode = 2;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Initialize the object, update its animation and subtype, then release it. */
void x04_InitObjUpdateAnimSubtype(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_InitObjSubtypeBrightnessAnim(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            switch (obj->substate) {
            case 0:
                if (obj->onFlaggedCell) {
                    obj->substate++;
                }
                break;
            case 1:
                x04_StartContactEventWaitHelper(obj);
                break;
            case 3:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            x04_MoveTowardTargetCoordsClear(obj);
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

extern SAnimSet x04_animsD[];

/* Select the animation and starting frame from the third table. */
void x04_SelectAnimStartingFrameTbl(Obj *obj, s16 anim, s16 frame) {
    obj->anim = x04_animsD[obj->subtype].anims[anim];
    Anim_Step(obj, frame);
}

extern u8 g_X04FlaggedCellCleared;
extern s16 sp_ObjList2Count;

/* Advance the substate or clear the trigger when the scratch count is too high. */
void x04_AdvanceSubstateClearTriggerScratch(Obj *obj) {
    if (g_X04FlaggedCellCleared == 0 && obj->onFlaggedCell != 0) {
        if (sp_ObjList2Count < 2) {
            obj->substate++;
            obj->substate2 = 0;
        } else {
            obj->onFlaggedCell = 0;
        }
    }
}

/* Move past the trigger, guide the player to x = 160 and run event 0x36. */
void x04_MovePastTriggerGuidePlayer(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        g_Player.state = 5;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        obj->dirFlags = obj->onFlaggedCell & 1;
        g_GameState.inputLocked = 1;
        obj->substate2++;
        break;
    case 1:
        pos = *(SPos *)&obj->x;
        obj->parent = Text_CreateDefault(2, 0, &pos);
        obj->anim = x04_animsD[obj->subtype].anims[3];
        Anim_Step(obj, 0);
        obj->substate2++;
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->active = 4;
            obj->dirFlags = 1;
            obj->velX = 1;
            obj->brightness = 0;
            obj->anim = x04_animsD[obj->subtype].anims[2];
            Anim_Step(obj, 0);
            obj->substate2++;
        }
        break;
    case 3:
        if (!obj->inView) {
            g_GameState.hudHidden = 0;
            g_Player.state = 5;
            g_Player.substate = 100;
            g_Player.substate2 = 0;
            common_SetHudAnimAndLatch(&g_Player, 2, 0);
            g_PlayerDirFlags = 1;
            obj->substate2++;
        } else {
            obj->xRef->h.i -= obj->velX;
            if (!obj->brightness && obj->xRef->h.i < 160) {
                obj->brightness = 1;
                g_X04EventFlagA = 1;
            }
        }
        break;
    case 4:
        g_Player.xRef->h.i--;
        if (g_Player.xRef->h.i < 160) {
            g_Player.xRef->h.i = 160;
            common_SetHudAnimAndLatch(&g_Player, 0, 0);
            g_Player.state = 5;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            pos.x = 160;
            pos.y = -68;
            pos.z = 0;
            Obj_SpawnVelMode0(0x36, 0, (s32)&pos);
            obj->timer = 120;
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer <= 0) {
            obj->substate2 = 15;
        }
        break;
    case 15:
        g_Player.state = 1;
        g_X04FlaggedCellCleared = 1;
        g_Player.substate = 0;
        g_Player.substate2 = 0;
        g_GameState.inputLocked = 0;
        g_GameState.hudHidden = 0;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
}

/* Advance animation and handle the trigger or active substate. */
void x04_AdvanceAnimHandleTriggerSubstate(Obj *obj) {
    Anim_Tick(obj);
    switch (obj->substate) {
    case 0:
        if (g_X04FlaggedCellCleared == 0 && obj->onFlaggedCell != 0) {
            if (sp_ObjList2Count < 2) {
                obj->substate++;
                obj->substate2 = 0;
            } else {
                obj->onFlaggedCell = 0;
            }
        }
        break;
    case 1:
        x04_MovePastTriggerGuidePlayer(obj);
        break;
    case 3:
        Anim_Tick(obj);
        break;
    }
}

extern SBoxAttr x04_objBoxesD[];

/* Initialize the object when the progress flag is clear. */
void x04_InitObjProgFlagClear(Obj *obj) {
    u8 flags, state, layer;

    if (g_X04FlaggedCellCleared != 0) {
        return;
    }
    obj->boxHalfW = x04_objBoxesD[obj->subtype].box[0];
    obj->boxW = x04_objBoxesD[obj->subtype].box[1];
    obj->boxHalfH = x04_objBoxesD[obj->subtype].box[2];
    obj->boxH = x04_objBoxesD[obj->subtype].box[3];
    obj->tpage = x04_objBoxesD[obj->subtype].tpage;
    obj->model = sp_TexSlots[x04_objBoxesD[obj->subtype].idx];
    obj->anim = x04_objBoxesD[obj->subtype].anims[obj->brightness];
    Anim_ReloadCountdown(obj);
    flags = obj->dispatchList;
    obj->drawMode = 2;
    state = obj->state;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->onFlaggedCell = 0;
    obj->dispatchList = flags | 0x80;
    layer = g_PlayerDepth;
    obj->state = state + 1;
    obj->depth = layer + 10;
}

/* Run the trigger object's initialization, active update and release. */
void x04_RunTriggerObjsInitializationUpdate(Obj *obj) {
    switch (obj->state) {
    case 0:
        x04_InitObjProgFlagClear(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        switch (obj->substate) {
        case 0:
            if (g_X04FlaggedCellCleared == 0 && obj->onFlaggedCell != 0) {
                if (sp_ObjList2Count < 2) {
                    obj->substate++;
                    obj->substate2 = 0;
                } else {
                    obj->onFlaggedCell = 0;
                }
            }
            break;
        case 1:
            x04_MovePastTriggerGuidePlayer(obj);
            break;
        case 3:
            Anim_Tick(obj);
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

extern void *x04_actorAnimA;

/* Follow the player, constrain movement at the area boundaries and run event 10. */
void x04_FollowPlayerConstrainMoveArea(Obj *obj) {
    /* Share the table and index but keep each frame load local. */
    s32 index;
    PlayerFrameOffset *base;
    PlayerFrameOffset *offset;
    s16 angle, dx, dy;

    obj->inView = g_Player.inView;
    /* Keep the positioning steps in each state so the offsets share registers. */
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        obj->dirFlags = g_Player.dirFlags & 1;
        obj->dispatchList |= 0x80;
        offset = g_PlayerFrameOffsets + g_PlayerFrameToPose[*(u16 *)g_Player.anim];

        obj->anim = x04_actorAnimA;
        if (obj->dirFlags & 1) {
            angle = g_Player.rot + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = g_Player.rot + offset->angle;
            angle &= 255;
        }
        dx = Math_CosScale(angle, offset->distance);
        dy = Math_SinScale(angle, offset->distance);
        g_Player.limitY = dy;
        obj->xRef->h.i = g_Player.xRef->h.i + dx;
        obj->y.h.i = g_Player.y.h.i + dy;
        obj->xRef2->h.i = g_Player.xRef2->h.i;
        obj->rot = g_Player.rot;
        obj->depth = g_Player.depth + offset->layer;
        if (g_GameState.paused) {
            break;
        }
        if (g_Player.xRef2->h.i == 360) {
            if (g_Player.xRef->h.i < 684) {
                g_Player.xRef->h.i = 684;
                {
                    Obj *player = &g_Player;

                    if (player->state == 1) {
                        g_GameState.eventLock = 1;
                        player->state = 5;
                        player->substate = 0;
                        player->substate2 = 0;
                        obj->substate2 = 1;
                    }
                }
            } else if (g_Player.slopeState && g_Player.xRef->h.i < 1500 &&
                       (u16)(g_Player.xRef->h.i - 688) > 64) {
                Obj *player = &g_Player;

                if (player->state == 1) {
                    g_GameState.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            }
        } else if (g_Player.xRef2->h.i == 450) {
            if (g_Player.xRef->h.i < 684) {
                g_Player.xRef->h.i = 684;
                {
                    Obj *player = &g_Player;

                    if (player->state == 1) {
                        g_GameState.eventLock = 1;
                        player->state = 5;
                        player->substate = 0;
                        player->substate2 = 0;
                        obj->substate2 = 1;
                    }
                }
            }
            if (g_Player.xRef->h.i > 752) {
                g_Player.xRef->h.i = 752;
                {
                    Obj *player = &g_Player;

                    if (player->state == 1) {
                        g_GameState.eventLock = 1;
                        player->state = 5;
                        player->substate = 0;
                        player->substate2 = 0;
                        obj->substate2 = 1;
                    }
                }
            }
        } else if (g_Player.xRef2->h.i == 540) {
            if (g_Player.slopeState == 1 && g_Player.substate != 22) {
                Obj *player = &g_Player;

                if (player->state == 1) {
                    g_GameState.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            } else {
                Obj *actor = &g_Player;

                if (actor->substate == 12 || actor->substate == 13 || actor->substate == 29) {
                    g_Player.xRef->h.i = 752;
                    {
                        Obj *player = &g_Player;

                        if (player->state == 1) {
                            g_GameState.eventLock = 1;
                            player->state = 5;
                            player->substate = 0;
                            player->substate2 = 0;
                            obj->substate2 = 1;
                        }
                    }
                } else if (g_Player.xRef->h.i > 752) {
                    g_Player.xRef->h.i = 752;
                    {
                        Obj *player = &g_Player;

                        if (player->state == 1) {
                            g_GameState.eventLock = 1;
                            player->state = 5;
                            player->substate = 0;
                            player->substate2 = 0;
                            obj->substate2 = 1;
                        }
                    }
                }
            }
        } else if (g_Player.xRef2->h.i == 1260) {
            if (g_Player.xRef->h.i > 1096) {
                g_Player.xRef->h.i = 1096;
            }
            if (g_Player.slopeState == 1 && g_Player.substate != 22) {
                Obj *player = &g_Player;

                if (player->state == 1) {
                    g_GameState.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            }
        } else if (g_Player.xRef2->h.i == 1350) {
            if (g_Player.slopeState == 1 && (u16)(g_Player.xRef->h.i - 560) < 200) {
                Obj *player = &g_Player;

                if (player->state == 1) {
                    g_GameState.eventLock = 1;
                    player->state = 5;
                    player->substate = 0;
                    player->substate2 = 0;
                    obj->substate2 = 1;
                }
            }
        }
        break;
    case 1:
        {
            s32 frame;

            do {
                frame = *(u16 *)g_Player.anim;
            } while (0);
            do {
                base = g_PlayerFrameOffsets;
            } while (0);
            index = g_PlayerFrameToPose[frame];
            index *= sizeof(PlayerFrameOffset);
            offset = (PlayerFrameOffset *)((u8 *)base + index);
        }
        if (offset->frame < 2 && !(Rand() & 3)) {
            offset->frame = Rand() & 1;
        }
        obj->anim = x04_actorAnimA;
        if (obj->dirFlags & 1) {
            angle = g_Player.rot + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = g_Player.rot + offset->angle;
            angle &= 255;
        }
        dx = Math_CosScale(angle, offset->distance);
        dy = Math_SinScale(angle, offset->distance);
        obj->xRef->h.i = g_Player.xRef->h.i + dx;
        obj->y.h.i = g_Player.y.h.i + dy;
        obj->xRef2->h.i = g_Player.xRef2->h.i;
        obj->rot = g_Player.rot;
        obj->depth = g_Player.depth + offset->layer;
        if (g_Player.hitFlag) {
            g_Player.active = 3;
#ifdef VERSION_JP
            obj->parent = Text_CreateAtPos(2, 9, 128, 108);
#else
            obj->parent = Text_CreateAtPos(2, 10, 128, 108);
#endif
            obj->substate2++;
        }
        break;
    case 2:
        {
            s32 frame;

            do {
                frame = *(u16 *)g_Player.anim;
            } while (0);
            do {
                base = g_PlayerFrameOffsets;
            } while (0);
            index = g_PlayerFrameToPose[frame];
            index *= sizeof(PlayerFrameOffset);
            offset = (PlayerFrameOffset *)((u8 *)base + index);
        }
        if (offset->frame < 2 && !(Rand() & 3)) {
            offset->frame = Rand() & 1;
        }
        obj->anim = x04_actorAnimA;
        if (obj->dirFlags & 1) {
            angle = g_Player.rot + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = g_Player.rot + offset->angle;
            angle &= 255;
        }
        dx = Math_CosScale(angle, offset->distance);
        dy = Math_SinScale(angle, offset->distance);
        obj->xRef->h.i = g_Player.xRef->h.i + dx;
        obj->y.h.i = g_Player.y.h.i + dy;
        obj->xRef2->h.i = g_Player.xRef2->h.i;
        obj->rot = g_Player.rot;
        obj->depth = g_Player.depth + offset->layer;
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_Player.inView = 1;
            if (g_Player.active == 3) {
                g_Player.active = 1;
            }
            g_GameState.eventLock = 0;
            g_GameState.hudHidden = 0;
            g_GameState.inputLocked = 0;
            g_Player.state = 1;
            g_Player.substate = 0;
            g_Player.substate2 = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Initialize the follower, update its animation or boundary event, then release it. */
void x04_InitFollowerUpdateAnimBound(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->tpage = 6;
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x04_actorAnimA;
        obj->dispatchList |= 0x80;
        Anim_ReloadCountdown(obj);
        obj->state = 2;
        obj->substate = 3;
        obj->substate2 = 0;
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj) && !obj->substate) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->substate = 1;
            break;
        case 1:
            Anim_Tick(obj);
            break;
        case 3:
            x04_FollowPlayerConstrainMoveArea(obj);
            break;
        case 4:
            if (!obj->inView) {
                obj->state = 3;
            }
            break;
        case 2:
            obj->state = 3;
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn the sprite at the player's position with the player's facing. */
void x04_SpawnAtPlayer(Obj *parent) {
    Obj *obj = Actor_AllocEnemy();

    if (obj != NULL) {
        u16 direction;
        void *animation;
        s32 model;

        obj->active = 1;
        obj->type = OBJ_ENEMY_X04_FOLLOWER;
        obj->x.w = g_Player.x.w;
        obj->y.w = g_Player.y.w;
        obj->z.w = g_Player.z.w;
        direction = g_Player.dirFlags;
        obj->tpage = 6;
        obj->subtype = 0;
        obj->variant = 0;
        obj->drawMode = 2;
        animation = x04_actorAnimA;
        obj->rot = 0;
        obj->dirFlags = direction & 1;
        model = sp_TexSlots[3];
        obj->anim = animation;
        obj->model = model;
        Anim_ReloadCountdown(obj);
    }
}
