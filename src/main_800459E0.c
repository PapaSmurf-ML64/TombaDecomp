#include "common.h"
#include "gte_macros.h"

extern s32 sp_RenderVerts;

void x00_SpawnEffect7(Obj *, s16 *, s32);
void x04_SpawnStageItemEffect(Obj *, s16 *, s32);
extern u8 *g_CollAttrTables[];
void Obj_SpawnWithVelocity(s32, s32, s32, s32, s32, s32);
s16 Coll_ResolveSlopedSideB(void *, s32, s32, s32);
s32 Coll_ResolveSlopedSideA(void *, s32, s32, s32);
extern s16 g_CamBoundMinY;
typedef struct {
    s32 x, y, z;
} Vec3W;
#define A16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
s32 Coll_SelectStrip(s32, s32);
s16 Coll_SnapToGround(void *, s32, s32);
s16 Coll_SnapToCeiling(void *, s32, s32);
s16 Coll_CacheMatchingRecord(void *, s32, s32);

extern s16 g_DirLaunchVelXA[][2], g_DirLaunchVelYA[][2];

/* Check item availability, move and bounce active items, then dispatch or release them. */
/* Project an object position with the GTE and output its screen coordinates and depth. */
#ifdef VERSION_JP
s32 Gte_ProjectObject(Obj *obj, s32 *screen, s32 *depth) {
    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
    if (*(s32 *)&g_Stage == 0x10005) {
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    SetRotMatrix(&sp_ViewCam);
    SetTransMatrix(&sp_ViewCam);
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
    gte_stsxy(screen);
    gte_stszotz(depth);
}
#else
s32 Gte_ProjectObject(Obj *obj, s32 *screen, s32 *depth) {
    sp_GteVecIn.x = obj->x.h.i;
    sp_GteVecIn.y = obj->y.h.i;
    if (*(s32 *)&g_Stage == 0x10005 && sp_CurThread->exitRequest != 3) {
        sp_GteVecIn.z = obj->z.h.i >> 2;
    } else {
        sp_GteVecIn.z = obj->z.h.i;
    }
    SetRotMatrix(&sp_ViewCam);
    SetTransMatrix(&sp_ViewCam);
    gte_ldv0(&sp_GteVecIn);
    gte_rtps();
    gte_stflg(&sp_RenderVerts);
    if (sp_RenderVerts < 0) {
        return 1;
    }
    gte_stsxy(screen);
    gte_stszotz(depth);
    return 0;
}
#endif

/* Returns 1 if a 4-vertex primitive is (probably) on screen: some y < 224 (256 EU, <= 240 JP) and some x < 320 (<= 320 JP). */
s32 Gfx_IsQuadOnScreen(u8 *p) {
#ifdef VERSION_JP
    if (*(u16 *)(p + 0xA) <= 240 || *(u16 *)(p + 0x12) <= 240 ||
        *(u16 *)(p + 0x1A) <= 240 || *(u16 *)(p + 0x22) <= 240) {
        if (*(u16 *)(p + 0x8) <= 320 || *(u16 *)(p + 0x10) <= 320 ||
            *(u16 *)(p + 0x18) <= 320 || *(u16 *)(p + 0x20) <= 320) {
            return 1;
        }
        return 0;
    }
    return 0;
#else
#ifdef VERSION_EU
    if (*(u16 *)(p + 0xA) < 0x100 || *(u16 *)(p + 0x12) < 0x100 ||
        *(u16 *)(p + 0x1A) < 0x100 || *(u16 *)(p + 0x22) < 0x100) {
#else
    if (*(u16 *)(p + 0xA) < 0xE0 || *(u16 *)(p + 0x12) < 0xE0 ||
        *(u16 *)(p + 0x1A) < 0xE0 || *(u16 *)(p + 0x22) < 0xE0) {
#endif
        if (*(u16 *)(p + 0x8) < 0x140 || *(u16 *)(p + 0x10) < 0x140 ||
            *(u16 *)(p + 0x18) < 0x140 || *(u16 *)(p + 0x20) < 0x140) {
            return 1;
        }
        return 0;
    }
    return 0;
#endif
}

/* Insert prim into ordering table at depth a2+z (clamped >=0) if within OT bounds (0xCA0 bytes from sp_CurFrameBuffer). Returns 0 on success, 1 if out of range. */
s32 Gfx_AddPrimAtOffsetZ(u32 *prim, u8 *ot, s32 a2, s32 z, u32 flag) {
    a2 *= 4;
    a2 += (s16)z * 4;
    if (a2 < 0) {
        a2 = 0;
    }
    a2 += (s32)ot;
    if ((u32)((u8 *)a2 - sp_CurFrameBuffer) >= 0xCA0) {
        return 1;
    }
    {
        u32 tmp = *(u32 *)a2;
        *(u32 *)a2 = (u32)prim;
        *prim = tmp | flag;
    }
    return 0;
}

/* Insert prim into ordering table at depth z (clamped >=0) if within OT bounds. Returns 0 on success, 1 if out of range. */
s32 Gfx_AddPrimAtZ(u32 *prim, u8 *ot, s32 unused, s32 z, u32 flag) {
    z = (s16)z * 4;
    if (z < 0) {
        z = 0;
    }
    z += (s32)ot;
    if ((u32)((u8 *)z - sp_CurFrameBuffer) >= 0xCA0) {
        return 1;
    }
    {
        u32 tmp = *(u32 *)z;
        *(u32 *)z = (u32)prim;
        *prim = tmp | flag;
    }
    return 0;
}

/* Set up a POLY_FT4 (code 0x2D) from obj: semi-trans from obj[0xD] bit7, copy UVs/clut/tpage from src, offset tpage by obj+0x1E, optional clut override. */
void Gfx_SetPolyFT4(u8 *obj, u8 *prim, u8 *src) {
    prim[7] = 0x2D;
    SetSemiTrans(prim, obj[0xD] >> 7);
    *(u32 *)(prim + 0xC) = *(u32 *)(src + 0);
    *(u32 *)(prim + 0x14) = *(u32 *)(src + 4);
    *(u16 *)(prim + 0x1C) = *(u16 *)(src + 8);
    *(u16 *)(prim + 0x24) = *(u16 *)(src + 0xC);
    *(u16 *)(prim + 0x16) += *(u16 *)(obj + 0x1E);
    if (obj[0xD] & 1) {
        *(u16 *)(prim + 0xE) = *(u16 *)(obj + 8);
    }
}
