#include "common.h"

Obj *x09_SpawnChildSignedOffsetTbl(Obj *parent, s32 index);

/* Map the object's subtype to a child offset entry. */
void x09_MapObjsSubtypeChildOffset(Obj *obj) {
    switch (obj->subtype) {
    case 1: x09_SpawnChildSignedOffsetTbl(obj, 0); break;
    case 2: x09_SpawnChildSignedOffsetTbl(obj, 1); break;
    case 5: x09_SpawnChildSignedOffsetTbl(obj, 2); break;
    case 6: x09_SpawnChildSignedOffsetTbl(obj, 3); break;
    case 7: x09_SpawnChildSignedOffsetTbl(obj, 4); break;
    case 8: x09_SpawnChildSignedOffsetTbl(obj, 5); break;
    case 9: x09_SpawnChildSignedOffsetTbl(obj, 6); break;
    }
}

typedef struct {
    u8 subtype;
    s8 x;
    s8 y;
    s8 z;
} X09SpawnOffset;

extern X09SpawnOffset x09_spawnOffsets[];

/* Spawn a child at the signed offset selected by the table index. */
Obj *x09_SpawnChildSignedOffsetTbl(Obj *parent, s32 index) {
    Obj *child = Actor_AllocEnemy();
    u8 subtype;

    if (child == NULL) {
        return NULL;
    }
    child->active = 1;
    child->unk1D = 0;
    child->type = OBJ_ENEMY_X09_RESPAWN_ENEMY;
    subtype = x09_spawnOffsets[index].subtype;
    child->variant = 0;
    child->drawMode = 0;
    child->dirFlags = 1;
    child->depth = 0;
    child->subtype = subtype;
    child->originX = x09_spawnOffsets[index].x;
    child->originY = x09_spawnOffsets[index].y;
    child->originZ = x09_spawnOffsets[index].z;
    child->x.w = child->originX * 65536 + parent->x.w;
    child->y.w = child->originY * 65536 + parent->y.w;
    child->z.w = child->originZ * 65536 + parent->z.w;
    child->parent = parent;
    child->child = NULL;
    return child;
}

extern s8 g_PlayerFrameToPose[];
#ifdef VERSION_JP
extern u8 D_jp_80011B68[][4];
#define D_80011FBC D_jp_80011B68
#else
extern u8 D_80011FBC[][4];
#endif
extern void *x09_spawnAnimA;

/* Attach to the player at the offset of its current animation frame; release on the listed events. */
void x09_AttachPlayerOffsetAnimFrame(Obj *obj) {
    u8 *entry;
    s16 angle; /* Also counts the matching events in substate 0. */
    s16 dx;

    obj->inView = g_Player.inView;
    switch (obj->substate2) {
    case 0:
        angle = 0;
        if (g_ItemUseActive) {
            switch (g_ActiveItemId) {
            case 5:
            case 7:
#ifndef VERSION_JP
            case 0xE:
#endif
            case 0x7C:
            case 0x97:
            case 0x98:
                angle++;
                break;
            }
        }
        if (angle) {
            obj->state = 3;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        entry = D_80011FBC[g_PlayerFrameToPose[*(u16 *)g_Player.anim]];
        if (g_TearJarEquipped == 0) {
            obj->state = 3;
            break;
        }
        obj->anim = x09_spawnAnimA;
        if (obj->dirFlags & 1) {
            s16 back = (u32)g_Player.rot + 128 - (s8)entry[2];

            angle = (u8)back;
        } else {
            s16 forward = (s8)entry[2] + (u32)g_Player.rot;

            angle = (u8)forward;
        }
        dx = Math_CosScale(angle, (s8)entry[3]);
        angle = Math_SinScale(angle, (s8)entry[3]);
        obj->inView = g_Player.inView;
        obj->dirFlags = g_Player.dirFlags & 1;
        obj->xRef->h.i = g_Player.xRef->h.i + dx;
        obj->y.h.i = g_Player.y.h.i + angle;
        obj->xRef2->h.i = g_Player.xRef2->h.i;
        obj->rot = g_Player.rot;
        obj->depth = g_Player.depth + entry[1];
        obj->dispatchList |= 0x80;
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        entry = D_80011FBC[g_PlayerFrameToPose[*(u16 *)g_Player.anim]];
        if (obj->dirFlags & 1) {
            s16 back = (u32)g_Player.rot + 128 - (s8)entry[2];

            angle = (u8)back;
        } else {
            s16 forward = (s8)entry[2] + (u32)g_Player.rot;

            angle = (u8)forward;
        }
        obj->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(angle, (s8)entry[3]);
        obj->y.h.i = g_Player.y.h.i + Math_SinScale(angle, (s8)entry[3]);
        obj->xRef2->h.i = g_Player.xRef2->h.i;
        obj->rot = g_Player.rot;
        obj->depth = g_Player.depth + entry[1];
        Sound_PlayGetChannel(9);
        obj->state = 3;
        Inventory_Remove(12, 1);
        Inventory_Add(13, 1, 1);
        Audio_InvalidateAndRestart(0x28, 1);
        obj->substate2 = 3;
        break;
    }
}

/* Copy the player position and set the velocity for a 20-tick move. */
void x09_CopyPlayerPosSetVel(Obj *obj) {
    s32 unused[4]; /* Preserve the original stack frame. */
    s32 dx, dy;
    s32 ticks; /* Keep the second division in a register. */

    if (obj->substate2 == 0) {
        obj->inView = g_Player.inView;
        obj->dirFlags = g_Player.dirFlags & 1;
        obj->anim = x09_spawnAnimA;
        obj->xRef->h.i = g_Player.xRef->h.i;
        obj->y.h.i = g_Player.y.h.i;
        obj->xRef2->h.i = g_Player.xRef2->h.i;
        /* The original reloads the timer for the first division. */
        *(volatile s16 *)&obj->timer = 20;
        dy = (-0x6C00 - (obj->y.h.i * 256)) / obj->timer;
        obj->rot = 0;
        obj->originX = 32;
        obj->originY = -960;
        dx = 0x79B00 - (obj->xRef->h.i * 256);
        ticks = 20;
        dx /= ticks;
        obj->dispatchList |= 0x80;
        obj->velY2 = dy;
        obj->velX2 = dx;
        obj->depth = g_Player.depth - 1;
        obj->substate2++;
    }
}

/* Follow the player or start moving away while active. */
void x09_FollowPlayerStartMove(Obj *obj) {
    if (obj->inView) {
        switch (obj->substate) {
        case 0:
            break;
        case 1:
            x09_AttachPlayerOffsetAnimFrame(obj);
            break;
        case 2:
            {
                s32 unused[4]; /* Preserve the original stack frame. */
                s32 dx, dy;
                s32 ticks; /* Keep the second division in a register. */

                if (obj->substate2 == 0) {
                    obj->inView = g_Player.inView;
                    obj->dirFlags = g_Player.dirFlags & 1;
                    obj->anim = x09_spawnAnimA;
                    obj->xRef->h.i = g_Player.xRef->h.i;
                    obj->y.h.i = g_Player.y.h.i;
                    obj->xRef2->h.i = g_Player.xRef2->h.i;
                    /* The original reloads the timer for the first division. */
                    *(volatile s16 *)&obj->timer = 20;
                    dy = (-0x6C00 - (obj->y.h.i * 256)) / obj->timer;
                    obj->rot = 0;
                    obj->originX = 32;
                    obj->originY = -960;
                    dx = 0x79B00 - (obj->xRef->h.i * 256);
                    ticks = 20;
                    dx /= ticks;
                    obj->dispatchList |= 0x80;
                    obj->velY2 = dy;
                    obj->velX2 = dx;
                    obj->depth = g_Player.depth - 1;
                    obj->substate2++;
                }
            }
            break;
        }
    }
}

extern u16 x09_spawnBoxHalfW[], x09_spawnBoxW[], x09_spawnBoxHalfH[], x09_spawnBoxH[], x09_spawnTpage[];
extern s16 x09_spawnTexSlot[];
extern void **x09_spawnAnimPtrs[];

/* Initialize a subtype sprite and run its active and release states. */
void x09_InitSubtypeSpriteRunRelease(Obj *obj) {
    s32 state = obj->state;

    switch (state) {
    case 0:
        obj->boxHalfW = x09_spawnBoxHalfW[obj->subtype * 8];
        obj->boxW = x09_spawnBoxW[obj->subtype * 8];
        obj->boxHalfH = x09_spawnBoxHalfH[obj->subtype * 8];
        obj->boxH = x09_spawnBoxH[obj->subtype * 8];
        obj->tpage = x09_spawnTpage[obj->subtype * 8];
        obj->model = sp_TexSlots[x09_spawnTexSlot[obj->subtype * 8]];
        obj->anim = *x09_spawnAnimPtrs[obj->subtype * 4];
        obj->rot = 0;
        obj->renderFlags = 0;
        obj->dispatchList |= 0x80;
        obj->drawMode = 2;
        Anim_ReloadCountdown(obj);
        obj->state = 1;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        x09_FollowPlayerStartMove(obj);
        break;
    case 2:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->substate = 1;
            break;
        case 1:
            Anim_Tick(obj);
            break;
        case 2:
            obj->substate = 5;
            obj->substate2 = 0;
            break;
        case 3:
            obj->state = 3;
            break;
        }
        break;
    case 3:
        g_TearJarEquipped = 0;
        Actor_FreeProp(obj);
        break;
    }
}

extern void *x09_spawnVariantAnimsA[], *x09_spawnVariantAnimsB[];

/* Animate a rotating sprite or place it on a circle around its parent. */
void x09_AnimRotSpritePlaceOn(Obj *obj) {
    Obj *parent;
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->state++;
        obj->substate = 0;
        obj->substate2 = 0;
        obj->rotX = 0;
        obj->rotY = 0;
        obj->rot = 0;
        obj->tpage = 6;
        obj->drawMode = 2;
        obj->renderFlags = 1;
        obj->hitFlag = 0;
        obj->clut = GetClut(128, 511);
        switch (obj->subtype & 1) {
        case 0:
            obj->anim = x09_spawnVariantAnimsA[obj->variant];
            obj->active = 2;
            break;
        case 1:
            obj->anim = x09_spawnVariantAnimsB[obj->variant];
            obj->boxHalfW = 32;
            obj->boxW = 64;
            obj->boxHalfH = 0;
            obj->boxH = 32;
            obj->active = 1;
            break;
        }
        obj->model = sp_TexSlots[3];
        Anim_ReloadCountdown(obj);
        break;
    case 1:
        switch (obj->subtype & 1) {
        case 0:
            obj->velX2 += 2;
            obj->velX = Math_SinTableScale((u8)obj->velX2, 4096);
            obj->rot = (obj->velX >> 8) & 0xFFF;
            break;
        case 1:
            parent = obj->parent;
            obj->xRef->h.i = parent->xRef->h.i - Math_SinTableScale((u8)parent->rot, 76);
            obj->y.h.i = parent->y.h.i + Math_CosScale2((u8)parent->rot, 76);
            obj->rot = parent->rot;
            break;
        }
        Anim_Tick(obj);
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}
