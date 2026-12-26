#include "common.h"

/* Roll back and forth, adjusting speed to the slope and pausing at each end. */
void x14_RollBackForthAdjustingSpeed(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->velX = 128;
        obj->timer = 30;
        obj->substate++;
        break;
    case 1:
    case 3:
    case 6:
        if (--obj->timer == -1) {
            obj->substate++;
        }
        break;
    case 2:
        if (g_GameplayActive) {
            obj->substate++;
            if (obj->subtype == 3) {
                obj->timer = 10;
            } else {
                obj->timer = 510;
            }
        }
        break;
    case 4:
        obj->x.w -= obj->velX << 8;
        if (obj->xRef->h.i < g_CamBoundMinX - 150) {
            if (obj->subtype == 3) {
                /* Keep the player base live across the state check. */
                register Obj *player asm("v1") = &g_Player;

                if (g_PlayerContactState == 3) {
                    player->active = 2;
                    g_PlayerState = 2;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    g_PlayerDirFlags = obj->xRef->h.i > g_PlayerXRef[1];
                }
            }
            obj->substate++;
        } else if (obj->xRef->h.i < g_CamBoundMaxX + 160) {
            obj->y.h.i += 4;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + obj->boxHalfH)) {
                obj->moveSpeed = sp_GroundSlope;
            } else {
                obj->moveSpeed = 0;
            }
        } else {
            obj->moveSpeed = 0;
        }
        if (obj->moveSpeed != 0) {
            if (obj->moveSpeed < 0) {
                obj->velX += 32;
                if (obj->velX > 512) {
                    obj->velX = 512;
                }
            } else {
                obj->velX -= 16;
                if (obj->velX < 128) {
                    obj->velX = 128;
                }
            }
        }
        obj->rot -= obj->velX >> 5;
        break;
    case 5:
        obj->x.w -= obj->velX << 8;
        obj->rot -= obj->velX >> 5;
        if (obj->x.h.i < 34) {
            obj->timer = 20;
            obj->substate++;
        }
        break;
    case 7:
        obj->x.w += obj->velX << 8;
        if (obj->xRef->h.i > g_CamBoundMaxX + 150) {
            if (obj->subtype == 3) {
                /* Keep the player base live across the state check. */
                register Obj *player asm("v1") = &g_Player;

                if (g_PlayerContactState == 3) {
                    player->active = 2;
                    g_PlayerState = 2;
                    g_PlayerSubstate = 0;
                    g_PlayerSubstate2 = 0;
                    g_PlayerDirFlags = obj->xRef->h.i > g_PlayerXRef[1];
                }
            }
            obj->substate++;
        } else if (obj->xRef->h.i > g_CamBoundMinX - 160) {
            obj->y.h.i += 4;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + obj->boxHalfH)) {
                obj->moveSpeed = sp_GroundSlope;
            } else {
                obj->moveSpeed = 0;
            }
        } else {
            obj->moveSpeed = 0;
        }
        obj->rot += obj->velX >> 5;
        if (obj->moveSpeed != 0) {
            if (obj->moveSpeed > 0) {
                obj->velX += 32;
                if (obj->velX > 512) {
                    obj->velX = 512;
                }
            } else {
                obj->velX -= 16;
                if (obj->velX < 128) {
                    obj->velX = 128;
                }
            }
        }
        break;
    case 8:
        obj->x.w += obj->velX << 8;
        obj->rot += obj->velX >> 5;
        if (obj->x.h.i > 926) {
            obj->substate = 3;
            obj->timer = 20;
        }
        break;
    }
}

extern u32 sp_ExtraSpriteModels[];
extern void *x14_actionAnims[][3];

void RotMatrix(void *, void *);
void x14_SpawnOneTwoPairsChildren(Obj *, s32);
void x14_MoveAlongFixedAngle(Obj *);
void x14_SplitInSix(Obj *);

/* Initialize and update the sprite and rolling model variants. */
void x14_InitUpdateSpriteRollingModel(Obj *obj) {
    Obj *child;
    GteSVec angles;
    /* Keep both model file loads and the offset table increment separate. */
    register u8 *volatile *base asm("a1");
    register s32 *offsets asm("a0");

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
        case 1:
        case 2:
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 10;
            obj->boxH = 20;
            obj->depth = -9;
            obj->drawMode = 0;
            obj->tpage = 1;
            obj->variant = 0;
            obj->renderFlags = 0;
            obj->model = sp_ExtraSpriteModels[0];
            *(s16 *)&obj->actionId = 0;
            obj->anim = x14_actionAnims[obj->subtype][0];
            Anim_ReloadCountdown(obj);
            break;
        case 3:
            base = &sp_ModelFile;
            offsets = (s32 *)*base;
            offsets++;
            if (g_Area == 7) {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[4];
            } else {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[1];
            }
            obj->active = 2;
            obj->interactFlag = 1;
            obj->boxHalfW = 80;
            obj->boxW = 160;
            obj->boxHalfH = 80;
            obj->boxH = 160;
            obj->drawMode = 17;
            obj->variant = 0;
            x14_SpawnOneTwoPairsChildren(obj, 0);
            child = Actor_AllocProp();
            if (child != NULL) {
                child->active = 1;
                child->type = OBJ_PROP_X14_SMALL_FOLLOWER;
                child->subtype = 0;
                child->originX = 0x150000;
                child->originY = -0x40000;
                child->originZ = -0x5A0000;
                child->xRef->w = obj->xRef->w + child->originX;
                child->y.w = obj->y.w + child->originY;
                child->xRef2->w = obj->xRef2->w + child->originZ;
                child->parent = obj;
            }
            obj->depth = 0;
            break;
        case 4:
            base = &sp_ModelFile;
            offsets = (s32 *)*base;
            offsets++;
            if (g_Area == 7) {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[3];
            } else {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[0];
            }
            obj->active = 2;
            obj->interactFlag = 1;
            obj->boxHalfW = 56;
            obj->boxW = 112;
            obj->boxHalfH = 56;
            obj->boxH = 112;
            obj->drawMode = 17;
            obj->variant = 0;
            x14_SpawnOneTwoPairsChildren(obj, 1);
            obj->depth = 0;
            break;
        }
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->state++;
        break;
    case 1:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        switch (obj->subtype) {
        case 0:
        case 1:
        case 2:
            x14_MoveAlongFixedAngle(obj);
            Obj_DispatchIfVisible(obj);
            break;
        case 3:
        case 4:
            Gte_CopyBaseCameraMatrix(obj->pad48);
            angles.x = obj->rotX;
            angles.y = obj->rotY;
            angles.z = obj->rot;
            RotMatrix(&angles, obj->pad48);
            Obj_DispatchIfVisibleMargin(obj, obj->boxHalfW);
            if (g_InputLocked != 1) {
                x14_RollBackForthAdjustingSpeed(obj);
            }
            break;
        }
        break;
    case 2:
        switch (obj->subtype) {
        case 0:
        case 1:
        case 2:
            x14_SplitInSix(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn type 0x48 at the camera offset with the parent's Z position. */
s32 x14_SpawnBossPigBag(Obj *obj) {
    Obj *child = Actor_AllocEnemy();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->active = 1;
        child->type = OBJ_ENEMY_BOSS_PIG_BAG;
        child->subtype = 0;
        child->variant = 0;
        child->x.w = (u32)(sp_ViewLeft + 160) << 16;
        child->y.w = (u32)(sp_ViewY[0] - 240) << 16;
        z = (u32)obj->z.h.i << 16;
        child->z.w = z;
    }
    return z;
}

typedef struct {
    s16 x, y, unk4, unk6;
} X14SpawnPoint;

extern X14SpawnPoint x14_spawnPointsA[], x14_spawnPointsB[];

void x14_SpawnBossPairedBurstSub3(s16, s16, s16);

/* Choose a nearby spawn point, then spawn a pair facing opposite directions. */
void x14_ChooseSpawnPtSpawnPair(Obj *obj) {
    X14SpawnPoint *point;
#ifdef VERSION_JP
    /* Keep obj in s2 so found stays in s1 and i stays in s0 without US x14_SpawnBossPairedBurstSub3. */
    register Obj *o asm("s2") = obj;
    s32 count, i, found, idx, x, y;
#else
    Obj *o = obj;
    s32 count, i, found, idx, x, y;
#endif
    Obj *child;

    if (g_EventLocked == 1) {
        return;
    }
    point = x14_spawnPointsA;
    if (g_Area == 7) {
        point = x14_spawnPointsB;
    }
    o->slopeAngle = 0;
    count = 0;
    idx = 0;
    /* A label keeps GCC from hoisting the scratchpad reads out of the loop. */
scan:
    {
        found = (u16)(point->x - sp_CamPosX + 158) < 317 &&
                (u16)(point->y - sp_CamPosY + 70) < 171;
        point++;
        count += found;
        o->slopeAngle |= found << idx;
        if (++idx < 16) {
            goto scan;
        }
    }
    found = 0;
    if (count) {
        for (i = 0; i < 8; i++) {
            idx = Rand() & 15;
            if ((o->slopeAngle >> idx) & 1) {
                *(s16 *)o->padAE = idx;
                found = 1;
                break;
            }
        }
        if (!found) {
#ifdef VERSION_JP
            s32 mask = o->slopeAngle;

            for (i = 0; i < 16; i++) {
                if ((mask >> i) & 1) {
                    *(s16 *)o->padAE = i;
                    break;
                }
            }
#else
            for (i = 0; i < 16; i++) {
                if ((o->slopeAngle >> i) & 1) {
                    *(s16 *)o->padAE = i;
                    break;
                }
            }
#endif
        }
    } else {
        *(s16 *)o->padAE = 0;
    }
    point = x14_spawnPointsA;
    if (g_Area == 7) {
        point = x14_spawnPointsB;
    }
    point += *(s16 *)o->padAE;
    o->x.h.i = o->velX2 = point->x;
    o->velY2 = point->y;
    *(s16 *)&o->actionId = point->unk4;
    o->substate++;
    x = point->x << 16;
    y = point->y << 16;
#ifdef VERSION_JP
    for (i = 0; i < 2; i++) {
        child = Actor_AllocEffect();
        if (child != NULL) {
            child->active = 2;
            child->type = OBJ_EFFECT_BOSS_TIMED_SPRITE;
            child->dirFlags = i;
            child->x.w = x;
            child->y.w = y;
            child->z.w = 0;
        }
    }
#else
    for (found = 0; found < 2; found++) {
        child = Actor_AllocEffect();
        if (child != NULL) {
            child->active = 2;
            child->type = OBJ_EFFECT_BOSS_TIMED_SPRITE;
            child->dirFlags = found & 1;
            child->x.w = x;
            child->y.w = y;
            child->z.w = 0;
        }
    }
    x14_SpawnBossPairedBurstSub3(point->x, point->y, 0);
#endif
    Sound_PlayGetChannel(g_Area == 7 ? 245 : 233);
}
