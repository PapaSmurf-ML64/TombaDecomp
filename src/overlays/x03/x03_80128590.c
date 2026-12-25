#include "common.h"
#include "agentS_obj.h"

extern u8 D_8009C258;
extern SBoxAttr D_801350CC[];

/* Move left and down to a fixed point, then wait twice and set the event flag. */
void func_80128590(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E = 0;
        obj->unk30 = obj->unk40->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk7C = -384;
        obj->unk7E = 32;
        obj->unk1E = 1;
        obj->unk84 = 0;
        obj->unk3 = 1;
        obj->unk3C = D_1F8002C8[D_801350CC[obj->unk3].idx];
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->unk84 = (obj->unk84 + 4) & 0xFFF;
        obj->y.h.i = func_8002293C(obj->unk8C, 64) + obj->unk34;
        if (obj->unk40->h.i < 4860) {
            obj->unk40->h.i = 4860;
            obj->unk7E = 64;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 8;
        if (obj->unk7E > 384) {
            obj->unk7E = 384;
        }
        if (obj->y.h.i > -2402) {
            obj->y.h.i = -2402;
            obj->unk7E = 0;
            obj->unk20 = 30;
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk20 <= 0) {
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 4:
        if (--obj->unk20 <= 0) {
            obj->unk5 = 0;
            obj->unk6 = 0;
            D_8009C258 = 1;
        }
        break;
    }
}

extern u8 D_8009C12F;

/* Move upward with the player held 16 units above the actor. */
void func_80128780(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk7C = 128;
        obj->unk7E = -16;
        obj->unk2E = 0;
        obj->unk34 = obj->y.w;
        D_8009BCA0.unk1 = 1;
        obj->unk24 = D_801350CC[obj->unk3].anims[5];
        func_800229FC(obj);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->unk84 = (obj->unk84 + 4) & 0xFFF;
        obj->y.w = obj->unk34 + ((u32)func_8002293C(obj->unk8C, 64) << 16);
        obj->unk34 += obj->unk7E * 256;
        obj->unk7E -= 16;
        if (obj->unk7E < -384) {
            obj->unk7E = -384;
        }
        D_800A53D8[1] = obj->unk40->h.i;
        D_800A53AE = obj->y.h.i - 16;
        if (obj->unk1 == 0) {
            D_8009C12F = 2;
            obj->unk4 = 3;
        }
        break;
    }
}

/* Select the update for the current substate. */
void func_80128900(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_80128590(obj);
        break;
    case 2:
        func_80128780(obj);
        break;
    }
}

/* Show message 15 on interaction and restore the player when it finishes. */
void func_8012897C(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            s32 facing;

            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(2, 15, &pos);
            obj->unk24 = D_801350CC[obj->unk3].anims[9];
            func_80022A24(obj, 0);
#ifdef VERSION_JP
            D_800A53C6 = 0;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk6++;
#else
            obj->unk2E = obj->unk68 & 1;
            facing = obj->unk40->h.i < D_800A5398.unk40->h.i;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_800A53C6 = facing;
            obj->unk6++;
#endif
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifndef VERSION_JP
            obj->unk2E = 1;
#endif
            obj->unk24 = D_801350CC[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_8009BCA0.unk6 = 0;
            D_800A544A = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk68 = 0;
            obj->unk6 = 0;
        }
        break;
    }
    if (!obj->unk1) {
        obj->unk4 = 3;
    }
}

/* Animate or run the active substate. */
void func_80128B68(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80022A50(obj);
        break;
    case 1:
        func_8012897C(obj);
        break;
    }
}

void func_80127D6C(Obj *obj);
void func_80127F58(Obj *obj);
void func_80128148(Obj *obj);
void func_801282F0(Obj *obj);

/* Dispatch the actor variant and restrict player movement for variant 4. */
void func_80128BB8(Obj *obj) {
    switch (obj->unkBA) {
    case 0:
        switch (obj->unk5) {
        case 0:
            func_80127D6C(obj);
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            func_80128148(obj);
            break;
        }
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            func_80127F58(obj);
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            func_801282F0(obj);
            break;
        }
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            func_80022A50(obj);
            break;
        case 1:
            func_80128590(obj);
            break;
        case 2:
            func_80128780(obj);
            break;
        }
        break;
    case 3:
        switch (obj->unk5) {
        case 0:
            func_80022A50(obj);
            break;
        case 1:
            func_8012897C(obj);
            break;
        }
        break;
    case 4:
        if (!(D_8009C62B & 4) && D_800A53D8[1] > 160) {
            D_800A53D8[1] = 160;
        }
        func_80022A50(obj);
        break;
    }
}

/* Set subtype bounds, model and animation, then apply the area 2 override. */
void func_80128D7C(Obj *obj) {
    obj->unk6C = D_801350CC[obj->unk3].box[0];
    obj->unk6E = D_801350CC[obj->unk3].box[1];
    obj->unk70 = D_801350CC[obj->unk3].box[2];
    obj->unk72 = D_801350CC[obj->unk3].box[3];
    obj->unk1E = D_801350CC[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_801350CC[obj->unk3].idx];
    obj->unk24 = D_801350CC[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    /* Reset rotation before the area check. */
    *(volatile s32 *)&obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    if (D_8009BCCA == 2) {
        obj->unk24 = D_801350CC[obj->unk3].anims[0];
        func_800229FC(obj);
        obj->unk0 = 10;
        obj->unkD = 1;
        obj->unk8 = 0x784E;
    }
    obj->unk68 = 0;
    obj->unkF = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Update the actor and wait for variant 3 to finish animating before release. */
void func_80128F34(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128D7C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128BB8(obj);
        break;
    case 2:
        if (obj->unkBA == 3) {
            func_80022E44(obj);
            func_80022A50(obj);
            if (obj->unk1 == 0) {
                obj->unk4 = 3;
            }
        } else {
            obj->unk4++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
