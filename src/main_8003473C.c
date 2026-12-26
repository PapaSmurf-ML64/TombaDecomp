#include "common.h"
#include "script.h"

extern s32 g_ScriptGlobalParam;
typedef struct { s16 vx, vy, vz, pad; } AgentC_SVECTOR;
extern s32 RotTransPers(AgentC_SVECTOR *, s32 *, s32 *, s32 *);
extern u8 *sp_ItemPaletteArchive;
#define DECOMP_BUF ((void *)0x801FBE00) /* fixed scratch buffer for unpacked data, no symbol in the original */
#define TEXLOAD_BUF ((void *)0x801FB000) /* fixed staging buffer for texture/CLUT loads, no symbol in the original */
extern void Thrown_Update(u8 *);
extern void Thrown_StartAtPlayer(u8 *, s32);
extern u8 g_PlayerWallFlags;
extern void PoolEC_Free(u8 *);
extern s8 g_PlayerActiveWeapons;
extern u8 g_PlayerWeaponCancel;
extern u8 *g_CurrentEffect;

extern s16 g_PlayerAnimSeqA0[], g_PlayerAnimSeqA1[], g_PlayerAnimSeqA2[];
extern s16 g_PlayerAnimSeqA3[], g_PlayerAnimSeqA4[], g_PlayerAnimSeqA5[];
#ifdef VERSION_JP
extern s16 g_JpPlayerAnimSeqA[], g_JpPlayerAnimSeqB[];
extern void common_SpawnRandomBurstOffset(s32, s32, s32, s32);
#endif

/* Choose the player's animation sequence by object mode and direction. */
void Player_SelectAnimTable(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch (obj->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            g_PlayerAnim = g_PlayerAnimSeqA0;
            break;
        case 4:
        case 5:
            g_PlayerAnim = g_PlayerAnimSeqA1;
            break;
        case 6:
        case 7:
            g_PlayerAnim = g_PlayerAnimSeqA2;
            break;
        }
        break;
    case 1:
        switch (obj->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            g_PlayerAnim = g_PlayerAnimSeqA3;
            break;
        case 4:
        case 5:
            g_PlayerAnim = g_PlayerAnimSeqA4;
            break;
        case 6:
        case 7:
            g_PlayerAnim = g_PlayerAnimSeqA5;
            break;
        }
        break;
    case 2:
#ifdef VERSION_JP
        g_PlayerAnim = g_JpPlayerAnimSeqB;
#endif
        break;
    }
}

extern s16 g_PlayerAnimSeqC0[], g_PlayerAnimSeqC1[], g_PlayerAnimSeqC2[];
extern s16 g_PlayerAnimSeqC3[], g_PlayerAnimSeqC4[], g_PlayerAnimSeqC5[];

/* Choose the player's animation sequence by object mode and direction. */
void Player_SelectAnimSeqA(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch (obj->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            g_PlayerAnim = g_PlayerAnimSeqC0;
            break;
        case 4:
        case 5:
            g_PlayerAnim = g_PlayerAnimSeqC1;
            break;
        case 6:
        case 7:
            g_PlayerAnim = g_PlayerAnimSeqC2;
            break;
        }
        break;
    case 1:
        switch (obj->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            g_PlayerAnim = g_PlayerAnimSeqC3;
            break;
        case 4:
        case 5:
            g_PlayerAnim = g_PlayerAnimSeqC4;
            break;
        case 6:
        case 7:
            g_PlayerAnim = g_PlayerAnimSeqC5;
            break;
        }
        break;
    case 2:
#ifdef VERSION_JP
        g_PlayerAnim = g_JpPlayerAnimSeqB;
#endif
        break;
    }
}

extern s16 g_PlayerAnimSeqB0[], g_PlayerAnimSeqB1[], g_PlayerAnimSeqB2[];
extern s16 g_PlayerAnimSeqB3[], g_PlayerAnimSeqB4[], g_PlayerAnimSeqB5[];

/* Choose the player's animation sequence by object mode and direction. */
void Player_SelectAnimSeqB(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch (obj->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            g_PlayerAnim = g_PlayerAnimSeqB0;
            break;
        case 4:
        case 5:
            g_PlayerAnim = g_PlayerAnimSeqB1;
            break;
        case 6:
        case 7:
            g_PlayerAnim = g_PlayerAnimSeqB2;
            break;
        }
        break;
    case 1:
        switch (obj->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            g_PlayerAnim = g_PlayerAnimSeqB3;
            break;
        case 4:
        case 5:
            g_PlayerAnim = g_PlayerAnimSeqB4;
            break;
        case 6:
        case 7:
            g_PlayerAnim = g_PlayerAnimSeqB5;
            break;
        }
        break;
    case 2:
#ifdef VERSION_JP
        g_PlayerAnim = g_JpPlayerAnimSeqA;
#endif
        break;
    }
}

/* Probably projects a point: (Math_CosScale/293C of (r, c[0])) plus
   (Math_CosScale2/299C of (2*c[2] - r, c[1])) into *ox / *oy. */
void Math_ProjectPolarOffset(s16 *c, s32 r, s16 *ox, s16 *oy) {
    s16 a;
    s16 b;
    s16 t;
    a = Math_CosScale(r, c[0]);
    b = Math_SinScale(r, c[0]);
    if ((s16)r < c[2]) {
        t = c[2] + (c[2] - r);
    } else {
        t = c[2] - (r - c[2]);
    }
    *ox = a + Math_CosScale2(t, c[1]);
    *oy = b + Math_SinTableScale(t, c[1]);
}

extern s16 g_BubbleWidth;
extern s16 g_BubbleHeight;
extern s16 g_BubbleAngle;

/* Probably sets up a dialogue/portrait window object (o+0xAC becomes the
   current window g_CurrentEffect): texture mode by graph type, two CLUTs,
   window geometry (g_BubbleWidth..C96C) and position above the player. */
void Thrown_InitWindowAbovePlayer(u8 *o) {
#ifdef VERSION_EU
    g_CurrentEffect = o + 0xAC;
    if (o[6] == 0) {
        *(s16 *)(o + 0xB0) = 0;
        *(s16 *)(o + 0xB4) = 0x20;
        *(s16 *)(g_CurrentEffect + 6) = GetClut(0x80, 0x1EF);
        *(s16 *)(g_CurrentEffect + 0xA) = GetClut(0x80, 0x1F0);
        g_BubbleWidth = 0xF;
        g_BubbleHeight = 8;
        g_BubbleAngle = 0x5A;
        *(s8 *)(o + 0xF) = -9;
        o[0xA] = 0;
        (*(S16Pair **)(o + 0x40))->dy = g_Player.xRef->h.i;
        *(s16 *)(o + 0x16) = g_Player.y.h.i - 0x10;
        (*(S16Pair **)(o + 0x44))->dy = g_Player.xRef2->h.i;
        *(s16 *)(o + 0x80) = 0;
        *(s16 *)(o + 0x82) = 0;
        *(s16 *)(o + 0x2E) = 0;
        o[1] = 1;
        o[6] = 0;
    }
#else
    u8 *p;
    s32 v;
    g_CurrentEffect = o + 0xAC;
    if (o[6] == 0) {
        if (GetGraphType() == 1 || GetGraphType() == 2) {
        }
        p = g_CurrentEffect;
        *(s16 *)(o + 0xB0) = 0;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            v = 0x80;
        } else {
            v = 0x20;
        }
        *(s16 *)(p + 8) = v;
        *(s16 *)(g_CurrentEffect + 6) = GetClut(0x80, 0x1EF);
        *(s16 *)(g_CurrentEffect + 0xA) = GetClut(0x80, 0x1F0);
        g_BubbleWidth = 0xF;
        g_BubbleHeight = 8;
        g_BubbleAngle = 0x5A;
        *(s8 *)(o + 0xF) = -9;
        o[0xA] = 0;
        (*(S16Pair **)(o + 0x40))->dy = g_Player.xRef->h.i;
        *(s16 *)(o + 0x16) = g_Player.y.h.i - 0x10;
        (*(S16Pair **)(o + 0x44))->dy = g_Player.xRef2->h.i;
        *(s16 *)(o + 0x80) = 0;
        *(s16 *)(o + 0x82) = 0;
        *(s16 *)(o + 0x2E) = 0;
        o[1] = 1;
        o[6] = 0;
    }
#endif
}

extern void common_SpawnStage1Effect0C(s32, s32, s32, s32);
extern u16 g_ThrowStartAngles[];
extern s16 g_ThrowOffsetX[], g_ThrowOffsetY[], g_ThrowBubbleAngles[], g_ThrowAngleTable[];
extern u8 g_PlayerThrowLocked;
extern Obj *g_LinkedObj;
/* Signature inferred from the call at launch. The overlay handler is still a stub. */
extern void common_SpawnChildGroupAtParent(u8, Obj *);

/* Keep the two direction pairs and projected point at their original stack offsets.
   The leading and trailing space reproduce the frame size. */
typedef struct {
    s32 pad0[4];
    SVec2 target;
    s32 pad14;
    SVec2 origin;
    s32 pad1C;
    SVec2 offset;
    s32 reserve[4];
} ThrowWork;

#define THROW_SPEED(o) (*(s16 *)(o)->padA8)
#define THROW_ANGLE(o) (*(s16 *)&(o)->throwAngle)
#define THROW_GOAL(o) (*(u16 *)&(o)->actionId)
#define THROW_TIME (*(u16 *)(g_PlayerWork + 0x22))

/* Expand at each use to keep separate direction tables. */
#define SET_THROW_ORIGIN(obj, work, shift) { \
    s16 index, result; \
    s32 angle, distance; \
    index = obj->substate * 6; \
    switch (obj->dirFlags) { \
    case 0: \
    case 1: \
    case 2: \
    case 3: \
        break; \
    case 4: \
    case 5: \
        index += 2; \
        break; \
    case 6: \
    case 7: \
        index += 4; \
        break; \
    } \
    if (obj->dirFlags & 1) { \
        work.offset.x = 128 + (shift) - g_ThrowOffsetX[index]; \
    } else { \
        work.offset.x = g_ThrowOffsetX[index] - (shift); \
    } \
    work.offset.y = g_ThrowOffsetY[index]; \
    result = Math_CosScale((u8)work.offset.x, work.offset.y) + g_PlayerXRef[1]; \
    angle = (u8)work.offset.x; \
    distance = work.offset.y; \
    obj->velX2 = result; \
    obj->velY2 = Math_SinScale(angle, distance) + g_PlayerY; \
}

extern u8 g_PlayerLedgeFlag;

typedef struct {
    SVec2 target;
    s32 pad4;
    SVec2 origin;
    s32 padC;
    SVec2 offset;
    s32 reserve[4];
} SwingWork;

#define TRAIL_SIZE(p) (*(s16 *)((p) + 0x30))
#define TRAIL_GAP(p) (*(s16 *)((p) + 0x32))
#define TRAIL_ANGLE(p) (*(s16 *)((p) + 0xE))

/* Keep a separate direction table in both swing phases. For steep swings
   the projected X stays in a0 while v0 takes the facing adjustment. */
#define SET_SWING_ORIGIN(obj, work) { \
    s16 index, result; \
    s32 angle, distance; \
    u16 facing; \
    s16 length; \
    index = obj->substate * 6; \
    switch (obj->dirFlags) { \
    case 0: \
    case 1: \
    case 2: \
    case 3: \
        break; \
    case 4: \
    case 5: \
        index += 2; \
        break; \
    case 6: \
    case 7: \
        index += 4; \
        break; \
    } \
    if (obj->dirFlags & 1) { \
        work.offset.x = 160 - g_ThrowOffsetX[index]; \
    } else { \
        work.offset.x = g_ThrowOffsetX[index] - 32; \
    } \
    length = g_ThrowOffsetY[index]; \
    facing = obj->dirFlags; \
    work.offset.y = length; \
    if (facing >= 6) { \
        register s32 origin __asm__("$4") = g_PlayerXRef[1] + Math_CosScale((u8)work.offset.x, work.offset.y); \
        register s32 adjusted __asm__("$2") = (obj->dirFlags & 1) ? origin - 4 : origin + 4; \
        angle = (u8)work.offset.x; \
        distance = work.offset.y; \
        obj->velX2 = adjusted; \
    } else { \
        result = Math_CosScale((u8)work.offset.x, work.offset.y) + g_PlayerXRef[1]; \
        angle = (u8)work.offset.x; \
        distance = work.offset.y; \
        obj->velX2 = result; \
    } \
    obj->velY2 = Math_SinScale(angle, distance) + g_PlayerY; \
}

/* Swing the object, apply terrain effects on impact and finish the arc back at the player. */
void Thrown_Swing(u8 *raw) {
    Obj *obj = (Obj *)raw;
    SwingWork work;
    s16 index, result;
    u16 playerFlags;
    u8 *state;
    s32 *playerAngle;
    u8 *trail;
    u8 *turn;
    s16 x;
    u16 terrain;
    s32 type;

    *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
    switch (obj->substate2) {
    case 0:
        {
            /* Reuse v0 for the flag, then reload the direction for the state byte. */
            register u16 value __asm__("$2") = g_PlayerDirFlags;
            u8 *start = g_PlayerWork;
            obj->dirFlags = value;
            value = 1;
            g_PlayerWallFlags = value;
            start[7] = *(volatile u16 *)&obj->dirFlags;
        }
        index = (obj->dirFlags << 1) + obj->dirFlags;
        result = g_ThrowStartAngles[index];
        obj->drawMode = 0;
        obj->active = 2;
        {
            u8 *start = g_CurrentEffect;
            THROW_ANGLE(obj) = result;
            start[12] = 0;
        }
        THROW_TIME = 0;
        {
            /* Reuse v0 for the trail base before resetting its fields. */
            register u8 *setup __asm__("$2") = g_CurrentEffect;
            g_BubbleHeight = 0;
            TRAIL_SIZE(setup) = 1;
            TRAIL_GAP(setup) = 0;
            *(s16 *)(setup + 0x34) = 0;
            *(s16 *)(setup + 0x36) = 0;
        }
        THROW_SPEED(obj) = 0;
        if (g_PlayerContactState == 4 || g_PlayerContactState == 7) {
            obj->child = g_LinkedObj;
            obj->child->active = 2;
        }
        SET_SWING_ORIGIN(obj, work);
        do {
            obj->xRef->h.i = obj->velX2 + Math_CosScale((THROW_ANGLE(obj) + 128) & 0xFF, 16);
        } while (0);
        *(volatile s16 *)&obj->y.h.i = obj->velY2 + Math_SinScale((THROW_ANGLE(obj) + 128) & 0xFF, 16);
        obj->xRef2->h.i = g_PlayerZRef[1];
        obj->actionFlag = 1;
        obj->boxHalfW = 6;
        obj->boxHalfH = 6;
        obj->boxW = 12;
        obj->boxH = 12;
        g_CurrentEffect[13] = 0;
        switch (g_PlayerWork[0]) {
        case 2:
            THROW_SPEED(obj) = 0x1400;
            Sound_Play(3, 2);
            obj->health = 1;
            break;
        case 1:
            THROW_SPEED(obj) = 0x1900;
            Sound_Play(3, 8);
            obj->health = 2;
            break;
        }
        obj->velX = Math_CosScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        obj->velY = Math_SinScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        {
            u8 *flight = g_PlayerWork;
            *(u16 *)(flight + 0x28) = 0xFFFF;
            *(u16 *)(flight + 0x2A) = 0xFFFF;
        }
        Player_SelectAnimSeqB(obj);
        Anim_Step(&g_Player, 0);
        THROW_ANGLE(obj) += 128;
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(&g_Player);
        SET_SWING_ORIGIN(obj, work);
        do {
            obj->xRef->h.i = obj->velX2 + Math_CosScale(obj->throwAngle, 16);
        } while (0);
        obj->y.h.i = obj->velY2 + Math_SinScale(obj->throwAngle, 16);
        index = (obj->dirFlags << 1) + obj->dirFlags;
        THROW_ANGLE(obj) += g_ThrowAngleTable[index];
        if (obj->dirFlags & 1) {
            if (THROW_ANGLE(obj) < g_ThrowAngleTable[index + 1] + 64) {
                Player_SelectAnimTable(obj);
                {
                    u16 target = g_ThrowAngleTable[index + 1];
                    u8 *status = g_CurrentEffect;
                    THROW_ANGLE(obj) = target;
                    status[12] = 1;
                }
                g_PlayerRotZ = 0;
                obj->timer = 1;
                obj->substate2++;
            }
        } else {
            if (THROW_ANGLE(obj) > g_ThrowAngleTable[index + 1] + 192) {
                Player_SelectAnimTable(obj);
                {
                    u16 target = g_ThrowAngleTable[index + 1];
                    u8 *status = g_CurrentEffect;
                    THROW_ANGLE(obj) = target;
                    status[12] = 1;
                }
                g_PlayerRotZ = 0;
                obj->timer = 1;
                obj->substate2++;
            }
        }
        break;
    case 2:
        if (obj->timer && --obj->timer <= 0) {
            obj->timer = 0;
            obj->active = 1;
            obj->substate2++;
        }
        /* fall through */
    case 3: {
        /* Keep speed in v0 and finish the sum before loading the size limit. */
        register s16 speed __asm__("$2") = THROW_SPEED(obj);
        trail = g_CurrentEffect;
        do {
            result = TRAIL_SIZE(trail) + (speed >> 8);
        } while (0);
        state = g_PlayerWork;
        TRAIL_SIZE(trail) = result;
        if (TRAIL_SIZE(trail) > 96 - (state[0] << 4)) {
            TRAIL_SIZE(trail) = 96 - (state[0] << 4);
        }
        trail = g_CurrentEffect;
        TRAIL_GAP(trail) -= (THROW_SPEED(obj) >> 8) * 2;
        if (TRAIL_GAP(trail) < 0) {
            TRAIL_GAP(trail) = 0;
        }
        THROW_SPEED(obj) -= 0x200;
        obj->velX = Math_CosScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        obj->velY = Math_SinScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        Obj_ApplyVelocity(obj);
        if (obj->active == 1 && Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
            Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#ifndef VERSION_JP
            terrain = sp_GroundAttr;
            type = (terrain >> 5) & 15;
            if (!(terrain & 0x3000) && type < 4 && type != 0) {
                common_SpawnStage1Effect0C(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, (u8)obj->dirFlags);
            }
#endif
            Sound_PlayGetChannel(5);
            THROW_SPEED(obj) = 0x4FF;
        }
        g_PlayerRotZ = 0;
        if (THROW_SPEED(obj) >= 0x500) {
            break;
        }
        index = (obj->dirFlags << 1) + obj->dirFlags;
        THROW_ANGLE(obj) = g_ThrowStartAngles[index];
        obj->velX2 = obj->xRef->h.i + Math_CosScale((THROW_ANGLE(obj) + 128) & 0xFF, 24);
        obj->velY2 = obj->y.h.i + Math_SinScale((THROW_ANGLE(obj) + 128) & 0xFF, 24);
        {
            u8 *where = g_CurrentEffect;
            where[12] = 2;
            state = g_CurrentEffect;
            TRAIL_GAP(where) = 0;
        }
        TRAIL_ANGLE(state) = 0;
        if (obj->inView) {
            /* Sign-extend the adjusted halfword from v0 into the X argument. */
            register s16 pos __asm__("$2");
            register s32 xpos __asm__("$5");
            x = obj->x.h.i;
            pos = x + ((obj->dirFlags & 1) ? -16 : 16);
            xpos = pos;
            Effect_SpawnTwoVariantChild(obj, xpos, obj->y.h.i, obj->z.h.i);
        }
        obj->substate2++;
        break;
    }
    case 4:
        trail = g_CurrentEffect;
        TRAIL_SIZE(trail) -= (THROW_SPEED(obj) >> 8) * 2;
        if (TRAIL_SIZE(trail) < 0) {
            TRAIL_SIZE(trail) = 0;
        }
        obj->xRef->h.i = obj->velX2 + Math_CosScale((THROW_ANGLE(obj) + TRAIL_ANGLE(g_CurrentEffect)) & 255, 24);
        obj->y.h.i = obj->velY2 + Math_SinScale((THROW_ANGLE(obj) + TRAIL_ANGLE(g_CurrentEffect)) & 255, 24);
        index = (obj->dirFlags << 1) + obj->dirFlags;
        trail = g_CurrentEffect;
        TRAIL_ANGLE(trail) += g_ThrowAngleTable[index] >> 1;
        playerAngle = &g_PlayerRotZ;
        *playerAngle = 0;
        if (obj->dirFlags & 1) {
            trail[13] = (TRAIL_ANGLE(trail) < -32) ? 2 : 1;
            turn = g_CurrentEffect;
            if (TRAIL_ANGLE(turn) < -64) {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) + TRAIL_ANGLE(turn)) & 255;
                turn[12] = 3;
                Player_SelectAnimSeqA(obj);
                Anim_Step((Obj *)((u8 *)playerAngle - 0x8C), 0);
                index = (obj->dirFlags << 1) + obj->dirFlags;
                TRAIL_ANGLE(g_CurrentEffect) = (g_ThrowAngleTable[index + 1] - 64) & 255;
                obj->substate2++;
                obj->actionFlag = 0;
                obj->active = 2;
            }
        } else {
            trail[13] = (TRAIL_ANGLE(trail) > 32) ? 2 : 1;
            turn = g_CurrentEffect;
            if (TRAIL_ANGLE(turn) > 64) {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) + TRAIL_ANGLE(turn)) & 255;
                turn[12] = 3;
                Player_SelectAnimSeqA(obj);
                Anim_Step((Obj *)((u8 *)playerAngle - 0x8C), 0);
                index = (obj->dirFlags << 1) + obj->dirFlags;
                TRAIL_ANGLE(g_CurrentEffect) = (g_ThrowAngleTable[index + 1] + 64) & 255;
                obj->substate2++;
                obj->actionFlag = 0;
                obj->active = 2;
            }
        }
        break;
    case 5:
        g_CurrentEffect[13] = 0;
        {
            u8 *segment = g_CurrentEffect;
            u8 *limits;
            THROW_SPEED(obj) = 0x1400;
            result = TRAIL_SIZE(segment) + (THROW_SPEED(obj) >> 8);
            limits = g_PlayerWork;
            TRAIL_SIZE(segment) = result;
            if (TRAIL_SIZE(segment) > 96 - (limits[0] << 4)) {
                TRAIL_SIZE(segment) = 96 - (limits[0] << 4);
            }
        }
        trail = g_CurrentEffect;
        TRAIL_GAP(trail) -= THROW_SPEED(obj) >> 8;
        if (TRAIL_GAP(trail) < 0) {
            TRAIL_GAP(trail) = 0;
        }
        if (obj->dirFlags & 1) {
            obj->velX2 = g_PlayerXRef[1] + 16;
        } else {
            obj->velX2 = g_PlayerXRef[1] - 16;
        }
        obj->velY2 = g_PlayerY - 16;
        work.target.x = obj->velX2 + Math_CosScale(TRAIL_ANGLE(g_CurrentEffect), 12);
        work.target.y = obj->velY2 + Math_SinScale(TRAIL_ANGLE(g_CurrentEffect), 12);
        work.origin.x = obj->xRef->h.i;
        work.origin.y = obj->y.h.i;
        THROW_ANGLE(obj) = Math_AngleBetween(work.origin, work.target);
        obj->velX = Math_CosScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        obj->velY = Math_SinScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        Obj_ApplyVelocity(obj);
        work.offset.x = work.target.x - work.origin.x + 16;
        work.offset.y = work.target.y - work.origin.y + 16;
        if ((u16)work.offset.x >= 32 || (u16)work.offset.y >= 32) {
            break;
        }
        index = (obj->dirFlags << 1) + obj->dirFlags;
        THROW_ANGLE(obj) = g_ThrowStartAngles[index] + 128;
        if (obj->dirFlags & 1) {
            s16 base;
            u16 facing = *(volatile u16 *)&obj->throwAngle;
            base = g_PlayerXRef[1];
            THROW_ANGLE(obj) = (facing + 64) & 255;
            obj->velX2 = base + 16;
        } else {
            s16 base;
            u16 facing = *(volatile u16 *)&obj->throwAngle;
            base = g_PlayerXRef[1];
            THROW_ANGLE(obj) = (facing - 64) & 255;
            obj->velX2 = base - 16;
        }
        obj->velY2 = g_PlayerY - 16;
        obj->xRef->h.i = obj->velX2 + Math_CosScale(THROW_ANGLE(obj), 12);
        obj->y.h.i = obj->velY2 + Math_SinScale(THROW_ANGLE(obj), 12);
        trail = g_CurrentEffect;
        TRAIL_GAP(trail) = 0;
        TRAIL_ANGLE(trail) = 0;
        trail[12] = 0;
        g_PlayerWallFlags = 0;
        obj->actionFlag = 0;
        obj->substate2++;
        break;
    case 6: {
        s16 *playerY;
        if (obj->dirFlags & 1) {
            obj->velX2 = g_PlayerXRef[1] + 16;
        } else {
            obj->velX2 = g_PlayerXRef[1] - 16;
        }
        playerY = &g_PlayerY; /* g_Player.y.h.i */
        obj->velY2 = *playerY - 16;
        Anim_Tick((Obj *)((u8 *)playerY - 0x16));
        index = (obj->dirFlags << 1) + obj->dirFlags;
        trail = g_CurrentEffect;
        TRAIL_ANGLE(trail) += g_ThrowAngleTable[index];
        if (obj->dirFlags & 1) {
            if (TRAIL_ANGLE(trail) < -64) {
                if (g_PlayerContactState == 4 || g_PlayerContactState == 7) {
                    obj->child->active = g_PlayerWork[6];
                }
                if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked ||
                    g_PlayerActionId >= 2 || g_InputLocked) {
                    u8 *end;
#ifdef VERSION_JP
                    common_SelectMoveAnim((u8 *)&g_Player);
#endif
                    end = g_CurrentEffect;
                    g_PlayerWallFlags = 0;
                    end[12] = 0;
                    g_PlayerWork[0] = 0;
                    obj->state = 2;
                    obj->substate = 0;
                    obj->substate2 = 0;
                } else {
                    u8 *end;
#ifndef VERSION_JP
                    common_SpawnChildGroupAtParent(g_EquippedWeapon, obj);
#endif
                    end = g_CurrentEffect;
                    g_PlayerWallFlags = 0;
                    TRAIL_ANGLE(end) = 0;
                    THROW_ANGLE(obj) -= 64;
                    obj->substate2++;
                }
            }
        } else {
            if (TRAIL_ANGLE(trail) > 64) {
                if (g_PlayerContactState == 4 || g_PlayerContactState == 7) {
                    obj->child->active = g_PlayerWork[6];
                }
                if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked ||
                    g_PlayerActionId >= 2 || g_InputLocked) {
#ifndef VERSION_JP
                    u8 *end = g_CurrentEffect;
                    g_PlayerWallFlags = 0;
                    end[12] = 0;
                    g_PlayerWork[0] = 0;
#endif
                    obj->state = 2;
                    obj->substate = 0;
                    obj->substate2 = 0;
                } else {
                    u8 *end;
#ifndef VERSION_JP
                    common_SpawnChildGroupAtParent(g_EquippedWeapon, obj);
#endif
                    end = g_CurrentEffect;
                    g_PlayerWallFlags = 0;
                    TRAIL_ANGLE(end) = 0;
                    THROW_ANGLE(obj) += 64;
                    obj->substate2++;
                }
            }
        }
        obj->xRef->h.i = obj->velX2 + Math_CosScale((THROW_ANGLE(obj) + TRAIL_ANGLE(g_CurrentEffect)) & 255, 12);
        obj->y.h.i = obj->velY2 + Math_SinScale((THROW_ANGLE(obj) + TRAIL_ANGLE(g_CurrentEffect)) & 255, 12);
        break;
    }
    case 7: {
        Obj *player;
        u16 *direction;
        direction = &g_PlayerDirFlags; /* g_Player.unk2E */
        obj->dirFlags = *direction;
        Player_SelectAnimSeqB(obj);
        player = (Obj *)((u8 *)direction - 0x2E);
        Anim_Step(player, 0);
        if (!(sp_FrameCount & 15)) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 192, 2);
#endif
            Sound_PlayGetChannel(3);
        }
        Anim_Step(player, (THROW_TIME / 4U) & 3);
        {
            u16 flags = obj->dirFlags;
            s16 index;
            /* Reuse v1 for both charge parameters and the doubled direction. */
            {
                register s32 value __asm__("$3") = 10;
                g_BubbleWidth = value;
                value = 2;
                g_BubbleHeight = value;
                value = flags << 1;
                index = flags + value;
            }
            g_BubbleAngle = g_ThrowBubbleAngles[index];
            do {
                THROW_ANGLE(obj) += g_ThrowAngleTable[index];
            } while (0);
            if (THROW_ANGLE(obj) >= 256) {
                THROW_ANGLE(obj) -= 256;
            }
            if (THROW_ANGLE(obj) < 0) {
                THROW_ANGLE(obj) += 256;
            }
        }
        SET_THROW_ORIGIN(obj, work, 0);
        Math_ProjectPolarOffset(&g_BubbleWidth, THROW_ANGLE(obj), &work.offset.x, &work.offset.y);
        obj->xRef->h.i = obj->velX2 + work.offset.x;
        obj->y.h.i = obj->velY2 + work.offset.y;
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked || g_InputLocked) {
            g_PlayerWallFlags = 1;
            g_PlayerWork[0] = 2;
            THROW_TIME = 0;
            obj->substate2 = 0;
        } else {
            THROW_TIME++;
        }
        if (THROW_TIME > 60) {
            THROW_TIME = 0;
            obj->substate2++;
        }
        break;
    }
    case 8: {
        Obj *player;
        u16 *direction;
        direction = &g_PlayerDirFlags; /* g_Player.unk2E */
        obj->dirFlags = *direction;
        Player_SelectAnimSeqB(obj);
        player = (Obj *)((u8 *)direction - 0x2E);
        Anim_Step(player, 0);
        if (!(sp_FrameCount & 15)) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 255, 2);
#endif
            Sound_Play(3, 6);
        }
        Anim_Step(player, (THROW_TIME / 3U) & 3);
        playerFlags = *direction;
        /* Write the refreshed direction before setting the charge parameters. */
        *(volatile u16 *)&obj->dirFlags = playerFlags;
        {
            u16 flags = playerFlags;
            s16 index;
            /* Reuse v1 for both charge parameters and the doubled direction. */
            {
                register s32 value __asm__("$3") = 16;
                g_BubbleWidth = value;
                value = 4;
                g_BubbleHeight = value;
                value = flags << 1;
                index = flags + value;
            }
            g_BubbleAngle = g_ThrowBubbleAngles[index];
            do {
                THROW_ANGLE(obj) += g_ThrowAngleTable[index];
            } while (0);
            if (THROW_ANGLE(obj) >= 256) {
                THROW_ANGLE(obj) -= 256;
            }
            if (THROW_ANGLE(obj) < 0) {
                THROW_ANGLE(obj) += 256;
            }
        }
        SET_THROW_ORIGIN(obj, work, 0);
        Math_ProjectPolarOffset(&g_BubbleWidth, THROW_ANGLE(obj), &work.offset.x, &work.offset.y);
        obj->xRef->h.i = obj->velX2 + work.offset.x;
        obj->y.h.i = obj->velY2 + work.offset.y;
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked || g_InputLocked) {
            g_PlayerWork[0] = 1;
            THROW_TIME = 0;
            g_PlayerWallFlags = 1;
            obj->substate2 = 0;
        }
        THROW_TIME++;
        break;
    }
    }
    if (g_PlayerActionId >= 2) {
        u8 *state;
        g_HeldObj = g_PlayerThrownObj;
        g_PlayerWork[8] = 0;
        state = g_PlayerWork;
        g_PlayerLedgeFlag = 0;
        g_PlayerSubstate = 14;
        g_PlayerSubstate2 = 0;
        g_PlayerSubstate3 = 0;
        *(u16 *)(state + 0x2C) = 13;
        if (*(u16 *)(state + 0x2E) != 13) {
            common_SetAnimFromStatus(obj);
            Anim_Step(obj, 0);
            state = g_PlayerWork;
            *(u16 *)(state + 0x2E) = *(u16 *)(state + 0x2C);
        }
        state = g_PlayerWork;
        trail = g_CurrentEffect;
        *(u16 *)(state + 0x2E) = 0xFFFF;
        g_PlayerWallFlags = 0;
        trail[12] = 0;
        g_PlayerWork[0] = 0;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

/* Run Thrown_Swing while obj[5] (mode) is 0, 1 or 2. */
void Thrown_RunSwingModes(u8 *obj) {
    switch (obj[5]) {
    case 0:
        Thrown_Swing(obj);
        break;
    case 1:
        Thrown_Swing(obj);
        break;
    case 2:
        Thrown_Swing(obj);
        break;
    }
}

/* Object update (like Thrown_UpdateSwingChargeObj): init window (Thrown_InitWindowAbovePlayer), run
   (anim + Thrown_RunSwingModes inlined), on g_PlayerWeaponCancel tear down. */
void Thrown_UpdateSwingObj(u8 *o) {
    if (g_PlayerWeaponCancel != 0) {
        o[4] = 2;
    }
    switch (o[4]) {
    case 0:
#ifdef VERSION_EU
        g_CurrentEffect = o + 0xAC;
        if (o[6] == 0) {
            *(s16 *)(o + 0xB0) = 0;
            *(s16 *)(o + 0xB4) = 0x20;
            *(s16 *)(g_CurrentEffect + 6) = GetClut(0x80, 0x1EF);
            *(s16 *)(g_CurrentEffect + 0xA) = GetClut(0x80, 0x1F0);
            g_BubbleWidth = 0xF;
            g_BubbleHeight = 8;
            g_BubbleAngle = 0x5A;
            *(s8 *)(o + 0xF) = -9;
            o[0xA] = 0;
            (*(S16Pair **)(o + 0x40))->dy = g_Player.xRef->h.i;
            *(s16 *)(o + 0x16) = g_Player.y.h.i - 0x10;
            (*(S16Pair **)(o + 0x44))->dy = g_Player.xRef2->h.i;
            *(s16 *)(o + 0x80) = 0;
            *(s16 *)(o + 0x82) = 0;
            *(s16 *)(o + 0x2E) = 0;
            o[1] = 1;
            o[6] = 0;
        }
#else
        Thrown_InitWindowAbovePlayer(o);
#endif
        o[4]++;
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        switch (o[5]) {
        case 0:
            Thrown_Swing(o);
            break;
        case 1:
            Thrown_Swing(o);
            break;
        case 2:
            Thrown_Swing(o);
            break;
        }
        break;
    case 2:
        g_CurrentEffect[0xC] = 0;
        *g_PlayerWork = 0;
        if (--g_PlayerActiveWeapons < 0) {
            g_PlayerActiveWeapons = 0;
        }
        o[4] = 3;
        break;
    case 3:
        PoolEC_Free(o);
        break;
    }
}

/* If obj[6] == 0: clear halfword 0x22 and call Thrown_StartAtPlayer(obj, g_EquippedWeapon - 5). */
void Thrown_InitStateFromC61A(u8 *obj) {
    if (obj[6] == 0) {
        *(s16 *)(obj + 0x22) = 0;
        Thrown_StartAtPlayer(obj, g_EquippedWeapon - 5);
    }
}

extern u8 g_TargetableTypes[];

/* Local stack layout keeping target, origin and the 64-slot candidate list at their retail offsets. */
typedef struct {
    SVec2 target;   /* 0x00 */
    s32 pad4;       /* 0x04 */
    SVec2 origin;   /* 0x08 */
    s32 padC;       /* 0x0C */
    Obj *list[64];  /* 0x10 */
} SelectWork;

/* Sort nearby active objects by descending Y and select the first within the angle window. */
s16 Obj_PickNearestInAngle(u8 *arg) {
    Obj *obj = (Obj *)arg;
    SelectWork work;
    Obj *cand;
    Obj *tmp;
    Obj **queue;
    s16 i;
    s16 v;
    s16 count;
    s16 bestIdx;
    s16 bestY;
    s16 y;
    s16 hits;

    queue = (Obj **)sp_VisList;
    sp_ScanCount = sp_VisListCount;
    for (i = 0; i < 64; i++) {
        work.list[i] = NULL;
    }

    count = 0;
    while (sp_ScanCount != 0) {
        /* Assigned at the head of the loop so GCC hoists both bounds together. */
        s32 limitX = 0x80;
        s32 limitY = 0x90;
        cand = *queue++;
        sp_ScanCount--;
        if (cand->active & 1) {
            if (g_TargetableTypes[cand->type] != 0) {
                hits = 0;
                v = obj->xRef2->h.i - cand->xRef2->h.i + 0x2D;
                if ((u16)v < 0x5A) {
                    hits++;
                }
                if (obj->dirFlags & 1) {
                    v = obj->xRef->h.i - cand->xRef->h.i;
                } else {
                    v = cand->xRef->h.i - obj->xRef->h.i;
                }
                if ((u16)v < limitX) {
                    hits++;
                }
                v = obj->y.h.i - cand->y.h.i + 0x20;
                if ((u16)v < limitY) {
                    hits++;
                }
                if (hits == 3) {
                    work.list[count] = cand;
                    count++;
                }
            }
        }
    }

    for (v = 0; v < count; v++) {
        bestIdx = v;
        bestY = work.list[v]->y.h.i;
        for (i = v; i < count; i++) {
            y = work.list[i]->y.h.i;
            if (bestY < y) {
                bestIdx = i;
                bestY = y;
            }
        }
        tmp = work.list[v];
        work.list[v] = work.list[bestIdx];
        work.list[bestIdx] = tmp;
    }

    if (count == 0) {
        return 0;
    }

    /* Prevent cse2 from folding the hoisted doubled margin to 40: cse1 removes
       the contradictory inner checks, cse2 stops at the merge label before
       folding the shift, and post-cse2 jump optimization removes the dead
       branch so combine simplifies the sign-extended shift to a single shift. */
    {
        s32 b = 0;
        if (count == 1) {
            if (count != 1) {
                b = 1;
            }
        } else {
            if (count == 1) {
                b = 1;
            }
        }
        v = 20;
        if (b) {
            v = 1;
        }
    }

    work.origin.x = obj->xRef->h.i;
    work.origin.y = obj->y.h.i;
    for (i = 0; work.list[i] != NULL; i++) {
        work.target.x = work.list[i]->xRef->h.i;
        work.target.y = work.list[i]->y.h.i;
        y = Math_AngleBetween(work.origin, work.target);
        if (((u16)(v + (y - *(u16 *)&obj->throwAngle)) & 0xFF) < (v << 1)) {
            *(s16 *)&obj->actionId = y;
            if (obj->y.h.i < work.target.y) {
                return 2;
            }
            return 1;
        }
    }
    return 0;
}

/* Check whether the player is within both coordinate bounds of the object. */
s32 Obj_IsPlayerInBounds(Obj *obj, s16 rx, s16 ry) {
    if ((u16)(rx + (g_PlayerXRef[1] - obj->xRef->h.i)) <= rx * 2) {
        return (u16)(ry + (g_PlayerY - obj->y.h.i)) <= ry * 2;
    }
    return 0;
}

/* Probably the angle/direction from obj to the player in the x/pos.y plane
   (both points passed by value as packed s16 pairs). */
s16 Obj_AngleToPlayer(Obj *obj) {
    SVec2 b;
    SVec2 a;
    a.x = obj->xRef->h.i;
    a.y = obj->y.h.i;
    b.x = g_Player.xRef->h.i;
    b.y = g_Player.y.h.i;
    return Math_AngleBetween(a, b);
}

extern void common_SelectMoveAnim(u8 *);
extern u8 g_PlayerWeaponBusy;

/* Slow the airborne object, trigger landing effects and report the end of flight. */
s32 Thrown_Flight(Obj *obj) {
    u16 terrain;
    s32 type;
    s32 done = 0;

    obj->rotX = 0x200;
    obj->rotY = (obj->rotY + 0x100) & 0xFFF;
    *(s16 *)obj->padA8 -= 0x200;
    obj->velX = Math_CosScale(obj->throwAngle, *(s16 *)obj->padA8);
    obj->velY = Math_SinScale(obj->throwAngle, *(s16 *)obj->padA8);
    Obj_ApplyVelocity(obj);
    if (obj->active == 1 && Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
        Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#ifndef VERSION_JP
        terrain = sp_GroundAttr;
        type = (terrain >> 5) & 15;
        if (!(terrain & 0x3000) && type < 4 && type != 0) {
            common_SpawnStage1Effect0C(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, (u8)obj->dirFlags);
        }
#endif
        Sound_PlayGetChannel(5);
        *(s16 *)obj->padA8 = 0x4FF;
    }
    g_PlayerRotZ = 0;
    if (*(s16 *)obj->padA8 < 0x500) {
        u16 flags = obj->dirFlags;
        s16 index;
        u16 angle;
        u8 *state;
        index = (flags << 1) + flags;
        angle = g_ThrowStartAngles[index];
        state = g_PlayerWork;
        *(u16 *)&obj->throwAngle = angle;
        g_PlayerWallFlags = 0;
        state[0] = 0;
        common_SelectMoveAnim((u8 *)obj);
        done = 1;
    }
    return done;
}

extern s16 Obj_PickNearestInAngle(u8 *);

/* Set the timer after target selection and return 1 for a target with greater Y. */
s32 Thrown_SetTimerForTarget(u8 *obj) {
    s32 r = 0;
    switch (Obj_PickNearestInAngle(obj)) {
    case 0:
    case 1:
        *(s16 *)(obj + 0x20) = 5;
        break;
    case 2:
        *(s16 *)(obj + 0x20) = 5;
        r = 1;
        break;
    }
    return r;
}

/* Select a direction and start phase 3 for a target with greater Y, otherwise phase 2. */
void Thrown_SelectPhaseByTargetY(Obj *obj) {
    u16 flags = obj->dirFlags;
    s16 index;
    s16 result;

    index = flags + (flags << 1);
    Player_SelectAnimTable(obj);
    Anim_Step(&g_Player, 0);
    *(u16 *)&obj->actionId = g_ThrowStartAngles[index];
    switch (obj->dirFlags & 7) {
    case 0:
    case 2:
        *(s16 *)&obj->throwAngle = 0;
        break;
    case 1:
    case 3:
        *(s16 *)&obj->throwAngle = 0x7F;
        break;
    case 4:
        *(s16 *)&obj->throwAngle = 0x20;
        break;
    case 5:
        *(s16 *)&obj->throwAngle = 0x60;
        break;
    case 6:
    case 7:
        *(s16 *)&obj->throwAngle = 0x40;
        break;
    }
    obj->limitY = 2;
    g_PlayerRotZ = 0;
    {
        s32 r = 0;
        switch (Obj_PickNearestInAngle((u8 *)obj)) {
        case 0:
        case 1:
            obj->timer = 5;
            break;
        case 2:
            obj->timer = 5;
            r = 1;
            break;
        }
        result = r;
    }
    if (!result) {
        obj->substate2 = 2;
    } else {
        obj->substate2 = 3;
    }
}

/* Test whether the player's mode blocks the transition in Thrown_SelectNextPlayerMode. */
s16 Player_IsModeBlockingThrown(void) {
    s16 result = 0;

    switch (g_PlayerSubstate) {
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 21:
    case 22:
    case 23:
    case 27:
    case 29:
    case 30:
    case 32:
    case 33:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 46:
    case 47:
    case 48:
    case 51:
    case 52:
    case 53:
    case 54:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 69:
        result++;
        break;
    }
    return result;
}

/* Select the next player mode or send this object to teardown. */
void Thrown_SelectNextPlayerMode(Obj *obj) {
    if (g_PlayerContactState == 4 || g_PlayerContactState == 7) {
        s8 *state = (s8 *)g_PlayerWork;
        if (!state[4]) {
            g_PlayerWeaponBusy = 1;
            state[0] = 2;
            obj->substate = 1;
            g_PlayerSubstate = 24;
            g_PlayerSubstate2 = 1;
            return;
        }
    } else {
        s16 result = 0;

        switch (g_PlayerSubstate) {
        case 5:
        case 6:
        case 7:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 21:
        case 22:
        case 23:
        case 27:
        case 29:
        case 30:
        case 32:
        case 33:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 46:
        case 47:
        case 48:
        case 51:
        case 52:
        case 53:
        case 54:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 69:
            result++;
            break;
        }
        if (!result) {
            obj->substate = 0;
            g_PlayerWeaponBusy = 1;
            g_PlayerWork[0] = 2;
            switch (g_PlayerGroundState) {
            case 0:
                g_PlayerSubstate = 3;
                g_PlayerSubstate2 = 1;
                break;
            case 1:
                g_PlayerRotZ = 0;
                g_PlayerSubstate = 4;
                if (g_PlayerWork[8]) {
                    g_PlayerSubstate2 = 2;
                } else {
                    g_PlayerSubstate2 = 1;
                }
                break;
            case 2:
                g_PlayerSubstate = 4;
                g_PlayerRotZ = 0;
                g_PlayerSubstate2 = 3;
                break;
            }
            return;
        }
    }
    obj->state = 2;
    obj->substate = 0;
    obj->substate2 = 0;
}

/* Advance the throw, flight, return and charge phases. */
void Thrown_Update(u8 *raw) {
    Obj *obj = (Obj *)raw;
    ThrowWork work;
    s16 index, result;
    u16 playerFlags;
    u8 mode;
    Obj *held;
    u8 *state;
    s32 type;

    switch (obj->substate2) {
    case 0:
        {
            /* Reuse v0 for the flag, then reload the direction for the state byte. */
            register u16 value __asm__("$2") = g_PlayerDirFlags;
            u8 *start = g_PlayerWork;
            obj->dirFlags = value;
            value = 1;
            g_PlayerWallFlags = value;
            start[7] = *(volatile u16 *)&obj->dirFlags;
        }
        index = (obj->dirFlags << 1) + obj->dirFlags;
        result = g_ThrowStartAngles[index];
        obj->active = 2;
        {
            u8 *target = g_PlayerWork;
            THROW_ANGLE(obj) = result;
            *(u16 *)(target + 0x22) = 0;
        }
        g_BubbleHeight = 0;
        THROW_SPEED(obj) = 0;
        /* Clear the saved object state before reading the mode. */
        *(volatile s16 *)&obj->animIndex = 0;
        obj->brightness = 0;
        obj->brightness = g_PlayerContactState;
        switch (obj->brightness) {
        case 4:
            {
                /* Keep the held object in v0 for mode 4 and v1 for mode 7. */
                register Obj *first __asm__("$2") = g_LinkedObj;
                obj->animIndex = first->active;
                first->active = 2;
            }
            obj->child = g_LinkedObj;
            break;
        case 7:
            held = g_LinkedObj;
            obj->animIndex = held->active;
            held->active = 5;
            obj->child = g_LinkedObj;
            break;
        }
        SET_THROW_ORIGIN(obj, work, 32);
        obj->xRef->h.i = obj->velX2 + Math_CosScale((THROW_ANGLE(obj) + 128) & 0xFF, 16);
        /* Store Y before fetching the player's other coordinate. */
        *(volatile s16 *)&obj->y.h.i = obj->velY2 + Math_SinScale((THROW_ANGLE(obj) + 128) & 0xFF, 16);
        obj->xRef2->h.i = g_PlayerZRef[1];
        obj->actionFlag = 1;
        obj->boxHalfW = 6;
        obj->boxHalfH = 6;
        obj->boxW = 12;
        obj->boxH = 12;
        mode = g_PlayerWork[0];
        switch (mode) {
        case 2:
            THROW_SPEED(obj) = 0x1600;
            Sound_Play(3, 2);
            /* Preserve the initial write before checking the override. */
            *(volatile s16 *)&obj->health = 1;
            if (g_EquippedWeapon - 5 == 2) {
                obj->health = 2;
            }
            break;
        case 1:
            THROW_SPEED(obj) = 0x1A00;
            Sound_Play(3, 8);
            obj->health = 2;
            break;
        }
        obj->velX = Math_CosScale(obj->throwAngle, THROW_SPEED(obj));
        obj->velY = Math_SinScale(obj->throwAngle, THROW_SPEED(obj));
        {
            u8 *flight = g_PlayerWork;
            *(u16 *)(flight + 0x28) = 0xFFFF;
            *(u16 *)(flight + 0x2A) = 0xFFFF;
        }
        Player_SelectAnimSeqB(obj);
        Anim_Step(&g_Player, 0);
        obj->substate2++;
        state = g_PlayerWork;
        THROW_ANGLE(obj) += 128;
        *(u16 *)(state + 0x2E) = 0xFFFF;
#ifdef VERSION_JP
        common_SpawnRandomBurstOffset(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#else
        common_SpawnChildGroupAtParent(g_EquippedWeapon, obj);
#endif
        break;
    case 1:
        if (obj->dirFlags & 1) {
            obj->rotY = (obj->rotY + 0x300) & 0xFFF;
        } else {
            obj->rotY = (obj->rotY - 0x300) & 0xFFF;
        }
        obj->rotX = 0x100;
        obj->rot = 0;
        Anim_Tick(&g_Player);
        SET_THROW_ORIGIN(obj, work, 32);
        obj->xRef->h.i = obj->velX2 + Math_CosScale(obj->throwAngle, 16);
        obj->y.h.i = obj->velY2 + Math_SinScale(obj->throwAngle, 16);
        index = (obj->dirFlags << 1) + obj->dirFlags;
        THROW_ANGLE(obj) += g_ThrowAngleTable[index];
        if (obj->dirFlags & 1) {
            if (THROW_ANGLE(obj) < g_ThrowAngleTable[index + 1] + 64) {
                Thrown_SelectPhaseByTargetY(obj);
            }
        } else if (THROW_ANGLE(obj) > g_ThrowAngleTable[index + 1] + 192) {
            Thrown_SelectPhaseByTargetY(obj);
        }
#ifdef VERSION_JP
        common_SpawnRandomBurstOffset(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
        break;
    case 2:
        if (obj->limitY > 0 && --obj->limitY <= 0) {
            obj->active = 1;
        }
        if (obj->dirFlags & 1) {
            obj->rotY = (obj->rotY + 0x300) & 0xFFF;
        } else {
            obj->rotY = (obj->rotY - 0x300) & 0xFFF;
        }
        obj->rotX = (obj->rotX - 0x80) & 0xFFF;
        if (obj->dirFlags & 1) {
            THROW_ANGLE(obj) = (THROW_ANGLE(obj) - 2) & 0xFF;
            if (THROW_ANGLE(obj) < THROW_GOAL(obj)) {
                THROW_ANGLE(obj) = (u8)THROW_GOAL(obj);
            }
        } else {
            THROW_ANGLE(obj) = (THROW_ANGLE(obj) + 2) & 0xFF;
            if (THROW_ANGLE(obj) > THROW_GOAL(obj)) {
                THROW_ANGLE(obj) = (u8)THROW_GOAL(obj);
            }
        }
        if (--obj->timer <= 0) {
            obj->timer = 5;
            {
                s32 r = 0;
                switch (Obj_PickNearestInAngle((u8 *)obj)) {
                case 0:
                case 1:
                    obj->timer = 5;
                    break;
                case 2:
                    obj->timer = 5;
                    r = 1;
                    break;
                }
                result = r;
            }
            if (!result) {
                obj->substate2 = 2;
            } else {
                obj->substate2 = 3;
            }
        }
        if ((s16)Thrown_Flight(obj)) {
            if (obj->dirFlags & 1) {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) - 64) & 0xFF;
            } else {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) + 64) & 0xFF;
            }
            obj->substate2 = 4;
            obj->timer = 0;
            *(u16 *)(g_PlayerWork + 0x2E) = 255;
        }
#ifdef VERSION_JP
        common_SpawnRandomBurstOffset(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
        break;
    case 3:
        if (obj->limitY > 0 && --obj->limitY <= 0) {
            obj->active = 1;
        }
        if (obj->dirFlags & 1) {
            obj->rotY = (obj->rotY + 0x300) & 0xFFF;
        } else {
            obj->rotY = (obj->rotY - 0x300) & 0xFFF;
        }
        obj->rotX = (obj->rotX - 0x80) & 0xFFF;
        if (obj->dirFlags & 1) {
            THROW_ANGLE(obj) = (THROW_ANGLE(obj) + 2) & 0xFF;
            if (THROW_ANGLE(obj) > THROW_GOAL(obj)) {
                THROW_ANGLE(obj) = (u8)THROW_GOAL(obj);
            }
        } else {
            THROW_ANGLE(obj) = (THROW_ANGLE(obj) - 2) & 0xFF;
            if (THROW_ANGLE(obj) < THROW_GOAL(obj)) {
                THROW_ANGLE(obj) = (u8)THROW_GOAL(obj);
            }
        }
        if (--obj->timer <= 0) {
            obj->timer = 5;
            {
                s32 r = 0;
                switch (Obj_PickNearestInAngle((u8 *)obj)) {
                case 0:
                case 1:
                    obj->timer = 5;
                    break;
                case 2:
                    obj->timer = 5;
                    r = 1;
                    break;
                }
                result = r;
            }
            if (!result) {
                obj->substate2 = 2;
            } else {
                obj->substate2 = 3;
            }
        }
        if ((s16)Thrown_Flight(obj)) {
            if (obj->dirFlags & 1) {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) + 64) & 0xFF;
            } else {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) - 64) & 0xFF;
            }
            obj->substate2 = 4;
            obj->timer = 0;
            *(u16 *)(g_PlayerWork + 0x2E) = 255;
        }
#ifdef VERSION_JP
        common_SpawnRandomBurstOffset(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
        break;
    case 4:
        if (obj->dirFlags & 1) {
            obj->rotY = (obj->rotY + 0x300) & 0xFFF;
        } else {
            obj->rotY = (obj->rotY - 0x300) & 0xFFF;
        }
        obj->rotX = (obj->rotX - 0x80) & 0xFFF;
        if (--obj->timer <= 0) {
            /* Sign-extend the new direction in v0 while v1 goes from the
               timer value to the old angle. */
            register s32 aim __asm__("$2");
            work.origin.x = obj->xRef->h.i;
            work.origin.y = obj->y.h.i;
            work.target.x = g_PlayerXRef[1];
            work.target.y = g_PlayerY;
            result = Math_AngleBetween(work.origin, work.target);
            {
                register s32 value __asm__("$3") = 2;
                obj->timer = value;
                aim = result;
                value = (u16)THROW_ANGLE(obj);
                THROW_GOAL(obj) = (aim - value) & 255;
            }
        }
        if (THROW_GOAL(obj) < 128) {
            THROW_ANGLE(obj) = (THROW_ANGLE(obj) + 10) & 0xFF;
        } else {
            THROW_ANGLE(obj) = (THROW_ANGLE(obj) - 10) & 0xFF;
        }
        THROW_SPEED(obj) += 128;
        if (THROW_SPEED(obj) > 0x1A00) {
            THROW_SPEED(obj) = 0x1A00;
        }
        obj->velX = Math_CosScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        obj->velY = Math_SinScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        Obj_ApplyVelocity(obj);
        {
            s16 hit;
            /* Keep the shared range limit in a0 and the second test in v0. */
            register s32 outside __asm__("v0");
            register s32 limit __asm__("a0") = 32 * 2;
            if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 32) > limit ||
                (outside = (u16)(g_PlayerY - obj->y.h.i + 32) > limit)) {
                hit = 0;
            } else {
                hit = 1;
            }
            if (hit) {
                THROW_SPEED(obj) = 0x1A00;
                obj->substate2 = 6;
            }
        }
#ifdef VERSION_JP
        common_SpawnRandomBurstOffset(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
        break;
    case 6:
        work.origin.x = obj->xRef->h.i;
        work.origin.y = obj->y.h.i;
        work.target.x = g_PlayerXRef[1];
        work.target.y = g_PlayerY;
        THROW_ANGLE(obj) = Math_AngleBetween(work.origin, work.target);
        if (obj->dirFlags & 1) {
            obj->rotY = (obj->rotY + 0x300) & 0xFFF;
        } else {
            obj->rotY = (obj->rotY - 0x300) & 0xFFF;
        }
        obj->rotX = (obj->rotX - 0x80) & 0xFFF;
        obj->velX = Math_CosScale(obj->throwAngle, THROW_SPEED(obj));
        obj->velY = Math_SinScale(obj->throwAngle, THROW_SPEED(obj));
        Obj_ApplyVelocity(obj);
        {
            s16 hit;
            /* Keep the shared range limit in a0 and the second test in v0. */
            register s32 outside __asm__("v0");
            register s32 limit __asm__("a0") = 16 * 2;
            if ((u16)(g_PlayerXRef[1] - obj->xRef->h.i + 16) > limit ||
                (outside = (u16)(g_PlayerY - obj->y.h.i + 16) > limit)) {
                hit = 0;
            } else {
                hit = 1;
            }
            if (!hit) {
#ifdef VERSION_JP
                common_SpawnRandomBurstOffset(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
                break;
            }
        }
        obj->actionFlag = 0;
        g_PlayerWallFlags = 0;
        THROW_ANGLE(obj) = (THROW_ANGLE(obj) - 64) & 0xFF;
        obj->substate2++;
        type = g_EquippedWeapon - 5;
        if (obj->brightness == 7) {
            obj->child->active = obj->animIndex;
            obj->brightness = 0;
        }
        if (obj->brightness == 4 && obj->child->type == 29) {
            obj->child->active = obj->animIndex;
            obj->brightness = 0;
        }
#ifdef VERSION_JP
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked ||
            g_PlayerActionId >= 2 || g_PlayerWeaponBusy || g_InputLocked || (u32)type >= 4) {
#else
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked ||
            g_PlayerActionId >= 2 || g_PlayerWeaponBusy || g_InputLocked || (u32)type >= 4 ||
            (u32)(g_PlayerOutfit - 1) < 2 || g_PlayerWeaponCancel) {
#endif
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
        } else {
            Thrown_SelectNextPlayerMode(obj);
        }
#ifdef VERSION_JP
        common_SpawnRandomBurstOffset(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
#endif
        break;
    case 7: {
        /* Reuse s0 for the player base once the direction field is read. */
        register Obj *player __asm__("$16");
        u16 *direction;
        if (obj->dirFlags & 1) {
            obj->rotY = (obj->rotY + 0x300) & 0xFFF;
        } else {
            obj->rotY = (obj->rotY - 0x300) & 0xFFF;
        }
        obj->rot = 0;
        obj->rotX = 0x200;
        direction = &g_PlayerDirFlags; /* g_Player.unk2E */
        obj->dirFlags = *direction;
        Player_SelectAnimSeqB(obj);
        player = (Obj *)((u8 *)direction - 0x2E);
        Anim_Step(player, 0);
        if (!(sp_FrameCount & 15)) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 192, 2);
#endif
            Sound_PlayGetChannel(3);
        }
        Anim_Step(player, (THROW_TIME / 4U) & 3);
        {
            u16 flags = obj->dirFlags;
            s16 index;
            /* Reuse v1 for both charge parameters and the doubled direction. */
            {
                register s32 value __asm__("$3") = 10;
                g_BubbleWidth = value;
                value = 2;
                g_BubbleHeight = value;
                value = flags << 1;
                index = flags + value;
            }
            g_BubbleAngle = g_ThrowBubbleAngles[index];
            do {
                THROW_ANGLE(obj) += g_ThrowAngleTable[index];
            } while (0);
            if (THROW_ANGLE(obj) >= 256) {
                THROW_ANGLE(obj) -= 256;
            }
            if (THROW_ANGLE(obj) < 0) {
                THROW_ANGLE(obj) += 256;
            }
        }
        SET_THROW_ORIGIN(obj, work, 0);
        Math_ProjectPolarOffset(&g_BubbleWidth, THROW_ANGLE(obj), &work.offset.x, &work.offset.y);
        obj->xRef->h.i = obj->velX2 + work.offset.x;
        obj->y.h.i = obj->velY2 + work.offset.y;
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked || g_InputLocked) {
            g_PlayerWeaponBusy = 0;
            g_PlayerWork[0] = 2;
            THROW_TIME = 0;
            obj->substate2 = 0;
        } else {
            THROW_TIME++;
        }
        if (THROW_TIME > 60) {
            THROW_TIME = 0;
            obj->substate2++;
        }
        break;
    }
    case 8: {
        /* Keep the player in s2 because the direction in s0 is needed again. */
        register Obj *player __asm__("$18");
        u16 *direction;
        if (obj->dirFlags & 1) {
            obj->rotY = (obj->rotY + 0x300) & 0xFFF;
        } else {
            obj->rotY = (obj->rotY - 0x300) & 0xFFF;
        }
        obj->rot = 0;
        obj->rotX = 0x200;
        direction = &g_PlayerDirFlags; /* g_Player.unk2E */
        obj->dirFlags = *direction;
        Player_SelectAnimSeqB(obj);
        player = (Obj *)((u8 *)direction - 0x2E);
        Anim_Step(player, 0);
        if (!(sp_FrameCount & 15)) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 255, 2);
#endif
            Sound_Play(3, 6);
        }
        Anim_Step(player, (THROW_TIME / 3U) & 3);
        playerFlags = *direction;
        /* Write the refreshed direction before setting the charge parameters. */
        *(volatile u16 *)&obj->dirFlags = playerFlags;
        {
            u16 flags = playerFlags;
            s16 index;
            /* Reuse v1 for both charge parameters and the doubled direction. */
            {
                register s32 value __asm__("$3") = 16;
                g_BubbleWidth = value;
                value = 4;
                g_BubbleHeight = value;
                value = flags << 1;
                index = flags + value;
            }
            g_BubbleAngle = g_ThrowBubbleAngles[index];
            do {
                THROW_ANGLE(obj) += g_ThrowAngleTable[index];
            } while (0);
            if (THROW_ANGLE(obj) >= 256) {
                THROW_ANGLE(obj) -= 256;
            }
            if (THROW_ANGLE(obj) < 0) {
                THROW_ANGLE(obj) += 256;
            }
        }
        SET_THROW_ORIGIN(obj, work, 0);
        Math_ProjectPolarOffset(&g_BubbleWidth, THROW_ANGLE(obj), &work.offset.x, &work.offset.y);
        obj->xRef->h.i = obj->velX2 + work.offset.x;
        obj->y.h.i = obj->velY2 + work.offset.y;
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked || g_InputLocked) {
            g_PlayerWeaponBusy = 0;
            g_PlayerWork[0] = 1;
            THROW_TIME = 0;
            obj->substate2 = 0;
        }
        THROW_TIME++;
        break;
    }
    }
    if (obj->timer2 && --obj->timer2 <= 0) {
        obj->active = 1;
    }
    if (obj->scriptControl) {
        obj->scriptControl = 0;
        obj->timer2 = 5;
    }
}

/* Run Thrown_Update while obj[5] (mode) is 0, 1 or 2. */
void Thrown_RunUpdateModes(u8 *obj) {
    switch (obj[5]) {
    case 0:
        Thrown_Update(obj);
        break;
    case 1:
        Thrown_Update(obj);
        break;
    case 2:
        Thrown_Update(obj);
        break;
    }
}

/* Object update for another script-driven character: init (Thrown_InitStateFromC61A
   inlined), run (anim + Thrown_RunUpdateModes inlined), on g_PlayerWeaponCancel decrement
   g_PlayerActiveWeapons and free. */
void Thrown_UpdateAndTeardown(u8 *o) {
    if (g_PlayerWeaponCancel != 0) {
        o[4] = 2;
    }
    switch (o[4]) {
    case 0:
        if (o[6] == 0) {
            *(s16 *)(o + 0x22) = 0;
            Thrown_StartAtPlayer(o, g_EquippedWeapon - 5);
        }
        o[4]++;
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        switch (o[5]) {
        case 0:
            Thrown_Update(o);
            break;
        case 1:
            Thrown_Update(o);
            break;
        case 2:
            Thrown_Update(o);
            break;
        }
        break;
    case 2:
        if (--g_PlayerActiveWeapons < 0) {
            g_PlayerActiveWeapons = 0;
        }
        o[4] = 3;
        break;
    case 3:
        PoolEC_Free(o);
        break;
    }
}

extern u8 *sp_PlayerAnimTable;

/* Start the animation at the player’s position and reset the motion fields. */
void Thrown_StartAtPlayer(u8 *obj, s32 animation) {
    /* Keep both reads of the scratchpad table pointer. */
    u8 *volatile *table = &sp_PlayerAnimTable;
    u8 *offsets = *table;
    u8 *base = *table;
    /* The unsigned shift preserves the original address calculation. */
    s32 offset = *(s32 *)((u32)offsets + ((u32)animation << 2) + 4);
    u8 layer;

    obj[0xA4] = 1;
    *(u8 **)(obj + 0xA0) = base + offset;
    layer = g_PlayerDepth;
    obj[0xA] = 0x11;
    obj[0xF] = layer - 2;
    *(s16 *)(obj + 0x12) = g_PlayerX;
    *(s16 *)(obj + 0x16) = g_PlayerY;
    *(s16 *)(obj + 0x1A) = g_PlayerZ;
    *(s32 *)(obj + 0x84) = 0;
    *(s32 *)(obj + 0x88) = 0;
    *(s32 *)(obj + 0x8C) = 0;
}

extern s32 csqrt(s32);

extern s32 abs(s32);

/* Calculate the distance to the player in the horizontal and vertical plane. */
s16 Obj_DistanceToPlayer(Obj *obj) {
    s32 dx = obj->xRef->h.i - g_PlayerXRef[1];
    s32 dy;
    s32 horizontal;

    dx = abs(dx);
    horizontal = dx * dx;
    dy = obj->y.h.i - g_PlayerY;
    dy = abs(dy);
    return (s16)(csqrt((horizontal + dy * dy) * 4096) >> 12);
}

/* Identical copy of Thrown_InitWindowAbovePlayer (window setup for another object type). */
void Thrown_InitWindowAbovePlayer2(u8 *o) {
#ifdef VERSION_EU
    g_CurrentEffect = o + 0xAC;
    if (o[6] == 0) {
        *(s16 *)(o + 0xB0) = 0;
        *(s16 *)(o + 0xB4) = 0x20;
        *(s16 *)(g_CurrentEffect + 6) = GetClut(0x80, 0x1EF);
        *(s16 *)(g_CurrentEffect + 0xA) = GetClut(0x80, 0x1F0);
        g_BubbleWidth = 0xF;
        g_BubbleHeight = 8;
        g_BubbleAngle = 0x5A;
        *(s8 *)(o + 0xF) = -9;
        o[0xA] = 0;
        (*(S16Pair **)(o + 0x40))->dy = g_Player.xRef->h.i;
        *(s16 *)(o + 0x16) = g_Player.y.h.i - 0x10;
        (*(S16Pair **)(o + 0x44))->dy = g_Player.xRef2->h.i;
        *(s16 *)(o + 0x80) = 0;
        *(s16 *)(o + 0x82) = 0;
        *(s16 *)(o + 0x2E) = 0;
        o[1] = 1;
        o[6] = 0;
    }
#else
    u8 *p;
    s32 v;
    g_CurrentEffect = o + 0xAC;
    if (o[6] == 0) {
        if (GetGraphType() == 1 || GetGraphType() == 2) {
        }
        p = g_CurrentEffect;
        *(s16 *)(o + 0xB0) = 0;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            v = 0x80;
        } else {
            v = 0x20;
        }
        *(s16 *)(p + 8) = v;
        *(s16 *)(g_CurrentEffect + 6) = GetClut(0x80, 0x1EF);
        *(s16 *)(g_CurrentEffect + 0xA) = GetClut(0x80, 0x1F0);
        g_BubbleWidth = 0xF;
        g_BubbleHeight = 8;
        g_BubbleAngle = 0x5A;
        *(s8 *)(o + 0xF) = -9;
        o[0xA] = 0;
        (*(S16Pair **)(o + 0x40))->dy = g_Player.xRef->h.i;
        *(s16 *)(o + 0x16) = g_Player.y.h.i - 0x10;
        (*(S16Pair **)(o + 0x44))->dy = g_Player.xRef2->h.i;
        *(s16 *)(o + 0x80) = 0;
        *(s16 *)(o + 0x82) = 0;
        *(s16 *)(o + 0x2E) = 0;
        o[1] = 1;
        o[6] = 0;
    }
#endif
}

extern s32 g_PlayerOriginX; /* player 0x30 */
extern s32 g_PlayerOriginY; /* player 0x34 */
extern s32 g_PlayerAttachObj;
extern s16 g_PlayerGrappleDist, g_PlayerGrappleAngle;

/* Set the target position, distance and direction for the next motion phase. */
void Thrown_SetNextMotionTarget(Obj *obj) {
    g_CurrentEffect[0xD] = 0;
    Sound_PlayGetChannel(0x26);
    g_Player.padC8[0] = 1; /* g_PlayerAltClutFlag */
    g_Player.originX = obj->xRef->h.i;
    g_Player.originY = obj->y.h.i + 4;
    {
        s32 dx = obj->xRef->h.i - g_PlayerXRef[1];
        s32 dy;
        s32 horizontal;

        dx = abs(dx);
        horizontal = dx * dx;
        dy = obj->y.h.i - g_PlayerY;
        dy = abs(dy);
        g_PlayerGrappleDist = (s16)(csqrt((horizontal + dy * dy) * 4096) >> 12);
    }
    if (!g_PlayerGroundState) {
        g_PlayerGrappleDist -= 16;
    }
    if (g_PlayerGrappleDist < 40) {
        g_PlayerGrappleDist = 40;
    }
    g_PlayerGrappleAngle = Obj_AngleToPlayer(obj);
    obj->parent = (Obj *)g_PlayerAttachObj;
    obj->substate = 3;
    obj->substate2 = 0;
}

extern s16 Coll_RecordFirstGroundSpan(Obj *, s32, s32);

/* Handle landing and start the next phase if the reach check fails. */
s32 Thrown_LandOrCatch(Obj *obj) {
    s16 reached;
    u16 ground;
    u16 terrain;
    s32 type;

    if (obj->active == 1 && Coll_ProbeSideB((u8 *)obj, obj->xRef->h.i, obj->y.h.i)) {
        obj->active = 2;
        obj->actionFlag = 0;
        obj->hitFlag = 0;
        if (!g_PlayerContactState) {
            ground = sp_GroundAttr;
            if (!(ground & 0x800)) {
                if (ground & 2) {
                    obj->hitFlag = 1;
                }
            }
        }
#ifndef VERSION_JP
        terrain = sp_GroundAttr;
        type = (terrain >> 5) & 15;
        if (!(terrain & 0x3000) && type < 4 && type != 0) {
            common_SpawnStage1Effect0C(obj->xRef->h.i, obj->y.h.i, obj->xRef2->h.i, (u8)obj->dirFlags);
        }
#endif
        Effect_Spawn(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        Sound_PlayGetChannel(5);
        *(s16 *)obj->padA8 = 0x4FF;
    }
    if (obj->hitFlag && g_PlayerContactState != 4 && g_PlayerContactState != 7) {
        reached = 0;
        switch ((s8)g_PlayerWork[7]) {
        case 0:
        case 2:
            if (Coll_RecordFirstGroundSpan(&g_Player, (s16)(g_PlayerXRef[1] + 16), (s16)(g_PlayerY + g_PlayerBoxHalfH))) {
                obj->hitFlag = 0;
                reached++;
            }
            break;
        case 1:
        case 3:
            if (Coll_RecordFirstGroundSpan(&g_Player, (s16)(g_PlayerXRef[1] - 16), (s16)(g_PlayerY + g_PlayerBoxHalfH))) {
                obj->hitFlag = 0;
                reached++;
            }
            break;
        }
        if (!reached) {
            Thrown_SetNextMotionTarget(obj);
            return 1;
        }
    } else {
        obj->hitFlag = 0;
    }
    return 0;
}

/* Advance the object's outward swing, return and charge phases. */
void Thrown_SwingCharge(u8 *raw) {
    Obj *obj = (Obj *)raw;
    SwingWork work;
    s16 index, result;
    u16 playerFlags;
    u8 *state;
    s32 *playerAngle;
    u8 *trail;
    u8 *turn;
    s16 x;

    *(u16 *)(g_PlayerWork + 0x2E) = 0xFFFF;
    switch (obj->substate2) {
    case 0:
        {
            /* Reuse v0 for the flag, then reload the direction for the state byte. */
            register u16 value __asm__("$2") = g_PlayerDirFlags;
            u8 *start = g_PlayerWork;
            obj->dirFlags = value;
            value = 1;
            g_PlayerWallFlags = value;
            start[7] = *(volatile u16 *)&obj->dirFlags;
        }
        index = (obj->dirFlags << 1) + obj->dirFlags;
        result = g_ThrowStartAngles[index];
        obj->active = 2;
        obj->drawMode = 0;
        {
            u8 *start = g_CurrentEffect;
            THROW_ANGLE(obj) = result;
            start[12] = 0;
        }
        THROW_TIME = 0;
        {
            /* Reuse v0 for the trail base before resetting its fields. */
            register u8 *setup __asm__("$2") = g_CurrentEffect;
            g_BubbleHeight = 0;
            TRAIL_SIZE(setup) = 1;
            TRAIL_GAP(setup) = 0;
            *(s16 *)(setup + 0x34) = 0;
            *(s16 *)(setup + 0x36) = 0;
        }
        THROW_SPEED(obj) = 0;
        if (g_PlayerContactState == 4 || g_PlayerContactState == 7) {
            obj->child = g_LinkedObj;
            obj->child->active = 2;
        }
        SET_SWING_ORIGIN(obj, work);
        do {
            obj->xRef->h.i = obj->velX2 + Math_CosScale((THROW_ANGLE(obj) + 128) & 0xFF, 16);
        } while (0);
        *(volatile s16 *)&obj->y.h.i = obj->velY2 + Math_SinScale((THROW_ANGLE(obj) + 128) & 0xFF, 16);
        obj->xRef2->h.i = g_PlayerZRef[1];
        obj->actionFlag = 1;
        obj->boxHalfW = 6;
        obj->boxHalfH = 6;
        obj->boxW = 12;
        obj->boxH = 12;
        g_CurrentEffect[13] = 0;
        switch (g_PlayerWork[0]) {
        case 2:
            THROW_SPEED(obj) = 0x1C00;
            Sound_Play(3, 2);
            obj->health = 0;
            if (obj->type == 9) {
                THROW_SPEED(obj) = 0x1E00;
                obj->health = 2;
            }
            break;
        case 1:
            THROW_SPEED(obj) = 0x2000;
            Sound_Play(3, 8);
            obj->health = 0;
            if (obj->type == 9) {
                THROW_SPEED(obj) = 0x2200;
                obj->health = 2;
            }
            break;
        }
        obj->velX = Math_CosScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        obj->velY = Math_SinScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        {
            u8 *flight = g_PlayerWork;
            *(u16 *)(flight + 0x28) = 0xFFFF;
            *(u16 *)(flight + 0x2A) = 0xFFFF;
        }
        Player_SelectAnimSeqB(obj);
        Anim_Step(&g_Player, 0);
        THROW_ANGLE(obj) += 128;
        if (obj->dirFlags & 1) {
            THROW_ANGLE(obj) -= 64;
        } else {
            THROW_ANGLE(obj) += 64;
        }
        obj->substate2++;
        break;
    case 1:
        Anim_Tick(&g_Player);
        SET_SWING_ORIGIN(obj, work);
        do {
            obj->xRef->h.i = obj->velX2 + Math_CosScale(obj->throwAngle, 16);
        } while (0);
        obj->y.h.i = obj->velY2 + Math_SinScale(obj->throwAngle, 16);
        index = (obj->dirFlags << 1) + obj->dirFlags;
        THROW_ANGLE(obj) += g_ThrowAngleTable[index];
        if (obj->dirFlags & 1) {
            if (THROW_ANGLE(obj) < g_ThrowAngleTable[index + 1] + 64) {
                Player_SelectAnimTable(obj);
                Anim_Step(&g_Player, 0);
                {
                    u16 target = g_ThrowAngleTable[index + 1];
                    u8 *status = g_CurrentEffect;
                    THROW_ANGLE(obj) = target;
                    status[12] = 1;
                }
                g_PlayerRotZ = 0;
                obj->hitFlag = 0;
                obj->timer = 1;
                obj->substate2++;
            }
        } else {
            if (THROW_ANGLE(obj) > g_ThrowAngleTable[index + 1] + 192) {
                Player_SelectAnimTable(obj);
                Anim_Step(&g_Player, 0);
                {
                    u16 target = g_ThrowAngleTable[index + 1];
                    u8 *status = g_CurrentEffect;
                    THROW_ANGLE(obj) = target;
                    status[12] = 1;
                }
                g_PlayerRotZ = 0;
                obj->hitFlag = 0;
                obj->timer = 1;
                obj->substate2++;
            }
        }
        break;
    case 2:
        if (obj->timer && --obj->timer <= 0) {
            obj->timer = 0;
            obj->active = 1;
            obj->substate2++;
        }
        /* fall through */
    case 3: {
        /* Keep speed in v0 and finish the sum before loading the size limit. */
        register s16 speed __asm__("$2") = THROW_SPEED(obj);
        trail = g_CurrentEffect;
        do {
            result = TRAIL_SIZE(trail) + (speed >> 8);
        } while (0);
        state = g_PlayerWork;
        TRAIL_SIZE(trail) = result;
        if (TRAIL_SIZE(trail) > 96 - (state[0] << 4)) {
            TRAIL_SIZE(trail) = 96 - (state[0] << 4);
        }
        trail = g_CurrentEffect;
        TRAIL_GAP(trail) -= (THROW_SPEED(obj) >> 8) * 2;
        if (TRAIL_GAP(trail) < 0) {
            TRAIL_GAP(trail) = 0;
        }
        THROW_SPEED(obj) -= 0x280;
        obj->velX = Math_CosScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        obj->velY = Math_SinScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        Obj_ApplyVelocity(obj);
        if ((s16)Thrown_LandOrCatch(obj)) {
            break;
        }
        g_PlayerRotZ = 0;
        if (THROW_SPEED(obj) >= 0x500) {
            break;
        }
        index = (obj->dirFlags << 1) + obj->dirFlags;
        THROW_ANGLE(obj) = g_ThrowStartAngles[index];
        obj->velX2 = obj->xRef->h.i + Math_CosScale((THROW_ANGLE(obj) + 128) & 0xFF, 24);
        obj->velY2 = obj->y.h.i + Math_SinScale((THROW_ANGLE(obj) + 128) & 0xFF, 24);
        {
            u8 *where = g_CurrentEffect;
            where[12] = 2;
            state = g_CurrentEffect;
            TRAIL_GAP(where) = 0;
        }
        TRAIL_ANGLE(state) = 0;
        if (obj->inView) {
            /* Sign-extend the adjusted halfword from v0 into the X argument. */
            register s16 pos __asm__("$2");
            register s32 xpos __asm__("$5");
            x = obj->x.h.i;
            pos = x + ((obj->dirFlags & 1) ? -16 : 16);
            xpos = pos;
            Effect_SpawnTwoVariantChild(obj, xpos, obj->y.h.i, obj->z.h.i);
        }
        obj->substate2 = 4;
        break;
    }
    case 4:
        trail = g_CurrentEffect;
        TRAIL_SIZE(trail) -= (THROW_SPEED(obj) >> 8) * 2;
        if (TRAIL_SIZE(trail) < 0) {
            TRAIL_SIZE(trail) = 0;
        }
        obj->xRef->h.i = obj->velX2 + Math_CosScale((THROW_ANGLE(obj) + TRAIL_ANGLE(g_CurrentEffect)) & 255, 24);
        obj->y.h.i = obj->velY2 + Math_SinScale((THROW_ANGLE(obj) + TRAIL_ANGLE(g_CurrentEffect)) & 255, 24);
        index = (obj->dirFlags << 1) + obj->dirFlags;
        trail = g_CurrentEffect;
        TRAIL_ANGLE(trail) += g_ThrowAngleTable[index] >> 1;
        playerAngle = &g_PlayerRotZ;
        *playerAngle = 0;
        if (obj->dirFlags & 1) {
            trail[13] = (TRAIL_ANGLE(trail) < -32) ? 2 : 1;
            turn = g_CurrentEffect;
            if (TRAIL_ANGLE(turn) < -64) {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) + TRAIL_ANGLE(turn)) & 255;
                turn[12] = 3;
                Player_SelectAnimSeqA(obj);
                Anim_Step((Obj *)((u8 *)playerAngle - 0x8C), 0);
                index = (obj->dirFlags << 1) + obj->dirFlags;
                TRAIL_ANGLE(g_CurrentEffect) = (g_ThrowAngleTable[index + 1] - 64) & 255;
                obj->substate2++;
            }
        } else {
            trail[13] = (TRAIL_ANGLE(trail) > 32) ? 2 : 1;
            turn = g_CurrentEffect;
            if (TRAIL_ANGLE(turn) > 64) {
                THROW_ANGLE(obj) = (THROW_ANGLE(obj) + TRAIL_ANGLE(turn)) & 255;
                turn[12] = 3;
                Player_SelectAnimSeqA(obj);
                Anim_Step((Obj *)((u8 *)playerAngle - 0x8C), 0);
                index = (obj->dirFlags << 1) + obj->dirFlags;
                TRAIL_ANGLE(g_CurrentEffect) = (g_ThrowAngleTable[index + 1] + 64) & 255;
                obj->substate2++;
            }
        }
        Thrown_LandOrCatch(obj);
        break;
    case 5:
        if ((s16)Thrown_LandOrCatch(obj)) {
            break;
        }
        g_CurrentEffect[13] = 0;
        {
            u8 *segment = g_CurrentEffect;
            u8 *limits;
            THROW_SPEED(obj) = 0x2000;
            result = TRAIL_SIZE(segment) + (THROW_SPEED(obj) >> 8);
            limits = g_PlayerWork;
            TRAIL_SIZE(segment) = result;
            if (TRAIL_SIZE(segment) > 96 - (limits[0] << 4)) {
                TRAIL_SIZE(segment) = 96 - (limits[0] << 4);
            }
        }
        trail = g_CurrentEffect;
        TRAIL_GAP(trail) -= THROW_SPEED(obj) >> 8;
        if (TRAIL_GAP(trail) < 0) {
            TRAIL_GAP(trail) = 0;
        }
        if (obj->dirFlags & 1) {
            obj->velX2 = g_PlayerXRef[1] + 16;
        } else {
            obj->velX2 = g_PlayerXRef[1] - 16;
        }
        obj->velY2 = g_PlayerY - 16;
        work.target.x = obj->velX2 + Math_CosScale(TRAIL_ANGLE(g_CurrentEffect), 12);
        work.target.y = obj->velY2 + Math_SinScale(TRAIL_ANGLE(g_CurrentEffect), 12);
        work.origin.x = obj->xRef->h.i;
        work.origin.y = obj->y.h.i;
        THROW_ANGLE(obj) = Math_AngleBetween(work.origin, work.target);
        obj->velX = Math_CosScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        obj->velY = Math_SinScale(THROW_ANGLE(obj), THROW_SPEED(obj));
        Obj_ApplyVelocity(obj);
        work.offset.x = work.target.x - work.origin.x + 16;
        work.offset.y = work.target.y - work.origin.y + 16;
        if ((u16)work.offset.x >= 32 || (u16)work.offset.y >= 32) {
            break;
        }
        if (g_PlayerContactState == 4 || g_PlayerContactState == 7) {
            obj->child->active = g_PlayerWork[6];
        }
        index = (obj->dirFlags << 1) + obj->dirFlags;
        THROW_ANGLE(obj) = g_ThrowStartAngles[index] + 128;
        if (obj->dirFlags & 1) {
            s16 base;
            u16 facing = *(volatile u16 *)&obj->throwAngle;
            base = g_PlayerXRef[1];
            THROW_ANGLE(obj) = (facing + 64) & 255;
            obj->velX2 = base + 16;
        } else {
            s16 base;
            u16 facing = *(volatile u16 *)&obj->throwAngle;
            base = g_PlayerXRef[1];
            THROW_ANGLE(obj) = (facing - 64) & 255;
            obj->velX2 = base - 16;
        }
        obj->velY2 = g_PlayerY - 16;
        obj->xRef->h.i = obj->velX2 + Math_CosScale(THROW_ANGLE(obj), 12);
        obj->y.h.i = obj->velY2 + Math_SinScale(THROW_ANGLE(obj), 12);
        trail = g_CurrentEffect;
        TRAIL_GAP(trail) = 0;
        TRAIL_ANGLE(trail) = 0;
        trail[12] = 0;
        g_PlayerWallFlags = 0;
        obj->actionFlag = 0;
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked ||
            g_PlayerActionId >= 2 || g_InputLocked) {
#ifdef VERSION_JP
            common_SelectMoveAnim((u8 *)&g_Player);
#endif
            g_PlayerWork[0] = 0;
            obj->state = 2;
            obj->substate = 0;
            obj->substate2 = 0;
            g_PlayerAttachObj = 0;
        } else {
#ifndef VERSION_JP
            common_SpawnChildGroupAtParent(g_EquippedWeapon, obj);
#endif
            THROW_ANGLE(obj) += (obj->dirFlags & 1) ? -64 : 64;
            obj->substate2 = 6;
        }
        break;
    case 6: {
        Obj *player;
        u16 *direction;
        direction = &g_PlayerDirFlags; /* g_Player.unk2E */
        obj->dirFlags = *direction;
        Player_SelectAnimSeqB(obj);
        player = (Obj *)((u8 *)direction - 0x2E);
        Anim_Step(player, 0);
        if (!(sp_FrameCount & 15)) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 192, 2);
#endif
            Sound_PlayGetChannel(3);
        }
        Anim_Step(player, (THROW_TIME / 4U) & 3);
        {
            u16 flags = obj->dirFlags;
            s16 index;
            /* Reuse v1 for both charge parameters and the doubled direction. */
            {
                register s32 value __asm__("$3") = 10;
                g_BubbleWidth = value;
                value = 2;
                g_BubbleHeight = value;
                value = flags << 1;
                index = flags + value;
            }
            g_BubbleAngle = g_ThrowBubbleAngles[index];
            do {
                THROW_ANGLE(obj) += g_ThrowAngleTable[index];
            } while (0);
            if (THROW_ANGLE(obj) >= 256) {
                THROW_ANGLE(obj) -= 256;
            }
            if (THROW_ANGLE(obj) < 0) {
                THROW_ANGLE(obj) += 256;
            }
        }
#ifndef VERSION_JP
        if (obj->dirFlags & 1) {
            obj->rot = (THROW_ANGLE(obj) + 128) & 0xFF;
        } else {
            obj->rot = obj->throwAngle;
        }
#endif
        SET_THROW_ORIGIN(obj, work, 0);
        Math_ProjectPolarOffset(&g_BubbleWidth, THROW_ANGLE(obj), &work.offset.x, &work.offset.y);
        obj->xRef->h.i = obj->velX2 + work.offset.x;
        obj->y.h.i = obj->velY2 + work.offset.y;
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked || g_InputLocked) {
            g_PlayerWallFlags = 1;
            g_PlayerWork[0] = 2;
            THROW_TIME = 0;
            obj->substate2 = 0;
        } else {
            THROW_TIME++;
        }
        if (THROW_TIME > 60) {
            THROW_TIME = 0;
            obj->substate2++;
        }
        break;
    }
    case 7: {
        Obj *player;
        u16 *direction;
        direction = &g_PlayerDirFlags; /* g_Player.unk2E */
        obj->dirFlags = *direction;
        Player_SelectAnimSeqB(obj);
        player = (Obj *)((u8 *)direction - 0x2E);
        Anim_Step(player, 0);
        if (!(sp_FrameCount & 15)) {
#ifndef VERSION_JP
            Pad_StartVibration(0, 0, 255, 2);
#endif
            Sound_Play(3, 6);
        }
        Anim_Step(player, (THROW_TIME / 3U) & 3);
        playerFlags = *direction;
        /* Write the refreshed direction before setting the charge parameters. */
        *(volatile u16 *)&obj->dirFlags = playerFlags;
        {
            u16 flags = playerFlags;
            s16 index;
            /* Reuse v1 for both charge parameters and the doubled direction. */
            {
                register s32 value __asm__("$3") = 16;
                g_BubbleWidth = value;
                value = 4;
                g_BubbleHeight = value;
                value = flags << 1;
                index = flags + value;
            }
            g_BubbleAngle = g_ThrowBubbleAngles[index];
            do {
                THROW_ANGLE(obj) += g_ThrowAngleTable[index];
            } while (0);
            if (THROW_ANGLE(obj) >= 256) {
                THROW_ANGLE(obj) -= 256;
            }
            if (THROW_ANGLE(obj) < 0) {
                THROW_ANGLE(obj) += 256;
            }
        }
#ifndef VERSION_JP
        if (obj->dirFlags & 1) {
            obj->rot = (THROW_ANGLE(obj) + 128) & 0xFF;
        } else {
            obj->rot = obj->throwAngle;
        }
#endif
        SET_THROW_ORIGIN(obj, work, 0);
        Math_ProjectPolarOffset(&g_BubbleWidth, THROW_ANGLE(obj), &work.offset.x, &work.offset.y);
        obj->xRef->h.i = obj->velX2 + work.offset.x;
        obj->y.h.i = obj->velY2 + work.offset.y;
        if (!(g_PadHeld[0] & sp_BtnCancel) || g_PlayerState != 1 || g_PlayerThrowLocked || g_InputLocked) {
            g_PlayerWork[0] = 1;
            THROW_TIME = 0;
            g_PlayerWallFlags = 1;
            obj->substate2 = 0;
        }
        THROW_TIME++;
        break;
    }
    }
    if (g_PlayerActionId >= 2) {
        u8 *state;
        g_HeldObj = g_PlayerThrownObj;
        g_PlayerWork[8] = 0;
        state = g_PlayerWork;
        g_PlayerAttachObj = 0;
        g_PlayerLedgeFlag = 0;
        g_PlayerSubstate = 14;
        g_PlayerSubstate2 = 0;
        g_PlayerSubstate3 = 0;
        *(u16 *)(state + 0x2C) = 13;
        if (*(u16 *)(state + 0x2E) != 13) {
            common_SetAnimFromStatus(obj);
            Anim_Step(obj, 0);
            state = g_PlayerWork;
            *(u16 *)(state + 0x2E) = *(u16 *)(state + 0x2C);
        }
        state = g_PlayerWork;
        trail = g_CurrentEffect;
        *(u16 *)(state + 0x2E) = 0xFFFF;
        g_PlayerWallFlags = 0;
        trail[12] = 0;
        g_PlayerWork[0] = 0;
        obj->state = 2;
        obj->substate = 0;
        obj->substate2 = 0;
    }
}

#undef SET_SWING_ORIGIN
#undef TRAIL_SIZE
#undef TRAIL_GAP
#undef TRAIL_ANGLE
#undef SET_THROW_ORIGIN
#undef THROW_SPEED
#undef THROW_ANGLE
#undef THROW_GOAL
#undef THROW_TIME

extern s32 g_PlayerRotY; /* player 0x88 */

/* Probably "ride a moving platform": follow the linked object at 0x90
   (its unk40->unk2 / pos.y, +8 for type 2), moving self and the player by
   its per-frame delta. Ends (state 2, window and flags cleared) when the
   player leaves mode 0x32. */
void Obj_RidePlatform(u8 *o) {
    u8 *l = *(u8 **)(o + 0x90);
    u16 dx;
    u16 dy;
    switch (o[6]) {
    case 0:
        g_CurrentEffect[0xC] = 1;
        *(s16 *)(g_CurrentEffect + 0x30) = 0;
        *(s16 *)(g_CurrentEffect + 0x32) = 0;
        o[6]++;
        if (l != NULL) {
            *(u16 *)(o + 0x7C) = (*(S16Pair **)(l + 0x40))->dy;
            if ((l[0x1C] & 0x7F) == 2) {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16) + 8;
            } else {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16);
            }
        }
        break;
    case 1:
        if (l != NULL) {
            s32 *p;
            dx = (*(S16Pair **)(l + 0x40))->dy - *(u16 *)(o + 0x7C);
            if ((l[0x1C] & 0x7F) == 2) {
                dy = *(u16 *)(o + 0x7E) - 8;
                dy = *(u16 *)(l + 0x16) - dy;
            } else {
                dy = *(u16 *)(l + 0x16) - *(u16 *)(o + 0x7E);
            }
            (*(S16Pair **)(o + 0x40))->dy += dx;
            *(u16 *)(o + 0x16) += dy;
            p = &g_PlayerOriginX;
            *p += (s16)dx;
            g_PlayerOriginY += (s16)dy;
            *(u16 *)(o + 0x7C) = (*(S16Pair **)(l + 0x40))->dy;
            if ((l[0x1C] & 0x7F) == 2) {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16) + 8;
            } else {
                *(u16 *)(o + 0x7E) = *(u16 *)(l + 0x16);
            }
        }
        *(s32 *)(o + 0x8C) = g_PlayerRotY;
        break;
    }
    if (g_PlayerSubstate != 0x32) {
        u8 *w = g_CurrentEffect;
        u8 *q;
        w[0xC] = 0;
        q = g_PlayerWork;
        *(s16 *)(w + 0x32) = 0;
        *(s16 *)(w + 0xE) = 0;
        g_PlayerWallFlags = 0;
        *q = 0;
        g_PlayerWeaponBusy = 0;
        o[4] = 2;
        o[5] = 0;
        o[6] = 0;
        g_PlayerAttachObj = 0;
    }
}

/* Set rotation from the direction outside phases 6 and 7. */
void Thrown_SetRotFromDir(Obj *obj) {
#ifndef VERSION_JP
    if ((u32)(obj->substate2 - 6) < 2) {
        return;
    }
#endif
    switch (obj->dirFlags) {
    case 0:
    case 1:
    case 2:
    case 3:
        obj->rot = 0;
        break;
    case 4:
        obj->rot = 0x20;
        break;
    case 5:
        obj->rot = 0xE0;
        break;
    case 6:
        obj->rot = 0x40;
        break;
    case 7:
        obj->rot = 0xC0;
        break;
    }
}

/* Keep the three rotation switches separate, one per mode, then handle platforms. */
void Thrown_UpdateRotAndPlatform(u8 *obj) {
    switch (obj[5]) {
    case 0:
        Thrown_SwingCharge(obj);
#ifndef VERSION_JP
        if ((u32)(((Obj *)obj)->substate2 - 6) < 2) {
            break;
        }
#endif
        switch (((Obj *)obj)->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            ((Obj *)obj)->rot = 0;
            break;
        case 4:
            ((Obj *)obj)->rot = 0x20;
            break;
        case 5:
            ((Obj *)obj)->rot = 0xE0;
            break;
        case 6:
            ((Obj *)obj)->rot = 0x40;
            break;
        case 7:
            ((Obj *)obj)->rot = 0xC0;
            break;
        }
        break;
    case 1:
        Thrown_SwingCharge(obj);
#ifndef VERSION_JP
        if ((u32)(((Obj *)obj)->substate2 - 6) < 2) {
            break;
        }
#endif
        switch (((Obj *)obj)->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            ((Obj *)obj)->rot = 0;
            break;
        case 4:
            ((Obj *)obj)->rot = 0x20;
            break;
        case 5:
            ((Obj *)obj)->rot = 0xE0;
            break;
        case 6:
            ((Obj *)obj)->rot = 0x40;
            break;
        case 7:
            ((Obj *)obj)->rot = 0xC0;
            break;
        }
        break;
    case 2:
        Thrown_SwingCharge(obj);
#ifndef VERSION_JP
        if ((u32)(((Obj *)obj)->substate2 - 6) < 2) {
            break;
        }
#endif
        switch (((Obj *)obj)->dirFlags) {
        case 0:
        case 1:
        case 2:
        case 3:
            ((Obj *)obj)->rot = 0;
            break;
        case 4:
            ((Obj *)obj)->rot = 0x20;
            break;
        case 5:
            ((Obj *)obj)->rot = 0xE0;
            break;
        case 6:
            ((Obj *)obj)->rot = 0x40;
            break;
        case 7:
            ((Obj *)obj)->rot = 0xC0;
            break;
        }
        break;
    case 3:
    case 4:
        Obj_RidePlatform(obj);
        break;
    }
}

extern void Thrown_InitWindowAbovePlayer2(u8 *);

/* Object update: init (Thrown_InitWindowAbovePlayer2), run (anim + Thrown_UpdateRotAndPlatform); when
   g_PlayerWeaponCancel is set go to state 2, which clears two linked entries and
   decrements counter g_PlayerActiveWeapons (floored at 0) before freeing in state 3. */
void Thrown_UpdateSwingChargeObj(u8 *o) {
    if (g_PlayerWeaponCancel != 0) {
        o[4] = 2;
    }
    switch (o[4]) {
    case 0:
#ifdef VERSION_EU
        g_CurrentEffect = o + 0xAC;
        if (o[6] == 0) {
            *(s16 *)(o + 0xB0) = 0;
            *(s16 *)(o + 0xB4) = 0x20;
            *(s16 *)(g_CurrentEffect + 6) = GetClut(0x80, 0x1EF);
            *(s16 *)(g_CurrentEffect + 0xA) = GetClut(0x80, 0x1F0);
            g_BubbleWidth = 0xF;
            g_BubbleHeight = 8;
            g_BubbleAngle = 0x5A;
            *(s8 *)(o + 0xF) = -9;
            o[0xA] = 0;
            (*(S16Pair **)(o + 0x40))->dy = g_Player.xRef->h.i;
            *(s16 *)(o + 0x16) = g_Player.y.h.i - 0x10;
            (*(S16Pair **)(o + 0x44))->dy = g_Player.xRef2->h.i;
            *(s16 *)(o + 0x80) = 0;
            *(s16 *)(o + 0x82) = 0;
            *(s16 *)(o + 0x2E) = 0;
            o[1] = 1;
            o[6] = 0;
        }
#else
        Thrown_InitWindowAbovePlayer2(o);
#endif
        o[4]++;
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        Thrown_UpdateRotAndPlatform(o);
        break;
    case 2:
        g_CurrentEffect[0xC] = 0;
        *g_PlayerWork = 0;
        if (--g_PlayerActiveWeapons < 0) {
            g_PlayerActiveWeapons = 0;
        }
        o[4] = 3;
        break;
    case 3:
        PoolEC_Free(o);
        break;
    }
}

/* Setter for g_ScriptGlobalParam. */
void Archive_SetPointer7D6A0(s32 a0) {
    g_ScriptGlobalParam = a0;
}

extern u8 *Lz_FillRun(s32, u8 *, u8);

/* Unpack entry idx of archive arc (offset table at arc+4) into dst. Each flag bit
   selects a byte run (expanded by Lz_FillRun) or a literal byte.
   If tag != -1 a 16-byte header
   {0x10, 0, 1, tag} is written first (probably a TIM header). */
void Archive_Unpack(u8 *arc, s32 idx, u8 *dst, s32 tag) {
    s32 *t;
    s32 n;
    u8 *p;
    u8 flags;
    u8 a;
    u8 c;

    t = (s32 *)(arc + 4);
    t += idx;
    n = t[1] - t[0];
    if (tag != -1) {
        ((s32 *)dst)[0] = 0x10;
        ((s32 *)dst)[1] = 0;
        ((s32 *)dst)[2] = 1;
        ((s32 *)dst)[3] = tag;
        dst += 0x10;
    }
    p = arc + t[0];
    while (1) {
        flags = *p++;
        if (--n <= 0) {
            break;
        }
        if (flags & 0x1) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x2) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x4) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x8) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x10) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x20) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x40) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
        if (flags & 0x80) {
            a = *p++;
            c = *p++;
            n -= 2;
            dst = Lz_FillRun(a, dst, c);
        } else {
            *dst++ = *p++;
            n--;
        }
    }
}

/* Write count copies of the run byte and return the next output position.
   Each case falls through to the next shorter run. */
u8 *Lz_FillRun(s32 count, u8 *dst, u8 value) {
#define WRITE_RUN_16(n) \
    case (n) + 15: *dst++ = value; \
    case (n) + 14: *dst++ = value; \
    case (n) + 13: *dst++ = value; \
    case (n) + 12: *dst++ = value; \
    case (n) + 11: *dst++ = value; \
    case (n) + 10: *dst++ = value; \
    case (n) + 9: *dst++ = value; \
    case (n) + 8: *dst++ = value; \
    case (n) + 7: *dst++ = value; \
    case (n) + 6: *dst++ = value; \
    case (n) + 5: *dst++ = value; \
    case (n) + 4: *dst++ = value; \
    case (n) + 3: *dst++ = value; \
    case (n) + 2: *dst++ = value; \
    case (n) + 1: *dst++ = value; \
    case (n) + 0: *dst++ = value;

    switch (count) {
        WRITE_RUN_16(240)
        WRITE_RUN_16(224)
        WRITE_RUN_16(208)
        WRITE_RUN_16(192)
        WRITE_RUN_16(176)
        WRITE_RUN_16(160)
        WRITE_RUN_16(144)
        WRITE_RUN_16(128)
        WRITE_RUN_16(112)
        WRITE_RUN_16(96)
        WRITE_RUN_16(80)
        WRITE_RUN_16(64)
        WRITE_RUN_16(48)
        WRITE_RUN_16(32)
        WRITE_RUN_16(16)
    case 15: *dst++ = value;
    case 14: *dst++ = value;
    case 13: *dst++ = value;
    case 12: *dst++ = value;
    case 11: *dst++ = value;
    case 10: *dst++ = value;
    case 9: *dst++ = value;
    case 8: *dst++ = value;
    case 7: *dst++ = value;
    case 6: *dst++ = value;
    case 5: *dst++ = value;
    case 4: *dst++ = value;
    case 3: *dst++ = value;
    case 2: *dst++ = value;
    case 1: *dst++ = value;
    }
#undef WRITE_RUN_16
    return dst;
}

extern u8 *sp_BigItemArchive;

/* Probably loads a character portrait: for obj->unk2 == 0 (big, archive
   sp_BigItemArchive) or 1..3 (small, sp_SmallItemArchive) unpack entry *obj->unk24 to
   0x801FB000 and clear its VRAM area, then upload the CLUT and remember
   the entry in g_PlayerWork slot sp_CurBufIdx. */
void Portrait_Load(u8 *o) {
    TileRect r;
    switch (o[2]) {
    case 0:
        Archive_Unpack(sp_BigItemArchive, **(u16 **)(o + 0x24), TEXLOAD_BUF, 0);
        r.y = 2;
        r.w = 0x10;
        r.h = 0x50;
        r.x = sp_CurBufIdx << 4;
        ClearImage(&r, 0, 0, 0);
        break;
    case 1:
    case 2:
    case 3:
        Archive_Unpack(sp_SmallItemArchive, **(u16 **)(o + 0x24), TEXLOAD_BUF, 0);
        r.y = 2;
        r.w = 0xE;
        r.h = 0x3A;
        r.x = sp_CurBufIdx << 4;
        ClearImage(&r, 0, 0, 0);
        break;
    }
    Gfx_LoadTim(TEXLOAD_BUF, (s16)((sp_CurBufIdx << 4) + 1), 4, 0x80, 0x1E0);
    ((u16 *)g_PlayerWork)[sp_CurBufIdx + 0x14] = **(u16 **)(o + 0x24);
}

/* Project the origin, unpack its screen coordinates, and return the projection result. */
s32 Gte_ProjectOriginToScreen(void *unused, s16 *result) {
    AgentC_SVECTOR origin;
    s32 projected, depth, flags;
    s32 point;
    s32 projection;

    origin.vx = 0;
    origin.vy = 0;
    origin.vz = 0;
    projection = RotTransPers(&origin, &projected, &depth, &flags);
    point = projected;
    result[0] = point;
    result[1] = point >> 16;
    return projection;
}

/* Unpack an archive entry, then load its contents from the staging buffer. */
void Archive_LoadEntry(s32 index) {
    u8 *base = sp_ItemPaletteArchive;
    s32 offset = *(s32 *)(base + ((u32)index << 2));

    Lz_Decompress(base + offset, DECOMP_BUF);
    Gfx_LoadTim(DECOMP_BUF, 0x20, 0, 0x80, 0x1EF);
}

extern char g_NotScriptFileStr[]; /* "Not Script File" */

/* Attach script file `file` to context ctx: check the magic, copy the 64
   labels, set the file (0x80) and code (0x84) pointers and clear unk88.
   Returns 0, or -2 (after printing "Not Script File") on a bad magic. */
s32 Script_Attach(ScriptHeader *file, ScriptCtx *ctx) {
    ScriptHeader hdr;
    s32 n;

    hdr = *file;
    if (*(u32 *)hdr.magic != 0x530057) {
        printf(g_NotScriptFileStr);
        g_EntrySoundEvent = 0;
        return -2;
    }
    for (n = 0; n < 0x40; n++) {
        ctx->labels[n] = hdr.labels[n];
    }
    *(ScriptHeader **)((u8 *)ctx + 0x80) = file;
    *(u8 **)((u8 *)ctx + 0x84) = (u8 *)file + 0x88;
    ctx->waitState = 0;
    return 0;
}

/* Start script ctx at label: returns 1 if already running, 2 if the label is empty, else
   resets stack/vars, sets pc and returns 0. */
s32 Script_Start(ScriptCtx *ctx, s32 label) {
    s32 i;
    if (ctx->waitState != 0) {
        return 1;
    }
    if (ctx->labels[label] == 0) {
        return 2;
    }
    ctx->waitState = 1;
    ctx->pc = ctx->labels[label] - 1;
    ctx->sp = 0;
    for (i = 0x4F; i >= 0; i--) {
        ctx->vars[i] = 0; /* clears vars and the operand registers after them */
    }
    return 0;
}

/* Reset a script context: clear the 64-entry object table g_ScriptObjSlots, clear unk88 and pc. */
void Script_Reset(ScriptCtx *ctx) {
    s32 i;
    for (i = 0x3F; i >= 0; i--) {
        g_ScriptObjSlots[i] = NULL;
    }
    ctx->waitState = 0;
    ctx->pc = 0;
}

/* Read an unaligned little-endian u16 from a byte stream. */
u16 Read_U16LE(u8 *src) {
    u16 v;
    s32 i;
    for (i = 0; i < 2; i++) {
        ((u8 *)&v)[i] = *src++;
    }
    return v;
}

/* Read an unaligned 32-bit value from a byte stream. */
s32 Read_U32LE(u8 *src) {
    s32 v;
    s32 i;
    for (i = 0; i < 4; i++) {
        ((u8 *)&v)[i] = *src++;
    }
    return v;
}

/* Fetch a script operand: a local var (indexed by *p) or, if imm, a 32-bit immediate at p. */
s32 Script_FetchOperand(u8 *p, u8 imm) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 v;
    s32 i;
    if (imm == 0) {
        return ctx->vars[*p];
    }
    for (i = 0; i < 4; i++) {
        ((u8 *)&v)[i] = *p++;
    }
    return v;
}

/* Set current script context unk89 from the sign of a0 (0 -> 0, <0 -> 1, >0 -> 2). */
void Script_SetCompareFlag(s32 a0) {
    ScriptCtx *ctx = g_ScriptCtx;
    if (a0 == 0) {
        ctx->cmpResult = 0;
    } else if (a0 < 0) {
        ctx->cmpResult = 1;
    } else {
        ctx->cmpResult = 2;
    }
}

/* Script wait tick: increment counter, set unk88 (done) once it reaches the target. */
void Script_TickWait(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    if (++ctx->waitCount >= ctx->waitTarget) {
        ctx->waitState = 1;
    }
}

/* Assign a script variable from another slot or an immediate word. */
void ScriptOp_Assign(u8 immediate) {
    ScriptCtx *ctx = g_ScriptCtx;
    u8 *code = g_ScriptBytecode;
    u8 *op = (u8 *)(ctx->pc + (u32)code);
    s32 slot = op[1];
    u8 *source;
    s32 value, tmp;

    /* Increment the copy separately so both operand types use the same pointer. */
    source = op;
    source += 2;
    if (!immediate) {
        value = ctx->vars[*source];
    } else {
        u8 *p;
        u8 *out = (u8 *)&tmp;
        /* Copy the unaligned word until the destination reaches its end. */
        p = source;

        do {
            *out++ = *p++;
        } while ((s32)out < (s32)(&tmp + 1));
        value = tmp;
    }
    ctx->vars[slot] = value;
    if (!immediate) {
        ctx->pc += 3;
    } else {
        ctx->pc += 6;
    }
}

/* Swap the two indexed script variables and advance past both operands. */
void ScriptOp_Swap(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    u8 *code = g_ScriptBytecode;
    u8 *op = (u8 *)(ctx->pc + (u32)code);
    s32 first = op[1];
    s32 second = op[2];
    s32 left = ctx->vars[first];
    s32 right = ctx->vars[second];

    ctx->vars[first] = right;
    ctx->vars[second] = left;
    ctx->pc += 3;
}

/* Script op: vars[operand] = Rand() (u16, probably a random number). */
void ScriptOp_Random(void) {
    ScriptCtx *ctx = g_ScriptCtx;
    s32 idx = g_ScriptBytecode[ctx->pc + 1];
    ctx->vars[idx] = Rand();
    ctx->pc += 2;
}

/* Script op ARGS n, {flag, var|imm32}...: fetch n operands (Script_FetchOperand
   inlined) and store them in the argument registers unk1190.. (var0..). */
void ScriptOp_Args(void) {
    s32 off = 2;
    ScriptCtx *ctx = g_ScriptCtx;
    u8 *code = g_ScriptBytecode;
    s32 vals[16];
    s32 n;
    s32 i;

    s32 *pv = vals;

    n = code[ctx->pc + 1];
    for (i = 0; i < n; i++) {
        u8 *q = code + (ctx->pc + off);
        u8 imm = *q;
        u8 *p;
        ScriptCtx *c = g_ScriptCtx;
        s32 r;
        p = ++q;
        if (imm == 0) {
            r = c->vars[*p];
        } else {
            s32 v;
            s32 j;
            for (j = 0; j < 4; j++) {
                ((u8 *)&v)[j] = *p++;
            }
            r = v;
        }
        vals[i] = r;
        if (imm == 0) {
            off += 2;
        } else {
            off += 5;
        }
    }
    for (i = 0; i < n; i++) {
        (&ctx->arg0)[i] = pv[i];
    }
    ctx->pc += off;
}
