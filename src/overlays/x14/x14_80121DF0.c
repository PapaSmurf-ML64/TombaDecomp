#include "x14.h"

typedef struct {
    u8 pad0[0xA0];
    void *model; /* 0xA0 */
} X14ModelObject;

void x14_UploadPalette(s16, s16);
void x14_SpawnBossPairedBurstSub3(s16, s16, s16);

/* Move to the chosen height, spawn paired effects, then alternate palettes. */
void x14_MoveHeightSpawnPairedEffects(Obj *obj) {
    s32 i;

    if (g_EventLocked == 1) {
        if (obj->inView) {
            Obj_DispatchIfVisible(obj);
        }
        return;
    }
    switch (obj->substate2) {
    case 0:
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->inView = 1;
            obj->timer = 8;
            obj->velY = ((obj->velY2 << 16) - obj->y.w) >> 11;
            obj->substate2++;
        }
        break;
    case 2:
        obj->rotY = (obj->rotY + 128) & 0xFFF;
        obj->y.w += obj->velY << 8;
        if (--obj->timer == 0) {
            obj->substate2++;
            if (g_Area == 7) {
                obj->timer = 60;
            } else {
                obj->timer = 30;
            }
            for (i = 0; i < 2; i++) {
                Obj *child = Actor_AllocEffect();

                if (child) {
                    child->active = 2;
                    child->type = OBJ_EFFECT_BOSS_TIMED_SPRITE;
#ifdef VERSION_JP
                    child->dirFlags = i;
#else
                    child->dirFlags = i & 1;
#endif
                    child->x.w = obj->x.w;
                    child->y.w = obj->y.w;
                    child->z.w = obj->z.w;
                }
            }
#ifndef VERSION_JP
            x14_SpawnBossPairedBurstSub3(obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
            if (g_Area == 7) {
                Sound_PlayGetChannel(246);
            } else {
                Sound_PlayGetChannel(234);
            }
        }
        break;
    case 3:
        obj->rotY = (obj->rotY + 128) & 0xFFF;
        if (sp_FrameCount & 1) {
            obj->inView = 1;
        } else {
            obj->inView = 0;
        }
        if (--obj->timer == 0) {
            if (g_Area == 7) {
                obj->substate2 = 5;
            } else {
                obj->timer = 60;
                obj->substate2++;
            }
        }
        break;
    case 4:
        obj->subtype = 1;
        obj->inView = 1;
        ((X14ModelObject *)obj)->model = NULL;
        if (sp_FrameCount & 1) {
            x14_UploadPalette(*(s16 *)&obj->actionId, 0);
        } else {
            x14_UploadPalette(*(s16 *)&obj->actionId, 1);
        }
        if (--obj->timer == 0) {
            obj->substate2++;
        }
        break;
    case 5:
        obj->inView = 0;
        if (g_Area != 7) {
            x14_UploadPalette(*(s16 *)&obj->actionId, 0);
        }
        obj->active = 2;
        obj->substate = 0;
        obj->state++;
        break;
    }
    if (obj->inView) {
        Obj_DispatchIfVisible(obj);
    }
}

void x14_ChooseSpawnPtSpawnPair(Obj *);

/* Initialize the area model and dispatch the two phases of the effect. */
void x14_InitAreaModelDispatchTwo(Obj *obj) {
    /* Preserve the two reads of the model file pointer. */
    u8 *volatile *base;
    s32 *offsets;

    switch (obj->state) {
    case 0:
        base = &sp_ModelFile;
        offsets = (s32 *)*base;
        offsets++;
        if (g_Area == 7) {
            ((X14ModelObject *)obj)->model = *base + offsets[5];
        } else {
            ((X14ModelObject *)obj)->model = *base + offsets[0];
        }
        obj->interactFlag = 1;
        obj->boxHalfW = 16;
        obj->boxW = 32;
        obj->boxHalfH = 320;
        obj->boxH = 320;
        obj->drawMode = 17;
        obj->depth = 0;
        obj->variant = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->state++;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            x14_ChooseSpawnPtSpawnPair(obj);
            break;
        case 1:
            x14_MoveHeightSpawnPairedEffects(obj);
            break;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn type 0x49 at the parent's integer coordinates. */
s32 x14_SpawnBossVortex(Obj *obj) {
    Obj *child = Actor_AllocEnemy();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->active = 1;
        child->type = OBJ_ENEMY_BOSS_VORTEX;
        child->drawMode = 2;
        child->subtype = obj->dirFlags;
        child->animSelect = obj->workB;
        child->x.h.i = obj->x.h.i;
        child->y.h.i = obj->y.h.i;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

extern void *x14_subtypeAnims[];

/* Draw the player toward the object, spin and lift them, then release. */
void x14_DrawPlayerTowardObjSpin(Obj *obj) {
    s16 clamped;
    Obj *player = &g_Player;
    u8 state = obj->state;
    s16 dx;
    s16 dy;
    s32 angle;
    u8 level;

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
        /* Scalar stores keep both timers and speed ahead of the area lookup. */
        *(s16 *)((u8 *)obj + 0x20) = 20;
        *(s16 *)((u8 *)obj + 0x80) = 384;
        *(s16 *)((u8 *)obj + 0x22) = 0;
        Sound_PlayGetChannel(g_Area == 7 ? 239 : 202);
        obj->timer2++;
        break;
    case 1:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        switch (obj->substate) {
        case 0:
            if (!(obj->timer2 & 127)) {
                Sound_PlayGetChannel(g_Area == 7 ? 239 : 202);
            }
            obj->timer2++;
            if (obj->scriptControl) {
                obj->timer = 300;
                obj->substate++;
                break;
            }
            if (!obj->timer) {
                obj->actionFlag += 2;
                if (obj->actionFlag >= 192) {
                    *(s8 *)&obj->actionFlag = (s8)192;
                }
                level = obj->actionFlag;
                obj->actionFlag = level;
                obj->ceilingHitSide = level;
            } else {
                obj->timer--;
            }
            angle = (obj->animSelect << 4) & 255;
            dx = (obj->velX * g_CosTable256[angle]) >> 12;
            dy = (obj->velX * g_SinTable256[angle]) >> 12;
            obj->xRef->w += dx << 8;
            obj->y.w += dy << 8;
            if (obj->subtype & 1) {
                if (obj->xRef->h.i < g_CamBoundMinX - 144) {
                    obj->xRef->h.i = g_CamBoundMinX - 144;
                    clamped = 1;
                    goto checked;
                }
            } else {
                if (obj->xRef->h.i > g_CamBoundMaxX + 144) {
                    obj->xRef->h.i = g_CamBoundMaxX + 144;
                    clamped = 1;
                    goto checked;
                }
            }
            clamped = 0;
checked:
            if (clamped) {
                obj->active = 2;
                obj->state++;
            } else {
                Obj_CullOffscreenWide(obj, 80);
            }
            break;
        case 1:
            if (!(obj->timer2 & 127)) {
                Sound_PlayGetChannel(g_Area == 7 ? 239 : 202);
            }
            obj->timer2++;
            obj->actionFlag++;
            if (obj->actionFlag >= 240) {
                *(s8 *)&obj->actionFlag = (s8)240;
            }
            level = obj->actionFlag;
            obj->actionFlag = level;
            obj->ceilingHitSide = level;
            {
                s16 target = obj->xRef->h.i;
                s16 position = player->xRef->h.i;

                if (target != position) {
                    if (target <= position) {
                        dx = -1;
                    } else {
                        dx = 1;
                    }
                } else {
                    dx = 0;
                }
            }
            player->xRef->h.i += dx;
            {
                s16 target = obj->y.h.i - 32;
                s16 position = player->y.h.i;

                if (target != position) {
                    if (target <= position) {
                        dy = -1;
                    } else {
                        dy = 1;
                    }
                } else {
                    dy = 0;
                }
            }
            player->y.h.i += dy;
            if (obj->subtype) {
                player->rot += 16;
            } else {
                player->rot -= 16;
            }
            player->rot = *(u8 *)&player->rot;
            player->active = 6;
            if ((!dx && !dy) || --obj->timer == -1) {
                obj->velY = 0;
                obj->timer = 30;
                obj->substate++;
            }
            break;
        case 2:
            if (!(obj->timer2 & 127)) {
                Sound_PlayGetChannel(g_Area == 7 ? 239 : 202);
            }
            obj->timer2++;
            player->active = 6;
            if (obj->subtype) {
                player->rot += 20;
            } else {
                player->rot -= 20;
            }
            player->rot = *(u8 *)&player->rot;
            obj->velY += 64;
            if (obj->velY > 768) {
                obj->velY = 768;
            }
            player->y.w -= obj->velY << 8;
            if (--obj->timer == 0) {
                obj->substate++;
            }
            obj->velX2 -= 2;
            if (obj->velX2 < 0) {
                obj->velX2 = 0;
            }
            break;
        case 3:
            obj->velX2 -= 2;
            if (obj->velX2 < 0) {
                obj->velX2 = 0;
            }
            player->active = 1;
            g_PlayerSubstate = 71;
            g_PlayerDirFlags = 2;
            g_PlayerRotZ = 0;
            g_PlayerState = 1;
            g_PlayerSubstate2 = 1;
            g_PlayerVelY2 = 512;
            obj->active = 2;
            obj->state++;
            break;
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
            g_BossIntroFlag = 1;
        } else {
            Obj_CullOffscreenWide(obj, 80);
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn a type-0x4B object eight units to the side of its parent. */
void x14_SpawnBossMinionChild(Obj *parent) {
    Obj *child = Actor_AllocEnemy();

    if (child != NULL) {
        s32 offset;

        child->active = 2;
        child->type = OBJ_ENEMY_BOSS_MINION;
        child->depth = -12;
        child->drawMode = 2;
        child->rot = 0;
        child->subtype = 1;
        child->variant = 2;
        offset = parent->dirFlags ? -8 : 8;
        child->x.h.i = parent->x.h.i + offset;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

/* Aim both groups inward near the edges and split them in the middle. */
void x14_AimGroupsInwardNearEdges(Obj *parent) {
    if (parent->x.h.i < 160) {
        {
            s16 speed = 176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_BOSS_MINION;
                    child->depth = parent->depth + 1;
                    child->subtype = 2;
                    child->variant = i + 2;
                    child->drawMode = 0;
                    child->brightness = i;
                    child->velX = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
        {
            s16 speed = 176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_BOSS_MINION;
                    child->depth = parent->depth + 1;
                    child->subtype = 2;
                    child->variant = i + 5;
                    child->drawMode = 0;
                    child->brightness = i + 3;
                    child->velX = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
    } else if (parent->x.h.i > 540) {
        {
            s16 speed = -176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_BOSS_MINION;
                    child->depth = parent->depth + 1;
                    child->subtype = 2;
                    child->variant = i + 2;
                    child->drawMode = 0;
                    child->brightness = i;
                    child->velX = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
        {
            s16 speed = -176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_BOSS_MINION;
                    child->depth = parent->depth + 1;
                    child->subtype = 2;
                    child->variant = i + 5;
                    child->drawMode = 0;
                    child->brightness = i + 3;
                    child->velX = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
    } else {
        {
            s16 speed = 176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_BOSS_MINION;
                    child->depth = parent->depth + 1;
                    child->subtype = 2;
                    child->variant = i + 2;
                    child->drawMode = 0;
                    child->brightness = i;
                    child->velX = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
        {
            s16 speed = -176;
            s32 i;

            for (i = 0; i < 3; i++) {
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 1;
                    child->type = OBJ_ENEMY_BOSS_MINION;
                    child->depth = parent->depth + 1;
                    child->subtype = 2;
                    child->variant = i + 5;
                    child->drawMode = 0;
                    child->brightness = i;
                    child->velX = speed;
                    child->x.h.i = parent->x.h.i;
                    child->y.h.i = parent->y.h.i;
                    child->z.h.i = parent->z.h.i;
                }
            }
        }
    }
}

extern s16 x14_brightnessVelY[];

/* Launch the object and test for contact on the downward part of the arc. */
void x14_LaunchObjTestContactOn(Obj *obj) {
    s16 hit, outside;
    s32 contact;
    s16 side;

    Obj_DispatchIfVisible(obj);
    switch (obj->substate) {
    case 0:
        if (obj->velX < 0) {
            obj->velX = obj->velX - obj->brightness * 224 - 128;
        } else {
            obj->velX = obj->velX + obj->brightness * 224 + 128;
        }
        obj->velY = -(obj->brightness * 192) - 0x500;
        obj->substate++;
        break;
    case 1:
        {
            s16 dy = obj->velY + x14_brightnessVelY[obj->brightness];

            obj->x.w += obj->velX << 8;
            obj->velY = dy;
        }
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->substate++;
        }
        break;
    case 2:
        obj->velY += x14_brightnessVelY[obj->brightness];
        if (obj->velY > 1024) {
            obj->velY = 1024;
        }
        obj->y.w += obj->velY << 8;
        obj->x.w += obj->velX << 8;
        side = 2;
        if (((obj->originZ - 64) & 255) > 128) {
            side = 1;
        }
        hit = Coll_ClassifySideContact(obj, obj->xRef->h.i, obj->y.h.i);

        if (hit && side == hit && !*(s16 *)&sp_GroundSurface) {
            contact = side + 1;
        } else if (Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, obj->y.h.i) && !*(s16 *)&sp_GroundSurface) {
            contact = 1;
        } else {
            contact = 0;
        }
        if (contact) {
            obj->active = 2;
            obj->state++;
        }
        break;
    }
    if (obj->xRef->h.i < g_CamBoundMinX - 158) {
        outside = 1;
    } else if (obj->xRef->h.i > g_CamBoundMaxX + 158) {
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
    }
}

/* The struct access preserves both reads of the bottom of the camera bounds. */
typedef struct {
    s16 left, right, top, bottom; /* 0x00 through 0x06 */
} X14CameraBounds;

extern void *x14_bossAnimA;
extern s16 x14_randViewOffsetXB[];

/* Relaunch above the camera and move a child along with the object until contact. */
void x14_RelaunchCamMoveChildObj(Obj *obj) {
    s16 hit, outside;
    s32 contact;
    Obj *child;
    s16 dx;
    s16 dy;
    s16 side;

    switch (obj->substate) {
    case 0:
        Obj_DispatchIfVisible(obj);
        obj->y.h.i -= 4;
        if (!obj->inView) {
            obj->timer = 30;
            obj->substate++;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            Obj *effect;

            obj->substate++;
            obj->anim = x14_bossAnimA;
            Anim_ReloadCountdown(obj);
            obj->velX = 0x480;
            /* Scalar stores preserve the camera reloads before the angle calculation. */
            *(s16 *)((u8 *)obj->xRef + 2) = sp_ViewLeft + x14_randViewOffsetXB[Rand() & 7];
            *(s16 *)((u8 *)obj + 0x16) = sp_ViewY[0] - 240;
            *(s16 *)((u8 *)obj->xRef2 + 2) = sp_CameraZ;
            obj->originZ = Math_Atan2((s16)(sp_CameraX - obj->xRef->h.i),
                                       (s16)(sp_CameraY - obj->y.h.i));
            obj->rot = (obj->originZ + 64) & 0xFF;
            obj->originZ = *(u8 *)&obj->originZ;
            effect = Actor_AllocEnemy();
            if (effect) {
                effect->active = 2;
                effect->type = OBJ_ENEMY_BOSS_MINION;
                effect->depth = obj->depth - 4;
                effect->drawMode = 10;
                effect->subtype = 0;
                effect->variant = 0;
                effect->actionFlag = 0;
                effect->ceilingHitSide = 0;
                effect->eventFlag = 0;
                effect->velX2 = 80;
                effect->rot = obj->rot;
                effect->x.h.i = obj->x.h.i;
                effect->y.h.i = obj->y.h.i - 10;
                effect->z.h.i = obj->z.h.i;
                obj->child = effect;
            }
            obj->active = 1;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        dx = (obj->velX * g_CosTable256[obj->originZ]) >> 12;
        dy = (obj->velX * g_SinTable256[obj->originZ]) >> 12;
        child = obj->child;
        obj->xRef->w += dx << 8;
        obj->y.w += dy << 8;
        child->xRef->h.i = obj->xRef->h.i;
        child->y.h.i = obj->y.h.i - 10;
        side = 2;
        if (((obj->originZ - 64) & 255) > 128) {
            side = 1;
        }
        hit = Coll_ClassifySideContact(obj, obj->xRef->h.i, obj->y.h.i);

        if (hit && side == hit && !*(s16 *)&sp_GroundSurface) {
            contact = side + 1;
        } else if (Coll_RecordFirstGroundSpan(obj, obj->xRef->h.i, obj->y.h.i) && !*(s16 *)&sp_GroundSurface) {
            contact = 1;
        } else {
            contact = 0;
        }
        if ((obj->hitFlag = contact) != 0) {
            obj->active = 2;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
        } else {
#ifdef VERSION_EU
            if (obj->y.h.i > ((X14CameraBounds *)&g_CamBoundMinX)->bottom + 160) {
#else
            if (obj->y.h.i > ((X14CameraBounds *)&g_CamBoundMinX)->bottom + 152) {
#endif
                goto remove;
            }
            if (obj->xRef->h.i < g_CamBoundMinX - 158) {
                outside = 1;
            } else if (obj->xRef->h.i > g_CamBoundMaxX + 158) {
                outside = 1;
            } else {
#ifdef VERSION_EU
                outside = obj->y.h.i > g_CamBoundMaxY + 128;
#else
                outside = obj->y.h.i > g_CamBoundMaxY + 120;
#endif
            }
            if (!outside) {
                break;
            }
remove:
            obj->active = 2;
            obj->state = 3;
            child->state = 3;
        }
        break;
    }
}

extern u8 x14_subtypeBounds[][2];
extern void *x14_bossVariantAnims[];

/* Initialize type 0x4B and dispatch its sprite, falling and fragment variants. */
void x14_InitBossMinionDispatch(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u8 *bounds = x14_subtypeBounds[obj->subtype];

        obj->state++;
        obj->boxHalfW = bounds[0];
        obj->boxW = obj->boxHalfW * 2;
        obj->boxHalfH = bounds[1];
        obj->boxH = obj->boxHalfH * 2;
        obj->tpage = 1;
        obj->rotX = 0;
        obj->rotY = 0;
        if (obj->variant == 1) {
            obj->renderFlags = 0;
            /* Keep the timer clear ahead of the area lookup. */
            *(s16 *)((u8 *)obj + 0x22) = 0;
            Sound_PlayGetChannel(g_Area == 7 ? 242 : 218);
            obj->timer2++;
        } else {
            obj->renderFlags = 128;
        }
        obj->model = sp_ExtraSpriteModels[0];
        obj->anim = x14_bossVariantAnims[obj->variant];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        switch (obj->subtype) {
        case 0:
            if (g_EventLocked == 1) {
                Obj_DispatchIfVisible(obj);
                break;
            }
            Obj_DispatchIfVisible(obj);
            Anim_Tick(obj);
            break;
        case 1:
            if (g_EventLocked == 1) {
                Obj_DispatchIfVisible(obj);
                break;
            }
            if (!(obj->timer2 & 63)) {
                Sound_PlayGetChannel(g_Area == 7 ? 242 : 218);
            }
            obj->timer2++;
            x14_RelaunchCamMoveChildObj(obj);
            break;
        case 2:
            x14_LaunchObjTestContactOn(obj);
            break;
        }
        break;
    case 2:
        if (!obj->subtype) {
            Obj_DispatchIfVisible(obj);
            if (!g_EventLocked) {
                Anim_Tick(obj);
                obj->velX2 -= 4;
                if (obj->velX2 <= 0) {
                    obj->velX2 = 0;
                    obj->state++;
                }
            }
        } else if (obj->subtype != 1) {
            obj->state++;
        } else {
            obj->state++;
            obj->child->state = 2;
            x14_AimGroupsInwardNearEdges(obj);
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn type 0x4F beside the parent and set its direction. */
s32 x14_SpawnBossAimedShot(Obj *obj, u8 angle) {
    Obj *child = Actor_AllocEnemy();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->active = 1;
        child->type = OBJ_ENEMY_BOSS_AIMED_SHOT;
        child->subtype = 0;
        child->variant = 0;
        if (obj->dirFlags & 1) {
            child->x.w = (u32)(obj->x.h.i - 16) << 16;
        } else {
            child->x.w = (u32)(obj->x.h.i + 16) << 16;
        }
        child->y.w = (u32)(obj->y.h.i - 4) << 16;
        z = (u32)obj->z.h.i << 16;
        child->z.w = z;
        child->rot = angle;
    }
    return z;
}

s16 Coll_ProbeSideB(u8 *, s16, s16);
extern void *x14_bossAnimB;

/* Accelerate along the starting angle and emit effects at random intervals. */
void x14_AccelStartingAngleEmitEffects(Obj *obj) {
    u8 state = obj->state;
    s16 dx;
    s16 dy;
    s16 variant;

    switch (state) {
    case 0: {
        void *animation;

        obj->state = state + 1;
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->depth = -9;
        obj->drawMode = 2;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->tpage = 1;
        obj->dirFlags = 1;
        obj->renderFlags = 0;
        obj->model = sp_ExtraSpriteModels[0];
        animation = x14_bossAnimB;
        *(s16 *)&obj->actionId = 0;
        obj->anim = animation;
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->velX = 128;
            obj->velX2 = 8;
            obj->substate++;
            if (g_Area != 7) {
                x14_SpawnBossVariantEffect(obj, 1);
            }
            obj->timer = 6;
            break;
        case 1:
            if (--obj->timer == -1) {
                obj->timer = (Rand() & 3) + 6;
                variant = Rand() & 3;
                if (!variant) {
                    variant = 2;
                }
                if (g_Area != 7) {
                    x14_SpawnBossVariantEffect(obj, variant);
                }
            }
            dx = (obj->velX * g_CosTable256[obj->rot]) >> 12;
            dy = (obj->velX * g_SinTable[obj->rot]) >> 12;
            obj->xRef->w += dx << 8;
            obj->y.w += dy << 8;
            obj->velX += obj->velX2;
            if (obj->velX > 0x300) {
                obj->velX = 0x300;
            }
            if (obj->velX > 0x140) {
                obj->velX2 = 16;
            }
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
            break;
        }
        Anim_Tick(obj);
        break;
    case 2:
        x14_SpawnBossVariantEffect(obj, 0);
        obj->state++;
        Obj_DispatchIfVisible(obj);
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn type 0x50 beside the parent and set its direction. */
s32 x14_SpawnBossRollingAttack(Obj *obj, u8 mode, u8 index) {
    Obj *child = Actor_AllocEnemy();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 facing asm("v0") = (s32)child;

    if (child) {
        child->active = 1;
        child->type = OBJ_ENEMY_BOSS_ROLLING_ATTACK;
        child->subtype = mode;
        child->variant = 0;
        child->animSelect = index;
        if (obj->dirFlags & 1) {
            child->x.w = (u32)(obj->x.h.i - 32) << 16;
        } else {
            child->x.w = (u32)(obj->x.h.i + 32) << 16;
        }
        child->y.w = (u32)(obj->y.h.i - 4) << 16;
        child->z.w = (u32)obj->z.h.i << 16;
        facing = obj->dirFlags & 1;
        child->dirFlags = facing;
    }
    return facing;
}

/* Clamp at the outer bounds or probe eight units in the direction of travel. */
s32 x14_ClampOuterBoundsProbeEight(Obj *obj) {
    s32 offset;
    s32 facing;

    if (obj->velX < 0) {
        offset = -8;
        facing = 1;
        if (obj->xRef->h.i < g_CamBoundMinX - 152) {
            obj->xRef->h.i = g_CamBoundMinX - 152;
            return 1;
        }
    } else {
        offset = 8;
        facing = 0;
        if (obj->xRef->h.i > g_CamBoundMaxX + 152) {
            obj->xRef->h.i = g_CamBoundMaxX + 152;
            return 1;
        }
    }
    return Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + offset, obj->y.h.i, facing) != 0;
}

extern u8 x14_randChoiceTableA[], x14_randChoiceTableB[];

/* Choose a random entry from the near or far table, or zero outside both. */
s32 x14_RandomByCameraDist(Obj *arg) {
    /* Keep the object in a0 and both widths in a1 across the range tests.
       Reuse v0 for the second horizontal delta and each test result. */
    register Obj *obj asm("a0") = arg;
    register s32 inside asm("v0");
    register s32 width asm("a1");

    width = 128;
    if ((u16)(obj->xRef->h.i - sp_CameraX + 64) > width) {
        inside = 0;
    } else {
        inside = (u16)(obj->y.h.i - sp_CameraY + 64) <= width;
    }
    if (inside) {
        return x14_randChoiceTableA[Rand() & 15];
    }
    width = 256;
    inside = (u16)(obj->xRef->h.i - sp_CameraX + 128);
    if (inside > width) {
        inside = 0;
    } else {
        inside = (u16)(obj->y.h.i - sp_CameraY + 128) <= width;
    }
    {
        /* A separate final test lets GCC clear v0 on the exit branch. */
        s32 inOuterRange = inside;

        if (!inOuterRange) {
            return 0;
        }
        return x14_randChoiceTableB[Rand() & 15];
    }
}

extern s16 x14_bossPointTable[][2];

/* Launch the object, roll along slopes and slow it when it leaves the floor. */
void x14_LaunchObjRollSlopesSlow(Obj *obj) {
    s32 floorHit;
    s16 *speed;
    /* Keep the table base separate from the selected speed row. */
    register s16 (*table)[2] asm("v1");
    register u8 phase asm("a0");

    switch (obj->substate) {
    case 0:
        table = x14_bossPointTable;
        speed = table[obj->animSelect];
        phase = obj->substate;
        obj->substate = phase + 1;
        obj->velX = speed[0];
        obj->velY = speed[1];
        if (obj->dirFlags) {
            obj->velX = -obj->velX;
        }
        break;
    case 1:
        obj->x.w += obj->velX << 8;
        if (x14_ClampOuterBoundsProbeEight(obj)) {
            obj->velX = 0;
        }
        obj->velY += 32;
        obj->y.w += obj->velY << 8;
        if (obj->velY > 0) {
            obj->hitFlag = 0;
            obj->groundState = 2;
            obj->substate++;
        }
        break;
    case 4:
        if (obj->velX < 0) {
            obj->velX += 48;
            if (obj->velX >= 0) {
                obj->velX = 0;
            }
        } else {
            obj->velX -= 48;
            if (obj->velX <= 0) {
                obj->velX = 0;
            }
        }
        /* fall through */
    case 2:
        obj->x.w += obj->velX << 8;
        if (x14_ClampOuterBoundsProbeEight(obj)) {
            obj->velX = 0;
        }
        obj->velY += 32;
        if (obj->velY > 0x500) {
            obj->velY = 0x500;
        }
        obj->y.w += obj->velY << 8;
        obj->moveSpeed = 0;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 10)) {
            s16 flags = sp_GroundSurface;
            s16 slope = sp_GroundSlope;

            *(s16 *)obj->padAE = flags;
            obj->moveSpeed = slope;
            floorHit = 1;
        } else {
            if (!Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i, 1)) {
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i, 0);
            }
            floorHit = 0;
        }
        if (floorHit) {
            if (*(s16 *)obj->padAE != 1 && !x14_RandomByCameraDist(obj) && g_Area != 7) {
                obj->substate = 3;
                obj->velX = 0;
                obj->velY = 0;
            } else {
                obj->active = 2;
                obj->state = 2;
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        break;
    case 3:
        obj->y.h.i += 3;
        obj->moveSpeed = 0;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 10)) {
            s16 flags = sp_GroundSurface;
            s16 slope = sp_GroundSlope;

            *(s16 *)obj->padAE = flags;
            obj->moveSpeed = slope;
            floorHit = 1;
        } else {
            if (!Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i, 1)) {
                Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i, 0);
            }
            floorHit = 0;
        }
        if (floorHit) {
            if (obj->moveSpeed != 0) {
                if (obj->moveSpeed > 0) {
                    obj->velX += 56;
                    if (obj->velX > 1024) {
                        obj->velX = 1024;
                    }
                } else {
                    obj->velX -= 56;
                    if (obj->velX < -1024) {
                        obj->velX = -1024;
                    }
                }
            }
            obj->x.w += obj->velX << 8;
            if (x14_ClampOuterBoundsProbeEight(obj)) {
                obj->velX = 0;
            }
        } else {
            obj->substate = 4;
            obj->y.h.i -= 3;
        }
        break;
    }
    if (obj->velX < 0) {
        obj->rot += 16;
    } else {
        obj->rot -= 16;
    }
    obj->rot = *(u8 *)&obj->rot;
}

extern s16 x14_animHitboxTableA[][4], x14_animHitboxTableB[][4];

/* Animate the two variants, then expand them for a fixed time before release. */
void x14_AnimTwoVariantsExpandFixed(Obj *obj) {
    u32 level;

    switch (obj->substate) {
    case 0:
        if (obj->variant) {
            {
                /* Reuse v0 for the first bound so v1 can advance through the row. */
                register u32 offset __asm__("v0") = 0;
                register s16 *row __asm__("v1") = (s16 *)(offset + (u8 *)x14_animHitboxTableB);
                register s16 first __asm__("v0") = *row++;

                obj->boxHalfW = first;
                obj->boxW = *row++;
                obj->boxHalfH = *row++;
                obj->boxH = *row;
            }
        }
        Sound_PlayGetChannel(g_Area == 7 ? 244 : 228);
        obj->substate++;
        /* Fall through. */
    case 1:
        if (obj->variant) {
            obj->inView = 0;
            obj->y.h.i--;
        } else {
            {
                /* Reuse v0 for the first bound so v1 can advance through the row. */
                register u32 offset __asm__("v0") = ((u16 *)obj->anim)[1] * sizeof(*x14_animHitboxTableA);
                register s16 *row __asm__("v1") = (s16 *)(offset + (u8 *)x14_animHitboxTableA);
                register s16 first __asm__("v0") = *row++;

                obj->boxHalfW = first;
                obj->boxW = *row++;
                obj->boxHalfH = *row++;
                obj->boxH = *row;
            }
            obj->inView = 1;
        }
        if (Anim_Tick(obj)) {
            obj->timer = 60;
            obj->substate++;
        }
        break;
    case 2:
        if (obj->variant) {
            level = obj->actionFlag + 4;
            obj->inView = 1;
            obj->y.h.i--;
            obj->anim = NULL;
            if (level > 255) {
                *(s8 *)&obj->actionFlag = -1;
            } else {
                obj->actionFlag = level;
            }
            {
                /* Reuse v0 for the first bound so v1 can advance through the row. */
                register u32 offset __asm__("v0") = (obj->actionFlag >> 4) * sizeof(*x14_animHitboxTableB);
                register s16 *row __asm__("v1") = (s16 *)(offset + (u8 *)x14_animHitboxTableB);
                register s16 first __asm__("v0") = *row++;

                obj->boxHalfW = first;
                obj->boxW = *row++;
                obj->boxHalfH = *row++;
                obj->boxH = *row;
            }
        } else {
            obj->active = 2;
            obj->inView = 1;
            if ((obj->velX2 -= 2) <= 0) {
                obj->velX2 = 0;
            }
            level = obj->actionFlag + 4;
            if (level > 255) {
                *(s8 *)&obj->actionFlag = -1;
            } else {
                obj->actionFlag = level;
            }
            obj->ceilingHitSide = obj->actionFlag;
        }
        if (--obj->timer == -1) {
            obj->active = 2;
            obj->state = 3;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *x14_subtypeAnimsB[];

/* Dispatch the type 0x50 animation, rolling object and paired effects. */
void x14_DispatchBossRollingAttack(Obj *obj) {
    /* Keep the next state live across the second allocation. */
    s32 next;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->active = 1;
            obj->boxHalfW = 16;
            obj->boxW = 32;
            obj->boxHalfH = 16;
            obj->boxH = 32;
            obj->drawMode = 0;
            obj->renderFlags = 128;
            break;
        case 1:
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 10;
            obj->boxH = 20;
            obj->drawMode = 2;
            obj->renderFlags = 0;
            break;
        case 2:
            obj->active = 1;
            obj->boxHalfW = 16;
            obj->boxW = 24;
            obj->boxHalfH = 4;
            obj->boxH = 8;
            obj->drawMode = 10;
            obj->velX2 = 192;
            obj->actionFlag = 0;
            obj->ceilingHitSide = 0;
            obj->eventFlag = 0;
            obj->renderFlags = 128;
            break;
        }
        obj->depth = -12;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->tpage = 1;
        obj->state++;
        obj->model = sp_ExtraSpriteModels[0];
        obj->anim = x14_subtypeAnimsB[obj->subtype];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
            if (g_EventLocked != 1 && Anim_Tick(obj)) {
                obj->y.h.i += 8;
                {
                    u8 subtype = 2;
                    Obj *child = Actor_AllocEnemy();

                    if (child) {
                        child->active = 2;
                        child->type = OBJ_ENEMY_BOSS_ROLLING_ATTACK;
                        child->subtype = subtype;
                        child->variant = 0;
                        child->x.w = obj->x.h.i << 16;
                        child->y.w = obj->y.h.i << 16;
                        child->z.w = obj->z.h.i << 16;
                        child->dirFlags = obj->dirFlags & 1;
                    }
                }
                next = 3;
                {
                    u8 subtype = 2;
                    Obj *child = Actor_AllocEnemy();

                    if (child) {
                        child->active = 2;
                        child->type = OBJ_ENEMY_BOSS_ROLLING_ATTACK;
                        child->subtype = subtype;
                        child->variant = 1;
                        child->x.w = obj->x.h.i << 16;
                        child->y.w = obj->y.h.i << 16;
                        child->z.w = obj->z.h.i << 16;
                        child->dirFlags = obj->dirFlags & 1;
                    }
                }
                obj->y.h.i -= 8;
                obj->state = next;
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 1:
            if (g_EventLocked != 1) {
                x14_LaunchObjRollSlopesSlow(obj);
            }
            Obj_DispatchIfVisible(obj);
            break;
        case 2:
            if (g_EventLocked == 1) {
                if (obj->inView == 1) {
                    Obj_DispatchIfVisible(obj);
                }
                break;
            }
            x14_AnimTwoVariantsExpandFixed(obj);
            if (obj->inView == 1) {
                Obj_DispatchIfVisible(obj);
            }
            break;
        }
        break;
    case 2:
        if (g_EventLocked == 1) {
            Obj_DispatchIfVisible(obj);
            break;
        }
        Obj_DispatchIfVisible(obj);
        if (obj->subtype == 1) {
            {
                u8 subtype = 0;
                Obj *child = Actor_AllocEnemy();

                if (child) {
                    child->active = 2;
                    child->type = OBJ_ENEMY_BOSS_ROLLING_ATTACK;
                    child->subtype = subtype;
                    child->variant = 0;
                    child->x.w = obj->x.h.i << 16;
                    child->y.w = obj->y.h.i << 16;
                    child->z.w = obj->z.h.i << 16;
                    child->dirFlags = obj->dirFlags & 1;
                }
            }
            obj->state++;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
