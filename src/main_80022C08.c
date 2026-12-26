#include "common.h"
#include "gte_macros.h"

extern u8 *sp_RenderVerts;

typedef struct { u16 unk0; u16 unk2; } Unk53DC;
extern Frame8 *g_StageAreaBounds[];
extern u8 g_CameraWork[];
extern void Camera_UpdateController(u8 *);
extern u8 *g_StageAreaTables[];
extern s16 sp_CamRotY;
typedef struct { u16 a, b, c, d; } Quad16;
extern Quad16 g_ControlSchemeMaps[];
extern u16 sp_BtnJump, sp_BtnCancel, sp_BtnMenu;
extern u8 g_RumbleMotor0, g_RumbleMotor1, g_RumbleActive, g_RumbleDuration, g_RumbleTimer0, g_RumbleTimer1;
extern u8 g_RawPadBuf[];
extern void func_8006A9EC(void *, void *);
extern void func_80068A1C(void);
extern u8 g_AreaTransitionState;
extern s32 g_CollectedBitmask[][8];
extern s16 g_HudFlashTimer;
extern void Hud_UpdateGauges(u8 *);

/* Dispatch an active object inside the camera window with the given margin. */
s32 Obj_DispatchIfVisibleMargin(Obj *obj, s32 margin)
{
    if (!obj->active) return 0;
    obj->inView = 0;
    if ((u16)(obj->xRef->h.i - sp_ViewLeft + margin) > 320 + (s16)margin * 2) return 0;
    if ((u16)(sp_ViewBottom - obj->y.h.i + margin) > 240 + (s16)margin * 2) return 0;
    obj->inView = 1;
    switch (obj->dispatchList & 0x7F) {
    case 1: ObjList1_Push(obj); break;
    case 2: ObjList2_Push(obj); break;
    case 3: ObjList3_Push(obj); break;
    case 4: ObjList4_Push(obj); break;
    case 5: ObjList5_Push(obj); break;
    case 7: ObjList6_Push(obj); break;
    case 8: ObjList7_Push(obj); break;
    }
    return 1;
}

/* Dispatch an active object inside the horizontal camera bounds with the given margin. */
s32 Obj_DispatchIfVisibleX(Obj *obj, s32 margin)
{
    if (!obj->active) return 0;
    obj->inView = 0;
    if ((u16)(obj->xRef->h.i - sp_ViewLeft + margin) > 320 + (s16)margin * 2) return 0;
    obj->inView = 1;
    switch (obj->dispatchList & 0x7F) {
    case 1: ObjList1_Push(obj); break;
    case 2: ObjList2_Push(obj); break;
    case 3: ObjList3_Push(obj); break;
    case 4: ObjList4_Push(obj); break;
    case 5: ObjList5_Push(obj); break;
    case 7: ObjList6_Push(obj); break;
    case 8: ObjList7_Push(obj); break;
    }
    return 1;
}

/* Dispatch an active object within 64 pixels of the camera window. */
s32 Obj_DispatchIfVisible(void *p)
{
    Obj *obj = p;

    if (!obj->active) return 0;
    obj->inView = 0;
    if ((u16)(obj->xRef->h.i - sp_ViewLeft + 64) >= 449) return 0;
    if ((u16)(sp_ViewBottom - obj->y.h.i + 64) >= 369) return 0;
    obj->inView = 1;
    switch (obj->dispatchList & 0x7F) {
    case 1: ObjList1_Push(obj); break;
    case 2: ObjList2_Push(obj); break;
    case 3: ObjList3_Push(obj); break;
    case 4: ObjList4_Push(obj); break;
    case 5: ObjList5_Push(obj); break;
    case 7: ObjList6_Push(obj); break;
    case 8: ObjList7_Push(obj); break;
    }
    return 1;
}

/* Test whether the active object lies within the camera window. */
s32 Obj_IsVisible(Obj *obj) {
    /* GCC 2.7.2 keeps the object pointer in a1 for the y check. */
    register Obj *position __asm__("$5") = obj;
    s32 result;

    if (obj->active) {
        if ((u16)(obj->xRef->h.i - sp_ViewLeft + 64) < 449) {
            goto checkY;
        }
    }
    result = 0;
    goto done;

checkY:
    result = (u16)(sp_ViewBottom - position->y.h.i + 64) < 369;
done:
    return result;
}

/* Returns whether (x,y) is within the camera window (0x1C1 x 0x171). */
s32 Camera_IsPointVisible(s16 x, s16 y)
{
    if ((u16)(x - sp_ViewLeft + 0x40) < 0x1C1)
        return (u16)(sp_ViewBottom - y + 0x40) < 0x171;
    return 0;
}

/* Mark active objects outside the camera bounds for removal. */

void Obj_CullOffscreen(Obj *obj) {
    u8 frame[1]; /* Preserve the retail leaf function's stack frame. */

    if (obj->active) {
#ifdef VERSION_EU
        s32 limit = g_CamBoundMaxY + 0xA0;
#else
        s32 limit = g_CamBoundMaxY + 0x98;
#endif
        s16 y = obj->y.h.i;

        if (y >= limit) {
            goto remove;
        }
        if ((u16)(obj->xRef->h.i - sp_ViewLeft + 0xA0) >= 0x280) {
            goto remove;
        }
        if ((u16)(sp_ViewBottom - y + 0xA0) >= 0x230) {
        remove:
            obj->state = 3;
            obj->active = 2;
            obj->inView = 0;
        }
    }
}

/* Mark active objects outside the expanded camera bounds for removal. */
void Obj_CullOffscreenWide(Obj *obj, s16 margin) {
    u8 frame[1]; /* Preserve the retail leaf function's stack frame. */

    if (obj->active) {
#ifdef VERSION_EU
        s32 limit = g_CamBoundMaxY + 0xA0;
#else
        s32 limit = g_CamBoundMaxY + 0x98;
#endif
        s16 y = obj->y.h.i;
        s16 distance;

        if (y >= limit) {
            goto remove;
        }
        distance = obj->xRef->h.i - sp_ViewLeft;
        if ((u16)(distance + margin) >= margin * 2 + 0x140) {
            goto remove;
        }
        distance = sp_ViewBottom - y;
        if ((u16)(distance + margin) >= margin * 2 + 0xF0) {
        remove:
            obj->state = 3;
            obj->active = 2;
            obj->inView = 0;
        }
    }
}

/* Approximate an angle in 256 units per turn using the smaller component ratio. */
s32 Math_Atan2(s32 dx, s32 dy) {
    s32 angle;

    if (dx == 0) {
        return dy < 0 ? 64 : 192;
    }
    if (dy == 0) {
        return dx > 0 ? 0 : 128;
    }
    if (dx > 0) {
        if (dy <= 0) {
            if (dy + dx > 0) {
                angle = ((dy << 16) / dx) >> 11;
                return -angle;
            }
            angle = ((dx << 16) / dy) >> 11;
            return 64 + angle;
        }
        if (dy - dx <= 0) {
            angle = ((dy << 16) / dx) >> 11;
            if (angle == 0) {
                return 0;
            }
            return 256 - angle;
        }
        angle = ((dx << 16) / dy) >> 11;
        return 192 + angle;
    }
    if (dy <= 0) {
        if (dy - dx <= 0) {
            angle = ((dx << 16) / dy) >> 11;
            return 64 + angle;
        }
    } else if (dy + dx > 0) {
        angle = ((dx << 16) / dy) >> 11;
        return 192 + angle;
    }
    angle = ((dy << 16) / dx) >> 11;
    return 128 - angle;
}

/* Returns Math_Atan2(dx,dy) for two packed points, or 0 if they are equal (probably an angle). */
s32 Math_AngleBetween(SVec2 a, SVec2 b)
{
    if (a.x == b.x && a.y == b.y) return 0;
    return Math_Atan2(b.x - a.x, b.y - a.y);
}

/* Set up the double-buffer pointer pair of an object for the current frame parity. */
void Obj_SetDoubleBufPointers(u8 *a)
{
    if (!(sp_FadeTarget & 1)) {
        *(u8 **)(a + 0x40) = a + 0x10;
        *(u8 **)(a + 0x44) = a + 0x18;
    } else {
        *(u8 **)(a + 0x44) = a + 0x10;
        *(u8 **)(a + 0x40) = a + 0x18;
    }
}

extern s32 *g_CamPrimaryAxis, *g_CamDepthAxis;

/* Set movement and depth pointers for the player, camera and three object pools. */
void Obj_AssignAxisPointers(void) {
    Obj *player = &g_Player;

    if (!(sp_FadeTarget & 1)) {
        g_PlayerXRef = (s16 *)&player->x;
        g_PlayerZRef = (s16 *)&player->z;
    } else {
        g_PlayerZRef = (s16 *)&player->x;
        g_PlayerXRef = (s16 *)&player->z;
    }
    if (!(sp_FadeTarget & 1)) {
        s32 *x = (s32 *)&sp_ViewCam.h[6];

        g_CamPrimaryAxis = x;
        g_CamDepthAxis = x + 2;
    } else {
        s32 *x = (s32 *)&sp_ViewCam.h[6];

        g_CamDepthAxis = x;
        g_CamPrimaryAxis = x + 2;
    }
    {
        u8 *entry = g_PoolEC[0];

        for (sp_ScanIdx = 0; sp_ScanIdx < 4; sp_ScanIdx++, entry += 0xEC) {
            Obj *obj = (Obj *)entry;

            if (obj->active) {
                if (!(sp_FadeTarget & 1)) {
                    obj->xRef = &obj->x;
                    obj->xRef2 = &obj->z;
                } else {
                    obj->xRef2 = &obj->x;
                    obj->xRef = &obj->z;
                }
            }
        }
    }
    {
        u8 *entry = g_ActorPool[0];

        for (sp_ScanIdx = 0; sp_ScanIdx < 200; sp_ScanIdx++, entry += 0xD4) {
            Obj *obj = (Obj *)entry;

            if (obj->active) {
                if (!(sp_FadeTarget & 1)) {
                    obj->xRef = &obj->x;
                    obj->xRef2 = &obj->z;
                } else {
                    obj->xRef2 = &obj->x;
                    obj->xRef = &obj->z;
                }
            }
        }
    }
    {
        u8 *entry = g_Pool6C;

        for (sp_ScanIdx = 0; sp_ScanIdx < 10; sp_ScanIdx++, entry += 0x6C) {
            Obj *obj = (Obj *)entry;

            if (obj->active) {
                if (!(sp_FadeTarget & 1)) {
                    obj->xRef = &obj->x;
                    obj->xRef2 = &obj->z;
                } else {
                    obj->xRef2 = &obj->x;
                    obj->xRef = &obj->z;
                }
            }
        }
    }
}

/* Return the selected bit mask for the current stage. */
s32 StageFlags_Get(s32 n) {
#ifdef VERSION_JP
    s32 word = n / 32;
    s32 bit = n % 32;
    /* Keep the base address in v0 after the division so the stage load follows it. */
    register u8 *base asm("v0");
    u32 stage;

    do {
        base = (u8 *)&g_Stage;
    } while (0);
    stage = *(u16 *)base;
    base += 0x34;
    return ((u32 (*)[8])base)[stage][word] & (1U << bit);
#else
    s32 word = n / 32;
    s32 bit = n % 32;
    /* Load the stage into v1 after computing the bit, keeping the row separate. */
    register s32 stage asm("v1");
    s32 row;

    do {
        stage = g_Stage;
    } while (0);
    row = stage;
    if (stage == 16) {
        row = 7;
    } else if (row == 17) {
        row = 12;
    }
    return g_CollectedBitmask[row][word] & (1U << bit);
#endif
}

/* Set the selected flag for the current stage. */
void StageFlags_Set(s32 n) {
#ifdef VERSION_JP
    s32 word = n / 32;
    s32 bit = n % 32;
    /* Keep the base address in v0 after the division so the stage load follows it. */
    register u8 *base asm("v0");
    u32 stage;

    do {
        base = (u8 *)&g_Stage;
    } while (0);
    stage = *(u16 *)base;
    base += 0x34;
    ((u32 (*)[8])base)[stage][word] |= 1U << bit;
#else
    s32 word = n / 32;
    s32 bit = n % 32;
    /* Load the stage into v1 after computing the bit, keeping the row separate. */
    register s32 stage asm("v1");
    s32 row;

    do {
        stage = g_Stage;
    } while (0);
    row = stage;
    if (stage == 16) {
        row = 7;
    } else if (row == 17) {
        row = 12;
    }
    g_CollectedBitmask[row][word] |= 1U << bit;
#endif
}

/* Test the current area flag after summing the area counts of earlier stages. */
s32 StageFlags_Test(s32 n) {
    s32 i;
    s32 index = 0;
    u8 *base;
    s32 bit;
    u32 *flags;

    for (i = 0; i < g_Stage; i++) {
#ifdef VERSION_JP
        index += (u16)g_StageAreaCounts[i] * 2;
#else
        index += (u16)g_StageAreaCounts[i];
#endif
    }
    base = (u8 *)&g_Area;
#ifdef VERSION_JP
    index += *(u16 *)base * 2;
#else
    index += *(u16 *)base;
#endif
    if (n >= 32) {
        index++;
    }
    bit = n % 32;
    flags = (u32 *)(base + 0x232);
    return flags[index] & (1U << bit);
}

/* Set a flag after summing the area counts of earlier stages. */
void AreaFlags_Set(s32 n) {
    s32 i;
    s32 index = 0;
    u8 *base;
    s32 bit;
    u32 *flags;

    for (i = 0; i < g_Stage; i++) {
#ifdef VERSION_JP
        index += (u16)g_StageAreaCounts[i] * 2;
#else
        index += (u16)g_StageAreaCounts[i];
#endif
    }
    base = (u8 *)&g_Area;
#ifdef VERSION_JP
    index += *(u16 *)base * 2;
#else
    index += *(u16 *)base;
#endif
    if (n >= 32) {
        index++;
    }
    bit = n % 32;
    flags = (u32 *)(base + 0x232);
    flags[index] |= (1U << bit);
}

/* Insertion sort of n u32 values (ascending). */
void Sort_U32Insertion(s32 n, u32 *a)
{
    s32 i, j;
    u32 v;
    for (i = 1; i < n; i++) {
        v = a[i];
        for (j = i - 1; j >= 0 && v < a[j]; j--)
            a[j + 1] = a[j];
        a[j + 1] = v;
    }
}

/* Spawn a type-3 actor at (x,y,z) (16.16 fixed). */
void Effect_SpawnAtFixedPos(u8 a, s16 x, s16 y, s16 z)
{
    u8 *p = Actor_AllocEffect();
    if (p) {
        p[0] = 1;
        p[2] = a;
        *(s32 *)(p + 0x10) = x << 16;
        *(s32 *)(p + 0x14) = y << 16;
        *(s32 *)(p + 0x18) = z << 16;
    }
}

extern u32 g_StageVisitBits[];

/* Spawn an object for an entry with byte 4 equal to 2 and its area flag clear. */
Obj *Stage_SpawnFlaggedEntry(u8 *entry) {
    s32 n = entry[3];
    s32 i;
    s32 index = 0;
    Obj *obj;
    s32 bit;

    for (i = 0; i < g_Stage; i++) {
#ifdef VERSION_JP
        index += (u16)g_StageAreaCounts[i] * 2;
#else
        index += (u16)g_StageAreaCounts[i];
#endif
    }
#ifdef VERSION_JP
    index += g_Area * 2;
#else
    index += g_Area;
#endif
    if (n >= 32) {
        index++;
    }
    bit = n % 32;
    if (g_StageVisitBits[index] & (1 << bit)) {
        return NULL;
    }
    if (entry[4] != 2) {
        return NULL;
    }
    obj = Actor_AllocEnemy();
    if (obj == NULL) {
        return NULL;
    }
    obj->type = entry[0];
    obj->subtype = entry[1];
    obj->active = 2;
    obj->variant = entry[2] | 0x80;
    obj->brightness = entry[3];
    return obj;
}

/* Copy the 4 u16 params of entry g_ControlScheme to the scratchpad. */
void Camera_CopyStageParamsToScratch(void)
{
    s16 i = g_ControlScheme;
    sp_BtnConfirm = g_ControlSchemeMaps[i].a;
    sp_BtnJump = g_ControlSchemeMaps[i].b;
    sp_BtnCancel = g_ControlSchemeMaps[i].c;
    sp_BtnMenu = g_ControlSchemeMaps[i].d;
}

typedef struct {
    u32 tag : 24;
    u32 len : 8;
} MenuTag;

extern u8 g_GlyphPrimEnd[], g_GlyphPrimBufLimit[];

/* Draw a string of eight-pixel glyphs and add the texture page command. */
void Text_DrawGlyphs8(s32 left, s32 top, s16 palette, u8 *string) {
    typedef struct {
        MenuTag header;
        u8 r, g, b, code;
        s16 x, y;
        u8 u, v;
        u16 clut;
    } Glyph;
    u8 *text = string;
    s32 x = left, y = top;
    Glyph temp;
    Glyph *glyph = &temp;
    Glyph *packet;
    MenuTag *mode;

    while (*text) {
        MenuTag *ot;

        if (g_GlyphPrimPtr >= g_GlyphPrimEnd + sp_CurBufIdx * 1920) {
            break;
        }
        glyph->header.len = 3;
        glyph->code = 0x75;
        glyph->r = 128;
        glyph->g = 128;
        glyph->b = 128;
        glyph->code &= ~2;
        glyph->x = x;
        glyph->y = y;
        glyph->u = (*text & 15) * 8;
        glyph->v = (*text >> 4) * 8;
        glyph->clut = GetClut(368, palette + 496);
        packet = (Glyph *)g_GlyphPrimPtr;
        *packet = *glyph;
        ot = (MenuTag *)sp_CurFrameBuffer;
        packet->header.tag = ot->tag;
        ot->tag = (u32)packet;
        g_GlyphPrimPtr += sizeof(Glyph);
        text++;
        x += 8;
    }
    mode = (MenuTag *)g_GlyphPrimPtr;
    if ((u8 *)mode < g_GlyphPrimBufLimit + sp_CurBufIdx * 1920) {
        MenuTag *ot;

        SetDrawMode(mode, 0, 0, 21, 0);
        ot = (MenuTag *)sp_CurFrameBuffer;
        mode->tag = ot->tag;
        ot->tag = (u32)mode;
        g_GlyphPrimPtr += 12;
    }
}

typedef struct {
    MenuTag header;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} MenuSprite;

#ifndef VERSION_JP
extern void Menu_DrawScaledRect(s16, s16, s16, s16, s16);
void Gfx_DrawFrontSprite(s16 x, s16 y, s16 index);

/* Draw a seven-by-six checkerboard of alternating sprites. */
void Gfx_DrawCheckerboard(s32 first, s16 angle)
{
    s32 row, col;
    MenuTag *mode, *ot;

#ifdef VERSION_EU
    Menu_DrawScaledRect(192, 160, 0, 0, angle);
#else
    if (GetGraphType() != 1) {
        GetGraphType();
    }
    Menu_DrawScaledRect(192, 128, 0, 0, angle);
#endif
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 7; col++) {
            if ((col + row) & 1) {
                Gfx_DrawFrontSprite(col * 48, row * 48, 1 - first);
            } else {
                Gfx_DrawFrontSprite(col * 48, row * 48, first);
            }
        }
    }
    mode = (MenuTag *)g_GlyphPrimPtr;
    SetDrawMode(mode, 0, 0, 0, 0);
    ot = (MenuTag *)sp_CurFrameBuffer;
    mode->tag = ot->tag;
    ot->tag = (u32)mode;
    g_GlyphPrimPtr += 12;
}

/* Draw two items with a height depending on video mode (GetGraphType). */
void Gfx_DrawVideoModeBars(s16 v)
{
#ifdef VERSION_EU
    Menu_DrawScaledRect(0x68, 0x60, 1, 0x14, v);
    Menu_DrawScaledRect(0xA0, 0x60, 2, 0x14, v);
#else
    s32 h;
    if (GetGraphType() == 1 || GetGraphType() == 2) h = 0x24;
    else h = 0x14;
    Menu_DrawScaledRect(0x68, 0x60, 1, h, v);
    Menu_DrawScaledRect(0xA0, 0x60, 2, h, v);
#endif
}

extern u16 g_UiSpriteU[], g_UiSpriteV[], g_UiSpriteW[], g_UiSpriteH[];
extern s16 g_UiSpriteClutX[], g_UiSpriteClutY[];

/* Draw the selected sprite at the start of the ordering table. */
void Gfx_DrawFrontSprite(s16 x, s16 y, s16 index)
{
    MenuSprite *sprite = (MenuSprite *)g_GlyphPrimPtr;
    MenuTag *ot;

    sprite->header.len = 4;
    sprite->code = 0x65;
    sprite->r = 128;
    sprite->g = 128;
    sprite->b = 128;
    sprite->code &= ~2;
    sprite->x = x;
    sprite->y = y;
    sprite->u = g_UiSpriteU[index * 6];
    sprite->v = g_UiSpriteV[index * 6];
    sprite->w = g_UiSpriteW[index * 6];
    sprite->h = g_UiSpriteH[index * 6];
    sprite->clut = GetClut(g_UiSpriteClutX[index * 6], g_UiSpriteClutY[index * 6]);
    ot = (MenuTag *)sp_CurFrameBuffer;
    sprite->header.tag = ot->tag;
    ot->tag = (u32)sprite;
    g_GlyphPrimPtr += sizeof(MenuSprite);
}

/* Vertices use the full dimensions and UVs use only their low bytes. */
typedef union {
    u16 full;
    u8 lo;
} MenuSize;

extern u16 g_UiQuadU[], g_UiQuadV[];
extern MenuSize g_MenuBoxSizes[][6];
extern s16 g_UiQuadClutX[], g_UiQuadClutY[];

/* Expand a menu texture about its center and prepend it to the ordering table. */
void Menu_DrawScaledRect(s16 x, s16 y, s16 index, s16 page, s16 angle) {
    typedef struct {
        MenuTag header;
        u8 r, g, b, code;
        s16 x0, y0;
        u8 u0, v0;
        u16 clut;
        s16 x1, y1;
        u8 u1, v1;
        u16 page;
        s16 x2, y2;
        u8 u2, v2;
        u16 pad2;
        s16 x3, y3;
        u8 u3, v3;
        u16 pad3;
    } MenuQuad;
    MenuQuad *quad;
    MenuTag *ot;
    s16 size;
    s32 sample;
    s32 i;

    if (!index) {
        sample = g_SinTable[angle];
        size = (u32)sample >> 11;
    } else {
        sample = g_SinTable[angle];
        sample = (sample * 4) >> 12;
        size = sample + 4;
    }

    quad = (MenuQuad *)g_GlyphPrimPtr;
    quad->header.len = 9;
    quad->code = 0x2C;
    quad->r = 128;
    quad->g = 128;
    quad->b = 128;
    quad->code &= ~2;

    i = index;
    quad->x0 = x - size;
    quad->y0 = y - size;
    quad->x1 = size + (x + g_MenuBoxSizes[i][0].full);
    quad->y1 = y - size;
    quad->x2 = x - size;
    quad->y2 = size + (y + g_MenuBoxSizes[i][1].full);
    quad->x3 = size + (x + g_MenuBoxSizes[i][0].full);
    quad->y3 = size + (y + g_MenuBoxSizes[i][1].full);

    quad->u0 = g_UiQuadU[i * 6];
    quad->v0 = g_UiQuadV[i * 6];
    quad->u1 = quad->u0 + g_MenuBoxSizes[i][0].lo - 1;
    quad->v1 = quad->v0;
    quad->u2 = quad->u0;
    quad->v2 = quad->v0 + g_MenuBoxSizes[i][1].lo - 1;
    quad->u3 = quad->u1;
    quad->v3 = quad->v2;
    quad->clut = GetClut(g_UiQuadClutX[i * 6], g_UiQuadClutY[i * 6]);
    quad->page = page;

    ot = (MenuTag *)sp_CurFrameBuffer;
    quad->header.tag = ot->tag;
    ot->tag = (u32)quad;
    g_GlyphPrimPtr += sizeof(MenuQuad);
}
#endif

/* Set the stage/area flag bit given by the current stage/area table. */
void Stage_MarkCurrentAreaFlag(void)
{
    u8 *base = (u8 *)&g_Stage;
    u8 *p = g_StageAreaTables[*(u16 *)base] + g_Area * 2;
    u16 *f = (u16 *)(base + 0x964);
    f[p[0]] |= 1 << p[1];
}

extern s16 **g_StageEntrySpawns[];

/* Load three fixed-point coordinates and apply area-specific X overrides. */
void Stage_LoadEntryCoords(u8 *data)
{
    u16 *stage = &g_Stage;
    /* Read the adjacent stage and area pair, then reload stage after the stores. */
    s16 *p = g_StageEntrySpawns[*(volatile u16 *)stage][stage[1]] + g_AreaEntry * 4;

#ifdef VERSION_JP
    *(s32 *)(data + 0xDC) = *p++ << 16;
    *(s32 *)(data + 0xE0) = p[0] << 16;
    *(s32 *)(data + 0xE4) = p[1] << 16;
    switch (*stage) {
    case 0:
        if (!g_AreaEnteredFlag && g_Area == 0) {
            *(s16 *)(data + 0xDE) = 64;
        } else if (g_Area == 3) {
            *(s16 *)(data + 0xDE) = 210;
        }
        break;
    case 2:
        if (g_Area == 4) *(s16 *)(data + 0xDE) = 144;
        break;
    case 4:
        if (g_Area == 15) *(s16 *)(data + 0xDE) = 144;
        break;
    case 10:
        if (g_Area == 8) *(s16 *)(data + 0xDE) = 144;
        break;
    }
#else
    *(s32 *)(data + 0xEC) = *p++ << 16;
    *(s32 *)(data + 0xF0) = p[0] << 16;
    *(s32 *)(data + 0xF4) = p[1] << 16;
    switch (*stage) {
    case 0:
        if (!g_AreaEnteredFlag && g_Area == 0) {
            *(s16 *)(data + 0xEE) = 64;
        } else if (g_Area == 3) {
            *(s16 *)(data + 0xEE) = 210;
        }
        break;
    case 2:
        if (g_Area == 4) *(s16 *)(data + 0xEE) = 144;
        break;
    case 4:
        if (g_Area == 15) *(s16 *)(data + 0xEE) = 144;
        break;
    case 10:
        if (g_Area == 8) *(s16 *)(data + 0xEE) = 144;
        break;
    }
#endif
}

/* Set the player's entry position and facing axes, and flag the current area. */
void Player_SetEntryPosition(void) {
    Obj *player = &g_Player;
    s16 *p;
    u16 flags;
    u8 *base;
    u8 *area;
    u16 *marked;

    player->active = 3;
    if (sp_CurThread->pad50[0x18]) {
        g_PlayerControlMode = 4;
        if (*(u32 *)&g_Stage == 0x20000) {
            g_AreaEntry = 2;
        }
    }
    p = g_StageEntrySpawns[g_Stage][g_Area] + g_AreaEntry * 4;
    player->x.w = *p++ << 16;
    player->y.w = *p++ << 16;
    player->z.w = *p << 16;
    flags = p[1];
    sp_FadeTarget = flags & 1;
    g_GameState.pad2D[0] = flags >> 8;
    if (!sp_FadeTarget) {
        player->xRef = &player->x;
        player->xRef2 = &player->z;
    } else {
        player->xRef2 = &player->x;
        player->xRef = &player->z;
    }
    /* Keep the area flag store ahead of the entry mode load. */
    do {
        base = &g_GameState.depthLayerCur;
        *base = player->xRef2->h.i / 90;
        area = g_StageAreaTables[g_Stage] + g_Area * 2;
        marked = (u16 *)(base + 0x960);
        marked[area[0]] |= 1 << area[1];
    } while (0);
    if (g_PlayerControlMode == 3 || !g_AreaEnteredFlag) {
        Stage_LoadEntryCoords((u8 *)player);
#ifdef VERSION_JP
        player->x.h.i = *(s16 *)((u8 *)player + 0xDE);
#else
        player->x.h.i = *(s16 *)((u8 *)player + 0xEE);
#endif
        player->y.h.i -= 260;
    } else if (sp_CurThread->pad50[0x18]) {
        sp_CurThread->pad50[0x18] = 0;
        *(PlayerPosition *)&g_Player.x = g_SavedPlayerPos;
    }
}

/* Copy the 4 u16 params for the current stage/area into obj+0x2C..0x32. */
void Stage_CopyAreaBoundsToObj(u16 *a)
{
    u16 *p = (u16 *)(g_StageAreaBounds[g_Stage] + g_Area);
    a[0x16] = *p++;
    a[0x17] = *p++;
    a[0x18] = *p;
    a[0x19] = p[1];
}

/* Copy the 4th u16 param for the current stage/area into obj+0x32. */
void Stage_CopyAreaBound3ToObj(u16 *a) { Frame8 *p = g_StageAreaBounds[g_Stage] + g_Area; a[0x19] = p->duration; }

extern s32 sp_CamOffsetX, sp_CamDistZ32, sp_CamPosX32, sp_CamPosZ32, sp_ViewBiasZ32;

/* Initialize the camera at the stage entry, clamped to the area bounds. */
void Camera_InitArea(void)
{
    u8 pad[48]; /* Unused space in the original frame. */
    u8 *cam = g_CameraWork;
    u16 *stage;
    u16 *bounds;
    /* GCC otherwise swaps the position pointer with the clamp result in a0. */
    register s16 *p __asm__("a1");
    s16 bias;
    /* Shift into v0 so the fixed-point height does not overwrite a0. */
    register s32 height __asm__("v0");
    s32 *axis;

    *cam = 1;
    bounds = (u16 *)(g_StageAreaBounds[g_Stage] + g_Area);
    g_CamBoundMinX = *bounds++;
    g_CamBoundMaxX = *bounds++;
    g_CamBoundMinY = *bounds++;
    g_CamBoundMaxY = *bounds;
    if (!(sp_FadeTarget & 1)) {
        s32 *x = (s32 *)&sp_ViewCam.h[6];

        g_CamPrimaryAxis = x;
        g_CamDepthAxis = x + 2;
    } else {
        s32 *x = (s32 *)&sp_ViewCam.h[6];

        g_CamDepthAxis = x;
        g_CamPrimaryAxis = x + 2;
    }
#ifdef VERSION_JP
    sp_CamDistZ32 = -(544 << 16);
    sp_CamOffsetX = 0;
    sp_CamOffsetY = 0;
#else
    sp_CamOffsetX = 0;
    sp_CamOffsetY = 0;
    stage = &g_Stage;
    if ((*stage == 4 && g_Area < 4) || *(u32 *)stage == 0x50000) {
        sp_CamDistZ32 = -(576 << 16);
    } else {
        sp_CamDistZ32 = -(544 << 16);
    }
#endif
    p = g_StageEntrySpawns[g_Stage][g_Area];
    p += g_AreaEntry * 4;
    /* Other task states leave bias unset in the original. */
    switch (sp_CurThread->exitRequest) {
    case 1:
    case 2:
        bias = -56;
        break;
    case 4:
    case 5:
    case 6:
        bias = 0;
        break;
    }
    if (!(sp_FadeTarget & 1)) {
        {
            s32 x = *p++;
            s32 limit = *(s16 *)(cam + 0x2C);
            s16 pos = x;
            s16 bound = limit;

            if (x < limit) {
                pos = bound;
            }
            sp_CamPosX32 = pos << 16;
        }
        {
            s16 input = *p++ + bias;
            s32 limit = *(s16 *)(cam + 0x32);
            /* Keep the clamped value in a0 while GCC widens the input for comparison. */
            register s16 pos __asm__("a0") = input;
            s32 y = input;
            s16 bound = limit;

            if (y > limit) {
                pos = bound;
            }
            height = pos << 16;
        }
        sp_CamPosY32 = height;
        sp_CamPosZ32 = *p << 16;
    } else {
        sp_CamPosX32 = *p++ << 16;
        {
            s16 input = *p++ + bias;
            s32 limit = *(s16 *)(cam + 0x32);
            /* Keep the clamped value in a0 while GCC widens the input for comparison. */
            register s16 pos __asm__("a0") = input;
            s32 y = input;
            s16 bound = limit;

            if (y > limit) {
                pos = bound;
            }
            height = pos << 16;
        }
        sp_CamPosY32 = height;
        {
            s32 x = *p;
            s32 limit = *(s16 *)(cam + 0x2C);
            s16 pos = x;
            s16 bound = limit;

            if (x < limit) {
                pos = bound;
            }
            sp_CamPosZ32 = pos << 16;
        }
    }
    if (sp_CamPosY < *(s16 *)(cam + 0x30)) {
        sp_CamPosY32 = *(s16 *)(cam + 0x30) << 16;
    } else if (sp_CamPosY > *(s16 *)(cam + 0x32)) {
        sp_CamPosY32 = *(s16 *)(cam + 0x32) << 16;
    }
    axis = *(s32 **)(cam + 0x34);
    if (((s16 *)axis)[1] > *(s16 *)(cam + 0x2E)) {
        *axis = *(s16 *)(cam + 0x2E) << 16;
    } else if (((s16 *)axis)[1] < *(s16 *)(cam + 0x2C)) {
        *axis = *(s16 *)(cam + 0x2C) << 16;
    }
    if (g_TransitionActive) {
        *(s32 *)(cam + 0x20) = 4096;
        if (sp_FadeTarget & 1) {
            *(s32 *)(cam + 0x24) = -4096;
        } else {
            *(s32 *)(cam + 0x24) = 4096;
        }
        *(s32 *)(cam + 0x78) = 0;
        *(s32 *)(cam + 0x7C) = (s16)sp_FadeTarget * 90 << 8;
    } else {
        *(s32 *)(cam + 0x20) = 0;
        *(s32 *)(cam + 0x24) = 0;
        *(s32 *)(cam + 0x78) = 0;
        *(s32 *)(cam + 0x7C) = (s16)sp_FadeTarget * 90 << 8;
    }
    Camera_SetMatrix(cam);
    sp_ViewX32 = *(s32 *)(cam + 8);
    sp_ViewY32 = *(s32 *)(cam + 0xC);
    sp_ViewZ32 = *(s32 *)(cam + 0x10);
    sp_ViewBiasX32 = *(s32 *)(cam + 8);
    sp_ViewBiasY32 = *(s32 *)(cam + 0xC) + sp_CamOffsetY;
    sp_ViewBiasZ32 = *(s32 *)(cam + 0x10);
}

/* Copy a 32-byte block. */
void Mem_CopyBlk32(Blk32 *s, Blk32 *d) { *d = *s; }

/* Copy the 32-byte scratchpad block sp_BaseCamMatrix (probably a matrix) to d. */
void Gte_CopyBaseCameraMatrix(void *d) { *(Blk32 *)d = sp_BaseCamMatrix; }

extern void Gte_SetLighting(u8 *);
/* Init the object matrix/light parameters. */
void Gte_InitObjLighting(u8 *o)
{
    *(s16 *)(o + 0x44) = 0x638;
    *(s16 *)(o + 0x46) = 0x800;
    *(s16 *)(o + 0x48) = 0;
    *(Blk32 *)(o + 0x20) = sp_BaseCamMatrix;
    *(s16 *)(o + 0x20) = 0xD00;
    *(s16 *)(o + 0x26) = 0xD00;
    *(s16 *)(o + 0x2C) = 0xD00;
    o[0x40] = 0xC0;
    o[0x41] = 0xC0;
    o[0x42] = 0xC0;
    Gte_SetLighting(o);
}

void SetFarColor(s32, s32, s32);
void SetBackColor(s32, s32, s32);
void SetColorMatrix(void *);
void ApplyMatrix(void *, void *, void *);
void SetFogNear(s32, s32);

/* Set the lighting colors, rotate the light direction, and configure fog. */
void Gte_SetLighting(u8 *obj) {
    s16 vertical[4];
    s32 direction[3];
    s32 z;

    SetFarColor(0xFF, 0xFF, 0xFF);
    SetBackColor(obj[0x40], obj[0x41], obj[0x42]);
    SetColorMatrix(obj + 0x20);
    *(Blk32 *)obj = sp_BaseCamMatrix;
    RotMatrixX(*(s16 *)(obj + 0x44), obj);
    RotMatrixY(*(s16 *)(obj + 0x46), obj);
    vertical[0] = 0;
    vertical[1] = 0x1000;
    vertical[2] = 0;
    ApplyMatrix(obj, vertical, direction);
    *(s16 *)(obj + 0) = direction[0];
    *(s16 *)(obj + 2) = direction[1];
    z = direction[2];
    *(s16 *)(obj + 6) = 0;
    *(s16 *)(obj + 8) = 0;
    *(s16 *)(obj + 0xA) = 0;
    *(s16 *)(obj + 0xC) = 0;
    *(s16 *)(obj + 0xE) = 0;
    *(s16 *)(obj + 0x10) = 0;
    *(s16 *)(obj + 4) = z;
    SetFogNear(0x118, 0x220);
}

/* Return immediately. */
void Gte_Nop1(void) {
}

/* Return immediately. */
void Gte_Nop2(void) {
}

/* Return immediately. */
void Gte_Nop3(void) {
}

typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb0;
    s16 v0[3];
    u16 uv0;
    s16 v1[3];
    u16 uv1;
    s16 v2[3];
    u16 uv2;
} MdlFT3;

typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb0;
    s16 v0[3];
    u16 uv0;
    s16 v1[3];
    u16 uv1;
    s16 v2[3];
    u16 uv2;
    s16 v3[3];
    u16 uv3;
} MdlFT4;

typedef struct {
    u32 tag;
} PrimTag;

#ifdef VERSION_JP
typedef struct {
    u32 rgb0;
    u32 uv0_clut;
    u32 uv1_tpage;
    u16 uv2;
    u16 pad0E;
    s16 v0[4];
    s16 v1[4];
    s16 v2[4];
} JpMdlFT3;

typedef struct {
    u32 rgb0;
    u16 uv0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u16 pad0E;
    u16 uv3;
    u16 pad12;
    s16 v0[4];
    s16 v1[4];
    s16 v2[4];
    s16 v3[4];
} JpMdlFT4;

typedef struct {
    u32 rgb0;
    u32 uv0_clut;
    u32 rgb1;
    u32 uv1_tpage;
    u32 rgb2;
    u16 uv2;
    u16 pad16;
    s16 v0[4];
    s16 v1[4];
    s16 v2[4];
} JpMdlGT3;

typedef struct {
    u32 rgb0;
    u32 uv0_clut;
    u32 rgb1;
    u32 uv1_tpage;
    u32 rgb2;
    u16 uv2;
    u16 pad16;
    u32 rgb3;
    u16 uv3;
    u16 pad1E;
    s16 v0[4];
    s16 v1[4];
    s16 v2[4];
    s16 v3[4];
} JpMdlGT4;

typedef struct {
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    u8 pad0C[0x34];
} JpMdlG3;

typedef struct {
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    u32 rgb3;
    u8 pad10[0x44];
} JpMdlG4;

typedef struct {
    u8 b[8];
} Blk8;

/* Subtract two bytes, clamping at zero. */
u8 Math_SubClampU8Jp(u8 a, u8 b) {
    s16 d = a - b;
    if (d < 0) {
        d = 0;
    }
    return d;
}

#define JP_CLAMP_SUB(a, b) ({ s16 _d = (a) - (b); if (_d < 0) _d = 0; (u8)_d; })

/* Project, cull, and submit counted flat-textured triangles (POLY_FT3) to the ordering table. */
void *Gte_SubmitPolyFT3Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x07000000;
        JpMdlFT3 *m = (JpMdlFT3 *)src;
        do {
            gte_ldv3c(src + 0x10);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p;
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241) {
                        if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321) {
                            *(u32 *)(p + 4) = m->rgb0;
                            *(u32 *)(p + 0xC) = m->uv0_clut;
                            *(u32 *)(p + 0x14) = m->uv1_tpage;
                            *(u16 *)(p + 0x1C) = m->uv2;
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x20;
                            }
                        }
                    }
                }
            }
            src += 0x28;
            m++;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, cull, and submit counted flat-textured quads (POLY_FT4) to the ordering table. */
void *Gte_SubmitPolyFT4Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x09000000;
        u8 *m = src;
        do {
            gte_ldv3c(src + 0x14);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(src + 0x2C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x20);
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241 || *(u16 *)(p + 0x22) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321 || *(u16 *)(p + 0x20) < 321) {
                                *(u32 *)(p + 4) = *(u32 *)m;
                                *(u32 *)(p + 0xC) = *(u32 *)(m + 4);
                                *(u32 *)(p + 0x14) = *(u32 *)(m + 8);
                                *(u16 *)(p + 0x1C) = *(u16 *)(m + 0xC);
                                *(u16 *)(p + 0x24) = *(u16 *)(m + 0x10);
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    sp_NextPrim += 0x28;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x34;
            m += 0x34;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, cull, and submit counted Gouraud-textured triangles (POLY_GT3) to the ordering table. */
void *Gte_SubmitPolyGT3Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x09000000;
        JpMdlGT3 *m = (JpMdlGT3 *)src;
        do {
            gte_ldv3c(src + 0x18);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p;
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x14), *(u32 *)(p + 0x20));
                    if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x16) < 241 || *(u16 *)(p + 0x22) < 241) {
                        if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x14) < 321 || *(u16 *)(p + 0x20) < 321) {
                            *(u32 *)(p + 4) = m->rgb0;
                            *(u32 *)(p + 0x10) = m->rgb1;
                            *(u32 *)(p + 0x1C) = m->rgb2;
                            *(u32 *)(p + 0xC) = m->uv0_clut;
                            *(u32 *)(p + 0x18) = m->uv1_tpage;
                            *(u16 *)(p + 0x24) = m->uv2;
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x28;
                            }
                        }
                    }
                }
            }
            src += 0x30;
            m++;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, cull, and submit counted Gouraud-textured quads (POLY_GT4) to the ordering table. */
void *Gte_SubmitPolyGT4Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x0C000000;
        JpMdlGT4 *m = (JpMdlGT4 *)src;
        do {
            gte_ldv3c(src + 0x20);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x14), *(u32 *)(p + 0x20));
                    gte_ldv0(src + 0x38);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x2C);
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x16) < 241 || *(u16 *)(p + 0x22) < 241 || *(u16 *)(p + 0x2E) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x14) < 321 || *(u16 *)(p + 0x20) < 321 || *(u16 *)(p + 0x2C) < 321) {
                                *(u32 *)(p + 4) = m->rgb0;
                                *(u32 *)(p + 0x10) = m->rgb1;
                                *(u32 *)(p + 0x1C) = m->rgb2;
                                *(u32 *)(p + 0x28) = m->rgb3;
                                *(u32 *)(p + 0xC) = m->uv0_clut;
                                *(u32 *)(p + 0x18) = m->uv1_tpage;
                                *(u16 *)(p + 0x24) = m->uv2;
                                *(u16 *)(p + 0x30) = m->uv3;
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    sp_NextPrim += 0x34;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x40;
            m++;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, light, cull, and submit counted flat triangles (POLY_F3) to the ordering table. */
void *Gte_SubmitLitPolyF3Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x04000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(src + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241) {
                        if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321) {
                            gte_ldrgb(src + 0x24);
                            gte_ldv0(src + 0x1C);
                            gte_nccs();
                            gte_strgb(p + 4);
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x14;
                            }
                        }
                    }
                }
            }
            src += 0x28;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, light, cull, and submit counted flat quads (POLY_F4) to the ordering table. */
void *Gte_SubmitLitPolyF4Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x05000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(src + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    gte_ldv0(src + 0x1C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x14);
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x16) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x14) < 321) {
                                gte_ldrgb(src + 0x2C);
                                gte_ldv0(src + 0x24);
                                gte_nccs();
                                gte_strgb(p + 4);
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    sp_NextPrim += 0x18;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x30;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, light, cull, and submit counted Gouraud triangles (POLY_G3) to the ordering table. */
void *Gte_SubmitLitPolyG3Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x06000000;
        do {
            gte_ldv3c(src + 0xC);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p;
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241) {
                        if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321) {
                            gte_ldrgb(src + 0x3C);
                            gte_ldv3c(src + 0x24);
                            gte_ncct();
                            gte_strgb3_m(*(u32 *)(p + 4), *(u32 *)(p + 0xC), *(u32 *)(p + 0x14));
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x1C;
                            }
                        }
                    }
                }
            }
            src += 0x40;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, light, cull, and submit counted Gouraud quads (POLY_G4) to the ordering table. */
void *Gte_SubmitLitPolyG4Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x08000000;
        do {
            gte_ldv3c(src + 0x10);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(src + 0x28);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x20);
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241 || *(u16 *)(p + 0x22) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321 || *(u16 *)(p + 0x20) < 321) {
                                gte_ldrgb(src + 0x50);
                                gte_ldv0(src + 0x48);
                                gte_nccs();
                                gte_strgb(p + 0x1C);
                                gte_ldv3c(src + 0x30);
                                gte_ncct();
                                gte_strgb3_m(*(u32 *)(p + 4), *(u32 *)(p + 0xC), *(u32 *)(p + 0x14));
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    sp_NextPrim += 0x24;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x54;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, cull, and submit counted unlit flat triangles (POLY_F3) to the ordering table. */
void *Gte_SubmitUnlitPolyF3Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x04000000;
        u32 *rgb = (u32 *)src;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(src + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241) {
                        if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321) {
                            *(u32 *)(p + 4) = *rgb;
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x14;
                            }
                        }
                    }
                }
            }
            src += 0x28;
            rgb = (u32 *)((u8 *)rgb + 0x28);
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, cull, and submit counted unlit flat quads (POLY_F4) to the ordering table. */
void *Gte_SubmitUnlitPolyF4Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x05000000;
        u32 *rgb = (u32 *)src;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(src + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    gte_ldv0(src + 0x1C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x14);
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x16) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x14) < 321) {
                                *(u32 *)(p + 4) = *rgb;
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    sp_NextPrim += 0x18;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x30;
            rgb = (u32 *)((u8 *)rgb + 0x30);
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, cull, and submit counted unlit Gouraud triangles (POLY_G3) to the ordering table. */
void *Gte_SubmitUnlitPolyG3Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x06000000;
        JpMdlG3 *m = (JpMdlG3 *)src;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(src + 0xC);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241) {
                        if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321) {
                            *(u32 *)(p + 4) = m->rgb0;
                            *(u32 *)(p + 0xC) = m->rgb1;
                            *(u32 *)(p + 0x14) = m->rgb2;
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x1C;
                            }
                        }
                    }
                }
            }
            src += 0x40;
            m++;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, cull, and submit counted unlit Gouraud quads (POLY_G4) to the ordering table. */
void *Gte_SubmitUnlitPolyG4Jp(u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x08000000;
        JpMdlG4 *m = (JpMdlG4 *)src;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(src + 0x10);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(src + 0x28);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x20);
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241 || *(u16 *)(p + 0x22) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321 || *(u16 *)(p + 0x20) < 321) {
                                *(u32 *)(p + 4) = m->rgb0;
                                *(u32 *)(p + 0xC) = m->rgb1;
                                *(u32 *)(p + 0x14) = m->rgb2;
                                *(u32 *)(p + 0x1C) = m->rgb3;
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    sp_NextPrim += 0x24;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x54;
            m++;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, light with optional fade, cull, and submit counted flat triangles (POLY_F3). */
void *Gte_SubmitFadePolyF3Jp(u8 *obj, u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;
    u32 col;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x04000000;
        u8 *dst = src;
        do {
            gte_ldv3c(src + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p;
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241) {
                        if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321) {
                            col = *(u32 *)(src + 0x24);
                            if (obj[0xE] != 0) {
                                col = 0x20000000;
                                col |= (u32)JP_CLAMP_SUB(src[0x26], obj[0xD]) << 16;
                                col |= (u32)JP_CLAMP_SUB(src[0x25], obj[0xD]) << 8;
                                col |= (u32)JP_CLAMP_SUB(src[0x24], obj[0xD]);
                            }
                            gte_ldrgb(&col);
                            gte_ldv0(src + 0x1C);
                            gte_nccs();
                            gte_strgb(p + 4);
                            *(u32 *)dst = *(u32 *)(p + 4);
                            dst[3] = 0x21;
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x14;
                            }
                        }
                    }
                }
            }
            src += 0x28;
            dst += 0x28;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Project, light with optional fade, cull, and submit counted flat quads (POLY_F4). */
void *Gte_SubmitFadePolyF4Jp(u8 *obj, u8 *src, u32 *ot) {
    s32 count;
    u32 *ot_slot;
    u32 col;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x05000000;
        u8 *dst = src;
        do {
            gte_ldv3c(src + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    gte_ldv0(src + 0x1C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x14);
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x16) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x14) < 321) {
                                col = *(u32 *)(src + 0x2C);
                                if (obj[0xE] != 0) {
                                    col = 0x28000000;
                                    col |= (u32)JP_CLAMP_SUB(src[0x2E], obj[0xD]) << 16;
                                    col |= (u32)JP_CLAMP_SUB(src[0x2D], obj[0xD]) << 8;
                                    col |= (u32)JP_CLAMP_SUB(src[0x2C], obj[0xD]);
                                }
                                gte_ldrgb(&col);
                                gte_ldv0(src + 0x24);
                                gte_nccs();
                                gte_strgb(p + 4);
                                *(u32 *)dst = *(u32 *)(p + 4);
                                dst[3] = 0x29;
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    sp_NextPrim += 0x18;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x30;
            dst += 0x30;
            count--;
        } while (count != 0);
    }
    return src;
}

/* Render all eight polygon groups of a static model (lit when lit is nonzero, else unlit). */
void Model_RenderStatic(u8 *model, u32 *ot, u8 *obj, u8 lit) {
    model = Gte_SubmitPolyFT3Jp(model, ot);
    model = Gte_SubmitPolyFT4Jp(model, ot);
    model = Gte_SubmitPolyGT3Jp(model, ot);
    model = Gte_SubmitPolyGT4Jp(model, ot);
    if (lit != 0) {
        model = Gte_SubmitFadePolyF3Jp(obj, model, ot);
        model = Gte_SubmitFadePolyF4Jp(obj, model, ot);
        model = Gte_SubmitLitPolyG3Jp(model, ot);
        Gte_SubmitLitPolyG4Jp(model, ot);
    } else {
        model = Gte_SubmitUnlitPolyF3Jp(model, ot);
        model = Gte_SubmitUnlitPolyF4Jp(model, ot);
        model = Gte_SubmitUnlitPolyG3Jp(model, ot);
        Gte_SubmitUnlitPolyG4Jp(model, ot);
    }
}

/* Render all eight polygon groups of a lit static model with no object overrides. */
void Model_RenderStaticLit(u8 *model, u32 *ot) {
    model = Gte_SubmitPolyFT3Jp(model, ot);
    model = Gte_SubmitPolyFT4Jp(model, ot);
    model = Gte_SubmitPolyGT3Jp(model, ot);
    model = Gte_SubmitPolyGT4Jp(model, ot);
    model = Gte_SubmitLitPolyF3Jp(model, ot);
    model = Gte_SubmitLitPolyF4Jp(model, ot);
    model = Gte_SubmitLitPolyG3Jp(model, ot);
    Gte_SubmitLitPolyG4Jp(model, ot);
}

/* Project and submit counted FT4 quads with object UVs, then submit trailing G4 quads. */
void Model_RenderObjFT4G4(u8 *src, s32 b, s32 c) {
    u32 *ot = (u32 *)b;
    u8 *obj = (u8 *)c;
    s32 count;
    u32 *ot_slot;

    src += 4;
    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x09000000;
        JpMdlFT4 *m = (JpMdlFT4 *)src;
        do {
            gte_ldv3c(src + 0x14);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(src + 0x2C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        u32 tag;
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x20);
                        *(u32 *)(p + 4) = m->rgb0;
                        *(u16 *)(p + 0xE) = m->clut;
                        *(u16 *)(p + 0x16) = m->tpage;
                        *(u16 *)(p + 0xC) = *(u16 *)(obj + 0x6C);
                        *(u16 *)(p + 0x14) = *(u16 *)(obj + 0x6E);
                        *(u16 *)(p + 0x1C) = *(u16 *)(obj + 0x70);
                        *(u16 *)(p + 0x24) = *(u16 *)(obj + 0x72);
                        ot_slot = (u32 *)(sp_CurFrameBuffer + 0xC);
                        tag = *ot_slot;
                        *ot_slot = (u32)p;
                        ((PrimTag *)p)->tag = tag | prim_len;
                        sp_NextPrim += 0x28;
                    }
                }
            }
            src += 0x34;
            m++;
            count--;
        } while (count != 0);
    }
    Gte_SubmitLitPolyG4Jp(src + 0x14, ot);
}

/* Render all eight polygon groups of an animated model using a separate vertex buffer. */
void Model_RenderAnimated(u8 *model, u32 *ot, u8 *obj, u8 *verts, u8 lit) {
    s32 count;
    u32 *ot_slot;
    u32 col;
    /* Keep primitive length tag in t6 so loop color/fade temporaries take t5. */
    register u32 prim_len asm("t6");

/* Match retail v0/v1 register assignment for the OT range check and chain link. */
#define JP_ANIM_LINK(p, step) \
    do { \
        register u8 *_ot_base asm("v1"); \
        register u32 _ot_off asm("v0"); \
        ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot); \
        _ot_base = sp_CurFrameBuffer; \
        _ot_off = (u32)((u8 *)ot_slot - _ot_base); \
        if (_ot_off < 0xCA0) { \
            register u32 _ot_tag asm("v1") = *ot_slot; \
            *ot_slot = (u32)(p); \
            ((PrimTag *)(p))->tag = _ot_tag | prim_len; \
            sp_NextPrim += (step); \
        } \
    } while (0)

    count = *(s32 *)model;
    model += 4;
    if (count != 0) {
        JpMdlFT3 *m;
        prim_len = 0x07000000;
        m = (JpMdlFT3 *)model;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    *(u32 *)(p + 4) = m->rgb0;
                    *(u32 *)(p + 0xC) = m->uv0_clut;
                    *(u32 *)(p + 0x14) = m->uv1_tpage;
                    *(u16 *)(p + 0x1C) = m->uv2;
                    JP_ANIM_LINK(p, 0x20);
                }
            }
            model += 0x28;
            m++;
            verts += 0x20;
            count--;
        } while (count != 0);
    }

    count = *(s32 *)model;
    model += 4;
    if (count != 0) {
        u8 *m;
        prim_len = 0x09000000;
        m = model;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(verts + 0x18);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x20);
                        *(u32 *)(p + 4) = *(u32 *)m;
                        *(u32 *)(p + 0xC) = *(u32 *)(m + 4);
                        *(u32 *)(p + 0x14) = *(u32 *)(m + 8);
                        *(u16 *)(p + 0x1C) = *(u16 *)(m + 0xC);
                        *(u16 *)(p + 0x24) = *(u16 *)(m + 0x10);
                        JP_ANIM_LINK(p, 0x28);
                    }
                }
            }
            model += 0x34;
            m += 0x34;
            verts += 0x28;
            count--;
        } while (count != 0);
    }

    count = *(s32 *)model;
    model += 4;
    if (count != 0) {
        JpMdlGT3 *m;
        prim_len = 0x09000000;
        m = (JpMdlGT3 *)model;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_avsz3();
                    gte_stotz(&ot_slot);
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x14), *(u32 *)(p + 0x20));
                    *(u32 *)(p + 4) = m->rgb0;
                    *(u32 *)(p + 0x10) = m->rgb1;
                    *(u32 *)(p + 0x1C) = m->rgb2;
                    *(u32 *)(p + 0xC) = m->uv0_clut;
                    *(u32 *)(p + 0x18) = m->uv1_tpage;
                    *(u16 *)(p + 0x24) = m->uv2;
                    JP_ANIM_LINK(p, 0x28);
                }
            }
            model += 0x30;
            m++;
            verts += 0x30;
            count--;
        } while (count != 0);
    }

    count = *(s32 *)model;
    model += 4;
    if (count != 0) {
        JpMdlGT4 *m;
        prim_len = 0x0C000000;
        m = (JpMdlGT4 *)model;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x14), *(u32 *)(p + 0x20));
                    gte_ldv0(verts + 0x18);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_avsz4();
                        gte_stotz(&ot_slot);
                        gte_stsxy(p + 0x2C);
                        *(u32 *)(p + 4) = m->rgb0;
                        *(u32 *)(p + 0x10) = m->rgb1;
                        *(u32 *)(p + 0x1C) = m->rgb2;
                        *(u32 *)(p + 0x28) = m->rgb3;
                        *(u32 *)(p + 0xC) = m->uv0_clut;
                        *(u32 *)(p + 0x18) = m->uv1_tpage;
                        *(u16 *)(p + 0x24) = m->uv2;
                        *(u16 *)(p + 0x30) = m->uv3;
                        JP_ANIM_LINK(p, 0x34);
                    }
                }
            }
            model += 0x40;
            m++;
            verts += 0x40;
            count--;
        } while (count != 0);
    }

    if (lit != 0) {
        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            prim_len = 0x04000000;
            do {
                /* Keep packet pointer in t2 so the model color pointer stays in t1. */
                register u8 *p asm("t2") = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_avsz3();
                        gte_stotz(&ot_slot);
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                        if (obj[0xE] == 1) {
                            col = 0x20000000;
                            col |= (u32)JP_CLAMP_SUB(model[0x26], 0x20) << 16;
                            col |= (u32)JP_CLAMP_SUB(model[0x25], 0x20) << 8;
                            col |= (u32)JP_CLAMP_SUB(model[0x24], 0x20);
                        } else {
                            col = *(u32 *)(model + 0x24);
                        }
                        gte_ldrgb(&col);
                        gte_ldv0(verts + 0x18);
                        gte_nccs();
                        gte_strgb(p + 4);
                        JP_ANIM_LINK(p, 0x14);
                    }
                }
                model += 0x28;
                verts += 0x20;
                count--;
            } while (count != 0);
        }

        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            prim_len = 0x05000000;
            do {
                u8 *p = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                        gte_ldv0(verts + 0x18);
                        gte_rtps();
                        gte_stflg(&sp_ProjXY);
                        if (sp_ProjXY >= 0) {
                            gte_avsz4();
                            gte_stotz(&ot_slot);
                            gte_stsxy(p + 0x14);
                            if (obj[0xE] == 1) {
                                col = 0x28000000;
                                col |= (u32)JP_CLAMP_SUB(model[0x2E], 0x20) << 16;
                                col |= (u32)JP_CLAMP_SUB(model[0x2D], 0x20) << 8;
                                col |= (u32)JP_CLAMP_SUB(model[0x2C], 0x20);
                            } else {
                                col = *(u32 *)(model + 0x2C);
                            }
                            gte_ldrgb(&col);
                            gte_ldv0(verts + 0x20);
                            gte_nccs();
                            gte_strgb(p + 4);
                            JP_ANIM_LINK(p, 0x18);
                        }
                    }
                }
                model += 0x30;
                verts += 0x28;
                count--;
            } while (count != 0);
        }

        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            prim_len = 0x06000000;
            do {
                u8 *p = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_avsz3();
                        gte_stotz(&ot_slot);
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                        col = *(u32 *)(model + 0x3C);
                        gte_ldrgb(&col);
                        gte_ldv3c(verts + 0x18);
                        gte_ncct();
                        gte_strgb3_m(*(u32 *)(p + 4), *(u32 *)(p + 0xC), *(u32 *)(p + 0x14));
                        JP_ANIM_LINK(p, 0x1C);
                    }
                }
                model += 0x40;
                verts += 0x30;
                count--;
            } while (count != 0);
        }

        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            prim_len = 0x08000000;
            do {
                u8 *p = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                        gte_ldv0(verts + 0x18);
                        gte_rtps();
                        gte_stflg(&sp_ProjXY);
                        if (sp_ProjXY >= 0) {
                            gte_avsz4();
                            gte_stotz(&ot_slot);
                            gte_stsxy(p + 0x20);
                            col = *(u32 *)(model + 0x50);
                            gte_ldrgb(&col);
                            gte_ldv0(verts + 0x38);
                            gte_nccs();
                            gte_strgb(p + 0x1C);
                            gte_ldv3c(verts + 0x20);
                            gte_ncct();
                            gte_strgb3_m(*(u32 *)(p + 4), *(u32 *)(p + 0xC), *(u32 *)(p + 0x14));
                            JP_ANIM_LINK(p, 0x24);
                        }
                    }
                }
                model += 0x54;
                verts += 0x40;
                count--;
            } while (count != 0);
        }
    } else {
        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            u32 *rgb;
            prim_len = 0x04000000;
            rgb = (u32 *)model;
            do {
                u8 *p = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_avsz3();
                        gte_stotz(&ot_slot);
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321) {
                                *(u32 *)(p + 4) = *rgb;
                                JP_ANIM_LINK(p, 0x14);
                            }
                        }
                    }
                }
                model += 0x28;
                verts += 0x20;
                rgb = (u32 *)((u8 *)rgb + 0x28);
                count--;
            } while (count != 0);
        }

        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            u32 *rgb;
            prim_len = 0x05000000;
            rgb = (u32 *)model;
            do {
                u8 *p = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                        gte_ldv0(verts + 0x18);
                        gte_rtps();
                        gte_stflg(&sp_ProjXY);
                        if (sp_ProjXY >= 0) {
                            gte_avsz4();
                            gte_stotz(&ot_slot);
                            gte_stsxy(p + 0x14);
                            if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0xE) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x16) < 241) {
                                if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0xC) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x14) < 321) {
                                    *(u32 *)(p + 4) = *rgb;
                                    JP_ANIM_LINK(p, 0x18);
                                }
                            }
                        }
                    }
                }
                model += 0x30;
                verts += 0x28;
                rgb = (u32 *)((u8 *)rgb + 0x30);
                count--;
            } while (count != 0);
        }

        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            JpMdlG3 *m;
            prim_len = 0x06000000;
            m = (JpMdlG3 *)model;
            do {
                u8 *p = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_avsz3();
                        gte_stotz(&ot_slot);
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                        if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241) {
                            if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321) {
                                *(u32 *)(p + 4) = m->rgb0;
                                *(u32 *)(p + 0xC) = m->rgb1;
                                *(u32 *)(p + 0x14) = m->rgb2;
                                JP_ANIM_LINK(p, 0x1C);
                            }
                        }
                    }
                }
                model += 0x40;
                verts += 0x30;
                m++;
                count--;
            } while (count != 0);
        }

        count = *(s32 *)model;
        model += 4;
        if (count != 0) {
            prim_len = 0x08000000;
            do {
                u8 *p = sp_NextPrim;
                gte_ldv3c(verts);
                gte_rtpt();
                gte_stflg(&sp_ProjXY);
                if (sp_ProjXY >= 0) {
                    gte_nclip();
                    gte_stopz(&sp_ProjXY);
                    if (sp_ProjXY > 0) {
                        gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                        gte_ldv0(verts + 0x28);
                        gte_rtps();
                        gte_stflg(&sp_ProjXY);
                        if (sp_ProjXY >= 0) {
                            gte_avsz4();
                            gte_stotz(&ot_slot);
                            gte_stsxy(p + 0x20);
                            if (*(u16 *)(p + 0xA) < 241 || *(u16 *)(p + 0x12) < 241 || *(u16 *)(p + 0x1A) < 241 || *(u16 *)(p + 0x22) < 241) {
                                if (*(u16 *)(p + 8) < 321 || *(u16 *)(p + 0x10) < 321 || *(u16 *)(p + 0x18) < 321 || *(u16 *)(p + 0x20) < 321) {
                                    *(u32 *)(p + 4) = ((JpMdlG4 *)model)->rgb0;
                                    *(u32 *)(p + 0xC) = ((JpMdlG4 *)model)->rgb1;
                                    *(u32 *)(p + 0x14) = ((JpMdlG4 *)model)->rgb2;
                                    *(u32 *)(p + 0x1C) = ((JpMdlG4 *)model)->rgb3;
                                    JP_ANIM_LINK(p, 0x24);
                                }
                            }
                        }
                    }
                }
                verts += 0x40;
                model += 0x54;
                count--;
            } while (count != 0);
        }
    }
#undef JP_ANIM_LINK
}

#undef JP_CLAMP_SUB

#else
#ifdef VERSION_EU
#define MDL_CLIP_H 256
#else
#define MDL_CLIP_H 224
#endif

/* Project, cull, and submit counted flat-textured triangles (POLY_FT3) to the ordering table. */
void *Gte_SubmitPolyFT3(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x07000000;
        do {
            gte_ldv3c(verts + 8);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x1A) < MDL_CLIP_H) {
                        if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x18) < 320) {
                            gte_avsz3();
                            gte_stotz_m(ot_slot);
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                *(u32 *)(p + 4) = ((MdlFT3 *)src)->rgb0;
                                *(u16 *)(p + 0xE) = ((MdlFT3 *)src)->clut;
                                *(u16 *)(p + 0x16) = ((MdlFT3 *)src)->tpage;
                                *(u16 *)(p + 0xC) = ((MdlFT3 *)src)->uv0;
                                *(u16 *)(p + 0x14) = ((MdlFT3 *)src)->uv1;
                                *(u16 *)(p + 0x1C) = ((MdlFT3 *)src)->uv2;
                                sp_NextPrim += 0x20;
                            }
                        }
                    }
                }
            }
            src += sizeof(MdlFT3);
            verts += sizeof(MdlFT3);
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, cull, and submit counted flat-textured quads (POLY_FT4) to the ordering table. */
void *Gte_SubmitPolyFT4(u8 *obj, u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x09000000;
        do {
            gte_ldv3c(verts + 8);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(verts + 0x20);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_stsxy(p + 0x20);
                        if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x1A) < MDL_CLIP_H || *(u16 *)(p + 0x22) < MDL_CLIP_H) {
                            if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x18) < 320 || *(u16 *)(p + 0x20) < 320) {
                                u32 tag;
                                gte_avsz4();
                                gte_stotz_m(ot_slot);
                                *(u32 *)(p + 4) = ((MdlFT4 *)src)->rgb0;
                                *(u16 *)(p + 0xE) = ((MdlFT4 *)src)->clut;
                                *(u16 *)(p + 0x16) = ((MdlFT4 *)src)->tpage;
                                if (obj != NULL && (obj[0x1C] & 0xF) == 8 && obj[2] == 1) {
                                    *(u16 *)(p + 0xC) = *(u16 *)(obj + 0x6C);
                                    *(u16 *)(p + 0x14) = *(u16 *)(obj + 0x6E);
                                    *(u16 *)(p + 0x1C) = *(u16 *)(obj + 0x70);
                                    *(u16 *)(p + 0x24) = *(u16 *)(obj + 0x72);
                                    ot_slot = (u32 *)(sp_CurFrameBuffer + 0xC);
                                } else {
                                    ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                    if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) >= 0xCA0) {
                                        goto next;
                                    }
                                    *(u16 *)(p + 0xC) = ((MdlFT4 *)src)->uv0;
                                    *(u16 *)(p + 0x14) = ((MdlFT4 *)src)->uv1;
                                    *(u16 *)(p + 0x1C) = ((MdlFT4 *)src)->uv2;
                                    *(u16 *)(p + 0x24) = ((MdlFT4 *)src)->uv3;
                                }
                                tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                sp_NextPrim += 0x28;
                            }
                        }
                    }
                }
            }
        next:
            src += sizeof(MdlFT4);
            verts += sizeof(MdlFT4);
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    s16 v0[3];
    u16 uv0;
    s16 v1[3];
    u16 uv1;
    s16 v2[3];
    u16 uv2;
} MdlGT3;

typedef struct {
    u16 clut;
    u16 tpage;
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    u32 rgb3;
    s16 v0[3];
    u16 uv0;
    s16 v1[3];
    u16 uv1;
    s16 v2[3];
    u16 uv2;
    s16 v3[3];
    u16 uv3;
} MdlGT4;

/* Project, cull, and submit counted Gouraud-textured triangles (POLY_GT3) to the ordering table. */
void *Gte_SubmitPolyGT3(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x09000000;
        do {
            gte_ldv3c(verts + 0x10);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x14), *(u32 *)(p + 0x20));
                    if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x16) < MDL_CLIP_H || *(u16 *)(p + 0x22) < MDL_CLIP_H) {
                        if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x14) < 320 || *(u16 *)(p + 0x20) < 320) {
                            gte_avsz3();
                            gte_stotz_m(ot_slot);
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                *(u32 *)(p + 4) = ((MdlGT3 *)src)->rgb0;
                                *(u32 *)(p + 0x10) = ((MdlGT3 *)src)->rgb1;
                                *(u32 *)(p + 0x1C) = ((MdlGT3 *)src)->rgb2;
                                *(u16 *)(p + 0xE) = ((MdlGT3 *)src)->clut;
                                *(u16 *)(p + 0x1A) = ((MdlGT3 *)src)->tpage;
                                *(u16 *)(p + 0xC) = ((MdlGT3 *)src)->uv0;
                                *(u16 *)(p + 0x18) = ((MdlGT3 *)src)->uv1;
                                *(u16 *)(p + 0x24) = ((MdlGT3 *)src)->uv2;
                                sp_NextPrim += 0x28;
                            }
                        }
                    }
                }
            }
            src += sizeof(MdlGT3);
            verts += sizeof(MdlGT3);
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, cull, and submit counted Gouraud-textured quads (POLY_GT4) to the ordering table. */
void *Gte_SubmitPolyGT4(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x0C000000;
        do {
            gte_ldv3c(verts + 0x14);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x14), *(u32 *)(p + 0x20));
                    gte_ldv0(verts + 0x2C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_stsxy(p + 0x2C);
                        if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x16) < MDL_CLIP_H || *(u16 *)(p + 0x22) < MDL_CLIP_H || *(u16 *)(p + 0x2E) < MDL_CLIP_H) {
                            if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x14) < 320 || *(u16 *)(p + 0x20) < 320 || *(u16 *)(p + 0x2C) < 320) {
                                gte_avsz4();
                                gte_stotz_m(ot_slot);
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    *(u32 *)(p + 4) = ((MdlGT4 *)src)->rgb0;
                                    *(u32 *)(p + 0x10) = ((MdlGT4 *)src)->rgb1;
                                    *(u32 *)(p + 0x1C) = ((MdlGT4 *)src)->rgb2;
                                    *(u32 *)(p + 0x28) = ((MdlGT4 *)src)->rgb3;
                                    *(u16 *)(p + 0xE) = ((MdlGT4 *)src)->clut;
                                    *(u16 *)(p + 0x1A) = ((MdlGT4 *)src)->tpage;
                                    *(u16 *)(p + 0xC) = ((MdlGT4 *)src)->uv0;
                                    *(u16 *)(p + 0x18) = ((MdlGT4 *)src)->uv1;
                                    *(u16 *)(p + 0x24) = ((MdlGT4 *)src)->uv2;
                                    *(u16 *)(p + 0x30) = ((MdlGT4 *)src)->uv3;
                                    sp_NextPrim += 0x34;
                                }
                            }
                        }
                    }
                }
            }
            src += sizeof(MdlGT4);
            verts += sizeof(MdlGT4);
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, light, cull, and submit counted flat triangles (POLY_F3) to the ordering table. */
inline void *Gte_SubmitLitPolyF3(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x04000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0xE) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H) {
                        if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0xC) < 320 || *(u16 *)(p + 0x10) < 320) {
                            gte_avsz3();
                            gte_stotz(&ot_slot);
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                gte_ldrgb(src + 0x24);
                                gte_ldv0(src + 0x1C);
                                gte_nccs();
                                gte_strgb(p + 4);
                                sp_NextPrim += 0x14;
                            }
                        }
                    }
                }
            }
            src += 0x28;
            verts += 0x28;
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, light, cull, and submit counted flat quads (POLY_F4) to the ordering table. */
void *Gte_SubmitLitPolyF4(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x05000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    gte_ldv0(verts + 0x1C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_stsxy(p + 0x14);
                        if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0xE) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x16) < MDL_CLIP_H) {
                            if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0xC) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x14) < 320) {
                                gte_avsz4();
                                gte_stotz_m(ot_slot);
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    gte_ldrgb(src + 0x2C);
                                    gte_ldv0(src + 0x24);
                                    gte_nccs();
                                    gte_strgb(p + 4);
                                    sp_NextPrim += 0x18;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x30;
            verts += 0x30;
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, light, cull, and submit counted Gouraud triangles (POLY_G3) to the ordering table. */
inline void *Gte_SubmitLitPolyG3(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x06000000;
        do {
            gte_ldv3c(verts + 0xC);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x1A) < MDL_CLIP_H) {
                        if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x18) < 320) {
                            gte_avsz3();
                            gte_stotz(&ot_slot);
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                gte_ldrgb(src + 0x3C);
                                gte_ldv3c(src + 0x24);
                                gte_ncct();
                                gte_strgb3_m(*(u32 *)(p + 4), *(u32 *)(p + 0xC), *(u32 *)(p + 0x14));
                                sp_NextPrim += 0x1C;
                            }
                        }
                    }
                }
            }
            src += 0x40;
            verts += 0x40;
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, light, cull, and submit counted Gouraud quads (POLY_G4) to the ordering table. */
void *Gte_SubmitLitPolyG4(void *a0, void *a1, void *a2) {
    u8 *src = a0;
    u8 *verts = a1;
    u32 *ot = a2;
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x08000000;
        do {
            gte_ldv3c(verts + 0x10);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    u8 *p = sp_NextPrim;
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(verts + 0x28);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_stsxy(p + 0x20);
                        if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x1A) < MDL_CLIP_H || *(u16 *)(p + 0x22) < MDL_CLIP_H) {
                            if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x18) < 320 || *(u16 *)(p + 0x20) < 320) {
                                gte_avsz4();
                                gte_stotz_m(ot_slot);
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    gte_ldrgb(src + 0x50);
                                    gte_ldv0(src + 0x48);
                                    gte_nccs();
                                    gte_strgb(p + 0x1C);
                                    gte_ldv3c(src + 0x30);
                                    gte_ncct();
                                    gte_strgb3_m(*(u32 *)(p + 4), *(u32 *)(p + 0xC), *(u32 *)(p + 0x14));
                                    sp_NextPrim += 0x24;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x54;
            verts += 0x54;
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

typedef struct {
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    u8 padC[0x34];
} MdlG3;

typedef struct {
    u32 rgb0;
    u32 rgb1;
    u32 rgb2;
    u32 rgb3;
    u8 pad10[0x44];
} MdlG4;

typedef struct {
    u32 c0;
    u32 c1;
    u32 c2;
    u32 c3;
} ColorQuad;

extern ColorQuad g_MenuShadeColors[];

/* Project, cull, and submit counted unlit flat triangles (POLY_F3) to the ordering table. */
inline void *Gte_ProjectClipTriangles(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x04000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0xE) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H) {
                        if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0xC) < 320 || *(u16 *)(p + 0x10) < 320) {
                            gte_avsz3();
                            gte_stotz(&ot_slot);
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                *(u32 *)(p + 4) = *(u32 *)src;
                                sp_NextPrim += 0x14;
                            }
                        }
                    }
                }
            }
            src += 0x28;
            verts += 0x28;
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, cull, and submit counted unlit flat quads (POLY_F4) to the ordering table. */
void *Gte_SubmitUnlitPolyF4(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x05000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts + 4);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0xC), *(u32 *)(p + 0x10));
                    gte_ldv0(verts + 0x1C);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_stsxy(p + 0x14);
                        if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0xE) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x16) < MDL_CLIP_H) {
                            if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0xC) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x14) < 320) {
                                gte_avsz4();
                                gte_stotz_m(ot_slot);
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    *(u32 *)(p + 4) = *(u32 *)src;
                                    sp_NextPrim += 0x18;
                                }
                            }
                        }
                    }
                }
            }
            src += 0x30;
            verts += 0x30;
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, cull, and submit counted unlit Gouraud triangles (POLY_G3) to the ordering table. */
inline void *Gte_SubmitUnlitPolyG3(u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x06000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts + 0xC);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x1A) < MDL_CLIP_H) {
                        if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x18) < 320) {
                            gte_avsz3();
                            gte_stotz(&ot_slot);
                            ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                            if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                u32 tag = *ot_slot;
                                *ot_slot = (u32)p;
                                ((PrimTag *)p)->tag = tag | prim_len;
                                *(u32 *)(p + 4) = ((MdlG3 *)src)->rgb0;
                                *(u32 *)(p + 0xC) = ((MdlG3 *)src)->rgb1;
                                *(u32 *)(p + 0x14) = ((MdlG3 *)src)->rgb2;
                                sp_NextPrim += 0x1C;
                            }
                        }
                    }
                }
            }
            src += sizeof(MdlG3);
            verts += sizeof(MdlG3);
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

/* Project, cull, and submit counted unlit Gouraud quads (POLY_G4) to the ordering table. */
void *Gte_SubmitUnlitPolyG4(u8 *obj, u8 *src, u8 *verts, u32 *ot) {
    s32 count;
    u32 *ot_slot;

    count = *(s32 *)src;
    src += 4;
    if (count != 0) {
        u32 prim_len = 0x08000000;
        do {
            u8 *p = sp_NextPrim;
            gte_ldv3c(verts + 0x10);
            gte_rtpt();
            gte_stflg(&sp_ProjXY);
            if (sp_ProjXY >= 0) {
                gte_nclip();
                gte_stopz(&sp_ProjXY);
                if (sp_ProjXY > 0) {
                    gte_stsxy3_m(*(u32 *)(p + 8), *(u32 *)(p + 0x10), *(u32 *)(p + 0x18));
                    gte_ldv0(verts + 0x28);
                    gte_rtps();
                    gte_stflg(&sp_ProjXY);
                    if (sp_ProjXY >= 0) {
                        gte_stsxy(p + 0x20);
                        if (*(u16 *)(p + 0xA) < MDL_CLIP_H || *(u16 *)(p + 0x12) < MDL_CLIP_H || *(u16 *)(p + 0x1A) < MDL_CLIP_H || *(u16 *)(p + 0x22) < MDL_CLIP_H) {
                            if (*(u16 *)(p + 8) < 320 || *(u16 *)(p + 0x10) < 320 || *(u16 *)(p + 0x18) < 320 || *(u16 *)(p + 0x20) < 320) {
                                gte_avsz4();
                                gte_stotz_m(ot_slot);
                                ot_slot = (u32 *)(((s32)ot_slot << 2) + (u32)ot);
                                if ((u32)((u8 *)ot_slot - sp_CurFrameBuffer) < 0xCA0) {
                                    u32 tag = *ot_slot;
                                    *ot_slot = (u32)p;
                                    ((PrimTag *)p)->tag = tag | prim_len;
                                    if (obj == NULL || obj[0xE] == 0) {
                                        *(u32 *)(p + 4) = ((MdlG4 *)src)->rgb0;
                                        *(u32 *)(p + 0xC) = ((MdlG4 *)src)->rgb1;
                                        *(u32 *)(p + 0x14) = ((MdlG4 *)src)->rgb2;
                                        *(u32 *)(p + 0x1C) = ((MdlG4 *)src)->rgb3;
                                    } else {
                                        s32 idx = 0x12 - count;
                                        *(u32 *)(p + 4) = g_MenuShadeColors[idx].c0;
                                        *(u32 *)(p + 0xC) = g_MenuShadeColors[idx].c1;
                                        *(u32 *)(p + 0x14) = g_MenuShadeColors[idx].c2;
                                        *(u32 *)(p + 0x1C) = g_MenuShadeColors[idx].c3;
                                    }
                                    sp_NextPrim += 0x24;
                                }
                            }
                        }
                    }
                }
            }
            src += sizeof(MdlG4);
            verts += sizeof(MdlG4);
            count--;
        } while (count != 0);
    }
    sp_RenderVerts = verts;
    return src;
}

#undef MDL_CLIP_H

/* Render all eight polygon groups of a static model (lit when lit is nonzero, else unlit). */
void Model_RenderStatic(u8 *model, u32 *ot, u8 *obj, u8 lit) {
    model = Gte_SubmitPolyFT3(model, model + 4, ot);
    model = Gte_SubmitPolyFT4(obj, model, model + 4, ot);
    model = Gte_SubmitPolyGT3(model, model + 4, ot);
    model = Gte_SubmitPolyGT4(model, model + 4, ot);
    if (lit != 0) {
        model = Gte_SubmitLitPolyF3(model, model + 4, ot);
        model = Gte_SubmitLitPolyF4(model, model + 4, ot);
        model = Gte_SubmitLitPolyG3(model, model + 4, ot);
        Gte_SubmitLitPolyG4(model, model + 4, ot);
    } else {
        model = Gte_ProjectClipTriangles(model, model + 4, ot);
        model = Gte_SubmitUnlitPolyF4(model, model + 4, ot);
        model = Gte_SubmitUnlitPolyG3(model, model + 4, ot);
        Gte_SubmitUnlitPolyG4(obj, model, model + 4, ot);
    }
}

/* Render all eight polygon groups of an animated model using a separate vertex buffer. */
void Model_RenderAnimated(u8 *model, u32 *ot, u8 *obj, u8 *verts, u8 lit) {
    /* Cast via u32 to keep &sp_RenderVerts CSE'd in a base register while preserving alias ordering. */
    model = Gte_SubmitPolyFT3(model, verts, ot);
    model = Gte_SubmitPolyFT4(obj, model, *(u8 **)((u32)&sp_RenderVerts), ot);
    model = Gte_SubmitPolyGT3(model, *(u8 **)((u32)&sp_RenderVerts), ot);
    model = Gte_SubmitPolyGT4(model, *(u8 **)((u32)&sp_RenderVerts), ot);
    if (lit != 0) {
        model = Gte_SubmitLitPolyF3(model, *(u8 **)((u32)&sp_RenderVerts), ot);
        model = Gte_SubmitLitPolyF4(model, *(u8 **)((u32)&sp_RenderVerts), ot);
        model = Gte_SubmitLitPolyG3(model, *(u8 **)((u32)&sp_RenderVerts), ot);
        Gte_SubmitLitPolyG4(model, *(u8 **)((u32)&sp_RenderVerts), ot);
    } else {
        model = Gte_ProjectClipTriangles(model, *(u8 **)((u32)&sp_RenderVerts), ot);
        model = Gte_SubmitUnlitPolyF4(model, *(u8 **)((u32)&sp_RenderVerts), ot);
        model = Gte_SubmitUnlitPolyG3(model, *(u8 **)((u32)&sp_RenderVerts), ot);
        Gte_SubmitUnlitPolyG4(obj, model, *(u8 **)((u32)&sp_RenderVerts), ot);
    }
}

/* Render all eight polygon groups of an unlit static model with no object overrides. */
void Model_RenderStaticLit(u8 *model, u32 *ot) {
    model = Gte_SubmitPolyFT3(model, model + 4, ot);
    model = Gte_SubmitPolyFT4(NULL, model, model + 4, ot);
    model = Gte_SubmitPolyGT3(model, model + 4, ot);
    model = Gte_SubmitPolyGT4(model, model + 4, ot);
    model = Gte_ProjectClipTriangles(model, model + 4, ot);
    model = Gte_SubmitUnlitPolyF4(model, model + 4, ot);
    model = Gte_SubmitUnlitPolyG3(model, model + 4, ot);
    Gte_SubmitUnlitPolyG4(NULL, model, model + 4, ot);
}

/* Helper: call Gte_SubmitPolyFT4 on the object fields then Gte_SubmitLitPolyG4 on the result. */
void Model_RenderObjFT4G4(u8 *a, s32 b, s32 c)
{
    u8 *r;
    a += 4;
    r = (u8 *)Gte_SubmitPolyFT4(c, a, a + 4, b);
    Gte_SubmitLitPolyG4(r + 0x14, r + 0x18, (void *)b);
}
#endif /* VERSION_JP */

/* Subtract a scaled delta from each vertex in eight counted polygon groups. */
void Model_ApplyVertexDeltas(u8 *dest, u8 *target, s32 amount)
{
    s32 count;
    s16 *d;
    s16 *s;

#define APPLY_VERTEX(i) \
    d[(i) * 4] -= s[(i) * 4] * amount >> 12; \
    d[(i) * 4 + 1] -= s[(i) * 4 + 1] * amount >> 12; \
    d[(i) * 4 + 2] -= s[(i) * 4 + 2] * amount >> 12

#define APPLY_GROUP(offset, stride, deltaStride, vertices) \
    count = *(s32 *)target; \
    target += 4; \
    while (count) { \
        d = (s16 *)(dest + (offset)); \
        s = (s16 *)target; \
        APPLY_VERTEX(0); \
        APPLY_VERTEX(1); \
        APPLY_VERTEX(2); \
        if ((vertices) == 4) { \
            APPLY_VERTEX(3); \
        } \
        dest += (stride); \
        target += (deltaStride); \
        count--; \
    }

#ifdef VERSION_JP
    APPLY_GROUP(0, 0x20, 0x20, 3);
    APPLY_GROUP(0, 0x28, 0x28, 4);
    APPLY_GROUP(0, 0x30, 0x30, 3);
    APPLY_GROUP(0, 0x40, 0x40, 4);
    APPLY_GROUP(0, 0x20, 0x20, 3);
    APPLY_GROUP(0, 0x28, 0x28, 4);
    APPLY_GROUP(0, 0x30, 0x30, 3);
    APPLY_GROUP(0, 0x40, 0x40, 4);
#else
    APPLY_GROUP(8, 0x20, 0x20, 3);
    APPLY_GROUP(8, 0x28, 0x28, 4);
    APPLY_GROUP(0x10, 0x28, 0x30, 3);
    APPLY_GROUP(0x14, 0x34, 0x40, 4);
    APPLY_GROUP(4, 0x28, 0x20, 3);
    APPLY_GROUP(4, 0x30, 0x28, 4);
    APPLY_GROUP(0xC, 0x40, 0x30, 3);
    APPLY_GROUP(0x10, 0x54, 0x40, 4);
#endif

#undef APPLY_GROUP
#undef APPLY_VERTEX
}


/* Copy eight counted blocks using their respective record sizes. */
void Model_CopyVertexBlocks(u8 *source, u8 *dest) {
#ifdef VERSION_JP
    s32 count;

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x10, 8);
        memcpy(dest + 0x08, source + 0x18, 8);
        memcpy(dest + 0x10, source + 0x20, 8);
        source += 0x28;
        dest += 0x20;
        count--;
    }

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x14, 8);
        memcpy(dest + 0x08, source + 0x1C, 8);
        memcpy(dest + 0x10, source + 0x24, 8);
        memcpy(dest + 0x18, source + 0x2C, 8);
        source += 0x34;
        dest += 0x28;
        count--;
    }

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x18, 8);
        memcpy(dest + 0x08, source + 0x20, 8);
        memcpy(dest + 0x10, source + 0x28, 8);
        source += 0x30;
        dest += 0x30;
        count--;
    }

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x20, 8);
        memcpy(dest + 0x08, source + 0x28, 8);
        memcpy(dest + 0x10, source + 0x30, 8);
        memcpy(dest + 0x18, source + 0x38, 8);
        source += 0x40;
        dest += 0x40;
        count--;
    }

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x04, 8);
        memcpy(dest + 0x08, source + 0x0C, 8);
        memcpy(dest + 0x10, source + 0x14, 8);
        memcpy(dest + 0x18, source + 0x1C, 8);
        source += 0x28;
        dest += 0x20;
        count--;
    }

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x04, 8);
        memcpy(dest + 0x08, source + 0x0C, 8);
        memcpy(dest + 0x10, source + 0x14, 8);
        memcpy(dest + 0x18, source + 0x1C, 8);
        memcpy(dest + 0x20, source + 0x24, 8);
        source += 0x30;
        dest += 0x28;
        count--;
    }

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x0C, 8);
        memcpy(dest + 0x08, source + 0x14, 8);
        memcpy(dest + 0x10, source + 0x1C, 8);
        memcpy(dest + 0x18, source + 0x24, 8);
        memcpy(dest + 0x20, source + 0x2C, 8);
        memcpy(dest + 0x28, source + 0x34, 8);
        source += 0x40;
        dest += 0x30;
        count--;
    }

    count = *(s32 *)source;
    source += 4;
    while (count != 0) {
        memcpy(dest + 0x00, source + 0x10, 8);
        memcpy(dest + 0x08, source + 0x18, 8);
        memcpy(dest + 0x10, source + 0x20, 8);
        memcpy(dest + 0x18, source + 0x28, 8);
        memcpy(dest + 0x20, source + 0x30, 8);
        memcpy(dest + 0x28, source + 0x38, 8);
        memcpy(dest + 0x30, source + 0x40, 8);
        memcpy(dest + 0x38, source + 0x48, 8);
        source += 0x54;
        dest += 0x40;
        count--;
    }
#else
    u16 lengths[8];
    s16 i = 0;

    lengths[0] = 0x20;
    lengths[1] = 0x28;
    lengths[2] = 0x28;
    lengths[3] = 0x34;
    lengths[4] = 0x28;
    lengths[5] = 0x30;
    lengths[6] = 0x40;
    lengths[7] = 0x54;
    do {
        u32 count = *(u32 *)source;

        source += 4;
        if (count != 0) {
            u16 *length = (u16 *)((s16)i * 2 + (u32)lengths);
            u16 size = *length * count;

            *length = size;
            memcpy(dest, source, size);
            size = *length & 0xFFFC;
            dest += size;
            source += size;
        }
        i++;
    } while (i < 8);
#endif
}

#ifdef VERSION_EU
extern u16 sp_EuAnalogPadState;
s32 func_80068B68(s32, s32, s32);
void func_800693B8(s32, s32, s32);

/* Switch port 0 controller to analog mode when the EU analog pad is ready. */
void Pad_EnableAnalogModeEu(void)
{
    if (!g_RawPadBuf[0] && func_80068B68(0, 2, 0) && sp_EuAnalogPadState == 7) {
        func_800693B8(0, 1, 0);
    }
}
#endif

#ifndef VERSION_JP
/* Reset some event flags and re-init. */
void Game_ResetFlagsAndReinit(void)
{
    g_RumbleEnabled = 1;
    g_RumbleMotor0 = 0;
    g_RumbleMotor1 = 0;
    g_RumbleActive = 0;
    g_RumbleDuration = 0;
    g_RumbleTimer0 = 0;
    g_RumbleTimer1 = 0;
    func_8006A9EC(g_RawPadBuf, g_RawPadBuf + 0x22);
    func_80068A1C();
}

/* Return a threshold for byte *p depending on mode (0: 0x80/0x20, 1: 0x10/0x40). */
s16 Pad_GetAxisThreshold(u8 *p, s16 mode)
{
    s16 v = 0;
    s16 lo, hi;
    u8 c = *p;
    switch (mode) {
    case 0: lo = 0x80; hi = 0x20; break;
    case 1: lo = 0x10; hi = 0x40; break;
    }
    if (c == 0) v = lo;
    if (c == 0xFF) v = hi;
    return v;
}

/* Convert a controller axis to a magnitude and return its direction mask.
   The caller supplies axis 0 or 1. The signed casts share the widened sample. */
s16 Pad_AxisToDirection(u8 *axis, s16 vertical) {
    u8 raw = *axis;
    s16 low, high, result;

    switch (vertical) {
    case 0:
        low = 0x80;
        high = 0x20;
        break;
    case 1:
        low = 0x10;
        high = 0x40;
        break;
    }
    *axis = 0;
    if ((u32)((s16)raw - 80) < 96) {
        return 0;
    }
    if ((u16)((s16)raw - 48) < 160) {
        *axis = 1;
        result = (u16)((s16)raw - 48) < 80 ? low : high;
    } else if ((u16)((s16)raw - 16) < 224) {
        *axis = 2;
        result = (u16)((s16)raw - 16) < 112 ? low : high;
    } else {
        *axis = 3;
        result = raw < 128 ? low : high;
    }
    return result;
}

extern u16 g_PadHeldLast;

/* Convert both analog samples to magnitudes and update button transitions. */
void Pad_AnalogToButtons(void) {
    u8 *pad = (u8 *)&g_DualShockPads;
    u16 buttons;
    u8 x, y;
    s32 direction, negative;
    s16 mask;
    /* Keep the signed subtraction separate from the dead-zone test
       and both unsigned range offsets to preserve the byte masks. */
    register s16 delta __asm__("v1");
    register u32 center __asm__("v0");
    register u32 middle __asm__("a1");
    register u32 outer __asm__("a0");

    g_PadHeldPrev = g_PadHeldLast;
    buttons = g_PadHeld[0] & 0xFF0F;
    x = g_PadAnalogFlag;
    g_PadAnalogFlag = 0;
    delta = (s16)x - 80;
    center = (u32)delta < 96;
    if (center) {
        mask = 0;
    } else {
        delta = (s16)x - 48;
        middle = (u16)delta;
        if (middle < 160) {
            g_PadAnalogFlag = 1;
            direction = 0x20;
            negative = middle < 80;
        } else if ((outer = (u16)(delta = (s16)x - 16)) < 224) {
            g_PadAnalogFlag = 2;
            direction = 0x20;
            negative = outer < 112;
        } else {
            g_PadAnalogFlag = 3;
            direction = 0x20;
            negative = x < 128;
        }
        if (negative) {
            direction = 0x80;
        }
        mask = direction;
    }
    buttons |= mask;

    y = pad[9];
    pad[9] = 0;
    if ((u32)((s16)y - 80) < 96) {
        mask = 0;
    } else {
        if ((u16)((s16)y - 48) < 160) {
            pad[9] = 1;
            direction = 0x40;
            negative = (u16)((s16)y - 48) < 80;
        } else if ((u16)((s16)y - 16) < 224) {
            pad[9] = 2;
            direction = 0x40;
            negative = (u16)((s16)y - 16) < 112;
        } else {
            pad[9] = 3;
            direction = 0x40;
            negative = y < 128;
        }
        if (negative) {
            direction = 0x10;
        }
        mask = direction;
    }
    buttons |= mask;

    g_PadHeld[0] = buttons;
    sp_PadPressed = ~g_PadHeldPrev & g_PadHeld[0];
    sp_PadPrev = ~g_PadHeld[0] & g_PadHeldPrev;
    g_PadHeldLast = g_PadHeld[0];
}

typedef struct {
    s8 bytes[6];
} PadSetup;
extern PadSetup g_DefaultPadSetup;


/* Start a timed controller output when enabled and idle. */
void Pad_StartVibration(u8 port, u8 first, u8 second, u8 duration) {
    PadSetup setup = g_DefaultPadSetup; /* Preserve the unused setup copy. */
    u32 buffer = (u32)&g_DualShockPads;

    if (*(u16 *)&g_RumbleEnabled && !g_RumbleActive && !*(u16 *)&g_RumbleMotor0) {
        g_RumbleMotor1 = second;
        g_RumbleMotor0 = first;
        func_80068E5C(port, (u8 *)(buffer + 4), 2);
        g_RumbleDuration = duration;
        g_RumbleActive = 1;
    }
}

/* Advance the controller output handshake and count down its duration. */
void Pad_UpdateVibration(void) {
    PadSetup setup = g_DefaultPadSetup;
    u32 buffer = (u32)&g_DualShockPads;

    if (*(u16 *)&g_RumbleEnabled == 0) {
        return;
    }
    switch (g_RumbleActive) {
    case 0:
        if (*(u16 *)&g_RumbleMotor0 != 0) {
            g_RumbleMotor0 = 0;
            g_RumbleMotor1 = 0;
            func_80068E5C(0, (u8 *)(buffer + 4), 2);
        }
        if (func_80068AA8(0) == 6) {
            func_80068DDC(0, &setup);
        }
        break;
    case 1:
        if (func_80068AA8(0) == 6) {
            func_80068DDC(0, &setup);
            g_RumbleActive = 2;
        }
        break;
    case 2:
        if (g_RumbleDuration != 0) {
            g_RumbleDuration--;
        } else {
            g_RumbleMotor0 = 0;
            g_RumbleMotor1 = 0;
            func_80068E5C(0, (u8 *)(buffer + 4), 2);
            g_RumbleDuration = 0;
            g_RumbleActive = 3;
        }
        break;
    case 3:
        if (func_80068AA8(0) == 6) {
            func_80068DDC(0, &setup);
            g_RumbleActive = 0;
        }
        break;
    }
}

/* Probably: register the controller port buffer and configure port 0 in state 6. */
void Pad_ConfigPort0(void) {
    PadSetup setup = g_DefaultPadSetup;

    g_RumbleMotor0 = 0;
    g_RumbleMotor1 = 0;
    func_80068E5C(0, &g_RumbleMotor0, 2);
    if (func_80068AA8(0) == 6) {
        func_80068DDC(0, &setup);
    }
}

extern u8 g_Pad1RawType, g_Pad1StickX, g_Pad1StickY;
extern u8 g_Pad2RawStatus, g_Pad2RawType;

/* Read the controller buttons and use extreme analog positions as directions. */
s16 Pad_ReadButtons(s16 port) {
    typedef struct {
        u16 type;
        u8 pad[6];
        u8 x, y;
        u8 unkA[2];
    } Controller;
    Controller *pad = &((Controller *)&g_DualShockPads)[port];
    u16 type, buttons; /* Only ports 0 and 1 initialize these values. */

    switch (port) {
    case 0:
        if (g_RawPadBuf[0]) {
            return 0;
        }
        func_80068B68(0, 2, 0);
        buttons = ~g_RawPad1Buttons;
        type = pad->type = (g_Pad1RawType >> 4) & 7;
        break;
    case 1:
        if (g_Pad2RawStatus) {
            return 0;
        }
        func_80068B68(1, 2, 0);
        buttons = ~g_Pad1PrevRaw;
        type = pad->type = (g_Pad2RawType >> 4) & 7;
        break;
#ifdef VERSION_EU
    default:
        return 0;
#endif
    }
    switch (type) {
    case 4:
        pad->x = 128;
        pad->y = 128;
        break;
    case 7:
        if (!port) {
            pad->x = g_Pad1StickX;
            pad->y = g_Pad1StickY;
            if (!(buttons & 0xF0)) {
                buttons &= 0xFF0F;
                {
                    u8 value = pad->x;
                    s16 mask = 0;

                    if (value == 0) {
                        mask = 0x80;
                    }
                    if (value == 255) {
                        mask = 0x20;
                    }
                    mask |= buttons;
                    buttons = mask;
                }
                {
                    u8 value = pad->y;
                    s16 mask = 0;

                    if (value == 0) {
                        mask = 0x10;
                    }
                    if (value == 255) {
                        mask = 0x40;
                    }
                    buttons |= mask;
                }
            }
        }
        break;
#ifdef VERSION_EU
    default:
        return 0;
#endif
    }
    return buttons;
}
#endif

extern u8 g_FlagHeartUpgradeAnim;
extern u8 g_HudHeartEmptyAnim[], g_HudHeartAnim[];
extern u8 g_HudIconAnim[], g_HudExtraAnim[];
extern u8 g_HudStateMode, g_HudStateSubmode;
extern s32 g_HudTimerTarget;
extern u32 g_HudEffectModel;
extern s16 g_HudBlinkTimer, g_HudCountdownTimer, g_HudDisplayHealth, g_HudTargetHealth, g_HudPrevHealth;

/* Activate the display block and initialize its health values and resource pointers. */
void Hud_Init(void) {
    u8 *p = g_HudState;
    s32 i;

    p[0] = 1;
    g_HudTimerTarget = -1;
    g_HudStateMode = 0;
    g_HudStateSubmode = 0;
    g_HudCountdownTimer = 600;
    g_HudBlinkTimer = 0;
    g_HudEffectModel = sp_CommonEffectModel;
    g_HudTargetHealth = g_HudHealth;
    g_HudDisplayHealth = g_HudHealth;
    g_HudPrevHealth = g_HudHealth;
    if (g_FlagHeartUpgradeAnim == 0) {
        g_HudHeartAnimPtr = g_HudHeartEmptyAnim;
    } else {
        g_HudHeartAnimPtr = g_HudHeartAnim;
    }
    *(u8 **)(p + 0x20) = g_HudIconAnim;
    *(u16 ***)(p + 0x24) = g_HudDigitAnims;
    *(s32 **)(p + 0x28) = g_TimedEffectAnims;
    *(u8 **)(p + 0x2C) = g_HudGaugeSprites;
    *(u16 **)(p + 0x30) = &g_HudSprtFrame;
    *(u8 **)(p + 0x34) = g_HudExtraAnim;
    for (i = 0; i < 3; i++) {
        *(p + i + 0x5C) = 0;
        *(p + i + 0x60) = 0;
        *(p + i + 0x64) = 0;
    }
}

/* Per-frame update for g_HudState (countdown in stage 6, otherwise Hud_UpdateGauges). */
void Hud_UpdatePerFrame(void)
{
    u8 *p = g_HudState;
    if (*p) {
#ifdef VERSION_JP
        if (g_Stage == 6 && g_Area < 2) {
#else
        if (*(s32 *)&g_Stage == 6) {
#endif
            if (g_HudFlashTimer) g_HudFlashTimer--;
        } else {
            Hud_UpdateGauges(p);
        }
    }
}

#ifndef VERSION_JP
INCLUDE_RODATA("asm/nonmatchings/main_80022C08", g_DefaultPadSetup);
#endif

extern s16 g_JewelItemIds[], g_JewelOutfitIds[];

/* Animate changes in health and update the three item gauges. */
void Hud_UpdateGauges(u8 *p)
{
    s32 i;

    switch (p[4]) {
    case 0:
        *(s16 *)(p + 8) = 0;
        p[4]++;
        break;
    case 1:
        if (*(s16 *)(p + 8)) {
            (*(s16 *)(p + 8))--;
        }
        if (g_AdventurePoints != *(s32 *)(p + 0x44)) {
            *(s32 *)(p + 0x44) = g_AdventurePoints;
        }
        if (g_HudHealth != *(s16 *)(p + 0x50)) {
            *(s16 *)(p + 0x50) = g_HudHealth;
            *(s16 *)(p + 0x4E) = 6;
            if (!*(s16 *)(p + 0x4A)) {
                (*(s16 *)(p + 0x4A))++;
            }
        }
        /* Alternate the previous and current values before hiding full health. */
        *(s16 *)(p + 0x48) = 1;
        switch (*(s16 *)(p + 0x4A)) {
        case 0:
            if (--*(s16 *)(p + 0x4C) <= 0) {
                *(s16 *)(p + 0x4C) = 0;
                if (g_MaxHealth - 1 < g_HudHealth) {
                    *(s16 *)(p + 0x48) = 0;
                }
            }
            break;
        case 1:
            *(s16 *)(p + 0x4C) = 6;
            *(s16 *)(p + 0x52) = *(s16 *)(p + 0x54);
            (*(s16 *)(p + 0x4A))++;
            break;
        case 2:
            if (--*(s16 *)(p + 0x4C) <= 0) {
                (*(s16 *)(p + 0x4A))++;
            }
            break;
        case 3:
            *(s16 *)(p + 0x4C) = 6;
            *(s16 *)(p + 0x52) = *(s16 *)(p + 0x50);
            (*(s16 *)(p + 0x4A))++;
            break;
        case 4:
            if (--*(s16 *)(p + 0x4C) <= 0) {
                if (--*(s16 *)(p + 0x4E) <= 0) {
                    *(s16 *)(p + 0x4C) = 180;
                    *(s16 *)(p + 0x4A) = 0;
                    *(s16 *)(p + 0x54) = *(s16 *)(p + 0x50);
                } else {
                    *(s16 *)(p + 0x4A) = 1;
                }
            }
            break;
        }
        /* Keep each gauge array separate so GCC advances its own pointer. */
#define CHARGE (g_HudGaugeTimers + 4)
#define FLASH_TIME (g_HudGaugeTimers + 8)
#define FLASH_FRAME (g_HudGaugeTimers + 12)
#ifdef VERSION_JP
#define ITEM_COUNT (g_GemExp - 4)
#define ITEM_GAUGE g_GemExp
#else
#define ITEM_COUNT (&g_PlayerOutfit + 0x408)
#define ITEM_GAUGE (&g_PlayerOutfit + 0x40C)
#endif
        for (i = 0; i < 3; i++) {
#ifndef VERSION_JP
            u8 *item = &g_PlayerOutfit;
#endif
            u8 *mode = &g_PlayerJewelAura;

#ifdef VERSION_JP
            if (g_InventoryCounts[g_JewelItemIds[i]] && g_PlayerOutfit == g_JewelOutfitIds[i]) {
#else
            if (g_InventoryCounts[g_JewelItemIds[i]] && *item == g_JewelOutfitIds[i]) {
#endif
                switch (*mode) {
                case 0:
                    if (!--CHARGE[i]) {
                        CHARGE[i] = 3;
#ifdef VERSION_JP
                        if (++ITEM_GAUGE[i] >= 60) {
                            *mode = 1;
                            ITEM_GAUGE[i] = 60;
#else
                        if (++(&g_PlayerOutfit)[0x40F] >= 60) {
                            *mode = 1;
                            (&g_PlayerOutfit)[0x40F] = 60;
#endif
                            CHARGE[i] = 0;
                            FLASH_FRAME[i] = 1;
                            FLASH_TIME[i] = 6;
                        }
                    }
                    break;
                case 1:
                    break;
                case 2:
                    CHARGE[i] = 120;
                    FLASH_TIME[i] = 0;
                    FLASH_FRAME[i] = 0;
#ifdef VERSION_JP
                    ITEM_GAUGE[i] = 0;
#else
                    (&g_PlayerOutfit)[0x40F] = 0;
#endif
                    break;
                case 3:
                    FLASH_TIME[i] = 0;
                    if (!--CHARGE[i]) {
                        *mode = 0;
                        CHARGE[i] = 1;
                    }
                    break;
                }
                if (FLASH_TIME[i] && !--FLASH_TIME[i]) {
                    if (++FLASH_FRAME[i] >= 4) {
                        FLASH_FRAME[i] = 0;
                    }
                    FLASH_TIME[i] = 6;
                }
            } else {
                if (CHARGE[i]) {
                    g_HudGaugeTimers[i] = 120;
                    CHARGE[i]--;
                    if (++ITEM_GAUGE[i] >= 60) {
                        if (ITEM_COUNT[i] == 9) {
                            ITEM_GAUGE[i] = 60;
                            CHARGE[i] = 0;
                        } else {
                            ITEM_COUNT[i]++;
                            ITEM_GAUGE[i] -= 60;
                            FLASH_FRAME[i] = 1;
                            FLASH_TIME[i] = 6;
                        }
                    }
                }
                if (g_HudGaugeTimers[i]) {
                    g_HudGaugeTimers[i]--;
                }
                if ((p + i)[0x64] && !--(p + i)[0x60]) {
                    if (++(p + i)[0x64] >= 4) {
                        (p + i)[0x64] = 0;
                    }
                    (p + i)[0x60] = 6;
                }
            }
        }
#undef ITEM_GAUGE
#undef ITEM_COUNT
#undef FLASH_FRAME
#undef FLASH_TIME
#undef CHARGE
        break;
    case 2:
        p[4]++;
        break;
    }
}

#ifdef VERSION_JP
/* Reset the score counter to zero. */
void Score_ResetJp(void) {
    g_AdventurePoints = 0;
}
#endif

extern u32 g_ScoreThresholds[];

/* Add points, apply each crossed threshold and unpack eight decimal digits. */
void Score_Update(s32 value) {
    typedef struct {
        u32 score;
        u8 pad4[3];
        u8 level;
        u8 pad8[12];
        u8 count;
    } Score;
    s32 i = 0;
    u32 after;
    u8 *digits;
    u32 *score;

    Score *state = (Score *)&g_AdventurePoints;

    do {
        if (state->score < g_ScoreThresholds[i] &&
            state->score + value >= g_ScoreThresholds[i]) {
            state->level = i + 2;
            if ((state->count += 3) > 99) {
                state->count = 99;
            }
        }
    } while (g_ScoreThresholds[++i] != (u32)-1);
    score = (u32 *)&g_AdventurePoints;
    after = (*score += value);
    digits = g_HudState + 0x3C;
    *digits++ = after / 10000000 % 10;
    *digits++ = after / 1000000 % 10;
    *digits++ = after / 100000 % 10;
    *digits++ = after / 10000 % 10;
    *digits++ = after / 1000 % 10;
    *digits++ = after / 100 % 10;
    *digits++ = after / 10 % 10;
    *digits++ = after % 10;
}

/* Set byte table entry i and spawn a type-3 marker actor for it. */
void Event_SetFlagAndSpawnMarker(s32 i, u8 v)
{
    u8 *p;
    g_HudGaugeCharge[i] = v;
    p = Actor_AllocEffect();
    if (p) {
        p[0] = 1;
        p[2] = OBJ_EFFECT_RISING_SPRITE;
        p[0xC] = i;
    }
}

extern u8 g_ItemMaxCounts[][2];
extern u16 g_InventoryDirtyFlags;

/* Add to an existing item or prepend a new item, returning its quantity. */
s32 Inventory_Add(s32 id, s32 amount, s32 mode) {
    s32 i;

    for (i = 0; g_ItemMaxCounts[i][0] != 255; i++) {
        if (g_ItemMaxCounts[i][0] == id && g_ItemMaxCounts[i][1] <= g_InventoryCounts[id]) {
            return g_InventoryCounts[id];
        }
    }
    if (mode) {
        Text_AllocObject(id, 0);
    }
    for (i = 0; i < g_InventoryTotal; i++) {
        if (g_MenuItemList[i] == id) {
            g_InventoryCounts[id] += amount;
            Sound_PlayGetChannel(10);
            return g_InventoryCounts[id];
        }
    }
    for (i = g_InventoryTotal - 1; i >= 0; i--) {
        g_MenuItemList[i + 1] = g_MenuItemList[i];
    }
    g_MenuItemList[0] = id;
    g_InventoryCounts[id] = amount;
    g_InventoryTotal++;
    Sound_PlayGetChannel(10);
    g_InventoryDirtyFlags |= 0x8000;
    return g_InventoryCounts[id];
}


/* Return the remaining quantity, or -1 if the item was absent. */
s32 Inventory_Remove(s32 id, s32 amount)
{
    s32 i;
    /* Keep the shift loop's count pointer separate from the final decrement.
       An inline removal helper also changes the loop index register. */
    register u16 *count __asm__("v1") = &g_InventoryTotal;
    u16 *itemCount;

    i = 0;
    if (i >= *count) return -1;
    itemCount = count;
    do {
        if (g_MenuItemList[i] == id) {
            count = itemCount;
            if (amount == -1) {
                g_InventoryCounts[id] = 0;
                while (i < *count - 1) {
                    g_MenuItemList[i] = g_MenuItemList[i + 1];
                    i++;
                }
                (*itemCount)--;
                return 0;
            }
            g_InventoryCounts[id] -= amount;
            if (g_InventoryCounts[id] == 0) {
                g_InventoryCounts[id] = 0;
                while (i < *count - 1) {
                    g_MenuItemList[i] = g_MenuItemList[i + 1];
                    i++;
                }
                (*itemCount)--;
                return 0;
            }
            return g_InventoryCounts[id];
        }
        i++;
    } while (i < g_InventoryTotal);
    return -1;
}

/* Increase health up to the current cap, save early overflow, and mirror the result. */
u8 Health_Refill(void) {
#ifdef VERSION_JP
    if (g_FlagHeartUpgradeAnim == 0) {
        if (g_MaxHealth < 8) {
            g_HudHealth = g_PlayerPrevHealth = g_PlayerHealth = ++g_MaxHealth;
        } else {
            g_MaxHealthStep++;
        }
    } else if (g_MaxHealth < 16) {
        g_HudHealth = g_PlayerPrevHealth = g_PlayerHealth = ++g_MaxHealth;
    }
    return g_MaxHealth;
#else
    u8 value;

    if (g_FlagHeartUpgradeAnim == 0) {
        if (g_MaxHealth < 8) {
            g_MaxHealth++;
        } else {
            g_MaxHealthStep++;
        }
    } else if (g_MaxHealth < 16) {
        g_MaxHealth++;
    }
    value = g_MaxHealth;
    g_HudHealth = g_PlayerPrevHealth = g_PlayerHealth = value;
    return value;
#endif
}

/* Add g_MaxHealthStep to a counter (capped at 16), play sound 10 and mirror the value; returns g_HudHealth. */
u8 Health_RaiseMax(void)
{
    u8 *lv = &g_MaxHealth;
    if (*lv < 16) {
        *lv += g_MaxHealthStep;
        if (*lv > 16) *lv = 16;
        Text_AllocObject(0x87, 0);
        Sound_PlayGetChannel(10);
        {
            u32 v = *lv;
            g_PlayerHealth = v;
            g_PlayerPrevHealth = v;
            g_HudHealth = v;
        }
    }
    g_FlagHeartUpgradeAnim = 1;
    g_HudHeartAnimPtr = g_HudHeartAnim;
    return g_HudHealth;
}

/* Try to start an event with param b/c; returns 1 if started. */
s32 Event_TryStart(u8 *o, u8 b, s32 c)
{
    u8 *flag = &g_TransitionActive;
    *flag = 0;
#ifdef VERSION_EU
    if (g_GameState.paused) {
        return 0;
    }
#endif
    if (g_PlayerControlMode != 3 && g_AreaTransitionState != 2) {
        g_PlayerControlMode = 0;
        o[3] = b;
        o[5]++;
        g_AreaEntry = c & 0xFF;
        *flag = 1;
        return 1;
    }
    return 0;
}

/* Update g_CameraWork if active. */
void Camera_UpdateWorkIfActive(void) { u8 *p = g_CameraWork; if (*p) Camera_UpdateController(p); }

/* Move g_PlayerXRef->unk2 toward target by 3; returns 1 when reached. */
s32 Player_ApproachAxisBy3(s16 target)
{
    Unk53DC *o = (Unk53DC *)g_PlayerXRef;
    u16 cur = o->unk2;
    s16 d = cur - target + 3;
    if ((u16)d >= 7) {
        if (d < 0) o->unk2 = cur + 3;
        else o->unk2 = cur - 3;
        return 0;
    }
    o->unk2 = target;
    return 1;
}

/* Interpolate the camera position and turn it through a quarter circle. */
s32 Camera_TurnQuarter(Obj *obj) {
    typedef struct {
        u8 pad[7];
        u8 step;
        u8 pad8[0x18];
        s32 pitch, yaw;
        u8 pad28[0x17];
        u8 reverse;
        u8 pad40[10];
        s16 tick, dx, unk4E, dz, startX, unk54, startZ, unk58;
        s16 done, unk5C, angle, speed, tilt;
    } Turn;
    Turn *turn = (Turn *)obj;
    s32 result = 0;
    u8 step;
    s16 phase, startZ;
    /* Volatile X and the separate views of Z preserve the coordinate reloads.
       The single-pass blocks keep the resets and interpolation stores in order. */
    volatile s16 *x;

    switch (turn->step) {
    case 0:
        x = &sp_CamPosX;
        turn->dx -= *x;
        turn->dz -= sp_ViewCam.h[11];
        do {
            turn->startX = *x;
        } while (0);
        step = turn->step;
        startZ = sp_CamPosZ;
        do {
            turn->tilt = 0;
            turn->angle = 0;
            turn->speed = 0;
            turn->tick = 0;
            turn->done = 0;
        } while (0);
        turn->step = step + 1;
        turn->startZ = startZ;
        break;
    case 1:
        if (turn->tick != 90) {
#ifdef VERSION_JP
            if (++turn->tick == 46) {
                g_CameraTransitionFlag = 0;
                g_AreaTransitionState = 3;
                if (g_Stage == 0 || g_Stage == 3 || g_Stage == 4) {
                    Seq_PrepareStage(1);
                }
            }
#else
            if (++turn->tick == 26) {
                g_CameraTransitionFlag = 0;
                g_AreaTransitionState = 3;
            }
#endif
            do {
                /* Keep the X product in v1 to leave a0 for the quotient. */
                register s32 product __asm__("v1") = turn->dx;

                product *= turn->tick;
                sp_CamPosX = turn->startX + product / 90;
            } while (0);
            do {
                sp_CamPosZ = turn->startZ + turn->dz * turn->tick / 90;
            } while (0);
        }
        phase = turn->tick;
        if (phase != 90) {
            if (phase >= 45) {
                phase = 90 - phase;
            }
            if (phase < 32) {
                turn->speed = ((phase & 0x38) << 1) | 0x80;
            } else {
                turn->speed = 0x120;
            }
        } else {
            turn->speed = 0x80;
        }
        if (!turn->reverse) {
            if ((turn->angle += turn->speed) >= 0x5A00) {
                turn->angle = 0x5A00;
                turn->done++;
            }
            if (turn->angle <= 0x2D00) {
                if ((turn->tilt += 0x80) > 0x1200) {
                    turn->tilt = 0x1200;
                }
            } else if (turn->angle >= 0x4600) {
                if ((turn->tilt -= 0x80) < 0) {
                    turn->tilt = 0;
                }
            }
        } else {
            if ((turn->angle -= turn->speed) <= -0x5A00) {
                turn->angle = -0x5A00;
                turn->done++;
            }
            if (turn->angle >= -0x2D00) {
                if ((turn->tilt += 0x80) > 0x1200) {
                    turn->tilt = 0x1200;
                }
            } else if (turn->angle <= -0x1C00) {
                if ((turn->tilt -= 0x80) < 0) {
                    turn->tilt = 0;
                }
            }
        }
        turn->yaw = turn->angle;
        turn->pitch = turn->tilt;
#ifdef VERSION_JP
        if (turn->done) {
#else
        if (turn->done || g_AreaTransitionState == 1) {
#endif
            turn->step++;
        }
        break;
    case 2:
        result = 1;
        break;
    }
    return result;
}

/* Stage-specific object update dispatch (stages 0, 1/7, 3). */
void Stage_DispatchCameraHook(u8 *o)
{
    Stage_CopyAreaBound3ToObj((u16 *)o);
    switch (g_Stage) {
    case 0: x00_AdjustOffsetPosInArea(o); break;
    case 1:
    case 7: x01_LerpHeightSlopeSectionArea(o); break;
    case 3: x03_HeightProfile(o); break;
    }
}

/* Set up the camera matrix and translation. */
void Camera_SetMatrix(u8 *cam) {
    *(s32 *)(cam + 8) = **(s32 **)(cam + 0x34) - (160 << 16);
#ifdef VERSION_EU
    *(s32 *)(cam + 0xC) = *(s32 *)&sp_ViewCam.h[8] + (128 << 16);
#else
    *(s32 *)(cam + 0xC) = *(s32 *)&sp_ViewCam.h[8] + (120 << 16);
#endif
    *(s32 *)(cam + 0x10) = **(s32 **)(cam + 0x38);
    Gte_CopyBaseCameraMatrix(&sp_ViewCam);
    RotMatrixY((((*(s32 *)(cam + 0x24) >> 8) + (*(s32 *)(cam + 0x7C) >> 8)) << 12) / 360, &sp_ViewCam);
    RotMatrixX((((*(s32 *)(cam + 0x20) >> 8) + (*(s32 *)(cam + 0x78) >> 8)) << 12) / 360, &sp_ViewCam);
    sp_ViewCam.mat.t[0] = -sp_ViewCam.h[1];
    sp_ViewCam.mat.t[1] = -sp_ViewCam.h[3];
    sp_ViewCam.mat.t[2] = -sp_ViewCam.h[5];
    sp_GteVecIn.x = -sp_ViewCam.h[7];
    sp_GteVecIn.y = -sp_ViewCam.h[9];
    sp_GteVecIn.z = -sp_ViewCam.h[11];
    ApplyMatrixSV(&sp_ViewCam, &sp_GteVecIn, &sp_GteVecOut);
    sp_ViewCam.mat.t[0] += sp_GteVecOut.x;
    sp_ViewCam.mat.t[1] += sp_GteVecOut.y;
    sp_ViewCam.mat.t[2] += sp_GteVecOut.z;
}

/* Clamp the player’s x and y relative to the supplied reference object. */
void Player_ClampToRefObj(u8 *o) {
    u8 c;
    Obj *pl;

    pl = &g_Player;
    c = pl->active;
#ifdef VERSION_JP
    if (c < 4) {
#else
    if (c < 4 || c == 7) {
#endif
        s16 v;
        s16 cx;
        s16 *q;
        cx = *(s16 *)(*(u8 **)(o + 0x34) + 2);
        q = g_PlayerXRef;
        v = cx - 0x90;
        if (q[1] < v) {
            q[1] = v;
        } else {
            v = cx + 0x90;
            if (v < q[1]) {
                q[1] = v;
            }
        }
        if (*(s32 *)&g_Stage == 0x2000E) {
#ifdef VERSION_EU
            if (pl->y.h.i < *(s16 *)(o + 0x30) - 0x5C) {
                pl->y.h.i = *(s16 *)(o + 0x30) - 0x5C;
            }
#else
            if (pl->y.h.i < *(s16 *)(o + 0x30) - 0x54) {
                pl->y.h.i = *(s16 *)(o + 0x30) - 0x54;
            }
#endif
        } else {
#ifdef VERSION_EU
            if (pl->y.h.i < *(s16 *)(o + 0x30) - 0x90) {
                pl->y.h.i = *(s16 *)(o + 0x30) - 0x90;
            }
#else
            if (pl->y.h.i < *(s16 *)(o + 0x30) - 0x88) {
                pl->y.h.i = *(s16 *)(o + 0x30) - 0x88;
            }
#endif
        }
    }
}

/* Copy the high halfword of the player coordinate into the object position buffer. */
void Obj_CopyPlayerCoordHi(u8 *a) { (*(Unk53DC **)(a + 0x38))->unk2 = ((Unk53DC *)g_PlayerZRef)->unk2; }


/* Clamp the tracked position and limit horizontal overshoot to 150 pixels. */
void Camera_ClampTrackedPos(Obj *obj)
{
    s32 *x;
    Obj *player;

    if (g_CameraLocked) return;

    *(s32 *)obj->originY = *(s32 *)g_PlayerXRef;
    player = &g_Player;
    x = (s32 *)obj->originY;
    if (((Fix32 *)x)->h.i > (s16)obj->dirFlags) {
        *x = (s16)obj->dirFlags << 16;
        if (g_PlayerControlMode != 3 && g_PlayerXRef[1] > (s16)obj->dirFlags + 150) {
            g_PlayerXRef[1] = (s16)obj->dirFlags + 150;
        }
    } else if (((Fix32 *)x)->h.i < (s16)obj->animTimer) {
        *x = (s16)obj->animTimer << 16;
        if (g_PlayerControlMode != 3 && g_PlayerXRef[1] < (s16)obj->animTimer - 150) {
            g_PlayerXRef[1] = (s16)obj->animTimer - 150;
        }
    }

    if (g_PlayerControlMode < 3) {
        s32 *y = &sp_CamPosY32;
        *y = player->y.w;
        if (sp_CamPosY > ((s16 *)&obj->originX)[1]) {
            *y = ((s16 *)&obj->originX)[1] << 16;
        } else if (sp_CamPosY < ((s16 *)&obj->originX)[0]) {
            *y = ((s16 *)&obj->originX)[0] << 16;
        }
    }
}

/* Track the player vertically outside the camera window and enforce both limits. */
void Camera_TrackPlayerY(u8 *data) {
    Obj *obj = (Obj *)data;
    /* Keep the player pointer in a3 and leave a2 for the direction flag. */
    register Obj *player __asm__("a3") = &g_Player;
    s32 delta;
    s32 bias, height;
    u8 negative;

    if (g_PlayerControlMode >= 3) {
        return;
    }
    negative = 0;
    bias = 64 << 16;
#ifdef VERSION_EU
    delta = g_PlayerY32 - (128 << 16);
#else
    delta = g_PlayerY32 - (120 << 16);
#endif
    delta -= sp_CamPosY32;
    delta += bias;
    height = 52 << 16;
    if (delta < 0) {
        delta += height;
        if (delta >= 0) {
            obj->z.w = 0;
            ((u8 *)&obj->model)[1] = 1;
            ((u8 *)&obj->model)[2] = 0;
            return;
        }
        negative = 1;
    }
    /* The single-pass blocks keep each camera write before the overlapping halfword load. */
    if (!negative) {
        if (((u8 *)&obj->model)[2]) {
            switch (player->contactState) {
            case 4:
                if (!player->padA8[1]) {
                    ((u8 *)&obj->model)[2] = 0;
                    break;
                }
                /* fall through */
            case 0:
            case 7:
            case 8:
            case 9:
                do {
#ifdef VERSION_EU
                    sp_CamPosY32 = player->y.w + bias - (128 << 16);
#else
                    sp_CamPosY32 = player->y.w + bias - (120 << 16);
#endif
                } while (0);
                if (sp_CamPosY > ((s16 *)&obj->originX)[1]) {
                    sp_CamPosY32 = ((s16 *)&obj->originX)[1] << 16;
                    obj->z.w = 0;
                    *(u16 *)&obj->xRef2 |= 8;
                }
                return;
            default:
                ((u8 *)&obj->model)[2] = 0;
                break;
            }
        }
        if (delta > 0x10000) {
            if (delta < obj->z.w) {
                if (delta < 0x40000) {
                    obj->z.w = delta;
                } else {
                    obj->z.w = 0x40000;
                    ((u8 *)&obj->model)[2] = 1;
                }
            } else {
                if (obj->z.w < 0) {
                    obj->z.w = 0;
                }
                obj->z.w += 0x8000;
            }
            {
                s32 *current = &sp_CamPosY32;

                *current += obj->z.w;
            }
            if (sp_CamPosY > ((s16 *)&obj->originX)[1]) {
                sp_CamPosY32 = ((s16 *)&obj->originX)[1] << 16;
                obj->z.w = 0;
                *(u16 *)&obj->xRef2 |= 8;
            }
        } else {
            do {
#ifdef VERSION_EU
                sp_CamPosY32 = player->y.w + bias - (128 << 16);
#else
                sp_CamPosY32 = player->y.w + bias - (120 << 16);
#endif
            } while (0);
            if (sp_CamPosY > ((s16 *)&obj->originX)[1]) {
                sp_CamPosY32 = ((s16 *)&obj->originX)[1] << 16;
                obj->z.w = 0;
                *(u16 *)&obj->xRef2 |= 8;
            }
        }
    } else {
        if (!player->groundState) {
            if (delta < -0x40000) {
                if (delta > obj->z.w) {
                    /* The outer test already excludes the first branch of this clamp. */
                    if (delta > -0x40000) {
                        obj->z.w = delta;
                    } else {
                        obj->z.w = -0x40000;
                    }
                } else {
                    if (obj->z.w > 0) {
                        obj->z.w = 0;
                    }
                    obj->z.w -= 0x4000;
                }
            } else {
                obj->z.w = delta;
            }
        } else {
            if (delta >= -(64 << 16)) {
                return;
            }
            delta += 64 << 16;
            if (delta > -0x40000) {
                obj->z.w = delta;
            } else {
                obj->z.w = -0x40000;
            }
        }
        {
            s32 *current = &sp_CamPosY32;

            *current += obj->z.w;
        }
        if (sp_CamPosY < ((s16 *)&obj->originX)[0]) {
            sp_CamPosY32 = ((s16 *)&obj->originX)[0] << 16;
            obj->z.w = 0;
            *(u16 *)&obj->xRef2 |= 4;
        }
    }
}

/* Track the player's horizontal position with a facing-dependent offset. */
void Camera_TrackPlayerX(u8 *data) {
    Obj *obj = (Obj *)data;
    Obj *player = &g_Player;
    u16 facing = g_PlayerDirFlags & 1;
    s32 origin = *(s32 *)obj->originY - (16 << 16);
    s32 delta, x;
    u8 left;

    if (g_PlayerGroundState) {
        facing = *(u16 *)obj->pad58;
    }
    *(u16 *)obj->pad58 = facing;
    if (facing) {
        origin += 32 << 16;
    }
    if (g_PlayerContactState == 3) {
        x = player->originX << 16;
    } else {
        x = *(s32 *)g_PlayerXRef;
    }
    delta = x - origin;
    left = delta < 0;
    if (delta > 0x20000) {
        *(u8 *)&obj->model = 0;
        if (delta < obj->y.w) {
            if (delta < 0x40000) {
                obj->y.w = delta;
            } else {
                obj->y.w = 0x40000;
                *(u8 *)&obj->model = 1;
            }
        } else {
            if (obj->y.w < 0) {
                obj->y.w = 0;
            }
            obj->y.w += 0x2000;
        }
        *(s32 *)obj->originY += obj->y.w;
        if (((Fix32 *)obj->originY)->h.i > (s16)obj->dirFlags) {
            *(s32 *)obj->originY = (s16)obj->dirFlags << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 1;
        }
    } else if (delta < -0x20000) {
        *(u8 *)&obj->model = 0;
        if (delta > obj->y.w) {
            if (delta > -0x40000) {
                obj->y.w = delta;
            } else {
                obj->y.w = -0x40000;
                *(u8 *)&obj->model = 1;
            }
        } else {
            if (obj->y.w > 0) {
                obj->y.w = 0;
            }
            obj->y.w -= 0x2000;
        }
        *(s32 *)obj->originY += obj->y.w;
        if (((Fix32 *)obj->originY)->h.i < (s16)obj->animTimer) {
            *(s32 *)obj->originY = (s16)obj->animTimer << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 2;
        }
    } else {
        *(u8 *)&obj->model = 0;
        if (!player->groundState) {
            *(u8 *)&obj->model = 1;
        }
        obj->y.w = delta;
        *(s32 *)obj->originY += delta;
        if (left && ((Fix32 *)obj->originY)->h.i < (s16)obj->animTimer) {
            *(s32 *)obj->originY = (s16)obj->animTimer << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 2;
        }
        if (((Fix32 *)obj->originY)->h.i > (s16)obj->dirFlags) {
            *(s32 *)obj->originY = (s16)obj->dirFlags << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 1;
        }
    }
}

/* Accelerate toward the target X, clamping the position and marking the side reached. */
void Camera_ApproachX(u8 *data) {
    Obj *obj = (Obj *)data;
    s32 delta = sp_CamTargetX - *(s32 *)obj->originY;
    u8 left = delta < 0;

    if (delta > 0x20000) {
        if (delta < obj->y.w) {
            if (delta < 0x40000) {
                obj->y.w = delta;
            } else {
                obj->y.w = 0x40000;
            }
        } else {
            if (obj->y.w < 0) {
                obj->y.w = 0;
            }
            obj->y.w += 0x2000;
        }
        *(s32 *)obj->originY += obj->y.w;
        if (((Fix32 *)obj->originY)->h.i > (s16)obj->dirFlags) {
            *(s32 *)obj->originY = (s16)obj->dirFlags << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 1;
        }
    } else if (delta < -0x20000) {
        if (delta > obj->y.w) {
            if (delta > -0x40000) {
                obj->y.w = delta;
            } else {
                obj->y.w = -0x40000;
            }
        } else {
            if (obj->y.w > 0) {
                obj->y.w = 0;
            }
            obj->y.w -= 0x2000;
        }
        *(s32 *)obj->originY += obj->y.w;
        if (((Fix32 *)obj->originY)->h.i < (s16)obj->animTimer) {
            *(s32 *)obj->originY = (s16)obj->animTimer << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 2;
        }
    } else {
        obj->y.w = delta;
        *(s32 *)obj->originY += delta;
        if (left && ((Fix32 *)obj->originY)->h.i < (s16)obj->animTimer) {
            *(s32 *)obj->originY = (s16)obj->animTimer << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 2;
        }
        if (((Fix32 *)obj->originY)->h.i > (s16)obj->dirFlags) {
            *(s32 *)obj->originY = (s16)obj->dirFlags << 16;
            obj->y.w = 0;
            *(u16 *)&obj->xRef2 |= 1;
        }
    }
}

/* Approach the target Y and mark contact with either vertical limit. */
void Camera_ApproachY(u8 *data) {
    Obj *obj = (Obj *)data;
    s32 *y = &sp_CamPosY32;
    s32 delta = sp_CamTargetY - *y;

    if (delta >= 0) {
        if (delta > 0x10000) {
            if (delta < obj->z.w) {
                if (delta < 0x40000) {
                    obj->z.w = delta;
                } else {
                    obj->z.w = 0x40000;
                }
            } else {
                if (obj->z.w < 0) {
                    obj->z.w = 0;
                }
                obj->z.w += 0x8000;
            }
            {
                s32 *current = &sp_CamPosY32;

                *current += obj->z.w;
            }
            if (sp_CamPosY > ((s16 *)&obj->originX)[1]) {
                sp_CamPosY32 = ((s16 *)&obj->originX)[1] << 16;
                obj->z.w = 0;
                *(u16 *)&obj->xRef2 |= 8;
            }
        } else {
            *y = sp_CamTargetY;
            if (sp_CamPosY > ((s16 *)&obj->originX)[1]) {
                sp_CamPosY32 = ((s16 *)&obj->originX)[1] << 16;
                obj->z.w = 0;
                *(u16 *)&obj->xRef2 |= 8;
            }
        }
    } else {
        if (delta < -0x40000) {
            if (delta > obj->z.w) {
                /* The outer test already excludes the first branch of this clamp. */
                if (delta > -0x40000) {
                    obj->z.w = delta;
                } else {
                    obj->z.w = -0x40000;
                }
            } else {
                if (obj->z.w > 0) {
                    obj->z.w = 0;
                }
                obj->z.w -= 0x4000;
            }
        } else {
            obj->z.w = delta;
        }
        {
            s32 *current = &sp_CamPosY32;

            *current += obj->z.w;
        }
        if (sp_CamPosY < ((s16 *)&obj->originX)[0]) {
            sp_CamPosY32 = ((s16 *)&obj->originX)[0] << 16;
            obj->z.w = 0;
            *(u16 *)&obj->xRef2 |= 4;
        }
    }
}

/* Accelerate the camera vertically in two phases and stop at the upper bound. */
void Camera_AdvanceY(u8 *data) {
    s32 *y, delta;

    switch (*(s16 *)(data + 0x5C)) {
    case 0:
        data[0x6D] = 0;
        ((s8 *)data)[0x6F] = -10;
        (*(s16 *)(data + 0x5C))++;
        /* fall through */
    case 1:
        if ((*(s32 *)(data + 0x18) += 0x2000) >= 0x40000) {
            *(s32 *)(data + 0x18) = 0x40000;
        }
        if (*(s32 *)(data + 0x18) > 0x12000) {
            Player_ApproachOffset20(data);
        }
        y = &sp_CamPosY32;
        *y += *(s32 *)(data + 0x18);
        if (sp_CamPosY > *(s16 *)(data + 0x32)) {
            sp_CamPosY32 = *(s16 *)(data + 0x32) << 16;
            *(s32 *)(data + 0x18) = 0;
            *(u16 *)(data + 0x44) |= 8;
        }
        delta = *y - sp_CamTargetY;
        if (delta > (88 << 16)) {
            (*(s16 *)(data + 0x5C))++;
        }
        break;
    case 2:
        if ((*(s32 *)(data + 0x18) += 0x2000) >= 0x30000) {
            *(s32 *)(data + 0x18) = 0x30000;
        }
        y = &sp_CamPosY32;
        *y += *(s32 *)(data + 0x18);
        if (sp_CamPosY > *(s16 *)(data + 0x32)) {
            sp_CamPosY32 = *(s16 *)(data + 0x32) << 16;
            *(s32 *)(data + 0x18) = 0;
            *(u16 *)(data + 0x44) |= 8;
        }
        delta = *y - sp_CamTargetY;
        if (delta <= 0) {
            data[3] = 3;
        }
        break;
    }
}

/* Decay value at +0x24 toward 0 by 0x80; returns 1 (and clears flags) when zero. */
s32 Player_DecaySpeed24(u8 *a)
{
    s32 v = *(s32 *)(a + 0x24);
    if (v != 0) {
        if (v > 0) v -= 0x80; else v += 0x80;
        *(s32 *)(a + 0x24) = v;
        return 0;
    }
    a[0x71] = 0;
    a[0x72] = 0;
    a[0x73] = 0;
    return 1;
}

/* Move value at +0x24 toward target (+0x73 << 8) by 0x80 depending on direction (+0x71); returns 1 when reached. */
s32 Player_ApproachSpeed24(u8 *o)
{
    s32 *v = (s32 *)(o + 0x24);
    switch ((s8)o[0x71]) {
    case 0:
        if (((s8)o[0x73] << 8) < *v) { *v -= 0x80; return 0; }
        return 1;
    case 1:
        if (*v >= ((s8)o[0x73] << 8)) return 1;
        *v += 0x80;
        return 0;
    }
    return 0;
}

/* Move value at +0x20 toward target (+0x6F << 8) by 0x100 depending on direction (+0x6D); returns 1 when reached. */
s32 Player_ApproachOffset20(u8 *o)
{
    s32 *v = (s32 *)(o + 0x20);
    switch ((s8)o[0x6D]) {
    case 0:
        if (((s8)o[0x6F] << 8) < *v) { *v -= 0x100; return 0; }
        return 1;
    case 1:
        if (*v >= ((s8)o[0x6F] << 8)) return 1;
        *v += 0x100;
        return 0;
    }
    return 0;
}

/* Decay sp_CamRotY toward 0 by 2; returns 1 if it was non-zero. */
s32 Camera_DecayPitchOffset(u8 *obj)
{
    s16 *p = &sp_CamRotY;
    s16 v = *p;
    if (v != 0) {
        if (v > 0) {
            *p = v - 2;
            if (*p < 0) *p = 0;
        } else {
            *p = v + 2;
            if (*p > 0) *p = 0;
        }
        return 1;
    }
    return 0;
}

/* Decay value at +0x20 toward 0 by 0x100; returns 1 if it was non-zero. */
s32 Player_DecayOffset20(u8 *a)
{
    s32 v = *(s32 *)(a + 0x20);
    if (v != 0) {
        if (v > 0) v -= 0x100; else v += 0x100;
        *(s32 *)(a + 0x20) = v;
        return 1;
    }
    return 0;
}

/* Approach a vertical displacement of -80 without passing the lower bound. */
void Camera_LookUp(u8 *obj) {
    /* Keep the common result in v0 before adjusting delta. */
    register s16 initial __asm__("v0");
    s16 delta;
    s16 position;
    s16 *offset;

    if (g_PlayerContactState == 3) {
        s16 y = sp_CamPosY - 20;

        initial = y - g_Player.originY;
    } else {
        initial = sp_CamPosY - sp_CameraY;
    }
    delta = initial;
    offset = &sp_CamRotY;
    position = delta + *offset;
    if (position != -80) {
        if (position > -80) {
            if (position >= -51) {
                sp_CamPosY -= 2;
                if (sp_CamPosY < *(s16 *)(obj + 0x30)) {
                    sp_CamPosY = *(s16 *)(obj + 0x30);
                } else {
                    delta -= 2;
                }
            } else {
                *offset -= 2;
            }
            {
                s32 adjusted = delta;
                s16 *current = &sp_CamRotY;

                if (adjusted + *current < -80) {
                    *current = -80 - delta;
                }
            }
        } else {
            *offset += 2;
            if (delta + *offset > -80) {
                *offset = -80 - delta;
            }
        }
    }
    if (sp_CamPosY + sp_CamRotY < *(s16 *)(obj + 0x30)) {
        sp_CamRotY = *(s16 *)(obj + 0x30) - sp_CamPosY;
    }
}

/* Approach a vertical displacement of 58 without passing the upper bound. */
void Camera_LookDown(u8 *obj) {
    /* Keep the common result in v0 before adjusting delta. */
    register s16 initial __asm__("v0");
    s16 delta;
    s16 position;
    s16 *offset;

    if (g_PlayerContactState == 3) {
        s16 y = sp_CamPosY - 20;

        initial = y - g_Player.originY;
    } else {
        initial = sp_CamPosY - sp_CameraY;
    }
    delta = initial;
    offset = &sp_CamRotY;
    position = delta + *offset;
    if (position != 58) {
        if (position < 58) {
            if (position < -6) {
                sp_CamPosY += 2;
                if (sp_CamPosY > *(s16 *)(obj + 0x32)) {
                    sp_CamPosY = *(s16 *)(obj + 0x32);
                } else {
                    delta += 2;
                }
            } else {
                *offset += 2;
            }
            {
                s32 adjusted = delta;
                s16 *current = &sp_CamRotY;

                if (adjusted + *current > 58) {
                    *current = 58 - delta;
                }
            }
        } else {
            *offset -= 2;
            if (delta + *offset < 58) {
                *offset = 58 - delta;
            }
        }
    }
    if (sp_CamPosY + sp_CamRotY > *(s16 *)(obj + 0x32)) {
        sp_CamRotY = *(s16 *)(obj + 0x32) - sp_CamPosY;
    }
}

/* Follow vertical input when allowed or relax the offset toward zero. */
void Camera_UpdateVerticalLook(u8 *obj, s32 force) {
    if (g_PlayerGroundState) {
        s16 v = sp_CamRotY;

        if (!v) {
            return;
        }
        if (v > 0) {
            sp_CamRotY = v - 2;
            if (sp_CamRotY < 0) {
                sp_CamRotY = 0;
            }
        } else {
            sp_CamRotY = v + 2;
            if (sp_CamRotY > 0) {
                sp_CamRotY = 0;
            }
        }
#ifdef VERSION_JP
    } else if (g_PadHeld[0] & 0x1000) {
#else
    } else if (g_PadHeld[0] & 0x10) {
#endif
        if (force || *(s32 *)(obj + 0x20) <= -0xA00) {
            Camera_LookUp(obj);
        } else {
            s16 v = sp_CamRotY;

            if (!v) {
                return;
            }
            if (v > 0) {
                sp_CamRotY = v - 2;
                if (sp_CamRotY < 0) {
                    sp_CamRotY = 0;
                }
            } else {
                sp_CamRotY = v + 2;
                if (sp_CamRotY > 0) {
                    sp_CamRotY = 0;
                }
            }
        }
#ifdef VERSION_JP
    } else if (g_PadHeld[0] & 0x4000) {
#else
    } else if (g_PadHeld[0] & 0x40) {
#endif
        if (force || *(s32 *)(obj + 0x20) >= 0xA00) {
            Camera_LookDown(obj);
        } else {
            s16 v = sp_CamRotY;

            if (!v) {
                return;
            }
            if (v > 0) {
                sp_CamRotY = v - 2;
                if (sp_CamRotY < 0) {
                    sp_CamRotY = 0;
                }
            } else {
                sp_CamRotY = v + 2;
                if (sp_CamRotY > 0) {
                    sp_CamRotY = 0;
                }
            }
        }
    } else {
        s16 v = sp_CamRotY;

        if (!v) {
            return;
        }
        if (v > 0) {
            sp_CamRotY = v - 2;
            if (sp_CamRotY < 0) {
                sp_CamRotY = 0;
            }
        } else {
            sp_CamRotY = v + 2;
            if (sp_CamRotY > 0) {
                sp_CamRotY = 0;
            }
        }
    }
}

/* Decay +0x20 and sp_CamRotY toward zero (inlined Player_DecayOffset20 + Camera_DecayPitchOffset); returns 1 and clears flags when both were already zero. */
s32 Camera_DecayLookAndOffset(u8 *a)
{
    s32 r1, r2;
    s32 v = *(s32 *)(a + 0x20);
    if (v != 0) {
        if (v > 0) v -= 0x100; else v += 0x100;
        *(s32 *)(a + 0x20) = v;
        r1 = 1;
    } else {
        r1 = 0;
    }
    {
        s16 w = sp_CamRotY;
        if (w != 0) {
            if (w > 0) {
                sp_CamRotY = w - 2;
                if (sp_CamRotY < 0) sp_CamRotY = 0;
            } else {
                sp_CamRotY = w + 2;
                if (sp_CamRotY > 0) sp_CamRotY = 0;
            }
            r2 = 1;
        } else {
            r2 = 0;
        }
    }
    if (r1 | r2) return 0;
    a[0x6E] = 0;
    a[0x6F] = 0;
    return 1;
}

/* Decay value at +0x20 toward 0 by 0x100; returns 1 (and clears flags) when zero. */
s32 Player_DecayOffset20AndClear(u8 *a)
{
    s32 v = *(s32 *)(a + 0x20);
    if (v != 0) {
        if (v > 0) v -= 0x100; else v += 0x100;
        *(s32 *)(a + 0x20) = v;
        return 0;
    }
    a[0x6E] = 0;
    a[0x6F] = 0;
    return 1;
}

/* Clamp the vertical offset so the adjusted height stays within both limits. */
void Camera_ClampY(u8 *obj) {
    u8 pad[24]; /* Preserve the original frame size. */
    /* Keep the bounds pointer separate while a0 becomes the adjusted Y.
       The scoped copies preserve each limit in v1 as v0 takes the test. */
    register u8 *bounds __asm__("a2") = obj;
    s16 *base = &sp_CamPosY;
    s16 *offset;
    register s32 y __asm__("a0");
    register s32 start __asm__("a1");
    register s32 test __asm__("v0");
    register s32 limit __asm__("v1");

    y = *base;
    /* Access sp_CamRotY from the same scratchpad base. */
    offset = base - 6;
    limit = *offset;
    start = y;
    y += limit;

    test = *(s16 *)(bounds + 0x30);
    do {
        limit = test;
    } while (0);
    test = y < test;
    if (test) goto clamp;

    test = *(s16 *)(bounds + 0x32);
    do {
        limit = test;
    } while (0);
    test = test < y;
    if (!test) return;

clamp:
    {
        register s32 delta __asm__("v0") = limit - start;
        *offset = delta;
    }
}
