#include "common.h"

/* Copy all three aligned fixed-point coordinates together. */
typedef struct {
    Fix32 x, y, z;
} X00Position;

/* Motion fields beginning at Obj offset 0xB4. */
typedef struct {
    s16 phase[3];
    s16 step[3];
    u16 radius[3];
    u16 initial[3];
    u16 timer;
    u16 sound;
    u16 startX, startY;
} X00Motion;

#define MOTION(o) ((X00Motion *)&(o)->animSelect)

void x00_FollowParentThreeOsc(Obj *obj);
void x00_MoveOrbitGroupEvent(Obj *obj);

/* Initialize and draw the type-9 group until the event ends. */
void x00_InitDrawOrbitGroup(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 9;
        obj->drawMode = 1;
        obj->dirFlags = 1;
        obj->model = sp_StageSpriteModels[0];
        obj->auxWork32 = 4096;
        *(s32 *)&obj->pad60[0] = 4096;
        obj->scale = 4096;
        obj->timer = 0;
        MOTION(obj)->phase[0] = 0;
        MOTION(obj)->phase[1] = 0;
        MOTION(obj)->phase[2] = 0;
        MOTION(obj)->timer = 120;
        switch (obj->subtype) {
        case 0:
#ifdef VERSION_JP
            g_Player.active = 4;
            g_PlayerState = 5;
            g_PlayerSubstate = 0;
            g_PlayerSubstate2 = 0;
            g_InputLocked = 1;
            g_PlayerTempFlags[0] = 1;
            MOTION(obj)->sound = Sound_PlayGetChannel(0x36);
        case 1:
            obj->renderFlags = 128;
            obj->substate = 0;
#else
        case 1:
            obj->renderFlags = 128;
            obj->substate = 10;
#endif
            break;
        case 2:
        case 3:
            /* Keep each radius read after its reset when saving the initial values. */
            MOTION(obj)->radius[0] = 0;
            MOTION(obj)->initial[0] = *(volatile u16 *)&MOTION(obj)->radius[0];
            MOTION(obj)->radius[1] = 0;
            MOTION(obj)->initial[1] = *(volatile u16 *)&MOTION(obj)->radius[1];
            MOTION(obj)->radius[2] = 0;
            MOTION(obj)->initial[2] = *(volatile u16 *)&MOTION(obj)->radius[2];
            obj->renderFlags = 128;
            obj->substate = 7;
            break;
        case 4:
            obj->renderFlags = 0;
            break;
        case 6:
            g_PlayerTempFlags[0] = 2;
            /* fall through */
        case 7:
            MOTION(obj)->radius[0] = 0;
            MOTION(obj)->initial[0] = *(volatile u16 *)&MOTION(obj)->radius[0];
            MOTION(obj)->radius[1] = 0;
            MOTION(obj)->initial[1] = *(volatile u16 *)&MOTION(obj)->radius[1];
            MOTION(obj)->radius[2] = 0;
            MOTION(obj)->initial[2] = *(volatile u16 *)&MOTION(obj)->radius[2];
            obj->renderFlags = 128;
            obj->substate = 5;
            break;
        }
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (obj->subtype != 4) {
            x00_MoveOrbitGroupEvent(obj);
            if (obj->subtype == 1) obj->depth = g_Player.depth + 10;
            else obj->depth = g_Player.depth - 2;
        } else {
            x00_FollowParentThreeOsc(obj);
            obj->depth = g_Player.depth;
        }
        Anim_Tick(obj);
        if (obj->parent->substate != 5) Obj_DispatchIfVisible(obj);
        if (!g_PlayerTempFlags[0]) obj->state++;
        break;
    case 2:
        if (obj->subtype == 0 || obj->subtype == 6) {
            Inventory_Remove(4, 1);
            Sound_SendCommand1000(MOTION(obj)->sound);
        }
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Follow the parent with three independent oscillations. */
void x00_FollowParentThreeOsc(Obj *obj) {
    Obj *parent = obj->parent;
    X00Motion *motion = MOTION(obj);

    *(X00Position *)&obj->x = *(X00Position *)&parent->x;
    obj->xRef->w += Math_SinTableScale(motion->phase[0], motion->radius[0]) << 16;
    obj->y.w += Math_CosScale2(motion->phase[1], motion->radius[1]) << 16;
    obj->xRef2->w += Math_CosScale2(motion->phase[2], motion->radius[2]) << 16;
    motion->phase[0] = (motion->phase[0] + motion->step[0]) & 0xFF;
    motion->phase[1] = (motion->phase[1] + motion->step[1]) & 0xFF;
    motion->phase[2] = (motion->phase[2] + motion->step[2]) & 0xFF;
    obj->scale = parent->scale;
    if (parent->state >= 2) obj->state++;
}

void x00_SpawnOrbitGroup(s16 x, s16 y, s16 z, u8 subtype);

/* Move the type-9 group through the event, or mirror the parent's motion.
 * Scalar stores preserve the ordering of the scratchpad reads and flag changes. */
void x00_MoveOrbitGroupEvent(Obj *obj) {
    Obj *parent;
    s32 i;
    s32 delta;

    if (obj->subtype == 0 || obj->subtype == 2 || obj->subtype == 6) {
        MOTION(obj)->phase[0] = (MOTION(obj)->phase[0] + MOTION(obj)->step[0]) & 0xFF;
        MOTION(obj)->phase[1] = (MOTION(obj)->phase[1] + MOTION(obj)->step[1]) & 0xFF;
        MOTION(obj)->phase[2] = (MOTION(obj)->phase[2] + MOTION(obj)->step[2]) & 0xFF;
        switch (obj->substate) {
        case 0:
            if (MOTION(obj)->timer) {
                obj->originZ += 1 << 16;
                if (--MOTION(obj)->timer == 0) {
                    *(u16 *)((u8 *)obj + 0xCC) = 120;
                    MOTION(obj)->startX = (s16)(obj->originX >> 16);
                    MOTION(obj)->startY = (s16)(obj->originY >> 16);
                    obj->substate++;
                }
            }
            break;
        case 1:
            *(s32 *)((u8 *)obj + 0x30) += (sp_CameraX32 - obj->originX) >> 3;
            *(s32 *)((u8 *)obj + 0x34) += (sp_CameraY32 - obj->originY) >> 3;
            obj->originZ += (sp_CameraZ32 - obj->originZ) >> 3;
            if (MOTION(obj)->radius[0]) MOTION(obj)->radius[0]--;
            if (MOTION(obj)->radius[1]) MOTION(obj)->radius[1]--;
            if (MOTION(obj)->radius[2]) MOTION(obj)->radius[2] -= 2;
            if (--MOTION(obj)->timer == 0) obj->substate++;
#ifndef VERSION_JP
            if (!(sp_FrameCount & 7)) Pad_StartVibration(0, 0, 224, 4);
#endif
            break;
        case 2:
            obj->originX += ((MOTION(obj)->startX << 16) - obj->originX) >> 5;
            obj->originY += ((MOTION(obj)->startY << 16) - obj->originY) >> 5;
            if (obj->originX >= (MOTION(obj)->startX << 16) - (22 << 16) &&
                obj->originX <= (MOTION(obj)->startX << 16) + (22 << 16)) {
                g_CameraLocked = 1;
                MOTION(obj)->phase[0] = 0;
                MOTION(obj)->phase[1] = 0;
                MOTION(obj)->phase[2] = 0;
                *(u16 *)((u8 *)obj + 0xCC) = 140;
                obj->substate++;
            }
            *(X00Position *)&g_Player.x = *(X00Position *)&obj->x;
#ifndef VERSION_JP
            if (!(sp_FrameCount & 7)) Pad_StartVibration(0, 0, 208, 4);
#endif
            break;
        case 3:
            obj->originX += ((MOTION(obj)->startX << 16) - obj->originX) / 8;
            obj->originY += ((MOTION(obj)->startY << 16) - obj->originY) / 8;
            if (MOTION(obj)->radius[0] < MOTION(obj)->initial[0]) MOTION(obj)->radius[0] += 4;
            if (MOTION(obj)->radius[1] < MOTION(obj)->initial[1]) MOTION(obj)->radius[1] += 2;
            if (MOTION(obj)->radius[2] < MOTION(obj)->initial[2]) MOTION(obj)->radius[2] += 4;
            if (--MOTION(obj)->timer == 0) {
#ifndef VERSION_JP
                Pad_StartVibration(0, 1, 255, 20);
#endif
                *(u16 *)((u8 *)obj + 0xC0) = 0;
                *(u16 *)((u8 *)obj + 0xC2) = 0;
                *(u16 *)((u8 *)obj + 0xC4) = 0;
                *(u16 *)((u8 *)obj + 0xCC) = 120;
                g_CameraLocked = 0;
                obj->substate++;
            }
            *(X00Position *)&g_Player.x = *(X00Position *)&obj->x;
#ifndef VERSION_JP
            if (!(sp_FrameCount & 7)) Pad_StartVibration(0, 0, 208, 4);
#endif
            break;
        case 4:
            if (g_PlayerZRef[1] > 0) {
#ifndef VERSION_JP
                Pad_StartVibration(0, 1, 255, 20);
#endif
                g_PlayerZRef[1] -= 4;
            } else {
                if (!obj->subtype) Inventory_Add(4, 1, 1);
                sp_FadeLevel = 0;
                *(s32 *)g_PlayerZRef = 0;
                g_Player.active = 1;
                g_PlayerState = 1;
                g_PlayerTempFlags[0] = 2;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_EventLocked = 0;
                g_InputLocked = 0;
                *(u16 *)((u8 *)obj + 0xCC) = 120;
                MOTION(obj)->startX = 0;
                obj->substate = 9;
            }
            *(X00Position *)&obj->originX = *(X00Position *)&sp_CameraX32;
            break;
        case 5:
            *(X00Position *)&obj->originX = *(X00Position *)&sp_CameraX32;
            if (g_PlayerTempFlags[0] == 4) {
                MOTION(obj)->sound = Sound_PlayGetChannel(0x36);
                obj->substate++;
            }
            break;
        case 6:
#ifdef VERSION_JP
            x00_SpawnOrbitGroup(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 2);
            x00_SpawnOrbitGroup(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 2);
            x00_SpawnOrbitGroup(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 2);
#endif
            x00_SpawnOrbitGroup(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 2);
            x00_SpawnOrbitGroup(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 2);
            x00_SpawnOrbitGroup(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, 2);
            MOTION(obj)->sound = Sound_PlayGetChannel(0x36);
            obj->substate++;
            break;
        case 7:
            MOTION(obj)->timer = 300;
            obj->substate++;
            /* fall through */
        case 8:
            delta = (Rand() & 3) - 1;
            MOTION(obj)->radius[0] += delta;
            delta = (Rand() & 7) - 1;
            MOTION(obj)->radius[1] += delta;
            MOTION(obj)->radius[2] += Rand() & 7;
            obj->originX += (Rand() & 3) << 16;
            obj->originY -= ((Rand() & 15) - 8) << 14;
            obj->scale = (MOTION(obj)->radius[2] << 6) + 4096;
            break;
        case 9:
            *(X00Position *)&obj->originX = *(X00Position *)&sp_CameraX32;
            obj->scale -= 32;
            if (--MOTION(obj)->timer == 0) {
                Sound_SendCommand1000(MOTION(obj)->sound);
                obj->substate = 5;
            }
            break;
#ifndef VERSION_JP
        case 10:
            if (g_AbilityFlags & 1) {
                MOTION(obj)->step[0] = 6;
                MOTION(obj)->step[1] = 2;
                MOTION(obj)->step[2] = 6;
                MOTION(obj)->timer = 128;
                g_Player.active = 4;
                g_PlayerState = 5;
                g_PlayerSubstate = 0;
                g_PlayerSubstate2 = 0;
                g_InputLocked = 1;
                g_PlayerTempFlags[0] = 1;
                MOTION(obj)->sound = Sound_PlayGetChannel(0x36);
                obj->substate = 0;
            }
            break;
#endif
        }
        obj->xRef->w = obj->originX;
        obj->y.w = obj->originY;
        obj->xRef2->w = obj->originZ;
    } else {
        parent = obj->parent;
        for (i = 0; i < 12; i++) {
            ((s16 *)&obj->animSelect)[i] = ((s16 *)&parent->animSelect)[i];
        }
        obj->xRef->w = parent->originX;
        obj->y.w = parent->originY;
        obj->xRef2->w = parent->originZ;
        obj->scale = parent->scale;
    }
    obj->xRef->w += Math_SinTableScale(MOTION(obj)->phase[0], MOTION(obj)->radius[0]) << 16;
    obj->y.w += Math_CosScale2(MOTION(obj)->phase[1], MOTION(obj)->radius[1]) << 16;
    obj->xRef2->w += Math_CosScale2(MOTION(obj)->phase[2], MOTION(obj)->radius[2]) << 16;
}

extern void *x00_fogChildAnim, *x00_fogParentAnims[];
void x00_SpawnFourOscSpritesLarger(Obj *parent, s32 subtype);

/* Spawn the main type-9 object, its companion and four orbiting sprites. */
void x00_SpawnOrbitGroup(s16 x, s16 y, s16 z, u8 subtype) {
    Obj *parent, *child;
    X00Motion *motion;

#ifdef VERSION_JP
    if (!(g_AbilityFlags & 1)) return;
#endif
    if (g_FogClearPhase >= 3) return;
    parent = Actor_AllocEffect();
    if (!parent) return;
    parent->active = 1;
    parent->type = OBJ_EFFECT_X00_ORBIT_GROUP;
    parent->subtype = subtype;
    parent->x.w = x << 16;
#ifdef VERSION_JP
    parent->y.w = y << 16;
    if (subtype == 0) {
        parent->z.w = (z - 128) << 16;
    } else {
        parent->z.w = z << 16;
    }
#else
    if (subtype == 0) {
        parent->y.w = (y - 16) << 16;
        parent->z.w = (z - 104) << 16;
    } else {
        parent->y.w = y << 16;
        parent->z.w = z << 16;
    }
#endif
    *(s8 *)&parent->texSlot = -1;
    *(X00Position *)&parent->originX = *(X00Position *)&parent->x;
    parent->anim = x00_fogParentAnims[0];
    parent->parent = parent;
    motion = MOTION(parent);
#ifdef VERSION_JP
    motion->step[0] = 6;
    motion->step[1] = 2;
    motion->step[2] = 6;
#else
    motion->step[0] = 0;
    motion->step[1] = 0;
    motion->step[2] = 0;
#endif
    motion->radius[0] = 40;
    motion->radius[1] = 4;
    motion->radius[2] = 128;
    motion->initial[0] = motion->radius[0];
    motion->initial[1] = motion->radius[1];
    motion->initial[2] = motion->radius[2];
    motion->timer = 128;

    child = Actor_AllocEffect();
    if (child) {
        child->active = 1;
        child->type = OBJ_EFFECT_X00_ORBIT_GROUP;
        child->subtype = subtype + 1;
        *(X00Position *)&child->x = *(X00Position *)&parent->x;
        *(s8 *)&child->texSlot = -1;
        *(X00Position *)&child->originX = *(X00Position *)&child->x;
        child->anim = x00_fogChildAnim;
        parent->child = child;
        child->parent = parent;
    }
    x00_SpawnFourOscSpritesLarger(parent, 4);
}

extern void *x00_fogPartAnims[];

/* Spawn four oscillating sprites with progressively larger X and Y radii. */
void x00_SpawnFourOscSpritesLarger(Obj *parent, s32 subtype) {
    s32 i;

    for (i = 0; i < 4; i++) {
        Obj *child = Actor_AllocEffect();

        if (child) {
            X00Motion *motion = MOTION(child);

            child->active = 1;
            child->type = OBJ_EFFECT_X00_ORBIT_GROUP;
            child->subtype = subtype;
            *(X00Position *)&child->x = *(X00Position *)&parent->x;
            *(s8 *)&child->texSlot = -1;
            child->anim = x00_fogPartAnims[i];
            child->parent = parent;
            child->child = NULL;
            motion->step[0] = 5 + i * 2;
            motion->step[1] = 2 + i;
            motion->step[2] = 5 + i * 2;
            motion->radius[0] = 16 + i * 4;
            motion->radius[1] = 4 + i * 4;
            motion->radius[2] = 1;
            motion->initial[0] = motion->radius[0];
            motion->initial[1] = motion->radius[1];
            motion->initial[2] = motion->radius[2];
            motion->timer = 0;
        }
    }
}

extern void *x00_subtypeAnimsB[];

/* Animate in range, attempt a type-2 spawn, then wait before the next attempt. */
void x00_AnimInRangeAttemptType(Obj *obj) {
    Obj *child;

    switch (obj->substate) {
    case 0:
        if (obj->displayHealth == 0 && !(sp_FrameCount & 3)) {
            s32 inRange;

            if ((u16)(obj->xRef2->h.i - sp_CameraZ + 45) > 90) {
                inRange = 0;
            } else {
                inRange = (u16)(obj->xRef->h.i - sp_CameraX + 96) <= 192;
            }
            if (inRange) {
                obj->timer = 41;
                obj->substate++;
            }
        }
        break;
    case 1:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 2;
                child->type = OBJ_ENEMY_STAGE_CONTACT;
                child->xRef->w = obj->xRef->h.i << 16;
                child->y.w = obj->y.h.i << 16;
                child->xRef2->w = 90 << 16;
                child->subtype = 5;
                child->texSlot = obj->texSlot;
                child->dirFlags = 0;
                obj->displayHealth++;
                /* The link points to the active count for this spawn. */
                *(s16 **)&child->child = &obj->displayHealth;
            }
            obj->timer = 2000;
            obj->substate++;
            obj->health--;
        }
        break;
    case 2:
        if (--obj->timer == -1) {
            if (obj->health == 0) {
                obj->substate++;
            } else {
                obj->substate = 0;
            }
            obj->anim = x00_subtypeAnimsB[obj->subtype];
            Anim_ReloadCountdown(obj);
        }
        break;
    }
}

/* Set the subtype animation and run the subtype-zero update while active. */
void x00_SetSubtypeAnimRunSubtype(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->health = 10;
        obj->displayHealth = 0;
        obj->tpage = 12;
        obj->depth = -5;
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->dirFlags = 0;
        obj->state++;
        obj->anim = x00_subtypeAnimsB[obj->subtype];
        obj->model = sp_StageSpriteModels[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj) && obj->subtype == 0) {
            x00_AnimInRangeAttemptType(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x00_fogVariantAnims[];

/* After a delay, move the sprite upward and alternate its drift and rotation. */
void x00_DelayMoveSpriteUpwardAlt(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (obj->timer == 0) {
            obj->state++;
            obj->tpage = 9;
            obj->drawMode = 3;
            obj->scale = 0xAC8;
            obj->renderFlags = 0;
            obj->depth = -10;
            obj->anim = x00_fogVariantAnims[obj->variant];
            obj->model = sp_StageSpriteModels[0];
            obj->dirFlags = Rand() & 1;
            switch (obj->subtype) {
            case 0:
                obj->rot = 64;
                obj->rotX = -2;
                obj->velX = 256;
                obj->velX2 = -8;
                obj->velY = 256;
                break;
            case 1:
                obj->rot = -64;
                obj->rotX = 2;
                obj->velX = -256;
                obj->velX2 = 8;
                obj->velY = 192;
                break;
            case 2:
                obj->rot = -96;
                obj->rotX = 2;
                obj->velX = 256;
                obj->velX2 = -8;
                obj->velY = 128;
                break;
            case 3:
                obj->rot = 96;
                obj->rotX = -2;
                obj->velX = -256;
                obj->velX2 = 8;
                obj->velY = 128;
                break;
            }
            Anim_ReloadCountdown(obj);
        } else {
            obj->timer--;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            obj->y.w += obj->velY << 8;
            obj->xRef->w += obj->velX << 8;
            obj->velX += obj->velX2;
            /* Multiplication keeps the signed step in the original register. */
            if (obj->velX2 < 0 && obj->velX <= -256) {
                obj->velX2 = obj->velX2 * -1;
            } else if (obj->velX2 > 0 && obj->velX >= 256) {
                obj->velX2 = obj->velX2 * -1;
            }
            obj->rot += obj->rotX;
            switch (obj->subtype) {
            case 0:
            case 1:
                if (obj->rot >= 64 || obj->rot <= -64) obj->rotX = -obj->rotX;
                break;
            case 2:
            case 3:
                if (obj->rot >= 96 || obj->rot <= -96) obj->rotX = -obj->rotX;
                break;
            }
            if (++obj->timer >= 120) obj->state = 3;
        } else {
            obj->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Attempt three type-0xB spawns along a diagonal with random variants and timers. */
void x00_SpawnThreeRisingDriftEffects(s16 x, s16 y, s16 z) {
    s32 i;

    for (i = 0; i < 3; i++) {
        Obj *obj = Actor_AllocEffect();

        if (obj != NULL) {
            obj->active = 1;
            obj->type = OBJ_EFFECT_X00_RISING_DRIFT;
            obj->xRef->w = (x + i * 24 - 24) << 16;
            obj->y.w = (y + (i - 1) * 16) << 16;
            obj->xRef2->w = z << 16;
            obj->subtype = Rand() & 3;
            obj->variant = Rand() & 1;
            obj->timer = Rand() & 31;
        }
    }
}

extern void *x00_propAnimD;

/* Restart the sprite animation when the player state matches its variant. */
void x00_RestartSpriteAnimPlayerState(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->state = state + 1;
        obj->dirFlags = 0;
        obj->tpage = 12;
        model = sp_StageSpriteModels[0];
        obj->renderFlags = 0;
        obj->drawMode = 0;
        obj->depth = -7;
        animation = x00_propAnimD;
        obj->model = model;
        obj->anim = animation;
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1: {
        u8 substate;

        Obj_DispatchIfVisible(obj);
        substate = obj->substate;
        if (substate == 0) {
            goto restart;
        }
        if (substate == state) {
            goto animate;
        }
        break;
    restart:
        if (g_PlayerWork[0xA] == obj->variant) {
            obj->anim = x00_propAnimD;
            Anim_ReloadCountdown(obj);
            obj->substate++;
        }
        break;
    animate:
        if (Anim_Tick(obj) != 0) {
            obj->substate = 0;
        }
        break;
    }
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
