#include "common.h"

extern PlayerFrameOffset g_PlayerPoseFrameOffsets[];
extern void *x01_actorAnimsD[];

/* Follow the player frame, then hop away and reset when off camera. */
void x01_FollowPlayerFrameHopReset(Obj *obj) {
    PlayerFrameOffset *offset;
    /* Mask once in v0 and copy the halfword to s0 for both projections. */
    register s16 angle asm("s0");
    register s32 wrapped asm("v0");
    s16 value;
    u8 flags;
    s16 *playerY;
    u8 visible;
    /* Keep the signed frame delta in v1 while loading the angle base. */
    register s32 delta asm("v1");
    s32 base;
    s16 dx, dy;
    s32 state;

    switch (obj->substate) {
    case 0:
        obj->substate = 1;
        break;
    case 1:
        Anim_Tick(obj);
        break;
    case 2:
        g_InfoCarriedItemState = 2;
        obj->substate = 5;
        obj->substate2 = 0;
        break;
    case 3:
        visible = g_PlayerInView;
        g_InfoCarriedItemState = 3;
        obj->active = 2;
        /* A separate block keeps the facing read between the two flag writes. */
        do {
            flags = obj->dispatchList;
            obj->inView = visible;
            delta = g_PlayerDirFlags;
            obj->dispatchList = flags | 0x80;
            obj->depth = -7;
            obj->dirFlags = delta & 1;
        } while (0);
        offset = g_PlayerPoseFrameOffsets + g_PlayerFrameToPose[*(u16 *)g_PlayerAnim];
        obj->anim = x01_actorAnimsD[offset->frame];
        if (offset->frame == 6) {
            obj->dirFlags ^= 1;
        }
        /* Load the angle byte before extending its sign for the projection. */
        if (obj->dirFlags & 1) {
            delta = *(volatile u8 *)&offset->angle;
            base = g_PlayerRotZ;
            delta = (s8)delta;
            base += 128;
            value = base - delta;
        } else {
            base = *(volatile u8 *)&offset->angle;
            value = (s8)base + g_PlayerRotZ;
        }
        angle = wrapped = value & 255;
        dx = Math_CosScale(angle, offset->distance);
        dy = Math_SinScale(angle, offset->distance);
        /* Scalar accesses preserve the coordinate load order. */
        *(s16 *)((u8 *)obj->xRef + 2) = g_PlayerXRef[1] + dx;
        playerY = &g_PlayerY;
        *(s16 *)((u8 *)obj + 0x16) = *playerY + dy;
        *(s16 *)((u8 *)obj->xRef2 + 2) = g_PlayerZRef[1];
        *(s32 *)((u8 *)obj + 0x8C) = g_PlayerRotZ;
        obj->depth = g_PlayerDepth + offset->layer;
#ifndef VERSION_JP
        if (g_Player.scale) {
            base = 1;
            state = 2;
            g_EventLocked = base;
            g_InputLocked = base;
            g_HudHidden = base;
            obj->dirFlags = 0;
            g_InfoCarriedItemState = state;
            obj->timer = 60;
            goto released;
        }
#endif
        if (g_PlayerXRef[1] < 881) {
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_HudHidden = 1;
            /* Keep facing and timer writes separate from the release stores. */
            *(volatile u16 *)&obj->dirFlags = 0;
            g_InfoCarriedItemState = 2;
            *(volatile u16 *)&obj->timer = 60;
            obj->state = 2;
            obj->substate = 5;
            obj->substate2 = 0;
        }
        if ((u32)((u16)g_PlayerXRef[1] - 2927) < 80 && *playerY >= -280) {
            obj->dirFlags = 1;
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_InfoCarriedItemState = 2;
            *(volatile u16 *)&obj->timer = 60;
            obj->state = 2;
            obj->substate = 5;
            obj->substate2 = 0;
        }
        if (g_PlayerZRef[1] > 0) {
#ifdef VERSION_JP
            g_EventLocked = 1;
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_InfoCarriedItemState = 2;
            *(volatile u16 *)&obj->dirFlags = 1;
            obj->state = 2;
            obj->substate = 5;
            obj->substate2 = 0;
#else
            base = 1;
            state = 2;
            g_EventLocked = base;
            g_InputLocked = base;
            g_HudHidden = base;
            g_InfoCarriedItemState = state;
            *(volatile u16 *)&obj->dirFlags = 1;
released:
            obj->state = state;
            obj->substate = 5;
            obj->substate2 = 0;
#endif
        }
        break;
    case 5:
        switch (obj->substate2) {
        case 0:
            obj->active = 2;
            g_InfoCarriedItemState = 2;
            obj->anim = x01_actorAnimsD[0];
            Anim_ReloadCountdown(obj);
            obj->moveTable = g_MoveTableBounceE;
            obj->velY2 = -0x400;
            Text_AllocObject(17, 2);
            obj->substate2++;
            /* fall through */
        case 1:
            Obj_MoveXByFacingTable(obj);
            Anim_Tick(obj);
            obj->y.w += obj->velY2 << 8;
            obj->velY2 += 32;
            if (obj->velY2 > 0) {
                obj->substate2++;
            }
            break;
        case 2:
            Obj_MoveXByFacingTable(obj);
            Anim_Tick(obj);
            obj->y.w += obj->velY2 << 8;
            obj->velY2 += 32;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 32)) {
                obj->anim = x01_actorAnimsD[0];
                Anim_ReloadCountdown(obj);
                obj->substate2++;
            }
            break;
        case 3:
            Obj_MoveXByFacingTable(obj);
            Anim_Tick(obj);
            obj->y.w += obj->velY2 << 8;
            obj->velY2 += 32;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->substate2++;
            }
            break;
        case 4:
            if (Anim_Tick(obj)) {
                obj->substate2++;
            }
            break;
        case 5:
            obj->anim = x01_actorAnimsD[0];
            Anim_ReloadCountdown(obj);
            obj->moveTable = g_MoveTableBounceE;
            obj->velY2 = -0x300;
            obj->dirFlags = g_PlayerXRef[1] >= obj->xRef->h.i;
            Obj_CullOffscreen(obj);
            obj->substate2++;
            break;
        case 6:
            Obj_MoveXByFacingTable(obj);
            Anim_Tick(obj);
            obj->y.w += obj->velY2 << 8;
            obj->velY2 += 32;
            if (obj->velY2 > 0) {
                obj->substate2++;
            }
            break;
        case 7:
            Obj_MoveXByFacingTable(obj);
            Anim_Tick(obj);
            obj->y.w += obj->velY2 << 8;
            obj->velY2 += 32;
            if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
                obj->anim = x01_actorAnimsD[0];
                Anim_ReloadCountdown(obj);
                obj->substate2 = 5;
            }
            break;
        }
        if (!obj->inView) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->xRef->h.i = 2472;
            obj->y.h.i = -512;
            obj->xRef2->h.i = 0;
            obj->active = 1;
            obj->dirFlags = 0;
            g_EventLocked = 0;
            g_InputLocked = 0;
            g_HudHidden = 0;
        }
        break;
    }
}

extern void *x01_propAnimA, *x01_propAnimE;
extern u8 g_X01EventProgressA;

/* Set up the two subtypes and choose a sound level from the player height. */
void x01_SetUpTwoSubtypesChoose(Obj *obj) {
    s32 volume;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            if (!g_InfoCarriedItemState || g_InfoCarriedItemState >= 3) {
                obj->state = 3;
                break;
            }
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 24;
            obj->boxH = 32;
            obj->rot = 0;
            obj->tpage = 10;
            obj->renderFlags = 0;
            obj->dispatchList |= 0x80;
            /* Store the model before fetching the animation. */
            *(volatile u32 *)&obj->model = sp_StageSpriteModels[0];
            obj->anim = x01_propAnimA;
            obj->drawMode = 2;
            Anim_ReloadCountdown(obj);
            obj->depth = -10;
            obj->state = 1;
            break;
        case 1:
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 24;
            obj->boxH = 32;
            obj->rot = 0;
            obj->tpage = 10;
            obj->renderFlags = 0;
            obj->dispatchList |= 0x80;
            obj->model = sp_StageSpriteModels[0];
            obj->anim = x01_propAnimE;
            obj->drawMode = 2;
            Anim_ReloadCountdown(obj);
            obj->state = 1;
            if (g_X01EventProgressA) {
                obj->state = 3;
            }
            break;
        }
        break;
    case 1:
#ifndef VERSION_JP
        if ((u32)(u16)g_PlayerXRef[1] - 2222 < 512 && !(Rand() & 63)) {
            if (g_PlayerY < -400) {
                volume = 127;
            } else if (g_PlayerY < -200) {
                volume = 112;
            } else {
                volume = 96;
            }
            Sound_Play2(65, volume);
        }
#endif
        if (Obj_DispatchIfVisible(obj) && !obj->subtype) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            x01_FollowPlayerFrameHopReset(obj);
            break;
        case 1:
            Inventory_Add(10, 1, 1);
            g_X01EventProgressA = 1;
            obj->state = 3;
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn a type 0x17 object in state 2 with the player facing bit. */
void x01_SpawnTwoSubtypeActor(u8 subtype, s32 x, s32 y, s32 z) {
    Obj *obj = Actor_AllocEnemy();

    if (obj) {
        obj->active = 1;
        obj->type = OBJ_ENEMY_X01_TWO_SUBTYPE_ACTOR;
        obj->dirFlags = g_PlayerDirFlags & 1;
        /* Scalar position stores keep the facing load ahead of all three writes. */
        *(s32 *)((u8 *)obj + 0x10) = (u32)x << 16;
        *(s32 *)((u8 *)obj + 0x14) = (u32)y << 16;
        *(s32 *)((u8 *)obj + 0x18) = (u32)z << 16;
        obj->subtype = subtype;
        obj->tpage = 10;
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        /* A scalar view keeps the first frame load before the scratchpad read. */
        obj->anim = *(void **)&x01_actorAnimsD;
        obj->drawMode = 2;
        Anim_ReloadCountdown(obj);
        obj->state = 2;
        obj->substate = 3;
        obj->substate2 = 0;
    }
}

extern void *x01_propAnimD;
extern u8 g_LeafButterflyDelivered;

/* Start the sprite and record its parent offset for attached subtypes. */
void x01_StartSpriteRecordParentOffset(Obj *obj) {
    Obj *parent;

    obj->boxHalfW = 10;
    obj->boxW = 20;
    obj->boxHalfH = 10;
    obj->boxH = 20;
    obj->renderFlags = 0;
    obj->drawMode = 0;
    obj->depth = -10;
    obj->dirFlags = Rand() & 1;
    obj->tpage = 8;
    obj->rotX = 0;
    obj->model = sp_StageSpriteModels[0];
    obj->anim = x01_propAnimD;
    Anim_ReloadCountdown(obj);
    switch (obj->subtype) {
    case 0:
        obj->active = 1;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        obj->dispatchList |= 0x80;
        /* Keep the counter update before the parent read. */
        *(volatile u8 *)&g_LeafButterflyDelivered = *(volatile u8 *)&g_LeafButterflyDelivered + 1;
        parent = obj->parent;
        obj->active = 2;
        obj->state = 2;
        obj->substate = 3;
        obj->depth = -4;
        obj->substate2 = 0;
        obj->originX = obj->xRef->w - parent->xRef->w;
        obj->originY = obj->y.w - parent->y.w;
        break;
    case 2:
        parent = obj->parent;
        obj->active = 2;
        obj->state = 2;
        obj->substate = 4;
        obj->substate2 = 0;
        obj->dispatchList |= 0x80;
        obj->originX = obj->xRef->w - parent->xRef->w;
        obj->originY = obj->y.w - parent->y.w;
        break;
    }
}


/* Drift in a wave, pause, reverse and retire off camera. */
void x01_DriftInWavePauseRev(Obj *obj) {
    s32 visible;

    switch (obj->substate2) {
    case 0:
        obj->timer = 4;
        if (obj->dirFlags) {
            obj->velX = -256;
        } else {
            obj->velX = 256;
        }
        obj->velY2 = 0;
        obj->velX2 = 0;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX << 8;
        obj->y.w = obj->y.w + ((g_SinTable[obj->rotX] * obj->velX) >> 4) - 0x8000;
        obj->rotX = (obj->rotX + 2) & 255;
        Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i, obj->y.h.i, (s16)obj->dirFlags);
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8);
        if (!obj->rotX && --obj->timer == -1) {
            obj->timer = 8;
            obj->substate2++;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (--obj->timer == -1) {
            obj->substate2 = 0;
            obj->velX = -obj->velX;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    }
    if (!obj->inView) {
        if ((u16)(obj->y.h.i - sp_CameraY + 176) > 352) {
            visible = 0;
        } else {
            visible = (u16)(obj->xRef->h.i - sp_CameraX + 300) <= 600;
        }
        if (!visible) {
            obj->active = 2;
            obj->state = 3;
            /* Reuse the counter address across the read and write. */
            *(volatile u8 *)&g_SpawnedType1FCount = *(volatile u8 *)&g_SpawnedType1FCount - 1;
        }
    }
}

extern void *x01_propAnimB;
extern u8 g_InvLeafButterfly;

#ifndef VERSION_JP
/* Align the player with the object and hold the control flags for 250 ticks. */
void x01_AlignPlayerObjHoldCtrl(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->depth = -7;
        obj->anim = x01_propAnimB;
        Anim_ReloadCountdown(obj);
        obj->rot = 0;
        obj->substate2++;
        obj->dispatchList |= 0x80;
        /* fall through */
    case 1:
        if (g_LeafButterflyDelivered == 1 && !g_InvLeafButterfly && !g_EvLeafButterflies) {
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_GameState.hudHidden = 1;
            obj->dirFlags = g_Player.dirFlags & 1;
            common_SetHudAnimAndLatch(&g_Player, 13, 0);
            g_Player.rot = 0;
            g_Player.xRef->h.i = obj->xRef->h.i;
            obj->y.h.i = g_Player.y.h.i + 8;
            Audio_StartUncachedEntry(178, 0, 0);
            obj->timer = 250;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer <= 0) {
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_GameState.hudHidden = 0;
            obj->substate2 = 1;
        }
        break;
    }
}
#endif

/* Accelerate between the parent bounds until reaching its upper edge. */
void x01_AccelParentBoundsReachingUpper(Obj *obj) {
    Obj *parent = obj->parent;
    s16 edge;
    Fix32 *x;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags = g_PlayerDirFlags & 1;
        edge = parent->xRef->h.i - parent->boxHalfW;
        if (obj->xRef->h.i < edge) {
            obj->xRef->h.i = edge;
            obj->dirFlags = 0;
        }
        edge = parent->xRef->h.i + parent->boxHalfW;
        if (obj->xRef->h.i > edge) {
            obj->xRef->h.i = edge;
            obj->dirFlags = 1;
        }
        obj->velX = Rand() & 15;
        if (obj->dirFlags & 1) {
            obj->velX = -obj->velX;
        }
        obj->velX2 = 0;
        obj->velY2 = 0;
        Inventory_Remove(16, 1);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        edge = obj->xRef->h.i - (parent->xRef->h.i - parent->boxHalfW);
        if ((u16)edge > parent->boxW) {
            obj->velX = -obj->velX;
        }
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velX2 += obj->velX;
        obj->velY2 -= 16;
#ifndef VERSION_JP
        edge = parent->xRef->h.i - parent->boxHalfW;
        if (obj->xRef->h.i < edge) {
            obj->xRef->h.i = edge;
        } else {
            edge = parent->xRef->h.i + parent->boxHalfW;
            if (obj->xRef->h.i > edge) {
                obj->xRef->h.i = edge;
            }
        }
#endif
        obj->rotX = (obj->rotX + 2) & 255;
        edge = parent->y.h.i - parent->boxHalfH;
        if (obj->y.h.i < edge) {
            /* Keep both writes to the control flag ahead of the offset updates. */
            do {
                g_PlayerControlMode = 0;
                *(volatile u8 *)&g_EventLocked = 0;
                g_InputLocked = 0;
                *(volatile u8 *)&g_EventLocked = 0;
            } while (0);
            do {
                x = obj->xRef;
                obj->y.h.i = edge;
            } while (0);
            obj->originX = x->w - parent->xRef->w;
            obj->originY = obj->y.w - parent->y.w;
            obj->substate = 4;
            obj->substate2 = 0;
        }
        break;
    }
}

extern s16 x01_animVelTable[][2];

/* Alternate between waving, waiting and sliding within the parent bounds. */
void x01_AltWavingWaitingSlidingParent(Obj *obj) {
    u8 unused[8]; /* Preserve the original frame size. */
    s16 (*waves)[2];
    Obj *parent = obj->parent;
    s32 x = parent->xRef->w;
    s32 y = parent->y.w;

    switch (obj->substate2) {
    case 0:
        switch (Rand() & 3) {
        case 0:
            obj->substate2 = 1;
            break;
        case 1:
            obj->substate2 = 1;
            break;
        case 2:
            obj->substate2 = 5;
            break;
        case 3:
            obj->substate2 = 7;
            break;
        }
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        break;
    case 1:
        obj->dirFlags = Rand() & 1;
        obj->animIndex = Rand() & 3;
        obj->velX2 = x01_animVelTable[obj->animIndex][0];
        waves = x01_animVelTable;
        if (obj->dirFlags & 1) {
            obj->velX2 = -obj->velX2;
        }
        /* Subtracting a negative product indexes waves[unk74][1] while
         * keeping the table base first in GCC's address calculation. */
        obj->velY2 = (*(waves - (obj->animIndex * -1)))[1];
        obj->timer = 200;
        obj->rotX = 0;
        obj->rot = 0;
        obj->substate2++;
        /* fall through */
    case 2:
        Anim_Tick(obj);
        if ((u16)(obj->xRef->h.i - (parent->xRef->h.i - parent->boxHalfW)) > parent->boxW) {
            obj->dirFlags ^= 1;
            obj->velX2 = -obj->velX2;
        }
        obj->originX += obj->velX2 * 256;
        obj->xRef->w = obj->originX + x;
        obj->rotX = (obj->rotX + 2) & 255;
        obj->y.w = obj->originY + y + (Math_SinScale(obj->rotX, obj->velY2) * 256);
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    case 3:
        obj->dirFlags = Rand() & 1;
        obj->velX2 = 0;
        obj->velY2 = 0;
        obj->velX = 0;
        obj->velY = 0;
        obj->timer = 60;
        obj->substate2++;
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        break;
    case 4:
        Anim_Tick(obj);
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    case 5:
        obj->dirFlags = Rand() & 1;
        obj->velX2 = 0;
        obj->velY2 = 0x300;
        obj->velX = 0;
        obj->velY = 0;
        obj->timer = 40;
        obj->substate2++;
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
            obj->substate2 = 0;
        }
        break;
    case 6:
        Anim_Tick(obj);
        obj->originY += obj->velY2 * 256;
        obj->velY2 -= 32;
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        if (obj->velY2 < 0) {
            obj->velY2 = 0;
        }
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    case 7:
        obj->dirFlags = Rand() & 1;
        obj->velX2 = 0;
        obj->velY2 = -0x300;
        obj->velX = 0;
        obj->velY = 0;
        obj->timer = 40;
        obj->substate2++;
        if (obj->y.h.i > parent->y.h.i + parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i + parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
            obj->substate2 = 0;
        }
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        break;
    case 8:
        Anim_Tick(obj);
        obj->originY += obj->velY2 * 256;
        obj->velY2 += 32;
        obj->xRef->w = obj->originX + x;
        obj->y.w = obj->originY + y;
        if (obj->velY2 > 0) {
            obj->velY2 = 0;
        }
        if (obj->y.h.i < parent->y.h.i - parent->boxHalfH) {
            obj->y.h.i = parent->y.h.i - parent->boxHalfH;
            obj->originY = obj->y.w - parent->y.w;
        }
        if (--obj->timer <= 0) {
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_LeafButterflySpawned, g_LeafButterflyHintCount;

/* Dispatch sprite movement and count completed interactions by stage. */
void x01_DispatchSpriteMoveCountCompleted(Obj *obj) {
    switch (obj->state) {
    case 0:
        x01_StartSpriteRecordParentOffset(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!obj->substate) {
            x01_DriftInWavePauseRev(obj);
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
#ifdef VERSION_JP
            if (!obj->substate2) {
                obj->depth = -7;
                obj->anim = x01_propAnimB;
                Anim_ReloadCountdown(obj);
                obj->rot = 0;
                obj->substate2++;
                obj->dispatchList |= 0x80;
            }
#else
            x01_AlignPlayerObjHoldCtrl(obj);
#endif
            break;
        case 1:
        case 2:
            if (!obj->substate2) {
                obj->anim = x01_propAnimB;
                Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
                if (g_LeafButterflyDelivered == 1 && !g_InvLeafButterfly) {
                    Audio_StartUncachedEntry(178, 0, 0);
                }
#endif
                g_SpawnedType1FCount--;
                Inventory_Add(16, 1, 1);
                if (g_Stage == 1) {
                    g_LeafButterflySpawned++;
                } else {
                    g_LeafButterflyHintCount++;
                }
                obj->state = 3;
                obj->substate = 0;
                obj->substate2 = 0;
            }
            break;
        case 3:
            x01_AccelParentBoundsReachingUpper(obj);
            break;
        case 4:
            x01_AltWavingWaitingSlidingParent(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
