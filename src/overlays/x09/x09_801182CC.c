#include "common.h"
#include "agentS_obj.h"

/* Second source file in the x09 overlay's own code: its rodata starts a new
 * object at 0x80115274 (func_801182CC's jump table). The text boundary is
 * provisional: the file starts after func_80118150, at or before func_801182CC. */

extern void (*D_8007C59C[])(Obj *);
extern void (*D_8007C5B8[])(Obj *);
void func_801155C8(Obj *obj);
void func_801158F0(Obj *obj);
void func_80115F20(u8 *obj);
void func_80116B48(Obj *obj);
void func_80116C00(Obj *obj);
void func_80117098(Obj *obj);
void func_80116C7C(Obj *obj);
void func_80116DEC(Obj *obj);
void func_80116F40(Obj *obj);
Obj *func_80117210(Obj *parent, s32 index);
extern void *D_8012DD68[];

extern u8 D_8009C3E6;

/* Wait for the start flag, set up the collision boxes and pose, then hand over to the sprite update. */
void func_801182CC(Obj *obj) {
    s16 *box;

    switch (obj->unk5) {
    case 0:
        if (D_8009C3E6) {
            obj->unk20 = 16;
            obj->unk5++;
        }
        if (obj->unk3 != 1) {
            func_80022E44(obj);
        }
        return;
    case 1:
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        if (obj->unk3 != 1) {
            func_80022E44(obj);
        }
        return;
    case 2:
        if (obj->unk3 == 0) {
            box = (s16 *)&obj->unkB4;
            box[0] = -0x35;
            box[1] = -0x2C;
            box[2] = 0;
            box[4] = 0x34;
            box[5] = -0x2C;
            box[6] = 0;
            box[8] = -0x35;
            box[9] = 0x14;
            box[10] = 0;
            box[12] = 0x34;
            box[13] = 0x14;
            box[14] = 0;
            obj->unk24 = D_8012DD68[11];
        }
        obj->unk20 = 8;
        obj->unk5++;
        func_80022E44(obj);
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        func_80022E44(obj);
        break;
    case 4:
        obj->unk1E = 1;
        obj->unk5++;
        if (obj->unk3 == 0) {
            obj->unk3 = 0;
            obj->unkC = 0;
            obj->unk24 = D_8012DD68[0];
            func_80117CC0(obj);
        } else {
            obj->unk3 = 1;
            obj->unkC = 3;
            obj->unk24 = D_8012DD68[3];
            func_800229FC(obj);
            func_80117CC0(obj);
            D_8009BCA0.unk8 = 0;
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk6 = 0;
            func_80029944(0x8A, 1);
        }
        func_80022E44(obj);
        break;
    case 5:
        if (obj->unk3 == 1) {
            func_80022A50(obj);
            func_80118150(obj);
        }
        func_80022E44(obj);
        break;
    }
}

void func_801182CC(Obj *obj);
void func_8011869C(Obj *obj);

/* Initialize and update the sprite pair, resuming from state 2 in mode 32. */
void func_80118500(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u8 step = obj->unk5;

        switch (step) {
        case 0:
            obj->unk5 = step + 1;
            break;
        case 1:
            obj->unk4 = state + 1;
            obj->unk5 = 0;
            obj->unk84 = 0;
            obj->unk88 = 0;
            obj->unk8C = 0;
            obj->unk5C = obj->x.h.i;
            *(s32 *)obj->pad60 = obj->y.h.i;
            obj->unk64 = obj->z.h.i;
            if (obj->unk2E & 0x80) {
                func_80117F48(obj);
            } else {
                func_80117DD0(obj);
            }
            break;
        }
        break;
    }
    case 1:
        if (D_8009BCA0.unk2C != 32 && D_8009BCA2 == 1) {
            obj->unk4 = state + 1;
            break;
        }
        func_80116814(obj);
        if (obj->unk2E & 0x80) {
            func_801182CC(obj);
        } else {
            func_80022E44(obj);
            if (obj->unk3 != 0) {
                func_8011869C(obj);
            }
        }
        break;
    case 2:
        if (D_8009BCA0.unk2C == 32) {
            obj->unk4 = state - 1;
        }
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Switch between three poses as the linked object's mode changes, playing a cue every 240 ticks. */
void func_8011869C(Obj *obj) {
    u8 mode;

    switch (obj->unk5) {
    case 0:
        switch (obj->unk6) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->unk6A;
            if (mode == 1) {
                obj->unk6 = 1;
                obj->unkC = 4;
                obj->unk24 = D_8012DD68[4];
                func_800229FC(obj);
                func_80117CC0(obj);
            } else if (mode == 2) {
                obj->unk6 = 2;
                obj->unkC = 9;
                obj->unk24 = D_8012DD68[9];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unkC = 2;
                obj->unk24 = D_8012DD68[2];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk5 = 2;
                obj->unk6 = 0;
                obj->unkC = 3;
                obj->unk24 = D_8012DD68[3];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            mode = (*(Obj **)((u8 *)obj + 0xA8))->unk6A;
            if (mode == 1) {
                if (obj->unk1) {
                    func_80022A50(obj);
                    if (++obj->unk20 % 240 == 0) {
                        func_8001FFE8(0x91);
                    }
                }
            } else if (mode == 3) {
                obj->unk6 = 1;
                obj->unkC = 5;
                obj->unk24 = D_8012DD68[5];
                func_800229FC(obj);
                func_80117CC0(obj);
            } else if (mode == 2) {
                obj->unk6 = 2;
                obj->unkC = 6;
                obj->unk24 = D_8012DD68[6];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unkC = 1;
                obj->unk24 = D_8012DD68[1];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk5 = 2;
                obj->unk6 = 0;
                obj->unkC = 3;
                obj->unk24 = D_8012DD68[3];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            if ((*(Obj **)((u8 *)obj + 0xA8))->unk6A == 2 && obj->unk1) {
                func_80022A50(obj);
                if (++obj->unk20 % 240 == 0) {
                    func_8001FFE8(0x92);
                }
            }
            mode = (*(Obj **)((u8 *)obj + 0xA8))->unk6A;
            if (mode == 3) {
                obj->unk6 = 1;
                obj->unkC = 8;
                obj->unk24 = D_8012DD68[8];
                func_800229FC(obj);
                func_80117CC0(obj);
            } else if (mode == 1) {
                obj->unk6 = 2;
                obj->unkC = 7;
                obj->unk24 = D_8012DD68[7];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 1:
            if (func_80022A50(obj)) {
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unkC = 1;
                obj->unk24 = D_8012DD68[1];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        case 2:
            if (func_80022A50(obj)) {
                obj->unk5 = 1;
                obj->unk6 = 0;
                obj->unkC = 2;
                obj->unk24 = D_8012DD68[2];
                func_800229FC(obj);
                func_80117CC0(obj);
            }
            break;
        }
        break;
    }
}

extern void **D_80129EE8[];
extern u16 D_80129EF4[], D_80129EFC[];

/* Decode scale and rotation from the two nibbles of the sprite parameter. */
void func_80118ABC(Obj *obj) {
    u8 state = obj->unk4;
    u32 scale, rotation;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk1E = 10;
        obj->unkD = 1;
        obj->unk8 = ((D_80129EFC[obj->unk3] + obj->unkC) << 6) |
                    ((D_80129EF4[obj->unk3] >> 4) & 0x3F);
        obj->unk3C = D_1F8002C8[3];
        obj->unk24 = D_80129EE8[obj->unk3][0];
        scale = *(u8 *)&obj->unk6C >> 4;
        if (scale < 12) {
            obj->unk64 = 0x1000 + scale * 1024;
        } else {
            obj->unk64 = 0x1000 - (scale - 11) * 512;
        }
        rotation = *(u8 *)&obj->unk6C & 15;
        if (rotation < 8) {
            obj->unk8C = rotation * 4;
        } else {
            obj->unk8C = (-(s32)((rotation - 7) * 32) / 8) & 255;
        }
        break;
    case 1:
#ifdef VERSION_JP
        func_80022C08(obj, 200);
#else
        func_80022D3C(obj, 200);
#endif
        break;
    case 2:
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}
