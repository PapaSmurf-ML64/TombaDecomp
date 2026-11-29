#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_800EE0B0[];
extern u8 D_800A5403;
extern u16 D_800A39D8;
extern u8 *D_800EE044;

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E77DC);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E79F8);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E7C30);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E7D60);

extern u16 D_1F80016A; /* camera x */
extern u16 D_1F80016E; /* camera y */

/* Type-5 decoration: when on screen (or linked to a parent) start a
   16-frame spin, turning by 0x40 per frame in the unkC direction. */
void func_800E7EA4(SObj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unkC == 0) {
            if ((u16)(obj->unk40[1] - D_1F80016A + 0x20) <= 0x40 &&
                (u16)(((u16 *)&obj->y)[1] - D_1F80016E + 0x30) <= 0x60) {
                obj->unk20 = 0x10;
                obj->unk5++;
            }
        } else {
            obj->unk20 = 0x10;
            obj->unk5 = obj->unk90->unk5;
        }
        break;
    case 1:
        if (obj->unkC == 0) {
            obj->unk8C += 0x40;
        } else {
            obj->unk8C -= 0x40;
        }
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 2:
        break;
    }
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E7FAC);

/* Object task for decorations: 0 = init rotation from unk2E, 1 = animate
   and run the per-type update (types 2, 5, 6), 3 = free. */
void func_800E80F0(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = obj->unk2E << 9;
        break;
    case 1:
        if (D_800A5403 == 0) {
            func_80022E44(obj);
            switch (obj->unk3) {
            case 2:
                func_800E7D60(obj);
                break;
            case 5:
                func_800E7EA4(obj);
                break;
            case 6:
                func_800E7FAC(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern u8 D_8009C19C;

/* Object task: 0 = skip straight to 3 if D_8009C19C is set, 1 = animate
   unless a character is selected, 3 = free (func_800187D4). */
void func_800E8208(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C19C != 0) {
            obj->unk4 = 3;
        } else {
            obj->unk4 = state + 1;
        }
        break;
    case 1:
        if (D_800A5403 == 0) {
            func_80022E44(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Object task: 0 = activate (unk0 = 2), 1 = animate unless a character is
   selected, 3 = free (func_800187D4). */
void func_800E82BC(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk0 = 2;
        break;
    case 1:
        if (D_800A5403 == 0) {
            func_80022E44(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8358);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8560);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8758);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8964);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8A20);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8B6C);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8C84);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8CE4);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E8EF8);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E9004);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E91B4);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E935C);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E95A4);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E9708);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E9990);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E9ED0);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EA094);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EAAC8);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EAFA8);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EB218);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EB324);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EB5B8);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EB728);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EB858);

/* Sets unk68 if the map cell at (x, y + 0x540) has flag 0x80. */
void func_800EBAF8(SObj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
        s32 row = ((y + 0x540) >> 3) * D_800A39D8;
        u8 cell = D_800EE044[(s16)((x >> 3) + row)];
        obj->unk68 = 0;
        if (cell & 0x80) {
            obj->unk68 = 1;
        }
    }
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EBB6C);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EBD20);

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800EBED4(SObj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;
    obj->unk24 = D_800EE0B0[obj->unk3].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->unkD2 = i;
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800EBF48(SObj *obj) {
    switch (obj->unk6) {
    case 0: {
        s16 i = obj->unk2E;
        obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
        func_80022A24(obj, 0);
        obj->unkD2 = i;
        obj->unk6++;
    }
    case 1:
        func_80022A50(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EBFE8);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EC1E0);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EC3D4);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EC608);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EC838);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ECAF4);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ECE6C);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ECF74);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ED030);

/* Object task: 0 = init (func_800ED030), 1 = layer -4, animate, update
   (func_800ECE6C), 2 = advance, 3 = free. */
void func_800ED1C4(SObj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800ED030(obj);
        break;
    case 1:
        *(s8 *)&obj->unkF = -4;
        func_80022E44(obj);
        func_800ECE6C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ED274);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ED48C);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ED5AC);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ED760);

/* Event sub-state: once game-state byte 2 is set, lock the game for 200
   frames (probably a cutscene) with func_8001E31C(0x4F, 0); then unlock and
   restore the player. */
void func_800ED8F0(SObj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            D_800A5398.unk5 = 2;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk6 = 0;
            obj->unk8 = 200;
            func_8001E31C(0x4F, 0);
            obj->unk6++;
        }
        break;
    case 1:
        if (--obj->unk8 <= 0) {
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unkAC = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ED9E8);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EDC18);

extern u8 D_8009C15B;
extern u8 D_8009C189;

/* Picks the next sub-state from func_800EDC18 and two progress flags. */
void func_800EDD58(SObj *obj) {
    u8 next;

    if ((s16)func_800EDC18(obj) != 0) {
        next = 3;
    } else if (D_8009C15B != 0xFF) {
        next = 2;
    } else if (D_8009C189 == 1) {
        next = 1;
    } else {
        return;
    }
    obj->unk5 = next;
    obj->unk6 = 0;
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EDDBC);

/* Menu task: 0 = init (func_800ED5AC), 1 = update (func_800EDDBC),
   2 = close, 3 = free. */
void func_800EDF64(SObj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800ED5AC(obj);
        obj->unk4++;
        break;
    case 1:
        func_800EDDBC(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C(obj);
        break;
    }
}
