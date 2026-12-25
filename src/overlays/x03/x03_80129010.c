#include "common.h"
#include "agentS_obj.h"

extern SBoxAttr D_80135108[];
extern u8 D_8009C12F;

/* The continuation phase occupies two bytes in this actor. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

#ifdef VERSION_JP
/* Run the JP area warp transition helper shared by x03 triggers. */
static void x03_jp_warp_80128ADC(Obj *obj, s32 a1) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk6 = 0;
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            func_8001F158((s16)a1);
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 98;
            D_8009BCA7 = 1;
            D_8009BCA0.unk3D = 3;
            obj->unk6++;
            break;
        case 1:
            if (D_8009BCA0.unk3D == 1) {
                D_1F8001CC = 1;
                D_1F8001CD = a1;
                D_1F8001C6 = 2;
                func_80020C00(0);
                func_80017154(1, D_8001F1C0);
                obj->unk5 = 10;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            D_8009BCA0.unk3D = 4;
            func_8002065C();
            obj->unk6++;
            /* fall through */
        case 1:
            if (!D_8009BCA0.unk3D) {
                D_800A5398.unkB2 = 0;
                D_800A5398.unk4 = 1;
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
                D_8009BCA7 = 0;
                func_8001E31C(22, 0);
                obj->unk5 = 0;
            }
            break;
        }
        /* fall through */
    case 10:
        D_8009C0FC = 10;
        D_8009C0FE = 0;
        D_8009C108 = 0;
        D_1F8001D4->unk4C = 7;
        D_1F8001D4->unk4E = 0;
        break;
    }
}
#endif

/* Move the player onto the actor and run the departure sequence. */
void func_80129010(Obj *obj) {
    /* Preserve the unused stack space in this event handler. */
#ifdef VERSION_JP
    u8 unused[16];
#else
    u8 unused[16];
#endif
    s16 *playerY;
    s32 targetY;

    func_80022A50(obj);
    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 101;
        D_800A5398.unk6 = 0;
        D_800A5398.unk2E = 0;
        D_800A5398.unk7E = -512;
        D_800A5398.unk9C = 1;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->unk6++;
        break;
    case 1:
#ifdef VERSION_JP
        D_800A5398.unk40->h.i = obj->unk40->h.i;
        func_800EDDDC(&D_800A5398, 20, 0);
        obj->unk20 = 120;
#else
        if (D_8009C12F != 0xFF) {
            func_800EDDDC(&D_800A5398, 20, 0);
            obj->unk20 = 120;
        } else {
            func_800EDDDC(&D_800A5398, 20, 0);
            obj->unk20 = 60;
        }
#endif
        obj->unk6 = 2;
        break;
    case 2:
        if (--obj->unk20 <= 0) {
#ifdef VERSION_JP
            func_800EDEBC(&D_800A5398, 21);
            obj->unk6++;
#else
            D_800A5398.unk80 = (obj->unk40->w - D_800A5398.unk40->w) >> 6;
            /* Keep the player offset on the subtrahend. */
            targetY = D_800A5398.y.w + 0x1600;
            D_800A5398.unk82 = (obj->y.w - targetY) >> 6;
            D_800A5398.unk7E = -0x480;
            obj->unk20 = 64;
            func_800EDEBC(&D_800A5398, 21);
            obj->unk6++;
#endif
        }
        break;
    case 3:
#ifdef VERSION_JP
        D_800A5398.y.w += D_800A5398.unk7E * 256;
        D_800A5398.unk7E += 16;
        if (D_800A5398.unk7E > 0) {
            D_800A5398.unk9C = 2;
            D_800A5398.unk7E = 0;
            obj->unk6++;
        }
#else
        D_800A5398.unk40->w += D_800A5398.unk80;
        D_800A5398.y.w += D_800A5398.unk82;
        D_800A5398.y.w += D_800A5398.unk7E * 256;
        D_800A5398.unk7E += 32;
        if (--obj->unk20 <= 0) {
            func_800EDDDC(&D_800A5398, 13, 0);
            D_800A5398.unk40->h.i = obj->unk40->h.i;
            D_800A5398.y.h.i = obj->y.h.i - 16;
            D_800A5398.unk7E = 0;
            obj->unk6++;
        }
#endif
        break;
    case 4:
#ifdef VERSION_JP
        D_800A5398.y.w += D_800A5398.unk7E * 256;
        D_800A5398.unk7E += 16;
        if (D_800A5398.y.h.i > obj->y.h.i - 16) {
            D_800A5398.y.h.i = obj->y.h.i - 16;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 101;
            D_800A5398.unk6 = 0;
            D_800A5398.unk2E = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk40->h.i = obj->unk40->h.i;
            D_800A5398.y.h.i = obj->y.h.i - 16;
            func_800EDDDC(&D_800A5398, 13, 0);
            obj->unk6 = 10;
        }
#else
        /* Reuse the same coordinate address across both alignment stores. */
        playerY = &D_800A5398.y.h.i;
        *playerY = obj->y.h.i - 16;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 101;
        D_800A5398.unk6 = 0;
        D_800A5398.unk2E = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        D_800A5398.unk40->h.i = obj->unk40->h.i;
        *playerY = obj->y.h.i - 16;
        func_800EDDDC(&D_800A5398, 13, 0);
        obj->unk6 = 10;
#endif
        break;
    case 10:
        obj->unk6 = 70;
        break;
    case 50:
        func_8001E220(35, 0, 0);
#ifndef VERSION_JP
        obj->unk20 = 200;
#endif
        obj->unk6 = 120;
        NEXT_PHASE(obj) = 254;
        break;
    case 70:
        obj->unk69 = 0;
        if (D_8009C12F != 0xFF) {
            obj->unk6 = 71;
            obj->unk24 = D_80135108[obj->unk3].anims[1];
            func_80022A24(obj, 0);
        } else {
            obj->unk24 = D_80135108[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk20 = 60;
            obj->unk6 = 75;
        }
        break;
    case 71:
        obj->unk6++;
        break;
    case 72:
        obj->unk6++;
        break;
    case 73:
        obj->unk24 = D_80135108[obj->unk3].anims[0];
        func_80022A24(obj, 0);
        obj->unk20 = 100;
        obj->unk6++;
        break;
    case 74:
        if (--obj->unk20 == 0) {
            obj->unk24 = D_80135108[obj->unk3].anims[2];
            func_80022A24(obj, 0);
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 75:
        if (--obj->unk20 == 0) {
            obj->unk24 = D_80135108[obj->unk3].anims[3];
            func_80022A24(obj, 0);
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 76:
        if (--obj->unk20 == 0) {
            obj->unk24 = D_80135108[obj->unk3].anims[3];
            func_80022A24(obj, 0);
            obj->unk20 = 30;
            obj->unk6++;
        }
        break;
    case 77:
        if (--obj->unk20 == 0) {
            obj->unk24 = D_80135108[obj->unk3].anims[3];
            func_80022A24(obj, 0);
            obj->unk20 = 30;
            obj->unk6++;
        }
        break;
    case 78:
        if (--obj->unk20 == 0) {
            obj->unk24 = D_80135108[obj->unk3].anims[4];
            func_80022A24(obj, 0);
            obj->unk6++;
        }
        break;
    case 79:
        obj->unk20 = 100;
        obj->unk6++;
        /* fall through */
    case 80:
        D_800A5398.unk40->h.i = obj->unk40->h.i;
        D_800A5398.y.h.i = obj->y.h.i - 16;
        if (--obj->unk20 == 0) {
            obj->unk7E = -512;
            obj->unk24 = D_80135108[obj->unk3].anims[5];
            func_80022A24(obj, 0);
            obj->unk20 = 60;
            obj->unk6++;
        }
        break;
    case 81:
        D_800A5398.unk40->h.i = obj->unk40->h.i;
        D_800A5398.y.h.i = obj->y.h.i - 16;
        if (--obj->unk20 == 0) {
            obj->unk2E = 0;
            obj->unk24 = D_80135108[obj->unk3].anims[5];
            func_80022A24(obj, 0);
            obj->unk20 = 60;
            obj->unk7C = -80;
            obj->unk6++;
            obj->unk7C = (obj->unk2E & 1) ? -160 : 160;
        } else {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        break;
    case 82:
        D_800A5398.unk40->h.i = obj->unk40->h.i;
        D_800A5398.y.h.i = obj->y.h.i - 16;
        if (!obj->unk1) {
            if (D_8009C12F != 0xFF) {
                D_800A5398.unk1 = 0;
                func_8001E31C(35, 0);
#ifdef VERSION_JP
                obj->unk6 = 120;
#else
                obj->unk20 = 360;
#endif
            } else {
                D_800A5398.unk1 = 0;
#ifdef VERSION_JP
                obj->unk6 = 120;
#else
                obj->unk20 = 8;
#endif
            }
#ifndef VERSION_JP
            obj->unk6 = 120;
#endif
            NEXT_PHASE(obj) = 254;
        } else {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        break;
    case 90:
        obj->unk24 = D_80135108[obj->unk3].anims[1];
        func_80022A24(obj, 0);
        obj->unk6 = 91;
        break;
    case 91:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80135108[obj->unk3].anims[1];
            func_80022A24(obj, 0);
            obj->unk6 = NEXT_PHASE(obj);
        }
        break;
    case 110:
        obj->unk20 = 200;
        obj->unk6 = 111;
        break;
    case 111:
        if (--obj->unk20 == 0) {
            obj->unk6 = NEXT_PHASE(obj);
        }
        break;
    case 100:
        D_8009BCA0.unk3D = 4;
        obj->unk6 = NEXT_PHASE(obj);
        break;
    case 101:
        D_8009BCA0.unk3D = 3;
        obj->unk6 = NEXT_PHASE(obj);
        break;
    case 102:
        D_8009BCA0.unk3D = 4;
        obj->unk6 = 104;
        break;
    case 103:
        D_8009BCA0.unk3D = 3;
        obj->unk6 = 104;
        break;
    case 104:
        if (D_8009BCA0.unk3D != 3 && D_8009BCA0.unk3D != 4) {
            obj->unk6 = NEXT_PHASE(obj);
        }
        break;
    case 120:
#ifdef VERSION_JP
        obj->unk20 = 200;
#endif
        obj->unk6 = 121;
        break;
    case 121:
        if (--obj->unk20 == 0) {
            obj->unk6 = 122;
        }
        break;
    case 122:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA0.unk6 = 0;
        D_8009BCA8 = 0;
        D_800A5398.unk9C = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 101;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        switch (NEXT_PHASE(obj)) {
        case 240:
            obj->unk6 = 240;
            break;
        case 250:
            obj->unk6 = 250;
            break;
        case 252:
            obj->unk5++;
            obj->unk6 = 0;
            break;
        case 253:
            obj->unk4 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        case 254:
            obj->unk4++;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        default:
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
        break;
    case 240:
        obj->unk24 = 0;
        break;
    case 250:
        obj->unk4 = 2;
        break;
    }
}

#undef NEXT_PHASE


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
            if (!(D_8009C36C && D_8009C12F == 0xFF)) {
                s32 active = D_8009BCA8 == 1 && D_8009BCA9 == 0x42;
                if (!active) break;
            }
            {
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
#ifdef VERSION_JP
        x03_jp_warp_80128ADC(obj, 7);
#else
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
#endif
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

#ifdef VERSION_JP
/* Unused duplicate of the JP area warp helper emitted at the end of this TU. */
void func_80129974(Obj *obj, s32 a1) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk6 = 0;
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            func_8001F158((s16)a1);
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 98;
            D_8009BCA7 = 1;
            D_8009BCA0.unk3D = 3;
            obj->unk6++;
            break;
        case 1:
            if (D_8009BCA0.unk3D == 1) {
                D_1F8001CC = 1;
                D_1F8001CD = a1;
                D_1F8001C6 = 2;
                func_80020C00(0);
                func_80017154(1, D_8001F1C0);
                obj->unk5 = 10;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            D_8009BCA0.unk3D = 4;
            func_8002065C();
            obj->unk6++;
            /* fall through */
        case 1:
            if (!D_8009BCA0.unk3D) {
                D_800A5398.unkB2 = 0;
                D_800A5398.unk4 = 1;
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
                D_8009BCA7 = 0;
                func_8001E31C(22, 0);
                obj->unk5 = 0;
            }
            break;
        }
        /* fall through */
    case 10:
        D_8009C0FC = 10;
        D_8009C0FE = 0;
        D_8009C108 = 0;
        D_1F8001D4->unk4C = 7;
        D_1F8001D4->unk4E = 0;
        break;
    }
}
#endif
