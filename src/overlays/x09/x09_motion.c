#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_801244B0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_8012477C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80124D7C);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80125410);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80125504);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_801257A8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80125BD8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80126028);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_801265D8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80126A14);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80126B64);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_801274C8);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_801276EC);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80127C00);

extern SAnimSet D_8012A62C[];

/* Select the animation and its starting frame. */
void func_80127E40(Obj *obj, s16 animation, s16 frame) {
    obj->unk24 = D_8012A62C[obj->unk3].anims[animation];
    func_80022A24(obj, frame);
}

/* Start the animation and move left until the object becomes inactive. */
void func_80127E94(Obj *obj) {
    Fix32 *x;
    u8 subtype;
    u8 phase;
    s32 dx;
    s32 dy;

    switch (obj->unk6) {
    case 0:
        subtype = obj->unk3;
        obj->unk2E = 1;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        phase = obj->unk6;
        obj->unk7C = -256;
        obj->unk7E = 0;
        obj->unk6 = phase + 1;
        /* Fall through. */
    case 1:
        func_80022A50(obj);
        x = obj->unk40;
        dx = obj->unk7C * 256;
        x->w += dx;
        dy = obj->unk7E * 256;
        obj->y.w += dy;
        if (obj->unk1 == 0) {
            obj->unk6 = 2;
        }
        break;
    case 2:
        obj->unk4 = 2;
        break;
    }
}

extern u8 D_8009C134;

/* Run the dialogue interaction and restore the object's saved facing. */
void func_80127F8C(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            u8 facing;

            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk24 = D_8012A62C[obj->unk3].anims[32];
            func_80022A24(obj, 0);
            facing = obj->unk68;
            *(s16 *)obj->padBC = obj->unk2E;
            obj->unk2E = facing & 1;
            if (!D_8009C134) {
                obj->unk90 = func_800307AC(2, 6, &pos);
            } else {
                obj->unk90 = func_800307AC(2, 7, &pos);
            }
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012A62C[obj->unk3].anims[24];
            func_800229FC(obj);
            /* Set the default delay before the progress flag is read. */
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C134) {
                func_8001E220(0x28, 0, 0);
                obj->unk20 = 200;
            }
            D_800A544A = 0;
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (--obj->unk20 != 0) {
            obj->unk6 = 9;
        }
        break;
    case 9: {
        s16 facing;

        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

extern u8 D_8009C134;

/* Move the sprite between its patrol bounds and advance on contact. */
void func_80128214(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 1;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        state = obj->unk6;
        obj->unk7C = -256;
        obj->unk7E = 0;
        obj->unk6 = state + 1;
        /* Fall through. */
    }
    case 1: {
        Fix32 *position;

        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += 0x60000;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        position = obj->unk40;
        obj->unk69 = 0;
        if (position->h.i < 1800) {
            obj->unk6 = 2;
        }
        break;
    }
    case 2: {
        u8 subtype = obj->unk3;
        u8 state;

        obj->unk2E = 0;
        obj->unk24 = D_8012A62C[subtype].anims[24];
        func_800229FC(obj);
        state = obj->unk6;
        obj->unk7C = 256;
        obj->unk7E = 0;
        obj->unk6 = state + 1;
        break;
    }
    case 3:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += 0x60000;
        func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16);
        if (obj->unk40->h.i > 1920) {
            obj->unk6 = 0;
        }
        break;
    }
    if (obj->unk68 != 0) {
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
    if (D_8009C134 == 0xFF && obj->unk1 == 0) {
        obj->unk4 = 3;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_8012843C);

extern SBoxAttr D_8012A624[];

/* Initialize collision bounds, model and animation from the subtype table. */
void func_8012868C(Obj *obj) {
    obj->unk6C = D_8012A624[obj->unk3].box[0];
    obj->unk6E = D_8012A624[obj->unk3].box[1];
    obj->unk70 = D_8012A624[obj->unk3].box[2];
    obj->unk72 = D_8012A624[obj->unk3].box[3];
    obj->unk1E = D_8012A624[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012A624[obj->unk3].idx];
    obj->unk24 = D_8012A624[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk0 = 10;
    obj->unkD = 1;
    obj->unk8 = 0x7C12;
    obj->unk8C = 0;
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}
void func_8012843C(Obj *);

/* Initialize, update, advance, or release the object. */
void func_801287FC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_8012868C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012843C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_801288A4);

/* Enter state 1 and clear both substates. */
inline void func_80128C48(Obj *obj) {
    obj->unk4 = 1;
    obj->unk5 = 0;
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80128C5C);

extern u8 D_800A5401;

/* Check player mode and position before starting the area event. */
inline s32 func_80128E14(void) {
    if (D_8009BCA2 == 0 || D_8009BCA0.unk0 != 0) {
        goto fail;
    }
    if (D_800A5401 == 0 && D_800A5460 == 0) {
        goto fail;
    }
    if ((u32)((u16)D_800A53D8[1] - 0x1034) >= 200) {
        goto fail;
    }
    if (D_800A53AE < -464) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

/* Set the object state to 3. */
inline void func_80128EAC(Obj *obj) {
    obj->unk4 = 3;
}

void func_80128C5C(Obj *obj);

/* Start the area event when the player meets its conditions, or finish the task. */
void func_80128EB8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128C48(obj);
        break;
    case 1:
        if (func_80128E14()) {
            func_80128C5C(obj);
        }
        break;
    case 2:
        func_80128EAC(obj);
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80128FE0);

INCLUDE_ASM("asm/overlays/x09/nonmatchings/x09_motion", func_80129240);

void func_80129240(Obj *obj);

/* Run the object update. */
void func_80129A28(Obj *obj) {
    func_80129240(obj);
}

/* Set the object state to 3. */
void func_80129A48(Obj *obj) {
    obj->unk4 = 3;
}

void func_80128FE0(Obj *obj);

/* Initialize, update, close, or release the object according to its state. */
void func_80129A54(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128FE0(obj);
        obj->unk4++;
        break;
    case 1:
        func_80129240(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
