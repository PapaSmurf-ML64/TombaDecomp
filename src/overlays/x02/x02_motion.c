#include "common.h"
#include "agentS_obj.h"

extern void *D_8011EEEC[];
extern u8 D_8009C352;

typedef struct {
    s16 command;
    s16 value;
} X02Command;

extern X02Command *D_8011BC10[];
extern void *D_8011EBF4, *D_8011EBF8[], *D_8011EBFC, *D_8011EC00;
extern u8 D_800771FC[], D_8009C19C;

/* Run the area command list for movement, dialogue, fades and health recovery. */
void func_801179D4(Obj *obj) {
    u8 state = obj->unk4;
    X02Command *cmd;
    Obj *player;
    SPos pos;

    switch (state) {
    case 0:
        if (D_8009C1A9) {
            obj->unk4 = 3;
            break;
        }
        if (!D_8009C19C) {
            obj->unkB4 = 0;
#ifdef VERSION_JP
        } else {
            obj->unkB4 = 1;
        }
#else
        } else if (D_8009BCA0.unk38 < D_8009BCA0.unk39) {
            obj->unkB4 = 2;
        } else {
            obj->unkB4 = 1;
        }
#endif
        obj->unk0 = 2;
        obj->unkB6 = 0;
        obj->unk1E = 7;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[3];
        obj->unk24 = D_8011EBF4;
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
        cmd = D_8011BC10[obj->unkB4];
        cmd += obj->unkB6;
        player = &D_800A5398;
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
                obj->unk24 = D_8011EBF8[0];
                func_800229FC(obj);
                obj->unk2E = 1;
                D_8009BCA7 = 1;
                player->unk4 = 5;
                player->unk5 = 100;
                player->unk6 = 0;
                player->unk2E = 0;
                player->unk7C = 256;
                player->unk7E = 1024;
                func_800EDDDC(player, 1, 0);
                obj->unk5++;
                /* fall through */
            case 1:
                if (obj->unk40->h.i < 200) {
                    obj->unk2E = 0;
                }
                if (obj->unk40->h.i > 240) {
                    obj->unk2E = 1;
                }
                func_80022618(obj, obj->unk2E);
                player->x.w += player->unk7C * 256;
                player->y.w += player->unk7C * 256;
                func_800431CC(player, 0, 0);
                if (obj->unk40->h.i - D_800A53D8[1] < 40) {
                    D_8009BCA0.unk2 = 1;
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 3:
            switch (obj->unk5) {
            case 0:
                obj->unk24 = D_8011EBF8[0];
                func_800229FC(obj);
                obj->unk2E = 1;
                obj->unk5++;
                /* fall through */
            case 1:
                if (obj->unk40->h.i < 200) {
                    obj->unk2E = 0;
                }
                if (obj->unk40->h.i > 240) {
                    obj->unk2E = 1;
                }
                func_80022618(obj, obj->unk2E);
#ifdef VERSION_JP
                if (obj->unk40->h.i - player->unk40->h.i < 40 &&
                    (D_1F8001FC & D_1F8003C8)) {
#else
                if (D_8009C618 != 3 && obj->unk40->h.i - player->unk40->h.i < 40 &&
                    (D_1F8001FC & D_1F8003C4)) {
#endif
                    obj->unk5 = 0;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 4:
            /* Both message cases store the animation before reading player X. */
            *(void *volatile *)&obj->unk24 = D_8011EBFC;
            if (D_800A53AA < obj->x.h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            goto message;
        case 5:
            *(void *volatile *)&obj->unk24 = D_8011EBF4;
            if (D_800A53AA < obj->x.h.i) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
        message:
            func_800229FC(obj);
            obj->unk90 = func_80030734(7, cmd->value, 220, 156);
            obj->unkB6++;
            break;
        case 6:
            if (obj->unk90->unk4 >= 2) {
                obj->unk24 = D_8011EBF4;
                func_800229FC(obj);
                obj->unk90->unk4++;
                obj->unkB6++;
            }
            break;
        case 7:
            func_8001E220(cmd->value, 0, 0);
            obj->unkB6++;
            break;
        case 8:
            func_8001E31C(cmd->value, 0);
            obj->unkB6++;
            break;
        case 9:
            D_8009BCA0.unk3D = 3;
            obj->unkB6++;
            break;
        case 10:
            if (D_8009BCA0.unk3D == 1) {
                obj->unkB6++;
            }
            break;
        case 11:
            D_8009BCA0.unk3D = 4;
            obj->unkB6++;
            break;
        case 12:
            if (D_8009BCA0.unk3D == 0) {
                obj->unkB6++;
            }
            break;
        case 13:
            D_1F8001CC = 1;
            D_1F8001CD = 3;
            D_1F8001C6 = 2;
            func_80020C00(0);
            func_80017154(1, func_8001F1C0);
            obj->unkB6++;
            break;
        case 14:
            func_8002065C();
            obj->unkB6++;
            break;
        case 15:
            /* Read the command index after changing control in cases 15 and 16. */
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 1;
            obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            break;
        case 16:
            D_800A544A = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 0;
            obj->unkB6 = *(volatile u16 *)&obj->unkB6 + 1;
            break;
        case 17:
            if (D_800A53D8[1] > 104) {
                D_800A53D8[1] = 104;
            }
            break;
        case 18:
            switch (obj->unk5) {
            case 0:
                obj->unk2E = 0;
                obj->unk24 = D_8011EBF8[0];
                func_800229FC(obj);
                obj->unk28 = D_800771FC;
                obj->unk5++;
                /* fall through */
            case 1:
                func_80022618(obj, 0);
                if (obj->x.h.i > 260) {
                    obj->unk24 = D_8011EBF4;
                    D_8009BCA0.pad3 = 1;
                    func_800229FC(obj);
                    obj->unk22 = 60;
                    obj->unkB8 = 0;
                    obj->unk5++;
                }
                break;
            case 2:
                if (--obj->unk22 == 0) {
                    pos.x = obj->unk40->h.i;
                    pos.y = obj->y.h.i;
                    pos.z = obj->unk44->h.i;
                    func_80041D6C(obj, (s16 *)&pos, 1);
                    obj->unk5 = 0;
                    obj->unk2E = 1;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 19:
            switch (obj->unk5) {
            case 0:
                obj->unk2E = 1;
                obj->unk24 = D_8011EBF8[0];
                func_800229FC(obj);
                obj->unk28 = D_800771FC;
                obj->unkB8 = 1;
                obj->unk5++;
                /* fall through */
            case 1:
                func_80022618(obj, 1);
                if (obj->x.h.i < 176) {
                    obj->unk24 = D_8011EC00;
                    func_800229FC(obj);
                    obj->unk22 = 60;
                    obj->unkB8 = 2;
                    obj->unk5++;
                }
                break;
            case 2:
                if (--obj->unk22 == 0) {
                    obj->unk5 = 0;
                    obj->unk2E = 1;
                    obj->unkB6++;
                }
                break;
            }
            break;
        case 20:
            func_80029788(0x2D, 1, 1);
            obj->unkB6++;
            break;
#ifdef VERSION_JP
        case 21:
            obj->unkB6++;
            /* Reload the updated index when saving the loop point. */
            obj->unkBA = *(volatile u16 *)&obj->unkB6;
            obj->unk5 = 0;
            break;
        case 22:
            obj->unkB6 = obj->unkBA;
            break;
#else
        case 21: {
            s32 health = D_8009BCA0.unk39;
            D_800A5430 = health;
            D_800A5432 = health;
            D_8009BCA0.unk38 = health;
            func_8001FFE8(10);
            obj->unkB6++;
            break;
        }
        case 22:
            obj->unkB6++;
            /* Reload the updated index when saving the loop point. */
            obj->unkBA = *(volatile u16 *)&obj->unkB6;
            obj->unk5 = 0;
            break;
        case 23:
            obj->unkB6 = obj->unkBA;
            break;
#endif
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

/* Start the subtype animation, then wait for the event to advance the state. */
void func_80118340(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_8011EEEC[obj->unk3];
        func_800229FC(obj);
        obj->unk6++;
        break;
    case 1:
        if (D_8009C352 == 2) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

extern Obj *D_8009E694[];

/* Wait for the timer, then move vertically and signal the linked object. */
void func_801183D8(Obj *obj) {
    Obj *linked = D_8009E694[obj->unk3];

    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 <= 0) {
            obj->unk7E = 0;
            obj->unk6++;
        }
        break;
    case 1: {
        s16 velocity = obj->unk7E;

        obj->y.w += velocity * 256;
        if ((obj->unk7E -= 0x10) == -0x80) {
            func_80115C78(linked, 1, 0);
        }
        if (obj->unk7E < -0x600) {
            obj->unk7E = -0x600;
        }
        if (obj->unk1 == 0) {
            obj->unk4 = 3;
        }
        break;
    }
    }
}

/* Advance the object through the event flags, animation, and vertical motion. */
void func_801184C8(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C352 == 1) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            obj->unk24 = D_8011EEEC[obj->unk3];
            func_800229FC(obj);
            obj->unk6++;
            break;
        case 1:
            if (D_8009C352 == 2) {
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    case 2:
        {
            Obj *linked = D_8009E694[obj->unk3];

            switch (obj->unk6) {
            case 0:
                if (--obj->unk20 <= 0) {
                    obj->unk7E = 0;
                    obj->unk6++;
                }
                break;
            case 1: {
                s16 velocity = obj->unk7E;

                obj->y.w += velocity * 256;
                if ((obj->unk7E -= 0x10) == -0x80) {
                    func_80115C78(linked, 1, 0);
                }
                if (obj->unk7E < -0x600) {
                    obj->unk7E = -0x600;
                }
                if (obj->unk1 == 0) {
                    obj->unk4 = 3;
                }
                break;
            }
            }
        }
        break;
    }
}

#ifndef VERSION_JP
/* In retail, func_80118680 is a separate TU (exposed in JP by 4-byte .rodata alignment). */
extern void *D_8011EF08[];

/* Set a subtype-specific delay and update motion until the object closes. */
void func_80118680(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C1A9) {
            obj->unk4 = 2;
            break;
        }
        obj->unk1E = 7;
        obj->unkD = 0;
        obj->unk3C = D_1F8002C8[2];
        obj->unk24 = D_8011EF08[obj->unk3];
        func_800229FC(obj);
        if (obj->unk3 >= 4) {
            obj->unk2E = 1;
        }
        switch (obj->unk3) {
        case 0:
            obj->unk20 = 120;
            break;
        case 1:
            obj->unk20 = 180;
            break;
        case 2:
            obj->unk20 = 60;
            break;
        case 3:
            obj->unk20 = 240;
            break;
        case 4:
            obj->unk20 = 30;
            break;
        case 5:
            obj->unk20 = 0;
            break;
        case 6:
            obj->unk20 = 150;
            break;
        }
        obj->unk4++;
        break;
    case 1:
        func_80022E44(obj);
        func_801184C8(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
#endif
