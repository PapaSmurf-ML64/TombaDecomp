#include "common.h"
#include "agentS_obj.h"

void func_80125120(Obj *obj);

extern SBoxAttr D_8012E6D0[];
extern u8 D_8009C4AB;

#ifdef VERSION_JP
extern void func_8001F158(s16);
extern void func_80020C00(s32);
extern void func_8001F1C0(void);
extern void func_80017154(s32, void *);
extern void func_8002065C(void);

/* JP-only transition sequence handler for stage exit/fade and event 22. */
void func_jp_x10_80123744(Obj *obj, s32 arg) {
    switch (obj->unk5) {
    case 0:
        obj->unk5++;
        obj->unk6 = 0;
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            func_8001F158((s16)arg);
            D_800A539C = 5;
            D_800A539D = 98;
            D_8009BCA7 = 1;
            D_8009BCA0.unk3D = 3;
            obj->unk6++;
            break;
        case 1:
            if (D_8009BCA0.unk3D == 1) {
                *(u8 *)0x1F8001CC = 1;
                *(u8 *)0x1F8001CD = arg;
                *(s16 *)0x1F8001C6 = 2;
                func_80020C00(0);
                func_80017154(1, func_8001F1C0);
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
                D_800A544A = 0;
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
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

/* This overlay stores its 16-bit continuation state across info3's unkC2 and padC3. */
#define X10_NEXT_STATE(obj) (*(u16 *)((u8 *)(obj) + 0xC2))

/* Run the event dialogue, timed movement and player release for variant 0x28. */
void func_801246CC(Obj *obj) {
    SPos pos;
    u8 progress;
    s32 available;
    s32 trigger;

    switch (obj->unk6) {
    case 0:
        D_800A539C = 5;
        D_800A539D = 0;
        D_800A539E = 0;
        /* The byte-offset view keeps this store ahead of the event flags. */
        *(u16 *)((u8 *)obj + 0x2E) = obj->unk68 & 1;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->unk6++;
        break;
    case 1:
        D_8009BCA0.unk6 = 1;
        obj->unk6 = 10;
        break;
    case 10:
        progress = D_8009C15A;
        if (progress == 0xFF) {
            break;
        }
        trigger = (D_8009BCA8 == 1 && D_8009BCA9 == 0x9F);
        available = 0;
        if (trigger) {
            /* Read D_8009C15A through the progress table so GCC reloads it. */
            available = D_8009C10C[0x4E] != 0xFF;
        }
        if (available) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(4, 3, &pos);
            func_80029944(0x9F, 1);
            D_8009BCA8 = 0;
            obj->unk6 = 90;
            X10_NEXT_STATE(obj) = 70;
        } else if (!progress) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(4, 0, &pos);
            obj->unk6 = 90;
            X10_NEXT_STATE(obj) = 50;
        } else if (obj->unk68 && D_8009C4AB) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(4, 2, &pos);
            obj->unk6 = 90;
            X10_NEXT_STATE(obj) = 122;
        } else {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(4, 1, &pos);
            obj->unk6 = 90;
            X10_NEXT_STATE(obj) = 122;
        }
        break;
    case 50:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(4, 1, &pos);
        obj->unk6 = 90;
        X10_NEXT_STATE(obj) = 51;
        break;
    case 51:
        if (!D_8009C15A) {
            func_8001E220(0x4E, 0, 0);
        }
        obj->unk6 = 120;
        X10_NEXT_STATE(obj) = 251;
        break;
    case 70:
        obj->unk2E = 1;
        obj->unk7C = 0x600;
        obj->unk6 = 71;
        obj->unk69 = 0;
        obj->unk20 = 200;
        obj->unk24 = D_8012E6D0[obj->unk3].anims[1];
        func_80022A24(obj, 0);
        func_8001E31C(0x4E, 0);
        break;
    case 71:
        obj->unk44->w += obj->unk7C * 256;
        if (--obj->unk20 == 0) {
            obj->unk6 = 120;
            X10_NEXT_STATE(obj) = 250;
        }
        break;
    /* Distinct empty cases preserve the switch comparisons. */
    case 72:
        break;
    case 73:
        break;
    case 90:
        obj->unk24 = D_8012E6D0[obj->unk3].anims[2];
        func_80022A24(obj, 0);
        obj->unk6 = 91;
        break;
    case 91:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk24 = D_8012E6D0[obj->unk3].anims[0];
            func_80022A24(obj, 0);
            obj->unk6 = X10_NEXT_STATE(obj);
        }
        break;
    case 110:
        obj->unk20 = 200;
        obj->unk6 = 111;
        break;
    case 111:
        if (--obj->unk20 == 0) {
            obj->unk6 = X10_NEXT_STATE(obj);
        }
        break;
    case 100:
        D_8009BCA0.unk3D = 4;
        obj->unk6 = X10_NEXT_STATE(obj);
        break;
    case 101:
        D_8009BCA0.unk3D = 3;
        obj->unk6 = X10_NEXT_STATE(obj);
        break;
    case 103:
        D_8009BCA0.unk3D = 3;
        obj->unk6 = 104;
        break;
    case 102:
        D_8009BCA0.unk3D = 4;
        obj->unk6 = 104;
        break;
    case 104:
        if (D_8009BCA0.unk3D != 3 && D_8009BCA0.unk3D != 4) {
            obj->unk6 = X10_NEXT_STATE(obj);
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
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA0.unk6 = 0;
        D_800A544A = 0;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        switch (X10_NEXT_STATE(obj)) {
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
        obj->unk24 = NULL;
        break;
    case 250:
        obj->unk4 = 2;
        break;
    }
}

#undef X10_NEXT_STATE


/* Initialize bounds and select the first animation frame. */
void func_80124E00(Obj *obj) {
    u8 flags, state, layer;

    obj->unk6C = D_8012E6D0[obj->unk3].box[0];
    obj->unk6E = D_8012E6D0[obj->unk3].box[1];
    obj->unk70 = D_8012E6D0[obj->unk3].box[2];
    obj->unk72 = D_8012E6D0[obj->unk3].box[3];
    obj->unk1E = D_8012E6D0[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_8012E6D0[obj->unk3].idx];
    func_800229FC(obj);
    obj->unk24 = D_8012E6D0[obj->unk3].anims[0];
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

/* Run the variant 0x28 interaction and animate active objects. */
void func_80124F70(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80124E00(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unkC == 0x28) {
            switch (obj->unk5) {
            case 0:
                if (!obj->unk68) {
                    s32 trigger = D_8009BCA8 == 1 && D_8009BCA9 == 0x9F;

                    if (!trigger) {
                        break;
                    }
                }
                obj->unk5++;
                break;
            case 1:
                func_801246CC(obj);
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

extern SAnimSet D_8012E6E4[];

/* Select the animation and its starting frame for the object subtype. */
void func_801250CC(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_8012E6E4[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

extern u8 D_8009C44F[];
extern u8 D_8009C1A8, D_8009C18B;
extern u8 D_8009C465, D_8009C469, D_8009C46A, D_8009C46B, D_8009C47F;

/* Select the interaction substates from the contact bit and progress flags. */
void func_80125120(Obj *obj) {
    s16 i;
    s16 count;
    s8 complete;
    s32 state;

    if (obj->unk68) {
        obj->unk2E = obj->unk68 & 1;
        complete = 1;
        for (i = 0; i < 10; i++) {
            if (!D_8009C44F[i]) {
                complete = 0;
            }
        }
        if (D_8009C18A && complete) {
            state = 2;
            goto reset;
        } else if (D_8009C18A != 0xFF) {
            state = 1;
            goto reset;
        } else if (D_8009C1A8 && D_8009C180 == 0xFF) {
            count = 0;
            if (D_8009C465) {
                count++;
            }
            if (D_8009C469) {
                count++;
            }
            if (D_8009C46A) {
                count++;
            }
            if (D_8009C46B) {
                count++;
            }
            if (D_8009C47F) {
                count++;
            }
            if (count == 5) {
                obj->unk5 = 3;
                obj->unk6 = 5;
            } else {
                switch (D_8009C18B) {
                case 0:
                    state = 3;
                    goto reset;
                case 0xFF:
                    obj->unk5 = 3;
                    obj->unk6 = 11;
                    break;
                default:
                    obj->unk5 = 3;
                    obj->unk6 = 4;
                    break;
                }
            }
        } else {
            obj->unk5 = 2;
            obj->unk6 = 8;
        }
        goto done;
    reset:
        obj->unk5 = state;
        obj->unk6 = 0;
    done:
        obj->unk68 = 0;
    }
}
