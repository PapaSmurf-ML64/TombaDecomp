#include "common.h"

extern Frame8 *D_8013CE64;
s32 func_8012AE50(Obj *obj);
extern u8 D_8013BB38[][4];

extern u8 D_80077250[];
extern Frame8 *D_8013CE60[];

extern Frame8 *D_8013CE68, *D_8013CE6C;
/* The label marks slope zero. Signed indices reach eight entries either side. */
extern s16 D_8013BC20[];

/* Jump, slide along the slope until stopped and wait before moving again. */
void func_8012B424(Obj *obj) {
    s32 landed;
    u16 *data = &obj->unkB4;

    switch (obj->unk7) {
    case 0:
        /* Set the movement table before the animation lookup. */
        *(void *volatile *)&obj->unk28 = D_80077250;
        obj->unk9C = 1;
        /* Initialize velocity before advancing the state. */
        *(volatile s16 *)&obj->unk82 = -768;
        obj->unk9D = 0;
        *(s16 *)&obj->unkAC = 2;
        obj->unk7++;
        obj->unk24 = D_8013CE68;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        if (obj->unk40->h.i > 2370) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            if (obj->unk1) {
                func_800EA16C((s16)(obj->unk40->h.i + 10), 46, obj->unk44->h.i, 1);
                func_800EA16C((s16)(obj->unk40->h.i - 10), 46, obj->unk44->h.i, 1);
            }
        }
        /* fall through */
    case 1:
        func_8012AE50(obj);
        {
            /* Keep dx in s1 before the second call. GCC otherwise delays the copy.
               Use v1 for the scaled step and v0 for its destination to leave dx intact. */
            register s16 dx asm("s1") = func_8002296C(data[1], 592);
            s16 dy = func_8002293C(data[1], 592);
            register s32 offset asm("v1");
            register Fix32 *x asm("v0");

            if (obj->unk2E) {
                x = obj->unk40;
                offset = dx * 256;
                x->w -= offset;
            } else {
                x = obj->unk40;
                offset = dx * 256;
                x->w += offset;
            }
            obj->y.w += dy * 256;
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->unk7++;
        }
        if (obj->unk40->h.i > 2370) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            if (obj->unk1) {
                func_800EA16C((s16)(obj->unk40->h.i + 10), 46, obj->unk44->h.i, 1);
                func_800EA16C((s16)(obj->unk40->h.i - 10), 46, obj->unk44->h.i, 1);
            }
        }
        break;
    case 2:
        {
            /* Keep dx in s1 before the second call. GCC otherwise delays the copy.
               Use v1 for the scaled step and v0 for its destination to leave dx intact. */
            register s16 dx asm("s1") = func_8002296C(data[1], 592);
            s16 dy = func_8002293C(data[1], 592);
            register s32 offset asm("v1");
            register Fix32 *x asm("v0");

            if (obj->unk2E) {
                x = obj->unk40;
                offset = dx * 256;
                x->w -= offset;
            } else {
                x = obj->unk40;
                offset = dx * 256;
                x->w += offset;
            }
            obj->y.w += dy * 256;
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->unk82 = 0;
            obj->unk8C = data[1];
            if (obj->unk1) {
                if (!obj->unk2E) {
                    ((s16 *)data)[2] = 16;
                } else {
                    ((s16 *)data)[2] = -16;
                }
                func_800EA16C((s16)(obj->x.h.i + ((s16 *)data)[2]), obj->y.h.i, obj->z.h.i, 1);
                func_8001FFE8(63);
            }
            /* Initialize the timer before advancing the state. */
            *(volatile s16 *)&obj->unk20 = 15;
            obj->unk80 = 592;
            obj->unk7++;
        } else {
            if (obj->unk40->h.i > 2370) {
                obj->unk0 = 2;
                obj->unk4 = 3;
                if (obj->unk1) {
                    func_800EA16C((s16)(obj->unk40->h.i + 10), 46, obj->unk44->h.i, 1);
                    func_800EA16C((s16)(obj->unk40->h.i - 10), 46, obj->unk44->h.i, 1);
                }
            }
        }
        break;
    case 3:
        func_800226B0(obj);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            if (--obj->unk20 == -1) {
                if (obj->unk1) {
                    if (!obj->unk2E) {
                        ((s16 *)data)[2] = 16;
                    } else {
                        ((s16 *)data)[2] = -16;
                    }
                    func_800EA16C((s16)(obj->x.h.i + ((s16 *)data)[2]), obj->y.h.i, obj->z.h.i, 1);
                    func_8001FFE8(63);
                }
                obj->unk20 = 15;
            }
            obj->unk8C = data[1];
            {
                /* GCC otherwise reuses v1 for the slope table value. */
                register s16 change asm("s1");

                if (obj->unk2E) {
                    change = D_8013BC20[-obj->unkB2];
                } else {
                    change = D_8013BC20[obj->unkB2];
                }
                obj->unk80 += change;
                if (obj->unk80 > 768) {
                    obj->unk80 = 768;
                }
            }
        }
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        if (obj->unk80 < 336) {
            func_8012AE50(obj);
            if (obj->unk80 < 0) {
                obj->unk80 = 0;
                obj->unk7++;
            }
        }
        if (obj->unk40->h.i > 2370) {
            obj->unk0 = 2;
            obj->unk4 = 3;
            if (obj->unk1) {
                func_800EA16C((s16)(obj->unk40->h.i + 10), 46, obj->unk44->h.i, 1);
                func_800EA16C((s16)(obj->unk40->h.i - 10), 46, obj->unk44->h.i, 1);
            }
        }
        break;
    case 4:
        /* Initialize the timer before advancing the state. */
        *(volatile s16 *)&obj->unk20 = 100;
        *(s16 *)&obj->unkAC = 3;
        obj->unk7++;
        obj->unk24 = D_8013CE6C;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 5:
        func_8012AE50(obj);
        if (--obj->unk20 == -1) {
            if (!obj->unkC) {
                if (obj->unk2E) {
                    if (obj->unkB2 <= 0) {
                        goto restart;
                    }
                } else if (obj->unkB2 >= 0) {
                    goto restart;
                }
                obj->unk6 = 9;
                obj->unk7 = 2;
            } else {
                obj->unk6 = 9;
            restart:
                obj->unk7 = 0;
            }
        }
        break;
    }
}

/* Play the waiting animation for 90 ticks and switch to state 8. */
void func_8012BC24(Obj *obj) {
    switch (obj->unk7) {
    case 0:
        /* Start the timer before advancing the animation state. */
        *(volatile s16 *)&obj->unk20 = 90;
        obj->unk9D = 0;
        *(s16 *)&obj->unkAC = 1;
        obj->unk7++;
        obj->unk24 = D_8013CE64;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        if (!--obj->unk20) {
            obj->unk7++;
        }
        func_8012AE50(obj);
        break;
    case 2:
        obj->unk6 = 8;
        obj->unk7 = 0;
        break;
    }
}

extern Frame8 *D_8013CE84;

/* Launch the object, then spin it while applying gravity. */
void func_8012BD40(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk0 = 2;
        /* Set velocity and the movement table before advancing the state. */
        *(volatile s16 *)&obj->unk82 = -1024;
        *(void *volatile *)&obj->unk28 = D_8007722C;
        *(s16 *)&obj->unkAC = 9;
        obj->unk6++;
        obj->unk24 = D_8013CE84;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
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
}

extern Frame8 *D_8013CE78, *D_8013CE7C, *D_8013CE80;

/* Spawn a companion object, slide in the saved direction and stop on contact. */
void func_8012BEB0(Obj *obj) {
    s32 landed;
    s16 *data = (s16 *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        obj->unk9D = 0;
        func_80029734(0, 6);
        /* Start the delay and set priority before advancing the state. */
        *(volatile s16 *)&obj->unk20 = 30;
        *(volatile s8 *)&obj->unkF = -7;
        obj->unk68 = 0;
        *(s16 *)&obj->unkAC = 7;
        obj->unk6++;
        obj->unk24 = D_8013CE7C;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        {
            Obj *child;
            s16 offset;

            child = func_800183E4();
            if (child) {
                child->unk0 = 1;
                child->unk2 = 16;
                if (obj->unk2E & 1) {
                    offset = 16;
                } else {
                    offset = -16;
                }
                child->x.h.i = obj->x.h.i + offset;
                child->y.h.i = obj->y.h.i;
                child->z.h.i = obj->z.h.i;
                child->unk2E = obj->unk2E & 1;
            }
        }
        break;
    case 1:
        D_800A539E = 2;
        obj->unk6++;
        if (!obj->unk82) {
            obj->unk6++;
            break;
        }
        /* fall through */
    case 2:
        {
            /* Keep dx in s1 before the second call. GCC otherwise delays the copy.
               Use v1 for the scaled step and v0 for its destination to leave dx intact. */
            register s16 dx asm("s1") = func_8002296C(data[1], 592);
            s16 dy = func_8002293C(data[1], 592);
            register s32 offset asm("v1");
            register Fix32 *x asm("v0");

            if (data[8]) {
                x = obj->unk40;
                offset = dx * 256;
                x->w -= offset;
            } else {
                x = obj->unk40;
                offset = dx * 256;
                x->w += offset;
            }
            obj->y.w += dy * 256;
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->unk82 = 0;
            obj->unk8C = (u16)data[1];
            if (obj->unk1) {
                if (!obj->unk2E) {
                    data[2] = 16;
                } else {
                    data[2] = -16;
                }
                func_800EA16C((s16)(obj->x.h.i + data[2]), obj->y.h.i, obj->z.h.i, 1);
            }
            obj->unk6 = 3;
            obj->unk80 = 512;
            obj->unk20 = 30;
        }
        break;
    case 3:
        if (--obj->unk20 == -1) {
            if (obj->unk1) {
                if (!obj->unk2E) {
                    data[2] = 16;
                } else {
                    data[2] = -16;
                }
                func_800EA16C((s16)(obj->x.h.i + data[2]), obj->y.h.i, obj->z.h.i, 1);
            }
            obj->unk20 = 30;
        }
        func_800226B0(obj);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->unk8C = (u16)data[1];
            {
                /* GCC otherwise reuses v1 for the slope table value. */
                register s16 change asm("s1");

                if (data[8]) {
                    change = D_8013BC20[-obj->unkB2];
                } else {
                    change = D_8013BC20[obj->unkB2];
                }
                obj->unk80 += change;
                if (obj->unk80 > 768) {
                    obj->unk80 = 768;
                }
            }
        }
        if (data[8]) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        if (obj->unk9D & 2) {
            if (data[8] == (obj->unk9D & 1)) {
                obj->unk80 = 0;
            }
        } else {
            if (!data[8]) {
                data[2] = 16;
            } else {
                data[2] = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + data[2], obj->y.h.i + 8, data[8])) {
                obj->unk80 = 0;
            }
        }
        if (obj->unk80 < 336) {
            *(s16 *)&obj->unkAC = 8;
            obj->unk24 = D_8013CE80;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            if (obj->unk80 <= 0) {
                D_800A5444 = 3;
                obj->unk6 = 6;
            }
        }
        break;
    case 6:
        /* Install the movement table before looking up the animation. */
        *(void *volatile *)&obj->unk28 = D_80077214;
        *(s16 *)&obj->unkAC = 6;
        obj->unk24 = D_8013CE78;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 7:
        *(s16 *)&obj->unkAC = 9;
        obj->unk24 = D_8013CE84;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk6++;
        break;
    case 8:
        break;
    }
}

/* Fall, advance the timed animations and switch to sliding on a downhill slope. */
void func_8012C7E4(Obj *obj) {
    s32 landed;
    s16 *data = (s16 *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        func_80029734(0, 6);
        obj->unk28 = D_80077214;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk82 = 0;
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk82 += 64;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->unk82 = 0;
        }
        break;
    case 2:
        D_800A539E = 2;
        /* Set the delay before advancing the state. */
        *(volatile s16 *)&obj->unk20 = 4;
        *(s16 *)&obj->unkAC = 6;
        obj->unk6++;
        obj->unk24 = D_8013CE78;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 3:
        if (--obj->unk20 == -1) {
            /* Set the delay before advancing the state. */
            *(volatile s16 *)&obj->unk20 = 8;
            *(s16 *)&obj->unkAC = 7;
            obj->unk6++;
            obj->unk24 = D_8013CE7C;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            {
                Obj *child;
                s16 offset;

                child = func_800183E4();
                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 16;
                    child->unk3 = 0;
                    if (obj->unk2E & 1) {
                        offset = 16;
                    } else {
                        offset = -16;
                    }
                    child->x.h.i = obj->x.h.i + offset;
                    child->y.h.i = obj->y.h.i;
                    child->z.h.i = obj->z.h.i;
                    child->unk2E = obj->unk2E & 1;
                }
            }
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            *(s16 *)&obj->unkAC = 8;
            obj->unk24 = D_8013CE80;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
            obj->unk20 = 14;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 5:
        func_80022684(obj);
        obj->y.h.i += 3;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            {
                s16 slope;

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
                obj->unk8C = (-slope) & 255;
                obj->unkB2 = slope;
                *(s16 *)obj->padAE = D_1F800284;
                obj->unkB6 = (u8)((u16)(-slope) << 2);
            }
            obj->unk9C = 0;
            if (obj->unk2E) {
                if (obj->unkB2 < 0) {
                    obj->unk80 = 512;
                    obj->unk5 = 3;
                    obj->unk6 = 1;
                    data[8] = 1;
                    break;
                }
            } else if (obj->unkB2 >= 2) {
                obj->unk80 = 512;
                obj->unk5 = 3;
                obj->unk6 = 1;
                data[8] = 0;
                break;
            }
        }
        if (--obj->unk20 == -1) {
            D_800A5444 = 3;
            *(s16 *)&obj->unkAC = 6;
            obj->unk24 = D_8013CE78;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
        }
        break;
    case 6:
        *(s16 *)&obj->unkAC = 6;
        obj->unk24 = D_8013CE78;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 16, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 16, obj->y.h.i + 8, 1);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 7:
        *(s16 *)&obj->unkAC = 9;
        obj->unk24 = D_8013CE84;
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk6++;
        break;
    case 8:
        break;
    }
}

extern u8 D_800771FC[];
extern Frame8 *D_8013CE70, *D_8013CE74;
extern Frame8 *D_8013CE88, *D_8013CE8C, *D_8013CE90, *D_8013CE94;

typedef struct BounceState {
    u8 unk0, remaining;
    u16 angle;
    s16 offset;
} BounceState;

/* Jump backwards, spin through the bounces and resume movement after recovery. */
void func_8012D2D0(Obj *obj) {
    /* Keep the saved state in s3 across calls. Reusing it for motion
     * changes the allocation of the side probe offset. */
    register BounceState *state asm("s3") = (BounceState *)&obj->unkB4;
    BounceState *motion;
    u8 phase;
    s32 landed;
    /* Reserve a0 for facing so the phase can advance independently. */
    register u16 facing asm("a0");

    switch (obj->unk6) {
    case 0:
        obj->unk9D = 0;
        func_8001FFE8(15);
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        *(s16 *)&obj->unkAC = 10;
        obj->unk69 = 0;
        obj->unk8C = 0;
        /* Read the phase before the facing and set both before the frame. */
        phase = *(volatile u8 *)&obj->unk6;
        facing = *(volatile u16 *)&obj->unk7A;
        phase++;
        obj->unk2E = 1 - facing;
        obj->unk6 = phase;
        /* Isolate the frame assignment to keep it after the phase store. */
        do {
            obj->unk24 = D_8013CE88;
        } while (0);
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        motion = (BounceState *)&obj->unkB4;
        if (obj->unk28) {
            func_80022618(obj, 1 - obj->unk2E);
        }
        if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
            obj->unk28 = NULL;
        }
        if (obj->unk2E == 1) {
            motion->offset = 16;
        } else {
            motion->offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + motion->offset,
                          obj->y.h.i, (s16)(1 - obj->unk2E))) {
            obj->unk28 = NULL;
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk69 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        motion = (BounceState *)&obj->unkB4;
        if (obj->unk28) {
            func_80022618(obj, 1 - obj->unk2E);
        }
        if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
            obj->unk28 = NULL;
        }
        if (obj->unk2E == 1) {
            motion->offset = 16;
        } else {
            motion->offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + motion->offset,
                          obj->y.h.i, (s16)(1 - obj->unk2E))) {
            obj->unk28 = NULL;
        }
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            if (!obj->unk28) {
                /* Keep the timer before the frame index. The separate frame
                 * blocks on all three recovery paths stop GCC from merging
                 * their stores before it schedules the angle update. */
                u32 angle = state->angle;

                obj->unk6 = 4;
                *(volatile s16 *)&obj->unk20 = 360;
                *(s16 *)&obj->unkAC = 5;
                obj->unk8C = angle;
                do {
                    obj->unk24 = D_8013CE74;
                } while (0);
                {
                    u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
#ifndef VERSION_JP
                func_8002E404((u8 *)obj);
#endif
            } else {
                obj->unk0 = 3;
                obj->unk82 = -640;
                obj->unk8C = 0;
                obj->unk28 = D_80077214;
                obj->unk6++;
                state->remaining = 1;
                obj->unk69 = 0;
                *(s16 *)&obj->unkAC = 4;
                obj->unk24 = D_8013CE70;
                {
                    u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 3:
        if (obj->unk2E) {
            obj->unk8C = (obj->unk8C - 20) & 255;
        } else {
            obj->unk8C = (obj->unk8C + 20) & 255;
        }
        motion = (BounceState *)&obj->unkB4;
        if (obj->unk28) {
            func_80022618(obj, 1 - obj->unk2E);
        }
        if ((obj->unk9D & 2) && obj->unk2E != (obj->unk9D & 1)) {
            obj->unk28 = NULL;
        }
        if (obj->unk2E == 1) {
            motion->offset = 16;
        } else {
            motion->offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + motion->offset,
                          obj->y.h.i, (s16)(1 - obj->unk2E))) {
            obj->unk28 = NULL;
        }
        obj->unk82 += 48;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 <= 0) {
            break;
        }
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            if (!obj->unk28) {
                obj->unk8C = state->angle;
                obj->unk6 = 4;
                *(volatile s16 *)&obj->unk20 = 360;
                *(s16 *)&obj->unkAC = 5;
                do {
                    obj->unk24 = D_8013CE74;
                } while (0);
                {
                    u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
#ifndef VERSION_JP
                func_8002E404((u8 *)obj);
#endif
            } else if (state->remaining--) {
                obj->unk28 = D_800771FC;
                obj->unk82 -= 128;
                obj->unk82 = ~obj->unk82;
                obj->unk82++;
            } else {
                obj->unk8C = state->angle;
                obj->unk6++;
                obj->unk20 = 360;
                *(s16 *)&obj->unkAC = 5;
                do {
                    obj->unk24 = D_8013CE74;
                } while (0);
                {
                    u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *box++;
                    obj->unk6E = *box++;
                    obj->unk70 = *box++;
                    obj->unk72 = *box;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
#ifndef VERSION_JP
                func_8002E404((u8 *)obj);
#endif
            }
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            *(s16 *)&obj->unkAC = 11;
            obj->unk6++;
            obj->unk24 = D_8013CE8C;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 5:
        if (func_8012AE50(obj)) {
#ifdef VERSION_JP
            obj->unk0 = 1;
#endif
            /* Reset the timer before advancing the state. */
            *(volatile s16 *)&obj->unk20 = 120;
            *(s16 *)&obj->unkAC = 12;
            obj->unk6++;
            obj->unk24 = D_8013CE90;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 6:
        func_8012AE50(obj);
        if (--obj->unk20 == -1) {
            /* Reset the timer before advancing the state. */
            *(volatile s16 *)&obj->unk20 = 60;
            *(s16 *)&obj->unkAC = 13;
            obj->unk6++;
            obj->unk24 = D_8013CE94;
            {
                u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *box++;
                obj->unk6E = *box++;
                obj->unk70 = *box++;
                obj->unk72 = *box;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    case 7:
        func_8012AE50(obj);
        if (--obj->unk20 == -1) {
            obj->unkF = -9;
            obj->unk0 = 1;
            obj->unk4 = 1;
            obj->unk5 = 3;
            obj->unk6 = 0;
            obj->unk7 = 0;
            obj->unk69 = 0;
            obj->unk68 = 0;
        }
        obj->y.h.i += 2;
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
        }
        break;
    }
}

/* Enter from the screen edge, land and switch to the next movement phase. */
void func_8012DE20(Obj *obj) {
    s32 landed;
    u16 *data = &obj->unkB4;

    switch (obj->unk6) {
    case 0:
        obj->unk9D = 0;
        obj->unk69 = 0;
        obj->unk28 = D_80077250;
        obj->unkC4 = obj->unk2E;
        if (!obj->unkC) {
            obj->unk6 = 2;
            *(s16 *)&obj->unkAC = 0;
            obj->y.h.i = D_1F80017A[0] - 240;
        } else {
            if (obj->unkC == 2) {
                *(s16 *)&obj->unkAC = 14;
                obj->unk6++;
            } else {
                *(s16 *)&obj->unkAC = 0;
                obj->unk6++;
            }
        }
        obj->unk24 = D_8013CE60[*(s16 *)&obj->unkAC];
        {
            u8 *box = D_8013BB38[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *box++;
            obj->unk6E = *box++;
            obj->unk70 = *box++;
            obj->unk72 = *box;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        if (func_80022F6C(obj)) {
            obj->unk6++;
        }
        break;
    case 2:
        if (!obj->unkC) {
            if (!obj->unk2E) {
                obj->unk40->h.i = D_1F800176 - 16;
                if (obj->unk40->h.i < 970) {
                    obj->unk4 = 3;
                    break;
                }
            } else {
                obj->unk40->h.i = D_1F800176 + 336;
            }
        }
        func_800226B0(obj);
        if (obj->unk69 == 1) {
            obj->unk8C = 0;
            obj->unkB2 = 0;
            obj->unk69 = 0;
            *(s16 *)obj->padAE = -1;
            obj->unk9C = 0;
            landed = 1;
        } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            s16 slope;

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
            obj->unk8C = (-slope) & 255;
            obj->unkB2 = slope;
            *(s16 *)obj->padAE = D_1F800284;
            obj->unkB6 = (u8)((u16)(-slope) << 2);
            obj->unk9C = 0;
            landed = 1;
        } else {
            landed = 0;
        }
        if (landed) {
            obj->unk8C = data[1];
            obj->unk0 = 1;
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 3:
        switch (obj->unkC) {
        case 0:
            func_80022E44(obj);
            func_80022644(obj);
            func_8012AE50(obj);
            if (obj->unk69 == 1) {
                obj->unk8C = 0;
                obj->unkB2 = 0;
                obj->unk69 = 0;
                *(s16 *)obj->padAE = -1;
                obj->unk9C = 0;
            } else if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
                s16 slope;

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
                obj->unk8C = (-slope) & 255;
                obj->unkB2 = slope;
                *(s16 *)obj->padAE = D_1F800284;
                data[1] = (u8)((u16)(-slope) << 2);
                obj->unk9C = 0;
            }
            if ((u16)(obj->unk40->h.i - 48 - D_1F800176) < 224) {
                obj->unk6 = 8;
                obj->unk7 = 0;
                obj->unk5++;
                if (obj->unk2E) {
                    if (obj->unkB2 > 0) {
                        obj->unk6 = 9;
                        obj->unk7 = 2;
                    }
                } else if (obj->unkB2 < 0) {
                    obj->unk6 = 9;
                    obj->unk7 = 2;
                }
            }
            break;
        case 1:
            if (func_80022E44(obj)) {
                obj->unk6 = 9;
                obj->unk7 = 0;
                obj->unk5++;
            }
            break;
        case 2:
            if (func_80022E44(obj)) {
                func_8012AE50(obj);
            }
            break;
        }
        break;
    }
}

extern void (*D_8013BC34[])(Obj *);
void func_8012B0A4(Obj *);

/* Dispatch object behavior, shake briefly on request and release inactive objects. */
void func_8012E2FC(Obj *obj) {
    struct {
        u8 unk0, unk1;
        s16 unk2, offset;
    } *data = (void *)&obj->unkB4;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            if (!obj->unk2E) {
                data->offset = 16;
            } else {
                data->offset = -16;
            }
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 16;
            /* Finish writing the bounds before reading the model. */
            *(volatile s16 *)&obj->unk72 = 32;
            obj->unk3C = D_1F8002D0;
            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unkF = -9;
            data->unk1 = 0;
            obj->unk8C = 0;
            obj->unk98 = 3;
            obj->unk24 = NULL;
            obj->unk5++;
            break;
        case 1:
            obj->unk4++;
            obj->unk5 = 2;
            break;
        }
        break;
    case 1:
        if (D_8009BCAA) {
            if (obj->unk1) {
                func_80022E44(obj);
            }
            break;
        }
        if (!obj->unk9E) {
            switch (obj->unk5) {
            case 0:
            case 1:
            case 2:
                D_8013BC34[obj->unk3](obj);
                if (!obj->unkC) {
#ifdef VERSION_EU
                    if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 160) {
#else
                    if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 152) {
#endif
                        obj->unk4 = 3;
                    }
                }
                break;
            case 3:
                func_80022E44(obj);
                switch (obj->unk6) {
                case 0:
                    func_8012BC24(obj);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                    func_8012B424(obj);
                    break;
                case 9:
                    func_8012B0A4(obj);
                    break;
                }
                if (!obj->unkC) {
                    if (!((D_1F8001F8 + D_1F800198) & 15)) {
                        func_800230BC(obj, 80);
                    }
                } else {
#ifdef VERSION_EU
                    if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 160) {
#else
                    if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 152) {
#endif
                        obj->unk4 = 3;
                    }
                }
                break;
            }
        } else {
            func_80022E44(obj);
            if (!obj->pad9F[0]) {
                obj->unkD2 = obj->unk40->h.i;
                obj->pad9F[0] = 15;
            } else {
                s32 jitter = func_80022570() & 3;
                s32 left = obj->unkD2 - 2;

                obj->unk40->h.i = left + jitter;
                if (!--obj->pad9F[0]) {
                    obj->unk9E = 0;
                    obj->unk40->h.i = obj->unkD2;
                }
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            if (!D_8009BCAA) {
                func_8012D2D0(obj);
                func_80022E44(obj);
#ifdef VERSION_EU
                if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 160) {
#else
                if (!((D_1F8001F8 + D_1F800198) & 15) && obj->y.h.i > D_800A38EA + 152) {
#endif
                    obj->unk4 = 3;
                }
            } else {
                func_80022E44(obj);
            }
            break;
        case 1:
            func_8012C7E4(obj);
            func_80022E44(obj);
            break;
        case 2:
            func_8012BD40(obj);
            if (!func_80022E44(obj)) {
                obj->unk4 = 3;
            }
            break;
        case 3:
            func_8012BEB0(obj);
            func_80022E44(obj);
            break;
        }
        break;
    case 3:
        if (obj->unk3 == 8 && !obj->unkC) {
            (*(s16 *)obj->unk94)--;
        }
        func_8001872C(obj);
        break;
    }
}

extern u16 D_8013BC60[], D_8013BC62[], D_8013BC64[], D_8013BC66[], D_8013BC68[];
extern s16 D_8013BC6A[];
extern s32 D_8013BC6C[];
extern void **D_8013BC70[];
extern u8 D_8013BC82[][6];

/* Rotate around the root of the chain, then detach and spawn the indexed item. */
void func_8012E780(Obj *obj) {
    Fix32 position[3];
    Obj *root;
    s32 angle;
    s32 x;
    s32 y;

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
#ifndef VERSION_JP
        obj->unk6B = obj->unk2E;
        obj->unk2E = 0;
#endif
        obj->unkD = 0;
        obj->unk6C = D_8013BC60[obj->unk3 * 10];
        obj->unk6E = D_8013BC62[obj->unk3 * 10];
        obj->unk70 = D_8013BC64[obj->unk3 * 10];
        obj->unk72 = D_8013BC66[obj->unk3 * 10];
        obj->unk1E = D_8013BC68[obj->unk3 * 10];
        obj->unk3C = D_1F8002C8[D_8013BC6C[obj->unk3 * 5]];
        *(s16 *)&obj->unkAC = D_8013BC6A[obj->unk3 * 10];
        obj->unk24 = D_8013BC70[obj->unk3 * 5][*(s16 *)&obj->unkAC];
        func_800229FC(obj);
        if (!obj->unk94) {
            obj->unk0 = 1;
        } else {
            obj->unk0 = 3;
        }
        obj->unkA = 2;
        obj->unk68 = 0;
        obj->unk8C = 0;
        if (obj->unk90) {
            root = obj->unk90;
            while (root->unk90) {
                root = root->unk90;
            }
            *(Obj **)obj->padA8 = root;
            obj->unk7C = obj->unk40->h.i - root->unk40->h.i;
            obj->unk7E = obj->y.h.i - root->y.h.i;
        } else {
            *(Obj **)obj->padA8 = NULL;
        }
        break;
    case 1:
        if (D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        if (func_80022E44(obj)) {
            obj->unkF = D_800A5398.unkF + 1;
            root = *(Obj **)obj->padA8;
            if (root) {
                if (obj->unk68) {
                    root->unk68 = 1;
                    obj->unk68 = 0;
                }
                angle = (root->unk8C + 1024) & 4095;
                x = (rcos(angle) * obj->unk7E) >> 12;
                y = (rsin(angle) * obj->unk7E) >> 12;
                obj->unk40->h.i = x + (root->unk40->h.i + obj->unk7C);
                obj->y.h.i = root->y.h.i + y;
            }
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            root = obj->unk90;
            root->unk0 = 1;
            root->unk94 = NULL;
            obj->unk5 = 1;
            obj->unk6 = 0;
            if (!obj->unk3) {
                func_80029734(0, 6);
            }
            break;
        case 1:
            if (obj->unk6 == 1) {
                obj->unk6++;
#ifdef VERSION_JP
                if (obj->unk6B != 255) {
#else
                if (obj->unk6B) {
#endif
                    position[0].h.i = obj->unk40->h.i;
                    position[1].h.i = obj->y.h.i;
                    position[2].h.i = obj->unk44->h.i;
                    func_8003FC18((struct SpawnDesc *)D_8013BC82[obj->unk6B],
                                  (s32)position, 0, 0, 1);
                }
            }
            break;
        case 2:
            switch (obj->unk6) {
            case 0:
                obj->unk82 = -1024;
                obj->unk28 = D_8007722C;
                obj->unk2E &= 1;
                obj->unk6++;
                break;
            case 1:
                func_80022618(obj, 1 - obj->unk2E);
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
            if (!obj->unk1) {
                obj->unk4 = 3;
            }
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s16 D_800A3914;
void func_8012ECC0(Obj *obj);

/* Run the object update. */
void func_8012ECA0(Obj *obj) {
    func_8012ECC0(obj);
}

/* Follow the ground, then tip over the edge and wait for the landing event. */
void func_8012ECC0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk6C = 32;
        obj->unk6E = 64;
        obj->unk70 = 24;
        obj->unk72 = 56;
        obj->unk69 = 0;
        obj->unkB4 = obj->unk6B;
        obj->unk6B = 0;
        obj->unk84 = 0;
        obj->unk88 = -1024;
        obj->unk8C = 0;
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        switch (obj->unk5) {
        case 0:
            obj->y.h.i += 4;
            if (func_800436CC((u8 *)obj, obj->unk40->h.i + 32, obj->y.h.i + 24)) {
                obj->unk8C = (-D_1F80027E * 64) & 0xFC0;
                obj->unk5++;
            }
            break;
        case 1:
            if (obj->unk6A) {
                if (obj->unk6A & 1) {
                    obj->unk40->h.i--;
                } else {
                    obj->unk40->h.i++;
                }
            }
            obj->y.h.i += 2;
            func_80043AB0((u8 *)obj, obj->unk40->h.i + 32, obj->y.h.i, 0);
            if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 24)) {
                obj->unk8C = (-D_1F80027E * 64) & 0xFC0;
            }
            if (obj->unk40->h.i < 720) {
                /* Keep the next state in v1 to avoid merging the store with case 2. */
                register s32 next asm("v1");

                func_8002367C(obj->unkB4);
                obj->unk2 = 12;
                obj->unk1C = 2;
                D_8009BCA7 = 1;
                D_8009BCA6 = 1;
                D_8009BCAA = 1;
                D_8009C216 = 1;
                D_800A38BB = 5;
                D_800A38D0 = 0;
                D_800A3914 = 0;
                /* Read the position pointer after setting the camera mode. */
                D_1F80018C = (*(Fix32 *volatile *)&obj->unk40)->w;
                D_1F800190 = obj->y.w;
                obj->unk80 = 0;
                obj->unk20 = 32;
                next = obj->unk5 + 1;
                obj->unk5 = next;
            }
            break;
        case 2:
            obj->unk80 += 16;
            if (obj->unk80 >= 768) {
                obj->unk80 = 768;
            }
            obj->unk40->w -= obj->unk80 * 256;
            obj->y.h.i += 3;
            if (!func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 24)) {
                obj->unk69 = 0;
                obj->unk82 = 0;
                obj->unk5++;
            } else {
                obj->unk8C = (-D_1F80027E * 64) & 0xFC0;
            }
            break;
        case 3:
            if (obj->unk8C == 512) {
                obj->unk5++;
            }
            obj->unk8C += 32;
            obj->unk40->h.i--;
            break;
        case 4:
            if (obj->unk20) {
                obj->unk40->h.i--;
                if (!--obj->unk20) {
                    func_80020264(13, 1, -8, 180);
                }
            }
            obj->unk8C += 16;
            if (obj->unk8C >= 4096) {
                obj->unk8C = 4096;
            }
            obj->unk82 += 16;
            if (obj->unk82 > 1024) {
                obj->unk82 = 1024;
            }
            obj->y.w += obj->unk82 * 256;
            func_80043AB0((u8 *)obj, obj->unk40->h.i + 32, obj->y.h.i, 0);
            if (obj->unk69 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 24)) {
                func_80020058(5, 0);
                obj->unk5++;
                D_8009C216 = 2;
            }
            D_1F80018C = obj->unk40->w;
            D_1F800190 = obj->y.w;
            break;
        case 5:
            if (D_8009C216 == 3) {
                obj->unk5++;
            }
            obj->y.h.i += 4;
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 30);
            break;
        case 6:
            obj->y.h.i += 4;
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 30);
            if (D_8009C216 == 4) {
                obj->unk4++;
            }
            break;
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_80018954((PoolObj *)obj);
        break;
    }
}

/* The eight choices are in rodata despite the generated symbol name. */
typedef struct MoveChoices {
    u8 state[8];
} MoveChoices;

const MoveChoices func_801155A8 = {{0, 1, 1, 1, 0, 1, 1, 1}};
extern void *D_8013DAB8, *D_8013DAC4;

/* Choose between waiting and walking, turning at the ends of the range. */
void func_8012F284(Obj *obj) {
    MoveChoices choices = func_801155A8;
    s32 speed;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unk6++;
        /* fall through */
    case 1:
        switch (choices.state[func_80022570() & 7]) {
        case 0:
            obj->unk24 = D_8013DAB8;
            func_800229FC(obj);
            obj->unk20 = 30;
            obj->unk6 = 2;
            break;
        case 1:
            obj->unk24 = D_8013DAC4;
            func_800229FC(obj);
            obj->unk2E = func_80022570() & 1;
            speed = 512;
            if (obj->unk2E & 1) {
                speed = -512;
            }
            obj->unk7C = speed;
            obj->unk20 = 120;
            obj->unk6 = 3;
            break;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        if ((u32)((u16)obj->unk40->h.i - 1240) >= 209) {
            obj->unk2E ^= 1;
            obj->unk7C = -obj->unk7C;
            obj->unk40->w += obj->unk7C * 256;
        }
        /* fall through */
    case 2:
        if (--obj->unk20 <= 0) {
            obj->unk6 = 1;
        }
        break;
    }
}

/* Move left and bounce when the object contacts the ground. */
void func_8012F44C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        /* Set facing before looking up the animation. */
        *(volatile u16 *)&obj->unk2E = 1;
        obj->unk24 = D_8013DAC4;
        func_800229FC(obj);
        obj->unk7C = -512;
        obj->unk7E = -768;
        obj->unk0 = 2;
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 48;
        if (obj->unk7E > 0) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 48;
        if (obj->unk69 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + obj->unk72 - obj->unk70)) {
            obj->unk7E = -768;
            obj->unk6 = 1;
        }
        break;
    }
    if (!obj->unk1) {
        obj->unk4 = 3;
    }
}

/* Follow the ground until visible and advance when the camera passes. */
void func_8012F5D0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E = 1;
        obj->y.h.i += 4;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk84 = (-D_1F80027E * 4) & 255;
        }
        /* Clear rotation and mode before advancing the state. */
        *(volatile s32 *)&obj->unk8C = 0;
        *(volatile s16 *)&obj->unkB0 = 0;
        *(s16 *)&obj->unkAC = 0;
        obj->unk6++;
        obj->unk24 = D_8013DAB8;
        func_800229FC(obj);
        /* fall through */
    case 1:
        obj->y.h.i += 4;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            obj->unk84 = (-D_1F80027E * 4) & 255;
        }
        if (obj->unk1) {
            obj->unk6++;
        }
        break;
    case 2:
        if (obj->unk40->h.i < D_1F80016A) {
            obj->unk6 = 0;
            obj->unk2E = 0;
            obj->unk5++;
        }
        break;
    }
}

extern u8 D_8007725C[];

/* Follow the slope and distinguish a blocked path from a missing floor. */
void func_8012F758(Obj *obj) {
    s16 *work = (s16 *)&obj->unkB4;
    s16 facing;
    s32 offset;
    s32 ground;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 1;
        /* Install the movement table before the animation. */
        *(void *volatile *)&obj->unk28 = D_8007725C;
        *(s16 *)&obj->unkAC = 3;
        obj->unk24 = D_8013DAC4;
        func_800229FC(obj);
        obj->unkB6 = 0;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        func_80022644(obj);
        facing = obj->unk2E;
        offset = 16;
        if (facing & 1) {
            offset = -16;
        }
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i + offset, obj->y.h.i, facing)) {
            work[1] = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 0;
            break;
        }
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            ground = 1;
            obj->unk84 = (-D_1F80027E * 4) & 255;
        } else {
            ground = 0;
        }
        if (!ground) {
            work[1] = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
            obj->unkB0 = 1;
        }
        obj->unk8C = obj->unk84;
        break;
    }
    if (obj->y.h.i < -1538 && obj->unk40->h.i < 1347) {
        obj->unk5 = 5;
        obj->unk6 = 0;
    }
}
