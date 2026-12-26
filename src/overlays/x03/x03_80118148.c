#include "common.h"

/* Choose a path and start the sprite just left of the view. */
void x03_PathSelect(Obj *obj) {
    s16 *top = (s16 *)&sp_ViewBottom;

    obj->x.w = (sp_ViewLeft - 16) * 65536;
    if (*top >= -259) {
        obj->subtype = Rand() & 3;
        obj->y.w = (-340 - (Rand() & 15) * 14) * 65536;
        if (obj->subtype == 3 || !obj->subtype) {
            obj->subtype = 4;
        }
    } else {
        obj->subtype = Rand() & 7;
        obj->y.w = (*top - (Rand() & 15) * 14) * 65536;
    }
    switch (obj->subtype) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        obj->fixedDepth = 1;
        obj->depth = 4;
        obj->z.w = 0;
        break;
    case 5:
    case 6:
        obj->fixedDepth = 0;
        obj->depth = 0;
        obj->z.w = 45 * 65536;
        break;
    case 7:
        obj->fixedDepth = 0;
        obj->depth = 0;
        obj->z.w = 90 * 65536;
        break;
    }
}

extern void *x03_variantAnimsA[];

/* Move a sprite along its chosen path and restart it when it leaves view. */
void x03_PathMove(Obj *obj) {
    switch (obj->state) {
    case 0:
#ifdef VERSION_JP
        if (g_Area >= 4) {
#else
        if (g_EvilPigsDefeated & 2) {
#endif
            obj->state = 3;
            break;
        }
        obj->state++;
        obj->tpage = 8;
        obj->renderFlags = 128;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x03_variantAnimsA[obj->variant];
        obj->scale = 0x1400;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            obj->substate++;
            x03_PathSelect(obj);
            break;
        case 1:
            switch (obj->subtype) {
            case 0:
            case 2:
                obj->x.w += 24 * 65536;
                break;
            case 1:
            case 4:
                obj->x.w += 22 * 65536;
                obj->y.w -= 8 * 65536;
                break;
            case 3:
                obj->x.w += 22 * 65536;
                obj->y.w += 6 * 65536;
                break;
            case 5:
            case 6:
                obj->x.w += 15 * 65536;
                break;
            case 7:
                obj->x.w += 10 * 65536;
                break;
            }
            if (!Obj_DispatchIfVisible(obj)) {
                obj->substate = 0;
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x03_indexedAnims[];

/* Initialize the subtype animation, update the sprite, or release it. */
void x03_InitSubtypeAnimUpdateSprite(u8 *obj) {
    u8 state = obj[4];
    u8 index;
    u32 model;

    switch (state) {
    case 0:
        obj[4] = state + 1;
        *(s16 *)(obj + 0x1E) = 9;
        index = obj[0xC];
        obj[0xD] = 0;
        model = *(u32 *)0x1F8002D4;
        *(u32 *)(obj + 0x3C) = model;
        *(void **)(obj + 0x24) = x03_indexedAnims[index];
        Anim_ReloadCountdown((Obj *)obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

typedef struct {
    s16 x, y, z, pad;
} SpriteVertex;

extern s16 x03_quadVerts[];

/* Drift quickly across the view and restart from the left edge. */
void x03_DriftQuicklyViewRestartLeft(Obj *obj) {
    s32 offset;

    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->xRef2->h.i -= obj->subtype * 4;
        break;
    case 1:
        obj->substate++;
        obj->velX2 = 768;
        obj->timer = 120;
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);
            s16 y;

            vertices[0].x = x03_quadVerts[0];
            vertices[0].y = x03_quadVerts[1];
            vertices[0].z = 0;
            vertices[1].x = x03_quadVerts[2];
            vertices[1].y = x03_quadVerts[3];
            vertices[1].z = 0;
            vertices[2].x = x03_quadVerts[4];
            vertices[2].y = x03_quadVerts[5];
            vertices[2].z = 0;
            vertices[3].x = x03_quadVerts[6];
            /* Keep the last depth store between the y load and store. */
            y = x03_quadVerts[7];
            *(volatile s16 *)&vertices[3].z = 0;
            *(volatile s16 *)&vertices[3].y = y;
        }
        obj->x.w = (sp_ViewLeft - 160) * 65536;
        offset = (Rand() & 7) * 24 + 16;
        obj->y.w = (*(s16 *)&sp_ViewBottom - offset) * 65536;
        obj->velX = obj->subtype * 128;
        break;
    case 2:
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);

            Fix32 *x = obj->xRef;
            /* Keep speed in v0 and finish the position load before scaling it. */
            register s32 speed asm("v0") = obj->velX;
            s32 pos;
            do { pos = x->w; } while (0);
            speed *= 256;
            pos += (6 * 65536);
            x->w = pos + speed;
            obj->y.w += -32768;
            if (obj->timer) {
                /* Reload the timer, then read the speed separately for each vertex. */
                u16 timer = *(volatile u16 *)&obj->timer - 1;

                vertices[0].x += *(volatile s16 *)&obj->velX2 >> 8;
                vertices[1].x += *(volatile s16 *)&obj->velX2 >> 8;
                obj->timer = timer;
            }
            if (obj->xRef->h.i + vertices[2].x > sp_ViewLeft + 360) {
                obj->substate = 1;
            }
        }
        break;
    }
}

/* Drift more slowly and choose the starting height according to area. */
void x03_DriftSlowlyChooseStartingHeight(Obj *obj) {
    s32 offset;

    switch (obj->substate) {
    case 0:
        obj->substate = 2;
        obj->velX2 = 256;
        obj->timer = 360;
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);
            s16 y;

            vertices[0].x = x03_quadVerts[0];
            vertices[0].y = x03_quadVerts[1];
            vertices[0].z = 0;
            vertices[1].x = x03_quadVerts[2];
            vertices[1].y = x03_quadVerts[3];
            vertices[1].z = 0;
            vertices[2].x = x03_quadVerts[4];
            vertices[2].y = x03_quadVerts[5];
            vertices[2].z = 0;
            vertices[3].x = x03_quadVerts[6];
            /* Keep the last depth store between the y load and store. */
            y = x03_quadVerts[7];
            *(volatile s16 *)&vertices[3].z = 0;
            *(volatile s16 *)&vertices[3].y = y;
        }
        obj->x.w = (sp_ViewLeft + obj->subtype * 52) * 65536;
        if (g_Area == 3) {
            obj->y.w = (-626 - (Rand() & 15) * 42) * 65536;
        } else {
            offset = (Rand() & 7) * 32 + 96;
            obj->y.w = (*(s16 *)&sp_ViewBottom - offset) * 65536;
        }
        obj->velX = obj->subtype * 24;
        break;
    case 1:
        obj->substate++;
        obj->velX2 = 256;
        obj->timer = 360;
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);
            s16 y;

            vertices[0].x = x03_quadVerts[0];
            vertices[0].y = x03_quadVerts[1];
            vertices[0].z = 0;
            vertices[1].x = x03_quadVerts[2];
            vertices[1].y = x03_quadVerts[3];
            vertices[1].z = 0;
            vertices[2].x = x03_quadVerts[4];
            vertices[2].y = x03_quadVerts[5];
            vertices[2].z = 0;
            vertices[3].x = x03_quadVerts[6];
            /* Keep the last depth store between the y load and store. */
            y = x03_quadVerts[7];
            *(volatile s16 *)&vertices[3].z = 0;
            *(volatile s16 *)&vertices[3].y = y;
        }
        obj->x.w = (sp_ViewLeft - 160) * 65536;
        if (g_GameState.area == 3) {
            obj->y.w = (-626 - (Rand() & 15) * 42) * 65536;
        } else {
            offset = (Rand() & 7) * 32 + 24;
            obj->y.w = (*(s16 *)&sp_ViewBottom - offset) * 65536;
        }
        obj->velX = obj->subtype * 24;
        break;
    case 2:
        {
            SpriteVertex *vertices = (SpriteVertex *)((u8 *)obj + 0xB4);

            Fix32 *x = obj->xRef;
            /* Keep speed in v0 and finish the position load before scaling it. */
            register s32 speed asm("v0") = obj->velX;
            s32 pos;
            do { pos = x->w; } while (0);
            speed *= 256;
            pos += 65536;
            x->w = pos + speed;
            obj->y.w += -4096;
            if (obj->timer) {
                /* Reload the timer, then read the speed separately for each vertex. */
                u16 timer = *(volatile u16 *)&obj->timer - 1;

                vertices[0].x += *(volatile s16 *)&obj->velX2 >> 8;
                vertices[1].x += *(volatile s16 *)&obj->velX2 >> 8;
                obj->timer = timer;
            }
            if (obj->xRef->h.i + vertices[2].x > sp_ViewLeft + 620) {
                obj->substate = 1;
            }
        }
        break;
    }
}

extern void *x03_variantAnimsB[];

/* Set the palette and depth, then choose the drift pattern by area. */
void x03_SetPalDepthChooseDrift(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->renderFlags = 129;
        if (g_Area == 3) {
            obj->tpage = 8;
            obj->clut = 0x780C;
        } else {
            obj->tpage = 9;
            obj->clut = 0x780B;
        }
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x03_variantAnimsB[obj->variant];
        obj->xRef2->h.i -= obj->subtype * 4;
        break;
    case 1:
        obj->inView = 1;
        ObjList3_Push(obj);
        if (g_Area != 3 && g_Area < 4) {
            x03_DriftQuicklyViewRestartLeft(obj);
        } else {
            x03_DriftSlowlyChooseStartingHeight(obj);
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x03_linkAnimA[];

/* Set up and update the sprite while its event flag allows it. */
void x03_SetUpUpdateSpriteEvent(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        if (g_EvilPigsDefeated & 4) {
            obj->state = 3;
        } else {
            u32 model;
            void *animation;

            obj->state = state + 1;
            obj->tpage = 14;
            obj->renderFlags = 0x81;
            obj->clut = 0x7C0E;
            model = sp_StageSpriteModels[0];
            animation = x03_linkAnimA[0];
            obj->model = model;
            obj->anim = animation;
            Anim_ReloadCountdown(obj);
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

extern void *x03_variantAnims[];

/* Animate the sprite or pulse its scale and height on independent timers. */
void x03_AnimSpritePulseScaleHeight(Obj *obj) {
    switch (obj->state) {
    case 0:
#ifdef VERSION_JP
        obj->state++;
        obj->tpage = 13;
        obj->renderFlags = 128;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x03_variantAnims[obj->variant];
        Anim_ReloadCountdown(obj);
        obj->scale = 0x2000;
        break;
    case 1:
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        break;
#else
        if (!(g_EvilPigsDefeated & 4)) {
            obj->state = 3;
            break;
        }
        obj->state++;
        if (!obj->variant) {
            obj->renderFlags = 128;
            obj->tpage = 8;
            obj->scale = 0x2000;
        } else {
            obj->renderFlags = 129;
            obj->clut = 0x7811;
            obj->tpage = 9;
            obj->scale = 0x1800;
        }
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x03_variantAnims[obj->variant];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        switch (obj->variant) {
        case 0:
            obj->inView = 1;
            ObjList3_Push(obj);
            switch (obj->substate) {
            case 0:
                obj->substate++;
                obj->timer = 48;
                break;
            case 1:
                if (--obj->timer == -1) {
                    obj->timer = 48;
                    obj->substate++;
                } else {
                    obj->scale -= 16;
                }
                break;
            case 2:
                if (--obj->timer == -1) {
                    obj->timer = 48;
                    obj->substate--;
                } else {
                    obj->scale += 16;
                }
                break;
            }
            switch (obj->substate2) {
            case 0:
                obj->substate2++;
                obj->timer2 = 60;
                break;
            case 1:
                if (--obj->timer2 == -1) {
                    obj->timer2 = 60;
                    obj->substate2++;
                } else {
                    obj->y.w -= 8192;
                }
                break;
            case 2:
                if (--obj->timer2 == -1) {
                    obj->timer2 = 60;
                    obj->substate2--;
                } else {
                    obj->y.w += 8192;
                }
                break;
            }
            break;
        case 2:
            if (Obj_DispatchIfVisible(obj)) {
                Anim_Tick(obj);
            }
            break;
        }
        break;
#endif
    case 2:
        break;
    case 3:
        Actor_FreeEffect(obj);
        break;
    }
}

/* Reset motion and record the object’s position relative to its parent. */
void x03_ResetMotionRecordObjsPos(Obj *obj) {
    u8 unused[0x48]; /* Preserve the original stack frame. */
    Obj *parent = obj->parent;

    obj->active = 2;
    obj->rotX = 0;
    obj->rotY = 0;
    obj->rot = 0;
    obj->velX2 = 0;
    if (parent != NULL) {
        obj->originX = (s32)((u32)obj->x.w - (u32)parent->x.w);
        obj->originY = (s32)((u32)obj->y.w - (u32)parent->y.w);
        obj->originZ = (s32)((u32)obj->z.w - (u32)parent->z.w);
        if (obj->child == NULL) {
            obj->boxHalfW = 20;
            obj->boxW = 40;
            obj->boxHalfH = 15;
            obj->boxH = 30;
            obj->active = 1;
        }
    }
}

typedef struct {
    s16 *x, *y, *z;
    s16 *scaleX, *scaleY, *scaleZ;
    s16 *roll;
} ChainAngles;

extern s16 x03_angleTable[], x03_rollAngleTable[];
extern s16 x03_scaleTableX[][4], x03_scaleTableY[][4], x03_scaleTableZ[][4];

/* Initialize each link's rotation tables, offsets and end bounds. */
void x03_InitLinksRotTblsOffsets(Obj *obj) {
    u8 unused[0x48]; /* Preserve the original matrix workspace. */
    Obj *link;
    Obj *prev;
    Obj *child;
    ChainAngles *angles;
    s32 x, y, z;
    s16 *roll;

    obj->brightness = 0;
    if (!obj->parent) {
        link = obj;
        prev = link;
        for (;;) {
            /* Read all coordinates before resetting the motion selector. */
            x = *(volatile s32 *)&link->x.w;
            y = *(volatile s32 *)&link->y.w;
            z = *(volatile s32 *)&link->z.w;
            *(volatile u16 *)&link->animSelect = 0;
            link->workA = 0;
            angles = (ChainAngles *)((u8 *)link + 0xB8);
            angles->x = x03_angleTable;
            angles->y = x03_angleTable;
            angles->z = x03_angleTable;
            roll = x03_rollAngleTable;
            angles->scaleX = x03_scaleTableX[obj->subtype];
            angles->scaleY = x03_scaleTableY[obj->subtype];
            angles->scaleZ = x03_scaleTableZ[obj->subtype];
            child = link->child;
            if (!child) {
                link->boxHalfW = 20;
                link->boxW = 40;
                link->boxHalfH = 15;
                link->boxH = 30;
            } else {
                link->active = 2;
            }
            *(s16 **)((u8 *)link + 0xD0) = roll;
            link = link->child;
            if (!link) {
                break;
            }
            prev->originX = (s32)((u32)link->x.w - (u32)x);
            prev->originY = (s32)((u32)link->y.w - (u32)y);
            prev->originZ = (s32)((u32)link->z.w - (u32)z);
            prev = link;
        }
    }
}

void *ApplyMatrixLV(void *matrix, void *in, void *out);

/* Rotate a link about its parent and add a smaller oscillation at the end. */
void x03_RotLinkParentAddSmaller(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    s32 matrix[8];
    /* Test the link in v1, then retain the parent in s2 across matrix calls. */
    register Obj *parent __asm__("s2");
    register Obj *link __asm__("v1");

    switch (obj->substate) {
    case 0:
        obj->velX = 0;
        if (!obj->subtype) {
            obj->substate++;
        }
        break;
    case 1:
        if (!obj->parent) {
            obj->velX2 += Rand() & 31;
        } else {
            obj->velX2 = obj->parent->velX2;
        }
        obj->velX = Math_SinTableScale((u8)obj->velX2, 4096);
        obj->rot = (obj->velX >> 8) & 4095;
        break;
    }
    link = obj->parent;
    if (link) {
        parent = link;
        rotation[0] = 0;
        rotation[1] = 0;
        rotation[2] = obj->rot;
        RotMatrix(rotation, matrix);
        in[0] = obj->originX;
        in[1] = obj->originY;
        in[2] = obj->originZ;
        ApplyMatrixLV(matrix, in, out);
        obj->x.w = parent->x.w + out[0];
        obj->y.w = parent->y.w + out[1];
        obj->z.w = parent->z.w + out[2];
        if (!obj->child) {
            obj->rot = Math_SinTableScale((u8)obj->velX, 64);
        }
    }
    Obj_DispatchIfVisible(obj);
}

extern s16 x03_rollAnglesA[], x03_rollAnglesB[], x03_anglesXA[], x03_anglesXB[];
extern s16 x03_anglesYA[], x03_anglesYB[], x03_anglesZA[], x03_anglesZB[];
extern s16 x03_linkBaseRotX[][3], x03_linkBaseRotY[][3], x03_linkBaseRotZ[][3];

/* Pick a motion from the last link's contacts and rotate the chain from the root. */
void x03_PickMotionLastLinksContacts(Obj *obj) {
    s32 in[4], out[4];
    s16 rotation[4];
    s32 matrix[8];
    Obj *link;
    ChainAngles *angles;
    s32 active;
    s32 x, y, z;
    s16 *scaleX, *scaleY, *scaleZ;

    Obj_DispatchIfVisibleX(obj, 64);
    if (!obj->inView || obj->parent) {
        return;
    }
    link = obj;
    for (;;) {
        if (!link->child) {
            active = 0;
            switch (link->hitFlag) {
            case 1:
            case 3:
            case 4:
                if (!obj->workA) {
                    active = 1;
                    obj->animSelect = link->hitFlag;
                    obj->workA = 4;
                }
                break;
            default:
                if (obj->workA) {
                    obj->workA--;
                }
                break;
            }
            switch (link->onFlaggedCell) {
            case 1:
                obj->animSelect = 2;
                active = 1;
                break;
            case 2:
                if (!obj->workA) {
                    active = 1;
                    obj->animSelect = 4;
                    obj->workA = 4;
                }
                break;
            }
            link->hitFlag = 0;
            link->onFlaggedCell = 0;
            obj->dirFlags = link->dirFlags;
            break;
        }
        link = link->child;
    }
    link = obj;
    x = link->x.w;
    y = link->y.w;
    z = link->z.w;
    angles = (ChainAngles *)((u8 *)obj + 0xB8);
    scaleX = angles->scaleX;
    scaleY = angles->scaleY;
    scaleZ = angles->scaleZ;
    for (;;) {
        angles = (ChainAngles *)((u8 *)link + 0xB8);
        if (active) {
            link->animSelect = obj->animSelect;
            switch (obj->animSelect) {
            case 1:
                angles->x = x03_anglesXA;
                angles->roll = x03_rollAnglesA;
                break;
            case 2:
                angles->y = x03_anglesYA;
                angles->z = x03_anglesZA;
                angles->roll = x03_rollAnglesA;
                break;
            case 3:
                angles->x = x03_anglesXB;
                angles->roll = x03_rollAnglesB;
                break;
            case 4:
                angles->y = x03_anglesYB;
                angles->z = x03_anglesZB;
                angles->roll = x03_rollAnglesB;
                break;
            }
        }
        rotation[0] = *angles->x / *scaleX;
        if (!obj->dirFlags) {
            rotation[1] = 4096 - *angles->y / *scaleY;
            rotation[2] = 4096 - *angles->z / *scaleZ;
        } else {
            rotation[1] = *angles->y / *scaleY;
            rotation[2] = *angles->z / *scaleZ;
        }
        RotMatrix(rotation, matrix);
        if (!link->child) {
            link->rotX = x03_linkBaseRotX[link->subtype][0] + rotation[0];
            link->rotY = x03_linkBaseRotY[link->subtype][0] + rotation[1];
            link->rot = x03_linkBaseRotZ[link->subtype][0] + rotation[2] + *angles->roll;
        } else {
            link->rotX = rotation[0];
            link->rotY = rotation[1];
            link->rot = rotation[2];
        }
        if ((u16)*++angles->x == 0x8000) {
            angles->x--;
        }
        if ((u16)*++angles->y == 0x8000) {
            angles->y--;
        }
        if ((u16)*++angles->z == 0x8000) {
            angles->z--;
        }
        if ((u16)*++angles->roll == 0x8000) {
            angles->roll--;
        }
        scaleX++;
        scaleY++;
        scaleZ++;
        in[0] = link->originX;
        in[1] = link->originY;
        in[2] = link->originZ;
        ApplyMatrixLV(matrix, in, out);
        x += out[0];
        y += out[1];
        z += out[2];
        if (!link->child) {
            break;
        }
        link = link->child;
        link->x.w = x;
        link->y.w = y;
        link->z.w = z;
    }
}

/* Choose the chain initializer and update by area, then release on state three.
 * Separate area 2 from the default to preserve the comparison order. */
void x03_ChooseChainInitUpdateArea(Obj *obj) {
    switch (obj->state) {
    case 0:
#ifndef VERSION_JP
        obj->interactFlag = 0;
#endif
        switch (g_Area) {
        case 0:
        case 1:
            {
                u8 unused[0x48]; /* Preserve the original stack frame. */
                Obj *parent = obj->parent;

                obj->active = 2;
                obj->rotX = 0;
                obj->rotY = 0;
                obj->rot = 0;
                obj->velX2 = 0;
                if (parent != NULL) {
                    obj->originX = (s32)((u32)obj->x.w - (u32)parent->x.w);
                    obj->originY = (s32)((u32)obj->y.w - (u32)parent->y.w);
                    obj->originZ = (s32)((u32)obj->z.w - (u32)parent->z.w);
                    if (obj->child == NULL) {
                        obj->boxHalfW = 20;
                        obj->boxW = 40;
                        obj->boxHalfH = 15;
                        obj->boxH = 30;
                        obj->active = 1;
                    }
                }
            }
            break;
        case 2:
            x03_InitLinksRotTblsOffsets(obj);
            break;
        default:
            x03_InitLinksRotTblsOffsets(obj);
            break;
        }
        obj->state++;
        break;
    case 1:
        switch (g_Area) {
        case 0:
        case 1:
            x03_RotLinkParentAddSmaller(obj);
            break;
        case 2:
            x03_PickMotionLastLinksContacts(obj);
            break;
        default:
#ifdef VERSION_JP
            Obj_DispatchIfVisibleX(obj, 64);
#else
            x03_PickMotionLastLinksContacts(obj);
#endif
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Signal the nearby player state and slide left and back around the event. */
s32 x03_SignalPlayerStateSlideLeft(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if ((u16)(obj->xRef->h.i - sp_CameraX + 32) <= 64 &&
            (u16)(obj->y.h.i - sp_CameraY + 48) <= 96) {
            if (g_PlayerAreaFlag == 1) {
                return 1;
            }
            if (g_PlayerAreaFlag == 2) {
                obj->substate2++;
                obj->originX = 0;
                return 2;
            }
            if (!g_GameplayActive) {
                obj->substate2 = 3;
                obj->originX = 0;
                obj->xRef->h.i -= 32;
                return 2;
            }
        }
        break;
    case 1:
        obj->xRef->w -= 98304;
        obj->originX -= 98304;
        if ((obj->originX >> 16) <= -32) {
            obj->substate2++;
        }
        break;
    case 2:
        if (g_PlayerScriptFlagC == 2) {
            obj->substate2++;
        }
        break;
    case 3:
        if (!g_PlayerScriptFlagC) {
            obj->substate2++;
        }
        break;
    case 4:
        obj->xRef->w += 98304;
        obj->originX += 98304;
        if (obj->originX >= 0) {
            obj->substate2 = 0;
        }
        break;
    }
    return 0;
}

extern u8 g_EvSmile, g_PlayerScriptFlagB;

/* Coordinate paired objects and pause the player during timed events. */
void x03_CoordPairedObjsPausePlayer(Obj *obj) {
    s32 state;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            state = x03_SignalPlayerStateSlideLeft(obj);
            if (state == 1) {
                if (g_PlayerScriptFlagB == 1) {
#ifdef VERSION_JP
                    Audio_InvalidateAndRestart(41, 0);
                } else {
                    Audio_StartUncachedEntry(41, 0, 0);
                }
#else
                    if (g_EvSmile != 255) {
                        obj->substate3 = 4;
                        *(s16 *)((u8 *)obj + 0xAC) = 41;
                    }
                } else if (!g_EvSmile) {
                    obj->substate3 = 1;
                    *(s16 *)((u8 *)obj + 0xAC) = 41;
                }
#endif
            }
            break;
        case 1:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                obj->originX = 0;
                if (obj->substate2 == 3) {
                    obj->originX = 0;
                    obj->xRef->h.i += 32;
                }
                break;
            case 1:
                obj->xRef->w += 98304;
                obj->originX += 98304;
                if ((obj->originX >> 16) >= 32) {
                    obj->substate2++;
                }
                break;
            case 2:
            case 3:
                obj->substate2 = obj->parent->substate2;
                break;
            case 4:
                obj->xRef->w -= 98304;
                obj->originX -= 98304;
                if ((obj->originX >> 16) <= 0) {
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        case 2:
            switch (obj->substate2) {
            case 0:
                if (g_DrinkForGrownupsSub) {
                    obj->substate2 = 2;
                } else {
                    obj->substate2++;
                }
                break;
            case 1:
                if (g_PlayerXRef[1] < 37) {
                    g_PlayerXRef[1] = 37;
                }
                obj->rotY = 0;
                break;
            case 2:
                obj->rotY = 1024;
                break;
            }
            break;
        case 3:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                break;
            case 1:
                obj->rotY = 0;
                break;
            case 2:
                obj->rotY = 3072;
                break;
            }
            break;
        case 4:
            state = x03_SignalPlayerStateSlideLeft(obj);
#ifdef VERSION_JP
            if (state) {
                if (!(g_EvilPigsDefeated & 2)) {
                    Audio_StartUncachedEntry(170, 0, 0);
                } else {
                    Audio_InvalidateAndRestart(170, 0);
                }
            }
#else
            if (g_EvilPigsDefeated & 2) {
                if (state == 2 && g_EvWhenWindDiesDown != 255) {
                    obj->substate3 = 4;
                    *(s16 *)((u8 *)obj + 0xAC) = 170;
                }
            } else if (state == 1 && !g_EvWhenWindDiesDown) {
                obj->substate3 = 1;
                *(s16 *)((u8 *)obj + 0xAC) = 170;
            }
#endif
            break;
        case 5:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                obj->originX = 0;
                if (obj->substate2 == 3) {
                    obj->originX = 0;
                    obj->xRef->h.i += 32;
                }
                break;
            case 1:
                obj->xRef->w += 98304;
                obj->originX += 98304;
                if ((obj->originX >> 16) >= 32) {
                    obj->substate2++;
                }
                break;
            case 2:
            case 3:
                obj->substate2 = obj->parent->substate2;
                break;
            case 4:
                obj->xRef->w -= 98304;
                obj->originX -= 98304;
                if ((obj->originX >> 16) <= 0) {
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        case 8:
            state = x03_SignalPlayerStateSlideLeft(obj);
#ifdef VERSION_JP
            if (g_InvBigKey) {
                if (state == 2) {
                    obj->substate3 = 1;
                }
            } else if (state == 1) {
                Audio_StartUncachedEntry(55, 0, 0);
            }
            switch (obj->substate3) {
            case 0:
                break;
            case 1:
                if (g_EvLargeKeyHole == 255) {
                    obj->substate3 = 0;
                    break;
                }
                Audio_InvalidateAndRestart(55, 0);
                g_InputLocked = 1;
                g_EventLocked = 1;
                g_HudHidden = 1;
                obj->timer = 240;
                obj->substate3++;
                break;
            case 2:
                if (--obj->timer == -1) {
                    obj->substate3++;
                }
                break;
            case 3:
                g_InputLocked = 0;
                g_EventLocked = 0;
                g_HudHidden = 0;
                obj->substate3 = 0;
                break;
            }
#else
            if (g_InvBigKey) {
                if (state == 2 && g_EvLargeKeyHole != 255) {
                    obj->substate3 = 4;
                    *(s16 *)((u8 *)obj + 0xAC) = 55;
                }
            } else if (state == 1 && !g_EvLargeKeyHole) {
                obj->substate3 = 1;
                *(s16 *)((u8 *)obj + 0xAC) = 55;
            }
#endif
            break;
        case 9:
            switch (obj->substate2) {
            case 0:
                obj->substate2 = obj->parent->substate2;
                obj->originX = 0;
                if (obj->substate2 == 3) {
                    obj->originX = 0;
                    obj->xRef->h.i += 32;
                }
                break;
            case 1:
                obj->xRef->w += 98304;
                obj->originX += 98304;
                if ((obj->originX >> 16) >= 32) {
                    obj->substate2++;
                }
                break;
            case 2:
            case 3:
                obj->substate2 = obj->parent->substate2;
                break;
            case 4:
                obj->xRef->w -= 98304;
                obj->originX -= 98304;
                if ((obj->originX >> 16) <= 0) {
                    obj->substate2 = 0;
                }
                break;
            }
            break;
        }
#ifndef VERSION_JP
        /* Keep the idle entry at index zero of the event table. */
        switch (obj->substate3) {
        case 0:
            break;
        case 1:
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
            obj->timer = 300;
            obj->substate3++;
            Audio_StartUncachedEntry(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
            break;
        case 4:
            g_InputLocked = 1;
            g_EventLocked = 1;
            g_HudHidden = 1;
            obj->timer = 300;
            obj->substate3++;
            Audio_InvalidateAndRestart(*(s16 *)((u8 *)obj + 0xAC), 0);
            break;
        case 2:
        case 5:
            if (--obj->timer == -1) {
                obj->substate3++;
            }
            break;
        case 3:
        case 6:
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            obj->substate3 = 0;
            break;
        }
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Rock on contact, then spin and drop out of view after four cycles. */
void x03_RockOnContactSpinDrop(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        /* fall through */
    case 1:
        if (obj->hitFlag) {
            obj->velX = 1024;
            obj->animIndex = 1024;
            obj->velX2 = -128;
            obj->velY = -384;
            obj->velY2 = 192;
            obj->timer = 4;
            obj->substate++;
        }
        break;
    case 2:
        obj->rot = (obj->rot + (obj->velX >> 4)) & 4095;
        obj->velX += obj->velX2;
        obj->y.w += obj->velY * 256;
        obj->velY += obj->velY2;
        if ((u16)(obj->velY + 255) >= 511) {
            obj->velY2 *= -1;
#ifndef VERSION_JP
            if (obj->hitFlag) {
                Pad_StartVibration(0, 0, 255, 4);
            }
#endif
        }
        if (obj->velX == obj->animIndex) {
            if (!--obj->timer) {
                obj->substate++;
                obj->depth -= 10;
                Sound_PlayGetChannel(124);
                break;
            }
            obj->velX2 *= -1;
        } else if (obj->velX == -obj->animIndex) {
            obj->velX2 *= -1;
        }
        break;
    case 3:
        obj->rot = (obj->rot + (obj->velX >> 4)) & 4095;
        obj->y.h.i += 2;
        if (!obj->inView) {
            obj->state = 3;
        }
        break;
    }
}

extern u8 x03_subtypeBoxes[][3];

/* Set bounds from the subtype table and clear the hit flag after each update. */
void x03_SetBoundsSubtypeTblClear(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = x03_subtypeBoxes[obj->subtype][0];
        obj->boxW = x03_subtypeBoxes[obj->subtype][1];
        obj->boxH = obj->boxHalfH = x03_subtypeBoxes[obj->subtype][2];
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x03_RockOnContactSpinDrop(obj);
        obj->hitFlag = 0;
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Trigger a diminishing rotation on contact and reset after the final swing. */
void x03_TriggerDampRotOnContact(Obj *obj) {
    switch (obj->substate) {
    case 0:
        obj->substate++;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        /* fall through */
    case 1:
        if (obj->onFlaggedCell) {
            obj->velX = 0x800;
            obj->animIndex = 0x800;
            obj->velX2 = -0x200;
            obj->timer = 4;
            obj->substate++;
        }
        break;
    case 2:
        if (obj->onFlaggedCell) {
            if (obj->timer < 2) {
                obj->substate = 0;
            }
            break;
        }
        if (obj->dirFlags & 1) {
            obj->rot += obj->velX >> 4;
        } else {
            obj->rot -= obj->velX >> 4;
        }
        obj->rot &= 0xFFF;
        obj->velX += obj->velX2;
        if (obj->velX == obj->animIndex) {
            if (--obj->timer == 0) {
                obj->substate++;
            } else {
                obj->velX2 *= -1;
                obj->velX -= 0x100;
                obj->velX2 += 0x40;
                obj->animIndex = obj->velX;
            }
        } else if (obj->velX == -obj->animIndex) {
            obj->velX2 *= -1;
        }
        break;
    case 3:
        obj->substate = 0;
        obj->rot = 0;
        break;
    }
}

/* Set the bounds and update the swing before clearing the contact flag. */
void x03_SetBoundsUpdateSwingClearing(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->boxHalfW = 13;
        obj->boxW = 28;
        obj->boxHalfH = 0;
        obj->boxH = 46;
        obj->onFlaggedCell = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x03_TriggerDampRotOnContact(obj);
        obj->onFlaggedCell = 0;
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Pull the player toward the object with increasing speed until within 16 units. */
s32 x03_PullPlayerTowardObjIncreasing(Obj *obj) {
    s32 dx = sp_CameraX - obj->xRef->h.i;
    s32 dy = sp_CameraY - obj->y.h.i;
    s32 angle;

    if (SquareRoot0(dx * dx + dy * dy) > 16) {
        obj->slopeAngle = Math_Atan2(dx, dy) & 255;
        angle = (obj->slopeAngle + 128) & 255;
        dy = obj->velX * g_SinTable256[angle] >> 12;
        dx = obj->velX * g_CosTable256[angle] >> 12;
        g_Player.xRef->w += dx * 256;
        g_Player.y.w += dy * 256;
        if ((obj->velX += 128) > 2048) {
            obj->velX = 2048;
        }
        return 0;
    }
    return 1;
}

/* Check player eligibility, depth, approach angle and distance. */
s32 x03_CheckPlayerEligibilityDepthApproach(Obj *obj) {
    s32 dx;
    s32 dy;
    s32 angle;

    if (!sp_ContactBlocked) {
        if (g_Player.active != 1 || g_PlayerActionId == 2 || g_ItemUseActive) {
            return 0;
        }
        dx = sp_CameraZ - obj->xRef2->h.i + 45;
        if ((u16)dx > 90) {
            return 0;
        }
        dx = sp_CameraX - obj->xRef->h.i;
        dy = sp_CameraY - obj->y.h.i;
        angle = Math_Atan2(dx, dy);
        obj->slopeAngle = angle & 255;
        if ((u8)(angle - obj->originZ + 48) > 96) {
            return 0;
        }
    } else {
        return 0;
    }
    return SquareRoot0(dx * dx + dy * dy) <= 40;
}

extern u8 x03_originZThresholds[];

/* Turn toward the chosen angle in steps of at most two, respecting both limits. */
s32 x03_TurnTowardAngleInSteps(Obj *obj, s32 mode, s32 angle) {
    s32 target;
    u8 delta;
    u8 threshold;

    if (!mode) {
        target = Math_Atan2(sp_CameraX - obj->xRef->h.i, sp_CameraY - obj->y.h.i);
    } else if (mode == 1) {
        if (obj->subtype & 2) {
            target = (obj->subtype & 1) << 7;
        } else {
            target = (g_PlayerXRef[1] < obj->xRef->h.i) << 7;
        }
    } else {
        target = angle;
    }
    delta = target - obj->originZ;
    threshold = x03_originZThresholds[(obj->originZ & 255) >> 4];
    if (!delta) {
        goto done;
    }
    if (delta <= threshold) {
        if (delta >= 2) {
            delta = 2;
        }
        if ((u8)obj->originZ > 192) {
            obj->originZ += delta;
        } else {
            obj->originZ += delta;
            if ((u8)obj->originZ >= 160) {
                obj->originZ = 160;
            }
        }
    } else {
        if (delta < 255) {
            delta = 254;
        }
        if ((u8)obj->originZ < 192) {
            obj->originZ += delta;
        } else {
            obj->originZ += delta;
            if ((u8)obj->originZ <= 224) {
                obj->originZ = 224;
            }
        }
    }
    obj->originZ = (u8)obj->originZ;
    return 0;
done:
    return 1;
}

extern void *x03_propAnimsA[];

/* Idle and face the player until the player enters range. */
void x03_IdleFacePlayerEntersRange(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->eventFlag = 0;
        obj->drawMode = 7;
        *(u16 *)((u8 *)obj + 0xAC) = 0;
        obj->substate2++;
        obj->anim = x03_propAnimsA[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        x03_TurnTowardAngleInSteps(obj, 1, 0);
        {
            u32 inRange;
            {
                u16 offset;
                s32 horizontal;
                s32 height;
                s32 limit;

                if (g_Player.active == 2) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(sp_CameraZ - obj->xRef2->h.i + 45);
                if ((u32)offset > 90) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(sp_CameraX - obj->xRef->h.i + 96);
                horizontal = offset;
                /* Materialize the doubled width before the signed comparison. */
                do {
                    limit = 96 * 2;
                } while (0);
                if (horizontal > limit) {
                    inRange = 0;
                    goto rangeChecked;
                }
                height = (u16)(sp_CameraY - obj->y.h.i + 110);
                inRange = height <= 110 + 64;
            }
        rangeChecked:
            if (inRange) {
                obj->substate++;
                obj->substate2 = 0;
            }
        }
        {
            s32 sample;

            if ((obj->eventFlag += 2) > 128) {
                obj->eventFlag = 0;
            }
            /* Keep the unsigned load and sign extension separate before shifting. */
            sample = (u16)g_SinTable256[obj->eventFlag];
            sample = (s16)sample;
            sample >>= 6;
            obj->ceilingHitSide = sample;
        }
        break;
    }
}

/* Track the player, start pulling on contact or return to idle out of range. */
void x03_TrackPlayerStartPullingOn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->substate2++;
        *(u16 *)((u8 *)obj + 0xAC) = 0;
        obj->anim = x03_propAnimsA[0];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        {
            s32 sample;

            if ((obj->eventFlag += 2) > 128) {
                obj->eventFlag = 0;
            }
            /* Keep the unsigned load and sign extension separate before shifting. */
            sample = (u16)g_SinTable256[obj->eventFlag];
            sample = (s16)sample;
            sample >>= 6;
            obj->ceilingHitSide = sample;
        }
        x03_TurnTowardAngleInSteps(obj, 0, 0);
        if (x03_CheckPlayerEligibilityDepthApproach(obj)) {
            obj->drawMode = 2;
            obj->velX = 128;
            g_PlayerState = 1;
            g_PlayerControlMode = 0;
            g_Player.active = 2;
            g_PlayerSubstate = 54;
            g_PlayerSubstate2 = 0;
            obj->substate++;
            obj->substate2 = 0;
        } else {
            u32 inRange;
            {
                u16 offset;
                s32 horizontal;
                s32 height;
                s32 limit;

                if (g_Player.active == 2) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(sp_CameraZ - obj->xRef2->h.i + 45);
                if ((u32)offset > 90) {
                    inRange = 0;
                    goto rangeChecked;
                }
                offset = (u16)(sp_CameraX - obj->xRef->h.i + 100);
                horizontal = offset;
                /* Materialize the doubled width before the signed comparison. */
                do {
                    limit = 100 * 2;
                } while (0);
                if (horizontal > limit) {
                    inRange = 0;
                    goto rangeChecked;
                }
                height = (u16)(sp_CameraY - obj->y.h.i + 120);
                inRange = height <= 120 + 64;
            }
        rangeChecked:
            if (!inRange) {
                obj->substate = 0;
                obj->substate2 = 0;
            }
        }
        break;
    }
}

extern void *x03_linkAnimB[];

/* Pull the player in, then move forward and reverse to the stored position. */
void x03_PullPlayerInMoveForward(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        x03_TurnTowardAngleInSteps(obj, 0, 0);
        if (x03_PullPlayerTowardObjIncreasing(obj)) {
            obj->substate2++;
            g_Player.active = 5;
            g_PlayerState = 5;
            g_PlayerSubstate = 64;
            g_PlayerInView = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 2;
            obj->anim = x03_linkAnimB[0];
            Anim_ReloadCountdown(obj);
            obj->velY = 3584;
            obj->velY2 = obj->velY * g_SinTable256[*(u8 *)&obj->rot] >> 12;
            obj->velX2 = obj->velY * g_CosTable256[*(u8 *)&obj->rot] >> 12;
            if (!obj->dirFlags) {
                obj->velX2 = -obj->velX2;
                obj->velY2 = -obj->velY2;
            }
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        break;
    case 1:
        Sound_PlayGetChannel(112);
        obj->velY = 896;
        obj->substate2++;
        /* fall through */
    case 2:
        obj->velY2 = obj->velY * g_SinTable256[*(u8 *)&obj->rot] >> 12;
        obj->velX2 = obj->velY * g_CosTable256[*(u8 *)&obj->rot] >> 12;
        if (!obj->dirFlags) {
            obj->velX2 = -obj->velX2;
            obj->velY2 = -obj->velY2;
        }
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        if (obj->velY < 0) {
            if ((obj->velY -= 80) < -1024) {
                obj->velY = -1024;
                obj->substate++;
                obj->substate2 = 0;
                obj->xRef->h.i = obj->originX;
                obj->y.h.i = obj->animSelect;
            }
        } else {
            obj->velY -= 64;
        }
        Anim_Tick(obj);
        break;
    }
}
