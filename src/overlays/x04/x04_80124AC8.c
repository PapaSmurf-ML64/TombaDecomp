#include "common.h"
#include "agentS_obj.h"

s16 func_80044620(u8 *, s16, s16);
extern void *D_801338C0[];
extern u16 D_801303D0[];

extern Pair16 D_800771FC[], D_800772A4[];
extern s16 D_801303F0[];

/* Ascend, patrol around the starting position, then approach the saved landing point. */
void func_80124AC8(Obj *obj) {
    SVec2 from, to;
    s16 offset, range;
    u16 angle;
    s32 dy;

    switch (obj->unk7) {
    case 0:
        if (obj->unkB4) {
            obj->unk22 = 240;
            *(u16 *)obj->padBC = 1;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
            obj->unk7 = 4;
        } else {
            obj->unk22 = 48;
            obj->unkB4 = 1;
            *(u16 *)obj->padBC = 1;
            *(u16 *)((u8 *)obj + 0xAC) = 22;
            obj->unk24 = D_801338C0[22];
            func_800229FC(obj);
            obj->unk28 = D_800771FC;
            obj->unk7++;
        }
        break;
    case 1:
        if (!--obj->unk22) {
            *(u16 *)obj->padBC = 1;
            obj->unk80 = 0;
            obj->unk82 = 0;
#ifndef VERSION_JP
            obj->unk22 = 0;
#endif
            *(u16 *)((u8 *)obj + 0xAC) = 23;
            obj->unk24 = D_801338C0[23];
            func_800229FC(obj);
            obj->unk7++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
        break;
    case 2:
        obj->y.w += obj->unk82 * 256;
        obj->unk82 -= 16;
#ifndef VERSION_JP
        obj->unk22++;
#endif
        if (obj->unk82 <= -512 || func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i - 24)) {
            *(u16 *)obj->padBC = 1;
            obj->unk7++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
        break;
    case 3:
        obj->y.w += obj->unk82 * 256;
        obj->unk82 += 16;
#ifndef VERSION_JP
        obj->unk22++;
#endif
        if (obj->unk82 >= 0 || func_80044620((u8 *)obj, obj->unk40->h.i, obj->y.h.i - 24)) {
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
            *(u16 *)obj->padBC = 1;
#ifdef VERSION_JP
            obj->unk22 = 240;
#else
            obj->unk22 = 240 - obj->unk22 % 40;
#endif
            obj->unk7++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
        break;
    case 4:
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 56;
#ifdef VERSION_JP
            *(u16 *)&obj->unkCC ^= 1;
#endif
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
        if (!--obj->unk22) {
            obj->unk20 = 240;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
#ifdef VERSION_JP
            if (obj->unkC4 < obj->unk40->h.i) {
                obj->unk2E = 0;
            } else {
                obj->unk2E = 1;
            }
#endif
            obj->unk7 = 9;
        }
        if (obj->unk22 == 180 || obj->unk22 == 60) {
            s16 near;
            s32 dy, trigger;

            if (obj->unk44->h.i != D_800A53DC[1]) {
                trigger = 0;
            } else {
                near = 0;
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128 && (s16)(func_80022570() & 15) < 12) {
                    near = 1;
                } else if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (s16)(func_80022570() & 15) < 6) {
                    near = 1;
                }
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                trigger = near == 1 && (u16)dy < 248;
            }
            if (trigger) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unk7 = 0;
            } else {
#ifdef VERSION_JP
                obj->unk30 = obj->x.w;
                obj->unk34 = obj->y.w;
                *(volatile s32 *)&obj->unk38 = obj->z.w;
#else
                obj->unk30 = obj->x.h.i;
                obj->unk34 = obj->y.h.i;
                obj->unk38 = obj->z.h.i;
#endif
                switch (D_801303F0[func_80022570() & 15]) {
                case 0:
                    obj->unk2E = 1;
                    obj->unkBA = (func_80022570() & 1) * 32 + 32;
                    *(u16 *)obj->padBC = 56;
                    obj->unk28 = D_8007722C;
                    *(u16 *)((u8 *)obj + 0xAC) = 6;
                    obj->unk24 = D_801338C0[6];
                    func_800229FC(obj);
                    obj->unk22 = 180;
                    obj->unk7++;
                    break;
                case 1:
                    obj->unk2E = 0;
                    obj->unkBA = (func_80022570() & 1) * 32 + 32;
                    *(u16 *)obj->padBC = 56;
                    obj->unk28 = D_8007722C;
                    *(u16 *)((u8 *)obj + 0xAC) = 6;
                    obj->unk24 = D_801338C0[6];
                    func_800229FC(obj);
                    obj->unk22 = 180;
                    obj->unk7++;
                    break;
                case 2:
                    break;
                }
            }
        }
        break;
    case 5: {
#ifdef VERSION_JP
        offset = obj->unk2E ? -32 : 32;
        range = ((obj->unk40->w - obj->unk30) >> 16) + obj->unkBA;
        if (!--obj->unk22 || (u16)range > obj->unkBA * 2 ||
            func_80044620((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 24)) {
            obj->unk22 = 40;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
            obj->unk7++;
        }
        func_80022618(obj, obj->unk2E);
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
#else
        u16 current;
        s32 start;
        u16 radius;

        /* Loading the radius on each axis path keeps one shared subtraction. */
        offset = obj->unk2E ? -32 : 32;
        if (*(s16 *)&D_1F8001C8) {
            start = obj->unk38;
            current = obj->z.h.i;
            radius = obj->unkBA;
        } else {
            start = obj->unk30;
            current = obj->x.h.i;
            radius = obj->unkBA;
        }
        range = radius + (current - start);
        if (!--obj->unk22 || (u16)range < obj->unkBA * 2 ||
            *(u16 *)&obj->padBF[1] != *(s16 *)&D_1F8001C8 ||
            func_80044620((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 24)) {
            obj->unk22 = 40;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
            obj->unk7++;
        }
        func_80022618(obj, obj->unk2E);
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
#endif
        break;
    }
    case 6:
        if (!--obj->unk22) {
            obj->unk22 = 120;
            *(u16 *)obj->padBC = 1;
            obj->unk28 = D_800772A4;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
#ifdef VERSION_JP
            *(u16 *)&obj->unkCC = 0;
#endif
            obj->unk7++;
        }
        break;
    case 7:
        if (!--obj->unk22) {
            s16 near;
            s32 dy, trigger;

            if (obj->unk44->h.i != D_800A53DC[1]) {
                trigger = 0;
            } else {
                near = 0;
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128 && (s16)(func_80022570() & 15) < 12) {
                    near = 1;
                } else if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (s16)(func_80022570() & 15) < 6) {
                    near = 1;
                }
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                trigger = near == 1 && (u16)dy < 248;
            }
            if (trigger) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unk7 = 0;
            } else {
                obj->unk28 = D_8007722C;
                obj->unk2E ^= 1;
                *(u16 *)((u8 *)obj + 0xAC) = 6;
                obj->unk24 = D_801338C0[6];
                func_800229FC(obj);
                obj->unk7++;
            }
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            *(u16 *)&obj->unkCC ^= 1;
            *(u16 *)((u8 *)obj + 0xAC) = 7;
            obj->unk24 = D_801338C0[7];
            func_800229FC(obj);
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
        func_800225F0(obj, *(u16 *)&obj->unkCC);
        break;
    case 8: {
        s16 dx;

        offset = obj->unk2E ? -32 : 32;
#ifdef VERSION_JP
        dx = (obj->x.w - obj->unk30) >> 16;
#else
        if (*(s16 *)&D_1F8001C8) {
            dx = obj->z.h.i - obj->unk38;
        } else {
            dx = obj->x.h.i - obj->unk30;
        }
#endif
        range = dx + 4;
        if ((u16)range < 8 || func_80044620((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 24)) {
            obj->unk22 = 60;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
#ifdef VERSION_JP
            if (obj->unkC4 < obj->unk40->h.i) {
                obj->unk2E = 0;
            } else {
                obj->unk2E = 1;
            }
#endif
            obj->unk7++;
        }
        func_80022618(obj, obj->unk2E);
        break;
    }
    case 9: {
#ifdef VERSION_JP
        from.x = obj->unk40->h.i;
        from.y = obj->y.h.i;
        to.x = obj->unkC4;
        to.y = *(u16 *)&obj->unkC6 - 56;
        if (from.x > to.x) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        angle = (func_8002331C(from, to) + 256) & 0xF8;
        obj->unk40->w += func_8002296C(angle, 512) * 256;
        obj->y.w += func_8002293C(angle, 512) * 256;
        offset = obj->unkC4 - obj->unk40->h.i + 4;
        if ((u16)offset < 8) {
            obj->unk40->h.i = obj->unkC4;
            obj->unk20 = 300;
            obj->unk7++;
        }
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
#else
        s16 dx;

        if (!*(s16 *)&D_1F8001C8) {
            dx = obj->unkC4 - obj->unk40->h.i;
        } else {
            dx = *(u16 *)obj->padC8 - obj->unk40->h.i;
        }
        offset = dx + 8;
        if ((u16)offset < 16) {
            obj->unk20 = 300;
            obj->unk7++;
        } else {
            from.x = obj->unk40->h.i;
            if (!*(s16 *)&D_1F8001C8) {
                to.x = obj->unkC4;
            } else {
                to.x = *(u16 *)obj->padC8;
            }
            from.y = obj->y.h.i;
            to.y = *(u16 *)&obj->unkC6 - 56;
            if (from.x > to.x) {
                obj->unk2E = 1;
                obj->unk40->h.i -= 2;
            } else {
                obj->unk2E = 0;
                obj->unk40->h.i += 2;
            }
            angle = func_8002331C(from, to) + 256;
            obj->y.w += func_8002293C(angle & 0xF8, 512) * 256;
            if (!--*(u16 *)obj->padBC) {
                *(u16 *)obj->padBC = 40;
                if (*(u16 *)&obj->padC8[2]) {
                    func_8001FFE8(18);
                }
            }
        }
#endif
        break;
    }
    case 10:
        obj->y.w += ((*(u16 *)&obj->unkC6 << 16) - obj->y.w) >> 6;
        if (!--*(u16 *)obj->padBC) {
            *(u16 *)obj->padBC = 40;
            if (*(u16 *)&obj->padC8[2]) {
                func_8001FFE8(18);
            }
        }
        if ((u16)(*(u16 *)&obj->unkC6 - obj->y.h.i + 2) < 4) {
            if (func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 24))) {
                obj->unkB4 = 0;
                obj->unk6 = D_801303D0[func_80022570() & 15];
                obj->unk7 = 0;
                if (obj->unk44->h.i == D_800A53DC[1]) {
                    dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                    if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (u16)dy < 248) {
                        obj->unk6 = 4;
                        obj->unk7 = 0;
                    }
                }
            } else {
                obj->unk6 = 3;
                obj->unk7 = 0;
            }
        } else if (!--obj->unk20) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        }
        break;
    }
}

extern void *D_801338C8, *D_801338DC;

/* Restart the animation on a timer and choose the next action by player distance. */
void func_80125714(Obj *obj) {
    s16 near;
    s32 trigger;
    s32 dy;

    switch (obj->unk7) {
    case 0:
        obj->unk20 = obj->unkB4 ? 160 : 200;
        obj->unk22 = 1;
        obj->unkB4 = 0;
        obj->unk7++;
        /* Fall through. */
    case 1:
        if (!--obj->unk22) {
            /* Store the animation number before reading the table. */
            if (!obj->unkB4) {
                *(u16 *)((u8 *)obj + 0xAC) = 2;
                obj->unk24 = D_801338C8;
                func_800229FC(obj);
                obj->unk22 = 50;
            } else {
                *(u16 *)((u8 *)obj + 0xAC) = 7;
                obj->unk24 = D_801338DC;
                func_800229FC(obj);
                obj->unk22 = 40;
            }
        }
        if (!--obj->unk20) {
            if (obj->unk44->h.i != D_800A53DC[1]) {
                trigger = 0;
            } else {
                near = 0;
                if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 64) < 128 && (s16)(func_80022570() & 15) < 12) {
                    near = 1;
                } else if ((u16)(D_800A53D8[1] - obj->unk40->h.i + 128) < 256 && (s16)(func_80022570() & 15) < 6) {
                    near = 1;
                }
                dy = (u16)D_800A53AE - (u16)obj->y.h.i + 48;
                trigger = near == 1 && (u16)dy < 248;
            }
            if (trigger) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unk7 = 0;
            } else {
                u16 action = D_801303D0[func_80022570() & 15];
                obj->unk7 = 0;
                obj->unk6 = action;
            }
        }
        break;
    }
}

/* Rise, accelerate toward the player, then rebound and return to action 3. */
void func_80125938(Obj *obj) {
    s32 blocked;
    SVec2 from, to;

    switch (obj->unk7) {
    case 0:
        if (obj->unk40->h.i >= D_800A53D8[1]) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        *(u16 *)((u8 *)obj + 0xCC) = obj->unk2E;
        obj->unk22 = 56;
        *(u16 *)((u8 *)obj + 0xAC) = 20;
        obj->unk24 = D_801338C0[20];
        func_800229FC(obj);
        if (*(u16 *)&obj->padC8[2]) {
            func_8001FFE8(19);
        }
        obj->unk7++;
        break;
    case 1:
        if (!--obj->unk22) {
            obj->unk82 = -1024;
            obj->unk22 = 56;
            obj->unk80 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 1;
            obj->unk24 = D_801338C0[1];
            func_800229FC(obj);
            obj->unk7++;
        }
        break;
    case 2:
        if (obj->unk82 >= 0) {
            obj->unk22 = 30;
            obj->unk7++;
        }
        obj->unk82 += 32;
        obj->y.w += obj->unk82 * 256;
        break;
    case 3:
        if (!--obj->unk22) {
            obj->unk22 = 120;
            obj->unkB6 = 0;
            *(u16 *)((u8 *)obj + 0xAC) = 13;
            obj->unk24 = D_801338C0[13];
            func_800229FC(obj);
            from.x = obj->unk40->h.i;
            from.y = obj->y.h.i;
            to.x = D_800A53D8[1];
            to.y = D_800A53AE;
            *(u16 *)&obj->unkBE = func_8002331C(from, to) + 256;
            if (obj->unk40->h.i >= D_800A53D8[1]) {
                obj->unk2E = 1;
            } else {
                obj->unk2E = 0;
            }
            obj->unk7++;
        }
        break;
    case 4:
        obj->unk40->w += func_8002296C(*(u16 *)&obj->unkBE & 0xF8, obj->unkB6) * 256;
        obj->y.w += func_8002293C(*(u16 *)&obj->unkBE & 0xF8, obj->unkB6) * 256;
        if (obj->unkB6 < 1024) {
            obj->unkB6 += 32;
        }
        if (--obj->unk22) {
            if (func_80044620((u8 *)obj, obj->unk40->h.i + 32, obj->y.h.i + 24) ||
                func_80044620((u8 *)obj, obj->unk40->h.i - 32, obj->y.h.i + 24)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (!blocked
#ifndef VERSION_JP
                && *(u16 *)&obj->padBF[1] == *(s16 *)&D_1F8001C8
#endif
            ) {
                break;
            }
        }
#ifndef VERSION_JP
        if (*(u16 *)&obj->padBF[1] != *(s16 *)&D_1F8001C8) {
            obj->unk80 = 0;
        } else
#endif
        if (!obj->unk2E) {
            obj->unk80 = 768;
        } else {
            obj->unk80 = -768;
        }
        obj->unk82 = -1024;
        obj->unk20 = 30;
        *(u16 *)((u8 *)obj + 0xAC) = 14;
        obj->unk24 = D_801338C0[14];
        func_800229FC(obj);
        obj->unk7++;
        break;
    case 5:
        obj->unk40->w += obj->unk80 * 256;
        obj->y.w += obj->unk82 * 256;
        if (--obj->unk20) {
#ifdef VERSION_JP
            break;
#else
            if (func_80044620((u8 *)obj, obj->unk40->h.i + 32, obj->y.h.i + 24) ||
                func_80044620((u8 *)obj, obj->unk40->h.i - 32, obj->y.h.i + 24)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (!blocked && *(u16 *)&obj->padBF[1] == *(s16 *)&D_1F8001C8) {
                break;
            }
#endif
        }
        obj->unk0 = 1;
        obj->unk20 = 1;
        obj->unk7++;
        break;
    case 6:
        if (--obj->unk20) {
#ifdef VERSION_JP
            break;
#else
            if (func_80044620((u8 *)obj, obj->unk40->h.i + 32, obj->y.h.i + 24) ||
                func_80044620((u8 *)obj, obj->unk40->h.i - 32, obj->y.h.i + 24)) {
                blocked = 1;
            } else {
                blocked = 0;
            }
            if (!blocked && *(u16 *)&obj->padBF[1] == *(s16 *)&D_1F8001C8) {
                break;
            }
#endif
        }
#ifdef VERSION_JP
        if (obj->unkC4 < obj->unk40->h.i) {
            obj->unk2E = 0;
        } else {
            obj->unk2E = 1;
        }
#else
        if (!*(s16 *)&D_1F8001C8) {
            if (obj->unkC4 < obj->unk40->h.i) {
                obj->unk2E = 0;
            } else {
                obj->unk2E = 1;
            }
        } else {
            if (*(u16 *)obj->padC8 < obj->unk40->h.i) {
                obj->unk2E = 0;
            } else {
                obj->unk2E = 1;
            }
        }
#endif
        obj->unk5 = 0;
        obj->unk6 = 3;
        obj->unk7 = 0;
        obj->unkB4 = 1;
        break;
    }
}

extern void *D_80133920;

/* Initialize the bounds or restart animation 24 in the active substates. */
void func_80125F00(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6C = 20;
        obj->unk6E = 40;
        obj->unk70 = 0;
        obj->unk72 = 20;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        func_80029734(2, 6);
        obj->unk6++;
        break;
    /* Explicit idle cases retain the eight-entry switch table. */
    case 1:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
    case 4:
    case 7:
        *(u16 *)((u8 *)obj + 0xAC) = 24;
        obj->unk24 = D_80133920;
        func_800229FC(obj);
        break;
    }
}

void func_801246D0(Obj *obj);
void func_80124804(Obj *obj);
void func_80124958(Obj *obj);

/* Dispatch the current action and ease toward one of two depths. */
void func_80125FB4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        func_801246D0(obj);
        if (!func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 24))) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        }
        break;
    case 1:
        func_80124804(obj);
        if (!func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 24))) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        }
        break;
    case 2:
        func_80124958(obj);
        if (!func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 24))) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        }
        break;
    case 3:
        func_80124AC8(obj);
        break;
    case 4:
        func_80125714(obj);
        break;
    }
#ifdef VERSION_JP
    if (*(s16 *)&D_1F8001C8) {
        if (obj->unkC4 != obj->unk44->h.i) {
            obj->unk44->h.i += (obj->unkC4 - obj->unk44->h.i) >> 4;
        }
    } else {
        if (*(u16 *)obj->padC8 != obj->unk44->h.i) {
            obj->unk44->h.i += (*(u16 *)obj->padC8 - obj->unk44->h.i) >> 4;
        }
    }
#else
    if (!*(s16 *)&D_1F8001C8) {
        u16 target = *(u16 *)obj->padC8;
        s32 step;

        if (target != obj->unk44->h.i) {
            step = (target - obj->unk44->h.i) >> 4;
            if ((u32)(step + 1) < 3) {
                obj->unk44->h.i = target;
            } else {
                obj->unk44->h.i += step;
            }
        }
    } else {
        u16 target = obj->unkC4;
        s32 step;

        if (target != obj->unk44->h.i) {
            step = (target - obj->unk44->h.i) >> 4;
            if ((u32)(step + 1) < 3) {
                obj->unk44->h.i = target;
            } else {
                obj->unk44->h.i += step;
            }
        }
    }
#endif
}

extern Pair16 D_800772B0[];
s32 func_8011DF28(Obj *);

/* Initialize the actor and dispatch patrol, attack, reaction and falling states. */
void func_80126104(Obj *obj) {
    s32 dx;
    s32 model;
    u16 x, y, z, axis;
    s32 offset;

    switch (obj->unk4) {
    case 0:
        obj->unk98 = 4;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 10;
        obj->unk72 = 30;
        obj->unk0 = 1;
        obj->unk1E = 1;
        obj->unkD = 1;
        obj->unk8 = GetClut(224, 496);
        obj->unkA = 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        *(u16 *)((u8 *)obj + 0xAC) = 21;
        obj->unk24 = D_801338C0[21];
        func_800229FC(obj);
#ifdef VERSION_JP
        model = D_1F8002DC[0];
        obj->unk28 = D_800771FC;
        obj->unkF = -9;
        obj->unk4++;
        obj->unk20 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
        obj->unkB4 = 0;
        obj->unk3C = model;
        obj->unkC4 = obj->unk40->h.i;
        *(u16 *)&obj->unkC6 = obj->y.h.i;
        *(u16 *)obj->padC8 = obj->unk44->h.i;
        *(u16 *)&obj->padC8[2] = 0;
        obj->unk64 = 4096;
#else
        model = D_1F8002DC[0];
        y = obj->y.h.i;
        z = obj->z.h.i;
        /* The byte-pointer casts keep the motion table and scale stores in order. */
        *(void **)(u8 *)&obj->unk28 = D_800771FC;
        obj->unkF = -9;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
        obj->unk4++;
        axis = D_1F8001C8;
        x = obj->x.h.i;
        obj->unk20 = 1;
        obj->unkB4 = 0;
        *(u16 *)&obj->padC8[2] = 0;
        *(s32 *)(u8 *)&obj->unk64 = 4096;
        obj->unk3C = model;
        obj->unkC4 = x;
        *(u16 *)&obj->unkC6 = y;
        *(u16 *)obj->padC8 = z;
        *(u16 *)&obj->padBF[1] = axis;
#endif
        break;
    case 1:
        if (D_8009BCAA) {
            func_8011DF28(obj);
            break;
        }
        if (!obj->unk9E) {
            switch (obj->unk5) {
            case 0:
                func_80125FB4(obj);
                break;
            case 1:
                func_80125938(obj);
                break;
            }
        } else if (!obj->pad9F[0]) {
            obj->unkD2 = obj->unk40->h.i;
            obj->pad9F[0] = 15;
        } else {
            dx = func_80022570() & 3;
            obj->unk40->h.i = (s16)(obj->unkD2 - 2) + dx;
            if (!--obj->pad9F[0]) {
                obj->unk9E = 0;
                obj->unk40->h.i = obj->unkD2;
            }
        }
        if (func_8011DF28(obj)) {
            func_80022A50(obj);
            *(u16 *)&obj->padC8[2] = 1;
        } else {
            *(u16 *)&obj->padC8[2] = 0;
        }
        if (D_800A53DC[1] >= obj->unk44->h.i) {
            obj->unk8 = GetClut(224, 496);
        } else {
            obj->unk8 = GetClut(224, 498);
        }
#ifndef VERSION_JP
        *(u16 *)&obj->padBF[1] = D_1F8001C8;
#endif
        break;
    case 2:
        if (D_8009BCAA) {
            func_8011DF28(obj);
            break;
        }
        switch (obj->unk5) {
        case 0:
            switch (obj->unk6) {
            case 0:
                obj->unk20 = 120;
                obj->unk22 = 1;
                *(u16 *)((u8 *)obj + 0xAC) = 16;
                obj->unk24 = D_801338C0[16];
                func_800229FC(obj);
                obj->unk28 = D_800772B0;
                obj->unk6++;
                break;
            case 1:
                if (!--obj->unk20) {
                    *(u16 *)((u8 *)obj + 0xAC) = 23;
                    obj->unk24 = D_801338C0[23];
                    func_800229FC(obj);
                    obj->unk6++;
                }
                offset = obj->unk2E ? -16 : 16;
                if (!func_80044620((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i + 24)) {
                    func_800225B0(obj, 0);
                    obj->unk22++;
                }
                break;
            case 2:
                if (obj->unkB4) {
                    if (!--obj->unk22) {
                        obj->unk0 = 1;
                        obj->unk4 = 1;
                        obj->unk5 = 0;
                        obj->unk6 = 3;
                        obj->unk7 = 0;
                    }
                    func_800225B0(obj, 1);
                } else if (!--obj->unk22) {
                    obj->unk0 = 1;
                    obj->unk4 = 1;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                    obj->unk7 = 0;
                }
                break;
            }
            if (func_8011DF28(obj)) {
                func_80022A50(obj);
                *(u16 *)&obj->padC8[2] = 1;
            } else {
                *(u16 *)&obj->padC8[2] = 0;
            }
            break;
        case 1:
            func_80125F00(obj);
            if (func_8011DF28(obj)) {
                func_80022A50(obj);
                *(u16 *)&obj->padC8[2] = 1;
            } else {
                *(u16 *)&obj->padC8[2] = 0;
            }
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                obj->unkB = 1;
                obj->unkF = 4;
                obj->unk82 = -1024;
                obj->unk28 = D_800771FC;
                obj->unk6++;
                *(u16 *)((u8 *)obj + 0xAC) = 24;
                obj->unk24 = D_801338C0[24];
                func_800229FC(obj);
                break;
            case 1:
                func_80022618(obj, (u16)(1 - obj->unk2E));
                obj->unk82 += 64;
                if (obj->unk82 > 1024) {
                    obj->unk82 = 1024;
                }
                obj->y.w += obj->unk82 * 256;
                break;
            }
            if (obj->unk2E & 1) {
                obj->unk8C = (obj->unk8C + 20) & 255;
            } else {
                obj->unk8C = (obj->unk8C - 20) & 255;
            }
            if (!func_8011DF28(obj)) {
                obj->unk4 = 3;
            }
            func_80022A50(obj);
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Read the selected progress flag bit (flag IDs are nonnegative). */
s32 func_8012672C(s32 flag) {
    s32 index = flag / 8;
    s32 shift = flag % 8;
    return D_8009C264[index] & (1U << shift);
}

/* Set the selected progress bit in the flag table. */
void func_80126760(s32 flag) {
    s32 index = flag / 8 + 0x58;
    s32 shift = flag % 8;
    D_8009C20C[index] = D_8009C20C[index] | (1U << shift);
}
