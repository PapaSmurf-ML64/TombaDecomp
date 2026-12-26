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
void Item_Update(Obj *obj) {
#ifndef VERSION_JP
    s32 offset;
#endif

    switch (obj->state) {
    case 0:
        obj->timer2 = 0;
        if (obj->subtype == ITEM_FLOWER_SEEDS && g_EvDeathFruitJuice != 255) {
            obj->state = 3;
            break;
        }
        if (obj->subtype == ITEM_SEAWEED && g_EventFlags[0x57] != 255) {
            obj->state = 3;
            break;
        }
        if (obj->subtype == ITEM_WHAT_THE_THIEF_FORGOT && g_FlagThiefItemCount < 4) {
            break;
        }
        if (obj->subtype == ITEM_BOMB && (!g_EvINeedABomb || g_EvINeedABomb == 255)) {
            obj->state = 3;
            break;
        }
        if (obj->subtype == ITEM_BANANAS && obj->variant == 1 && (g_EvICantSwim != 255 || g_X00BananasFlag)) {
            obj->state = 3;
            break;
        }
        Item_InitFromDesc(obj);
        switch (obj->type) {
        case OBJ_ITEM_DELAYED:
            obj->timer = 60;
            break;
        case OBJ_ITEM_DROPPED:
            obj->animSelect = 1;
            break;
        case OBJ_ITEM_CHEST_DROP:
            obj->active = 4;
            obj->animSelect = 1;
            obj->timer = 30;
            break;
        case OBJ_ITEM_SETTLED:
            obj->animSelect = 0;
            break;
        case OBJ_ITEM_ARC_LAUNCH:
        case OBJ_ITEM_ARC_BONUS:
            obj->velY2 = -0x500;
            obj->timer = 60;
            obj->originY = obj->y.h.i << 16;
            break;
        case OBJ_ITEM_LAUNCH_BOUNCE:
            if (obj->velY) {
                obj->animSelect = 1;
            } else {
                obj->animSelect = 0;
            }
            obj->timer = 30;
            break;
        }
        obj->state++;
        break;
    case 1:
#ifndef VERSION_JP
        offset = 8;
        if (obj->subtype == PICKUP_AP_GEM && obj->variant >= 4) {
            offset = 28;
        }
#endif
        switch (obj->type) {
        case OBJ_ITEM_DELAYED:
        case OBJ_ITEM_CHEST_DROP:
        case OBJ_ITEM_LAUNCH_BOUNCE:
            if (obj->timer && !--obj->timer) {
                obj->active = 1;
            }
            break;
        }
        switch (obj->type) {
        case OBJ_ITEM_DROPPED:
        case OBJ_ITEM_CHEST_DROP:
        case OBJ_ITEM_SETTLED:
        case OBJ_ITEM_LAUNCH_BOUNCE:
            if (obj->onFlaggedCell & 1) {
                obj->onFlaggedCell = 0;
                obj->animSelect = 1;
                obj->velX = g_DirLaunchVelXA[obj->dirFlags][0];
                obj->velY = g_DirLaunchVelYA[obj->dirFlags][0];
            } else if (obj->hitFlag & 1) {
                obj->hitFlag = 0;
                if (obj->velY <= 0x100) {
                    if (obj->type == OBJ_ITEM_SETTLED) {
                        obj->velX = 0;
                        obj->velY = 0;
                    }
                    obj->animSelect = 0;
                    obj->active = 2;
                } else {
                    obj->velY = -obj->velY / 4;
                }
#ifdef VERSION_JP
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
#else
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + offset)) {
#endif
                if (obj->velY <= 0x100) {
                    if (obj->type == OBJ_ITEM_SETTLED) {
                        obj->velX = 0;
                        obj->velY = 0;
                    }
                    obj->animSelect = 0;
                    obj->active = 2;
                } else {
                    obj->velY = -obj->velY / 4;
                }
            } else if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + 8, obj->y.h.i, 0) ||
                       Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i - 8, obj->y.h.i, 1)) {
                obj->velX = -obj->velX;
            }
            if (obj->animSelect) {
                if (obj->type == OBJ_ITEM_LAUNCH_BOUNCE) {
                    Obj_ApplyVelocity(obj);
                    if (obj->velY < 0x800) {
                        obj->velY += 32;
                    }
                    if (obj->y.h.i - (obj->originY >> 16) >= -7) {
                        obj->animSelect = 0;
                        obj->velY = 0;
                    }
                } else {
                    Obj_ApplyVelocity(obj);
                    obj->velY += 32;
                }
            }
            break;
        case OBJ_ITEM_ARC_LAUNCH:
        case OBJ_ITEM_ARC_BONUS:
            obj->originX += obj->velX << 8;
            obj->originY += obj->velY << 8;
            obj->originY += obj->velY2 << 8;
            obj->xRef->w = obj->originX;
            obj->y.w = obj->originY;
            obj->xRef2->w = obj->originZ;
            if (obj->velY2 < 0x800) {
                obj->velY2 += 40;
            }
            if (obj->velY2 > 0) {
                obj->active = 1;
            }
            if (!--obj->timer) {
                obj->state++;
            }
            break;
        }
        if (obj->timer2) {
            obj->timer2--;
        }
        if (Obj_DispatchIfVisible(obj)) {
            Anim_Tick(obj);
        }
        break;
    case 2:
        g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Thin wrapper: Obj_SpawnWithVelocity with mode 0 and zeroed extra args. */
void Obj_SpawnVelMode0(s16 a0, s16 a1, s32 a2) {
    Obj_SpawnWithVelocity(0, a0, a1, a2, 0, 0);
}

/* Thin wrapper: Obj_SpawnWithVelocity with mode 1 and zeroed extra args. */
void Obj_SpawnVelMode1(s16 a0, s16 a1, s32 a2) {
    Obj_SpawnWithVelocity(1, a0, a1, a2, 0, 0);
}

/* Thin wrapper: Obj_SpawnWithVelocity with mode 2. */
void Obj_SpawnVelMode2(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    Obj_SpawnWithVelocity(2, a0, a1, a2, a3, a4);
}

/* Thin wrapper: Obj_SpawnWithVelocity with mode 3. */
void Obj_SpawnVelMode3(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    Obj_SpawnWithVelocity(3, a0, a1, a2, a3, a4);
}

/* Thin wrapper: Obj_SpawnWithVelocity with mode 4. */
void Obj_SpawnVelMode4(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    Obj_SpawnWithVelocity(4, a0, a1, a2, a3, a4);
}

/* Thin wrapper: Obj_SpawnWithVelocity with mode 5 and zeroed extra args. */
void Obj_SpawnVelMode5(s16 a0, s16 a1, s32 a2) {
    Obj_SpawnWithVelocity(5, a0, a1, a2, 0, 0);
}

/* Thin wrapper: Obj_SpawnWithVelocity with mode 8 and zeroed extra args. */
void Obj_SpawnVelMode8(s16 a0, s16 a1, s32 a2) {
    Obj_SpawnWithVelocity(8, a0, a1, a2, 0, 0);
}

extern u8 g_ModeActiveStates[];

/* Spawn at the supplied position and set the launch velocity for the selected mode. */
void Obj_SpawnWithVelocity(mode, type, param, p, vx, vy)
    s32 mode, p;
    s16 type;
    s32 param;
    s16 vx, vy;
{
    /* Save the position, parameter and byte ID separately across allocation. */
    register s16 *src asm("s0") = (s16 *)p;
    register s32 flag asm("s4");
    register u8 id asm("s2") = type;
    Obj *o;
    /* Reuse the two coordinate registers for the difference and scaled velocity. */
    register s32 a asm("v0");
    register s32 b asm("v1");
    register s32 *coord asm("v0");

    flag = param;
    /* Keep the ID copy before allocation and the flag computation after it. */
    do {
        o = (Obj *)Actor_AllocItem();
    } while (0);
    if (!o) {
        return;
    }
    o->active = g_ModeActiveStates[mode];
    a = flag | 128;
    o->variant = a;
    o->type = mode;
    o->subtype = id;
    o->depth = g_ItemDescs[g_ItemDescIds[type]][3];
    o->dirFlags = 0;
    o->xRef->w = (u32)src[1] << 16;
    o->y.w = (u32)src[3] << 16;
    o->xRef2->w = (u32)src[5] << 16;
    o->velX = vx;
    o->velY = vy;

    /* Single-pass blocks finish each velocity store before the next coordinate load. */
    switch (mode) {
    case 5:
        if (!(sp_FadeTarget & 1)) {
            do {
                a = g_PlayerXRef[1];
                b = src[1];
                a -= b;
                b = a * 256;
                b /= 60;
                o->velX = b;
            } while (0);
            a = g_PlayerY;
            b = src[3];
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->velY = b;
            } while (0);
            o->originX = (u32)src[1] << 16;
            o->originY = (u32)src[3] << 16;
            o->originZ = (u32)src[5] << 16;
        } else {
            do {
                a = g_PlayerXRef[1];
                b = src[5];
                a -= b;
                b = a * 256;
                b /= 60;
                o->velX = b;
            } while (0);
            a = g_PlayerY;
            b = src[3];
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->velY = b;
            } while (0);
            o->originZ = (u32)src[1] << 16;
            o->originY = (u32)src[3] << 16;
            o->originX = (u32)src[5] << 16;
        }
        break;
    case 8:
        /* Reuse each coordinate register for its player pointer to preserve reloads. */
        if (!(sp_FadeTarget & 1)) {
            do {
                register s16 *player asm("v1");
                a = src[1];
                player = g_PlayerXRef;
                b = player[1];
                a -= b;
                b = a * 256;
                b /= 60;
                o->velX = b;
            } while (0);
            a = src[3];
            b = g_PlayerY;
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->velY = b;
            } while (0);
            coord = (s32 *)g_PlayerXRef;
            a = *coord;
            o->originX = a;
            a = g_PlayerY32;
            o->originY = a;
            coord = (s32 *)g_PlayerZRef;
            a = *coord;
            o->originZ = a;
        } else {
            do {
                register s16 *player asm("v1");
                a = src[5];
                player = g_PlayerXRef;
                b = player[1];
                a -= b;
                b = a * 256;
                b /= 60;
                o->velX = b;
            } while (0);
            a = src[3];
            b = g_PlayerY;
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->velY = b;
            } while (0);
            coord = (s32 *)g_PlayerXRef;
            a = *coord;
            o->originZ = a;
            a = g_PlayerY32;
            o->originY = a;
            coord = (s32 *)g_PlayerZRef;
            a = *coord;
            o->originX = a;
        }
        break;
    }
}

/* Dispatch to a stage-overlay routine depending on g_Stage (probably current stage/area id). */
void Stage_DispatchItemOverlayA(void) {
    if (g_Stage == 0) {
        x00_FollowLinkedObjFixedOffset();
    } else if (g_Stage == 4) {
        x04_FollowLinkedObjFixedOffset();
    }
}

/* Dispatch to a stage-overlay routine depending on g_Stage (probably current stage/area id). */
void Stage_DispatchItemOverlayB(Obj *parent, s16 *position, s32 variant) {
    if (g_Stage == 0) {
        x00_SpawnEffect7(parent, position, variant);
    } else if (g_Stage == 4) {
        x04_SpawnStageItemEffect(parent, position, variant);
    }
}

extern s16 g_DirLaunchVelXB[][2], g_DirLaunchVelYB[][2];

/* Move and bounce a launched object, then run its type callback or release it. */
void Item_BounceAndCallback(Obj *obj) {
#ifndef VERSION_JP
    s32 offset;
#endif

    switch (obj->state) {
    case 0:
        Item_InitFromDesc(obj);
        obj->timer = 30;
        obj->substate = 0;
        obj->state++;
        break;
    case 1:
#ifndef VERSION_JP
        offset = 8;
        if (obj->subtype == PICKUP_AP_GEM && obj->variant >= 4) {
            offset = 28;
        }
#endif
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        switch (obj->substate) {
        case 0:
            Obj_ApplyVelocity(obj);
            if (obj->velY <= 0x800) {
                obj->velY += 32;
            }
            if (obj->onFlaggedCell & 1) {
                obj->onFlaggedCell = 0;
                obj->velX = g_DirLaunchVelXB[obj->dirFlags][0];
                obj->velY = g_DirLaunchVelYB[obj->dirFlags][0];
            } else if (obj->hitFlag & 1) {
                obj->hitFlag = 0;
                if (obj->velY <= 0x100) {
                    obj->active = 2;
                    obj->substate++;
                } else {
                    obj->velY = -obj->velY / 4;
                }
#ifdef VERSION_JP
            } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
#else
            } else if (obj->velY >= 0 && Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + offset)) {
#endif
                if (obj->velY <= 0x100) {
                    obj->active = 2;
                    obj->substate++;
                } else {
                    obj->velY = -obj->velY / 4;
                }
            }
            if (obj->subtype == 0x94 && g_Area == 3 && obj->y.h.i > -960) {
                obj->y.h.i = -960;
                obj->active = 2;
                obj->substate++;
            }
            break;
        case 1:
            if (obj->onFlaggedCell & 1) {
                obj->onFlaggedCell = 0;
                obj->velX = g_DirLaunchVelXB[obj->dirFlags][0];
                obj->velY = g_DirLaunchVelYB[obj->dirFlags][0];
                obj->substate = 0;
            }
            break;
        }
        Anim_Tick(obj);
        if (obj->timer && !--obj->timer) {
            obj->active = 1;
        }
        break;
    case 2:
#ifndef VERSION_JP
        if (obj->variant & 0x80) {
            AreaFlags_Set(obj->brightness);
            obj->variant &= 0x7F;
        }
#endif
        g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Spawns an object (Actor_AllocItem) of class 4, kind 9 from spawn record src (+1 type, +2 param),
 * placing it at pos (x/z/y halves at +2/+6/+0xA as 16.16) and copying +0x6B from parent. */
void Obj_SpawnClass4Kind9(u8 *src, s16 *pos, s16 a2, s16 a3, u8 *parent) {
    u8 *o = Actor_AllocItem();
    if (o != NULL) {
        o[0] = 4;
        o[2] = OBJ_ITEM_BOUNCE_CALLBACK;
        o[3] = src[1];
        o[0xC] = src[2];
        o[0xF] = g_ItemDescs[g_ItemDescIds[src[1]]][3];
        S16(o, 0x2E) = 0;
        *(s32 *)PTR(o, 0x40) = pos[1] << 16;
        *(s32 *)(o + 0x14) = pos[3] << 16;
        *(s32 *)PTR(o, 0x44) = pos[5] << 16;
        S16(o, 0x80) = a2;
        S16(o, 0x82) = a3;
        o[0x6B] = parent[0x6B];
    }
}

extern s16 g_DirLaunchVelXC[][2], g_DirLaunchVelYC[][2];

/* Handle launch and bounce in phase 1, the type callback in phase 2 and release in phase 3. */
void Item_UpdateLaunchBounce(Obj *obj) {
    switch (obj->state) {
    case 0:
        Item_InitFromDesc(obj);
        obj->active = 4;
        if (obj->velY) {
            obj->animSelect = 1;
        } else {
            obj->animSelect = 0;
        }
        obj->timer = 30;
        obj->state++;
        break;
    case 1:
        if (!Obj_DispatchIfVisible(obj)) {
            break;
        }
        if (obj->timer && !--obj->timer) {
            obj->active = 1;
        }
        if (obj->onFlaggedCell & 1) {
            obj->onFlaggedCell = 0;
            obj->animSelect = 1;
            obj->velX = g_DirLaunchVelXC[obj->dirFlags][0];
            obj->velY = g_DirLaunchVelYC[obj->dirFlags][0];
        } else if (obj->hitFlag & 1) {
            obj->hitFlag = 0;
            if (obj->velY <= 0x100) {
                obj->animSelect = 0;
                obj->active = 2;
            } else {
                obj->velY = -obj->velY / 4;
            }
        } else if (Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, obj->y.h.i + 8)) {
            obj->active = 2;
            if (obj->velY <= 0x100) {
                obj->animSelect = 0;
                obj->active = 2;
            } else {
                obj->velY = -obj->velY / 4;
            }
        }
        if (obj->animSelect) {
            Obj_ApplyVelocity(obj);
            if (obj->velY < 0x800) {
                obj->velY += 32;
            }
            if (obj->y.h.i - (obj->originY >> 16) >= -7) {
                obj->animSelect = 0;
                obj->velY = 0;
            }
        }
        Anim_Tick(obj);
        break;
    case 2:
        g_ItemCollectHandlers[g_ItemHandlerIds[obj->subtype]](obj);
        break;
    case 3:
        Actor_FreeItem(obj);
        break;
    }
}

/* Spawns a child object (class 4, kind 3) of the given type at pos (16.16 from s16 x/z/y at
 * +2/+6/+0xA), saves its initial position words (+0x10..+0x18) into +0x30..+0x38 and links it
 * from parent+0x94. */
void Obj_SpawnFromParentWithPos(parent, type, param, pos, a4, a5) u8 *parent; s16 type; s16 param; s16 *pos; u16 a4; u16 a5; {

    u8 *o = Actor_AllocItem();
    if (o != NULL) {
        o[0] = 4;
        o[2] = OBJ_ITEM_CHEST_DROP;
        o[3] = type;
        o[0xC] = param | 0x80;
        o[0xF] = g_ItemDescs[g_ItemDescIds[type]][3];
        S16(o, 0x2E) = 0;
        *(s32 *)PTR(o, 0x40) = pos[1] << 16;
        *(s32 *)(o + 0x14) = pos[3] << 16;
        *(s32 *)PTR(o, 0x44) = pos[5] << 16;
        *(Vec3W *)(o + 0x30) = *(Vec3W *)(o + 0x10);
        S16(o, 0x80) = a4;
        S16(o, 0x82) = a5;
        PTR(parent, 0x94) = o;
    }
}

/* Dispatch to a stage-overlay routine depending on g_Stage (probably current stage/area id). */
void Stage_DispatchItemOverlayC(void) {
    if (g_Stage == 0) {
        x00_StartOscSpriteItem7E();
    } else if (g_Stage == 4) {
        x04_StartOscSpriteItem7E();
    } else if (g_Stage == 10) {
        x10_ExternU8D800b07d6D();
    } else if (g_Stage == 13) {
        x13_SetUpItemSubtypeUpdate();
    }
}

/* Find the collision strip for the horizontal coordinate in the selected table. */
u8 *Coll_FindStripForX(x, table)
    s16 x;
    u8 table;
{
    /* Keep the table base and sign-extension temporaries in their retail registers. */
    register u8 *base __asm__("$5") = g_CollAttrTables[table];
    register u32 shifted __asm__("$4") = (u32)x << 16;
    register s32 column __asm__("$2") = (s32)shifted >> 16;
    register u16 offset __asm__("$3");
    register u16 *entry __asm__("$2");

    offset = *(u16 *)(base + 8);
    base += offset;
    if (column < 0) {
        column += 7;
    }
    column >>= 3;
    entry = (u16 *)base + column;
    offset = *(volatile u16 *)entry;
    return offset + base;
}

typedef struct {
    s16 x, z;
} StripOrigin;

extern u8 *sp_CollisionMaps[];
extern StripOrigin g_DefaultStripOrigin, g_AreaStripOrigins[];
extern StripOrigin *g_StageStripOrigins[], *g_DefaultStripTable;
extern u8 *g_StageStripLimits[];
extern u16 g_StripClutTable[];

/* Select a collision strip by stage, area and depth, then locate the X column. */
s32 Coll_SelectStrip(x, z)
    s16 x, z;
{
    StripOrigin *origin;
    /* Keep the table base in the origin register across the area selections. */
    register StripOrigin *table __asm__("$6");
    u8 *base;
    s16 row;
    s16 column;
    /* Reuse the limits pointer register for its byte to preserve the row load order. */
    register u8 limit __asm__("$3");
    register u8 *limits __asm__("$3");

    if ((s16)x < g_CamBoundMinX - 170 || (s16)x > g_CamBoundMaxX + 170 ||
        (*(s32 *)&g_Stage != 14 && (s16)x < 0)) {
        return (s32)g_StripClutTable;
    }
    if (!g_Stage && g_Area != 3) {
        if ((s16)z > 270) {
            base = sp_CollisionMaps[0];
            z -= 270;
        } else {
            base = sp_CollisionMaps[1];
        }
        table = g_StageStripOrigins[g_Stage];
        origin = table + g_Area;
    } else if ((g_Stage == 4 || g_Stage == 12) && g_Area < 4) {
        base = sp_CollisionMaps[sp_FadeTarget & 1];
        origin = &g_AreaStripOrigins[g_Area];
    } else if (g_Stage == 3 && (g_Area == 1 || g_Area == 5)) {
        if (g_PlayerZRef[1] < 0) {
            base = sp_CollisionMaps[1];
            origin = &g_DefaultStripOrigin;
            z += 90;
        } else {
            base = sp_CollisionMaps[0];
            table = g_DefaultStripTable;
            origin = table + g_Area;
        }
    } else {
        base = sp_CollisionMaps[0];
        table = g_StageStripOrigins[g_Stage];
        origin = table + g_Area;
    }
    if (sp_FadeTarget & 1) {
        row = (origin->z - (s16)z) / 90;
    } else {
        row = ((s16)z - origin->z) / 90;
    }
    limits = g_StageStripLimits[g_Stage];
    limit = limits[g_Area];
    if (row > limit) {
        row = limit;
    }
    if (row < 0) {
        row = 0;
    }
    base += *(u16 *)(row * 2 + base + 8);
    column = ((s16)x - origin->x) / 8;
    if (column < 0) {
        column = 0;
    }
    return (s32)(base + *(u16 *)((u32)base + (column << 1)));
}

/* Probably reads floor/terrain attribute bits from sp_GroundAttr and caches a type code (1..3) in obj+0xA1; returns 0 if flags 0x3000 set. */
u8 Coll_CacheTerrainType(u8 *a0) {
    u16 v = sp_GroundAttr;
    s32 idx = (v >> 5) & 0xF;
    if (!(v & 0x3000)) {
        switch (idx) {
        case 14:
            a0[0xA1] = 2;
            break;
        case 13:
            a0[0xA1] = 3;
            break;
        case 15:
            a0[0xA1] = 1;
            break;
        }
        return a0[0xA1];
    }
    return 0;
}

/* Probe right, left and center for a terrain type and cache it on the object. */
s32 Coll_ProbeThreePoints(arg, offset)
    Obj *arg;
    s16 offset;
{
    Obj *obj = arg;
    obj->pad9F[2] = 0;
    if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i + 8, offset + (obj->y.h.i + obj->boxHalfH))) {
        s32 type;
        u16 v = sp_GroundAttr;
        s32 idx = (v >> 5) & 0xF;
        if (!(v & 0x3000)) {
            switch (idx) {
            case 14:
                obj->pad9F[2] = 2;
                break;
            case 13:
                obj->pad9F[2] = 3;
                break;
            case 15:
                obj->pad9F[2] = 1;
                break;
            }
            type = obj->pad9F[2];
        } else {
            type = 0;
        }
        if (type) {
            return 1;
        }
    }
    if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i - 8, offset + (obj->y.h.i + obj->boxHalfH))) {
        s32 type;
        u16 v = sp_GroundAttr;
        s32 idx = (v >> 5) & 0xF;
        if (!(v & 0x3000)) {
            switch (idx) {
            case 14:
                obj->pad9F[2] = 2;
                break;
            case 13:
                obj->pad9F[2] = 3;
                break;
            case 15:
                obj->pad9F[2] = 1;
                break;
            }
            type = obj->pad9F[2];
        } else {
            type = 0;
        }
        if (type) {
            return 1;
        }
    }
    if (Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
        s32 type;
        u16 v = sp_GroundAttr;
        s32 idx = (v >> 5) & 0xF;
        if (!(v & 0x3000)) {
            switch (idx) {
            case 14:
                obj->pad9F[2] = 2;
                break;
            case 13:
                obj->pad9F[2] = 3;
                break;
            case 15:
                obj->pad9F[2] = 1;
                break;
            }
            type = obj->pad9F[2];
        } else {
            type = 0;
        }
        if (type) {
            return 1;
        }
    }
    return 0;
}

/* Probe the side facing away from the camera center, then the opposite side. */
s16 Coll_ProbeAwayFromCam(Obj *obj) {
    s16 distance, first, second, other, hit;
    s32 initial;
    /* Load a0 before saving the side for each group of probes. */
    register u8 *target asm("a0");
    s32 side;
    s16 near, far;
    u8 unused[8]; /* Preserve the original frame size. */
    s32 height;
    /* Preserve both offsets in v1 until each gets its own limit. */
    register s16 size asm("v1");

    if (obj->throwAngle || obj->active == 5) {
        return 0;
    }
    distance = obj->xRef->h.i - sp_CameraX;
    if (!distance) {
        if (!(obj->dirFlags & 1)) {
            first = 8;
            second = -8;
            initial = 0;
            other = 1;
        } else {
            first = -8;
            second = 8;
            initial = 1;
            other = 0;
        }
    } else if (distance >= 0) {
        first = 8;
        second = -8;
        initial = 0;
        other = 1;
    } else {
        first = -8;
        second = 8;
        initial = 1;
        other = 0;
    }
    height = obj->boxHalfH;
    size = height;
    near = size;
    if (height >= 8) {
        near = 8;
    }
    far = size;
    if (height >= 14) {
        far = 14;
    }
    target = (u8 *)obj;
    side = initial;
    hit = Coll_ProbeCeiling(target, obj->xRef->h.i + first, obj->y.h.i - near, initial);
    if (hit) {
        if (side == (obj->dirFlags & 1)) {
            if (!side) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
        }
    } else {
        hit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + first, obj->y.h.i + far, side);
        if (hit) {
            if (side == (obj->dirFlags & 1)) {
                if (!side) {
                    obj->ceilingHitSide = 2;
                } else {
                    obj->ceilingHitSide = 3;
                }
            }
        } else {
            hit = Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + first, obj->y.h.i + near, side);
            if (hit) {
                if (side == (obj->dirFlags & 1)) {
                    if (!side) {
                        obj->ceilingHitSide = 2;
                    } else {
                        obj->ceilingHitSide = 3;
                    }
                }
            }
        }
    }
    target = (u8 *)obj;
    side = other;
    if (Coll_ProbeCeiling(target, obj->xRef->h.i + second, obj->y.h.i + far, side)) {
        if (side == (obj->dirFlags & 1)) {
            if (!side) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
        }
    } else if (Coll_ProbeCeiling((u8 *)obj, obj->xRef->h.i + second, obj->y.h.i + near, side)) {
        if (side == (obj->dirFlags & 1)) {
            if (!side) {
                obj->ceilingHitSide = 2;
            } else {
                obj->ceilingHitSide = 3;
            }
        }
    }
    return hit;
}

s16 Coll_ProbeSurfaceBelow();

/* Clamp the vertical position or probe for collisions on both sides above the object. */
s32 Coll_ClampOrProbeCeiling(Obj *obj) {
    /* Keep the original pointer available for the clamp and first probe. */
    Obj *saved = obj;
    s16 y = obj->y.h.i;
    s16 limit = g_CamBoundMinY;
    s16 hit;

#ifdef VERSION_EU
    if (y < limit - 144) {
        obj->y.h.i = limit - 144;
        return 1;
    }
#else
    if (y < limit - 136) {
        obj->y.h.i = limit - 136;
        return 1;
    }
#endif
    hit = Coll_ProbeSurfaceBelow((u8 *)obj, (s16)(obj->xRef->h.i + 4), (s16)(y - 21));
    if (hit) {
        return hit;
    }
    hit = Coll_ProbeSurfaceBelow((u8 *)saved, (s16)(saved->xRef->h.i - 4), (s16)(saved->y.h.i - 21));
    if (hit) {
        return hit;
    }
    return 0;
}

extern u8 sp_GroundHitThisFrame;

/* Apply the current slope and terrain attributes to the grounded object. */
void Coll_ApplyGroundSlope(Obj *obj) {
    u8 unused[8]; /* Preserve the original stack frame. */
    s16 slope;
    /* Preserve the terrain flags in a1 and the unshifted type in a3. */
    register u32 flags __asm__("$5");
    s32 type;
    register s32 kind __asm__("$7");
    s32 high;
    u16 surface;

    slope = sp_GroundSlope;
    if (slope < 0) {
        slope = -slope;
    }
    if (slope > 8) {
        slope = 8;
    }
    if (sp_GroundSlope < 0) {
        slope = -slope;
    }
    obj->hitFlag = 1;
#ifdef VERSION_JP
    flags = sp_GroundAttr;
    surface = sp_GroundSurface;
    obj->slopeAngle = slope;
    sp_GroundHitThisFrame = 1;
#else
    surface = sp_GroundSurface;
    sp_GroundHitThisFrame = 1;
    obj->pad9F[1] = 0;
    obj->groundAttr = 0;
    flags = sp_GroundAttr;
    obj->slopeAngle = slope;
#endif
    *(u16 *)obj->padAE = surface;
    high = flags >> 15;
    type = (flags >> 5) & 15;
    kind = type;
    if (!(flags & 0x3000)) {
        switch (type) {
        case 0:
            obj->groundAttr = 0;
            break;
        case 1:
            obj->groundAttr = 2;
            break;
        case 2:
            obj->groundAttr = 16;
            break;
        case 3:
            obj->groundAttr = 32;
            break;
        }
        {
            u32 merged = high | obj->groundAttr;
            obj->groundAttr = merged;
        }
    } else {
        /* Isolate the two switch inputs in v0 and v1 to preserve both sources. */
        register s32 special __asm__("$2") = flags & 0x2000;
        if (special) {
            switch ((s32)((u32)type >> 2)) {
            case 0:
                obj->pad9F[1] = 2;
                break;
            case 1:
                obj->pad9F[1] = 1;
                break;
            case 2:
                obj->pad9F[1] = 3;
                break;
            }
        }
        if (sp_GroundAttr & 0x1000) {
            register s32 low __asm__("$3") = kind & 3;
            switch (low) {
            case 0:
                obj->pad9F[1] |= 0x10;
                break;
            case 1:
                obj->pad9F[1] |= 0x20;
                break;
            case 2:
                obj->pad9F[1] |= 0x30;
                break;
            case 3:
                obj->pad9F[1] |= 0x40;
                break;
            }
        }
    }
}

/* Try the center and both sides, then apply the ground attributes on a hit. */
s16 Coll_ProbeGroundThreePoints(Obj *obj, s32 yOffset, s32 keepY) {
    s16 *bounds = g_CommonAnimBounds[((s16 *)obj->anim)[1]];
    s16 first, second, hit;
    s32 mode = keepY;
    s32 offset = yOffset;

    /* Keep the motion selector in v1 so the saved mode precedes the offset. */
    register u32 airborne asm("v1");

    obj->boxHalfW = *bounds++;
    obj->boxW = *bounds++;
    obj->boxHalfH = *bounds++;
    airborne = obj->groundState;
    obj->boxH = *bounds++;
    obj->hitFlag = 0;
    obj->slopeAngle = 0;
#ifdef VERSION_JP
    obj->groundAttr = 0;
    obj->pad9F[1] = 0;
#else
    obj->pad9F[1] = 0;
    obj->groundAttr = 0;
#endif
    if (airborne) {
        if (obj->velX2 >= 0) {
            first = 8;
            second = -8;
        } else {
            first = -8;
            second = 8;
        }
    } else {
        if (obj->velX >= 0) {
            first = 8;
            second = -8;
        } else {
            first = -8;
            second = 8;
        }
    }
    hit = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i, offset + (obj->y.h.i + obj->boxHalfH));
    if (!hit) {
        hit = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i + first, offset + (obj->y.h.i + obj->boxHalfH));
        if (!hit) {
            hit = Coll_ProbeSideA((u8 *)obj, obj->xRef->h.i + second, offset + (obj->y.h.i + obj->boxHalfH));
            if (!hit) {
                return 0;
            }
        }
    }
    if (!mode) {
        obj->y.h.i += offset;
    }
    Coll_ApplyGroundSlope(obj);
    return hit;
}

extern s16 sp_GroundTopY;
extern s16 g_CollSurfaceY, g_CollSurfaceDelta, g_CollRecordCount, g_CollRecordTop;
extern s16 g_CollRecordSpan, g_CollSlopeCellX, g_CollRecordFlags, g_CollSlopeMode;
extern s16 g_CollSlopeStart, g_CollSlopeWidth;
extern u16 g_CollRecordAttr;

/* Adjust object Y by the first accepted ground span's distance from the probe. */
s16 Coll_SnapToGround(p, x, probe)
    void *p;
    s16 x;
    s32 probe;
{
    /* Keep the object across the scan, leaving the next registers for the loop invariants. */
    register Obj *obj __asm__("$9") = p;
    s16 y = probe;
    s32 seen;
    /* Reuse the packed range register for the margin and keep delta live through both tests. */
    register s32 margin __asm__("$3");
    s16 top;
    /* Load the surface separately from the signed difference. */
    register u16 surface __asm__("$2");
    register s16 delta __asm__("$7");

    g_CollRecordCount = *sp_CollRecords++;
    if (g_CollRecordCount) {
        seen = 0;
        do {
            g_CollRecordCount--;
            g_CollRecordAttr = *sp_CollRecords++;
            if (g_CollRecordAttr & 0x10) {
                sp_CollRecords += 3;
                continue;
            }
            if (!(g_CollRecordAttr & 1)) {
                sp_CollRecords += 3;
                seen++;
                continue;
            }
            g_CollRecordTop = *sp_CollRecords++;
            g_CollRecordSpan = *sp_CollRecords++;
            g_CollRecordFlags = *sp_CollRecords++;
            if (seen) {
                if (g_CollRecordSpan > 0) {
                    if (y > g_CollRecordTop + g_CollRecordSpan + 32) {
                        return 0;
                    }
                } else if (y > g_CollRecordTop + 32) {
                    break;
                }
            }
            seen++;
            top = g_CollRecordTop;
            if (!g_CollRecordSpan) {
                g_CollSurfaceY = top;
            } else {
                g_CollSlopeStart = g_CollRecordFlags & 15;
                g_CollSlopeWidth = (g_CollRecordFlags >> 4) & 15;
                if (!g_CollSlopeWidth) {
                    if (g_CollRecordSpan > 0) {
                        g_CollSurfaceY = top;
                    } else {
                        g_CollSurfaceY = top + g_CollRecordSpan;
                    }
                } else {
                    g_CollSlopeCellX = x & 7;
                    g_CollSurfaceY = top + g_CollRecordSpan * (g_CollSlopeCellX - g_CollSlopeStart) / g_CollSlopeWidth;
                }
            }
            surface = g_CollSurfaceY;
            delta = surface - y;
            g_CollSurfaceDelta = delta;
            g_CollSlopeMode = g_CollRecordFlags >> 8;
            if (g_CollSlopeMode == 1) {
                margin = g_CollRecordFlags & 15;
                g_CollSlopeStart = margin;
                margin = (x & 7) - margin + 16;
                g_CollSlopeCellX = x & 7;
                if (-delta >= margin || delta > 0) {
                    continue;
                }
            } else if (g_CollSlopeMode == 2) {
                margin = g_CollRecordFlags & 15;
                g_CollSlopeWidth = (g_CollRecordFlags >> 4) & 15;
                g_CollSlopeStart = margin;
                margin = margin + g_CollSlopeWidth - (x & 7) + 16;
                g_CollSlopeCellX = x & 7;
                if (-delta >= margin || delta > 0) {
                    continue;
                }
            } else {
                goto checkHeight;
            }
accept:
            obj->y.h.i += delta;
            obj->y.h.frac = 0;
            sp_GroundSlope = g_CollRecordSpan;
            sp_GroundTopY = g_CollRecordTop;
            sp_GroundAttr = g_CollRecordAttr;
            sp_GroundSurface = (g_CollRecordAttr & 0xE00) >> 9;
            return 1;
checkHeight:
            if (delta <= 0) {
                goto accept;
            }
        } while (g_CollRecordCount);
    }
    return 0;
}

/* Look up collision height at (x, a2) for obj (stores lookup in sp_CollRecords) and run a probe routine; returns its s16 result. */
s16 Coll_ProbeSideA(u8 *a0, s16 a1, s16 a2) {
    sp_CollRecords = (u16 *)Coll_SelectStrip(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return Coll_SnapToGround(a0, a1, a2);
}

/* Resolve side contact with sloped spans and retry in neighbouring strips. */
s32 Coll_ResolveSlopedSideA(p, x, y, mode)
    void *p;
    s16 x;
    s16 y;
    s32 mode;
{
    s16 count;
    /* Keep mode in s6 and the pending side result in s0 to match prologue saves. */
    register s32 m asm("s6") = mode;
    register s32 result asm("s0");
    s16 retries;
    s32 dir;
    s32 py;
    u16 flags, top, packed;
    s16 height;
    s32 h;
    s16 dy;
    s32 lo, width;
    s16 delta;
    s8 col;

    if (!(count = (s16)*sp_CollRecords++)) {
        return 0;
    }
    retries = 0;
    result = 0;
    py = y;
    dir = mode & 1;
    while (count) {
loop_top:
        flags = *sp_CollRecords++;
        count--;
        if (!(flags & 12)) {
            sp_CollRecords += 3;
            continue;
        }
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        packed = *sp_CollRecords++;
        h = height;
        if (!h) {
            continue;
        }
        dy = y - top;
        if (h < 0) {
            if (dy < h) {
                continue;
            }
            if (dy > 0) {
                return result;
            }
        } else {
            if (dy > h) {
                break;
            }
            if (dy < 0) {
                continue;
            }
        }
        width = (packed >> 4) & 15;
        lo = packed & 15;
        col = x & 7;
        delta = col - lo - width * (py - (s16)top) / height;
        if (flags & 16) {
            if (!dir && (flags & 4)) {
                x -= col + 1;
                ((Obj *)p)->xRef->h.i -= col + 1;
                result = 1;
            } else if (flags & 8) {
                x += 8 - col;
                ((Obj *)p)->xRef->h.i += 8 - col;
                result = 2;
            }
            sp_GroundSurface = (flags & 0xE00) >> 9;
            retries++;
            if (retries >= 8) {
                break;
            }
            {
                /* Keep the masked table byte in v1/a1 and the column offset in v1 so the strip pointer lands in v0. */
                register u32 tbl asm("v1") = m & 0xFF00;
                if (tbl != 0xFF00) {
                    register u32 keep asm("a1") = tbl;
                    u8 *base = g_CollAttrTables[(u8)keep];
                    u16 *offp;
                    register u32 off asm("v1");
                    register u16 *res asm("v0");
                    base += *(u16 *)(base + 8);
                    offp = (u16 *)base + (x / 8);
                    off = *offp;
                    res = (u16 *)(base + off);
                    sp_CollRecords = res;
                } else {
                    sp_CollRecords = (u16 *)Coll_SelectStrip(x, ((Obj *)p)->xRef2->h.i);
                }
            }
            if ((count = (s16)*sp_CollRecords++)) {
                goto loop_top;
            }
            break;
        } else {
            if (!dir) {
                if (flags & 4) {
                    if (delta >= 0) {
                        sp_GroundSurface = (flags & 0xE00) >> 9;
                        sp_GroundAttr = flags;
                        ((Obj *)p)->xRef->h.i -= delta;
                        return 1;
                    }
                    return result;
                }
            } else {
                if (flags & 8) {
                    if (delta <= 0) {
                        sp_GroundSurface = (flags & 0xE00) >> 9;
                        sp_GroundAttr = flags;
                        ((Obj *)p)->xRef->h.i -= delta;
                        return 2;
                    }
                    return result;
                }
            }
        }
    }
    return result;
}

/* Look up collision height at (x, a2) for obj (stores lookup in sp_CollRecords) and run a probe routine; returns its s16 result. */
s16 Coll_ProbeCeiling(u8 *a0, s16 a1, s16 a2, s32 a3) {
    sp_CollRecords = (u16 *)Coll_SelectStrip(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return Coll_ResolveSlopedSideA(a0, a1, a2, (s16)((a3 & 1) | 0xFF00));
}

/* Raise the object to the first blocking span above the probe. */
s16 Coll_SnapToCeiling(p, x, y)
    void *p;
    s16 x;
    s16 y;
{
    Obj *obj = p;
    /* Keep the count in t0 and reuse the probe Y register for span width. */
    register s16 count asm("t0");
    register s16 width asm("a2");
    s16 top, height, lo, column, surface, delta;
    /* Reuse v0 for the cursor, packed dimensions and shifted count test. */
    register u32 packed asm("v0");
    u16 flags;
    register s32 test asm("v0");

    u8 unused[8]; /* Preserve the eight-byte stack frame. */

    {
        register u16 *pos asm("v0") = sp_CollRecords;

        sp_CollRecords = pos + 1;
        test = (s16)*pos;
    }
    count = test;
    if (!test) {
        return 0;
    }
    do {
        count--;
        flags = *sp_CollRecords++;
        if (!(flags & 2)) {
            sp_CollRecords += 3;
            goto skip;
        }
        if (flags & 16) {
            sp_CollRecords += 3;
            goto skip;
        }
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        packed = *sp_CollRecords++;
        lo = packed & 15;
        packed >>= 4;
        width = packed & 15;
        test = (u32)count << 16;
        if (!width) {
            continue;
        }
        if (y < top - 16) {
            goto skip;
        }
        column = (u8)x & 7;
        if (column < lo || column > lo + width) {
            goto skip;
        }
        if (!height) {
            surface = top;
        } else {
            surface = top + height * ((x - lo) % width) / width;
        }
        delta = surface - y;
        if (delta > 0) {
            obj->y.h.i += delta;
            obj->y.h.frac = 0;
            sp_GroundSlope = height;
            sp_GroundTopY = top;
            sp_GroundAttr = flags;
            return 1;
        }
skip:
        test = (u32)count << 16;
    } while (test);
    {
        /* A separate halfword result keeps the zero assignment after the count test. */
        register s16 empty asm("v0") = 0;

        return empty;
    }
}

/* Look up collision height at (x, a2) for obj (stores lookup in sp_CollRecords) and run a probe routine; returns its s16 result. */
s16 Coll_ProbeSurfaceBelow(a0, a1, a2)
    u8 *a0;
    s16 a1;
    s16 a2;
{
    sp_CollRecords = (u16 *)Coll_SelectStrip(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return Coll_SnapToCeiling(a0, a1, a2);
}

/* Accept a surface at or below the probe height. */
s32 Coll_AcceptSurfaceBelow(s32 x, s32 y) {
    s16 height, lo, width, column;
    u16 top, packed;
    /* Reuse a0 for the surface after the last use of x. */
    register s32 surface asm("a0") = x;

    top = *sp_CollRecords++;
    if ((u16)(y - top + 16) > 32) {
        sp_CollRecords += 2;
        return 0;
    }
    height = *sp_CollRecords++;
    if (!height) {
        sp_CollRecords++;
        surface = top;
    } else {
        /* Keep the shifted x coordinate and the slope offset in v0
         * so sign extension leaves a0 available for the result. */
        register s32 offset asm("v0");
        s32 localX;

        packed = *sp_CollRecords++;
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (!width) {
            return 0;
        }
        offset = (u32)surface << 16;
        localX = offset >> 16;
        column = localX % 8;
        if (column < lo || column > lo + width) {
            return 0;
        }
        offset = height * ((localX - lo) % width) / width;
        surface = top + offset;
    }
    {
        /* Extend the surface in v0 before extending the probe. */
        register s32 level asm("v0") = (s16)surface;
        s32 probe = (s16)y;
        return level - probe <= 0;
    }
}

/* Check the point against the left edge of the sloped span. */
s32 Coll_TestSlopeLeftEdge(x, y) s16 x; s16 y; {
    s16 top, height, lo, width, column, gap, delta;
    u16 packed;

    top = *sp_CollRecords++;
    height = *sp_CollRecords++;
    packed = *sp_CollRecords++;
    lo = packed & 15;
    width = (packed >> 4) & 15;
    if (!height) {
        return 0;
    }
    if (y > top + 16) {
        return 0;
    }
    if ((u16)(y - top - height - 1) > -height) {
        return 0;
    }
    column = x & 7;
    gap = 0;
    if (column < lo) {
        return 0;
    }
    if (column > lo + width) {
        gap = column - (lo + width);
        column = lo + width;
    }
    delta = gap + (column - lo - width * (y - top) / height);
    return delta >= 0;
}

/* Check the point against the right edge of the sloped span. */
s32 Coll_TestSlopeRightEdge(x, y) s16 x; s16 y; {
    s16 top, height, lo, width, column, gap, delta;
    u16 packed;

    top = *sp_CollRecords++;
    height = *sp_CollRecords++;
    packed = *sp_CollRecords++;
    lo = packed & 15;
    width = (packed >> 4) & 15;
    if (!height) {
        return 0;
    }
    if (y > top + 16) {
        return 0;
    }
    if ((u16)(y - top - height - 1) > -height) {
        return 0;
    }
    column = x & 7;
    gap = 0;
    if (column > lo + width) {
        return 0;
    }
    if (column < lo) {
        gap = lo - column;
        column = lo;
    }
    delta = column - lo - width * (y - top) / height - gap;
    return delta <= 0;
}

/* Accept a surface at or above the probe height. */
s32 Coll_AcceptSurfaceAbove(s32 x, s32 y) {
    s16 height, lo, width, column;
    u16 top, packed;
    /* Reuse a0 for the surface after the last use of x. */
    register s32 surface asm("a0") = x;

    top = *sp_CollRecords++;
    if ((u16)(y - top + 16) > 32) {
        sp_CollRecords += 2;
        return 0;
    }
    height = *sp_CollRecords++;
    if (!height) {
        sp_CollRecords++;
        surface = top;
    } else {
        /* Keep the shifted x coordinate and the slope offset in v0
         * so sign extension leaves a0 available for the result. */
        register s32 offset asm("v0");
        s32 localX;

        packed = *sp_CollRecords++;
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (!width) {
            return 0;
        }
        offset = (u32)surface << 16;
        localX = offset >> 16;
        column = localX % 8;
        if (column < lo || column > lo + width) {
            return 0;
        }
        offset = height * ((localX - lo) % width) / width;
        surface = top + offset;
    }
    {
        /* Extend the surface in v0 before extending the probe. */
        register s32 level asm("v0") = (s16)surface;
        s32 probe = (s16)y;
        return level - probe >= 0;
    }
}

/* Check whether the point lies inside the next descending span. */
s32 Coll_TestNextDescendingSpan(x, y) s16 x; s16 y; {
    u16 h, w, top;
    s16 lo, hi, bot;
    top = *sp_CollRecords++;
    h = *sp_CollRecords++;
    w = *sp_CollRecords++;
    lo = w & 0xF;
    hi = (w >> 4) & 0xF;
    bot = top + h;
    if ((s16)top >= y && y >= bot) {
        x = x % 8;
        if (x < lo || lo + hi < x) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* The two vertical span tests receive sign-extended coordinates. */

/* Test each active collision record and cache the first matching attributes. */
s16 Coll_CacheMatchingRecord(void *obj, s32 x, s32 y) {
    s16 count;
    u16 flags;
    /* Share a0 between the point test and the four directional results. */
    register s32 hit __asm__("$4");

    count = *sp_CollRecords++;
    if (!count) {
        return 0;
    }
    do {
        flags = *sp_CollRecords++;
        count--;
        if (!(flags & 0x1F)) {
            sp_CollRecords += 3;
            continue;
        }
        hit = 0;
        if (flags & 0x10) {
            sp_GroundSurface = (flags & 0xE00) >> 9;
            {
                s32 inside;
                u16 h, w, top;
                s16 lo, hi, bot;
                top = *sp_CollRecords++;
                h = *sp_CollRecords++;
                w = *sp_CollRecords++;
                lo = w & 0xF;
                hi = (w >> 4) & 0xF;
                bot = top + h;
                if ((s16)top >= (s16)y && (s16)y >= bot) {
                    s16 column = (s16)x % 8;
                    if (column < lo || column > lo + hi) {
                        inside = 0;
                    } else {
                        inside = 1;
                    }
                } else {
                    inside = 0;
                }
                hit = inside;
            }
        } else {
            sp_GroundSurface = (flags & 0xE00) >> 9;
            switch (flags & 15) {
            case 1:
                hit = Coll_AcceptSurfaceBelow((s16)x, (s16)y);
                break;
            case 2:
                hit = Coll_AcceptSurfaceAbove((s16)x, (s16)y);
                break;
            case 4:
                hit = Coll_TestSlopeLeftEdge((s16)x, (s16)y);
                break;
            case 8:
                hit = Coll_TestSlopeRightEdge((s16)x, (s16)y);
                break;
            }
        }
        if (hit) {
            sp_GroundAttr = flags;
            return 1;
        }
    } while (count);
    return 0;
}

/* Look up collision height at (x, a2) for obj (stores lookup in sp_CollRecords) and run a probe routine; returns its s16 result. */
s16 Coll_ProbeSideB(u8 *a0, s16 a1, s16 a2) {
    sp_CollRecords = (u16 *)Coll_SelectStrip(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return Coll_CacheMatchingRecord(a0, a1, a2);
}

/* Classify side contact and cache the terrain type. */
s16 Coll_ClassifySideContact(Obj *obj, s16 x, s16 y) {
    u8 unused[8]; /* Preserve the original frame size. */
    /* Load the depth pointer into v1 so X can pass through v0. */
    register Fix32 *depth asm("v1") = obj->xRef2;
    /* Keep the remaining count in t2 across the slope division. */
    register s16 count asm("t2");
    s16 top, height, lo, width, delta, gap;
    u16 flags, packed;
    s32 seen;
    s32 column;
    /* Keep the signed height in a1 for the downward span check. */
    register s32 h asm("a1");
    s32 test;
    s32 py;
    /* Keep the low half of Y in s2 for the wrapping subtraction. */
    register s16 probe asm("s2");

    sp_CollRecords = (u16 *)Coll_SelectStrip(x, depth->h.i);
    probe = y;
    test = (s16)*sp_CollRecords++;
    count = test;
    if (!test) {
        return 0;
    }
    seen = 0;
    py = y;
    do {
        count--;
        flags = *sp_CollRecords++;
        if (!(flags & 12)) {
            sp_CollRecords += 3;
            seen++;
            goto skip;
        }
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        packed = *sp_CollRecords++;
        if (!height) {
            goto skip;
        }
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (seen && py > top + 16) {
            break;
        }
        seen++;
        h = height;
        delta = probe - top;
        if (h < 0) {
            /* Reserve v0 for the comparison so delta stays in a0. */
            register s32 below asm("v0") = delta < h;
            if (below) {
                goto skip;
            }
            if (delta > 0) {
                return 0;
            }
        } else {
            if (delta > height) {
                break;
            }
            /* Form the loop test here to fill the negative-delta branch delay slot. */
            test = (u32)count << 16;
            if (delta < 0) {
                goto check;
            }
        }
        sp_GroundSurface = (flags & 0xE00) >> 9;
        if (flags & 16) {
            if (flags & 4) {
                return 1;
            }
            return (flags & 8) ? 2 : 0;
        }
        /* The byte cast lets GCC move the column mask outside the loop. */
        column = (u8)x & 7;
        gap = column - lo - width * (py - top) / height;
        if (flags & 4) {
            return gap >= 0;
        }
        if (flags & 8) {
            return gap <= 0 ? 2 : 0;
        }
skip:
        test = (u32)count << 16;
check:;
    } while (test);
    return 0;
}

/* Classify side contact while skipping flagged edges. */
s16 Coll_ClassifySideSkipFlagged(Obj *obj, s16 x, s16 y) {
    u8 unused[8]; /* Preserve the original frame size. */
    /* Load the depth pointer into v1 so X can pass through v0. */
    register Fix32 *depth asm("v1") = obj->xRef2;
    /* Keep the remaining count in t2 across the slope division. */
    register s16 count asm("t2");
    s16 top, height, lo, width, delta, gap;
    u16 flags, packed;
    s32 seen;
    s32 column;
    /* Keep the signed height in a1 for the downward span check. */
    register s32 h asm("a1");
    s32 test;
    s32 py;
    /* Keep the low half of Y in s2 for the wrapping subtraction. */
    register s16 probe asm("s2");

    sp_CollRecords = (u16 *)Coll_SelectStrip(x, depth->h.i);
    probe = y;
    test = (s16)*sp_CollRecords++;
    count = test;
    if (!test) {
        return 0;
    }
    seen = 0;
    py = y;
    do {
        count--;
        flags = *sp_CollRecords++;
        if (!(flags & 12) || (flags & 16)) {
            sp_CollRecords += 3;
            seen++;
            goto skip;
        }
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        packed = *sp_CollRecords++;
        if (!height) {
            goto skip;
        }
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (seen && py > top + 16) {
            break;
        }
        seen++;
        h = height;
        delta = probe - top;
        if (h < 0) {
            /* Reserve v0 for the comparison so delta stays in a0. */
            register s32 below asm("v0") = delta < h;
            if (below) {
                goto skip;
            }
            if (delta > 0) {
                return 0;
            }
        } else {
            if (delta > height) {
                break;
            }
            /* Form the loop test here to fill the negative-delta branch delay slot. */
            test = (u32)count << 16;
            if (delta < 0) {
                goto check;
            }
        }
        if (flags & 16) {
            if (flags & 4) {
                return 1;
            }
            return (flags & 8) ? 2 : 0;
        }
        /* The byte cast lets GCC move the column mask outside the loop. */
        column = (u8)x & 7;
        gap = column - lo - width * (py - top) / height;
        if (flags & 4) {
            return gap >= 0;
        }
        if (flags & 8) {
            return gap <= 0 ? 2 : 0;
        }
skip:
        test = (u32)count << 16;
check:;
    } while (test);
    return 0;
}

extern s16 sp_CollHitY;

/* Resolve side collisions with sloped spans and follow adjacent terrain strips. */
s16 Coll_ResolveSlopedSideB(p, xArg, yArg, modeArg)
    void *p;
    s32 xArg;
    s16 yArg;
    s32 modeArg;
{
    u16 savedY;
    u16 startX;
    s32 x;
    s16 count;
    s16 retries;
    u16 flags, packed;
    u32 top;
    u16 height;
    s32 h;
    s32 lo;
    s32 width;
    s16 dy;
    s32 col;
    /* Keep the adjusted column in s3 and share s1 between retries and the post-call delta. */
    register s32 col2 asm("s3");
    register s32 delta asm("s1");

    x = xArg;
    {
        /* Copy modeArg into v1 before the count branch so g_CollAttrTables indexing stays in v0/v1. */
        register s32 m asm("v1") = modeArg;
        savedY = yArg;
        if ((count = (s16)*sp_CollRecords++)) {
            s32 savedMode;
            u8 **savedTable;
            retries = 0;
            {
                register s32 mv asm("v0") = (s16)modeArg;
                savedMode = mv;
            }
            {
                register u32 idx asm("v0") = m & 0xFF;
                register u8 **base asm("v1") = g_CollAttrTables;
                register u8 **tbl asm("v0") = (u8 **)((u8 *)base + (idx << 2));
                startX = x;
                savedTable = tbl;
            }
            while (count) {
loop_top:
                flags = *sp_CollRecords++;
                top = *sp_CollRecords++;
                height = *sp_CollRecords++;
                packed = *sp_CollRecords++;
                h = (s16)height;
                count--;
                if (!h) {
                    continue;
                }
                lo = packed & 15;
                width = (packed >> 4) & 15;
                dy = savedY - top;
                if (h < 0) {
                    if (dy < h) {
                        continue;
                    }
                    if (dy > 0) {
                        return 0;
                    }
                } else {
                    if (dy > h) {
                        break;
                    }
                    if (dy < 0) {
                        continue;
                    }
                }
                col = x & 7;
                col2 = col;
                if (((Obj *)p)->dirFlags & 1) {
                    if ((flags & 0x18) == 0x18) {
                        /* Keep the horizontal step in v0 and next X in a0 across the retry check. */
                        register s32 step asm("v0") = lo + width - col;
                        register s32 nx asm("a0") = x + step;
                        retries++;
                        x = nx;
                        if (retries >= 8) {
                            break;
                        }
                        {
                            s32 rm = savedMode;
                            if (rm != -1) {
                                /* Shift nx into v0 to fill the mode-check delay slot and keep base/off/entry in a1/v1/v0. */
                                register s32 nx16 asm("v0") = (u32)nx << 16;
                                u8 **tp = savedTable;
                                register u8 *base asm("a1") = *tp;
                                register u32 off asm("v1") = *(u16 *)(base + 8);
                                register u16 *entry asm("v0");
                                base += off;
                                entry = (u16 *)base + ((nx16 >> 16) / 8);
                                off = *entry;
                                entry = (u16 *)(base + off);
                                sp_CollRecords = entry;
                            } else {
                                sp_CollRecords = (u16 *)Coll_SelectStrip((s16)nx, ((Obj *)p)->xRef2->h.i);
                            }
                        }
                        if ((count = (s16)*sp_CollRecords++)) {
                            goto loop_top;
                        }
                        break;
                    } else if ((flags & 0x4008) == 0x4008) {
                        /* Load width into a0 before the range check so it stays ready for Math_Atan2. */
                        register s32 w asm("a0") = width;
                        if (lo + w < col) {
                            continue;
                        }
                        {
                            /* Keep the signed Y difference and resulting delta in v1 and top/col-lo in v0. */
                            register s32 ydiff asm("v1") = (s16)savedY;
                            register s32 t asm("v0") = (s16)top;
                            s32 q;
                            register s32 cl asm("v0");
                            register s32 d asm("v1");
                            ydiff -= t;
                            q = w * ydiff / (s16)height;
                            cl = col - lo;
                            d = cl - q;
                            delta = d;
                            if ((s16)d > 0) {
                                break;
                            }
                            x -= d;
                        }
                        {
                            s16 ang = Math_Atan2(w, (s16)height);
                            sp_CollHitY = ang;
                            if (ang < 64) {
                                sp_CollHitY = ang + 192;
                            } else if (ang > 192) {
                                sp_CollHitY = ang - 192;
                            }
                        }
                        {
                            Fix32 *pos = ((Obj *)p)->xRef;
                            s16 diff = startX - x;
                            pos->h.i -= diff;
                        }
                        col2 -= delta;
                        if (packed & 0xFF00) {
                            u16 dz;
                            if ((s16)height <= 0) {
                                u16 t = savedY - top;
                                dz = t - height;
                            } else {
                                dz = savedY - top;
                            }
                            if (dz >= 9) {
                                return 1;
                            }
                            ((Obj *)p)->y.h.i -= dz;
                            if (width) {
                                if ((s16)height <= 0) {
                                    ((Obj *)p)->xRef->h.i += lo + width - col2;
                                } else {
                                    /* Keep pos in v0 and lo-col2 in a0 to match the shared positive-height tail. */
                                    register Fix32 *pos asm("v0") = ((Obj *)p)->xRef;
                                    register s32 adj asm("a0") = lo - col2;
                                    pos->h.i += adj;
                                }
                            }
                            return 2;
                        }
                        return 1;
                    }
                } else {
                    if ((flags & 0x14) == 0x14) {
                        /* Keep the left-step next X in v1 across the retry check. */
                        register s32 nx asm("v1") = x - 1;
                        nx -= col - lo;
                        retries++;
                        x = nx;
                        if (retries >= 8) {
                            break;
                        }
                        {
                            s32 rm = savedMode;
                            if (rm != -1) {
                                /* Keep base/off/entry in a2/a1/v0 on the left retry so it stays distinct from the right retry. */
                                register s32 nx16 asm("v0") = (u32)nx << 16;
                                u8 **tp = savedTable;
                                register u8 *base asm("a2") = *tp;
                                register u32 off asm("a1") = *(u16 *)(base + 8);
                                register u16 *entry asm("v0");
                                base += off;
                                entry = (u16 *)base + ((nx16 >> 16) / 8);
                                off = *entry;
                                entry = (u16 *)(base + off);
                                sp_CollRecords = entry;
                            } else {
                                register s32 argX asm("a0") = (u32)nx << 16;
                                sp_CollRecords = (u16 *)Coll_SelectStrip(argX >> 16, ((Obj *)p)->xRef2->h.i);
                            }
                        }
                        if ((count = (s16)*sp_CollRecords++)) {
                            goto loop_top;
                        }
                        break;
                    } else if ((flags & 0x4004) == 0x4004) {
                        register s32 w asm("a0");
                        if (col < lo) {
                            continue;
                        }
                        /* Copy width into a0 after the range check so it precedes the savedY reload. */
                        w = width;
                        {
                            register s32 ydiff asm("v1") = (s16)savedY;
                            register s32 t asm("v0") = (s16)top;
                            s32 q;
                            register s32 cl asm("v0");
                            register s32 d asm("v1");
                            ydiff -= t;
                            q = w * ydiff / (s16)height;
                            cl = col - lo;
                            d = cl - q;
                            delta = d;
                            if ((s16)d < 0) {
                                break;
                            }
                            x -= d;
                        }
                        {
                            s16 ang = Math_Atan2(w, (s16)height);
                            sp_CollHitY = ang;
                            if (ang < 64) {
                                sp_CollHitY = ang + 192;
                            } else if (ang > 192) {
                                sp_CollHitY = ang - 192;
                            }
                        }
                        {
                            Fix32 *pos = ((Obj *)p)->xRef;
                            s16 diff = startX - x;
                            pos->h.i -= diff;
                        }
                        col2 -= delta;
                        if (packed & 0xFF00) {
                            u16 dz;
                            if ((s16)height <= 0) {
                                u16 t = savedY - top;
                                dz = t - height;
                            } else {
                                dz = savedY - top;
                            }
                            if (dz >= 9) {
                                return 1;
                            }
                            ((Obj *)p)->y.h.i -= dz;
                            if (width) {
                                if ((s16)height <= 0) {
                                    ((Obj *)p)->xRef->h.i += lo + width - col2;
                                } else {
                                    register Fix32 *pos asm("v0") = ((Obj *)p)->xRef;
                                    register s32 adj asm("a0") = lo - col2;
                                    pos->h.i += adj;
                                }
                            }
                            return 2;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* Look up collision height at (x, a2) for obj (stores lookup in sp_CollRecords) and run a probe routine; returns its s16 result. */
s16 Coll_ProbeFloor(u8 *a0, s16 a1, s16 a2) {
    sp_CollRecords = (u16 *)Coll_SelectStrip(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return Coll_ResolveSlopedSideB(a0, a1, a2, -1);
}

/* Report contact with a sloped span and store its adjusted direction. */
s32 Coll_ReportSlopedContact(Obj *obj, s32 x, s32 y) {
    s32 count, test;
    u8 unused[8]; /* Preserve the original stack frame. */
    u16 flags, packed;
    s16 top, height, width, delta;

    sp_CollRecords = (u16 *)Coll_SelectStrip((s16)x, obj->xRef2->h.i);
    test = (s16)*sp_CollRecords++;
    count = test;
    goto check;
    do {
        flags = *sp_CollRecords++;
        count--;
        if (!(flags & 0x4000)) {
            sp_CollRecords += 3;
            goto next;
        }
        if (flags & 0x10) {
            sp_CollRecords += 3;
            goto next;
        }
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        packed = *sp_CollRecords++;
        if (!height) {
            goto next;
        }
        width = (packed >> 4) & 15;
        delta = y - top - height;
        if ((u16)(delta - 1) > -height) {
            if (delta > 0) {
                return 0;
            }
        } else {
            sp_CollHitY = Math_Atan2(width, height);
            if (sp_CollHitY < 64) {
                sp_CollHitY += 192;
            } else if (sp_CollHitY > 192) {
                sp_CollHitY -= 192;
            }
            top += 8;
            if ((u16)(y - top - height - 1) > -height) {
                return 2;
            }
            return 1;
        }
next:
        test = (u32)count << 16;
check:
        ;
    } while (test != 0);
    return 0;
}

/* Record the first ground span with a surface at or below the probe. */
s16 Coll_RecordFirstGroundSpan(obj, x, y)
    Obj *obj;
    s32 x;
    s16 y;
{
    s16 count, top, height, lo, width, column;
    /* Keep the interpolated surface in a2, reusing v0 for the quotient
       and then the signed difference from the probe. */
    register s16 surface __asm__("$6");
    s32 seen;
    register s16 delta __asm__("$2");
    u16 flags, packed;
    u8 unused[8]; /* Preserve the original frame size. */

    sp_CollRecords = (u16 *)Coll_SelectStrip((s16)x, obj->xRef2->h.i);
    count = *sp_CollRecords++;
    if (!count) {
        return 0;
    }
    seen = 0;
    do {
        flags = *sp_CollRecords++;
        count--;
        if (flags & 0x10) {
            sp_CollRecords += 3;
            continue;
        }
        if (!(flags & 1)) {
            sp_CollRecords += 3;
            seen++;
            continue;
        }
        top = *sp_CollRecords++;
        if (seen && y > top + 16) {
            return 0;
        }
        height = *sp_CollRecords++;
        seen++;
        if (!height) {
            sp_CollRecords++;
            surface = top;
        } else {
            packed = *sp_CollRecords++;
            lo = packed & 15;
            width = (packed >> 4) & 15;
            if (!width) {
                continue;
            }
            column = (s16)x % 8;
            if (column < lo || lo + width < column) {
                continue;
            }
            {
                register s32 offset __asm__("$2") = height * (((s16)x - lo) % width) / width;
                surface = top + offset;
            }
        }
        delta = surface - y;
        if (delta <= 0) {
            sp_GroundSlope = height;
            sp_GroundTopY = top;
            sp_GroundAttr = flags;
            sp_GroundSurface = (flags & 0xE00) >> 9;
            return 1;
        }
    } while (count);
    return 0;
}

/* Test for a flat or sloped blocking surface at or above the probe. */
s16 Coll_TestBlocking(obj, x, y)
    Obj *obj;
    s32 x;
    s16 y;
{
    s16 count, height, lo, width, column;
    /* Copy the signed top from v0 into t0 before the range test. */
    register s16 top __asm__("$8");
    /* Keep the interpolated surface in a2, reusing v0 for the quotient
       and then the signed difference from the probe. */
    register s16 surface __asm__("$6");
    register s16 delta __asm__("$2");
    u16 flags, packed;
    u8 unused[16]; /* Preserve the original frame size. */

    sp_CollRecords = (u16 *)Coll_SelectStrip((s16)x, obj->xRef2->h.i);
    count = *sp_CollRecords++;
    if (!count) {
        return 0;
    }
    do {
        flags = *sp_CollRecords++;
        count--;
        if (!(flags & 2)) {
            sp_CollRecords += 3;
            continue;
        }
        if (flags & 0x10) {
            sp_CollRecords += 3;
            continue;
        }
        {
            register s32 level __asm__("$2") = (s16)*sp_CollRecords++;
            top = level;
            if (y < level - 16) {
                break;
            }
        }
        height = *sp_CollRecords++;
        if (!height) {
            sp_CollRecords++;
            surface = top;
        } else {
            packed = *sp_CollRecords++;
            lo = packed & 15;
            width = (packed >> 4) & 15;
            if (!width) {
                continue;
            }
            column = (s16)x % 8;
            if (column < lo || lo + width < column) {
                continue;
            }
            {
                register s32 offset __asm__("$2") = height * (((s16)x - lo) % width) / width;
                surface = top + offset;
            }
        }
        delta = surface - y;
        if (delta >= 0) {
            return 1;
        }
    } while (count);
    return 0;
}

/* Check the vertical collision spans at the given position. */
s32 Coll_CheckVerticalSpansA(s32 x, s32 y, s32 z) {
    s32 count, test;
    /* Keep the classification in the return register on all exits. */
    register s32 result __asm__("$2");
    u8 unused[8]; /* Preserve the original stack frame. */
    u16 flags;
    s16 top;
    s16 height;
    s16 delta;

    sp_CollRecords = (u16 *)Coll_SelectStrip((s16)x, (s16)z);
    /* Test the signed record count directly on entry. */
    test = (s16)*sp_CollRecords++;
    count = test;
    goto check;
    do {
        flags = *sp_CollRecords++;
        count--;
        if (!(flags & 0x4000)) {
            sp_CollRecords += 3;
            goto next;
        }
        if (!(flags & 0x10)) {
            sp_CollRecords += 3;
            goto next;
        }
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        sp_CollRecords++;
        delta = y - top - height;
        if ((u16)(delta - 1) > -height) {
            if (delta > 0) {
                result = 0;
                goto done;
            }
        } else {
            top += 8;
            if ((u16)(y - top - height - 1) > -height) {
                result = 2;
                goto done;
            }
            result = 1;
            goto done;
        }
next:
        /* Later checks use only the remaining count's low halfword. */
        test = (u32)count << 16;
check:
        ;
    } while (test != 0);
    result = 0;
done:
    return result;
}

/* Second entry point for the same span classification. */
s32 Coll_CheckVerticalSpansB(s32 x, s32 y, s32 z) {
    s32 count, test;
    /* Keep the classification in the return register on all exits. */
    register s32 result __asm__("$2");
    u8 unused[8]; /* Preserve the original stack frame. */
    u16 flags;
    s16 top;
    s16 height;
    s16 delta;

    sp_CollRecords = (u16 *)Coll_SelectStrip((s16)x, (s16)z);
    /* Test the signed record count directly on entry. */
    test = (s16)*sp_CollRecords++;
    count = test;
    goto check;
    do {
        flags = *sp_CollRecords++;
        count--;
        if (!(flags & 0x4000)) {
            sp_CollRecords += 3;
            goto next;
        }
        if (!(flags & 0x10)) {
            sp_CollRecords += 3;
            goto next;
        }
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        sp_CollRecords++;
        delta = y - top - height;
        if ((u16)(delta - 1) > -height) {
            if (delta > 0) {
                result = 0;
                goto done;
            }
        } else {
            top += 8;
            if ((u16)(y - top - height - 1) > -height) {
                result = 2;
                goto done;
            }
            result = 1;
            goto done;
        }
next:
        /* Later checks use only the remaining count's low halfword. */
        test = (u32)count << 16;
check:
        ;
    } while (test != 0);
    result = 0;
done:
    return result;
}

#ifdef VERSION_JP
/* Probe column records below the object and flag special surface type 13. */
s32 Coll_ProbeSpecialSurfaceJp(Obj *obj) {
    s32 unused;
    s16 count;

    sp_CollRecords = (u16 *)Coll_SelectStrip(obj->xRef->h.i, obj->xRef2->h.i);
    count = *sp_CollRecords++;
    if (!count) {
        return 0;
    }
    do {
        /* Keep height in a0 so flags takes a1 inside the loop body. */
        u16 flags;
        s16 top;
        register s16 height asm("a0");

        count--;
        flags = *sp_CollRecords++;
        top = *sp_CollRecords++;
        height = *sp_CollRecords++;
        sp_CollRecords++;
        if ((s16)(top + height - obj->y.h.i) <= 0) {
            sp_GroundSurface = (flags & 0xE00) >> 9;
            sp_GroundSlope = height;
            sp_GroundTopY = top;
            sp_GroundAttr = flags;
            if (((flags >> 5) & 0xF) == 13) {
                obj->pad9F[2] = 2;
                return 1;
            }
            return 0;
        }
    } while (count);
    return 0;
}
#endif

