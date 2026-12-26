#include "common.h"
#include "gte_macros.h"

extern s32 sp_RenderVerts;
void SetShadeTex(void *, s32);

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2, pad;
    s16 x3, y3;
    u16 uv3, pad2;
} ScreenQuad;

typedef struct {
    u32 uv0, uv1;
    u16 uv2;
    u8 width, height;
    u16 uv3;
    u8 x, y;
} ScreenPart;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} WinPolyFT4;

s32 Contact_PushOutSolidX(u8 *, u8 *);
void Player_DrawSprite(void *);
void info_DrawRotatedPortraitParts(void *);
void info2_DrawRotatedPortraitParts(void *);
void info3_DrawRotatedPortraitParts(void *);
extern s16 g_HudFlashTimer;
void Hud_Draw(u8 *);
extern s16 sp_ObjList5SavedCount, sp_ObjList5Count;
extern void **sp_ObjList5, **sp_ObjList5Saved, **sp_ObjList4, **sp_ObjList7, **sp_ObjList7Saved;
extern s16 sp_ObjList4Count, sp_ObjList7SavedCount, sp_ObjList7Count;
extern s16 sp_ObjList2Count;
extern void **sp_ObjList2;
void x00_OnOverlapUpdateLinkedObjs(void *, void *);
typedef struct {
    u8 unk0[3];
    u8 count;
    u8 *models[1];
} ModelList;
void SetTransMatrix(void *);
void Model_RenderStatic(void *, void *, void *, s32);
void x09_SubmitModelPrims(void *, void *);
void Model_RenderAnimated(void *, void *, void *, void *, s32);
typedef struct {
    s16 x, y;
} Pos16;
void Hud_DrawCounterDigits(void *, s32, s32);
void Hud_DrawDigitBackdrop(void *, s32, s32);
void Hud_DrawHealthSegments(void *, s32, s32, s32);
void Hud_DrawSpriteWithTPage(void *, s32, s32);
void Hud_DrawItemSlot(void *, s32, s32, s32, s32);
extern s16 g_HudOutfitItemIds[];
extern u8 g_HudGaugeTimers[];
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} SprtPrim; /* PsyQ SPRT */
typedef struct {
    s16 unk0;
    s16 off;
} SprFrameRef;
typedef struct {
    s32 x, y, z;
} Vec3W;
void Model_RenderStaticLit(void *, void *);
#define A16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} TilePrim;
typedef struct {
    s32 pad[2];
    s16 r[4];
    s16 m;
} LocalC258;
void Text_DrawListFiltered(s32);

extern s32 sp_DrawScale;

/* Adjust the render mode and scale for eligible stages and camera axes. */
s32 Render_SelectMode(Obj *obj) {
    s16 delta;

    switch (g_Stage) {
    case 0:
        if (g_Area == 3) {
            return obj->drawMode;
        }
        break;
    case 2:
        if (g_Area != 0 && g_Area != 3) {
            return obj->drawMode;
        }
        break;
    case 6:
        if (g_Area == 1 || g_Area == 2) {
            return obj->drawMode;
        }
        break;
    case 5:
    case 8:
        if (g_Area == 1 || g_Area == 3) {
            return obj->drawMode;
        }
        break;
    case 9:
        if (g_Area != 0 && g_Area != 6) {
            return obj->drawMode;
        }
        break;
    case 10:
        if (g_Area == 8) {
            return obj->drawMode;
        }
        break;
    case 11:
    case 16:
    case 17:
        return obj->drawMode;
    case 13:
    case 19:
        if (g_Area == 1) {
            return obj->drawMode;
        }
        break;
    case 18:
        if (g_Area == 2) {
            return obj->drawMode;
        }
        break;
    }
    if (obj->drawMode < 4) {
        switch (sp_FadeTarget & 1) {
        case 0:
            delta = sp_CamPosZ - obj->z.h.i;
            break;
        case 1:
            delta = obj->x.h.i - sp_CamPosX;
            break;
        }
        if (delta && !(obj->drawMode & 1)) {
#ifdef VERSION_JP
            sp_DrawScale = 0x1000 + delta * 7;
#else
            if (g_Stage == 4) {
                sp_DrawScale = 0x1000 + delta * 5;
            } else {
                sp_DrawScale = 0x1000 + delta * 7;
            }
#endif
            return obj->drawMode | 1;
        }
    }
    return obj->drawMode;
}

void x06_DrawSpriteParts(Obj *);
void x06_ScaleAnimFrameDrawVis(Obj *);
void x06_DrawSpritePartsRotated(Obj *);
void x06_DrawSpritePartsScaled(Obj *);
void Render_DrawStaticModel(u8 *);
void Render_DrawModelParityRot(u8 *);
void Render_DrawAnimModelParityRot(u8 *);
void Render_DrawModelScaledRot(u8 *);
void Render_DrawModelFixedOffset(u8 *);
void Render_DrawModelOwnRot(u8 *);
void Render_DrawAnimModelOwnRot(u8 *);
void Render_DrawBillboardParts(Obj *);
void Render_DrawScaledBillboardParts(Obj *);
void Render_DrawRotatedBillboardParts(Obj *);
void Render_DrawRotScaledBillboardParts(Obj *);
void Render_DrawProjectedQuad(Obj *);
void info_DrawSpriteParts(Obj *);
void info2_DrawSpriteParts(Obj *);
void info3_DrawSpriteParts(Obj *);
void x00_DrawSpriteParts(Obj *);
void x03_DrawSpriteParts(Obj *);
void x09_DrawSpriteParts(Obj *);
void x14_DrawSpriteParts(Obj *);
void x14_DoubleScaleAdjustmentsTintTex(Obj *);
void Render_DrawShadedMultipartSprites(Obj *);

/* Filter hidden objects and select the renderer for their draw mode. */
void Render_DispatchObjects(void *p) {
    Obj *obj = p;

    if (!obj->inView) {
        return;
    }
    if ((obj->drawMode & 0x10) && !PTR(obj, 0xA0)) {
        return;
    }
    if (*(s32 *)&g_Stage == 9 && g_GameState.depthLayerCur != 32 &&
        g_GameplayActive == 1 && obj->z.h.i < 2925 && (obj->dispatchList & 0x7F) != 8) {
        return;
    }
    if (g_Stage == 10 && (!g_Area || g_Area == 4) &&
        g_GameState.depthLayerCur && (u16)(obj->z.h.i + 9) < 19 && (obj->dispatchList & 0x7F) != 8) {
        return;
    }
    if (*(s32 *)&g_Stage == 6) {
        switch (obj->drawMode) {
        case 0:
            x06_DrawSpriteParts(obj);
            break;
        case 1:
            x06_ScaleAnimFrameDrawVis(obj);
            break;
        case 2:
            x06_DrawSpritePartsRotated(obj);
            break;
        case 3:
            x06_DrawSpritePartsScaled(obj);
            break;
        case 16:
            Render_DrawStaticModel((u8 *)obj);
            break;
        case 17:
            Render_DrawModelParityRot((u8 *)obj);
            break;
        case 18:
            Render_DrawAnimModelParityRot((u8 *)obj);
            break;
        case 19:
            Render_DrawModelScaledRot((u8 *)obj);
            break;
        case 20:
            Render_DrawModelFixedOffset((u8 *)obj);
            break;
        case 21:
            Render_DrawModelOwnRot((u8 *)obj);
            break;
        case 22:
            Render_DrawAnimModelOwnRot((u8 *)obj);
            break;
        }
    } else {
        switch (Render_SelectMode(obj)) {
        case 0:
            Render_DrawBillboardParts(obj);
            break;
        case 1:
            Render_DrawScaledBillboardParts(obj);
            break;
        case 2:
            Render_DrawRotatedBillboardParts(obj);
            break;
        case 3:
            Render_DrawRotScaledBillboardParts(obj);
            break;
        case 4:
            Render_DrawProjectedQuad(obj);
            break;
        case 5:
            switch (g_PlayerType) {
            case 1:
                info_DrawSpriteParts(obj);
                break;
            case 2:
                info2_DrawSpriteParts(obj);
                break;
            case 3:
                info3_DrawSpriteParts(obj);
                break;
            }
            break;
        case 6:
            x00_DrawSpriteParts(obj);
            break;
        case 7:
            x03_DrawSpriteParts(obj);
            break;
        case 8:
            x09_DrawSpriteParts(obj);
            break;
        case 9:
            x14_DrawSpriteParts(obj);
            break;
        case 10:
            x14_DoubleScaleAdjustmentsTintTex(obj);
            break;
        case 13:
            Render_DrawShadedMultipartSprites(obj);
            break;
        case 16:
            Render_DrawStaticModel((u8 *)obj);
            break;
        case 17:
            Render_DrawModelParityRot((u8 *)obj);
            break;
        case 18:
            Render_DrawAnimModelParityRot((u8 *)obj);
            break;
        case 19:
            Render_DrawModelScaledRot((u8 *)obj);
            break;
        case 20:
            Render_DrawModelFixedOffset((u8 *)obj);
            break;
        case 21:
            Render_DrawModelOwnRot((u8 *)obj);
            break;
        case 22:
            Render_DrawAnimModelOwnRot((u8 *)obj);
            break;
        }
    }
}

void SetLightMatrix(void *);
void Player_RenderDispatch(void);
void DrawQueue_FlushPlayerList(void);
void DrawQueue_FlushList21C(void);
void DrawQueue_FlushSpriteList(void);
void DrawQueue_DispatchList224(void);
void DrawQueue_DispatchList228(void);
void Render_DrawModelList(void);
void DrawQueue_DispatchList230(void);
void DrawQueue_SaveOrReplay(void);
void Pause_DrawMenuPanels(void);
void x06_ResetCountdownPausedDrawEvent(void);
void Hud_UpdateVisibilityTimer(void);

/* Run the frame's drawing passes and select the fade and stage effects. */
void Render_Frame(void) {
    SetLightMatrix(&sp_GoverLight);
    Player_RenderDispatch();
    DrawQueue_FlushPlayerList();
    DrawQueue_FlushList21C();
    DrawQueue_FlushSpriteList();
    DrawQueue_DispatchList224();
    DrawQueue_DispatchList228();
    Render_DrawModelList();
    DrawQueue_DispatchList230();
    DrawQueue_SaveOrReplay();
#ifdef VERSION_JP
    if (sp_FadeLevel == 1 && g_PlayerControlMode == 1) {
#else
    if (sp_FadeLevel == 1) {
#endif
        Pause_DrawMenuPanels();
    }
    switch (g_GameState.areaTransitionState) {
    case 1:
    case 4:
        Gfx_DrawScreenFade(255);
        break;
    case 2:
        Gfx_DrawScreenFade(255 - g_ScreenFadeAlpha);
        break;
    case 3:
    case 16:
        Gfx_DrawScreenFade(g_ScreenFadeAlpha);
        break;
    }
#ifdef VERSION_JP
    if (g_Stage == 6 && g_Area < 2) {
#else
    if (*(s32 *)&g_Stage == 6) {
#endif
        x06_ResetCountdownPausedDrawEvent();
    } else {
        Hud_UpdateVisibilityTimer();
    }
}

/* Per-frame update of the g_Player controller object, dispatching on its state byte (+2) when active (+1). */
void Player_RenderDispatch(void) {
    u8 *p = (u8 *)&g_Player;
    if (g_PlayerInView != 0) {
        switch (g_PlayerType) {
        case 0:
            Player_DrawSprite(p);
            break;
        case 1:
            info_DrawRotatedPortraitParts(p);
            break;
        case 2:
            info2_DrawRotatedPortraitParts(p);
            break;
        case 3:
            info3_DrawRotatedPortraitParts(p);
            break;
        }
    }
}

void Portrait_Load(void *);

#define ROT_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Project player origin with GTE, refresh VRAM tiles if frame changed, and draw rotated quads. */
void Player_DrawSprite(void *obj_arg) {
    /* Keep obj in s2 so part pointer takes s1 and stack slots match retail. */
    register Obj *obj asm("s2") = obj_arg;
    s32 clipped;
    s32 screen;
    s16 frame_idx;
    s16 *frame;
    u16 x, y;
    s16 count;
    u16 back, angle;
    ScreenPart *part;
    WinPolyFT4 *q;
    s32 failed;

    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    frame = (s16 *)obj->model;
    frame_idx = *(s16 *)obj->anim;
    frame += frame_idx * 2;
    screen = sp_ProjXY;
    part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);
    count = frame[0];
    x = screen;
    y = (u32)screen >> 16;
    if (*(u16 *)(g_PlayerWork + sp_CurBufIdx * 2 + 0x28) != frame_idx) {
        if (g_Stage == 6) {
            switch (g_Area) {
            case 0:
            case 1:
                break;
            default:
                Portrait_Load(obj);
                break;
            }
        }
        Portrait_Load(obj);
    }
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    *(s16 *)(g_PlayerWork + 0x18) = x;
    *(s16 *)(g_PlayerWork + 0x1A) = y;
    do {
        s16 dx = (s8)part->x;
        s16 dy = (s8)part->y;
        s16 facing;

        q = (WinPolyFT4 *)sp_NextPrim;
        q->code = 0x2D;
        SetSemiTrans(q, 0);
        q->tpage = obj->tpage;
        if (count & 2) {
            q->clut = obj->clut;
        } else {
            q->clut = obj->clut2;
        }
        q->u0 = ((u8 *)part)[0] + ((u8)sp_CurBufIdx << 6) + 4;
        q->v0 = ((u8 *)part)[1] + 4;
        q->u1 = q->u0 + part->width;
        q->v1 = q->v0;
        q->u2 = q->u0;
        q->v2 = q->v0 + part->height;
        q->u3 = q->u0 + part->width;
        q->v3 = q->v0 + part->height;
        if (obj->wallFlags) {
            facing = (s8)g_PlayerWork[7];
        } else {
            facing = obj->dirFlags;
        }
        if (facing & 1) {
            dx = -(dx + part->width);
            q->x1 = ROT_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            q->y1 = ROT_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            q->x0 = ROT_PROJECT(x, g_CosTable256, (dx + part->width), -dy, angle, 64);
            q->y0 = ROT_PROJECT(y, g_SinTable, (dx + part->width), -dy, angle, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, -dx, (dy + part->height), back, 64);
            q->y3 = ROT_PROJECT(y, g_SinTable, -dx, (dy + part->height), back, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, (dx + part->width), (dy + part->height), angle, 192);
            q->y2 = ROT_PROJECT(y, g_SinTable, (dx + part->width), (dy + part->height), angle, 192);
        } else {
            q->x0 = ROT_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            q->y0 = ROT_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            q->x1 = ROT_PROJECT(x, g_CosTable256, (dx + part->width), -dy, angle, 64);
            q->y1 = ROT_PROJECT(y, g_SinTable, (dx + part->width), -dy, angle, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, -dx, (dy + part->height), back, 64);
            q->y2 = ROT_PROJECT(y, g_SinTable, -dx, (dy + part->height), back, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, (dx + part->width), (dy + part->height), angle, 192);
            q->y3 = ROT_PROJECT(y, g_SinTable, (dx + part->width), (dy + part->height), angle, 192);
        }
        {
            s32 z;
            u32 flag;
            s32 offset;
            register u32 start asm("v0");
            u32 *entry;
            u32 previous;

            if (obj) {
                z = sp_ProjZ;
            } else {
                z = sp_ProjZ;
            }
            offset = (obj->depth + z) * 4;
            start = (u32)(sp_CurFrameBuffer + 16);
            flag = 0x09000000;
            if (offset < 0) {
                offset = 0;
            }
            entry = (u32 *)(offset + start);
            if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                failed = 1;
            } else {
                previous = *entry;
                *entry = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            sp_NextPrim += sizeof(*q);
        }
        part++;
    } while (--count);
}

void Weapon_DrawWithTrail(Obj *);

/* Save and drain the active queue or draw the saved entries again. */
void DrawQueue_FlushPlayerList(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (sp_FadeLevel) {
        count = sp_ObjList1SavedCount;
        queue = sp_ObjList1Saved;
        while (count) {
            obj = *queue++;
            count--;
            switch (obj->drawMode) {
            case 0:
                Weapon_DrawWithTrail(obj);
                break;
            case 2:
                Render_DrawRotatedBillboardParts(obj);
                break;
            case 13:
                Render_DrawShadedMultipartSprites(obj);
                break;
            case 17:
                Render_DrawModelParityRot((u8 *)obj);
                break;
            }
        }
    } else {
        sp_ObjList1SavedCount = sp_ObjList1Count;
        sp_ObjList1Saved = sp_ObjList1;
        while (sp_ObjList1Count) {
            obj = *sp_ObjList1++;
            sp_ObjList1Count--;
            if (obj->inView) {
                switch (obj->drawMode) {
                case 0:
                    Weapon_DrawWithTrail(obj);
                    break;
                case 2:
                    Render_DrawRotatedBillboardParts(obj);
                    break;
                case 13:
                    Render_DrawShadedMultipartSprites(obj);
                    break;
                case 17:
                    Render_DrawModelParityRot((u8 *)obj);
                    break;
                }
            }
        }
    }
}

typedef struct {
    s16 x, y;
    u16 tpage0;
    u16 clut0;
    u16 tpage1;
    u16 clut1;
    s8 mode;
    u8 anim;
    u8 padE[2];
    s16 points[2][8];
    s16 length[2];
    Pos16 origin[2];
    s16 angle[2];
} TrailQuads;

extern u8 g_PlayerWallFlags;
extern s16 g_PlayerSlopeAngle;
extern s16 g_SpriteTileSize;
extern s16 g_SpriteTileOffset;
extern s16 g_SpriteTileOffsetY;
void Gfx_UpdateTrail();

/* Project equipped weapon/chain origin with GTE, draw trail/chain quads if active, and draw weapon quad. */
void Weapon_DrawWithTrail(Obj *obj) {
    SVec2 p0;
    SVec2 p1;
    s8 tbl[36] = {
        0, 0, 6, 22, 84, 24,
        0, 0, 31, 24, 96, 24,
        0, 0, 64, 29, 111, 23,
        0, 0, 8, 22, 88, 24,
        0, 0, 36, 26, 104, 26,
        0, 0, 60, 26, 112, 22,
    };
    s32 clipped;
    s16 idx;
    s16 sx, sy;
    s16 angle;
    s16 back;
    /* Keep q in s3 to match retail callee-saved allocation across trail/chain calls. */
    register WinPolyFT4 *q asm("s3");

    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    idx = 0;
    {
        register s32 screen asm("v0") = sp_ProjXY;
        TrailQuads *trail = (TrailQuads *)g_CurrentEffect;
        sx = screen;
        sy = (u32)screen >> 16;
        trail->x = sx;
        trail->y = sy;
    }
    angle = obj->rot & 0xFF;
    back = (obj->rot + 0x80) & 0xFF;
    {
        /* Keep sel in a0 and tmp/shift in v0 to match retail switch-input allocation. */
        register s16 sel asm("a0");
        s32 sw;

        if (g_PlayerWallFlags) {
            register u8 tmp asm("v0") = g_PlayerWork[7];
            sel = (s8)tmp;
        } else {
            sel = g_PlayerDirFlags;
        }
        {
            register s32 sh asm("v0") = (s32)sel << 16;
            sw = sh >> 16;
        }
        switch (sw) {
#ifdef VERSION_JP
    case 0:
    case 1:
    case 2:
    case 3:
        switch (*(u16 *)g_PlayerAnim) {
        case 0xB4:
        case 0xB5:
        case 0xB6:
            idx += 0;
            break;
        case 0xBD:
            idx += 2;
            break;
        case 0xC0:
            idx += 4;
            break;
        case 0xCC:
        case 0xCD:
        case 0xCE:
            idx += 18;
            break;
        case 0xD5:
            idx += 20;
            break;
        case 0xD8:
            idx += 22;
            break;
        }
        break;
    case 4:
    case 5:
        switch (*(u16 *)g_PlayerAnim) {
        case 0xB7:
        case 0xB8:
        case 0xB9:
            idx += 6;
            break;
        case 0xBE:
            idx += 8;
            break;
        case 0xC1:
            idx += 10;
            break;
        case 0xCF:
        case 0xD0:
        case 0xD1:
            idx += 24;
            break;
        case 0xD6:
            idx += 26;
            break;
        case 0xD9:
            idx += 28;
            break;
        }
        break;
    case 6:
    case 7:
        switch (*(u16 *)g_PlayerAnim) {
        case 0xBA:
        case 0xBB:
        case 0xBC:
            idx += 12;
            break;
        case 0xBF:
            idx += 14;
            break;
        case 0xC2:
            idx += 16;
            break;
        case 0xD2:
        case 0xD3:
        case 0xD4:
            idx += 30;
            break;
        case 0xD7:
            idx += 32;
            break;
        case 0xDA:
            idx += 34;
            break;
        }
        break;
#else
    case 0:
    case 1:
    case 2:
    case 3:
        switch (*(u16 *)g_PlayerAnim) {
        case 0x8B:
        case 0x8C:
        case 0x8D:
            idx += 0;
            break;
        case 0x94:
            idx += 2;
            break;
        case 0x97:
            idx += 4;
            break;
        case 0x9A:
        case 0x9B:
        case 0x9C:
            idx += 18;
            break;
        case 0xA3:
            idx += 20;
            break;
        case 0xA6:
            idx += 22;
            break;
        }
        break;
    case 4:
    case 5:
        switch (*(u16 *)g_PlayerAnim) {
        case 0x8E:
        case 0x8F:
        case 0x90:
            idx += 6;
            break;
        case 0x95:
            idx += 8;
            break;
        case 0x98:
            idx += 10;
            break;
        case 0x9D:
        case 0x9E:
        case 0x9F:
            idx += 24;
            break;
        case 0xA4:
            idx += 26;
            break;
        case 0xA7:
            idx += 28;
            break;
        }
        break;
    case 6:
    case 7:
        switch (*(u16 *)g_PlayerAnim) {
        case 0x91:
        case 0x92:
        case 0x93:
            idx += 12;
            break;
        case 0x96:
            idx += 14;
            break;
        case 0x99:
            idx += 16;
            break;
        case 0xA0:
        case 0xA1:
        case 0xA2:
            idx += 30;
            break;
        case 0xA5:
            idx += 32;
            break;
        case 0xA8:
            idx += 34;
            break;
        }
        break;
#endif
        }
    }
    if (((TrailQuads *)g_CurrentEffect)->mode != 0) {
        if (((TrailQuads *)g_CurrentEffect)->length[0] > 0) {
            TrailQuads *trail;
            s32 failed;

            q = (WinPolyFT4 *)sp_NextPrim;
            trail = (TrailQuads *)g_CurrentEffect;
            Gfx_UpdateTrail(obj, trail->x, trail->y);
            q->code = 0x2C;
            SetSemiTrans(q, 1);
            trail = (TrailQuads *)g_CurrentEffect;
            q->tpage = trail->tpage1;
            q->clut = trail->clut1;
            q->u0 = 0xC0;
            q->v0 = 0;
            q->u1 = 0xCF;
            q->v1 = 0;
            q->u2 = 0xC0;
            q->v2 = 0xF;
            q->u3 = 0xCF;
            q->v3 = 0xF;
            trail = (TrailQuads *)g_CurrentEffect;
            q->x0 = trail->points[0][0];
            q->x1 = trail->points[0][2];
            q->x2 = trail->points[0][4];
            q->x3 = trail->points[0][6];
            q->y0 = trail->points[0][1];
            q->y1 = trail->points[0][3];
            q->y2 = trail->points[0][5];
            q->y3 = trail->points[0][7];
            q->r = 0x40;
            q->g = 0x40;
            q->b = 0x40;
            {
                u8 *ot = sp_CurFrameBuffer;
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (q) {
                    offset = sp_ProjZ << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                } else {
                    offset = sp_ProjZ << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                }
                start = (u32)(ot + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - ot) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
        if (((TrailQuads *)g_CurrentEffect)->length[1] > 0) {
            TrailQuads *trail;
            s32 failed;

            q = (WinPolyFT4 *)sp_NextPrim;
            trail = (TrailQuads *)g_CurrentEffect;
            Gfx_UpdateTrail(obj, trail->x, trail->y);
            q->code = 0x2C;
            SetSemiTrans(q, 1);
            trail = (TrailQuads *)g_CurrentEffect;
            q->tpage = trail->tpage1;
            q->clut = trail->clut1;
            q->u0 = 0xC0;
            q->v0 = 0;
            q->u1 = 0xCF;
            q->v1 = 0;
            q->u2 = 0xC0;
            q->v2 = 0xF;
            q->u3 = 0xCF;
            q->v3 = 0xF;
            trail = (TrailQuads *)g_CurrentEffect;
            q->x0 = trail->points[1][0];
            q->x1 = trail->points[1][2];
            q->x2 = trail->points[1][4];
            q->x3 = trail->points[1][6];
            q->y0 = trail->points[1][1];
            q->y1 = trail->points[1][3];
            q->y2 = trail->points[1][5];
            q->y3 = trail->points[1][7];
            q->r = 0x40;
            q->g = 0x40;
            q->b = 0x40;
            {
                u8 *ot = sp_CurFrameBuffer;
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (q) {
                    offset = sp_ProjZ << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                } else {
                    offset = sp_ProjZ << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 5) << 2;
                }
                start = (u32)(ot + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - ot) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
        {
            s16 dx, dy;
            s32 dir;
            s32 a1, a2;
            s32 failed;

            q = (WinPolyFT4 *)sp_NextPrim;
            q->code = 0x2D;
            SetSemiTrans(q, 0);
            q->tpage = ((TrailQuads *)g_CurrentEffect)->tpage0;
            q->clut = ((TrailQuads *)g_CurrentEffect)->clut1;
            q->u0 = (((TrailQuads *)g_CurrentEffect)->anim << 5) + 0x80;
            q->v0 = 0x10;
            q->u1 = (((TrailQuads *)g_CurrentEffect)->anim << 5) + 0x9F;
            q->v1 = 0x10;
            q->u2 = (((TrailQuads *)g_CurrentEffect)->anim << 5) + 0x80;
            q->v2 = 0x1F;
            q->u3 = (((TrailQuads *)g_CurrentEffect)->anim << 5) + 0x9F;
            q->v3 = 0x1F;
            p0.x = ((TrailQuads *)g_CurrentEffect)->x;
            p0.y = ((TrailQuads *)g_CurrentEffect)->y;
#ifdef VERSION_JP
            if (g_PlayerAltClutFlag && *(u16 *)g_PlayerAnim >= 0xDB) {
#else
            if (g_PlayerAltClutFlag && *(u16 *)g_PlayerAnim >= 0xA9) {
#endif
                dx = Math_CosScale2((g_PlayerRotZ + 0x40) & 0xFF, 0x18);
                dy = Math_SinTableScale((g_PlayerRotZ + 0x40) & 0xFF, 0x18);
            } else {
                s16 ta = tbl[idx];
                s16 tr = tbl[idx + 1];
                /* Keep ang in s0 across all 3 arms so jump2 cross-jumps at & 0xFF. */
                register s32 ang asm("s0");

                if (obj->dirFlags & 1) {
                    if (g_PlayerSlopeAngle <= 0) {
                        ang = (s16)((g_PlayerRotZ + 0x180) - ta) & 0xFF;
                        dx = Math_CosScale2(ang, tr);
                        dy = Math_SinTableScale(ang, tr);
                    } else {
                        ang = (s16)((g_PlayerRotZ + 0x180) - ta) & 0xFF;
                        dx = Math_CosScale2(ang, tr);
                        dy = Math_SinTableScale(ang, tr);
                    }
                } else {
                    ang = (s16)(ta + g_PlayerRotZ) & 0xFF;
                    dx = Math_CosScale2(ang, tr);
                    dy = Math_SinTableScale(ang, tr);
                }
            }
            p1.x = *(s16 *)(g_PlayerWork + 0x18) + dx;
            p1.y = *(s16 *)(g_PlayerWork + 0x1A) + dy;
            dir = Math_AngleBetween(p1, p0);
            a1 = (dir + 0x140) & 0xFF;
            q->x0 = p1.x + Math_CosScale(a1, 8);
            q->y0 = p1.y + Math_SinScale(a1, 8);
            a2 = (dir + 0xC0) & 0xFF;
            q->x2 = p1.x + Math_CosScale(a2, 8);
            q->y2 = p1.y + Math_SinScale(a2, 8);
            q->x1 = p0.x + Math_CosScale(a1, 8);
            q->y1 = p0.y + Math_SinScale(a1, 8);
            q->x3 = p0.x + Math_CosScale(a2, 8);
            q->y3 = p0.y + Math_SinScale(a2, 8);
            {
                u8 *ot = sp_CurFrameBuffer;
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (q) {
                    offset = sp_ProjZ << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 3) << 2;
                } else {
                    offset = sp_ProjZ << 2;
                    offset += (s16)((s8)((u8 *)obj)[0xF] - 3) << 2;
                }
                start = (u32)(ot + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - ot) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
    }
    q = (WinPolyFT4 *)sp_NextPrim;
    q->code = 0x2D;
    SetSemiTrans(q, obj->renderFlags >> 7);
    {
        /* Pin u0/u1/u/u_val to v0/v1/a0/v0 to match retail mult/mflo register allocation. */
        register s32 u0 asm("v0") = sp_FrameCount & 3;
        register s32 u1 asm("v1") = g_SpriteTileSize;
        register s32 u asm("a0") = u0 * u1;
        TrailQuads *trail;
        u16 clut;

        trail = (TrailQuads *)g_CurrentEffect;
        q->tpage = trail->tpage0;
        clut = trail->clut0;
        {
            register s32 u_val asm("v0") = u - 0x80;
            q->u0 = u_val;
        }
        q->v0 = 0;
        q->u1 = q->u0 + g_SpriteTileSize - 1;
        q->v1 = q->v0;
        q->u2 = q->u0;
        q->v2 = q->v0 + (&g_SpriteTileSize)[1] - 1;
        q->clut = clut;
        q->u3 = q->u1;
        q->v3 = q->v2;
    }
#ifdef VERSION_JP
    if (((struct { u8 f; } *)&g_PlayerAltClutFlag)->f && *(u16 *)g_PlayerAnim >= 0xDB) {
#else
    if (((struct { u8 f; } *)&g_PlayerAltClutFlag)->f && *(u16 *)g_PlayerAnim >= 0xA9) {
#endif
        s32 base = g_PlayerRotZ;

        angle = ((obj->dirFlags & 1) ? base + 0xC0 : base + 0x40) & 0xFF;
        back = (angle + 0x80) & 0xFF;
    }
    if (obj->dirFlags & 1) {
        s16 dx = -(g_SpriteTileOffset + g_SpriteTileSize);
        s16 dy = g_SpriteTileOffsetY;
        s32 x1, y1;

        q->x1 = ROT_PROJECT(sx, g_CosTable256, -dx, -dy, back, 192);
        q->y1 = ROT_PROJECT(sy, g_SinTable, -dx, -dy, back, 192);
        x1 = dx + g_SpriteTileSize;
        q->x0 = ROT_PROJECT(sx, g_CosTable256, x1, -dy, angle, 64);
        q->y0 = ROT_PROJECT(sy, g_SinTable, x1, -dy, angle, 64);
        {
            /* Match retail mflo/table-load register allocation after u1 v1 binding. */
            register s32 b0 asm("v0") = g_CosTable256[back];
            register s32 p0 asm("a0") = (-dx) * b0;
            register s32 h asm("v1") = (&g_SpriteTileSize)[1];
            register s32 t asm("v0") = g_CosTable256[(back + 64) & 255];
            y1 = dy + h;
            {
                register s32 p1 asm("v1") = y1 * t;
                register s32 s0 asm("v0") = p0 >> 12;
                q->x3 = sx + s0 + (p1 >> 12);
            }
        }
        q->y3 = ROT_PROJECT(sy, g_SinTable, -dx, y1, back, 64);
        q->x2 = ROT_PROJECT(sx, g_CosTable256, x1, y1, angle, 192);
        g_SpriteTileOffset = dx;
        q->y2 = ROT_PROJECT(sy, g_SinTable, x1, y1, angle, 192);
    } else {
        s16 dx = g_SpriteTileOffset;
        s16 dy = g_SpriteTileOffsetY;
        s32 x1, y1;

        q->x0 = ROT_PROJECT(sx, g_CosTable256, -dx, -dy, back, 192);
        q->y0 = ROT_PROJECT(sy, g_SinTable, -dx, -dy, back, 192);
        x1 = dx + g_SpriteTileSize;
        q->x1 = ROT_PROJECT(sx, g_CosTable256, x1, -dy, angle, 64);
        q->y1 = ROT_PROJECT(sy, g_SinTable, x1, -dy, angle, 64);
        {
            /* Match retail mflo/table-load register allocation after u1 v1 binding. */
            register s32 b0 asm("v0") = g_CosTable256[back];
            register s32 p0 asm("a0") = (-dx) * b0;
            register s32 h asm("v1") = (&g_SpriteTileSize)[1];
            register s32 t asm("v0") = g_CosTable256[(back + 64) & 255];
            y1 = dy + h;
            {
                register s32 p1 asm("v1") = y1 * t;
                register s32 s0 asm("v0") = p0 >> 12;
                q->x2 = sx + s0 + (p1 >> 12);
            }
        }
        q->y2 = ROT_PROJECT(sy, g_SinTable, -dx, y1, back, 64);
        q->x3 = ROT_PROJECT(sx, g_CosTable256, x1, y1, angle, 192);
        q->y3 = ROT_PROJECT(sy, g_SinTable, x1, y1, angle, 192);
    }
    {
        u32 flag = 0x09000000;
        u8 z_off = ((u8 *)obj)[0xF];
        s32 z_base = sp_ProjZ;
        u8 *ot = sp_CurFrameBuffer;
        s32 offset;
        register u32 start asm("v0");
        u32 *entry;
        u32 previous;
        s32 failed;

        if (q) {
            offset = (z_base << 2) + ((s16)((s8)z_off - 4) << 2);
        } else {
            offset = (z_base << 2) + ((s16)((s8)z_off - 4) << 2);
        }
        start = (u32)(ot + 16);
        if (offset < 0) {
            offset = 0;
        }
        entry = (u32 *)(offset + start);
        if ((u32)((u8 *)entry - ot) >= 0xCA0) {
            failed = 1;
        } else {
            previous = *entry;
            *entry = (u32)q;
            q->tag = previous | flag;
            failed = 0;
        }
        if (!failed) {
            sp_NextPrim += sizeof(*q);
        }
    }
}

/* Project object origin with GTE and draw rotated tinted quads for each animation part. */
void Render_DrawRotatedTintedParts(Obj *obj_arg) {
#ifdef VERSION_JP
    Obj *obj = obj_arg;
#else
    /* Keep obj in s2 so part pointer takes s1 and stack slots match retail. */
    register Obj *obj asm("s2") = obj_arg;
#endif
    s32 clipped;
    s32 screen;
    u16 x, y;
    u16 back, angle;
    s16 *frame;
    s32 count;
    ScreenPart *part;
    ScreenQuad *q;
    s32 failed;

    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    screen = sp_ProjXY;
    frame = (s16 *)obj->model;
    x = screen;
    y = (u32)screen >> 16;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    frame += *(u16 *)obj->anim * 2;
    count = frame[0];
    part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);
    do {
        s16 dx = (s8)part->x;
        s16 dy = (s8)part->y;
        s16 width, height;

        q = (ScreenQuad *)sp_NextPrim;
        width = part->width;
        height = part->height;
        if (!(obj->dirFlags & 1)) {
            q->x0 = ROT_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            q->y0 = ROT_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            q->x1 = ROT_PROJECT(x, g_CosTable256, (width + dx), -dy, angle, 64);
            q->y1 = ROT_PROJECT(y, g_SinTable, (width + dx), -dy, angle, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, -dx, (height + dy), back, 64);
            q->y2 = ROT_PROJECT(y, g_SinTable, -dx, (height + dy), back, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, (width + dx), (height + dy), angle, 192);
            q->y3 = ROT_PROJECT(y, g_SinTable, (width + dx), (height + dy), angle, 192);
        } else {
            dx = -(dx + width);
            q->x1 = ROT_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            q->y1 = ROT_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            q->x0 = ROT_PROJECT(x, g_CosTable256, (width + dx), -dy, angle, 64);
            q->y0 = ROT_PROJECT(y, g_SinTable, (width + dx), -dy, angle, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, -dx, (height + dy), back, 64);
            q->y3 = ROT_PROJECT(y, g_SinTable, -dx, (height + dy), back, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, (width + dx), (height + dy), angle, 192);
            q->y2 = ROT_PROJECT(y, g_SinTable, (width + dx), (height + dy), angle, 192);
        }
        q->code = 0x2C;
        if (obj->subtype == 0) {
            SetSemiTrans(q, 1);
        } else {
            SetSemiTrans(q, 0);
        }
        ((u16 *)&q->uv1)[1] = obj->tpage;
        ((u16 *)&q->uv0)[1] = obj->clut;
        if (obj->subtype == 0) {
            if (obj->renderFlags & 0x40) {
                q->r = 0x20;
                q->g = 0x20;
                q->b = 0x20;
            } else {
                q->r = 0x40;
                q->g = 0x40;
                q->b = 0x40;
            }
        } else {
            q->r = 0x80;
            q->g = 0x80;
            q->b = 0x80;
        }
        ((u16 *)&q->uv0)[0] = ((u16 *)&part->uv0)[0] + 0x80;
        ((u16 *)&q->uv1)[0] = ((u16 *)&part->uv1)[0] + 0x80;
        *(volatile u16 *)&q->uv2 = part->uv2 + 0x80;
        /* Raw pointer store prevents sp_ProjZ load from hoisting above uv3 store. */
        *(u16 *)((u8 *)q + 0x24) = part->uv3 + 0x80;
        {
            s32 z;
            u32 flag;
            s32 offset;
            register u32 start asm("v0");
            u32 *entry;
            u32 previous;

            flag = 0x09000000;
            z = sp_ProjZ;
            offset = (obj->depth + z) * 4;
            start = (u32)(sp_CurFrameBuffer + 16);
            if (offset < 0) {
                offset = 0;
            }
            entry = (u32 *)(offset + start);
            if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                failed = 1;
            } else {
                previous = *entry;
                *entry = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            sp_NextPrim += sizeof(*q);
        }
        part++;
    } while (--count);
}

/* Project object origin with GTE and draw visible billboard quads mirrored by facing. */
void Render_DrawBillboardParts(Obj *obj) {
    s32 clipped;
    s16 *frame;
    ScreenPart *part;
    s32 count;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->anim) {
        return;
    }
    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    frame = (s16 *)obj->model + *(s16 *)obj->anim * 2;
    part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);
    count = frame[0];
    do {
        q = (ScreenQuad *)sp_NextPrim;
        if (obj->dirFlags & 1) {
            s32 xy = sp_ProjXY;
            q->x0 = (s8)part->x + xy;
            q->y0 = (s8)part->y + (xy >> 16);
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x + width;
            }
        } else {
            s32 xy = sp_ProjXY;
            q->x0 = xy - (s8)part->x;
            q->y0 = (s8)part->y + (xy >> 16);
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x - width;
            }
        }
        do {
            u32 height = part->height;
            q->y2 = q->y0 + height;
        } while (0);
        do {
            q->x3 = q->x1;
            q->y3 = q->y2;
        } while (0);
#ifdef VERSION_EU
        if (*(volatile u16 *)&q->y0 < 256 || *(volatile u16 *)&q->y1 < 256 ||
            *(volatile u16 *)&q->y2 < 256 || *(volatile u16 *)&q->y3 < 256) {
#elif defined(VERSION_JP)
        if (*(volatile u16 *)&q->y0 <= 240 || *(volatile u16 *)&q->y1 <= 240 ||
            *(volatile u16 *)&q->y2 <= 240 || *(volatile u16 *)&q->y3 <= 240) {
#else
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
#endif
#ifdef VERSION_JP
            if (*(volatile u16 *)&q->x0 <= 320 || *(volatile u16 *)&q->x1 <= 320 ||
                *(volatile u16 *)&q->x2 <= 320 || *(volatile u16 *)&q->x3 <= 320) {
#else
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
#endif
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->renderFlags >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) {
                ((u16 *)&q->uv0)[1] = obj->clut;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->fixedDepth) {
                    offset = obj->depth * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = sp_ProjZ;
                    offset = (obj->depth + z) * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
        part++;
    } while (--count);
}

/* Project object origin with GTE and draw scaled billboard quads mirrored by facing. */
void Render_DrawScaledBillboardParts(Obj *obj) {
    s32 clipped;
    s16 *frame;
    ScreenPart *part;
    s32 count;
    s32 scale;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->anim) {
        return;
    }
    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    frame = (s16 *)obj->model + *(s16 *)obj->anim * 2;
    part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);
    count = frame[0];
    if (obj->drawMode == 1) {
        switch (sp_FadeTarget & 1) {
        case 0:
            scale = (obj->scale * ((sp_CamPosZ - obj->z.h.i) * 7 + 0x1000)) >> 12;
            break;
        case 1:
            scale = (obj->scale * ((obj->x.h.i - sp_CamPosX) * 7 + 0x1000)) >> 12;
            break;
        }
    } else {
        scale = sp_DrawScale;
    }
    do {
        q = (ScreenQuad *)sp_NextPrim;
        if (obj->dirFlags & 1) {
            s32 xy;
            s32 px = *(s8 *)&part->x * scale;
            xy = sp_ProjXY;
            q->x0 = xy + ((u32)(px - 0x1000) >> 12);
            q->y0 = (xy >> 16) + ((u32)(*(s8 *)&part->y * scale - 0x1000) >> 12);
            {
                u32 w = (u32)(part->width * scale + 0x1000) >> 12;
                /* Reload y0 into v1 and x0 into v0 around the multiply. */
                register u16 y0 asm("v1") = *(volatile u16 *)&q->y0;
                register u16 x0 asm("v0") = *(volatile u16 *)&q->x0;

                q->y1 = y0;
                q->x2 = x0;
                q->x1 = *(volatile u16 *)&q->x0 + w;
            }
        } else {
            s32 xy;
            s32 px = *(s8 *)&part->x * scale;
            xy = sp_ProjXY;
            q->x0 = xy - ((u32)(px - 0x1000) >> 12);
            q->y0 = (xy >> 16) + ((u32)(*(s8 *)&part->y * scale - 0x1000) >> 12);
            {
                u32 w = (u32)(part->width * scale + 0x1000) >> 12;
                /* Reload y0 into v1 and x0 into v0 around the multiply. */
                register u16 y0 asm("v1") = *(volatile u16 *)&q->y0;
                register u16 x0 asm("v0") = *(volatile u16 *)&q->x0;

                q->y1 = y0;
                q->x2 = x0;
                q->x1 = *(volatile u16 *)&q->x0 - w;
            }
        }
        {
            u32 h = (u32)(part->height * scale + 0x1000) >> 12;
            u16 y2 = (u16)q->y0 + h;
            /* Identical-arm branch collapses in jump2 after keeping the x1 load before the y2 store. */
            if (scale) {
                register u16 x1 asm("v0") = *(volatile u16 *)&q->x1;
                q->y2 = y2;
                q->x3 = x1;
                q->y3 = q->y2;
            } else {
                register u16 x1 asm("v0") = *(volatile u16 *)&q->x1;
                q->y2 = y2;
                q->x3 = x1;
                q->y3 = q->y2;
            }
        }
#ifdef VERSION_EU
        if (*(volatile u16 *)&q->y0 < 256 || *(volatile u16 *)&q->y1 < 256 ||
            *(volatile u16 *)&q->y2 < 256 || *(volatile u16 *)&q->y3 < 256) {
#elif defined(VERSION_JP)
        if (*(volatile u16 *)&q->y0 <= 240 || *(volatile u16 *)&q->y1 <= 240 ||
            *(volatile u16 *)&q->y2 <= 240 || *(volatile u16 *)&q->y3 <= 240) {
#else
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
#endif
#ifdef VERSION_JP
            if (*(volatile u16 *)&q->x0 <= 320 || *(volatile u16 *)&q->x1 <= 320 ||
                *(volatile u16 *)&q->x2 <= 320 || *(volatile u16 *)&q->x3 <= 320) {
#else
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
#endif
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->renderFlags >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) {
                ((u16 *)&q->uv0)[1] = obj->clut;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->fixedDepth) {
                    offset = obj->depth * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = sp_ProjZ;
                    offset = (obj->depth + z) * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
        part++;
    } while (--count);
}

/* Project object origin with GTE and draw rotated billboard quads mirrored by facing. */
void Render_DrawRotatedBillboardParts(Obj *obj) {
    s32 clipped;
    s32 screen;
    u16 x, y;
    u16 back, angle;
    s16 *frame;
    ScreenPart *part;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->anim) {
        return;
    }
    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    screen = sp_ProjXY;
    frame = (s16 *)obj->model;
    x = screen;
    y = (u32)screen >> 16;
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    frame += *(u16 *)obj->anim * 2;
    part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    do {
        s16 dx = (s8)part->x;
        s16 dy = (s8)part->y;
        s16 width, height;

        q = (ScreenQuad *)sp_NextPrim;
        width = part->width;
        height = part->height;
        if (obj->dirFlags & 1) {
            q->x0 = ROT_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            q->y0 = ROT_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            q->x1 = ROT_PROJECT(x, g_CosTable256, (width + dx), -dy, angle, 64);
            q->y1 = ROT_PROJECT(y, g_SinTable, (width + dx), -dy, angle, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, -dx, (height + dy), back, 64);
            q->y2 = ROT_PROJECT(y, g_SinTable, -dx, (height + dy), back, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, (width + dx), (height + dy), angle, 192);
            q->y3 = ROT_PROJECT(y, g_SinTable, (width + dx), (height + dy), angle, 192);
        } else {
            dx = -(dx + width);
            q->x1 = ROT_PROJECT(x, g_CosTable256, -dx, -dy, back, 192);
            q->y1 = ROT_PROJECT(y, g_SinTable, -dx, -dy, back, 192);
            q->x0 = ROT_PROJECT(x, g_CosTable256, (width + dx), -dy, angle, 64);
            q->y0 = ROT_PROJECT(y, g_SinTable, (width + dx), -dy, angle, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, -dx, (height + dy), back, 64);
            q->y3 = ROT_PROJECT(y, g_SinTable, -dx, (height + dy), back, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, (width + dx), (height + dy), angle, 192);
            q->y2 = ROT_PROJECT(y, g_SinTable, (width + dx), (height + dy), angle, 192);
        }
#ifdef VERSION_EU
        if (*(volatile u16 *)&q->y0 < 256 || *(volatile u16 *)&q->y1 < 256 ||
            *(volatile u16 *)&q->y2 < 256 || *(volatile u16 *)&q->y3 < 256) {
#elif defined(VERSION_JP)
        if (*(volatile u16 *)&q->y0 <= 240 || *(volatile u16 *)&q->y1 <= 240 ||
            *(volatile u16 *)&q->y2 <= 240 || *(volatile u16 *)&q->y3 <= 240) {
#else
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
#endif
#ifdef VERSION_JP
            if (*(volatile u16 *)&q->x0 <= 320 || *(volatile u16 *)&q->x1 <= 320 ||
                *(volatile u16 *)&q->x2 <= 320 || *(volatile u16 *)&q->x3 <= 320) {
#else
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
#endif
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->renderFlags >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) {
                ((u16 *)&q->uv0)[1] = obj->clut;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->fixedDepth) {
                    offset = obj->depth * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = sp_ProjZ;
                    offset = (obj->depth + z) * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
        part++;
    } while (--sp_RenderTemp);
}

/* Project object origin with GTE and draw rotated scaled billboard quads mirrored by facing. */
void Render_DrawRotScaledBillboardParts(Obj *obj) {
    s32 clipped;
    s32 screen;
    u16 x, y;
    s16 *frame;
    ScreenPart *part;
    s32 scale;
    u16 back, angle;
    ScreenQuad *q;
    s32 visible, failed;

    if (!obj->anim) {
        return;
    }
    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    {
        s16 *base = *(s16 * volatile *)&obj->model;
        u16 *anim = *(u16 * volatile *)&obj->anim;
        screen = sp_ProjXY;
        frame = base + *anim * 2;
    }
    y = (u32)screen >> 16;
    part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);
    sp_RenderTemp = frame[0];
    x = screen;
    if (obj->drawMode & 1) {
        switch (sp_FadeTarget & 1) {
        case 0:
            scale = (obj->scale * ((sp_CamPosZ - obj->z.h.i) * 7 + 0x1000)) >> 12;
            break;
        case 1:
            scale = (obj->scale * ((obj->x.h.i - sp_CamPosX) * 7 + 0x1000)) >> 12;
            break;
        }
    } else {
        scale = sp_DrawScale;
    }
    back = (obj->rot + 128) & 255;
    angle = obj->rot & 255;
    do {
        s32 dx = (u32)((s8)part->x * scale - 0x1800) >> 12;
        s32 dy = (u32)((s8)part->y * scale - 0x1800) >> 12;
        s32 width = (u32)(part->width * scale + 0x1800) >> 12;
        s32 height = (u32)(part->height * scale + 0x1800) >> 12;

        q = (ScreenQuad *)sp_NextPrim;
        if (obj->dirFlags & 1) {
            s16 x0 = dx;
            s16 y0 = dy;
            q->x0 = ROT_PROJECT(x, g_CosTable256, -x0, -y0, back, 192);
            q->y0 = ROT_PROJECT(y, g_SinTable, -x0, -y0, back, 192);
            q->x1 = ROT_PROJECT(x, g_CosTable256, (x0 + (s16)width), -y0, angle, 64);
            q->y1 = ROT_PROJECT(y, g_SinTable, (x0 + (s16)width), -y0, angle, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, -x0, (y0 + (s16)height), back, 64);
            q->y2 = ROT_PROJECT(y, g_SinTable, -x0, (y0 + (s16)height), back, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
            q->y3 = ROT_PROJECT(y, g_SinTable, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
        } else {
            s16 x0 = -(dx + width);
            s16 y0 = dy;
            q->x1 = ROT_PROJECT(x, g_CosTable256, -x0, -y0, back, 192);
            q->y1 = ROT_PROJECT(y, g_SinTable, -x0, -y0, back, 192);
            q->x0 = ROT_PROJECT(x, g_CosTable256, (x0 + (s16)width), -y0, angle, 64);
            q->y0 = ROT_PROJECT(y, g_SinTable, (x0 + (s16)width), -y0, angle, 64);
            q->x3 = ROT_PROJECT(x, g_CosTable256, -x0, (y0 + (s16)height), back, 64);
            q->y3 = ROT_PROJECT(y, g_SinTable, -x0, (y0 + (s16)height), back, 64);
            q->x2 = ROT_PROJECT(x, g_CosTable256, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
            q->y2 = ROT_PROJECT(y, g_SinTable, (x0 + (s16)width), (y0 + (s16)height), angle, 192);
        }
#ifdef VERSION_EU
        if (*(volatile u16 *)&q->y0 < 256 || *(volatile u16 *)&q->y1 < 256 ||
            *(volatile u16 *)&q->y2 < 256 || *(volatile u16 *)&q->y3 < 256) {
#elif defined(VERSION_JP)
        if (*(volatile u16 *)&q->y0 <= 240 || *(volatile u16 *)&q->y1 <= 240 ||
            *(volatile u16 *)&q->y2 <= 240 || *(volatile u16 *)&q->y3 <= 240) {
#else
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
#endif
#ifdef VERSION_JP
            if (*(volatile u16 *)&q->x0 <= 320 || *(volatile u16 *)&q->x1 <= 320 ||
                *(volatile u16 *)&q->x2 <= 320 || *(volatile u16 *)&q->x3 <= 320) {
#else
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
#endif
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->renderFlags >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) {
                ((u16 *)&q->uv0)[1] = obj->clut;
            }
            {
                u32 flag = 0x09000000;
                s32 offset;
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                if (obj->fixedDepth) {
                    offset = obj->depth * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                } else {
                    s32 z = sp_ProjZ;
                    offset = (obj->depth + z) * 4;
                    start = (u32)(sp_CurFrameBuffer + 16);
                    if (offset < 0) {
                        offset = 0;
                    }
                    entry = (u32 *)(offset + start);
                    if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                        failed = 1;
                    } else {
                        previous = *entry;
                        *entry = (u32)q;
                        q->tag = previous | flag;
                        failed = 0;
                    }
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
        part++;
    } while (--sp_RenderTemp);
}

/* Project object origin with GTE and draw visible multipart sprites with draw modes. */
void Render_DrawMultipartSprites(Obj *obj) {
    s32 clipped;
    u8 *mode;
    SprFrameRef *t;
    u8 *f;
    s32 n;
    s16 tpage;
    SprtPrim *p;
    s32 xy;

    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    t = (SprFrameRef *)obj->model;
    t += *(u16 *)obj->anim;
    mode = sp_NextPrim;
    f = PTR(obj, 0x3C) + t->off;
    n = t->unk0;
    tpage = A16(f, 6);
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + sp_ProjZ * 4 + (obj->depth * 4 + 0x10), mode);
    sp_NextPrim += 12;
    do {
        p = (SprtPrim *)sp_NextPrim;
        p->w = f[0xA];
        p->h = f[0xB];
        xy = sp_ProjXY;
        p->x = (s8)f[0xE] + xy;
        p->y = (s8)f[0xF] + (xy >> 16);
#ifdef VERSION_EU
        if (((u16)p->y <= 256 || (u16)(p->y + p->h) <= 256) &&
#else
        if (((u16)p->y <= 240 || (u16)(p->y + p->h) <= 240) &&
#endif
            ((u16)p->x <= 320 || (u16)(p->x + p->w) <= 320)) {
            SetSprt(p);
            SetSemiTrans(p, obj->renderFlags >> 7);
            p->code |= 1;
            *(u32 *)&p->u = *(u32 *)f;
            if (obj->renderFlags & 1) {
                p->clut = obj->clut;
            }
            AddPrim(sp_CurFrameBuffer + sp_ProjZ * 4 + (obj->depth * 4 + 0x10), p);
            sp_NextPrim += sizeof(SprtPrim);
        }
        f += 16;
        n--;
    } while (n);
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, obj->tpage + tpage, 0);
    AddPrim(sp_CurFrameBuffer + sp_ProjZ * 4 + (obj->depth * 4 + 0x10), mode);
    sp_NextPrim += 12;
}

/* Project object origin with GTE and draw shaded multipart sprites using unk6B brightness. */
void Render_DrawShadedMultipartSprites(Obj *obj) {
    s32 clipped;
    u8 *mode;
    SprFrameRef *t;
    u8 *f;
    s32 n;
    s16 tpage;
    SprtPrim *p;
    s32 xy;

    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
    t = (SprFrameRef *)obj->model;
    t += *(u16 *)obj->anim;
    mode = sp_NextPrim;
    f = PTR(obj, 0x3C) + t->off;
    n = t->unk0;
    tpage = A16(f, 6);
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + sp_ProjZ * 4 + (obj->depth * 4 + 0x10), mode);
    sp_NextPrim += 12;
    do {
        p = (SprtPrim *)sp_NextPrim;
        p->w = f[0xA];
        p->h = f[0xB];
        xy = sp_ProjXY;
        p->x = (s8)f[0xE] + xy;
        p->y = (s8)f[0xF] + (xy >> 16);
#ifdef VERSION_EU
        if (((u16)p->y <= 256 || (u16)(p->y + p->h) <= 256) &&
#else
        if (((u16)p->y <= 240 || (u16)(p->y + p->h) <= 240) &&
#endif
            ((u16)p->x <= 320 || (u16)(p->x + p->w) <= 320)) {
            SetSprt(p);
            SetSemiTrans(p, obj->renderFlags >> 7);
            p->code |= 1;
            *(u32 *)&p->u = *(u32 *)f;
            if (obj->renderFlags & 1) {
                p->clut = obj->clut;
            }
            SetShadeTex(p, 0);
            p->r = obj->brightness;
            p->g = obj->brightness;
            p->b = obj->brightness;
            AddPrim(sp_CurFrameBuffer + sp_ProjZ * 4 + (obj->depth * 4 + 0x10), p);
            sp_NextPrim += sizeof(SprtPrim);
        }
        f += 16;
        n--;
    } while (n);
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, obj->tpage + tpage, 0);
    AddPrim(sp_CurFrameBuffer + sp_ProjZ * 4 + (obj->depth * 4 + 0x10), mode);
    sp_NextPrim += 12;
}

/* Project an object's 4 local vertices via GTE and submit a textured quad if visible. */
void Render_DrawProjectedQuad(Obj *obj) {
    GteMatrix *m = &sp_WorkMatrix;
    GteSVec *v;
    ScreenQuad *q;
    s32 visible, failed;

    Gte_CopyBaseCameraMatrix(m);
    v = &sp_GteVecIn;
    v->x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
    sp_GteVecIn.z = obj->z.h.i;
    SetRotMatrix(&sp_ViewCam.mat);
    ApplyRotMatrix(v, m->t);
    m->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetTransMatrix(m);
    {
        u8 *p0 = (u8 *)obj + 0xB4;
        u8 *p1 = (u8 *)obj + 0xBC;
        u8 *p2 = (u8 *)obj + 0xC4;
        u8 *p3 = (u8 *)obj + 0xCC;

        q = (ScreenQuad *)sp_NextPrim;
        gte_ldv3(p0, p1, p2);
        gte_rtpt();
        gte_stsxy3_m(q->x0, q->x1, q->x2);
        gte_ldv0(p3);
    }
    gte_rtps();
    gte_avsz4();
    gte_stotz(&sp_ProjXY);
    gte_stsxy(&q->x3);
#ifdef VERSION_EU
    if (*(volatile u16 *)&q->y0 < 256 || *(volatile u16 *)&q->y1 < 256 ||
        *(volatile u16 *)&q->y2 < 256 || *(volatile u16 *)&q->y3 < 256) {
#elif defined(VERSION_JP)
    if (*(volatile u16 *)&q->y0 <= 240 || *(volatile u16 *)&q->y1 <= 240 ||
        *(volatile u16 *)&q->y2 <= 240 || *(volatile u16 *)&q->y3 <= 240) {
#else
    if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
        *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
#endif
#ifdef VERSION_JP
        if (*(volatile u16 *)&q->x0 <= 320 || *(volatile u16 *)&q->x1 <= 320 ||
            *(volatile u16 *)&q->x2 <= 320 || *(volatile u16 *)&q->x3 <= 320) {
#else
        if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
            *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
#endif
            visible = 1;
        } else {
            visible = 0;
        }
    } else {
        visible = 0;
    }
    if (visible) {
        s16 *frame = (s16 *)obj->model + *(u16 *)obj->anim * 2;
        ScreenPart *part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);

        q->code = 0x2D;
        SetSemiTrans(q, obj->renderFlags >> 7);
        q->uv0 = part->uv0;
        q->uv1 = part->uv1;
        q->uv2 = part->uv2;
        q->uv3 = part->uv3;
        ((u16 *)&q->uv1)[1] += obj->tpage;
        if (obj->renderFlags & 1) {
            ((u16 *)&q->uv0)[1] = obj->clut;
        }
        {
            s32 z;
            u32 flag;
            s32 offset;
            register u32 start asm("v0");
            u32 *entry;
            u32 previous;

            do {
                z = sp_ProjXY;
            } while (0);
            flag = 0x09000000;
            offset = (obj->depth + z) * 4;
            start = (u32)(sp_CurFrameBuffer + 16);
            if (offset < 0) {
                offset = 0;
            }
            entry = (u32 *)(offset + start);
            if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                failed = 1;
            } else {
                previous = *entry;
                *entry = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            sp_NextPrim += sizeof(*q);
        }
    }
}

/* Save and drain the queue at sp_ObjList2 or replay its saved entries. */
void DrawQueue_FlushList21C(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (sp_FadeLevel) {
        count = sp_VisListCount;
        queue = sp_VisList;
        while (count) {
            obj = *queue++;
            count--;
            if (obj->drawMode == 13) {
                switch (g_PlayerType) {
                case 0:
                    Render_DrawShadedMultipartSprites(obj);
                    break;
                case 1:
                    info_DrawSpriteParts(obj);
                    break;
                case 2:
                    info2_DrawSpriteParts(obj);
                    break;
                case 3:
                    info3_DrawSpriteParts(obj);
                    break;
                }
            } else {
                Render_DispatchObjects(obj);
            }
        }
    } else {
        sp_VisListCount = sp_ObjList2Count;
        sp_VisList = sp_ObjList2;
        while (sp_ObjList2Count) {
            obj = *sp_ObjList2++;
            sp_ObjList2Count--;
            if (obj->inView) {
                if (obj->drawMode == 13) {
                    switch (g_PlayerType) {
                    case 0:
                        Render_DrawShadedMultipartSprites(obj);
                        break;
                    case 1:
                        info_DrawSpriteParts(obj);
                        break;
                    case 2:
                        info2_DrawSpriteParts(obj);
                        break;
                    case 3:
                        info3_DrawSpriteParts(obj);
                        break;
                    }
                } else {
                    Render_DispatchObjects(obj);
                }
            }
        }
    }
}

void Render_DrawScoreDigits(Obj *);
void x00_DrawFrameTransQuadExpand(Obj *);
void Render_DrawScreenSpaceParts(Obj *);
void Render_DrawRotatedTintedParts(Obj *);
void Render_DrawObjWindow(u8 *);
void Render_DrawShadedTransQuad(Obj *);
void Render_DrawMultipartSprites(Obj *);
void x00_SubmitTexQuadExtendRight(Obj *);
void common_DrawTransQuadG4(Obj *);
void x14_XformSubmitSemiTransparentGouraud(Obj *);
void x14_XformSubmitSemiTransparentGouraud2(Obj *);

/* Save and drain the sprite queue or replay its saved entries. */
void DrawQueue_FlushSpriteList(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (sp_FadeLevel) {
        count = sp_ObjList3SavedCount;
        queue = sp_ObjList3Saved;
        while (count) {
            obj = *queue++;
            count--;
            switch (Render_SelectMode(obj)) {
            case 0:
                Render_DrawBillboardParts(obj);
                break;
            case 2:
                Render_DrawRotatedBillboardParts(obj);
                break;
            case 4:
                Render_DrawScoreDigits(obj);
                break;
            case 5:
                x00_DrawFrameTransQuadExpand(obj);
                break;
            case 6:
                Render_DrawProjectedQuad(obj);
                break;
            case 7:
                Render_DrawScreenSpaceParts(obj);
                break;
            case 8:
                Render_DrawRotatedTintedParts(obj);
                break;
            case 1:
            case 9:
                Render_DrawScaledBillboardParts(obj);
                break;
            case 10:
                Text_DrawList(obj);
                break;
            case 3:
            case 11:
                Render_DrawRotScaledBillboardParts(obj);
                break;
            case 12:
                Render_DrawObjWindow((u8 *)obj);
                break;
            case 13:
                switch (g_PlayerType) {
                case 0:
                    Render_DrawShadedMultipartSprites(obj);
                    break;
                case 1:
                    info_DrawSpriteParts(obj);
                    break;
                case 2:
                    info2_DrawSpriteParts(obj);
                    break;
                case 3:
                    info3_DrawSpriteParts(obj);
                    break;
                }
                /* fall through */
            case 14:
                Render_DrawShadedTransQuad(obj);
                break;
            case 16:
                Render_DrawMultipartSprites(obj);
                break;
            case 17:
                x00_SubmitTexQuadExtendRight(obj);
                break;
            case 18:
                x14_DoubleScaleAdjustmentsTintTex(obj);
                break;
#ifndef VERSION_JP
            case 19:
                common_DrawTransQuadG4(obj);
                break;
            case 20:
                x14_XformSubmitSemiTransparentGouraud(obj);
                break;
            case 21:
                x14_XformSubmitSemiTransparentGouraud2(obj);
                break;
            case 22:
                Render_DrawModelParityRot((u8 *)obj);
                break;
#endif
            }
        }
    } else {
        sp_ObjList3SavedCount = sp_ObjList3Count;
        sp_ObjList3Saved = sp_ObjList3;
        while (sp_ObjList3Count) {
            obj = *sp_ObjList3++;
            sp_ObjList3Count--;
            if (obj->inView) {
                switch (Render_SelectMode(obj)) {
                case 0:
                    Render_DrawBillboardParts(obj);
                    break;
                case 2:
                    Render_DrawRotatedBillboardParts(obj);
                    break;
                case 4:
                    Render_DrawScoreDigits(obj);
                    break;
                case 5:
                    x00_DrawFrameTransQuadExpand(obj);
                    break;
                case 6:
                    Render_DrawProjectedQuad(obj);
                    break;
                case 7:
                    Render_DrawScreenSpaceParts(obj);
                    break;
                case 8:
                    Render_DrawRotatedTintedParts(obj);
                    break;
                case 1:
                case 9:
                    Render_DrawScaledBillboardParts(obj);
                    break;
                case 10:
                    Text_DrawList(obj);
                    break;
                case 3:
                case 11:
                    Render_DrawRotScaledBillboardParts(obj);
                    break;
                case 12:
                    Render_DrawObjWindow((u8 *)obj);
                    break;
                case 13:
                    switch (g_PlayerType) {
                    case 0:
                        Render_DrawShadedMultipartSprites(obj);
                        break;
                    case 1:
                        info_DrawSpriteParts(obj);
                        break;
                    case 2:
                        info2_DrawSpriteParts(obj);
                        break;
                    case 3:
                        info3_DrawSpriteParts(obj);
                        break;
                    }
                    break;
                case 14:
                    Render_DrawShadedTransQuad(obj);
                    break;
                case 16:
                    Render_DrawMultipartSprites(obj);
                    break;
                case 17:
                    x00_SubmitTexQuadExtendRight(obj);
                    break;
                case 18:
                    x14_DoubleScaleAdjustmentsTintTex(obj);
                    break;
#ifndef VERSION_JP
                case 19:
                    common_DrawTransQuadG4(obj);
                    break;
                case 20:
                    x14_XformSubmitSemiTransparentGouraud(obj);
                    break;
                case 21:
                    x14_XformSubmitSemiTransparentGouraud2(obj);
                    break;
                case 22:
                    Render_DrawModelParityRot((u8 *)obj);
                    break;
#endif
                }
            }
        }
    }
}

typedef struct {
    s16 active;
    s16 unk2;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    u8 pad[8];
} ScoreSlotEntry;

typedef struct {
    ScoreSlotEntry digits[6];
    ScoreSlotEntry tail;
} ScoreSlotBlock;

typedef struct {
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    u8 pad[0x84];
} ScoreSlotTail;

extern ScoreSlotTail g_ScoreSlotTails[];

/* Project object origin with GTE and draw the 6 active score digits plus trailing label. */
void Render_DrawScoreDigits(Obj *obj) {
    s32 clipped;
    s16 sx;
    s32 sy;
    s32 i;
    ScoreSlotBlock *slots;
    WinPolyFT4 *q;
    u8 *part;
    s32 failed;

    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
#ifdef VERSION_JP
    sx = sp_ProjXY;
    sy = (u32)sp_ProjXY >> 16;
    i = 0;
    slots = (ScoreSlotBlock *)g_ScorePopupPool;
    for (; i < 6; i++) {
#else
    slots = (ScoreSlotBlock *)g_ScorePopupPool;
    sx = sp_ProjXY;
    sy = (u32)sp_ProjXY >> 16;
    for (i = 0; i < 6; i++) {
#endif
        if (((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->auxParamA]))->active > 0) {
            s16 *frame = (s16 *)obj->model;
            s16 *anim = (*(s16 ***)g_Pool214Stack)[((u16 *)&obj->animSelect)[i]];

            q = (WinPolyFT4 *)sp_NextPrim;
            frame += anim[0] * 2;
            part = (u8 *)(*(volatile s32 *)&obj->model + frame[1]);
            q->code = 0x2D;
            SetSemiTrans(q, 0);
            {
                /* Keep UV loads in v0/a0/v1/a1 and results in v1/v0 to match retail order. */
                register u32 u asm("v0") = *(volatile u8 *)(part + 0);
                register u32 v asm("a0") = *(volatile u8 *)(part + 1);
                register u32 w asm("v1") = *(volatile u8 *)(part + 0xA);
                register u32 h asm("a1") = *(volatile u8 *)(part + 0xB);
                register u32 u1 asm("v1");
                register u32 v2 asm("v0");

                *(volatile u8 *)&q->u0 = u;
                /* Identical-arm branch collapses in jump2 after keeping u0 store before w + u. */
                if (obj) {
                    u1 = w + u;
                    *(volatile u8 *)&q->u2 = u;
                    v2 = v + h;
                    *(volatile u8 *)&q->v0 = v;
                    *(volatile u8 *)&q->u1 = u1;
                    *(volatile u8 *)&q->v1 = v;
                    *(volatile u8 *)&q->v2 = v2;
                    *(volatile u8 *)&q->u3 = u1;
                    *(volatile u8 *)&q->v3 = v2;
                } else {
                    u1 = w + u;
                    *(volatile u8 *)&q->u2 = u;
                    v2 = v + h;
                    *(volatile u8 *)&q->v0 = v;
                    *(volatile u8 *)&q->u1 = u1;
                    *(volatile u8 *)&q->v1 = v;
                    *(volatile u8 *)&q->v2 = v2;
                    *(volatile u8 *)&q->u3 = u1;
                    *(volatile u8 *)&q->v3 = v2;
                }
            }
            q->x0 = sx + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->auxParamA]))->x0 / 100;
            q->y0 = sy + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->auxParamA]))->y0 / 100;
            q->x1 = sx + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->auxParamA]))->x1 / 100;
            {
                register u16 x0 asm("a0") = *(volatile u16 *)&q->x0;
                *(volatile u16 *)&q->x2 = x0;
                q->y1 = *(volatile u16 *)&q->y0;
            }
            q->y2 = sy + (s16)((ScoreSlotEntry *)(i * sizeof(ScoreSlotEntry) + (u32)&slots[*(u16 *)&obj->auxParamA]))->y1 / 100;
            q->x3 = q->x1;
            q->y3 = q->y2;
            q->tpage = obj->tpage;
            q->clut = *(u16 *)(part + 2);
            {
                s32 z = obj->depth * 4;
                u8 *ot = sp_CurFrameBuffer;
                u32 flag = 0x09000000;

                if (z < 0) {
                    z = 0;
                }
                z += (s32)ot;
                if ((u32)((u8 *)z - sp_CurFrameBuffer) >= 0xCA0) {
                    failed = 1;
                } else {
                    u32 previous = *(u32 *)z;
                    *(u32 *)z = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
    }
    {
        /* Keep frame pointer in a2 and part base in v1 to match retail registers. */
        register s16 *frame asm("a2") = (s16 *)obj->model;
        register s16 *anim asm("v0") = (s16 *)g_HudGaugeSpritePtr;
        register u8 *part_base asm("v1");

        q = (WinPolyFT4 *)sp_NextPrim;
        part_base = (u8 *)(*(volatile s32 *)&obj->model);
        frame += anim[0] * 2;
        part = part_base + frame[1];
        q->code = 0x2D;
        SetSemiTrans(q, 0);
        {
            register u32 u asm("v0") = *(volatile u8 *)(part + 0);
            register u32 v asm("a0") = *(volatile u8 *)(part + 1);
            register u32 w asm("v1") = *(volatile u8 *)(part + 0xA);
            register u32 h asm("a1") = *(volatile u8 *)(part + 0xB);
            register u32 u1 asm("v1");
            register u32 v2 asm("v0");

            *(volatile u8 *)&q->u0 = u;
            /* Identical-arm branch collapses in jump2 after keeping u0 store before w + u. */
            if (obj) {
                u1 = w + u;
                *(volatile u8 *)&q->u2 = u;
                v2 = v + h;
                *(volatile u8 *)&q->v0 = v;
                *(volatile u8 *)&q->u1 = u1;
                *(volatile u8 *)&q->v1 = v;
                *(volatile u8 *)&q->v2 = v2;
                *(volatile u8 *)&q->u3 = u1;
                *(volatile u8 *)&q->v3 = v2;
            } else {
                u1 = w + u;
                *(volatile u8 *)&q->u2 = u;
                v2 = v + h;
                *(volatile u8 *)&q->v0 = v;
                *(volatile u8 *)&q->u1 = u1;
                *(volatile u8 *)&q->v1 = v;
                *(volatile u8 *)&q->v2 = v2;
                *(volatile u8 *)&q->u3 = u1;
                *(volatile u8 *)&q->v3 = v2;
            }
        }
        q->x0 = sx + (s16)g_ScoreSlotTails[*(u16 *)&obj->auxParamA].x0 / 100;
        q->y0 = sy + (s16)g_ScoreSlotTails[*(u16 *)&obj->auxParamA].y0 / 100;
        q->x1 = sx + (s16)g_ScoreSlotTails[*(u16 *)&obj->auxParamA].x1 / 100;
        {
            register u16 x0 asm("a0") = *(volatile u16 *)&q->x0;
            *(volatile u16 *)&q->x2 = x0;
            q->y1 = *(volatile u16 *)&q->y0;
        }
        q->y2 = sy + (s16)g_ScoreSlotTails[*(u16 *)&obj->auxParamA].y1 / 100;
        q->x3 = q->x1;
        q->y3 = q->y2;
        q->tpage = obj->tpage;
        q->clut = *(u16 *)(part + 2);
        {
            s32 z = obj->depth * 4;
            u8 *ot = sp_CurFrameBuffer;
            u32 flag = 0x09000000;

            if (z < 0) {
                z = 0;
            }
            z += (s32)ot;
            if ((u32)((u8 *)z - sp_CurFrameBuffer) >= 0xCA0) {
                failed = 1;
            } else {
                u32 previous = *(u32 *)z;
                *(u32 *)z = (u32)q;
                q->tag = previous | flag;
                failed = 0;
            }
        }
        if (!failed) {
            sp_NextPrim += sizeof(*q);
        }
    }
}

/* Draw visible animation parts as screen-space quads, mirroring by facing. */
void Render_DrawScreenSpaceParts(Obj *obj) {
    s16 *frame = (s16 *)obj->model + *(u16 *)obj->anim * 2;
    /* Reload the frame base before adding the part offset. */
    ScreenPart *part = (ScreenPart *)(*(volatile s32 *)&obj->model + frame[1]);
    s32 count = frame[0];
    ScreenQuad *q;
    s32 visible, failed;

    do {
        q = (ScreenQuad *)sp_NextPrim;
        /* Both orientations reload the first vertex around the width read.
           Reusing v0 for X keeps the second read after the X2 store. */
        if (obj->dirFlags & 1) {
            q->x0 = obj->x.h.i + (s8)part->x;
            q->y0 = obj->y.h.i + (s8)part->y;
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x + width;
            }
        } else {
            q->x0 = obj->x.h.i - (s8)part->x;
            q->y0 = obj->y.h.i + (s8)part->y;
            {
                register u32 x asm("v0") = *(volatile u16 *)&q->x0;
                u32 width = part->width;
                u32 y = *(volatile u16 *)&q->y0;

                q->x2 = x;
                x = (u16)q->x0;
                q->y1 = y;
                q->x1 = x - width;
            }
        }
        /* Finish the bottom edge in order before reloading the clip coordinates. */
        do {
            u32 height = part->height;
            q->y2 = q->y0 + height;
        } while (0);
        do {
            q->x3 = q->x1;
            q->y3 = q->y2;
        } while (0);
#ifdef VERSION_EU
        if (*(volatile u16 *)&q->y0 < 256 || *(volatile u16 *)&q->y1 < 256 ||
            *(volatile u16 *)&q->y2 < 256 || *(volatile u16 *)&q->y3 < 256) {
#elif defined(VERSION_JP)
        if (*(volatile u16 *)&q->y0 <= 240 || *(volatile u16 *)&q->y1 <= 240 ||
            *(volatile u16 *)&q->y2 <= 240 || *(volatile u16 *)&q->y3 <= 240) {
#else
        if (*(volatile u16 *)&q->y0 < 224 || *(volatile u16 *)&q->y1 < 224 ||
            *(volatile u16 *)&q->y2 < 224 || *(volatile u16 *)&q->y3 < 224) {
#endif
#ifdef VERSION_JP
            if (*(volatile u16 *)&q->x0 <= 320 || *(volatile u16 *)&q->x1 <= 320 ||
                *(volatile u16 *)&q->x2 <= 320 || *(volatile u16 *)&q->x3 <= 320) {
#else
            if (*(volatile u16 *)&q->x0 < 320 || *(volatile u16 *)&q->x1 < 320 ||
                *(volatile u16 *)&q->x2 < 320 || *(volatile u16 *)&q->x3 < 320) {
#endif
                visible = 1;
            } else {
                visible = 0;
            }
        } else {
            visible = 0;
        }
        if (visible) {
            q->code = 0x2D;
            SetSemiTrans(q, obj->renderFlags >> 7);
            q->uv0 = part->uv0;
            q->uv1 = part->uv1;
            q->uv2 = part->uv2;
            q->uv3 = part->uv3;
            ((u16 *)&q->uv1)[1] += obj->tpage;
            if (obj->renderFlags & 1) {
                ((u16 *)&q->uv0)[1] = obj->clut;
            }
            {
                s32 z;
                u32 flag;
                s32 offset;
                /* Keep the table base in v0 so the offset is added first. */
                register u32 start asm("v0");
                u32 *entry;
                u32 previous;

                /* Read depth before loading the packet length. Otherwise GCC
                   moves the length into the palette branch delay slot. */
                do {
                    z = obj->z.h.i;
                } while (0);
                flag = 0x09000000;
                offset = (obj->depth + z) * 4;
                start = (u32)(sp_CurFrameBuffer + 16);
                if (offset < 0) {
                    offset = 0;
                }
                entry = (u32 *)(offset + start);
                if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
                    failed = 1;
                } else {
                    previous = *entry;
                    *entry = (u32)q;
                    q->tag = previous | flag;
                    failed = 0;
                }
            }
            if (!failed) {
                sp_NextPrim += sizeof(*q);
            }
        }
        part++;
    } while (--count);
}

/* Draw the object's text list with per-entry palettes, then pass on its rectangle. */
void Text_DrawList(void *p) {
    Obj *obj = p;
    DrawEnvBuf env;
    LocalC258 s;
    SprtPrim *spr;
    /* The packet copy uses aligned words. */
    typedef union { SprtPrim sprite; u32 words[5]; } TextPacket;
    typedef struct { u16 unkC8, list; } TextSelector;
    TextPacket *packet;
    u8 *mode;
    s32 i;
    s16 id;

#define TEXT_LIST (((TextSelector *)&obj->padC8)->list)
    GetDrawEnv(&env);
    i = 0;
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, (u16)env.tpage, 0);
    AddPrim(sp_CurFrameBuffer + 8, mode);
    sp_NextPrim += 12;
    /* Fixed sprite buffer without a sprite symbol. The matrix alias adds an address instruction. */
    spr = (SprtPrim *)0x1F800000;
    for (; i < g_TextListHeaders[TEXT_LIST].count; i++) {
        id = g_TextDisplayLists[TEXT_LIST][i].id;
        if (id & 0x8000) {
            g_TextDisplayLists[TEXT_LIST][i].id = id & 0x7FFF;
            continue;
        }
        if ((id & 0x4000) && obj->timer2 >= 31) {
            continue;
        }
        SetSprt(spr);
        spr->b = spr->g = spr->r = 128;
        id &= 0xFFF;
        if (!g_ImageSlots[id].attr) {
            spr->x = g_TextListHeaders[TEXT_LIST].x + g_TextDisplayLists[TEXT_LIST][i].x;
#ifdef VERSION_JP
            if (g_ImageSlots[id].advance > 10) {
                spr->y = g_TextListHeaders[TEXT_LIST].y + g_TextDisplayLists[TEXT_LIST][i].y - 2;
            } else {
                spr->y = g_TextListHeaders[TEXT_LIST].y + g_TextDisplayLists[TEXT_LIST][i].y;
            }
#else
            spr->y = g_TextListHeaders[TEXT_LIST].y + g_TextDisplayLists[TEXT_LIST][i].y;
#endif
        } else {
            spr->x = g_TextListHeaders[TEXT_LIST].x + g_TextDisplayLists[TEXT_LIST][i].x - 7;
            spr->y = g_TextListHeaders[TEXT_LIST].y + g_TextDisplayLists[TEXT_LIST][i].y - 9;
        }
        spr->u = g_ImageSlots[id].x * 4;
        spr->v = g_ImageSlots[id].y;
        spr->w = g_ImageSlots[id].advance;
        spr->h = g_ImageSlots[id].height;
        spr->clut = g_TextDisplayLists[TEXT_LIST][i].clut;
        packet = (TextPacket *)sp_NextPrim;
        *packet = *(TextPacket *)spr;
        AddPrim(sp_CurFrameBuffer + 8, packet);
        sp_NextPrim += sizeof(SprtPrim);
    }
#undef TEXT_LIST
#ifndef VERSION_EU
    if (GetGraphType() != 1) {
        GetGraphType();
    }
#endif
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + 8, mode);
    s.m = obj->workA;
    s.r[0] = *(s16 *)&obj->groundAttr;
    s.r[1] = *(s16 *)&obj->padBF[1];
    s.r[2] = *(s16 *)&obj->pantsType;
    s.r[3] = obj->clut2;
    sp_NextPrim += 12;
    Gfx_DrawWindow(&s, 0, obj->tpage);
}

/* Build a small parameter block from obj fields 0xBE..0xC4 and call Gfx_DrawWindow (probably draws a rectangle/window). */
void Render_DrawObjWindow(u8 *a0) {
    u8 unused[0x60];
    LocalC258 s;
#ifdef VERSION_JP
    SprtPrim *p;
    u8 *mode;
    s32 page;
#endif
    Text_DrawListFiltered(*(u16 *)(a0 + 0xCA));
#ifdef VERSION_JP
    if (*(u16 *)(a0 + 0xB6) == 0 || *(u16 *)(a0 + 0xB6) == 3) {
        p = (SprtPrim *)sp_NextPrim;
        SetSprt(p);
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p->x = *(u16 *)(a0 + 0xBE) + *(u16 *)(a0 + 0xC2) - 48;
        p->y = *(u16 *)(a0 + 0xC0) + (*(u16 *)(a0 + 0xC4) >> 1) - 5;
        p->u = 0x38;
        p->v = 0x86;
        p->w = 0x28;
        p->h = 0x0A;
        p->clut = GetClut(0x160, 0x1E4);
        AddPrim(sp_CurFrameBuffer + 8, p);
        sp_NextPrim += sizeof(SprtPrim);
        mode = sp_NextPrim;
        page = GetGraphType() == 1 || GetGraphType() == 2 ? 36 : 20;
        SetDrawMode(mode, 0, 0, page, 0);
        AddPrim(sp_CurFrameBuffer + 8, mode);
        sp_NextPrim += 12;
    }
#endif
    s.m = -1;
    s.r[0] = *(u16 *)(a0 + 0xBE);
    s.r[1] = *(u16 *)(a0 + 0xC0);
    s.r[2] = *(u16 *)(a0 + 0xC2);
    s.r[3] = *(u16 *)(a0 + 0xC4);
    Gfx_DrawWindow(&s, 0, *(s16 *)(a0 + 0x1E));
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} WinSprt;

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} WinTile;

typedef struct {
    u8 u, v;
} WinCornerUV;

typedef struct {
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
} WinEdgeUV;

typedef struct {
    u16 u, v, w, h;
} WinPtrUV;

extern WinCornerUV g_WinCornerUVs[4];
extern WinEdgeUV g_WinEdgeUVs[4];
extern WinPtrUV g_WinPtrUVs[8];

/* Draw a window with an optional pointer, textured borders and a solid interior. */
void Gfx_DrawWindow(arg0, palette, tpage)
void *arg0;
s16 palette;
s16 tpage;
{
    /* Keep the window descriptor in s1 and selector shifts in a1/a0 to match the prologue. */
    register LocalC258 *p asm("s1") = (LocalC258 *)arg0;
    u8 unused[0x60];
    s16 pts[4][8];
    WinSprt *spr;
    WinPolyFT4 *ft4;
    WinTile *tile;
    s32 i;
    register u32 sel asm("a1");
    register s32 ssel asm("a0");

    sel = *(u16 *)&p->m;
    ssel = sel << 16;
    ft4 = (WinPolyFT4 *)0x1F800014;
    spr = (WinSprt *)0x1F800000;
    tile = (WinTile *)0x1F80003C;

    if ((ssel >> 16) != -1) {
#ifdef VERSION_JP
        s32 dir;
        {
            s16 px, py;
            register s16 pw asm("t1");
            s16 ph;
            dir = ssel >> 28;
            if (sel) {
                ((u8 *)0x1F800014)[3] = 9;
                ((WinPolyFT4 *)0x1F800014)->code = 0x2C;
                ((WinPolyFT4 *)0x1F800014)->r = 0x80;
                ((WinPolyFT4 *)0x1F800014)->g = 0x80;
                ((WinPolyFT4 *)0x1F800014)->b = 0x80;
            } else {
                ((u8 *)0x1F800014)[3] = 9;
                ((WinPolyFT4 *)0x1F800014)->code = 0x2C;
                ((WinPolyFT4 *)0x1F800014)->r = 0x80;
                ((WinPolyFT4 *)0x1F800014)->g = 0x80;
                ((WinPolyFT4 *)0x1F800014)->b = 0x80;
            }
            switch (dir) {
#else
        s32 dir = ssel >> 28;
        if ((u32)dir < 8) {
            /* Keep pointer width in a2 so pointer height stays in a3 across the UV block. */
            s16 px, py;
            register s16 pw asm("a2");
            s16 ph;
            ((u8 *)0x1F800014)[3] = 9;
            ((WinPolyFT4 *)0x1F800014)->code = 0x2C;
            ((WinPolyFT4 *)0x1F800014)->r = 0x80;
            ((WinPolyFT4 *)0x1F800014)->g = 0x80;
            ((WinPolyFT4 *)0x1F800014)->b = 0x80;
            switch (dir) {
#endif
            case 0:
                pw = 8;
                ph = 16;
                px = p->r[0] + (s16)p->r[2] / 2 - 4;
                py = p->r[1] + p->r[3] - 6;
                break;
            case 1:
                pw = 16;
                ph = 16;
                px = p->r[0] + 8;
                py = p->r[1] + p->r[3] - 8;
                break;
            case 2:
                pw = 16;
                ph = 8;
                px = p->r[0] - 9;
                py = p->r[1] + (s16)p->r[3] / 2 - 6;
                break;
            case 3:
                pw = 16;
                ph = 16;
                px = p->r[0] + 8;
                py = p->r[1] - 9;
                break;
            case 4:
                pw = 8;
                ph = 16;
                px = p->r[0] + (s16)p->r[2] / 2 - 4;
                py = p->r[1] - 10;
                break;
            case 5:
                pw = 16;
                ph = 16;
                px = p->r[0] + p->r[2] - 24;
                py = p->r[1] - 9;
                break;
            case 6:
                pw = 16;
                ph = 8;
                px = p->r[0] + p->r[2] - 4;
                py = p->r[1] + (s16)p->r[3] / 2 - 6;
                break;
            case 7:
                pw = 16;
                ph = 16;
                px = p->r[0] + p->r[2] - 24;
                py = p->r[1] + p->r[3] - 8;
                break;
            }
            {
                /* Hold px + pw in v0 so py stays in v1 instead of swapping to v0. */
                register s16 x1 asm("v0") = px + pw;
                ft4->x1 = x1;
                ft4->x3 = x1;
#ifdef VERSION_JP
                ft4->x0 = px;
                ft4->x2 = px;
                ft4->y0 = py;
                ft4->y1 = py;
#else
                ft4->y0 = py;
                ft4->y1 = py;
                ft4->x0 = px;
                ft4->x2 = px;
#endif
                ft4->y2 = py + ph;
                ft4->y3 = py + ph;
            }
            {
                u8 tw;
                u8 v1;
                u8 v2;
                u8 u0b;
                u8 u1v;
                /* Keep GetClut's X argument in a0 across the scheduling-boundary folds below. */
                register s32 cx asm("a0");
                s32 pal;
                ft4->u0 = g_WinPtrUVs[dir].u;
                ft4->v0 = g_WinPtrUVs[dir].v;
                cx = 0x160;
                ph = g_WinPtrUVs[dir].h;
                tw = g_WinPtrUVs[dir].w;
                ft4->u2 = ft4->u0;
                v1 = ft4->v0;
                pal = palette;
                u0b = ft4->u0;
                /* Identical arms collapse in jump2 after sched2, keeping the palette add and v1 store in order. */
                if (p) {
                    pal = pal + 0x1E3;
                } else {
                    pal = pal + 0x1E3;
                }
                ft4->v1 = v1;
                if (p) {
                    u1v = u0b + tw;
                } else {
                    u1v = u0b + tw;
                }
                ft4->u1 = u1v;
                v2 = ph + ft4->v0;
                ft4->v2 = v2;
                ft4->v3 = v2;
                ft4->u3 = ft4->u1;
                ft4->clut = GetClut(cx, pal);
            }
            ft4->tpage = tpage;
            {
                WinPolyFT4 *dst = (WinPolyFT4 *)sp_NextPrim;
                *dst = *ft4;
                AddPrim(sp_CurFrameBuffer + 8, dst);
                sp_NextPrim += sizeof(WinPolyFT4);
            }
        }
    }

    pts[0][0] = p->r[0];
    pts[0][1] = p->r[1];
    pts[1][0] = p->r[0] + p->r[2] - 8;
    pts[1][1] = p->r[1];
    pts[2][0] = p->r[0];
    pts[2][1] = p->r[1] + p->r[3] - 8;
    pts[3][0] = p->r[0] + p->r[2] - 8;
    pts[3][1] = p->r[1] + p->r[3] - 8;

    for (i = 0; i < 4; i++) {
        WinSprt *dst;
        SetSprt(spr);
        spr->r = 0x80;
        spr->g = 0x80;
        spr->b = 0x80;
        spr->x = pts[i][0];
        spr->y = pts[i][1];
        spr->u = g_WinCornerUVs[i].u;
        spr->v = g_WinCornerUVs[i].v;
        spr->w = 8;
        spr->h = 8;
        spr->clut = GetClut(0x160, palette + 0x1E3);
        dst = (WinSprt *)sp_NextPrim;
        *dst = *spr;
        AddPrim(sp_CurFrameBuffer + 8, dst);
        sp_NextPrim += sizeof(WinSprt);
    }

    pts[0][0] = p->r[0] + 8;
    pts[0][1] = p->r[1];
    pts[0][2] = p->r[0] + p->r[2] - 8;
    pts[0][3] = p->r[1];
    pts[0][4] = p->r[0] + 8;
    pts[0][5] = p->r[1] + 8;
    pts[0][6] = p->r[0] + p->r[2] - 8;
    pts[0][7] = p->r[1] + 8;

    pts[1][0] = p->r[0] + 8;
    pts[1][1] = p->r[1] + p->r[3] - 8;
    pts[1][2] = p->r[0] + p->r[2] - 8;
    pts[1][3] = p->r[1] + p->r[3] - 8;
    pts[1][4] = p->r[0] + 8;
    pts[1][5] = p->r[1] + p->r[3];
    pts[1][6] = p->r[0] + p->r[2] - 8;
    pts[1][7] = p->r[1] + p->r[3];

    pts[2][0] = p->r[0];
    pts[2][1] = p->r[1] + 8;
    pts[2][2] = p->r[0] + 8;
    pts[2][3] = p->r[1] + 8;
    pts[2][4] = p->r[0];
    pts[2][5] = p->r[1] + p->r[3] - 8;
    pts[2][6] = p->r[0] + 8;
    pts[2][7] = p->r[1] + p->r[3] - 8;

    pts[3][0] = p->r[0] + p->r[2] - 8;
    pts[3][1] = p->r[1] + 8;
    pts[3][2] = p->r[0] + p->r[2];
    pts[3][3] = p->r[1] + 8;
    pts[3][4] = p->r[0] + p->r[2] - 8;
    pts[3][5] = p->r[1] + p->r[3] - 8;
    pts[3][6] = p->r[0] + p->r[2];
    pts[3][7] = p->r[1] + p->r[3] - 8;

    for (i = 0; i < 4; i++) {
        WinPolyFT4 *dst;
        ((u8 *)ft4)[3] = 9;
        ft4->code = 0x2C;
        ft4->r = 0x80;
        ft4->g = 0x80;
        ft4->b = 0x80;
        ft4->x0 = pts[i][0];
        ft4->y0 = pts[i][1];
        ft4->x1 = pts[i][2];
        ft4->y1 = pts[i][3];
        ft4->x2 = pts[i][4];
        ft4->y2 = pts[i][5];
        ft4->x3 = pts[i][6];
        ft4->y3 = pts[i][7];
        ft4->u0 = g_WinEdgeUVs[i].u0;
        ft4->v0 = g_WinEdgeUVs[i].v0;
        ft4->u1 = g_WinEdgeUVs[i].u1;
        ft4->v1 = g_WinEdgeUVs[i].v1;
        ft4->u2 = g_WinEdgeUVs[i].u2;
        ft4->v2 = g_WinEdgeUVs[i].v2;
        ft4->u3 = g_WinEdgeUVs[i].u3;
        ft4->v3 = g_WinEdgeUVs[i].v3;
        ft4->clut = GetClut(0x160, palette + 0x1E3);
        ft4->tpage = tpage;
        dst = (WinPolyFT4 *)sp_NextPrim;
        *dst = *ft4;
        AddPrim(sp_CurFrameBuffer + 8, dst);
        sp_NextPrim += sizeof(WinPolyFT4);
    }

    ((u8 *)tile)[3] = 3;
    tile->code = 0x60;
    if (palette != 0) {
        tile->r = 0;
        tile->g = 0x50;
        tile->b = 0;
    } else {
#ifdef VERSION_JP
        tile->r = 0xD8;
        tile->g = 0xE0;
        tile->b = 0xA0;
#else
        tile->r = 0xF8;
        tile->g = 0xE8;
        tile->b = 0xD8;
#endif
    }
    tile->x = p->r[0] + 8;
    tile->y = p->r[1] + 8;
    tile->w = p->r[2] - 16;
    tile->h = p->r[3] - 16;
    {
        WinTile *dst = (WinTile *)sp_NextPrim;
        *dst = *tile;
        AddPrim(sp_CurFrameBuffer + 8, dst);
        sp_NextPrim += sizeof(WinTile);
    }
    {
        u8 *mode = sp_NextPrim;
        SetDrawMode(mode, 0, 0, tpage, NULL);
        AddPrim(sp_CurFrameBuffer + 8, mode);
        sp_NextPrim += 12;
    }
}

/* Project object origin with GTE and draw a scaled shaded semitransparent quad. */
void Render_DrawShadedTransQuad(Obj *obj_arg) {
    /* Pin callee-saved locals to preserve retail register assignment across jump2 barriers. */
    register Obj *obj asm("s3") = obj_arg;
    s32 clipped;
    register s32 xy asm("s1");
    register WinPolyFT4 *q asm("s2");
    register u8 *part asm("s0");
    u8 w, h;
    s32 failed;

    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
#ifdef VERSION_JP
    if (*(s32 *)&g_Stage == 0x10005) {
#else
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
#endif
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    {
        /* Keep matrix pointer in a0 so GCC does not CSE &sp_ViewCam into a saved register. */
        register GteMatrix *m1 asm("a0") = &sp_ViewCam.mat;
        SetRotMatrix(m1);
    }
    {
        register GteMatrix *m2 asm("a0") = &sp_ViewCam.mat;
        SetTransMatrix(m2);
    }
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
#ifndef VERSION_JP
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        clipped = 1;
    } else {
#endif
        gte_stsxy(&sp_ProjXY);
        gte_stszotz(&sp_ProjZ);
#ifndef VERSION_JP
        clipped = 0;
    }
    if (clipped) {
        return;
    }
#endif
#ifdef VERSION_JP
    {
        register u16 *anim asm("v0") = *(u16 * volatile *)&obj->anim;
        register s16 *base asm("v1") = *(s16 * volatile *)&obj->model;
        u32 idx;
        xy = sp_ProjXY;
        if (base) {
            part = (u8 *)(*(volatile s32 *)&obj->model);
        } else {
            part = (u8 *)(*(volatile s32 *)&obj->model);
        }
        idx = *anim;
        q = (WinPolyFT4 *)sp_NextPrim;
        base += idx * 2;
        part += base[1];
        q->code = 0x2C;
        q->r = obj->animSelect;
        q->g = obj->animSelect;
        q->b = obj->animSelect;
        SetSemiTrans(q, 1);
    }
#else
    {
        register u16 *anim asm("v0");
        register s16 *base asm("v1");
        s32 part_off;
        register WinPolyFT4 *q_arg asm("a0");
        register u16 b asm("v0");

        anim = *(u16 * volatile *)&obj->anim;
        base = *(s16 * volatile *)&obj->model;
        xy = sp_ProjXY;
        /* Identical-arm branch collapses in jump2 after keeping base and xy loads before part and q. */
        if (base) {
            part = (u8 *)(*(volatile s32 *)&obj->model);
            q = (WinPolyFT4 *)sp_NextPrim;
        } else {
            part = (u8 *)(*(volatile s32 *)&obj->model);
            q = (WinPolyFT4 *)sp_NextPrim;
        }
        {
            u32 idx = *anim;
            q_arg = q;
            base += idx * 2;
        }
        part_off = base[1];
        /* Identical-arm branch collapses in jump2 after keeping a0 copy before q->r/g/b
           and loading b before part += part_off. */
        if (xy) {
            q->code = 0x2C;
            q->r = obj->animSelect;
            q->g = obj->animSelect;
            b = obj->animSelect;
        } else {
            q->code = 0x2C;
            q->r = obj->animSelect;
            q->g = obj->animSelect;
            b = obj->animSelect;
        }
        part += part_off;
        q->b = b;
        SetSemiTrans(q_arg, 1);
    }
#endif
    q->tpage = obj->tpage;
    {
        /* Keep u in v0 and v in v1 across the jump2 barrier. */
        register u32 u asm("v0");
        register u32 v_reg asm("v1");

        u = *(volatile u8 *)(part + 0);
        v_reg = *(volatile u8 *)(part + 1);
        w = part[0xA];
        h = part[0xB];
        *(volatile u8 *)&q->u0 = u;
        /* Identical-arm branch collapses in jump2 after keeping q->u0 store before w + u. */
        if (obj) {
            *(volatile u8 *)&q->v0 = v_reg;
            *(volatile u8 *)&q->v1 = v_reg;
            *(volatile u8 *)&q->u1 = w + u;
            *(volatile u8 *)&q->u2 = u;
            *(volatile u8 *)&q->v2 = v_reg + h;
            *(volatile u8 *)&q->u3 = w + u;
            *(volatile u8 *)&q->v3 = v_reg + h;
        } else {
            *(volatile u8 *)&q->v0 = v_reg;
            *(volatile u8 *)&q->v1 = v_reg;
            *(volatile u8 *)&q->u1 = w + u;
            *(volatile u8 *)&q->u2 = u;
            *(volatile u8 *)&q->v2 = v_reg + h;
            *(volatile u8 *)&q->u3 = w + u;
            *(volatile u8 *)&q->v3 = v_reg + h;
        }
        q->x0 = (s16)xy + ((s8)part[0xE] * (u16)obj->workB) / 200;
        q->y0 = (xy >> 16) + ((s8)part[0xF] * (u16)obj->workB) / 200;
        {
            s32 dx = (s32)(w * (u16)obj->workB) / 100;
            /* Reload y0 into v1 and x0 into v0 around the multiply-divide. */
            register u16 y0 asm("v1") = *(volatile u16 *)&q->y0;
            register u16 x0 asm("v0") = *(volatile u16 *)&q->x0;

            q->y1 = y0;
            q->x2 = x0;
            q->x1 = *(volatile u16 *)&q->x0 + dx - 1;
        }
        q->y2 = q->y0 + ((s32)(h * (u16)obj->workB) / 100) - 1;
    }
    q->x3 = q->x1;
    q->y3 = q->y2;
    {
        s32 z;
        u32 flag;
        s32 offset;
        register u32 start asm("v0");
        u32 *entry;
        u32 previous;
        u16 clut;

        clut = obj->clut;
        z = sp_ProjZ;
        /* Identical-arm branch collapses in jump2 after keeping flag load right before clut store. */
        if (obj) {
            flag = 0x09000000;
            *(u16 *)((u8 *)q + 0xE) = clut;
        } else {
            flag = 0x09000000;
            *(u16 *)((u8 *)q + 0xE) = clut;
        }
        offset = (obj->depth + z) * 4;
        start = (u32)(sp_CurFrameBuffer + 16);
        if (offset < 0) {
            offset = 0;
        }
        entry = (u32 *)(offset + start);
        if ((u32)((u8 *)entry - sp_CurFrameBuffer) >= 0xCA0) {
            failed = 1;
        } else {
            previous = *entry;
            *entry = (u32)q;
            q->tag = previous | flag;
            failed = 0;
        }
    }
    if (!failed) {
        sp_NextPrim += sizeof(*q);
    }
}

/* Runs Render_DispatchObjects over a queue of pointers. First pass (sp_FadeLevel == 0) drains the queue at
 * sp_ObjList5/sp_ObjList5Count while recording its start/count in sp_ObjList5Saved/sp_ObjList5SavedCount; later passes replay
 * the recorded list. */
void DrawQueue_DispatchList228(void) {
    if (sp_FadeLevel != 0) {
        s32 n = sp_ObjList5SavedCount;
        void **q = sp_ObjList5Saved;
        while (n != 0) {
            Render_DispatchObjects(*q++);
            n--;
        }
    } else {
        sp_ObjList5SavedCount = sp_ObjList5Count;
        sp_ObjList5Saved = sp_ObjList5;
        while (sp_ObjList5Count != 0) {
            void *e = *sp_ObjList5++;
            sp_ObjList5Count--;
            Render_DispatchObjects(e);
        }
    }
}

/* Same as DrawQueue_DispatchList228 for another queue (sp_ObjList4/sp_ObjList4Count, recorded in sp_ObjList4Saved/sp_ObjList4SavedCount). */
void DrawQueue_DispatchList224(void) {
    if (sp_FadeLevel != 0) {
        s32 n = sp_ObjList4SavedCount;
        void **q = sp_ObjList4Saved;
        while (n != 0) {
            Render_DispatchObjects(*q++);
            n--;
        }
    } else {
        sp_ObjList4SavedCount = sp_ObjList4Count;
        sp_ObjList4Saved = sp_ObjList4;
        while (sp_ObjList4Count != 0) {
            void *e = *sp_ObjList4++;
            sp_ObjList4Count--;
            Render_DispatchObjects(e);
        }
    }
}

/* Draws object o's model: copies the base camera matrix (Gte_CopyBaseCameraMatrix) into scratch sp_WorkMatrix,
 * rotates o's position (+0x12/+0x16/+0x1A) by the view matrix sp_ViewCam and adds the view
 * translation, sets it as the GTE translation, then renders model o+0xA0 into OT slot o+0xF. */
void Render_DrawStaticModel(u8 *o) {
    GteMatrix *m = &sp_WorkMatrix;
    GteSVec *v;
    Gte_CopyBaseCameraMatrix(m);
    v = &sp_GteVecIn;
    v->x = A16(o, 0x12);
    sp_GteVecIn.y = A16(o, 0x16);
    sp_GteVecIn.z = A16(o, 0x1A);
    SetRotMatrix(&sp_ViewCam.mat);
    ApplyRotMatrix(v, m->t);
    m->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetTransMatrix(m);
    Model_RenderStatic(PTR(o, 0xA0), sp_CurFrameBuffer + 0x10 + (s8)o[0xF] * 4, o, o[0xA4]);
}

/* Render the model with its rotation axes selected by the frame parity. */
void Render_DrawModelParityRot(u8 *obj) {
    GteSVec *position;
    GteMatrix *matrix;

    Gte_CopyBaseCameraMatrix(&sp_WorkMatrix2);
    switch (sp_FadeTarget & 1) {
    case 0:
        sp_GteVecIn.x = *(s32 *)(obj + 0x84);
        sp_GteVecIn.y = *(s32 *)(obj + 0x88);
        sp_GteVecIn.z = *(s32 *)(obj + 0x8C);
        break;
    case 1:
        sp_GteVecIn.x = *(s32 *)(obj + 0x8C);
        sp_GteVecIn.y = *(s32 *)(obj + 0x88);
        sp_GteVecIn.z = *(s32 *)(obj + 0x84);
        break;
    }
    RotMatrix(&sp_GteVecIn, &sp_WorkMatrix2);
    position = &sp_GteVecOut;
    position->x = A16(obj, 0x12);
    matrix = &sp_WorkMatrix;
    sp_GteVecOut.y = A16(obj, 0x16);
    sp_GteVecOut.z = A16(obj, 0x1A);
    MulMatrix0(&sp_ViewCam.mat, &sp_WorkMatrix2, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    Model_RenderStatic(PTR(obj, 0xA0), sp_CurFrameBuffer + 0x10 + (s8)obj[0xF] * 4, obj, obj[0xA4]);
}

/* Render the animated model with its rotation axes selected by the frame parity. */
void Render_DrawAnimModelParityRot(u8 *obj) {
    GteSVec *position;
    GteMatrix *matrix;

    Gte_CopyBaseCameraMatrix(&sp_WorkMatrix2);
    switch (sp_FadeTarget & 1) {
    case 0:
        sp_GteVecIn.x = *(s32 *)(obj + 0x84);
        sp_GteVecIn.y = *(s32 *)(obj + 0x88);
        sp_GteVecIn.z = *(s32 *)(obj + 0x8C);
        break;
    case 1:
        sp_GteVecIn.x = *(s32 *)(obj + 0x8C);
        sp_GteVecIn.y = *(s32 *)(obj + 0x88);
        sp_GteVecIn.z = *(s32 *)(obj + 0x84);
        break;
    }
    RotMatrix(&sp_GteVecIn, &sp_WorkMatrix2);
    position = &sp_GteVecOut;
    position->x = A16(obj, 0x12);
    matrix = &sp_WorkMatrix;
    sp_GteVecOut.y = A16(obj, 0x16);
    sp_GteVecOut.z = A16(obj, 0x1A);
    MulMatrix0(&sp_ViewCam.mat, &sp_WorkMatrix2, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    Model_RenderAnimated(PTR(obj, 0xA0), sp_CurFrameBuffer + 0x10 + (s8)obj[0xF] * 4, obj, PTR(obj, 0xA8), obj[0xA4]);
}

extern Vec3W sp_ModelScale;
extern void RotMatrixZ(s32, void *);
extern void ScaleMatrix(void *, void *);

/* Render the model with separate axis rotations and the object's scale. */
void Render_DrawModelScaledRot(u8 *obj) {
    GteSVec *position;
    GteMatrix *matrix;
    Vec3W *scale;

    Gte_CopyBaseCameraMatrix(&sp_WorkMatrix2);
    switch (sp_FadeTarget & 1) {
    case 0:
        sp_GteVecIn.x = *(s32 *)(obj + 0x84);
        sp_GteVecIn.y = *(s32 *)(obj + 0x88);
        sp_GteVecIn.z = *(s32 *)(obj + 0x8C);
        break;
    case 1:
        sp_GteVecIn.x = *(s32 *)(obj + 0x8C);
        sp_GteVecIn.y = *(s32 *)(obj + 0x88);
        sp_GteVecIn.z = *(s32 *)(obj + 0x84);
        break;
    }
    scale = &sp_ModelScale;
    scale->x = S16(obj, 0x74);
    sp_ModelScale.y = S16(obj, 0x76);
    sp_ModelScale.z = S16(obj, 0x78);
    RotMatrixZ(*(s32 *)(obj + 0x8C), &sp_WorkMatrix2);
    RotMatrixX(*(s32 *)(obj + 0x84), &sp_WorkMatrix2);
    RotMatrixY(*(s32 *)(obj + 0x88), &sp_WorkMatrix2);
    position = &sp_GteVecOut;
    position->x = A16(obj, 0x12);
    matrix = &sp_WorkMatrix;
    sp_GteVecOut.y = A16(obj, 0x16);
    sp_GteVecOut.z = A16(obj, 0x1A);
    MulMatrix0(&sp_ViewCam.mat, &sp_WorkMatrix2, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    Model_RenderStatic(PTR(obj, 0xA0), sp_CurFrameBuffer + 0x10 + (s8)obj[0xF] * 4, obj, obj[0xA4]);
}

/* Rotate the model and translate it by the fixed display offsets. */
void Render_DrawModelFixedOffset(u8 *obj) {
    GteMatrix *rotation = &sp_WorkMatrix2;
    GteMatrix *base;
    GteMatrix *matrix;
    GteSVec *angles;
    GteSVec *position;

    Gte_CopyBaseCameraMatrix(rotation);
    base = &sp_BaseModelMatrix;
    Gte_CopyBaseCameraMatrix(base);
    angles = &sp_GteVecIn;
    angles->x = *(s32 *)(obj + 0x84);
    sp_GteVecIn.y = *(s32 *)(obj + 0x88);
    sp_GteVecIn.z = *(s32 *)(obj + 0x8C);
    RotMatrix(angles, rotation);
    position = &sp_GteVecOut;
    position->x = A16(obj, 0x12);
    matrix = &sp_WorkMatrix;
    sp_GteVecOut.y = A16(obj, 0x16);
    sp_GteVecOut.z = A16(obj, 0x1A);
    MulMatrix0(base, rotation, matrix);
    ApplyRotMatrix(position, matrix->t);
    matrix->t[0] -= 160;
#ifdef VERSION_EU
    sp_WorkMatrix.t[1] += 128;
#else
    sp_WorkMatrix.t[1] += 120;
#endif
    sp_WorkMatrix.t[2] += 544;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    Model_RenderObjFT4G4(PTR(obj, 0xA0), (s32)(sp_CurFrameBuffer + 0x10 + (s8)obj[0xF] * 4), (s32)obj);
}

/* Like Render_DrawStaticModel but the model has its own rotation: local matrix = view (sp_ViewCam) x
 * o+0x48, then translates by the rotated position and renders o+0xA0 via Model_RenderStatic. */
void Render_DrawModelOwnRot(u8 *o) {
    GteSVec *v = &sp_GteVecIn;
    GteMatrix *m;
    v->x = A16(o, 0x12);
    sp_GteVecIn.y = A16(o, 0x16);
    sp_GteVecIn.z = A16(o, 0x1A);
    m = &sp_WorkMatrix;
    MulMatrix0(&sp_ViewCam.mat, o + 0x48, m);
    ApplyRotMatrix(v, m->t);
    m->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetRotMatrix(m);
    SetTransMatrix(m);
    Model_RenderStatic(PTR(o, 0xA0), sp_CurFrameBuffer + 0x10 + (s8)o[0xF] * 4, o, o[0xA4]);
}

/* Same as Render_DrawModelOwnRot but renders with the animated-model routine Model_RenderAnimated (anim data o+0xA8). */
void Render_DrawAnimModelOwnRot(u8 *o) {
    GteSVec *v = &sp_GteVecIn;
    GteMatrix *m;
    v->x = A16(o, 0x12);
    sp_GteVecIn.y = A16(o, 0x16);
    sp_GteVecIn.z = A16(o, 0x1A);
    m = &sp_WorkMatrix;
    MulMatrix0(&sp_ViewCam.mat, o + 0x48, m);
    ApplyRotMatrix(v, m->t);
    m->t[0] += sp_ViewCam.mat.t[0];
    sp_WorkMatrix.t[1] += sp_ViewCam.mat.t[1];
    sp_WorkMatrix.t[2] += sp_ViewCam.mat.t[2];
    SetRotMatrix(m);
    SetTransMatrix(m);
    Model_RenderAnimated(PTR(o, 0xA0), sp_CurFrameBuffer + 0x10 + (s8)o[0xF] * 4, o, PTR(o, 0xA8), o[0xA4]);
}

/* Renders the g_ModelList model list (count at +3, pointers from +4) with the view matrix; stage
 * 0x60009 uses its overlay renderer x09_SubmitModelPrims, otherwise Model_RenderStaticLit. */
void Render_DrawModelList(void) {
    s32 i;
    ModelList *l;
    SetRotMatrix(&sp_ViewCam.mat);
    SetTransMatrix(&sp_ViewCam.mat);
    l = (ModelList *)g_ModelList;
    if (*(s32 *)&g_Stage == 0x60009) {
        for (i = 0; i < l->count; i++) {
            x09_SubmitModelPrims(l->models[i], sp_CurFrameBuffer + 0x10);
        }
    } else {
        for (i = 0; i < l->count; i++) {
            Model_RenderStaticLit(l->models[i], sp_CurFrameBuffer + 0x10);
        }
    }
}

/* Same as DrawQueue_DispatchList228 for a third queue (sp_ObjList7/sp_ObjList7Count, recorded in sp_ObjList7Saved/sp_ObjList7SavedCount). */
void DrawQueue_DispatchList230(void) {
    if (sp_FadeLevel != 0) {
        s32 n = sp_ObjList7SavedCount;
        void **q = sp_ObjList7Saved;
        while (n != 0) {
            Render_DispatchObjects(*q++);
            n--;
        }
    } else {
        sp_ObjList7SavedCount = sp_ObjList7Count;
        sp_ObjList7Saved = sp_ObjList7;
        while (sp_ObjList7Count != 0) {
            void *e = *sp_ObjList7++;
            sp_ObjList7Count--;
            Render_DispatchObjects(e);
        }
    }
}

void Render_DrawSpritePartsDepth(Obj *);
void Render_DrawSpritePartsMode(Obj *);
void info2_MapMarker(Obj *);
void info_MapMarker(Obj *);
void x04_DrawTwoSpriteLayersRaising(Obj *);
void x12_DrawTwoSpriteLayersRaising(Obj *);

/* Replay the saved queue or save and drain the current one. */
void DrawQueue_SaveOrReplay(void) {
    s32 count;
    void **queue;
    Obj *obj;

    if (sp_FadeLevel) {
        count = sp_ObjList6SavedCount;
        queue = sp_ObjList6Saved;
        while (count) {
            obj = *queue++;
            count--;
            switch (obj->drawMode) {
            case 0:
                Render_DrawMultipartSprites(obj);
                break;
            case 1:
                Render_DrawSpritePartsDepth(obj);
                break;
            case 2:
                Render_DrawSpritePartsMode(obj);
                break;
            case 3:
                if (g_PlayerType & 2) {
                    info2_MapMarker(obj);
                } else {
                    info_MapMarker(obj);
                }
                break;
            case 4:
                if (g_GameState.stage == 4) {
                    x04_DrawTwoSpriteLayersRaising(obj);
                }
                if (g_GameState.stage == 12) {
                    x12_DrawTwoSpriteLayersRaising(obj);
                }
                break;
            }
        }
    } else {
        sp_ObjList6SavedCount = sp_ObjList6Count;
        sp_ObjList6Saved = sp_ObjList6;
        while (sp_ObjList6Count) {
            obj = *sp_ObjList6++;
            sp_ObjList6Count--;
            switch (obj->drawMode) {
            case 0:
                Render_DrawMultipartSprites(obj);
                break;
            case 1:
                Render_DrawSpritePartsDepth(obj);
                break;
            case 2:
                Render_DrawSpritePartsMode(obj);
                break;
            case 3:
                if (g_PlayerType & 2) {
                    info2_MapMarker(obj);
                } else {
                    info_MapMarker(obj);
                }
                break;
            case 4:
                if (g_GameState.stage == 4) {
                    x04_DrawTwoSpriteLayersRaising(obj);
                }
                if (g_GameState.stage == 12) {
                    x12_DrawTwoSpriteLayersRaising(obj);
                }
                break;
            }
        }
    }
}

/* Submit visible sprite parts at the object's depth, optionally overriding the palette. */
void Render_DrawSpritePartsDepth(Obj *obj) {
    s16 depth, tpage;
    u8 *mode, *f;
    SprtPrim *p;
    SprFrameRef *t;
    s32 n;

    if (((u8 *)obj)[0xB] == 2) {
        depth = S16(obj, 0xE);
    } else {
        depth = (s8)((u8 *)obj)[0xF];
    }
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + (depth * 4 + 0xC90), mode);
    sp_NextPrim += 12;
    t = (SprFrameRef *)obj->model;
    t += *(u16 *)obj->anim;
    f = PTR(obj, 0x3C) + t->off;
    n = t->unk0;
    tpage = A16(f, 6);
    do {
        p = (SprtPrim *)sp_NextPrim;
        p->w = f[0xA];
        p->h = f[0xB];
        p->x = obj->x.h.i + (s8)f[0xE];
        p->y = obj->y.h.i + (s8)f[0xF];
#ifdef VERSION_EU
        if (((u16)p->y <= 256 || (u16)(p->y + p->h) <= 256) &&
#else
        if (((u16)p->y <= 240 || (u16)(p->y + p->h) <= 240) &&
#endif
            ((u16)p->x <= 320 || (u16)(p->x + p->w) <= 320)) {
            SetSprt(p);
            SetSemiTrans(p, obj->renderFlags >> 7);
            p->code |= 1;
            *(u32 *)&p->u = *(u32 *)f;
            if (obj->renderFlags & 1) {
                p->clut = obj->clut;
            }
            AddPrim(sp_CurFrameBuffer + (depth * 4 + 0xC90), p);
            sp_NextPrim += sizeof(SprtPrim);
        }
        f += 16;
        n--;
    } while (n);
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, obj->tpage + tpage, 0);
    AddPrim(sp_CurFrameBuffer + (depth * 4 + 0xC90), mode);
    sp_NextPrim += 12;
}

typedef struct {
    s16 tpage;
    s16 x, y;
    u8 u, v;
    s16 w, h;
    s16 clutX, clutY;
    s16 semiTrans;
} SpritePart;

extern SpritePart *g_SubtypeSpriteParts[];

#ifdef VERSION_EU
void Gfx_AddTileFront(TileRect *rect, u8 r, u8 g, u8 b);
#endif

/* Emit each sprite part and its draw mode at the object's ordering-table depth. */
void Render_DrawSpritePartsMode(Obj *obj) {
    SpritePart *part = g_SubtypeSpriteParts[obj->subtype];
    SprtPrim *p;
    u8 *mode;
#ifdef VERSION_EU
    TileRect rect;
#endif

    while (part->tpage != 0x7FFF) {
        p = (SprtPrim *)sp_NextPrim;
        SetSprt(p);
        SetSemiTrans(p, part->semiTrans);
        p->r = 128;
        p->g = 128;
        p->b = 128;
        p->code |= 1;
        p->w = part->w;
        p->h = part->h;
        p->x = obj->x.h.i + part->x;
#ifdef VERSION_EU
        p->y = obj->y.h.i + part->y + 24;
#else
        p->y = obj->y.h.i + part->y;
#endif
        p->u = part->u;
        p->v = part->v;
        p->clut = GetClut(part->clutX, part->clutY);
        AddPrim(sp_CurFrameBuffer + (obj->depth * 4 + 0xC90), p);
        sp_NextPrim += sizeof(SprtPrim);
        mode = sp_NextPrim;
        SetDrawMode(mode, 0, 0, part->tpage, 0);
        AddPrim(sp_CurFrameBuffer + (obj->depth * 4 + 0xC90), mode);
        sp_NextPrim += 12;
        part++;
    }
#ifdef VERSION_EU
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 16;
    Gfx_AddTileFront(&rect, 0, 0, 1);
    rect.y = 240;
    Gfx_AddTileFront(&rect, 0, 0, 1);
#endif
}

/* Probably a timer/trigger check: unless g_PlayerControlMode==3, arm g_HudFlashTimer to 120 and call Hud_Draw when it reaches 0 and bit0 of g_HudState is set. */
void Hud_UpdateVisibilityTimer(void) {
    u8 *p = g_HudState;
    if (g_PlayerControlMode != 3) {
        if (g_InputLocked != 0) {
            g_HudFlashTimer = 0x78;
        }
#ifdef VERSION_JP
        if (g_HudFlashTimer == 0 && *p) {
#else
        if (g_HudFlashTimer == 0 && (*p & 1)) {
#endif
            Hud_Draw(p);
        }
    }
}

extern Pos16 g_HudItemSlotPos[];
/* Draws the HUD: sets the tpage from the current draw env, draws the HUD parts, then the 3 item slots (highlighting the selected one, or ones flagged in g_HudGaugeTimers). */
void Hud_Draw(u8 *p) {
    DrawEnvBuf env;
    s32 i;
    GetDrawEnv(&env);
    Gfx_AddDrawMode(env.tpage, 1);
#ifdef VERSION_EU
    Hud_DrawCounterDigits(p, 0x18, 0xF0);
#else
    Hud_DrawCounterDigits(p, 0x18, 0xD0);
#endif
    Hud_DrawDigitBackdrop(p, 0x12C, 0x10);
#ifdef VERSION_JP
    ((void (*)(void *, s32, s32))Hud_DrawHealthSegments)(p, 0x24, 0x1C);
#else
    Hud_DrawHealthSegments(p, 0x24, 0x1C, *(s16 *)(p + 0x52));
#endif
    Hud_DrawSpriteWithTPage(p, 0x48, 0x10);
    for (i = 0; i < 3; i++) {
        if (g_PlayerOutfit == g_HudOutfitItemIds[i]) {
            Hud_DrawItemSlot(p, i, g_HudItemSlotPos[i].x, g_HudItemSlotPos[i].y, 0);
        } else if (g_HudGaugeTimers[i]) {
            Hud_DrawItemSlot(p, i, g_HudItemSlotPos[i].x, g_HudItemSlotPos[i].y, 1);
        }
    }
}

typedef struct {
    u8 pad0[0x18];
    SprFrameRef *sprites;
    s16 **segments;
    u16 **backdrops;
    u16 **digits;
    u16 **items;
    u8 pad2C[4];
    u16 *counterFrame;
    u16 *slotFrame;
    u8 pad38[4];
    u8 value[8];
    u8 pad44[0x64 - 0x44];
    u8 palette[3];
} HudDigits;

/* Draw one or two digits for the HUD counter, then its accompanying sprite. */
void Hud_DrawCounterDigits(void *p, s32 px, s32 py) {
    s16 x = px, y = py;
    u8 *counter = &g_PlayerLives;

    if (*counter - 1 >= 10) {
        u16 frame = *((HudDigits *)p)->digits[(*counter - 1) / 10];
        Gfx_DrawTransSprtFrame(p, (s16)(x - 5), y, frame);
        Gfx_DrawTransSprtFrame(p, (s16)(x + 5), y, *((HudDigits *)p)->digits[(*counter - 1) % 10]);
    } else {
        u16 frame = *((HudDigits *)p)->digits[*counter - 1];
        Gfx_DrawTransSprtFrame(p, x, y, frame);
    }
    Gfx_DrawTransSprtFrame(p, x, (s16)(y - 4), *((HudDigits *)p)->counterFrame);
    Gfx_AddDrawMode(21, 1);
}

/* Skip leading zeroes, then size the HUD backdrop for the displayed digits. */
void Hud_DrawDigitBackdrop(void *obj, s32 px, s32 py) {
    s16 x = px, y = py;
    s32 i, count = 0;
    u8 *digit = ((HudDigits *)obj)->value;
    s32 offset, n;
    SprFrameRef *t;
    SprtPrim *p;
    u8 *f;

    for (i = 0, offset = -68; i < 8; i++) {
        if (i == 7 || *digit || count) {
            Gfx_DrawTransSprtFrame(obj, (s16)(x + offset), y, *((HudDigits *)obj)->digits[*digit]);
            count++;
        }
        digit++;
        offset += 8;
    }
    count -= 4;
    if (count < 0) {
        count = 0;
    }
    t = ((HudDigits *)obj)->sprites;
    t += *((HudDigits *)obj)->backdrops[count];
    f = PTR(obj, 0x18) + t->off;
    n = t->unk0;
    do {
        p = (SprtPrim *)sp_NextPrim;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 1);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
        p->clut = A16(f, 2);
        n--;
        f += 0x10;
        AddPrim(sp_CurFrameBuffer + 4, p);
        sp_NextPrim += sizeof(SprtPrim);
    } while (n);
    Gfx_AddDrawMode(21, 1);
}

extern u16 *g_HudHealthSegSprites[];

/* Draw the HUD segments with a palette selected by the current filled count. */
#ifdef VERSION_JP
void Hud_DrawHealthSegments(void *obj, s32 px, s32 py, s32 unused) {
    s16 x = px, y = py;
#else
void Hud_DrawHealthSegments(void *obj, s32 px, s32 py, s32 amount) {
    s16 x = px, y = py, filled = amount;
#endif
    s32 i;
    SprFrameRef *t;
    SprtPrim *p;
    u8 *f;

    for (i = 0; i < g_MaxHealth; i++) {
        t = ((HudDigits *)obj)->sprites;
        t += *((HudDigits *)obj)->segments[i];
        p = (SprtPrim *)sp_NextPrim;
        f = PTR(obj, 0x18) + t->off;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 0);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
#ifdef VERSION_JP
        if (i < S16(obj, 0x52)) {
            if (S16(obj, 0x52) < 3) {
                p->clut = GetClut(0x170, 0x1F7);
            } else if (S16(obj, 0x52) < 5) {
                p->clut = GetClut(0x170, 0x1F6);
            } else if (S16(obj, 0x52) < 7) {
                p->clut = GetClut(0x170, 0x1F5);
            } else {
                p->clut = GetClut(0x170, 0x1F4);
            }
        } else {
            p->clut = GetClut(0x170, 0x1F8);
        }
#else
        if (i < filled) {
            if (filled < 3) {
                p->clut = GetClut(0x170, 0x1F7);
            } else if (filled < 5) {
                p->clut = GetClut(0x170, 0x1F6);
            } else if (filled < 7) {
                p->clut = GetClut(0x170, 0x1F5);
            } else {
                p->clut = GetClut(0x170, 0x1F4);
            }
        } else {
            p->clut = GetClut(0x170, 0x1F8);
        }
#endif
        AddPrim(sp_CurFrameBuffer + 4, p);
        sp_NextPrim += sizeof(SprtPrim);
    }
#ifdef VERSION_JP
    Gfx_DrawTransSprtMultipart(obj, x, y, *g_HudHealthSegSprites[S16(obj, 0x52)]);
#else
    Gfx_DrawTransSprtMultipart(obj, x, y, *g_HudHealthSegSprites[filled]);
#endif
    Gfx_AddDrawMode(21, 1);
}

extern s16 g_HudSlotItemIds[], g_HudSlotOutfitIds[];
extern s16 g_HudTileColors[][3];

/* Draw an item slot, its optional icon and the two layers of its bar. */
void Hud_DrawItemSlot(void *obj, s32 slot, s32 px, s32 py, s32 flag) {
    s16 x = px, y = py, showIcon = flag;
    SprFrameRef *t;
    SprtPrim *p;
    u8 *f;
    TileRect rect;

    if (showIcon) {
        Gfx_DrawTransSprtFrame(obj, (s16)(x + 8), y, *((HudDigits *)obj)->items[g_GemLevels[slot] + 1]);
    }
    t = ((HudDigits *)obj)->sprites;
    t += *((HudDigits *)obj)->slotFrame;
    p = (SprtPrim *)sp_NextPrim;
    f = PTR(obj, 0x18) + t->off;
    SetSprt(p);
    p->code |= 1;
    p->x = x;
    p->y = y;
    p->u = f[0];
    p->v = f[1];
    p->w = f[0xA];
    p->h = f[0xB];
    p->clut = GetClut(0x150, slot * 4 + (s16)(((HudDigits *)obj)->palette[slot] + 0x1E4));
    AddPrim(sp_CurFrameBuffer + 4, p);
    sp_NextPrim += sizeof(SprtPrim);
    Gfx_AddDrawMode(20, 1);

    rect.x = x + 19;
    rect.y = y + 2;
#ifdef VERSION_JP
    rect.w = g_GemExp[slot];
#else
    if (!showIcon && g_InventoryCounts[g_HudSlotItemIds[slot]] && g_PlayerOutfit == g_HudSlotOutfitIds[slot]) {
        rect.w = g_GemExp[3];
    } else {
        rect.w = g_GemExp[slot];
    }
#endif
    rect.h = 4;
    Gfx_AddTileFront(&rect, 255, 255, 0);
    rect.x = x + 19;
    rect.y = y + 2;
    rect.w = 61;
    rect.h = 4;
    Gfx_AddTileFront(&rect, g_HudTileColors[slot][0], g_HudTileColors[slot][1], g_HudTileColors[slot][2]);
}

extern u16 *g_HudGaugePartAnim0, *g_HudGaugePartAnim1, *g_HudGaugePartAnim2;
extern u16 *g_HudGaugePartAnim3, *g_HudGaugePartAnim4, *g_HudGaugePartAnim5;

/* Draw the selected HUD sprite and set its texture page. */
void Hud_DrawSpriteWithTPage(void *obj, s32 px, s32 py) {
    s16 x = px, y = py;
    SprtPrim *p;
    SprFrameRef *t;
    u8 *f;

    switch (g_EquippedWeapon) {
    case 0:
        Gfx_DrawTransSprtMultipart(obj, x, y, *g_HudGaugePartAnim2);
        Gfx_AddDrawMode(20, 1);
        break;
    case 5:
        Gfx_DrawTransSprtMultipart(obj, x, y, *g_HudGaugePartAnim3);
        Gfx_AddDrawMode(21, 1);
        break;
    case 6:
        Gfx_DrawTransSprtMultipart(obj, x, y, *g_HudGaugePartAnim4);
        Gfx_AddDrawMode(21, 1);
        break;
    case 7:
        Gfx_DrawTransSprtMultipart(obj, x, y, *g_HudGaugePartAnim5);
        Gfx_AddDrawMode(21, 1);
        break;
    case 8:
        Gfx_DrawTransSprtMultipart(obj, x, y, *g_HudGaugePartAnim0);
        Gfx_AddDrawMode(20, 1);
        break;
    case 9:
        t = *(SprFrameRef **)((u8 *)obj + 0x18);
        t += *g_HudGaugePartAnim1;
        p = (SprtPrim *)sp_NextPrim;
        f = PTR(obj, 0x18) + t->off;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 0);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
        p->clut = 0x7E14;
        AddPrim(sp_CurFrameBuffer + 4, p);
        sp_NextPrim += sizeof(SprtPrim);
        Gfx_AddDrawMode(20, 1);
        break;
    }
}

/* Draw the text list, clearing and skipping entries marked to wait one frame. */
void Text_DrawListFiltered(s32 list) {
    DrawEnvBuf env;
    SprtPrim *p;
    s32 i;
    s16 id;

    GetDrawEnv(&env);
    Gfx_AddDrawMode(env.tpage, 1);
    for (i = 0; i < g_TextListHeaders[list].count; i++) {
        id = g_TextDisplayLists[list][i].id;
        if (id & 0x8000) {
            g_TextDisplayLists[list][i].id = id & 0x7FFF;
            continue;
        }
        p = (SprtPrim *)sp_NextPrim;
        SetSprt(p);
        p->code |= 1;
        id &= 0xFFF;
        if (g_ImageSlots[id].attr == 0) {
            p->x = g_TextListHeaders[list].x + g_TextDisplayLists[list][i].x;
            if (g_ImageSlots[id].advance > 10) {
                p->y = g_TextListHeaders[list].y + g_TextDisplayLists[list][i].y - 2;
            } else {
                p->y = g_TextListHeaders[list].y + g_TextDisplayLists[list][i].y;
            }
        } else {
            p->x = g_TextListHeaders[list].x + g_TextDisplayLists[list][i].x - 11;
            p->y = g_TextListHeaders[list].y + g_TextDisplayLists[list][i].y - 10;
        }
        p->u = g_ImageSlots[id].x * 4;
        p->v = g_ImageSlots[id].y;
        p->w = g_ImageSlots[id].advance;
        p->h = g_ImageSlots[id].height;
        p->clut = GetClut(0x160, 0x1E3);
        AddPrim(sp_CurFrameBuffer + 4, p);
        sp_NextPrim += sizeof(SprtPrim);
    }
    Gfx_AddDrawMode(0, 1);
}

/* Allocate a DR_MODE primitive from the prim pool (sp_NextPrim), set tpage, link into OT slot z. */
void Gfx_AddDrawMode(s32 tpage, s32 z) {
    u8 *prim = sp_NextPrim;
    SetDrawMode(prim, 0, 0, (s16)tpage, 0);
    AddPrim(sp_CurFrameBuffer + z * 4, prim);
    sp_NextPrim += 0xC;
}

/* Emits a semi-transparent SPRT for frame idx of sprite bank o+0x18 (table of 4-byte entries whose
 * +2 is the offset of a frame record: u,v at +0, clut at +2, w,h at +0xA/+0xB, s8 x/y offsets at
 * +0xE/+0xF) at (x, y) into OT slot 1. */
void Gfx_DrawTransSprtFrame(u8 *o, s32 px, s32 py, u16 idx) {
    SprtPrim *p;
    s16 x = px, y = py;
    u8 *f;
    SprFrameRef *t = *(SprFrameRef **)(o + 0x18);
    t += idx;
    p = (SprtPrim *)sp_NextPrim;
    f = PTR(o, 0x18) + t->off;
    SetSprt(p);
    p->code |= 1;
    SetSemiTrans(p, 0);
    p->x = x + (s8)f[0xE];
    p->y = y + (s8)f[0xF];
    p->u = f[0];
    p->v = f[1];
    p->w = f[0xA];
    p->h = f[0xB];
    p->clut = A16(f, 2);
    AddPrim(sp_CurFrameBuffer + 4, p);
    sp_NextPrim += 0x14;
}

/* Multi-part version of Gfx_DrawTransSprtFrame: frame idx of bank o+0x18 is {count, offset} and points at
 * count consecutive 16-byte part records, each emitted as a semi-transparent SPRT. */
void Gfx_DrawTransSprtMultipart(u8 *o, s16 x, s16 y, u16 idx) {
    SprtPrim *p;
    u8 *f;
    s32 n;
    SprFrameRef *t = *(SprFrameRef **)(o + 0x18);
    t += idx;
    f = PTR(o, 0x18) + t->off;
    n = t->unk0;
    do {
        p = (SprtPrim *)sp_NextPrim;
        SetSprt(p);
        p->code |= 1;
        SetSemiTrans(p, 0);
        p->x = x + (s8)f[0xE];
        p->y = y + (s8)f[0xF];
        p->u = f[0];
        p->v = f[1];
        p->w = f[0xA];
        p->h = f[0xB];
        p->clut = A16(f, 2);
        n--;
        f += 0x10;
        AddPrim(sp_CurFrameBuffer + 4, p);
        sp_NextPrim += 0x14;
    } while (n != 0);
}

/* Allocate a TILE primitive (code 0x60) with colour r,g,b and the given rect, add to OT slot 1. */
void Gfx_AddTileFront(TileRect *rect, u8 r, u8 g, u8 b) {
    TilePrim *prim = (TilePrim *)sp_NextPrim;
    prim->len = 3;
    prim->code = 0x60;
    prim->r = r;
    prim->g = g;
    prim->b = b;
    prim->x = rect->x;
    prim->y = rect->y;
    prim->w = rect->w;
    prim->h = rect->h;
    AddPrim(sp_CurFrameBuffer + 4, prim);
    sp_NextPrim += 0x10;
}

typedef struct {
    s16 x, y;
    u8 *text;
} MenuLine;

typedef struct {
    u8 tag[3], len, r, g, b, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} MenuQuad;

extern u8 sp_SubMenuState;
extern MenuLine g_MenuLinesA[], g_MenuLinesB[], g_MenuLinesC[], g_MenuLinesD[];
extern u8 g_MenuGlyphUVs[][2];
extern s16 *g_MenuLayoutFrames[];
extern Pos16 g_HudLayoutOffsets[];

#ifdef VERSION_JP
extern s16 **g_JpPauseMenuLayoutA[], **g_JpPauseMenuLayoutB[];
extern s16 g_JpPauseMenuCursorY[], g_JpPauseMenuRowY[], g_JpPauseMenuRowX[];

/* Draw the JP shaded background, selection highlight and textured pause menu panels. */
void Pause_DrawMenuPanels(void) {
    TilePrim *tile;
    MenuQuad *quad;
    u8 *mode, *part;
    s32 i;
    s16 count;
    register u8 width __asm__("$4");
    SprFrameRef *frame;

    tile = (TilePrim *)sp_NextPrim;
    tile->w = 320;
    tile->h = 240;
    tile->x = 0;
    tile->y = 0;
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    tile->r = 32;
    tile->g = 32;
    tile->b = 32;
    AddPrim(sp_CurFrameBuffer + 16, tile);
    sp_NextPrim += sizeof(TilePrim);
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + 16, mode);
    sp_NextPrim += 12;
    if (g_PauseMenuMode[0] < 4) {
        tile = (TilePrim *)sp_NextPrim;
        tile->w = 48;
        tile->h = 12;
        tile->x = 136;
        tile->y = g_JpPauseMenuCursorY[g_PauseMenuMode[0]];
        tile->len = 3;
        tile->code = 0x60;
        SetSemiTrans(tile, 1);
        tile->r = 255;
        tile->g = 255;
        tile->b = 0;
        AddPrim(sp_CurFrameBuffer + 4, tile);
        sp_NextPrim += sizeof(TilePrim);
        mode = sp_NextPrim;
        SetDrawMode(mode, 0, 0, 0, 0);
        AddPrim(sp_CurFrameBuffer + 4, mode);
        sp_NextPrim += 12;
    }
    i = (g_PauseMenuMode[0] < 4) ? 5 : 1;
    for (; i >= 0; i--) {
        s16 **ptr = (g_PauseMenuMode[0] < 4) ? g_JpPauseMenuLayoutA[i] : g_JpPauseMenuLayoutB[i];
        frame = &((SprFrameRef *)sp_CommonEffectModel)[**ptr];
        count = frame->unk0;
        part = (u8 *)sp_CommonEffectModel + frame->off;
        do {
            quad = (MenuQuad *)sp_NextPrim;
            quad->len = 9;
            quad->code = 0x2D;
            if (i == 0) {
                SetSemiTrans(quad, 1);
            } else {
                SetSemiTrans(quad, 0);
            }
            *(u32 *)&quad->uv0 = *(u32 *)part;
            *(u32 *)&quad->uv1 = *(u32 *)(part + 4);
            quad->uv2 = *(u32 *)(part + 8);
            quad->uv3 = *(u32 *)(part + 12);
            if (i != 0) {
                register u8 t0 asm("v0") = ((WinPolyFT4 *)quad)->u1;
                register u8 t1 asm("v1") = ((WinPolyFT4 *)quad)->u3;
                t0 += 1;
                ((WinPolyFT4 *)quad)->u1 = t0;
                t0 = ((WinPolyFT4 *)quad)->v2;
                t1 += 1;
                ((WinPolyFT4 *)quad)->u3 = t1;
                t1 = ((WinPolyFT4 *)quad)->v3;
                t0 += 1;
                t1 += 1;
                ((WinPolyFT4 *)quad)->v2 = t0;
                ((WinPolyFT4 *)quad)->v3 = t1;
            }
            quad->tpage = 20;
            {
                s16 x = (s8)part[14] + 160;
                quad->x0 = g_JpPauseMenuRowX[i] + x;
            }
            quad->y0 = g_JpPauseMenuRowY[i] + (s8)part[15];
            width = part[10];
            quad->x2 = quad->x0;
            quad->x1 = quad->x0 + width;
            quad->y1 = quad->y0;
            quad->y2 = quad->y0 + part[11];
            quad->x3 = quad->x1;
            quad->y3 = quad->y2;
            if (i == 0) {
                quad->clut = GetClut(352, 485);
                AddPrim(sp_CurFrameBuffer + 8, quad);
            } else {
                quad->clut = GetClut(352, 483);
                AddPrim(sp_CurFrameBuffer, quad);
            }
            sp_NextPrim += sizeof(MenuQuad);
            part += 16;
        } while (--count);
    }
}
#else
/* Draw the shaded background, menu labels, selection highlight and textured panels. */
void Pause_DrawMenuPanels(void) {
    TilePrim *tile;
    SprtPrim *sprite;
    MenuQuad *quad;
    u8 *mode, *text, *part;
    MenuLine *line;
    s32 layout;
#ifndef VERSION_EU
    s32 page;
#endif
    s16 x, y, count;
    u8 glyph;
#ifndef VERSION_EU
    /* Keep width in a0 through both X stores, freeing v0 for the coordinate loads. */
    register u8 width __asm__("$4");
#endif
    SprFrameRef *frame;

#ifdef VERSION_EU
    /* Other values leave line and layout unset in the original. */
    switch (sp_SubMenuState) {
    case 0:
        line = g_MenuLinesD;
#if defined(VERSION_EU_SLOT_2) || defined(VERSION_EU_SLOT_3) || defined(VERSION_EU_SLOT_4) || defined(VERSION_EU_SLOT_8)
        layout = 3;
#else
        layout = 1;
#endif
        break;
    case 1:
        line = g_MenuLinesA;
        layout = 0;
        break;
    case 2:
        line = g_MenuLinesB;
#if defined(VERSION_EU_SLOT_2) || defined(VERSION_EU_SLOT_3) || defined(VERSION_EU_SLOT_4) || defined(VERSION_EU_SLOT_5) || defined(VERSION_EU_SLOT_8)
        layout = 4;
#else
        layout = 2;
#endif
        break;
    case 3:
#if defined(VERSION_EU_SLOT_2) || defined(VERSION_EU_SLOT_3) || defined(VERSION_EU_SLOT_4) || defined(VERSION_EU_SLOT_5) || defined(VERSION_EU_SLOT_6) || defined(VERSION_EU_SLOT_8)
        layout = 4;
#else
        layout = 2;
#endif
        line = g_MenuLinesC;
        break;
    }
    tile = (TilePrim *)sp_NextPrim;
    tile->x = 0;
    tile->y = 0;
    tile->w = 320;
    tile->h = 256;
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    tile->r = 32;
    tile->g = 32;
    tile->b = 32;
    AddPrim(sp_CurFrameBuffer + 16, tile);
    sp_NextPrim += sizeof(TilePrim);
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + 16, mode);
    sp_NextPrim += 12;
#else
    tile = (TilePrim *)sp_NextPrim;
    tile->w = 320;
    tile->h = 240;
    tile->x = 0;
    tile->y = 0;
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    tile->r = 32;
    tile->g = 32;
    tile->b = 32;
    AddPrim(sp_CurFrameBuffer + 16, tile);
    sp_NextPrim += sizeof(TilePrim);
    mode = sp_NextPrim;
    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + 16, mode);
    sp_NextPrim += 12;
    /* Other values leave line and layout unset in the original. */
    switch (sp_SubMenuState) {
    case 0:
        line = g_MenuLinesD;
        layout = 1;
        break;
    case 1:
        line = g_MenuLinesA;
        layout = 0;
        break;
    case 2:
        line = g_MenuLinesB;
        layout = 2;
        break;
    case 3:
        layout = 2;
        line = g_MenuLinesC;
        break;
    }
#endif
    while (line->x != -1) {
        x = line->x;
        y = line->y;
        text = line->text;
        while (*text != 255) {
            glyph = *text++;
            if (glyph) {
                sprite = (SprtPrim *)sp_NextPrim;
                sprite->len = 4;
                sprite->code = 0x65;
                SetSemiTrans(sprite, 0);
                sprite->x = x;
                sprite->y = y;
                sprite->u = g_MenuGlyphUVs[glyph][0];
                sprite->v = g_MenuGlyphUVs[glyph][1];
                sprite->w = 8;
                sprite->h = 16;
                sprite->clut = GetClut(352, 483);
                AddPrim(sp_CurFrameBuffer + 4, sprite);
                sp_NextPrim += sizeof(SprtPrim);
            }
            x += 8;
        }
        line++;
    }
    mode = sp_NextPrim;
#ifdef VERSION_EU
    SetDrawMode(mode, 0, 0, 20, 0);
#else
    page = GetGraphType() == 1 || GetGraphType() == 2 ? 36 : 20;
    SetDrawMode(mode, 0, 0, page, 0);
#endif
    AddPrim(sp_CurFrameBuffer + 4, mode);
    sp_NextPrim += 12;
    tile = (TilePrim *)sp_NextPrim;
    switch (layout) {
#ifdef VERSION_EU
    case 0:
        tile->x = 116;
        tile->y = 88 + g_PauseMenuMode[0] * 16;
        tile->w = 80;
        tile->h = 16;
        break;
    case 1:
        tile->x = 132;
        tile->y = 88 + g_PauseMenuMode[0] * 16;
        tile->w = 56;
        tile->h = 16;
        break;
    case 3:
        tile->x = 116;
        tile->y = 88 + g_PauseMenuMode[0] * 16;
        tile->w = 88;
        tile->h = 16;
        break;
    case 2:
    case 4:
        tile->x = 116 + g_PauseMenuMode[0] * 48;
        tile->y = 120;
        tile->w = 40;
        tile->h = 16;
        break;
#else
    case 0:
        tile->x = 116;
        tile->y = 72 + g_PauseMenuMode[0] * 16;
        tile->w = 80;
        tile->h = 16;
        break;
    case 1:
        tile->x = 132;
        tile->y = 72 + g_PauseMenuMode[0] * 16;
        tile->w = 56;
        tile->h = 16;
        break;
    case 2:
        tile->x = 120 + g_PauseMenuMode[0] * 52;
        tile->y = 104;
        tile->w = 24;
        tile->h = 16;
        break;
#endif
    }
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    tile->r = 255;
    tile->g = 255;
    tile->b = 0;
    AddPrim(sp_CurFrameBuffer + 4, tile);
    sp_NextPrim += sizeof(TilePrim);
    frame = &((SprFrameRef *)sp_CommonEffectModel)[*g_MenuLayoutFrames[layout]];
    count = frame->unk0;
    part = (u8 *)sp_CommonEffectModel + frame->off;
    do {
        quad = (MenuQuad *)sp_NextPrim;
        quad->len = 9;
        quad->code = 0x2D;
        SetSemiTrans(quad, 1);
        *(u32 *)&quad->uv0 = *(u32 *)part;
        *(u32 *)&quad->uv1 = *(u32 *)(part + 4);
#ifdef VERSION_EU
        *(u16 *)&quad->uv2 = *(u16 *)(part + 8);
        *(u16 *)&quad->uv3 = *(u16 *)(part + 12);
        quad->tpage = 20;
        quad->x0 = g_HudLayoutOffsets[layout].x + (s8)part[14];
        quad->y0 = g_HudLayoutOffsets[layout].y + (s8)part[15];
        quad->x1 = quad->x0 + part[10];
        quad->y1 = quad->y0;
        quad->x2 = quad->x0;
        quad->y2 = quad->y0 + part[11];
        quad->x3 = quad->x1;
        quad->y3 = quad->y2;
        quad->clut = GetClut(352, 485);
#else
        quad->uv2 = *(u32 *)(part + 8);
        quad->uv3 = *(u32 *)(part + 12);
        quad->tpage = 20;
        quad->x0 = g_HudLayoutOffsets[layout].x + (s8)part[14];
        quad->y0 = g_HudLayoutOffsets[layout].y + (s8)part[15];
        width = part[10];
        quad->x2 = quad->x0;
        quad->x1 = quad->x0 + width;
        quad->y1 = quad->y0;
        quad->y2 = quad->y0 + part[11];
        quad->x3 = quad->x1;
        quad->y3 = quad->y2;
        quad->clut = GetClut(352, 485);
        quad->tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 36 : 20;
#endif
        AddPrim(sp_CurFrameBuffer + 4, quad);
        sp_NextPrim += sizeof(MenuQuad);
        part += 16;
    } while (--count);
}
#endif

/* Draw a full-screen fade tile in gray or blue between two draw-mode packets. */
void Gfx_DrawScreenFade(s32 shade) {
    u8 *mode = sp_NextPrim;
    TilePrim *tile;
    s32 tpage;

    SetDrawMode(mode, 0, 0, 0, 0);
    AddPrim(sp_CurFrameBuffer + 16, mode);
    sp_NextPrim += 12;
    tile = (TilePrim *)sp_NextPrim;
    tile->x = 0;
    tile->y = 0;
    tile->w = 320;
#ifdef VERSION_EU
    tile->h = 256;
#else
    tile->h = 240;
#endif
    tile->len = 3;
    tile->code = 0x60;
    SetSemiTrans(tile, 1);
    if (g_CameraTransitionFlag == 2) {
        tile->r = 0;
        tile->g = 0;
        tile->b = shade;
    } else {
        tile->r = shade;
        tile->g = shade;
        tile->b = shade;
    }
    AddPrim(sp_CurFrameBuffer + 16, tile);
    sp_NextPrim += sizeof(TilePrim);
    mode = sp_NextPrim;
#ifdef VERSION_JP
    if (g_CameraTransitionFlag == 1 || g_CameraTransitionFlag == 2) {
#else
    if (sp_ScreenFlashFlag == 1 || g_CameraTransitionFlag == 1 || g_CameraTransitionFlag == 2) {
#endif
#ifdef VERSION_EU
        tpage = 0x20;
#else
        tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 0x80 : 0x20;
#endif
    } else {
#ifdef VERSION_EU
        tpage = 0x40;
#else
        tpage = GetGraphType() == 1 || GetGraphType() == 2 ? 0x100 : 0x40;
#endif
    }
    SetDrawMode(mode, 0, 0, tpage, 0);
    AddPrim(sp_CurFrameBuffer + 16, mode);
    sp_NextPrim += 12;
}

/* Builds four 2D points from polar coordinates (Math_CosScale/Math_SinScale are probably
 * cos/sin-scaled lookups): p[0..1] at angle+0x140, p[2..3] at angle+0xC0 (radius r/2), and
 * p[4..7] = those points offset by the vector (angle, len). Probably a rotated quad. */
void Gfx_PolarQuad(s16 *p, s32 angle, s16 r, s16 len) {
    u32 ang = angle & 0xFF;
    s32 a;
    s32 h;
    s16 dx, dy;
    a = (ang + 0x140) & 0xFF;
    h = r >> 1;
    p[0] = Math_CosScale(a, h);
    p[1] = Math_SinScale(a, h);
    a = (ang + 0xC0) & 0xFF;
    p[2] = Math_CosScale(a, h);
    p[3] = Math_SinScale(a, h);
    dx = Math_CosScale(ang, len);
    dy = Math_SinScale(ang, len);
    p[4] = p[0] + dx;
    p[5] = p[1] + dy;
    p[6] = p[2] + dx;
    p[7] = p[3] + dy;
}

/* Update one or both trail quads, or clear their corners for other modes. */
void Gfx_UpdateTrail(obj, x, y)
    Obj *obj;
    s16 x, y;
{
    TrailQuads *queue = (TrailQuads *)g_CurrentEffect;

    switch (queue->mode) {
    case 1:
        {
            TrailQuads *trail = (TrailQuads *)g_CurrentEffect;
            s16 *p;

            trail->angle[0] = (*(s16 *)&obj->throwAngle + 128) & 255;
            {
                s16 *corners = trail->points[0];
                s32 angle = trail->angle[0];
                s16 len = trail->length[0];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = Math_CosScale(a, 8);
                corners[1] = Math_SinScale(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = Math_CosScale(a, 8);
                corners[3] = Math_SinScale(a, 8);
                dx = Math_CosScale(ang, len);
                dy = Math_SinScale(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)g_CurrentEffect;
            trail->origin[0].x = x;
            trail->origin[0].y = y;
            p = trail->points[0];
            p[0] += x;
            p[2] += x;
            p[4] += x;
            p[6] += x;
            p[1] += y;
            p[3] += y;
            p[5] += y;
            p[7] += y;
        }
        return;
    case 2:
        {
            TrailQuads *trail = (TrailQuads *)g_CurrentEffect;
            s16 *p;

            trail->angle[1] = (*(s16 *)&obj->throwAngle + 128) & 255;
            {
                s16 *corners = trail->points[1];
                s32 angle = trail->angle[1];
                s16 len = trail->length[1];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = Math_CosScale(a, 8);
                corners[1] = Math_SinScale(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = Math_CosScale(a, 8);
                corners[3] = Math_SinScale(a, 8);
                dx = Math_CosScale(ang, len);
                dy = Math_SinScale(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)g_CurrentEffect;
            trail->origin[1].x = x;
            trail->origin[1].y = y;
            p = trail->points[1];
            p[0] += x;
            p[2] += x;
            p[4] += x;
            p[6] += x;
            p[1] += y;
            p[3] += y;
            p[5] += y;
            p[7] += y;
        }
        {
            TrailQuads *trail = (TrailQuads *)g_CurrentEffect;
            s16 *p;

            {
                s16 *corners = trail->points[0];
                s32 angle = trail->angle[0];
                s16 len = trail->length[0];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = Math_CosScale(a, 8);
                corners[1] = Math_SinScale(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = Math_CosScale(a, 8);
                corners[3] = Math_SinScale(a, 8);
                dx = Math_CosScale(ang, len);
                dy = Math_SinScale(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)g_CurrentEffect;
            p = trail->points[0];
            p[0] += trail->origin[0].x;
            p[2] += trail->origin[0].x;
            p[4] += trail->origin[0].x;
            p[6] += trail->origin[0].x;
            p[1] += trail->origin[0].y;
            p[3] += trail->origin[0].y;
            p[5] += trail->origin[0].y;
            p[7] += trail->origin[0].y;
        }
        return;
    case 3:
        {
            TrailQuads *trail = (TrailQuads *)g_CurrentEffect;
            s16 *p;

            trail->angle[0] = (*(s16 *)&obj->throwAngle + 128) & 255;
            {
                s16 *corners = trail->points[0];
                s32 angle = trail->angle[0];
                s16 len = trail->length[0];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = Math_CosScale(a, 8);
                corners[1] = Math_SinScale(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = Math_CosScale(a, 8);
                corners[3] = Math_SinScale(a, 8);
                dx = Math_CosScale(ang, len);
                dy = Math_SinScale(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)g_CurrentEffect;
            trail->origin[0].x = x;
            trail->origin[0].y = y;
            p = trail->points[0];
            p[0] += x;
            p[2] += x;
            p[4] += x;
            p[6] += x;
            p[1] += y;
            p[3] += y;
            p[5] += y;
            p[7] += y;
        }
        {
            TrailQuads *trail = (TrailQuads *)g_CurrentEffect;
            s16 *p;

            {
                s16 *corners = trail->points[1];
                s32 angle = trail->angle[1];
                s16 len = trail->length[1];
                u32 ang = angle & 0xFF;
                s32 a;
                s16 dx, dy;

                a = (ang + 0x140) & 0xFF;
                corners[0] = Math_CosScale(a, 8);
                corners[1] = Math_SinScale(a, 8);
                a = (ang + 0xC0) & 0xFF;
                corners[2] = Math_CosScale(a, 8);
                corners[3] = Math_SinScale(a, 8);
                dx = Math_CosScale(ang, len);
                dy = Math_SinScale(ang, len);
                corners[4] = corners[0] + dx;
                corners[5] = corners[1] + dy;
                corners[6] = corners[2] + dx;
                corners[7] = corners[3] + dy;
            }
            trail = (TrailQuads *)g_CurrentEffect;
            p = trail->points[1];
            p[0] += trail->origin[1].x;
            p[2] += trail->origin[1].x;
            p[4] += trail->origin[1].x;
            p[6] += trail->origin[1].x;
            p[1] += trail->origin[1].y;
            p[3] += trail->origin[1].y;
            p[5] += trail->origin[1].y;
            p[7] += trail->origin[1].y;
        }
        return;
    }
    {
        /* Keep the fallback pointer in s2 and the length in s3, opposite the active cases. */
        TrailQuads *clear;
        s16 *p;
        register TrailQuads *current __asm__("$18") = (TrailQuads *)g_CurrentEffect;
        current->angle[0] = (*(s16 *)&obj->throwAngle + 128) & 255;
        {
            s16 *corners = current->points[0];
            s32 angle = current->angle[0];
            s16 len = current->length[0];
            u32 ang = angle & 0xFF;
            s32 a;
            s16 dx, dy;

            a = (ang + 0x140) & 0xFF;
            corners[0] = Math_CosScale(a, 8);
            corners[1] = Math_SinScale(a, 8);
            a = (ang + 0xC0) & 0xFF;
            corners[2] = Math_CosScale(a, 8);
            corners[3] = Math_SinScale(a, 8);
            dx = Math_CosScale(ang, len);
            dy = Math_SinScale(ang, len);
            corners[4] = corners[0] + dx;
            corners[5] = corners[1] + dy;
            corners[6] = corners[2] + dx;
            corners[7] = corners[3] + dy;
        }
        clear = (TrailQuads *)g_CurrentEffect;
        p = clear->points[0];
        p[0] = p[2] = p[4] = p[6] = 0;
        p[1] = p[3] = p[5] = p[7] = 0;
        p = clear->points[1];
        p[0] = p[2] = p[4] = p[6] = 0;
        p[1] = p[3] = p[5] = p[7] = 0;
    }
}

