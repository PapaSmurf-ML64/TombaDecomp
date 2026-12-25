#include "common.h"
#include "agentS_obj.h"

extern void *D_80138D70, *D_80138D74, *D_80138D78;

/* Sequence three effects, award item 20 if missing, then release the player and move left. */
void func_8012C330(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->unk6) {
    case 0:
        func_80022474(obj);
        *(s16 *)&obj->unkAC = 5;
        obj->unk24 = D_80138D70;
        func_800229FC(obj);
        obj->unk90 = func_800307AC(6, 7, &pos);
        obj->unk6++;
        break;
    case 1:
    case 5:
    case 9:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk6++;
        }
        break;
    case 2:
        func_8001E31C(173, 0);
        obj->unk20 = 300;
        obj->unk6++;
        break;
    case 3:
    case 7:
        if (!--obj->unk20) {
            obj->unk6++;
        }
        break;
    case 4:
        obj->unk90 = func_800307AC(6, 8, &pos);
        obj->unk6++;
        break;
    case 6:
#ifdef VERSION_JP
        func_80029788(20, 1, 1);
        obj->unk20 = 80;
        obj->unk6++;
#else
        obj->unk6++;
        if (!D_8009C40C[20]) {
            func_80029788(20, 1, 1);
            obj->unk20 = 80;
            obj->unk22 = 1;
        } else {
            obj->unk20 = 1;
            obj->unk22 = 0;
        }
#endif
        break;
    case 8:
        *(s16 *)&obj->unkAC = 6;
        obj->unk24 = D_80138D74;
        func_800229FC(obj);
#ifdef VERSION_JP
        obj->unk90 = func_800307AC(6, 9, &pos);
        obj->unk6++;
#else
        /* Keep the phase change ahead of the effect arguments. */
        do {
            obj->unk6++;
        } while (0);
        obj->unk90 = func_800307AC(6, 9, &pos);
#endif
        break;
    case 10: {
        /* Separate player and actor writes. GCC otherwise reorders the stores
           and puts the reused value in v1 instead of v0. */
        register s32 value __asm__("v0");
        do {
            value = 1;
            D_800A539C = value;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            value = -512;
        } while (0);
        do {
            obj->unk82 = value;
            value = 1;
            obj->unk2E = value;
            value = obj->unk6;
            *(s16 *)&obj->unkAC = 7;
            obj->unk6 = value + 1;
        } while (0);
        obj->unk24 = D_80138D78;
        func_800229FC(obj);
    }
        /* fall through */
    case 11:
        func_80022A50(obj);
        obj->x.h.i -= 4;
        obj->unk82 += 16;
        if (obj->unk82 > 768) {
            obj->unk82 = 768;
        }
        obj->y.w += obj->unk82 << 8;
        if (!obj->unk1) {
            obj->unk4 = 3;
        }
        break;
    }
}

extern u8 D_8009C1B9;
extern u8 D_8009C26B;
extern void *volatile D_80138D7C;

void func_8012BCCC(Obj *);
void func_8012C110(Obj *);
void func_8012BF60(Obj *);

/* Initialize the actor and dispatch its current event phase. */
void func_8012C5D0(Obj *obj) {
    /* Preserve initialization order across the scratchpad model read. */
    volatile Obj *init = obj;
    s32 model;

    switch (obj->unk4) {
    case 0:
        if (D_8009C1B9 == 0xFF) {
            obj->unk4 = 3;
            break;
        }
        init->unk0 = 2;
        init->unk6C = 10;
        init->unk6E = 20;
        init->unk70 = 16;
        init->unk72 = 32;
        init->unk2E = 1;
        model = D_1F8002D0;
        init->unk1E = 1;
        init->unkF = -9;
        init->unkD = 0;
#ifndef VERSION_JP
        init->unk22 = 0;
#endif
        init->unk6A = 0;
        init->unkA = 0;
        init->unk69 = 0;
        init->unk68 = 0;
        init->unk8C = 0;
        *(volatile s16 *)&init->unkAC = 8;
        init->unk3C = model;
        obj->unk24 = D_80138D7C;
        func_800229FC(obj);
        obj->unk4++;
        obj->unk5 = D_8009C26B;
        if (obj->unk5 == 2) {
            obj->x.h.i = 2114;
            obj->y.h.i = -910;
        }
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_8012BCCC(obj);
            break;
        case 1:
            {
                SPos pos;
                /* Finish the copy before taking its address for the effect. */
                do {
                    pos = *(SPos *)&obj->x;
                } while (0);

                switch (obj->unk6) {
                case 0:
                    func_80022474(obj);
                    *(s16 *)&obj->unkAC = 5;
                    obj->unk6++;
                    obj->unk24 = D_80138D70;
                    func_800229FC(obj);
                    D_8009C26B = 2;
                    obj->unk90 = func_800307AC(6, 4, &pos);
                    break;
                case 1:
                    func_80022A50(obj);
                    if (obj->unk90->unk4 == 2) {
                        obj->unk90->unk4 = 3;
#ifdef VERSION_JP
                        D_8009BCA7 = 0;
                        D_8009BCAA = 0;
                        D_800A539C = 1;
                        D_800A539D = 0;
                        D_800A539E = 0;
                        obj->unk6 = 0;
#else
                        obj->unk6 = 1;
                        obj->unk68 = 1;
#endif
                        obj->unk5++;
                    }
                    break;
                }
            }
            break;
        case 2:
            func_8012C110(obj);
            break;
        case 3:
            func_8012C330(obj);
            break;
        case 4:
            func_8012BF60(obj);
            break;
        }
        break;
    case 2:
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Test the vertical probes and the horizontal movement limits. */
s32 func_8012C868(Obj *obj) {
    u32 hit;

    switch (obj->unk7C & 7) {
    case 1:
    case 3:
        /* Test only the low half of the probe result without sign extension. */
        hit = (u32)func_80043D2C((u8 *)obj, obj->unk40->h.i, (s16)(obj->y.h.i - 16)) << 16;
        break;
    case 5:
    case 7:
        if (obj->unk69 == 1) {
            obj->unk69 = 0;
            hit = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk69 = 0;
            hit = 1;
        } else {
            hit = 0;
        }
        break;
    default:
        goto bounds;
    }
    if (hit) {
        return 1;
    }
bounds:
    if (obj->unk2E & 1) {
        if (obj->x.h.i < (s16)obj->unkB6) {
            return 1;
        }
#ifndef VERSION_JP
    } else if (obj->y.h.i < -1130) {
        if (obj->x.h.i > obj->unkB8 - 20) {
            return 1;
        }
#endif
    } else if (obj->x.h.i > obj->unkB8) {
        return 1;
    }
    return 0;
}

#ifndef VERSION_JP
/* Test facing and probe ahead at the current height and four units above. */
s32 func_8012C9BC(Obj *obj) {
    u8 flags = obj->unk9D;
    s16 facing;
    s32 step;
    u8 *record;
    s16 x;
    s16 y;

    if ((flags & 2) && obj->unk2E == (flags & 1)) {
        return 1;
    }
    facing = obj->unk2E;
    step = 14;
    if (facing & 1) {
        step = -14;
    }
    x = obj->unk40->h.i + step;
    y = obj->y.h.i;
    if (!func_80043AB0((u8 *)obj, x, y, facing)) {
        record = (u8 *)obj;
        y = obj->y.h.i - 4;
        facing = obj->unk2E;
        x = obj->unk40->h.i + step;
            return func_80043AB0(record, x, y, facing) != 0;
    }
    return 1;
}
#endif

extern u16 D_80135170[];

/* Start a random delay near the camera, then select bounds and spawn an effect. */
void func_8012CA90(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (((D_1F8001F8 + D_1F800198) & 3) == 0) {
            {
                s32 inRange;
                {
                    if ((u16)(obj->x.h.i - D_1F800176 + 100) > 520) {
                        inRange = 0;
                        goto cameraChecked;
                    }
                    inRange = (u16)(D_1F800186 - obj->y.h.i + 128) <= 480;
                }
            cameraChecked:
                if (inRange) {
                    obj->unk20 = D_80135170[func_80022570() & 15];
                    obj->unk6++;
                }
            }
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            u8 subtype = func_80022570() & 1;

            obj->unk3 = subtype;
            if (subtype == 0) {
                obj->unk6C = 8;
                obj->unk6E = 16;
                obj->unk70 = 8;
                obj->unk72 = 16;
            } else {
                obj->unk6C = 12;
                obj->unk6E = 28;
                obj->unk70 = 12;
                obj->unk72 = 24;
            }
            obj->unk20 = 28;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            obj->unk24 = 0;
            obj->unk4++;
            if (func_80022FD8(obj->x.h.i, obj->y.h.i)) {
                Obj *effect = func_800183E4();

                if (effect) {
                    effect->unk0 = 2;
                    effect->unk2 = 0x43;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
        }
        break;
    }
}

extern void *D_80139ABC;
extern u16 D_80135190[];

/* Run the timed animation and select the next delay. */
void func_8012CC64(Obj *obj) {
    u8 phase;
    s16 timer;

    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 != -1) {
            break;
        }
        obj->unk0 = 3;
        obj->unk20 = 120;
        *(s16 *)&obj->unkAC = 28;
        obj->unk6++;
        goto animate;
    case 1:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 != -1) {
            break;
        }
        phase = obj->unk5;
        obj->unk0 = 1;
        obj->unk6 = 0;
        obj->unk5 = phase + 1;
        func_80022474(obj);
        timer = D_80135190[func_80022570() & 15];
        obj->unk20 = timer;
        if (timer == 0) {
            obj->unkB4 = 0;
        } else {
            obj->unkB4 = 1;
        }
        *(s16 *)&obj->unkAC = 28;
    animate:
        obj->unk24 = D_80139ABC;
        func_800229FC(obj);
        break;
    }
}

/* Patrol with vertical oscillation, then spawn an effect and reset the bounds. */
void func_8012CDB8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unkB4) {
            obj->unk6 = 1;
        } else {
            obj->unk6 = 2;
        }
        break;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk6 = 3;
            obj->unk0 = 3;
        }
        /* fall through */
    case 2:
        if (obj->unk2E) {
            obj->x.h.i -= 2;
        } else {
            obj->x.h.i += 2;
        }
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        {
            s32 outside;
#ifdef VERSION_JP
            {
                u8 flags = obj->unk9D;
                s32 blocked;
                if ((flags & 2) && obj->unk2E == (flags & 1)) {
                    blocked = 1;
                } else {
                    s16 facing = obj->unk2E;
                    s32 step = (facing & 1) ? -16 : 16;
                    blocked = func_80043AB0((u8 *)obj, obj->unk40->h.i + step, obj->y.h.i, facing) != 0;
                }
                if (blocked) {
                    goto turnAfterDirection;
                }
            }
#else
            if (func_8012C9BC(obj)) {
                goto turnAfterDirection;
            }
#endif
            if (obj->unk2E & 1) {
                if (obj->x.h.i < (s16)obj->unkB6) {
                    outside = 1;
                    goto checkDirectionBounds;
                }
#ifndef VERSION_JP
            } else if (obj->y.h.i < -1130) {
                if (obj->x.h.i > obj->unkB8 - 20) {
                    outside = 1;
                    goto checkDirectionBounds;
                }
#endif
            } else if (obj->x.h.i > obj->unkB8) {
                outside = 1;
                goto checkDirectionBounds;
            }
            outside = 0;
        checkDirectionBounds:
            if (outside) {
            turnAfterDirection:
                obj->unk2E = 1 - obj->unk2E;
            }
        }
        break;
    case 3:
        if (obj->unk1) {
            Obj *effect = func_800183E4();

            if (effect) {
                effect->unk0 = 2;
                effect->unk2 = 0x43;
                effect->x.h.i = obj->x.h.i;
                effect->y.h.i = obj->y.h.i + 16;
                effect->z.h.i = obj->z.h.i;
            }
        }
        obj->unk20 = 28;
        obj->unk3 = 1;
        obj->unk6C = 12;
        obj->unk6E = 28;
        obj->unk70 = 12;
        obj->unk24 = 0;
        obj->unk72 = 24;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
        obj->unk7C = obj->unk2E;
        break;
    }
}

extern void *D_80139A50[];

/* Start a timed animation, oscillate vertically and advance to the next phase. */
void func_8012CFFC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (--obj->unk20 == -1) {
            obj->unk0 = 3;
            obj->unk20 = 120;
            *(s16 *)&obj->unkAC = 26;
            obj->unk6++;
            obj->unk24 = D_80139A50[25];
            func_800229FC(obj);
        }
        break;
    case 1:
        obj->unkA7 += 2;
        obj->y.w += (s16)((u16)D_8007D988[obj->unkA7] * 4);
        func_80022A50(obj);
        if (--obj->unk20 == -1) {
            u8 phase = obj->unk5;

            obj->unk0 = 1;
            obj->unk6 = 0;
            obj->unk5 = phase + 1;
            func_80022474(obj);
            *(s16 *)&obj->unkAC = 1;
            obj->unk24 = D_80139A50[0];
            func_800229FC(obj);
        }
        break;
    }
}
