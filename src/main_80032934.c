#include "common.h"
extern void func_800325C0(u8 *);
void func_800327D8(u8 *);
extern void func_80032374(u8 *);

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
#define PLAYER_E0 (*(s16 *)((u8 *)&D_800A5398 + 0xD0))
#else
#define PLAYER_E0 (D_800A5398.unkE0)
#endif

/* Move six variants around the player and adjust brightness as the timer runs down. */
void func_80032934(Obj *o) {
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
        func_800229FC(o);
        o->unk88 = 0;
        o->timer = 180;
        o->substate2++;
        /* fall through */
    case 1:
#ifndef VERSION_JP
        if (o->variant == 0 && !(D_1F8001F8 & 3)) {
            func_80028A74(0, 0, 0xFF, 2);
        }
#endif
        o->timer--;
        o->inView = D_800A5398.inView;
        if (o->timer > 60) {
            o->brightness = o->brightness < 127 ? o->brightness + 8 : o->brightness;
        } else if (o->timer < 0) {
            if (PLAYER_E0 > 0) {
                D_800A5398.active = 3;
            } else {
                D_800A5398.active = 1;
            }
            D_800A5398.unkCC = 3;
            o->brightness = 0;
            o->state = 2;
        } else {
            o->brightness = o->brightness ? o->brightness - 2 : 0;
        }
        func_80022A50(o);
        switch (o->variant) {
        case 0:
            o->xRef->h.i = D_800A5398.xRef->h.i;
            o->y.h.i = D_800A5398.y.h.i - 8;
            o->xRef2->h.i = D_800A5398.xRef2->h.i;
            break;
        case 5:
            o->xRef->h.i = D_800A5398.xRef->h.i + func_8002296C(o->unk84, 8);
            y = func_8002293C(o->unk84, 28) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->xRef2->h.i = D_800A5398.xRef2->h.i + z;
            break;
        case 6:
            o->xRef->h.i = D_800A5398.xRef->h.i + func_8002296C(o->unk84, 16);
            y = func_8002293C(o->unk84, 16) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->xRef2->h.i = D_800A5398.xRef2->h.i + z;
            break;
        case 7:
            o->xRef->h.i = D_800A5398.xRef->h.i + func_8002296C(o->unk84, 24);
            y = func_8002293C(o->unk84, 8) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->xRef2->h.i = D_800A5398.xRef2->h.i + z;
            break;
        case 8:
            o->xRef->h.i = D_800A5398.xRef->h.i + func_8002296C(o->unk84, 4);
            y = func_8002293C(o->unk84, 24) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->xRef2->h.i = D_800A5398.xRef2->h.i + z;
            break;
        case 9:
            o->xRef->h.i = D_800A5398.xRef->h.i + func_8002296C(o->unk84, 20);
            y = func_8002293C(o->unk84, 20) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->xRef2->h.i = D_800A5398.xRef2->h.i + z;
            break;
        case 10:
            o->xRef->h.i = D_800A5398.xRef->h.i + func_8002296C(o->unk84, 28);
            y = func_8002293C(o->unk84, 12) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->xRef2->h.i = D_800A5398.xRef2->h.i + z;
            break;
        }
        o->unk84 = (o->unk84 + 16) & 0xFF;
        break;
    }
}

/* Place the three variants around the player with an increasing radius. */
void func_80032DB4(Obj *o) {
    s16 y;

    switch (o->substate2) {
    case 0:
        o->anim = (void *)D_8007D2F0[o->subtype][0][0];
        func_800229FC(o);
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
            func_80028A74(0, 0, 0xFF, 2);
        }
#endif
        func_80022A50(o);
        o->inView = D_800A5398.inView;
        o->xRef->h.i = D_800A5398.xRef->h.i + func_8002296C(o->unk84, o->unk88);
        if (o->variant != 0) {
            y = func_8002293C(o->unk84, 8) + 8;
            o->y.h.i = D_800A5398.y.h.i + y;
        } else {
            y = func_8002293C(o->unk84, 8) + 24;
            o->y.h.i = D_800A5398.y.h.i + y;
        }
        o->xRef2->h.i = D_800A5398.xRef2->h.i + func_8002293C(o->unk84, o->unk88);
        o->unk84 = (o->unk84 + 16) & 0xFF;
        o->unk88 += o->unk88 < 12;
        o->depth = D_800A5398.depth;
        if (D_800A5398.unk69) {
            o->timer = 0;
        }
        if (--o->timer <= 0) {
#ifdef VERSION_JP
            if (PLAYER_E0 > 0) {
                D_800A5398.active = 3;
            } else {
                D_800A5398.active = 1;
            }
            D_800A5398.unkCC = 3;
            o->timer = 0;
            o->brightness = o->brightness ? o->brightness - 2 : 0;
            if (o->brightness == 0) {
                o->state = 2;
            }
#else
            o->timer = 0;
            D_800A5398.unkCC = 3;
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
void func_8003301C(u8 *o) {
    switch (o[3]) {
    case 0:
        func_800325C0(o);
        break;
    case 1:
        func_80032934((Obj *)o);
        break;
    case 2:
        func_80032DB4((Obj *)o);
        break;
#ifndef VERSION_JP
    case 9:
        func_800327D8(o);
        break;
#endif
    }
#ifdef VERSION_JP
    if (!(D_1F8001F8 & 3)) {
        func_80020058(3, 0xC);
    }
#else
    if (o[3] != 9 && !(D_1F8001F8 & 3)) {
        func_80020058(3, 0xC);
    }
#endif
}

/* Run the actor handler in mode 0 or update the selected animation in mode 1. */
void func_800330EC(Obj *o) {
    func_80022E44(o);
    switch (o->substate) {
    case 0:
        switch (o->subtype) {
        case 0:
            func_800325C0((u8 *)o);
            break;
        case 1:
            func_80032934(o);
            break;
        case 2:
            func_80032DB4(o);
            break;
#ifndef VERSION_JP
        case 9:
            func_800327D8((u8 *)o);
            break;
#endif
        }
#ifdef VERSION_JP
        if (!(D_1F8001F8 & 3)) {
            func_80020058(3, 0xC);
        }
#else
        if (o->subtype != 9 && !(D_1F8001F8 & 3)) {
            func_80020058(3, 0xC);
        }
#endif
        break;
    case 1:
        switch (o->substate2) {
        case 0:
            o->anim = (void *)D_8007D2F0[o->subtype][0][o->variant];
            func_800229FC(o);
            o->inView = D_800A5398.inView;
            o->depth = D_800A5398.depth - 1;
            o->brightness = 0x7F;
            if (D_8009BCA0.unk58 == 3) {
                o->brightness = 0x40;
            }
            o->substate2++;
            break;
        case 1:
            if (func_80022A50(o)) {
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

/* Object state machine on +4: 0 init (func_80032374), 1 run func_800330EC unless player class is 5, 2 advance, 3 free (func_80018780). */
void func_800332CC(u8 *o) {
    switch (o[4]) {
    case 0:
#ifdef VERSION_JP
        {
            Obj *obj = (Obj *)o;
            obj->unk1E = D_8007D2E8[obj->subtype].unk0;
            obj->model = D_1F8002C8[D_8007D2E8[obj->subtype].unk4];
            obj->anim = (void *)D_8007D2E8[obj->subtype].tbl[obj->variant];
            func_800229FC(obj);
            obj->unkA = 0xD;
            obj->unkD = 0x80;
            obj->depth = -7;
            obj->rot = 0;
            obj->brightness = 0;
            obj->dispatchList |= 0x80;
            obj->state++;
        }
#else
        func_80032374(o);
#endif
        break;
    case 1:
        if (*(u8 *)&D_800A5398 != 5) {
            func_800330EC((Obj *)o);
        }
        break;
    case 2:
        o[4]++;
        break;
    case 3:
        func_80018780(o);
        break;
    }
}

/* Like func_80033404 but with the mode byte (+5) given by the caller. */
void func_80033374(s32 id, s32 param, s32 mode) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0x4E;
        o[3] = id;
        o[0xC] = param;
        *(s32 *)(o + 0x10) = D_800A5398.x.w;
        *(s32 *)(o + 0x14) = D_800A5398.y.w;
        *(s32 *)(o + 0x18) = D_800A5398.z.w;
        o[5] = mode;
    }
}

/* Spawns an object of type 0x4E with id a0 and param a1 at the player's position (D_800A53A8..B0). */
void func_80033404(s32 id, s32 param) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0x4E;
        o[3] = id;
        o[0xC] = param;
        *(s32 *)(o + 0x10) = D_800A5398.x.w;
        *(s32 *)(o + 0x14) = D_800A5398.y.w;
        *(s32 *)(o + 0x18) = D_800A5398.z.w;
        o[5] = 1;
    }
}

/* Spawn the selected group of type-0x4E actors at the player. */
#define SPAWN_TYPE_4E(id, param, mode) do { \
    s32 _p = (param); \
    u8 *o = func_800183E4(); \
    if (o != NULL) { \
        o[0] = 1; \
        o[2] = 0x4E; \
        o[3] = (id); \
        o[0xC] = _p; \
        *(s32 *)(o + 0x10) = D_800A5398.x.w; \
        *(s32 *)(o + 0x14) = D_800A5398.y.w; \
        *(s32 *)(o + 0x18) = D_800A5398.z.w; \
        o[5] = (mode); \
    } \
} while (0)

void func_80033488(s16 selector) {
#ifdef VERSION_JP
    D_800A5398.active = 7;
#else
    if (selector != 2) {
        D_800A5398.active = 7;
    }
#endif
    D_800A5398.unkCC = 2;
    switch (selector) {
    case 0:
        func_80110DA0(0, 0, 0);
        SPAWN_TYPE_4E(selector, 1, 0);
        break;
    case 1:
        func_80110DA0(1, 0, 0);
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
void func_80033858(void) {
}
#endif

/* Dispatch on D_8009BCC8 (probably stage): 0 -> func_8011BB54, 3 -> func_80119894. */
void func_80033860(void) {
    if (D_8009BCC8 == 0) {
        func_8011BB54();
    } else if (D_8009BCC8 == 3) {
        func_80119894();
    }
}
