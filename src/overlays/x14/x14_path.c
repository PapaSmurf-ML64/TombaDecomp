#include "common.h"
#include "gte_macros.h"

#ifndef VERSION_JP
void x14_FollowParentSpinTriEdge(Obj *);
void x14_ExtendFourVtxThreeTimes(Obj *);
void x14_RetractFourVtxTwiceRot(Obj *);
void x14_InitRotTriMoveVtx(Obj *);
void x14_OffsetFallingModelSpinLeaves(Obj *);

/* Dispatch the effect variant and emit paired or periodic children. */
void x14_DispatchEffectVariantEmitPaired(Obj *obj) {
    u8 state = obj->state;
    Obj *child;
    s32 i;

    switch (state) {
    case 0:
        obj->state = state + 1;
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
            x14_FollowParentSpinTriEdge(obj);
            break;
        case 1:
            x14_ExtendFourVtxThreeTimes(obj);
            break;
        case 2:
            x14_RetractFourVtxTwiceRot(obj);
            break;
        case 3:
            if (--obj->timer == -1) {
                obj->state = 3;
            }
            for (i = 0; i < 2; i++) {
                child = Actor_AllocEffect();
                if (child != NULL) {
                    child->active = 1;
                    child->type = OBJ_EFFECT_BOSS_PAIRED_BURST;
                    child->subtype = 4;
                    child->variant = obj->timer;
                    child->drawMode = 20;
                    child->xRef->h.i = obj->xRef->h.i;
                    child->y.h.i = obj->y.h.i;
                    child->xRef2->h.i = obj->xRef2->h.i;
                }
            }
            break;
        case 4:
            x14_InitRotTriMoveVtx(obj);
            break;
        case 5: {
            u8 substate = obj->substate;
            switch (substate) {
            case 0:
                obj->substate = substate + 1;
                obj->timer = 0;
                break;
            case 1:
                if (!(sp_FrameCount & 3)) {
                    child = Actor_AllocEffect();
                    if (child != NULL) {
                        child->active = 1;
                        child->type = OBJ_EFFECT_BOSS_PAIRED_BURST;
                        child->subtype = 6;
                        child->drawMode = 22;
                        child->variant = obj->timer;
                        child->xRef->h.i = obj->xRef->h.i;
                        child->y.h.i = obj->y.h.i;
                        child->xRef2->h.i = obj->xRef2->h.i;
                        obj->timer++;
                    }
                }
                break;
            }
            break;
        }
        case 6:
            x14_OffsetFallingModelSpinLeaves(obj);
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

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} X14PolyG3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} X14PolyG4;

/* Transform and submit a semi-transparent Gouraud triangle and its draw mode. */
void x14_XformSubmitSemiTransparentGouraud(Obj *obj) {
    GteMatrix *rotMat;
    GteMatrix *mat;
    GteSVec *pos;
    X14PolyG3 *poly;
    void *mode;

    rotMat = &sp_WorkMatrix2;
    Gte_CopyBaseCameraMatrix(rotMat);
    RotMatrixZ(obj->rot, rotMat);
    RotMatrixX(obj->rotX, rotMat);
    RotMatrixY(obj->rotY, rotMat);
    pos = &sp_GteVecOut;
    pos->x = obj->x.h.i;
    sp_GteVecOut.y = obj->y.h.i;
    sp_GteVecOut.z = obj->z.h.i;
    mat = &sp_WorkMatrix;
    MulMatrix0(&sp_ViewCam.mat, rotMat, mat);
    ApplyRotMatrix(pos, mat->t);
    mat->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetRotMatrix(mat);
    SetTransMatrix(mat);

    poly = (X14PolyG3 *)sp_NextPrim;
    poly->code = 0x33;
    if (obj->subtype == 0) {
        u8 c;

        poly->b0 = 0;
        poly->g0 = 0;
        poly->r0 = 0;
        poly->b1 = 0;
        poly->g1 = 0;
        poly->r1 = 0;
        c = *(u8 *)&obj->originX;
        poly->b2 = c;
        poly->g2 = c;
        poly->r2 = c;
    } else if (obj->subtype == 4) {
        switch (*(s16 *)&obj->actionId) {
        case 0: {
            u16 c0 = obj->animIndex;
            u16 c1;
            u16 c2;
            u8 q;

            poly->b0 = c0;
            q = (u8)c0 / 3U;
            poly->g0 = q;
            poly->r0 = q;
            c1 = obj->animStartFrame;
            poly->b1 = c1;
            q = (u8)c1 / 3U;
            poly->g1 = q;
            poly->r1 = q;
            c2 = obj->limitX;
            poly->b2 = c2;
            q = (u8)c2 / 3U;
            poly->g2 = q;
            poly->r2 = q;
            break;
        }
        case 1: {
            u16 c0 = obj->animIndex;
            u16 c1;
            u16 c2;

            poly->b0 = c0;
            poly->g0 = c0;
            poly->r0 = c0;
            c1 = obj->animStartFrame;
            poly->b1 = c1;
            poly->g1 = c1;
            poly->r1 = c1;
            c2 = obj->limitX;
            poly->b2 = c2;
            poly->g2 = c2;
            poly->r2 = c2;
            break;
        }
        case 2: {
            u8 c0 = *(u8 *)&obj->animIndex;
            u8 c1;
            u8 c2;

            poly->b0 = 0;
            poly->g0 = c0;
            poly->r0 = c0;
            c1 = *(u8 *)&obj->animStartFrame;
            poly->b1 = 0;
            poly->g1 = c1;
            poly->r1 = c1;
            c2 = *(u8 *)&obj->limitX;
            poly->b2 = 0;
            poly->g2 = c2;
            poly->r2 = c2;
            break;
        }
        }
    }

    gte_ldv3(&obj->animSelect, obj->padBC, &obj->clut2);
    gte_rtpt();
    gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
    gte_avsz3();
    gte_stotz(&sp_ProjXY);

    if (obj->fixedDepth != 0) {
        Gfx_AddPrimAtZ(&poly->tag, sp_CurFrameBuffer + 0x10, sp_ProjXY, obj->depth, 0x06000000);
    } else {
        Gfx_AddPrimAtOffsetZ(&poly->tag, sp_CurFrameBuffer + 0x10, sp_ProjXY, obj->depth, 0x06000000);
    }
    sp_NextPrim += sizeof(*poly);
    mode = sp_NextPrim;
#ifdef VERSION_EU
    SetDrawMode(mode, 0, 0, 0x20, NULL);
#else
    SetDrawMode(mode, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x80 : 0x20, NULL);
#endif
    if (obj->fixedDepth != 0) {
        AddPrim(sp_CurFrameBuffer + (obj->depth * 4 + 0x10), mode);
    } else {
        AddPrim(sp_CurFrameBuffer + (sp_ProjXY * 4 + 0x10) + obj->depth * 4, mode);
    }
    sp_NextPrim += 0xC;
}

/* Transform and submit a semi-transparent Gouraud quad and its draw mode. */
void x14_XformSubmitSemiTransparentGouraud2(Obj *obj) {
    GteMatrix *rotMat;
    GteMatrix *mat;
    GteSVec *pos;
    X14PolyG4 *poly;
    void *mode;
    u16 c0, c1, c2, c3;
    u8 q;
    void *v3;

    rotMat = &sp_WorkMatrix2;
    Gte_CopyBaseCameraMatrix(rotMat);
    RotMatrixZ(obj->rot, rotMat);
    RotMatrixX(obj->rotX, rotMat);
    RotMatrixY(obj->rotY, rotMat);
    pos = &sp_GteVecOut;
    pos->x = obj->x.h.i;
    sp_GteVecOut.y = obj->y.h.i;
    sp_GteVecOut.z = obj->z.h.i;
    mat = &sp_WorkMatrix;
    MulMatrix0(&sp_ViewCam.mat, rotMat, mat);
    ApplyRotMatrix(pos, mat->t);
    mat->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetRotMatrix(mat);
    SetTransMatrix(mat);

    poly = (X14PolyG4 *)sp_NextPrim;
    poly->code = 0x3B;
    c0 = obj->animIndex;
    poly->b0 = c0;
    q = (u8)c0 / 3U;
    poly->g0 = q;
    poly->r0 = q;
    c1 = obj->animStartFrame;
    poly->b1 = c1;
    q = (u8)c1 / 3U;
    poly->g1 = q;
    poly->r1 = q;
    c2 = obj->limitX;
    poly->b2 = c2;
    q = (u8)c2 / 3U;
    poly->g2 = q;
    poly->r2 = q;
    c3 = obj->limitY;
    poly->b3 = c3;
    q = (u8)c3 / 3U;
    poly->g3 = q;
    poly->r3 = q;

    v3 = &obj->auxParamB;
    gte_ldv3(&obj->animSelect, obj->padBC, &obj->clut2);
    gte_rtpt();
    gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
    gte_ldv0(v3);
    gte_rtps();
    gte_avsz4();
    gte_stotz(&sp_ProjXY);
    gte_stsxy(&poly->x3);

    Gfx_AddPrimAtOffsetZ(&poly->tag, sp_CurFrameBuffer + 0x10, sp_ProjXY, obj->depth, 0x08000000);
    sp_NextPrim += sizeof(*poly);
    mode = sp_NextPrim;
#ifdef VERSION_EU
    SetDrawMode(mode, 0, 0, 0x20, NULL);
#else
    SetDrawMode(mode, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x80 : 0x20, NULL);
#endif
    AddPrim(sp_CurFrameBuffer + (sp_ProjXY * 4 + 0x10) + obj->depth * 4, mode);
    sp_NextPrim += 0xC;
}
#endif

extern s32 g_PopupEffectActive;

/* Spin at constant speed, then reverse direction over a timed cycle. */
void x14_SpinConstantSpeedRevDir(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        obj->timer = 600;
        obj->velX = 0x1800;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->velX2 = -64;
        obj->dirFlags = 0;
        g_PopupEffectActive = (s32)obj;
        break;
    case 1:
        obj->rot = (obj->rot - (obj->velX >> 8)) & 0xFFF;
        if (--obj->timer == -1) {
            obj->substate2++;
            obj->dirFlags = 1 - obj->dirFlags;
        }
        break;
    case 2:
        obj->rot = (obj->rot - (obj->velX >> 8)) & 0xFFF;
        obj->velX += obj->velX2;
        if (obj->velX <= -0x1800 || obj->velX >= 0x1800) {
            obj->timer = 600;
            obj->substate2--;
            obj->velX2 *= -1;
        }
        break;
    }
}

extern s16 x14_variantRot[];

/* Rotate through half a turn when the parent changes direction. */
void x14_RotHalfTurnParentChanges(Obj *obj) {
    u8 state = obj->substate2;

    switch (state) {
    case 0:
        obj->substate2 = state + 1;
        obj->rot = x14_variantRot[obj->variant];
        break;
    case 1:
        if (obj->parent->velX == 0) {
            obj->dirFlags = obj->parent->dirFlags;
            if (obj->dirFlags) {
                obj->substate2 = 2;
                obj->velY = 0;
                obj->velY2 = 64;
            } else {
                obj->substate2 = 3;
                obj->velY = 0;
                obj->velY2 = -64;
            }
        }
        break;
    case 2:
        obj->velY += obj->velY2;
        obj->rotX += obj->velY >> 8;
        if (obj->rotX >= 0x800) {
            obj->rotX = 0x800;
            obj->substate2 = 1;
        }
        break;
    case 3:
        obj->velY += obj->velY2;
        obj->rotX += obj->velY >> 8;
        if (obj->rotX <= 0) {
            obj->rotX = 0;
            obj->substate2 = 1;
        }
        break;
    }
}

extern s8 x14_childOriginX[], x14_childOriginY[];

/* Spawn four linked parts, then rotate the parent and transform each part. */
void x14_SpawnFourLinkedPartsRot(Obj *obj) {
    u8 state = obj->state;
    s16 i;
    Obj *child, *parent;
    GteSVec vector;
    s32 *pos;
    /* Load the model base separately for the offset lookup and pointer sum. */
    u8 *volatile *models;
    /* Reload the scratch address into each argument register instead of saving it across calls. */
    register GteMatrix *matrix __asm__("a1");
    register GteMatrix *init __asm__("a0");

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->active = 2;
        if (obj->subtype) break;
        i = 0;
        models = &sp_ModelFile;
        for (; i < 4; i++) {
            child = Actor_AllocProp();
            if (child != NULL) {
                child->active = 2;
                child->type = OBJ_PROP_X14_FOUR_ROT_PARTS;
                child->subtype = 1;
                child->variant = i;
                child->drawMode = 21;
                child->originX = x14_childOriginX[i * 2] * 65536;
                child->originY = x14_childOriginY[i * 2] * 65536;
                child->originZ = 0;
                child->xRef->w = obj->xRef->w + child->originX;
                child->y.w = obj->y.w + child->originY;
                child->xRef2->w = obj->xRef2->w + child->originZ;
                *(u8 **)((u8 *)child + 0xA0) = *(u32 *)(*models + 48) + *models;
                child->interactFlag = 0;
                child->parent = obj;
                child->child = NULL;
            }
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->subtype == 0) {
            x14_SpinConstantSpeedRevDir(obj);
            Gte_CopyBaseCameraMatrix(obj->pad48);
            vector.x = obj->rotX;
            vector.y = obj->rotY;
            vector.z = obj->rot;
            RotMatrix(&vector, obj->pad48);
        } else {
            x14_RotHalfTurnParentChanges(obj);
            parent = obj->parent;
            init = &sp_WorkMatrix;
            Gte_CopyBaseCameraMatrix(init);
            matrix = &sp_WorkMatrix;
            RotMatrixX(obj->rotX, matrix);
            matrix = &sp_WorkMatrix;
            RotMatrixZ(obj->rot, matrix);
            vector.x = obj->originX >> 16;
            vector.y = obj->originY >> 16;
            vector.z = obj->originZ >> 16;
            matrix = &sp_WorkMatrix;
            MulMatrix0(parent->pad48, matrix, obj->pad48);
            pos = ((GteMatrix *)obj->pad48)->t;
            ApplyRotMatrix(&vector, pos);
            pos[0] += parent->x.h.i;
            pos[1] += parent->y.h.i;
            pos[2] += parent->z.h.i;
            obj->x.h.i = pos[0];
            obj->y.h.i = pos[1];
            obj->z.h.i = pos[2];
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}


/* Initialize, update, or release the object according to its state. */
void x14_InitUpdateReleaseObjState(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->active = 2;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
