#include "x14.h"

extern u8 g_HudHidden;

/* Spawn type 0x4F and reset the animation state when the timer expires. */
void x14_AttackBossAimedShot(Obj *obj) {
    X14EventWork *work = (X14EventWork *)&obj->animSelect;

    switch (obj->substate3) {
    case 0:
        obj->active = 2;
#ifndef VERSION_JP
        g_PlayerControlMode = 0;
#endif
        g_HudHidden = 1;
        g_EventLocked = 1;
        x14_LoadAnimFourBoundingValues(obj, 20);
        obj->substate3++;
        x14_PlayAreaSound();
        break;
    case 1:
        if (Anim_Tick(obj)) {
            x14_LoadAnimFourBoundingValues(obj, 21);
            obj->substate3++;
        }
        break;
    case 2:
        if (Anim_Tick(obj)) {
            x14_SpawnBossSparkEffect(obj);
            g_BossIntroFlag = 0;
            x14_PickAnimBoundsBits1(obj);
#ifndef VERSION_JP
            x14_SpawnChildParentPosSubstate(obj);
#endif
            obj->substate3++;
            x14_PlayAreaSound2();
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            X14Timing *timing = (X14Timing *)obj->child;
            s32 index = *(s16 *)obj->padAE;

            obj->substate3++;
            timing += index;
            obj->timer = timing->delay;
            x14_LoadAnimFourBoundingValues(obj, 18);
        }
        break;
    case 4:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate = 0;
            obj->substate2 = 0;
            obj->substate3 = 0;
            work->active = 1;
        }
        break;
    }
}

/* Spawn type 0x43 at the parent's integer coordinates. */
s32 x14_SpawnBossGrabSpin(Obj *obj) {
    Obj *child = Actor_AllocEnemy();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->active = 1;
        child->type = OBJ_ENEMY_BOSS_GRAB_SPIN;
        child->subtype = obj->dirFlags & 1;
        child->animSelect = obj->dirFlags & 1;
        child->x.h.i = obj->x.h.i;
        child->y.h.i = obj->y.h.i;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

s16 Coll_ProbeSideB(u8 *, s16, s16);
extern void *x14_subtypeAnims[];

/* Carry and rotate the player, then release on contact or separation. */
void x14_CarryRotPlayerReleaseOn(Obj *obj) {
    Obj *player = &g_Player;
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->boxHalfW = 24;
        obj->boxW = 48;
        obj->boxHalfH = 64;
        obj->boxH = 112;
        obj->depth = -16;
        obj->velX2 = 128;
        obj->drawMode = 10;
        obj->tpage = 1;
        obj->renderFlags = 128;
        obj->scriptControl = 0;
        obj->actionFlag = 0;
        obj->ceilingHitSide = 0;
        obj->eventFlag = 0;
        obj->dirFlags = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->model = sp_ExtraSpriteModels[0];
        obj->anim = x14_subtypeAnims[obj->subtype];
        Anim_ReloadCountdown(obj);
        obj->timer = 20;
        if (obj->animSelect) {
            obj->velX = -512;
        } else {
            obj->velX = 512;
        }
        obj->velY = 0;
        obj->timer2 = 0;
        break;
    case 1:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        if (obj->substate != 0) {
            break;
        }
        if (!obj->timer) {
            u8 value;

            /* Keep the signed byte clamp and the separate write to each channel. */
            obj->actionFlag += 2;
            if (obj->actionFlag >= 192) {
                *(s8 *)&obj->actionFlag = (s8)192;
            }
            value = obj->actionFlag;
            obj->actionFlag = value;
            obj->ceilingHitSide = value;
            obj->velY += 8;
            if (obj->velY > 256) {
                obj->velY = 256;
            }
            if (obj->velX < 0) {
                obj->velX += 8;
                if (obj->velX >= -256) {
                    obj->velX = -256;
                }
            } else {
                obj->velX -= 8;
                if (obj->velX <= 256) {
                    obj->velX = 256;
                }
            }
        } else {
            obj->timer--;
        }
        obj->xRef->w += obj->velX << 8;
        obj->y.w -= obj->velY << 8;
        if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            obj->active = 2;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
        } else {
            s16 outside;

            if (obj->xRef->h.i < g_CamBoundMinX - 160) {
                outside = 1;
            } else if (obj->xRef->h.i > g_CamBoundMaxX + 160) {
                outside = 1;
#ifdef VERSION_EU
            } else if (obj->y.h.i > g_CamBoundMaxY + 128) {
                outside = 1;
            } else {
                outside = obj->y.h.i < g_CamBoundMinY - 128;
            }
#else
            } else if (obj->y.h.i > g_CamBoundMaxY + 120) {
                outside = 1;
            } else {
                outside = obj->y.h.i < g_CamBoundMinY - 120;
            }
#endif
            if (outside) {
                obj->active = 2;
                obj->state = 3;
            }
        }
        if (obj->scriptControl) {
            s16 dx, target, x, overlap;
            s32 delta;

            player->xRef->w += obj->velX << 8;
            player->y.w -= obj->velY << 8;
            player->active = 6;
            if (obj->subtype) {
                player->rot += 20;
            } else {
                player->rot -= 20;
            }
            player->rot = *(u8 *)&player->rot;
            /* Narrow the difference before testing either limit. */
            target = obj->xRef->h.i;
            x = player->xRef->h.i;
            if (target != x) {
                if (target > x) {
                    do {
                        delta = (s16)(target - x);
                    } while (0);
                    if (delta > 3) {
                        dx = 3;
                    } else {
                        dx = delta;
                    }
                } else {
                    do {
                        delta = (s16)(target - x);
                    } while (0);
                    if (delta >= -3) {
                        dx = delta;
                    } else {
                        dx = -3;
                    }
                }
            } else {
                dx = 0;
            }
            player->xRef->h.i += dx;
            player->y.h.i += 6;
            if (Coll_ProbeSideB((u8 *)player, player->xRef->h.i, player->y.h.i)) {
                player->y.h.i -= 6;
                obj->state = 2;
            }
            if ((u16)((player->xRef->h.i - obj->xRef->h.i) + (obj->boxHalfW + player->boxHalfW)) >
                    obj->boxW + player->boxW) {
                overlap = 0;
            } else {
                overlap = (u16)((player->y.h.i - obj->y.h.i) + (obj->boxHalfH + player->boxHalfH)) <=
                          player->boxH + obj->boxH + 64;
            }
            if (!overlap || obj->state != 1) {
                player->active = 1;
                player->state = 1;
                player->substate = 62;
                player->substate2 = 0;
                obj->active = 2;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
                obj->scriptControl = 0;
            }
        }
        break;
    case 2:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        obj->velX2 -= 4;
        if (obj->velX2 < 0) {
            obj->velX2 = 0;
            obj->state++;
        } else {
            Obj_CullOffscreenWide(obj, 80);
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern s16 x14_bossShotVels[];

/* Spawn three objects with the selected facing, offsets and initial speeds. */
void x14_SpawnThreeObjsFacingOffsets(Obj *parent, s32 flags) {
    s32 offset, facing, i;

    if ((flags & 3) == 2) {
        offset = -36;
        facing = 1;
    } else {
        offset = 36;
        facing = 0;
    }
    for (i = 0; i < 3; i++) {
        Obj *obj = Actor_AllocEnemy();

        if (obj) {
            obj->active = 2;
            obj->type = OBJ_ENEMY_BOSS_FALLING_HAZARD;
            obj->subtype = i + 1;
            obj->dirFlags = facing;
            obj->velX = x14_bossShotVels[i * 2];
            if ((flags & 3) == 1) {
                obj->velX = -obj->velX;
            }
            obj->velY = x14_bossShotVels[i * 2 + 1];
            if (!(flags & 4)) {
                obj->x.h.i = parent->x.h.i + offset;
                obj->variant = 0;
            } else {
                obj->velY -= 512;
                obj->variant = 1;
                obj->x.h.i = parent->x.h.i;
            }
            obj->y.h.i = parent->y.h.i;
            obj->z.h.i = parent->z.h.i;
        }
    }
}

/* Bounce off a wall, scatter fragments and report ground contact. */
s32 x14_BounceOffWallScatterFragments(Obj *obj) {
    s32 side;
    s32 dx;
    s16 collision;

    if (obj->originZ < 192) {
        side = 2;
        dx = -36;
    } else {
        side = 1;
        dx = 36;
    }
#ifndef VERSION_JP
    if (obj->originZ != 192)
#endif
    {
        collision = Coll_ClassifySideContact(obj, obj->xRef->h.i + dx, obj->y.h.i);
        if (collision && side == collision && !*(s16 *)&sp_GroundSurface) {
            obj->originZ = (128 - obj->originZ) & 255;
            Effect_Spawn(1, obj->x.h.i + dx, obj->y.h.i, obj->z.h.i);
            {
                s32 offset, facing, i;

                if ((side & 3) == 2) {
                    offset = -36;
                    facing = 1;
                } else {
                    offset = 36;
                    facing = 0;
                }
                for (i = 0; i < 3; i++) {
                    Obj *child = Actor_AllocEnemy();

                    if (child) {
                        child->active = 2;
                        child->type = OBJ_ENEMY_BOSS_FALLING_HAZARD;
                        child->subtype = i + 1;
                        child->dirFlags = facing;
                        child->velX = x14_bossShotVels[i * 2];
                        if ((side & 3) == 1) {
                            child->velX = -child->velX;
                        }
                        child->velY = x14_bossShotVels[i * 2 + 1];
                        if (!(side & 4)) {
                            child->x.h.i = obj->x.h.i + offset;
                            child->variant = 0;
                        } else {
                            child->velY -= 512;
                            child->variant = 1;
                            child->x.h.i = obj->x.h.i;
                        }
                        child->y.h.i = obj->y.h.i;
                        child->z.h.i = obj->z.h.i;
                    }
                }
            }
            Effect_SpawnBurstEmitter(0, (s16)(obj->x.h.i + dx), obj->y.h.i, obj->z.h.i);
            obj->velY -= obj->velY >> 2;
        }
    }
    if (Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, (s16)(obj->y.h.i + 36)) && !*(s16 *)&sp_GroundSurface) {
        {
            s32 i, facing = 0;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 2;
                    child->type = OBJ_ENEMY_BOSS_FALLING_HAZARD;
                    child->subtype = i + 1;
                    child->dirFlags = facing;
                    child->velX = x14_bossShotVels[i * 2];
                    child->velX = -child->velX;
                    child->velY = x14_bossShotVels[i * 2 + 1];
                    child->velY -= 512;
                    child->variant = 1;
                    child->x.h.i = obj->x.h.i;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                }
            }
        }
        {
            s32 i, facing = 1;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 2;
                    child->type = OBJ_ENEMY_BOSS_FALLING_HAZARD;
                    child->subtype = i + 1;
                    child->dirFlags = facing;
                    child->velX = x14_bossShotVels[i * 2];
                    child->velY = x14_bossShotVels[i * 2 + 1];
                    child->velY -= 512;
                    child->variant = 1;
                    child->x.h.i = obj->x.h.i;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                }
            }
        }
        Effect_SpawnBurstEmitter(2, obj->x.h.i, (s16)(obj->y.h.i + 36), obj->z.h.i);
        return 1;
    }
    return 0;
}

/* Spawn type 0x46 at a camera offset using the parent's integer Z. */
s32 x14_SpawnBossFallingHazard(Obj *obj) {
    Obj *child = Actor_AllocEnemy();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->active = 1;
        child->type = OBJ_ENEMY_BOSS_FALLING_HAZARD;
        child->subtype = 0;
        child->variant = 0;
        child->x.h.i = sp_ViewLeft + 160;
        child->y.h.i = sp_ViewY[0] - 240;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

extern s16 x14_randViewOffsetXA[];
extern s16 x14_randOriginZ[];

/* Start above the camera, accelerate and spin until ground contact. */
void x14_StartCamAccelSpinGround(Obj *obj) {
    s16 dx;
    s16 dy;

    switch (obj->substate) {
    case 0:
        obj->xRef->h.i = sp_ViewLeft + x14_randViewOffsetXA[Rand() & 7];
        obj->y.h.i = sp_ViewY[0] - 240;
        obj->originZ = x14_randOriginZ[Rand() & 7];
        obj->velX = 0;
        obj->substate++;
        if (g_Area == 7) {
            Sound_PlayGetChannel(240);
        } else {
            Sound_PlayGetChannel(207);
        }
        break;
    case 1:
        dx = (obj->velX * g_CosTable256[obj->originZ]) >> 12;
        dy = (obj->velX * g_SinTable256[obj->originZ]) >> 12;
        obj->xRef->w += dx << 8;
        obj->y.w += dy << 8;
        obj->velX += 32;
        if (obj->velX > 0x480) {
            obj->velX = 0x480;
        }
        if (((obj->originZ - 64) & 255) > 128) {
            obj->rot = (obj->rot + 64) & 0xFFF;
        } else {
            obj->rot = (obj->rot - 64) & 0xFFF;
        }
        if (x14_BounceOffWallScatterFragments(obj)) {
            obj->substate++;
        }
        break;
    case 2:
        obj->state++;
        break;
    }
}

extern u8 x14_subtypeVelY2[];

/* Move and spin a type 0x46 fragment, then blink near the end of its timer. */
void x14_MoveSpinBossFragment(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->timer = (Rand() & 0x30) + 90;
        obj->substate++;
        obj->velY2 = x14_subtypeVelY2[obj->subtype];
        if (obj->variant) {
            if (obj->velX < 0) {
                obj->velX -= 128;
            } else {
                obj->velX += 128;
            }
        }
        break;
    case 1:
        obj->inView = 1;
        obj->xRef->w += obj->velX * 256;
        obj->velY += obj->velY2;
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY * 256;
        if (obj->dirFlags) {
            obj->rot = (obj->rot + 128) & 0xFFF;
        } else {
            obj->rot = (obj->rot - 128) & 0xFFF;
        }
        if (obj->timer < 40) {
            if ((sp_FrameCount + sp_LoopIdx) & 1) {
                obj->inView = 1;
            } else {
                obj->inView = 0;
            }
        }
        if (--obj->timer == -1) {
            obj->state++;
        }
        break;
    }
    if (obj->inView) {
        Obj_DispatchIfVisible(obj);
    }
}

/* Select the model and bounds for the falling object or its fragments. */
void x14_SelectModelBoundsFallingObj(Obj *obj) {
    /* Keep both model file loads and the offset table increment separate. */
    u8 *volatile *base;
    s32 *offsets;

    switch (obj->state) {
    case 0:
        if (!obj->subtype) {
            base = &sp_ModelFile;
            offsets = (s32 *)*base;
            offsets++;
            if (g_Area == 7) {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[2];
            } else {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[1];
            }
            obj->interactFlag = 1;
            obj->boxHalfW = 28;
            obj->boxW = 56;
            obj->boxHalfH = 28;
            obj->boxH = 56;
        } else {
            base = &sp_ModelFile;
            offsets = (s32 *)*base;
            offsets++;
            if (g_Area == 7) {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[1];
            } else {
                *(u8 **)((u8 *)obj + 0xA0) = *base + offsets[0];
            }
            obj->interactFlag = 1;
            obj->boxHalfW = 6;
            obj->boxW = 12;
            obj->boxHalfH = 6;
            obj->boxH = 12;
        }
        obj->drawMode = 17;
        obj->depth = 0;
        obj->variant = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->state++;
        break;
    case 1:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
        } else if (!obj->subtype) {
            Obj_DispatchIfVisible(obj);
            x14_StartCamAccelSpinGround(obj);
        } else {
            x14_MoveSpinBossFragment(obj);
        }
        break;
    case 2:
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn type 0x47 beside the parent and set its direction. */
s32 x14_SpawnBossRollingShot(Obj *obj, u8 index) {
    Obj *child = Actor_AllocEnemy();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 angle asm("v0") = (s32)child;
    s16 x, dx, dy;

    if (child) {
        child->active = 1;
        child->type = OBJ_ENEMY_BOSS_ROLLING_SHOT;
        child->subtype = index;
        child->variant = 0;
        if (obj->dirFlags & 1) {
            child->x.w = (u32)(obj->x.h.i - 32) << 16;
        } else {
            child->x.w = (u32)(obj->x.h.i + 32) << 16;
        }
        child->y.w = (u32)(obj->y.h.i - 4) << 16;
        x = child->x.h.i;
        /* Keep the Z store ahead of the direction inputs. */
        *(volatile s32 *)&child->z.w = (u32)obj->z.h.i << 16;
        dx = sp_CameraX - x;
        dy = sp_CameraY - child->y.h.i;
        angle = Math_Atan2(dx, dy) & 255;
        child->originZ = angle;
    }
    return angle;
}

/* Spawn six type 0x47 objects with the parent's appearance and position. */
void x14_SpawnSixBossRollingShots(Obj *parent, u8 subtype) {
    s32 i;

    for (i = 0; i < 6; i++) {
        Obj *child = Actor_AllocEnemy();

        if (child) {
            child->active = 2;
            child->type = OBJ_ENEMY_BOSS_ROLLING_SHOT;
            child->subtype = subtype;
            child->variant = i + 1;
            child->state = 2;
            child->drawMode = parent->drawMode;
            child->tpage = parent->tpage;
            child->renderFlags = parent->renderFlags;
            child->model = parent->model;
            child->depth = parent->depth;
            child->x.w = parent->x.h.i << 16;
            child->y.w = parent->y.h.i << 16;
            child->z.w = parent->z.h.i << 16;
        }
    }
}

/* Spawn one of two pairs of children at fixed offsets. */
void x14_SpawnOneTwoPairsChildren(Obj *parent, s32 variant) {
    switch ((s16)variant) {
    case 0:
        {
            Obj *child = Actor_AllocProp();

            if (child) {
                child->active = 1;
                child->type = OBJ_PROP_X14_LARGE_FOLLOWER;
                child->subtype = 0;
                child->originX = -53 * 65536;
                child->originY = -25 * 65536;
                child->originZ = -90 * 65536;
                child->xRef->w = parent->xRef->w + child->originX;
                child->y.w = parent->y.w + child->originY;
                child->xRef2->w = parent->xRef2->w + child->originZ;
                child->parent = parent;
            }
        }
        {
            Obj *child = Actor_AllocProp();

            if (child) {
                child->active = 1;
                child->type = OBJ_PROP_X14_LARGE_FOLLOWER;
                child->subtype = 0;
                child->originX = -3 * 65536;
                child->originY = 68 * 65536;
                child->originZ = -90 * 65536;
                child->xRef->w = parent->xRef->w + child->originX;
                child->y.w = parent->y.w + child->originY;
                child->xRef2->w = parent->xRef2->w + child->originZ;
                child->parent = parent;
            }
        }
        break;
    case 1:
        {
            Obj *child = Actor_AllocProp();

            if (child) {
                child->active = 1;
                child->type = OBJ_PROP_X14_LARGE_FOLLOWER;
                child->subtype = 0;
                child->originX = 19 * 65536;
                child->originY = -43 * 65536;
                child->originZ = -90 * 65536;
                child->xRef->w = parent->xRef->w + child->originX;
                child->y.w = parent->y.w + child->originY;
                child->xRef2->w = parent->xRef2->w + child->originZ;
                child->parent = parent;
            }
        }
        {
            Obj *child = Actor_AllocProp();

            if (child) {
                child->active = 1;
                child->type = OBJ_PROP_X14_LARGE_FOLLOWER;
                child->subtype = 0;
                child->originX = -18 * 65536;
                child->originY = 42 * 65536;
                child->originZ = -90 * 65536;
                child->xRef->w = parent->xRef->w + child->originX;
                child->y.w = parent->y.w + child->originY;
                child->xRef2->w = parent->xRef2->w + child->originZ;
                child->parent = parent;
            }
        }
        break;
    }
}

/* Move along a fixed angle until contact or leaving the camera bounds. */
void x14_MoveAlongFixedAngle(Obj *obj) {
    s16 dx;
    s16 dy;
    s16 side;
    s32 collision;
    /* Keep the requested side in v0 before reusing it for both probe results. */
    register s32 hit asm("v0");

    switch (obj->substate) {
    case 0:
        obj->velX = 0x500;
        obj->substate++;
        break;
    case 1:
        dx = (obj->velX * g_CosTable256[obj->originZ]) >> 12;
        dy = (obj->velX * g_SinTable[obj->originZ]) >> 12;
        obj->xRef->w += dx << 8;
        obj->y.w += dy << 8;
        side = 2;
        if (((obj->originZ - 64) & 255) > 128) {
            side = 1;
        }
        collision = Coll_ClassifySideContact(obj, obj->xRef->h.i, obj->y.h.i);
        if (collision) {
            do {
                hit = side;
            } while (0);
            if (hit != collision) {
                goto miss;
            }
            hit = 1;
            goto checked;
        }
        if (Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, obj->y.h.i)) {
            hit = 1;
            goto checked;
        }
miss:
        hit = 0;
checked:
        if (hit) {
            obj->active = 2;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
        } else {
            s16 outside;

            if (obj->xRef->h.i < g_CamBoundMinX - 160) {
                outside = 1;
            } else if (obj->xRef->h.i > g_CamBoundMaxX + 160) {
                outside = 1;
            } else {
#ifdef VERSION_EU
                outside = obj->y.h.i > g_CamBoundMaxY + 128;
#else
                outside = obj->y.h.i > g_CamBoundMaxY + 120;
#endif
            }
            if (outside) {
                obj->active = 2;
                obj->state = 3;
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        break;
    }
}

extern void *x14_actionAnims[][3];
extern s16 x14_variantOriginZ[];

/* Split into six children, then move and blink each one until its timer expires. */
void x14_SplitInSix(Obj *obj) {
    u8 state = obj->substate;
    s16 dx;
    s16 dy;

    switch (state) {
    case 0:
        if (!obj->variant) {
            u8 subtype = obj->subtype;
            s32 i;

            for (i = 0; i < 6; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 2;
                    child->type = OBJ_ENEMY_BOSS_ROLLING_SHOT;
                    child->subtype = subtype;
                    child->variant = i + 1;
                    child->state = 2;
                    child->drawMode = obj->drawMode;
                    child->tpage = obj->tpage;
                    child->renderFlags = obj->renderFlags;
                    child->model = obj->model;
                    child->depth = obj->depth;
                    child->x.w = obj->x.h.i << 16;
                    child->y.w = obj->y.h.i << 16;
                    child->z.w = obj->z.h.i << 16;
                }
            }
            obj->state = 3;
            obj->active = 2;
        } else {
            obj->substate = state + 1;
            *(s16 *)&obj->actionId = obj->subtype * 3 + 1;
            obj->anim = ((void **)x14_actionAnims)[*(s16 *)&obj->actionId];
            Anim_ReloadCountdown(obj);
            obj->originZ = x14_variantOriginZ[obj->variant];
            obj->timer = 18;
            obj->velX = 512;
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 1:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Anim_Tick(obj);
        dx = (obj->velX * g_CosTable256[obj->originZ]) >> 12;
        dy = (obj->velX * g_SinTable256[obj->originZ]) >> 12;
        obj->xRef->w += dx << 8;
        obj->y.w += dy << 8;
        if ((sp_FrameCount + sp_LoopIdx) & 1) {
            Obj_DispatchIfVisible(obj);
        }
        if (--obj->timer == -1) {
            obj->state++;
            obj->substate = 0;
        }
        break;
    }
}
