#include "common.h"

extern u8 g_EvALostChild, g_InfoCarriedItemState, g_InvBrokenVase;

/* Turn onto a wall and switch to floor or ceiling movement at its end. */
void x01_TurnWallSwitchFloorCeil(Obj *obj) {
    s16 wallHit;
    s16 *data;
    s32 dx, dy, hit, target, angle;

    Anim_Tick(obj);
    data = (s16 *)&obj->animSelect;
    switch (obj->substate2) {
    case 0:
        if (data[1]) {
            if (!obj->slopeAngle) {
                obj->substate2 = 5;
            } else {
                obj->substate2++;
            }
        } else {
            if (!obj->slopeAngle) {
                obj->substate2++;
            } else {
                obj->substate2 = 5;
            }
        }
        break;
    case 1:
        if (obj->dirFlags & 1) {
            target = 192;
            angle = obj->rot - 2;
        } else {
            target = 64;
            angle = obj->rot + 2;
        }
        obj->rot = angle & 255;
        if (obj->rot == target) {
            obj->substate2++;
        }
        /* fall through */
    case 2:
        if (obj->rot & 128) {
            if (obj->dirFlags & 1) {
                dy = -256;
                obj->slopeAngle = 0;
            } else {
                dy = 256;
                obj->slopeAngle = 1;
            }
            dx = -768;
        } else {
            if (obj->dirFlags & 1) {
                dy = 256;
                obj->slopeAngle = 1;
            } else {
                dy = -256;
                obj->slopeAngle = 0;
            }
            dx = 768;
        }
        obj->y.w += dy << 8;
        obj->xRef->w += dx << 8;
        {
            s16 offset, side;

            if (*(s16 *)&obj->workA) {
                if (!obj->slopeAngle) {
                    if (obj->dirFlags & 1) {
                        offset = -16;
                        side = 1;
                    } else {
                        offset = 16;
                        side = 0;
                    }
                } else {
                    if (obj->dirFlags & 1) {
                        offset = 16;
                        side = 0;
                    } else {
                        offset = -16;
                        side = 1;
                    }
                }
            } else if (obj->rot & 128) {
                offset = -16;
                side = 1;
            } else {
                offset = 16;
                side = 0;
            }
            wallHit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, side);
        }
        if (!wallHit) {
            if (obj->slopeAngle & 1) {
                obj->timer = 16;
                obj->substate2 = 6;
            } else {
                obj->substate2 = 3;
            }
        } else if (obj->slopeAngle & 1) {
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + 16))) {
                data[1] = 0;
                obj->timer = 16;
                obj->substate2 = 4;
            }
        } else if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            data[1] = 1;
            obj->timer = 16;
            obj->substate2 = 4;
        }
        break;
    case 3:
        Obj_MoveXByCustomTable(obj, g_MoveTableBounceB);
        obj->y.w -= 0xC000;
        if (obj->dirFlags & 1) {
            obj->rot += 2;
        } else {
            obj->rot -= 2;
        }
        obj->rot &= 255;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + 16))) {
            hit = 1;
            obj->rotX = (-sp_GroundSlope * 4) & 255;
        } else {
            hit = 0;
        }
        if (hit) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->rot = obj->rotX;
        }
        break;
    case 4:
        if (data[1]) {
            obj->moveTable = g_MoveTableBounceD;
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            obj->y.w -= 0x10000;
            if (obj->dirFlags & 1) {
                obj->rot -= 4;
            } else {
                obj->rot += 4;
            }
            obj->rot &= 255;
            if (obj->timer) {
                obj->timer--;
            }
            if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
                obj->rotX = (-sp_GroundSlope * 4 + 128) & 255;
                if (!obj->timer || obj->rot == obj->rotX) {
                    obj->substate = 3;
                    obj->substate2 = 0;
                }
            } else if (!obj->timer) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
        } else {
            Obj_MoveXByCustomTable(obj, g_MoveTableBounceB);
            obj->y.w += 0xC000;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + 16))) {
                obj->rotX = (-sp_GroundSlope * 4) & 255;
            }
            if (obj->dirFlags & 1) {
                obj->rot = (obj->rot - 2) & 255;
                if (obj->rot == 128) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            } else {
                obj->rot = (obj->rot + 2) & 255;
                if (!obj->rot) {
                    obj->substate = 1;
                    obj->substate2 = 0;
                }
            }
        }
        break;
    case 5:
        if (obj->dirFlags & 1) {
            obj->rot += 2;
        } else {
            obj->rot -= 2;
        }
        obj->rot &= 255;
        if (data[1]) {
            obj->moveTable = g_MoveTableBounceB;
            Obj_MoveXByTable(obj, 1 - obj->dirFlags);
            obj->y.h.i--;
        } else {
            Obj_MoveXByCustomTable(obj, g_MoveTableBounceB);
            obj->y.h.i++;
        }
        {
            s16 offset, side;

            if (*(s16 *)&obj->workA) {
                if (!obj->slopeAngle) {
                    if (obj->dirFlags & 1) {
                        offset = -16;
                        side = 1;
                    } else {
                        offset = 16;
                        side = 0;
                    }
                } else {
                    if (obj->dirFlags & 1) {
                        offset = 16;
                        side = 0;
                    } else {
                        offset = -16;
                        side = 1;
                    }
                }
            } else if (obj->rot & 128) {
                offset = -16;
                side = 1;
            } else {
                offset = 16;
                side = 0;
            }
            wallHit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, side);
        }
        if (wallHit) {
            obj->substate2 = 2;
            if (data[1]) {
                data[1] = 0;
                if (obj->dirFlags & 1) {
                    obj->rot = 192;
                } else {
                    obj->rot = 64;
                }
            } else if (obj->dirFlags & 1) {
                obj->rot = 64;
            } else {
                obj->rot = 192;
            }
        }
        break;
    case 6:
        obj->moveTable = g_MoveTableBounceD;
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->y.w += 0xC000;
        if (obj->dirFlags & 1) {
            obj->rot -= 4;
        } else {
            obj->rot += 4;
        }
        obj->rot &= 255;
        if (obj->timer) {
            obj->timer--;
        }
        if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->rotX = (-sp_GroundSlope * 4 + 128) & 255;
            if (!obj->timer || obj->rot == obj->rotX) {
                obj->substate = 3;
                obj->substate2 = 0;
            }
        } else if (!obj->timer) {
            obj->substate = 3;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Follow the ceiling and change state at a wall, a gap or the end of the route. */
void x01_FollowCeilChangeStateWall(Obj *obj) {
    s16 facing;
    s32 offset;

    switch (obj->substate2) {
    case 0:
        obj->moveTable = g_MoveTableBounceE;
        obj->workA = 1;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->y.h.i < -1493 && obj->xRef->h.i < 1829) {
            obj->substate = 4;
            obj->substate2 = 0;
            break;
        }
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->y.h.i -= 3;
        facing = obj->dirFlags;
        offset = 16;
        if (facing & 1) {
            offset = -16;
        }
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing)) {
            obj->substate = 2;
            obj->substate2 = 0;
            obj->slopeAngle = 1;
        } else if (Coll_ProbeSurfaceBelow((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i - 16))) {
            obj->rot = (-sp_GroundSlope * 4 + 128) & 255;
        } else {
            obj->substate = 2;
            obj->substate2 = 0;
            obj->slopeAngle = 0;
        }
        break;
    }
}


/* Advance the fall and enter the landing state on contact. */
void x01_AdvanceFallEnterLandingState(Obj *obj) {
    s32 hit;

    switch (obj->substate2) {
    case 0:
        obj->workA = 0;
        obj->velY = 0;
        obj->substate2++;
        break;
    case 1:
        obj->rot += 8;
        if (obj->rot > 256) {
            obj->rot = 0;
            obj->substate2++;
        }
        /* Fall through. */
    case 2:
        Anim_Tick(obj);
        obj->velY += 48;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY * 256;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            hit = 1;
            obj->rotX = (-*(s16 *)0x1F80027E * 4) & 255;
        } else {
            hit = 0;
        }
        if (hit) {
            obj->substate = 1;
            obj->substate2 = 0;
            obj->dirFlags = 1;
        }
        break;
    }
}

extern void *x01_effectAnimA, *x01_effectAnimC, *x01_effectAnimI;

/* Wait, climb into position and follow the slope to the stopping point. */
void x01_WaitClimbPosFollowSlope(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        /* Scalar stores keep each state change ahead of the animation read. */
        obj->xRef->h.i = 1346;
        *(s16 *)((u8 *)obj + 0x16) = -1557;
        *(s16 *)((u8 *)obj + 0x2E) = 1;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s16 *)((u8 *)obj + 0x20) = 10;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x01_effectAnimA;
        Anim_ReloadCountdown(obj);
        /* fall through */
    case 1:
        if (--obj->timer == -1) {
            *(s16 *)&obj->actionId = 4;
            obj->substate2++;
            obj->anim = x01_effectAnimI;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->y.h.i < -1757) {
            *(s16 *)((u8 *)obj + 0x16) = -1756;
            *(s16 *)&obj->actionId = 3;
            obj->substate2++;
            obj->anim = x01_effectAnimC;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 3:
        Anim_Tick(obj);
        Obj_MoveByFacingTable(obj);
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->rotX = (-sp_GroundSlope * 4) & 255;
        }
        if (obj->xRef->h.i < 1278) {
            obj->substate2++;
        }
        break;
    case 4:
        obj->dirFlags = 0;
        obj->y.h.i += 4;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->rotX = (-sp_GroundSlope * 4) & 255;
        }
        *(s32 *)((u8 *)obj + 0x8C) = obj->rotX;
        *(s16 *)&obj->actionId = 0;
        obj->substate2++;
        obj->anim = x01_effectAnimA;
        Anim_ReloadCountdown(obj);
        {
            u8 *flag = &g_ReadySetGoStarted;
            *flag += 254;
        }
        break;
    case 5:
        break;
    }
}

void x01_ChooseWaitingWalkingTurningEnds(Obj *);
void x01_MoveLeftBounceObjContacts(Obj *);
void x01_FollowGroundVisAdvanceCam(Obj *);
void x01_FollowSlopeDistinguishBlockedPath(Obj *);

/* Set up the object and dispatch the movement mode for its subtype. */
void x01_SetUpObjDispatchMove(Obj *obj) {
    /* Keep the state in a0 and the active flag in s1 across setup.
       Reuse v0 for the three constants so their stores stay interleaved. */
    register u32 state asm("a0");
    register u32 active asm("s1");
    register s32 value asm("v0");
    s32 model;
    u8 priority;

    switch (obj->state) {
    case 0:
        /* Reload the state independently of the switch. The two blocks
           keep the field stores between that read and the increment. */
        do {
            value = 18;
            model = sp_StageSpriteModels[0];
            state = *(volatile u8 *)&obj->state;
            active = 1;
        } while (0);
        do {
            obj->tpage = value;
            value = 0x7813;
            obj->clut = value;
            value = 48;
            obj->renderFlags = active;
        } while (0);
        state++;
        obj->model = model;
        priority = g_Player.depth;
        obj->onFlaggedCell = 0;
        /* Scalar stores keep the resets and bounds ahead of the state write. */
        *(s16 *)((u8 *)obj + 0xB6) = 0;
        *(s16 *)((u8 *)obj + 0xB4) = 0;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s32 *)((u8 *)obj + 0x84) = 0;
        *(s16 *)((u8 *)obj + 0x6C) = 24;
        *(s16 *)((u8 *)obj + 0x6E) = value;
        *(s16 *)((u8 *)obj + 0x70) = 24;
        *(s16 *)((u8 *)obj + 0x72) = value;
        obj->state = state;
        *(s16 *)&obj->actionId = 0;
        obj->depth = priority + 1;
        obj->anim = x01_effectAnimA;
        Anim_ReloadCountdown(obj);
        switch (g_EvReadySetGo) {
        case 1:
        case 3:
            obj->substate = 0;
            break;
        case 2:
            obj->substate = active;
            break;
        }
        break;
    case 1:
        if (obj->subtype) {
            Obj_DispatchIfVisible(obj);
            switch (obj->substate) {
            case 0:
                x01_FollowGroundVisAdvanceCam(obj);
                break;
            case 1:
                x01_FollowSlopeDistinguishBlockedPath(obj);
                break;
            case 2:
                x01_TurnWallSwitchFloorCeil(obj);
                break;
            case 3:
                x01_FollowCeilChangeStateWall(obj);
                break;
            case 4:
                x01_AdvanceFallEnterLandingState(obj);
                break;
            case 5:
                x01_WaitClimbPosFollowSlope(obj);
                break;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            switch (obj->substate) {
            case 0:
                if (!obj->substate2) {
                    obj->anim = x01_effectAnimA;
                    Anim_ReloadCountdown(obj);
                    obj->y.h.i += 4;
                    if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                        obj->rotX = (-sp_GroundSlope * 4) & 255;
                    }
                    obj->substate2++;
                }
                break;
            case 1:
                x01_ChooseWaitingWalkingTurningEnds(obj);
                break;
            case 3:
                x01_MoveLeftBounceObjContacts(obj);
                break;
            }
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

extern void **x01_subtypeAnimPtrs[];
extern void *x01_actorAnimA, *x01_actorAnimB;

/* Spawn the second part on progress step two, then play each part's final animation. */
void x01_SpawnSecondPartOnProg(Obj *obj) {
    Obj *part;
    Fix32 position[3];
    /* Only the second progress pointer must survive an allocation. */
    u8 *progress, *savedProgress;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 8;
        obj->renderFlags = 128;
        obj->anim = *x01_subtypeAnimPtrs[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        obj->boxHalfW = 11;
        obj->boxW = 22;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        Anim_ReloadCountdown(obj);
        progress = &g_EvSomethingsCookin;
        if (*progress >= 3) {
            obj->subtype = 1;
            obj->tpage = 7;
            obj->renderFlags = 0;
            position[0].h.i = obj->x.h.i;
            position[1].h.i = obj->y.h.i;
            position[2].h.i = obj->z.h.i;
            if (*progress == 3) {
                Obj_SpawnVelMode0(15, 0, (s32)position);
            }
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
            savedProgress = &g_EvSomethingsCookin;
            if (*savedProgress == 2) {
                part = Actor_AllocEnemy();
                if (part) {
                    part->active = 1;
                    part->type = OBJ_ENEMY_X01_SECOND_PART;
                    part->subtype = 1;
                    part->x.w = obj->x.w;
                    part->y.w = obj->y.w;
                    part->z.w = obj->z.w;
                    part->tpage = 7;
                    part->renderFlags = 0;
                    part->anim = *x01_subtypeAnimPtrs[part->subtype];
                    part->model = sp_StageSpriteModels[0];
                    part->boxHalfW = 11;
                    part->boxW = 22;
                    part->boxHalfH = 16;
                    part->boxH = 32;
                    part->state = 2;
                    part->substate = 0;
                    part->substate2 = 0;
                }
                *savedProgress = 3;
                obj->tpage = 7;
                obj->renderFlags = 128;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        break;
    case 2:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->subtype) {
            case 0:
                switch (obj->substate2) {
                case 0:
                    obj->anim = x01_actorAnimA;
                    Anim_ReloadCountdown(obj);
                    obj->substate2++;
                    /* fall through */
                case 1:
                    if (Anim_Tick(obj)) {
                        obj->state = 3;
                    }
                    break;
                }
                break;
            case 1:
                if (!obj->substate2) {
                    obj->anim = x01_actorAnimB;
                    Anim_ReloadCountdown(obj);
                    obj->active = 2;
                    obj->y.h.i += 8;
                    obj->substate2++;
                }
                break;
            }
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x01_actorAnimC;

/* Set the bounds, model and animation, then update or release the object. */
void x01_SetBoundsModelAnimUpdate(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->renderFlags = 0;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 0;
        obj->boxH = 12;
        obj->tpage = 8;
        obj->anim = x01_actorAnimC;
        obj->model = sp_StageSpriteModels[0];
        obj->state++;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern u8 g_MoveTableBounceA[];

/* Follow the parent until release, then spread the model faces and blink while falling. */
void x01_FollowParentReleaseSpreadModel(Obj *obj) {
    Obj *parent;
    s32 count, amount, i;
    s16 *vertex;
    /* Keep the model pointer in a0 for the face count load. */
    register u8 *source __asm__("$4");

    switch (obj->state) {
    case 0:
        parent = obj->parent;
        obj->moveTable = g_MoveTableBounceA;
        obj->state++;
        obj->x.h.i = parent->x.h.i;
        obj->y.h.i = parent->y.h.i;
        obj->z.h.i = parent->z.h.i;
        /* Keep both reads of the model base. */
        *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)*(u8 *volatile *)&sp_ModelFile)[11] + *(u8 *volatile *)&sp_ModelFile;
        obj->interactFlag = 1;
        break;
    case 1:
        parent = obj->parent;
        if (parent->inView) {
            obj->inView = 1;
            ObjList7_Push(obj);
            obj->x.h.i = parent->x.h.i;
            obj->y.h.i = parent->y.h.i;
            obj->z.h.i = parent->z.h.i;
            obj->rot = parent->rot;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            obj->drawMode = 18;
            obj->rot = 0;
            *(u8 **)obj->padA8 = g_ModelBlendBuf;
            obj->velY = -1024;
            Model_CopyVertexBlocks(*(u8 **)((u8 *)obj + 0xA0), g_ModelBlendBuf);
            obj->timer = 60;
            obj->substate++;
            /* fall through */
        case 1:
#ifdef VERSION_JP
            {
                s16 *p0 = (s16 *)g_ModelBlendBuf;
                s16 *p1;
                s32 k = 0;

                amount = 0;
                source = *(u8 **)((u8 *)obj + 0xA0);
                p1 = p0 + 9;
                count = *(s32 *)(source + 16);
                do {
                    if (*p0 < 0) {
                        (*p0)--;
                        p1[k - 5]--;
                        p1[k - 1]--;
                        p1[k - 8] += amount >> 16;
                        p1[k - 4] += amount >> 16;
                        p1[k] += amount >> 16;
                    } else {
                        (*p0)++;
                        p1[k - 5]++;
                        p1[k - 1]++;
                        p1[k - 8] += amount >> 16;
                        p1[k - 4] += amount >> 16;
                        p1[k] += amount >> 16;
                    }
                    amount += 8192;
                    k += 16;
                    p0 += 16;
                } while (--count);
            }
#else
            amount = 0;
            source = *(u8 **)((u8 *)obj + 0xA0);
            count = *(s32 *)(source + 16);
            /* Index from the third Y component in each 40-byte record. */
            vertex = (s16 *)(g_ModelBlendBuf + 0x16);
            i = 0;
            do {
                /* Keep the vertical adjustments in each branch for scheduling. */
                if (vertex[i - 9] < 0) {
                    vertex[i - 9]--;
                    vertex[i - 5]--;
                    vertex[i - 1]--;
                    vertex[i - 8] += amount >> 16;
                    vertex[i - 4] += amount >> 16;
                    vertex[i] += amount >> 16;
                } else {
                    vertex[i - 9]++;
                    vertex[i - 5]++;
                    vertex[i - 1]++;
                    vertex[i - 8] += amount >> 16;
                    vertex[i - 4] += amount >> 16;
                    vertex[i] += amount >> 16;
                }
                amount += 8192;
                i += 20;
            } while (--count);
#endif
            obj->velY += 40;
            if (obj->velY > 1024) {
                obj->velY = 1024;
            }
            obj->y.w += obj->velY << 8;
            if (obj->timer >= 30 || ((sp_FrameCount + sp_LoopIdx) & 1)) {
                Obj_DispatchIfVisible(obj);
            }
            if (--obj->timer == -1) {
                obj->state++;
            }
            break;
        }
        break;
    case 3:
        PoolD4b_Free((PoolObj *)obj);
        break;
    }
}

extern s16 common_slopeVelTable[];

typedef struct X01RollState {
    s16 x, y, z, unk6;
    s32 nextSound;
} X01RollState;

/* Follow the slope, bounce at the edge and advance the event when the object settles. */
void x01_FollowSlopeBounceEdgeAdvance(Obj *obj) {
    s32 nearby;
    X01RollState *state = (X01RollState *)&obj->animSelect;
    Obj *child;
    Fix32 position[3];
    s16 speed, change;
    u8 *progress;

    switch (obj->state) {
    case 0:
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        obj->moveTable = g_MoveTableBounceA;
        obj->velY2 = 512;
        obj->health = 3;
        obj->displayHealth = 3;
        obj->rotX = 0;
        obj->rotY = -1024;
        obj->rot = 0;
        state->nextSound = 0;
        obj->scriptControl = 0;
        obj->velX2 = 0;
        obj->hitFlag = 0;
        obj->state++;
        state->x = obj->x.h.i;
        state->y = obj->y.h.i;
        state->z = obj->z.h.i;
        progress = &g_X01BarrierCleared;
        if (*progress) {
            obj->xRef->h.i = 1720;
            obj->y.h.i = -20;
            obj->active = 3;
            obj->state = 2;
            obj->child = NULL;
            if (*progress == 2) {
                obj->substate = 5;
            } else {
                obj->substate = 3;
            }
        } else {
            child = (Obj *)PoolD4b_Alloc();
            if (child) {
                child->active = 2;
                child->type = 5;
                child->rotX = 0;
                child->rotY = -1024;
                child->rot = 0;
                child->drawMode = obj->drawMode;
                child->texSlot = obj->texSlot;
                child->parent = obj;
                obj->child = child;
            } else {
                obj->child = NULL;
            }
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->inView) {
                obj->substate++;
            }
            break;
        case 1:
            if (obj->hitFlag) {
                obj->hitFlag = 0;
                obj->substate++;
                obj->limitX = ((obj->originZ + 2048) & 4095) >> 4;
                obj->velX2 = common_slopeVelTable[((obj->limitX - 64u) >> 3) & 15];
            } else {
                obj->y.h.i += 5;
                if (obj->y.h.i > sp_ViewY[0]) {
                    if ((u16)(sp_ViewLeft - 320) > 760) {
                        obj->state = 1;
                        obj->substate = 0;
                        obj->x.h.i = obj->animSelect;
                        obj->y.h.i = obj->workA;
                        obj->z.h.i = obj->workB;
                    }
                }
            }
            break;
        case 2:
            if (!obj->inView) {
                if ((u16)(sp_ViewLeft - 320) > 760) {
                    obj->state = 1;
                    obj->substate = 0;
                    obj->x.h.i = obj->animSelect;
                    obj->y.h.i = obj->workA;
                    obj->z.h.i = obj->workB;
                }
            } else {
                obj->y.h.i += 5;
                if ((u16)(sp_CameraX - obj->xRef->h.i + 120) < 185) {
                    obj->hitFlag = 0;
                    obj->substate++;
                }
            }
            break;
        case 3:
            if (!obj->inView) {
                if (obj->xRef->h.i < 1428) {
                    if ((u16)(sp_ViewLeft - 320) > 760) {
                        obj->state = 1;
                        obj->substate = 0;
                        obj->x.h.i = obj->animSelect;
                        obj->y.h.i = obj->workA;
                        obj->z.h.i = obj->workB;
                    }
                } else {
                    obj->xRef->h.i = 1600;
                    obj->y.h.i = -178;
                    goto settle;
                }
                break;
            }
            if (obj->health) {
                if (obj->xRef->h.i < 578) {
                    obj->velY2 = -768;
                    obj->substate++;
                    break;
                }
            } else if (obj->scriptControl) {
                if (obj->scriptControl & 1) {
                    obj->velX2 -= 32;
                } else {
                    obj->velX2 += 32;
                }
            }
            if (obj->hitFlag) {
                obj->limitX = ((obj->originZ + 2048) & 4095) >> 4;
                obj->hitFlag = 0;
                obj->velY2 = 256;
                change = common_slopeVelTable[((obj->limitX - 64u) >> 3) & 15];
                if (!change) {
                    s16 magnitude;
                    if (obj->velX2 < 0) {
                        change = 4;
                        magnitude = -obj->velX2;
                    } else {
                        change = -4;
                        magnitude = obj->velX2;
                    }
                    if (magnitude <= 4) {
                        obj->velX2 = 0;
                        change = 0;
                    }
                }
                obj->velX2 += change;
                if (obj->velX2) {
                    if (obj->velX2 < 0) {
                        if (!obj->health && obj->velX2 < -640) {
                            obj->velX2 = -640;
                        }
                        speed = -obj->velX2;
                        obj->rot += speed >> 2;
                        if (obj->rot > state->nextSound) {
                            Sound_PlayGetChannel(80);
                            state->nextSound = obj->rot + 1536;
                        }
                    } else {
                        obj->rot -= obj->velX2 >> 2;
                        if (!obj->health && obj->velX2 > 640) {
                            obj->velX2 = 640;
                        }
                        speed = -obj->velX2;
                        if (obj->rot < state->nextSound) {
                            Sound_PlayGetChannel(80);
                            state->nextSound = obj->rot - 1536;
                        }
                    }
                    obj->velY = speed * g_SinTable256[obj->limitX] >> 12;
                    obj->velX = speed * g_CosTable256[obj->limitX] >> 12;
                } else {
                    obj->velY = 0;
                    obj->velX = 0;
                }
            } else {
                obj->velY2 += 32;
                if (obj->velY2 > 1280) {
                    obj->velY2 = 1280;
                }
            }
            obj->velY += obj->velY2;
            obj->xRef->w += obj->velX << 8;
            obj->y.w += obj->velY << 8;
            if (!obj->health && obj->xRef->h.i < 288) {
                obj->xRef->h.i = 287;
                if (obj->velX2 < 0) {
                    obj->velX2 = 0;
                }
            }
            if (obj->xRef->h.i >= 1426 && obj->y.h.i >= -184) {
            settle:
                obj->active = 2;
                obj->state = 2;
                obj->substate = 1;
            }
            break;
        case 4:
            if (!obj->inView) {
                if ((u16)(sp_ViewLeft - 320) > 760) {
                    obj->state = 1;
                    obj->substate = 0;
                    obj->x.h.i = obj->animSelect;
                    obj->y.h.i = obj->workA;
                    obj->z.h.i = obj->workB;
                }
            } else {
                Obj_MoveXByTable(obj, 0);
                obj->velY2 += 48;
                if (obj->velY2 > 1280) {
                    obj->velY2 = 1280;
                } else if (obj->velY2 > 0) {
                    obj->hitFlag = 0;
                    obj->substate++;
                }
                obj->y.w += obj->velY2 << 8;
            }
            break;
        case 5:
            if (!obj->inView) {
                if ((u16)(sp_ViewLeft - 320) > 760) {
                    obj->state = 1;
                    obj->substate = 0;
                    obj->x.h.i = obj->animSelect;
                    obj->y.h.i = obj->workA;
                    obj->z.h.i = obj->workB;
                }
            } else if (obj->hitFlag) {
                obj->substate = 3;
                obj->velX2 = 512;
            } else {
                Obj_MoveXByTable(obj, 0);
                obj->velY2 += 48;
                if (obj->velY2 > 1280) {
                    obj->velY2 = 1280;
                }
                obj->y.w += obj->velY2 << 8;
            }
            break;
        }
        child = obj->child;
        if (child && !obj->health) {
            child->state = 2;
            child->substate = 0;
            obj->child = NULL;
        }
        break;
    case 2:
        switch (obj->substate) {
        case 0:
            StageFlags_Set(obj->brightness);
            position[0].h.i = obj->xRef->h.i;
            position[1].h.i = obj->y.h.i;
            position[2].h.i = obj->xRef2->h.i;
            Obj_SpawnVelMode3(0, 0, (s32)position, 128, -1024);
            Obj_SpawnVelMode3(2, 1, (s32)position, -128, -1024);
            obj->state++;
            child = obj->child;
            if (child) {
                child->state = 2;
                child->substate = 0;
                obj->child = NULL;
            }
            break;
        case 1:
            Sound_PlayGetChannel(80);
            Audio_StartUncachedEntry(180, 0, 0);
            obj->substate++;
            /* fall through */
        case 2:
            Obj_DispatchIfVisible(obj);
            obj->rot -= 8;
            obj->xRef->w += 0x8000;
            obj->y.w += 0x4000;
            if (obj->y.h.i >= -149) {
                obj->substate++;
                g_X01BarrierCleared = 1;
            }
            break;
        case 3:
            Obj_DispatchIfVisible(obj);
            obj->rot -= 8;
            obj->xRef->w += 0x8000;
            if (obj->xRef->h.i > 1720) {
                obj->xRef->h.i = 1720;
            }
            obj->y.w += 0x4000;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + 16))) {
                obj->active = 3;
                obj->substate++;
            }
            break;
        case 4:
            {
                /* GCC otherwise swaps the axis pointer and player X registers. */
                register Fix32 *axis asm("v1") = obj->xRef;
                s16 dx = sp_CameraX - axis->h.i;
                if ((u16)(dx + 100) >= 201) {
                    nearby = 0;
                } else {
                    nearby = (u16)(sp_CameraY - obj->y.h.i + 80) < 121;
                }
            }
            if (nearby) {
                g_X01BarrierCleared = 2;
                Audio_InvalidateAndRestart(180, 0);
                obj->substate++;
            }
            /* fall through */
        case 5:
            Obj_DispatchIfVisible(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 x01_spawnOffsets[];

/* Spawn the seven indexed objects, advancing the offset table on each successful allocation. */
void x01_SpawnSevenSpinFallEffects(x, y, z)
    s16 x;
    s16 y;
    s16 z;
{
    s16 *offsets = x01_spawnOffsets;
    s32 i = 0;

    for (; i < 7; i++) {
        Obj *obj = Actor_AllocEffect();
        if (obj != NULL) {
            s32 offset;

            obj->active = 2;
            obj->type = OBJ_EFFECT_X01_SPIN_FALL_BLINK;
            obj->subtype = i;
            offset = *offsets++;
            obj->xRef->w = (x + offset) * 65536;
            offset = *offsets++;
            obj->y.w = (y + offset) * 65536;
            obj->xRef2->w = z * 65536;
        }
    }
}

extern s16 x01_subtypeParams[][2];
extern void *x01_subtypeAnimsD[];

/* Spin and fall with the selected velocity, blinking for the last thirty ticks. */
void x01_SpinFallVelBlinkingLast(Obj *obj) {
    s16 *params;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->depth = -20;
        obj->drawMode = 2;
        /* Keep the timer store before the subtype read. */
        *(volatile s16 *)&obj->timer = 60;
        obj->moveTable = g_MoveTableBounceB;
        obj->rot = 0;
        obj->renderFlags = 0;
        obj->dirFlags = 0;
        params = x01_subtypeParams[*(volatile u8 *)&obj->subtype];
        obj->timer2 = *params++;
        obj->velY = *params;
        obj->tpage = 10;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x01_subtypeAnimsD[obj->subtype];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        obj->velY += 40;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY * 256;
        if (obj->timer2 & 1) {
            obj->rot = (obj->rot + 8) & 255;
        } else {
            obj->rot = (obj->rot - 8) & 255;
        }
        if (obj->timer2 != 2) {
            Obj_MoveXByTable(obj, obj->timer2);
        }
        if (obj->timer >= 30 || ((sp_FrameCount + sp_LoopIdx) & 1)) {
            Obj_DispatchIfVisible(obj);
        }
        if (--obj->timer == -1) {
            obj->state = 2;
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

/* Adjust the angle if byte 0x69 is set, otherwise run the collision probes. */
s32 x01_AdjustAngleByte69Set(Obj *obj) {
    u8 facing = (u32)obj->rotY - 64 < 128;

    if (obj->hitFlag) {
        obj->rotY = facing ? obj->rotY - 16 : obj->rotY + 16;
#ifndef VERSION_JP
        obj->rotY = (u8)obj->rotY;
#endif
        return 1;
    }
    if (obj->rotY <= 128) {
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, facing)) {
            return 2;
        }
    } else {
        if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, facing)) {
            return 2;
        }
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            return 1;
        }
    }
    return 0;
}

/* Oscillate the angle until it reaches the target after the delay. */
void x01_OscAngleReachesTargetDelay(Obj *obj) {
    s32 unused; /* Preserve the local frame. */

    switch (obj->substate3) {
    case 0:
        obj->timer2 = 16;
        obj->substate3++;
        /* fall through */
    case 1:
        obj->rotX = (obj->rotX + 1) & 255;
        if (--obj->timer2 == -1) {
            obj->timer2 = 32;
            obj->substate3++;
        }
        break;
    case 2:
        obj->rotX = (obj->rotX - 1) & 255;
        if (--obj->timer2 == -1) {
            obj->timer2 = 32;
            obj->substate3--;
        }
        break;
    }
    if (obj->timer) {
        obj->timer--;
    } else if (obj->rotY == obj->rotX) {
        obj->substate2++;
        obj->substate3 = 0;
    }
}

extern void *x01_actorAnimsA[], *x01_actorAnimsF[], *x01_actorAnimG;

/* Steer the moving chain around contacts and reverse at the two X limits. */
void x01_SteerMoveChainContactsRev(Obj *obj) {
    s32 contact;

    switch (obj->substate2) {
    case 0:
        {
            Obj *part;

            /* Use scalar stores to finish setup before loading the animation. */
            *(u8 *)obj = 1;
            *(s16 *)((u8 *)obj + 0x7A) = 16;
            *(s16 *)((u8 *)obj + 0x74) = 32;
            *(s32 *)((u8 *)obj + 0x84) = 192;
            *(s32 *)((u8 *)obj + 0x88) = 192;
#ifdef VERSION_JP
            *(s16 *)((u8 *)obj + 0x20) = 60;
#else
            *(s16 *)((u8 *)obj + 0x20) = 110;
#endif
            *(s16 *)((u8 *)obj + 0x80) = 256;
            obj->substate3 = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 12;
            obj->substate2++;
            obj->anim = x01_actorAnimG;
            Anim_ReloadCountdown(obj);
            for (part = obj->child; part; part = part->child) {
                part->rotX = 192;
                part->timer = 16;
                part->active = 1;
            }
        }
        break;
    case 1:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 2:
        obj->originX = 0;
        obj->substate2++;
        /* fall through */
    case 3:
        {
            u8 delta;

            switch (obj->substate3) {
            case 0:
                delta = obj->originX - obj->rotY;
                if (!delta) {
                    obj->substate3 = 3;
                } else if (delta < 128u) {
                    obj->substate3++;
                } else {
                    obj->substate3 = 2;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY + 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 2:
                obj->rotY = (obj->rotY - 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 3:
                obj->substate3 = 0;
                obj->substate2++;
                break;
            }
            obj->rotX = obj->rotY;
            obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
            obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
            *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        }
        break;
    case 4:
        obj->timer = -4096;
        obj->substate2++;
        /* fall through */
    case 5:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        if (obj->xRef->h.i > 1360) {
            if (obj->y.h.i >= -320) {
                obj->substate2 = 27;
            } else {
                obj->substate2 = 21;
            }
            obj->substate3 = 0;
        }
        contact = x01_AdjustAngleByte69Set(obj);
        if (contact == 1) {
            obj->substate2 = 6;
            obj->substate3 = 0;
        } else if (contact == 2) {
            if (obj->y.h.i >= -320) {
                obj->substate2 = 27;
            } else {
                obj->substate2 = 21;
            }
            obj->substate3 = 0;
        }
        break;
    case 6:
        obj->originX = (obj->rotY + 16) & 255;
        obj->substate2++;
        /* fall through */
    case 7:
        {
            u8 delta;

            switch (obj->substate3) {
            case 0:
                delta = obj->originX - obj->rotY;
                if (!delta) {
                    obj->substate3 = 3;
                } else if (delta < 128u) {
                    obj->substate3++;
                } else {
                    obj->substate3 = 2;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY + 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 2:
                obj->rotY = (obj->rotY - 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 3:
                obj->substate3 = 0;
                obj->substate2++;
                break;
            }
            obj->rotX = obj->rotY;
            obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
            obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
            *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        }
        break;
    case 8:
        obj->timer = -4096;
        obj->substate2++;
        /* fall through */
    case 9:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        if (obj->y.h.i < -320) {
            obj->substate2 = 18;
            obj->substate3 = 0;
        }
        break;
    case 10:
        obj->originX = (obj->rotY - 16) & 255;
        obj->substate2++;
        /* fall through */
    case 11:
        {
            u8 delta;

            switch (obj->substate3) {
            case 0:
                delta = obj->originX - obj->rotY;
                if (!delta) {
                    obj->substate3 = 3;
                } else if (delta < 128u) {
                    obj->substate3++;
                } else {
                    obj->substate3 = 2;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY + 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 2:
                obj->rotY = (obj->rotY - 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 3:
                obj->substate3 = 0;
                obj->substate2++;
                break;
            }
            obj->rotX = obj->rotY;
            obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
            obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
            *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        }
        break;
    case 12:
        obj->timer = -4096;
        obj->substate2++;
        /* fall through */
    case 13:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        if (obj->y.h.i < -320) {
            obj->substate2++;
            obj->substate3 = 0;
        }
        break;
    case 14:
        obj->originX = 128;
        obj->substate2++;
        /* fall through */
    case 15:
        {
            u8 delta;

            switch (obj->substate3) {
            case 0:
                delta = obj->originX - obj->rotY;
                if (!delta) {
                    obj->substate3 = 3;
                } else if (delta < 128u) {
                    obj->substate3++;
                } else {
                    obj->substate3 = 2;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY + 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 2:
                obj->rotY = (obj->rotY - 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 3:
                obj->substate3 = 0;
                obj->substate2++;
                break;
            }
            obj->rotX = obj->rotY;
            obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
            obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
            *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        }
        break;
    case 16:
        obj->timer = -4096;
        obj->substate2++;
        /* fall through */
    case 17:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        if (obj->xRef->h.i < 280) {
            if (obj->y.h.i >= -320) {
                obj->substate2 = 18;
            } else {
                obj->substate2 = 24;
            }
            obj->substate3 = 0;
        }
        contact = x01_AdjustAngleByte69Set(obj);
        if (contact == 1) {
            obj->substate2 = 10;
            obj->substate3 = 0;
        } else if (contact == 2) {
            if (obj->y.h.i >= -320) {
                obj->substate2 = 18;
            } else {
                obj->substate2 = 24;
            }
            obj->substate3 = 0;
        }
        break;
    case 18:
        obj->originX = 0;
        obj->substate2++;
        /* fall through */
    case 19:
        switch (obj->substate3) {
        case 0:
            if (obj->originX != obj->rotY) {
                obj->substate3++;
            } else {
                obj->substate3 = 2;
            }
            break;
        case 1:
            obj->rotY = (obj->rotY - 1) & 255;
            if (obj->rotY == obj->originX) {
                obj->substate3 = 2;
            }
            break;
        case 2:
            obj->substate3 = 0;
            obj->substate2++;
            break;
        }
        obj->rotX = obj->rotY;
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 20:
        obj->substate2 = 4;
        obj->substate3 = 0;
        break;
    case 21:
        obj->originX = 128;
        obj->substate2++;
        /* fall through */
    case 22:
        switch (obj->substate3) {
        case 0:
            if (obj->originX != obj->rotY) {
                obj->substate3++;
            } else {
                obj->substate3 = 2;
            }
            break;
        case 1:
            obj->rotY = (obj->rotY - 1) & 255;
            if (obj->rotY == obj->originX) {
                obj->substate3 = 2;
            }
            break;
        case 2:
            obj->substate3 = 0;
            obj->substate2++;
            break;
        }
        obj->rotX = obj->rotY;
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 24:
        obj->originX = 0;
        obj->substate2++;
        /* fall through */
    case 25:
        switch (obj->substate3) {
        case 0:
            if (obj->originX != obj->rotY) {
                obj->substate3++;
            } else {
                obj->substate3 = 2;
            }
            break;
        case 1:
            obj->rotY = (obj->rotY + 1) & 255;
            if (obj->rotY == obj->originX) {
                obj->substate3 = 2;
            }
            break;
        case 2:
            obj->substate3 = 0;
            obj->substate2++;
            break;
        }
        obj->rotX = obj->rotY;
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 26:
        obj->substate2 = 4;
        obj->substate3 = 0;
        break;
    case 27:
        obj->originX = 128;
        obj->substate2++;
        /* fall through */
    case 28:
        switch (obj->substate3) {
        case 0:
            if (obj->originX != obj->rotY) {
                obj->substate3++;
            } else {
                obj->substate3 = 2;
            }
            break;
        case 1:
            obj->rotY = (obj->rotY + 1) & 255;
            if (obj->rotY == obj->originX) {
                obj->substate3 = 2;
            }
            break;
        case 2:
            obj->substate3 = 0;
            obj->substate2++;
            break;
        }
        obj->rotX = obj->rotY;
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 23:
    case 29:
        obj->substate2 = 16;
        obj->substate3 = 0;
        break;
    }
}

/* Initialize the linked pieces and steer the head between two X limits. */
void x01_InitLinkedPiecesSteerHead(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        {
            Obj *part;

            /* Use scalar stores to finish setup before loading the animation. */
            *(u8 *)obj = 1;
            *(s16 *)((u8 *)obj + 0x7A) = 16;
            *(s16 *)((u8 *)obj + 0x74) = 32;
            *(s32 *)((u8 *)obj + 0x84) = 192;
            *(s32 *)((u8 *)obj + 0x88) = 192;
            *(s16 *)((u8 *)obj + 0x20) = 60;
            *(s16 *)((u8 *)obj + 0x80) = 256;
            obj->substate3 = 0;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 12;
            obj->substate2++;
            obj->anim = x01_actorAnimG;
            Anim_ReloadCountdown(obj);
            for (part = obj->child; part; part = part->child) {
                part->rotX = 192;
                part->timer = 16;
                part->active = 1;
            }
        }
        break;
    case 1:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 2:
        obj->originX = 0;
        obj->substate2++;
        /* fall through */
    case 3:
        {
            u8 delta;

            switch (obj->substate3) {
            case 0:
                delta = obj->originX - obj->rotY;
                if (!delta) {
                    obj->substate3 = 3;
                } else if (delta < 128u) {
                    obj->substate3++;
                } else {
                    obj->substate3 = 2;
                }
                break;
            case 1:
                obj->rotY = (obj->rotY + 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 2:
                obj->rotY = (obj->rotY - 1) & 255;
                if (obj->rotY == obj->originX) {
                    obj->substate3 = 3;
                }
                break;
            case 3:
                obj->substate3 = 0;
                obj->substate2++;
                break;
            }
            obj->rotX = obj->rotY;
            obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
            obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
            *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        }
        break;
    case 4:
        obj->timer = -4096;
        obj->substate2++;
        /* fall through */
    case 5:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        if (obj->xRef->h.i > 1360) {
            obj->substate3 = 0;
            obj->substate2++;
        }
        break;
    case 6:
        obj->originX = 128;
        obj->substate2++;
        /* fall through */
    case 7:
        switch (obj->substate3) {
        case 0:
            if (obj->originX != obj->rotY) {
                obj->substate3++;
            } else {
                obj->substate3 = 2;
            }
            break;
        case 1:
            obj->rotY = (obj->rotY - 1) & 255;
            if (obj->rotY == obj->originX) {
                obj->substate3 = 2;
            }
            break;
        case 2:
            obj->substate3 = 0;
            obj->substate2++;
            break;
        }
        obj->rotX = obj->rotY;
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 8:
        obj->originX = 128;
        obj->substate2++;
        /* fall through */
    case 9:
        switch (obj->substate3) {
        case 0:
            if (obj->originX != obj->rotY) {
                obj->substate3++;
            } else {
                obj->substate3 = 2;
            }
            break;
        case 1:
            obj->rotY = (obj->rotY + 1) & 255;
            if (obj->rotY == obj->originX) {
                obj->substate3 = 2;
            }
            break;
        case 2:
            obj->substate3 = 0;
            obj->substate2++;
            break;
        }
        obj->rotX = obj->rotY;
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    case 10:
        obj->timer = -4096;
        obj->substate2++;
        /* fall through */
    case 11:
        x01_OscAngleReachesTargetDelay(obj);
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        if (obj->xRef->h.i < 280) {
            obj->substate3 = 0;
            obj->substate2++;
        }
        break;
    case 12:
        obj->originX = 0;
        obj->substate2++;
        /* fall through */
    case 13:
        switch (obj->substate3) {
        case 0:
            if (obj->originX != obj->rotY) {
                obj->substate3++;
            } else {
                obj->substate3 = 2;
            }
            break;
        case 1:
            obj->rotY = (obj->rotY - 1) & 255;
            if (obj->rotY == obj->originX) {
                obj->substate3 = 2;
            }
            break;
        case 2:
            obj->substate3 = 0;
            obj->substate2++;
            break;
        }
        obj->rotX = obj->rotY;
        obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
        obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
        *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        break;
    }
}

/* Follow the parent angle, limiting separation until the delay expires. */
void x01_FollowParentAngleLimitingSeparation(Obj *obj) {
    s32 unused[1]; /* Keep the original local frame. */
    Obj *settings = *(Obj **)&obj->padA8;
    s16 delay = settings->limitY;
    s16 limit = settings->animIndex;
    u8 delta = (obj->parent->rotX - obj->rotX) & 255;

    if (!delta) {
        obj->substate2 = 0;
    }
    switch (obj->substate2) {
    case 0:
        if (delta) {
            obj->substate2 = delta < 128u ? 1 : 2;
            obj->timer = delay;
        }
        break;
    case 1:
        if (delta >= 128u) {
            obj->substate2 = 2;
            obj->rotX = (obj->rotX - 1) & 255;
        } else if (obj->timer) {
            obj->timer--;
            if (delta > limit) {
                obj->rotX = (obj->parent->rotX - limit) & 255;
                obj->timer = 0;
            }
        } else {
            obj->rotX = (obj->rotX + 1) & 255;
        }
        break;
    case 2:
        if (delta < 128u) {
            obj->substate2 = 1;
            obj->rotX = (obj->rotX + 1) & 255;
        } else if (obj->timer) {
            obj->timer--;
            if (delta < 256 - limit) {
                obj->rotX = (obj->parent->rotX + limit) & 255;
                obj->timer = 0;
            }
        } else {
            obj->rotX = (obj->rotX - 1) & 255;
        }
        break;
    }
}

extern void *x01_actorAnimF, *x01_actorAnimI, *x01_partAnimA, *x01_partAnimB;
extern void *x01_actorAnimH;

/* Move the chain until contact, rock the head and return the pieces to normal movement. */
void x01_MoveChainContactRockHead(Obj *obj) {
    Obj *part;
    void **animation;

    switch (obj->substate2) {
    case 0:
        obj->velY2 = 16;
        obj->velY = 0;
        obj->substate2++;
        if (obj->dirFlags & 1) {
            obj->velX = -1024;
            obj->velX2 = -32;
        } else {
            obj->velX = 1024;
            obj->velX2 = 32;
        }
        obj->rotX = obj->rotY;
        obj->xRef2->h.i = sp_ViewY[2];
        break;
    case 1:
        obj->timer = 300;
        obj->limitY = 8;
        obj->substate3 = 0;
        obj->scriptControl = 1;
        obj->substate2++;
        obj->anim = x01_actorAnimF;
        obj->animIndex = 16;
        Anim_ReloadCountdown(obj);
        for (part = obj->child; part; part = part->child) {
            part->scriptControl = 1;
            part->anim = x01_partAnimA;
            Anim_ReloadCountdown(part);
        }
        /* fall through */
    case 2:
        Anim_Tick(obj);
        for (part = obj->child; part; part = part->child) {
            Anim_Tick(part);
        }
        if (obj->hitFlag || Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + 16))) {
            obj->substate2++;
        } else {
            if (obj->velX) {
                obj->xRef->w += g_CosTable256[obj->rotY & 255] * obj->velX >> 4;
                obj->y.w += g_SinTable[obj->rotY & 255] * obj->velX >> 4;
                obj->velX -= obj->velX2;
            }
            obj->y.w += obj->velY << 8;
            if (obj->velY < 768) {
                obj->velY += obj->velY2;
            }
        }
        break;
    case 3:
        if (!obj->inView) {
            obj->timer = 0;
            obj->substate2++;
            break;
        }
        Anim_Tick(obj);
        for (part = obj->child; part; part = part->child) {
            Anim_Tick(part);
        }
        switch (obj->substate3) {
        case 0:
            obj->timer2 = 16;
            obj->substate3++;
            /* fall through */
        case 1:
            obj->rotX = (obj->rotX + 4) & 255;
            if (--obj->timer2 == -1) {
                obj->timer2 = 32;
                obj->substate3++;
            }
            break;
        case 2:
            obj->rotX = (obj->rotX - 4) & 255;
            if (--obj->timer2 == -1) {
                obj->timer2 = 32;
                obj->substate3--;
            }
            break;
        }
        if (obj->timer == 48) {
            obj->anim = x01_actorAnimI;
            Anim_ReloadCountdown(obj);
            for (part = obj->child; part; part = part->child) {
                part->anim = x01_partAnimB;
                Anim_ReloadCountdown(part);
            }
        }
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 4:
        obj->state = 1;
        obj->substate = 0;
        obj->velX = 256;
        if ((u32)(obj->rotY - 64) < 128) {
            obj->substate2 = 18;
        } else {
            obj->substate2 = 27;
        }
        obj->limitY = 16;
        obj->animIndex = 32;
        obj->substate3 = 0;
        obj->active = 1;
        obj->scriptControl = 0;
        for (part = obj->child; part; part = part->child) {
            part->active = 1;
            part->scriptControl = 0;
            /* Hoist the address while reloading the animation for each piece. */
            animation = &x01_actorAnimH;
            part->anim = *animation;
        }
        break;
    }
    if ((u32)(obj->rotY - 64) < 128) {
        obj->dirFlags = 1;
    } else {
        obj->dirFlags = 0;
    }
}

/* Curl the two halves of the chain around the current piece. */
void x01_CurlTwoHalvesChainPiece(Obj *obj) {
    Obj *prev, *part;
    s16 step;

    if (!obj->substate2) {
        obj->substate2++;
        obj->rotX = 0;
        Event_SetFlagAndSpawnMarker(2, 6);
        Sound_PlayGetChannel(84);
    }
    obj->xRef2->h.i = sp_ViewY[2];
    step = 16;
#ifdef VERSION_JP
    if ((u32)(obj->rotY - 64) < 128) {
#else
    if ((u32)((*(Obj **)obj->padA8)->rotY - 64) < 128) {
#endif
        obj->dirFlags = 1;
    } else {
        obj->dirFlags = 0;
    }
    if (!obj->variant) {
        *(s16 *)&obj->actionId = ((obj->rotX + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
    } else {
        *(s16 *)&obj->actionId = ((obj->rotX + 8) & 255) >> 4;
        obj->anim = x01_actorAnimsF[*(s16 *)&obj->actionId];
    }
    prev = obj;
    for (part = prev->parent; part; part = part->parent) {
        part->xRef->w = prev->xRef->w;
        part->y.w = prev->y.w;
        part->xRef2->h.i = sp_ViewY[2];
        part->dirFlags = obj->dirFlags;
        if (!part->dirFlags) {
            part->rotX = (prev->rotX + step) & 255;
            part->xRef->w += g_CosTable256[part->rotX & 255] * 192;
            part->y.w += g_SinTable[part->rotX & 255] * 192;
            if (!part->variant) {
                *(s16 *)&part->actionId = ((part->rotX + 8) & 255) >> 4;
                part->anim = x01_actorAnimsA[*(s16 *)&part->actionId];
            } else {
                *(s16 *)&part->actionId = ((part->rotX + 8) & 255) >> 4;
                part->anim = x01_actorAnimsF[*(s16 *)&part->actionId];
            }
        } else {
            part->rotX = (prev->rotX - step) & 255;
            part->xRef->w -= g_CosTable256[part->rotX & 255] * 192;
            part->y.w -= g_SinTable[part->rotX & 255] * 192;
            if (!part->variant) {
                *(s16 *)&part->actionId = ((-part->rotX - 8) & 255) >> 4;
                part->anim = x01_actorAnimsA[*(s16 *)&part->actionId];
            } else {
                *(s16 *)&part->actionId = ((-part->rotX - 8) & 255) >> 4;
                part->anim = x01_actorAnimsF[*(s16 *)&part->actionId];
            }
        }
        prev = part;
    }
    prev = obj;
    for (part = prev->child; part; part = part->child) {
        part->xRef->w = prev->xRef->w;
        part->y.w = prev->y.w;
        part->xRef2->h.i = sp_ViewY[2];
        part->dirFlags = obj->dirFlags;
        if (!part->dirFlags) {
            part->rotX = (prev->rotX - step) & 255;
            part->xRef->w -= g_CosTable256[part->rotX & 255] * 192;
            part->y.w -= g_SinTable[part->rotX & 255] * 192;
            *(s16 *)&part->actionId = ((-part->rotX - 8) & 255) >> 4;
            part->anim = x01_actorAnimsF[*(s16 *)&part->actionId];
        } else {
            part->rotX = (prev->rotX + step) & 255;
            part->xRef->w += g_CosTable256[part->rotX & 255] * 192;
            part->y.w += g_SinTable[part->rotX & 255] * 192;
            *(s16 *)&part->actionId = ((part->rotX + 8) & 255) >> 4;
            part->anim = x01_actorAnimsF[*(s16 *)&part->actionId];
        }
        prev = part;
    }
}

extern void *x01_actorAnimE;

/* Remove the linked pieces and spin the remaining piece under gravity. */
void x01_RemoveLinkedPiecesSpinPiece(Obj *obj) {
    Obj *link;
    void *animation;
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        animation = x01_actorAnimE;
        obj->moveTable = g_MoveTableBounceC;
        obj->velY = -1024;
        obj->drawMode = 2;
        obj->dirFlags &= 1;
        obj->anim = animation;
        obj->depth -= 30;
        for (link = obj->parent; link; link = link->parent) {
            link->state = 3;
        }
        for (link = obj->child; link; link = link->child) {
            link->state = 3;
        }
#ifndef VERSION_JP
        (*(s16 *)&((Obj *)g_ActiveTargetObj)->drawMode)--;
#endif
        break;
    case 1:
        Obj_MoveXByTable(obj, 1 - obj->dirFlags);
        obj->velY += 64;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY * 256;
        break;
    }
    if (obj->dirFlags & 1) {
        obj->rot = (obj->rot + 20) & 255;
    } else {
        obj->rot = (obj->rot - 20) & 255;
    }
}

/* Fan out the linked pieces and apply horizontal deceleration and gravity. */
void x01_FanOutLinkedPiecesApply(Obj *obj) {
    Obj *part;
    /* Keep the initial speed in v1 so the priority byte loads before both stores. */
    register s32 velocity __asm__("$3");

    switch (obj->substate2) {
    case 0:
#ifdef VERSION_JP
        for (part = obj->child; part; part = part->child) {
            part->state = 2;
            part->substate = 5;
            part->substate2 = 0;
        }
        obj->substate2++;
        obj->active = 2;
        velocity = -1024;
        obj->velX = velocity;
        obj->velY = velocity;
        obj->velX2 = 16;
        obj->velY2 = 64;
        obj->depth -= 30;
        Sound_PlayGetChannel(84);
        if (!obj->variant) {
            obj->rotY = (obj->rotY + 128) & 255;
            obj->rotX = obj->rotY;
            if ((u32)(obj->rotY - 64) < 128) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        } else {
#else
        obj->substate2++;
        obj->active = 2;
        obj->velX2 = 16;
        obj->velY2 = 64;
        velocity = -1024;
        obj->velX = velocity;
        obj->velY = velocity;
        obj->depth -= 30;
        if (!obj->variant) {
            for (part = obj->child; part; part = part->child) {
                part->state = 2;
                part->substate = 5;
                part->substate2 = 0;
            }
            Sound_PlayGetChannel(84);
            obj->rotX = obj->rotY;
            if ((u32)(obj->rotY - 64) < 128) {
                obj->dirFlags = 1;
            } else {
                obj->dirFlags = 0;
            }
            *(s16 *)&obj->actionId = ((obj->rotY + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsA[*(s16 *)&obj->actionId];
        } else {
#endif
            obj->dirFlags = obj->parent->dirFlags;
            if (!obj->dirFlags) {
                obj->rotX = (obj->parent->rotX + 16) & 255;
            } else {
                obj->rotX = (obj->parent->rotX - 16) & 255;
            }
            obj->xRef->w = obj->parent->xRef->w;
            obj->y.w = obj->parent->y.w;
            obj->xRef2->w = obj->parent->xRef2->w;
            obj->xRef->w -= g_CosTable256[obj->rotX & 255] * 192;
            obj->y.w -= g_SinTable[obj->rotX & 255] * 192;
            *(s16 *)&obj->actionId = ((obj->rotX + 8) & 255) >> 4;
            obj->anim = x01_actorAnimsF[*(s16 *)&obj->actionId];
        }
        break;
    case 1:
        if (obj->velX) {
            if (obj->dirFlags) {
                obj->xRef->w += obj->velX << 8;
            } else {
                obj->xRef->w -= obj->velX << 8;
            }
            obj->velX += obj->velX2;
        }
        obj->y.w += obj->velY << 8;
        obj->velY += obj->velY2;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        break;
    }
}

/* Dispatch linked movement, fall and removal for the head and its pieces. */
void x01_DispatchLinkedMoveFallRemoval(Obj *obj) {
    Obj *part;

    switch (obj->substate) {
    case 0:
        Obj_DispatchIfVisible(obj);
        if (!obj->variant) {
            if (!obj->health) {
                obj->state = 2;
                obj->substate = 5;
                obj->substate2 = 0;
            } else {
                x01_MoveChainContactRockHead(obj);
            }
        } else {
            x01_FollowParentAngleLimitingSeparation(obj);
            obj->xRef2->w = obj->parent->xRef2->w;
            obj->xRef->w = obj->parent->xRef->w;
            obj->xRef->w -= g_CosTable256[obj->rotX & 255] << 8;
            if (obj->hitFlag) {
                obj->y.w = obj->parent->y.w;
                obj->y.w -= g_SinTable[(u8)(*(Obj **)obj->padA8)->animIndex] << 8;
            } else {
                obj->y.w = obj->parent->y.w;
                obj->y.w -= g_SinTable[obj->rotX & 255] << 8;
            }
#ifndef VERSION_JP
            Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i);
#endif
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x01_CurlTwoHalvesChainPiece(obj);
        break;
    case 2:
        if (!Obj_DispatchIfVisible(obj)) {
#ifdef VERSION_JP
            Obj *child;

            obj->state = 3;
            for (child = obj->child; child; child = child->child) {
                child->state = 3;
            }
            (*(s16 *)&((Obj *)g_ActiveTargetObj)->drawMode)--;
#else
            obj->state = 3;
#endif
        } else {
            x01_RemoveLinkedPiecesSpinPiece(obj);
        }
        break;
    case 3:
        Obj_DispatchIfVisible(obj);
        break;
    case 4:
        obj->state = 3;
        (*(s16 *)&((Obj *)g_ActiveTargetObj)->drawMode)--;
        for (part = obj->parent; part; part = part->parent) {
            part->state = 3;
        }
        for (part = obj->child; part; part = part->child) {
            part->state = 3;
        }
        break;
    case 5: {
        Obj *child;

        if (!Obj_DispatchIfVisible(obj)) {
#ifndef VERSION_JP
            if (!obj->variant) {
#endif
                obj->state = 3;
                for (child = obj->child; child; child = child->child) {
                    child->state = 3;
                }
                (*(s16 *)&((Obj *)g_ActiveTargetObj)->drawMode)--;
#ifndef VERSION_JP
            }
#endif
        } else {
            x01_FanOutLinkedPiecesApply(obj);
        }
        break;
    }
    }
}

void x01_AllocateFourSixLinkedPieces(Obj *obj);

/* Build and move the chain, shaking the head briefly when requested. */
void x01_BuildMoveChainShakingHead(Obj *obj) {
    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            if (g_EvilPigsDefeated & 1) {
                obj->state = 3;
            } else {
                x01_AllocateFourSixLinkedPieces(obj);
            }
            break;
        case 1:
            if (!Obj_IsVisible(obj)) {
                obj->substate = 0;
                obj->state++;
            }
            break;
        }
        break;
    case 1:
        if (g_EventLocked) {
            Obj_DispatchIfVisible(obj);
            break;
        }
#ifdef VERSION_JP
        Obj_DispatchIfVisible(obj);
#endif
        if (!obj->variant) {
            if (!obj->contactState) {
                /* Separate cases keep the subtype checks before the common call. */
                switch (obj->subtype) {
                case 0:
                case 1:
                    x01_SteerMoveChainContactsRev(obj);
                    break;
                case 2:
                    x01_SteerMoveChainContactsRev(obj);
                    break;
                case 3:
                    x01_SteerMoveChainContactsRev(obj);
                    break;
                }
                if ((u32)(obj->rotY - 64) < 128) {
                    obj->dirFlags = 1;
                } else {
                    obj->dirFlags = 0;
                }
            } else if (!obj->pad9F[0]) {
                obj->lastAnimIndex = obj->xRef->h.i;
                obj->pad9F[0] = 15;
            } else {
                s32 jitter = Rand() & 3;
                s16 left = obj->lastAnimIndex - 2;
                obj->xRef->h.i = left + jitter;
                if (!--obj->pad9F[0]) {
                    Fix32 *position = obj->xRef;
                    s16 x = obj->lastAnimIndex;
                    obj->contactState = 0;
                    position->h.i = x;
                }
            }
        } else {
            x01_FollowParentAngleLimitingSeparation(obj);
            obj->xRef->w = obj->parent->xRef->w;
            obj->xRef2->w = obj->parent->xRef2->w;
            obj->y.w = obj->parent->y.w;
            obj->xRef->w -= g_CosTable256[obj->rotX & 255] << 8;
            obj->y.w -= g_SinTable[obj->rotX & 255] << 8;
        }
        obj->hitFlag = 0;
#ifndef VERSION_JP
        if (!Obj_DispatchIfVisibleX(obj, 160) && obj->y.h.i >= -400) {
            obj->y.h.i = -400;
        }
#endif
        break;
    case 2:
        x01_DispatchLinkedMoveFallRemoval(obj);
        obj->hitFlag = 0;
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 sp_ActorPoolAvail;
extern void *x01_actorAnimD;

/* Allocate four or six linked pieces and give each a reference to the head. */
void x01_AllocateFourSixLinkedPieces(Obj *obj) {
    Obj *parts[6];
    Obj *part;
    s16 count;
    s32 i;
    u8 type;

    if (obj->variant) {
        return;
    }
    if (!obj->subtype) {
        count = 6;
    } else {
        count = 4;
    }
    if (sp_ActorPoolAvail < count - 1) {
        obj->state = 3;
        (*(s16 *)&((Obj *)g_ActiveTargetObj)->drawMode)--;
        return;
    }
    type = obj->subtype;
    parts[0] = obj;
    for (i = 1; i < count; i++) {
        parts[i] = Actor_AllocEnemy();
    }
    Sort_U32Insertion(count, (u32 *)parts);
    obj = parts[0];
    /* Scalar 0x1E writes precede the model loads for both head and pieces. */
    obj->active = 2;
    obj->type = 19;
    *(s16 *)((u8 *)obj + 0x1E) = 1;
    obj->renderFlags = 0;
    obj->model = sp_AuxSpriteModel2;
    obj->anim = x01_actorAnimD;
    obj->state = 0;
    obj->substate = 1;
    obj->substate2 = 0;
    obj->subtype = type;
    obj->variant = 0;
    obj->scriptControl = 0;
    obj->onFlaggedCell = 0;
    obj->hitFlag = 0;
    obj->brightness = 0;
    obj->health = 2;
    obj->displayHealth = 2;
    obj->dirFlags = 0;
    obj->boxHalfW = 8;
    obj->boxW = 16;
    obj->boxHalfH = 8;
    obj->boxH = 16;
    obj->parent = NULL;
    obj->child = parts[1];
    for (i = 1; i < count; i++) {
        part = parts[i];
        part->active = 2;
        part->type = 19;
        *(s16 *)((u8 *)part + 0x1E) = 1;
        part->renderFlags = 0;
        part->model = sp_AuxSpriteModel2;
        part->anim = x01_actorAnimH;
        part->dirFlags = 0;
        part->state = 0;
        part->substate = 1;
        part->substate2 = 0;
        part->subtype = obj->subtype;
        part->variant = i;
        part->drawMode = obj->drawMode;
        part->scriptControl = 0;
        part->onFlaggedCell = 0;
        part->hitFlag = 0;
        part->health = 2;
        part->displayHealth = 2;
        part->x.w = obj->x.w;
        part->y.w = obj->y.w;
        part->z.w = obj->z.w;
        part->boxHalfW = 8;
        part->boxW = 16;
        part->boxHalfH = 8;
        part->boxH = 16;
        *(Obj **)part->padA8 = obj;
        part->parent = parts[i - 1];
        if (i == count - 1) {
            part->child = NULL;
        } else {
            part->child = parts[i + 1];
        }
    }
}

extern void *x01_frameAnimListA[], *x01_frameAnimListB[];

/* Follow the player and run event 12 at the limits in areas one and three. */
void x01_FollowPlayerRunEvent12(Obj *obj) {
    PlayerFrameOffset *offset;
    s16 angle, dx, dy;

    /* Scalar stores keep each player field load after the preceding object update. */
    obj->inView = g_PlayerInView;
    switch (obj->substate2) {
    case 0:
        obj->active = 2;
        *(u16 *)((u8 *)obj + 0x2E) = g_PlayerDirFlags & 1;
        *((u8 *)obj + 0x1C) |= 128;
        offset = g_PlayerFrameOffsets + g_PlayerFrameToPose[*(u16 *)g_PlayerAnim];
        if (g_Stage == 1 && g_Area < 2) {
            obj->anim = x01_frameAnimListB[offset->frame];
        } else {
            obj->anim = x01_frameAnimListA[offset->frame];
        }
        if (obj->dirFlags & 1) {
            angle = g_PlayerRotZ + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = g_PlayerRotZ + offset->angle;
            angle &= 255;
        }
        dx = Math_CosScale(angle, offset->distance);
        dy = Math_SinScale(angle, offset->distance);
        g_PlayerGrappleAngle = dy;
        *(s16 *)((u8 *)obj->xRef + 2) = g_PlayerXRef[1] + dx;
        *(s16 *)((u8 *)obj + 0x16) = g_PlayerY + dy;
        *(s16 *)((u8 *)obj->xRef2 + 2) = g_PlayerZRef[1];
        *(s32 *)((u8 *)obj + 0x8C) = g_PlayerRotZ;
        obj->depth = g_PlayerDepth + offset->layer;
        if (g_GameState.paused) {
            break;
        }
        switch (g_Area) {
        case 1:
            if (g_PlayerXRef[1] < 4096) {
                g_PlayerXRef[1] = 4096;
                goto startEvent;
            }
            break;
        case 3:
            if ((u16)(g_PlayerY + 726) < 72) {
                if ((u32)((u16)g_PlayerXRef[1] - 2032) < 32) {
                    g_PlayerXRef[1] = 2030;
                    goto startEvent;
                }
            } else if (g_PlayerXRef[1] > 2770) {
                g_PlayerXRef[1] = 2770;
            startEvent:
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                obj->substate2 = 1;
            }
            break;
        }
        break;
    case 1:
        {
            /* Keep the base load separate and the lookup index in v1. */
            s32 frame;
            register s32 index asm("v1");
            PlayerFrameOffset *base;

            frame = *(u16 *)g_PlayerAnim;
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
        if (g_Stage == 1 && g_Area < 2) {
            obj->anim = x01_frameAnimListB[offset->frame];
        } else {
            obj->anim = x01_frameAnimListA[offset->frame];
        }
        if (obj->dirFlags & 1) {
            angle = g_PlayerRotZ + 128;
            angle -= offset->angle;
            angle &= 255;
        } else {
            angle = g_PlayerRotZ + offset->angle;
            angle &= 255;
        }
        dx = Math_CosScale(angle, offset->distance);
        dy = Math_SinScale(angle, offset->distance);
        *(s16 *)((u8 *)obj->xRef + 2) = g_PlayerXRef[1] + dx;
        *(s16 *)((u8 *)obj + 0x16) = g_PlayerY + dy;
        *(s16 *)((u8 *)obj->xRef2 + 2) = g_PlayerZRef[1];
        *(s32 *)((u8 *)obj + 0x8C) = g_PlayerRotZ;
        obj->depth = g_PlayerDepth + offset->layer;
        if (g_PlayerHitFlag) {
            g_EventLocked = 1;
            obj->parent = Text_CreateAtPos(2, 12, 128, 108);
            obj->substate2 = 2;
        }
        break;
    case 2:
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            g_EventLocked = 0;
            g_HudHidden = 0;
            g_InputLocked = 0;
            g_PlayerState = 1;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *x01_npcAnimF, *x01_npcAnimA;
extern void *x01_npcAnimN, *x01_npcAnimM, *x01_npcAnimK, *x01_npcAnimJ;
extern volatile u32 sp_AuxSpriteModel1;
extern u16 g_X01SolvedBits;

/* Select the area animation and retire both objects if the progress bit is set. */
void x01_SelectAreaAnimRetireObjs(Obj *obj) {
    /* Scalar bounds stores keep the stage read after the writes. */
    *(s16 *)((u8 *)obj + 0x6C) = 8;
    *(s16 *)((u8 *)obj + 0x6E) = 16;
    *(s16 *)((u8 *)obj + 0x70) = 8;
    *(s16 *)((u8 *)obj + 0x72) = 16;
    if (*(s32 *)&g_Stage == 0x20001) {
        obj->tpage = 2;
    } else {
        obj->tpage = 1;
    }
    if (g_Stage == 1 && g_Area < 2) {
        obj->model = sp_CommonSpriteModel;
        switch (obj->subtype) {
        case 2:
            obj->anim = x01_npcAnimN;
            break;
        case 3:
            obj->anim = x01_npcAnimM;
            break;
        default:
            obj->anim = x01_npcAnimF;
            break;
        }
    } else {
        obj->model = sp_AuxSpriteModel1;
        switch (obj->subtype) {
        case 2:
            obj->anim = x01_npcAnimK;
            break;
        case 3:
            obj->anim = x01_npcAnimJ;
            break;
        default:
            obj->anim = x01_npcAnimA;
            break;
        }
    }
    obj->renderFlags = 0;
    obj->dispatchList |= 0x80;
    Anim_ReloadCountdown(obj);
    obj->state++;
    if ((g_X01SolvedBits >> (obj->variant - 1)) & 1) {
        obj->state = 3;
        obj->child->state = 3;
    }
}

extern void *x01_npcAnimL, *x01_npcAnimE;

/* Walk for sixty ticks before turning, or face the player when interrupted. */
void x01_WalkSixtyTicksTurningFace(Obj *obj) {
    switch (obj->substate) {
    case 0:
        if (g_Stage == 1 && g_Area < 2) {
            break;
        }
        switch (obj->substate2) {
        case 0:
            /* Keep both writes ahead of the animation pointer read. */
            *(s16 *)((u8 *)obj + 0x20) = 60;
            *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceA;
            obj->anim = x01_npcAnimL;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
            /* fall through */
        case 1:
            Anim_Tick(obj);
            Obj_MoveXByFacingTable(obj);
            if (--obj->timer <= 0) {
                obj->anim = x01_npcAnimE;
                Anim_ReloadCountdown(obj);
                obj->substate2++;
            }
            break;
        case 2:
            if (Anim_Tick(obj)) {
                obj->substate2 = 0;
                obj->dirFlags ^= 1;
            }
            break;
        }
        break;
    case 1:
        if (g_Stage == 1 && g_Area < 2) {
            break;
        }
        if (!obj->substate2) {
            obj->brightness = obj->dirFlags;
            /* Store facing before loading the turn animation. */
            *(s16 *)((u8 *)obj + 0x2E) = obj->xRef->h.i > g_PlayerXRef[1];
            obj->anim = x01_npcAnimE;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    }
}

extern u8 g_DwarfRescueSlots[], g_DwarfVariantSlots[], g_DwarfSlotVariants[];

/* Claim the first unused slot and replace references to this variant in the other slots. */
void x01_ClaimFirstUnusedSlotReplace(Obj *obj) {
    s32 unused[4]; /* Keep the original local frame. */
    s16 i;

    for (i = 0; g_DwarfRescueSlots[i] && i < 7; i++) {
    }
    if (i >= 7) {
        g_DwarfVariantSlots[obj->variant] = (Rand() & 1) - 100;
    } else {
        /* Assign the variant before marking the slot occupied. */
        *(volatile u8 *)&g_DwarfVariantSlots[obj->variant] = i - 108;
        *(volatile u8 *)&g_DwarfRescueSlots[i] = 1;
    }
    for (i = 0; i < 7; i++) {
        if (g_DwarfSlotVariants[i] == obj->variant + 147) {
            g_DwarfSlotVariants[i] = (Rand() & 1) - 100;
        }
    }
}

/* Record the variant, cap the progress counter and assign the next available slot. */
void x01_RecordVariantCapProgCounter(Obj *obj) {
    u8 *progress;
    u8 variant = obj->variant;

    if (variant) {
        u16 *flags = &g_X01SolvedBits;
        *flags |= 1 << (variant - 1);
    }
    progress = &g_EvSaveTheDwarves;
    if (++(*progress) > 8) {
        *progress = 8;
    } else {
        Text_AllocObject(*progress - 1, 2);
    }
    switch (obj->variant) {
    case 1:
        g_DwarfRescueSlots[1] = 1;
        break;
    case 2:
        g_DwarfRescueSlots[0] = 1;
        break;
    case 3:
        g_DwarfRescueSlots[3] = 1;
        break;
    case 4:
        g_DwarfRescueSlots[2] = 1;
        break;
    case 5:
        g_DwarfRescueSlots[4] = 1;
        break;
    case 6:
        g_DwarfRescueSlots[5] = 1;
        break;
    case 7:
        g_DwarfRescueSlots[6] = 1;
        break;
    }
    x01_ClaimFirstUnusedSlotReplace(obj);
}

extern void *x01_npcAnimH, *x01_npcAnimC, *x01_npcAnimG, *x01_npcAnimB;

/* Pause at the first jump's peak, turn on landing and continue jumping. */
void x01_PauseFirstJumpsPeakTurn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        g_HudHidden = 1;
        g_EventLocked = 1;
        obj->dirFlags = obj->xRef->h.i > g_PlayerXRef[1];
        switch (obj->subtype) {
        case 2:
        case 3:
            obj->child->state = 3;
            break;
        }
        x01_RecordVariantCapProgCounter(obj);
        obj->active = 4;
        /* Keep the pointer store ahead of the stage read. */
        *(void **)((u8 *)obj + 0x28) = g_MoveTableBounceA;
        if (g_Stage == 1 && g_Area < 2) {
            obj->anim = x01_npcAnimG;
        } else {
            obj->anim = x01_npcAnimB;
        }
        Anim_ReloadCountdown(obj);
        obj->hitFlag = 0;
        obj->velX2 = obj->dirFlags & 1 ? -288 : 288;
        obj->velY2 = -256;
        obj->timer = 60;
        obj->substate2 = 1;
        break;
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer <= 0) {
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 1280) {
            obj->velY2 = 1280;
        }
        if (obj->hitFlag | Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + (obj->boxH - obj->boxHalfH)))) {
            if (g_Stage == 1 && g_Area < 2) {
                obj->anim = x01_npcAnimH;
            } else {
                obj->anim = x01_npcAnimC;
            }
            Anim_ReloadCountdown(obj);
            obj->dirFlags = g_PlayerXRef[1] < obj->xRef->h.i;
            obj->substate2++;
        }
        break;
    case 4:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 5:
        obj->active = 4;
        if (g_Stage == 1 && g_Area < 2) {
            obj->anim = x01_npcAnimG;
        } else {
            obj->anim = x01_npcAnimB;
        }
        Anim_ReloadCountdown(obj);
        switch (g_Area) {
        case 0:
        case 1:
        case 4:
            obj->dirFlags = 0;
            break;
        case 2:
        case 3:
        case 5:
            obj->dirFlags = 1;
            break;
        }
        obj->velX2 = obj->dirFlags & 1 ? -512 : 512;
        obj->velY2 = -768;
        obj->substate2++;
        /* fall through */
    case 6:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        break;
    case 7:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + (obj->boxH - obj->boxHalfH)))) {
            obj->substate2 = 5;
        }
        break;
    }
    if (!obj->inView) {
        g_HudHidden = 0;
        g_EventLocked = 0;
        g_InputLocked = 0;
        obj->state = 3;
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

/* Advance the event, wait for the animation and jump repeatedly until inactive. */
void x01_AdvanceEventWaitAnimJump(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        switch (obj->subtype) {
        case 2:
        case 3:
            obj->child->state = 3;
            break;
        }
        x01_RecordVariantCapProgCounter(obj);
        obj->active = 4;
        if (g_Stage == 1 && g_Area < 2) {
            obj->anim = x01_npcAnimH;
        } else {
            obj->anim = x01_npcAnimC;
        }
        Anim_ReloadCountdown(obj);
        obj->dirFlags = obj->xRef->h.i > g_PlayerXRef[1];
        obj->timer = 60;
        obj->substate2 = 1;
        break;
    case 1:
        if (--obj->timer <= 0) {
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_HudHidden = 1;
            obj->substate2++;
        }
        break;
    case 2:
        if (Anim_Tick(obj)) {
            obj->substate2++;
        }
        break;
    case 3:
        obj->active = 4;
        switch (g_Area) {
        case 0:
        case 1:
        case 4:
            obj->dirFlags = 0;
            break;
        case 2:
        case 3:
        case 5:
            obj->dirFlags = 1;
            break;
        }
        if (g_Stage == 1 && g_Area < 2) {
            obj->anim = x01_npcAnimG;
        } else {
            obj->anim = x01_npcAnimB;
        }
        Anim_ReloadCountdown(obj);
        obj->velX2 = obj->dirFlags & 1 ? -512 : 512;
        obj->velY2 = -768;
        obj->substate2++;
        /* fall through */
    case 4:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) {
            obj->substate2++;
        }
        break;
    case 5:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, (s16)(obj->y.h.i + (obj->boxH - obj->boxHalfH)))) {
            obj->substate2 = 3;
        }
        break;
    }
    if (!obj->inView) {
        g_EventLocked = 0;
        g_InputLocked = 0;
        g_HudHidden = 0;
        obj->state = 3;
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

extern void *x01_npcAnimI, *x01_npcAnimD;

/* Choose the stage-specific model and dispatch animation and movement by subtype. */
void x01_ChooseStageSpecificModelDispatch(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (!obj->subtype) {
            /* Scalar stores keep the stage and animation reads after each setup step. */
            *(s16 *)((u8 *)obj + 0x6C) = 8;
            *(s16 *)((u8 *)obj + 0x6E) = 16;
            *(s16 *)((u8 *)obj + 0x70) = 8;
            *(s16 *)((u8 *)obj + 0x72) = 16;
            *(s16 *)((u8 *)obj + 0x1E) = 1;
            *((u8 *)obj + 0xD) = 0;
            if (g_Stage == 1 && g_Area < 2) {
                *(s32 *)((u8 *)obj + 0x3C) = sp_CommonSpriteModel;
                obj->anim = x01_npcAnimI;
            } else {
                *(s32 *)((u8 *)obj + 0x3C) = sp_AuxSpriteModel1;
                obj->anim = x01_npcAnimD;
            }
            obj->dispatchList |= 0x80;
            Anim_ReloadCountdown(obj);
            obj->state++;
        } else {
            x01_SelectAreaAnimRetireObjs(obj);
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            if (!obj->subtype) {
                x01_WalkSixtyTicksTurningFace(obj);
            } else {
                if (*(s32 *)&g_Stage == 0x20001) {
                    obj->tpage = 2;
                } else {
                    obj->tpage = 1;
                }
                switch (obj->subtype) {
                case 1:
                case 4:
                    obj->state = 2;
                    obj->substate = 0;
                    obj->substate2 = 0;
                    break;
                case 2:
                case 3:
                    Anim_Tick(obj);
                    break;
                }
            }
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        if (*(s32 *)&g_Stage == 0x20001) {
            obj->tpage = 2;
        } else {
            obj->tpage = 1;
        }
        switch (obj->subtype) {
        case 0:
            switch (obj->substate) {
            case 0:
                obj->substate = 1;
                break;
            case 1:
                Anim_Tick(obj);
                break;
            case 3:
                x01_FollowPlayerRunEvent12(obj);
                break;
            case 4:
                if (obj->inView) {
                    break;
                }
                /* fall through */
            case 2:
                obj->state = 3;
                break;
            }
            break;
        case 1:
        case 2:
            x01_PauseFirstJumpsPeakTurn(obj);
            break;
        case 3:
        case 4:
            x01_AdvanceEventWaitAnimJump(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}


/* Spawn a numbered type 0x16 object if its progress bit is clear. */
Obj *x01_SpawnNumberedStageActor(s16 flags, s16 value, s16 number, s16 x, s16 y, s16 z) {
    Obj *obj;

    if (number && !((g_X01SolvedBits >> (number - 1)) & 1)) {
        obj = Actor_AllocEnemy();
        if (obj) {
            obj->active = 1;
            obj->type = OBJ_ENEMY_X01_STAGE_MODEL_ACTOR;
            obj->x.w = (u32)x << 16;
            obj->y.w = (u32)y << 16;
            obj->z.w = (u32)z << 16;
            obj->dirFlags = flags & 1;
            obj->subtype = (flags >> 1) + 1;
            obj->originZ = value;
            /* Keep these scalar stores ahead of the stage check. */
            *(u16 *)((u8 *)obj + 0x1E) = 1;
            obj->variant = number;
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            obj->renderFlags = 0;
            obj->drawMode = 2;
            if (g_Stage == 1 && g_Area < 2) {
                obj->model = *(s32 *)0x1F8002D0;
                obj->anim = x01_npcAnimF;
            } else {
                obj->model = *(s32 *)0x1F8002E4;
                obj->anim = x01_npcAnimA;
            }
            Anim_ReloadCountdown(obj);
            return obj;
        }
    }
    return NULL;
}


/* Spawn a type 0x16 object and select its model and animation by area. */
void x01_SpawnStageModelActor(s32 x, s32 y, s32 z) {
    Obj *obj = Actor_AllocEnemy();

    if (obj) {
        obj->active = 1;
        obj->type = OBJ_ENEMY_X01_STAGE_MODEL_ACTOR;
        /* Scalar stores preserve the order of the stage and animation reads. */
        *(s32 *)((u8 *)obj + 0x10) = (u32)x << 16;
        *(s32 *)((u8 *)obj + 0x14) = (u32)y << 16;
        *(s32 *)((u8 *)obj + 0x18) = (u32)z << 16;
        obj->subtype = 0;
        *(s16 *)((u8 *)obj + 0x1E) = 1;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        if (g_Stage == 1 && g_Area < 2) {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002D0;
            obj->anim = x01_npcAnimI;
        } else {
            *(s32 *)((u8 *)obj + 0x3C) = *(s32 *)0x1F8002E4;
            obj->anim = x01_npcAnimD;
        }
        obj->renderFlags = 0;
        obj->drawMode = 2;
        Anim_ReloadCountdown(obj);
        obj->state = 2;
        obj->substate = 3;
        obj->substate2 = 0;
        obj->dispatchList |= 0x80;
    }
}

extern void *x01_propAnimA;

/* Initialize the sprite only in progress modes 1 and 2. */
void x01_InitSpriteInProgModes(Obj *obj) {
    u32 mode = g_InfoCarriedItemState;

    if (mode && mode < 3) {
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 24;
        obj->boxH = 32;
        obj->rot = 0;
        obj->tpage = 10;
        obj->renderFlags = 0;
        obj->dispatchList |= 0x80;
        /* Store the model before loading the animation. */
        *(s32 *)((u8 *)obj + 0x3C) = sp_StageSpriteModels[0];
        obj->anim = x01_propAnimA;
        obj->drawMode = 2;
        Anim_ReloadCountdown(obj);
        obj->depth = -10;
        obj->state = 1;
    } else {
        obj->state = 3;
    }
}

#ifndef VERSION_JP
/* Occasionally play the area sound, with volume based on player height. */
void x01_AmbientSound(void) {
    if ((u32)((u16)g_PlayerXRef[1] - 0x8AE) < 0x200 && !(Rand() & 0x3F)) {
        s32 y = g_PlayerY;
        s32 volume;

        if (y < -400) {
            volume = 0x7F;
        } else {
            volume = 0x60;
            if (y < -200) {
                volume = 0x70;
            }
        }
        Sound_Play2(0x41, volume);
    }
}
#endif

/* Advance the object animation. */
void x01_AdvanceObjAnim(Obj *obj) {
    Anim_Tick(obj);
}
