#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80129010", func_80129010);

extern SBoxAttr D_80135108[];
extern u8 D_8009C12F, D_800A53A7;

/* Initialize the object bounds and choose its animation from the progress flag. */
void func_80129A28(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135108[obj->unk3].box[0];
    obj->unk6E = D_80135108[obj->unk3].box[1];
    obj->unk70 = D_80135108[obj->unk3].box[2];
    obj->unk72 = D_80135108[obj->unk3].box[3];
    obj->unk1E = D_80135108[obj->unk3].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->unk3C = D_1F8002C8[D_80135108[obj->unk3].idx];
    if (D_8009C12F != 0xFF) {
        obj->unk24 = D_80135108[obj->unk3].anims[1];
    } else {
        obj->unk24 = D_80135108[obj->unk3].anims[2];
    }
    func_800229FC(obj);
    flags = obj->unk1C;
    obj->unkA = 2;
    state = obj->unk4;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk68 = 0;
    obj->unk1C = flags | 0x80;
    layer = D_800A53A7;
    obj->unk4 = state + 1;
    obj->unkF = layer + 1;
}

extern u8 D_8009C36C, D_8009C3FC;

static inline s32 x03_EventActive(void) {
    return D_8009BCA8 == 1 && D_8009BCA9 == 0x42;
}

/* Start the progress event and prepare the transition to stage 10. */
void func_80129BE0(Obj *obj) {
    u8 step;

    switch (obj->unk4) {
    case 0:
        func_80129A28(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk3 != 0) break;
        switch (obj->unk5) {
        case 0:
            if ((D_8009C36C && D_8009C12F == 0xFF) ||
                x03_EventActive()) {
                D_8009C36C = 0;
                if (D_8009C12F != 0xFF) func_80029944(0x42, 5);
                obj->unk5++;
                obj->unk6 = 0;
            }
            break;
        case 1:
            func_80129010(obj);
            break;
        }
        break;
    case 2:
        step = obj->unk5;
        switch (step) {
        case 0:
            obj->unk5++;
            obj->unk6 = 0;
            func_8001F158(7);
            break;
        case 1:
            switch (obj->unk6) {
            case 0:
                D_800A5398.unk4 = 5;
                D_800A5398.unk5 = 98;
                D_8009BCA7 = 1;
                D_8009BCA0.unk3D = 3;
                obj->unk6++;
                break;
            case 1:
                if (D_8009BCA0.unk3D == 1) {
                    if (!D_8009C3FC) {
                        D_1F8003D0 = 0;
                        D_8009C3FC = 1;
                    } else {
                        D_1F8003D0 = 1;
                    }
                    D_1F8001CC = 1;
                    D_1F8001CD = 7;
                    D_1F8001C6 = 2;
                    func_80020C00(0);
                    func_80017154(1, D_8001F1C0);
                    obj->unk5++;
                    obj->unk6 = 0;
                }
                break;
            }
            break;
        case 2:
            D_8009C0FC = 10;
            D_8009C0FE = 0;
            D_8009C108 = 0;
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
