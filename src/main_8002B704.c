#include "common.h"
extern u8 D_8009BCCE, D_8009C10E, D_8009BCA6;
extern void func_8002ABC0(u8 *);
typedef struct { u8 pad[0x6C]; s8 unk6C, unk6D, unk6E, unk6F; } TurnA;
extern s16 D_1F8000E6;
extern void func_8002A9FC(u8 *);
extern void func_8002AD74(u8 *);
extern u8 D_800B0B88[];
extern void (*D_8007C68C[])(u8 *);

extern s32 D_8009BCBC;
extern u8 D_80014C94[], D_80014C8C[];
extern void func_800E80E0(void);
extern void func_80115310(void);
extern void func_800E821C(void);
extern void func_801152D8(void);
extern void func_800E8388(void);
extern void func_8011546C(void);
extern void func_80115584(void);
extern void func_80115628(void);
extern void func_801151F8(void);
extern void func_800E84BC(void);
extern void func_800E7E70(void);
extern void func_80115234(void);
extern void func_800E7FE0(void);

/* Update the camera speed from the player's state and facing. */
void func_8002B704(u8 *o)
{
    Obj *player;

    if (D_8009BCA7) {
        s32 v = *(s32 *)(o + 0x24);

        if (v != 0) {
            if (v > 0) *(s32 *)(o + 0x24) = v - 0x80;
            else *(s32 *)(o + 0x24) = v + 0x80;
        } else {
            o[0x71] = 0;
            o[0x72] = 0;
            o[0x73] = 0;
        }
        return;
    }
    player = &D_800A5398;
    switch ((s8)o[0x70]) {
    case 0:
        if (player->unkA4) {
            o[0x70] = 5;
            if (!(player->unk2E & 1)) {
                o[0x71] = 1;
                o[0x73] = 10;
            } else {
                o[0x71] = 0;
                ((s8 *)o)[0x73] = -10;
            }
        } else {
            switch (player->unk9E) {
            case 2:
            case 3:
            case 5:
            case 6:
            case 8:
            case 9:
                o[0x70] = 1;
                if (player->unk2E & 1) {
                    o[0x71] = 1;
                    o[0x73] = 10;
                } else {
                    o[0x71] = 0;
                    ((s8 *)o)[0x73] = -10;
                }
                break;
            }
        }
        break;
    case 1:
        if ((player->unk2E & 1) != (s8)o[0x71]) {
            o[0x71] = player->unk2E & 1;
            o[0x73] = -o[0x73];
        }
        {
            s32 *v = (s32 *)(o + 0x24);
            s32 reached;
            switch ((s8)o[0x71]) {
            case 0:
                if (((s8)o[0x73] << 8) < *v) {
                    *v -= 0x80;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x73] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x80;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) o[0x70] = 2;
        }
        /* fall through */
    case 2:
        switch (player->unk9E) {
        case 0:
        case 1:
        case 4:
        case 7:
        case 10:
        case 11:
        case 12:
            o[0x70] = 3;
            o[0x71] = 0;
            break;
        case 2:
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
            if ((player->unk2E & 1) != (s8)o[0x71]) {
                o[0x70] = 1;
                o[0x71] = player->unk2E & 1;
                o[0x73] = -o[0x73];
            }
            break;
        }
        break;
    case 3:
        {
            s32 v = *(s32 *)(o + 0x24);
            s32 stopped;

            if (v != 0) {
                if (v > 0) *(s32 *)(o + 0x24) = v - 0x80;
                else *(s32 *)(o + 0x24) = v + 0x80;
                stopped = 0;
            } else {
                o[0x71] = 0;
                o[0x72] = 0;
                o[0x73] = 0;
                stopped = 1;
            }
            if (stopped) o[0x70] = 0;
        }
        break;
    case 4:
        {
            s32 *v = (s32 *)(o + 0x24);
            s32 reached;
            switch ((s8)o[0x71]) {
            case 0:
                if (((s8)o[0x73] << 8) < *v) {
                    *v -= 0x80;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x73] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x80;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) o[0x70] = 0;
        }
        break;
    case 5:
        {
            s32 *v = (s32 *)(o + 0x24);
            s32 reached;
            switch ((s8)o[0x71]) {
            case 0:
                if (((s8)o[0x73] << 8) < *v) {
                    *v -= 0x80;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x73] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x80;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) o[0x70]++;
        }
        /* fall through */
    case 6:
        if (!player->unkA4) o[0x70]++;
        break;
    case 7:
        {
            s32 v = *(s32 *)(o + 0x24);
            s32 stopped;

            if (v != 0) {
                if (v > 0) *(s32 *)(o + 0x24) = v - 0x80;
                else *(s32 *)(o + 0x24) = v + 0x80;
                stopped = 0;
            } else {
                o[0x71] = 0;
                o[0x72] = 0;
                o[0x73] = 0;
                stopped = 1;
            }
            if (stopped) o[0x70] = 0;
        }
        break;
    }
}

#ifdef VERSION_JP
#define CAM_PAD_UP   0x1000
#define CAM_PAD_DOWN 0x4000
#define CAM_PAD_LR   0x000C
#else
#define CAM_PAD_UP   0x0010
#define CAM_PAD_DOWN 0x0040
#define CAM_PAD_LR   0x0C00
#endif

/* Probably starts a left/right turn from the pad state (D_1F8001FC bits 0x10/0x40) via +0x6C..0x6F; returns 1 when nothing new was started. */
s32 func_8002BAB8(TurnA *o) {
    if ((D_1F8001FC & CAM_PAD_UP) && D_800A5438 != 4) {
        if (o->unk6E == 1) return 1;
        if (o->unk6E == 0) {
            o->unk6C = 7;
            o->unk6E = 1;
            o->unk6D = 0;
            o->unk6F = -10;
        } else {
            o->unk6C = 7;
            o->unk6D = 0;
            o->unk6E = 0;
            o->unk6F = 0;
        }
        return 0;
    } else if (D_1F8001FC & CAM_PAD_DOWN) {
        if (o->unk6E == 2) return 1;
        if (o->unk6E == 0) {
            o->unk6C = 7;
            o->unk6D = 1;
            o->unk6E = 2;
            o->unk6F = 10;
        } else {
            o->unk6C = 7;
            o->unk6D = 1;
            o->unk6E = 0;
            o->unk6F = 0;
        }
        return 0;
    }
    return 1;
}

extern u8 D_8009BCCC, D_8009BCCD;
extern void func_8002B3E8(u8 *, s32);

/* Update turn movement and apply the current stage's camera limits. */
void func_8002BB9C(u8 *o) {
    u8 *player = (u8 *)&D_800A5398;
    s32 moving;

    switch ((s8)o[0x6C]) {
    case 0:
        if (!D_8009BCA2) {
            break;
        }
        if (D_8009BCA7) {
            o[0x6C] = 6;
            break;
        }
        if (!(player[0xA0] & 1) && player[0xA2] >= 2) {
            o[0x6C] = 8;
            o[0x6E] = 1;
            o[0x6D] = 0;
            ((s8 *)o)[0x6F] = -10;
            break;
        }
        if ((*(u32 *)(player + 0xA0) & 0xFF000002) == 0x02000000) {
            o[0x6C] = 4;
            o[0x6D] = 1;
            o[0x6E] = 2;
            o[0x6F] = 10;
            break;
        }
        switch (player[0x9E]) {
        case 0:
            if (player[0xA0] & 0x12) {
                if (D_8009C9D8[0] & CAM_PAD_LR) {
                    if ((D_1F8001FC & CAM_PAD_UP) && D_800A5438 != 4) {
                        if ((s8)o[0x6E] != 1) {
                            o[0x6C] = 7;
                            o[0x6E] = 1;
                            o[0x6D] = 0;
                            ((s8 *)o)[0x6F] = -10;
                        }
                    } else if (D_1F8001FC & CAM_PAD_DOWN) {
                        if ((s8)o[0x6E] != 2) {
                            o[0x6C] = 7;
                            o[0x6D] = 1;
                            o[0x6E] = 2;
                            o[0x6F] = 10;
                        }
                    }
                    func_8002B3E8(o, 0);
                } else if (player[0xA0] == 0x12) {
                    if (func_8002BAB8((TurnA *)o)) {
                        if (D_1F8000E6 != 0) {
                            if (D_1F8000E6 > 0) {
                                D_1F8000E6 -= 2;
                                if (D_1F8000E6 < 0) {
                                    D_1F8000E6 = 0;
                                }
                            } else {
                                D_1F8000E6 += 2;
                                if (D_1F8000E6 > 0) {
                                    D_1F8000E6 = 0;
                                }
                            }
                        }
                    }
                } else if (player[0xA0] & 0x10) {
                    {
                        s32 unchanged;

                        do {
                            if ((D_1F8001FC & CAM_PAD_UP) && D_800A5438 != 4) {
                                if (!((TurnA *)o)->unk6E) {
                                    unchanged = 1;
                                    break;
                                }
                                ((TurnA *)o)->unk6C = 7;
                                ((TurnA *)o)->unk6D = 0;
                                ((TurnA *)o)->unk6E = 0;
                                ((TurnA *)o)->unk6F = 0;
                                unchanged = 0;
                                break;
                            } else if (D_1F8001FC & CAM_PAD_DOWN) {
                                if (((TurnA *)o)->unk6E == 2) {
                                    unchanged = 1;
                                    break;
                                }
                                if (!((TurnA *)o)->unk6E) {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6D = 1;
                                    ((TurnA *)o)->unk6E = 2;
                                    ((TurnA *)o)->unk6F = 10;
                                } else {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6D = 1;
                                    ((TurnA *)o)->unk6E = 0;
                                    ((TurnA *)o)->unk6F = 0;
                                }
                                unchanged = 0;
                                break;
                            }
                            unchanged = 1;
                        } while (0);
                        if (unchanged) {
                            if (D_1F8000E6 != 0) {
                                if (D_1F8000E6 > 0) {
                                    D_1F8000E6 -= 2;
                                    if (D_1F8000E6 < 0) {
                                        D_1F8000E6 = 0;
                                    }
                                } else {
                                    D_1F8000E6 += 2;
                                    if (D_1F8000E6 > 0) {
                                        D_1F8000E6 = 0;
                                    }
                                }
                            }
                        }
                    }
                } else if (player[0xA0] & 2) {
                    if (player[0xA0] & 1) {
                        break;
                    }
                    {
                        s32 unchanged;

                        do {
                            if ((D_1F8001FC & CAM_PAD_UP) && D_800A5438 != 4) {
                                if (((TurnA *)o)->unk6E == 1) {
                                    unchanged = 1;
                                    break;
                                }
                                if (!((TurnA *)o)->unk6E) {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6E = 1;
                                    ((TurnA *)o)->unk6D = 0;
                                    ((TurnA *)o)->unk6F = -10;
                                } else {
                                    ((TurnA *)o)->unk6C = 7;
                                    ((TurnA *)o)->unk6D = 0;
                                    ((TurnA *)o)->unk6E = 0;
                                    ((TurnA *)o)->unk6F = 0;
                                }
                                unchanged = 0;
                                break;
                            } else if (D_1F8001FC & CAM_PAD_DOWN) {
                                if (!((TurnA *)o)->unk6E) {
                                    unchanged = 1;
                                    break;
                                }
                                ((TurnA *)o)->unk6C = 7;
                                ((TurnA *)o)->unk6D = 1;
                                ((TurnA *)o)->unk6E = 0;
                                ((TurnA *)o)->unk6F = 0;
                                unchanged = 0;
                                break;
                            }
                            unchanged = 1;
                        } while (0);
                        if (unchanged) {
                            if (D_1F8000E6 != 0) {
                                if (D_1F8000E6 > 0) {
                                    D_1F8000E6 -= 2;
                                    if (D_1F8000E6 < 0) {
                                        D_1F8000E6 = 0;
                                    }
                                } else {
                                    D_1F8000E6 += 2;
                                    if (D_1F8000E6 > 0) {
                                        D_1F8000E6 = 0;
                                    }
                                }
                            }
                        }
                    }
                }
            } else if (D_8009C9D8[0] & CAM_PAD_LR) {
                func_8002BAB8((TurnA *)o);
                func_8002B3E8(o, 0);
            } else {
                if (D_1F8000E6 != 0) {
                    if (D_1F8000E6 > 0) {
                        D_1F8000E6 -= 2;
                        if (D_1F8000E6 < 0) {
                            D_1F8000E6 = 0;
                        }
                    } else {
                        D_1F8000E6 += 2;
                        if (D_1F8000E6 > 0) {
                            D_1F8000E6 = 0;
                        }
                    }
                }
            }
            break;
        case 2:
            o[0x75] = o[0x6D];
            o[0x76] = o[0x6E];
            o[0x77] = o[0x6F];
            o[0x6C] = 1;
            o[0x6D] = 1;
            o[0x6F] = 10;
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            break;
        default:
            if ((player[0xA0] & 0x12) || (D_8009C9D8[0] & CAM_PAD_LR)) {
                func_8002B3E8(o, 1);
            } else {
                if (D_1F8000E6 != 0) {
                    if (D_1F8000E6 > 0) {
                        D_1F8000E6 -= 2;
                        if (D_1F8000E6 < 0) {
                            D_1F8000E6 = 0;
                        }
                    } else {
                        D_1F8000E6 += 2;
                        if (D_1F8000E6 > 0) {
                            D_1F8000E6 = 0;
                        }
                    }
                }
            }
            break;
        }
        break;
    case 1:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C] = 2;
            }
        }
        /* fall through */
    case 2:
        if (player[0x9E] != 2) {
            o[0x6C] = 3;
            o[0x6D] = o[0x75];
            o[0x6F] = o[0x77];
            if (!o[0x6F]) {
                o[0x6D] = 0;
            }
        }
        if (D_1F8000E6 != 0) {
            if (D_1F8000E6 > 0) {
                D_1F8000E6 -= 2;
                if (D_1F8000E6 < 0) {
                    D_1F8000E6 = 0;
                }
            } else {
                D_1F8000E6 += 2;
                if (D_1F8000E6 > 0) {
                    D_1F8000E6 = 0;
                }
            }
        }
        break;
    case 3:
        if (D_1F8000E6 != 0) {
            if (D_1F8000E6 > 0) {
                D_1F8000E6 -= 2;
                if (D_1F8000E6 < 0) {
                    D_1F8000E6 = 0;
                }
            } else {
                D_1F8000E6 += 2;
                if (D_1F8000E6 > 0) {
                    D_1F8000E6 = 0;
                }
            }
            moving = 1;
        } else {
            moving = 0;
        }
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached && !moving) {
                o[0x6C] = 0;
                o[0x6E] = o[0x76];
            }
        }
        break;
    case 4:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C]++;
            }
        }
        {
            s16 base = D_1F8000F2;
            s32 sum = base + D_1F8000E6;
            /* Separate signed bounds avoid reloading each one for subtraction. */
            s16 low = *(s16 *)(o + 0x30);

            if (sum < low) {
                D_1F8000E6 = low - base;
            } else {
                s16 high = *(s16 *)(o + 0x32);

                if (sum > high) {
                    D_1F8000E6 = high - base;
                }
            }
        }
        break;
    case 5:
        {
            s16 base = D_1F8000F2;
            s32 sum = base + D_1F8000E6;
            /* Separate signed bounds avoid reloading each one for subtraction. */
            s16 low = *(s16 *)(o + 0x30);

            if (sum < low) {
                D_1F8000E6 = low - base;
            } else {
                s16 high = *(s16 *)(o + 0x32);

                if (sum > high) {
                    D_1F8000E6 = high - base;
                }
            }
        }
        if (!player[0xA3]) {
            if (((player[0xA0] & 0x10) && (D_8009C9D8[0] & CAM_PAD_DOWN)) ||
                D_8009BCCC > D_8009BCCD) {
                o[0x6C] = 0;
            } else {
                o[0x6C] = 7;
                o[0x6D] = 0;
                o[0x6E] = 0;
                o[0x6F] = 0;
            }
        }
        break;
    case 6:
        {
            s32 v = *(s32 *)(o + 0x20);
            s32 moving, offsetMoving, stopped;

            if (v) {
                if (v > 0) {
                    v -= 0x100;
                } else {
                    v += 0x100;
                }
                *(s32 *)(o + 0x20) = v;
                moving = 1;
            } else {
                moving = 0;
            }
            /* Always update both components, even while turning. */
            if (D_1F8000E6 != 0) {
                if (D_1F8000E6 > 0) {
                    D_1F8000E6 -= 2;
                    if (D_1F8000E6 < 0) {
                        D_1F8000E6 = 0;
                    }
                } else {
                    D_1F8000E6 += 2;
                    if (D_1F8000E6 > 0) {
                        D_1F8000E6 = 0;
                    }
                }
                offsetMoving = 1;
            } else {
                offsetMoving = 0;
            }
            if (moving | offsetMoving) {
                stopped = 0;
            } else {
                o[0x6E] = 0;
                o[0x6F] = 0;
                stopped = 1;
            }
            if (stopped) {
                o[0x6C] = 10;
            }
        }
        break;
    case 7:
        func_8002B3E8(o, 0);
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C] = 0;
            }
        }
        break;
    case 8:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C]++;
            }
        }
        {
            s16 base = D_1F8000F2;
            s32 sum = base + D_1F8000E6;
            /* Separate signed bounds avoid reloading each one for subtraction. */
            s16 low = *(s16 *)(o + 0x30);

            if (sum < low) {
                D_1F8000E6 = low - base;
            } else {
                s16 high = *(s16 *)(o + 0x32);

                if (sum > high) {
                    D_1F8000E6 = high - base;
                }
            }
        }
        break;
    case 9:
        if (!player[0xA2]) {
            if ((player[0xA0] & 2) && (D_8009C9D8[0] & CAM_PAD_UP)) {
                if (!(player[0xA0] & 1)) {
                    o[0x6C] = 0;
                }
            } else {
                o[0x6C] = 7;
                o[0x6D] = 1;
                o[0x6E] = 2;
                o[0x6F] = 10;
            }
        }
        break;
    case 10:
        if (!D_8009BCA7) {
            /* The turn direction check reads this flag as a signed halfword. */
            if (!*(s16 *)&D_1F8001C8 ? D_8009BCCC > D_8009BCCD : D_8009BCCC < D_8009BCCD) {
                o[0x6D] = 1;
                o[0x6E] = 2;
                o[0x6F] = 10;
                o[0x6C]++;
            } else {
                o[0x6C] = 0;
            }
        }
        break;
    case 11:
        {
            s32 *v = (s32 *)(o + 0x20);
            s32 reached;
            switch ((s8)o[0x6D]) {
            case 0:
                if (((s8)o[0x6F] << 8) < *v) {
                    *v -= 0x100;
                    reached = 0;
                } else {
                    reached = 1;
                }
                break;
            case 1:
                if (*v >= ((s8)o[0x6F] << 8)) {
                    reached = 1;
                } else {
                    *v += 0x100;
                    reached = 0;
                }
                break;
            default:
                reached = 0;
                break;
            }
            if (reached) {
                o[0x6C] = 0;
            }
        }
        break;
    }
    func_8002467C((u16 *)o);
    switch (D_8009BCC8) {
    case 0:
        func_80115AA8(o);
        break;
    case 1:
    case 7:
        func_80115910(o);
        break;
    case 3:
        func_801162C4(o);
        break;
    }
    if (D_1F8000F2 > *(s16 *)(o + 0x32)) {
        D_1F8000F0 = *(s16 *)(o + 0x32) << 16;
    }
}

extern s16 D_1F800286;

/* Update the camera according to player state and clamp the player's position. */
void func_8002C7D8(u8 *o) {
    Obj *player = &D_800A5398;
    u8 c;
    Obj *pl;

    if (!D_8009BCA1) {
        switch (D_800A5436) {
        case 0:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            goto updateBoth;
        case 4:
            if (D_8009BCC8 == 10 || ((u8 *)player)[0xA9]) {
            updateBoth:
                func_8002A798(o);
                func_8002A480(o);
                o[0x3C] = o[0x3D] = 0;
            } else {
                if ((player->unk2E & 1) != *(u16 *)(o + 0x58)) {
                    *(u16 *)(o + 0x58) = player->unk2E & 1;
                    o[0x3C] = o[0x3D] = 0;
                }
                if (!o[0x3C]) func_8002A798(o);
                func_8002A480(o);
                o[0x3D] = 0;
            }
            break;
        case 3:
            if ((player->unk2E & 1) != *(u16 *)(o + 0x58)) {
                *(u16 *)(o + 0x58) = player->unk2E & 1;
                o[0x3D] = 0;
            }
            func_8002A798(o);
            if (!o[0x3D]) func_8002A480(o);
            break;
        case 1:
        case 2:
        case 5:
            if ((player->unk2E & 1) != *(u16 *)(o + 0x58)) {
                *(u16 *)(o + 0x58) = player->unk2E & 1;
                o[0x3C] = o[0x3D] = 0;
            }
            if (!o[0x3C]) func_8002A798(o);
            if (!o[0x3D]) func_8002A480(o);
            break;
        }
        (*(s16 **)(o + 0x38))[1] = D_800A53DC[1];
    }
    func_8002B704(o);
    func_8002BB9C(o);
    D_1F800286 = -*(s32 *)(o + 0x24) >> 6;
    c = D_800A5398.unk0;
    /* As in func_8002CEF8, keep the player pointer separate from the class load. */
    pl = (Obj *)((u8 *)&D_800A53D8 - 0x40);
#ifdef VERSION_JP
    if (c < 4) {
#else
    if (c < 4 || c == 7) {
#endif
        s16 v;
        s16 cx;
        s16 *q;
        cx = *(s16 *)(*(u8 **)(o + 0x34) + 2);
        q = D_800A53D8;
        v = cx - 0x90;
        if (q[1] < v) {
            q[1] = v;
        } else {
            v = cx + 0x90;
            if (v < q[1]) q[1] = v;
        }
        if (*(s32 *)&D_8009BCC8 == 0x2000E) {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x5C) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x5C;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x54) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x54;
            }
#endif
        } else {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x90) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x90;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x88) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x88;
            }
#endif
        }
    }
}

/* Probably the player's slide/stop step: decays speed +0x24 (clearing +0x71..0x73 at rest), +0x20 and D_1F8000E6 toward zero (inlined func_8002B0D4/func_8002B06C); when both were already zero clears +0x6E/0x6F; then func_8002A9FC and func_8002ABC0. */
void func_8002CA40(u8 *o) {
    s32 v;
    s32 a;
    s32 b;
    v = *(s32 *)(o + 0x24);
    if (v != 0) {
        if (v > 0) {
            *(s32 *)(o + 0x24) = v - 0x80;
        } else {
            *(s32 *)(o + 0x24) = v + 0x80;
        }
    } else {
        o[0x71] = 0;
        o[0x72] = 0;
        o[0x73] = 0;
    }
    v = *(s32 *)(o + 0x20);
    if (v != 0) {
        if (v > 0) {
            v -= 0x100;
        } else {
            v += 0x100;
        }
        *(s32 *)(o + 0x20) = v;
        a = 1;
    } else {
        a = 0;
    }
    if (D_1F8000E6 != 0) {
        if (D_1F8000E6 > 0) {
            D_1F8000E6 -= 2;
            if (D_1F8000E6 < 0) D_1F8000E6 = 0;
        } else {
            D_1F8000E6 += 2;
            if (D_1F8000E6 > 0) D_1F8000E6 = 0;
        }
        b = 1;
    } else {
        b = 0;
    }
    if (!(a | b)) {
        o[0x6E] = 0;
        o[0x6F] = 0;
    }
    func_8002A9FC(o);
    func_8002ABC0(o);
}

/* Probably the player's idle/recover step: decays D_1F8000E6 by 2 and speed +0x24 by 0x80 toward zero (clearing +0x71..0x73 once stopped), then func_8002A9FC and func_8002AD74. */
void func_8002CB58(u8 *o) {
    s32 v;
    if (D_1F8000E6 != 0) {
        if (D_1F8000E6 > 0) {
            D_1F8000E6 -= 2;
            if (D_1F8000E6 < 0) D_1F8000E6 = 0;
        } else {
            D_1F8000E6 += 2;
            if (D_1F8000E6 > 0) D_1F8000E6 = 0;
        }
    }
    v = *(s32 *)(o + 0x24);
    if (v != 0) {
        if (v > 0) {
            *(s32 *)(o + 0x24) = v - 0x80;
        } else {
            *(s32 *)(o + 0x24) = v + 0x80;
        }
    } else {
        o[0x71] = 0;
        o[0x72] = 0;
        o[0x73] = 0;
    }
    func_8002A9FC(o);
    func_8002AD74(o);
}

/* Probably the "near the camera target" check: clears +0x44, decays D_1F8000E6, runs func_8002A798/func_8002A480, then if the object is within range of the camera (D_1F80016A/D_1F80016E) or flagged in +0x44 sets +3 (unless D_8009BCCE == 3 or D_8009C10E == 0xFF) and clears D_8009BCA6/A7/AA. */
void func_8002CC20(u8 *o) {
    *(u16 *)(o + 0x44) = 0;
    if (D_1F8000E6 != 0) {
        if (D_1F8000E6 > 0) {
            D_1F8000E6 -= 2;
            if (D_1F8000E6 < 0) D_1F8000E6 = 0;
        } else {
            D_1F8000E6 += 2;
            if (D_1F8000E6 > 0) D_1F8000E6 = 0;
        }
    }
    func_8002A798(o);
    func_8002A480(o);
    if ((u16)(*(u16 *)(*(u8 **)(o + 0x34) + 2) - D_1F80016A + 0x8C) < 0x118 || (*(u16 *)(o + 0x44) & 3)) {
        if ((u16)(D_1F8000F2 - *(u16 *)&D_1F80016E + 0xB4) < 0x168 || (*(u16 *)(o + 0x44) & 0xC)) {
            o[3] = 1;
            if (D_8009BCCE == 3 || D_8009C10E == 0xFF) {
                o[3] = 0;
            }
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
        }
    }
}

/* Variant of func_8002CC20 with a tighter range: also saves the camera position D_1F800168/16C into D_1F80018C/190 and uses func_8002A9FC/func_8002ABC0. */
void func_8002CD7C(u8 *o) {
    *(u16 *)(o + 0x44) = 0;
    if (D_1F8000E6 != 0) {
        if (D_1F8000E6 > 0) {
            D_1F8000E6 -= 2;
            if (D_1F8000E6 < 0) D_1F8000E6 = 0;
        } else {
            D_1F8000E6 += 2;
            if (D_1F8000E6 > 0) D_1F8000E6 = 0;
        }
    }
    D_1F80018C = D_1F800168;
    D_1F800190 = D_1F80016C;
    func_8002A9FC(o);
    func_8002ABC0(o);
    if ((u16)(*(u16 *)(*(u8 **)(o + 0x34) + 2) - D_1F80016A + 0x40) < 0x80 || (*(u16 *)(o + 0x44) & 3)) {
        if ((u16)(D_1F8000F2 - *(u16 *)&D_1F80016E + 0x5A) < 0xB4 || (*(u16 *)(o + 0x44) & 0xC)) {
            o[3] = 1;
            if (D_8009BCCE == 3 || D_8009C10E == 0xFF) {
                o[3] = 0;
            }
            D_8009BCA7 = 0;
            D_8009BCA6 = 0;
            D_8009BCAA = 0;
        }
    }
}

/* Probably the camera/player clamp step: runs func_8002A798/func_8002A480, then (player class < 4 or 7) keeps the player's x within +-0x90 of the camera target and its y above a stage-dependent limit. */
void func_8002CEF8(u8 *o) {
    u8 c;
    Obj *pl;
    func_8002A798(o);
    func_8002A480(o);
    c = D_800A5398.unk0;
    pl = (Obj *)((u8 *)&D_800A53D8 - 0x40); /* same as &D_800A5398; a different symbol stops GCC sharing the lui with the class load */
#ifdef VERSION_JP
    if (c < 4) {
#else
    if (c < 4 || c == 7) {
#endif
        s16 v;
        s16 cx;
        s16 *q;
        cx = *(s16 *)(*(u8 **)(o + 0x34) + 2);
        q = D_800A53D8;
        v = cx - 0x90;
        if (q[1] < v) {
            q[1] = v;
        } else {
            v = cx + 0x90;
            if (v < q[1]) q[1] = v;
        }
        if (*(s32 *)&D_8009BCC8 == 0x2000E) {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x5C) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x5C;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x54) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x54;
            }
#endif
        } else {
#ifdef VERSION_EU
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x90) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x90;
            }
#else
            if (((s16 *)&pl->y)[1] < *(s16 *)(o + 0x30) - 0x88) {
                ((s16 *)&pl->y)[1] = *(s16 *)(o + 0x30) - 0x88;
            }
#endif
        }
    }
}

typedef struct {
    u16 x, y;
    u8 mode, stage, area, entry;
} AreaTransition;

extern AreaTransition **D_8007C54C[];
#ifdef VERSION_JP
extern u8 D_jp_80071694[];
#endif
extern s32 func_80029CDC(Obj *);

/* Keep each access based on the object so GCC reloads the pointer after stores. */
#define AREA_RECORD(obj) (*(AreaTransition **)((u8 *)(obj) + 0x68))

/* Apply an area transition and notify the current task when ready. */
void func_8002CFF4(Obj *obj)
{
    Obj *player = &D_800A5398;
    u16 *stage;

    if (D_8009BCA0.unk0) {
#ifdef VERSION_EU
        D_8009C10A = 0;
#endif
        func_8002C7D8((u8 *)obj);
        return;
    }
    switch (obj->unk6) {
    case 0:
        {
            s32 v = *(s32 *)((u8 *)obj + 0x24);
            s32 stopped = 1;
            s32 turnMoving;
            s32 offsetMoving;
            s32 idle;

            if (v) {
                if (v > 0) v -= 0x80;
                else v += 0x80;
                *(s32 *)((u8 *)obj + 0x24) = v;
                stopped = 0;
            } else {
                ((u8 *)obj)[0x71] = 0;
                ((u8 *)obj)[0x72] = 0;
                ((u8 *)obj)[0x73] = 0;
            }
            v = *(s32 *)((u8 *)obj + 0x20);
            if (v) {
                if (v > 0) v -= 0x100;
                else v += 0x100;
                *(s32 *)((u8 *)obj + 0x20) = v;
                turnMoving = 1;
            } else {
                turnMoving = 0;
            }
            if (D_1F8000E6 != 0) {
                if (D_1F8000E6 > 0) {
                    D_1F8000E6 -= 2;
                    if (D_1F8000E6 < 0) D_1F8000E6 = 0;
                } else {
                    D_1F8000E6 += 2;
                    if (D_1F8000E6 > 0) D_1F8000E6 = 0;
                }
                offsetMoving = 1;
            } else {
                offsetMoving = 0;
            }
            if (turnMoving | offsetMoving) {
                idle = 0;
            } else {
                ((u8 *)obj)[0x6E] = 0;
                ((u8 *)obj)[0x6F] = 0;
                idle = 1;
            }
            if (stopped & idle) obj->unk6++;
        }
        break;
    case 1:
        AREA_RECORD(obj) = &D_8007C54C[D_8009BCC8][D_8009BCCA][D_8009BCEA];
        obj->unk7 = 0;
        obj->unk6++;
        *(u16 *)((u8 *)obj + 0x4C) = AREA_RECORD(obj)->x;
        *(u16 *)((u8 *)obj + 0x50) = AREA_RECORD(obj)->y;
        D_8009C10A = 1;
        ((u8 *)obj)[0x3F] = AREA_RECORD(obj)->mode;
        if (((u8 *)obj)[0x3F] == 2) {
            D_8009C10A = 0;
            obj->unk6 = 3;
            D_8009BCA0.unk4 = 0;
            D_8009BCA0.unk3D = 3;
        } else if (((u8 *)obj)[0x3F] == 3) {
            D_8009C10A = 0;
            obj->unk6 = 4;
        }
        stage = &D_8009C0FC;
        *stage = AREA_RECORD(obj)->stage;
        D_8009C0FE = AREA_RECORD(obj)->area;
        D_8009C108 = AREA_RECORD(obj)->entry;
#ifdef VERSION_JP
        if (D_jp_80071694[*stage] != 0) func_80020C00(1);
#else
        if (*stage != D_8009BCC8) func_80020C00(1);
#endif
        switch (D_8009BCC8) {
        case 1:
            switch (D_8009BCCA) {
            case 2:
                if (D_8009C0FE == 4) {
                    player->unk1 = 1;
                    player->unk4 = 5;
                    player->unk5 = 10;
                    player->unk6 = 0;
                    player->unk20 = 30;
                    player->unk2E = 0;
                } else {
                    player->unk4 = 5;
                    player->unk1 = 0;
                    player->unk5 = 0x40;
                    player->unk6 = 0;
                }
                break;
            case 4:
                if (D_8009C0FE != 2) {
                    player->unk4 = 5;
                    player->unk1 = 0;
                    player->unk5 = 0x40;
                    player->unk6 = 0;
                }
                break;
            default:
                player->unk4 = 5;
                player->unk1 = 0;
                player->unk5 = 0x40;
                player->unk6 = 0;
                break;
            }
            break;
        case 9:
            if (D_8009BCCA == 0) {
                if (*stage != 1) {
                    player->unk4 = 5;
                    player->unk1 = 0;
                    player->unk5 = 0x40;
                    player->unk6 = 0;
                }
            } else {
                player->unk4 = 5;
                player->unk1 = 0;
                player->unk5 = 0x40;
                player->unk6 = 0;
            }
            break;
        case 3:
            if (D_8009BCCA == 0 || D_8009BCCA == 4) {
                if (*stage != 9) {
                    player->unk4 = 5;
                    player->unk1 = 0;
                    player->unk5 = 0x40;
                    player->unk6 = 0;
                }
            } else {
                player->unk4 = 5;
                player->unk1 = 0;
                player->unk5 = 0x40;
                player->unk6 = 0;
            }
            break;
        case 4:
            if (!player->unkA2) {
                player->unk4 = 5;
                player->unk5 = 0x41;
                player->unk6 = 0;
            }
            break;
        default:
            switch (D_1F8001D4->unk4C) {
            case 1:
            case 2:
                player->unk4 = 5;
                player->unk1 = 0;
                player->unk5 = 0x41;
                player->unk6 = 0;
                break;
            case 4:
            case 5:
            case 6:
                player->unk4 = 4;
                player->unk1 = 0;
                player->unk5 = 7;
                break;
            }
            break;
        }
        break;
    case 2:
        if (func_80029CDC(obj)) obj->unk6++;
        break;
    case 3:
        if (D_8009BCA0.unk3D != 1) break;
        /* fall through */
    case 4:
        D_1F8001D4->unk4C = 7;
        D_1F8001D4->unk4E = 0;
        break;
    }
}

#undef AREA_RECORD

extern void func_800E7574(Obj *);
extern void func_800E79F8(Obj *);
extern void func_801156A8(Obj *);

/* Route objects in the first six areas to the active overlay. */
void func_8002D4C8(Obj *obj)
{
    switch (D_8009BCCA) {
    case 0:
        func_800E7574(obj);
        break;
    case 3:
        func_800E79F8(obj);
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        func_801156A8(obj);
        break;
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0/2 -> func_800E7E70, 1/3 -> func_80115234 (overlay code). */
void func_8002D534(void) {
    switch (D_8009BCCA) {
    case 0:
    case 2:
        func_800E7E70();
        break;
    case 1:
    case 3:
        func_80115234();
        break;
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0/2 -> func_800E7FE0, 1/3 -> func_801151F8 (overlay code). */
void func_8002D5AC(void) {
    switch (D_8009BCCA) {
    case 0:
    case 2:
        func_800E7FE0();
        break;
    case 1:
    case 3:
        func_801151F8();
        break;
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_800E80E0, else func_80115310 (overlay code). */
void func_8002D624(void) {
    if (D_8009BCCA == 0) {
        func_800E80E0();
    } else {
        func_80115310();
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_800E821C, else func_801152D8 (overlay code). */
void func_8002D660(void) {
    if (D_8009BCCA == 0) {
        func_800E821C();
    } else {
        func_801152D8();
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_800E8388, else func_8011546C (overlay code). */
void func_8002D69C(void) {
    if (D_8009BCCA == 0) {
        func_800E8388();
    } else {
        func_8011546C();
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 0 -> func_80115584, else func_80115628 (overlay code). */
void func_8002D6D8(void) {
    if (D_8009BCCA == 0) {
        func_80115584();
    } else {
        func_80115628();
    }
}

/* Dispatch on D_8009BCCA (probably current area/mode): 1 -> func_801151F8, 0/2 -> func_800E84BC (overlay code). */
void func_8002D714(void) {
    switch (D_8009BCCA) {
    case 1:
        func_801151F8();
        break;
    case 0:
    case 2:
        func_800E84BC();
        break;
    }
}

extern void (*D_8007C5F0[])(u8 *);
extern s32 D_1F800174, D_1F800178, D_1F80017C, D_1F800180, D_1F800184, D_1F8000E4;
#ifdef VERSION_JP
extern u8 D_1F8001AE, D_1F8003CC;
extern s32 D_1F800200;
#endif

/* Initialize the camera or run the stage callback and publish its coordinates. */
void func_8002D784(u8 *obj) {
    u16 flags;

    switch (obj[4]) {
    case 0:
        obj[0x3C] = 0;
        obj[0x3D] = 0;
        obj[0x3E] = 0;
        flags = D_800A53C6;
        obj[3] = 0;
        obj[0x70] = 0;
        obj[0x71] = 0;
        obj[0x72] = 0;
        obj[0x73] = 0;
        obj[0x6C] = 10;
        obj[0x6D] = 0;
        obj[0x6E] = 0;
        obj[0x6F] = 0;
        obj[0x74] = 0;
        obj[0x75] = 0;
        obj[0x76] = 0;
        obj[0x77] = 0;
        D_1F800286 = 0;
        *(u16 *)(obj + 0x58) = flags;
        obj[4]++;
        if (*(s32 *)&D_8009BCC8 == 6) {
            obj[4] = 2;
            SetGeomScreen(0x220);
            break;
        }
        if (*(s32 *)&D_8009BCC8 == 0x60009) {
            obj[4] = 2;
            D_8009D6DD = 0;
            D_8009D6DE = 0;
            D_8009D6DF = 0;
            D_8009E3ED = 0;
            D_8009E3EE = 0;
            D_8009E3EF = 0;
            break;
        }
        SetGeomScreen(0x220);
        break;
    case 1:
        D_8007C5F0[D_8009BCC8](obj);
        func_8002A0A0(obj);
        goto publish;
    case 2:
        D_8007C5F0[D_8009BCC8](obj);
    publish:
        D_1F800174 = *(s32 *)(obj + 8);
        D_1F800178 = *(s32 *)(obj + 12);
        D_1F80017C = *(s32 *)(obj + 16);
        D_1F800184 = D_1F8000E4 + D_1F800178;
        D_1F800180 = *(s32 *)(obj + 8);
        break;
#ifdef VERSION_JP
    case 3:
        switch (obj[5]) {
        case 0:
            D_800A5398.unk0 = 5;
            D_800A5398.unk4 = 5;
            D_800A5398.unk1 = 0;
            D_800A5398.unk5 = 0x40;
            obj[5]++;
            break;
        case 1:
            if (D_8009C9D8[0] & 0x10) {
                obj[5]++;
                D_1F8003CC = 2;
            }
            break;
        case 2:
            if (D_8009C9D8[1] & 0x20) {
                obj[5]++;
            }
            break;
        case 3:
            if (D_1F8001F4 == 0) {
                D_1F8003CC = 1;
                D_1F8001F8 = 0;
                D_1F800200 = 0x45;
                obj[5]++;
            }
            break;
        case 4:
            if (D_1F8001F4 == 0) {
                D_1F8003CC = 0;
                obj[5]++;
            }
            break;
        case 5:
            if (D_8009C9D8[0] & 0x10) {
                obj[5]++;
            }
            break;
        case 6:
            D_1F8003CC = 2;
            break;
        }
        D_1F800174 = *(s32 *)(obj + 8);
        D_1F800178 = *(s32 *)(obj + 12);
        D_1F80017C = *(s32 *)(obj + 16);
        D_1F800184 = D_1F8000E4 + D_1F800178;
        D_1F800180 = *(s32 *)(obj + 8);
        if (D_1F8001AE == 0) {
            obj[4] = 1;
            obj[5] = 0;
        }
        break;
#endif
    }
}


/* Scaled table lookup of D_800A38DC (8.8 fixed, wrapped by 360); result
   *567/4096, biased by -20 when positive, +20 otherwise. */
s32 func_8002D964(void) {
    s32 t = D_800A38DC;
    s32 v = D_8007D988[(t >> 8) / 360] * 567 >> 12;
    if (t > 0) {
        v -= 20;
    } else {
        v += 20;
    }
    return (s16)v;
}

/* Table lookup D_8007D988[(D_800A38DC >> 8) / 360] scaled by 1027/4096 (probably a sine/angle table). */
s32 func_8002D9D4(void) {
    return (D_8007D988[(D_800A38DC >> 8) / 360] * 1027) >> 12;
}

extern u8 D_800B00FB, D_800B00F9;
extern s32 D_1F800330;
extern void (*D_8007C640[])(u8 *, s32);

/* Run the stage callback when the area permits it and save the resulting flag. */
void func_8002DA2C(void)
{
    D_800B00FB = 0;
    switch (D_8009BCC8) {
    case 5:
    case 8:
    case 11:
    case 16:
    case 17:
    case 19:
        return;
    case 13:
        if (D_8009BCCA != 0) return;
        break;
    case 2:
        if (D_8009BCCA != 3) return;
        break;
    case 6:
        if (D_8009BCCA >= 2) return;
        break;
    case 9:
        if (D_8009BCCA != 0 && D_8009BCCA != 6) return;
        break;
    case 18:
        if (D_8009BCCA != 1) return;
        break;
    case 0:
    default:
        break;
    }
    D_8007C640[D_8009BCC8](D_800B00F8, D_1F800330);
    D_800B00F9 = D_8009C10A;
}

/* Empty stub. */
void func_8002DB34(void) {
}

/* Runs the update handler D_8007C68C[type] for each active entry of D_800B0B88 (45 entries of 0xD4 bytes), index kept in scratchpad D_1F800198. */
void func_8002DB3C(void) {
    u8 *p = D_800B0B88;
    void (**tbl)(u8 *) = D_8007C68C;
    for (D_1F800198 = 0; D_1F800198 < 0x2D; D_1F800198++, p += 0xD4) {
        if (p[0]) {
            tbl[p[2]](p);
        }
    }
}

/* Empty stub. */
void func_8002DBD0(void) {
}

typedef struct {
    u8 pad0[0xBC];
    u16 imageId, imageSlot;
    u16 secondId, secondSlot;
    s16 baseX, baseY;
    u16 targetX, targetY, unkCC;
    u16 flags, unkD0, sound;
} SpriteResources;

typedef union {
    Obj obj;
    PoolObj pool;
    SpriteResources res;
} SpriteObject;

void func_8002DEC4(Obj *obj);

/* Acquire sprite resources, update the object, then release its cell and pool slot. */
void func_8002DBD8(SpriteObject *sprite) {
    s32 state = sprite->obj.unk4;

    switch (state) {
    case 0: {
        s16 slot;
        s32 u, v, right, bottom;

        sprite->obj.unkA = 20;
        sprite->obj.unkA4 = 1;
        sprite->res.secondSlot = func_8001EA40(sprite->res.secondId);
#ifdef VERSION_EU
        if (sprite->obj.unk0 == 1) {
#endif
        slot = func_8001EA40(sprite->res.imageId);
        sprite->res.imageSlot = slot;
        u = D_800AFF18[slot].u << 2;
        v = D_800AFF18[slot].v << 8;
        right = u + D_800AFF18[slot].w;
        bottom = v + (D_800AFF18[slot].h << 8);
        sprite->obj.unk6E = u | v;
        sprite->obj.unk72 = v | right;
        sprite->obj.unk6C = u | bottom;
        sprite->obj.unk70 = right | bottom;
#ifdef VERSION_EU
        }
#endif
        sprite->obj.unk4++;
        break;
    }
    case 1:
        if (D_8009C10A != 1) {
            func_8002DEC4(&sprite->obj);
        }
#ifdef VERSION_EU
        if (sprite->obj.unk0 & 1) {
            sprite->obj.unk1 = 1;
            func_80018CC8(sprite);
        }
#else
        sprite->obj.unk1 = 1;
        func_80018CC8(sprite);
#endif
        break;
    case 2:
#ifdef VERSION_JP
        D_8009BC9B = 0;
        if (--D_800AFF18[*(u16 *)((u8 *)sprite + 0xBE)].unk2 == 0) {
            D_800AFF18[sprite->res.imageSlot].unk0 = -1;
        }
#elif defined(VERSION_EU)
        if (sprite->obj.unk0 == 1) {
            if (--D_800AFF18[sprite->res.imageSlot].unk2 == 0) {
                D_800AFF18[sprite->res.imageSlot].unk0 = -1;
            }
        }
#else
        if (--D_800AFF18[sprite->res.imageSlot].unk2 == 0) {
            D_800AFF18[sprite->res.imageSlot].unk0 = -1;
        }
#endif
#ifdef VERSION_JP
        if (sprite->res.flags) {
            if (sprite->res.sound) {
                func_8001E220(sprite->res.sound, 0, 3);
            }
            if (sprite->res.flags == 2) {
                return;
            }
            if (!sprite->res.unkD0 || sprite->res.flags == 3) {
                D_8009BCA7 = 0;
                D_8009BCAA = 0;
                if (!D_800A5398.unk9E || D_800A5398.unkAC < 2) {
                    D_800A5398.unk4 = 1;
                    D_800A5398.unk5 = 0;
                    D_800A5398.unk6 = 0;
                    D_800A5398.unk7 = 0;
                } else {
                    D_8009BCA6 = 0;
                }
            }
        }
#else
        if (D_8009C618 != 3) {
            if (sprite->res.flags & 0x7FFF) {
                if (sprite->res.sound) {
                    func_8001E220(sprite->res.sound, 0, 3);
                }
                if ((sprite->res.flags & 0x7FFF) == 2) {
                    return;
                }
                if (!sprite->res.unkD0 || (sprite->res.flags & 0x7FFF) == 3) {
                    D_8009BCA7 = 0;
                    D_8009BCAA = 0;
                    /* Reload the flags after clearing the two interaction bytes. */
                    if ((*(volatile u16 *)&sprite->res.flags & 0x7FFF) != 4 &&
                        (!D_800A5398.unk9E || D_800A5398.unkAC < 2)) {
                        D_800A5398.unk4 = 1;
                        D_800A5398.unk5 = 0;
                        D_800A5398.unk6 = 0;
                        D_800A5398.unk7 = 0;
                    } else {
                        D_8009BCA6 = 0;
                    }
                }
            }
            if ((sprite->res.flags & 0x8000) && (sprite->res.flags & 0x7FFF) != 2) {
                D_8009BC9B = 0;
            }
        }
#endif
        sprite->obj.unk4++;
        break;
    case 3:
        func_80018828(&sprite->pool);
        break;
    }
}

/* Advance the sprite through its launch, hover and exit phases. */
void func_8002DEC4(Obj *obj)
{
    s16 slot;
    s32 u, v, right, bottom;

    switch (obj->unk5) {
    case 0:
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk5++;
        break;
    case 1:
        if (--obj->unk20 == 0) {
#ifdef VERSION_EU
            if (obj->unk0 == 1) {
                /* Keep pos/distance in v0/v1 so the two divisions keep EU0 schedule. */
                register s32 pos __asm__("v0");
                register s32 distance __asm__("v1");
                pos = obj->x.h.i - 160;
                distance = ((SpriteResources *)obj)->baseX;
                distance -= pos;
                distance <<= 8;
                obj->unk80 = distance / 30;
                pos = obj->y.h.i + 120;
                distance = ((SpriteResources *)obj)->baseY;
                distance -= pos;
                distance <<= 8;
                obj->unk82 = distance / 30;
            } else {
                obj->unk80 = 0;
                obj->unk82 = 0;
            }
#else
            s32 pos;
            /* Without v1 GCC schedules the second distance before the first division. */
            register s32 distance __asm__("v1");
            s32 scaled;
            pos = obj->x.h.i - 160;
            distance = ((SpriteResources *)obj)->baseX - pos;
            scaled = distance << 8;
            obj->unk80 = scaled / 30;
            pos = obj->y.h.i + 120;
            distance = ((SpriteResources *)obj)->baseY - pos;
            scaled = distance << 8;
            obj->unk82 = scaled / 30;
#endif
            obj->unk7E = -0x800;
            obj->unk20 = 30;
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk30 += obj->unk80 << 8;
        obj->unk34 += obj->unk82 << 8;
        obj->unk34 += obj->unk7E << 8;
        obj->unk7E += 0x88;
        if (--obj->unk20 == 0) {
            if (obj->unk3 == 0) obj->unk20 = 180;
            else obj->unk20 = 90;
            obj->unkB4 = 0;
            obj->unkB6 = (func_80022570() & 3) + 3;
            obj->unkB8 = 0;
            obj->unkBA = (func_80022570() & 7) + 3;
            obj->unk5++;
        }
        break;
    case 3:
        if (obj->unk3 == 0) {
            obj->unk34 = (*(u16 *)&((SpriteResources *)obj)->baseY + func_8002293C(obj->unkB4, 4)) << 16;
        }
        obj->unk8C = func_8002293C(obj->unkB8, 128);
        obj->unkB4 += obj->unkB6;
        obj->unkB8 += obj->unkBA;
        obj->unkB4 &= 0xFF;
        obj->unkB8 &= 0xFF;
        if (--obj->unk20 == 0) {
            obj->unk8C = 0;
            if (obj->unk3 == 0) {
                obj->unk5++;
            } else {
                obj->unk20 = 1;
                obj->unk5 = 5;
            }
        }
        break;
    case 4:
        obj->unk30 += 8 << 16;
        if (obj->unk30 > 320 << 16) obj->unk4++;
        break;
    case 5:
        if (--obj->unk20 == 0) {
            obj->unk20 = 30;
            obj->unk84 = 0;
            obj->unk5++;
        }
        break;
    case 6:
#ifndef VERSION_JP
#ifdef VERSION_EU
        obj->unk30 += ((((SpriteResources *)obj)->targetX << 16) - obj->unk30) >> 2;
        obj->unk34 += ((((SpriteResources *)obj)->targetY << 16) - obj->unk34) >> 2;
#else
        obj->unk30 += ((((SpriteResources *)obj)->targetX << 16) - obj->unk30) >> 3;
        obj->unk34 += ((((SpriteResources *)obj)->targetY << 16) - obj->unk34) >> 3;
#endif
#endif
        obj->unk84 += 64;
        if (obj->unk84 >= 0x400) {
            if (((SpriteResources *)obj)->unkCC < 128) {
                obj->unk4++;
            } else {
                slot = ((SpriteResources *)obj)->secondSlot;
                u = D_800AFF18[slot].u << 2;
                v = D_800AFF18[slot].v << 8;
                right = u + D_800AFF18[slot].w;
                bottom = v + (D_800AFF18[slot].h << 8);
                obj->unk6E = u | v;
                obj->unk72 = v | right;
                obj->unk6C = u | bottom;
                obj->unk70 = right | bottom;
                obj->unk84 = 0xC00;
                obj->unk5++;
#ifdef VERSION_EU
                obj->unk0 = 1;
#endif
            }
        }
        break;
    case 7:
        obj->unk84 += 64;
        if (obj->unk84 == 0x1000) {
            obj->unk20 = (func_80022570() & 31) + 90;
            obj->unk5++;
        }
        /* fall through */
    case 8:
        if (--obj->unk20 == 0) {
            obj->unkB6 = (func_80022570() & 127) - 64;
            obj->unkBA = (func_80022570() & 127) - 64;
            obj->unkB8 = (func_80022570() & 127) - 64;
            obj->unk7E = func_80022570() & 19;
            obj->unk5++;
        }
        break;
    case 9:
        obj->unk84 = (obj->unk84 + obj->unkB6) & 0xFFF;
        obj->unk88 = (obj->unk88 + obj->unkBA) & 0xFFF;
        obj->unk8C = (obj->unk8C + (u16)obj->unkB8) & 0xFFF;
        obj->unk7E += 2;
        obj->unk34 += obj->unk7E << 12;
        if (obj->unk34 > 272 << 16) obj->unk4++;
        break;
    }
    obj->x.h.i = (obj->unk30 >> 16) + 160;
    obj->y.h.i = (obj->unk34 >> 16) - 120;
    obj->z.h.i = (obj->unk38 >> 16);
}

#ifndef VERSION_JP
/* Empty stub. */
void func_8002E3A8(void) {
}
#endif

/* If D_8009BCBC == 0, allocate an entry via func_800183E4 and init it as type 0xD with param a0 at +0xC. */
void func_8002E3B0(u8 a0) {
    u8 *e;
    if (D_8009BCBC == 0) {
        e = func_800183E4();
        if (e != NULL) {
            e[0] = 1;
            e[2] = 0xD;
            e[0xC] = a0;
        }
    }
}

#ifndef VERSION_JP
/* Spawns a type-0xD child object of `src` (one depth layer in front), copying its position and variant. */
void func_8002E404(u8 *src) {
    u8 *o = func_800183E4();
    if (o != NULL) {
        o[0] = 1;
        o[2] = 0xD;
        o[3] = 1;
        o[0xC] = src[2];
        o[0xF] = src[0xF] - 1;
        *(u8 **)(o + 0x90) = src;
        *(s16 *)(o + 0x12) = *(s16 *)(src + 0x12);
        *(s16 *)(o + 0x16) = *(s16 *)(src + 0x16);
        *(s16 *)(o + 0x1A) = *(s16 *)(src + 0x1A);
        *(s16 *)(o + 0xAC) = *(s16 *)(src + 0xAC);
    }
}
#endif

extern void *D_800123CC;
extern void **D_8007C838[];

/* Update a type-0x0D sprite relative to its parent or the camera.
   Unhandled placements retain the incoming offset registers. Scalar writes
   through byte offsets preserve the order of model and camera reads. */
void func_8002E494(Obj *obj, s32 dx, s32 dy)
{
    s32 state = obj->unk4;
    Obj *parent;

    switch (state) {
    case 0:
#ifndef VERSION_JP
        if (obj->unk3 != 0) {
            *(s16 *)((u8 *)obj + 0x1E) = 20;
            obj->unkD = 1;
            obj->unk8 = 0x7ED7;
            obj->unk2E = 0;
            *(void **)((u8 *)obj + 0x24) = D_800123CC;
            *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D8;
            obj->unk4++;
            *(s16 *)((u8 *)obj + 0x20) = 120;
            func_800229FC(obj);
        } else {
#endif
            D_8009BCBC = 1;
            *(s16 *)((u8 *)obj + 0x1E) = 21;
            obj->unkF = -9;
            /* Keep the separate clear before setting the facing bit. */
            *(volatile u16 *)&obj->unk2E = 0;
            obj->unk2E = 1;
            obj->unkD = 0;
            obj->unkA = 0;
            obj->unk4++;
            *(void **)((u8 *)obj + 0x24) = *D_8007C838[obj->unkC];
            *(s32 *)((u8 *)obj + 0x3C) = D_1F8002D8;
            *(s16 *)((u8 *)obj + 0x12) = D_1F80016A;
            *(s16 *)((u8 *)obj + 0x16) = D_1F80016E - 30;
            *(s16 *)((u8 *)obj + 0x1A) = D_1F800172;
            if (D_8009BCC8 == 2 && (D_8009BCCA == 0 || D_8009BCCA == 3)) {
                obj->unk82 = -0x3E0;
#ifndef VERSION_JP
                obj->unkF = -18;
#endif
            } else {
                obj->unk82 = -0x380;
#ifndef VERSION_JP
                obj->unkF = -9;
#endif
            }
            obj->unk20 = 120;
            obj->unk34 = 0;
            func_800229FC(obj);
            func_8001FFE8(26);
#ifndef VERSION_JP
        }
#endif
        break;
    case 1:
#ifndef VERSION_JP
        if (obj->unk3 != 0) {
            parent = obj->unk90;
            if (*(u16 *)&parent->unk4 == 2) {
                switch (obj->unkC) {
                case 0:
                    if (*(s16 *)&parent->unkAC != 15) obj->unk4 = 3;
                    dx = 0;
                    dy = -16;
                    break;
                case 2:
                    dx = 0;
                    dy = 0;
                    switch (parent->unk6) {
                    case 4:
                        dx = (parent->unk2E & 1) ? -12 : 12;
                        dy = -16;
                        break;
                    case 5:
                    case 6:
                    case 7:
                        dy = -38;
                        break;
                    default:
                        obj->unk4 = 3;
                        break;
                    }
                    break;
                case 8:
                    dx = 0;
                    dy = -32;
                    break;
                case 30:
                    dx = (parent->unk2E & 1) ? -12 : 12;
                    dy = -28;
                    break;
                case 19:
                    dx = 0;
                    dy = -16;
                    break;
                case 56:
                    switch (parent->unk6) {
                    case 3:
                    case 4:
                    case 5:
                        dx = (parent->unk2E & 1) ? -20 : 20;
                        dy = -16;
                        break;
                    case 6:
                        dx = (parent->unk2E & 1) ? -12 : 12;
                        dy = -24;
                        break;
                    default:
                        obj->unk4 = 3;
                        break;
                    }
                    break;
                }
                obj->unk40->h.i = parent->unk40->h.i + dx;
                *(s16 *)((u8 *)obj + 0x16) = parent->y.h.i + dy;
                *(s16 *)((u8 *)obj->unk44 + 2) = parent->unk44->h.i;
                if (!D_8009BCAA) func_80022A50(obj);
                if (obj->unk4 == 1) func_80022E44(obj);
            } else {
                obj->unk4 = 3;
            }
        } else {
#endif
            obj->unk1 = 1;
            func_80018C40(obj);
            switch (obj->unk5) {
            case 0:
                obj->unk82 += 32;
                if (obj->unk82 > 256) obj->unk5++;
                obj->unk34 += obj->unk82 << 8;
                break;
            case 1:
                if (--obj->unk20 == -1) obj->unk4++;
                break;
            }
            *(s16 *)((u8 *)obj + 0x12) = D_1F80016A;
            *(s32 *)((u8 *)obj + 0x14) = D_1F80016C + obj->unk34;
            *(s16 *)((u8 *)obj + 0x1A) = D_1F800172;
#ifndef VERSION_JP
        }
#endif
        break;
    case 2:
        D_8009BCBC = 0;
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_80012194[], *D_800123C8;
extern u8 D_8007C840[];

/* Animate the subtype, positioning subtype 2 beside the player. */
void func_8002E964(Obj *obj) {
    s32 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 21;
        if (obj->unk3 == 0 || obj->unk3 == 3) {
            obj->unk1E = 20;
        }
        obj->unkD = 0;
        obj->unkF = -30;
        obj->unkA = 0;
        obj->unk2E = 0;
        /* The scalar store keeps the model read after the animation write. */
        *(void **)((u8 *)obj + 0x24) = D_80012194[obj->unk3];
        obj->unk3C = D_1F8002D8;
        obj->unk4++;
        func_800229FC(obj);
        if (obj->unk3 == 2) {
#ifdef VERSION_JP
            func_8001FFE8(D_8007C840[2]);
#else
            obj->unkD = 0x80;
            obj->unk1E = 19;
            obj->unk24 = D_800123C8;
            func_8001FFE8(D_8007C840[obj->unk3]);
#endif
        }
        break;
    case 1:
        if (obj->unk3 == 2) {
            obj->unk1 = 1;
            func_80018C40(obj);
            offset = 14;
            if (D_800A53C6 & 1) {
                offset = -14;
            }
            /* Keep the player Y read after this X update. */
            *(s16 *)((u8 *)obj->unk40 + 2) = D_800A53D8[1] + offset;
#ifdef VERSION_JP
            obj->y.h.i = D_800A53AE;
#else
            obj->y.h.i = D_800A53AE - 14;
#endif
            if (func_80022A50(obj)) {
                obj->unk4++;
            }
        } else if (func_80022E44(obj)) {
            if (func_80022A50(obj)) {
                obj->unk4++;
            }
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Object init: set data pointer +0x24 to D_80014C94, call func_800229FC, set bytes 4/5/6 = 1/0/0. */
void func_8002EB3C(u8 *obj) {
    *(u8 **)(obj + 0x24) = D_80014C94;
    func_800229FC((Obj *)obj);
    obj[4] = 1;
    obj[5] = 0;
    obj[6] = 0;
}

/* Object init: set data pointer +0x24 to D_80014C8C, call func_800229FC, set bytes 4/5/6 = 1/1/0. */
void func_8002EB80(u8 *obj) {
    *(u8 **)(obj + 0x24) = D_80014C8C;
    func_800229FC((Obj *)obj);
    obj[4] = 1;
    obj[5] = 1;
    obj[6] = 0;
}
