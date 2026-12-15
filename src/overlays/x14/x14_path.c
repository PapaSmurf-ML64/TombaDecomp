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

/* NONMATCHING notes: GCC shares the scratch matrix address across calls, 82/179 words differ. */
INCLUDE_ASM("asm/overlays/x14/nonmatchings/x14_path", func_80118694);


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
