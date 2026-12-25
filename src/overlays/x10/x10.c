#include "common.h"

extern void (*D_8007C59C[])(Obj *);
extern u8 D_8009C3E0, D_8009BCA6;

/* Run the current area callback and select an exit from the camera and player state. */
void func_80115930(Obj *obj) {
    Obj *player = &D_800A5398;
    u8 state = obj->substate;

    switch (state) {
    case 0: {
        u8 *flag = &D_8009C10A;

        if (*flag) {
            if (func_8002AF44((u8 *)obj) & func_8002B664((u8 *)obj)) {
                *flag = 0;
            }
        } else {
            obj->subtype = 0;
            obj->substate++;
        }
        break;
    }
    case 1:
        if (D_8009BCA2) {
            obj->substate = state + 1;
        }
        func_8002A798((u8 *)obj);
        func_8002A480((u8 *)obj);
        func_8002A31C((u8 *)obj);
        func_8002BB9C((u8 *)obj);
        break;
    case 2:
#ifndef VERSION_JP
        if (D_8009BCCA == 8) {
            func_8002A334(obj);
        } else {
            D_8007C59C[obj->subtype](obj);
        }
#else
        D_8007C59C[obj->subtype](obj);
#endif
        switch (D_8009BCCA) {
        case 0:
        case 4:
            if (player->unkA2 == 2) {
                s16 *z = &D_1F800172;
                if (*z >= 90 && (u32)((u16)D_1F80016A - 1390) < 96) {
                    func_80029C80(1438);
                    if (*z >= 136) {
                        func_80029BD8((u8 *)obj, 1, 0);
                    }
                }
            } else if (D_8009C3E0 >= 2 && D_1F80016A >= 3211 && D_1F80016E >= -96) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
            break;
        case 1:
        case 5:
            if (D_800A543A == 2) {
                if (D_1F800172 < -70) {
#ifdef VERSION_JP
                    if (D_1F80016A < 500) {
                        func_80029BD8((u8 *)obj, 1, 0);
                    } else if (D_1F80016A >= 801) {
                        func_80029BD8((u8 *)obj, 1, 1);
                    }
#else
                    if (D_1F80016A < 540) {
                        func_80029BD8((u8 *)obj, 1, 0);
                    } else if (D_1F80016A >= 781) {
                        func_80029BD8((u8 *)obj, 1, 1);
                    }
#endif
                }
            } else if (D_8009C62B & 0x40) {
                if (D_1F80016A >= 1159 && D_1F80016E >= -369) {
                    func_80029BD8((u8 *)obj, 1, 2);
                }
            } else if (D_1F80016A > 1100) {
                D_800A53D8[1] = 1100;
            }
            break;
        case 2:
        case 6:
            if (D_1F80016A <= 128 && D_1F80016E >= -64 && func_80029BD8((u8 *)obj, 1, 0)) {
                D_8009BCA6 = 1;
            }
            break;
        case 3:
        case 7:
            if ((u32)((u16)D_1F80016A - 1343) < 64) {
                if (D_8009C62B & 0x40) {
                    if ((u16)(D_1F80016E + 914) < 30) {
                        func_80029BD8((u8 *)obj, 1, 1);
                        break;
                    }
                } else if ((u16)(D_1F80016E + 1076) < 30) {
                    func_80029BD8((u8 *)obj, 1, 1);
                    break;
                }
            }
            if (D_1F80016A < 20 && D_1F80016E >= -1039) {
                func_80029BD8((u8 *)obj, 1, 0);
            } else if (D_1F80016A >= 1986) {
                if ((u16)(D_1F80016E + 1018) < 100) {
                    func_80029BD8((u8 *)obj, 1, 2);
                } else if (D_1F80016A >= 1991 && (u16)(D_1F80016E + 232) < 80) {
                    func_80029BD8((u8 *)obj, 1, 3);
                }
            }
            break;
        case 8:
            if (D_1F80016A < 58 && D_1F80016E >= -59) {
                if (D_8009C62B & 0x40) {
                    func_80029BD8((u8 *)obj, 1, 1);
                } else {
                    func_80029BD8((u8 *)obj, 1, 0);
                }
            }
            break;
        }
        break;
    case 3:
        func_8002CFF4(obj);
        break;
    }
}

/* Run the object update. */
void func_80115E38(Obj *obj) {
    func_80115930(obj);
}
