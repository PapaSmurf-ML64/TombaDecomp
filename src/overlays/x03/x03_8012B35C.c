#include "common.h"
#include "agentS_obj.h"

extern SBoxAttr D_80135138[];
extern u8 D_8009C12D;

/* The continuation field spans unkC2 and padC3. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

/* Run trigger 41's dialogue and movement sequence and restore control. */
void func_8012B35C(Obj *obj) {
    SPos pos;
    s32 progress;
    s32 ready;

    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk2E = obj->unk68 & 1;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        break;
    case 1:
        D_8009BCA0.unk6 = 1;
        obj->unk6 = 10;
        break;
    case 10:
        progress = D_8009C12D;
        if (progress != 0xFF) {
            ready = 0;
            if (D_8009BCCA == 5) {
                /* Read D_8009C12D again through game state for this separate test. */
                ready = ((u8 *)&D_8009BCA0)[0x48D] == 1;
            }
            if (ready) {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(2, 3, &pos);
                obj->unk6 = 90;
                NEXT_PHASE(obj) = 70;
                break;
            }
            if (!progress) {
                obj->unk6 = 30;
                break;
            }
        }
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(2, 3, &pos);
        obj->unk6 = 90;
        NEXT_PHASE(obj) = 122;
        break;
    case 30:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(2, 0, &pos);
        obj->unk6 = 90;
        NEXT_PHASE(obj) = 31;
        break;
    case 31:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(2, 1, &pos);
        obj->unk6 = 90;
        NEXT_PHASE(obj) = 50;
        break;
    case 50:
        func_8001E220(33, 0, 0);
        obj->unk6 = 90;
        NEXT_PHASE(obj) = 51;
        break;
    case 51:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(2, 2, &pos);
        obj->unk6 = 90;
        NEXT_PHASE(obj) = 52;
        break;
    case 70:
        obj->unk2E = 1;
        obj->unk7C = -160;
        obj->unk69 = 0;
        obj->unk6 = 71;
        obj->unk24 = D_80135138[obj->unk3].anims[6];
        func_80022A24(obj, 0);
        break;
    case 71:
        obj->unk40->w += obj->unk7C * 256;
        if (func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E) == 2) {
            obj->unk6 = 72;
        }
        break;
    case 72:
        func_8001E31C(33, 0);
        obj->unk24 = D_80135138[obj->unk3].anims[4];
        func_80022A24(obj, 0);
        /* fall through */
    case 52:
        obj->unk6 = 122;
        NEXT_PHASE(obj) = 251;
        break;
    case 90:
        obj->unk24 = D_80135138[obj->unk3].anims[1];
        func_80022A24(obj, 0);
        obj->unk6 = 91;
        break;
    case 91:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (D_8009C12D != 0xFF) {
                obj->unk24 = D_80135138[obj->unk3].anims[5];
                func_80022A24(obj, 0);
            } else {
                obj->unk24 = D_80135138[obj->unk3].anims[4];
                func_80022A24(obj, 0);
            }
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
        obj->unk2E = 1;
        obj->unk20 = 200;
        obj->unk6 = 121;
        break;
    case 121:
        if (--obj->unk20 == 0) {
            obj->unk6 = 122;
        }
        break;
    case 122:
        obj->unk2E = 1;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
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
void func_8012B9DC(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135138[obj->unk3].box[0];
    obj->unk6E = D_80135138[obj->unk3].box[1];
    obj->unk70 = D_80135138[obj->unk3].box[2];
    obj->unk72 = D_80135138[obj->unk3].box[3];
    obj->unk1E = D_80135138[obj->unk3].unk1E;
    /* Store the model before reading the animation progress flag. */
    *(volatile s32 *)&obj->unk3C = D_1F8002C8[D_80135138[obj->unk3].idx];
    if (D_8009C12D != 0xFF) {
        obj->unk24 = D_80135138[obj->unk3].anims[5];
        func_80022A24(obj, 0);
    } else {
        obj->unk24 = D_80135138[obj->unk3].anims[4];
        func_80022A24(obj, 0);
#ifdef VERSION_JP
        obj->unk40->h.i -= 32;
#else
        obj->unk40->h.i = 3149;
#endif
    }
    flags = obj->unk1C;
    obj->unk2E = 1;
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


/* Update the trigger at index 41 and advance active animations. */
void func_8012BBA8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012B9DC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 41) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68) {
                    obj->unk5++;
                }
                break;
            case 1:
                func_8012B35C(obj);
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

extern u8 D_8009C26B;

extern void *D_80138D88;
extern void *D_80138D8C;

/* Use halfword offsets for the timers and velocities so their stores stay
 * ahead of the animation changes. The animation index spans unkAC and unkAD. */
/* Move the player with the falling actor and wait briefly after landing. */
void func_8012BCCC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C62B & 2) {
            obj->unk5 = 4;
            obj->x.h.i = 2114;
            obj->y.h.i = -910;
            break;
        }
        obj->unk6A = 0;
        obj->unk0 = 1;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk6A) {
            D_8009C26B = 1;
            *(s16 *)((u8 *)obj + 0x20) = 1;
            obj->unk69 = 0;
            *(s16 *)((u8 *)obj + 0x82) = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 12;
            obj->unk6++;
            obj->unk24 = D_80138D8C;
            func_800229FC(obj);
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->x.w += 0x14000;
        D_800A5398.x.w += 0x14000;
        obj->unk82 += 32;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        {
            s32 ground;
            {
                if (func_800436CC((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 16)) {
                    ground = 1;
                    goto groundChecked;
                }
                ground = func_800436CC((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 16) != 0;
            }
        groundChecked:
            if (ground) {
                *(s16 *)((u8 *)obj + 0x20) = 10;
                obj->unk69 = 0;
                *(s16 *)((u8 *)obj + 0xAC) = 11;
                obj->unk6++;
                obj->unk24 = D_80138D88;
                func_800229FC(obj);
            }
        }
        break;
    case 3:
        func_80022A50(obj);
        if (--obj->unk20 == 0) {
            obj->unk5++;
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_80138D70;
extern void *D_80138D80;

/* Use halfword facing stores to keep the state and animation updates ordered. */
/* On contact, turn toward the player and wait for message 5 to finish. */
void func_8012BF60(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->unk6) {
    case 0:
        *(u16 *)((u8 *)obj + 0x2E) = 1;
        obj->unk68 = 0;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        obj->unk6++;
        obj->unk24 = D_80138D80;
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk68) {
            D_800A5398.unk4 = 5;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            *(s16 *)((u8 *)obj + 0xAC) = 5;
            obj->unk6++;
            *(u16 *)((u8 *)obj + 0x2E) = obj->unk68 & 1;
            obj->unk24 = D_80138D70;
            func_800229FC(obj);
            D_8009C26B = 2;
            obj->unk90 = func_800307AC(6, 5, &pos);
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
#ifdef VERSION_JP
            D_800A5398.unk4 = 1;
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.unkA = 0;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
#else
            obj->unk5 = 2;
            obj->unk6 = 1;
            obj->unk68 = 1;
#endif
        }
        break;
    }
}

/* Advance on event state 3 or show message 6 and release the player. */
void func_8012C110(Obj *obj) {
    SPos pos = *(SPos *)&obj->x;

    switch (obj->unk6) {
    case 0:
        obj->unk68 = 0;
        *(s16 *)((u8 *)obj + 0xAC) = 9;
        obj->unk6++;
        obj->unk24 = D_80138D80;
        func_800229FC(obj);
        break;
    case 1:
        func_80022A50(obj);
        if (D_8009C26B == 3) {
            obj->unk5++;
            obj->unk6 = 0;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
        } else if (obj->unk68) {
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
            /* Keep the message pointer store ahead of the animation change. */
            *(Obj **)((u8 *)obj + 0x90) = func_800307AC(6, 6, &pos);
            *(s16 *)((u8 *)obj + 0xAC) = 5;
            obj->unk6++;
            *(u16 *)((u8 *)obj + 0x2E) = obj->unk68 & 1;
            obj->unk24 = D_80138D70;
            func_800229FC(obj);
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk68 = 0;
            obj->unk6 = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.unkA = 0;
            func_8001E220(173, 0, 1);
        }
        break;
    }
}
