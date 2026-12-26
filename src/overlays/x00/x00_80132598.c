#include "common.h"

extern void *x00_actorAnimsC[], *x00_actorAnimE, *x00_actorAnimF;

/* Launch the sprite, change its animation on contact and wait for landing. */
void x00_LaunchSpriteChangeAnimOn(Obj *obj) {
    u16 area;
    u16 flags;

    switch (obj->substate2) {
    case 0:
        obj->boxHalfW = 8;
        obj->boxW = 16;
        obj->boxHalfH = 8;
        obj->boxH = 16;
        obj->active = 2;
        /* Scalar stores preserve the order of the area and animation loads. */
        *(s16 *)((u8 *)obj + 0x7C) = obj->xRef->h.i;
        *(s16 *)((u8 *)obj + 0x7E) = -1024;
        obj->anim = x00_actorAnimE;
        Anim_ReloadCountdown(obj);
        area = g_Area;
#ifndef VERSION_JP
        *(s16 *)((u8 *)obj + 0x78) = 1;
#endif
        obj->onFlaggedCell = area;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        flags = ((u16 *)obj->anim)[2];
        obj->dirFlags = flags;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) obj->substate2 = 2;
        break;
    case 2:
        Anim_Tick(obj);
        flags = ((u16 *)obj->anim)[2];
        obj->dirFlags = flags;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 32)) {
            *(u16 *)((u8 *)obj + 0x2E) = g_PlayerDirFlags ^ 1;
            obj->anim = x00_actorAnimF;
            Anim_ReloadCountdown(obj);
            obj->substate2 = 3;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16)) {
            obj->active = 1;
            obj->substate2 = 4;
        }
        break;
    case 4:
        if (Anim_Tick(obj)) {
            obj->anim = x00_actorAnimsC[0];
            Anim_ReloadCountdown(obj);
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    }
}

extern u8 g_EvTakeMeHome;
extern s32 g_PlayerModelFlag;
extern s8 g_PlayerPoseFrames[][4];
extern void *x00_effectAnimB;

typedef struct {
    u8 data[12];
} X00Position;

/* Follow the player using frame offsets, then launch or release the sprite by area. */
void x00_FollowPlayerFrameOffsetsLaunch(Obj *obj) {
    X00Position pos;
    s8 *frame;
    u8 *player;
    s16 *playerY;
    s16 angle;
    void *anim;
    u8 visible;
    u16 facing;
    s16 direction, dy;
#ifndef VERSION_JP
    /* Binding the masked result to v0 keeps one sign extension for both facings. */
    register u16 wrapped asm("v0");
#endif

    switch (obj->state) {
    case 0:
        switch (obj->substate) {
        case 0:
            if (g_AbilityFlags & 6) {
                obj->state = 3;
                break;
            }
            obj->boxHalfW = 8;
            obj->boxW = 16;
            obj->boxHalfH = 24;
            obj->boxH = 32;
            obj->rot = 0;
            obj->tpage = 11;
            obj->renderFlags = 0;
            /* Scalar stores preserve the order of the model and animation loads. */
            *(s32 *)((u8 *)obj + 0x3C) = sp_StageSpriteModels[0];
            anim = x00_actorAnimE;
            obj->drawMode = 2;
            obj->anim = anim;
            Anim_ReloadCountdown(obj);
            obj->substate++;
            break;
        case 1:
            obj->inView = 0;
            ObjList2_Push(obj);
            break;
        }
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            switch (obj->substate) {
            case 0:
                x00_LaunchSpriteChangeAnimOn(obj);
                break;
            case 1:
                x00_FacePlayerWaitHopRelease(obj);
                break;
            }
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
#ifdef VERSION_JP
            {
                u32 *flags = &g_AbilityFlags;

                *flags |= 2;
            }
            Audio_StartUncachedEntry(3, 0, 0);
            Inventory_Add(1, 1, 1);
            obj->substate = 1;
#else
            switch (obj->substate2) {
            case 0:
                player = &g_PlayerInView;
                *player = 1;
                g_PlayerRotZ = 0;
                {
                    u32 *flags = &g_AbilityFlags;

                    *flags |= 2;
                }
                common_SetHudAnimAndLatch((Obj *)(player - 1), 13, 0);
                /* Keep the timer store ahead of the flag load. */
                do {
                    obj->timer = 2;
                } while (0);
                if (!g_EvTakeMeHome) {
                    obj->limitX = 1;
                    obj->xRef->h.i = g_PlayerXRef[1];
                    g_PlayerY = obj->y.h.i - obj->boxHalfH;
                    Audio_StartUncachedEntry(3, 0, 0);
                    obj->timer = 300;
                    g_EventLocked = 1;
                    g_InputLocked = 1;
                }
                Inventory_Add(1, 1, 1);
                obj->substate2++;
                /* fall through */
            case 1:
                if (--obj->timer <= 0) {
                    g_EventLocked = 0;
                    g_InputLocked = 0;
                    obj->substate = 1;
                }
                break;
            }
#endif
            break;
        case 1:
            Anim_Tick(obj);
            break;
        case 2:
#ifndef VERSION_JP
            if (obj->limitX) {
                g_EventLocked = 0;
                g_InputLocked = 0;
            }
#endif
            {
                u32 *flags = &g_AbilityFlags;

                *flags &= ~2;
            }
            obj->substate = 5;
            obj->substate2 = 0;
            break;
        case 3:
            visible = g_PlayerInView;
            obj->active = 2;
            obj->inView = visible;
            facing = g_PlayerDirFlags;
            obj->dispatchList |= 0x80;
            /* Scalar stores keep the frame and position reads in order. */
            *(u16 *)((u8 *)obj + 0x2E) = facing & 1;
            frame = g_PlayerPoseFrames[g_PlayerFrameToPose[(u16)*g_PlayerAnim]];
            obj->anim = x00_actorAnimsC[frame[0]];
#ifdef VERSION_JP
            {
                u16 dir;

                if (obj->dirFlags & 1) {
                    angle = g_PlayerRotZ + 128;
                    angle -= frame[2];
                    dir = angle & 255;
                } else {
                    angle = frame[2] + g_PlayerRotZ;
                    dir = angle & 255;
                }
                obj->xRef->h.i = g_PlayerXRef[1] + Math_CosScale((s16)dir, frame[3]);
                dy = Math_SinScale((s16)dir, frame[3]);
                *(s16 *)((u8 *)obj + 0x16) = g_PlayerY + dy;
            }
#else
            if (obj->dirFlags & 1) {
                angle = g_PlayerRotZ + 128;
                angle -= frame[2];
                wrapped = angle & 255;
            } else {
                angle = frame[2] + g_PlayerRotZ;
                wrapped = angle & 255;
            }
            direction = (s16)wrapped;
            obj->xRef->h.i = g_PlayerXRef[1] + Math_CosScale(direction, frame[3]);
            dy = Math_SinScale(direction, frame[3]);
            playerY = &g_PlayerY;
            *(s16 *)((u8 *)obj + 0x16) = *playerY + dy;
#endif
            *(s16 *)((u8 *)obj->xRef2 + 2) = g_PlayerZRef[1];
            obj->rot = g_PlayerRotZ;
            obj->depth = g_PlayerDepth + frame[1];
            if (g_PlayerState == 2) {
                {
                    u32 *flags = &g_AbilityFlags;

                    *flags &= ~2;
                }
                obj->state = 2;
                obj->substate = 5;
                obj->substate2 = 0;
            }
            if (g_Stage) break;
#ifndef VERSION_JP
            if (!g_Area && g_PlayerSubstate == 32 && g_PlayerZRef[1] > 0 &&
                *playerY >= -47 && (u16)g_PlayerXRef[1] - 1024U < 24) {
                g_AbilityFlags &= ~2;
                obj->state = 2;
                obj->substate = 5;
                obj->substate2 = 0;
            }
#endif
            if (g_AbilityFlags & 4) break;
            if (g_AbilityFlags & 2) {
                if (g_PlayerModelFlag) {
                    obj->state = 2;
                    obj->substate = 5;
                    obj->substate2 = 0;
                } else {
                    switch (g_Area) {
                    case 2:
                        if (g_PlayerXRef[1] > 2656) obj->substate = 6;
                        break;
                    case 5:
#ifdef VERSION_JP
                        if (g_PlayerXRef[1] > 188) {
                            obj->substate = 4;
                        }
#else
                        if (g_PlayerXRef[1] > 188 && !g_PlayerAreaFlag) {
                            obj->substate = 4;
                            g_EventLocked = 1;
                            g_InputLocked = 1;
                        }
#endif
                        break;
                    }
                }
            }
            break;
        case 4:
            switch (obj->substate2) {
            case 0:
                obj->active = 2;
                obj->dirFlags = 0;
                /* Keep the rotation reset before the animation load. */
                *(s32 *)((u8 *)obj + 0x8C) = 0;
                Inventory_Remove(1, 1);
                obj->anim = x00_effectAnimB;
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceH;
                obj->velY2 = -640;
                Text_CreateAtPos(5, 0, 256, 156);
                g_PlayerDirFlags = 0;
#ifdef VERSION_JP
                g_HudHidden = 1;
#endif
                obj->substate2++;
                break;
            case 1:
                Anim_Tick(obj);
                Obj_MoveXByFacingTable(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (obj->velY2 > 0) obj->substate2++;
                break;
            case 2:
                Anim_Tick(obj);
                Obj_MoveXByFacingTable(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (obj->y.h.i >= -239) {
#ifdef VERSION_JP
                    Audio_InvalidateAndRestart(3, 0);
                    pos = *(X00Position *)&obj->x;
                    Obj_SpawnVelMode5(16, 0, (s32)&pos);
                    Obj_SpawnVelMode5(16, 0, (s32)&pos);
                    ((struct { u8 v; } *)&g_HudHidden)->v = 0;
                    obj->state = 3;
                    common_SpawnStageEffect(1, obj->x.h.i, obj->y.h.i - 32, obj->z.h.i);
                    {
                        u32 *flags = &g_AbilityFlags;

                        *flags |= 4;
                        *flags &= ~2;
                    }
#else
                    g_PlayerInView = 1;
                    pos = *(X00Position *)&obj->x;
                    Obj_SpawnVelMode5(16, 0, (s32)&pos);
                    Obj_SpawnVelMode5(16, 0, (s32)&pos);
                    Audio_InvalidateAndRestart(3, 0);
                    common_SpawnStageEffect(1, obj->x.h.i, obj->y.h.i - 32, obj->z.h.i);
                    {
                        u32 *flags = &g_AbilityFlags;

                        *flags |= 4;
                        *flags &= ~2;
                    }
                    obj->timer = 300;
                    obj->substate2++;
#endif
                }
                break;
#ifndef VERSION_JP
            case 3:
                if (--obj->timer <= 0) {
                    g_EventLocked = 0;
                    g_InputLocked = 0;
                    obj->state = 3;
                }
                break;
#endif
            }
            break;
        case 5:
            if (!obj->inView) obj->state = 3;
            switch (obj->substate2) {
            case 0:
                *(s32 *)((u8 *)obj + 0x8C) = 0;
                obj->active = 2;
                obj->anim = x00_effectAnimB;
                Anim_ReloadCountdown(obj);
                Inventory_Remove(1, 1);
                obj->moveTable = g_MoveTableBounceE;
                obj->dirFlags = g_PlayerXRef[1] >= obj->xRef->h.i;
                obj->velY2 = -1024;
                {
                    u32 *flags = &g_AbilityFlags;

                    *flags &= ~2;
                }
                Text_AllocObject(16, 2);
                obj->substate2++;
                /* fall through */
            case 1:
                Obj_MoveXByFacingTable(obj);
                Anim_Tick(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (obj->velY2 > 0) obj->substate2++;
                break;
            case 2:
                Obj_MoveXByFacingTable(obj);
                Anim_Tick(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                    obj->anim = x00_actorAnimF;
                    Anim_ReloadCountdown(obj);
                    obj->substate2++;
                }
                break;
            case 3:
                Obj_MoveXByFacingTable(obj);
                Anim_Tick(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                    obj->substate2++;
                }
                break;
            case 4:
                if (Anim_Tick(obj)) obj->substate2++;
                break;
            case 5:
                obj->anim = x00_actorAnimsC[0];
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceE;
                obj->velY2 = -768;
                obj->dirFlags = g_PlayerXRef[1] >= obj->xRef->h.i;
                Obj_CullOffscreen(obj);
                obj->substate2++;
                break;
            case 6:
                Obj_MoveXByFacingTable(obj);
                Anim_Tick(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (obj->velY2 > 0) obj->substate2++;
                break;
            case 7:
                Obj_MoveXByFacingTable(obj);
                Anim_Tick(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
                    obj->anim = x00_actorAnimsC[0];
                    Anim_ReloadCountdown(obj);
                    obj->substate2 = 5;
                }
                break;
            }
            break;
        case 6:
            switch (obj->substate2) {
            case 0:
                obj->active = 2;
                /* Keep the facing reset before the animation load. */
                *(s16 *)((u8 *)obj + 0x2E) = 0;
                obj->anim = x00_effectAnimB;
                Anim_ReloadCountdown(obj);
                obj->moveTable = g_MoveTableBounceJ;
                obj->velY2 = -512;
                Inventory_Remove(1, 1);
                {
                    u32 *flags = &g_AbilityFlags;

                    *flags &= ~2;
                }
                Text_CreateAtPos(5, 1, 256, 156);
                obj->substate2++;
                break;
            case 1:
                Anim_Tick(obj);
                Obj_MoveXByFacingTable(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (obj->velY2 > 0) obj->substate2++;
                break;
            case 2:
                Anim_Tick(obj);
                Obj_MoveXByFacingTable(obj);
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 32;
                if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) obj->state = 3;
                break;
            }
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

/* Spawn a type-0x12 sprite facing the same way as the player. */
void x00_SpawnFollowingLaunchEnemy(s32 x, s32 y, s32 z) {
    Obj *obj = Actor_AllocEnemy();

    if (obj) {
        u16 facing;

        obj->active = 1;
        obj->type = OBJ_ENEMY_X00_FOLLOW_LAUNCH;
        facing = g_PlayerDirFlags;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->tpage = 11;
        obj->renderFlags = 0;
        obj->dirFlags = facing & 1;
        /* The scalar store keeps the animation load after the model store. */
        *(s32 *)((u8 *)obj + 0x3C) = sp_StageSpriteModels[0];
        obj->anim = x00_actorAnimE;
        obj->drawMode = 2;
        Anim_ReloadCountdown(obj);
        obj->state = 2;
        obj->substate = 3;
        obj->substate2 = 0;
    }
}

extern void *x00_propAnimB, *x00_propAnimF;

/* Separate identical cases keep the original switch comparisons. */
/* Choose a random animation and play it for 32 or 64 updates. */
void x00_IdenticalCasesOriginalSwitch(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch (obj->substate2) {
        case 0:
            if (Rand() & 1) {
                obj->anim = x00_propAnimB;
                Anim_ReloadCountdown(obj);
                obj->timer = 64;
                obj->substate2 = 2;
            } else {
                obj->anim = x00_propAnimF;
                Anim_ReloadCountdown(obj);
                obj->timer = 32;
                obj->substate2 = 1;
            }
            break;
        case 1:
            Anim_Tick(obj);
            if (--obj->timer == 0) obj->substate2 = 0;
            break;
        case 2:
            Anim_Tick(obj);
            if (--obj->timer == 0) obj->substate2 = 0;
            break;
        }
        break;
    case 1:
        switch (obj->substate2) {
        case 0:
            switch (Rand() & 3) {
            case 0:
            case 1:
                obj->anim = x00_propAnimB;
                Anim_ReloadCountdown(obj);
                obj->timer = 64;
                obj->substate2 = 1;
                break;
            case 2:
                obj->anim = x00_propAnimF;
                Anim_ReloadCountdown(obj);
                obj->timer = 32;
                obj->substate2 = 1;
                break;
            case 3:
                obj->anim = x00_propAnimF;
                Anim_ReloadCountdown(obj);
                obj->timer = 32;
                obj->substate2 = 1;
                break;
            }
            break;
        case 1:
            Anim_Tick(obj);
            if (--obj->timer == 0) obj->substate2 = 0;
            break;
        }
        break;
    }
}

/* Run the launch sequence independently of the event controller. */
void x00_RunLaunchSeqEventCtrl(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->anim = x00_propAnimB;
        Anim_ReloadCountdown(obj);
        obj->dirFlags = 0;
        obj->velX2 = 0x200;
        obj->velY2 = -0x400;
        obj->clut = GetClut(256, 496);
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 0x40;
        if (obj->velY2 > 0x780) {
            obj->velY2 = 0x780;
        }
        if (!obj->inView) {
            obj->state = 3;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
}

/* Set up the sprite, cycle its animation and launch it on command. */
void x00_SetUpSpriteCycleAnim(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->boxHalfW = 10;
        obj->boxW = 20;
        obj->boxHalfH = 16;
        obj->boxH = 32;
        obj->tpage = 8;
        obj->dirFlags = 1;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x00_propAnimB;
        Anim_ReloadCountdown(obj);
        obj->renderFlags = 1;
        obj->drawMode = 0;
        obj->clut = GetClut(256, 497 - obj->subtype);
        Anim_ReloadCountdown(obj);
        obj->rot = 0;
        obj->dispatchList |= 0x80;
        obj->state++;
        obj->substate = obj->subtype;
        if (g_EvWhoAreYou == 255) obj->state = 3;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (g_EvWhoAreYou == 255) {
            if (!obj->inView) obj->state = 3;
        } else if (!obj->inView) {
            break;
        }
        x00_IdenticalCasesOriginalSwitch(obj);
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            if (obj->inView) obj->substate = 1;
            break;
        case 1:
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                obj->anim = x00_propAnimB;
                Anim_ReloadCountdown(obj);
                obj->dirFlags = 0;
                obj->velX2 = 0x200;
                obj->velY2 = -0x400;
                obj->clut = GetClut(256, 496);
                obj->substate2++;
                /* fall through */
            case 1:
                Anim_Tick(obj);
                obj->xRef->w += obj->velX2 << 8;
                obj->y.w += obj->velY2 << 8;
                obj->velY2 += 0x40;
                if (obj->velY2 > 0x780) {
                    obj->velY2 = 0x780;
                }
                if (!obj->inView) {
                    obj->state = 3;
                    obj->substate = 0;
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}

extern void *x00_npcAnimB, *x00_npcAnimH;

/* Start with a short jump, then repeat longer jumps after each landing. */
void x00_StartShortJumpRepeatLonger(Obj *obj) {
    s16 hit;

    switch (obj->substate2) {
    case 0:
        obj->anim = x00_npcAnimB;
        Anim_ReloadCountdown(obj);
        obj->dirFlags = 1;
        obj->velX2 = -192;
        obj->velY2 = -256;
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) obj->substate2++;
        break;
    case 2:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        hit = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + (obj->boxH - obj->boxHalfH));
        if (obj->hitFlag | hit) {
            obj->active = 4;
            obj->anim = x00_npcAnimH;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 3:
        if (Anim_Tick(obj)) {
            obj->anim = x00_npcAnimB;
            Anim_ReloadCountdown(obj);
            obj->velX2 = (obj->dirFlags & 1) ? -768 : 768;
            obj->velY2 = -768;
            obj->substate2++;
        }
        break;
    case 4:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) obj->substate2++;
        break;
    case 5:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + (obj->boxH - obj->boxHalfH))) obj->substate2 = 3;
        break;
    }
    if (!obj->inView) {
        obj->state = 3;
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

#ifndef VERSION_JP
extern void *x00_npcAnimA, *x00_npcAnimK;

/* Jump as the player approaches, then move to the fixed event position. */
void x00_JumpPlayerApproachesMoveFixed(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->anim = x00_npcAnimA;
        Anim_ReloadCountdown(obj);
        /* Scalar stores keep the player and progress flag accesses in order. */
        *(u16 *)((u8 *)obj + 0x2E) = 1;
        if (!g_PlayerZRef[1] && (u16)(g_PlayerXRef[1] - obj->xRef->h.i + 80) < 160) {
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
            obj->substate2++;
        }
        break;
    case 1:
        obj->anim = x00_npcAnimK;
        Anim_ReloadCountdown(obj);
        obj->dirFlags = 0;
        obj->velX2 = 192;
        obj->velY2 = -1152;
        obj->substate2++;
        /* fall through */
    case 2:
        Anim_Tick(obj);
        obj->xRef->w += obj->velX2 << 8;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 32;
        if (obj->velY2 > 0) {
            obj->anim = x00_npcAnimB;
            Anim_ReloadCountdown(obj);
            obj->dirFlags = obj->xRef->h.i > 312;
            obj->velX = (312 - obj->xRef->h.i) >> 6;
            obj->velY = (-284 - obj->y.h.i) >> 6;
            obj->velY2 = -512;
            obj->timer = 64;
            obj->substate2++;
        }
        break;
    case 3:
        Anim_Tick(obj);
        obj->xRef->h.i += obj->velX;
        obj->y.h.i += obj->velY;
        obj->y.w += obj->velY2 << 8;
        obj->velY2 += 16;
        if (--obj->timer <= 0) {
            obj->anim = x00_npcAnimA;
            Anim_ReloadCountdown(obj);
            obj->dirFlags = 0;
            obj->subtype = 0;
            obj->xRef->h.i = 312;
            *(s16 *)((u8 *)obj + 0x16) = -284;
            g_X00MonkeyIntroSeen = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
        }
        break;
    }
}
#endif

extern void *x00_npcAnimD, *x00_npcAnimI, *x00_npcAnimJ;

/* Run the type-0x15 sprite's approach, event animations and repeated jumps. */
void x00_RunApproachEnemyEvent(Obj *obj) {
    switch (obj->state) {
    case 0:
        /* Keep all setup stores before loading the model from scratchpad. */
        *(s16 *)((u8 *)obj + 0x6C) = 10;
        *(s16 *)((u8 *)obj + 0x6E) = 20;
        *(s16 *)((u8 *)obj + 0x70) = 16;
        *(s16 *)((u8 *)obj + 0x72) = 32;
        *(s16 *)((u8 *)obj + 0x1E) = 1;
        *(u8 *)((u8 *)obj + 0xA) = 2;
        *(s8 *)((u8 *)obj + 0xF) = -8;
        *(u8 *)((u8 *)obj + 0xD) = 0;
        *(u32 *)((u8 *)obj + 0x3C) = sp_CommonSpriteModel;
        obj->anim = x00_npcAnimD;
        Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
        *(volatile s32 *)&obj->rot = 0;
        obj->dispatchList |= 128;
        obj->state++;
        if (g_AbilityFlags & 0x40) obj->state = 3;
#else
        obj->rot = 0;
        obj->dispatchList |= 128;
        obj->state++;
        if (g_EvAHungryMonkey == 255) obj->state = 3;
#endif
        break;
    case 1:
#ifdef VERSION_JP
        if (g_AbilityFlags & 0x40) {
            obj->active = 2;
            Obj_DispatchIfVisible(obj);
            if (!obj->inView) obj->state = 3;
        } else {
            Obj_DispatchIfVisible(obj);
        }
#else
        if (obj->subtype == 99) {
            Obj_DispatchIfVisible(obj);
            x00_JumpPlayerApproachesMoveFixed(obj);
        } else if (g_EvAHungryMonkey == 255) {
            obj->active = 2;
            Obj_DispatchIfVisible(obj);
            if (!obj->inView) obj->state = 3;
        } else {
            Obj_DispatchIfVisible(obj);
        }
#endif
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->anim = x00_npcAnimI;
                Anim_ReloadCountdown(obj);
                obj->substate2++;
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                obj->anim = x00_npcAnimJ;
                Anim_ReloadCountdown(obj);
                obj->substate2++;
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 2:
            obj->state = 3;
            break;
        case 3:
            x00_StartShortJumpRepeatLonger(obj);
            break;
        case 4:
            Anim_Tick(obj);
            break;
        }
        break;
    case 3:
        Actor_FreeEnemy(obj);
        break;
    }
}
