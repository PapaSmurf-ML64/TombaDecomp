#include "common.h"
#include "gte_macros.h"

#ifndef X00_EFFECTS_PART2
extern s16 common_effectBoxHalfW[];

/* Select the variant's animation index and run its update until released. */
void common_VariantAnimLifecycle(Obj *o) {
    switch (o->state) {
    case 0:
        o->state++;
        o->boxHalfW = common_effectBoxHalfW[o->variant];
        if (o->dirFlags) {
            o->rotY = -0x400;
            o->drawMode = 0x11;
        }
        break;
    case 1:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleMargin(o, o->boxHalfW);
#else
        if (!o->variant)
            Obj_DispatchIfVisibleX(o, o->boxHalfW);
        else
            Obj_DispatchIfVisibleMargin(o, o->boxHalfW);
#endif
        break;
    case 2:
        break;
    case 3:
        PoolD4b_Free((PoolObj *)o);
        break;
    }
}


void x00_ScorePopupUpdate(ScoreDisplay *);
void x01_ScorePopupUpdate(ScoreDisplay *);
void x03_ScorePopupUpdate(ScoreDisplay *);
void x04_ScorePopupUpdate(ScoreDisplay *);
void x06_ScorePopupUpdate(ScoreDisplay *);
void x07_ScorePopupUpdate(ScoreDisplay *);
void x09_WaitAnimSixTracksRun(Obj *);
void x10_ScorePopupUpdate(ScoreDisplay *);
void x12_ScorePopupUpdate(ScoreDisplay *);
void x17_ScorePopupUpdate(ScoreDisplay *);

/* Dispatch the display update to the current stage. */
void common_ScorePopupDispatch(ScoreDisplay *o) {
    switch (g_Stage) {
    case 0:
        x00_ScorePopupUpdate(o);
        break;
    case 1:
        x01_ScorePopupUpdate(o);
        break;
    case 3:
        x03_ScorePopupUpdate(o);
        break;
    case 4:
        x04_ScorePopupUpdate(o);
        break;
    case 6:
        x06_ScorePopupUpdate(o);
        break;
    case 7:
        x07_ScorePopupUpdate(o);
        break;
    case 9:
        x09_WaitAnimSixTracksRun(&o->obj);
        break;
    case 10:
        x10_ScorePopupUpdate(o);
        break;
    case 12:
        x12_ScorePopupUpdate(o);
        break;
#ifndef VERSION_JP
    case 17:
        x17_ScorePopupUpdate(o);
        break;
#endif
    }
}

void x00_ScorePopupInit(s32, s16, s16, s16, s16);
void x01_ScorePopupInit(s32, s16, s16, s16, s16);
void x03_ScorePopupInit(s32, s16, s16, s16, s16);
void x04_ScorePopupInit(s32, s16, s16, s16, s16);
void x06_ScorePopupInit(s32, s16, s16, s16, s16);
void x07_ScorePopupInit(s32, s16, s16, s16, s16);
void x09_ScorePopupInit(s32, s16, s16, s16, s16);
void x10_ScorePopupInit(s32, s16, s16, s16, s16);
void x12_ScorePopupInit(s32, s16, s16, s16, s16);
void x17_ScorePopupInit(s32, s16, s16, s16, s16);

/* Spawn the current stage's score display at the given position. */
void common_SpawnStageScoreDisplay(s32 value, s32 x, s32 y, s32 z) {
    switch (g_Stage) {
    case 0:
        x00_ScorePopupInit(value, x, y, z, 1);
        break;
    case 1:
        x01_ScorePopupInit(value, x, y, z, 1);
        break;
    case 3:
        x03_ScorePopupInit(value, x, y, z, 1);
        break;
    case 4:
        x04_ScorePopupInit(value, x, y, z, 1);
        break;
    case 6:
        x06_ScorePopupInit(value, x, y, z, 1);
        break;
    case 7:
        x07_ScorePopupInit(value, x, y, z, 1);
        break;
    case 9:
        x09_ScorePopupInit(value, x, y, z, 1);
        break;
    case 10:
        x10_ScorePopupInit(value, x, y, z, 1);
        break;
    case 12:
        x12_ScorePopupInit(value, x, y, z, 1);
        break;
#ifndef VERSION_JP
    case 17:
        x17_ScorePopupInit(value, x, y, z, 1);
        break;
#endif
    }
}
#endif

#ifndef X00_EFFECTS_PART1
void common_InitEffectSubtype(Obj *);

/* Initialize the actor, advance its animation and release it at state three. */
void common_ActorAnimLifecycle(Obj *o) {
    switch (o->state) {
    case 0:
        common_InitEffectSubtype(o);
        o->state++;
        o->dirFlags = 0;
        /* fall through */
    case 1:
        Obj_DispatchIfVisible(o);
        if (o->substate == 0)
            o->substate++;
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

extern void *common_x00EffectAnimsB[];

/* Reset the actor and select its draw priority and animation by subtype. */
void common_InitEffectSubtype(Obj *o) {
    s32 priority = -10;

    o->tpage = 10;
    o->renderFlags = 0;
    o->drawMode = 0;
    if (o->subtype == 0)
        priority = 1;
    o->depth = priority;
    o->model = sp_StageSpriteModels[0];
    o->anim = common_x00EffectAnimsB[o->subtype];
    Anim_ReloadCountdown(o);
}

extern void *common_x00EffectAnimsA[], *common_spinFallEffectAnims[];
extern s16 common_effectAnimSelect[][2], common_effectAnimParam[][2];

/* Spin a falling object and retire it on contact. */
void common_SpinFallingEffect(Obj *o) {
    s32 unused[2]; /* Keep the eight unused bytes in the original frame. */
    s16 *velocity = (s16 *)&o->animSelect;

    switch (o->state) {
    case 0:
        if (!g_Stage)
            o->anim = common_x00EffectAnimsA[o->subtype];
        else
            o->anim = common_spinFallEffectAnims[o->subtype];
        velocity[1] = -1024;
        Anim_ReloadCountdown(o);
        o->state++;
        break;
    case 1:
        if (!Obj_DispatchIfVisible(o))
            Obj_CullOffscreen(o);
        switch (o->substate) {
        case 0:
            o->animSelect = common_effectAnimSelect[o->workB][0];
            o->workA = common_effectAnimParam[o->workB][0];
            o->substate++;
            /* fall through */
        case 1:
            o->xRef->w += velocity[0] * 256;
            o->y.w += velocity[1] * 256;
            velocity[1] += 32;
            o->rot = ((o->dirFlags & 1) ? o->rot - 4 : o->rot + 8) & 0xFFF;
            if (velocity[1] > 0)
                o->substate++;
            break;
        case 2:
            o->xRef->w += (s16)o->animSelect * 256;
            o->y.w += (s16)o->workA * 256;
            o->workA += 32;
            /* Keep the rotation store ahead of the collision coordinate loads. */
            ((volatile Obj *)o)->rot = ((o->dirFlags & 1) ? o->rot - 4 : o->rot + 8) & 0xFFF;
            if (Coll_ProbeSideB((u8 *)o, ((volatile Obj *)o)->xRef->h.i, o->y.h.i)) {
                o->state = 2;
                o->substate = 0;
            }
            break;
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

extern s8 common_effectSpawnOffsets[][4];

/* Spawn up to six effects at signed offsets and copy the source model. */
void common_SpawnSixOffsetEffects(src, x, y, z) u8 *src; s16 x; s16 y; s16 z; {
    Obj *o = (Obj *)src;
    s32 i;
    for (i = 0; i < 6; i++) {
        Obj *p = Actor_AllocEffect();
        if (p) {
            s8 *offset = common_effectSpawnOffsets[i];
            p->active = 2;
            p->type = OBJ_EFFECT_SPIN_FALL;
            p->dirFlags = 0;
            p->x.w = (x + *offset++) * 65536;
            p->y.w = (y + *offset++) * 65536;
            p->z.w = (z + *offset) * 65536;
            p->workB = offset[1];
            p->depth = -2;
            p->renderFlags = 0;
            p->drawMode = 2;
            p->subtype = i;
            p->rot = 4096;
            p->model = o->model;
            p->tpage = o->tpage;
            p->texSlot = o->texSlot;
        }
    }
}

extern void *common_x00BurstEffectAnims[], *common_actionEffectAnims[], *common_x09BurstEffectAnims[];
extern s16 common_burstRandVelX[], common_burstRandVelY[];

/* Spawn type 12 particles and update their drift and rotation until they expire. */
void common_UpdateParticleBurst(Obj *o) {
    Obj *p;
    switch (o->state) {
    case 0:
        switch (o->subtype) {
        case 0:
            if (--o->timer2 != -1)
                break;
            o->timer2 = Rand() & 15;
            p = Actor_AllocEffect();
            if (p) {
                p->active = 1;
                p->type = OBJ_EFFECT_PARTICLE_BURST;
                p->subtype = 1;
                *(s16 *)&p->actionId = (sp_LoopIdx + *(u16 *)&sp_FrameCount) & 1;
                p->variant = Rand() & 7;
                p->xRef->w = o->xRef->w;
                p->xRef->h.i += o->timer * 2 - 8;
                p->y.w = o->y.w;
                p->xRef2->w = o->xRef2->w;
            }
            if (!--o->timer) {
                o->subtype = 1;
                *(s16 *)&o->actionId = 0;
                o->variant = Rand() & 7;
            }
            break;
        case 1:
            o->state++;
            if ((*(u16 *)&sp_FrameCount + sp_LoopIdx) & 1)
                o->timer = 50;
            else
                o->timer = 30;
            o->renderFlags = 0;
            o->depth = -12;
            if (g_Stage == 0) {
                o->tpage = 9;
                o->anim = common_x00BurstEffectAnims[*(s16 *)&o->actionId];
            } else if (g_Stage == 1 || g_Stage == 7) {
                o->tpage = 8;
                o->anim = common_actionEffectAnims[*(s16 *)&o->actionId];
            } else if (g_Stage == 9) {
                o->tpage = 9;
                o->anim = common_x09BurstEffectAnims[*(s16 *)&o->actionId];
            }
            o->model = sp_StageSpriteModels[0];
            switch (o->variant) {
            case 0: case 1:
                o->drawMode = 0;
                o->velY = -384;
                o->velY2 = 16;
                break;
            case 2: case 7:
                o->drawMode = 2;
                o->velY = -384;
                o->velY2 = 12;
                o->rot = -16;
                o->rotX = 4;
                break;
            case 3:
                o->drawMode = 2;
                o->velY = -512;
                o->velY2 = 16;
                o->rot = -24;
                o->rotX = 6;
                break;
            case 4:
                o->drawMode = 2;
                o->velY = -128;
                o->rot = -16;
                o->rotX = 4;
                break;
            case 5:
                o->drawMode = 2;
                o->velY = -128;
                o->velX = -128;
                o->rot = 0;
                break;
            case 6:
                o->drawMode = 2;
                o->velY = -128;
                o->velX = 128;
                o->rot = 0;
                break;
            }
            break;
#ifndef VERSION_JP
        case 2:
            p = Actor_AllocEffect();
            if (p) {
                p->active = 1;
                p->type = OBJ_EFFECT_PARTICLE_BURST;
                p->subtype = 3;
                *(s16 *)&p->actionId = (sp_LoopIdx + *(u16 *)&sp_FrameCount) & 1;
                p->variant = o->timer + 7;
                p->xRef->w = o->xRef->w;
                p->y.w = o->y.w;
                p->xRef2->w = o->xRef2->w;
            }
            goto tick;
        case 3:
            o->state++;
            o->timer = 60;
            o->depth = -12;
            o->renderFlags = 0;
            o->tpage = 8;
            o->anim = common_actionEffectAnims[*(s16 *)&o->actionId];
            o->model = sp_StageSpriteModels[0];
            o->drawMode = 2;
            o->rot = (Rand() & 3) * 16;
            if (!((o->variant - 8) & 1))
                o->dirFlags = 1;
            else
                o->dirFlags = 0;
            o->velX = common_burstRandVelX[Rand() & 7];
            o->velY = common_burstRandVelY[Rand() & 7];
            o->velY2 = 16;
            break;
#endif
        }
        break;
    case 1:
        if (!Obj_DispatchIfVisible(o)) {
            o->state = 3;
            break;
        }
        switch (o->variant) {
        case 0:
            o->velY += o->velY2;
            o->y.w += o->velY * 256;
            o->xRef2->h.i -= 2;
            break;
        case 1:
            o->velY += o->velY2;
            o->y.w += o->velY * 256;
            o->xRef2->h.i += 2;
            break;
        case 2: case 7:
            o->velY += o->velY2;
            o->y.w += o->velY * 256;
            o->rot += o->rotX;
            if ((u32)(o->rot + 15) > 30)
                o->rotX = -o->rotX;
            break;
        case 3:
            o->velY += o->velY2;
            o->y.w += o->velY * 256;
            o->rot += o->rotX;
            if ((u32)(o->rot + 15) > 30)
                o->rotX = -o->rotX;
            break;
        case 4:
            o->y.w += o->velY * 256;
            o->rot += o->rotX;
            if ((u32)(o->rot + 15) > 30)
                o->rotX = -o->rotX;
            break;
        case 5:
            o->y.w += o->velY * 256;
            o->xRef->w += o->velX * 256;
            o->rot += 4;
            break;
        case 6:
            o->y.w += o->velY * 256;
            o->xRef->w += o->velX * 256;
            o->rot -= 4;
            break;
#ifndef VERSION_JP
        default:
            o->velY += o->velY2;
            if (!o->velY)
                o->velY2 /= 2;
            o->y.w += o->velY * 256;
            if (o->velY > 0) {
                o->xRef->w += o->velX * 256;
                o->rot = (o->rot + 4) & 255;
            } else {
                o->xRef->w += o->velX * 128;
                o->rot = (o->rot + 2) & 255;
            }
            break;
#endif
        }
    tick:
        if (!--o->timer)
            o->state = 3;
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

void common_SpawnType1FCounted(s32, s32, s32, s32, s32);

/* Spawn a short effect and occasionally a second object within the area limits. */
void common_SpawnShortAreaEffect(s32 x, s32 y, s32 z, s32 suppress) {
    /* Keep the narrowed coordinates alive across allocation and reuse the stage pointer. */
    register s16 px asm("s6") = x;
    register s16 py asm("s7") = y;
    s16 pz = z;
    s32 option = suppress;
    register u16 *stage asm("v1");
    Obj *p;
    s32 limit;

    stage = &g_Stage;
    if (*stage < 2 || *(s32 *)stage == 9) {
        if (*stage != 1 || !(g_EvilPigsDefeated & 1)) {
            p = Actor_AllocEffect();
            if (p != NULL) {
                p->active = 1;
                p->type = OBJ_EFFECT_PARTICLE_BURST;
                p->subtype = 0;
                p->xRef->w = x << 16;
                p->y.w = y << 16;
                p->xRef2->w = z << 16;
                p->timer = 4;
                p->timer2 = Rand() & 15;
            }
        }
#ifdef VERSION_JP
        if (!(u8)option && g_Stage == 1 && g_Area < 2) {
#else
        if (!(u8)option && !g_StageLayoutActive && g_Stage == 1 && g_Area < 2) {
#endif
            s32 left = g_LeafButterflyDelivered;
            s32 right = g_InvLeafButterfly;

            if (right + left >= 30)
                return;
            limit = 25 - g_LeafButterflySpawned;
            if (limit > 0 && g_SpawnedType1FCount < limit && !(Rand() & 15)) {
                /* Keep depth separate from the two coordinates passed in registers. */
                register s32 depth asm("v0") = pz;
                /* If allocation was skipped, p is unset. The callee ignores it. */
                common_SpawnType1FCounted((s32)p, 0, px, py, depth);
            }
        }
    }
}


#ifndef VERSION_JP
/* Probably: in stage 1 areas 0-1 (unless flag g_EvilPigsDefeated&1), spawn a type-0xC/2 object at (x, y, z) for 8 frames. */
void common_SpawnStage1Effect0C(s32 x, s32 y, s32 z) {
    Obj *p;
    if (g_GameState.stage == 1 && g_GameState.area < 2 && !(g_EvilPigsDefeated & 1)) {
        p = Actor_AllocEffect();
        if (p != NULL) {
            p->active = 1;
            p->type = OBJ_EFFECT_PARTICLE_BURST;
            p->subtype = 2;
            p->xRef->w = x << 16;
            p->y.w = y << 16;
            p->xRef2->w = z << 16;
            p->timer = 8;
        }
    }
}
#endif

extern u8 g_MoveTableBounceA[];
extern u8 common_stageVariantA[], common_stageVariantB[];
extern void **common_stageVariantAnims[];

/* Animate a stage effect and release it when finished or outside the camera. */
void common_AnimateStageEffect(Obj *o) {
    /* Load the model and subtype before the initial property stores. */
    register u32 model asm("a0");
    register s32 subtype asm("v1");

    switch (o->state) {
    case 0:
        o->state++;
        model = sp_CommonSpriteModel;
        subtype = o->subtype;
        o->tpage = 1;
        o->depth = -30;
        o->drawMode = 0;
        o->moveTable = g_MoveTableBounceA;
        o->model = model;
        if (!subtype) {
            o->variant = common_stageVariantA[g_Stage];
            o->timer = 90;
            Sound_PlayGetChannel(16);
        } else {
            o->variant = common_stageVariantB[g_Stage];
            Sound_PlayGetChannel(39);
        }
        o->anim = common_stageVariantAnims[g_Stage][o->variant];
        Anim_ReloadCountdown(o);
        break;
    case 1:
        if (!o->subtype) {
            if (Anim_Tick(o))
                o->state = 3;
            Obj_MoveXByTable(o, 1 - o->dirFlags);
            if (--o->timer == -1)
                o->state = 3;
        } else if (Anim_Tick(o)) {
            o->state = 3;
        }
        if (!Obj_DispatchIfVisible(o))
            o->state = 3;
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}


/* Probably: simple sub-type driven actor (0x3): type 1/2 fire event 0xE (arg 4/0)
   once, then wait for the animation (Anim_Tick) before setting 0x4 = 2. */
void common_UpdateEvent0EActor(Obj *o) {
    switch (o->subtype) {
    case 0:
        switch (o->substate2) {
        case 0:
            o->substate2++;
            break;
        case 1:
            Anim_Tick(o);
            break;
        }
        break;
    case 1:
        switch (o->substate2) {
        case 0:
            Sound_Play(0xE, 4);
            o->substate2++;
            break;
        case 1:
            if (Anim_Tick(o)) {
                o->state = 2;
            }
            break;
        }
        break;
    case 2:
        switch (o->substate2) {
        case 0:
            Sound_Play(0xE, 0);
            o->substate2++;
            break;
        case 1:
            if (Anim_Tick(o)) {
                o->state = 2;
            }
            break;
        }
        break;
    }
}

/* Run the subtype animation while visible, then advance and release the object. */
void common_AnimateVisibleSubtype(Obj *o) {
    switch (o->state) {
    case 0:
        o->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        if (o->inView) {
            switch (o->subtype) {
            case 0:
                switch (o->substate2) {
                case 0:
                    o->substate2++;
                    break;
                case 1:
                    Anim_Tick(o);
                    break;
                }
                break;
            case 1:
                switch (o->substate2) {
                case 0:
                    Sound_Play(0xE, 4);
                    o->substate2++;
                    break;
                case 1:
                    if (Anim_Tick(o)) {
                        o->state = 2;
                    }
                    break;
                }
                break;
            case 2:
                switch (o->substate2) {
                case 0:
                    Sound_Play(0xE, 0);
                    o->substate2++;
                    break;
                case 1:
                    if (Anim_Tick(o)) {
                        o->state = 2;
                    }
                    break;
                }
                break;
            }
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

extern s16 common_stageBurstTpages[][6], common_stageBurstTexSlots[][6];
extern void **common_stageBurstAnims[][3];

/* Spawn a stage-specific effect and retain the first variant for later updates. */
void common_SpawnStageEffect(s32 type, s16 x, s16 y, s16 z) {
    s32 depth;
    /* Keep the variant separate from the signed index and reload the stage for each table. */
    register s32 pos asm("s0");
    register s16 variant asm("s2") = type;
    register volatile u16 *stage asm("a0");
    Obj *p = Actor_AllocEffect();

    if (p != NULL) {
        p->active = 1;
        p->type = OBJ_EFFECT_VISIBLE_SUBTYPE;
        p->x.w = x << 16;
        p->y.w = y << 16;
        depth = z << 16;
        /* Form the stage pointer between the depth calculation and the subtype store. */
        do {
            stage = &g_Stage;
        } while (0);
        p->subtype = variant;
        p->z.w = depth;
        p->tpage = common_stageBurstTpages[*stage][0];
        p->model = sp_TexSlots[common_stageBurstTexSlots[*stage][0]];
        if ((s16)type == 2 && *(s32 *)stage == 0x50000) {
            variant = 3;
        }
        pos = (s16)variant;
        p->anim = common_stageBurstAnims[g_Stage][0][pos];
        Anim_ReloadCountdown(p);
        p->renderFlags = 0;
        p->drawMode = 2;
        p->onFlaggedCell = 0;
        p->dispatchList |= 128;
        p->depth = g_PlayerDepth - 1;
        if (!pos) {
            g_PlayerThrownObj = p;
        }
    }
}

extern s16 common_effectHitboxes[][4];
extern void **common_sharedEffectAnims[];
extern void **common_stageEffectAnims[];

/* Start a stage-specific animation, then fall and spin with intermittent drawing near expiry. */
void common_SpinFallBlinkingEffect(Obj *o) {
    s16 *p;
    s32 angle;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
        o->moveTable = g_MoveTableBounceA;
        o->rot = 0;
        o->renderFlags = 0;
        o->dirFlags = 0;
        p = common_effectHitboxes[o->subtype];
        o->timer2 = *p++;
        o->brightness = *p++;
        /* Reload the stage halfword after the combined stage and area test. */
        if (*(s32 *)&g_Stage == 0x30009)
            o->anim = common_sharedEffectAnims[o->variant][o->brightness];
        else
            o->anim = common_stageEffectAnims[*(volatile u16 *)&g_Stage * 4 + o->variant][o->brightness];
        o->velY = *p;
        Anim_ReloadCountdown(o);
        break;
    case 1:
        o->velY += 40;
        if (o->velY > 1024)
            o->velY = 1024;
        o->y.w += o->velY * 256;
        if (o->timer2 & 1)
            angle = o->rot + 8;
        else
            angle = o->rot - 8;
        /* Finish the angle store before preparing the call arguments. */
        do {
            o->rot = angle & 255;
        } while (0);
        Obj_MoveXByTable(o, o->timer2);
        if (o->timer >= 30 || ((sp_FrameCount + sp_LoopIdx) & 1))
            Obj_DispatchIfVisible(o);
        if (--o->timer == -1)
            o->state = 2;
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

extern s16 common_debrisBurstOffsets[];

/* Probably: burst into 5 type-0x1E debris objects around (x, y, z) using offsets common_debrisBurstOffsets, inheriting 0xC/0x1E/0x3C/0xF. */
void common_BurstFiveDebris(Obj *o, s16 x, s16 y, s16 z) {
    s16 *d = common_debrisBurstOffsets;
    s32 i;
    Obj *p;
    for (i = 0; i < 5; i++) {
        p = Actor_AllocEffect();
        if (p != NULL) {
            p->active = 1;
            p->type = OBJ_EFFECT_BLINK_DEBRIS;
            p->variant = o->variant & 0x7F;
            p->x.w = (x + *d++) << 16;
            p->y.w = (y + *d) << 16;
            p->z.w = z << 16;
            p->tpage = o->tpage;
            p->drawMode = 2;
            p->subtype = i;
            p->model = o->model;
            p->depth = o->depth;
            d++;
        }
    }
}

/* Initialize the sprite, update it, then blink for thirty ticks before release. */
void common_UpdateBlinkingSprite(Obj *o) {
    /* Separate the state load and its increment across the dispatch. */
    register s32 state asm("a0") = o->state;
    s32 index;
    /* Keep the table index live while loading the sprite attributes. */
    register u32 texture asm("v1");

    switch ((u8)state) {
    case 0:
        {
            register s32 next asm("v0") = state + 1;
            o->state = next;
        }
        o->tpage = 20;
        o->depth = -20;
        do {
            o->dirFlags = 1;
        } while (0);
        index = o->variant;
        o->renderFlags = 0;
        texture = sp_CommonEffectModel;
        o->model = texture;
        o->anim = (void *)g_TimedEffectAnims[index];
        Anim_ReloadCountdown(o);
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        break;
    case 2:
        switch (o->substate) {
        case 0:
            o->timer = 30;
            o->substate++;
            break;
        case 1:
            if ((*(u16 *)&sp_FrameCount >> 2) & 1) {
                Obj_DispatchIfVisible(o);
            }
            if (--o->timer == -1) {
                o->state = 3;
            }
            break;
        }
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

/* Follow the parent with the child, then signal the child and release the link. */
void common_ChildFollowAndRelease(Obj *o) {
    Obj *parent = o->parent;
    Obj *child = o->child;
    s32 step;

    switch (o->state) {
    case 0:
        if ((parent->active && parent->state == 1) || parent->state == 2) {
            child->x.h.i = parent->x.h.i;
            child->y.h.i = parent->y.h.i;
            child->z.h.i = parent->z.h.i;
            step = parent->substate2;
            if (step >= 7)
                goto release;
            if (step >= 2) {
                if (child->active || child->state == 1)
                    break;
                o->state++;
                break;
            }
        }
    release:
        if (child->active && child->state == 1) {
            child->onFlaggedCell = 1;
            child->dirFlags = 2;
        }
        o->state++;
        break;
    case 1:
        Actor_FreeEffect(o);
        break;
    }
}

typedef struct OvlSpawnDef {
    s16 slot;    /* index into the scratchpad pointer table sp_TexSlots */
    s16 pad2;
    void **anims; /* animation table, indexed by obj 0xC */
    s32 pad8;
} OvlSpawnDef;
extern OvlSpawnDef common_spawnDefs[];

#ifndef VERSION_JP
/* Probably: init an object from its spawn definition (id 0x3): resource pointer, animation, face like the player, state 2. */
void common_InitEffectFromSpawnDef(Obj *o) {
    u16 f;
    *(s16 *)((u8 *)o + 0x1E) = 0x13;
    *(s32 *)((u8 *)o + 0x3C) = sp_TexSlots[common_spawnDefs[o->subtype].slot];
    o->anim = common_spawnDefs[o->subtype].anims[o->variant];
    Anim_ReloadCountdown(o);
    f = g_Player.dirFlags;
    o->drawMode = 2;
    *((u8 *)o + 0xD) = 0x80;
    o->depth = -7;
    o->rot = 0;
    o->brightness = 0;
    o->dirFlags = f & 1;
    *((u8 *)o + 0x1C) |= 0x80;
    o->state++;
}

/* Follow the player at a facing-dependent offset until the parent changes state. */
void common_FollowPlayerFacingOffset(Obj *o) {
    s16 dx, dy;
    Obj *parent;
    s32 x;
    Fix32 *target;
    /* Keep the signed offset calculation full-width until the position store. */
    register s32 pos asm("v0");
    /* Facing is read separately for the flag copy and the position. */
    volatile u16 *flags;

    switch (o->substate2) {
    case 0:
        o->anim = common_spawnDefs[o->subtype].anims[0];
        Anim_ReloadCountdown(o);
        o->inView = g_PlayerInView;
        o->depth = g_PlayerDepth - 1;
        o->substate2++;
        /* fall through */
    case 1:
        parent = o->parent;
        /* Only the eight player directions define offsets. */
        switch (g_PlayerDirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            dx = -22;
            dy = -4;
            break;
        case 4:
        case 5:
            dx = -24;
            dy = 0;
            break;
        case 6:
        case 7:
            dx = -22;
            dy = 6;
            break;
        }
        Anim_Tick(o);
        flags = &g_PlayerDirFlags;
        target = o->xRef;
        o->dirFlags = *flags & 1;
        x = g_PlayerXRef[1];
        pos = (*flags & 1) ? x - dx : x + dx;
        /* Finish X before reading the player Y coordinate. */
        do {
            target->h.i = pos;
        } while (0);
        o->y.h.i = g_PlayerY + dy;
        o->xRef2->h.i = g_PlayerZRef[1];
        switch (o->subtype) {
        case 0:
            switch (parent->substate2) {
            case 7:
                break;
            case 8:
                o->animTimer = 1;
                break;
            default:
                o->state = 2;
                break;
            }
            break;
        case 1:
        case 2:
            switch (parent->substate2) {
            case 6:
                break;
            case 7:
                o->animTimer = 1;
                break;
            default:
                o->state = 2;
                break;
            }
            break;
        }
        if (parent->substate >= 2)
            o->state = 2;
        if (parent->state != 1)
            o->state = 2;
        break;
    }
}

void common_SpawnSubEffectCopy(Obj *, s16, s16, s16);

/* Orbit the parent and spawn trailing copies during its active states. */
void common_OrbitParentWithTrails(Obj *o) {
    Obj *parent;
    /* Keep the angle difference and the later side angle in the same saved register. */
    register s16 orbit asm("s0");
    register s32 current asm("v1");
    s16 angle, radius, dx, dy;
    register s16 sideAngle asm("s1");
    register s32 delta asm("s1");
    register s32 value asm("v0");

    switch (o->substate2) {
    case 0:
        o->anim = common_spawnDefs[o->subtype].anims[0];
        Anim_ReloadCountdown(o);
        o->inView = g_PlayerInView;
        o->depth = g_PlayerDepth - 1;
        o->velX2 = (o->variant & 2) ? 4 : 8;
        o->velY2 = 0;
        parent = o->parent;
        switch (parent->dirFlags) {
        case 0:
        case 2:
            o->animIndex = 0;
            break;
        case 1:
        case 3:
            o->animIndex = 127;
            break;
        case 4:
            o->animIndex = 32;
            break;
        case 5:
            o->animIndex = 96;
            break;
        case 6:
        case 7:
            o->animIndex = 64;
            break;
        }
        o->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(o);
        parent = o->parent;
        switch (parent->substate2) {
        case 0:
            o->state = 2;
            /* fall through */
        case 1:
            o->inView = 0;
            break;
        case 2:
        case 3:
        case 4:
            o->inView = 0;
            o->depth = g_PlayerDepth - 1;
            current = (u16)o->animIndex;
            /* Test the low half before comparing the unsigned angle difference. */
            delta = value = *(u16 *)&parent->throwAngle - current;
            if ((value = (u32)value << 16)) {
                value = (u16)delta < 128;
                value = value ? current + 16 : current - 16;
                o->animIndex = value & 255;
            }
            angle = (o->animIndex + 128) & 255;
            radius = 8;
            if (o->variant & 2)
                radius = 4;
            o->velX = Math_CosScale2(angle, radius);
            o->velY = Math_SinTableScale(angle, radius);
            if (o->variant & 1)
                sideAngle = (value = (u16)o->animIndex + 64) & 255;
            else
                sideAngle = (value = (u16)o->animIndex + 192) & 255;
            radius = Math_SinScale(o->velY2, o->velX2);
            o->velY2 = (o->velY2 + 16) & 255;
            dx = Math_CosScale2(sideAngle, radius);
            dy = Math_SinTableScale(sideAngle, radius);
            o->xRef->h.i = dx + (parent->xRef->h.i + o->velX);
            o->y.h.i = dy + (parent->y.h.i + o->velY);
            o->xRef2->h.i = parent->xRef2->h.i;
            o->animTimer = 6;
            common_SpawnSubEffectCopy(o, 0, 0, 0);
            if (*(s16 *)parent->padA8 < 0x600) {
                o->animTimer = 6;
                if (Rand() & 1)
                    common_SpawnSubEffectCopy(o, 4, 4, 0);
                else
                    common_SpawnSubEffectCopy(o, -4, -4, 0);
            }
            break;
        case 7:
        case 8:
            o->inView = g_PlayerInView;
            o->depth = current = g_PlayerDepth - 1;
            orbit = (value = (u16)o->animStartFrame + 16) & 255;
            o->animStartFrame = orbit;
            if (o->variant & 1) {
                o->xRef->h.i = parent->xRef->h.i + Math_CosScale(o->animStartFrame, 8);
                o->y.h.i = parent->y.h.i + Math_SinScale(orbit, 16);
                o->xRef2->h.i = parent->xRef2->h.i + Math_SinScale(orbit, 8);
            } else {
                o->xRef->h.i = parent->xRef->h.i + Math_CosScale(o->animStartFrame, 8);
                o->y.h.i = parent->y.h.i + Math_SinScale((orbit + 128) & 255, 16);
                o->xRef2->h.i = parent->xRef2->h.i + Math_SinScale(orbit, 8);
            }
            break;
        }
        switch (parent->substate) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        default:
            o->state = 2;
            break;
        }
        if (parent->state != 1)
            o->state = 2;
        break;
    }
}

/* Update the subtype and follow the player's draw order for subtype nine. */
void common_UpdateSubtypeWithDepth9(Obj *o) {
    Obj_DispatchIfVisible(o);
    switch (o->subtype) {
    case 0:
    case 1:
    case 2:
        common_FollowPlayerFacingOffset(o);
        break;
    case 3:
    case 4:
        common_OrbitParentWithTrails(o);
        break;
    case 9:
        o->inView = g_PlayerInView;
        o->depth = g_PlayerDepth - 1;
        if (Anim_Tick(o))
            o->state = 3;
        break;
    }
}

/* Initialize from the spawn table and dispatch animation updates by subtype. */
void common_InitAndDispatchEffectSub(Obj *o) {
    u16 f;

    switch (o->state) {
    case 0:
        if (o->subtype == 9) {
            o->state++;
            break;
        }
        o->tpage = 0x13;
        o->model = sp_TexSlots[common_spawnDefs[o->subtype].slot];
        o->anim = common_spawnDefs[o->subtype].anims[o->variant];
        Anim_ReloadCountdown(o);
        f = g_PlayerDirFlags;
        o->drawMode = 2;
        o->renderFlags = 0x80;
        o->depth = -7;
        o->rot = 0;
        o->brightness = 0;
        o->dirFlags = f & 1;
        o->dispatchList |= 0x80;
        o->state++;
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        switch (o->subtype) {
        case 0:
        case 1:
        case 2:
            common_FollowPlayerFacingOffset(o);
            break;
        case 3:
        case 4:
            common_OrbitParentWithTrails(o);
            break;
        case 9:
            o->inView = g_PlayerInView;
            o->depth = g_PlayerDepth - 1;
            if (Anim_Tick(o))
                o->state = 3;
            break;
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

/* Probably: spawn a type-0x5C (id 9) copy of this object offset by (dx, dy, dz), sharing its resources and animation. */
void common_SpawnSubEffectCopy(Obj *o, s16 dx, s16 dy, s16 dz) {
    Obj *p = Actor_AllocEffect();
    if (p != NULL) {
        p->active = 1;
        p->type = OBJ_EFFECT_SUB_EFFECT;
        p->subtype = 9;
        p->x = o->x;
        p->y = o->y;
        p->z = o->z;
        p->xRef->h.i += dx;
        p->y.h.i += dy;
        p->xRef2->h.i += dz;
        p->tpage = o->tpage;
        p->model = o->model;
        p->anim = o->anim;
        p->animTimer = o->animTimer;
        p->dirFlags = o->dirFlags;
        p->drawMode = 2;
        *((u8 *)p + 0xD) = 0x80;
        p->rot = 0;
        p->brightness = 0;
        p->depth = -7;
        p->dispatchList |= 0x80;
    }
}

/* Spawn the requested group of children at their parent's position. */
void common_SpawnChildGroupAtParent(s16 kind, Obj *parent) {
    s16 subtype, count, i;
    Obj *child;

    /* Only the six group IDs below define a subtype and count. */
    switch (kind) {
    case 0:
        subtype = 0;
        count = 1;
        break;
    case 8:
        subtype = 1;
        count = 1;
        break;
    case 9:
        subtype = 2;
        count = 1;
        break;
    case 5:
        subtype = 0;
        count = 0;
        break;
    case 6:
        subtype = 3;
        count = 2;
        break;
    case 7:
        subtype = 4;
        count = 4;
        break;
    }
    for (i = 0; i < count; i++) {
        child = Actor_AllocEffect();
        if (child) {
            child->active = 1;
            child->type = OBJ_EFFECT_SUB_EFFECT;
            child->subtype = subtype;
            child->variant = i;
            child->x.w = parent->x.w;
            child->y.w = parent->y.w;
            child->z.w = parent->z.w;
            child->parent = parent;
        }
    }
}

/* Spawn eight evenly spaced particles in one of three colors. */
void common_SpawnEightColorParticles(s32 color) {
    s32 i;
    u8 r, g, b;
    Obj *p;

    /* The caller maps three consecutive values to color indices 0 through 2. */
    switch (color) {
    case 0:
        r = 255;
        g = 48;
        b = 48;
        break;
    case 1:
        r = 48;
        g = 48;
        b = 255;
        break;
    case 2:
        r = 48;
        g = 255;
        b = 48;
        break;
    }
    for (i = 0; i < 8; i++) {
        p = Actor_AllocEffect();
        if (p != NULL) {
            p->active = 1;
            p->type = OBJ_EFFECT_ORBIT_CAM_FADE;
            p->subtype = color;
            p->drawMode = 19;
            p->variant = i;
            p->timer = 90;
            p->brightness = 0;
            p->actionFlag = 12;
            p->dirFlags = i << 5;
            p->rotX = 176;
            switch (sp_FadeTarget & 1) {
            case 0:
                p->rotY = ((p->dirFlags - 64) & 255) << 4;
                break;
            case 1:
                p->rotY = ((p->dirFlags - 128) & 255) << 4;
                break;
            }
            p->originX = r;
            p->originY = g;
            p->rot = 0;
            p->originZ = b;
        }
    }
}

/* Probably: orbit the camera, expand the radius and fade the three channels by subtype. */
void common_OrbitCameraFadeEffect(Obj *o) {
    s16 *left = (s16 *)&o->animSelect;
    s16 *right = (s16 *)o->padBC;

    s16 offset;
    switch (o->state) {
    case 0:
        o->state++;
        left[0] = -4;
        left[1] = 0;
        left[2] = 0;
        right[0] = 4;
        right[1] = 0;
        right[2] = 0;
        *(s16 *)&o->clut2 = -4;
        *(s16 *)&o->auxParamA = 0;
        *(s16 *)o->padC8 = 0;
        *(s16 *)&o->auxParamB = 4;
        *(s16 *)(o->padCD + 1) = 0;
        *(s16 *)(o->padCD + 3) = 0;
        break;
    case 1:
        switch (sp_FadeTarget & 1) {
        case 0:
            o->dirFlags = (o->dirFlags + 3) & 255;
            o->rotY = ((o->dirFlags - 64) & 255) << 4;
            offset = ((g_SinTable[(u8)o->dirFlags] * 3) >> 11) - 16;
            o->y.h.i = sp_CameraY - offset;
            break;
        case 1:
            o->dirFlags = (o->dirFlags - 3) & 255;
            o->rotY = ((o->dirFlags - 128) & 255) << 4;
            offset = ((g_SinTable[(u8)o->dirFlags] * 3) >> 11) + 16;
            o->y.h.i = sp_CameraY + offset;
            break;
        }
        o->xRef->h.i = sp_CameraX + ((g_CosTable256[(u8)o->dirFlags] * (s8)o->actionFlag) >> 12);
        o->xRef2->h.i = sp_CameraZ + ((g_SinTable[(u8)o->dirFlags] * (s8)o->actionFlag) >> 12);
        o->depth = g_PlayerDepth - 1;
        if (o->timer >= 50) {
            if (!(s16)(o->timer % 7))
                o->actionFlag++;
            left[1] -= 2;
            right[1] -= 2;
        } else {
            switch (o->subtype) {
            case 0:
                o->originX -= 6;
                o->originY--;
                o->originZ--;
                break;
            case 1:
                o->originX--;
                o->originY--;
                o->originZ -= 6;
                break;
            case 2:
                o->originX--;
                o->originY -= 6;
                o->originZ--;
                break;
            }
            if (o->originX < 0)
                o->originX = 0;
            if (o->originY < 0)
                o->originY = 0;
            if (o->originZ < 0)
                o->originZ = 0;
        }
        Obj_DispatchIfVisible(o);
        if (--o->timer == -1)
            o->state = 3;
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    u32 xy0;
    u8 r1, g1, b1, pad1;
    u32 xy1;
    u8 r2, g2, b2, pad2;
    u32 xy2;
    u8 r3, g3, b3, pad3;
    u32 xy3;
} EffectPolyG4;

/* Transform the four local vertices stored in the object, emit a semi-transparent POLY_G4 and DR_MODE. */
void common_DrawTransQuadG4(Obj *o) {
    GteMatrix *m20 = &sp_WorkMatrix2;
    GteSVec *pos;
    GteMatrix *m00;
    EffectPolyG4 *p;
    u8 *mode;

    Gte_CopyBaseCameraMatrix(m20);
    RotMatrixZ(o->rot, m20);
    RotMatrixX(o->rotX, m20);
    RotMatrixY(o->rotY, m20);
    pos = &sp_GteVecOut;
    pos->x = o->x.h.i;
    m00 = &sp_WorkMatrix;
    sp_GteVecOut.y = o->y.h.i;
    sp_GteVecOut.z = o->z.h.i;
    MulMatrix0(&sp_ViewCam.mat, m20, m00);
    ApplyRotMatrix(pos, m00->t);
    m00->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetRotMatrix(m00);
    SetTransMatrix(m00);

    p = (EffectPolyG4 *)sp_NextPrim;
    p->code = 0x3B;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->r1 = 0;
    p->g1 = 0;
    p->b1 = 0;
    p->r2 = p->r3 = o->originX;
    p->g2 = p->g3 = o->originY;
    p->b2 = p->b3 = o->originZ;

    {
        u8 *v0 = (u8 *)o + 0xB4;
        u8 *v1 = (u8 *)o + 0xBC;
        u8 *v2 = (u8 *)o + 0xC4;
        u8 *v3 = (u8 *)o + 0xCC;

        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stsxy3_m(p->xy0, p->xy1, p->xy2);
        gte_ldv0(v3);
        gte_rtps();
        gte_avsz4();
        gte_stotz(&sp_ProjXY);
        gte_stsxy(&p->xy3);
    }

    Gfx_AddPrimAtOffsetZ((u32 *)p, sp_CurFrameBuffer + 0x10, sp_ProjXY, o->depth, 0x08000000);
    sp_NextPrim += sizeof(EffectPolyG4);
    mode = sp_NextPrim;
#ifdef VERSION_EU
    SetDrawMode(mode, 0, 0, 0x20, 0);
#else
    SetDrawMode(mode, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x80 : 0x20, 0);
#endif
    AddPrim(sp_CurFrameBuffer + 0x10 + sp_ProjXY * 4 + o->depth * 4, mode);
    sp_NextPrim += 0xC;
}
#endif

extern u32 g_ChestOpenedBitsLo, g_ChestOpenedBitsHi;
extern void (*common_chestSubHandlers[])(Obj *);

/* Set bounds and orientation, then choose a handler from the contact flags. */
void common_InitBoundsAndContact(Obj *o) {
    switch (o->state) {
    case 0:
#ifndef VERSION_JP
        o->interactFlag = 0;
#endif
        o->boxHalfW = 21;
        o->boxW = 42;
        o->onFlaggedCell = 0;
        o->hitFlag = 0;
        o->substate = 0;
        o->substate2 = 0;
        o->state++;
        o->boxHalfH = 54;
        o->boxH = 54;
        o->tpage = o->brightness;
        switch ((s16)sp_FadeTarget) {
        case 0:
            o->eventFlag = 16;
            o->rotX = 0;
            o->rotY = 0;
            o->rot = 0;
            break;
        case 1:
            o->eventFlag = 17;
            o->rotX = 0;
            o->rotY = -1024;
            o->rot = 0;
            break;
        case 2:
            o->eventFlag = 17;
            o->rotX = 0;
            o->rotY = 2048;
            o->rot = 0;
            break;
        case 3:
            o->eventFlag = 17;
            o->rotX = 0;
            o->rotY = 1024;
            o->rot = 0;
            break;
        }
        o->depth = 0;
        o->drawMode = o->eventFlag;
        if (o->subtype < 32) {
            if (g_ChestOpenedBitsLo & (1u << o->subtype)) {
                o->depthLayer = 1;
                o->renderFlags = 32;
            } else {
                o->depthLayer = 0;
            }
        } else {
            if (g_ChestOpenedBitsHi & (1u << (o->subtype - 32))) {
                o->depthLayer = 1;
                o->renderFlags = 32;
            } else {
                o->depthLayer = 0;
            }
        }
        o->health = 0;
        break;
    case 1:
        if (Obj_DispatchIfVisible(o) && !o->substate2) {
            if (o->hitFlag)
                o->substate = 1;
            else if (o->onFlaggedCell)
                o->substate = 2;
        }
        if (o->substate)
            common_chestSubHandlers[o->substate](o);
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeProp(o);
        break;
    }
}

typedef struct {
    s32 count;
    u8 *work;
    u8 *targets[4];
    s16 weight[4];
} EffectModel;

extern u8 **common_pickupAnimGroupsA[];
extern u8 g_CommonEffectCount;

/* Compress the model under the player, count first activations and rebound on release. */
void common_SpringModelCompress(Obj *o) {
    EffectModel *model;
    s16 offset;
    /* Read the offset table and the model base separately before reusing v1. */
    register u8 *volatile *base asm("v1");
    register s32 *table asm("v0");
    register u8 *data asm("v1");

#ifndef VERSION_JP
    if (g_HudHidden)
        return;
#endif
    model = (EffectModel *)&o->animSelect;
    switch (o->substate2) {
    case 0:
        o->timer = 0;
        o->timer2 = 0;
        o->velY = 0;
        o->velY2 = 1200;
        base = common_pickupAnimGroupsA[o->variant];
        table = (s32 *)*base;
        data = *base;
        model->targets[0] = data + table[1];
        model->work = g_ModelBlendBuf + o->variant * 0x1600;
        *(u8 **)o->padA8 = model->work;
        Model_CopyVertexBlocks(*(u8 **)((u8 *)o + 0xA0), model->work);
        o->substate2 = 1;
        o->hitFlag = 0;
        o->drawMode = 18;
        break;
    case 1:
        if (!o->inView) {
            o->substate2 = 4;
            break;
        }
        if (o->velY < 4096) {
            Model_CopyVertexBlocks(*(u8 **)((u8 *)o + 0xA0), model->work);
            if (o->velY < 4096) {
                model->weight[0] = o->velY;
                if (!o->timer)
                    *(s16 *)&o->actionId = Sound_PlayGetChannel(23);
            } else {
                model->weight[0] = 4096;
            }
            offset = ((model->weight[0] * 9) >> 10) - 54;
            if ((o->hitFlag & 1) && !g_PlayerGroundState)
                g_PlayerY += offset + o->boxHalfH;
            o->boxHalfH = -offset;
            o->boxH = -offset;
            Model_ApplyVertexDeltas(model->work, model->targets[0], model->weight[0]);
            o->velY += o->velY2 / ++o->timer;
            if (o->subtype == 0 && o->timer == 4)
                Effect_SpawnAtFixedPos(6, o->x.h.i, o->y.h.i - 10, o->z.h.i);
        } else {
            o->substate2 = 2;
            o->brightness = 0;
            if (o->depthLayer != 1 && (o->hitFlag & 1)) {
                /* Keep the two bit indices distinct so each word has its own update. */
                register u32 *bits asm("v0");
                u8 *count;
                register u32 id asm("a0");
                register u32 upper asm("v1");

                o->depthLayer = 1;
                o->renderFlags = 32;
                id = o->subtype;
                if (id < 32) {
                    bits = &g_ChestOpenedBitsLo;
                    *bits |= 1u << id;
                } else {
                    upper = id - 32;
                    bits = &g_ChestOpenedBitsHi;
                    *bits |= 1u << upper;
                }
                count = &g_CommonEffectCount;
                if (++*count == 24)
                    Audio_InvalidateAndRestart(63, 0);
            }
        }
        if (!o->hitFlag) {
            o->substate2 = 3;
            o->timer2 = 0;
            o->originX = o->timer;
            Sound_SendCommand1000(*(s16 *)&o->actionId);
            *(s16 *)&o->actionId = Sound_PlayGetChannel(27);
        } else {
            o->hitFlag = 0;
        }
        break;
    case 2:
        if (o->brightness < 5)
            o->brightness++;
        else if (!o->hitFlag) {
            o->substate2 = 3;
            o->timer2 = 0;
            *(s16 *)&o->actionId = Sound_PlayGetChannel(27);
        } else {
            o->hitFlag = 0;
            o->brightness = 0;
        }
        break;
    case 3:
        if (!o->inView) {
            o->substate2 = 4;
            break;
        }
        Model_CopyVertexBlocks(*(u8 **)((u8 *)o + 0xA0), model->work);
        model->weight[0] = o->velY >= 0 ? o->velY : 0;
        offset = ((model->weight[0] * 9) >> 10) - 54;
        o->boxHalfH = -offset;
        o->boxH = -offset;
        Model_ApplyVertexDeltas(model->work, model->targets[0], model->weight[0]);
        if (o->velY > 0) {
            o->timer2++;
            o->timer = o->timer > 2 ? o->timer - 2 : 0;
            o->velY -= o->velY2 / (o->timer2 + 1);
        } else {
            o->substate2 = 4;
        }
        if (o->hitFlag) {
            o->substate2 = 1;
            o->hitFlag = 0;
            Sound_SendCommand1000(*(s16 *)&o->actionId);
        }
        break;
    case 4:
        o->boxHalfH = 54;
        o->boxH = 54;
        o->substate = 0;
        o->substate2 = 0;
        o->onFlaggedCell = 0;
        o->drawMode = o->eventFlag;
        break;
    }
}


typedef struct {
    s16 step[2], amount[2], cycle[2];
} EffectPulse;

extern u8 **common_pickupAnimGroupsB[];
extern u8 common_pickupSpawnDescs[][6];

/* Pulse the two model weights with a staggered start and spawn the subtype effect. */
void common_PulseTwoModelWeights(Obj *o) {
    EffectModel *model = (EffectModel *)&o->animSelect;
    EffectPulse *pulse = (EffectPulse *)o->pad48;
    u8 **base;
    s32 *offsets;
    s16 i, speed;
    Fix32 pos[3];

    switch (o->substate2) {
    case 0:
        if (o->dirFlags == 0) {
            o->timer = -10;
            o->timer2 = 0;
        } else if (o->dirFlags == 1) {
            o->timer = 0;
            o->timer2 = -10;
        }
        pulse->amount[0] = 2048;
        pulse->amount[1] = 2048;
        pulse->step[0] = 512;
        pulse->step[1] = 512;
        pulse->cycle[0] = 1;
        pulse->cycle[1] = 1;
        base = common_pickupAnimGroupsB[o->variant];
        offsets = (s32 *)*base;
        model->count = *offsets++;
        for (i = 0; i < model->count; i++)
            model->targets[i] = *base + offsets[i];
        model->work = g_ModelBlendBuf + o->variant * 0x1600;
        *(u8 **)o->padA8 = model->work;
        Model_CopyVertexBlocks(*(u8 **)((u8 *)o + 0xA0), model->work);
        o->substate2 = 1;
        if (o->onFlaggedCell == 2)
            o->health = 1;
        o->onFlaggedCell = 0;
        o->drawMode = 18;
        break;
    case 1:
        if (o->health == 1) {
            speed = o->dirFlags ? -256 : 256;
            if (o->subtype == 8)
                speed /= 2;
            pos[0].h.i = o->xRef->h.i;
            pos[1].h.i = o->y.h.i - 80;
            pos[2].h.i = o->xRef2->h.i;
            Obj_SpawnFromDesc((struct SpawnDesc *)common_pickupSpawnDescs[o->subtype], (s32)pos, speed, -512, 1);
            o->health = 0;
        }
        if (!o->inView) {
            o->substate2 = 2;
            break;
        }
        if (o->hitFlag) {
            o->substate2 = 2;
        } else if (o->onFlaggedCell) {
            o->onFlaggedCell = 0;
            if (o->dirFlags == 0) {
                o->timer = -10;
                o->timer2 = 0;
            } else if (o->dirFlags == 1) {
                o->timer = 0;
                o->timer2 = -10;
            }
            pulse->amount[0] = 2048;
            pulse->amount[1] = 2048;
            pulse->step[0] = 512;
            pulse->step[1] = 512;
            pulse->cycle[0] = 1;
            pulse->cycle[1] = 1;
        }
        Model_CopyVertexBlocks(*(u8 **)((u8 *)o + 0xA0), model->work);
        for (i = 0; i < model->count; i++) {
            if (((s16 *)((u8 *)o + 0x20))[i] >= 0) {
                if (pulse->cycle[i] < 4) {
                    s32 limit;
                    model->weight[i] = pulse->amount[i];
                    pulse->amount[i] += pulse->step[i] / pulse->cycle[i];
                    limit = 4096 / pulse->cycle[i];
                    /* Separate signed temporaries keep both reversals full-width. */
                    if (pulse->amount[i] > limit) {
                        pulse->amount[i] = limit;
                        {
                            s32 step = pulse->step[i];
                            pulse->step[i] = -step;
                        }
                    } else if (pulse->amount[i] < 0) {
                        pulse->amount[i] = 0;
                        {
                            s32 step = pulse->step[i];
                            pulse->step[i] = -step;
                        }
                        pulse->cycle[i]++;
                    }
                }
            } else {
                model->weight[i] = 0;
            }
            ((s16 *)((u8 *)o + 0x20))[i]++;
            Model_ApplyVertexDeltas(model->work, model->targets[i], model->weight[i]);
        }
        if (pulse->cycle[0] >= 4 && pulse->cycle[1] >= 4)
            o->substate2 = 2;
        break;
    case 2:
        o->substate = 0;
        o->substate2 = 0;
        o->drawMode = o->eventFlag;
        break;
    }
}

/* Return immediately. */
void common_EffectsNop(void) {
}
#endif
