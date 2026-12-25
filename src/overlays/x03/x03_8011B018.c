#include "common.h"
#include "agentS_obj.h"

/* The swing animation index spans unkAC and unkAD. */
#define SWING_ANIM(obj) (*(s16 *)((u8 *)(obj) + 0xAC))

extern u8 D_8009C62A;
extern void *D_80138C24;

/* Swing around the center angle and count the remaining half swings. */
void func_8011B018(Obj *obj) {
    u8 delta;

    switch (obj->unk6) {
    case 0:
        delta = obj->unk38 - 64;
        obj->unk80 = 0x600;
        obj->unk82 = 7;
        obj->unk74 = obj->unk2E + 2;
        obj->unk34 = ((u32)obj->unk38 << 8) & 0xFF00;
        obj->unkA = 2;
        if (delta == 0) {
            obj->unk6 = 2;
        } else if (delta > 128) {
            obj->unk6 = 1;
        } else {
            obj->unk6 = 2;
        }
        SWING_ANIM(obj) = 3;
        obj->unk24 = D_80138C24;
        func_800229FC(obj);
        return;
    case 1:
        obj->unk34 = (obj->unk34 + obj->unk80) & 0xFFFF;
        if (obj->unk34 >= 0xC000) {
            break;
        }
        if (obj->unk34 > 0x4000) {
            if ((obj->unk80 -= 128) < 0x300) {
                obj->unk80 = 0x300;
                obj->unk6 = 3;
            }
        }
        break;
    case 2:
        obj->unk34 = (obj->unk34 - obj->unk80) & 0xFFFF;
        if (obj->unk34 < 0x4000 && (obj->unk80 -= 128) < 0) {
            obj->unk6 = 6;
            obj->unk80 = 0;
        }
        break;
    case 3:
        obj->unk34 = (obj->unk34 + obj->unk80) & 0xFFFF;
        if (obj->unk34 > 0x4000 && (obj->unk80 -= 128) < 0) {
            obj->unk80 = 0;
        }
        if (obj->unk34 > 0x5000) {
            obj->unk34 = 0x5000;
            obj->unk6++;
            obj->unk82--;
            if (obj->unk3 & 4) {
                if (obj->unk3 & 1) {
                    goto checkSwings;
                }
            }
        }
        break;
    case 4:
        obj->unk34 = (obj->unk34 - obj->unk80) & 0xFFFF;
        if (obj->unk34 <= 0x4000) {
            obj->unk6++;
            if (!(obj->unk3 & 4) && obj->unk82 <= 0) {
                obj->unk5 = 5;
                obj->unk6 = 0;
            }
        } else if ((obj->unk80 += 128) > 0x600) {
            obj->unk80 = 0x600;
        }
        break;
    case 5:
        obj->unk34 = (obj->unk34 - obj->unk80) & 0xFFFF;
        if (obj->unk34 < 0x4000 && (obj->unk80 -= 128) < 0) {
            obj->unk80 = 0;
        }
        if (obj->unk34 < 0x3000) {
            obj->unk34 = 0x3000;
            obj->unk6++;
            obj->unk82--;
            if (obj->unk3 & 4) {
                if (!(obj->unk3 & 1)) {
                    goto checkSwings;
                }
            }
        }
        break;
checkSwings:
        if (obj->unk82 <= 0) {
            obj->unk6 = 0;
            obj->unk5++;
        }
        break;
    case 6:
        obj->unk34 = (obj->unk34 + obj->unk80) & 0xFFFF;
        if (obj->unk34 < 0x4000) {
            if ((obj->unk80 += 128) > 0x600) {
                obj->unk80 = 0x600;
            }
        } else {
            obj->unk6 = 3;
            if (!(obj->unk3 & 4) && obj->unk82 <= 0) {
                obj->unk5 = 5;
                obj->unk6 = 0;
            }
        }
        break;
    default:
        return;
    }
    obj->unk38 = ((u8 *)&obj->unk34)[1];
}

extern void *D_80138C28;

/* Wind up, swing and launch the player in the chosen direction. */
void func_8011B3A0(Obj *obj) {
    Obj *player = &D_800A5398;

    switch (obj->unk6) {
    case 0:
        if (obj->unkC & 2) {
            obj->unk34 = ((obj->unkC & 1) << 6) + 32;
        } else {
            obj->unk34 = (obj->unk3 & 1) << 7;
        }
        if (obj->unk34 > 64) {
            obj->unk80 = -4;
        } else {
            obj->unk80 = 4;
        }
        obj->unk6++;
        break;
    case 1:
        obj->unk38 = (obj->unk38 + obj->unk80) & 255;
        if (obj->unk80 < 0) {
            if (obj->unk38 < 16) {
                obj->unk38 = 16;
                obj->unk20 = 30;
                obj->unk80 = 8;
                obj->unk6++;
            }
        } else if (obj->unk38 > 112) {
            obj->unk38 = 112;
            obj->unk20 = 30;
            obj->unk80 = -8;
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            if (obj->unk34 > 64) {
                obj->unk6 = 3;
            } else {
                obj->unk6 = 4;
            }
        }
        break;
    case 3:
        obj->unk38 = (obj->unk38 + obj->unk80) & 255;
        if (obj->unk38 > obj->unk34) {
            obj->unk38 = obj->unk34;
            obj->unk20 = 8;
            obj->unk6 = 5;
        }
        break;
    case 4:
        obj->unk38 += obj->unk80;
        if (obj->unk38 < obj->unk34) {
            obj->unk38 = obj->unk34;
            obj->unk20 = 8;
            obj->unk6 = 5;
        }
        break;
    case 5:
        /* Store the launch delay before advancing the swing animation. */
        *(volatile s16 *)&obj->unk20 = 2;
        obj->unk6++;
        SWING_ANIM(obj) = 4;
        obj->unk24 = D_80138C28;
        func_800229FC(obj);
        break;
    case 6:
        if (!obj->unk20) {
            func_8001FFE8(114);
            player->unk0 = 1;
            player->unk20 = 18;
            player->unk9C = 1;
            player->unk4 = 1;
            player->unk5 = 52;
            player->unk6 = 1;
            player->unk40->h.i = obj->unk40->h.i;
            player->y.h.i = obj->y.h.i;
            if (obj->unkC & 2) {
                player->unk2E = obj->unkC & 1;
                player->unk7E = -512;
                player->y.h.i -= 48;
                if (obj->unkC & 1) {
                    player->unk40->h.i -= 48;
                    player->unk7C = -1024;
                } else {
                    player->unk40->h.i += 48;
                    player->unk7C = 1024;
                }
            } else {
                player->unk2E = obj->unk3 & 1;
                player->unk7E = 0;
                if (obj->unk3 & 1) {
                    player->unk40->h.i -= 56;
                    player->unk7C = -1024;
                } else {
                    player->unk40->h.i += 56;
                    player->unk7C = 1024;
                }
            }
            obj->unk6++;
        } else {
            obj->unk20--;
        }
        /* fall through */
    case 7:
        if (func_80022A50(obj)) {
            obj->unk74 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_80138C30;
extern s16 D_8007B8B8, D_8007B8BA;

/* Move the player toward the paired object or a fixed destination. */
void func_8011B728(Obj *obj) {
    Obj *target = obj->unk90;
    Obj *player = &D_800A5398;
    s32 dx, dy, dz;
    s16 *x;

    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->unk80 = 2048;
        if (obj->unkC & 4) {
            obj->unk6 = 2;
        } else {
            /* Keep the angle and Y changes ahead of the animation load. */
            target->unk5 = 7;
            *(volatile s32 *)&target->unk38 = 64;
            target->unk6 = 0;
            target->unkA = 0;
            *(volatile s16 *)&target->y.h.i = target->y.h.i + 48;
            SWING_ANIM(target) = 6;
            target->unk24 = D_80138C30;
            func_800229FC(target);
        }
        break;
    case 1:
        obj->unkB0 = func_80023168(target->unk40->h.i - D_800A53D8[1], target->y.h.i - D_800A53AE) & 255;
        dy = (obj->unk80 * D_8007D788[obj->unkB0]) >> 12;
        dx = (obj->unk80 * D_8007DB88[obj->unkB0]) >> 12;
        dz = target->unk44->h.i - D_800A53DC[1];
        if (dz) {
            if (dz > 0) {
                if ((D_800A53DC[1] += 4) > target->unk44->h.i) {
                    D_800A5398.unk44->h.i = target->unk44->h.i;
                }
            } else if ((D_800A53DC[1] -= 4) < target->unk44->h.i) {
                D_800A5398.unk44->h.i = target->unk44->h.i;
            }
        }
        player->unk40->w += dx * 256;
        player->y.w += dy * 256;
        dx = player->unk40->h.i - target->unk40->h.i + 8;
        if ((u16)dx > 32) {
            break;
        }
        obj->unk80 = 1024;
        dx = player->y.h.i - target->y.h.i + 8;
        if ((u16)dx > 32) {
            break;
        }
        target->unk6 = 1;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        player->unk40->h.i = target->unk40->h.i;
        player->y.h.i = target->y.h.i;
        player->unk44->h.i = target->unk44->h.i;
        obj->unkA = 2;
        obj->y.h.i -= 48;
        break;
    case 2:
        x = &D_8007B8B8;
        obj->unkB0 = func_80023168(*x - D_800A53D8[1], D_8007B8BA - D_800A53AE) & 255;
        dy = (obj->unk80 * D_8007D788[obj->unkB0]) >> 12;
        dx = (obj->unk80 * D_8007DB88[obj->unkB0]) >> 12;
        D_800A5398.unk40->w += dx * 256;
        D_800A5398.y.w += dy * 256;
        dx = D_800A53D8[1] - *x + 16;
        if ((u16)dx > 32) {
            break;
        }
        /* Reduce speed before checking the vertical distance. */
        *(volatile s16 *)&obj->unk80 = 1024;
        dx = D_800A53AE - D_8007B8BA + 16;
        if ((u16)dx > 32) {
            break;
        }
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        D_8009C62A = 1;
        D_800A5398.unk40->h.i = 2963;
        D_800A5398.y.h.i = -1156;
        obj->unkA = 2;
        obj->y.h.i -= 48;
        break;
    }
}

/* Bring the player to the swing and resume swinging after the catch. */
void func_8011BB4C(Obj *obj) {
    Obj *player = &D_800A5398;
    s32 dx, dy;
    s32 y;

    switch (obj->unk6) {
    case 0:
        if (D_8009C62A == 2) {
            obj->unk80 = 2048;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            player->unk0 = 5;
            D_800A539C = 5;
            D_800A5399 = 0;
            D_800A539D = 64;
            obj->unk6++;
        }
        break;
    case 1:
        /* Finish both movement products before fetching the X pointer in v0
           for the range test. GCC otherwise reorders the Y update. */
        do {
            obj->unkB0 = func_80023168(obj->unk40->h.i - D_800A53D8[1], obj->y.h.i - D_800A53AE) & 255;
            dx = (obj->unk80 * D_8007DB88[obj->unkB0]) >> 12;
            dy = (obj->unk80 * D_8007D788[obj->unkB0]) >> 12;
            *(s32 *)D_800A53D8 += dx * 256;
            y = D_800A53AC + dy * 256;
        } while (0);
        {
            Fix32 *target;
            register s16 *x __asm__("v0");
            do {
                x = D_800A53D8;
                D_800A53AC = y;
            } while (0);
            target = obj->unk40;
            dx = x[1] - target->h.i + 16;
        }
        if ((u16)dx > 32) {
            break;
        }
        /* Slow down before testing the vertical distance. */
        *(volatile s16 *)&obj->unk80 = 1024;
        dx = D_800A53AE - obj->y.h.i + 16;
        if ((u16)dx > 32) {
            break;
        }
        /* Separate the state and position stores. Binding the source to v0
           keeps each swing axis load ahead of the player's axis load. */
        do {
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            player->unk0 = 2;
        } while (0);
        do {
            register Fix32 *src __asm__("v0") = obj->unk40;
            D_800A53D8[1] = src->h.i;
            D_800A53AE = obj->y.h.i;
        } while (0);
        {
            register Fix32 *src __asm__("v0") = obj->unk44;
            D_800A53DC[1] = src->h.i;
        }
        obj->unk6++;
        break;
    case 2:
        if (func_80022A50(obj)) {
            D_8009C62A = 0;
            obj->unk5 = 3;
            obj->unk6 = 0;
            SWING_ANIM(obj) = 3;
            /* Finish the lift before fetching the animation. */
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 48;
            obj->unk24 = D_80138C24;
            func_800229FC(obj);
        }
        break;
    }
}

extern void *D_80138C2C;
void func_8011AA44(Obj *obj);
void func_8011ABC0(Obj *obj);
void func_8011AD84(Obj *obj);

/* Dispatch the swing states and turn the sprite to follow the swing. */
void func_8011BDC0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_8011AA44(obj);
        break;
    case 1:
        func_8011ABC0(obj);
        break;
    case 2:
        func_8011AD84(obj);
        break;
    case 3:
        func_8011B018(obj);
        break;
    case 4:
        func_8011B3A0(obj);
        break;
    case 5:
        switch (obj->unk6) {
        case 0:
            /* Preserve store order while switching to animation 5. */
            *(volatile s16 *)&obj->unk20 = 15;
            *(volatile s32 *)&obj->unk38 = 64;
            SWING_ANIM(obj) = 5;
            *(volatile s16 *)&obj->unk74 = 0;
            obj->unkA = 0;
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i + 48;
            obj->unk6++;
            obj->unk24 = D_80138C2C;
            func_800229FC(obj);
            break;
        case 1:
            if (obj->unk20) {
                obj->unk20--;
            } else if (func_80022A50(obj)) {
                obj->unk6++;
                D_800A53AE++;
            }
            break;
        case 2:
            obj->unk6 = 0;
            obj->unk5++;
            break;
        }
        break;
    case 6:
        func_8011B728(obj);
        break;
    }
    if (obj->unk74 & 2) {
        if (obj->unk74 & 1) {
            obj->unk8C = (obj->unk38 + 128) & 255;
        } else {
            obj->unk8C = obj->unk38;
        }
    } else if ((u8)(obj->unk38 - 64) < 128) {
        obj->unk2E = 1;
        obj->unk8C = (obj->unk38 + 128) & 255;
    } else {
        obj->unk2E = 0;
        obj->unk8C = obj->unk38;
    }
}

/* Dispatch the receiving swing and resume swinging after the catch. */
void func_8011BFDC(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_8011AA44(obj);
        break;
    case 1:
        func_8011ABC0(obj);
        break;
    case 2:
        func_8011AD84(obj);
        break;
    case 3:
        func_8011B018(obj);
        break;
    case 4:
        func_8011B3A0(obj);
        break;
    case 7:
        switch (obj->unk6) {
        case 0:
            break;
        case 1:
            if (func_80022A50(obj)) {
                D_800A53AE--;
                obj->unk5 = 3;
                obj->unk6 = 0;
                SWING_ANIM(obj) = 3;
                /* Finish the lift before loading the new script. */
                *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 48;
                obj->unk24 = D_80138C24;
                func_800229FC(obj);
            }
            break;
        }
        break;
    case 8:
        func_8011BB4C(obj);
        break;
    }
    if (obj->unk74 & 2) {
        if (obj->unk74 & 1) {
            obj->unk8C = (obj->unk38 + 128) & 255;
        } else {
            obj->unk8C = obj->unk38;
        }
    } else if ((u8)(obj->unk38 - 64) < 128) {
        obj->unk2E = 1;
        obj->unk8C = (obj->unk38 + 128) & 255;
    } else {
        obj->unk2E = 0;
        obj->unk8C = obj->unk38;
    }
}

/* Set up the swing and its child, then dispatch by the swing direction flag. */
void func_8011C174(Obj *obj) {
    Obj *child;
    s32 side;
    volatile Obj *init;
    Fix32 *x;
    u16 y;

    switch (obj->unk4) {
    case 0:
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 16;
        obj->unk72 = 32;
        obj->unkB0 = 0;
        obj->unkA6 = 0;
        obj->unkA7 = 0;
        obj->unk1E = 14;
        obj->unk3C = D_1F8002DC[1];
        obj->unkF = -12;
        obj->unkD = 1;
        obj->unk8 = 0x7C90;
        if (obj->unk3 & 1) {
            obj->unk38 = 128;
        } else {
            obj->unk38 = 0;
        }
        /* Read the starting coordinates on either side of the state change. */
        init = obj;
        y = init->y.h.i;
        init->unk4 = obj->unk4 + 1;
        x = init->unk40;
        init->unk84 = 0;
        init->unk88 = 0;
        init->unk8C = 0;
        init->unk69 = 0;
        init->unk74 = 0;
        obj->unk30 = x->h.i;
        obj->unkB4 = y;
        child = func_800183E4();
        if (child) {
            child->unk0 = 2;
            child->unk2 = 56;
            child->unkA = 2;
            child->unk84 = 0;
            child->unk88 = 0;
            child->unk8C = 0;
            child->x.h.i = obj->x.h.i;
            child->y.h.i = obj->y.h.i + 40;
            child->z.h.i = obj->z.h.i;
            child->unk30 = obj->unk40->h.i * 65536;
            child->unk34 = child->y.h.i * 65536;
            child->unk90 = obj;
        }
        if ((obj->unkC & 8) && D_8009C62A) {
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            /* Set the angle and Y position before starting the catch. */
            obj->unk5 = 8;
            *(volatile s32 *)&obj->unk38 = 64;
            obj->unk6 = 0;
            obj->unkA = 0;
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i + 48;
            SWING_ANIM(obj) = 6;
            obj->unk24 = D_80138C30;
            func_800229FC(obj);
        }
        break;
    case 1:
        func_80022E44(obj);
        side = obj->unk3 & 4;
        switch (side != 0) {
        case 0:
            func_8011BDC0(obj);
            break;
        case 1:
            func_8011BFDC(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern u8 D_80134DD8[];
extern void *D_80138C34[];

/* Pick a frame from the parent angle and rock the parent about its starting position. */
void func_8011C3CC(Obj *obj) {
    Obj *parent;
    s32 frame;
    s32 x;
    s32 start;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk1E = 14;
        obj->unk3C = D_1F8002DC[1];
        obj->unkF = -9;
        obj->unkD = 1;
        obj->unk8 = 0x7C90;
        obj->unk80 = 4;
        obj->unk2E = 0;
        break;
    case 1:
        parent = obj->unk90;
        if (SWING_ANIM(parent) >= 5) {
            break;
        }
        obj->unk1 = parent->unk1;
        if (!obj->unk1) {
            break;
        }
        obj->unk6 = 0;
        frame = *(u8 *)&parent->unk38;
        frame = D_80134DD8[frame >> 3];
        SWING_ANIM(obj) = frame;
        obj->unk24 = D_80138C34[frame];
        func_800229FC(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk80 = 64;
            obj->unk5++;
            break;
        case 1:
            if ((obj->unk80 += 4) == 128) {
                obj->unk5++;
            }
            break;
        case 2:
            if ((obj->unk80 -= 4) == 0) {
                obj->unk5--;
            }
            break;
        }
        obj->unk8C = (4 - (obj->unk80 >> 4)) & 255;
        if (SWING_ANIM(parent) != 2) {
            obj->unk7E = D_8007D788[(obj->unk8C + 64) & 255] * 4;
            x = D_8007DB88[(obj->unk8C + 64) & 255];
            x *= 4;
            start = obj->unk30;
            obj->unk7C = x;
            x = (s16)x;
            x *= 256;
            start += x;
            parent->unk40->w = start;
            parent->y.w = obj->unk34 + obj->unk7E * 256;
        }
        func_80018C40(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

#undef SWING_ANIM

/* Check player overlap while the event is active and the player can interact. */
s32 func_8011C648(Obj *obj) {
    if (!D_8009BCA2) {
        return 0;
    }
    if ((D_8009BCA7 | D_8009BCA8) != 0 || D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) >= 91) {
        return 0;
    }
    if ((u16)((D_800A53D8[1] - obj->unk40->h.i) + (obj->unk6C + D_800A5404)) <= obj->unk6E + D_800A5406) {
        return (u16)((D_800A53AE - obj->y.h.i) + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
    }
    return 0;
}

extern u8 D_8009BCA6, D_8009C276;

/* Run the timed transition and activate two linked objects at full scale. */
void func_8011C75C(Obj *obj) {
    Obj *child;
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCA6 = 1;
        D_8009BCAA = 1;
        D_800A38BB = 3;
        D_800A38D0 = 0;
        /* Keep both position reads after the transition flag writes. */
        x = (*(Fix32 *volatile *)&obj->unk40)->w;
        y = *(volatile s32 *)&obj->y.w;
        D_1F800190 = y;
        D_1F80018C = x;
        obj->unk20 = 60;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk74 += 128;
        if (obj->unk74 > 4096) {
            child = obj->unk94;
            obj->unk74 = 4096;
            obj->unk20 = 30;
            obj->unk0 = 1;
            obj->unk6++;
            child->unk6A = 1;
            child = child->unk94;
            child->unk6A = 1;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A38BB = 6;
            D_8009C276 = 1;
        }
        break;
    }
}

/* Hold the player on contact, grow the object and start the stage transition. */
void func_8011C8EC(Obj *obj) {
    s32 x, y;

    switch (obj->unk6) {
    case 0:
        if (obj->unk1 && func_8011C648(obj)) {
            obj->unk6++;
            D_800A5398.unk0 = 2;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009BCAA = 1;
            D_800A38BB = 3;
            D_800A38D0 = 0;
            /* Keep both position reads after the transition flag writes. */
            x = (*(Fix32 *volatile *)&obj->unk40)->w;
            y = *(volatile s32 *)&obj->y.w;
            D_1F800190 = y;
            obj->unk20 = 10;
            D_1F80018C = x;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            D_800A5398.unk0 = 5;
            D_800A5398.unk4 = 5;
            D_8009BCA6 = 0;
            D_800A5398.unk1 = 0;
            D_800A5398.unk5 = 64;
            obj->unk20 = 20;
            obj->unk6++;
            D_8009C0FC = 14;
            D_8009C0FE = 6;
            D_8009C108 = 0;
        }
        break;
    case 2:
        if (obj->unk20 == 0) {
            D_8009BCA0.unk3D = 3;
            D_8009BCA0.unk4 = 1;
#ifndef VERSION_JP
            D_1F8003D1 = 1;
#endif
            obj->unk6++;
        } else {
            obj->unk20--;
        }
        obj->unk74 += 128;
        if (obj->unk74 > 0x4000) {
            obj->unk74 = 0x4000;
            obj->unk6++;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        break;
    case 3:
        obj->unk74 += 128;
        if (obj->unk74 > 0x4000) {
            obj->unk74 = 0x4000;
        }
        obj->unk76 = obj->unk74;
        obj->unk78 = obj->unk74;
        if (D_8009BCA0.unk3D == 1) {
            /* Set the task state before writing the six transition flags. */
            volatile STask *task = D_1F8001D4;

            task->unk4C = 7;
            task->unk4E = 0;
            D_8009D6DD = 0xFF;
            D_8009D6DE = 0xFF;
            D_8009D6DF = 0xFF;
            D_8009E3ED = 0xFF;
            D_8009E3EE = 0xFF;
            D_8009E3EF = 0xFF;
        }
        break;
    }
}

extern u8 D_8009C437;
extern u16 D_80134DF8[];
extern s16 D_80134E38[];

/* Initialize the transition objects and update either the parent or a scaled child. */
void func_8011CB9C(Obj *obj) {
    s16 rect[4];
    Obj *parent;
    s32 initial, scale, x, y;

    switch (obj->unk4) {
    case 0:
        if (!D_8009C437 || (D_8009C62B & 8)) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unkA = 19;
        obj->unk6A = 0;
        obj->unk0 = 2;
        if (!obj->unkC) {
            rect[0] = 128;
            rect[1] = 510;
            rect[2] = 16;
            rect[3] = 2;
            LoadImage(rect, D_80134DF8);
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 24;
            obj->unk72 = 50;
        } else {
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 14;
            obj->unk72 = 54;
        }
        obj->unk84 = 0;
        initial = D_80134E38[obj->unkC];
        /* Keep both writes before the progress flag read. */
        *(volatile s32 *)&obj->unk8C = 0;
        *(volatile s32 *)&obj->unk88 = initial;
        if (!D_8009C276) {
            obj->unk5 = 0;
            scale = 2048;
        } else {
            if (!obj->unkC) {
                obj->unk5 = 2;
                obj->unk0 = 1;
            } else {
                obj->unk5 = 1;
                obj->unk0 = 2;
            }
            scale = 4096;
        }
        obj->unk74 = scale;
        obj->unk76 = scale;
        obj->unk78 = scale;
        break;
    case 1:
        if (obj->unkC) {
            parent = obj->unk90;
            if (!parent->unk1) {
                break;
            }
            /* Reload the stored scale for both position offsets. */
            *(volatile s16 *)&obj->unk74 = parent->unk74;
            obj->unk76 = parent->unk76;
            obj->unk78 = parent->unk78;
            x = ((Fix32 *)&obj->unk30)->h.i * obj->unk74;
            y = ((Fix32 *)&obj->unk34)->h.i * obj->unk74;
            obj->unk40->w = parent->unk40->w + (x * 16);
            obj->y.w = parent->y.w + (y * 16);
            obj->unk1 = 1;
            func_80018C8C(obj);
            switch (obj->unk5) {
            case 0:
                if (obj->unk6A) {
                    obj->unk5++;
                }
                break;
            case 1:
                if (obj->unkC == 2) {
                    if ((obj->unk88 -= 32) < -1592) {
                        obj->unk88 = -1592;
                        obj->unk5++;
                    }
                } else if ((obj->unk88 += 32) > 1592) {
                    obj->unk88 = 1592;
                    obj->unk5++;
                }
                break;
            case 2:
                obj->unk0 = 1;
                break;
            }
        } else {
            func_80022E44(obj);
            switch (obj->unk5) {
            case 0:
                {
                    s32 inRange;
                    {
                        if (!D_8009BCA2) {
                            inRange = 0;
                            goto rangeChecked;
                        }
                        if ((u16)(obj->unk40->h.i - D_1F800176) > 300) {
                            inRange = 0;
                            goto rangeChecked;
                        }
                        inRange = (u16)(D_1F800186 - (obj->y.h.i + 16)) <= 200;
                    }
                rangeChecked:
                    if (inRange) {
                        obj->unk5++;
                    }
                }
                break;
            case 1:
                func_8011C75C(obj);
                break;
            case 2:
                func_8011C8EC(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Return immediately. */
void func_8011CF94(void) {
}

extern Obj *D_8009E454;
extern u8 D_8009C12B;

/* Select the object's starting state from the current area and progress. */
void func_8011CF9C(Obj *obj) {
    s32 area = D_8009BCA0.unk2A;
    u8 *trigger;

    D_8009E454 = NULL;
    if ((area == 1 || area == 5) && D_8009BCEA == 1) {
        obj->unk4 = 5;
        obj->unk5 = 9;
    }
    area = D_8009BCA0.unk2A;
    if ((area == 0 || area == 4) && D_8009C12B != 0xFF && D_8009BCEA == 4) {
        D_8009BCA2 = 1;
#ifdef VERSION_JP
        *(s32 *)((u8 *)obj + 0x60) = 1;
        obj->unk0 = 1;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
#else
        D_8009C618 = 0;
        obj->unk0 = 1;
        obj->unk4 = 1;
        obj->unk5 = 2;
        obj->unk6 = 3;
        obj->unk7 = 0;
#endif
    }
    trigger = &D_8009C62A;
    if (*trigger == 1) {
        obj->unk0 = 5;
        obj->unk4 = 5;
        obj->unk5 = 0x40;
        obj->unk1 = 0;
        D_8009BCA2 = 1;
        *trigger = 2;
    }
}
