#include "common.h"
#include "info.h"

/* Third source file of the info overlay: its rodata starts a new object at
 * 0x800E750C (jtbl_800E750C). The text boundary is provisional: the file
 * starts after info_MapCopyLayer, at or before info_MapResolveSlope. */

extern SAnimSet info_actorAnimSets[];
extern u8 *info_mapCellFlags;
void info_SpawnChild19(Obj *obj, u8 type);
void info_SpawnChild19Sub3(Obj *obj);
void info_UpdateDirAnim(Obj *obj);
void info_PushOutOfCell(Obj *obj, s16 x, s16 y, s16 flags);
void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);
void info_PlayerRectTriggerCheck(Obj *obj);
extern u16 LoadClut(void *clut, s32 x, s32 y);
extern Obj **sp_ObjList2;

/* Resolve a map cell, retrying type 9 at the neighboring sample. */
s32 info_MapResolveSlope(Obj *obj, s32 x, s32 y, s32 angle) {
    s16 px = x, py = y;
    s16 flags = angle;
    s32 flag;
    s16 line;
    u8 type;
    u16 *width;
    s32 row;
    /* The first cell stays in v1 for the switch. */
    register s32 initial __asm__("v1");

    flag = obj->active & 4;
    if (flag) {
        return flag;
    }
    row = (py - 0x30) >> 3;
#ifdef VERSION_EU
    width = (u16 *)((u8 *)&g_MapView + 0xC);
#else
    width = &g_MapView.w;
#endif
    {
        s16 index = (((s16)x + 0x80) >> 3) + row * *width;
        initial = info_mapCellFlags[index] & 0x7F;
    }
    type = initial;
    if (!type) {
        return 0;
    }
    if (type == 9) {
        /* Keep the second coordinate and lookup in v0, apart from the saved low bits. */
        register s32 sample __asm__("v0");

        info_PushOutOfCell(obj, x, y, angle);
        py = sp_ProjZ;
        sample = sp_ProjXY;
        px = sample;
        sample = (s32)((u32)sample << 16) >> 16;
        sample = info_mapCellFlags[(s16)(((sample + 0x80) >> 3) + ((py - 0x30) >> 3) * *width)] & 0x7F;
        type = sample;
        if (!sample) {
            return 0;
        }
    }
    px &= 7;
    py &= 7;
    switch (type) {
    case 1:
        line = ~px & 7;
        if (py < line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 2:
        line = ~px & 7;
        if (py > line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 3:
        if (py > px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 4:
        if (py < px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 5:
        obj->x.h.i -= px;
        break;
    case 6:
        obj->y.h.i -= py;
        break;
    case 7:
        obj->x.h.i += 7 - px;
        break;
    case 8:
        obj->y.h.i += 7 - py;
        break;
    }
    return 1;
}

/* Sets unk68 if the map cell at (x, y) has flag 0x80. */
void info_MapCellFlag(Obj *obj, s16 x, s16 y) {
    if (!(obj->active & 4)) {
#ifdef VERSION_EU
        s32 row = ((y - 0x30) >> 3) * *(u16 *)((u8 *)&g_MapView + 0xC);
#else
        s32 row = ((y - 0x30) >> 3) * g_MapView.w;
#endif
        obj->onFlaggedCell = 0;
        if (info_mapCellFlags[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->onFlaggedCell = 1;
        }
    }
}

/* Starts the object's stored animation (unk74, frame unk76) from its set. */
void info_ObjStartStoredAnim(Obj *obj) {
    obj->anim = info_actorAnimSets[obj->subtype].anims[obj->animIndex];
    Anim_Step(obj, obj->animStartFrame);
}

/* Thin wrapper around Anim_Tick. */
void info_AnimTickWrap(Obj *obj) {
    Anim_Tick(obj);
}

/* Animates, then calls info_MapResolveSlope with the object's x, y and 2*unk2E. */
void info_AnimAndResolveSlope(Obj *obj) {
    Anim_Tick(obj);
    info_MapResolveSlope(obj, obj->xRef->h.i, ((s16 *)&obj->y)[1], obj->dirFlags * 2);
}

/* Sub-state: clear velocities once, then animate (unless paused) and count
   down the timer, resetting the sub-state when it expires. */
void info_SubstateClearVelTimer(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->substate2++;
    case 1:
        if (g_GameState.eventLock == 0) {
            Anim_Tick(obj);
            if (--obj->timer == 0) {
                obj->scriptControl = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        break;
    }
}


/* Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C)
   unless the target direction byte unk69 says to stop, track the map cell,
   and count down the timer.  */
void info_SubstateAnimTimerA(Obj *obj) {
    u8 s = obj->substate2;
    u16 a;

    switch (s) {
    case 0:
        obj->substate2 = s + 1;
    case 1:
        if (g_GameState.eventLock == 0) {
            Anim_Tick(obj);
            a = obj->dirFlags;
            if (obj->hitFlag != a + 1) {
                *(s32 *)obj->xRef += Math_CosScale2((s16)(a << 6), obj->velX2) << 8;
                obj->y.w += Math_SinTableScale((s16)(a << 6), obj->velX2) << 8;
                info_MapResolveSlope(obj, obj->xRef->h.i, ((s16 *)&obj->y)[1], obj->dirFlags * 2);
            } else {
                obj->hitFlag = 0;
            }
            if (--obj->timer == 0) {
                obj->scriptControl = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        break;
    }
}


/* Sub-state 0: spawn an effect (Text_CreateWithArg) 0x40 above the object; then
   animate until the timer runs out and reset. */
void info_SubstateSpawnTextTimer(Obj *obj) {
    SPos pos;

    switch (obj->substate2) {
    case 0:
        pos = *(SPos *)&obj->x;
        pos.y -= 0x40;
        obj->parent = Text_CreateWithArg(obj->health, obj->displayHealth, &pos, obj->timer);
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(obj);
        if (--obj->timer == 0) {
            g_GameState.inputLocked = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}


/* Waits for the parent (unk90) to reach state 2, then closes it and clears
   the pause/event flags. */
void info_WaitParentClose(Obj *obj) {
    Obj *p;
    u8 s = obj->substate2;
    u8 unused[16];

    switch (s) {
    case 0:
        obj->substate2 = s + 1;
    case 1:
        Anim_Tick(obj);
        p = obj->parent;
        if (p->state == 2) {
            p->state = 3;
            g_GameState.eventLock = 0;
            g_GameState.inputLocked = 0;
            g_Player.actionId = 0;
            if (!(obj->animIndex & 0x80)) {
                g_Player.substate = 0;
                g_Player.substate2 = 0;
            }
            obj->onFlaggedCell = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C)
   unless the target direction byte unk69 says to stop, track the map cell,
   and count down the timer. (Identical to info_SubstateAnimTimerA.) */
void info_SubstateAnimTimerB(Obj *obj) {
    u8 s = obj->substate2;
    u16 a;

    switch (s) {
    case 0:
        obj->substate2 = s + 1;
    case 1:
        if (g_GameState.eventLock == 0) {
            Anim_Tick(obj);
            a = obj->dirFlags;
            if (obj->hitFlag != a + 1) {
                *(s32 *)obj->xRef += Math_CosScale2((s16)(a << 6), obj->velX2) << 8;
                obj->y.w += Math_SinTableScale((s16)(a << 6), obj->velX2) << 8;
                info_MapResolveSlope(obj, obj->xRef->h.i, ((s16 *)&obj->y)[1], obj->dirFlags * 2);
            } else {
                obj->hitFlag = 0;
            }
            if (--obj->timer == 0) {
                obj->scriptControl = 0;
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        break;
    }
}

/* Clears byte 1. */
void info_ClearInView(Obj *obj) {
    obj->inView = 0;
}

/* Move along the current direction and stop at the selected axis limit. */
void info_MoveUntilAxisLimit(Obj *obj) {
    u16 direction;

    switch (obj->substate2) {
    case 0:
        obj->velX2 = 256;
        obj->substate2++;
        /* fall through */
    case 1:
        if (g_GameState.eventLock == 0) {
            Anim_Tick(obj);
            direction = obj->dirFlags;
            if (obj->hitFlag != direction + 1) {
                obj->xRef->w += Math_CosScale2((s16)(direction << 6), obj->velX2) << 8;
                obj->y.w += Math_SinTableScale((s16)(direction << 6), obj->velX2) << 8;
                info_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, obj->dirFlags * 2);
            } else {
                obj->hitFlag = 0;
            }
            switch (obj->dirFlags & 3) {
            case 0:
                if (obj->xRef->h.i > obj->rotX) {
                    obj->xRef->h.i = obj->rotX;
                    obj->scriptControl = 0;
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                break;
            case 1:
                if (obj->y.h.i < obj->rotY) {
                    obj->y.h.i = obj->rotY;
                    obj->scriptControl = 0;
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                break;
            case 2:
                if (obj->xRef->h.i < obj->rotX) {
                    obj->xRef->h.i = obj->rotX;
                    obj->scriptControl = 0;
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                break;
            case 3:
                if (obj->y.h.i > obj->rotY) {
                    obj->y.h.i = obj->rotY;
                    obj->scriptControl = 0;
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                break;
            }
        }
        break;
    }
}

/* Run the actor's update: in the scene where g_PlayerControlMode is 3, an actor
   lit by unk6B only gets ObjList2_Push and becomes visible (unk1);
   elsewhere Obj_DispatchIfVisible. */
#define INFO_UPDATE(obj)                    \
    if (g_PlayerControlMode == 3) {                  \
        if ((obj)->brightness != 0) {            \
            ObjList2_Push(obj);             \
            (obj)->inView = 1;                \
        }                                   \
    } else {                                \
        Obj_DispatchIfVisible(obj);                 \
    }

/* NPC task by mode unk5: 0 animate, 1 timed animation, 2 walk
   (info_SubstateAnimTimerA), 3 spawn an effect and wait, 4 wait for the dialogue
   object to close, 5 walk (info_SubstateAnimTimerB), 6 hide, 9 animate and track
   the map cell. Modes 1, 3 and 4 return to mode 0 when done. */
void info_ObjModeUpdate(Obj *obj) {
    SPos pos;

    switch (obj->substate) {
    case 0:
        INFO_UPDATE(obj);
        if (obj->inView != 0) {
            Anim_Tick(obj);
        }
        break;
    case 1:
        INFO_UPDATE(obj);
        if (obj->inView == 0) {
            break;
        }
        switch (obj->substate2) {
        case 0:
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->velX = 0;
            obj->velY = 0;
            obj->substate2++;
        case 1:
            if (g_GameState.eventLock == 0) {
                Anim_Tick(obj);
                if (--obj->timer == 0) {
                    obj->scriptControl = 0;
                    goto reset;
                }
            }
            break;
        }
        break;
    case 2:
        INFO_UPDATE(obj);
        if (obj->inView != 0) {
            info_SubstateAnimTimerA(obj);
        }
        break;
    case 3:
        INFO_UPDATE(obj);
        if (obj->inView == 0) {
            break;
        }
        switch (obj->substate2) {
        case 0:
            pos = *(SPos *)&obj->x;
            pos.y -= 0x40;
            obj->parent = Text_CreateWithArg(obj->health, obj->displayHealth, &pos, obj->timer);
            obj->substate2++;
            break;
        case 1:
            Anim_Tick(obj);
            if (--obj->timer == 0) {
                g_GameState.inputLocked = 0;
                obj->scriptControl = 0;
                goto reset;
            }
            break;
        }
        break;
    case 4: {
        u8 s;

        INFO_UPDATE(obj);
        if (obj->inView == 0) {
            break;
        }
        s = obj->substate2;
        switch (s) {
        case 0:
            obj->substate2 = s + 1;
        case 1:
            Anim_Tick(obj);
            if (obj->parent->state == 2) {
                obj->parent->state = 3;
                g_GameState.eventLock = 0;
                g_GameState.inputLocked = 0;
                g_Player.actionId = 0;
                if (!(obj->animIndex & 0x80)) {
                    g_Player.substate = 0;
                    g_Player.substate2 = 0;
                }
                obj->onFlaggedCell = 0;
                obj->scriptControl = 0;
            reset:
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        }
        break;
    }
    case 5:
        if (g_PlayerControlMode == 3 && obj->brightness != 0) {
            ObjList2_Push(obj);
            obj->inView = 1;
        }
        info_SubstateAnimTimerB(obj);
        break;
    case 6:
        obj->inView = 0;
        if (g_PlayerControlMode == 3 && g_PlayerBrightness != 1 && obj->brightness != 0) {
            ObjList2_Push(obj);
            obj->inView = 1;
        }
        break;
    case 9:
        INFO_UPDATE(obj);
        if (obj->inView != 0) {
            Anim_Tick(obj);
            info_MapResolveSlope(obj, obj->xRef->h.i, obj->y.h.i, obj->dirFlags * 2);
        }
        break;
    }
}

extern SBoxAttr info_objBoxes[];

/* Load the subtype attributes, start its animation and update the object. */
void info_ObjInitAndUpdate(Obj *obj) {
    s32 frame = obj->animStartFrame;
    u8 state, flags;

    obj->boxHalfW = info_objBoxes[obj->subtype].box[0];
    obj->boxW = info_objBoxes[obj->subtype].box[1];
    obj->boxHalfH = info_objBoxes[obj->subtype].box[2];
    obj->boxH = info_objBoxes[obj->subtype].box[3];
    obj->tpage = info_objBoxes[obj->subtype].tpage;
    obj->model = sp_TexSlots[info_objBoxes[obj->subtype].idx];
    obj->anim = info_objBoxes[obj->subtype].anims[obj->animIndex];
    Anim_Step(obj, frame);
    state = obj->state + 1;
    obj->clut = 0x7809;
    flags = obj->dispatchList | 0x80;
    obj->rot = 0;
    obj->renderFlags = 0;
    obj->dispatchList = flags;
    obj->state = state;
    Obj_DispatchIfVisible(obj);
}

/* Object init from box/type table info_objBoxes with its first animation. */
void info_ObjInitFromTable(Obj *obj) {
    obj->boxHalfW = info_objBoxes[obj->subtype].box[0];
    obj->boxW = info_objBoxes[obj->subtype].box[1];
    obj->boxHalfH = info_objBoxes[obj->subtype].box[2];
    obj->boxH = info_objBoxes[obj->subtype].box[3];
    obj->tpage = info_objBoxes[obj->subtype].tpage;
    obj->model = sp_TexSlots[info_objBoxes[obj->subtype].idx];
    obj->anim = info_objBoxes[obj->subtype].anims[0];
    Anim_ReloadCountdown(obj);
    obj->state++;
}


/* Follow the parent for a single update. */
void info_FollowParentOnce(Obj *obj) {
    Obj *p;

    Obj_DispatchIfVisible(obj);
    p = obj->parent;
    obj->x = p->x;
    if (g_GameState.lockMode != 3) {
        obj->y = p->y;
    }
    obj->z = p->z;
    if (p->dispatchList == 0) {
        obj->inView = 1;
    } else {
        obj->inView = p->inView;
    }
    obj->depth = 0x10;
}

extern u8 g_InfoCarriedItemState, g_InfoCarriedItemReady;

/* Probably: carried item. Unless g_InfoCarriedItemState is 5, place the object at the
   player's hands for the facing in g_PlayerDirFlags & 7 (animation 0xD2 or 0xD3,
   facing 0 or 2, offset 4 left or right), one layer in front of the player
   or two behind; release it (state 3) while g_PlayerControlMode is 3 or the first
   time g_InfoCarriedItemReady is 1. */
void info_ObjProgressUpdate(Obj *obj) {
    Obj_DispatchIfVisible(obj);
    if (g_InfoCarriedItemState == 5) {
        return;
    }
    switch (g_PlayerDirFlags & 7) {
    case 0:
        obj->dirFlags = 0;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD2];
        obj->x.h.i = g_Player.x.h.i - 4;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth + 1;
        break;
    case 1:
        obj->dirFlags = 0;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD3];
        obj->x.h.i = g_Player.x.h.i - 4;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth - 2;
        break;
    case 2:
        obj->dirFlags = 0;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD3];
        obj->x.h.i = g_Player.x.h.i;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth - 2;
        break;
    case 3:
        obj->dirFlags = 2;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD3];
        obj->x.h.i = g_Player.x.h.i + 4;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth - 2;
        break;
    case 4:
        obj->dirFlags = 2;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD2];
        obj->x.h.i = g_Player.x.h.i + 4;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth + 1;
        break;
    case 5:
        obj->dirFlags = 2;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD3];
        obj->x.h.i = g_Player.x.h.i + 4;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth + 1;
        break;
    case 6:
        obj->dirFlags = 0;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD3];
        obj->x.h.i = g_Player.x.h.i;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth + 1;
        break;
    case 7:
        obj->dirFlags = 0;
        obj->anim = info_actorAnimSets[obj->subtype].anims[0xD3];
        obj->x.h.i = g_Player.x.h.i - 4;
        obj->y.h.i = g_Player.y.h.i - 0x10;
        obj->depth = g_Player.depth + 1;
        break;
    }
    Anim_ReloadCountdown(obj);
    /* The pointer-cast store keeps the g_PlayerControlMode load after it. */
    *(s32 *)((u8 *)obj + 0x18) = g_Player.z.w;
    obj->depthLayer = 3;
    if (g_PlayerControlMode == 3) {
        obj->state = 3;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
    }
    if (g_InfoCarriedItemReady == 1) {
        g_InfoCarriedItemReady = 2;
        obj->state = 3;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->substate3 = 0;
    }
}

void info_ObjModeUpdate(Obj *obj);
void info_ObjProgressUpdate(Obj *obj);

/* Dispatch initialization and updates by subtype and release in state 3. */
void info_ObjDispatchSubtype(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (obj->subtype == 1 || obj->subtype == 3) {
            info_ObjInitFromTable(obj);
        } else {
            info_ObjInitAndUpdate(obj);
        }
        break;
    case 1:
        switch (obj->subtype) {
        case 1:
            {
                Obj *p;

                Obj_DispatchIfVisible(obj);
                p = obj->parent;
                obj->x = p->x;
                if (g_GameState.lockMode != 3) {
                    obj->y = p->y;
                }
                obj->z = p->z;
                if (p->dispatchList == 0) {
                    obj->inView = 1;
                } else {
                    obj->inView = p->inView;
                }
                obj->depth = 0x10;
            }
            break;
        case 3:
            info_ObjProgressUpdate(obj);
            break;
        default:
            info_ObjModeUpdate(obj);
            break;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        break;
    case 3:
        obj->inView = 1;
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawns a type-0x19 child of sub-type `type` linked both ways
   (child->unk90 = obj, obj->unk94 = child). */
void info_SpawnChild19(Obj *obj, u8 type) {
    Obj *c = Actor_AllocEnemy();

    if (c != NULL) {
        c->active = 2;
        c->type = OBJ_ENEMY_INFO_SUBTYPE;
        c->boxHalfW = 1;
        c->boxW = 2;
        c->boxHalfH = 1;
        c->boxH = 2;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->tpage = 0xF;
        c->subtype = type;
        c->renderFlags = 0x80;
        c->drawMode = 0;
        c->depth = obj->depth + 1;
        c->depthLayer = 1;
        c->parent = obj;
        obj->child = c;
        c->state = 0;
        c->substate = 0;
        c->substate2 = 0;
    }
}

/* Spawns a type-0x19 (sub-type 3) object at this object's position. */
void info_SpawnChild19Sub3(Obj *obj) {
    Obj *c = Actor_AllocEnemy();

    if (c != NULL) {
        c->active = 2;
        c->type = OBJ_ENEMY_INFO_SUBTYPE;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->subtype = 3;
        c->state = 0;
        c->substate = 0;
        c->substate2 = 0;
    }
}

extern void *info_actorAnims[];
extern s16 info_variantKeyTypes[];

/* Start the animation and process the object's progress trigger. */
void info_NpcProgressTrigger(Obj *obj) {
    s32 ready;

    switch (obj->substate2) {
    case 0:
        obj->anim = info_actorAnims[0];
        Anim_ReloadCountdown(obj);
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        if (obj->onFlaggedCell) {
            switch (info_variantKeyTypes[obj->variant]) {
            case 0:
                ready = g_Inv100YearOldKey != 0;
                break;
            case 1:
                ready = g_Inv1000YearOldKey != 0;
                break;
            case 2:
                ready = g_Inv10000YearOldKey != 0;
                break;
            case 3:
                ready = g_InvMillionYearOldKey != 0;
                break;
            default:
                Text_AllocObject(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                g_InfoType25Disabled[obj->variant] = 2;
                Inventory_Add(7, 1, 1);
                obj->substate = 2;
                obj->substate2 = 0;
            }
            g_PlayerActionId = 0;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
        }
        obj->onFlaggedCell = 0;
        break;
    }
}

typedef struct {
    s16 enabled, x, y, w, h, unkA;
} InfoRegion;

extern InfoRegion info_regions[];
extern void *info_actorDefaultAnim;

/* Update the interaction flags from the player position and record contact. */
void info_NpcCheckPlayerContact(Obj *obj) {
    InfoRegion *region;

    Obj_DispatchIfVisible(obj);
    region = &info_regions[obj->variant];
    obj->inView = 0;
    obj->brightness = 0;
    if (region->enabled) {
        /* Keep the coordinate and its unsigned region offset in separate registers. */
        s16 coord = g_PlayerXRef[1];
        u16 delta = coord - region->x;

        if (delta < region->w) {
            coord = g_PlayerY;
            delta = coord - region->y;
            if (delta < region->h) {
                obj->brightness = 1;
                obj->inView = 1;
            }
        }
    } else {
        obj->brightness = obj->inView = g_PlayerBrightness != 0;
    }

    switch (obj->substate) {
    case 0:
        info_NpcProgressTrigger(obj);
        break;
    case 1: {
        u8 step = obj->substate2;

        switch (step) {
        case 0:
            obj->substate2 = step + 1;
            /* fall through */
        case 1:
            obj->anim = info_actorDefaultAnim;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
            obj->onFlaggedCell = 0;
            /* fall through */
        case 2:
            obj->child->inView = obj->inView;
            if (obj->onFlaggedCell) {
                g_InfoType25Disabled[obj->variant] = 2;
            }
            obj->onFlaggedCell = 0;
            break;
        }
        break;
    }
    case 2:
        if (obj->substate2 == 0) {
            obj->anim = info_actorDefaultAnim;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    }

    if (g_PlayerControlMode == 3) {
        if (g_PlayerBrightness != 1 && g_PlayerXRef[1] > 40) {
            obj->brightness = 0x80;
            obj->inView = 1;
        } else {
            obj->brightness = 0;
            obj->inView = 0;
        }
    }
}


/* Initialize the interaction from saved progress and update its animation. */
void info_NpcInitFromProgress(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u32 model;
        void *animation;

        obj->tpage = 15;
        model = sp_StageModels[0];
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 13;
        obj->renderFlags = 0;
        obj->boxH = 29;
        obj->depth = 0;
        obj->model = model;
        animation = info_actorAnims[0];
        obj->anim = animation;
        Anim_ReloadCountdown(obj);
        obj->state = 1;
        obj->substate = g_InfoType25Disabled[obj->variant];
        obj->substate2 = 0;
        break;
    }
    case 1:
        info_NpcCheckPlayerContact(obj);
        break;
    case 2:
        if (obj->substate2 == 0) {
            obj->anim = info_actorDefaultAnim;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}


/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void info_NpcDialogueUpdate(Obj *obj) {
    s32 state = obj->substate2;

    obj->inView = g_PlayerBrightness != 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->onFlaggedCell) {
            s32 mode = g_PlayerHitFlag;

            if (mode == 2 && (g_PlayerDirFlags & 7) == mode) {
                *(Obj *volatile *)&obj->parent = Text_CreateAtPos(1, 1, 160, 140);
                g_PlayerControlMode = 2;
                g_EventLocked = 1;
                g_InputLocked = 1;
                g_PlayerState = 4;
                sp_FadeLevel = 0;
                g_PlayerStatusFlags = 0;
                g_PlayerSubstate = 6;
                g_PlayerSubstate2 = 0;
                obj->substate2++;
                started = 1;
            }
            if (started == 0) {
                obj->substate2 = 2;
            }
        }
        obj->hitFlag = 0;
        obj->onFlaggedCell = 0;
        break;
    }
    case 1: {
        Obj *text = obj->parent;
        u8 textState = text->state;

        if (textState >= 2) {
            text->state = textState + 1;
            obj->substate2++;
        }
        break;
    }
    case 2:
        g_EventLocked = 0;
        g_InputLocked = 0;
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        g_PlayerState = 1;
        g_PlayerSubstate = 0;
        g_PlayerSubstate2 = 0;
        sp_FadeLevel = 0;
        g_PlayerStatusFlags = 0;
        obj->substate2 = 0;
        break;
    }
}

extern void *g_InfoNpcAnimTable[];

/* Initialize the object animation and dispatch the timed interaction. */
void info_NpcTask(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        /* Keep the attribute and animation argument in the retail registers. */
        register s32 attribute __asm__("$2") = 0x15;
        register Obj *receiver __asm__("$4") = obj;

        *(volatile s16 *)&obj->tpage = attribute;
        model = sp_CommonEffectModel;
        obj->boxHalfW = 4;
        obj->boxW = 8;
        obj->boxHalfH = 8;
        obj->renderFlags = 0;
        obj->depth = -11;
        animation = g_InfoNpcAnimTable[0];
        obj->boxH = 32;
        obj->model = model;
        obj->anim = animation;
        Anim_ReloadCountdown(receiver);
        obj->onFlaggedCell = 0;
        obj->hitFlag = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        info_NpcDialogueUpdate(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
