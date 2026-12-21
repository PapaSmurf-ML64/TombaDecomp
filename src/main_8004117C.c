#include "common.h"
#include "gte_macros.h"

extern s32 D_1F80008C;

void func_8012298C(Obj *, s16 *, s32);
void func_8011D79C(Obj *, s16 *, s32);
extern u8 *D_8007EB44[];
void func_80041940(s32, s32, s32, s32, s32, s32);
s16 func_80044B0C(void *, s32, s32, s32);
s32 func_80043740(void *, s32, s32, s32);
extern s16 D_800A38E8;
typedef struct {
    s32 x, y, z;
} Vec3W;
#define A16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
s32 func_80042654(s32, s32);
s16 func_8004339C(void *, s32, s32);
s16 func_80043B3C(void *, s32, s32);
s16 func_800443CC(void *, s32, s32);

extern s16 D_8007E8F4[][2], D_8007E8F6[][2];

/* Check item availability, move and bounce active items, then dispatch or release them. */
void func_8004117C(Obj *obj) {
    s32 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk22 = 0;
        if (obj->unk3 == 0x3F && D_8009C132 != 255) {
            obj->unk4 = 3;
            break;
        }
        if (obj->unk3 == 0x9E && D_8009C10C[0x57] != 255) {
            obj->unk4 = 3;
            break;
        }
        if (obj->unk3 == 0x90 && D_8009C3EF < 4) {
            break;
        }
        if (obj->unk3 == 0x3C && (!D_8009C175 || D_8009C175 == 255)) {
            obj->unk4 = 3;
            break;
        }
        if (obj->unk3 == 3 && obj->unkC == 1 && (D_8009C114 != 255 || D_8009C371)) {
            obj->unk4 = 3;
            break;
        }
        func_8003FDD4(obj);
        switch (obj->unk2) {
        case 1:
            obj->unk20 = 60;
            break;
        case 2:
            obj->unkB4 = 1;
            break;
        case 3:
            obj->unk0 = 4;
            obj->unkB4 = 1;
            obj->unk20 = 30;
            break;
        case 4:
            obj->unkB4 = 0;
            break;
        case 5:
        case 8:
            obj->unk7E = -0x500;
            obj->unk20 = 60;
            obj->unk34 = obj->y.h.i << 16;
            break;
        case 10:
            if (obj->unk82) {
                obj->unkB4 = 1;
            } else {
                obj->unkB4 = 0;
            }
            obj->unk20 = 30;
            break;
        }
        obj->unk4++;
        break;
    case 1:
        offset = 8;
        if (obj->unk3 == 2 && obj->unkC >= 4) {
            offset = 28;
        }
        switch (obj->unk2) {
        case 1:
        case 3:
        case 10:
            if (obj->unk20 && !--obj->unk20) {
                obj->unk0 = 1;
            }
            break;
        }
        switch (obj->unk2) {
        case 2:
        case 3:
        case 4:
        case 10:
            if (obj->unk68 & 1) {
                obj->unk68 = 0;
                obj->unkB4 = 1;
                obj->unk80 = D_8007E8F4[obj->unk2E][0];
                obj->unk82 = D_8007E8F6[obj->unk2E][0];
            } else if (obj->unk69 & 1) {
                obj->unk69 = 0;
                if (obj->unk82 <= 0x100) {
                    if (obj->unk2 == 4) {
                        obj->unk80 = 0;
                        obj->unk82 = 0;
                    }
                    obj->unkB4 = 0;
                    obj->unk0 = 2;
                } else {
                    obj->unk82 = -obj->unk82 / 4;
                }
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + offset)) {
                if (obj->unk82 <= 0x100) {
                    if (obj->unk2 == 4) {
                        obj->unk80 = 0;
                        obj->unk82 = 0;
                    }
                    obj->unkB4 = 0;
                    obj->unk0 = 2;
                } else {
                    obj->unk82 = -obj->unk82 / 4;
                }
            } else if (func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i, 0) ||
                       func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i, 1)) {
                obj->unk80 = -obj->unk80;
            }
            if (obj->unkB4) {
                if (obj->unk2 == 10) {
                    func_80022874(obj);
                    if (obj->unk82 < 0x800) {
                        obj->unk82 += 32;
                    }
                    if (obj->y.h.i - (obj->unk34 >> 16) >= -7) {
                        obj->unkB4 = 0;
                        obj->unk82 = 0;
                    }
                } else {
                    func_80022874(obj);
                    obj->unk82 += 32;
                }
            }
            break;
        case 5:
        case 8:
            obj->unk30 += obj->unk80 << 8;
            obj->unk34 += obj->unk82 << 8;
            obj->unk34 += obj->unk7E << 8;
            obj->unk40->w = obj->unk30;
            obj->y.w = obj->unk34;
            obj->unk44->w = obj->unk38;
            if (obj->unk7E < 0x800) {
                obj->unk7E += 40;
            }
            if (obj->unk7E > 0) {
                obj->unk0 = 1;
            }
            if (!--obj->unk20) {
                obj->unk4++;
            }
            break;
        }
        if (obj->unk22) {
            obj->unk22--;
        }
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        break;
    case 2:
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Thin wrapper: func_80041940 with mode 0 and zeroed extra args. */
void func_80041754(s16 a0, s16 a1, s32 a2) {
    func_80041940(0, a0, a1, a2, 0, 0);
}

/* Thin wrapper: func_80041940 with mode 1 and zeroed extra args. */
void func_80041790(s16 a0, s16 a1, s32 a2) {
    func_80041940(1, a0, a1, a2, 0, 0);
}

/* Thin wrapper: func_80041940 with mode 2. */
void func_800417CC(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(2, a0, a1, a2, a3, a4);
}

/* Thin wrapper: func_80041940 with mode 3. */
void func_80041820(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(3, a0, a1, a2, a3, a4);
}

/* Thin wrapper: func_80041940 with mode 4. */
void func_80041874(s16 a0, s16 a1, s32 a2, s16 a3, s16 a4) {
    func_80041940(4, a0, a1, a2, a3, a4);
}

/* Thin wrapper: func_80041940 with mode 5 and zeroed extra args. */
void func_800418C8(s16 a0, s16 a1, s32 a2) {
    func_80041940(5, a0, a1, a2, 0, 0);
}

/* Thin wrapper: func_80041940 with mode 8 and zeroed extra args. */
void func_80041904(s16 a0, s16 a1, s32 a2) {
    func_80041940(8, a0, a1, a2, 0, 0);
}

extern u8 D_8007E900[];

/* Spawn at the supplied position and set the launch velocity for the selected mode. */
void func_80041940(mode, type, param, p, vx, vy)
    s32 mode, p;
    s16 type;
    s32 param;
    s16 vx, vy;
{
    /* Save the position, parameter and byte ID separately across allocation. */
    register s16 *src asm("s0") = (s16 *)p;
    register s32 flag asm("s4");
    register u8 id asm("s2") = type;
    Obj *o;
    /* Reuse the two coordinate registers for the difference and scaled velocity. */
    register s32 a asm("v0");
    register s32 b asm("v1");
    register s32 *coord asm("v0");

    flag = param;
    /* Keep the ID copy before allocation and the flag computation after it. */
    do {
        o = (Obj *)func_80018504();
    } while (0);
    if (!o) {
        return;
    }
    o->unk0 = D_8007E900[mode];
    a = flag | 128;
    o->unkC = a;
    o->unk2 = mode;
    o->unk3 = id;
    o->unkF = D_8007E6E4[D_8007E61C[type]][3];
    o->unk2E = 0;
    o->unk40->w = (u32)src[1] << 16;
    o->y.w = (u32)src[3] << 16;
    o->unk44->w = (u32)src[5] << 16;
    o->unk80 = vx;
    o->unk82 = vy;

    /* Single-pass blocks finish each velocity store before the next coordinate load. */
    switch (mode) {
    case 5:
        if (!(D_1F8001C8 & 1)) {
            do {
                a = D_800A53D8[1];
                b = src[1];
                a -= b;
                b = a * 256;
                b /= 60;
                o->unk80 = b;
            } while (0);
            a = D_800A53AE;
            b = src[3];
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->unk82 = b;
            } while (0);
            o->unk30 = (u32)src[1] << 16;
            o->unk34 = (u32)src[3] << 16;
            o->unk38 = (u32)src[5] << 16;
        } else {
            do {
                a = D_800A53D8[1];
                b = src[5];
                a -= b;
                b = a * 256;
                b /= 60;
                o->unk80 = b;
            } while (0);
            a = D_800A53AE;
            b = src[3];
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->unk82 = b;
            } while (0);
            o->unk38 = (u32)src[1] << 16;
            o->unk34 = (u32)src[3] << 16;
            o->unk30 = (u32)src[5] << 16;
        }
        break;
    case 8:
        /* Reuse each coordinate register for its player pointer to preserve reloads. */
        if (!(D_1F8001C8 & 1)) {
            do {
                register s16 *player asm("v1");
                a = src[1];
                player = D_800A53D8;
                b = player[1];
                a -= b;
                b = a * 256;
                b /= 60;
                o->unk80 = b;
            } while (0);
            a = src[3];
            b = D_800A53AE;
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->unk82 = b;
            } while (0);
            coord = (s32 *)D_800A53D8;
            a = *coord;
            o->unk30 = a;
            a = D_800A53AC;
            o->unk34 = a;
            coord = (s32 *)D_800A53DC;
            a = *coord;
            o->unk38 = a;
        } else {
            do {
                register s16 *player asm("v1");
                a = src[5];
                player = D_800A53D8;
                b = player[1];
                a -= b;
                b = a * 256;
                b /= 60;
                o->unk80 = b;
            } while (0);
            a = src[3];
            b = D_800A53AE;
            a -= b;
            b = a * 256;
            b /= 60;
            do {
                o->unk82 = b;
            } while (0);
            coord = (s32 *)D_800A53D8;
            a = *coord;
            o->unk38 = a;
            a = D_800A53AC;
            o->unk34 = a;
            coord = (s32 *)D_800A53DC;
            a = *coord;
            o->unk30 = a;
        }
        break;
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80041D24(void) {
    if (D_8009BCC8 == 0) {
        func_80122688();
    } else if (D_8009BCC8 == 4) {
        func_8011D498();
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80041D6C(Obj *parent, s16 *position, s32 variant) {
    if (D_8009BCC8 == 0) {
        func_8012298C(parent, position, variant);
    } else if (D_8009BCC8 == 4) {
        func_8011D79C(parent, position, variant);
    }
}

extern s16 D_8007E90C[][2], D_8007E90E[][2];

/* Move and bounce a launched object, then run its type callback or release it. */
void func_80041DB4(Obj *obj) {
    s32 offset;

    switch (obj->unk4) {
    case 0:
        func_8003FDD4(obj);
        obj->unk20 = 30;
        obj->unk5 = 0;
        obj->unk4++;
        break;
    case 1:
        offset = 8;
        if (obj->unk3 == 2 && obj->unkC >= 4) {
            offset = 28;
        }
        if (!func_80022E44(obj)) {
            break;
        }
        switch (obj->unk5) {
        case 0:
            func_80022874(obj);
            if (obj->unk82 <= 0x800) {
                obj->unk82 += 32;
            }
            if (obj->unk68 & 1) {
                obj->unk68 = 0;
                obj->unk80 = D_8007E90C[obj->unk2E][0];
                obj->unk82 = D_8007E90E[obj->unk2E][0];
            } else if (obj->unk69 & 1) {
                obj->unk69 = 0;
                if (obj->unk82 <= 0x100) {
                    obj->unk0 = 2;
                    obj->unk5++;
                } else {
                    obj->unk82 = -obj->unk82 / 4;
                }
            } else if (obj->unk82 >= 0 && func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + offset)) {
                if (obj->unk82 <= 0x100) {
                    obj->unk0 = 2;
                    obj->unk5++;
                } else {
                    obj->unk82 = -obj->unk82 / 4;
                }
            }
            if (obj->unk3 == 0x94 && D_8009BCCA == 3 && obj->y.h.i > -960) {
                obj->y.h.i = -960;
                obj->unk0 = 2;
                obj->unk5++;
            }
            break;
        case 1:
            if (obj->unk68 & 1) {
                obj->unk68 = 0;
                obj->unk80 = D_8007E90C[obj->unk2E][0];
                obj->unk82 = D_8007E90E[obj->unk2E][0];
                obj->unk5 = 0;
            }
            break;
        }
        func_80022A50(obj);
        if (obj->unk20 && !--obj->unk20) {
            obj->unk0 = 1;
        }
        break;
    case 2:
        if (obj->unkC & 0x80) {
            func_80023794(obj->unk6B);
            obj->unkC &= 0x7F;
        }
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Spawns an object (func_80018504) of class 4, kind 9 from spawn record src (+1 type, +2 param),
 * placing it at pos (x/z/y halves at +2/+6/+0xA as 16.16) and copying +0x6B from parent. */
void func_80042104(u8 *src, s16 *pos, s16 a2, s16 a3, u8 *parent) {
    u8 *o = func_80018504();
    if (o != NULL) {
        o[0] = 4;
        o[2] = 9;
        o[3] = src[1];
        o[0xC] = src[2];
        o[0xF] = D_8007E6E4[D_8007E61C[src[1]]][3];
        S16(o, 0x2E) = 0;
        *(s32 *)PTR(o, 0x40) = pos[1] << 16;
        *(s32 *)(o + 0x14) = pos[3] << 16;
        *(s32 *)PTR(o, 0x44) = pos[5] << 16;
        S16(o, 0x80) = a2;
        S16(o, 0x82) = a3;
        o[0x6B] = parent[0x6B];
    }
}

extern s16 D_8007E918[][2], D_8007E91A[][2];

/* Handle launch and bounce in phase 1, the type callback in phase 2 and release in phase 3. */
void func_80042204(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8003FDD4(obj);
        obj->unk0 = 4;
        if (obj->unk82) {
            obj->unkB4 = 1;
        } else {
            obj->unkB4 = 0;
        }
        obj->unk20 = 30;
        obj->unk4++;
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        if (obj->unk20 && !--obj->unk20) {
            obj->unk0 = 1;
        }
        if (obj->unk68 & 1) {
            obj->unk68 = 0;
            obj->unkB4 = 1;
            obj->unk80 = D_8007E918[obj->unk2E][0];
            obj->unk82 = D_8007E91A[obj->unk2E][0];
        } else if (obj->unk69 & 1) {
            obj->unk69 = 0;
            if (obj->unk82 <= 0x100) {
                obj->unkB4 = 0;
                obj->unk0 = 2;
            } else {
                obj->unk82 = -obj->unk82 / 4;
            }
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
            obj->unk0 = 2;
            if (obj->unk82 <= 0x100) {
                obj->unkB4 = 0;
                obj->unk0 = 2;
            } else {
                obj->unk82 = -obj->unk82 / 4;
            }
        }
        if (obj->unkB4) {
            func_80022874(obj);
            if (obj->unk82 < 0x800) {
                obj->unk82 += 32;
            }
            if (obj->y.h.i - (obj->unk34 >> 16) >= -7) {
                obj->unkB4 = 0;
                obj->unk82 = 0;
            }
        }
        func_80022A50(obj);
        break;
    case 2:
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Spawns a child object (class 4, kind 3) of the given type at pos (16.16 from s16 x/z/y at
 * +2/+6/+0xA), saves its initial position words (+0x10..+0x18) into +0x30..+0x38 and links it
 * from parent+0x94. */
void func_80042478(parent, type, param, pos, a4, a5) u8 *parent; s16 type; s16 param; s16 *pos; u16 a4; u16 a5; {

    u8 *o = func_80018504();
    if (o != NULL) {
        o[0] = 4;
        o[2] = 3;
        o[3] = type;
        o[0xC] = param | 0x80;
        o[0xF] = D_8007E6E4[D_8007E61C[type]][3];
        S16(o, 0x2E) = 0;
        *(s32 *)PTR(o, 0x40) = pos[1] << 16;
        *(s32 *)(o + 0x14) = pos[3] << 16;
        *(s32 *)PTR(o, 0x44) = pos[5] << 16;
        *(Vec3W *)(o + 0x30) = *(Vec3W *)(o + 0x10);
        S16(o, 0x80) = a4;
        S16(o, 0x82) = a5;
        PTR(parent, 0x94) = o;
    }
}

/* Dispatch to a stage-overlay routine depending on D_8009BCC8 (probably current stage/area id). */
void func_80042598(void) {
    if (D_8009BCC8 == 0) {
        func_80122F64();
    } else if (D_8009BCC8 == 4) {
        func_8011D844();
    } else if (D_8009BCC8 == 10) {
        func_8011CD70();
    } else if (D_8009BCC8 == 13) {
        func_8011602C();
    }
}

/* Find the collision strip for the horizontal coordinate in the selected table. */
u8 *func_80042610(x, table)
    s16 x;
    u8 table;
{
    /* Keep the table base and sign-extension temporaries in their retail registers. */
    register u8 *base __asm__("$5") = D_8007EB44[table];
    register u32 shifted __asm__("$4") = (u32)x << 16;
    register s32 column __asm__("$2") = (s32)shifted >> 16;
    register u16 offset __asm__("$3");
    register u16 *entry __asm__("$2");

    offset = *(u16 *)(base + 8);
    base += offset;
    if (column < 0) {
        column += 7;
    }
    column >>= 3;
    entry = (u16 *)base + column;
    offset = *(volatile u16 *)entry;
    return offset + base;
}

typedef struct {
    s16 x, z;
} StripOrigin;

extern u8 *D_1F800308[];
extern StripOrigin D_8007E9E4, D_8007E9E8[];
extern StripOrigin *D_8007E9F8[], *D_8007EA04;
extern u8 *D_8007EAF4[];
extern u16 D_8007EB74[];

/* Select a collision strip by stage, area and depth, then locate the X column. */
s32 func_80042654(x, z)
    s16 x, z;
{
    StripOrigin *origin;
    /* Keep the table base in the origin register across the area selections. */
    register StripOrigin *table __asm__("$6");
    u8 *base;
    s16 row;
    s16 column;
    /* Reuse the limits pointer register for its byte to preserve the row load order. */
    register u8 limit __asm__("$3");
    register u8 *limits __asm__("$3");

    if ((s16)x < D_800A38E4 - 170 || (s16)x > D_800A38E6 + 170 ||
        (*(s32 *)&D_8009BCC8 != 14 && (s16)x < 0)) {
        return (s32)D_8007EB74;
    }
    if (!D_8009BCC8 && D_8009BCCA != 3) {
        if ((s16)z > 270) {
            base = D_1F800308[0];
            z -= 270;
        } else {
            base = D_1F800308[1];
        }
        table = D_8007E9F8[D_8009BCC8];
        origin = table + D_8009BCCA;
    } else if ((D_8009BCC8 == 4 || D_8009BCC8 == 12) && D_8009BCCA < 4) {
        base = D_1F800308[D_1F8001C8 & 1];
        origin = &D_8007E9E8[D_8009BCCA];
    } else if (D_8009BCC8 == 3 && (D_8009BCCA == 1 || D_8009BCCA == 5)) {
        if (D_800A53DC[1] < 0) {
            base = D_1F800308[1];
            origin = &D_8007E9E4;
            z += 90;
        } else {
            base = D_1F800308[0];
            table = D_8007EA04;
            origin = table + D_8009BCCA;
        }
    } else {
        base = D_1F800308[0];
        table = D_8007E9F8[D_8009BCC8];
        origin = table + D_8009BCCA;
    }
    if (D_1F8001C8 & 1) {
        row = (origin->z - (s16)z) / 90;
    } else {
        row = ((s16)z - origin->z) / 90;
    }
    limits = D_8007EAF4[D_8009BCC8];
    limit = limits[D_8009BCCA];
    if (row > limit) {
        row = limit;
    }
    if (row < 0) {
        row = 0;
    }
    base += *(u16 *)(row * 2 + base + 8);
    column = ((s16)x - origin->x) / 8;
    if (column < 0) {
        column = 0;
    }
    return (s32)(base + *(u16 *)((u32)base + (column << 1)));
}

/* Probably reads floor/terrain attribute bits from D_1F800282 and caches a type code (1..3) in obj+0xA1; returns 0 if flags 0x3000 set. */
u8 func_80042978(u8 *a0) {
    u16 v = D_1F800282;
    s32 idx = (v >> 5) & 0xF;
    if (!(v & 0x3000)) {
        switch (idx) {
        case 14:
            a0[0xA1] = 2;
            break;
        case 13:
            a0[0xA1] = 3;
            break;
        case 15:
            a0[0xA1] = 1;
            break;
        }
        return a0[0xA1];
    }
    return 0;
}

/* Probe right, left and center for a terrain type and cache it on the object. */
s32 func_800429EC(arg, offset)
    Obj *arg;
    s16 offset;
{
    Obj *obj = arg;
    obj->pad9F[2] = 0;
    if (func_80044620((u8 *)obj, obj->unk40->h.i + 8, offset + (obj->y.h.i + obj->unk70))) {
        s32 type;
        u16 v = D_1F800282;
        s32 idx = (v >> 5) & 0xF;
        if (!(v & 0x3000)) {
            switch (idx) {
            case 14:
                obj->pad9F[2] = 2;
                break;
            case 13:
                obj->pad9F[2] = 3;
                break;
            case 15:
                obj->pad9F[2] = 1;
                break;
            }
            type = obj->pad9F[2];
        } else {
            type = 0;
        }
        if (type) {
            return 1;
        }
    }
    if (func_80044620((u8 *)obj, obj->unk40->h.i - 8, offset + (obj->y.h.i + obj->unk70))) {
        s32 type;
        u16 v = D_1F800282;
        s32 idx = (v >> 5) & 0xF;
        if (!(v & 0x3000)) {
            switch (idx) {
            case 14:
                obj->pad9F[2] = 2;
                break;
            case 13:
                obj->pad9F[2] = 3;
                break;
            case 15:
                obj->pad9F[2] = 1;
                break;
            }
            type = obj->pad9F[2];
        } else {
            type = 0;
        }
        if (type) {
            return 1;
        }
    }
    if (func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
        s32 type;
        u16 v = D_1F800282;
        s32 idx = (v >> 5) & 0xF;
        if (!(v & 0x3000)) {
            switch (idx) {
            case 14:
                obj->pad9F[2] = 2;
                break;
            case 13:
                obj->pad9F[2] = 3;
                break;
            case 15:
                obj->pad9F[2] = 1;
                break;
            }
            type = obj->pad9F[2];
        } else {
            type = 0;
        }
        if (type) {
            return 1;
        }
    }
    return 0;
}

/* Probe the side facing away from the camera center, then the opposite side. */
s16 func_80042C20(Obj *obj) {
    s16 distance, first, second, other, hit;
    s32 initial;
    /* Load a0 before saving the side for each group of probes. */
    register u8 *target asm("a0");
    s32 side;
    s16 near, far;
    u8 unused[8]; /* Preserve the original frame size. */
    s32 height;
    /* Preserve both offsets in v1 until each gets its own limit. */
    register s16 size asm("v1");

    if (obj->unkAA || obj->unk0 == 5) {
        return 0;
    }
    distance = obj->unk40->h.i - D_1F80016A;
    if (!distance) {
        if (!(obj->unk2E & 1)) {
            first = 8;
            second = -8;
            initial = 0;
            other = 1;
        } else {
            first = -8;
            second = 8;
            initial = 1;
            other = 0;
        }
    } else if (distance >= 0) {
        first = 8;
        second = -8;
        initial = 0;
        other = 1;
    } else {
        first = -8;
        second = 8;
        initial = 1;
        other = 0;
    }
    height = obj->unk70;
    size = height;
    near = size;
    if (height >= 8) {
        near = 8;
    }
    far = size;
    if (height >= 14) {
        far = 14;
    }
    target = (u8 *)obj;
    side = initial;
    hit = func_80043AB0(target, obj->unk40->h.i + first, obj->y.h.i - near, initial);
    if (hit) {
        if (side == (obj->unk2E & 1)) {
            if (!side) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
        }
    } else {
        hit = func_80043AB0((u8 *)obj, obj->unk40->h.i + first, obj->y.h.i + far, side);
        if (hit) {
            if (side == (obj->unk2E & 1)) {
                if (!side) {
                    obj->unkA6 = 2;
                } else {
                    obj->unkA6 = 3;
                }
            }
        } else {
            hit = func_80043AB0((u8 *)obj, obj->unk40->h.i + first, obj->y.h.i + near, side);
            if (hit) {
                if (side == (obj->unk2E & 1)) {
                    if (!side) {
                        obj->unkA6 = 2;
                    } else {
                        obj->unkA6 = 3;
                    }
                }
            }
        }
    }
    target = (u8 *)obj;
    side = other;
    if (func_80043AB0(target, obj->unk40->h.i + second, obj->y.h.i + far, side)) {
        if (side == (obj->unk2E & 1)) {
            if (!side) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
        }
    } else if (func_80043AB0((u8 *)obj, obj->unk40->h.i + second, obj->y.h.i + near, side)) {
        if (side == (obj->unk2E & 1)) {
            if (!side) {
                obj->unkA6 = 2;
            } else {
                obj->unkA6 = 3;
            }
        }
    }
    return hit;
}

s16 func_80043D2C();

/* Clamp the vertical position or probe for collisions on both sides above the object. */
s32 func_80042F20(Obj *obj) {
    /* Keep the original pointer available for the clamp and first probe. */
    Obj *saved = obj;
    s16 y = obj->y.h.i;
    s16 limit = D_800A38E8;
    s16 hit;

    if (y < limit - 136) {
        obj->y.h.i = limit - 136;
        return 1;
    }
    hit = func_80043D2C((u8 *)obj, (s16)(obj->unk40->h.i + 4), (s16)(y - 21));
    if (hit) {
        return hit;
    }
    hit = func_80043D2C((u8 *)saved, (s16)(saved->unk40->h.i - 4), (s16)(saved->y.h.i - 21));
    if (hit) {
        return hit;
    }
    return 0;
}

extern u8 D_1F8001D2;

/* Apply the current slope and terrain attributes to the grounded object. */
void func_80042FE4(Obj *obj) {
    u8 unused[8]; /* Preserve the original stack frame. */
    s16 slope;
    /* Preserve the terrain flags in a1 and the unshifted type in a3. */
    register u32 flags __asm__("$5");
    s32 type;
    register s32 kind __asm__("$7");
    s32 high;
    u16 surface;

    slope = D_1F80027E;
    if (slope < 0) {
        slope = -slope;
    }
    if (slope > 8) {
        slope = 8;
    }
    if (D_1F80027E < 0) {
        slope = -slope;
    }
    obj->unk69 = 1;
    surface = D_1F800284;
    D_1F8001D2 = 1;
    obj->pad9F[1] = 0;
    obj->unkBE = 0;
    flags = D_1F800282;
    obj->unkB0 = slope;
    *(u16 *)obj->padAE = surface;
    high = flags >> 15;
    type = (flags >> 5) & 15;
    kind = type;
    if (!(flags & 0x3000)) {
        switch (type) {
        case 0:
            obj->unkBE = 0;
            break;
        case 1:
            obj->unkBE = 2;
            break;
        case 2:
            obj->unkBE = 16;
            break;
        case 3:
            obj->unkBE = 32;
            break;
        }
        {
            u32 merged = high | obj->unkBE;
            obj->unkBE = merged;
        }
    } else {
        /* Isolate the two switch inputs in v0 and v1 to preserve both sources. */
        register s32 special __asm__("$2") = flags & 0x2000;
        if (special) {
            switch ((s32)((u32)type >> 2)) {
            case 0:
                obj->pad9F[1] = 2;
                break;
            case 1:
                obj->pad9F[1] = 1;
                break;
            case 2:
                obj->pad9F[1] = 3;
                break;
            }
        }
        if (D_1F800282 & 0x1000) {
            register s32 low __asm__("$3") = kind & 3;
            switch (low) {
            case 0:
                obj->pad9F[1] |= 0x10;
                break;
            case 1:
                obj->pad9F[1] |= 0x20;
                break;
            case 2:
                obj->pad9F[1] |= 0x30;
                break;
            case 3:
                obj->pad9F[1] |= 0x40;
                break;
            }
        }
    }
}

/* Try the center and both sides, then apply the ground attributes on a hit. */
s16 func_800431CC(Obj *obj, s32 yOffset, s32 keepY) {
    s16 *bounds = D_80114670[((s16 *)obj->unk24)[1]];
    s16 first, second, hit;
    s32 mode = keepY;
    s32 offset = yOffset;

    /* Keep the motion selector in v1 so the saved mode precedes the offset. */
    register u32 airborne asm("v1");

    obj->unk6C = *bounds++;
    obj->unk6E = *bounds++;
    obj->unk70 = *bounds++;
    airborne = obj->unk9C;
    obj->unk72 = *bounds++;
    obj->unk69 = 0;
    obj->unkB0 = 0;
    obj->pad9F[1] = 0;
    obj->unkBE = 0;
    if (airborne) {
        if (obj->unk7C >= 0) {
            first = 8;
            second = -8;
        } else {
            first = -8;
            second = 8;
        }
    } else {
        if (obj->unk80 >= 0) {
            first = 8;
            second = -8;
        } else {
            first = -8;
            second = 8;
        }
    }
    hit = func_800436CC((u8 *)obj, obj->unk40->h.i, offset + (obj->y.h.i + obj->unk70));
    if (!hit) {
        hit = func_800436CC((u8 *)obj, obj->unk40->h.i + first, offset + (obj->y.h.i + obj->unk70));
        if (!hit) {
            hit = func_800436CC((u8 *)obj, obj->unk40->h.i + second, offset + (obj->y.h.i + obj->unk70));
            if (!hit) {
                return 0;
            }
        }
    }
    if (!mode) {
        obj->y.h.i += offset;
    }
    func_80042FE4(obj);
    return hit;
}

extern s16 D_1F800280;
extern s16 D_8009B0D0, D_8009B0D4, D_8009B0D8, D_8009B0DC;
extern s16 D_8009B0E0, D_8009B0E8, D_8009B0EC, D_8009B0F0;
extern s16 D_8009B0F4, D_8009B0F8;
extern u16 D_8009B0E4;

/* Adjust object Y by the first accepted ground span's distance from the probe. */
s16 func_8004339C(p, x, probe)
    void *p;
    s16 x;
    s32 probe;
{
    /* Keep the object across the scan, leaving the next registers for the loop invariants. */
    register Obj *obj __asm__("$9") = p;
    s16 y = probe;
    s32 seen;
    /* Reuse the packed range register for the margin and keep delta live through both tests. */
    register s32 margin __asm__("$3");
    s16 top;
    /* Load the surface separately from the signed difference. */
    register u16 surface __asm__("$2");
    register s16 delta __asm__("$7");

    D_8009B0D8 = *D_1F800278++;
    if (D_8009B0D8) {
        seen = 0;
        do {
            D_8009B0D8--;
            D_8009B0E4 = *D_1F800278++;
            if (D_8009B0E4 & 0x10) {
                D_1F800278 += 3;
                continue;
            }
            if (!(D_8009B0E4 & 1)) {
                D_1F800278 += 3;
                seen++;
                continue;
            }
            D_8009B0DC = *D_1F800278++;
            D_8009B0E0 = *D_1F800278++;
            D_8009B0EC = *D_1F800278++;
            if (seen) {
                if (D_8009B0E0 > 0) {
                    if (y > D_8009B0DC + D_8009B0E0 + 32) {
                        return 0;
                    }
                } else if (y > D_8009B0DC + 32) {
                    break;
                }
            }
            seen++;
            top = D_8009B0DC;
            if (!D_8009B0E0) {
                D_8009B0D0 = top;
            } else {
                D_8009B0F4 = D_8009B0EC & 15;
                D_8009B0F8 = (D_8009B0EC >> 4) & 15;
                if (!D_8009B0F8) {
                    if (D_8009B0E0 > 0) {
                        D_8009B0D0 = top;
                    } else {
                        D_8009B0D0 = top + D_8009B0E0;
                    }
                } else {
                    D_8009B0E8 = x & 7;
                    D_8009B0D0 = top + D_8009B0E0 * (D_8009B0E8 - D_8009B0F4) / D_8009B0F8;
                }
            }
            surface = D_8009B0D0;
            delta = surface - y;
            D_8009B0D4 = delta;
            D_8009B0F0 = D_8009B0EC >> 8;
            if (D_8009B0F0 == 1) {
                margin = D_8009B0EC & 15;
                D_8009B0F4 = margin;
                margin = (x & 7) - margin + 16;
                D_8009B0E8 = x & 7;
                if (-delta >= margin || delta > 0) {
                    continue;
                }
            } else if (D_8009B0F0 == 2) {
                margin = D_8009B0EC & 15;
                D_8009B0F8 = (D_8009B0EC >> 4) & 15;
                D_8009B0F4 = margin;
                margin = margin + D_8009B0F8 - (x & 7) + 16;
                D_8009B0E8 = x & 7;
                if (-delta >= margin || delta > 0) {
                    continue;
                }
            } else {
                goto checkHeight;
            }
accept:
            obj->y.h.i += delta;
            obj->y.h.frac = 0;
            D_1F80027E = D_8009B0E0;
            D_1F800280 = D_8009B0DC;
            D_1F800282 = D_8009B0E4;
            D_1F800284 = (D_8009B0E4 & 0xE00) >> 9;
            return 1;
checkHeight:
            if (delta <= 0) {
                goto accept;
            }
        } while (D_8009B0D8);
    }
    return 0;
}

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_800436CC(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_8004339C(a0, a1, a2);
}

/* Resolve side contact with sloped spans and retry in neighbouring strips. */
s32 func_80043740(p, x, y, mode)
    void *p;
    s16 x;
    s16 y;
    s32 mode;
{
    s16 count;
    /* Keep mode in s6 and the pending side result in s0 to match prologue saves. */
    register s32 m asm("s6") = mode;
    register s32 result asm("s0");
    s16 retries;
    s32 dir;
    s32 py;
    u16 flags, top, packed;
    s16 height;
    s32 h;
    s16 dy;
    s32 lo, width;
    s16 delta;
    s8 col;

    if (!(count = (s16)*D_1F800278++)) {
        return 0;
    }
    retries = 0;
    result = 0;
    py = y;
    dir = mode & 1;
    while (count) {
loop_top:
        flags = *D_1F800278++;
        count--;
        if (!(flags & 12)) {
            D_1F800278 += 3;
            continue;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        packed = *D_1F800278++;
        h = height;
        if (!h) {
            continue;
        }
        dy = y - top;
        if (h < 0) {
            if (dy < h) {
                continue;
            }
            if (dy > 0) {
                return result;
            }
        } else {
            if (dy > h) {
                break;
            }
            if (dy < 0) {
                continue;
            }
        }
        width = (packed >> 4) & 15;
        lo = packed & 15;
        col = x & 7;
        delta = col - lo - width * (py - (s16)top) / height;
        if (flags & 16) {
            if (!dir && (flags & 4)) {
                x -= col + 1;
                ((Obj *)p)->unk40->h.i -= col + 1;
                result = 1;
            } else if (flags & 8) {
                x += 8 - col;
                ((Obj *)p)->unk40->h.i += 8 - col;
                result = 2;
            }
            D_1F800284 = (flags & 0xE00) >> 9;
            retries++;
            if (retries >= 8) {
                break;
            }
            {
                /* Keep the masked table byte in v1/a1 and the column offset in v1 so the strip pointer lands in v0. */
                register u32 tbl asm("v1") = m & 0xFF00;
                if (tbl != 0xFF00) {
                    register u32 keep asm("a1") = tbl;
                    u8 *base = D_8007EB44[(u8)keep];
                    u16 *offp;
                    register u32 off asm("v1");
                    register u16 *res asm("v0");
                    base += *(u16 *)(base + 8);
                    offp = (u16 *)base + (x / 8);
                    off = *offp;
                    res = (u16 *)(base + off);
                    D_1F800278 = res;
                } else {
                    D_1F800278 = (u16 *)func_80042654(x, ((Obj *)p)->unk44->h.i);
                }
            }
            if ((count = (s16)*D_1F800278++)) {
                goto loop_top;
            }
            break;
        } else {
            if (!dir) {
                if (flags & 4) {
                    if (delta >= 0) {
                        D_1F800284 = (flags & 0xE00) >> 9;
                        D_1F800282 = flags;
                        ((Obj *)p)->unk40->h.i -= delta;
                        return 1;
                    }
                    return result;
                }
            } else {
                if (flags & 8) {
                    if (delta <= 0) {
                        D_1F800284 = (flags & 0xE00) >> 9;
                        D_1F800282 = flags;
                        ((Obj *)p)->unk40->h.i -= delta;
                        return 2;
                    }
                    return result;
                }
            }
        }
    }
    return result;
}

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_80043AB0(u8 *a0, s16 a1, s16 a2, s32 a3) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80043740(a0, a1, a2, (s16)((a3 & 1) | 0xFF00));
}

/* Raise the object to the first blocking span above the probe. */
s16 func_80043B3C(p, x, y)
    void *p;
    s16 x;
    s16 y;
{
    Obj *obj = p;
    /* Keep the count in t0 and reuse the probe Y register for span width. */
    register s16 count asm("t0");
    register s16 width asm("a2");
    s16 top, height, lo, column, surface, delta;
    /* Reuse v0 for the cursor, packed dimensions and shifted count test. */
    register u32 packed asm("v0");
    u16 flags;
    register s32 test asm("v0");

    u8 unused[8]; /* Preserve the eight-byte stack frame. */

    {
        register u16 *pos asm("v0") = D_1F800278;

        D_1F800278 = pos + 1;
        test = (s16)*pos;
    }
    count = test;
    if (!test) {
        return 0;
    }
    do {
        count--;
        flags = *D_1F800278++;
        if (!(flags & 2)) {
            D_1F800278 += 3;
            goto skip;
        }
        if (flags & 16) {
            D_1F800278 += 3;
            goto skip;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        packed = *D_1F800278++;
        lo = packed & 15;
        packed >>= 4;
        width = packed & 15;
        test = (u32)count << 16;
        if (!width) {
            continue;
        }
        if (y < top - 16) {
            goto skip;
        }
        column = (u8)x & 7;
        if (column < lo || column > lo + width) {
            goto skip;
        }
        if (!height) {
            surface = top;
        } else {
            surface = top + height * ((x - lo) % width) / width;
        }
        delta = surface - y;
        if (delta > 0) {
            obj->y.h.i += delta;
            obj->y.h.frac = 0;
            D_1F80027E = height;
            D_1F800280 = top;
            D_1F800282 = flags;
            return 1;
        }
skip:
        test = (u32)count << 16;
    } while (test);
    {
        /* A separate halfword result keeps the zero assignment after the count test. */
        register s16 empty asm("v0") = 0;

        return empty;
    }
}

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_80043D2C(a0, a1, a2)
    u8 *a0;
    s16 a1;
    s16 a2;
{
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80043B3C(a0, a1, a2);
}

/* Accept a surface at or below the probe height. */
s32 func_80043DA0(s32 x, s32 y) {
    s16 height, lo, width, column;
    u16 top, packed;
    /* Reuse a0 for the surface after the last use of x. */
    register s32 surface asm("a0") = x;

    top = *D_1F800278++;
    if ((u16)(y - top + 16) > 32) {
        D_1F800278 += 2;
        return 0;
    }
    height = *D_1F800278++;
    if (!height) {
        D_1F800278++;
        surface = top;
    } else {
        /* Keep the shifted x coordinate and the slope offset in v0
         * so sign extension leaves a0 available for the result. */
        register s32 offset asm("v0");
        s32 localX;

        packed = *D_1F800278++;
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (!width) {
            return 0;
        }
        offset = (u32)surface << 16;
        localX = offset >> 16;
        column = localX % 8;
        if (column < lo || column > lo + width) {
            return 0;
        }
        offset = height * ((localX - lo) % width) / width;
        surface = top + offset;
    }
    {
        /* Extend the surface in v0 before extending the probe. */
        register s32 level asm("v0") = (s16)surface;
        s32 probe = (s16)y;
        return level - probe <= 0;
    }
}

/* Check the point against the left edge of the sloped span. */
s32 func_80043F14(x, y) s16 x; s16 y; {
    s16 top, height, lo, width, column, gap, delta;
    u16 packed;

    top = *D_1F800278++;
    height = *D_1F800278++;
    packed = *D_1F800278++;
    lo = packed & 15;
    width = (packed >> 4) & 15;
    if (!height) {
        return 0;
    }
    if (y > top + 16) {
        return 0;
    }
    if ((u16)(y - top - height - 1) > -height) {
        return 0;
    }
    column = x & 7;
    gap = 0;
    if (column < lo) {
        return 0;
    }
    if (column > lo + width) {
        gap = column - (lo + width);
        column = lo + width;
    }
    delta = gap + (column - lo - width * (y - top) / height);
    return delta >= 0;
}

/* Check the point against the right edge of the sloped span. */
s32 func_80044050(x, y) s16 x; s16 y; {
    s16 top, height, lo, width, column, gap, delta;
    u16 packed;

    top = *D_1F800278++;
    height = *D_1F800278++;
    packed = *D_1F800278++;
    lo = packed & 15;
    width = (packed >> 4) & 15;
    if (!height) {
        return 0;
    }
    if (y > top + 16) {
        return 0;
    }
    if ((u16)(y - top - height - 1) > -height) {
        return 0;
    }
    column = x & 7;
    gap = 0;
    if (column > lo + width) {
        return 0;
    }
    if (column < lo) {
        gap = lo - column;
        column = lo;
    }
    delta = column - lo - width * (y - top) / height - gap;
    return delta <= 0;
}

/* Accept a surface at or above the probe height. */
s32 func_80044184(s32 x, s32 y) {
    s16 height, lo, width, column;
    u16 top, packed;
    /* Reuse a0 for the surface after the last use of x. */
    register s32 surface asm("a0") = x;

    top = *D_1F800278++;
    if ((u16)(y - top + 16) > 32) {
        D_1F800278 += 2;
        return 0;
    }
    height = *D_1F800278++;
    if (!height) {
        D_1F800278++;
        surface = top;
    } else {
        /* Keep the shifted x coordinate and the slope offset in v0
         * so sign extension leaves a0 available for the result. */
        register s32 offset asm("v0");
        s32 localX;

        packed = *D_1F800278++;
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (!width) {
            return 0;
        }
        offset = (u32)surface << 16;
        localX = offset >> 16;
        column = localX % 8;
        if (column < lo || column > lo + width) {
            return 0;
        }
        offset = height * ((localX - lo) % width) / width;
        surface = top + offset;
    }
    {
        /* Extend the surface in v0 before extending the probe. */
        register s32 level asm("v0") = (s16)surface;
        s32 probe = (s16)y;
        return level - probe >= 0;
    }
}

/* Check whether the point lies inside the next descending span. */
s32 func_800442FC(x, y) s16 x; s16 y; {
    u16 h, w, top;
    s16 lo, hi, bot;
    top = *D_1F800278++;
    h = *D_1F800278++;
    w = *D_1F800278++;
    lo = w & 0xF;
    hi = (w >> 4) & 0xF;
    bot = top + h;
    if ((s16)top >= y && y >= bot) {
        x = x % 8;
        if (x < lo || lo + hi < x) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* The two vertical span tests receive sign-extended coordinates. */

/* Test each active collision record and cache the first matching attributes. */
s16 func_800443CC(void *obj, s32 x, s32 y) {
    s16 count;
    u16 flags;
    /* Share a0 between the point test and the four directional results. */
    register s32 hit __asm__("$4");

    count = *D_1F800278++;
    if (!count) {
        return 0;
    }
    do {
        flags = *D_1F800278++;
        count--;
        if (!(flags & 0x1F)) {
            D_1F800278 += 3;
            continue;
        }
        hit = 0;
        if (flags & 0x10) {
            D_1F800284 = (flags & 0xE00) >> 9;
            {
                s32 inside;
                u16 h, w, top;
                s16 lo, hi, bot;
                top = *D_1F800278++;
                h = *D_1F800278++;
                w = *D_1F800278++;
                lo = w & 0xF;
                hi = (w >> 4) & 0xF;
                bot = top + h;
                if ((s16)top >= (s16)y && (s16)y >= bot) {
                    s16 column = (s16)x % 8;
                    if (column < lo || column > lo + hi) {
                        inside = 0;
                    } else {
                        inside = 1;
                    }
                } else {
                    inside = 0;
                }
                hit = inside;
            }
        } else {
            D_1F800284 = (flags & 0xE00) >> 9;
            switch (flags & 15) {
            case 1:
                hit = func_80043DA0((s16)x, (s16)y);
                break;
            case 2:
                hit = func_80044184((s16)x, (s16)y);
                break;
            case 4:
                hit = func_80043F14((s16)x, (s16)y);
                break;
            case 8:
                hit = func_80044050((s16)x, (s16)y);
                break;
            }
        }
        if (hit) {
            D_1F800282 = flags;
            return 1;
        }
    } while (count);
    return 0;
}

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_80044620(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_800443CC(a0, a1, a2);
}

/* Classify side contact and cache the terrain type. */
s16 func_80044694(Obj *obj, s16 x, s16 y) {
    u8 unused[8]; /* Preserve the original frame size. */
    /* Load the depth pointer into v1 so X can pass through v0. */
    register Fix32 *depth asm("v1") = obj->unk44;
    /* Keep the remaining count in t2 across the slope division. */
    register s16 count asm("t2");
    s16 top, height, lo, width, delta, gap;
    u16 flags, packed;
    s32 seen;
    s32 column;
    /* Keep the signed height in a1 for the downward span check. */
    register s32 h asm("a1");
    s32 test;
    s32 py;
    /* Keep the low half of Y in s2 for the wrapping subtraction. */
    register s16 probe asm("s2");

    D_1F800278 = (u16 *)func_80042654(x, depth->h.i);
    probe = y;
    test = (s16)*D_1F800278++;
    count = test;
    if (!test) {
        return 0;
    }
    seen = 0;
    py = y;
    do {
        count--;
        flags = *D_1F800278++;
        if (!(flags & 12)) {
            D_1F800278 += 3;
            seen++;
            goto skip;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        packed = *D_1F800278++;
        if (!height) {
            goto skip;
        }
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (seen && py > top + 16) {
            break;
        }
        seen++;
        h = height;
        delta = probe - top;
        if (h < 0) {
            /* Reserve v0 for the comparison so delta stays in a0. */
            register s32 below asm("v0") = delta < h;
            if (below) {
                goto skip;
            }
            if (delta > 0) {
                return 0;
            }
        } else {
            if (delta > height) {
                break;
            }
            /* Form the loop test here to fill the negative-delta branch delay slot. */
            test = (u32)count << 16;
            if (delta < 0) {
                goto check;
            }
        }
        D_1F800284 = (flags & 0xE00) >> 9;
        if (flags & 16) {
            if (flags & 4) {
                return 1;
            }
            return (flags & 8) ? 2 : 0;
        }
        /* The byte cast lets GCC move the column mask outside the loop. */
        column = (u8)x & 7;
        gap = column - lo - width * (py - top) / height;
        if (flags & 4) {
            return gap >= 0;
        }
        if (flags & 8) {
            return gap <= 0 ? 2 : 0;
        }
skip:
        test = (u32)count << 16;
check:;
    } while (test);
    return 0;
}

/* Classify side contact while skipping flagged edges. */
s16 func_800448D4(Obj *obj, s16 x, s16 y) {
    u8 unused[8]; /* Preserve the original frame size. */
    /* Load the depth pointer into v1 so X can pass through v0. */
    register Fix32 *depth asm("v1") = obj->unk44;
    /* Keep the remaining count in t2 across the slope division. */
    register s16 count asm("t2");
    s16 top, height, lo, width, delta, gap;
    u16 flags, packed;
    s32 seen;
    s32 column;
    /* Keep the signed height in a1 for the downward span check. */
    register s32 h asm("a1");
    s32 test;
    s32 py;
    /* Keep the low half of Y in s2 for the wrapping subtraction. */
    register s16 probe asm("s2");

    D_1F800278 = (u16 *)func_80042654(x, depth->h.i);
    probe = y;
    test = (s16)*D_1F800278++;
    count = test;
    if (!test) {
        return 0;
    }
    seen = 0;
    py = y;
    do {
        count--;
        flags = *D_1F800278++;
        if (!(flags & 12) || (flags & 16)) {
            D_1F800278 += 3;
            seen++;
            goto skip;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        packed = *D_1F800278++;
        if (!height) {
            goto skip;
        }
        lo = packed & 15;
        width = (packed >> 4) & 15;
        if (seen && py > top + 16) {
            break;
        }
        seen++;
        h = height;
        delta = probe - top;
        if (h < 0) {
            /* Reserve v0 for the comparison so delta stays in a0. */
            register s32 below asm("v0") = delta < h;
            if (below) {
                goto skip;
            }
            if (delta > 0) {
                return 0;
            }
        } else {
            if (delta > height) {
                break;
            }
            /* Form the loop test here to fill the negative-delta branch delay slot. */
            test = (u32)count << 16;
            if (delta < 0) {
                goto check;
            }
        }
        if (flags & 16) {
            if (flags & 4) {
                return 1;
            }
            return (flags & 8) ? 2 : 0;
        }
        /* The byte cast lets GCC move the column mask outside the loop. */
        column = (u8)x & 7;
        gap = column - lo - width * (py - top) / height;
        if (flags & 4) {
            return gap >= 0;
        }
        if (flags & 8) {
            return gap <= 0 ? 2 : 0;
        }
skip:
        test = (u32)count << 16;
check:;
    } while (test);
    return 0;
}

extern s16 D_1F80027C;

/* Resolve side collisions with sloped spans and follow adjacent terrain strips. */
s16 func_80044B0C(p, xArg, yArg, modeArg)
    void *p;
    s32 xArg;
    s16 yArg;
    s32 modeArg;
{
    u16 savedY;
    u16 startX;
    s32 x;
    s16 count;
    s16 retries;
    u16 flags, packed;
    u32 top;
    u16 height;
    s32 h;
    s32 lo;
    s32 width;
    s16 dy;
    s32 col;
    /* Keep the adjusted column in s3 and share s1 between retries and the post-call delta. */
    register s32 col2 asm("s3");
    register s32 delta asm("s1");

    x = xArg;
    {
        /* Copy modeArg into v1 before the count branch so D_8007EB44 indexing stays in v0/v1. */
        register s32 m asm("v1") = modeArg;
        savedY = yArg;
        if ((count = (s16)*D_1F800278++)) {
            s32 savedMode;
            u8 **savedTable;
            retries = 0;
            {
                register s32 mv asm("v0") = (s16)modeArg;
                savedMode = mv;
            }
            {
                register u32 idx asm("v0") = m & 0xFF;
                register u8 **base asm("v1") = D_8007EB44;
                register u8 **tbl asm("v0") = (u8 **)((u8 *)base + (idx << 2));
                startX = x;
                savedTable = tbl;
            }
            while (count) {
loop_top:
                flags = *D_1F800278++;
                top = *D_1F800278++;
                height = *D_1F800278++;
                packed = *D_1F800278++;
                h = (s16)height;
                count--;
                if (!h) {
                    continue;
                }
                lo = packed & 15;
                width = (packed >> 4) & 15;
                dy = savedY - top;
                if (h < 0) {
                    if (dy < h) {
                        continue;
                    }
                    if (dy > 0) {
                        return 0;
                    }
                } else {
                    if (dy > h) {
                        break;
                    }
                    if (dy < 0) {
                        continue;
                    }
                }
                col = x & 7;
                col2 = col;
                if (((Obj *)p)->unk2E & 1) {
                    if ((flags & 0x18) == 0x18) {
                        /* Keep the horizontal step in v0 and next X in a0 across the retry check. */
                        register s32 step asm("v0") = lo + width - col;
                        register s32 nx asm("a0") = x + step;
                        retries++;
                        x = nx;
                        if (retries >= 8) {
                            break;
                        }
                        {
                            s32 rm = savedMode;
                            if (rm != -1) {
                                /* Shift nx into v0 to fill the mode-check delay slot and keep base/off/entry in a1/v1/v0. */
                                register s32 nx16 asm("v0") = (u32)nx << 16;
                                u8 **tp = savedTable;
                                register u8 *base asm("a1") = *tp;
                                register u32 off asm("v1") = *(u16 *)(base + 8);
                                register u16 *entry asm("v0");
                                base += off;
                                entry = (u16 *)base + ((nx16 >> 16) / 8);
                                off = *entry;
                                entry = (u16 *)(base + off);
                                D_1F800278 = entry;
                            } else {
                                D_1F800278 = (u16 *)func_80042654((s16)nx, ((Obj *)p)->unk44->h.i);
                            }
                        }
                        if ((count = (s16)*D_1F800278++)) {
                            goto loop_top;
                        }
                        break;
                    } else if ((flags & 0x4008) == 0x4008) {
                        /* Load width into a0 before the range check so it stays ready for func_80023168. */
                        register s32 w asm("a0") = width;
                        if (lo + w < col) {
                            continue;
                        }
                        {
                            /* Keep the signed Y difference and resulting delta in v1 and top/col-lo in v0. */
                            register s32 ydiff asm("v1") = (s16)savedY;
                            register s32 t asm("v0") = (s16)top;
                            s32 q;
                            register s32 cl asm("v0");
                            register s32 d asm("v1");
                            ydiff -= t;
                            q = w * ydiff / (s16)height;
                            cl = col - lo;
                            d = cl - q;
                            delta = d;
                            if ((s16)d > 0) {
                                break;
                            }
                            x -= d;
                        }
                        {
                            s16 ang = func_80023168(w, (s16)height);
                            D_1F80027C = ang;
                            if (ang < 64) {
                                D_1F80027C = ang + 192;
                            } else if (ang > 192) {
                                D_1F80027C = ang - 192;
                            }
                        }
                        {
                            Fix32 *pos = ((Obj *)p)->unk40;
                            s16 diff = startX - x;
                            pos->h.i -= diff;
                        }
                        col2 -= delta;
                        if (packed & 0xFF00) {
                            u16 dz;
                            if ((s16)height <= 0) {
                                u16 t = savedY - top;
                                dz = t - height;
                            } else {
                                dz = savedY - top;
                            }
                            if (dz >= 9) {
                                return 1;
                            }
                            ((Obj *)p)->y.h.i -= dz;
                            if (width) {
                                if ((s16)height <= 0) {
                                    ((Obj *)p)->unk40->h.i += lo + width - col2;
                                } else {
                                    /* Keep pos in v0 and lo-col2 in a0 to match the shared positive-height tail. */
                                    register Fix32 *pos asm("v0") = ((Obj *)p)->unk40;
                                    register s32 adj asm("a0") = lo - col2;
                                    pos->h.i += adj;
                                }
                            }
                            return 2;
                        }
                        return 1;
                    }
                } else {
                    if ((flags & 0x14) == 0x14) {
                        /* Keep the left-step next X in v1 across the retry check. */
                        register s32 nx asm("v1") = x - 1;
                        nx -= col - lo;
                        retries++;
                        x = nx;
                        if (retries >= 8) {
                            break;
                        }
                        {
                            s32 rm = savedMode;
                            if (rm != -1) {
                                /* Keep base/off/entry in a2/a1/v0 on the left retry so it stays distinct from the right retry. */
                                register s32 nx16 asm("v0") = (u32)nx << 16;
                                u8 **tp = savedTable;
                                register u8 *base asm("a2") = *tp;
                                register u32 off asm("a1") = *(u16 *)(base + 8);
                                register u16 *entry asm("v0");
                                base += off;
                                entry = (u16 *)base + ((nx16 >> 16) / 8);
                                off = *entry;
                                entry = (u16 *)(base + off);
                                D_1F800278 = entry;
                            } else {
                                register s32 argX asm("a0") = (u32)nx << 16;
                                D_1F800278 = (u16 *)func_80042654(argX >> 16, ((Obj *)p)->unk44->h.i);
                            }
                        }
                        if ((count = (s16)*D_1F800278++)) {
                            goto loop_top;
                        }
                        break;
                    } else if ((flags & 0x4004) == 0x4004) {
                        register s32 w asm("a0");
                        if (col < lo) {
                            continue;
                        }
                        /* Copy width into a0 after the range check so it precedes the savedY reload. */
                        w = width;
                        {
                            register s32 ydiff asm("v1") = (s16)savedY;
                            register s32 t asm("v0") = (s16)top;
                            s32 q;
                            register s32 cl asm("v0");
                            register s32 d asm("v1");
                            ydiff -= t;
                            q = w * ydiff / (s16)height;
                            cl = col - lo;
                            d = cl - q;
                            delta = d;
                            if ((s16)d < 0) {
                                break;
                            }
                            x -= d;
                        }
                        {
                            s16 ang = func_80023168(w, (s16)height);
                            D_1F80027C = ang;
                            if (ang < 64) {
                                D_1F80027C = ang + 192;
                            } else if (ang > 192) {
                                D_1F80027C = ang - 192;
                            }
                        }
                        {
                            Fix32 *pos = ((Obj *)p)->unk40;
                            s16 diff = startX - x;
                            pos->h.i -= diff;
                        }
                        col2 -= delta;
                        if (packed & 0xFF00) {
                            u16 dz;
                            if ((s16)height <= 0) {
                                u16 t = savedY - top;
                                dz = t - height;
                            } else {
                                dz = savedY - top;
                            }
                            if (dz >= 9) {
                                return 1;
                            }
                            ((Obj *)p)->y.h.i -= dz;
                            if (width) {
                                if ((s16)height <= 0) {
                                    ((Obj *)p)->unk40->h.i += lo + width - col2;
                                } else {
                                    register Fix32 *pos asm("v0") = ((Obj *)p)->unk40;
                                    register s32 adj asm("a0") = lo - col2;
                                    pos->h.i += adj;
                                }
                            }
                            return 2;
                        }
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* Look up collision height at (x, a2) for obj (stores lookup in D_1F800278) and run a probe routine; returns its s16 result. */
s16 func_800450FC(u8 *a0, s16 a1, s16 a2) {
    D_1F800278 = (u16 *)func_80042654(a1, *(s16 *)(*(u8 **)(a0 + 0x44) + 2));
    return func_80044B0C(a0, a1, a2, -1);
}

/* Report contact with a sloped span and store its adjusted direction. */
s32 func_80045174(Obj *obj, s32 x, s32 y) {
    s32 count, test;
    u8 unused[8]; /* Preserve the original stack frame. */
    u16 flags, packed;
    s16 top, height, width, delta;

    D_1F800278 = (u16 *)func_80042654((s16)x, obj->unk44->h.i);
    test = (s16)*D_1F800278++;
    count = test;
    goto check;
    do {
        flags = *D_1F800278++;
        count--;
        if (!(flags & 0x4000)) {
            D_1F800278 += 3;
            goto next;
        }
        if (flags & 0x10) {
            D_1F800278 += 3;
            goto next;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        packed = *D_1F800278++;
        if (!height) {
            goto next;
        }
        width = (packed >> 4) & 15;
        delta = y - top - height;
        if ((u16)(delta - 1) > -height) {
            if (delta > 0) {
                return 0;
            }
        } else {
            D_1F80027C = func_80023168(width, height);
            if (D_1F80027C < 64) {
                D_1F80027C += 192;
            } else if (D_1F80027C > 192) {
                D_1F80027C -= 192;
            }
            top += 8;
            if ((u16)(y - top - height - 1) > -height) {
                return 2;
            }
            return 1;
        }
next:
        test = (u32)count << 16;
check:
        ;
    } while (test != 0);
    return 0;
}

/* Record the first ground span with a surface at or below the probe. */
s16 func_80045310(obj, x, y)
    Obj *obj;
    s32 x;
    s16 y;
{
    s16 count, top, height, lo, width, column;
    /* Keep the interpolated surface in a2, reusing v0 for the quotient
       and then the signed difference from the probe. */
    register s16 surface __asm__("$6");
    s32 seen;
    register s16 delta __asm__("$2");
    u16 flags, packed;
    u8 unused[8]; /* Preserve the original frame size. */

    D_1F800278 = (u16 *)func_80042654((s16)x, obj->unk44->h.i);
    count = *D_1F800278++;
    if (!count) {
        return 0;
    }
    seen = 0;
    do {
        flags = *D_1F800278++;
        count--;
        if (flags & 0x10) {
            D_1F800278 += 3;
            continue;
        }
        if (!(flags & 1)) {
            D_1F800278 += 3;
            seen++;
            continue;
        }
        top = *D_1F800278++;
        if (seen && y > top + 16) {
            return 0;
        }
        height = *D_1F800278++;
        seen++;
        if (!height) {
            D_1F800278++;
            surface = top;
        } else {
            packed = *D_1F800278++;
            lo = packed & 15;
            width = (packed >> 4) & 15;
            if (!width) {
                continue;
            }
            column = (s16)x % 8;
            if (column < lo || lo + width < column) {
                continue;
            }
            {
                register s32 offset __asm__("$2") = height * (((s16)x - lo) % width) / width;
                surface = top + offset;
            }
        }
        delta = surface - y;
        if (delta <= 0) {
            D_1F80027E = height;
            D_1F800280 = top;
            D_1F800282 = flags;
            D_1F800284 = (flags & 0xE00) >> 9;
            return 1;
        }
    } while (count);
    return 0;
}

/* Test for a flat or sloped blocking surface at or above the probe. */
s16 func_80045570(obj, x, y)
    Obj *obj;
    s32 x;
    s16 y;
{
    s16 count, height, lo, width, column;
    /* Copy the signed top from v0 into t0 before the range test. */
    register s16 top __asm__("$8");
    /* Keep the interpolated surface in a2, reusing v0 for the quotient
       and then the signed difference from the probe. */
    register s16 surface __asm__("$6");
    register s16 delta __asm__("$2");
    u16 flags, packed;
    u8 unused[16]; /* Preserve the original frame size. */

    D_1F800278 = (u16 *)func_80042654((s16)x, obj->unk44->h.i);
    count = *D_1F800278++;
    if (!count) {
        return 0;
    }
    do {
        flags = *D_1F800278++;
        count--;
        if (!(flags & 2)) {
            D_1F800278 += 3;
            continue;
        }
        if (flags & 0x10) {
            D_1F800278 += 3;
            continue;
        }
        {
            register s32 level __asm__("$2") = (s16)*D_1F800278++;
            top = level;
            if (y < level - 16) {
                break;
            }
        }
        height = *D_1F800278++;
        if (!height) {
            D_1F800278++;
            surface = top;
        } else {
            packed = *D_1F800278++;
            lo = packed & 15;
            width = (packed >> 4) & 15;
            if (!width) {
                continue;
            }
            column = (s16)x % 8;
            if (column < lo || lo + width < column) {
                continue;
            }
            {
                register s32 offset __asm__("$2") = height * (((s16)x - lo) % width) / width;
                surface = top + offset;
            }
        }
        delta = surface - y;
        if (delta >= 0) {
            return 1;
        }
    } while (count);
    return 0;
}

/* Check the vertical collision spans at the given position. */
s32 func_80045780(s32 x, s32 y, s32 z) {
    s32 count, test;
    /* Keep the classification in the return register on all exits. */
    register s32 result __asm__("$2");
    u8 unused[8]; /* Preserve the original stack frame. */
    u16 flags;
    s16 top;
    s16 height;
    s16 delta;

    D_1F800278 = (u16 *)func_80042654((s16)x, (s16)z);
    /* Test the signed record count directly on entry. */
    test = (s16)*D_1F800278++;
    count = test;
    goto check;
    do {
        flags = *D_1F800278++;
        count--;
        if (!(flags & 0x4000)) {
            D_1F800278 += 3;
            goto next;
        }
        if (!(flags & 0x10)) {
            D_1F800278 += 3;
            goto next;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        D_1F800278++;
        delta = y - top - height;
        if ((u16)(delta - 1) > -height) {
            if (delta > 0) {
                result = 0;
                goto done;
            }
        } else {
            top += 8;
            if ((u16)(y - top - height - 1) > -height) {
                result = 2;
                goto done;
            }
            result = 1;
            goto done;
        }
next:
        /* Later checks use only the remaining count's low halfword. */
        test = (u32)count << 16;
check:
        ;
    } while (test != 0);
    result = 0;
done:
    return result;
}

/* Second entry point for the same span classification. */
s32 func_800458B0(s32 x, s32 y, s32 z) {
    s32 count, test;
    /* Keep the classification in the return register on all exits. */
    register s32 result __asm__("$2");
    u8 unused[8]; /* Preserve the original stack frame. */
    u16 flags;
    s16 top;
    s16 height;
    s16 delta;

    D_1F800278 = (u16 *)func_80042654((s16)x, (s16)z);
    /* Test the signed record count directly on entry. */
    test = (s16)*D_1F800278++;
    count = test;
    goto check;
    do {
        flags = *D_1F800278++;
        count--;
        if (!(flags & 0x4000)) {
            D_1F800278 += 3;
            goto next;
        }
        if (!(flags & 0x10)) {
            D_1F800278 += 3;
            goto next;
        }
        top = *D_1F800278++;
        height = *D_1F800278++;
        D_1F800278++;
        delta = y - top - height;
        if ((u16)(delta - 1) > -height) {
            if (delta > 0) {
                result = 0;
                goto done;
            }
        } else {
            top += 8;
            if ((u16)(y - top - height - 1) > -height) {
                result = 2;
                goto done;
            }
            result = 1;
            goto done;
        }
next:
        /* Later checks use only the remaining count's low halfword. */
        test = (u32)count << 16;
check:
        ;
    } while (test != 0);
    result = 0;
done:
    return result;
}

/* Project an object position with the GTE and output its screen coordinates and depth. */
s32 func_800459E0(Obj *obj, s32 *screen, s32 *depth) {
    D_1F800060.x = obj->x.h.i;
    D_1F800060.y = obj->y.h.i;
    if (*(s32 *)&D_8009BCC8 == 0x10005 && D_1F8001D4->unk4C != 3) {
        D_1F800060.z = obj->z.h.i >> 2;
    } else {
        D_1F800060.z = obj->z.h.i;
    }
    SetRotMatrix(&D_1F8000C0);
    SetTransMatrix(&D_1F8000C0);
    gte_ldv0(&D_1F800060);
    gte_rtps();
    gte_stflg(&D_1F80008C);
    if (D_1F80008C < 0) {
        return 1;
    }
    gte_stsxy(screen);
    gte_stszotz(depth);
    return 0;
}

/* Returns 1 if a 4-vertex primitive is (probably) on screen: some y < 224 and some x < 320. */
s32 func_80045AF8(u8 *p) {
    if (*(u16 *)(p + 0xA) < 0xE0 || *(u16 *)(p + 0x12) < 0xE0 ||
        *(u16 *)(p + 0x1A) < 0xE0 || *(u16 *)(p + 0x22) < 0xE0) {
        if (*(u16 *)(p + 0x8) < 0x140 || *(u16 *)(p + 0x10) < 0x140 ||
            *(u16 *)(p + 0x18) < 0x140 || *(u16 *)(p + 0x20) < 0x140) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Insert prim into ordering table at depth a2+z (clamped >=0) if within OT bounds (0xCA0 bytes from D_1F8001E0). Returns 0 on success, 1 if out of range. */
s32 func_80045BA4(u32 *prim, u8 *ot, s32 a2, s32 z, u32 flag) {
    a2 *= 4;
    a2 += (s16)z * 4;
    if (a2 < 0) {
        a2 = 0;
    }
    a2 += (s32)ot;
    if ((u32)((u8 *)a2 - D_1F8001E0) >= 0xCA0) {
        return 1;
    }
    {
        u32 tmp = *(u32 *)a2;
        *(u32 *)a2 = (u32)prim;
        *prim = tmp | flag;
    }
    return 0;
}

/* Insert prim into ordering table at depth z (clamped >=0) if within OT bounds. Returns 0 on success, 1 if out of range. */
s32 func_80045C00(u32 *prim, u8 *ot, s32 unused, s32 z, u32 flag) {
    z = (s16)z * 4;
    if (z < 0) {
        z = 0;
    }
    z += (s32)ot;
    if ((u32)((u8 *)z - D_1F8001E0) >= 0xCA0) {
        return 1;
    }
    {
        u32 tmp = *(u32 *)z;
        *(u32 *)z = (u32)prim;
        *prim = tmp | flag;
    }
    return 0;
}

/* Set up a POLY_FT4 (code 0x2D) from obj: semi-trans from obj[0xD] bit7, copy UVs/clut/tpage from src, offset tpage by obj+0x1E, optional clut override. */
void func_80045C54(u8 *obj, u8 *prim, u8 *src) {
    prim[7] = 0x2D;
    SetSemiTrans(prim, obj[0xD] >> 7);
    *(u32 *)(prim + 0xC) = *(u32 *)(src + 0);
    *(u32 *)(prim + 0x14) = *(u32 *)(src + 4);
    *(u16 *)(prim + 0x1C) = *(u16 *)(src + 8);
    *(u16 *)(prim + 0x24) = *(u16 *)(src + 0xC);
    *(u16 *)(prim + 0x16) += *(u16 *)(obj + 0x1E);
    if (obj[0xD] & 1) {
        *(u16 *)(prim + 0xE) = *(u16 *)(obj + 8);
    }
}
