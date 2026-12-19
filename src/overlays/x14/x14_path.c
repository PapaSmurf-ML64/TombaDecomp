#include "common.h"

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

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_80117D3C);

INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_8011812C);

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
