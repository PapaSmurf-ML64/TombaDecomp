#include "common.h"

typedef struct {
    u8 pad00[0xA0];
    u8 *source;
    u8 padA4[4];
    u8 *current;
    s16 index;
    u8 padAE[10];
    u8 *work;
    u8 *target;
    u8 padC0[12];
    s16 amount;
} X00Model;

/* The setup cases share the caller's locals. Separate file views preserve
   both model base reads. Adding the offset in a separate step lets GCC
   reuse the target pointer register. */
#define SETUP_MODEL_PAIR(obj, idx, rate, file, bank) { \
    ((X00Model *)obj)->index = (idx); \
    obj->substate3++; \
    *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)sp_ModelFile)[(idx) + 1] + (u8 *)sp_StageModels[15]; \
    obj->velX = (rate); \
    obj->velY = 0; \
    obj->drawMode = 18; \
    header = (file); \
    source = ((X00Model *)obj)->source; \
    target = (u8 *)sp_StageModels[bank]; \
    offset = ((s32 *)header)[1]; \
    target += offset; \
    ((X00Model *)obj)->target = target; \
    ((X00Model *)obj)->work = g_ModelBlendBuf; \
    ((X00Model *)obj)->current = g_ModelBlendBuf; \
    Model_CopyVertexBlocks(source, ((X00Model *)obj)->work); \
}

/* Blend three model pairs, overshoot the last, then restore the first model. */
s32 x00_BlendThreeModelPairsOvershoot(Obj *obj) {
    u8 *header;
    u8 *target;
    u8 *source;
    s32 offset;

    switch (obj->substate3) {
    case 0:
        SETUP_MODEL_PAIR(obj, 3, 96, sp_StageMesh2, 8);
        break;
    case 2:
        SETUP_MODEL_PAIR(obj, 2, 256, sp_StageMesh1, 7);
        break;
    case 4:
        SETUP_MODEL_PAIR(obj, 1, 512, sp_StageMesh0, 6);
        break;
    case 5:
        obj->velY += obj->velX;
        if (obj->velY > 4096) {
            obj->velX = -640;
            obj->substate3++;
        }
        goto blend;
    case 6:
        obj->velY += obj->velX;
        if (obj->velY < 2048) {
            obj->velX = 640;
            obj->substate3++;
        }
        goto blend;
    case 1:
    case 3:
    case 7:
        obj->velY += obj->velX;
        if (obj->velY > 4096) {
            obj->velY = 4096;
            obj->substate3++;
        }
    blend:
        ((X00Model *)obj)->amount = obj->velY;
        Model_CopyVertexBlocks(((X00Model *)obj)->source, ((X00Model *)obj)->work);
        Model_ApplyVertexDeltas(((X00Model *)obj)->work, ((X00Model *)obj)->target, ((X00Model *)obj)->amount);
        break;
    case 8:
        obj->substate = 0;
        obj->substate3 = 0;
        obj->drawMode = 17;
        *(s16 *)((u8 *)obj + 0xAC) = 0;
        *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)sp_ModelFile)[1] + (u8 *)sp_StageModels[15];
        return 1;
    }
    return 0;
}

#undef SETUP_MODEL_PAIR

/* Run event 0x33 for variant one and advance its parent after the delay. */
void x00_RunEvent33VariantOne(Obj *obj) {
    if (obj->variant == 1) {
        switch (obj->substate2) {
        case 0:
            if (g_ItemUseActive && g_ActiveItemId == 0x33) {
                g_InputLocked = 1;
                g_EventLocked = 1;
                g_HudHidden = 1;
                obj->substate3 = 0;
                obj->substate2++;
            }
            break;
        case 1:
            if (x00_BlendThreeModelPairsOvershoot(obj)) {
                obj->timer = 120;
                obj->substate2++;
            }
            break;
        case 2:
            if (--obj->timer == -1) obj->substate2++;
            break;
        case 3:
            g_ItemUseActive = 0;
            obj->substate++;
            obj->parent->substate++;
            break;
        }
    } else if (obj->variant) {
        obj->substate = obj->parent->substate;
    }
}

/* Move the player toward the object, then lift and settle them into place. */
void x00_MovePlayerTowardObjLift(Obj *obj) {
    Obj *player;
    s16 dx;

    if (!obj->variant) {
        player = &g_Player;
        switch (obj->substate2) {
        case 0:
#ifdef VERSION_JP
            {
                s16 *px = &sp_CameraX;

                if (obj->xRef->h.i < *px) {
                    common_SetHudAnimAndLatch(player, 1, 0);
                    player->active = 6;
                    player->state = 5;
                    player->substate = 101;
                    player->substate2 = 0;
                    player->dirFlags = 1;
                    obj->timer = 32;
                    {
                        s32 tx = *px + 32;

                        obj->velX = ((obj->xRef->h.i - tx) << 8) / 32;
                    }
                    obj->substate2++;
                } else {
                    obj->substate2 = 2;
                }
            }
#else
            dx = obj->xRef->h.i - (s16)(sp_CameraX + 32);
            if (!dx) {
                obj->substate2 = 2;
                break;
            }
            if (dx < 0) player->dirFlags = 1;
            else player->dirFlags = 0;
            common_SetHudAnimAndLatch(player, 1, 0);
            player->active = 6;
            player->state = 5;
            player->substate = 101;
            player->substate2 = 0;
            obj->timer = 32;
            obj->velX = (dx << 8) / 32;
            obj->substate2++;
#endif
            break;
        case 1:
            player->xRef->w += obj->velX << 8;
#ifndef VERSION_JP
            Anim_Tick(player);
#endif
            if (--obj->timer == -1) obj->substate2++;
            break;
        case 2:
            obj->substate2++;
            common_SetHudAnimAndLatch(player, 4, 0);
            player->active = 6;
            player->state = 5;
            player->substate = 101;
            player->substate2 = 0;
#ifdef VERSION_JP
            player->depth = -16;
            player->dirFlags = 0;
            obj->timer = 48;
            obj->velY = 640;
            obj->velX = ((obj->xRef->h.i - sp_CameraX) << 8) / 64;
#else
            player->depth = -16;
            player->dirFlags = 0;
            obj->timer = 48;
            obj->velY = 640;
            obj->velX = 170;
#endif
            obj->velX2 = 0;
            obj->velY2 = 0;
            obj->rotY = 0;
            break;
        case 3:
            player->rot--;
            player->xRef->w += obj->velX << 8;
            player->y.w -= g_CosTable256[(u8)obj->rotY] * obj->velY >> 4;
            obj->rotY += 2;
            if (--obj->timer == -1) obj->substate2++;
            break;
        case 4:
            obj->substate2++;
            common_SetHudAnimAndLatch(player, 13, 0);
            player->xRef->h.i = obj->xRef->h.i;
            player->y.h.i = obj->y.h.i - 8;
            player->xRef2->h.i = obj->xRef2->h.i;
            player->rot = 0;
            obj->timer = 32;
            break;
        case 5:
            if (--obj->timer == -1) {
                obj->substate++;
                obj->substate2 = 0;
                obj->substate3 = 0;
                g_InputLocked = 0;
                g_EventLocked = 0;
                g_HudHidden = 0;
            }
            break;
        }
    } else {
        obj->substate = obj->parent->substate;
        obj->substate2 = obj->parent->substate2;
        obj->substate3 = obj->parent->substate3;
    }
}

/* Move along the ground and transfer the position and angle to the player. */
void x00_MoveGroundTransferPosAngle(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->workA = 384;
        obj->animSelect = 0;
        obj->velX = 0;
        break;
    case 1:
        obj->velX2 = (s16)obj->workA >> 1;
        obj->xRef->w += (s16)obj->workA << 8;
        obj->y.h.i += 2;
        Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 16);
        obj->rotX = (-sp_GroundSlope << 6) & 0xFFF;
        g_PlayerXRef[1] = obj->xRef->h.i;
        g_PlayerY = obj->y.h.i - 8;
        /* A scalar pointer load keeps this read after the player Y store. */
        g_PlayerZRef[1] = (*(Fix32 **)((u8 *)obj + 0x44))->h.i;
#ifndef VERSION_JP
        g_PlayerRotZ = obj->rotX >> 4;
#endif
        break;
    case 2:
        break;
    }
    obj->velX -= obj->velX2;
}

/* Initialize or update a linked model and its child transforms. */
void x00_InitUpdateLinkedModelChild(Obj *obj) {
    Obj *child;
    GteSVec angles;
    GteMatrix *matrix;
    /* Each subtype keeps its own parent local so the task stays in s1.
       Keep the scratch matrix in the second argument register so GCC
       reloads it for each call instead of saving it across calls. */
    register GteMatrix *rotation asm("a1");
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        /* Scalar stores keep the resets ahead of the area check. */
        *(s32 *)((u8 *)obj + 0x84) = 0;
        *(s32 *)((u8 *)obj + 0x88) = 0;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
#ifdef VERSION_JP
        if (obj->variant == 0) {
            *(s32 *)((u8 *)obj + 0xA0) = 0;
        } else if (obj->variant == 1) {
            obj->interactFlag = 0;
        }
#endif
        if (!g_Area) break;
        obj->active = 2;
        ((GteMatrix *)obj->pad48)->t[0] = obj->x.h.i;
        ((GteMatrix *)obj->pad48)->t[1] = obj->y.h.i;
        ((GteMatrix *)obj->pad48)->t[2] = obj->z.h.i;
        switch (obj->variant) {
        case 0:
            for (child = obj->child; child; child = child->child) {
                child->parent = obj;
                child->originX = child->x.w - obj->x.w;
                child->originY = child->y.w - obj->y.w;
                child->originZ = child->z.w - obj->z.w;
            }
            obj->drawMode = 21;
            *(s32 *)((u8 *)obj + 0xA0) = 0;
            matrix = (GteMatrix *)obj->pad48;
            Gte_CopyBaseCameraMatrix(matrix);
            angles.x = obj->rotX;
            angles.y = obj->rotY;
            angles.z = obj->rot;
            RotMatrix(&angles, matrix);
            break;
        case 1: {
            Obj *parent = obj->parent;

            obj->drawMode = 21;
            obj->interactFlag = 0;
            rotation = &sp_WorkMatrix;
            Gte_CopyBaseCameraMatrix(rotation);
            angles.x = obj->originX >> 16;
            angles.y = obj->originY >> 16;
            angles.z = obj->originZ >> 16;
            matrix = (GteMatrix *)obj->pad48;
            rotation = &sp_WorkMatrix;
            MulMatrix0(parent->pad48, rotation, matrix);
            ApplyRotMatrix(&angles, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            break;
        }
        case 2:
        case 3: {
            Obj *parent = obj->parent;

            obj->drawMode = 21;
            rotation = &sp_WorkMatrix;
            Gte_CopyBaseCameraMatrix(rotation);
            rotation = &sp_WorkMatrix;
            RotMatrixX(parent->velX, rotation);
            rotation = &sp_WorkMatrix;
            RotMatrixY(parent->animSelect, rotation);
            angles.x = obj->originX >> 16;
            angles.y = obj->originY >> 16;
            angles.z = obj->originZ >> 16;
            matrix = (GteMatrix *)obj->pad48;
            rotation = &sp_WorkMatrix;
            MulMatrix0(parent->pad48, rotation, matrix);
            ApplyRotMatrix(&angles, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            break;
        }
        case 4:
        case 5: {
            Obj *parent = obj->parent;

            obj->drawMode = 21;
            rotation = &sp_WorkMatrix;
            Gte_CopyBaseCameraMatrix(rotation);
            rotation = &sp_WorkMatrix;
            RotMatrixX(parent->velX, rotation);
            angles.x = obj->originX >> 16;
            angles.y = obj->originY >> 16;
            angles.z = obj->originZ >> 16;
            matrix = (GteMatrix *)obj->pad48;
            rotation = &sp_WorkMatrix;
            MulMatrix0(parent->pad48, rotation, matrix);
            ApplyRotMatrix(&angles, matrix->t);
            matrix->t[0] += parent->x.h.i;
            matrix->t[1] += parent->y.h.i;
            matrix->t[2] += parent->z.h.i;
            obj->x.h.i = matrix->t[0];
            obj->y.h.i = matrix->t[1];
            obj->z.h.i = matrix->t[2];
            break;
        }
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (!g_Area) break;
        switch (obj->substate) {
        case 0:
            x00_RunEvent33VariantOne(obj);
            break;
        case 1:
            x00_MovePlayerTowardObjLift(obj);
            break;
        case 2:
            obj->drawMode = 21;
            switch (obj->variant) {
            case 0:
                x00_MoveGroundTransferPosAngle(obj);
                matrix = (GteMatrix *)obj->pad48;
                Gte_CopyBaseCameraMatrix(matrix);
                angles.x = obj->rotX;
                angles.y = obj->rotY;
                angles.z = obj->rot;
                RotMatrix(&angles, matrix);
                break;
            case 1: {
                Obj *parent = obj->parent;

                rotation = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(rotation);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                matrix = (GteMatrix *)obj->pad48;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
                break;
            }
            case 2:
            case 3: {
                Obj *parent = obj->parent;

                rotation = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(rotation);
                rotation = &sp_WorkMatrix;
                RotMatrixX(parent->velX, rotation);
                rotation = &sp_WorkMatrix;
                RotMatrixY(parent->animSelect, rotation);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                matrix = (GteMatrix *)obj->pad48;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
                break;
            }
            case 4:
            case 5: {
                Obj *parent = obj->parent;

                rotation = &sp_WorkMatrix;
                Gte_CopyBaseCameraMatrix(rotation);
                rotation = &sp_WorkMatrix;
                RotMatrixX(parent->velX, rotation);
                angles.x = obj->originX >> 16;
                angles.y = obj->originY >> 16;
                angles.z = obj->originZ >> 16;
                matrix = (GteMatrix *)obj->pad48;
                rotation = &sp_WorkMatrix;
                MulMatrix0(parent->pad48, rotation, matrix);
                ApplyRotMatrix(&angles, matrix->t);
                matrix->t[0] += parent->x.h.i;
                matrix->t[1] += parent->y.h.i;
                matrix->t[2] += parent->z.h.i;
                obj->x.h.i = matrix->t[0];
                obj->y.h.i = matrix->t[1];
                obj->z.h.i = matrix->t[2];
                break;
            }
            }
            break;
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

typedef struct {
    u8 pad[0xB4];
    Obj *parts[6];
} X00PartController;

Obj *x00_SpawnBlinkSpriteEffect(u8 variant, s32 x, s32 y, s32 z);
void x00_EnterState2OnSix(X00PartController *controller);

/* Spawn five parts, trigger them together and wait before restarting. */
void x00_SpawnFivePartsTriggerTogether(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->hitFlag == 1) {
            X00PartController *controller = (X00PartController *)obj;

            controller->parts[0] = x00_SpawnBlinkSpriteEffect(5, 2680, -1240, 370);
            controller->parts[1] = x00_SpawnBlinkSpriteEffect(0, 2696, -1240, 370);
            controller->parts[2] = x00_SpawnBlinkSpriteEffect(0, 2712, -1240, 370);
            controller->parts[3] = x00_SpawnBlinkSpriteEffect(0, 2728, -1240, 370);
            controller->parts[4] = x00_SpawnBlinkSpriteEffect(0, 2744, -1240, 370);
            controller->parts[5] = controller->parts[4];
            obj->timer2 = 120;
            obj->substate2++;
        }
        break;
    case 1:
        if (--obj->timer2 == -1) {
            x00_EnterState2OnSix((X00PartController *)obj);
            obj->timer2 = 30;
            obj->substate2++;
        }
        break;
    case 2:
        if (--obj->timer2 == -1) obj->substate2 = 0;
        break;
    }
}

extern u8 x00_waterPrimColors[][8][12];

/* Initialize or cycle the four vertex colors of each model primitive. */
void x00_CycleVertexColors(Obj *obj) {
    s16 group;
    s16 index;
    u8 *data = ((X00Model *)obj)->source;
    s16 count;

    data += 0x1C;
    count = *(s16 *)data;

    data += 4;
#ifdef VERSION_JP
    switch (obj->substate2) {
    case 0: {
        u8 *prim;
        u8 *p2;

        obj->substate2++;
        obj->interactFlag = 0;
        obj->timer = 0;
        prim = data;
        p2 = data;
        do {
            group = (32 - count) >> 3;
            index = (32 - count) & 7;
            p2[80] = 0;
            p2[81] = 0;
            p2[82] = 0;
            prim[0] = x00_waterPrimColors[group][index][0];
            prim[1] = x00_waterPrimColors[group][index][1];
            prim[2] = x00_waterPrimColors[group][index][2];
            prim[4] = x00_waterPrimColors[group][index][3];
            prim[5] = x00_waterPrimColors[group][index][4];
            prim[6] = x00_waterPrimColors[group][index][5];
            prim[8] = x00_waterPrimColors[group][index][6];
            prim[9] = x00_waterPrimColors[group][index][7];
            prim[10] = x00_waterPrimColors[group][index][8];
            prim[12] = x00_waterPrimColors[group][index][9];
            prim[13] = x00_waterPrimColors[group][index][10];
            prim[14] = x00_waterPrimColors[group][index][11];
            *(s16 *)(p2 + 0x16) = index;
            p2 += 0x54;
            prim += 0x54;
        } while (--count);
        break;
    }
    case 1: {
        u8 *prim = data;
        u8 *p2 = data;

        do {
            group = (32 - count) >> 3;
            *(s16 *)(p2 + 0x16) = (*(s16 *)(p2 + 0x16) + 1) & 7;
            prim[0] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][0];
            prim[1] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][1];
            prim[2] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][2];
            prim[4] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][3];
            prim[5] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][4];
            prim[6] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][5];
            prim[8] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][6];
            prim[9] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][7];
            prim[10] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][8];
            prim[12] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][9];
            prim[13] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][10];
            prim[14] = x00_waterPrimColors[group][*(s16 *)(p2 + 0x16)][11];
            p2 += 0x54;
            prim += 0x54;
        } while (--count);
        break;
    }
    }
#else
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        obj->interactFlag = 0;
        obj->timer = 0;
        do {
            group = (32 - count) >> 3;
            index = (32 - count) & 7;
            data[80] = 0;
            data[81] = 0;
            data[82] = 0;
            data[0] = x00_waterPrimColors[group][index][0];
            data[1] = x00_waterPrimColors[group][index][1];
            data[2] = x00_waterPrimColors[group][index][2];
            data[4] = x00_waterPrimColors[group][index][3];
            data[5] = x00_waterPrimColors[group][index][4];
            data[6] = x00_waterPrimColors[group][index][5];
            data[8] = x00_waterPrimColors[group][index][6];
            data[9] = x00_waterPrimColors[group][index][7];
            data[10] = x00_waterPrimColors[group][index][8];
            data[12] = x00_waterPrimColors[group][index][9];
            data[13] = x00_waterPrimColors[group][index][10];
            data[14] = x00_waterPrimColors[group][index][11];
            *(s16 *)(data + 0x36) = index;
            data += 0x54;
        } while (--count);
        break;
    case 1:
        do {
            group = (32 - count) >> 3;
            *(s16 *)(data + 0x36) = (*(s16 *)(data + 0x36) + 1) & 7;
            data[0] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][0];
            data[1] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][1];
            data[2] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][2];
            data[4] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][3];
            data[5] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][4];
            data[6] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][5];
            data[8] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][6];
            data[9] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][7];
            data[10] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][8];
            data[12] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][9];
            data[13] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][10];
            data[14] = x00_waterPrimColors[group][*(s16 *)(data + 0x36)][11];
            data += 0x54;
        } while (--count);
        break;
    }
#endif
}

extern s8 x00_childOffsetX[], x00_childOffsetY[];

/* Advance the rotation and spawn an offset sprite every eight updates. */
void x00_AdvanceRotSpawnOffsetSprite(Obj *obj) {
    Obj *child;
    s32 index;

    if (!(++obj->timer & 7)) x00_CycleVertexColors(obj);
    obj->rotY = (obj->rotY + 24) & 0xFFF;
    if (!(++obj->timer2 & 7)) {
        child = Actor_AllocEffect();
        if (child) {
            child->active = 1;
            child->type = OBJ_EFFECT_RANDOM_BURST;
            child->subtype = 1;
            child->variant = (sp_LoopIdx + *(u8 *)&sp_FrameCount) & 3;
            index = ((u32)obj->rotY >> 8) & 0x1FE;
            child->xRef->w = obj->xRef->w + (x00_childOffsetX[index] << 16);
            child->y.w = obj->y.w + (x00_childOffsetY[index] << 16);
            child->xRef2->w = obj->xRef2->w - (16 << 16);
        }
    }
}

extern u8 x00_dropItemDesc[];

/* Delay the pair of offset effects, then blink before release. */
void x00_DelayPairOffsetEffectsBlink(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->animSelect = 60;
        obj->substate++;
        break;
    case 1:
        if (--obj->animSelect == 0xFFFF) obj->substate++;
        break;
    case 2:
        obj->animSelect = 120;
        obj->substate++;
        break;
    case 3:
        if (!obj->variant) {
            if (obj->animSelect == 120) {
                Obj_SpawnClass4Kind9(x00_dropItemDesc, (s16 *)&obj->x, 32, -1024, (u8 *)obj);
            } else if (obj->animSelect == 90) {
                Obj_SpawnClass4Kind9(x00_dropItemDesc, (s16 *)&obj->x, -32, -1024, (u8 *)obj);
            }
        }
        if (--obj->animSelect == 0xFFFF) {
            obj->animSelect = 90;
            obj->substate++;
        }
        break;
    case 4:
        if (!((obj->animSelect >> 1) & 1)) obj->inView = 0;
        if (--obj->animSelect == 0xFFFF) obj->state = 3;
        break;
    }
}

/* Control the part sequence and keep the rotating child in the parent's state. */
void x00_CtrlPartSeqRotChild(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->drawMode = 19;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->timer = 0;
        obj->timer2 = 0;
        obj->animIndex = 0xA00;
        obj->animStartFrame = 0xA00;
        obj->limitX = 0xA00;
        obj->hitFlag = 0;
        if (obj->variant == 0) {
            obj->boxHalfW = 12;
            obj->boxW = 24;
            obj->boxHalfH = 12;
            obj->boxH = 24;
        } else {
            obj->active = 2;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->variant == 0) {
            x00_SpawnFivePartsTriggerTogether(obj);
            switch (obj->substate) {
            case 0:
                if (obj->hitFlag == 1) obj->substate++;
                break;
            case 1:
                if ((u32)g_AdventurePoints < 50000) {
                    Audio_StartUncachedEntry(16, 0, 0);
                    obj->substate--;
                } else {
                    Audio_InvalidateAndRestart(16, 0);
                    obj->state = 2;
                    obj->substate = 0;
                    if (!obj->variant) x00_EnterState2OnSix((X00PartController *)obj);
                }
                break;
            }
            obj->hitFlag = 0;
        } else {
            x00_AdvanceRotSpawnOffsetSprite(obj);
            obj->state = obj->parent->state;
        }
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        if (obj->variant) x00_AdvanceRotSpawnOffsetSprite(obj);
        x00_DelayPairOffsetEffectsBlink(obj);
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Spawn a type 0x44 object at the supplied integer coordinates. */
Obj *x00_SpawnBlinkSpriteEffect(u8 variant, s32 x, s32 y, s32 z) {
    Obj *obj = Actor_AllocEffect();

    if (obj != NULL) {
        obj->active = 1;
        obj->variant = variant;
        obj->type = OBJ_EFFECT_BLINK_SPRITE;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
    return obj;
}

/* Enter state 2 on the six objects referenced by the controller. */
void x00_EnterState2OnSix(X00PartController *controller) {
    controller->parts[0]->state = 2;
    controller->parts[1]->state = 2;
    controller->parts[2]->state = 2;
    controller->parts[3]->state = 2;
    controller->parts[4]->state = 2;
    controller->parts[5]->state = 2;
}

/* Spawn six parts along Z and trigger them when the contact changes. */
void x00_SpawnSixPartsZTrigger(Obj *obj) {
    Obj *part;
    /* Keep the common byte value live across all six allocations. */
    u8 active;
    X00PartController *controller = (X00PartController *)obj;

    switch (obj->substate2) {
    case 0:
        if (obj->hitFlag == 1 && g_PlayerAreaFlag == 1) {
            part = Actor_AllocEffect();
            active = 1;
            if (part != NULL) {
                part->active = active;
                part->variant = active;
                part->type = OBJ_EFFECT_BLINK_SPRITE;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 158 << 16;
            }
            controller->parts[0] = part;
            part = Actor_AllocEffect();
            if (part != NULL) {
                part->active = active;
                part->variant = 0;
                part->type = OBJ_EFFECT_BLINK_SPRITE;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 174 << 16;
            }
            controller->parts[1] = part;
            part = Actor_AllocEffect();
            if (part != NULL) {
                part->active = active;
                part->variant = 0;
                part->type = OBJ_EFFECT_BLINK_SPRITE;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 190 << 16;
            }
            controller->parts[2] = part;
            part = Actor_AllocEffect();
            if (part != NULL) {
                part->active = active;
                part->variant = 0;
                part->type = OBJ_EFFECT_BLINK_SPRITE;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 206 << 16;
            }
            controller->parts[3] = part;
            part = Actor_AllocEffect();
            if (part != NULL) {
                part->active = active;
                part->variant = 0;
                part->type = OBJ_EFFECT_BLINK_SPRITE;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 222 << 16;
            }
            controller->parts[4] = part;
            part = Actor_AllocEffect();
            if (part != NULL) {
                part->active = active;
                part->variant = 0;
                part->type = OBJ_EFFECT_BLINK_SPRITE;
                part->x.w = 2620 << 16;
                part->y.w = (u32)-350 << 16;
                part->z.w = 238 << 16;
            }
            controller->parts[5] = part;
            obj->substate2++;
        }
        break;
    case 1:
        if (obj->hitFlag == 1) {
            if (g_PlayerAreaFlag == 1) break;
            controller->parts[0]->state = 2;
            controller->parts[1]->state = 2;
            controller->parts[2]->state = 2;
            controller->parts[3]->state = 2;
            controller->parts[4]->state = 2;
            controller->parts[5]->state = 2;
            obj->timer2 = 30;
            obj->substate2++;
        }
        controller->parts[0]->state = 2;
        controller->parts[1]->state = 2;
        controller->parts[2]->state = 2;
        controller->parts[3]->state = 2;
        controller->parts[4]->state = 2;
        controller->parts[5]->state = 2;
        obj->timer2 = 30;
        obj->substate2++;
        break;
    case 2:
        if (--obj->timer2 == -1) obj->substate2++;
        /* fall through */
    case 3:
        if (obj->hitFlag != 1 || g_PlayerAreaFlag != 1) obj->substate2 = 0;
        break;
    }
}
