#include "common.h"
#include "agentS_obj.h"

/* Macros keep the speeds as constants. Plain blocks preserve the branch
   order here, where single-pass loops change GCC 2.7's scheduling. */
#ifdef VERSION_JP
#define PAD_DOWN 0x4000
#define STEER_BOUNCE(obj, right, left, neutral) \
    { \
        if (D_8009C9D8[0] & 0x2000) { \
            (obj)->unk7C = (right); \
        } else if (D_8009C9D8[0] & 0x8000) { \
            (obj)->unk7C = (left); \
        } else { \
            (obj)->unk7C = (neutral); \
        } \
    }
#else
#define PAD_DOWN 0x40
#define STEER_BOUNCE(obj, right, left, neutral) \
    { \
        if (D_8009C9D8[0] & 0x20) { \
            (obj)->unk7C = (right); \
        } else if (D_8009C9D8[0] & 0x80) { \
            (obj)->unk7C = (left); \
        } else { \
            (obj)->unk7C = (neutral); \
        } \
    }
#endif

/* Keep the signed edge for placement and its magnitude for the overlap test. */
#define BOUNCE_EXTENT(delta, edge, extent, farEdge) \
    { \
        (extent) = (edge); \
        if ((delta) < 0) { \
            (delta) = -(delta); \
            (edge) = -(edge); \
        } else { \
            (edge) = (farEdge); \
            (extent) = (edge); \
        } \
    }

/* Separate objects on flat and sloped surfaces and steer the bounce with the held buttons. */
void func_8011E964(Obj *obj, Obj *other) {
    s16 dx, dy, x, y, width, height;
    s16 origin;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    x = other->unk6C + obj->unk6C;
    dx = obj->unk40->h.i - other->unk40->h.i;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    y = other->unk70 + obj->unk70;
    if ((u16)(dy + y) > obj->unk72 + other->unk72) {
        return;
    }
    switch (other->unk3) {
    case 0:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
        BOUNCE_EXTENT(dx, x, width, (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C));
        BOUNCE_EXTENT(dy, y, height, (other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
        if (width - dx < height - dy) {
            obj->unk40->h.i = other->unk40->h.i + x;
            if (x < 0) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
        } else if (y <= 0) {
            obj->y.h.i = other->y.h.i + y;
            if (!(obj->unk9C & 1)) {
                func_8001FFE8(160);
                obj->unk9C = 1;
                obj->unkB0 = 0;
                obj->y.h.frac = 0;
                if (obj->unk4 == 1) {
                    if (obj->unk5 == 4 || obj->unk5 == 65) {
                        obj->unk5 = 65;
                    } else {
                        obj->unk5 = 63;
                    }
                    obj->unk6 = 0;
                    STEER_BOUNCE(obj, 640, -640, 0);
                    if (D_8009C9D8[0] & PAD_DOWN) {
                        obj->unk7E = -1152;
                    } else {
                        obj->unk7E = -1664;
                    }
                }
                other->unk69 = 1;
            }
        } else if (obj->unk9C != 2) {
            obj->unk9C = 2;
            obj->y.h.i = other->y.h.i + y;
            obj->unkB0 = 0;
            obj->y.h.frac = 0;
            if (obj->unk4 == 1) {
                obj->unk6 = 0;
                if (obj->unk5 == 4 || obj->unk5 == 65) {
                    obj->unk5 = 65;
                } else if (obj->unk5 == 10) {
                    obj->unk5 = 4;
                    obj->unk6 = 3;
                } else {
                    obj->unk5 = 63;
                }
                func_8001FFE8(160);
                obj->unk7E = 512;
            }
        }
        break;
    case 1:
    case 7:
        BOUNCE_EXTENT(dx, x, width, (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C));
        if ((u16)(width - dx) < 4) {
            obj->unk40->h.i = other->unk40->h.i + x;
            if (x < 0) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
            break;
        }
        if (obj->unk9C & 1) {
            break;
        }
        origin = other->unk40->h.i - other->unk6C;
        dx = obj->unk40->h.i - origin;
        if (dx > 0) {
            x = dx * (other->unk70 + 8) / other->unk6E;
        } else {
            x = 0;
        }
        if (other->y.h.i - x > obj->y.h.i + obj->unk70) {
            break;
        }
        func_8001FFE8(161);
        obj->y.h.i = other->y.h.i - x - obj->unk70;
        obj->unk9C = 1;
        obj->unkB0 = 0;
        obj->y.h.frac = 0;
        if (obj->unk4 == 1) {
            if (obj->unk5 == 4 || obj->unk5 == 65) {
                obj->unk5 = 65;
            } else {
                obj->unk5 = 63;
            }
            obj->unk6 = 0;
            STEER_BOUNCE(obj, 384, -1024, -768);
            if (D_8009C9D8[0] & PAD_DOWN) {
                obj->unk7E = -1408;
            } else {
                obj->unk7E = -1920;
            }
        }
        break;
    case 5:
        BOUNCE_EXTENT(dx, x, width, (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C));
        if ((u16)(width - dx) < 4) {
            obj->unk40->h.i = other->unk40->h.i + x;
            if (x < 0) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
            break;
        }
        if (obj->unk9C & 1) {
            break;
        }
        dx = other->unk40->h.i + (other->unk6E - other->unk6C) - obj->unk40->h.i;
        if (dx > 0) {
            x = dx * (other->unk70 + 8) / other->unk6E;
        } else {
            x = 0;
        }
        if (other->y.h.i - x > obj->y.h.i + obj->unk70) {
            break;
        }
        func_8001FFE8(159);
        obj->y.h.i = other->y.h.i - x - obj->unk70;
        obj->unk9C = 1;
        obj->unkB0 = 0;
        obj->y.h.frac = 0;
        if (obj->unk4 == 1) {
            if (obj->unk5 == 4 || obj->unk5 == 65) {
                obj->unk5 = 65;
            } else {
                obj->unk5 = 63;
            }
            obj->unk6 = 0;
            STEER_BOUNCE(obj, 768, -256, 512);
            if (D_8009C9D8[0] & PAD_DOWN) {
                obj->unk7E = -1024;
            } else {
                obj->unk7E = -1536;
            }
        }
        break;
    case 2:
        BOUNCE_EXTENT(dx, x, width, (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C));
        if ((u16)(width - dx) < 4) {
            obj->unk40->h.i = other->unk40->h.i + x;
            if (x < 0) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
        } else if (other->y.h.i < obj->y.h.i + 16) {
            dx = other->unk40->h.i + (other->unk6E - other->unk6C) - obj->unk40->h.i;
            if (dx > 0) {
                x = dx * (other->unk72 - other->unk70) / other->unk6E;
            } else {
                x = 0;
            }
            if (other->y.h.i + x < obj->y.h.i - (obj->unk72 - obj->unk70)) {
                break;
            }
            func_8001FFE8(159);
            obj->y.h.i = other->y.h.i + x + (obj->unk72 - obj->unk70);
            obj->unk9C = 2;
            obj->unkB0 = 0;
            obj->y.h.frac = 0;
            if (obj->unk4 == 1) {
                obj->unk6 = 0;
                if (obj->unk5 == 4 || obj->unk5 == 65) {
                    obj->unk5 = 65;
                } else if (obj->unk5 == 10) {
                    obj->unk5 = 4;
                    obj->unk6 = 3;
                } else {
                    obj->unk5 = 63;
                }
                STEER_BOUNCE(obj, 768, -256, 512);
                obj->unk7E = 768;
            }
        } else {
            if (obj->unk9C & 1) {
                break;
            }
            origin = other->unk40->h.i - other->unk6C;
            dx = obj->unk40->h.i - origin;
            if (dx > 0) {
                x = dx * (other->unk70 + 8) / other->unk6E;
            } else {
                x = 0;
            }
            if (other->y.h.i - x > obj->y.h.i + obj->unk70) {
                break;
            }
            func_8001FFE8(159);
            obj->y.h.i = other->y.h.i - x - obj->unk70;
            obj->unk9C = 1;
            obj->unkB0 = 0;
            obj->y.h.frac = 0;
            if (obj->unk4 == 1) {
                if (obj->unk5 == 4 || obj->unk5 == 65) {
                    obj->unk5 = 65;
                } else {
                    obj->unk5 = 63;
                }
                obj->unk6 = 0;
                STEER_BOUNCE(obj, 256, -768, -512);
                if (D_8009C9D8[0] & PAD_DOWN) {
                    obj->unk7E = -1024;
                } else {
                    obj->unk7E = -1536;
                }
            }
        }
        break;
    case 6:
    case 8:
        BOUNCE_EXTENT(dx, x, width, (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C));
        BOUNCE_EXTENT(dy, y, height, (other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
        if (width - dx < height - dy) {
            func_8001FFE8(160);
            obj->unk40->h.i = other->unk40->h.i + x;
            if (obj->unk9C) {
                if (x < 0) {
                    obj->unk7C = -768;
                } else {
                    obj->unk7C = 768;
                }
            }
        } else if (y <= 0) {
            if (!(obj->unk9C & 1)) {
                obj->y.h.i = other->y.h.i + y;
                obj->unkB0 = 0;
                obj->y.h.frac = 0;
                obj->unk69 = 1;
                obj->unk7E = 0;
                other->unk69 = 1;
            }
        } else {
            obj->y.h.i = other->y.h.i + y;
            if (obj->unk7E < 0) {
                obj->unk7E = 0;
            }
        }
        break;
    case 12:
        BOUNCE_EXTENT(dx, x, width, (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C));
        if ((u16)(width - dx) < 4) {
            obj->unk40->h.i = other->unk40->h.i + x;
            if (x < 0) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
        } else if (other->y.h.i < obj->y.h.i + 16) {
            origin = other->unk40->h.i - other->unk6C;
            dx = obj->unk40->h.i - origin;
            if (dx > 0) {
                x = dx * (other->unk72 - other->unk70) / other->unk6E;
            } else {
                x = 0;
            }
            if (other->y.h.i + x < obj->y.h.i - (obj->unk72 - obj->unk70)) {
                break;
            }
            func_8001FFE8(160);
            obj->y.h.i = other->y.h.i + x + (obj->unk72 - obj->unk70);
            obj->unk9C = 2;
            obj->unkB0 = 0;
            obj->y.h.frac = 0;
            if (obj->unk4 == 1) {
                obj->unk6 = 0;
                if (obj->unk5 == 4 || obj->unk5 == 65) {
                    obj->unk5 = 65;
                } else if (obj->unk5 == 10) {
                    obj->unk5 = 4;
                    obj->unk6 = 3;
                } else {
                    obj->unk5 = 63;
                }
                STEER_BOUNCE(obj, -768, 256, -512);
                obj->unk7E = 768;
            }
        } else {
            dx = other->unk40->h.i + (other->unk6E - other->unk6C) - obj->unk40->h.i;
            if (dx > 0) {
                x = dx * (other->unk70 + 8) / other->unk6E;
            } else {
                x = 0;
            }
            if (other->y.h.i - x > obj->y.h.i + obj->unk70) {
                break;
            }
            obj->y.h.i = other->y.h.i - x - obj->unk70;
            if (obj->unk9C & 1) {
                break;
            }
            func_8001FFE8(160);
            obj->unk9C = 1;
            obj->unkB0 = 0;
            obj->y.h.frac = 0;
            if (obj->unk4 == 1) {
                if (obj->unk5 == 4 || obj->unk5 == 65) {
                    obj->unk5 = 65;
                } else {
                    obj->unk5 = 63;
                }
                obj->unk6 = 0;
                STEER_BOUNCE(obj, 768, -256, 512);
                if (D_8009C9D8[0] & PAD_DOWN) {
                    obj->unk7E = -1024;
                } else {
                    obj->unk7E = -1536;
                }
            }
        }
        break;
    }
}

#undef BOUNCE_EXTENT
#undef STEER_BOUNCE

/* Select a hit reaction by subtype, contact strength and the target's flags. */
void func_8011F884(Obj *obj, Obj *other) {
    s32 hit;
    s32 type;

    if ((s16)func_800526E4((u8 *)obj, (u8 *)other) == -1) {
        return;
    }
    if (other->unk3 == 2) {
        if (func_80050BBC((u8 *)obj, (u8 *)other)) {
            other->unk7A = obj->unk2E & 1;
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
    } else if (other->unkB4) {
        hit = func_800509F4((u8 *)obj, (u8 *)other);
        if (hit) {
            if (hit >= 6) {
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                other->unk2E = ~obj->unk2E & 1;
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
            } else if (other->unk9C) {
                other->unk68 = 0;
                func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            } else {
                other->unk7A = obj->unk2E & 1;
                other->unk0 = 3;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
            }
        }
    } else {
        other->unk7A = obj->unk2E & 1;
        func_80050EA0((u8 *)obj, (u8 *)other);
        type = obj->unk2;
        if (type < 8) {
            if (type >= 5) {
                *(s16 *)obj->padA8 = 0x4FF;
            }
        }
        if (other->unk9C && other->unk98) {
            other->unk68 = 0;
        }
    }
    D_1F80019E = 0;
}

/* Link on a close hit or put one object into its recoil state. */
void func_8011FA14(Obj *obj, Obj *other) {
    s32 hit = func_80051604(obj, other);

    if ((s16)hit == -1) {
        return;
    }
    if (!other->unkB4 && other->unk3 < 2) {
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!(other->unk0 & 2) && !(obj->unk0 & 2) && !D_1F8001A4) {
#endif
            obj->unk0 = 2;
            obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        }
        return;
    }
    if (!other->unk9C && other->unk3 < 2 && other->unk4 == 1) {
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!(other->unk0 & 2) && !(obj->unk0 & 2) && !D_1F8001A4) {
#endif
            obj->unk0 = 2;
            obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        }
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if ((s16)hit < 3) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
#ifdef VERSION_JP
            *(Obj **)((u8 *)obj + 0xD4) = other;
#else
            *(Obj **)obj->padE4 = other;
#endif
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!(other->unk0 & 2) && !D_1F8001A4 && !(obj->unk0 & 2)) {
#endif
            obj->unk0 = 2;
            obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 1);
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            other->unk0 = 3;
            other->unk7A = obj->unk40->h.i > other->unk40->h.i;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
        break;
    }
}

/* Resolve side, top and bottom contacts with the linked parts. */
void func_8011FC7C(Obj *obj, Obj *other) {
    s16 dy, height;
    s32 y;
    s16 width, dx;
    s16 originalX, offset;
    Obj *parent, *child;

    if (!other->unk3) {
#ifdef VERSION_JP
        if ((s16)func_80051C98((u8 *)obj, (u8 *)other) && !(obj->unk0 & 2)) {
#else
        if ((s16)func_80051C98((u8 *)obj, (u8 *)other) && !(obj->unk0 & 2) && !D_1F8001A4) {
#endif
            obj->unk0 = 2;
            obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 2);
        }
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    width = other->unk6C + obj->unk6C;
    dx = obj->unk40->h.i - other->unk40->h.i;
    if ((u16)(dx + width) > other->unk6E + obj->unk6E) {
        return;
    }
    y = (u16)obj->y.h.i - (u16)other->y.h.i;
    height = y + ((u16)other->unk70 + (u16)obj->unk70);
    dy = y;
    if ((u16)height > obj->unk72 + other->unk72) {
        return;
    }
    originalX = dx;
    offset = width;
    if (dx < 0) {
        dx = -dx;
        width = -width;
    } else {
        width = (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C);
        offset = width;
    }
    if ((u16)(offset - dx) < 5) {
        obj->unk40->h.i = other->unk40->h.i + width;
#ifdef VERSION_JP
        if (!(obj->unk0 & 2)) {
#else
        if (!(obj->unk0 & 2) && !D_1F8001A4) {
#endif
            obj->unk0 = 2;
            obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 2);
        }
    } else if (dy <= 0) {
        if (obj->unkAC == 2) {
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
        } else if (!(obj->unk0 & 2)) {
            if (other->unk6A) {
#ifndef VERSION_JP
                if (!D_1F8001A4) {
#endif
                    parent = other->unk90;
                    child = other->unk94;
                    other->unk6A = 0;
                    other->unk69 = 1;
                    parent->unk69 = 1;
                    child->unk69 = 1;
                    other->unk0 = 2;
                    parent->unk0 = 2;
                    child->unk0 = 2;
                    obj->unk0 = 2;
                    obj->unk4 = 2;
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                    func_800505B0((u8 *)obj, 4);
#ifndef VERSION_JP
                }
#endif
            } else {
                obj->unk0 = 2;
                obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 2);
            }
        } else {
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
            if (!obj->unkA6) {
                if (originalX >= 0) {
                    obj->unkBE = 8;
                    obj->unkB0 = 2;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -2;
                }
            }
        }
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
        if (!(obj->unk0 & 2)) {
            obj->unk0 = 2;
            obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            func_800505B0((u8 *)obj, 2);
        }
    }
}

/* Project the object onto a circular boundary and carry it along the upper arc. */
void func_8011FFA8(Obj *obj, Obj *other) {
#ifdef VERSION_JP
    s16 dx, dy;
    s32 x, y, distance;
    s16 angle;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    {
        u16 x0 = obj->unk40->h.i;
        u16 x1 = other->unk40->h.i;
        register u16 b0 __asm__("$2") = other->unk6C;
        dx = x0 - x1;
        if ((u16)(b0 + dx) > other->unk6E) {
            return;
        }
        x0 = obj->y.h.i;
        x1 = other->y.h.i;
        b0 = other->unk70;
        dy = x0 - x1;
        if ((u16)(b0 + dy) > other->unk72) {
            return;
        }
    }
    x = (s16)dx;
    y = (s16)dy;
    distance = SquareRoot0((u32)(x * x) + (u32)(y * y));
    if (distance < other->unk6C) {
        angle = ratan2(y, x);
        obj->y.w = other->y.w + ((rsin(angle) * other->unk6C) << 4);
        obj->unk40->w = other->unk40->w + ((rcos(angle) * other->unk6C) << 4);
        other->unk69 = 1;
        other->unk7C = dx;
        other->unk7E = dy;
        if (D_8009BCA0.unk98B & 0x40) {
            if (!(obj->unk9C & 1)) {
                if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                    obj->unk40->w += other->unk80 << 7;
                    obj->unkB0 = 0;
                    obj->y.h.frac = 0;
                    obj->unk69 = 1;
                    obj->unk7E = 0;
                } else if (obj->unk7E < 0) {
                    obj->unk7E = 0;
                }
            }
        } else if (!(obj->unk9C & 1) && obj->y.h.i < -955) {
            if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                obj->unk40->w += other->unk80 << 7;
                obj->unkB0 = 0;
                obj->y.h.frac = 0;
                obj->unk69 = 1;
                obj->unk7E = 0;
            }
        }
    }
#else
    s16 dx, dy;
    u16 bound;
    s32 x, y, distance;
    s16 angle;
    u16 coord, center;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    coord = obj->unk40->h.i;
    center = other->unk40->h.i;
    dx = coord - center;
    bound = other->unk6C + dx;
    if ((u16)bound >= other->unk6E) {
        return;
    }
    coord = obj->y.h.i;
    center = other->y.h.i;
    dy = coord - center;
    bound = other->unk70 + dy;
    if ((u16)bound >= other->unk72) {
        return;
    }
    x = (s16)dx;
    y = (s16)dy;
    distance = SquareRoot0((u32)(x * x) + (u32)(y * y));
    if (y >= -7) {
        distance += 2;
    }
    if (distance < other->unk6C) {
        angle = ratan2(y, x);
        obj->y.w = other->y.w + ((rsin(angle) * other->unk6C) << 4);
        obj->unk40->w = other->unk40->w + ((rcos(angle) * other->unk6C) << 4);
        other->unk69 = 1;
        other->unk7C = dx;
        other->unk7E = dy;
        if (D_8009BCA0.unk98B & 0x40) {
            if (!(obj->unk9C & 1)) {
                if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                    if (other->unk80 > 0) {
                        if (obj->unkA6 == 2) {
                            other->unk69 = 0;
                            other->unk7C = 0;
                            other->unk7E = 0;
                            other->unk69 = 0;
                            obj->unkB0 = 0;
                            obj->y.h.frac = 0;
                            obj->unk69 = 1;
                            obj->unk7E = 0;
                            return;
                        }
                    } else if (obj->unkA6 == 3) {
                        other->unk69 = 0;
                        other->unk7C = 0;
                        other->unk7E = 0;
                        other->unk69 = 0;
                        obj->unkB0 = 0;
                        obj->y.h.frac = 0;
                        obj->unk69 = 1;
                        obj->unk7E = 0;
                        return;
                    }
                    obj->unk40->w += other->unk80 << 5;
                    obj->unkB0 = 0;
                    obj->y.h.frac = 0;
                    obj->unk69 = 1;
                    obj->unk7E = 0;
                } else if (obj->unk7E < 0) {
                    obj->unk7E = 0;
                }
            }
        } else if (!(obj->unk9C & 1) && obj->y.h.i < -955) {
            if ((u32)((angle & 0xFFF) - 0x901) < 0x5FF) {
                if (other->unk80 > 0) {
                    if (obj->unkA6 == 2) {
                        other->unk69 = 0;
                        other->unk7C = 0;
                        other->unk7E = 0;
                        other->unk69 = 0;
                        obj->unkB0 = 0;
                        obj->y.h.frac = 0;
                        obj->unk69 = 1;
                        obj->unk7E = 0;
                        return;
                    }
                } else if (obj->unkA6 == 3) {
                    other->unk69 = 0;
                    other->unk7C = 0;
                    other->unk7E = 0;
                    other->unk69 = 0;
                    obj->unkB0 = 0;
                    obj->y.h.frac = 0;
                    obj->unk69 = 1;
                    obj->unk7E = 0;
                    return;
                }
                obj->unk40->w += other->unk80 << 5;
                obj->unkB0 = 0;
                obj->y.h.frac = 0;
                obj->unk69 = 1;
                obj->unk7E = 0;
            }
        }
    }
#endif
}

/* Run the hit reaction when the object is within the target bounds and radius. */
void func_801202E0(Obj *obj, Obj *other) {
    if ((u16)((u16)obj->unk44->h.i - (u16)other->unk44->h.i + 45) < 91) {
        s32 dx = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;

        if ((u16)(other->unk6C + dx) <= other->unk6E) {
            s32 dy = (u16)obj->y.h.i - (u16)other->y.h.i;

            if ((u16)(other->unk70 + dy) <= other->unk72) {
                s32 x = (s16)dx;
                s32 y = (s16)dy;
                s32 distance = SquareRoot0((u32)(x * x) + (u32)(y * y));

                if (distance <= other->unk6C) {
                    func_800508E4((u8 *)obj, (u8 *)other);
                }
            }
        }
    }
}

extern s32 func_80056284(Obj *obj, Obj *other);

/* Clear the scratch counter when the object-pair check succeeds. */
void func_801203D4(Obj *obj, Obj *other) {
    if (func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

extern s16 D_8012E618[];

/* Separate objects at a height-dependent offset and select the contact side. */
void func_80120404(Obj *obj, Obj *other) {
    s16 height;
    s32 dy;
    s16 dx;
    s16 distance;
    s16 side;
    s16 *offset;
    s16 rise;
    s16 width;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    distance = dy + ((u16)other->unk70 + (u16)obj->unk70);
    if ((u16)distance > obj->unk72 + other->unk72) {
        return;
    }
    height = -dy - 24;
    offset = D_8012E618;
    rise = -dy;
    if (height < 0) {
        height = 0;
    }
    distance = offset[height >> 3];
    dx = obj->unk40->h.i - (other->unk40->h.i + distance);
    width = other->unk6C + obj->unk6C;
    if ((u16)(dx + width) > other->unk6E + obj->unk6E) {
        return;
    }
    if ((s16)dx < 0) {
        side = -width;
    } else {
        side = (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C);
    }
    height = other->unk70 + obj->unk70;
    if ((u16)height - rise > 8) {
        obj->unk40->h.i = side + (other->unk40->h.i + distance);
        if (side < 0) {
            obj->unkA6 = 2;
        } else {
            obj->unkA6 = 3;
        }
    } else if (obj->unk9C & 1) {
        obj->unk40->h.i = side + (other->unk40->h.i + distance);
    } else {
        obj->y.h.i = other->y.h.i - height;
        obj->y.h.frac = 0;
        obj->unk69 = 1;
        other->unk69 = 1;
        if (side >= 0) {
            obj->unkBE = 8;
            obj->unkB0 = 2;
        } else {
            obj->unkBE = 9;
            obj->unkB0 = -2;
        }
    }
}

/* Test the saved point against the outline and attach on the facing side. */
void func_801205F4(Obj *p, Obj *other) {
    /* Keep the object in a3 to free a0 for the horizontal coordinate. */
    register Obj *obj asm("a3") = p;
    s32 distance;
    s32 center;
    /* Keep the left extent in a2 and reuse v1 for the offset and width. */
    register s32 pos asm("v1");
    register u16 left asm("a2");
    s32 side;
    register s32 extent asm("v1");
    s32 dy;
    s16 height;
    s32 dx;
    u8 unused[8]; /* Preserve the original stack frame. */
    register s32 x asm("a0");

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    center = other->unk34;
#ifdef VERSION_JP
    dy = *(u16 *)((u8 *)obj + 0xDA) - center;
#else
    dy = *(u16 *)(obj->padE4 + 6) - center;
#endif
    distance = dy + other->unk38;
    if ((u16)distance > other->unk38) {
        return;
    }
    height = -dy;
    distance = (u16)D_8012E618[height >> 3];
    left = other->unk6C;
    x = (u16)other->unk40->h.i + distance;
#ifdef VERSION_JP
    dx = left + (*(u16 *)((u8 *)obj + 0xD8) - x);
#else
    dx = left + (*(u16 *)(obj->padE4 + 4) - x);
#endif
    pos = (s16)distance;
    other->unk30 = pos;
    extent = other->unk6E;
    dx = (u16)dx;
    /* Preserve the width across the bounds test. */
    do {
        side = extent;
    } while (0);
    if (dx > extent) {
        return;
    }
    if (obj->unk2E & 1) {
        side -= left;
    } else {
        side = -left;
    }
    obj->unk40->h.i = side + (other->unk40->h.i + distance);
    obj->unk9E = 7;
    obj->unkB8 = side;
    obj->unkBA = obj->y.h.i - other->y.h.i;
    obj->unk7E = 0;
    D_1F80019E = 0;
    D_1F8003C0 = other;
}

/* Check the height-dependent contact bounds and copy the facing bit on a hit. */
void func_80120710(Obj *obj, Obj *other) {
    s16 height;
    s32 dy;
    s32 distance;
    s16 dx;
    s16 *offset;

    if (other->unk0 & 4) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    dy = (u16)obj->y.h.i - (u16)other->y.h.i;
    distance = dy + ((u16)other->unk70 + (u16)obj->unk70);
    if ((u16)distance > obj->unk72 + other->unk72) {
        return;
    }
    height = -dy - 24;
    offset = D_8012E618;
    if (height < 0) {
        height = 0;
    }
    distance = (u16)offset[height >> 3];
    dx = obj->unk40->h.i - (other->unk40->h.i + distance) +
         (other->unk6C + obj->unk6C);
    if ((u16)dx <= other->unk6E + obj->unk6E) {
        if (func_800508E4((u8 *)obj, (u8 *)other)) {
            other->unk2E = obj->unk2E & 1;
        }
        D_1F80019E = 0;
    }
}

/* Test the rotating segment and separate objects along its narrower axis. */
s32 func_80120854(Obj *obj, Obj *other, u8 mode, s32 angle) {
    /* Keep both offsets in s5 and s4 across the trig calls. GCC otherwise
       swaps them with the angle and cosine. Widen into v1 after the calls
       so multiplication leaves the saved offsets intact. */
    register s16 dx __asm__("$21"), dy __asm__("$20");
    register s32 delta __asm__("$3");
    s16 rx, ry;
    s16 vx, vy, ax, ay, distance, x, y;
    s16 axis;
    s16 otherX, otherY;
    s32 pad;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return 0;
    }
    rx = obj->unk40->h.i - other->unk40->h.i;
    ax = other->unk6C + rx;
    dx = rx;
    if ((u16)ax > other->unk6E) {
        return 0;
    }
    ry = obj->y.h.i - other->y.h.i;
    ay = other->unk6C + ry;
    dy = ry;
    if ((u16)ay > other->unk6E) {
        return 0;
    }

    /* Only modes zero through two supply the segment vector. */
    switch (mode) {
    case 1:
    case 2:
        ax = ry < 0 ? 3072 : 0;
        if (rx > 0) {
            if (ax == 0) {
                ax = 1024;
            } else {
                ax -= 1024;
            }
        }
        if ((u32)(((u16)(angle - ax) & 4095) - 1280) > 2304) {
            return 1;
        }
        /* fall through */
    case 0:
        vx = (rcos(angle) * other->unk6C) >> 12;
        vy = (rsin(angle) * other->unk6C) >> 12;
        break;
    }

    ax = vx;
    ay = vy;
    if (ax < 0) {
        ax = -ax;
    }
    if (ay < 0) {
        ay = -ay;
    }
    axis = ax < ay;
    if (!ax) {
        axis = 3;
    } else if (!ay) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        if (dx < 0) {
            distance = -dx;
        } else {
            distance = dx;
        }
        if (distance > ax) {
            return 2;
        }
        delta = dx;
        y = delta * vy / vx;
        break;
    case 1:
        if (dy < 0) {
            distance = -dy;
        } else {
            distance = dy;
        }
        if (distance > ay) {
            return 2;
        }
        delta = dy;
        x = delta * vx / -vy;
        break;
    case 2:
        y = 0;
        break;
    case 3:
        x = 0;
        break;
    }
    if (!(axis & 1)) {
        pad = 4;
        otherY = other->y.h.i;
        if (obj->y.h.i < otherY - y) {
            if (otherY - (y + pad) > obj->y.h.i + obj->unk72 - obj->unk70) {
                return 3;
            }
            obj->y.h.i = otherY - (y + pad) - (obj->unk72 - obj->unk70);
            obj->unk69 = 1;
        } else {
            if (otherY - (y - pad) < obj->y.h.i - obj->unk70) {
                return 3;
            }
            obj->y.h.i = obj->unk70 + (otherY - (y - pad));
        }
    } else {
        pad = 12;
        otherX = other->unk40->h.i;
        if (otherX + x < obj->unk40->h.i) {
            if (otherX + (x + pad) < obj->unk40->h.i - obj->unk6C) {
                return 3;
            }
            obj->unk40->h.i = obj->unk6C + (otherX + (x + pad));
            obj->unk9D = 3;
        } else {
            if (otherX + (x - pad) > obj->unk40->h.i + (obj->unk6E - obj->unk6C)) {
                return 3;
            }
            obj->unk40->h.i = otherX + (x - pad) - (obj->unk6E - obj->unk6C);
            obj->unk9D = 2;
        }
    }
    /* The caller ignores the return value on contact. */
}

/* Test the rotating segment along both axes for subtypes one and two. */
void func_80120CB4(Obj *obj, Obj *other) {
    /* A byte view keeps the subtype argument separate from the switch load. */
    switch (((u8 *)other)[3]) {
    case 0:
        func_80120854(obj, other, 0, other->unk30);
        return;
    case 1:
    case 2:
        func_80120854(obj, other, other->unk3, other->unk30);
        func_80120854(obj, other, 2, (other->unk30 + 0x400) & 0xFFF);
        return;
    }
    func_80120854(obj, other, 2, other->unk30);
}

/* Push the object out to the other object's radius and flag contact. */
void func_80120D60(Obj *obj, Obj *other) {
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) <= 90) {
        s32 dx = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;

        if ((u16)(other->unk6C + dx) <= other->unk6E) {
            s32 dy = (u16)obj->y.h.i - (u16)other->y.h.i;

            if ((u16)(other->unk70 + dy) <= other->unk72) {
                s32 x = (s16)dx;
                s32 y = (s16)dy;
                s32 distance = SquareRoot0((u32)(x * x) + (u32)(y * y));

                if (distance < other->unk6C) {
                    s16 angle = ratan2(y, x);
                    obj->y.w = other->y.w + ((rsin(angle) * other->unk6C) << 4);
                    obj->unk40->w = other->unk40->w + ((rcos(angle) * other->unk6C) << 4);
                    obj->unk69 = 1;
                }
            }
        }
    }
}

extern s16 D_8012E698[][4];
void func_801211D8(Obj *);
void func_801213A4(Obj *);

/* Set up the three linked parts, then choose their motion on proximity or contact. */
void func_80120ECC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        s16 *bounds;
        s32 height;
        obj->unk1E = 12;
        obj->unk2E = 1;
        obj->unkD = 0;
        obj->unkA = 2;
        obj->unk24 = D_8013104C[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        /* Fetch the bounds index independently of the animation and subtype switch. */
        bounds = D_8012E698[*(volatile u8 *)&obj->unk3];
        obj->unk6C = *bounds++;
        obj->unk6E = *bounds++;
        obj->unk70 = *bounds++;
        obj->unk72 = *bounds++;
        height = obj->y.h.i;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk6B = 0;
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk34 = height;
        obj->unk4++;
        switch (obj->unk3) {
        case 0:
            obj->unk7A = 2;
            break;
        case 1:
            obj->unk7A = -2;
            break;
        case 2:
            obj->unk7A = -1;
            obj->unk0 = 2;
            break;
        }
        break;
    }
    case 1:
        obj->unkF = D_800A53A7 + obj->unk7A;
        func_80022E44(obj);
        if (!obj->unk5) {
            s16 dy;
            s32 inRange;
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) {
                inRange = 0;
            } else {
                dy = D_1F80016E - obj->y.h.i;
                if (dy >= -31 || (u16)(dy + 172) > 172) {
                    inRange = 0;
                } else {
                    inRange = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
                }
            }
            if (inRange) {
                if (D_800A5398.unk0 == 1) {
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                }
            } else if (obj->unk68) {
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
        }
        switch (obj->unk5) {
        case 0: func_801211D8(obj); break;
        case 1: func_801213A4(obj); break;
        case 2: func_80121B24(obj); break;
        case 3: func_80121E60(obj); break;
        }
        obj->unk68 = 0;
        obj->unk69 = 0;
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

void func_8012124C(Obj *);
void func_80121390(Obj *);

/* Update the subtype-zero object and propagate its substate to both child parts. */
void func_801211D8(Obj *obj) {
    if (obj->unk3 == 0) {
        s32 i;
        Obj *part;
        func_8012124C(obj);
        part = obj->unk94;
        for (i = 1; i < 3; i++, part = part->unk94) {
            func_80121390(part);
            part->unk6 = obj->unk6;
        }
    }
}

/* Alternate the direction of the swing as its speed returns to the starting value. */
void func_8012124C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
        obj->unk7E = 0;
        obj->unk80 = 128;
        obj->unk7C = 4;
        obj->unk20 = 1 - obj->unk6B;
        obj->unk6++;
        break;
    case 1:
        obj->unk80 -= obj->unk7C;
        if (obj->unk20) {
            obj->unk7E -= obj->unk80;
        } else {
            obj->unk7E += obj->unk80;
        }
        obj->unk8C = (obj->unk7E >> 8) & 255;
        if (obj->unk80 <= 0) {
            obj->unk80 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk80 += obj->unk7C;
        if (obj->unk20) {
            obj->unk7E += obj->unk80;
        } else {
            obj->unk7E -= obj->unk80;
        }
        obj->unk8C = (obj->unk7E >> 8) & 255;
        if (obj->unk80 >= 128) {
            obj->unk80 = 128;
            obj->unk6--;
            obj->unk20 = 1 - obj->unk20;
        }
        break;
    }
}

/* Copy the parent’s low rotation byte into the object. */
void func_80121390(Obj *obj) {
    obj->unk8C = *(u8 *)&obj->unk90->unk8C;
}

void func_80121418(Obj *);
void func_8012184C(Obj *);
void func_801219C8(Obj *);

/* Update the object and propagate its substate to the two distinct child parts. */
void func_801213A4(Obj *obj) {
    if (obj->unk3 == 0) {
        Obj *part;

        func_80121418(obj);
        part = obj->unk94;
        func_8012184C(part);
        part->unk6 = obj->unk6;
        part = part->unk94;
        func_801219C8(part);
        part->unk6 = obj->unk6;
    }
}
