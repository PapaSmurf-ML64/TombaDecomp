#include "common.h"
#include "agentS_obj.h"

extern u8 D_800A53A7;
extern SBoxAttr D_8012E6DC[];

/* NONMATCHING notes: 3/320 words differ in position pointer setup for dialogue 9. */
INCLUDE_ASM("asm/overlays/x10/nonmatchings/x10_801252D4", func_801252D4);

void func_801252D4(Obj *obj);

/* Run dialogues 10 through 14 and handle the two stages of event 0x7F. */
void func_801257D4(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 2:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(5, 10, &pos);
        obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 3:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_8001E220(0x7F, 0, 0);
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 4:
        if (--obj->unk20 <= 0) {
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(5, 11, &pos);
            obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk6 = 15;
        }
        break;
    case 7:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(5, 12, &pos);
        obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 8:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80029944(0x59, 1);
            func_80029944(0x5D, 1);
            func_80029944(0x5E, 1);
            func_80029944(0x5F, 1);
            func_80029944(0x73, 1);
            func_80029788(0x60, 1, 1);
            func_8001E31C(0x7F, 1);
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 9:
        if (--obj->unk20 <= 0) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(5, 13, &pos);
            obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk6++;
        }
        break;
    case 10:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            goto lastDialogue;
        }
        break;
    case 0:
    case 5:
    case 11:
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->unk6++;
        break;
    case 1:
    case 6:
    case 12:
        obj->unk6++;
        break;
    case 13:
    lastDialogue:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(5, 14, &pos);
        obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6 = 15;
        break;
    case 15:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            D_800A539C = 1;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A544A = 0;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk2E = 1;
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

extern u8 D_8009C296[];

/* Select the dialogue sequence from progress and record each completed conversation. */
void func_80125BF4(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->unk6++;
        break;
    case 1:
        if (D_8009C1A5 == 0xFF) {
            obj->unk6 = !D_8009C296[1] ? 15 : 18;
        } else {
            obj->unk6 = !D_8009C296[0] ? 2 : 8;
        }
        break;
    case 2:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(5, 0, &pos);
        obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 3:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            func_8001E31C(0x76, 0);
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 4:
        if (--obj->unk20 <= 0) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(5, 1, &pos);
            obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk6++;
        }
        break;
    case 5:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            func_8001E220(0x7E, 0, 0);
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 6:
        if (--obj->unk20 <= 0) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(5, 2, &pos);
            obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk6++;
        }
        break;
    case 7:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            obj->unk6++;
        }
        break;
    case 8:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(5, 3, &pos);
        obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 9:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            D_8009C296[0] = 1;
            obj->unk6 = 30;
        }
        break;
    case 15:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(5, 4, &pos);
        obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 16:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            if (!D_8009C180) {
                func_8001E220(0x74, 0, 0);
                obj->unk20 = 300;
            } else {
                obj->unk20 = 1;
            }
            obj->unk6++;
        }
        break;
    case 17:
        if (--obj->unk20 <= 0) {
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            obj->unk6++;
        }
        break;
    case 18:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(5, 5, &pos);
        obj->unk24 = D_8012E6DC[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6++;
        break;
    case 19:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            D_8009C296[1] = 1;
            obj->unk6 = 30;
        }
        break;
    case 30:
        D_800A539C = 1;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk2E = 1;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

void func_80125120(Obj *obj);

/* Dispatch the current substate, then advance the animation. */
void func_801261C0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80125120(obj);
        break;
    case 1:
        func_80125BF4(obj);
        break;
    case 2:
        func_801252D4(obj);
        break;
    case 3:
        func_801257D4(obj);
        break;
    }
    func_80022A50(obj);
}

/* Initialize bounds and animation and offset the layer from the player. */
void func_80126268(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_8012E6DC[obj->unk3].box[0];
    obj->unk6E = D_8012E6DC[obj->unk3].box[1];
    obj->unk70 = D_8012E6DC[obj->unk3].box[2];
    obj->unk72 = D_8012E6DC[obj->unk3].box[3];
    obj->unk1E = D_8012E6DC[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E6DC[obj->unk3].idx];
    obj->unk24 = D_8012E6DC[obj->unk3].anims[0];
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
    obj->unkF = layer + 10;
}

/* Initialize, update the animation and substate, or release the object. */
void func_801263CC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80126268(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_80125120(obj);
            break;
        case 1:
            func_80125BF4(obj);
            break;
        case 2:
            func_801252D4(obj);
            break;
        case 3:
            func_801257D4(obj);
            break;
        }
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Oscillate the player's height and move horizontally according to the mode. */
void func_801264F8(Obj *obj, s32 mode) {
    s32 offset;

    if (mode >= 2) {
        obj->unkA7 += 2;
        offset = D_8007D988[obj->unkA7];
        D_800A5398.y.w = obj->unk34;
        D_800A5398.y.w += offset * 64;
        if (mode == 3) {
            *(s32 *)D_800A53D8 += 0x8000;
            if (D_800A53D8[1] > obj->unk30 + 64) {
                D_800A53D8[1] = obj->unk30 + 64;
            }
        } else if (mode == 4) {
            *(s32 *)D_800A53D8 -= 0x10000;
            if (D_800A53D8[1] < obj->unk30 - 32) {
                D_800A53D8[1] = obj->unk30 - 32;
            }
        } else if (D_800A53D8[1] != obj->unk30) {
            if (D_800A53D8[1] > obj->unk30) {
                *(s32 *)D_800A53D8 -= 0x8000;
            } else {
                *(s32 *)D_800A53D8 += 0x8000;
            }
        }
    } else {
        obj->unkA7 += 8;
        offset = D_8007D988[obj->unkA7];
        D_800A5398.y.w = obj->unk34;
        D_800A5398.y.w += offset * 128;
        if (mode && !(D_1F8001F8 & 31)) {
            func_8001FFE8(14);
        }
    }
}
