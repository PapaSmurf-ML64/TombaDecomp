#include "common.h"
#include "agentS_obj.h"


extern Pair16 D_800771FC[];
extern void *D_80134024[];

/* Move the effect through three rising phases, resetting its scale at each transition. */
void func_80119B90(Obj *obj) {
    s16 speed;

    switch (obj->unk5) {
    case 0:
        obj->unk28 = D_800771FC;
        obj->unk82 = 256;
        obj->unk7E = 4;
        obj->unk64 = 0x1000;
        obj->unk20 = 32;
        obj->unk5++;
        /* fall through */
    case 1:
        func_80022618(obj, obj->unk2E);
        obj->y.w -= obj->unk82 * 256;
        obj->unk64 += 32;
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 2:
        obj->unk5++;
        obj->unk24 = D_80134024[1];
        obj->unk64 = 0x1000;
        obj->unk20 = 64;
        /* fall through */
    case 3:
        func_80022618(obj, obj->unk2E);
        obj->y.w -= obj->unk82 * 256;
        speed = obj->unk82;
        if (speed > 0x4000) {
            obj->unk82 = speed - obj->unk7E;
        }
        obj->unk64 += 32;
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 4:
        obj->unk28 = D_80077214;
        obj->unk5++;
        obj->unk24 = D_80134024[2];
        obj->unk64 = 0x1000;
        obj->unk20 = 160;
        /* fall through */
    case 5:
        func_80022618(obj, obj->unk2E);
        obj->y.w -= 0x4000;
        obj->unk64 += 32;
        if (--obj->unk20 == -1) {
            obj->unk4 = 3;
        }
        break;
    }
}

s32 func_8011DF28(Obj *obj);

/* Spawn the rising effect every 64 ticks or update and release an existing effect. */
void func_80119D8C(Obj *obj) {
    Obj *effect;
    u32 model;
    void *animation;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk3) {
        case 0:
            if (!(D_1F8001F8 & 63)) {
                effect = func_800183E4();
                if (effect != NULL) {
                    effect->unk0 = 1;
                    effect->unk2 = 0x2A;
                    effect->unk3 = 1;
                    effect->unkC = 0;
                    effect->unk2E = 1;
                    effect->unk1E = 8;
                    effect->unkD = 0x80;
                    model = D_1F8002D4[0];
                    animation = D_80134024[0];
                    effect->unkA = 1;
                    effect->unk3C = model;
                    effect->unk24 = animation;
                    effect->unk40->w = obj->unk40->w;
                    effect->y.w = obj->y.w + 0x100000;
                    effect->unk44->w = obj->unk44->w;
                }
            }
            break;
        case 1:
            obj->unk4++;
            obj->unk5 = 0;
            break;
        }
        break;
    case 1:
        func_8011DF28(obj);
        func_80119B90(obj);
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_80134030[];

/* Set up the effect, optionally play the area sound and delay its animation. */
void func_80119EF0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            obj->unk1E = 9;
            obj->unkD = 0x80;
            obj->unk3C = D_1F8002D4[0];
            obj->unk24 = D_80134030[obj->unk3];
            func_800229FC(obj);
            obj->unk20 = func_80022570() & 3;
            if ((obj->unk2E >> 1) & 1) {
                if (D_8009BCCA < 4) {
                    func_8001FFE8(0x7D);
                } else {
                    func_8001FFE8(0x85);
                }
            }
            break;
        case 1:
            if (--obj->unk20 == -1) {
                obj->unk4++;
                obj->unk5 = 0;
            }
            break;
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern void *D_801340D4;

/* Wait for progress or shrink the sprite until its timer expires. */
void func_8011A074(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        if (obj->unk3 == 0) {
            obj->unk1E = 1;
            obj->unkF = 2;
        } else {
            obj->unk1E = 17;
            obj->unkA = 1;
            obj->unk64 = 0x1400;
            obj->unkF = -12;
        }
        obj->unk20 = 2;
        obj->unkD = 0x80;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_801340D4;
        func_800229FC(obj);
        break;
    case 1:
        if (obj->unk3 == 0) {
            if (D_8009C263 >= 23) {
                obj->unk4++;
            }
        } else {
            obj->unk64 -= 24;
            if (--obj->unk22 == -1) {
                obj->unk4 = 3;
            }
        }
        if (func_80022E44(obj)) {
            func_80022B34(obj);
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

extern void *D_8013406C[];

/* Set the animation and refresh the timer for nonzero subtypes. */
void func_8011A1EC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s32 model;
        s32 subtype;

        obj->unk4 = state + 1;
        obj->unk1E = 9;
        obj->unkD = 0;
        model = D_1F8002C8[3];
        subtype = obj->unk3;
        obj->unk3C = model;
        if (subtype == 0) {
            obj->unk24 = D_8013406C[0];
        } else {
            obj->unk24 = D_8013406C[subtype];
        }
        break;
    }
    case 1:
        func_80022E44(obj);
        if (obj->unk3 != 0) {
            s32 substate = obj->unk5;

            if (substate != state && substate < 2 && substate == 0) {
                obj->unk20 = 26;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Test the camera range, choose a rotation phase and update the angle. */
s32 func_8011A2F8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
#ifdef VERSION_JP
        if ((u16)(obj->unk40->h.i - D_1F80016A + 32) < 65 &&
#else
        if ((u16)(obj->unk40->h.i - D_1F80016A + 48) < 73 &&
#endif
            (u16)(obj->y.h.i - D_1F80016E + 32) < 65) {
            if (D_800A543A == 1) {
                return 1;
            }
            if (D_800A543A == 2) {
                obj->unk7E = 0;
                obj->unk6++;
                return 2;
            }
            if (!D_8009BCA2 && D_8009C618 < 3) {
                obj->unk6 = 3;
                obj->unk7E = 0xA00;
                obj->unk88 += 0xA00;
                return 2;
            }
        }
        break;
    case 1:
        obj->unk88 = (obj->unk88 - 32) & 0xFFF;
        obj->unk7E = (obj->unk7E - 32) & 0xFFF;
        if (obj->unk7E <= 0xA00) {
            obj->unk6++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->unk88 = (obj->unk88 + 32) & 0xFFF;
        obj->unk7E = (obj->unk7E + 32) & 0xFFF;
        if (obj->unk7E == 0) {
            obj->unk6++;
        }
        break;
    case 4:
        if (D_8009BCA2) {
            obj->unk6 = 0;
        }
        break;
    }
    return 0;
}

/* Follow the parent state and rotate forward or back in 32-unit steps. */
void func_8011A488(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6 = obj->unk90->unk6;
        if (obj->unk6 == 3) {
            obj->unk7E = 0x600;
            obj->unk88 += 0x600;
        }
        break;
    case 1:
        obj->unk88 = (obj->unk88 + 32) & 0xFFF;
        obj->unk7E = (obj->unk7E + 32) & 0xFFF;
        if (obj->unk7E >= 0x600) {
            obj->unk6++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->unk88 = (obj->unk88 - 32) & 0xFFF;
        obj->unk7E = (obj->unk7E - 32) & 0xFFF;
        if (obj->unk7E == 0) {
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk6 = obj->unk90->unk6;
        break;
    }
}

/* Use the subtype-specific trigger range and slide 32 units in either direction. */
s32 func_8011A568(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk3 == 12) {
#ifdef VERSION_JP
            if ((u16)(obj->unk40->h.i - D_1F80016A + 64) >= 129 ||
#else
            if ((u16)(obj->unk40->h.i - D_1F80016A + 64) >= 97 ||
#endif
                (u16)(obj->y.h.i - D_1F80016E + 48) >= 97) {
                return 0;
            }
#ifdef VERSION_JP
        } else if ((u16)(obj->unk40->h.i - D_1F80016A + 32) >= 65 ||
#else
        } else if ((u16)(obj->unk40->h.i - D_1F80016A + 48) >= 73 ||
#endif
                   (u16)(obj->y.h.i - D_1F80016E + 32) >= 65) {
            return 0;
        }
        if (D_800A543A == 1) {
            return 1;
        }
        if (D_800A543A == 2) {
            obj->unk30 = 0;
            obj->unk6++;
            return 2;
        }
        if (!D_8009BCA2 && D_8009C618 < 3) {
            obj->unk6 = 3;
            obj->unk30 = 0;
            obj->unk40->h.i -= 32;
            return 2;
        }
        break;
    case 1:
        obj->unk40->w -= 0x18000;
        obj->unk30 -= 0x18000;
        if ((obj->unk30 >> 16) <= -32) {
            obj->unk6++;
        }
        break;
    case 2:
        break;
    case 3:
        obj->unk40->w += 0x18000;
        obj->unk30 += 0x18000;
        if ((obj->unk30 >> 16) >= 32) {
            obj->unk6++;
        }
        break;
    case 4:
        if (D_8009BCA2) {
            obj->unk6 = 0;
        }
        break;
    }
    return 0;
}

extern u8 D_800A38BD;

/* Move along the second axis, wait and return when the subtype trigger is active. */
void func_8011A788(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk3 == 23) {
            if (D_800A38BD == 6 || D_800A38BD == 13) {
                obj->unk38 = 0;
                obj->unk5++;
            }
        } else if (D_800A38BD == 9 || D_800A38BD == 10) {
            obj->unk38 = 0;
            obj->unk5++;
        }
        break;
    case 1:
        switch (obj->unkC) {
        case 0:
            obj->unk44->h.i--;
            if (++obj->unk38 >= 30) {
                obj->unk20 = 30;
                obj->unk5++;
            }
            break;
        case 1:
            obj->unk44->h.i--;
            if (++obj->unk38 >= 20) {
                obj->unk20 = 40;
                obj->unk5++;
            }
            break;
        case 2:
            obj->unk44->h.i--;
            if (++obj->unk38 >= 10) {
                obj->unk20 = 50;
                obj->unk5++;
            }
            break;
        case 6:
            obj->unk44->h.i++;
            if (++obj->unk38 >= 10) {
                obj->unk20 = 50;
                obj->unk5++;
            }
            break;
        case 5:
            obj->unk44->h.i++;
            if (++obj->unk38 >= 20) {
                obj->unk20 = 40;
                obj->unk5++;
            }
            break;
        case 4:
            obj->unk44->h.i++;
            if (++obj->unk38 >= 30) {
                obj->unk20 = 30;
                obj->unk5++;
            }
            break;
        case 3:
        case 7:
            break;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
#ifdef VERSION_JP
            obj->unk38 = 0;
#endif
            obj->unk5++;
        }
        break;
    case 3:
        switch (obj->unkC) {
        case 2:
            obj->unk44->h.i++;
#ifdef VERSION_JP
            if (++obj->unk38 >= 10) {
#else
            if (--obj->unk38 <= 0) {
#endif
                obj->unk5++;
            }
            break;
        case 1:
            obj->unk44->h.i++;
#ifdef VERSION_JP
            if (++obj->unk38 >= 20) {
#else
            if (--obj->unk38 <= 0) {
#endif
                obj->unk5++;
            }
            break;
        case 0:
            obj->unk44->h.i++;
#ifdef VERSION_JP
            if (++obj->unk38 >= 30) {
#else
            if (--obj->unk38 <= 0) {
#endif
                obj->unk5++;
            }
            break;
#ifdef VERSION_JP
        case 4:
            obj->unk44->h.i--;
            if (++obj->unk38 >= 30) {
                obj->unk5++;
            }
            break;
        case 5:
            obj->unk44->h.i--;
            if (++obj->unk38 >= 20) {
                obj->unk5++;
            }
            break;
        case 6:
            obj->unk44->h.i--;
            if (++obj->unk38 >= 10) {
                obj->unk5++;
            }
            break;
#else
        case 4:
        case 5:
        case 6:
            obj->unk44->h.i--;
            if (--obj->unk38 <= 0) {
                obj->unk5++;
            }
            break;
#endif
        case 3:
        case 7:
            break;
        }
        break;
    case 4:
#ifdef VERSION_JP
        obj->unk20 = 120;
        obj->unk5++;
#else
        if (obj->unk3 == 23) {
            if (D_800A38BD != 6 && D_800A38BD != 13) {
                obj->unk5 = 0;
            }
        } else if (D_800A38BD != 9 && D_800A38BD != 10) {
            obj->unk5 = 0;
        }
#endif
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk5 = 0;
        }
        break;
    }
}

extern u8 D_8009C136;

/* Update paired objects, play contact sounds and hold control during timed events. */
void func_8011AB14(Obj *obj) {
    u8 state = obj->unk4;
    s32 contact;
    s16 *z;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk8C = 0;
        switch (obj->unk2E) {
        case 0:
            obj->unk88 = 0;
            break;
        case 1:
            obj->unk88 = 1024;
            break;
        case 2:
            obj->unk88 = 2048;
            break;
        }
#ifdef VERSION_JP
        if ((u32)(obj->unk3 - 22) < 2) {
            obj->unkF = -2;
        } else {
            obj->unkF = 4;
        }
        break;
    case 1:
        if (obj->unk3 < 22) {
            func_8011DCE0(obj);
        } else {
            obj->unk1 = 1;
            func_80018C8C(obj);
        }
        switch (obj->unk3) {
        case 4:
            if (!(D_1F8001C8 & 1)) {
                contact = func_8011A2F8(obj);
                if (contact == 1 && D_1F800172 == 900) {
                    if (D_8009C442) {
                        func_8001E31C(51, 0);
                    } else {
                        func_8001E220(51, 0, 0);
                        obj->unk6 = 0;
                    }
                } else if (contact == 2) {
                    func_8001FFE8(126);
                }
            }
            break;
        case 2:
        case 6:
        case 14:
        case 16:
        case 18:
        case 20:
            if (func_8011A2F8(obj) == 2) {
                func_8001FFE8(126);
            }
            break;
        case 3:
        case 5:
        case 7:
        case 15:
        case 17:
        case 19:
        case 21:
            func_8011A488(obj);
            break;
        case 0:
            if (!(D_1F8001C8 & 1) && *(z = &D_1F800172) < 900) {
                contact = func_8011A568(obj);
                if (contact == 1 && *z == 810) {
                    if (D_800A5443 == 1) {
                        func_8001E31C(41, 0);
                    } else {
                        func_8001E220(41, 0, 0);
                        obj->unk6 = 0;
                    }
                } else if (contact == 2) {
                    func_8001FFE8(128);
                }
            }
            break;
        case 10:
            if (D_1F8001C8 & 1) {
                contact = func_8011A568(obj);
                if (contact == 1 && D_1F800172 == 1350) {
                    if (D_800A5443 == 2) {
                        func_8001E31C(42, 0);
                    } else {
                        func_8001E220(42, 0, 0);
                        obj->unk6 = 0;
                    }
                } else if (contact == 2) {
                    func_8001FFE8(129);
                }
            }
            break;
        case 8:
            if (!(D_1F8001C8 & 1)) {
                contact = func_8011A568(obj);
                if (contact == 1 && D_1F800172 == 450) {
                    if (D_8009C441) {
                        func_8001E31C(55, 0);
                    } else {
                        func_8001E220(55, 0, 0);
                        obj->unk6 = 0;
                    }
                } else if (contact == 2) {
                    func_8001FFE8(127);
                }
            }
            break;
        case 12:
            if (!(D_1F8001C8 & 1) && func_8011A568(obj) == 2) {
                func_8001FFE8(127);
            }
            break;
        case 1:
        case 9:
        case 11:
        case 13:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                obj->unk30 = 0;
                if (obj->unk6 == 3) {
                    obj->unk30 = 0;
                    obj->unk40->h.i += 32;
                }
                break;
            case 1:
                obj->unk40->w += 0x18000;
                obj->unk30 += 0x18000;
                if ((obj->unk30 >> 16) >= 32) {
                    obj->unk6++;
                }
                break;
            case 2:
                break;
            case 3:
                obj->unk40->w -= 0x18000;
                obj->unk30 -= 0x18000;
                if ((obj->unk30 >> 16) <= -32) {
                    obj->unk6++;
                }
                break;
            case 4:
                obj->unk6 = obj->unk90->unk6;
                break;
            }
            break;
        case 22:
        case 23:
            func_8011A788(obj);
            break;
        }
        break;
#else
        if ((u32)(obj->unk3 - 22) < 2) {
            obj->unkF = -2;
        } else {
            obj->unkF = 4;
        }
        obj->unk6B = 0;
        break;
    case 1:
        obj->unk1 = 1;
        func_80018C8C(obj);
        switch (obj->unk3) {
        case 4:
            if (!(D_1F8001C8 & 1)) {
                contact = func_8011A2F8(obj);
                if (D_8009C442) {
                    if (contact != 2) {
                        break;
                    }
                    if (D_1F800172 == 900) {
                        if (D_8009C13F == 255) {
                            obj->unk6B = 1;
                        } else {
                            obj->unk7 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 51;
                        }
                    }
                } else if (contact == 1 && D_1F800172 == 900) {
                    obj->unk6 = 0;
                    if (!D_8009C13F) {
                        obj->unk7 = 1;
                        *(s16 *)((u8 *)obj + 0xAC) = 51;
                    }
                }
                if (contact == 2 && obj->unk6B == 1) {
                    func_8001FFE8(126);
                }
            }
            break;
        case 2:
        case 6:
        case 14:
        case 16:
        case 18:
            if (func_8011A2F8(obj) == 2) {
                func_8001FFE8(126);
            }
            break;
        case 20:
            if (D_8009BCCA == 2 && func_8011A2F8(obj) == 2) {
                func_8001FFE8(126);
            }
            break;
        case 3:
        case 5:
        case 7:
        case 15:
        case 17:
        case 19:
        case 21:
            func_8011A488(obj);
            break;
        case 0:
            if (!(D_1F8001C8 & 1) && *(z = &D_1F800172) < 900) {
                contact = func_8011A568(obj);
                if (contact == 1 && *z == 810) {
                    if (D_800A5443 == 1) {
                        if (D_8009C135 != 255) {
                            obj->unk7 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 41;
                        }
                    } else {
                        obj->unk6 = 0;
                        if (!D_8009C135) {
                            obj->unk7 = 1;
                            *(s16 *)((u8 *)obj + 0xAC) = 41;
                        }
                    }
                } else if (contact == 2) {
                    func_8001FFE8(128);
                }
            }
            break;
        case 10:
            if (D_1F8001C8 & 1) {
                contact = func_8011A568(obj);
                if (contact == 1 && D_1F800172 == 1350) {
                    if (D_800A5443 == 2) {
                        if (D_8009C136 != 255) {
                            obj->unk7 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 42;
                        }
                    } else {
                        obj->unk6 = 0;
                        if (!D_8009C136) {
                            obj->unk7 = 1;
                            *(s16 *)((u8 *)obj + 0xAC) = 42;
                        }
                    }
                } else if (contact == 2) {
                    func_8001FFE8(129);
                }
            }
            break;
        case 8:
            if (!(D_1F8001C8 & 1)) {
                contact = func_8011A568(obj);
                if (D_8009C441) {
                    if (contact != 2) {
                        break;
                    }
                    if (D_1F800172 == 450) {
                        if (D_8009C143 == 255) {
                            obj->unk6B = 1;
                        } else {
                            obj->unk7 = 4;
                            *(s16 *)((u8 *)obj + 0xAC) = 55;
                        }
                    }
                } else if (contact == 1 && D_1F800172 == 450) {
                    obj->unk6 = 0;
                    if (!D_8009C143) {
                        obj->unk7 = 1;
                        *(s16 *)((u8 *)obj + 0xAC) = 55;
                    }
                }
                if (contact == 2 && obj->unk6B == 1) {
                    func_8001FFE8(127);
                }
            }
            break;
        case 12:
            if (!(D_1F8001C8 & 1) && func_8011A568(obj) == 2) {
                func_8001FFE8(127);
            }
            break;
        case 1:
        case 9:
        case 11:
        case 13:
            switch (obj->unk6) {
            case 0:
                obj->unk6 = obj->unk90->unk6;
                obj->unk30 = 0;
                if (obj->unk6 == 3) {
                    obj->unk30 = 0;
                    obj->unk40->h.i += 32;
                }
                break;
            case 1:
                obj->unk40->w += 0x18000;
                obj->unk30 += 0x18000;
                if ((obj->unk30 >> 16) >= 32) {
                    obj->unk6++;
                }
                break;
            case 2:
                break;
            case 3:
                obj->unk40->w -= 0x18000;
                obj->unk30 -= 0x18000;
                if ((obj->unk30 >> 16) <= -32) {
                    obj->unk6++;
                }
                break;
            case 4:
                obj->unk6 = obj->unk90->unk6;
                break;
            }
            break;
        case 22:
        case 23:
            func_8011A788(obj);
            break;
        }
        switch (obj->unk7) {
        case 0:
            break;
        case 1:
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
            obj->unk20 = 300;
            obj->unk7++;
            func_8001E220(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
            break;
        case 3:
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
            obj->unk7 = 0;
            break;
        case 4:
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
            obj->unk20 = 300;
            obj->unk7++;
            func_8001E31C(*(s16 *)((u8 *)obj + 0xAC), 0);
            break;
        case 2:
        case 5:
            if (--obj->unk20 == -1) {
                obj->unk7++;
            }
            break;
        case 6:
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA6 = 0;
            obj->unk7 = 0;
            obj->unk6B = 1;
            break;
        }
        break;
#endif
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern u8 D_8009C3F9;

/* Spawn a type 0x3C child and advance D_800A38E6 by 320, or shrink the active child. */
void func_8011B260(Obj *obj) {
    u8 state = obj->unk4;
    /* Separate pointers keep the two updates in their original branches. */
    s16 *limit, *nextLimit;
    Obj *child;

    switch (state) {
    case 0:
        if (D_8009C3F9) {
            if (obj->unk3 == 1) {
                obj->unk4 = 3;
            } else {
                limit = &D_800A38E6;
                *limit += 320;
                obj->unk4 = 3;
            }
            break;
        }
        obj->unk4++;
        if (obj->unk3 == 1) {
            obj->unk0 = 2;
        } else {
            obj->unk6C = 2;
            obj->unk6E = 32;
            obj->unk70 = 130;
            obj->unk72 = 160;
            *(s32 *)((u8 *)obj + 0xA0) = 0;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk3 == 1) {
            switch (obj->unk5) {
            case 0:
                if (D_8009C3F9 == 1) {
                    obj->unk5++;
                }
                break;
            case 1:
                if (obj->unkC == 1) {
                    obj->unk4 = 3;
                } else {
                    obj->unk5++;
                    obj->unkA = 19;
                    obj->unk74 = 4096;
                    obj->unk76 = 4096;
                    obj->unk78 = 4096;
                    obj->unk20 = 120;
                }
                break;
            case 2:
                obj->unk74 -= 16;
                obj->unk76 -= 16;
                obj->unk78 -= 16;
                if (--obj->unk20 == -1) {
                    obj->unk4 = 3;
                }
                break;
            }
        }
        break;
    case 2:
        if (!obj->unk3) {
            child = func_800183E4();
            if (child != NULL) {
                child->unk0 = 1;
                child->unk2 = 0x3C;
                child->unk3 = 1;
                child->unk40->w = (obj->unk40->h.i - 8) * 65536;
                child->y.w = (obj->y.h.i + 16) * 65536;
                child->unk44->w = obj->unk44->h.i * 65536;
                child->unk22 = 140;
            }
            nextLimit = &D_800A38E6;
            *nextLimit += 320;
            D_8009C3F9 = 1;
            obj->unk4 = 3;
        }
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern Pair16 D_8012FF7C[];

/* Move between two endpoints on contact and restart after the camera passes. */
void func_8011B508(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        /* Keep the camera comparison after all initialization stores. */
        do {
            obj->unk0 = 1;
            obj->unk6C = 39;
            obj->unk6E = 78;
            obj->unk70 = 8;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            obj->unk72 = 16;
            obj->unk69 = 0;
            obj->unk6A = 0;
        } while (0);
        if (D_1F80016A > obj->x.h.i) {
            obj->unk2E = 1;
            obj->x.w = D_8012FF7C[1].unk0 * 65536;
            obj->y.w = D_8012FF7C[obj->unk2E].unk2 * 65536;
        } else {
            obj->unk2E = 0;
        }
        obj->unk4++;
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (obj->unk69) {
                obj->unk20 = 8;
                obj->unk6A = 0;
                obj->unk5++;
                obj->unkA7 = func_8001FFE8(0x83);
            }
            break;
        case 1:
            if (--obj->unk20 == -1) {
                if (!obj->unk2E) {
                    obj->unk82 = 128;
                    obj->unk80 = 128;
                    obj->unk5 = 2;
                } else {
                    obj->unk82 = -128;
                    obj->unk80 = -128;
                    obj->unk5 = 3;
                }
                obj->unk6 = 0;
                func_80022874(obj);
            }
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                if (obj->x.h.i >= D_8012FF7C[1].unk0) {
                    obj->unk82 = 0;
                    obj->unk80 = 0;
                    obj->unk2E = 1;
                    obj->x.w = D_8012FF7C[1].unk0 * 65536;
                    /* Byte offsets keep the endpoint base first in both Y lookups. */
                    obj->y.w = *(s16 *)((u32)D_8012FF7C + obj->unk2E * 4 + 2) * 65536;
                    obj->unk6++;
                    obj->unk6A = 1;
                    func_8002059C(obj->unkA7);
                    func_8001FFE8(0x84);
                }
                func_80022874(obj);
                break;
            case 1:
                if (obj->x.h.i + obj->unk6C + 16 < D_1F80016A) {
                    obj->unk5 = 0;
                }
                break;
            }
            break;
        case 3:
            switch (obj->unk6) {
            case 0:
                if (obj->x.h.i <= D_8012FF7C[0].unk0) {
                    obj->unk2E = 0;
                    obj->unk82 = 0;
                    obj->unk80 = 0;
                    obj->x.h.i = D_8012FF7C[0].unk0;
                    obj->y.h.i = *(s16 *)((u32)D_8012FF7C + obj->unk2E * 4 + 2);
                    obj->unk6++;
                    obj->unk6A = 1;
                    func_8002059C(obj->unkA7);
                    func_8001FFE8(0x84);
                }
                func_80022874(obj);
                break;
            case 1:
                if (D_1F80016A < obj->x.h.i - (obj->unk6C + 16)) {
                    obj->unk5 = 0;
                }
                break;
            }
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

/* Set subtype bounds and restore one health point every 60 ticks of contact. */
void func_8011B890(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        if (!obj->unk3) {
            obj->unk6C = 48;
            obj->unk6E = 92;
            obj->unk70 = 32;
            obj->unk72 = 52;
        } else {
            obj->unk6C = 8;
            obj->unk6E = 16;
            obj->unk70 = 32;
            obj->unk72 = 64;
            *(s32 *)((u8 *)obj + 0xA0) = 0;
        }
        obj->unk69 = 0;
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unk3) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk69) {
                    obj->unk5++;
                    obj->unk69 = 0;
                    obj->unk20 = 0;
                }
                break;
            case 1:
                if (!obj->unk69) {
                    obj->unk5 = 0;
                }
                if (++obj->unk20 >= 60) {
                    s16 *health = &D_800A5430;
                    /* Reset the timer before reading health. */
                    *(s16 *)((u8 *)obj + 0x20) = 0;
                    if (*health < D_8009BCD9) {
                        func_8001FFE8(9);
                        (*health)++;
                        D_800A5432 = *health;
                        D_8009BCD8 = *health;
                    }
                }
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

/* Set the initial rotation and gate drawing by subtype, area and camera position. */
void func_8011BA58(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        switch (obj->unk3) {
        case 0:
            break;
        case 1:
            obj->unk84 = 0;
            obj->unk88 = 0xC00;
            obj->unk8C = 0;
            break;
        case 2:
            obj->unk84 = 0;
            obj->unk88 = 0x800;
            obj->unk8C = 0;
            break;
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
#ifndef VERSION_JP
            if (!D_8009C10A && D_8009BCCA == 1) {
                break;
            }
#endif
            if (D_1F800172 == 810 && D_1F80016A < 146) {
                D_800A53D8[1] = 146;
            }
            goto draw;
        case 1:
            if (D_8009BCCA == 2 && D_1F800176 < 1110) {
                break;
            }
            /* fall through */
        case 2:
        draw:
            obj->unk1 = 1;
            func_80018C8C(obj);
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

extern void *D_8013408C;

/* Initialize the object, run its update, advance its state, or release it. */
void func_8011BBE0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        volatile Obj *init = obj;
        s16 inset = 8;
        void *animation;
        s32 model;

        init->unk4 = state + 1;
        init->unkD = 0;
        animation = D_8013408C;
        init->unk1E = inset;
        init->unk2E = 1;
        init->unk24 = animation;
        model = D_1F8002C8[3];
        init->unk6C = 4;
        init->unk70 = 0xA0;
        init->unk6E = inset;
        init->unk72 = 0xC4;
        obj->unk3C = model;
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022C08(obj, 0x60);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Test the player's overlap with the object when contact is enabled. */
s32 func_8011BCBC(Obj *obj) {
    if (!D_8009BCA2) {
        goto miss;
    }
    if (D_8009BCA7 | D_8009BCA8) {
        return 0;
    }
    if (D_800A5398.unk0 == 2) {
        return 0;
    }
    if ((u16)(D_800A53DC[1] - obj->unk44->h.i + 45) > 90) {
        return 0;
    }
    if ((u16)(D_800A53D8[1] - obj->unk40->h.i + (obj->unk6C + D_800A5404)) >
        obj->unk6E + D_800A5406) {
    miss:
        return 0;
    }
    return (u16)(D_800A53AE - obj->y.h.i + (D_800A5408 + obj->unk70)) <= D_800A540A + obj->unk72;
}

extern u8 D_8009BCA6, D_8009C279;

/* Run the timed transition and activate two linked objects at full scale. */
void func_8011BDD0(Obj *obj) {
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
            D_8009C279 = 1;
        }
        break;
    }
}

/* On player contact, start the transition and expand until the task can change. */
void func_8011BF60(Obj *obj) {
    s32 x, y;
    /* Write the task state before the color bytes. */
    volatile STask *task;

    switch (obj->unk6) {
    case 0:
        if (obj->unk1 && func_8011BCBC(obj)) {
            obj->unk6++;
            D_800A5398.unk0 = 2;
            D_8009BCA7 = 1;
            D_8009BCA6 = 1;
            D_8009BCAA = 1;
            D_800A38BB = 3;
            D_800A38D0 = 0;
            /* Read positions after the flags, as in func_8011BDD0. */
            x = (*(Fix32 *volatile *)&obj->unk40)->w;
            y = *(volatile s32 *)&obj->y.w;
            D_1F800190 = y;
            D_1F80018C = x;
            obj->unk20 = 10;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            D_800A5398.unk0 = 5;
            D_800A539C = 5;
            D_8009BCA6 = 0;
            D_800A5399 = 0;
            D_800A539D = 64;
            obj->unk20 = 20;
            obj->unk6++;
            D_8009C0FC = 14;
            D_8009C0FE = 3;
            D_8009C108 = 0;
        }
        break;
    case 2:
        if (!obj->unk20) {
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
            task = D_1F8001D4;
            task->unk4C = 7;
            task->unk4E = 0;
            D_8009D6DD = 255;
            D_8009D6DE = 255;
            D_8009D6DF = 255;
            D_8009E3ED = 255;
            D_8009E3EE = 255;
            D_8009E3EF = 255;
        }
        break;
    }
}

typedef struct {
    s16 x, y, width, height;
} X04ImageRect;

extern u8 D_8009C434, D_8012FF84[];
extern s16 D_8012FFC4[];

/* Run the transition on the parent and rotate its two children in opposite directions. */
void func_8011C210(Obj *obj) {
    X04ImageRect rect;
    Obj *parent;
    s32 dx, dy;
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (!D_8009C434 || (D_8009C62B & 4)) {
            obj->unk4 = 3;
            break;
        }
        obj->unk4++;
        obj->unkA = 19;
        obj->unk6A = 0;
        obj->unk0 = 2;
        if (!obj->unkC) {
            rect.x = 128;
            rect.y = 510;
            rect.width = 16;
            rect.height = 2;
            LoadImage(&rect, D_8012FF84);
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
        /* Finish setting the initial rotation before reading progress. */
        do {
            obj->unk84 = 0;
            obj->unk88 = D_8012FFC4[obj->unkC];
            obj->unk8C = 0;
        } while (0);
        if (!D_8009C279) {
            obj->unk5 = 0;
            obj->unk78 = obj->unk76 = obj->unk74 = 2048;
        } else {
            if (!obj->unkC) {
                obj->unk5 = 2;
                obj->unk0 = 1;
            } else {
                obj->unk5 = 1;
                obj->unk0 = 2;
            }
            obj->unk78 = obj->unk76 = obj->unk74 = 4096;
        }
        break;
    case 1:
        if (obj->unkC) {
            parent = obj->unk90;
            if (!parent->unk1) {
                break;
            }
            obj->unk74 = parent->unk74;
            obj->unk76 = parent->unk76;
            obj->unk78 = parent->unk78;
            dx = (obj->unk30 >> 16) * obj->unk74 * 16;
            dy = (obj->unk34 >> 16) * obj->unk74 * 16;
            obj->unk40->w = parent->unk40->w + dx;
            obj->y.w = parent->y.w + dy;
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
                    obj->unk88 -= 32;
                    if (obj->unk88 < -1592) {
                        obj->unk88 = -1592;
                        obj->unk5++;
                    }
                } else {
                    obj->unk88 += 32;
                    if (obj->unk88 > 1592) {
                        obj->unk88 = 1592;
                        obj->unk5++;
                    }
                }
                break;
            case 2:
                obj->unk0 = 1;
                break;
            }
        } else {
            func_80022E44(obj);
            switch (obj->unk5) {
            case 0: {
                s32 near;

                if (!D_8009BCA2) {
                    near = 0;
                } else if ((u16)(obj->unk40->h.i - D_1F800176) > 300) {
                    near = 0;
                } else {
                    near = (u16)(D_1F800186 - (obj->y.h.i + 16)) <= 200;
                }
                if (near) {
                    obj->unk5++;
                }
                break;
            }
            case 1:
                func_8011BDD0(obj);
                break;
            case 2:
                func_8011BF60(obj);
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

/* Clamp the player near the object until contact, then slide right and delay release. */
void func_8011C608(Obj *obj) {
    Obj *player = &D_800A5398;
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        /* Group the stores before reading the game state. */
        do {
            obj->unk4++;
            obj->unk6C = 24;
            obj->unk6E = 48;
            obj->unk70 = 8;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk72 = 16;
            obj->unk69 = 0;
            obj->unk80 = 0;
        } while (0);
        if (D_8009BCEA != 11) {
            obj->unk4 = 3;
        }
#ifndef VERSION_JP
        else {
            D_8009BCA7 = 1;
        }
#endif
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (obj->unk69 && D_8009BCA2 == 1) {
                obj->unk5++;
                obj->unk80 = 512;
#ifdef VERSION_JP
                D_8009BCA7 = 1;
#endif
            }
            if (player->unk40->h.i < obj->unk40->h.i - 8) {
                player->unk40->h.i = obj->unk40->h.i - 8;
            }
            if (player->y.h.i > obj->y.h.i - 4) {
                player->y.h.i = obj->y.h.i - 4;
            }
            break;
        case 1:
            obj->unk80 -= 8;
            if (obj->unk80 < 128) {
                obj->unk80 = 128;
            }
            obj->unk40->w += obj->unk80 * 256;
            if (obj->unk40->h.i > 176) {
#ifdef VERSION_JP
                obj->unk5++;
                D_800A539C = 1;
                D_8009BCA7 = 0;
                D_800A539D = 18;
                D_800A539E = 0;
#else
                obj->unk20 = 90;
                obj->unk5++;
                D_800A539C = 1;
                D_800A539D = 18;
                D_800A539E = 0;
#endif
            }
            break;
        case 2:
#ifndef VERSION_JP
            if (--obj->unk20 == -1) {
                obj->unk5++;
                D_8009BCA7 = 0;
            }
#endif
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

extern void *D_8013405C[];
void func_8011CB48(Obj *obj);

/* Cycle the sprite's image and draw it at a wrapped, camera-relative position. */
void func_8011C894(Obj *obj) {
    u8 state = obj->unk4;
    s16 x, y;

    switch (state) {
    case 0:
        obj->unk1E = 10;
        obj->unkD = 0;
#ifdef VERSION_EU
        obj->y.h.i += 64;
#endif
        obj->unk24 = D_8013405C[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        obj->unk30 = obj->x.h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk6B = 0;
        obj->unk2E = 0;
        obj->unk20 = 232;
        obj->unk22 = 60;
        obj->unk4++;
        break;
    case 1:
        if (!(D_8009C62B & 8) && obj->unk3) {
            func_8011CB48(obj);
            switch (obj->unk5) {
            case 0:
                if (!D_8009BCA0.unk3D) {
                    D_8009BCA0.unk4 = 1;
                    obj->unk2C = 380;
                    obj->unk2E = 128;
                    obj->unk5++;
                }
                break;
            case 1:
                func_8004FB54((s16)obj->unk2E);
                obj->unk2E = (obj->unk2E - 16) & 255;
                if (!obj->unk2E) {
                    func_8001FFE8(0x82);
                    obj->unk2C = 380;
                    obj->unk5++;
                }
                if (D_8009BCA0.unk3D == 3) {
                    obj->unk5 = 3;
                }
                break;
            case 2:
                if (!obj->unk2C--) {
                    obj->unk2E = 128;
                    obj->unk5--;
                }
                if (D_8009BCA0.unk3D == 3) {
                    obj->unk5 = 3;
                }
                break;
            }
        }
        x = (u16)(obj->unk30 - D_1F800176 + (D_800A38DC >> 8) * 16) >> 2 & 511;
        if (x >= 384 && x <= 448) {
            break;
        }
        if (x > 448) {
            x = -((~x + 1) & 255);
        }
#ifdef VERSION_EU
        y = (s16)(obj->unk34 - D_1F800186 - (D_800A38D8 >> 8) * 8) >> 2;
#else
        y = (s16)(obj->unk34 - D_1F800186 - (D_800A38D8 >> 8) * 16) >> 2;
#endif
        obj->x.h.i = x;
        /* Keep both camera reads ahead of the Z store. */
        *(s16 *)((u8 *)obj + 0x1A) = 0;
        obj->y.h.i = y;
        obj->unk1 = 1;
        func_80018D40(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern u8 D_801301AC[], D_801301B4[], D_8012FFCC[];

/* Advance the timed image sequence and upload its next frame. */
void func_8011CB48(Obj *obj) {
    X04ImageRect rect;
    u8 frame;

    if (--obj->unk22 != -1) {
        return;
    }
    if (++obj->unk6B >= 7) {
        obj->unk6B = 0;
    }
    frame = obj->unk6B;
    obj->unk22 = D_801301AC[frame];
    rect.x = 208;
    rect.y = 480;
    rect.width = 16;
    rect.height = 5;
    LoadImage(&rect, D_8012FFCC + D_801301B4[frame] * 160);
}

extern Obj *D_8009E454;
extern u8 D_8009C13E;
void func_8012A638(Obj *parent);

/* Set the starting state and spawn an effect when progress permits. */
void func_8011CC08(Obj *obj) {
    s32 area = D_8009BCA0.unk2A;
    u8 *progress;
    s32 ready;
    u8 current;

    D_8009E454 = NULL;
    if (area == 2 && D_8009BCEA == area) {
        obj->unk4 = 5;
        obj->unk5 = 9;
    }
    progress = &D_8009C13E;
    current = *progress;
    ready = 1;
    if (current == ready) {
        func_8012A638(obj);
    }
    if (*progress == 0xFF && D_8009C13D == ready && D_8009C268 != 0 && D_8009C26C != 0) {
        func_8012A638(obj);
    }
}

/* Hold the event flag during animation 0x41. */
void func_8011CCE8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        obj->unkB2 = 0;
        obj->unkA2 = 1;
        func_800EDEBC(obj, 0x41);
        func_80020058(0x25, 40);
        obj->unkAB = 2;
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 2:
        func_800EDD9C(obj);
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            D_8009BCA0.unk7 = 0;
            obj->unk8C = D_80114638[obj->unkB0];
            obj->unkB2 = 0;
            obj->unkAC = 0;
            obj->unkAB = 0;
            obj->unk4 = 1;
            obj->unk5 = 0x20;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Run animation 0x42 without changing the event flag. */
void func_8011CE24(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB2 = 0;
        obj->unkA2 = 1;
        func_800EDEBC(obj, 0x42);
        func_8001FFE8(0x20);
        obj->unkAB = 1;
        obj->unk20 = 120;
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 2:
        func_800EDD9C(obj);
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unkB2 = 0;
            obj->unkAC = 0;
            obj->unkAB = 0;
            obj->unk8C = D_80114638[obj->unkB0];
            obj->unk4 = 1;
            obj->unk5 = 0x20;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Shake the object as it falls, retry if the high nibble is 4, then restore its state. */
void func_8011CF50(Obj *obj) {
    u8 saved;
    /* Keep the state constant separate from the flag read. */
    register s32 state asm("v1");

    switch (obj->unk6) {
    case 0:
        D_8009B698[6] = obj->unk0;
        D_8009B698[9] = 0;
        obj->unk7C = 90;
        obj->unk7E = 90;
        obj->unkF = -8;
        obj->unk74 = 6;
        obj->unk8C = 0;
        obj->unk7E = 0;
        obj->unk9C = 0;
        obj->unk9D = 0;
        obj->unk9E = 0;
        obj->pad9F[0] = 0;
        obj->unkAD = 0;
        obj->unk69 = 0;
        obj->unk76 = 0;
        obj->unk2E &= 1;
        state = 2;
        obj->unk0 = state;
        obj->unkA3 = state;
        obj->unk82 = 486;
        func_800EDE44(obj, 25, 1);
        obj->unk6++;
        /* fall through */
    case 1:
        if (D_1F8001C8 & 1) {
            obj->unk44->h.i += 3;
        } else {
            obj->unk44->h.i -= 3;
        }
        obj->unk7C -= 3;
        obj->y.w += obj->unk82 * 256;
        obj->unk7E -= 3;
        if (obj->unk7C <= 0) {
            obj->unk6 = 9;
            func_800EDDDC(obj, 25, 2);
            if (func_800431CC(obj, obj->unk74, obj->unk76) && (obj->pad9F[1] >> 4) == 4) {
                obj->unk7C = 90;
                obj->unk7E = 90;
                obj->unk6 = 1;
                func_800EDDDC(obj, 25, 1);
            }
        }
        break;
    case 9:
        if (func_80022A50(obj)) {
            obj->unkF = -8;
            saved = D_8009B698[6];
            obj->unk9C = 0;
            obj->unkA5 = 0;
            obj->unkAC = 0;
            obj->unk0 = saved;
            obj->unkB2 = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            *(s16 *)(D_8009B698 + 32) = 0;
            obj->unk8C = D_80114638[obj->unkB0];
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern u32 *D_8013A44C;
s16 func_80044620(u8 *, s16, s16);

/* Spin and accelerate a dropped object until ground contact. */
void func_8011D1A4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk2E & 2) {
            obj->unk7E = 512;
        } else {
            obj->unk7E = -512;
        }
        *(u8 **)((u8 *)obj + 0x28) = D_80077274;
        obj->unk24 = D_8013A44C;
        func_800229FC(obj);
        obj->unk5++;
        /* fall through */
    case 1:
        if (obj->unk2E & 1) {
            obj->unk8C = (u8)(obj->unk8C - 20);
        } else {
            obj->unk8C = (u8)(obj->unk8C + 20);
        }
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 80;
        if (obj->unk7E > 0) {
            obj->unk5++;
        }
        break;
    case 2:
        if (obj->unk2E & 1) {
            obj->unk8C = (u8)(obj->unk8C - 20);
        } else {
            obj->unk8C = (u8)(obj->unk8C + 20);
        }
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 32;
        if (func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    }
}

void func_800186E0(u8 *);

/* Initialize the container, update its fall and mark its subtype after opening. */
void func_8011D33C(Obj *obj) {
    u8 *flags;
    s32 value;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 10;
        obj->unk6E = 20;
        obj->unk70 = 16;
        obj->unk72 = 32;
        value = D_1F8002D4[0];
        obj->unkA = 2;
        obj->unk0 = 2;
        *(s16 *)((u8 *)obj + 0x1E) = 10;
        obj->unkD = 0;
        *(s32 *)((u8 *)obj + 0x8C) = 0;
        obj->unkA5 = 1;
        *(s32 *)((u8 *)obj + 0x3C) = value;
        obj->unk24 = D_8013A44C;
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_8011D1A4(obj);
        }
        break;
    case 2:
        if (func_80022E44(obj)) {
            func_8001FFE8(0x34);
            func_800E98A4((u8 *)obj, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            do { flags = &D_8009C616; } while (0);
            *flags |= 1 << obj->unk3;
            obj->unk4 = 3;
        }
        break;
    case 3:
        func_800186E0((u8 *)obj);
        break;
    }
}

typedef struct {
    s16 duration, x, y, unk6;
} X04OffsetFrame;

extern void *D_8013A428, *D_801340D0;
extern u16 D_801301BC[];
extern X04OffsetFrame D_801301C4[];

/* Follow a linked object with a fixed offset or a timed sequence of offsets. */
void func_8011D498(Obj *obj) {
    Obj *child;
    X04OffsetFrame *frame;

    switch (obj->unk4) {
    case 0:
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unkA = 0;
        switch (obj->unk3) {
        case 0:
            obj->unk1E = 11;
            obj->unkD = 1;
            obj->unk24 = D_8013A428;
            obj->unk8 = 0x79CF;
            obj->unk3C = D_1F8002D4[0];
            break;
        case 1:
            obj->unkD = 0;
            obj->unk1E = 8;
            obj->unk24 = D_801340D0;
            obj->unk3C = D_1F8002D4[0];
#ifdef VERSION_EU
            obj->unkB8 = 0;
#endif
            break;
        }
        func_800229FC(obj);
        obj->unk4++;
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        child = obj->unk94;
        switch (obj->unk3) {
        case 0:
            /* Finish all three position updates before checking the flag. */
            do {
                obj->unk40->h.i = child->unk40->h.i + 12;
                obj->y.h.i = child->y.h.i;
                obj->unk44->h.i = child->unk44->h.i;
            } while (0);
            if (D_8009C412) {
                obj->unk4++;
            }
            break;
        case 1:
#ifdef VERSION_EU
        {
            X04OffsetFrame *table = D_801301C4;

            frame = &table[(u16)obj->unkB8];
            obj->unk40->h.i = child->unk40->h.i + frame->x;
            obj->y.h.i = child->y.h.i + frame->y;
            obj->unk44->h.i = child->unk44->h.i;
            switch (obj->unk5) {
            case 0:
                frame = &table[(u16)obj->unkB8];
                obj->unk22 = frame->duration;
                obj->unk5++;
                break;
            case 1:
                if (obj->unk94->unk5 == 1) {
                    obj->unk5++;
                    obj->unkB8 = 2;
                    frame = &table[2];
                    obj->unk22 = frame->duration;
                }
                break;
            case 2:
                if (--obj->unk22 == 0) {
                    if (obj->unk94->unk5 == 2) {
                        obj->unkB8 = 11;
                        obj->unk5++;
                        frame = &table[11];
                        obj->unk22 = frame->duration;
                    } else {
                        obj->unkB8++;
                        frame = &table[(u16)obj->unkB8];
                        obj->unk22 = frame->duration;
                        if (obj->unk22 < 0) {
                            obj->unkB8 = 2;
                            frame = &table[2];
                            obj->unk22 = frame->duration;
                        }
                    }
                }
                break;
            case 3:
                if (--obj->unk22 == 0) {
                    obj->unkB8++;
                    frame = &table[(u16)obj->unkB8];
                    obj->unk22 = frame->duration;
                }
                break;
            }
        }
#else
            switch (obj->unk5) {
            case 0:
                obj->unkB8 = D_801301BC[(u16)child->unkB8];
                obj->unk22 = D_801301C4[(u16)obj->unkB8].duration;
                obj->unk5++;
                /* fall through */
            case 1:
                frame = &D_801301C4[(u16)obj->unkB8];
                if (frame->duration == -2) {
                    obj->unkB8--;
                    frame = &D_801301C4[(u16)obj->unkB8];
                }
                if (frame->duration == -1) {
                    obj->unkB8 = D_801301BC[(u16)child->unkB8];
                    frame = &D_801301C4[(u16)obj->unkB8];
                }
                if (--obj->unk22 == 0) {
                    obj->unkB8++;
                    obj->unk22 = frame->duration;
                }
                obj->unk40->h.i = child->unk40->h.i + frame->x;
                obj->y.h.i = child->y.h.i + frame->y;
                obj->unk44->h.i = child->unk44->h.i;
                break;
            }
#endif
            if (D_8009C430) {
                obj->unk4++;
            }
            break;
        }
        break;
    case 2:
        func_8001FFE8(9);
        obj->unk4++;
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Spawn a type-7 effect at the supplied position and inherit its parent's timer. */
void func_8011D79C(Obj *parent, s16 *position, s32 variant) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 4;
        child->unk2 = 7;
        child->unk3 = variant;
        child->unkC = 0;
        child->unkF = -10;
        child->unk2E = 0;
        child->x.w = (u32)position[1] << 16;
        child->y.w = (u32)position[3] << 16;
        child->z.w = (u32)position[5] << 16;
        child->unk94 = parent;
        child->unkB4 = parent->unkB6;
    }
}

/* The overlay exports the slot bytes but lacks the corresponding array bases. */
extern u8 D_800B07D5, D_800B07D1;
extern void *D_80134090;
s32 rcos(s32 angle);

/* Start a horizontally oscillating sprite for item 0x7E and reset the slot 1 counters. */
void func_8011D844(Obj *obj) {
    u8 *active;

    switch (obj->unk4) {
    case 0:
        active = &D_8009BCA8;
        if (*active) {
            if (D_8009BCA9 == 0x7E) {
                /* Keep the paired bounds and activation stores in order. */
                register s32 value asm("v1") = 8;

                *active = 0;
                obj->unk6C = value;
                obj->unk70 = value;
                value = 1;
                obj->unk0 = value;
                obj->unk69 = 0;
                obj->unkA = 0;
                obj->unkD = value;
                obj->unk6E = 16;
                obj->unk72 = 16;
                obj->unk1E = 9;
                obj->unk8 = 0x7A0E;
                obj->unk24 = D_80134090;
                obj->unk3C = D_1F8002D4[0];
                obj->unk30 = obj->x.h.i;
                obj->unk22 = 0;
                func_800229FC(obj);
                obj->unk4++;
            }
        } else {
            obj->unk0 = 2;
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        obj->x.h.i = obj->unk30 + (rcos(obj->unk22 & 0xFFF) >> 7);
        if ((obj->unk22 & 0xFFF) > 2048) {
            obj->unk2E = 0;
        } else {
            obj->unk2E = 1;
        }
        obj->unk22 += 16;
        break;
    case 2:
        func_8001E31C(0x77, 0);
        func_80031124(50, 2);
        D_8009C101 = 9;
        D_8009C104[1] = 60;
#ifdef VERSION_JP
        D_800B07D5 = 1;
        D_800B07CC[1] = 0;
        D_800B07D1 = 30;
#else
        D_800B07CC[1] = 60;
        D_800B07D5 = 1;
        D_800B07D1 = 30;
#endif
        obj->unk4++;
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

typedef struct {
    s16 count;
    s16 offset;
} X04Frame;

/* Draw two sprite layers, raising the second by the object's vertical offset. */
void func_8011DA28(Obj *obj) {
    s32 i, count;
    s32 code;
    X04Frame *frame;
    u8 *part;
    s16 page;
    OptSprite *sprite;
    OptTag *mode;

    for (i = 0, code = 0x64; i < 2; i++) {
        frame = (X04Frame *)obj->unk3C + ((u16 *)obj->unk24)[i];
        count = frame->count;
        /* Reload the model base after reading the frame. */
        part = (u8 *)((volatile Obj *)obj)->unk3C + frame->offset;
        page = *(s16 *)(part + 6);
        do {
            sprite = (OptSprite *)D_1F800164;
            sprite->w = part[10];
            sprite->h = part[11];
            sprite->x = obj->x.h.i + (s8)part[14];
            if (i) {
                sprite->y = obj->y.h.i + (s8)part[15] - obj->unk20;
            } else {
                sprite->y = obj->y.h.i + (s8)part[15];
            }
#ifdef VERSION_EU
            if ((u16)sprite->y <= 256 || (u16)(sprite->y + sprite->h) <= 256) {
#else
            if ((u16)sprite->y <= 240 || (u16)(sprite->y + sprite->h) <= 240) {
#endif
                if ((u16)sprite->x <= 320 || (u16)(sprite->x + sprite->w) <= 320) {
                    sprite->tag.len = 4;
                    sprite->code = code;
                    if (obj->unkD >> 7) {
                        sprite->code = 0x66;
                    }
                    sprite->code |= 1;
                    *(u32 *)&sprite->u = *(u32 *)part;
                    if (obj->unkD & 1) {
                        sprite->clut = obj->unk8;
                    }
                    sprite->tag.addr = ((OptTag *)D_1F8001E0)[804 + obj->unkF].addr;
                    ((OptTag *)D_1F8001E0)[804 + obj->unkF].addr = (u32)sprite;
                    D_1F800164 += sizeof(*sprite);
                }
            }
            part += 16;
        } while (--count);
    }
    mode = (OptTag *)D_1F800164;
    SetDrawMode(mode, 0, 0, obj->unk1E + page, NULL);
    mode->addr = ((OptTag *)D_1F8001E0)[804 + obj->unkF].addr;
    ((OptTag *)D_1F8001E0)[804 + obj->unkF].addr = (u32)mode;
    D_1F800164 += 12;
}
