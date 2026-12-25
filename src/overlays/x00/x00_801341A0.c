#include "common.h"
#include "agentS_obj.h"

typedef struct {
    s16 command;
    s16 value;
} X00Command;

extern X00Command *D_801389E4[];
extern void *D_8013A614, *D_8013A618, *D_8013A61C, *D_8013A620;
extern void *D_8013A624, *D_8013A628, *D_8013A634;
extern u8 D_800771FC[], D_8009C115, D_800A5401;
#ifdef VERSION_JP
extern u16 D_1F8003C8;
#endif

void func_800225F0(Obj *, u16);
void func_80134E50(Obj *obj);

/* Run the area interaction script, including dialogue and health recovery. */
void func_801341A0(Obj *obj) {
    u8 state = obj->unk4;
    X00Command *cmd;
    SPos pos;
    Obj *child;

    /* Volatile index reads keep the command advance after the state changes. */
    switch (state) {
    case 0:
        if (D_8009C10D != 255) {
            D_8009BCA7 = 1;
            switch (D_8009C40C[0]) {
            case 0:
                obj->unkB4 = 0;
                break;
            case 1:
            case 2:
            case 3:
                obj->unkB4 = 1;
                break;
            case 4:
                obj->unkB4 = 2;
                break;
            }
        } else if (D_8009C115 != 255) {
            D_8009BCA7 = 1;
            switch (D_8009C40C[0]) {
            case 0:
                obj->unkB4 = 3;
                break;
            case 1:
            case 2:
            case 3:
                obj->unkB4 = 4;
                break;
            case 4:
                obj->unkB4 = 5;
                break;
            }
#ifndef VERSION_JP
        } else if (D_8009BCA0.unk38 < D_8009BCA0.unk39) {
            obj->unkB4 = 7;
#endif
        } else {
            obj->unkB4 = 6;
        }
        obj->unk0 = 2;
        obj->unkB6 = 0;
        obj->unk1E = 1;
        obj->unkD = 1;
        obj->unk8 = GetClut(192, 480);
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A614;
        func_800229FC(obj);
        obj->unkA = 0;
        obj->unkF = 0;
        obj->unk2E = 0;
        obj->unk28 = D_800771FC;
        obj->unk20 = 0;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        cmd = D_801389E4[obj->unkB4];
        cmd += obj->unkB6;
        switch (cmd->command) {
        case 0:
            break;
        case 1:
            if (!obj->unk20) {
                obj->unk20 = cmd->value;
            } else if (--obj->unk20 == 0) {
                obj->unkB6++;
            }
            break;
        case 2:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_8013A624;
                func_800229FC(obj);
                obj->unk40->w = 136 << 16;
                obj->y.w = -0x3C0000;
                obj->unk5++;
                break;
            case 1:
#ifdef VERSION_JP
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 32) < 64 &&
                    (D_1F8001FC & D_1F8003C8) && D_800A5401 && D_800A539C == 1) {
                    if (D_800A53D8[1] - obj->unk40->h.i > 0) {
                        obj->unk2E = 0;
                    } else {
                        obj->unk2E = 1;
                    }
                    D_8009C618 = 0;
                    D_8009BCA7 = 1;
                    obj->unk24 = D_8013A628;
                    func_800229FC(obj);
                    obj->unk22 = 60;
                    obj->unk5++;
                }
#else
                if (D_8009C618 != 3 && (u16)(D_800A53D8[1] - obj->unk40->h.i + 32) < 64 &&
                    (D_1F8001FC & D_1F8003C4) && D_800A5401 && D_800A539C == 1) {
                    if (D_800A53D8[1] - obj->unk40->h.i > 0) {
                        obj->unk2E = 0;
                    } else {
                        obj->unk2E = 1;
                    }
                    D_800A539C = 5;
                    D_800A539D = 0;
                    D_800A539E = 0;
                    D_8009C618 = 0;
                    D_8009BCA7 = 1;
                    obj->unk24 = D_8013A628;
                    func_800229FC(obj);
                    obj->unk22 = 60;
                    obj->unk5++;
                }
#endif
                break;
            case 2:
                if (--obj->unk22 == 0) {
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 3:
#ifdef VERSION_JP
            if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 32) < 64 &&
                (D_1F8001FC & D_1F8003C8) && D_800A5401 && D_800A539C == 1) {
                if (D_800A53D8[1] - obj->unk40->h.i > 0) {
                    obj->unk2E = 0;
                } else {
                    obj->unk2E = 1;
                }
                D_8009C618 = 0;
                D_8009BCA7 = 1;
                obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            }
#else
            if (D_8009C618 != 3 && (u16)(D_800A53D8[1] - obj->unk40->h.i + 32) < 64 &&
                (D_1F8001FC & D_1F8003C4) && D_800A5401 && D_800A539C == 1) {
                if (D_800A53D8[1] - obj->unk40->h.i > 0) {
                    obj->unk2E = 0;
                } else {
                    obj->unk2E = 1;
                }
                D_800A539C = 5;
                D_800A539D = 0;
                D_800A539E = 0;
                D_8009C618 = 0;
                D_8009BCA7 = 1;
                obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            }
#endif
            break;
        case 4:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_8013A618;
                func_800229FC(obj);
                obj->unk5++;
                /* fall through */
            case 1:
                if (obj->unk40->h.i < 40) {
                    obj->unk2E = 0;
                }
                if (obj->unk40->h.i > 160) {
                    obj->unk2E = 1;
                }
                func_80022618(obj, obj->unk2E);
#ifdef VERSION_JP
                if (D_800A53D8[1] < 180) {
#else
                if (D_800A53D8[1] < 180 || D_800A539C == 1) {
#endif
                    D_800A53D8[1] = 180;
                    D_800A539C = 5;
                    D_800A539D = 0;
                    D_800A539E = 0;
                    D_8009BCA2 = 1;
                    /* Keep the event flag update together after setting player state. */
                    *(volatile u32 *)&D_8009BCEC |= 16;
                    obj->unk5 = 0;
                    obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
                }
                break;
            }
            break;
        case 5:
            switch (obj->unk5) {
            case 0:
                if (!obj->unk2E) {
                    obj->unk5 = 2;
                } else {
                    obj->unk24 = D_8013A634;
                    func_800229FC(obj);
                    obj->unk22 = 21;
                    obj->unk5++;
                }
                break;
            case 1:
                if (--obj->unk22 == 0) {
                    obj->unk2E = 0;
                    obj->unk5++;
                }
                break;
            case 2:
                func_80022618(obj, obj->unk2E);
                if (obj->unk40->h.i > 120) {
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 6:
            obj->unk24 = D_8013A61C;
            func_800229FC(obj);
            /* fall through */
        case 7:
            obj->unk90 = func_80030734(1, cmd->value, 120, 156);
            obj->unkB6++;
            break;
        case 8:
            if (obj->unk90->unk4 >= 2) {
                obj->unk24 = D_8013A614;
                func_800229FC(obj);
                obj->unk90->unk4++;
                obj->unkB6++;
            }
            break;
        case 9:
            func_8001E220(cmd->value, 0, 0);
            obj->unkB6++;
            break;
        case 10:
            func_8001E31C(cmd->value, 0);
            obj->unkB6++;
            break;
        case 11:
            D_8009BCA0.unk3D = 3;
            obj->unkB6++;
            break;
        case 12:
            if (D_8009BCA0.unk3D == 1) {
                obj->unkB6++;
            }
            break;
        case 13:
            D_8009BCA0.unk3D = 4;
            obj->unkB6++;
            break;
        case 14:
            if (D_8009BCA0.unk3D == 0) {
                obj->unkB6++;
            }
            break;
        case 15:
            D_1F8001CC = 1;
            D_1F8001CD = 3;
            D_1F8001C6 = 2;
            func_80020C00(0);
            func_80017154(1, D_8001F1C0);
            obj->unkB6++;
            break;
        case 16:
            func_8002065C();
            obj->unkB6++;
            break;
        case 17:
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            /* Read the position pointer after resetting the player substates. */
            D_800A53C6 = D_800A53D8[1] > (*(Fix32 *volatile *)&obj->unk40)->h.i;
            D_8009BCA7 = 1;
            obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            break;
        case 18:
            D_800A544A = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 0;
            obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            break;
        case 19:
            D_800A539C = 5;
            D_800A539D = 3;
            D_800A539E = 0;
            obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            break;
        case 20:
            D_8009C0FE = 2;
            D_8009C108 = 1;
            D_8009C0FC = 0;
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
            obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            break;
        case 21:
            child = obj->unk94;
            child->unk5 = 1;
            child->unk6 = 0;
            obj->unkB6++;
            break;
        case 22:
            child = obj->unk94;
            child->unk5 = 6;
            child->unk6 = 0;
            obj->unkB6++;
            break;
        case 23:
            switch (obj->unk5) {
            case 0:
                /* Set facing before fetching the animation. */
                *(volatile u16 *)&obj->unk2E = 1;
                obj->unk24 = D_8013A618;
                func_800229FC(obj);
                obj->unk28 = D_800771FC;
                obj->unk5++;
                /* fall through */
            case 1:
                func_800225F0(obj, 0);
                if (obj->y.h.i >= -51) {
                    obj->unk5++;
                }
                break;
            case 2:
                func_80022618(obj, obj->unk2E);
                if (obj->unk40->h.i < 110) {
                    obj->unk24 = D_8013A620;
                    func_800229FC(obj);
                    D_8009BCA0.pad3 = 1;
                    obj->unk22 = 60;
                    obj->unk5++;
                }
                break;
            case 3:
                if (--obj->unk22 == 0) {
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 24:
            switch (obj->unk5) {
            case 0:
                /* Set facing before fetching the animation. */
                *(volatile u16 *)&obj->unk2E = 1;
                obj->unk24 = D_8013A620;
                func_800229FC(obj);
                obj->unk22 = 60;
                obj->unk5++;
                break;
            case 1:
                if (--obj->unk22 == 0) {
                    pos.x = obj->unk40->h.i;
                    pos.y = obj->y.h.i;
                    pos.z = obj->unk44->h.i;
                    func_80041D6C(obj, (s16 *)&pos, 0);
                    obj->unk2E = 1;
                    obj->unk5++;
                }
                break;
            case 2:
                func_80022618(obj, 0);
                if ((u16)(D_800A53AA - obj->unk40->h.i) < 32) {
                    obj->unk5++;
                }
                break;
            case 3:
                if (--obj->y.h.i < -56) {
                    obj->unk5 = 0;
                    obj->unk2E = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 25:
            func_80029788(6, 1, 1);
            obj->unkB6++;
            break;
        case 26: {
#ifdef VERSION_JP
            D_8009C10B[0] = 255;
            obj->unkB6++;
#else
            s32 health = D_8009BCA0.unk39;
            D_800A5430 = health;
            D_800A5432 = health;
            D_8009BCA0.unk38 = health;
            func_8001FFE8(10);
            obj->unkB6++;
#endif
            break;
        }
        case 27:
            obj->unkB8 = ++obj->unkB6;
            break;
        case 28:
            obj->unkB6 = obj->unkB8;
            break;
        }
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Turn toward the camera, steering back toward a fixed point outside the bounds. */
void func_80134E50(Obj *obj) {
    SVec2 from, to;
    u32 delta;

    switch (obj->unk5) {
    case 0:
        obj->unk84 = 128;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unkA = 2;
        obj->unk80 = 128;
        obj->unk2E = 1;
        obj->unk5++;
        break;
    case 1:
        from.x = obj->unk40->h.i;
        from.y = obj->y.h.i;
        to.x = D_1F80016A;
        to.y = D_1F80016E;
        obj->unk88 = func_8002331C(from, to);
        obj->unk20 = 120;
        obj->unk5++;
        break;
    case 2:
        delta = (obj->unk84 - obj->unk88) & 255;
        if (delta) {
            if (delta < 128) {
                obj->unk84 = (obj->unk84 - 1) & 255;
            } else {
                obj->unk84 = (obj->unk84 + 1) & 255;
            }
        }
        if ((u8)(obj->unk84 - 64) < 128) {
            obj->unk2E = 0;
            obj->unk8C = (obj->unk84 + 128) & 255;
        } else {
            obj->unk2E = 1;
            obj->unk8C = obj->unk84;
        }
        obj->unk40->w += D_8007DB88[(u8)obj->unk84] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[(u8)obj->unk84] * obj->unk80 >> 4;
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
        }
        if ((u16)obj->unk40->h.i < 333 || (u16)obj->unk40->h.i > 600) {
            obj->unk5++;
        } else if (obj->y.h.i < -200 || obj->y.h.i > -85) {
            obj->unk5++;
        }
        break;
    case 3:
        from.x = obj->unk40->h.i;
        from.y = obj->y.h.i;
        to.x = 492;
        to.y = -135;
        obj->unk88 = func_8002331C(from, to);
        obj->unk20 = 120;
        obj->unk5--;
        break;
    }
}
