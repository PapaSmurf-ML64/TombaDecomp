#include "common.h"

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_8011F7E4);

s32 func_8011F7E4(Obj *obj);

/* Run event 0x33 for variant one and advance its parent after the delay. */
void func_8011FA84(Obj *obj) {
    if (obj->unkC == 1) {
        switch (obj->unk6) {
        case 0:
            if (D_8009BCA8 && D_8009BCA9 == 0x33) {
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA6 = 1;
                obj->unk7 = 0;
                obj->unk6++;
            }
            break;
        case 1:
            if (func_8011F7E4(obj)) {
                obj->unk20 = 120;
                obj->unk6++;
            }
            break;
        case 2:
            if (--obj->unk20 == -1) obj->unk6++;
            break;
        case 3:
            D_8009BCA8 = 0;
            obj->unk5++;
            obj->unk90->unk5++;
            break;
        }
    } else if (obj->unkC) {
        obj->unk5 = obj->unk90->unk5;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_8011FBE0);

/* Move along the ground and transfer the position and angle to the player. */
void func_8011FF1C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unkB6 = 384;
        obj->unkB4 = 0;
        obj->unk80 = 0;
        break;
    case 1:
        obj->unk7C = (s16)obj->unkB6 >> 1;
        obj->unk40->w += (s16)obj->unkB6 << 8;
        obj->y.h.i += 2;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        obj->unk84 = (-D_1F80027E << 6) & 0xFFF;
        D_800A53D8[1] = obj->unk40->h.i;
        D_800A53AE = obj->y.h.i - 8;
        /* A scalar pointer load keeps this read after the player Y store. */
        D_800A53DC[1] = (*(Fix32 **)((u8 *)obj + 0x44))->h.i;
        D_800A5424 = obj->unk84 >> 4;
        break;
    case 2:
        break;
    }
    obj->unk80 -= obj->unk7C;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_80120054);

typedef struct {
    u8 pad[0xB4];
    Obj *parts[6];
} X00PartController;

Obj *func_80120DAC(u8 variant, s32 x, s32 y, s32 z);
void func_80120E30(X00PartController *controller);

/* Spawn five parts, trigger them together and wait before restarting. */
void func_80120474(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (obj->unk69 == 1) {
            X00PartController *controller = (X00PartController *)obj;

            controller->parts[0] = func_80120DAC(5, 2680, -1240, 370);
            controller->parts[1] = func_80120DAC(0, 2696, -1240, 370);
            controller->parts[2] = func_80120DAC(0, 2712, -1240, 370);
            controller->parts[3] = func_80120DAC(0, 2728, -1240, 370);
            controller->parts[4] = func_80120DAC(0, 2744, -1240, 370);
            controller->parts[5] = controller->parts[4];
            obj->unk22 = 120;
            obj->unk6++;
        }
        break;
    case 1:
        if (--obj->unk22 == -1) {
            func_80120E30((X00PartController *)obj);
            obj->unk22 = 30;
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk22 == -1) obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_801205CC);

void func_801205CC(Obj *obj);
extern s8 D_80138238[], D_80138239[];

/* Advance the rotation and spawn an offset sprite every eight updates. */
void func_8012095C(Obj *obj) {
    Obj *child;
    s32 index;

    if (!(++obj->unk20 & 7)) func_801205CC(obj);
    obj->unk88 = (obj->unk88 + 24) & 0xFFF;
    if (!(++obj->unk22 & 7)) {
        child = func_800183E4();
        if (child) {
            child->unk0 = 1;
            child->unk2 = 0x31;
            child->unk3 = 1;
            child->unkC = (D_1F800198 + *(u8 *)&D_1F8001F8) & 3;
            index = ((u32)obj->unk88 >> 8) & 0x1FE;
            child->unk40->w = obj->unk40->w + (D_80138238[index] << 16);
            child->y.w = obj->y.w + (D_80138239[index] << 16);
            child->unk44->w = obj->unk44->w - (16 << 16);
        }
    }
}

extern u8 D_801380B0[];

/* Delay the pair of offset effects, then blink before release. */
void func_80120A6C(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        obj->unkB4 = 60;
        obj->unk5++;
        break;
    case 1:
        if (--obj->unkB4 == 0xFFFF) obj->unk5++;
        break;
    case 2:
        obj->unkB4 = 120;
        obj->unk5++;
        break;
    case 3:
        if (!obj->unkC) {
            if (obj->unkB4 == 120) {
                func_80042104(D_801380B0, (s16 *)&obj->x, 32, -1024, (u8 *)obj);
            } else if (obj->unkB4 == 90) {
                func_80042104(D_801380B0, (s16 *)&obj->x, -32, -1024, (u8 *)obj);
            }
        }
        if (--obj->unkB4 == 0xFFFF) {
            obj->unkB4 = 90;
            obj->unk5++;
        }
        break;
    case 4:
        if (!((obj->unkB4 >> 1) & 1)) obj->unk1 = 0;
        if (--obj->unkB4 == 0xFFFF) obj->unk4 = 3;
        break;
    }
}

/* Control the part sequence and keep the rotating child in the parent's state. */
void func_80120BC0(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unkA = 19;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = 0;
        obj->unk20 = 0;
        obj->unk22 = 0;
        obj->unk74 = 0xA00;
        obj->unk76 = 0xA00;
        obj->unk78 = 0xA00;
        obj->unk69 = 0;
        if (obj->unkC == 0) {
            obj->unk6C = 12;
            obj->unk6E = 24;
            obj->unk70 = 12;
            obj->unk72 = 24;
        } else {
            obj->unk0 = 2;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 0) {
            func_80120474(obj);
            switch (obj->unk5) {
            case 0:
                if (obj->unk69 == 1) obj->unk5++;
                break;
            case 1:
                if ((u32)D_8009BCD4 < 50000) {
                    func_8001E220(16, 0, 0);
                    obj->unk5--;
                } else {
                    func_8001E31C(16, 0);
                    obj->unk4 = 2;
                    obj->unk5 = 0;
                    if (!obj->unkC) func_80120E30((X00PartController *)obj);
                }
                break;
            }
            obj->unk69 = 0;
        } else {
            func_8012095C(obj);
            obj->unk4 = obj->unk90->unk4;
        }
        break;
    case 2:
        func_80022E44(obj);
        if (obj->unkC) func_8012095C(obj);
        func_80120A6C(obj);
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Spawn a type 0x44 object at the supplied integer coordinates. */
Obj *func_80120DAC(u8 variant, s32 x, s32 y, s32 z) {
    Obj *obj = func_800183E4();

    if (obj != NULL) {
        obj->unkC = variant;
        obj->unk0 = 1;
        obj->unk2 = 0x44;
        obj->x.w = (u32)x << 16;
        obj->y.w = (u32)y << 16;
        obj->z.w = (u32)z << 16;
    }
    return obj;
}


/* Enter state 2 on the six objects referenced by the controller. */
void func_80120E30(X00PartController *controller) {
    controller->parts[0]->unk4 = 2;
    controller->parts[1]->unk4 = 2;
    controller->parts[2]->unk4 = 2;
    controller->parts[3]->unk4 = 2;
    controller->parts[4]->unk4 = 2;
    controller->parts[5]->unk4 = 2;
}

INCLUDE_ASM("asm/overlays/x00/nonmatchings/x00_8011F7E4", func_80120E78);
