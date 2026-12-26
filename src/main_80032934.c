#include "common.h"
extern void Effect_FollowPlayerFade(u8 *);
void Effect_FollowPlayerFade60(u8 *);
extern void Effect_InitFromTable7D2E8(u8 *);

#ifdef VERSION_JP
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 *tbl;
} EffectEntry;
extern EffectEntry g_EffectAnimSets[];
extern s32 sp_TexSlots[];
#endif

/* Each 12-byte record starts with the animation table pointer. */
extern s32 *g_EffectAnimTable[][3];

extern void x00_StartRotSeqContactTip(void);
extern void x03_ChooseChainInitUpdateArea(void);

#ifdef VERSION_JP
#define PLAYER_E0 (*(s16 *)((u8 *)&g_Player + 0xD0))
#else
#define PLAYER_E0 (g_Player.invulnTimer)
#endif

/* Move six variants around the player and adjust brightness as the timer runs down. */
void Effect_OrbitSixAroundPlayer(Obj *o) {
    s16 y, z;

    switch (o->substate2) {
    case 0:
        switch (o->variant) {
        case 5:
            o->rotX = 0;
            o->anim = (void *)g_EffectAnimTable[o->subtype][0][5];
            break;
        case 6:
            o->rotX = 86;
            o->anim = (void *)g_EffectAnimTable[o->subtype][0][6];
            break;
        case 7:
            o->rotX = 171;
            o->anim = (void *)g_EffectAnimTable[o->subtype][0][7];
            break;
        case 8:
            o->rotX = 44;
            o->anim = (void *)g_EffectAnimTable[o->subtype][0][5];
            break;
        case 9:
            o->rotX = 127;
            o->anim = (void *)g_EffectAnimTable[o->subtype][0][6];
            break;
        case 10:
            o->rotX = 212;
            o->anim = (void *)g_EffectAnimTable[o->subtype][0][7];
            break;
        }
        Anim_ReloadCountdown(o);
        o->rotY = 0;
        o->timer = 180;
        o->substate2++;
        /* fall through */
    case 1:
#ifndef VERSION_JP
        if (o->variant == 0 && !(sp_FrameCount & 3)) {
            Pad_StartVibration(0, 0, 0xFF, 2);
        }
#endif
        o->timer--;
        o->inView = g_Player.inView;
        if (o->timer > 60) {
            o->brightness = o->brightness < 127 ? o->brightness + 8 : o->brightness;
        } else if (o->timer < 0) {
            if (PLAYER_E0 > 0) {
                g_Player.active = 3;
            } else {
                g_Player.active = 1;
            }
            g_Player.auxParamB = 3;
            o->brightness = 0;
            o->state = 2;
        } else {
            o->brightness = o->brightness ? o->brightness - 2 : 0;
        }
        Anim_Tick(o);
        switch (o->variant) {
        case 0:
            o->xRef->h.i = g_Player.xRef->h.i;
            o->y.h.i = g_Player.y.h.i - 8;
            o->xRef2->h.i = g_Player.xRef2->h.i;
            break;
        case 5:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->rotX, 8);
            y = Math_SinScale(o->rotX, 28) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->rotX, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 6:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->rotX, 16);
            y = Math_SinScale(o->rotX, 16) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->rotX, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 7:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->rotX, 24);
            y = Math_SinScale(o->rotX, 8) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->rotX, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 8:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->rotX, 4);
            y = Math_SinScale(o->rotX, 24) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->rotX, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 9:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->rotX, 20);
            y = Math_SinScale(o->rotX, 20) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->rotX, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 10:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->rotX, 28);
            y = Math_SinScale(o->rotX, 12) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->rotX, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        }
        o->rotX = (o->rotX + 16) & 0xFF;
        break;
    }
}

/* Place the three variants around the player with an increasing radius. */
void Effect_ExpandThreeAroundPlayer(Obj *o) {
    s16 y;

    switch (o->substate2) {
    case 0:
        o->anim = (void *)g_EffectAnimTable[o->subtype][0][0];
        Anim_ReloadCountdown(o);
        o->substate2++;
        switch (o->variant) {
        case 0:
            o->rotX = 0;
            break;
        case 1:
            o->rotX = 86;
            break;
        case 2:
            o->rotX = 171;
            break;
        }
        o->timer = 49;
        o->rotY = 0;
        break;
    case 1:
#ifndef VERSION_JP
        if (o->variant == 0 && !(sp_FrameCount & 3)) {
            Pad_StartVibration(0, 0, 0xFF, 2);
        }
#endif
        Anim_Tick(o);
        o->inView = g_Player.inView;
        o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->rotX, o->rotY);
        if (o->variant != 0) {
            y = Math_SinScale(o->rotX, 8) + 8;
            o->y.h.i = g_Player.y.h.i + y;
        } else {
            y = Math_SinScale(o->rotX, 8) + 24;
            o->y.h.i = g_Player.y.h.i + y;
        }
        o->xRef2->h.i = g_Player.xRef2->h.i + Math_SinScale(o->rotX, o->rotY);
        o->rotX = (o->rotX + 16) & 0xFF;
        o->rotY += o->rotY < 12;
        o->depth = g_Player.depth;
        if (g_Player.hitFlag) {
            o->timer = 0;
        }
        if (--o->timer <= 0) {
#ifdef VERSION_JP
            if (PLAYER_E0 > 0) {
                g_Player.active = 3;
            } else {
                g_Player.active = 1;
            }
            g_Player.auxParamB = 3;
            o->timer = 0;
            o->brightness = o->brightness ? o->brightness - 2 : 0;
            if (o->brightness == 0) {
                o->state = 2;
            }
#else
            o->timer = 0;
            g_Player.auxParamB = 3;
            o->brightness = 0;
            o->state = 2;
#endif
        } else {
            o->brightness = o->brightness < 127 ? o->brightness + 8 : o->brightness;
        }
        break;
    }
}

/* Object state dispatch on +3 (0,1,2,9); outside state 9 plays sound 3 every 4th frame (sp_FrameCount frame counter). */
void Effect_DispatchSubtypeWithSfx(u8 *o) {
    switch (o[3]) {
    case 0:
        Effect_FollowPlayerFade(o);
        break;
    case 1:
        Effect_OrbitSixAroundPlayer((Obj *)o);
        break;
    case 2:
        Effect_ExpandThreeAroundPlayer((Obj *)o);
        break;
#ifndef VERSION_JP
    case 9:
        Effect_FollowPlayerFade60(o);
        break;
#endif
    }
#ifdef VERSION_JP
    if (!(sp_FrameCount & 3)) {
        Sound_Play(3, 0xC);
    }
#else
    if (o[3] != 9 && !(sp_FrameCount & 3)) {
        Sound_Play(3, 0xC);
    }
#endif
}

/* Run the actor handler in mode 0 or update the selected animation in mode 1. */
void Effect_UpdateMode0Or1(Obj *o) {
    Obj_DispatchIfVisible(o);
    switch (o->substate) {
    case 0:
        switch (o->subtype) {
        case 0:
            Effect_FollowPlayerFade((u8 *)o);
            break;
        case 1:
            Effect_OrbitSixAroundPlayer(o);
            break;
        case 2:
            Effect_ExpandThreeAroundPlayer(o);
            break;
#ifndef VERSION_JP
        case 9:
            Effect_FollowPlayerFade60((u8 *)o);
            break;
#endif
        }
#ifdef VERSION_JP
        if (!(sp_FrameCount & 3)) {
            Sound_Play(3, 0xC);
        }
#else
        if (o->subtype != 9 && !(sp_FrameCount & 3)) {
            Sound_Play(3, 0xC);
        }
#endif
        break;
    case 1:
        switch (o->substate2) {
        case 0:
            o->anim = (void *)g_EffectAnimTable[o->subtype][0][o->variant];
            Anim_ReloadCountdown(o);
            o->inView = g_Player.inView;
            o->depth = g_Player.depth - 1;
            o->brightness = 0x7F;
            if (g_GameState.playerOutfit == 3) {
                o->brightness = 0x40;
            }
            o->substate2++;
            break;
        case 1:
            if (Anim_Tick(o)) {
                o->state = 2;
                o->substate = 0;
                o->substate2 = 0;
            }
            if (o->inView == 0) {
                o->state = 2;
                o->substate = 0;
                o->substate2 = 0;
            }
            break;
        }
        break;
    }
}

/* Object state machine on +4: 0 init (Effect_InitFromTable7D2E8), 1 run Effect_UpdateMode0Or1 unless player class is 5, 2 advance, 3 free (Actor_FreeEffect). */
void Effect_UpdatePlayerAura(u8 *o) {
    switch (o[4]) {
    case 0:
#ifdef VERSION_JP
        {
            Obj *obj = (Obj *)o;
            obj->tpage = g_EffectAnimSets[obj->subtype].unk0;
            obj->model = sp_TexSlots[g_EffectAnimSets[obj->subtype].unk4];
            obj->anim = (void *)g_EffectAnimSets[obj->subtype].tbl[obj->variant];
            Anim_ReloadCountdown(obj);
            obj->drawMode = 0xD;
            obj->renderFlags = 0x80;
            obj->depth = -7;
            obj->rot = 0;
            obj->brightness = 0;
            obj->dispatchList |= 0x80;
            obj->state++;
        }
#else
        Effect_InitFromTable7D2E8(o);
#endif
        break;
    case 1:
        if (*(u8 *)&g_Player != 5) {
            Effect_UpdateMode0Or1((Obj *)o);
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

/* Like Effect_SpawnPlayerAuraAtPlayer but with the mode byte (+5) given by the caller. */
void Effect_SpawnPlayerAuraWithMode(s32 id, s32 param, s32 mode) {
    u8 *o = Actor_AllocEffect();
    if (o != NULL) {
        o[0] = 1;
        o[2] = OBJ_EFFECT_PLAYER_AURA;
        o[3] = id;
        o[0xC] = param;
        *(s32 *)(o + 0x10) = g_Player.x.w;
        *(s32 *)(o + 0x14) = g_Player.y.w;
        *(s32 *)(o + 0x18) = g_Player.z.w;
        o[5] = mode;
    }
}

/* Spawns an object of type 0x4E with id a0 and param a1 at the player's position (g_Player.x..z). */
void Effect_SpawnPlayerAuraAtPlayer(s32 id, s32 param) {
    u8 *o = Actor_AllocEffect();
    if (o != NULL) {
        o[0] = 1;
        o[2] = OBJ_EFFECT_PLAYER_AURA;
        o[3] = id;
        o[0xC] = param;
        *(s32 *)(o + 0x10) = g_Player.x.w;
        *(s32 *)(o + 0x14) = g_Player.y.w;
        *(s32 *)(o + 0x18) = g_Player.z.w;
        o[5] = 1;
    }
}

/* Spawn the selected group of type-0x4E actors at the player. */
#define SPAWN_TYPE_4E(id, param, mode) do { \
    s32 _p = (param); \
    u8 *o = Actor_AllocEffect(); \
    if (o != NULL) { \
        o[0] = 1; \
        o[2] = OBJ_EFFECT_PLAYER_AURA; \
        o[3] = (id); \
        o[0xC] = _p; \
        *(s32 *)(o + 0x10) = g_Player.x.w; \
        *(s32 *)(o + 0x14) = g_Player.y.w; \
        *(s32 *)(o + 0x18) = g_Player.z.w; \
        o[5] = (mode); \
    } \
} while (0)

void Actor_SpawnGroups(s16 selector) {
#ifdef VERSION_JP
    g_Player.active = 7;
#else
    if (selector != 2) {
        g_Player.active = 7;
    }
#endif
    g_Player.auxParamB = 2;
    switch (selector) {
    case 0:
        common_SpawnLaunchBounceItemAtPlayer(0, 0, 0);
        SPAWN_TYPE_4E(selector, 1, 0);
        break;
    case 1:
        common_SpawnLaunchBounceItemAtPlayer(1, 0, 0);
        SPAWN_TYPE_4E(selector, 5, 0);
        SPAWN_TYPE_4E(selector, 6, 0);
        SPAWN_TYPE_4E(selector, 7, 0);
        SPAWN_TYPE_4E(selector, 8, 0);
        SPAWN_TYPE_4E(selector, 9, 0);
        SPAWN_TYPE_4E(selector, 10, 0);
        break;
    case 2:
        SPAWN_TYPE_4E(selector, 0, 0);
        SPAWN_TYPE_4E(selector, 1, 0);
        SPAWN_TYPE_4E(selector, 2, 0);
        break;
    }
}
#undef SPAWN_TYPE_4E

#ifndef VERSION_JP
/* Empty stub. */
void Stage_NopStub(void) {
}
#endif

/* Dispatch on g_Stage (probably stage): 0 -> x00_StartRotSeqContactTip, 3 -> x03_ChooseChainInitUpdateArea. */
void Stage_DispatchHook0Or3(void) {
    if (g_Stage == 0) {
        x00_StartRotSeqContactTip();
    } else if (g_Stage == 3) {
        x03_ChooseChainInitUpdateArea();
    }
}
