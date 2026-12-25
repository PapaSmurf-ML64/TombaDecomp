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
extern EffectEntry D_8007D2E8[];
extern s32 D_1F8002C8[];
#endif

/* Each 12-byte record starts with the animation table pointer. */
extern s32 *D_8007D2F0[][3];

extern void func_8011BB54(void);
extern void func_80119894(void);

#ifdef VERSION_JP
#define PLAYER_E0 (*(s16 *)((u8 *)&g_Player + 0xD0))
#else
#define PLAYER_E0 (g_Player.unkE0)
#endif

/* Move six variants around the player and adjust brightness as the timer runs down. */
void Effect_OrbitSixAroundPlayer(Obj *o) {
    s16 y, z;

    switch (o->substate2) {
    case 0:
        switch (o->variant) {
        case 5:
            o->unk84 = 0;
            o->anim = (void *)D_8007D2F0[o->subtype][0][5];
            break;
        case 6:
            o->unk84 = 86;
            o->anim = (void *)D_8007D2F0[o->subtype][0][6];
            break;
        case 7:
            o->unk84 = 171;
            o->anim = (void *)D_8007D2F0[o->subtype][0][7];
            break;
        case 8:
            o->unk84 = 44;
            o->anim = (void *)D_8007D2F0[o->subtype][0][5];
            break;
        case 9:
            o->unk84 = 127;
            o->anim = (void *)D_8007D2F0[o->subtype][0][6];
            break;
        case 10:
            o->unk84 = 212;
            o->anim = (void *)D_8007D2F0[o->subtype][0][7];
            break;
        }
        Anim_ReloadCountdown(o);
        o->unk88 = 0;
        o->timer = 180;
        o->substate2++;
        /* fall through */
    case 1:
#ifndef VERSION_JP
        if (o->variant == 0 && !(D_1F8001F8 & 3)) {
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
            g_Player.unkCC = 3;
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
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->unk84, 8);
            y = Math_SinScale(o->unk84, 28) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->unk84, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 6:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->unk84, 16);
            y = Math_SinScale(o->unk84, 16) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->unk84, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 7:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->unk84, 24);
            y = Math_SinScale(o->unk84, 8) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->unk84, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 8:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->unk84, 4);
            y = Math_SinScale(o->unk84, 24) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->unk84, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 9:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->unk84, 20);
            y = Math_SinScale(o->unk84, 20) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->unk84, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        case 10:
            o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->unk84, 28);
            y = Math_SinScale(o->unk84, 12) - 8;
            o->y.h.i = g_Player.y.h.i + y;
            z = Math_SinScale(o->unk84, 4) - 4;
            o->xRef2->h.i = g_Player.xRef2->h.i + z;
            break;
        }
        o->unk84 = (o->unk84 + 16) & 0xFF;
        break;
    }
}

/* Place the three variants around the player with an increasing radius. */
void Effect_ExpandThreeAroundPlayer(Obj *o) {
    s16 y;

    switch (o->substate2) {
    case 0:
        o->anim = (void *)D_8007D2F0[o->subtype][0][0];
        Anim_ReloadCountdown(o);
        o->substate2++;
        switch (o->variant) {
        case 0:
            o->unk84 = 0;
            break;
        case 1:
            o->unk84 = 86;
            break;
        case 2:
            o->unk84 = 171;
            break;
        }
        o->timer = 49;
        o->unk88 = 0;
        break;
    case 1:
#ifndef VERSION_JP
        if (o->variant == 0 && !(D_1F8001F8 & 3)) {
            Pad_StartVibration(0, 0, 0xFF, 2);
        }
#endif
        Anim_Tick(o);
        o->inView = g_Player.inView;
        o->xRef->h.i = g_Player.xRef->h.i + Math_CosScale(o->unk84, o->unk88);
        if (o->variant != 0) {
            y = Math_SinScale(o->unk84, 8) + 8;
            o->y.h.i = g_Player.y.h.i + y;
        } else {
            y = Math_SinScale(o->unk84, 8) + 24;
            o->y.h.i = g_Player.y.h.i + y;
        }
        o->xRef2->h.i = g_Player.xRef2->h.i + Math_SinScale(o->unk84, o->unk88);
        o->unk84 = (o->unk84 + 16) & 0xFF;
        o->unk88 += o->unk88 < 12;
        o->depth = g_Player.depth;
        if (g_Player.unk69) {
            o->timer = 0;
        }
        if (--o->timer <= 0) {
#ifdef VERSION_JP
            if (PLAYER_E0 > 0) {
                g_Player.active = 3;
            } else {
                g_Player.active = 1;
            }
            g_Player.unkCC = 3;
            o->timer = 0;
            o->brightness = o->brightness ? o->brightness - 2 : 0;
            if (o->brightness == 0) {
                o->state = 2;
            }
#else
            o->timer = 0;
            g_Player.unkCC = 3;
            o->brightness = 0;
            o->state = 2;
#endif
        } else {
            o->brightness = o->brightness < 127 ? o->brightness + 8 : o->brightness;
        }
        break;
    }
}

/* Object state dispatch on +3 (0,1,2,9); outside state 9 plays sound 3 every 4th frame (D_1F8001F8 frame counter). */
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
    if (!(D_1F8001F8 & 3)) {
        Sound_Play(3, 0xC);
    }
#else
    if (o[3] != 9 && !(D_1F8001F8 & 3)) {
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
        if (!(D_1F8001F8 & 3)) {
            Sound_Play(3, 0xC);
        }
#else
        if (o->subtype != 9 && !(D_1F8001F8 & 3)) {
            Sound_Play(3, 0xC);
        }
#endif
        break;
    case 1:
        switch (o->substate2) {
        case 0:
            o->anim = (void *)D_8007D2F0[o->subtype][0][o->variant];
            Anim_ReloadCountdown(o);
            o->inView = g_Player.inView;
            o->depth = g_Player.depth - 1;
            o->brightness = 0x7F;
            if (g_GameState.unk58 == 3) {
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
            obj->unk1E = D_8007D2E8[obj->subtype].unk0;
            obj->model = D_1F8002C8[D_8007D2E8[obj->subtype].unk4];
            obj->anim = (void *)D_8007D2E8[obj->subtype].tbl[obj->variant];
            Anim_ReloadCountdown(obj);
            obj->unkA = 0xD;
            obj->unkD = 0x80;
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

/* Spawns an object of type 0x4E with id a0 and param a1 at the player's position (D_800A53A8..B0). */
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
    g_Player.unkCC = 2;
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

/* Dispatch on g_Stage (probably stage): 0 -> func_8011BB54, 3 -> func_80119894. */
void Stage_DispatchHook0Or3(void) {
    if (g_Stage == 0) {
        func_8011BB54();
    } else if (g_Stage == 3) {
        func_80119894();
    }
}
