#include "common.h"
#include "gte_macros.h"

extern s16 g_HudFlashTimer;
extern u8 sp_DialogSkipLocked;
void Task_SaveSubstatesAndTransition(s32);
extern s32 g_FollowEffectAnims[];
extern u8 g_EffectAltAnim[], g_EffectDefaultAnim[];
/* Per-type sprite setup table (12-byte entries). */
typedef struct {
    u16 unk0;   /* -> obj +0x1E */
    u8 pad2[2];
    s16 unk4;   /* index into scratchpad sp_TexSlots[] (texture/model data) */
    u8 pad6[2];
    s32 *tbl;   /* per-variant anim data */
} AnimSetA;
extern AnimSetA g_EffectAnimSets[];
typedef struct { s32 x, y, z; } Vec3A;
extern u8 *g_CurrentEffect;
extern s32 sp_EffectTexSlot;
extern void info_SetModeDirAnim(Obj *, s32, s32);
extern void info2_SetModeDirAnim(Obj *, s32, s32);
extern void info3_SetModeDirAnim(Obj *, s32, s32);
void Text_AppendGlyphCommand(u8 *, s16);
extern s32 g_BurstEmitterAnim[];

extern void (*g_EffectStateHandlers[])(u8 *);

/* Follow the parent at an eight-pixel offset selected by its direction. */
void Obj_FollowParentOffset(u8 *o) {
    Obj *obj = (Obj *)o;
    Obj *parent;

    if (!obj->inView) {
        Obj_CullOffscreen(obj);
    }
    switch (obj->substate) {
    case 0:
        obj->substate++;
        /* fall through */
    case 1:
        parent = obj->parent;
        obj->dirFlags = parent->dirFlags & 7;
        switch (obj->dirFlags) {
        case 0:
        case 2:
            obj->rotY = 0x40;
            obj->rot = 0xE0;
            break;
        case 1:
        case 3:
            obj->rotY = 0x40;
            obj->rot = 0x20;
            break;
        case 4:
            obj->rotY = 0x60;
            obj->rot = 0;
            break;
        case 5:
            obj->rotY = 0x20;
            obj->rot = 0;
            break;
        case 6:
            obj->rotY = 0x80;
            obj->rot = 0x20;
            break;
        case 7:
            obj->rotY = 0;
            obj->rot = 0xE0;
            break;
        }
        obj->x.h.i = parent->x.h.i + Math_CosScale(obj->rotY, 8);
        obj->y.h.i = parent->y.h.i + Math_SinScale(obj->rotY, 8);
        obj->z.h.i = parent->z.h.i;
        if (Anim_Tick(obj)) {
            obj->state = 2;
            obj->substate = 0;
        }
        break;
    }
}

extern s8 g_PlayerFrameToPose[];
extern u8 g_PlayerPoseDepthOffsets[][4];

/* Follow the player and select the variant-1 sprite's frame and rotation. */
void Obj_FollowPlayerVariant1(u8 *o) {
    Obj *obj = (Obj *)o;

    obj->inView = g_Player.inView;
    obj->rot = 0;
    if (g_Player.substate == 2 && g_Player.velY2 >= -199 && g_Player.groundState) {
        obj->anim = ((void **)g_EffectDefaultAnim)[0];
        Anim_ReloadCountdown(obj);
#ifdef VERSION_JP
        if (g_Player.velY2 > 0 && *(u16 *)g_Player.anim == 0x55) {
#else
        if (g_Player.velY2 > 0 && *(u16 *)g_Player.anim == 0x47) {
#endif
            obj->rot = g_Player.rot;
        }
    } else if (g_Player.substate == 4 && g_Player.velY2 >= -199) {
        obj->anim = ((void **)g_EffectDefaultAnim)[0];
        Anim_ReloadCountdown(obj);
        if (g_Player.velY2 > 0) {
            obj->rot = g_Player.rot;
        }
    } else {
        s32 angle;
        obj->anim = ((void **)g_EffectDefaultAnim)[1];
        Anim_ReloadCountdown(obj);
        angle = g_Player.rot;
        obj->rot = (g_Player.dirFlags & 1 ? angle - 32 : angle + 32) & 0xFF;
    }
    obj->xRef->h.i = g_Player.xRef->h.i;
    obj->y.h.i = g_Player.y.h.i + 4;
    obj->xRef2->h.i = g_Player.xRef2->h.i;
    obj->depth = g_Player.depth + 1;
    obj->depth = g_Player.depth + g_PlayerPoseDepthOffsets[g_PlayerFrameToPose[*(u16 *)g_Player.anim]][0];
    if (!g_Player.padC8[1]) {
        obj->state = 3;
    }
}

/* Object state machine on +4 for a two-variant object (+3 = 0/1): 0 init anim (g_EffectAltAnim / g_EffectDefaultAnim), 1 run Obj_DispatchIfVisible then Obj_FollowParentOffset / Obj_FollowPlayerVariant1, 2 advance, 3 free. */
void Obj_UpdateTwoVariantSprite(u8 *o) {
    switch (o[4]) {
    case 0:
        switch (o[3]) {
        case 0:
            *(u8 **)(o + 0x24) = g_EffectAltAnim;
            Anim_ReloadCountdown((Obj *)o);
            o[4] = 1;
            o[5] = 0;
            o[6] = 0;
            break;
        case 1:
            *(u8 **)(o + 0x24) = g_EffectDefaultAnim;
            Anim_ReloadCountdown((Obj *)o);
            o[4] = 1;
            o[5] = 1;
            o[6] = 0;
            break;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(o);
        switch (o[3]) {
        case 0:
            Obj_FollowParentOffset(o);
            break;
        case 1:
            Obj_FollowPlayerVariant1(o);
            break;
        }
        break;
    case 2:
        o[4]++;
        break;
    case 3:
        Actor_FreeEffect(o);
        break;
    }
}

/* Spawns a type-0x12 sprite child of `src` at integer (x, y, z), taking its frame/clut from g_CurrentEffect. */
void Effect_SpawnTwoVariantChild(Obj *src, s32 x, s32 y, s32 z) {
    Obj *o = (Obj *)Actor_AllocEffect();
    if (o != NULL) {
        s16 t;
        u16 u;
        u8 *p;
        o->active = 1;
        o->type = OBJ_EFFECT_TWO_VARIANT_SPRITE;
        t = src->dirFlags;
        p = g_CurrentEffect;
        o->x.w = x << 16;
        o->y.w = y << 16;
        o->z.w = z << 16;
        o->dirFlags = t;
        o->tpage = *(s16 *)(p + 8);
        u = *(u16 *)(p + 0xA);
        o->drawMode = 8;
        o->depth = -0x1C;
        o->renderFlags = 1;
        o->subtype = 0;
        *(u16 *)((u8 *)o + 8) = u;
        {
            s32 m = sp_EffectTexSlot;
            o->dispatchList |= 0x80;
            o->texSlot = 0x4D;
            *(Obj **)((u8 *)o + 0x90) = src;
            o->model = m;
        }
    }
}

/* If g_ParasolEquipped is set, spawns a type-0x12 sprite at the player's position facing the same way (probably a shadow/effect). */
void Player_SpawnShadowEffect(void) {
    Obj *o;
    if (g_ParasolEquipped != 0) {
        o = (Obj *)Actor_AllocEffect();
        if (o != NULL) {
            o->active = 1;
            o->type = OBJ_EFFECT_TWO_VARIANT_SPRITE;
            o->dirFlags = g_Player.dirFlags & 1;
            o->x = g_Player.x;
            o->y = g_Player.y;
            o->z = g_Player.z;
            o->tpage = 0;
            o->clut = GetClut(0x80, 0x1F3);
            o->renderFlags = 1;
            o->drawMode = 8;
            o->subtype = 1;
            o->depth = ((u8 *)&g_Player)[0xF] + 1;
            {
                s32 t = sp_EffectTexSlot;
                o->dispatchList |= 0x80;
                o->texSlot = 0x4D;
                o->model = t;
            }
        }
    }
}

extern u8 g_FollowPlayerAnim[];

/* Track the player's position and choose the sprite height. */
void Obj_TrackPlayerHeight(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (obj->substate == 0) {
            obj->anim = g_FollowPlayerAnim;
            Anim_ReloadCountdown(obj);
            /* Store X before reading the player state. */
            *(volatile s16 *)&obj->x.h.i = g_Player.x.h.i;
            if (*(u16 *)&g_Player.state == 0x405) {
                obj->y.h.i = -36;
            } else {
                if (g_Player.y.h.i < -241 && g_Player.xRef->h.i >= 243) {
                    obj->y.h.i = -240;
                } else {
#ifdef VERSION_JP
                    obj->y.h.i = -36;
#else
                    obj->y.h.i = -40;
#endif
                }
            }
            obj->z.h.i = g_Player.z.h.i;
            obj->state = 1;
            obj->substate = 0;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        switch (obj->substate) {
        case 0:
            obj->substate++;
            /* fall through */
        case 1:
            obj->xRef->h.i = g_Player.xRef->h.i;
            if (g_Player.y.h.i < -241 && g_Player.xRef->h.i >= 243) {
                obj->y.h.i = -240;
            } else {
#ifdef VERSION_JP
                obj->y.h.i = -36;
#else
                obj->y.h.i = -40;
#endif
            }
            obj->xRef2->h.i = g_Player.xRef2->h.i;
            obj->dirFlags = g_Player.dirFlags & 1;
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

#define HI16(p) (((s16 *)&(p))[1])
/* Object state machine on +4: 0 = place in front of the player (8 px toward its facing, 16 below) with anim g_FollowEffectAnims[type], 1 = animate (Obj_DispatchIfVisible/Anim_Tick) while +1 is set, 2 advance, 3 free. */
void Obj_UpdateFrontSprite(Obj *o) {
    switch (o->state) {
    case 0:
        if (o->substate == 0) {
            s32 b;
            s16 z;
            o->anim = (void *)g_FollowEffectAnims[o->subtype];
            Anim_ReloadCountdown(o);
            b = HI16(g_Player.x);
            if (g_Player.dirFlags & 1) {
                HI16(o->x) = b + 8;
            } else {
                HI16(o->x) = b - 8;
            }
            HI16(o->y) = HI16(g_Player.y) + 0x10;
            z = HI16(g_Player.z);
            o->state = 1;
            o->substate = 0;
            HI16(o->z) = z;
        }
        break;
    case 1:
        Obj_DispatchIfVisible((u8 *)o);
        if (o->inView != 0) {
            switch (o->substate) {
            case 0:
                o->substate++;
            case 1:
                if (Anim_Tick((u8 *)o)) {
                    o->state = 2;
                }
                break;
            }
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        Actor_FreeEffect((u8 *)o);
        break;
    }
}

/* Start the sprite near the player and oscillate it as it rises. */
void Obj_UpdateRisingOscSprite(Obj *obj) {
    switch (obj->state) {
    case 0:
        if (!obj->substate) {
            s32 type = obj->subtype;
            obj->anim = (void *)g_FollowEffectAnims[obj->variant + type];
            Anim_ReloadCountdown(obj);
            obj->x.h.i = g_Player.x.h.i;
            obj->y.h.i = g_Player.y.h.i - 8;
            obj->z.h.i = g_Player.z.h.i;
            obj->depth = g_Player.depth - 1;
            obj->state = 1;
            obj->substate = 0;
        }
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        if (obj->inView) {
            switch (obj->substate) {
            case 0:
                obj->timer = 200;
                obj->rotX = 0;
                switch (obj->variant) {
                case 0:
                    obj->velX2 = 16;
                    obj->velY2 = -0x100;
                    obj->rotY = 1;
                    break;
                case 1:
                    obj->velX2 = 14;
                    obj->velY2 = -0x140;
                    obj->rotY = 2;
                    break;
                case 2:
                    obj->velX2 = 18;
                    obj->velY2 = -0x180;
                    obj->rotY = 1;
                    break;
                case 3:
                    obj->velX2 = 17;
                    obj->velY2 = -0x200;
                    obj->rotY = 1;
                    break;
                case 4:
                    obj->velX2 = 15;
                    obj->velY2 = -0x220;
                    obj->rotY = 2;
                    break;
                case 5:
                    obj->velX2 = 16;
                    obj->velY2 = -0x240;
                    obj->rotY = 1;
                    break;
                }
                obj->substate++;
                /* fall through */
            case 1:
                obj->rotX = (obj->rotX + obj->rotY) & 0xFF;
                obj->xRef->h.i = Math_CosScale(obj->rotX, obj->velX2);
                obj->y.w -= 0x10000;
                if (--obj->timer == 0) {
                    obj->state = 2;
                }
                break;
            }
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

/* Call the handler in g_EffectStateHandlers selected by state byte [3]. */
void Obj_DispatchSubtype7C848(u8 *obj) {
    g_EffectStateHandlers[obj[3]](obj);
}

/* Spawns a type-0x13 child sprite of `src` at its position; mode a1 == 0 uses clut (0x80,0x1F0) and texture sp_EffectTexSlot, otherwise frame 0x14 with texture sp_CommonEffectModel one layer in front of the player. */
void Effect_SpawnSubtypeDispatchChild(Obj *src, s16 mode, s32 param) {
    Obj *o = (Obj *)Actor_AllocEffect();
    if (o != NULL) {
        o->active = 1;
        o->type = OBJ_EFFECT_SUBTYPE_DISPATCH;
        o->dirFlags = src->dirFlags;
        *(Vec3A *)&o->x = *(Vec3A *)&src->x;
        if (mode == 0) {
            o->tpage = 0;
            o->clut = GetClut(0x80, 0x1F0);
            o->renderFlags = 0x81;
            {
                s32 m = sp_EffectTexSlot;
                o->drawMode = 8;
                o->depth = -7;
                o->subtype = mode;
                o->variant = param;
                o->texSlot = 0x4D;
                o->parent = src;
                o->model = m;
                o->dispatchList |= 0x80;
            }
        } else {
            s8 t;
            s32 m;
            *(s16 *)((u8 *)o + 0x1E) = 0x14;
            o->renderFlags = 0;
            m = sp_CommonEffectModel;
            o->drawMode = 2;
            o->subtype = mode;
            o->variant = param;
            o->model = m;
            t = g_Player.depth;
            o->dispatchList |= 0x80;
            o->texSlot = 0x4D;
            o->parent = src;
            o->depth = t - 1;
        }
    }
}

#ifndef VERSION_JP
/* Clears g_PlayerInteractHit and runs the player's per-type routine (overlay code) selected by player type +2. */
void Player_RunTypeRoutine(void) {
    u8 *t = &g_Player.type;
    g_PlayerInteractHit = 0;
    switch (*t) {
    case 0:
        if (g_Stage == 9) {
            common_SetHudAnimAndLatch(&g_Player, 0, 0);
        }
        break;
    case 1:
        info_SetModeDirAnim(&g_Player, 0, *(s16 *)&g_Player.dirFlags);
        break;
    case 2:
        info2_SetModeDirAnim(&g_Player, 0, *(s16 *)&g_Player.dirFlags);
        break;
    case 3:
        info3_SetModeDirAnim(&g_Player, 0, *(s16 *)&g_Player.dirFlags);
        break;
    }
}
#endif

typedef union {
    Obj obj;
    struct {
        u8 pad0[0x94];
        s16 *commands;
        u8 pad98[0xB4 - 0x98];
        u16 delay, unkB6, unkB8, dx, dy, x, y;
        u16 width, height;
        u16 unkC6, index, list, unkCC, cursorX, cursorY, unkD2;
    } text;
} TextCmdObj;

#ifdef VERSION_JP
extern s16 g_JpTextSfxIds[];
#define TEXT_RESET_PLAYER() do {} while (0)
#else
#define TEXT_RESET_PLAYER() \
    { \
        s32 ptype = g_PlayerType; \
        g_PlayerInteractHit = 0; \
        switch (ptype) { \
        case 0: \
            if (g_Stage == 9) { \
                common_SetHudAnimAndLatch(&g_Player, 0, 0); \
            } \
            break; \
        case 1: \
            info_SetModeDirAnim(&g_Player, 0, (s16)g_PlayerDirFlags); \
            break; \
        case 2: \
            info2_SetModeDirAnim(&g_Player, 0, (s16)g_PlayerDirFlags); \
            break; \
        case 3: \
            info3_SetModeDirAnim(&g_Player, 0, (s16)g_PlayerDirFlags); \
            break; \
        } \
    }
#endif

/* Process the timed text command stream, pause inputs, world-anchor GTE projection, and expiry. */
void Text_ProcessCommands(Obj *obj) {
    TextCmdObj *t = (TextCmdObj *)obj;
    /* Scratchpad buffers accessed as literal pointers in the original. */
    GteMatrix *m00 = (GteMatrix *)0x1F800000;
    GteMatrix *m20 = (GteMatrix *)0x1F800020;
    GteSVec *v40 = (GteSVec *)0x1F800040;
    GteSVec *v48 = (GteSVec *)0x1F800048;
    s32 *sxy = (s32 *)0x1F800050;

    switch (t->obj.state) {
    case 0:
        t->text.index = 0;
        t->obj.substate = 0;
        t->obj.state++;
        break;
    case 1:
        if (++t->obj.timer2 >= 60) {
            t->obj.timer2 = 0;
        }
        if ((s16)t->text.unkC6 != -1) {
            if (g_Stage == 6) {
                g_HudFlashTimer = 4;
            } else {
                g_HudFlashTimer = 120;
            }
        }
        switch (t->obj.substate) {
        case 0:
#ifdef VERSION_JP
            if (g_PadHeld[0] & sp_BtnCancel) {
#else
            if (sp_PadPressed & sp_BtnJump) {
#endif
                t->obj.timer = 1;
            }
            while (1) {
                s16 cmd;

                if (--t->obj.timer != 0) {
                    break;
                }
                t->obj.timer = t->text.delay;
                cmd = *t->text.commands++;
                switch (cmd) {
                case -1:
                    t->text.delay = 0;
                    t->obj.timer = 2;
                    ImageSlot_ReleaseList(t->text.list);
                    TEXT_RESET_PLAYER();
                    t->obj.state = 2;
                    break;
                case -2:
                    t->text.delay = 1;
                    t->obj.timer = 2;
                    ImageSlot_ReleaseList(t->text.list);
                    TEXT_RESET_PLAYER();
                    t->obj.state = 3;
                    break;
                case -13:
#ifdef VERSION_JP
                    t->obj.timer = 2;
                    *(s16 **)((u8 *)t + 0x94) -= 1;
#else
                    *(s16 **)((u8 *)t + 0x94) -= 1;
                    TEXT_RESET_PLAYER();
                    t->obj.timer = 2;
#endif
                    break;
#ifndef VERSION_JP
                case -14:
                    g_PlayerInteractHit = *t->text.commands++;
                    *(s16 *)((u8 *)t + 0x20) = 1;
                    break;
#endif
                case -3:
                    t->text.cursorX = 8;
                    t->text.cursorY += 13;
                    t->obj.timer = 1;
                    break;
                case -11:
                    t->text.unkB8 = 1;
                    t->obj.timer = 1;
                    break;
                case -4:
#ifdef VERSION_JP
                    if (t->text.delay == 1) {
#else
                    if (t->text.delay == 2) {
#endif
                        t->obj.timer = 180;
                    }
                    t->obj.substate = 1;
                    break;
                case -5:
                    ImageSlot_ReleaseList(t->text.list);
                    g_TextListHeaders[t->text.list].count = 0;
                    t->text.cursorX = 8;
#ifdef VERSION_JP
                    t->text.cursorY = 8;
#else
                    t->text.cursorY = 6;
#endif
                    t->obj.timer = 1;
                    break;
                case -6: {
                    u16 ox = t->text.x + (t->text.width >> 1);
                    u16 oy = t->text.y + t->text.height + 48;

                    t->text.width = *t->text.commands++;
                    t->text.height = *t->text.commands++;
                    t->text.dx = -(t->text.width >> 1);
                    t->text.dy = -t->text.height - 48;
                    t->text.x = ox + t->text.dx;
                    t->text.y = oy + t->text.dy;
                    t->text.cursorX = 8;
#ifdef VERSION_JP
                    t->text.cursorY = 8;
#else
                    t->text.cursorY = 6;
#endif
                    t->obj.timer = 1;
                    break;
                }
                case -10: {
                    s32 dx = *t->text.commands++;
                    s32 dy = *t->text.commands++;

                    t->text.x += dx;
                    t->text.y += dy;
                    t->obj.timer = 1;
                    break;
                }
                case -7:
                    t->obj.timer = *t->text.commands++;
                    break;
                case -8:
                    t->text.unkC6 = *t->text.commands++;
                    t->text.unkB6 = *t->text.commands++;
#ifndef VERSION_JP
                    if (t->text.unkB6 == 8) {
                        t->text.unkB6 = 0xFFFF;
                    }
                    g_PlayerInteractHit = 1;
#endif
                    t->obj.timer = 1;
                    break;
                case -9:
                    t->text.index = *t->text.commands++;
                    t->obj.timer = 1;
                    break;
                default: {
                    s16 n = g_TextListHeaders[t->text.list].count++;
                    s32 slot = ImageSlot_Acquire(t->text.list, cmd & 0xFFF, 0);

                    if ((cmd & 0x7000) == 0x4000) {
                        g_TextDisplayLists[t->text.list][n].id = slot | 0xC000;
                        g_TextDisplayLists[t->text.list][n].x = t->text.width - 16;
                        g_TextDisplayLists[t->text.list][n].y = t->text.height - 16;
                        g_TextDisplayLists[t->text.list][n].clut = GetClut(0x150, t->text.index + 0x1F0);
                    } else {
                        g_TextDisplayLists[t->text.list][n].id = slot | 0x8000;
                        g_TextDisplayLists[t->text.list][n].x = t->text.cursorX;
                        g_TextDisplayLists[t->text.list][n].y = t->text.cursorY;
                        g_TextDisplayLists[t->text.list][n].clut = GetClut(0x150, t->text.index + 0x1F0);
                    }
                    switch (cmd & 0x7000) {
                    case 0x5000:
                        t->text.cursorX += g_ImageSlots[(s16)slot].advance;
                        t->obj.timer = 1;
                        break;
                    case 0x6000:
                        break;
                    default:
                        t->text.cursorX += g_ImageSlots[(s16)slot].advance;
                        break;
                    }
#ifndef VERSION_JP
                    if (sp_PadPressed & sp_BtnJump) {
                        t->obj.timer = 1;
                    }
#endif
                    if ((s16)t->text.unkC6 != -1) {
                        if (--t->text.unkCC == 0) {
#ifdef VERSION_JP
                            Sound_PlayGetChannel(g_JpTextSfxIds[t->text.unkC6]);
#else
                            Sound_Play(11, t->text.unkC6);
#endif
                            t->text.unkCC = 3;
                        }
                    }
                    break;
                }
                }
            }
            break;
        case 1:
            if (t->text.unkB8 == 0) {
                switch (t->text.delay) {
#ifdef VERSION_JP
                case 6:
                case 12:
                    if (sp_PadPressed & sp_BtnCancel) {
                        t->obj.substate = 0;
                    }
                    break;
                case 1:
                    if (--t->obj.timer == 0 || (sp_PadPressed & sp_BtnCancel)) {
                        t->obj.timer = 1;
                        t->obj.substate = 0;
                    }
                    break;
#else
                case 3:
                case 6:
                    if (sp_PadPressed & sp_BtnJump) {
                        t->obj.substate = 0;
                    }
                    break;
                case 2:
                    if (--t->obj.timer == 0 || (sp_PadPressed & sp_BtnJump)) {
                        t->obj.timer = 1;
                        t->obj.substate = 0;
                    }
                    break;
#endif
                }
            } else {
#ifdef VERSION_JP
                if (sp_DialogSkipLocked == 0 && (sp_PadPressed & 0x10)) {
#else
                if (sp_DialogSkipLocked == 0 && (sp_PadPressed & 0x4000)) {
#endif
                    Sound_Play(10, 10);
                    Task_SaveSubstatesAndTransition(4);
                    t->text.delay = 0;
                    t->obj.timer = 2;
                    ImageSlot_ReleaseList(t->text.list);
                    t->obj.state = 2;
                    t->obj.substate = 0;
                }
#ifdef VERSION_JP
                if (sp_PadPressed & 0x40) {
                    Sound_Play(27, 28);
                    t->obj.substate = 0;
                }
#else
                if (sp_PadPressed & 0x2000) {
                    Sound_Play(27, 28);
                    t->obj.timer = 1;
                    t->obj.substate = 0;
                }
#endif
            }
            break;
        }
        if (t->obj.dirFlags != 0) {
            Gte_CopyBaseCameraMatrix(m20);
            v40->x = t->obj.originX;
            v40->y = t->obj.originY;
            v40->z = t->obj.originZ;
            MulMatrix0(&sp_ViewCam.mat, m20, m00);
            ApplyRotMatrix(v40, m00->t);
            m00->t[0] += sp_ViewCam.mat.t[0];
            m00->t[1] += sp_ViewCam.mat.t[1];
            m00->t[2] += sp_ViewCam.mat.t[2];
            SetRotMatrix(m00);
            SetTransMatrix(m00);
            v48->x = 0;
            v48->y = 0;
            v48->z = 0;
            gte_ldv0(v48);
            gte_rtps();
            {
                s32 xy;
                s32 sy;
                s32 nx, ny;

                gte_stsxy(sxy);
                xy = *sxy;
                t->obj.x.h.i = xy;
                sy = *sxy >> 16;
                nx = xy + t->text.dx;
                t->text.x = nx;
                t->obj.z.h.i = 0;
                ny = (xy >> 16) + t->text.dy;
                t->text.y = ny;
                t->obj.y.h.i = sy;
            }
        }
#ifdef VERSION_JP
        if ((s16)t->text.x < 0) {
            t->text.x = 0;
        }
        if ((s16)t->text.y < 0) {
            t->text.y = 0;
        }
#else
        if ((s16)t->text.x < 8) {
            t->text.x = 8;
        }
#ifdef VERSION_EU
        if ((s16)t->text.y < 24) {
            t->text.y = 24;
        }
#else
        if ((s16)t->text.y < 8) {
            t->text.y = 8;
        }
#endif
#endif
        {
            s16 margin;

#ifdef VERSION_JP
            margin = 320 - (t->text.x + t->text.width);
#else
            margin = 312 - (t->text.x + t->text.width);
#endif
            if (margin < 0) {
                t->text.x += margin;
            }
#ifdef VERSION_JP
            margin = 224 - (t->text.y + t->text.height);
#elif defined(VERSION_EU)
            margin = 232 - (t->text.y + t->text.height);
#else
            margin = 216 - (t->text.y + t->text.height);
#endif
            if (margin < 0) {
                t->text.y += margin;
            }
        }
        g_TextListHeaders[t->text.list].x = t->text.x;
        g_TextListHeaders[t->text.list].y = t->text.y;
        if (g_TextListHeaders[t->text.list].count != -1) {
            t->obj.inView = 1;
            ObjList3_Push(&t->obj);
        }
        if ((s16)t->text.unkD2 != -1) {
            if (--t->text.unkD2 == 0) {
                ImageSlot_ReleaseList(t->text.list);
                TEXT_RESET_PLAYER();
                t->obj.state = 3;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Actor_FreeEffect(&t->obj);
        break;
    }
}
#undef TEXT_RESET_PLAYER

/* Build the position list and return the text object allocated by Text_Create. */
void *Text_CreateAtPos(s32 a0, s32 a1, s16 a2, s16 a3) {
    s16 buf[6];
    buf[1] = a2;
    buf[3] = a3;
    buf[5] = 0;
    return Text_Create(a0, a1, buf, 0, -1);
}

/* Like Text_CreateAtPos but with a caller-supplied last argument. */
void Text_CreateAtPosWithArg(s32 a0, s32 a1, s16 a2, s16 a3, s16 a4) {
    s16 buf[6];
    buf[1] = a2;
    buf[3] = a3;
    buf[5] = 0;
    Text_Create(a0, a1, buf, 0, a4);
}

/* Wrapper: return Text_Create(a0, a1, a2, 1, -1). */
void *Text_CreateDefault(s32 a0, s32 a1, void *a2) {
    return Text_Create(a0, a1, a2, 1, -1);
}

/* Wrapper: return Text_Create(a0, a1, a2, 1, a3). */
void *Text_CreateWithArg(s32 a0, s32 a1, void *a2, s16 a3) {
    return Text_Create(a0, a1, a2, 1, a3);
}

typedef union {
    Obj obj;
    struct {
        u8 pad0[0x94];
        u8 *commands;
        u8 pad98[0xB4 - 0x98];
        u16 delay, unkB6, unkB8, dx, dy, x, y;
        u16 width, height;
        u16 unkC6, index, list, unkCC, cursorX, cursorY, unkD2;
    } text;
} TextObject;

/* Reserve a list, initialize its text object and locate the first command. */
void *Text_Create(s32 group, s32 message, void *pos, s32 mode, s32 arg) {
    s16 *coords = pos;
    s32 flag = mode;
    u16 param = arg;
    s32 i, available;
    TextObject *t;
    u32 offset;
    u8 *base;

    for (i = 0; (available = i < 4); i++) {
        if (g_TextListHeaders[i].count == -1) {
            t = Actor_AllocEffect();
            if (t) {
                t->obj.active = 1;
                t->obj.type = 0x1A;
                t->obj.drawMode = 10;
                t->obj.variant = group;
                t->obj.tpage = 20;
                t->obj.depth = 50;
                t->obj.animTimer = 0;
                t->obj.dirFlags = flag;
                if ((s16)flag) {
                    t->obj.originX = coords[1];
                    t->obj.originY = coords[3];
                    t->obj.originZ = coords[5];
                } else {
                    t->obj.x.w = coords[1] << 16;
                    t->obj.y.w = coords[3] << 16;
                    t->obj.z.w = 0;
                }
                switch (g_TextSpeed) {
                case 0:
#ifdef VERSION_JP
                    t->text.delay = 12;
#else
                    t->text.delay = 6;
#endif
                    break;
                case 1:
#ifdef VERSION_JP
                    t->text.delay = 6;
#else
                    t->text.delay = 3;
#endif
                    break;
                case 2:
#ifdef VERSION_JP
                    t->text.delay = 1;
#else
                    t->text.delay = 2;
#endif
                    break;
                }
                t->text.width = 256;
                t->text.height = 48;
                t->text.unkB6 = 0xFFFF;
                t->text.unkB8 = 0;
                t->text.dx = -(*(volatile u16 *)&t->text.width >> 1);
                t->text.dy = -*(volatile u16 *)&t->text.height - 48;
                t->text.x = coords[1] + t->text.dx;
                t->text.y = coords[3] + t->text.dy;
                t->text.unkC6 = 0xFFFF;
                t->text.list = i;
                t->text.unkCC = 1;
                t->text.cursorX = 8;
#ifdef VERSION_JP
                t->text.cursorY = 8;
#else
                t->text.cursorY = 6;
#endif
                t->text.unkD2 = param;
                t->obj.timer = 1;
                t->obj.timer2 = 0;
                g_TextListHeaders[i].count = 0;
                base = (u8 *)*(volatile s32 *)sp_TextResTable;
                t->text.index = *(u16 *)(base + group * 2 + 16) + message;
                offset = t->text.index * 2;
                base = (u8 *)*(volatile s32 *)sp_TextResTable;
                base += *(u16 *)(base + 8);
                base += *(u16 *)(base + offset);
                t->text.commands = base;
                return t;
            }
        }
    }
    /* Exhausting the four lists leaves the loop test false and returns NULL. */
    return (void *)available;
}

typedef struct { u32 addr : 24; u32 len : 8; } TextTag;
void SetDrawLoad(void *packet, TileRect *rect);

/* The three uploads share the source cursor and rectangle. */
#define UPLOAD_TEXT_ROWS(rows, offsetY) { \
    packet = (TextTag *)sp_NextPrim; \
    rect.x = g_ImageSlots[slot].x; \
    rect.y = g_ImageSlots[slot].y + (offsetY); \
    rect.w = width; \
    rect.h = (rows); \
    SetDrawLoad(packet, &rect); \
    dest = (u16 *)(packet + 4); \
    for (i = 0; i < width * (rows); i++) { \
        *dest++ = *src++; \
    } \
    packet->addr = ((TextTag *)sp_CurFrameBuffer)[1].addr; \
    ((TextTag *)sp_CurFrameBuffer)[1].addr = (u32)packet; \
    sp_NextPrim += 0x44; \
}

/* Share a cached image or upload it to the last available slot. */
s32 ImageSlot_Acquire(u16 list, s32 item, s32 bank) {
    s16 slot = -1;
    s16 key = (bank << 12) | (item & 0xFFF);
    s32 i;
    u16 *src, *dest;
    u16 width, height, advance, attr;
    TextTag *packet;
    TileRect rect;

    for (i = 0; i < 60; i++) {
        if (g_ImageSlots[i].id == key) {
            g_ImageSlots[i].mask |= 1 << list;
            return (s16)i;
        }
        if (g_ImageSlots[i].id == -1) {
            slot = i;
        }
    }
    if (slot == -1) {
        return -1;
    }
    g_ImageSlots[slot].mask |= 1 << list;
    src = (u16 *)sp_TextResTable[bank];
    dest = (u16 *)((item * 2) + (u32)src);
    src = (u16 *)((u8 *)src + dest[0x48]);
    width = *src++;
    height = *src++;
    advance = *src++;
    attr = *src++;
    g_ImageSlots[slot].id = key;
    g_ImageSlots[slot].flags = 0;
    g_ImageSlots[slot].advance = advance;
    g_ImageSlots[slot].height = height;
    g_ImageSlots[slot].attr = attr;

    if (width * height < 27) {
        UPLOAD_TEXT_ROWS(height, 0);
    } else {
        UPLOAD_TEXT_ROWS(height >> 1, 0);
        UPLOAD_TEXT_ROWS(height >> 1, height >> 1);
    }
    return slot;
}

#undef UPLOAD_TEXT_ROWS

/* Releases list a0: clears bit a0 in the owner mask of every slot it references (freeing slots whose mask drops to 0) and marks the list empty (-1). */
void ImageSlot_ReleaseList(s32 n) {
    s32 i;
    s32 unused[2];
    if (g_TextListHeaders[n].count != -1) {
        for (i = 0; i < g_TextListHeaders[n].count; i++) {
            s32 k = g_TextDisplayLists[n][i].id;
            g_ImageSlots[k].mask &= ~(1 << n);
            if (g_ImageSlots[k].mask == 0) {
                g_ImageSlots[k].id = -1;
            }
        }
        g_TextListHeaders[n].count = -1;
    }
}

