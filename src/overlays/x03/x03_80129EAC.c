#include "common.h"
#include "agentS_obj.h"

extern SBoxAttr D_80135114[];
extern u8 D_8009C130, D_8009C36B;

/* The trigger stores a halfword continuation across unkC2 and padC3. */
#define NEXT_PHASE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

/* Face the player, run the dialogue and jump sequence, then restore control. */
void func_80129EAC(Obj *obj) {
    SPos pos;
    s32 progress;
    s32 ready;

    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk2E = D_800A5398.unk40->h.i < obj->unk40->h.i;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        break;
    case 1:
        D_8009BCA0.unk6 = 1;
        obj->unk6 = 10;
        break;
    case 10:
        progress = D_8009C130;
        if (progress != 0xFF) {
            ready = 0;
            if (D_8009C36B) {
                /* Read D_8009C130 again through game state to preserve the separate flag check. */
                ready = ((u8 *)&D_8009BCA0)[0x490] != 0xFF;
            }
            if (ready) {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(3, 1, &pos);
                obj->unk6 = 90;
                NEXT_PHASE(obj) = 70;
            } else if (!progress) {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(3, 0, &pos);
                obj->unk6 = 90;
                NEXT_PHASE(obj) = 50;
            } else {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(3, 2, &pos);
                obj->unk6 = 90;
                NEXT_PHASE(obj) = 122;
            }
        } else {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 3, &pos);
            obj->unk6 = 90;
            NEXT_PHASE(obj) = 122;
        }
        break;
    case 50:
        func_8001E220(36, 0, 0);
        obj->unk6 = 120;
        NEXT_PHASE(obj) = 251;
        break;
    case 51:
        break;
    case 70:
        obj->unk2E ^= 1;
        obj->unk7C = (obj->unk2E & 1) ? -160 : 160;
        obj->unk7E = -1536;
        obj->unk69 = 0;
        obj->unk6 = 71;
        obj->unk24 = D_80135114[obj->unk3].anims[1];
        func_80022A24(obj, 0);
        break;
    case 71:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 64;
        func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
        if (obj->unk7E > 0) {
            obj->unk6 = 72;
        }
        break;
    case 72:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 64;
        func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i) || obj->unk7E > 1536) {
            obj->unk6 = 73;
        }
        break;
    case 73:
        func_8001E31C(36, 0);
        obj->unk2E ^= 1;
        obj->unk24 = D_80135114[obj->unk3].anims[4];
        func_80022A24(obj, 0);
        obj->unk6 = 120;
        NEXT_PHASE(obj) = 251;
        break;
    case 90:
        obj->unk24 = D_80135114[obj->unk3].anims[5];
        func_80022A24(obj, 0);
        obj->unk6 = 91;
        break;
    case 91:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80135114[obj->unk3].anims[4];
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
        obj->unk20 = 200;
        obj->unk6 = 121;
        break;
    case 121:
        if (--obj->unk20 == 0) {
            obj->unk6 = 122;
        }
        break;
    case 122:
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
                } else {
                    s32 active = D_8009BCA8 == 1 && D_8009BCA9 == 0x7D;
                    if (!active) break;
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
void func_8012A92C(Obj *obj) {
    if (obj->unk68) {
        obj->unk5++;
    }
    if (D_8009C1C5 == 0xFF && obj->unk5 == 0) {
#ifndef VERSION_JP
        obj->unk88 = 1;
#endif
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

extern SBoxAttr D_80135120[];

/* Handle interaction, dialogue, jumping and player release for trigger 40. */
void func_8012A9BC(Obj *obj) {
    SPos pos;
    s32 progress;
    s32 ready;

    func_80022A50(obj);
    switch (obj->unk6) {
    case 0:
        if (D_8009C1C5 == 0xFF) {
            obj->unk68 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        }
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
        progress = D_8009C1C5;
        if (progress != 0xFF) {
            ready = 0;
            if (D_8009C430) {
                /* Read D_8009C1C5 again through game state to preserve the separate flag check. */
                ready = ((u8 *)&D_8009BCA0)[0x525] != 0xFF;
            }
            if (ready) {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(4, 1, &pos);
                obj->unk6 = 90;
                NEXT_PHASE(obj) = 70;
            } else if (!progress) {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(4, 0, &pos);
                obj->unk6 = 90;
                NEXT_PHASE(obj) = 50;
            } else {
                pos = *(SPos *)&obj->x;
                obj->unk90 = func_800307AC(4, 0, &pos);
                obj->unk6 = 90;
                NEXT_PHASE(obj) = 122;
            }
        } else {
            obj->unk6 = 90;
            NEXT_PHASE(obj) = 122;
        }
        break;
    case 50:
        func_8001E220(185, 0, 0);
        obj->unk6 = 120;
        break;
    case 51:
        break;
    case 70:
        obj->unk24 = D_80135120[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk7C = 256;
        obj->unk7E = -1024;
        obj->unk2E = 0;
        obj->unk69 = 0;
        obj->unk6 = 71;
        break;
    case 71:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 64;
        func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
        if (obj->unk7E > 0) {
            obj->unk6 = 72;
        }
        if (!obj->unk1) {
            obj->unk6 = 73;
        }
        break;
    case 72:
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 64;
        func_80043AB0((u8 *)obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i)) {
            obj->unk6 = 70;
        }
        if (!obj->unk1) {
            obj->unk6 = 73;
        }
        break;
    case 73:
        func_8001E31C(185, 0);
        obj->unk6 = 120;
        NEXT_PHASE(obj) = 250;
        break;
    case 90:
        obj->unk24 = D_80135120[obj->unk3].anims[1];
        func_80022A24(obj, 0);
        obj->unk6 = 91;
        break;
    case 91:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_80135120[obj->unk3].anims[0];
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
    case 123:
        if (obj->unk20 <= 0) {
            obj->unk20 = 4;
        }
        obj->unk6 = 121;
        break;
    case 120:
        obj->unk20 = 200;
        obj->unk6 = 121;
        break;
    case 121:
        if (--obj->unk20 == 0) {
            obj->unk6 = 122;
        }
        break;
    case 122:
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk6 = 0;
#ifdef VERSION_JP
        D_800A5398.unkB2 = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
#else
        if (!obj->unk88) {
            D_800A5398.unkB2 = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
        }
#endif
        obj->unk68 = 0;
        if (NEXT_PHASE(obj) == 240) {
            obj->unk6 = 240;
        } else if (NEXT_PHASE(obj) == 250) {
            obj->unk6 = 250;
        } else {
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

/* Advance the trigger and run its active substate for index 40. */
void func_8012B008(Obj *obj) {
    if (obj->unkC == 40) {
        switch (obj->unk5) {
        case 0:
            if (obj->unk68) {
                obj->unk5++;
            }
            if (D_8009C1C5 == 0xFF && obj->unk5 == 0) {
#ifndef VERSION_JP
                obj->unk88 = 1;
#endif
                obj->unk5 = 1;
                obj->unk6 = 0x46;
            }
            break;
        case 1:
            func_8012A9BC(obj);
            break;
        }
    }
}

/* Set the trigger bounds and animation, then retire completed triggers. */
void func_8012B0AC(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_80135120[obj->unk3].box[0];
    obj->unk6E = D_80135120[obj->unk3].box[1];
    obj->unk70 = D_80135120[obj->unk3].box[2];
    obj->unk72 = D_80135120[obj->unk3].box[3];
    obj->unk1E = D_80135120[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80135120[obj->unk3].idx];
    obj->unk24 = D_80135120[obj->unk3].anims[0];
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
#ifndef VERSION_JP
    /* Keep this clear after the layer read and state update. */
    *(s32 *)((u8 *)obj + 0x88) = 0;
#endif
    obj->unkF = layer + 1;
    if (D_8009C1C5 == 0xFF) {
        obj->unk4 = 3;
    }
}

/* Initialize the trigger, dispatch its active update and release it. */
void func_8012B22C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8012B0AC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 40) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk68) {
                    obj->unk5++;
                }
                if (D_8009C1C5 == 0xFF && obj->unk5 == 0) {
#ifndef VERSION_JP
                    obj->unk88 = 1;
#endif
                    obj->unk5 = 1;
                    obj->unk6 = 0x46;
                }
                break;
            case 1:
                func_8012A9BC(obj);
                break;
            }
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

#ifdef VERSION_JP
/* Unused duplicate of the JP area warp helper emitted at the end of this TU. */
void func_8012AFF0(Obj *obj, s32 a1) {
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
