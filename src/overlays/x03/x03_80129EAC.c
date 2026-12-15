#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80129EAC", func_80129EAC);

extern SBoxAttr D_80135114[];
extern u8 D_800A53A7;

/* Initialize bounds and select the starting animation frame. */
void func_8012A634(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135114[obj->unk3].box[0];
    obj->unk6E = D_80135114[obj->unk3].box[1];
    obj->unk70 = D_80135114[obj->unk3].box[2];
    obj->unk72 = D_80135114[obj->unk3].box[3];
    obj->unk1E = D_80135114[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80135114[obj->unk3].idx];
    func_800229FC(obj);
    obj->unk24 = D_80135114[obj->unk3].anims[4];
    func_80022A24(obj, 0);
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

void func_80129EAC(Obj *obj);
extern u8 D_8009C36B;

/* Test the alternate trigger for event 0x7D. */
static inline s32 has_event_7d(void) {
    return D_8009BCA8 == 1 && D_8009BCA9 == 0x7D;
}

/* Start the interaction on contact or event 0x7D and animate the active sprite. */
void func_8012A7A4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012A634(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 40) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68) {
                    obj->unk5++;
                } else if (has_event_7d()) {
                    D_8009BCA8 = 0;
                    if (!D_8009C36B) {
                        D_8009C36B = 1;
                    }
                    obj->unk5++;
                }
                break;
            case 1:
                func_80129EAC(obj);
                break;
            }
        }
        if (obj->unk24 && obj->unk0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern u8 D_8009C1C5;

/* Advance on contact or initialize the active substate when progress is complete. */
inline void func_8012A92C(Obj *obj) {
    if (obj->unk68) {
        obj->unk5++;
    }
    if (D_8009C1C5 == 0xFF && obj->unk5 == 0) {
        obj->unk88 = 1;
        obj->unk5 = 1;
        obj->unk6 = 0x46;
    }
}

/* Check both progress flags. */
s16 func_8012A98C(void) {
    if (D_8009C430 && D_8009C1C5 != 0xFF) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80129EAC", func_8012A9BC);

void func_8012A9BC(Obj *obj);

/* Advance the trigger and run its active substate for index 40. */
inline void func_8012B008(Obj *obj) {
    if (obj->unkC == 40) {
        switch (obj->unk5) {
        case 0:
            func_8012A92C(obj);
            break;
        case 1:
            func_8012A9BC(obj);
            break;
        }
    }
}

INCLUDE_ASM("asm/overlays/x03/nonmatchings/x03_80129EAC", func_8012B0AC);

void func_8012B0AC(Obj *obj);

/* Initialize the trigger, dispatch its active update and release it. */
void func_8012B22C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012B0AC(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_8012B008(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
