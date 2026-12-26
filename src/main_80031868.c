#include "common.h"
#include "gte_macros.h"

extern s16 g_HudFlashTimer;
extern u8 sp_DialogSkipLocked;
void Task_SaveSubstatesAndTransition(s32);
extern s32 g_FollowEffectAnims[];
extern u8 g_EffectAltAnim[], g_EffectDefaultAnim[];
/* Per-type sprite setup table (12-byte entries). */
typedef struct {
    u16 unk0;   /* -> obj +0x1E */
    u8 pad2[2];
    s16 unk4;   /* index into scratchpad sp_TexSlots[] (texture/model data) */
    u8 pad6[2];
    s32 *tbl;   /* per-variant anim data */
} AnimSetA;
extern AnimSetA g_EffectAnimSets[];
typedef struct { s32 x, y, z; } Vec3A;
extern u8 *g_CurrentEffect;
extern s32 sp_EffectTexSlot;
extern void info_SetModeDirAnim(Obj *, s32, s32);
extern void info2_SetModeDirAnim(Obj *, s32, s32);
extern void info3_SetModeDirAnim(Obj *, s32, s32);
void Text_AppendGlyphCommand(u8 *, s16);
extern s32 g_BurstEmitterAnim[];

extern void (*g_EffectStateHandlers[])(u8 *);

/* Follow the parent at an eight-pixel offset selected by its direction. */

void info2_CharTaskB(Obj *);
void info2_CharTaskC(Obj *);
void info2_CharTaskDraw(Obj *);
void info2_CharTaskD(Obj *);

/* Dispatch the current stage to its info2 object handler. */
void Info2_DispatchStageObj(Obj *obj) {
    switch (g_Stage) {
    case 5:
        info2_CharTaskSelectA(obj);
        break;
    case 11:
        info2_CharTaskSelectB(obj);
        break;
    case 16:
        info2_CharTaskB(obj);
        break;
    case 17:
        info2_CharTaskC(obj);
        break;
    case 8:
        info2_CharTaskDraw(obj);
        break;
    case 19:
        info2_CharTaskD(obj);
        break;
    }
}

extern u8 g_EffectSparkAnim[];
s32 GetGraphType(void);

/* Initialize, animate, or release the rising sprite. */
void Effect_UpdateRisingSprite(Obj *obj) {
#ifdef VERSION_EU
    switch (obj->state) {
    case 0: {
        Fix32 *z;

        obj->state++;
        obj->tpage = 0x35;
        obj->depth = -9;
        obj->drawMode = 0xE;
        obj->renderFlags = 0x81;
        /* Preserve the original store order across the texture and position setup. */
        *(volatile s16 *)&obj->clut = GetClut(0x160, obj->variant + 0x1F1);
        *(volatile u16 *)&obj->dirFlags = 0;
        *(void **)((u8 *)obj + 0x24) = g_EffectSparkAnim;
        *(u32 *)((u8 *)obj + 0x3C) = sp_CommonEffectModel;
        *(s32 *)((u8 *)obj + 0x30) = sp_CameraX * 0x10000;
        z = obj->xRef2;
        *(s16 *)((u8 *)obj + 0x16) = sp_CameraY;
        z->h.i = sp_CameraZ;
        obj->velY = -0xC00;
        obj->timer = 1;
        obj->animSelect = 0x80;
        obj->workA = 0;
        obj->workB = 0x64;
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1: {
        s16 offset;

        obj->inView = 1;
        ObjList3_Push(obj);
        if (--obj->timer == 0) {
            obj->timer = 1;
            if (--obj->animSelect == 0) {
                obj->state++;
            }
        }
        obj->workA = (obj->workA + 8) & 0xFF;
        obj->workB += 2;
        offset = Math_SinTableScale(obj->workA, 0x10);
        obj->xRef->w = obj->originX + offset * 0x10000;
        obj->y.w += obj->velY * 0x10;
        break;
    }
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
#else
    u8 state = obj->state;

    switch (state) {
    case 0: {
        s16 depth;
        u8 palette;
        Fix32 *z;

        obj->state = state + 1;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            depth = 0xA5;
        } else {
            depth = 0x35;
        }
        palette = obj->variant;
        obj->tpage = depth;
        obj->depth = -9;
        obj->drawMode = 0xE;
        obj->renderFlags = 0x81;
        /* Preserve the original store order across the texture and position setup. */
        *(volatile s16 *)&obj->clut = GetClut(0x160, palette + 0x1F1);
        *(volatile u16 *)&obj->dirFlags = 0;
        *(void **)((u8 *)obj + 0x24) = g_EffectSparkAnim;
        *(u32 *)((u8 *)obj + 0x3C) = sp_CommonEffectModel;
#ifdef VERSION_JP
        *(s32 *)((u8 *)obj + 0x30) = sp_CameraX * 0x10000;
        {
            s16 y = sp_CameraY;
            s16 zval;
            register Obj *a0_obj asm("a0") = obj;
            *(s16 *)((u8 *)a0_obj + 0x16) = y;
            zval = sp_CameraZ;
            *(s16 *)((u8 *)a0_obj + 0x82) = -0xC00;
            *(s16 *)((u8 *)a0_obj + 0x20) = 1;
            *(s16 *)((u8 *)a0_obj + 0xB4) = 0x80;
            *(s16 *)((u8 *)a0_obj + 0xB6) = 0;
            *(s16 *)((u8 *)a0_obj + 0xB8) = 0x64;
            *(s16 *)((u8 *)a0_obj + 0x1A) = zval;
            Anim_ReloadCountdown(a0_obj);
        }
        break;
#else
        *(s32 *)((u8 *)obj + 0x30) = sp_CameraX * 0x10000;
        z = obj->xRef2;
        *(s16 *)((u8 *)obj + 0x16) = sp_CameraY;
        z->h.i = sp_CameraZ;
        obj->velY = -0xC00;
        obj->timer = 1;
        obj->animSelect = 0x80;
        obj->workA = 0;
        obj->workB = 0x64;
        Anim_ReloadCountdown(obj);
        break;
#endif
    }
    case 1: {
        s16 offset;

        obj->inView = 1;
        ObjList3_Push(obj);
        if (--obj->timer == 0) {
            obj->timer = 1;
            if (--obj->animSelect == 0) {
                obj->state++;
            }
        }
        obj->workA = (obj->workA + 8) & 0xFF;
        obj->workB += 2;
        offset = Math_SinTableScale(obj->workA, 0x10);
        obj->xRef->w = obj->originX + offset * 0x10000;
        obj->y.w += obj->velY * 0x10;
        break;
    }
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
#endif
}

/* Timed object: 0 init (anim g_TimedEffectAnims[variant], timer = +0xB4), 1 wait the timer, then reload it from +0xB6 and run ObjList3_Push each frame until it expires again; 2 advance, 3 free. */
void Effect_UpdateTimedSprite(Obj *o) {
    switch (o->state) {
    case 0:
        o->drawMode = 7;
        o->depth = -0x14;
        *(s16 *)((u8 *)o + 0x1E) = 0x14;
        o->renderFlags = 0;
        o->model = sp_CommonEffectModel;
        o->anim = (void *)g_TimedEffectAnims[o->variant];
        Anim_ReloadCountdown(o);
        o->substate = 0;
        o->timer = *(s16 *)((u8 *)o + 0xB4);
        o->state++;
        break;
    case 1:
        switch (o->substate) {
        case 0:
            if (--o->timer == 0) {
                o->timer = *(s16 *)((u8 *)o + 0xB6);
                o->substate++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->state++;
            }
            o->inView = 1;
            ObjList3_Push((u8 *)o);
            break;
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect((u8 *)o);
        break;
    }
}

extern void *g_BurstEffectAnim;

#ifdef VERSION_JP
void Effect_InitBurstSpriteJp(Obj *);
extern u16 g_JpPad2Pressed;
extern char g_DebugTextBuf[];
extern s32 sprintf(char *, const char *, ...);
extern s16 Coll_ProbeFloor(Obj *, s32, s32);

/* Spawn sprites at random offsets on alternating frames, then animate or release them. */
void Effect_UpdateRandomBurst(Obj *obj) {
    Obj *child;
    u16 seed;
    s32 radius, angle;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            if ((sp_FrameCount + sp_LoopIdx) & 1) {
                if (--obj->timer == -1) {
                    obj->state = 3;
                } else {
                    child = Actor_AllocEffect();
                    if (child) {
                        seed = Rand();
                        radius = ((seed & 1) << 11) + 0x800;
                        angle = seed & 0xF0;
                        child->xRef->w = obj->xRef->w;
                        child->y.w = obj->y.w;
                        child->xRef2->w = obj->xRef2->w;
                        child->xRef->w += (g_CosTable256[angle] * radius) >> 4;
                        child->y.w += (g_SinTable[angle] * radius) >> 4;
                        child->state = 1;
                        Effect_InitBurstSpriteJp(child);
                    }
                }
            }
            break;
        case 1:
            obj->state = 1;
            Effect_InitBurstSpriteJp(obj);
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (Anim_Tick(obj)) {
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

/* JP-only debug object: move sprite with D-pad, test collision via Coll_ProbeFloor, and print coordinates. */
void Debug_MoveSpriteJp(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0: {
        u8 *o = (u8 *)obj;
        o[4] = state + 1;
        o[0] = 2;
        o[2] = 0x15;
        *(s8 *)(o + 0xF) = -0x12;
        *(s16 *)(o + 0x1E) = 0x14;
        *(s16 *)(o + 0x2E) = 0;
        o[0xA] = 0;
        o[0xB] = 0;
        o[0xD] = 1;
        *(s16 *)(o + 8) = ((o[0xC] + 0x1FC) << 6) | 0x17;
        {
            s32 m = sp_CommonEffectModel;
            void *a = g_BurstEffectAnim;
            obj->anim = a;
            obj->model = m;
        }
        Anim_ReloadCountdown(obj);
        break;
    }
    case 1:
        Obj_DispatchIfVisible(obj);
        if (g_JpPad2Pressed & 0x80) {
            obj->substate = 1 - obj->substate;
        }
        switch (obj->substate) {
        case 0:
            break;
        case 1:
            if (sp_PadPressed & 0x80) {
                obj->dirFlags = 1 - obj->dirFlags;
            }
            if (g_PadHeld[0] & 0x2000) {
                obj->xRef->h.i++;
            } else if (g_PadHeld[0] & 0x8000) {
                obj->xRef->h.i--;
            }
            if (g_PadHeld[0] & 0x1000) {
                obj->y.h.i--;
            } else if (g_PadHeld[0] & 0x4000) {
                obj->y.h.i++;
            }
            if (g_PadHeld[0] & 0x20) {
                s16 hit = Coll_ProbeFloor(obj, obj->xRef->h.i, obj->y.h.i);
                if (hit != 0) {
                    sprintf(g_DebugTextBuf, "flag= %01d", hit);
                    Text_DrawGlyphs8(8, 0x80, 0, g_DebugTextBuf);
                    sprintf(g_DebugTextBuf, "hit pos x= %04d", obj->xRef->h.i);
                    Text_DrawGlyphs8(8, 0x88, 0, g_DebugTextBuf);
                    sprintf(g_DebugTextBuf, "hit pos y= %04d", obj->y.h.i);
                    Text_DrawGlyphs8(8, 0x90, 0, g_DebugTextBuf);
                } else {
                    Text_DrawGlyphs8(8, 0x88, 0, "no hit          ");
                }
            }
            if (g_PadHeld[0] & 0x40) {
                sprintf(g_DebugTextBuf, "pos x= %04d", obj->xRef->h.i);
                Text_DrawGlyphs8(8, 0xA0, 0, g_DebugTextBuf);
                sprintf(g_DebugTextBuf, "pos y= %04d", obj->y.h.i);
                Text_DrawGlyphs8(8, 0xA8, 0, g_DebugTextBuf);
                sprintf(g_DebugTextBuf, "dir = %01d", obj->dirFlags);
                Text_DrawGlyphs8(8, 0xB0, 0, g_DebugTextBuf);
            }
            g_InputLocked = 1;
            g_HudHidden = 1;
            g_FadeMode = 3;
            {
                s32 x = (*(Fix32 *volatile *)&obj->xRef)->w;
                s32 y = *(volatile s32 *)&obj->y.w;
                sp_CamTargetY = y;
                sp_CamTargetX = x;
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* JP-only sprite initializer shared by both branches of Effect_UpdateRandomBurst. */
void Effect_InitBurstSpriteJp(Obj *obj) {
    u8 *o = (u8 *)obj;
    void *anim;
    s32 model;
    o[0] = 1;
    o[2] = 0x31;
    *(s16 *)(o + 0x2E) = 1;
    o[0xA] = 0;
    o[0xB] = 0;
    o[0xF] = 0;
    *(s16 *)(o + 0x1E) = 0x14;
    o[0xD] = 1;
    *(s16 *)(o + 8) = ((o[0xC] + 0x1FC) << 6) | 0x17;
    anim = g_BurstEffectAnim;
    model = sp_CommonEffectModel;
    obj->anim = anim;
    obj->model = model;
    Anim_ReloadCountdown(obj);
}
#else
/* Spawn sprites at random offsets on alternating frames, then animate or release them. */
void Effect_UpdateRandomBurst(Obj *obj) {
    Obj *child;
    /* Both paths pass the selected sprite directly to the shared animation call. */
    register Obj *sprite __asm__("$4");
    u32 model;
    void *anim;
    u16 seed;
    s32 radius, angle;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            if ((sp_FrameCount + sp_LoopIdx) & 1) {
                if (--obj->timer == -1) {
                    obj->state = 3;
                } else {
                    child = Actor_AllocEffect();
                    if (child) {
                        seed = Rand();
                        radius = ((seed & 1) << 11) + 0x800;
                        angle = seed & 0xF0;
                        child->xRef->w = obj->xRef->w;
                        child->y.w = obj->y.w;
                        child->xRef2->w = obj->xRef2->w;
                        child->xRef->w += (g_CosTable256[angle] * radius) >> 4;
                        child->y.w += (g_SinTable[angle] * radius) >> 4;
                        child->state = 1;
                        child->active = 1;
                        child->type = OBJ_EFFECT_RANDOM_BURST;
                        child->dirFlags = 1;
                        child->drawMode = 0;
                        child->fixedDepth = 0;
                        child->depth = 0;
                        child->tpage = 0x14;
                        child->renderFlags = 1;
                        child->clut = ((child->variant + 0x1FC) << 6) | 0x17;
                        /* Group the model and animation loads after the position writes. */
                        do {
                            model = sp_CommonEffectModel;
                            anim = g_BurstEffectAnim;
                            sprite = child;
                        } while (0);
                        goto init;
                    }
                }
            }
            break;
        case 1:
            obj->state = 1;
            obj->active = 1;
            obj->type = 0x31;
            obj->dirFlags = 1;
            obj->drawMode = 0;
            obj->fixedDepth = 0;
            obj->depth = 0;
            obj->tpage = 0x14;
            obj->renderFlags = 1;
            obj->clut = ((obj->variant + 0x1FC) << 6) | 0x17;
            do {
                model = sp_CommonEffectModel;
                anim = g_BurstEffectAnim;
                sprite = obj;
            } while (0);
init:
            sprite->anim = anim;
            sprite->model = model;
            Anim_ReloadCountdown(sprite);
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (Anim_Tick(obj)) {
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
#endif

/* Spawns an object of type 0x31 at (a0, a1, a2) (integer coords, stored as 16.16). */
void Effect_SpawnRandomBurst(s32 x, s32 y, s32 z) {
    u8 *o = Actor_AllocEffect();
    if (o != NULL) {
        o[0] = 1;
        o[2] = OBJ_EFFECT_RANDOM_BURST;
        o[3] = 0;
        o[0xC] = 0;
        **(s32 **)(o + 0x40) = x << 16;
        *(s32 *)(o + 0x14) = y << 16;
        **(s32 **)(o + 0x44) = z << 16;
        *(s16 *)(o + 0x20) = 0x20;
    }
}

void Effect_InitBurstEmitter(u8 *o);

/* Emit type-0x32 sprites on alternate updates or animate a single sprite. */
void Effect_UpdateBurstEmitter(Obj *obj) {
    Obj *child;
    u16 random, seed;
    s16 radius;
    s32 bit;
    s32 angle;

    switch (obj->state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            if ((sp_FrameCount + sp_LoopIdx) & 1) {
                if (--obj->timer == -1) {
                    obj->state = 3;
                } else {
                    child = Actor_AllocEffect();
                    if (child) {
                        seed = Rand();
                        bit = seed & 1;
                        radius = bit;
                        random = seed;
                        switch (obj->variant) {
                        case 0:
                            radius = (radius << 11) + 0x800;
                            *(s16 *)&child->actionId = 0;
                            child->drawMode = 0;
                            break;
                        case 1:
                            radius = radius * 0xC00 + 0xC00;
                            *(s16 *)&child->actionId = Rand() & 1;
                            if (*(s16 *)&child->actionId) {
                                child->drawMode = 1;
                                child->scale = 0x1800;
                            } else {
                                child->drawMode = 0;
                            }
                            break;
                        case 2:
                            radius = (radius << 12) + 0x1000;
                            *(s16 *)&child->actionId = 1;
                            child->drawMode = 1;
                            child->scale = 0x1800;
                            break;
                        }
                        angle = random & 0xF0;
                        child->xRef->w = obj->xRef->w;
                        child->y.w = obj->y.w;
                        child->xRef2->w = obj->xRef2->w;
                        child->xRef->w += (g_CosTable256[angle] * (s32)radius) >> 4;
                        child->y.w += (g_SinTable[angle] * (s32)radius) >> 4;
                        child->state = 1;
                        Effect_InitBurstEmitter((u8 *)child);
                    }
                }
            }
            break;
        case 1:
            obj->state = 1;
            Effect_InitBurstEmitter((u8 *)obj);
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (*(s16 *)&obj->actionId == 1) {
            obj->scale += 0x200;
        }
        if (Anim_Tick(obj)) {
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

/* Probably an object init: sets class/type 0x32, timers and flags, takes the model pointer from sp_CommonEffectModel and the per-variant data from g_BurstEmitterAnim[+0xAC], then calls Anim_ReloadCountdown. */
void Effect_InitBurstEmitter(u8 *o) {
    o[0] = 1;
    o[2] = 0x32;
    *(s16 *)(o + 0x2E) = 1;
    *(s8 *)(o + 0xF) = -0x1E;
    *(s16 *)(o + 0x1E) = 0x14;
    o[0xD] = 0x80;
    o[0xB] = 0;
    *(s32 *)(o + 0x3C) = sp_CommonEffectModel;
    *(s32 *)(o + 0x24) = g_BurstEmitterAnim[*(s16 *)(o + 0xAC)];
    Anim_ReloadCountdown((Obj *)o);
}

/* Spawns a type-0x32 object with variant a0 at (a1, a2, a3); +0x20 is set per variant (0x10/0x18/0x20). */
void Effect_SpawnBurstEmitter(u8 var, s32 x, s32 y, s32 z) {
    u8 *o = Actor_AllocEffect();
    if (o != NULL) {
        o[0] = 1;
        o[2] = OBJ_EFFECT_BURST_EMITTER;
        o[3] = 0;
        o[0xC] = var;
        **(s32 **)(o + 0x40) = x << 16;
        *(s32 *)(o + 0x14) = y << 16;
        **(s32 **)(o + 0x44) = z << 16;
        switch (o[0xC]) {
        case 0:
            *(s16 *)(o + 0x20) = 0x10;
            break;
        case 1:
            *(s16 *)(o + 0x20) = 0x18;
            break;
        case 2:
            *(s16 *)(o + 0x20) = 0x20;
            break;
        }
    }
}

/* Object init from g_EffectAnimSets[type] (type 9 uses entry 0): sets +0x1E, the texture data and anim pointer, then common sprite flags; advances state +4. */
void Effect_InitFromTable7D2E8(Obj *o) {
#ifdef VERSION_JP
    o->tpage = g_EffectAnimSets[o->subtype].unk0;
    o->model = sp_TexSlots[g_EffectAnimSets[o->subtype].unk4];
    o->anim = (void *)g_EffectAnimSets[o->subtype].tbl[o->variant];
#else
    if (o->subtype != 9) {
        o->tpage = g_EffectAnimSets[o->subtype].unk0;
        o->model = sp_TexSlots[g_EffectAnimSets[o->subtype].unk4];
        o->anim = (void *)g_EffectAnimSets[o->subtype].tbl[o->variant];
    } else {
        o->tpage = g_EffectAnimSets[0].unk0;
        o->model = sp_TexSlots[g_EffectAnimSets[0].unk4];
        o->anim = (void *)g_EffectAnimSets[0].tbl[0];
    }
#endif
    Anim_ReloadCountdown(o);
    o->drawMode = 0xD;
    o->renderFlags = 0x80;
    o->depth = -7;
    o->rot = 0;
    o->brightness = 0;
    o->dispatchList |= 0x80;
    o->state++;
}

/* Object step on sub-state +6: 0 = init (anim data from g_EffectAnimTable[type][variant], copy player layer, priority 0x7F or 0x40 when g_PlayerOutfit == 3), 1 = run Anim_Tick and switch to state 2 when it finishes or +1 clears. */
void Effect_StepFromTable7D2F0(Obj *o) {
    switch (o->substate2) {
    case 0:
        o->anim = (void *)g_EffectAnimSets[o->subtype].tbl[o->variant];
        Anim_ReloadCountdown(o);
        o->inView = g_Player.inView;
        o->depth = g_Player.depth - 1;
        o->brightness = 0x7F;
        if (g_PlayerOutfit == 3) {
            o->brightness = 0x40;
        }
        o->substate2++;
        break;
    case 1:
        if (Anim_Tick((u8 *)o)) {
            o->state = 2;
            o->substate = 0;
            o->substate2 = 0;
        }
        if (o->inView == 0) {
            o->state = 2;
            o->substate = 0;
            o->substate2 = 0;
        }
        break;
    }
}

extern s16 g_PlayerInvincTimer;

/* Follow the player and fade until the object timer expires. */
void Effect_FollowPlayerFade(Obj *obj) {
    s16 timer;
    u8 brightness;
    u8 next_brightness;
    s16 x;

    switch (obj->substate2) {
    case 0:
        obj->anim = (void *)g_EffectAnimSets[obj->subtype].tbl[obj->variant];
        Anim_ReloadCountdown(obj);
        obj->timer = 180;
        obj->substate2++;
        /* Fall through to the first update. */
    case 1:
#ifndef VERSION_JP
        if (obj->variant == 0 && (sp_FrameCount & 3) == 0) {
            Pad_StartVibration(0, 0, 0xFF, 2);
        }
#endif
        Anim_Tick((u8 *)obj);
        obj->timer--;
        obj->inView = g_Player.inView;
        timer = obj->timer;
        if (timer > 60) {
            brightness = obj->brightness;
            if (brightness < 0x7F) {
                next_brightness = brightness + 8;
            } else {
                next_brightness = brightness;
            }
        } else if (timer < 0) {
            if (g_PlayerInvincTimer > 0) {
                g_Player.active = 3;
            } else {
                g_Player.active = 1;
            }
            g_PlayerJewelAura = 3;
            obj->brightness = 0;
            obj->state = 2;
            goto position;
        } else if (obj->brightness != 0) {
            next_brightness = obj->brightness - 2;
        } else {
            next_brightness = 0;
        }
        obj->brightness = next_brightness;
    position:
        {
            s32 player_x = ((s16 *)g_Player.xRef)[1];
            s16 *out = (s16 *)obj->xRef;
            if (g_Player.dirFlags & 1) {
                x = player_x + 4;
            } else {
                x = player_x - 4;
            }
            out[1] = x;
        }
        ((s16 *)&obj->y)[1] = ((s16 *)&g_Player.y)[1] - 8;
        ((s16 *)obj->xRef2)[1] = ((s16 *)g_Player.xRef2)[1];
        switch (obj->variant) {
        case 0:
            obj->depth = g_Player.depth + 1;
            break;
        case 1:
            obj->depth = g_Player.depth - 1;
            break;
        }
        break;
    }
}

#ifndef VERSION_JP
/* Object that follows the player (state +6: 0 init with a 60-frame timer, 1 run): fades priority +0x6B in/out with the timer, then sticks to the player's position offset by facing. */
void Effect_FollowPlayerFade60(Obj *o) {
    s16 t;
    u8 u;
    u8 v;
    s16 v2;
    switch (o->substate2) {
    case 0:
        o->anim = (void *)g_EffectAnimSets[0].tbl[0];
        Anim_ReloadCountdown(o);
        o->timer = 0x3C;
        o->substate2++;
    case 1:
        Anim_Tick((u8 *)o);
        o->timer--;
        o->inView = g_Player.inView;
        t = o->timer;
        if (t > 0x20) {
            u = o->brightness;
            if (u < 0x7F) {
                v = u + 8;
            } else {
                v = u;
            }
        } else if (t < 0) {
            o->brightness = 0;
            o->state = 2;
            goto pos;
        } else {
            v = o->brightness;
            if (v != 0) {
                v -= 8;
            } else {
                v = 0;
            }
        }
        o->brightness = v;
    pos:
        {
            s32 b = ((s16 *)g_Player.xRef)[1];
            s16 *q = (s16 *)o->xRef;
            if (g_Player.dirFlags & 1) {
                v2 = b + 4;
            } else {
                v2 = b - 4;
            }
            q[1] = v2;
        }
        ((s16 *)&o->y)[1] = ((s16 *)&g_Player.y)[1] - 8;
        ((s16 *)o->xRef2)[1] = ((s16 *)g_Player.xRef2)[1];
        o->depth = g_Player.depth - 1;
        break;
    }
}
#endif
