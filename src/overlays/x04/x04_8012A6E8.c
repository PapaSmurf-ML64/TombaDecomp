#include "common.h"
#include "agentS_obj.h"

typedef struct {
    s16 command;
    s16 argument;
} X04Command;

extern Pair16 D_800771FC[];
extern X04Command *D_80130618[];
extern void *D_801340C0, *D_801340C4, *D_801340C8, *D_801340CC;
extern u8 D_8009BCA3;
extern volatile u32 D_1F8002D0;

/* Select an event script from progress and execute one command per update. */
void func_8012A6E8(Obj *obj) {
    X04Command *cmd;
    s16 pos[6];

    switch (obj->unk4) {
    case 0:
        if (D_8009C263 >= 23) {
            if (D_8009C145 == 0xFF) {
                if (D_8009C430) {
#ifdef VERSION_JP
                    obj->unkB4 = 3;
#else
                    if (D_8009BCD8 >= D_8009BCD9) {
                        obj->unkB4 = 3;
                    } else {
                        obj->unkB4 = 5;
                    }
#endif
                } else {
                    obj->unkB4 = 2;
                }
            } else {
                obj->unkB4 = 4;
            }
        } else if (!D_8009C145) {
            obj->unkB4 = 0;
        } else {
            obj->unkB4 = 1;
        }
        obj->unk0 = 2;
        obj->unkB6 = 0;
        obj->unk1E = 2;
        obj->unkD = 0;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_801340C0;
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
        cmd = D_80130618[obj->unkB4];
        cmd += obj->unkB6;
        switch (cmd->command) {
        case 0:
            break;
#ifdef VERSION_JP
        case 23:
#else
        case 24:
#endif
            obj->unk5 = 0;
            obj->unk4 = 0;
            break;
        case 1:
            if (!obj->unk20) {
                obj->unk20 = cmd->argument;
            } else if (!--obj->unk20) {
                obj->unkB6++;
            }
            break;
        case 2:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_801340C4;
                func_800229FC(obj);
                obj->unk2E = 1;
                obj->unk5++;
                /* fall through */
            case 1:
                if (obj->unk40->h.i < 224) {
                    obj->unk2E = 0;
                }
                if (obj->unk40->h.i > 288) {
                    obj->unk2E = 1;
                }
                func_80022618(obj, obj->unk2E);
                if (D_800A53D8[1] > 108) {
                    D_800A53D8[1] = 108;
                }
#ifdef VERSION_JP
                if (D_800A53D8[1] > 104 && (D_1F8001FC & D_1F8003C8)) {
#else
                if (D_8009C618 != 3 && D_800A53D8[1] > 104 && (D_1F8001FC & D_1F8003C4)) {
#endif
                    D_800A53D8[1] = 104;
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_801340C4;
                func_800229FC(obj);
                obj->unk2E = 1;
                obj->unk5++;
                /* fall through */
            case 1:
                if (obj->unk40->h.i < 196) {
                    obj->unk2E = 0;
                }
                if (obj->unk40->h.i > 244) {
                    obj->unk2E = 1;
                }
                func_80022618(obj, obj->unk2E);
                if (D_800A53D8[1] > 148) {
                    D_800A53D8[1] = 148;
                }
#ifdef VERSION_JP
                if (D_800A53D8[1] > 144 && (D_1F8001FC & D_1F8003C8)) {
#else
                if (D_8009C618 != 3 && D_800A53D8[1] > 144 && (D_1F8001FC & D_1F8003C4)) {
#endif
                    D_800A53D8[1] = 144;
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 4:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_801340C4;
                func_800229FC(obj);
                obj->unk2E = 1;
                obj->unk5++;
                /* fall through */
            case 1:
                if (obj->unk40->h.i < 196) {
                    obj->unk2E = 0;
                }
                if (obj->unk40->h.i > 244) {
                    obj->unk2E = 1;
                }
                func_80022618(obj, obj->unk2E);
#ifdef VERSION_JP
                if ((u16)(D_800A53D8[1] - obj->x.h.i + 32) < 64 &&
                    (D_1F8001FC & D_1F8003C8)) {
#else
                if (D_8009C618 != 3 && (u16)(D_800A53D8[1] - obj->x.h.i + 32) < 64 &&
                    (D_1F8001FC & D_1F8003C4)) {
#endif
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 5:
            obj->unk24 = D_801340C8;
            if (D_800A5398.x.h.i < obj->x.h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            func_800229FC(obj);
            obj->unk90 = func_80030734(2, cmd->argument, 220, 156);
            obj->unkB6++;
            break;
        case 6:
            obj->unk24 = D_801340C0;
            if (D_800A5398.x.h.i < obj->x.h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            func_800229FC(obj);
            obj->unk90 = func_80030734(2, cmd->argument, 220, 156);
            obj->unkB6++;
            break;
        case 7:
            if (obj->unk90->unk4 >= 2) {
                obj->unk24 = D_801340C0;
                func_800229FC(obj);
                obj->unk90->unk4++;
                obj->unkB6++;
            }
            break;
        case 8:
            func_8001E220(cmd->argument, 0, 0);
            obj->unkB6++;
            break;
        case 9:
            func_8001E31C(cmd->argument, 0);
            obj->unkB6++;
            break;
        case 10:
            switch (obj->unk5) {
            case 0:
                if (D_8009C10C[cmd->argument] != 0xFF) {
                    func_8001E31C(cmd->argument, 0);
                    obj->unk20 = 300;
                    obj->unk5++;
                } else {
                    obj->unkB6++;
                }
                break;
            case 1:
                if (!--obj->unk20) {
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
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
            if (!D_8009BCA0.unk3D) {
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
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 1;
            obj->unkB6++;
            break;
        case 18:
            D_800A5398.unkB2 = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 0;
            obj->unkB6++;
            break;
        case 19:
            if (D_800A53D8[1] > 104) {
                D_800A53D8[1] = 104;
            }
            obj->unkB6++;
            break;
        /* Scalar stores in commands 20 and 21 keep the facing change before
           the animation load and the animation change before the flag. */
        case 20:
            switch (obj->unk5) {
            case 0:
                *(u16 *)((u8 *)obj + 0x2E) = 0;
                obj->unk24 = D_801340C4;
                func_800229FC(obj);
                obj->unk28 = D_800771FC;
                obj->unk5++;
                /* fall through */
            case 1:
                func_80022618(obj, 0);
                if (obj->x.h.i > 260) {
                    *(void **)((u8 *)obj + 0x24) = D_801340C0;
                    D_8009BCA3 = 1;
                    func_800229FC(obj);
                    obj->unk22 = 60;
                    obj->unkB8 = 0;
                    obj->unk5++;
                }
                break;
            case 2:
                if (!--obj->unk22) {
                    pos[1] = obj->unk40->h.i;
                    pos[3] = obj->y.h.i;
                    pos[5] = obj->unk44->h.i;
                    func_80041D6C(obj, pos, 1);
                    obj->unk5 = 0;
                    obj->unk2E = 1;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 21:
            switch (obj->unk5) {
            case 0:
                *(u16 *)((u8 *)obj + 0x2E) = 1;
                obj->unk24 = D_801340C4;
                func_800229FC(obj);
                obj->unk28 = D_800771FC;
                obj->unkB8 = 1;
                obj->unk5++;
                /* fall through */
            case 1:
                func_80022618(obj, 1);
                if (obj->x.h.i < 176) {
                    obj->unk24 = D_801340CC;
                    func_800229FC(obj);
                    obj->unk22 = 60;
                    obj->unkB8 = 2;
                    obj->unk5++;
                }
                break;
            case 2:
                if (!--obj->unk22) {
                    obj->unk5 = 0;
                    obj->unk2E = 1;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 22:
            func_80029788(0x24, 1, 1);
            obj->unkB6++;
            break;
#ifndef VERSION_JP
        case 23:
            D_8009BCD8 = D_800A5432 = D_800A5430 = D_8009BCD9;
            func_8001FFE8(10);
            obj->unkB6++;
            break;
#endif
#ifdef VERSION_JP
        case 24:
#else
        case 25:
#endif
            obj->unkB6++;
            obj->unk5 = 0;
            obj->unkBA = obj->unkB6;
            break;
#ifdef VERSION_JP
        case 25:
#else
        case 26:
#endif
            obj->unkB6 = obj->unkBA;
            break;
        }
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Initialize the sprite, update its animation, or release it. */
void func_8012B208(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        /* Keep the two setup stores before the scratchpad texture load. */
        ((volatile Obj *)obj)->unk1E = 1;
        ((volatile Obj *)obj)->unkD = 0;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002D0;
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80022A50(obj);
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
