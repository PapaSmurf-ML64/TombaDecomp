#include "common.h"

extern u8 D_8009C369;

/* Check area exits and scroll the camera through the scripted transition. */
void func_8011546C(Obj *obj) {
    Obj *player = &D_800A5398;
    s16 *y;

    switch (obj->substate) {
    case 0:
        if (D_8009BCA2) {
            obj->substate++;
        }
        func_8002A334(obj);
        ((Fix32 *)obj->unk38)->h.i = 0;
        break;
    case 1:
        D_8007C5D4[obj->subtype](obj);
        switch (D_8009BCCA) {
        case 1:
#ifdef VERSION_JP
            if (D_1F800172 > 400) {
#else
            if (D_1F800172 > 180) {
#endif
                u8 *seen = &D_8009C369;
                if (*seen) {
                    func_80029BD8((u8 *)obj, 1, 1);
                } else {
                    *seen = 1;
                    player->state = 5;
                    player->substate = 0x41;
                    player->inView = 0;
                    player->substate2 = 0;
                    obj->substate = 3;
                }
#ifdef VERSION_JP
            } else if (D_1F800172 < -260) {
#else
            } else if (D_1F800172 < -89) {
#endif
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        case 2:
            if ((u32)((u16)player->x.h.i - 54) < 64) {
                player->pad9F[1] = 1;
                player->padA8[0] = 8;
                if (player->z.h.i > 0) {
                    func_80029C80(86);
                    if (player->z.h.i > 90) {
                        func_80029BD8((u8 *)obj, 1, 1);
                        break;
                    }
                }
            }
            if ((u32)((u16)player->x.h.i - 528) < 64) {
                player->pad9F[1] = 1;
                player->padA8[0] = 8;
                if (player->z.h.i > 0) {
                    func_80029C80(560);
                    if (player->z.h.i > 90) {
                        func_80029BD8((u8 *)obj, 1, 3);
                        break;
                    }
                }
            }
            if ((u32)((u16)player->x.h.i - 272) < 96) {
                if (player->z.h.i > 0) {
                    func_80029C80(320);
                    if (player->z.h.i > 90) {
                        func_80029BD8((u8 *)obj, 1, 2);
                    }
                } else if (player->z.h.i < 0) {
                    func_80029C80(320);
                    if (player->z.h.i < -90) {
                        func_80029BD8((u8 *)obj, 1, 0);
                    }
                }
            }
            break;
        case 3:
            if (D_1F80016A < 20 && D_1F80016E >= -59) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        case 4:
            if (D_1F80016A > 300 && D_1F80016E >= -59) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        case 5:
            if (D_1F80016A > 300 && D_1F80016E >= -64) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        }
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    case 3:
        y = &D_1F8000F2;
        if (--*y < ((s16 *)&obj->unk30)[0]) {
            D_1F8000F0 = (u32)((s16 *)&obj->unk30)[0] << 16;
            *(s16 *)obj->pad48 = 30;
            obj->substate++;
        }
        break;
    case 4:
        if (--*(s16 *)obj->pad48 == -1) {
            *(s16 *)obj->pad48 = 60;
            obj->substate++;
        }
        break;
    case 5:
        if (--*(s16 *)obj->pad48 == -1) {
            D_8009C0FC = 17;
            D_8009C0FE = 2;
            D_8009C108 = 0;
            D_8009BCA0.unk4 = 0;
            D_8009BCA0.unk3D = 3;
            obj->substate++;
        }
        /* fall through */
    case 6:
        if (D_8009BCA0.unk3D == 1) {
            D_1F8001D4->exitRequest = 7;
            D_1F8001D4->step = 0;
        }
        y = &D_1F8000F2;
        if (++*y > ((s16 *)&obj->unk30)[1]) {
            D_1F8000F0 = (u32)((s16 *)&obj->unk30)[1] << 16;
        }
        break;
    }
}
