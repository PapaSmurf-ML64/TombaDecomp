#include "common.h"
#include "gte_macros.h"

#ifndef VERSION_JP
void func_80116DF8(Obj *);
void func_801170E4(Obj *);
void func_80117398(Obj *);
void func_801176E0(Obj *);
void func_80117894(Obj *);

/* Dispatch the effect variant and emit paired or periodic children. */
void func_80117AB0(Obj *obj) {
    u8 state = obj->unk4;
    Obj *child;
    s32 i;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        break;
    case 1:
        switch (obj->unk3) {
        case 0:
            func_80116DF8(obj);
            break;
        case 1:
            func_801170E4(obj);
            break;
        case 2:
            func_80117398(obj);
            break;
        case 3:
            if (--obj->unk20 == -1) {
                obj->unk4 = 3;
            }
            for (i = 0; i < 2; i++) {
                child = func_800183E4();
                if (child != NULL) {
                    child->unk0 = 1;
                    child->unk2 = 0x61;
                    child->unk3 = 4;
                    child->unkC = obj->unk20;
                    child->unkA = 20;
                    child->unk40->h.i = obj->unk40->h.i;
                    child->y.h.i = obj->y.h.i;
                    child->unk44->h.i = obj->unk44->h.i;
                }
            }
            break;
        case 4:
            func_801176E0(obj);
            break;
        case 5: {
            u8 substate = obj->unk5;
            switch (substate) {
            case 0:
                obj->unk5 = substate + 1;
                obj->unk20 = 0;
                break;
            case 1:
                if (!(D_1F8001F8 & 3)) {
                    child = func_800183E4();
                    if (child != NULL) {
                        child->unk0 = 1;
                        child->unk2 = 0x61;
                        child->unk3 = 6;
                        child->unkA = 22;
                        child->unkC = obj->unk20;
                        child->unk40->h.i = obj->unk40->h.i;
                        child->y.h.i = obj->y.h.i;
                        child->unk44->h.i = obj->unk44->h.i;
                        obj->unk20++;
                    }
                }
                break;
            }
            break;
        }
        case 6:
            func_80117894(obj);
            break;
        }
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} X14PolyG3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} X14PolyG4;

/* Transform and submit a semi-transparent Gouraud triangle and its draw mode. */
void func_80117D3C(Obj *obj) {
    GteMatrix *rotMat;
    GteMatrix *mat;
    GteSVec *pos;
    X14PolyG3 *poly;
    void *mode;

    rotMat = &D_1F800020;
    func_80024AEC(rotMat);
    RotMatrixZ(obj->unk8C, rotMat);
    RotMatrixX(obj->unk84, rotMat);
    RotMatrixY(obj->unk88, rotMat);
    pos = &D_1F800068;
    pos->x = obj->x.h.i;
    D_1F800068.y = obj->y.h.i;
    D_1F800068.z = obj->z.h.i;
    mat = &D_1F800000;
    MulMatrix0(&D_1F8000C0.mat, rotMat, mat);
    ApplyRotMatrix(pos, mat->t);
    mat->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetRotMatrix(mat);
    SetTransMatrix(mat);

    poly = (X14PolyG3 *)D_1F800164;
    poly->code = 0x33;
    if (obj->unk3 == 0) {
        u8 c;

        poly->b0 = 0;
        poly->g0 = 0;
        poly->r0 = 0;
        poly->b1 = 0;
        poly->g1 = 0;
        poly->r1 = 0;
        c = *(u8 *)&obj->unk30;
        poly->b2 = c;
        poly->g2 = c;
        poly->r2 = c;
    } else if (obj->unk3 == 4) {
        switch (*(s16 *)&obj->unkAC) {
        case 0: {
            u16 c0 = obj->unk74;
            u16 c1;
            u16 c2;
            u8 q;

            poly->b0 = c0;
            q = (u8)c0 / 3U;
            poly->g0 = q;
            poly->r0 = q;
            c1 = obj->unk76;
            poly->b1 = c1;
            q = (u8)c1 / 3U;
            poly->g1 = q;
            poly->r1 = q;
            c2 = obj->unk78;
            poly->b2 = c2;
            q = (u8)c2 / 3U;
            poly->g2 = q;
            poly->r2 = q;
            break;
        }
        case 1: {
            u16 c0 = obj->unk74;
            u16 c1;
            u16 c2;

            poly->b0 = c0;
            poly->g0 = c0;
            poly->r0 = c0;
            c1 = obj->unk76;
            poly->b1 = c1;
            poly->g1 = c1;
            poly->r1 = c1;
            c2 = obj->unk78;
            poly->b2 = c2;
            poly->g2 = c2;
            poly->r2 = c2;
            break;
        }
        case 2: {
            u8 c0 = *(u8 *)&obj->unk74;
            u8 c1;
            u8 c2;

            poly->b0 = 0;
            poly->g0 = c0;
            poly->r0 = c0;
            c1 = *(u8 *)&obj->unk76;
            poly->b1 = 0;
            poly->g1 = c1;
            poly->r1 = c1;
            c2 = *(u8 *)&obj->unk78;
            poly->b2 = 0;
            poly->g2 = c2;
            poly->r2 = c2;
            break;
        }
        }
    }

    gte_ldv3(&obj->unkB4, obj->padBC, &obj->unkC4);
    gte_rtpt();
    gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
    gte_avsz3();
    gte_stotz(&D_1F800070);

    if (obj->unkB != 0) {
        func_80045C00(&poly->tag, D_1F8001E0 + 0x10, D_1F800070, obj->unkF, 0x06000000);
    } else {
        func_80045BA4(&poly->tag, D_1F8001E0 + 0x10, D_1F800070, obj->unkF, 0x06000000);
    }
    D_1F800164 += sizeof(*poly);
    mode = D_1F800164;
#ifdef VERSION_EU
    SetDrawMode(mode, 0, 0, 0x20, NULL);
#else
    SetDrawMode(mode, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x80 : 0x20, NULL);
#endif
    if (obj->unkB != 0) {
        AddPrim(D_1F8001E0 + (obj->unkF * 4 + 0x10), mode);
    } else {
        AddPrim(D_1F8001E0 + (D_1F800070 * 4 + 0x10) + obj->unkF * 4, mode);
    }
    D_1F800164 += 0xC;
}

/* Transform and submit a semi-transparent Gouraud quad and its draw mode. */
void func_8011812C(Obj *obj) {
    GteMatrix *rotMat;
    GteMatrix *mat;
    GteSVec *pos;
    X14PolyG4 *poly;
    void *mode;
    u16 c0, c1, c2, c3;
    u8 q;
    void *v3;

    rotMat = &D_1F800020;
    func_80024AEC(rotMat);
    RotMatrixZ(obj->unk8C, rotMat);
    RotMatrixX(obj->unk84, rotMat);
    RotMatrixY(obj->unk88, rotMat);
    pos = &D_1F800068;
    pos->x = obj->x.h.i;
    D_1F800068.y = obj->y.h.i;
    D_1F800068.z = obj->z.h.i;
    mat = &D_1F800000;
    MulMatrix0(&D_1F8000C0.mat, rotMat, mat);
    ApplyRotMatrix(pos, mat->t);
    mat->t[0] += D_1F8000C0.mat.t[0];
    D_1F800000.t[1] += D_1F8000C0.mat.t[1];
    D_1F800000.t[2] += D_1F8000C0.mat.t[2];
    SetRotMatrix(mat);
    SetTransMatrix(mat);

    poly = (X14PolyG4 *)D_1F800164;
    poly->code = 0x3B;
    c0 = obj->unk74;
    poly->b0 = c0;
    q = (u8)c0 / 3U;
    poly->g0 = q;
    poly->r0 = q;
    c1 = obj->unk76;
    poly->b1 = c1;
    q = (u8)c1 / 3U;
    poly->g1 = q;
    poly->r1 = q;
    c2 = obj->unk78;
    poly->b2 = c2;
    q = (u8)c2 / 3U;
    poly->g2 = q;
    poly->r2 = q;
    c3 = obj->unk7A;
    poly->b3 = c3;
    q = (u8)c3 / 3U;
    poly->g3 = q;
    poly->r3 = q;

    v3 = &obj->unkCC;
    gte_ldv3(&obj->unkB4, obj->padBC, &obj->unkC4);
    gte_rtpt();
    gte_stsxy3_m(*(u32 *)&poly->x0, *(u32 *)&poly->x1, *(u32 *)&poly->x2);
    gte_ldv0(v3);
    gte_rtps();
    gte_avsz4();
    gte_stotz(&D_1F800070);
    gte_stsxy(&poly->x3);

    func_80045BA4(&poly->tag, D_1F8001E0 + 0x10, D_1F800070, obj->unkF, 0x08000000);
    D_1F800164 += sizeof(*poly);
    mode = D_1F800164;
#ifdef VERSION_EU
    SetDrawMode(mode, 0, 0, 0x20, NULL);
#else
    SetDrawMode(mode, 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x80 : 0x20, NULL);
#endif
    AddPrim(D_1F8001E0 + (D_1F800070 * 4 + 0x10) + obj->unkF * 4, mode);
    D_1F800164 += 0xC;
}
#endif

extern s32 D_8009BCBC;

/* Spin at constant speed, then reverse direction over a timed cycle. */
void func_80118420(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        obj->unk20 = 600;
        obj->unk80 = 0x1800;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk7C = -64;
        obj->unk2E = 0;
        D_8009BCBC = (s32)obj;
        break;
    case 1:
        obj->unk8C = (obj->unk8C - (obj->unk80 >> 8)) & 0xFFF;
        if (--obj->unk20 == -1) {
            obj->unk6++;
            obj->unk2E = 1 - obj->unk2E;
        }
        break;
    case 2:
        obj->unk8C = (obj->unk8C - (obj->unk80 >> 8)) & 0xFFF;
        obj->unk80 += obj->unk7C;
        if (obj->unk80 <= -0x1800 || obj->unk80 >= 0x1800) {
            obj->unk20 = 600;
            obj->unk6--;
            obj->unk7C *= -1;
        }
        break;
    }
}

extern s16 D_80124F74[];

/* Rotate through half a turn when the parent changes direction. */
void func_8011855C(Obj *obj) {
    u8 state = obj->unk6;

    switch (state) {
    case 0:
        obj->unk6 = state + 1;
        obj->unk8C = D_80124F74[obj->unkC];
        break;
    case 1:
        if (obj->unk90->unk80 == 0) {
            obj->unk2E = obj->unk90->unk2E;
            if (obj->unk2E) {
                obj->unk6 = 2;
                obj->unk82 = 0;
                obj->unk7E = 64;
            } else {
                obj->unk6 = 3;
                obj->unk82 = 0;
                obj->unk7E = -64;
            }
        }
        break;
    case 2:
        obj->unk82 += obj->unk7E;
        obj->unk84 += obj->unk82 >> 8;
        if (obj->unk84 >= 0x800) {
            obj->unk84 = 0x800;
            obj->unk6 = 1;
        }
        break;
    case 3:
        obj->unk82 += obj->unk7E;
        obj->unk84 += obj->unk82 >> 8;
        if (obj->unk84 <= 0) {
            obj->unk84 = 0;
            obj->unk6 = 1;
        }
        break;
    }
}

extern s8 D_80124F7C[], D_80124F7D[];

/* Spawn four linked parts, then rotate the parent and transform each part. */
void func_80118694(Obj *obj) {
    u8 state = obj->unk4;
    s16 i;
    Obj *child, *parent;
    GteSVec vector;
    s32 *pos;
    /* Load the model base separately for the offset lookup and pointer sum. */
    u8 *volatile *models;
    /* Reload the scratch address into each argument register instead of saving it across calls. */
    register GteMatrix *matrix __asm__("a1");
    register GteMatrix *init __asm__("a0");

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk0 = 2;
        if (obj->unk3) break;
        i = 0;
        models = &D_1F800334;
        for (; i < 4; i++) {
            child = func_80018474();
            if (child != NULL) {
                child->unk0 = 2;
                child->unk2 = 0x2A;
                child->unk3 = 1;
                child->unkC = i;
                child->unkA = 21;
                child->unk30 = D_80124F7C[i * 2] * 65536;
                child->unk34 = D_80124F7D[i * 2] * 65536;
                child->unk38 = 0;
                child->unk40->w = obj->unk40->w + child->unk30;
                child->y.w = obj->y.w + child->unk34;
                child->unk44->w = obj->unk44->w + child->unk38;
                *(u8 **)((u8 *)child + 0xA0) = *(u32 *)(*models + 48) + *models;
                child->unkA4 = 0;
                child->unk90 = obj;
                child->unk94 = NULL;
            }
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk3 == 0) {
            func_80118420(obj);
            func_80024AEC(obj->pad48);
            vector.x = obj->unk84;
            vector.y = obj->unk88;
            vector.z = obj->unk8C;
            RotMatrix(&vector, obj->pad48);
        } else {
            func_8011855C(obj);
            parent = obj->unk90;
            init = &D_1F800000;
            func_80024AEC(init);
            matrix = &D_1F800000;
            RotMatrixX(obj->unk84, matrix);
            matrix = &D_1F800000;
            RotMatrixZ(obj->unk8C, matrix);
            vector.x = obj->unk30 >> 16;
            vector.y = obj->unk34 >> 16;
            vector.z = obj->unk38 >> 16;
            matrix = &D_1F800000;
            MulMatrix0(parent->pad48, matrix, obj->pad48);
            pos = ((GteMatrix *)obj->pad48)->t;
            ApplyRotMatrix(&vector, pos);
            pos[0] += parent->x.h.i;
            pos[1] += parent->y.h.i;
            pos[2] += parent->z.h.i;
            obj->x.h.i = pos[0];
            obj->y.h.i = pos[1];
            obj->z.h.i = pos[2];
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}


/* Initialize, update, or release the object according to its state. */
void func_80118960(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk0 = 2;
        break;
    case 1:
        func_80022E44(obj);
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}
