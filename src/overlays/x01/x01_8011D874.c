#include "common.h"

extern s16 g_WaveHeightTable[];

#ifdef VERSION_JP
typedef struct {
    s16 pad0[11];
    s16 topLeft;
    s16 pad18[3];
    s16 topRight;
    s16 pad20;
    s16 flag;
    s16 pad24;
    s16 bottomLeft;
    s16 pad28[3];
    s16 bottomRight;
    s16 pad30[2];
} StripQuad;
#else
typedef struct {
    s16 pad0[5];
    s16 topLeft;
    s16 padC[3];
    s16 topRight;
    s16 pad14[3];
    s16 bottomLeft;
    s16 pad1C[3];
    s16 bottomRight;
    s16 pad24[2];
} StripQuad;
#endif

void x01_SpreadHeightStripJoinAdj(Obj *obj);

/* Bend the strip at the contact point and damp the oscillation after impact. */
void x01_BendStripContactPtDamp(Obj *obj, s16 offset) {
    /* Reuse a3 for the header and first quad to keep one advancing pointer. */
    register s32 *header asm("a3") = *(s32 **)((u8 *)obj + 0xA0);
    register StripQuad *base asm("a3");
    StripQuad *quad;
    s16 count, velocity;
    u8 *flags;
    s16 *playerY;
    s16 height, bottom;

    header++;
    count = *header++;
    base = (StripQuad *)header;
    if (offset < 3 || offset >= count) {
        return;
    }
    if (sp_CamPosX > 1200 && obj->scriptControl) {
#ifdef VERSION_JP
        StripQuad *p = base;

        obj->scriptControl = 0;
        obj->substate = 0;
        do {
            p->topLeft = 0;
            p->topRight = 0;
            p->bottomLeft = 5;
            p->bottomRight = 5;
            p->flag = 0;
            p++;
            base++;
        } while (--count);
#else
        flags = &obj->actionFlag;
        obj->scriptControl = 0;
        obj->substate = 0;
        /* Only the flag pointer advances. The loop resets the first quad each time. */
        do {
            base->topLeft = 0;
            base->topRight = 0;
            base->bottomLeft = 5;
            base->bottomRight = 5;
            *flags++ = 0;
        } while (--count);
#endif
    }
    quad = base + offset;
    obj->onFlaggedCell = 0;
    playerY = &g_PlayerY;
    bottom = *playerY + g_PlayerBoxHalfH;
    height = obj->y.h.i + quad->topLeft;
    if ((u16)(bottom - height) < 25 && g_PlayerGroundState != 1) {
        *playerY = height - g_PlayerBoxHalfH;
        *(s16 *)&g_PlayerY32 = 0;
        g_PlayerVelY2 = 0;
        g_PlayerHitFlag = 1;
        obj->onFlaggedCell = 1;
        obj->brightness = offset;
    }
    switch (obj->substate) {
    case 0:
        if (!obj->onFlaggedCell) {
            break;
        }
        velocity = (s16)g_PlayerMoveSpeed >> 8;
        if (!velocity) {
            break;
        }
        if (velocity > 0) {
            if (velocity < 2) {
                obj->velY = 256;
            } else if (velocity < 3) {
                obj->velY = 512;
            } else {
                obj->velY = 640;
            }
        } else if (velocity >= -1) {
            obj->velY = 256;
        } else if (velocity >= -2) {
            obj->velY = 384;
        } else if (velocity >= -3) {
            obj->velY = 512;
        } else {
            obj->velY = 640;
        }
        if (offset < (count >> 1)) {
            obj->originY = offset * (obj->velY >> 8);
        } else {
            obj->originY = (count - offset) * (obj->velY >> 8);
        }
        obj->scriptControl = 1;
        obj->substate++;
        /* fall through */
    case 1:
        quad = base + obj->brightness;
#ifdef VERSION_JP
        switch (quad->flag) {
        case 0:
            quad->topLeft += obj->velY >> 8;
            quad->topRight += obj->velY >> 8;
            quad->bottomLeft += obj->velY >> 8;
            quad->bottomRight += obj->velY >> 8;
            break;
        case 1:
            quad->flag = 0;
            quad->topLeft = quad->topRight;
            quad->bottomLeft = quad->bottomRight;
            break;
        case 2:
            quad->flag = 0;
            quad->topRight = quad->topLeft;
            quad->bottomRight = quad->bottomLeft;
            break;
        }
#else
        flags = &obj->actionFlag;
        flags += obj->brightness;
        switch (*flags) {
        case 0:
            quad->topLeft += obj->velY >> 8;
            quad->topRight += obj->velY >> 8;
            quad->bottomLeft += obj->velY >> 8;
            quad->bottomRight += obj->velY >> 8;
            break;
        case 1:
            quad->topLeft = quad->topRight;
            quad->bottomLeft = quad->bottomRight;
            *flags = 0;
            break;
        case 2:
            quad->topRight = quad->topLeft;
            quad->bottomRight = quad->bottomLeft;
            *flags = 0;
            break;
        }
#endif
        if (quad->topLeft >= obj->originY) {
            obj->substate++;
        }
        if (!g_PlayerGroundState) {
            g_PlayerY = obj->y.h.i + quad->topLeft - g_PlayerBoxHalfH;
        }
        break;
    case 2:
        /* Finish the four height updates before reading the player state. */
        do {
            quad = base + obj->brightness;
            quad->topLeft -= obj->velY >> 8;
            quad->topRight -= obj->velY >> 8;
            quad->bottomLeft -= obj->velY >> 8;
            quad->bottomRight -= obj->velY >> 8;
        } while (0);
        if (!g_PlayerGroundState) {
            g_PlayerY -= obj->velY >> 8;
        }
        if (quad->topLeft <= 0) {
            obj->substate++;
        }
        break;
    case 3:
        if (obj->onFlaggedCell) {
            if (g_PlayerMoveSpeed >> 8) {
                obj->substate = 0;
            } else {
                obj->substate++;
            }
        }
        if (g_PlayerGroundState) {
            obj->substate = 8;
        }
        break;
    case 4:
        offset = obj->brightness;
        obj->velY -= 64;
        if (!(obj->velY >> 8)) {
            obj->substate = 7;
        } else {
            if (offset < (count >> 1)) {
                obj->originY = offset * (obj->velY >> 8);
            } else {
                obj->originY = (count - offset) * (obj->velY >> 8);
            }
            obj->substate++;
        }
        /* fall through */
    case 5:
        quad = base + obj->brightness;
        quad->topLeft += obj->velY >> 8;
        quad->topRight += obj->velY >> 8;
        quad->bottomLeft += obj->velY >> 8;
        quad->bottomRight += obj->velY >> 8;
        if (quad->topLeft >= obj->originY) {
            obj->substate++;
        }
        if (g_PlayerGroundState) {
            obj->substate += 4;
        } else {
            g_PlayerY += obj->velY >> 8;
        }
        if (g_PlayerMoveSpeed >> 8) {
            obj->substate = 0;
        }
        break;
    case 6:
        quad = base + obj->brightness;
        quad->topLeft -= obj->velY >> 8;
        quad->topRight -= obj->velY >> 8;
        quad->bottomLeft -= obj->velY >> 8;
        quad->bottomRight -= obj->velY >> 8;
        if (quad->topLeft <= 0) {
            obj->substate -= 2;
        }
        if (g_PlayerGroundState) {
            obj->substate += 4;
        } else {
            g_PlayerY -= obj->velY >> 8;
        }
        if (g_PlayerMoveSpeed >> 8) {
            obj->substate = 0;
        }
        break;
    case 7:
        if (g_PlayerMoveSpeed >> 8) {
            obj->substate = 0;
        }
        if (g_PlayerGroundState) {
            obj->substate = 11;
        }
        break;
    case 8:
        offset = obj->brightness;
        obj->velY -= 64;
        if (!(obj->velY >> 8)) {
            obj->substate = 11;
        } else {
            if (offset < (count >> 1)) {
                obj->originY = offset * (obj->velY >> 8);
            } else {
                obj->originY = (count - offset) * (obj->velY >> 8);
            }
            obj->substate++;
        }
        /* fall through */
    case 9:
        quad = base + obj->brightness;
        quad->topLeft += obj->velY >> 8;
        quad->topRight += obj->velY >> 8;
        quad->bottomLeft += obj->velY >> 8;
        quad->bottomRight += obj->velY >> 8;
        if (quad->topLeft >= obj->originY) {
            obj->substate++;
        }
        if (!g_PlayerGroundState) {
            obj->substate -= 4;
            g_PlayerY += obj->velY >> 8;
        }
        break;
    case 10:
        quad = base + obj->brightness;
        quad->topLeft -= obj->velY >> 8;
        quad->topRight -= obj->velY >> 8;
        quad->bottomLeft -= obj->velY >> 8;
        quad->bottomRight -= obj->velY >> 8;
        if (quad->topLeft <= 0) {
            obj->substate -= 2;
        }
        if (!g_PlayerGroundState) {
            obj->substate -= 4;
            g_PlayerY -= obj->velY >> 8;
        }
        break;
    case 11:
        if (obj->onFlaggedCell) {
            obj->velY = 256;
            if (offset < (count >> 1)) {
                obj->originY = offset;
            } else {
                obj->originY = count - offset;
            }
            obj->substate = 1;
        }
        break;
    }
    x01_SpreadHeightStripJoinAdj(obj);
}

/* Spread the selected height across the strip and join the adjacent edges. */
void x01_SpreadHeightStripJoinAdj(Obj *input) {
#ifdef VERSION_JP
    register s32 *header asm("t1") = *(s32 **)((u8 *)input + 0xA0);
    s16 index = input->brightness;
    s16 count;
    StripQuad *center;
    register StripQuad *quad asm("v0");
    register StripQuad *base asm("t1");
    s32 i;
    register s32 denominator asm("a0"), left asm("a1");
    s32 height, next, end;

    header++;
    count = *header++;
    base = (StripQuad *)header;
    if (!index || index == count - 1) {
        return;
    }
    center = base;
    center->bottomLeft = 5;
    center->topLeft = 0;
    center += index;
    for (i = 1; i < index; i++) {
        denominator = index;
        height = (center->topLeft + center->topLeft * g_WaveHeightTable[(i * 64) / denominator]) >> 12;
        quad = base + index - i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    for (i = 1; i <= index; i++) {
        center = base + index - i;
        center->flag = 1;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
    }
    center = base + index;
    for (i = 1; i < count - index; i++) {
        left = index;
        height = (center->topLeft + center->topLeft * g_WaveHeightTable[(i * 64) / (count - left)]) >> 12;
        quad = base + index + i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    for (i = 1; end = count, next = index + 1, i < end - next; i++) {
        center = base + index + i;
        center->flag = 2;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
    }
    center = base + (count - 1);
    center->bottomRight = 5;
    center->topRight = 0;
    center->flag = 2;
#else
    /* Keep the flags relative to t4 inside the loops. Reuse t1 for the
       first quad once the header has been consumed. */
    register Obj *obj asm("t4") = input;
    register s32 *header asm("t1") = *(s32 **)((u8 *)obj + 0xA0);
    s16 index = obj->brightness;
    s16 count;
    StripQuad *center;
    /* Form each destination in v0 so the interpolation stays in v1. */
    register StripQuad *quad asm("v0");
    register StripQuad *base asm("t1");
    s32 i;
    /* Keep the denominator and left index in a0 and a1 for the divisions. */
    register s32 denominator asm("a0"), left asm("a1");
    s32 height, next, end;
    u8 *flags;

    header++;
    count = *header++;
    base = (StripQuad *)header;
    if (!index || index == count - 1) {
        return;
    }
    center = base;
    center->bottomLeft = 5;
    center->topLeft = 0;
    center += index;
    for (i = 1; i < index; i++) {
        denominator = index;
        height = (center->topLeft + center->topLeft * g_WaveHeightTable[(i * 64) / denominator]) >> 12;
        quad = base + index - i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    for (i = 1; i <= index; i++) {
        center = base + index - i;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
        flags = &obj->actionFlag;
        flags += index - i;
        *flags = 1;
    }
    center = base + index;
    for (i = 1; i < count - index; i++) {
        left = index;
        height = (center->topLeft + center->topLeft * g_WaveHeightTable[(i * 64) / (count - left)]) >> 12;
        quad = base + index + i;
        quad->topLeft = height;
        quad->bottomLeft = height + 5;
    }
    /* Widen count first to keep GCC from precomputing count - 1. */
    for (i = 1; end = count, next = index + 1, i < end - next; i++) {
        center = base + index + i;
        center->topRight = center[1].topLeft;
        center->bottomRight = center[1].bottomLeft;
        flags = &obj->actionFlag;
        flags += index + i;
        *flags = 2;
    }
    center = base + (count - 1);
    center->bottomRight = 5;
    center->topRight = 0;
    {
        /* Keep t4 unchanged when computing the last flag address. */
        register u8 *last asm("v1") = (u8 *)obj + count;
        last[0xA4] = 2;
    }
#endif
}

extern void *x01_indexedAnimsA[];

/* Set the subtype animation and collision bounds, then update or release the sprite. */
void x01_SetSubtypeAnimCollBounds(u8 *obj) {
    u8 state = obj[4];
    s32 index;
    s32 mode;

    switch (state) {
    case 0:
        obj[4] = state + 1;
        index = ((volatile u8 *)obj)[3];
        mode = obj[3];
        *(s16 *)(obj + 0x1E) = 8;
        obj[0xD] = 0;
        *(void **)(obj + 0x24) = x01_indexedAnimsA[index];
        *(u32 *)(obj + 0x3C) = *(u32 *)0x1F8002D4;
        switch (mode) {
        case 0:
        case 1:
            *(s16 *)(obj + 0x6E) = 16;
            *(s16 *)(obj + 0x70) = 2;
            *(s16 *)(obj + 0x6C) = 8;
            *(s16 *)(obj + 0x72) = 114;
            break;
        case 2:
            obj[0] = 2;
            break;
        }
        Anim_ReloadCountdown((Obj *)obj);
        break;
    case 1:
        Obj_DispatchIfVisibleMargin((Obj *)obj, 96);
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp((Obj *)obj);
        break;
    }
}

extern u8 g_PlayerPoseOffsets[][4];
extern void *x01_propAnimG, *x01_propAnimC;

/* Attach to the player at the offset of its current animation frame; release on the listed events. */
void x01_AttachPlayerOffsetAnimFrame(Obj *obj) {
    u8 *entry;
    s16 angle; /* Also counts the matching events in substate 0. */
    s16 dx;

    obj->inView = g_Player.inView;
    switch (obj->substate2) {
    case 0:
        angle = ((u8 *)&g_AbilityFlags)[1] & 1;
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
            Text_AllocObject(15, 2);
            obj->state = 3;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        entry = g_PlayerPoseOffsets[g_PlayerFrameToPose[*(u16 *)g_Player.anim]];
        if (g_X01EventProgressA == 0) {
            obj->state = 3;
            break;
        }
        if (g_X01EventProgressA == 1) {
            obj->anim = x01_propAnimC;
        } else {
            obj->anim = x01_propAnimG;
        }
        /* Load an unsigned byte, then sign-extend it in the facing-specific
           register before wrapping the result. */
        if (obj->dirFlags & 1) {
            register s32 delta asm("v1") = *(volatile u8 *)&entry[2];
            register s32 base asm("v0") = g_Player.rot;

            delta = (s8)delta;
            base += 128;
            angle = (u8)(base - delta);
        } else {
            register s32 delta asm("v0") = *(volatile u8 *)&entry[2];

            delta = (s8)delta;
            angle = (u8)(delta + g_Player.rot);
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
        entry = g_PlayerPoseOffsets[g_PlayerFrameToPose[*(u16 *)g_Player.anim]];
        /* Load an unsigned byte, then sign-extend it in the facing-specific
           register before wrapping the result. */
        if (obj->dirFlags & 1) {
            register s32 delta asm("v1") = *(volatile u8 *)&entry[2];
            register s32 base asm("v0") = g_Player.rot;

            delta = (s8)delta;
            base += 128;
            angle = (u8)(base - delta);
        } else {
            register s32 delta asm("v0") = *(volatile u8 *)&entry[2];

            delta = (s8)delta;
            angle = (u8)(delta + g_Player.rot);
        }
        obj->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(angle, (s8)entry[3]);
        obj->y.h.i = g_Player.y.h.i + Math_SinScale(angle, (s8)entry[3]);
        obj->xRef2->h.i = g_Player.xRef2->h.i;
        obj->rot = g_Player.rot;
        obj->depth = g_Player.depth + entry[1];
        if (Anim_Tick(obj)) {
            u8 *progress = &g_X01EventProgressA;
            u8 step;

            Sound_PlayGetChannel(9);
            step = *progress + 1;
            *progress = step;
            switch (step) {
            case 2:
                Text_AllocObject(13, 3);
                break;
            case 3:
                Text_AllocObject(14, 3);
                break;
            default:
                obj->state = 3;
                Inventory_Remove(10, 1);
                Inventory_Add(18, 1, 1);
                break;
            }
            obj->substate2 = 0;
        }
        break;
    }
}

extern void *x01_propAnimF;
extern struct SpawnDesc x01_spawnDescB;

/* Move from the player to the target, spin, then spawn the next two objects. */
void x01_MovePlayerTargetSpinSpawn(Obj *obj) {
    Obj *other;
    /* Keep both quotients in v1 and a0. Reuse v0 for the scaled
       position and the divisor so a1 retains the position pointer. */
    register s32 value asm("v0");
    Fix32 position[3];
    register s32 dx asm("v1"), dy asm("a0");
    s32 angle;
    register Fix32 *pos asm("a1");

    switch (obj->substate2) {
    case 0:
        /* Scalar stores interleave the player reads with the object setup. */
        *((u8 *)obj + 1) = g_PlayerInView;
        *(u16 *)((u8 *)obj + 0x2E) = g_PlayerDirFlags & 1;
        *(void **)((u8 *)obj + 0x24) = x01_propAnimF;
        *(s16 *)((u8 *)obj->xRef + 2) = g_PlayerXRef[1];
        *(s16 *)((u8 *)obj + 0x16) = g_PlayerY;
        *(s16 *)((u8 *)obj->xRef2 + 2) = g_PlayerZRef[1];
        /* Force the initial division to read back the timer. */
        *(volatile s16 *)&obj->timer = 20;
        /* Target (1947, -108) in 8.8 fixed point. */
        dy = (-0x6C00 - obj->y.h.i * 256) / obj->timer;
        pos = obj->xRef;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        *(s32 *)((u8 *)obj + 0x30) = 32;
        *(s32 *)((u8 *)obj + 0x34) = -320;
        dx = 0x79B00;
        value = pos->h.i * 256;
        dx -= value;
        value = 20;
        dx /= value;
        obj->dispatchList |= 128;
        *(s16 *)((u8 *)obj + 0x7E) = dy;
        *(s16 *)((u8 *)obj + 0x7C) = dx;
        obj->depth = g_PlayerDepth - 1;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer <= 0) {
            obj->timer = 15;
            obj->substate2++;
        }
        break;
    case 2:
        obj->xRef->w += obj->velX2 * 256;
        obj->y.w += obj->velY2 * 256;
        obj->y.w += obj->originY * 256;
        obj->originY += obj->originX;
        if (--obj->timer <= 0) {
            obj->xRef->h.i = 1947;
            *(s16 *)((u8 *)obj + 0x16) = -108;
            obj->timer = 20;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
            *(s32 *)((u8 *)obj + 0x8C) = 256;
            obj->timer = 64;
            obj->substate2++;
        }
        break;
    case 4:
        angle = obj->rot;
        if (obj->dirFlags & 1) {
            angle += 2;
        } else {
            angle -= 2;
        }
        obj->rot = angle & 255;
        if (--obj->timer <= 0) {
            obj->anim = x01_propAnimC;
            Anim_ReloadCountdown(obj);
            obj->timer = 80;
            other = Actor_AllocEnemy();
            if (other) {
                other->active = 1;
                other->subtype = 1;
                other->type = OBJ_ENEMY_X01_PLATFORM_VARIANT;
                other->x.h.i = obj->x.h.i;
                other->y.h.i = obj->y.h.i + 32;
                *(s16 *)((u8 *)other + 0x1A) = obj->z.h.i;
                g_EvSomethingsCookin = 2;
            }
            obj->substate2++;
        }
        break;
    case 5:
        if (--obj->timer <= 0) {
            position[0].h.i = obj->x.h.i;
            position[1].h.i = obj->y.h.i + 48;
            position[2].h.i = obj->z.h.i;
            Obj_SpawnFromDesc(&x01_spawnDescB, (s32)position, 0, 0, 1);
            Text_AllocObject(15, 2);
            Inventory_Remove(18, 1);
            Inventory_Add(10, 1, 0);
            g_X01EventProgressA = 1;
            g_InputLocked = 0;
            g_EventLocked = 0;
            g_HudHidden = 0;
            obj->state = 3;
        }
        break;
    }
}

/* Dispatch substates 1 and 2 while the object flag is set. */
void x01_DispatchSubstates12Obj(Obj *obj) {
    if (obj->inView) {
        switch (obj->substate) {
        case 0:
            break;
        case 1:
            x01_AttachPlayerOffsetAnimFrame(obj);
            break;
        case 2:
            x01_MovePlayerTargetSpinSpawn(obj);
            break;
        }
    }
}

extern u16 x01_spawnBoxHalfWA[], x01_spawnBoxWA[], x01_spawnBoxHalfHA[], x01_spawnBoxHA[], x01_spawnTpageA[];
extern s16 x01_spawnTexSlotA[];
extern void **x01_spawnAnimPtrsA[];

/* Initialize a subtype sprite and run its active and release states. */
void x01_InitSubtypeSpriteRunRelease(Obj *obj) {
    s32 state = obj->state;

    switch (state) {
    case 0:
        obj->boxHalfW = x01_spawnBoxHalfWA[obj->subtype * 8];
        obj->boxW = x01_spawnBoxWA[obj->subtype * 8];
        obj->boxHalfH = x01_spawnBoxHalfHA[obj->subtype * 8];
        obj->boxH = x01_spawnBoxHA[obj->subtype * 8];
        obj->tpage = x01_spawnTpageA[obj->subtype * 8];
        obj->model = sp_TexSlots[x01_spawnTexSlotA[obj->subtype * 8]];
        obj->anim = *x01_spawnAnimPtrsA[obj->subtype * 4];
        obj->rot = 0;
        obj->renderFlags = 0;
        obj->dispatchList |= 0x80;
        obj->drawMode = 2;
        Anim_ReloadCountdown(obj);
        obj->state = 1;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->inView) {
            switch (obj->substate) {
            case 0:
                break;
            case 1:
                x01_AttachPlayerOffsetAnimFrame(obj);
                break;
            case 2:
                x01_MovePlayerTargetSpinSpawn(obj);
                break;
            }
        }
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
        g_BucketEquipped = 0;
        Actor_FreeProp(obj);
        break;
    }
}

extern void *x01_subtypeAnims[];
extern struct SpawnDesc x01_spawnDescC;
void x01_SpawnUp32ObjsIn(s16 x, s16 y, s16 z);

/* Spawn the burst at the object position, blink, then release both sprites. */
void x01_SpawnBurstObjPosBlink(Obj *obj) {
    Fix32 position[3];
    u8 state = obj->state;
    u8 substate;

    switch (state) {
    case 0:
        obj->state = state + 1;
        obj->tpage = 11;
        obj->renderFlags = 0;
        obj->model = sp_StageSpriteModels[0];
        obj->anim = x01_subtypeAnims[obj->subtype];
        obj->boxHalfW = 16;
        obj->boxW = 28;
        obj->boxHalfH = 14;
        obj->boxH = 28;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        break;
    case 2:
        substate = obj->substate;
        switch (substate) {
        case 0:
            obj->substate++;
            Obj_DispatchIfVisible(obj);
            x01_SpawnUp32ObjsIn(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
            Effect_SpawnBurstEmitter(2, obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i);
            position[0].h.i = obj->xRef->h.i;
            position[1].h.i = obj->y.h.i;
            position[2].h.i = obj->xRef2->h.i;
            Obj_SpawnFromDesc(&x01_spawnDescC, (s32)position, 0, 0, 0);
            obj->timer = 32;
            g_FlagDirtyMirrorState = 4;
            break;
        case 1:
            if (--obj->timer == -1) {
                obj->substate++;
            } else if ((sp_FrameCount + sp_LoopIdx) & 1) {
                Obj_DispatchIfVisible(obj);
            }
            break;
        case 2:
            obj->state = 3;
            obj->child->state = 3;
            StageFlags_Set(obj->brightness);
            StageFlags_Set(obj->child->brightness);
            break;
        }
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Initialize the interaction and update it when progress permits. */
void x01_InitInteractUpdateProgPermits(u8 *obj) {
    u8 state = obj[4];
    u8 substate;
    u8 *progress;

    switch (state) {
    case 0:
        if (!(g_EvilPigsDefeated & 1)) {
            obj[4] = 3;
            break;
        }
        obj[4] = state + 1;
        obj[0] = 2;
        if (g_EvTheFlowerTower != 0) {
            obj[5] = 1;
        } else {
            obj[5] = 0;
        }
        break;
    case 1:
        substate = obj[5];
        if (substate == 0) {
            substate = obj[6];
            if (substate == 0) {
                goto wait;
            }
        }
        if (substate == 1) {
            goto update;
        }
        break;
    wait:
        progress = &g_X01EventPhaseB;
        if (*progress >= 4) {
            *progress = 5;
            obj[6]++;
        }
        break;
    update:
#ifdef VERSION_JP
        Obj_DispatchIfVisibleX((Obj *)obj, 0x80);
#else
        Obj_DispatchIfVisibleX((Obj *)obj, 0x90);
#endif
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp((Obj *)obj);
        break;
    }
}

extern volatile u8 g_CivilizationMachineFlag;

/* Update the model on contact and move the other subtypes with the event. */
void x01_UpdateModelOnContactMove(Obj *obj) {
    u8 state = obj->state;
    u8 substate;
    Obj *effect;

    switch (state) {
    case 0:
        switch (obj->subtype) {
        case 0:
            obj->state = state + 1;
            /* Finish all four bounds stores before reading the event flag. */
            *(volatile s16 *)&obj->boxHalfW = 36;
            *(volatile s16 *)&obj->boxW = 72;
            *(volatile s16 *)&obj->boxHalfH = 43;
            *(volatile s16 *)&obj->boxH = 87;
            obj->active = 1;
            obj->onFlaggedCell = 0;
            if (g_CivilizationMachineFlag || g_EvCivilizationMachine == 255) {
                /* Two views keep the model base loads separate. */
                *(u8 **)((u8 *)obj + 0xA0) = ((s32 *)sp_ModelFile)[13] + (u8 *)sp_StageModels[15];
            }
            break;
        case 1:
        case 2:
            obj->state = state + 1;
            obj->active = 2;
            obj->depth = 8;
            if (g_EvCivilizationMachine == 255) {
                obj->y.h.i += 16;
            } else {
                obj->y.h.i += 118;
            }
            break;
        case 3:
            obj->state = state + 1;
            obj->drawMode = 17;
            obj->rotY = 64;
            obj->active = 2;
            obj->depth = 8;
            obj->y.h.i += 16;
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->subtype) {
        case 0:
            substate = obj->substate;
            if (!substate) {
                if (g_CivilizationMachineFlag || g_EvCivilizationMachine == 255) {
                    obj->substate = substate + 1;
                } else if (obj->onFlaggedCell) {
                    Audio_StartUncachedEntry(24, 0, 1);
                    /* Publish the event flag before fetching the model offset. */
                    g_CivilizationMachineFlag = 1;
                    *(u8 **)((u8 *)obj + 0xA0) = ((volatile s32 *)sp_ModelFile)[13] + (u8 *)sp_StageModels[15];
                    effect = Actor_AllocEffect();
                    if (effect) {
                        effect->type = OBJ_EFFECT_X01_ALT_ROT_SPRITE;
                        effect->active = 1;
                        effect->subtype = 0;
                        effect->timer = 24;
                        effect->xRef->w = obj->xRef->w;
                        effect->y.w = obj->y.w;
                        effect->xRef2->w = obj->xRef2->w;
                    }
                    obj->onFlaggedCell = 0;
                    obj->substate++;
                }
            }
            break;
        case 1:
        case 2:
            substate = obj->substate;
            switch (substate) {
            case 0:
                if (g_CutsceneStage == 4) {
                    obj->depth = 0;
                    obj->substate++;
                }
                break;
            case 1:
                if (g_CutsceneStage == 7) {
                    obj->substate = substate + 1;
                }
                break;
            case 2:
                obj->y.w += 0x18000;
                break;
            }
            break;
        case 3:
            substate = obj->substate;
            switch (substate) {
            case 0:
                if (g_CutsceneStage == 4) {
                    obj->substate = substate + 1;
                }
                break;
            case 1:
                obj->xRef2->h.i -= 2;
                if (obj->xRef2->h.i < 4151) {
                    obj->substate++;
                }
                break;
            case 2:
                break;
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

/* Check player overlap while the event is active and the player can interact. */
s32 x01_CheckPlayerOverlapEventPlayer(Obj *obj) {
    if (!g_GameplayActive) {
        return 0;
    }
    if ((g_InputLocked | g_ItemUseActive) != 0 || g_Player.active == 2) {
        return 0;
    }
    if ((u16)(g_PlayerZRef[1] - obj->xRef2->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((g_PlayerXRef[1] - obj->xRef->h.i) + (obj->boxHalfW + g_PlayerBoxHalfW)) <= obj->boxW + g_PlayerBoxW) {
        return (u16)((g_PlayerY - obj->y.h.i) + (g_PlayerBoxHalfH + obj->boxHalfH)) <= g_PlayerBoxH + obj->boxH;
    }
    return 0;
}

extern u8 g_EvilPigGateStates;

/* Center the camera and scale up the object before enabling both children. */
void x01_CenterCamScaleUpObj(Obj *obj) {
    Obj *child;

    switch (obj->substate2) {
    case 0:
        g_InputLocked = 1;
        g_GameState.hudHidden = 1;
        g_EventLocked = 1;
        g_FadeMode = 3;
        g_CamTargetOffset = 0;
        /* Read the position pointer after setting the camera mode. */
        sp_CamTargetX = (*(Fix32 *volatile *)&obj->xRef)->w;
        sp_CamTargetY = obj->y.w;
        obj->timer = 60;
        obj->substate2++;
        break;
    case 1:
        if (--obj->timer == -1) {
            obj->substate2++;
        }
        break;
    case 2:
        obj->animIndex += 128;
        if (obj->animIndex > 0x1000) {
            child = obj->child;
            obj->animIndex = 0x1000;
            obj->timer = 30;
            obj->active = 1;
            obj->substate2++;
            child->scriptControl = 1;
            child = child->child;
            child->scriptControl = 1;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        if (--obj->timer == -1) {
            obj->substate++;
            obj->substate2 = 0;
            g_FadeMode = 6;
            g_EvilPigGateStates = 1;
        }
        break;
    }
}

/* Start a timed area transition on contact and enlarge the sprite. */
void x01_StartTimedAreaTransOn(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        if (obj->inView && x01_CheckPlayerOverlapEventPlayer(obj)) {
            obj->substate2++;
            g_Player.active = 2;
            g_InputLocked = 1;
            g_GameState.hudHidden = 1;
            g_EventLocked = 1;
            g_FadeMode = 3;
            g_CamTargetOffset = 0;
            /* Read the position pointer after setting the camera mode. */
            sp_CamTargetX = (*(Fix32 *volatile *)&obj->xRef)->w;
            sp_CamTargetY = obj->y.w;
            obj->timer = 10;
        }
        break;
    case 1:
        if (--obj->timer == -1) {
            g_Player.active = 5;
            g_PlayerState = 5;
            g_GameState.hudHidden = 0;
            g_PlayerInView = 0;
            g_PlayerSubstate = 64;
            obj->timer = 20;
            obj->substate2++;
            g_NextStage = 14;
            g_NextArea = 0;
            g_NextEntry = 0;
        }
        break;
    case 2:
        if (!obj->timer) {
            g_GameState.areaTransitionState = 3;
            g_GameState.cameraTransitionFlag = 1;
#ifndef VERSION_JP
            sp_ScreenFlashFlag = 1;
#endif
            obj->substate2++;
        } else {
            obj->timer--;
        }
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
            obj->substate2++;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        break;
    case 3:
        obj->animIndex += 128;
        if (obj->animIndex > 0x4000) {
            obj->animIndex = 0x4000;
        }
        obj->animStartFrame = obj->animIndex;
        obj->limitX = obj->animIndex;
        if (g_GameState.areaTransitionState == 1) {
            /* Update the task before writing the color channels. */
            ((volatile STask *)sp_CurThread)->exitRequest = 7;
            ((volatile STask *)sp_CurThread)->step = 0;
            g_BgColorR0 = 255;
            g_BgColorG0 = 255;
            g_BgColorB0 = 255;
            g_BgColorR1 = 255;
            g_BgColorG1 = 255;
            g_BgColorB1 = 255;
        }
        break;
    }
}

extern u8 g_InvRedEvilPigBag;
extern u16 x01_clutImage[];
extern s16 x01_variantAngles[];

/* Initialize the transition object and draw its two scaled child sprites. */
void x01_InitTransObjDrawTwo(Obj *obj) {
    s16 rect[4];
    u8 state = obj->state;
    Obj *parent;

    switch (state) {
    case 0:
        if (!g_InvRedEvilPigBag || (g_EvilPigsDefeated & 2)) {
            obj->state = 3;
            break;
        }
        obj->state = state + 1;
        obj->drawMode = 19;
        obj->scriptControl = 0;
        obj->active = 2;
        if (!obj->variant) {
            rect[0] = 128;
            rect[1] = 510;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, x01_clutImage);
            obj->boxHalfW = 24;
            obj->boxW = 48;
            obj->boxHalfH = 24;
            obj->boxH = 50;
        } else {
            obj->boxHalfW = 10;
            obj->boxW = 20;
            obj->boxHalfH = 14;
            obj->boxH = 54;
        }
        obj->rotX = 0;
        {
            s32 angle = x01_variantAngles[obj->variant];

            /* Keep the angle stores ahead of the progress check. */
            *(volatile s32 *)&obj->rot = 0;
            *(volatile s32 *)&obj->rotY = angle;
        }
        if (!g_EvilPigGateStates) {
            obj->substate = 0;
            obj->limitX = obj->animStartFrame = obj->animIndex = 0x800;
        } else {
            if (!obj->variant) {
                obj->substate = 2;
                obj->active = 1;
            } else {
                obj->substate = 1;
                obj->active = 2;
            }
            obj->limitX = obj->animStartFrame = obj->animIndex = 0x1000;
        }
        break;
    case 1:
        if (obj->variant) {
            u8 substate;

            parent = obj->parent;
            if (!parent->inView) {
                break;
            }
            obj->animIndex = parent->animIndex;
            obj->animStartFrame = parent->animStartFrame;
            obj->limitX = parent->limitX;
            {
                s32 dx = (obj->originX >> 16) * obj->animIndex;
                s32 dy = (obj->originY >> 16) * obj->animIndex;

                obj->xRef->w = parent->xRef->w + dx * 16;
                obj->y.w = parent->y.w + dy * 16;
            }
            obj->inView = 1;
            ObjList4_Push(obj);
            substate = obj->substate;
            switch (substate) {
            case 0:
                if (obj->scriptControl) {
                    obj->substate = substate + 1;
                }
                break;
            case 1:
                if (obj->variant == 2) {
                    obj->rotY -= 32;
                    if (obj->rotY < -1592) {
                        obj->rotY = -1592;
                        obj->substate++;
                    }
                } else {
                    obj->rotY += 32;
                    if (obj->rotY > 1592) {
                        obj->rotY = 1592;
                        obj->substate++;
                    }
                }
                break;
            case 2:
                obj->active = 1;
                break;
            }
        } else {
            Obj_DispatchIfVisible(obj);
            switch (obj->substate) {
            case 0: {
                s32 visible;

                if (!g_GameplayActive) {
                    visible = 0;
                } else if ((u16)(obj->xRef->h.i - sp_ViewLeft) > 300) {
                    visible = 0;
                } else {
                    visible = (u16)(sp_ViewBottom - (obj->y.h.i + 16)) <= 200;
                }
                if (visible) {
                    obj->substate++;
                }
                break;
            }
            case 1:
                x01_CenterCamScaleUpObj(obj);
                break;
            case 2:
                x01_StartTimedAreaTransOn(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeProp(obj);
        break;
    }
}

/* Scroll the object horizontally and wrap the camera-relative height. */
void x01_ScrollWrap(Obj *obj) {
    /* Keep the height in v0 and reuse a0 for scroll and the call argument. */
    register s32 height asm("v0");
    register u32 scroll asm("a0");
    register Obj *target asm("a0");

    switch (obj->variant) {
    case 0:
        obj->renderFlags = 128;
        if (obj->originX < -0x3C0000) {
reset:
            obj->originX = 0x17C0000;
        }
        goto move;
    case 1:
        if (obj->originX < -0x280000) {
            obj->originX = 0x1680000;
        }
        goto move;
    case 2:
        obj->x.h.i = (u32)obj->originX >> 4;
        break;
    case 3:
        obj->x.h.i = (u32)obj->originX >> 3;
        break;
    case 4:
        obj->renderFlags = 128;
        obj->depth = -1;
        if (obj->originX < -0x3C0000) {
            goto reset;
        } else if (obj->originX < 160) {
            obj->dirFlags = 2048;
        }
move:
        obj->originX -= obj->dirFlags << 4;
        obj->x.w = obj->originX;
        break;
    }
    /* Keep the visibility store between the reads and the height adjustment.
       Prepare a0 separately so the height store still uses the original pointer. */
    do {
        height = obj->originY;
    } while (0);
    do {
        scroll = sp_ViewBottom;
        obj->inView = 1;
    } while (0);
    do {
        height = ((height - scroll) & 4095) >> 4;
    } while (0);
    do {
        target = obj;
    } while (0);
    obj->y.h.i = height;
    ObjList6_Push(target);
}

extern void *x01_variantAnimsA[];

/* Set up the scrolling object and pause its update past the threshold. */
void x01_SetUpScrollingObjPause(Obj *obj) {
    switch (obj->state) {
    case 0:
        obj->tpage = 10;
        obj->renderFlags = 0;
#ifdef VERSION_EU
        obj->y.h.i += 0x180;
#endif
        obj->anim = x01_variantAnimsA[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 0;
        if (obj->subtype == 0) {
            obj->auxWork32 = obj->originX = obj->x.w;
        } else {
            obj->originX = obj->x.h.i;
        }
        obj->originY = obj->y.h.i;
        obj->dirFlags = obj->z.h.i;
        obj->z.h.i = 0;
        obj->state++;
        break;
    case 1:
        switch (obj->substate) {
        case 0:
            if (sp_ViewLeft > 0x42C) {
                obj->substate++;
            }
            x01_ScrollWrap(obj);
            break;
        case 1:
            if (sp_ViewLeft < 0x42C) {
                if (!obj->subtype) {
                    obj->originX = obj->auxWork32 + (320 << 16);
                }
                obj->substate--;
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

extern void *x01_variantAnimsB[];

/* Draw at the stored position or scroll relative to the camera with wrapping. */
void x01_DrawPosScrollRelCam(Obj *obj) {
    s16 offset;

    switch (obj->state) {
    case 0:
        obj->tpage = 11;
        obj->renderFlags = 0;
#ifdef VERSION_EU
        obj->y.h.i += 0x180;
#endif
        obj->anim = x01_variantAnimsB[obj->variant];
        obj->model = sp_StageSpriteModels[0];
        obj->depth = 0;
        obj->originX = obj->x.h.i;
        obj->originY = obj->y.h.i;
        obj->originZ = 0x840;
        obj->z.h.i = 0;
        obj->state++;
        break;
    case 1:
        switch (obj->subtype) {
        case 0:
            obj->inView = 1;
            ObjList6_Push(obj);
            break;
        case 1:
            offset = obj->originX - sp_ViewLeft;
            if (offset < -256) {
                offset = (offset & 0xFFF) >> 3;
            } else {
                offset >>= 3;
            }
            if (offset < 352) {
                obj->x.h.i = offset;
                offset = obj->originY - sp_ViewY[6];
                if (offset < obj->originZ) {
                    offset = obj->originZ;
                }
                offset = (offset & 0xFFF) >> 4;
                obj->y.h.i = offset;
                obj->inView = 1;
                ObjList6_Push(obj);
            }
            break;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        Pool214_Free(obj);
        break;
    }
}

extern Obj *g_LinkedObj;
extern u8 g_EvALostChild, g_InvBrokenVase;
void x01_SpawnTwoSubtypeActor(u8 subtype, s32 x, s32 y, s32 z);
void x01_SpawnStageModelActor(s32 x, s32 y, s32 z);

/* Spawn the area objects and update progress flags. */
void x01_SpawnAreaObjsUpdateProg(Obj *obj) {
    g_LinkedObj = NULL;
    if (g_InfoCarriedItemState == 3) {
        x01_SpawnTwoSubtypeActor(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
    }
    if (g_EvALostChild != 0xFF) {
        if (g_AbilityFlags & 0x100) {
            if (g_Area == 3 || g_Area == 1) {
                x01_SpawnStageModelActor(obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    } else if (g_AbilityFlags & 0x100) {
        g_AbilityFlags &= ~0x100;
    }
    if (!(g_AbilityFlags & 0x100)) {
        g_BucketEquipped = 0;
    }
    if (g_EvStopTheFight == 0xFF && g_InvBrokenVase) {
        Inventory_Remove(0x1A, 1);
    }
}
