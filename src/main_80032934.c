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

    switch (o->unk6) {
    case 0:
        switch (o->unkC) {
        case 5:
            o->unk84 = 0;
            o->unk24 = (void *)D_8007D2F0[o->unk3][0][5];
            break;
        case 6:
            o->unk84 = 86;
            o->unk24 = (void *)D_8007D2F0[o->unk3][0][6];
            break;
        case 7:
            o->unk84 = 171;
            o->unk24 = (void *)D_8007D2F0[o->unk3][0][7];
            break;
        case 8:
            o->unk84 = 44;
            o->unk24 = (void *)D_8007D2F0[o->unk3][0][5];
            break;
        case 9:
            o->unk84 = 127;
            o->unk24 = (void *)D_8007D2F0[o->unk3][0][6];
            break;
        case 10:
            o->unk84 = 212;
            o->unk24 = (void *)D_8007D2F0[o->unk3][0][7];
            break;
        }
        func_800229FC(o);
        o->unk88 = 0;
        o->unk20 = 180;
        o->unk6++;
        /* fall through */
    case 1:
#ifndef VERSION_JP
        if (o->unkC == 0 && !(D_1F8001F8 & 3)) {
            func_80028A74(0, 0, 0xFF, 2);
        }
#endif
        o->unk20--;
        o->unk1 = D_800A5398.unk1;
        if (o->unk20 > 60) {
            o->unk6B = o->unk6B < 127 ? o->unk6B + 8 : o->unk6B;
        } else if (o->unk20 < 0) {
            if (PLAYER_E0 > 0) {
                D_800A5398.unk0 = 3;
            } else {
                D_800A5398.unk0 = 1;
            }
            D_800A5398.unkCC = 3;
            o->unk6B = 0;
            o->unk4 = 2;
        } else {
            o->unk6B = o->unk6B ? o->unk6B - 2 : 0;
        }
        func_80022A50(o);
        switch (o->unkC) {
        case 0:
            o->unk40->h.i = D_800A5398.unk40->h.i;
            o->y.h.i = D_800A5398.y.h.i - 8;
            o->unk44->h.i = D_800A5398.unk44->h.i;
            break;
        case 5:
            o->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(o->unk84, 8);
            y = func_8002293C(o->unk84, 28) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->unk44->h.i = D_800A5398.unk44->h.i + z;
            break;
        case 6:
            o->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(o->unk84, 16);
            y = func_8002293C(o->unk84, 16) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->unk44->h.i = D_800A5398.unk44->h.i + z;
            break;
        case 7:
            o->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(o->unk84, 24);
            y = func_8002293C(o->unk84, 8) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->unk44->h.i = D_800A5398.unk44->h.i + z;
            break;
        case 8:
            o->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(o->unk84, 4);
            y = func_8002293C(o->unk84, 24) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->unk44->h.i = D_800A5398.unk44->h.i + z;
            break;
        case 9:
            o->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(o->unk84, 20);
            y = func_8002293C(o->unk84, 20) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->unk44->h.i = D_800A5398.unk44->h.i + z;
            break;
        case 10:
            o->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(o->unk84, 28);
            y = func_8002293C(o->unk84, 12) - 8;
            o->y.h.i = D_800A5398.y.h.i + y;
            z = func_8002293C(o->unk84, 4) - 4;
            o->unk44->h.i = D_800A5398.unk44->h.i + z;
            break;
        }
        o->unk84 = (o->unk84 + 16) & 0xFF;
        break;
    }
}

/* Place the three variants around the player with an increasing radius. */
void func_80032DB4(Obj *o) {
    s16 y;

    switch (o->unk6) {
    case 0:
        o->unk24 = (void *)D_8007D2F0[o->unk3][0][0];
        func_800229FC(o);
        o->unk6++;
        switch (o->unkC) {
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
        o->unk20 = 49;
        o->unk88 = 0;
        break;
    case 1:
#ifndef VERSION_JP
        if (o->unkC == 0 && !(D_1F8001F8 & 3)) {
            func_80028A74(0, 0, 0xFF, 2);
        }
#endif
        func_80022A50(o);
        o->unk1 = D_800A5398.unk1;
        o->unk40->h.i = D_800A5398.unk40->h.i + func_8002296C(o->unk84, o->unk88);
        if (o->unkC != 0) {
            y = func_8002293C(o->unk84, 8) + 8;
            o->y.h.i = D_800A5398.y.h.i + y;
        } else {
            y = func_8002293C(o->unk84, 8) + 24;
            o->y.h.i = D_800A5398.y.h.i + y;
        }
        o->unk44->h.i = D_800A5398.unk44->h.i + func_8002293C(o->unk84, o->unk88);
        o->unk84 = (o->unk84 + 16) & 0xFF;
        o->unk88 += o->unk88 < 12;
        o->unkF = D_800A5398.unkF;
        if (D_800A5398.unk69) {
            o->unk20 = 0;
        }
        if (--o->unk20 <= 0) {
#ifdef VERSION_JP
            if (PLAYER_E0 > 0) {
                D_800A5398.unk0 = 3;
            } else {
                D_800A5398.unk0 = 1;
            }
            D_800A5398.unkCC = 3;
            o->unk20 = 0;
            o->unk6B = o->unk6B ? o->unk6B - 2 : 0;
            if (o->unk6B == 0) {
                o->unk4 = 2;
            }
#else
            o->unk20 = 0;
            D_800A5398.unkCC = 3;
            o->unk6B = 0;
            o->unk4 = 2;
#endif
        } else {
            o->unk6B = o->unk6B < 127 ? o->unk6B + 8 : o->unk6B;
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
    switch (o->unk5) {
    case 0:
        switch (o->unk3) {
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
        if (o->unk3 != 9 && !(D_1F8001F8 & 3)) {
            func_80020058(3, 0xC);
        }
#endif
        break;
    case 1:
        switch (o->unk6) {
        case 0:
            o->unk24 = (void *)D_8007D2F0[o->unk3][0][o->unkC];
            func_800229FC(o);
            o->unk1 = D_800A5398.unk1;
            o->unkF = D_800A5398.unkF - 1;
            o->unk6B = 0x7F;
            if (D_8009BCA0.unk58 == 3) {
                o->unk6B = 0x40;
            }
            o->unk6++;
            break;
        case 1:
            if (func_80022A50(o)) {
                o->unk4 = 2;
                o->unk5 = 0;
                o->unk6 = 0;
            }
            if (o->unk1 == 0) {
                o->unk4 = 2;
                o->unk5 = 0;
                o->unk6 = 0;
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
            obj->unk1E = D_8007D2E8[obj->unk3].unk0;
            obj->unk3C = D_1F8002C8[D_8007D2E8[obj->unk3].unk4];
            obj->unk24 = (void *)D_8007D2E8[obj->unk3].tbl[obj->unkC];
            func_800229FC(obj);
            obj->unkA = 0xD;
            obj->unkD = 0x80;
            obj->unkF = -7;
            obj->unk8C = 0;
            obj->unk6B = 0;
            obj->unk1C |= 0x80;
            obj->unk4++;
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
    D_800A5398.unk0 = 7;
#else
    if (selector != 2) {
        D_800A5398.unk0 = 7;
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
