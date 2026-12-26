#include "common.h"

/* Update movement according to the player state and check for held buttons. */
void x14_UpdateMovePlayerStateCheck(u8 *obj) {
    Obj *player = &g_Player;

    if (!g_CameraLocked) {
        switch (g_PlayerContactState) {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            Camera_TrackPlayerX(obj);
            Camera_TrackPlayerY(obj);
            obj[0x3C] = obj[0x3D] = 0;
            break;
        case 4:
            if (player->padA8[1]) {
                Camera_TrackPlayerX(obj);
                Camera_TrackPlayerY(obj);
                obj[0x3C] = obj[0x3D] = 0;
                break;
            }
            if ((player->dirFlags & 1) != *(u16 *)(obj + 0x58)) {
                *(u16 *)(obj + 0x58) = player->dirFlags & 1;
                obj[0x3C] = obj[0x3D] = 0;
            }
            if (!obj[0x3C]) {
                Camera_TrackPlayerX(obj);
            }
            Camera_TrackPlayerY(obj);
            obj[0x3D] = 0;
            break;
        case 3:
            if ((player->dirFlags & 1) != *(u16 *)(obj + 0x58)) {
                *(u16 *)(obj + 0x58) = player->dirFlags & 1;
                obj[0x3D] = 0;
            }
            Camera_TrackPlayerX(obj);
            if (!obj[0x3D]) {
                Camera_TrackPlayerY(obj);
            }
            break;
        case 1:
        case 2:
        case 5:
            if ((player->dirFlags & 1) != *(u16 *)(obj + 0x58)) {
                *(u16 *)(obj + 0x58) = player->dirFlags & 1;
                obj[0x3C] = obj[0x3D] = 0;
            }
            if (!obj[0x3C]) {
                Camera_TrackPlayerX(obj);
            }
            if (!obj[0x3D]) {
                Camera_TrackPlayerY(obj);
            }
            break;
        }
        Obj_CopyPlayerCoordHi(obj);
    }
    Player_MovementSetup(obj);
    Player_ApproachOffset20(obj);
#ifdef VERSION_JP
    if (!g_InputLocked && !player->contactState && (g_PadHeld[0] & 0xC)) {
#else
    if (!g_InputLocked && !player->contactState && (g_PadHeld[0] & 0xC00)) {
#endif
        Camera_UpdateVerticalLook(obj, 1);
    }
    Stage_DispatchCameraHook(obj);
    if (sp_CamPosY > *(s16 *)(obj + 0x32)) {
        sp_CamPosY32 = *(s16 *)(obj + 0x32) << 16;
    }
    Player_ClampToRefObj(obj);
}

extern u8 g_AreaTransitionState;
extern void (*x14_subtypeHandlers[])(Obj *);
extern s16 x14_areaBgmIds[];

/* Dispatch area updates, run the transition sequence and shake the camera in area seven. */
void x14_AreaUpdate(Obj *obj) {
    Obj *player = &g_Player;
    Obj *child;
    s32 ready;
    s32 step;
    u8 *flag;
    /* Keep the random offsets in v0, leaving a0 for the X pointer. */
    register s32 noise __asm__("v0");
    u16 base;
    s16 y;

    switch (obj->substate) {
    case 0:
        flag = &g_TransitionActive;
        if (*flag) {
            ready = Player_DecaySpeed24((u8 *)obj) & Player_DecayOffset20AndClear((u8 *)obj);
            if (ready) *flag = 0;
        } else {
            obj->subtype = 0;
            obj->substate++;
            if (g_Area == 7) {
                ((u8 *)obj)[0x6D] = 1;
                ((u8 *)obj)[0x6E] = 2;
                ((u8 *)obj)[0x6F] = 10;
            }
        }
        break;
    case 1:
        if (g_GameplayActive) obj->substate++;
        Camera_TrackPlayerX((u8 *)obj);
        Obj_CopyPlayerCoordHi((u8 *)obj);
        Player_ApproachOffset20((u8 *)obj);
        break;
    case 2:
        x14_subtypeHandlers[obj->subtype](obj);
        g_AreaEntry = 0;
        break;
    case 4:
        g_GameState.inputLocked = 1;
        Audio_InvalidateAndRestart(x14_areaBgmIds[g_Area], 0);
        *(s16 *)obj->pad48 = 340;
        obj->substate++;
        break;
    case 5:
        if (--*(s16 *)obj->pad48 == -1) {
            if (g_Area == 7) obj->substate = 12;
            else obj->substate++;
        }
        break;
    case 6:
        g_AreaTransitionState = 3;
        g_CameraTransitionFlag = 0;
        obj->substate++;
        /* Fall through. */
    case 7:
        if (g_AreaTransitionState == 1) {
            sp_FadeLevel = 2;
            Sound_StopAll();
            sp_MainState = 1;
            sp_MovieId = x14_areaMovieIds[g_Area];
            Thread_Open(1, Movie_Thread);
            obj->substate++;
        }
        break;
    case 8:
        if (!sp_MainState) obj->substate++;
        break;
    case 9:
        sp_FadeLevel = 0;
        if (g_Area == 7) {
#ifndef VERSION_JP
            sp_PlayerMenuLock = 1;
#endif
            obj->subtype = 1;
            obj->substate = 3;
            g_AreaEntry = 0;
        } else if (g_EvilPigsDefeated == 0x7F) {
            obj->substate++;
            g_AreaTransitionState = 4;
            g_CameraTransitionFlag = 0;
        } else {
            obj->subtype = 1;
            obj->substate = 3;
            g_AreaEntry = 1;
        }
        break;
    case 10:
        if (!g_AreaTransitionState) {
            *(s16 *)obj->pad48 = 60;
            obj->substate++;
        }
        goto update;
    case 11:
        if (--*(s16 *)obj->pad48 == -1) {
            g_NextStage = 2;
            g_NextArea = 5;
            g_NextEntry = 1;
            player->active = 4;
            player->state = 5;
            player->substate = 5;
            player->substate2 = 0;
#ifndef VERSION_JP
            player->substate3 = 1;
#endif
        }
        /* Fall through. */
    case 3:
update:
        x14_subtypeHandlers[obj->subtype](obj);
        break;
    case 12:
        /* Preserve the X save and the step and timer stores in that order. */
        ((volatile s16 *)obj->pad48)[5] = ((Fix32 *)obj->originY)->h.i;
        step = *(volatile u8 *)&obj->substate;
        y = ((Fix32 *)&sp_CamPosY32)->h.i;
        *(volatile u8 *)&obj->substate = step + 1;
        *(volatile s16 *)obj->pad48 = 120;
        ((s16 *)obj->pad48)[6] = y;
#ifndef VERSION_JP
        x14_SpawnBossPairedBurst();
#endif
        break;
    case 13:
        if (--*(s16 *)obj->pad48 == -1) {
            obj->substate++;
            g_ItemUseActive = 1;
            g_ActiveItemId = 14;
            player->active = 5;
            player->state = 1;
            player->substate = 48;
            player->substate2 = 0;
            child = Actor_AllocEnemy();
            if (child) {
                child->active = 2;
                child->type = OBJ_ENEMY_TRANSITION_ROUTER;
                child->subtype = 1;
            }
        }
        goto shake;
    case 14:
        if (g_AreaTransitionState == 1) obj->substate = 7;
shake:
        noise = Rand() & 7;
        base = ((s16 *)obj->pad48)[5] - 4;
        ((Fix32 *)obj->originY)->h.i = base + noise;
        noise = Rand() & 3;
        base = ((s16 *)obj->pad48)[6] - 2;
        sp_CamPosY = base + noise;
        break;
    }
}


/* Run the object update. */
void x14_RunObjUpdate(Obj *obj) {
    x14_AreaUpdate(obj);
}

extern s32 Camera_DecayPitchOffset(u8 *);
extern void Camera_ApproachX(u8 *);
extern void Camera_ApproachY(u8 *);

/* Run the four movement update routines for the object. */
void x14_RunFourMoveUpdateRoutines(u8 *obj) {
    Player_DecaySpeed24(obj);
    Camera_DecayPitchOffset(obj);
    Camera_ApproachX(obj);
    Camera_ApproachY(obj);
}

extern u16 x14_palTable0[][16];
extern u16 x14_palTable1[][16];
extern u16 x14_palTable2[][16];
extern u16 x14_palTable3[][16];

/* Upload one 16-color palette to the selected VRAM row. */
void x14_UploadPalette(s16 slot, s16 index) {
    TileRect rect;

    switch (slot) {
    case 0:
        rect.x = 304;
        rect.y = 480;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, x14_palTable0[index]);
        break;
    case 1:
        rect.x = 304;
        rect.y = 481;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, x14_palTable1[index]);
        break;
    case 2:
        rect.x = 304;
        rect.y = 482;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, x14_palTable2[index]);
        break;
    case 3:
        rect.x = 304;
        rect.y = 486;
        rect.w = 16;
        rect.h = 1;
        LoadImage(&rect, x14_palTable3[index]);
        break;
    }
}

extern u16 x14_palCycleA0[][16];
extern u16 x14_palCycleA1[][16];
extern s16 x14_phaseTimers[];
extern u16 x14_palCycleB0[][16];
extern u16 x14_palCycleB1[][16];
extern u16 x14_palCycleB2[][16];
extern s16 x14_timerPalIndex[];

typedef struct {
    u8 pad0[3];
    u8 count;        /* 0x03 */
#ifdef VERSION_JP
    u8 *parts[64];   /* 0x04 */
    u8 initialized;  /* 0x104 */
    u8 timer;        /* 0x105: palette index in area 3 */
    u8 phase;        /* 0x106 */
#else
    u8 *parts[88];   /* 0x04 */
    u8 initialized;  /* 0x164 */
    u8 timer;        /* 0x165: palette index in area 3 */
    u8 phase;        /* 0x166 */
#endif
} X14ModelList;

/* Cycle the area palettes and select the first model part. */
void x14_CycleAreaPalsSelectFirst(X14ModelList *out, u8 *file) {
    s32 *offsets = (s32 *)(file + 4);
    TileRect rect;
    s16 index;
    u8 phase;

    if (g_Area == 6) {
        if (!out->initialized) {
            x14_UploadPalette(0, 0);
            x14_UploadPalette(1, 0);
            x14_UploadPalette(2, 0);
            x14_UploadPalette(3, 0);
            out->initialized++;
            out->timer = 60;
        }
        if (out->timer-- == 0) {
            phase = out->phase;
            out->timer = x14_phaseTimers[phase];
            if (++out->phase >= 6) {
                out->phase = 0;
            }
            rect.x = 288;
            rect.y = 480;
            rect.w = 16;
            rect.h = 7;
            if (!(phase & 1)) {
                LoadImage(&rect, x14_palCycleA0);
            } else {
                LoadImage(&rect, x14_palCycleA1);
            }
        }
    } else if (g_Area == 3) {
        if (!(sp_FrameCount & 7)) {
            index = x14_timerPalIndex[out->timer];
            if (++out->timer >= 6) {
                out->timer = 0;
            }
            rect.x = 304;
            rect.y = 496;
            rect.w = 16;
            rect.h = 5;
            if (index == 0) {
                LoadImage(&rect, x14_palCycleB0);
            } else if (index == 1) {
                LoadImage(&rect, x14_palCycleB1);
            } else {
                LoadImage(&rect, x14_palCycleB2);
            }
        }
    }
    out->parts[0] = file + offsets[0];
    out->count = 1;
}

#ifndef VERSION_JP
/* Spawn a child carrying the parent state and position. */
void x14_SpawnBossFollowSprite(Obj *parent) {
    Obj *child = Actor_AllocEffect();

    if (child != 0) {
        s8 layer;

        child->active = 1;
        child->type = OBJ_EFFECT_BOSS_FOLLOW_SPRITE;
        child->variant = parent->substate;
        layer = parent->depth;
        child->parent = parent;
        child->depth = layer - 1;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
        *(u16 *)&child->actionId = *(u16 *)&parent->actionId;
    }
}

/* Spawn a child at the parent position with its substate and a lower draw priority. */
void x14_SpawnChildParentPosSubstate(Obj *parent) {
    Obj *child = Actor_AllocEffect();

    if (child != 0) {
        s8 layer;

        child->active = 1;
        child->type = OBJ_EFFECT_BOSS_PARENT_TBL;
        child->variant = parent->substate;
        layer = parent->depth;
        child->parent = parent;
        child->depth = layer - 2;
        child->x.h.i = parent->x.h.i;
        child->y.h.i = parent->y.h.i;
        child->z.h.i = parent->z.h.i;
    }
}

/* Follow the parent while its substate matches the sprite variant.
   Scalar stores keep the timer and event flag accesses in order. */
void x14_FollowParentSubstateMatchesSprite(Obj *obj) {
    u8 state = obj->state;
    Obj *parent;
    s32 dx;
    s32 dy;

    switch (state) {
    case 0:
        obj->tpage = 20;
        obj->renderFlags = 1;
        obj->clut = 0x7ED7;
        obj->dirFlags = 0;
        *(void **)((u8 *)obj + 0x24) = g_FollowDefaultAnim;
        obj->model = sp_CommonEffectModel;
        obj->state++;
        *(s16 *)((u8 *)obj + 0x20) = 120;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        parent = obj->parent;
        if (parent->state == 2 && obj->variant == parent->substate) {
            if (obj->variant == 2) {
                dy = -32;
                dx = parent->dirFlags & 1 ? -8 : 8;
            } else {
                dy = -16;
                dx = parent->dirFlags & 1 ? -12 : 12;
            }
            obj->x.h.i = parent->x.h.i + dx;
            obj->y.h.i = parent->y.h.i + dy;
            *(s16 *)((u8 *)obj + 0x1A) = parent->z.h.i;
            if (!g_EventLocked) {
                Anim_Tick(obj);
            }
            Obj_DispatchIfVisible(obj);
        } else {
            obj->state = 3;
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern u16 x14_areaSpriteClutY[];
extern s8 *x14_areaSpriteOffsets[];
extern u8 x14_areaSpriteAnim[];

/* Initialize the sprite, then animate it at its parent's table-selected offset. */
void x14_InitSpriteAnimParentsTbl(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        volatile u16 *area = &g_Area;
        u16 palette;
        u8 currentState;
        u32 model;

        *(volatile s16 *)&obj->tpage = 1;
        *(volatile u8 *)&obj->renderFlags = 0x81;
        palette = x14_areaSpriteClutY[*area];
        *(volatile u16 *)&obj->dirFlags = 0;
        obj->anim = x14_areaSpriteAnim;
        *(volatile s16 *)&obj->clut = (palette << 6) | 11;
        /* Keep the offset table lookup ahead of the state and model loads. */
        *(Obj *volatile *)&obj->child = (Obj *)x14_areaSpriteOffsets[*area];
        currentState = obj->state;
        model = *(u32 *)0x1F8002DC;
        obj->state = currentState + 1;
        obj->model = model;
        Anim_ReloadCountdown(obj);
        obj->timer = 9;
        break;
    }
    case 1:
        switch (obj->substate) {
        case 0:
            if (--obj->timer == -1) {
                obj->substate++;
            }
            break;
        case 1: {
            Obj *parent = obj->parent;
            s8 *offset = (s8 *)obj->child + (parent->workB & 0xE);

            obj->x.h.i = parent->x.h.i + offset[0];
            {
                s32 dy = *(volatile s8 *)(offset + 1);
                u16 parentY = parent->y.h.i;

                obj->y.h.i = dy + parentY;
            }
            if (Anim_Tick(obj)) {
                obj->state++;
            }
            Obj_DispatchIfVisible(obj);
            break;
        }
        }
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}
#endif

/* Spawn type 0x23 with the requested variant at the parent's position. */
s32 x14_SpawnBossVariantEffect(Obj *obj, s32 variant) {
    Obj *child = Actor_AllocEffect();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->active = 2;
        child->type = OBJ_EFFECT_BOSS_VARIANT_SPRITE;
        child->subtype = variant;
        child->x.w = obj->x.w;
        child->y.w = obj->y.w;
        z = obj->z.w;
        child->z.w = z;
    }
    return z;
}

extern void *x14_subtypeAnimsA[];
extern s16 x14_randTimerTable[];
extern s16 x14_subtypeVelY[];

/* Play the first animation once or move the other variants for a random duration. */
void x14_PlayFirstAnimMoveVariants(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->drawMode = 2;
        obj->tpage = 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->depth = 0;
        obj->renderFlags = 128;
        obj->model = sp_ExtraSpriteModels[0];
        *(s16 *)&obj->actionId = 0;
        obj->anim = x14_subtypeAnimsA[obj->subtype];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            if (Anim_Tick(obj)) {
                obj->state = 3;
            }
            break;
        case 1:
        case 2:
        case 3:
            switch (obj->substate) {
            case 0:
                obj->timer = x14_randTimerTable[Rand() & 3];
                obj->substate++;
                obj->velY = x14_subtypeVelY[obj->subtype];
                break;
            case 1:
                obj->y.w -= obj->velY << 8;
                if (--obj->timer == -1) {
                    obj->state = 3;
                }
                break;
            }
            Anim_Tick(obj);
            break;
        }
        break;
    case 2:
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x14_stageAnimB;

/* Move the sprite horizontally until the timer expires, pausing during events. */
void x14_MoveSpriteTimerExpiresPausing(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->tpage = 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->depth = 0;
        obj->drawMode = 0;
        obj->renderFlags = 128;
        obj->model = sp_TexSlots[5];
        obj->timer = 40;
#ifdef VERSION_JP
        if (obj->dirFlags) {
            obj->velX = -256;
        } else {
            obj->velX = 256;
        }
#else
        obj->velX = 256;
        if (obj->dirFlags) {
            obj->velX = -256;
        }
#endif
        {
            void *animation = x14_stageAnimB;

            *(s16 *)&obj->actionId = 0;
            obj->anim = animation;
        }
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        if (!g_EventLocked) {
            obj->x.w += obj->velX << 8;
            Anim_Tick(obj);
            if (--obj->timer == -1) {
                obj->state++;
            }
        }
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Spawn type 0x4F at the parent's integer coordinates. */
s32 x14_SpawnBossSparkEffect(Obj *obj) {
    Obj *child = Actor_AllocEffect();
    /* The caller ignores the result. Keep the null allocation in v0 across the test. */
    register s32 z asm("v0") = (s32)child;

    if (child) {
        child->active = 2;
        child->type = OBJ_EFFECT_BOSS_SPARK_120;
        child->x.h.i = obj->x.h.i;
        child->y.h.i = obj->y.h.i;
        z = (u16)obj->z.h.i;
        child->z.h.i = z;
    }
    return z;
}

extern void *x14_stageAnimC;

/* Animate the sprite for 120 updates before releasing it. */
void x14_AnimSprite120UpdatesRelease(Obj *obj) {
    void *animation;
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->depth = -12;
        obj->tpage = 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->drawMode = 0;
        obj->renderFlags = 128;
        obj->model = sp_ExtraSpriteModels[0];
        animation = x14_stageAnimC;
        *(s16 *)&obj->actionId = 0;
        obj->anim = animation;
        Anim_ReloadCountdown(obj);
        obj->timer = 120;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->state = 3;
        } else {
            Obj_DispatchIfVisible(obj);
            Anim_Tick(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x14_stageAnimA;
void Gfx_DrawScreenFade(s32);

/* Initialize the sprite and update its animation and triggered substate. */
void x14_InitSpriteUpdateAnimTrigger(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->state = state + 1;
        obj->tpage = 16;
        obj->renderFlags = 0;
        model = sp_StageSpriteModels[0];
        animation = x14_stageAnimA;
        obj->model = model;
        obj->anim = animation;
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        if (Obj_DispatchIfVisible(obj) != 0) {
            Anim_Tick(obj);
        }
        {
            s32 subtype = obj->subtype;
            s32 substate;

            if (subtype != state) {
                break;
            }
            substate = obj->substate;
            if (substate == subtype) {
                goto active;
            }
            if (substate >= 2 || substate != 0) {
                break;
            }
            if (g_AreaTransitionState == 0) {
#ifdef VERSION_JP
                g_CameraTransitionFlag = 2;
#else
                g_GameState.cameraTransitionFlag = 2;
#endif
                obj->dirFlags = 0x60;
                Gfx_DrawScreenFade(0x60);
                obj->substate++;
            }
            break;
        active:
            Gfx_DrawScreenFade((s16)obj->dirFlags);
            if (g_AreaTransitionState == 3) {
#ifdef VERSION_JP
                obj->substate++;
#else
                obj->substate--;
#endif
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

extern void *x14_fixedAnim;

/* Set up the scaled sprite, activate it, or release it. */
void x14_SetUpScaleSpriteActivate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        obj->state = state + 1;
        obj->scale = 0x6000;
        obj->tpage = 13;
        obj->renderFlags = 0x80;
        model = sp_StageSpriteModels[0];
        animation = x14_fixedAnim;
        obj->model = model;
        obj->anim = animation;
        break;
    }
    case 1:
        obj->inView = 1;
        ObjList3_Push(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x14_anims[];

/* Set up the subtype animation, update it, or release the sprite. */
void x14_SetUpSubtypeAnimUpdate(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        s32 subtype = obj->subtype;

        obj->state = state + 1;
        obj->tpage = 12;
        obj->velX2 = 0x80;
        if (subtype == 0) {
            obj->actionFlag = 0;
            obj->ceilingHitSide = 0x40;
        } else {
            *(s8 *)&obj->actionFlag = -80;
            obj->ceilingHitSide = 0;
        }
        subtype = ((volatile Obj *)obj)->subtype;
        obj->rot = 0;
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x14_anims[subtype];
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        Anim_Tick(obj);
        obj->inView = 1;
        ObjList3_Push(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

#ifndef VERSION_JP
typedef struct {
    s16 height[6];
} X14EffectHeights;

extern X14EffectHeights x14_burstEffectHeights;

/* Spawn twelve triangles at an offset from the parent. */
void x14_SpawnTwelveTrisOffsetParent(Obj *parent, s16 x, s16 y, s16 z) {
    X14EffectHeights heights = x14_burstEffectHeights;
    s32 i;
    Obj *child;
    GteSVec *vertices;

    for (i = 0; i < 12; i++) {
        child = Actor_AllocEffect();
        if (child) {
            child->active = 1;
            child->type = OBJ_EFFECT_BOSS_PAIRED_BURST;
            child->subtype = 0;
            child->variant = i >> 1;
            child->drawMode = 20;
            child->xRef->h.i = parent->xRef->h.i + x;
            child->y.h.i = parent->y.h.i + y;
            child->xRef2->h.i = parent->xRef2->h.i + z;
            child->dirFlags = i * 21;
            child->rotX = (Rand() & 3) << 8;
            child->rotY = 0x100;
            child->rot = 0;
            child->animStartFrame = heights.height[child->variant];
            child->originX = 240;
            child->timer = (Rand() & 15) + 1;
            child->parent = parent;
            ((GteMatrix *)child->pad48)->t[0] = x;
            ((GteMatrix *)child->pad48)->t[1] = y;
            ((GteMatrix *)child->pad48)->t[2] = z;
            child->fixedDepth = 1;
            child->depth = 0;
            vertices = (GteSVec *)&child->animSelect;
            vertices[0].x = -8;
            vertices[0].y = 0;
            vertices[0].z = 0;
            vertices[1].x = 8;
            vertices[1].y = 0;
            vertices[1].z = 0;
            vertices[2].x = 0;
            vertices[2].y = 0;
            vertices[2].z = 0;
        }
    }
}
#endif
