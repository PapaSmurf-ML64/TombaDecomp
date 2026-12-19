#include "common.h"

/* Follow the parent and spin a triangle as its edge extends and retracts. */
void func_80116DF8(Obj *obj) {
    Obj *parent = obj->unk90;
    GteSVec *a = (GteSVec *)&obj->unkB4;
    GteSVec *b = a + 1;
    GteMatrix *matrix = (GteMatrix *)parent->pad48;

    obj->unk40->h.i = parent->unk40->h.i + matrix->t[0];
    obj->y.h.i = parent->y.h.i + matrix->t[1];
    obj->unk44->h.i = parent->unk44->h.i + matrix->t[2];
    obj->unk2E = (obj->unk2E + 1) & 0xFF;
    obj->unk8C = obj->unk2E << 4;
    switch (obj->unk5) {
    case 0:
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 1:
        a->y -= 4;
        b->y -= 4;
        if (a->y <= obj->unk76) {
            obj->unk20 = 64;
            obj->unk5++;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 3:
        if (a->y < 0) {
            a->y += 4;
            b->y += 4;
        }
        obj->unk30 -= 4;
        if (obj->unk30 <= 0) {
            obj->unk30 = 0;
            obj->unk5++;
        }
        break;
    case 4:
        obj->unk4 = 3;
        break;
    }
    func_80022E44(obj);
}

/* Spawn two groups of twelve effects at staggered angles. */
void func_80116FA0(s16 subtype, s16 x, s16 y, s16 z) {
    Obj *child;
    s32 i;
    s32 delay;

    for (i = 0; i < 24; i++) {
        child = func_800183E4();
        if (child) {
            child->unk0 = 1;
            child->unk2 = 0x61;
            child->unk3 = subtype;
            child->unkC = i;
            child->unkA = 21;
            child->unk40->h.i = x;
            child->unk30 = x;
            child->y.h.i = y;
            child->unk34 = y;
            child->unk44->h.i = z;
            child->unk38 = z;
            if (i < 12) {
                child->unk2E = (i * 30) & 0xFF;
            } else {
                child->unk2E = ((i - 12) * 30 + 15) & 0xFF;
            }
            child->unk84 = 0;
            child->unk88 = 0;
            child->unk8C = (u8)child->unk2E << 4;
            /* The signed local preserves the arithmetic shift. */
            delay = func_80022570() & 31;
            child->unk20 = (delay >> 1) + 1;
        }
    }
}

/* Extend the four vertices three times, rotating between cycles. */
void func_801170E4(Obj *obj) {
    GteSVec *a = (GteSVec *)&obj->unkB4;
    GteSVec *b = a + 1;
    GteSVec *c = a + 2;
    GteSVec *d = a + 3;

    switch (obj->unk5) {
    case 0:
        if (--obj->unk20 == -1) {
            obj->unk74 = 0;
            obj->unk76 = 64;
            obj->unk78 = 64;
            obj->unk7A = 240;
            a->x = 0;
            a->y = 0;
            a->z = 0;
            b->x = 2;
            b->y = 0;
            b->z = 0;
            c->x = -2;
            c->y = 0;
            c->z = 0;
            d->x = 0;
            d->y = 0;
            d->z = 0;
            obj->unk5++;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
        case 4:
        case 8:
            obj->unk20 = 11;
            obj->unk6++;
            break;
        case 1:
        case 5:
        case 9:
            if (--obj->unk20 == -1) {
                obj->unk20 = 4;
                obj->unk6++;
            }
            a->y -= 6;
            b->y -= 5;
            c->y -= 5;
            d->y -= 3;
            break;
        case 2:
        case 6:
        case 10:
            if (--obj->unk20 == -1) {
                obj->unk6++;
            }
            a->y -= 6;
            b->y -= 5;
            c->y -= 5;
            d->y -= 3;
            obj->unk76 -= 24;
            obj->unk78 -= 24;
            obj->unk7A -= 64;
            if (obj->unk76 < 0) {
                obj->unk76 = 0;
            }
            if (obj->unk78 < 0) {
                obj->unk78 = 0;
            }
            if (obj->unk7A < 0) {
                obj->unk7A = 0;
            }
            break;
        case 3:
        case 7:
            obj->unk76 = 64;
            obj->unk78 = 64;
            obj->unk7A = 240;
            obj->unk6++;
            obj->unk2E = (obj->unk2E + 12) & 0xFF;
            obj->unk8C = obj->unk2E << 4;
            a->y = 0;
            b->y = 0;
            c->y = 0;
            d->y = 0;
            break;
        case 11:
            a->y = 0;
            b->y = 0;
            c->y = 0;
            d->y = 0;
            obj->unk4 = 3;
            break;
        }
        func_80022E44(obj);
        break;
    }
}

/* Retract the four vertices twice, rotating between cycles. */
void func_80117398(Obj *obj) {
    GteSVec *a = (GteSVec *)&obj->unkB4;
    GteSVec *b = a + 1;
    GteSVec *c = a + 2;
    GteSVec *d = a + 3;

    switch (obj->unk5) {
    case 0:
        if (--obj->unk20 == -1) {
            obj->unk74 = 0;
            obj->unk76 = 0;
            obj->unk78 = 0;
            obj->unk7A = 0;
            a->x = 0;
            a->y = -90;
            a->z = 0;
            b->x = 2;
            b->y = -75;
            b->z = 0;
            c->x = -2;
            c->y = -75;
            c->z = 0;
            d->x = 0;
            d->y = -45;
            d->z = 0;
            obj->unk5++;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
        case 4:
            obj->unk20 = 4;
            obj->unk6++;
            break;
        case 1:
        case 5:
            if (--obj->unk20 == -1) {
                obj->unk20 = 11;
                obj->unk6++;
            }
            a->y += 6;
            b->y += 5;
            c->y += 5;
            d->y += 3;
            obj->unk76 += 24;
            obj->unk78 += 24;
            obj->unk7A += 64;
            if (obj->unk76 > 64) {
                obj->unk76 = 64;
            }
            if (obj->unk78 > 64) {
                obj->unk78 = 64;
            }
            if (obj->unk7A > 240) {
                obj->unk7A = 240;
            }
            break;
        case 2:
        case 6:
            if (--obj->unk20 == -1) {
                obj->unk6++;
            }
            a->y += 6;
            b->y += 5;
            c->y += 5;
            d->y += 3;
            break;
        case 3:
        case 7:
            obj->unk76 = 0;
            obj->unk78 = 0;
            obj->unk7A = 0;
            obj->unk6++;
            obj->unk2E = (obj->unk2E + 12) & 0xFF;
            obj->unk8C = obj->unk2E << 4;
            a->y = -90;
            b->y = -75;
            c->y = -75;
            d->y = -45;
            break;
        case 8:
            a->y = 0;
            b->y = 0;
            c->y = 0;
            d->y = 0;
            obj->unk4 = 3;
            break;
        }
        func_80022E44(obj);
        break;
    }
}

/* Spawn a type 0x61 object with subtype 3 and a 32-tick timer. */
void func_80117664(s16 x, s16 y, s16 z) {
    Obj *obj = func_800183E4();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0x61;
        obj->unk3 = 3;
        obj->unk40->h.i = x;
        obj->y.h.i = y;
        obj->unk44->h.i = z;
        obj->unk20 = 32;
    }
}

/* Initialize a rotated triangle and move its vertices while the timer runs. */
void func_801176E0(Obj *obj) {
    GteSVec *vertices = (GteSVec *)&obj->unkB4;

    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk20 = 16;
        obj->unk2E = (func_80022570() & 127) + 64;
        obj->unk84 = 0;
        obj->unk88 = 0;
        vertices[0].x = -2;
        vertices[0].y = 48;
        vertices[0].z = 0;
        vertices[1].x = 2;
        vertices[1].y = 48;
        vertices[1].z = 0;
        vertices[2].x = 0;
        vertices[2].y = 0;
        vertices[2].z = 0;
        obj->unk74 = 0;
        obj->unk76 = 0;
        obj->unk78 = 240;
        obj->unk8C = (u8)obj->unk2E << 4;
        *(s16 *)&obj->unkAC = func_80022570() & 3;
        if (*(s16 *)&obj->unkAC == 3) {
            *(s16 *)&obj->unkAC = 0;
        }
        break;
    case 1:
        if ((obj->unk20 & 3) == 0) {
            func_80022E44(obj);
        }
        if (--obj->unk20 == -1) {
            obj->unk4 = 3;
        }
        vertices[0].y += 2;
        vertices[1].y += 2;
        vertices[2].y += 2;
        break;
    }
}

extern s16 D_1F80017E[];

/* Spawn a type-0x61 object near the camera position. */
void func_8011781C(void) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        Fix32 *x = obj->unk40;
        Fix32 *z;
        s16 y;

        obj->unk0 = 1;
        obj->unk2 = 0x61;
        obj->unk3 = 5;
        x->h.i = D_1F800176;
        y = D_1F80017A[0];
        z = obj->unk44;
        obj->y.h.i = y - 0x104;
        z->h.i = D_1F80017E[0];
    }
}

typedef struct { s16 z[4]; } X14Depths;
typedef struct { s16 x[8]; } X14Offsets;

extern X14Depths D_801152E0;
extern X14Offsets D_801152E8;

/* Offset a falling model and spin it until it leaves the screen. */
void func_80117894(Obj *obj) {
    X14Depths depths = D_801152E0;
    X14Offsets offsets = D_801152E8;
    u8 state = obj->unk5;
    /* Keep the model base in v1 and the depth in v0. Reusing a0 for the
       offset and Z pointer keeps the model sum before the Z load. */
    register u8 *volatile *base __asm__("v1");
    register s16 depth __asm__("v0");
    register Fix32 *z __asm__("a0");
    register u32 offset __asm__("a0");
    u8 *file;
    u8 *model;

    switch (state) {
    case 0:
        base = &D_1F800334;
        obj->unk5 = state + 1;
        /* The model offset and model pointer use separate loads of the base. */
        file = *base;
        model = *base;
        offset = *(u32 *)(file + 8);
        model += offset;
        obj->unkA4 = 1;
        obj->unk82 = 0x600;
        depth = obj->unkC & 3;
        /* Preserve the Z loads and the rotation resets before storing the model. */
        z = *(Fix32 *volatile *)&obj->unk44;
        depth = *(volatile s16 *)&depths.z[depth];
        *(volatile s32 *)&obj->unk84 = 0;
        *(volatile s32 *)&obj->unk88 = 0;
        *(volatile s32 *)&obj->unk8C = 0;
        *(u8 **)((u8 *)obj + 0xA0) = model;
        z->h.i += depth;
        obj->unk40->h.i += offsets.x[func_80022570() & 7];
        break;
    case 1:
        obj->y.w += obj->unk82 << 8;
        if (func_80022E44(obj)) obj->unk5++;
        break;
    case 2:
        obj->y.w += obj->unk82 << 8;
        switch (obj->unkC & 1) {
        case 0:
            obj->unk84 += 64;
            obj->unk8C += 32;
            break;
        case 1:
            obj->unk84 += 32;
            obj->unk8C += 64;
            break;
        }
        if (!func_80022E44(obj)) obj->unk4 = 3;
        break;
    }
}
