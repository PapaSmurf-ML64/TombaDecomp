#include "common.h"
#include "agentS_obj.h"

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_801267AC);

extern void *D_80134094;

/* Approach the camera coordinates, track them on arrival and exit above y = -130. */
void func_80126DC4(Obj *obj) {
    SVec2 from, to;
    s32 close;

    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        from.x = obj->unk40->h.i;
        from.y = obj->y.h.i;
        to.x = D_1F80016A;
        to.y = D_1F80016E;
        obj->unk88 = func_8002331C(from, to);
        if ((u32)(obj->unk88 - 4) < 188) {
            obj->unk2E = 1;
        } else {
            obj->unk2E = 0;
        }
        obj->unk20 = 32;
        obj->unk80 = 128;
        /* Fall through. */
    case 1:
        func_80022A50(obj);
        obj->unk40->w += D_8007DB88[(u8)obj->unk88] * obj->unk80 >> 4;
        obj->y.w += D_8007D988[(u8)obj->unk88] * obj->unk80 >> 4;
        if ((u16)(obj->y.h.i - D_1F80016E + 32) > 64) {
            close = 0;
        } else {
            close = (u16)(obj->unk40->h.i - D_1F80016A + 16) <= 32;
        }
        if (close) {
            obj->unk6++;
            obj->unk24 = D_80134094;
            func_800229FC(obj);
        } else if (--obj->unk20 == -1) {
            obj->unk6 = 0;
        }
        break;
    case 2:
        /* Scalar stores preserve both coordinate reads. Read the high half
           of the fixed-point value before testing camera y again. */
        *(s16 *)((u8 *)obj->unk40 + 2) = D_1F80016A;
        *(s16 *)((u8 *)obj + 0x16) = ((Fix32 *)&D_1F80016C)->h.i;
        if (D_1F80016E < -130) {
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

extern void *D_80134090;

/* Move down while slowing horizontally, then restore the saved position. */
void func_80127004(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk6++;
        obj->unk24 = D_80134090;
        obj->unk82 = 0x600;
        obj->unk80 = -0x200;
        obj->unk7C = 16;
        func_800229FC(obj);
        break;
    case 1:
        obj->y.w += obj->unk82 * 256;
        obj->unk40->w += obj->unk80 * 256;
        obj->unk80 += obj->unk7C;
        if (!obj->unk80) {
            obj->unk2E = 1;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->y.h.i < -60) {
            obj->y.w += obj->unk82 * 256;
        } else {
            obj->unk88 = 0;
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk40->h.i = obj->unk30;
        obj->y.h.i = obj->unk34;
        obj->unk44->h.i = obj->unk38;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Save the starting position, bob vertically and dispatch the approach and return. */
void func_80127174(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4++;
        obj->unkD = 0;
        obj->unk2E = 1;
        obj->unk1E = 9;
        obj->unk24 = D_80134090;
        obj->unk3C = D_1F8002D4[0];
        obj->unk30 = obj->unk40->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk38 = obj->unk44->h.i;
        break;
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->unk5) {
            case 0:
                switch (obj->unk6) {
                case 0:
                    obj->unk6++;
                    obj->unk24 = D_80134090;
                    obj->unk82 = -32;
                    obj->unk7E = 1;
                    func_800229FC(obj);
                    /* Fall through. */
                case 1:
                    func_80022A50(obj);
                    obj->y.w += obj->unk82 * 256;
                    obj->unk82 += obj->unk7E;
                    if ((u16)(obj->unk82 + 31) >= 63) {
                        obj->unk7E *= -1;
                    }
                    if (D_1F80016A > 130) {
                        obj->unk5 = 1;
                        obj->unk6 = 0;
                    }
                    break;
                }
                break;
            case 1:
                func_80126DC4(obj);
                break;
            case 2:
                func_80127004(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130424[];

/* Select the animation and starting frame for the object subtype. */
inline void func_80127370(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130424[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

/* Reset the player's state and the actor's contact flags. */
static inline void endContact(Obj *obj) {
    D_800A5398.unk4 = 1;
    D_8009BCA0.unk7 = 0;
    D_8009BCA0.unkA = 0;
    D_8009BCA0.unk6 = 0;
    D_800A5398.unkB2 = 0;
    D_800A5398.unk5 = 0;
    D_800A5398.unk6 = 0;
    obj->unk2E = 1;
    obj->unk68 = 0;
    obj->unk5 = 0;
    obj->unk6 = 0;
}

/* Select contact event 0, 3 or 9 by progress and restore control when it ends. */
void func_801273C4(Obj *obj) {
    SPos pos;
    u8 step = obj->unk6;

    switch (step) {
    case 0:
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        break;
    case 1:
        pos = *(SPos *)&obj->x;
        if (D_8009C1A5 == 0xFF) {
            obj->unk90 = func_800307AC(4, 9, &pos);
        } else if (D_8009C1A5) {
            obj->unk90 = func_800307AC(4, 3, &pos);
        } else {
            obj->unk90 = func_800307AC(4, 0, &pos);
        }
        func_80127370(obj, 2, 0);
        obj->unk6++;
        break;
    case 2:
        if (obj->unk90->unk4 == step) {
            obj->unk90->unk4 = 3;
            func_80127370(obj, 0, 0);
            obj->unk6++;
        }
        break;
    case 3:
        endContact(obj);
        break;
    }
}

extern u8 D_8009C4A0;

/* Consume item 0x94 and run three events with two 300-tick delays. */
void func_801275B4(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        D_8009BCA8 = 0;
        func_80029944(0x94, D_8009C4A0);
        D_800A5398.unk4 = 5;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        obj->unk6++;
        break;
    case 2:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(4, 1, &pos);
        func_80127370(obj, 2, 0);
        obj->unk6++;
        break;
    case 3:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80127370(obj, 0, 0);
            func_8001E31C(0x70, 0);
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 4:
        if (--obj->unk20 <= 0) {
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(4, 2, &pos);
            func_80127370(obj, 2, 0);
            obj->unk6++;
        }
        break;
    case 5:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80127370(obj, 0, 0);
            func_8001E220(0x99, 0, 0);
            obj->unk20 = 300;
            obj->unk6++;
        }
        break;
    case 6:
        if (--obj->unk20 <= 0) {
            obj->unk6++;
        }
        break;
    case 7:
        pos = *(SPos *)&obj->x;
        obj->unk90 = func_800307AC(4, 3, &pos);
        func_80127370(obj, 2, 0);
        obj->unk6++;
        break;
    case 1:
        obj->unk6++;
        break;
    case 8:
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_80127370(obj, 0, 0);
            obj->unk6 = 15;
        }
        break;
    case 15:
        endContact(obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/x04/nonmatchings/x04_801267AC", func_8012791C);

/* Select an event substate from progress and contact. */
inline void func_80128444(Obj *obj) {
    u8 progress;
    u8 contact;

    if (D_8009C18A == 0) {
        return;
    }
    if (D_8009BCA8 != 0 && D_8009BCA9 == 0x94) {
        obj->unk5 = 2;
        obj->unk6 = 0;
    }
    if (D_800A53AE >= -168 && D_8009BCF8 != 1) {
        progress = D_8009C1A5;
        if (progress != 0 && progress != 0xFF) {
            obj->unk5 = 3;
            obj->unk6 = 0;
        }
    }
    contact = obj->unk68;
    if (contact != 0) {
        obj->unk2E = contact & 1;
        obj->unk5 = 1;
        obj->unk6 = 0;
    }
}

void func_8012791C(Obj *obj);

/* Dispatch the selected event substate and advance the animation. */
void func_80128500(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_80128444(obj);
        break;
    case 1:
        func_801273C4(obj);
        break;
    case 2:
        func_801275B4(obj);
        break;
    case 3:
        func_8012791C(obj);
        break;
    }
    func_80022A50(obj);
}

extern u8 D_800A53A7[];
extern SBoxAttr D_8013041C[];

/* Initialize the object when the progress flag is set, then advance its state. */
void func_80128650(Obj *obj) {
    if (D_8009C18A) {
        obj->unk6C = D_8013041C[obj->unk3].box[0];
        obj->unk6E = D_8013041C[obj->unk3].box[1];
        obj->unk70 = D_8013041C[obj->unk3].box[2];
        obj->unk72 = D_8013041C[obj->unk3].box[3];
        obj->unk1E = D_8013041C[obj->unk3].unk1E;
        obj->unk3C = D_1F8002C8[D_8013041C[obj->unk3].idx];
        obj->unk24 = D_8013041C[obj->unk3].anims[0];
        func_800229FC(obj);
        obj->unkD = 1;
        obj->unk8 = 0x7809;
        obj->unk8C = 0;
        obj->unkA = 2;
        obj->unk68 = 0;
        obj->unk1C |= 0x80;
        obj->unkF = D_800A53A7[0] + 5;
    }
    obj->unk4++;
}

/* Initialize, update or release the actor according to its lifecycle state. */
void func_801287D4(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128650(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128500(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130430[];

/* Change animation and reset its frame when the index changes. */
inline void func_8012887C(Obj *obj, s16 anim, s16 frame) {
    if (anim != obj->unkD2) {
        obj->unk24 = D_80130430[obj->unk3].anims[anim];
        func_80022A24(obj, frame);
        obj->unkD2 = anim;
    }
}

extern u8 D_8009C345;

/* Count the first contact, run event 1 and restore the previous facing. */
void func_80128900(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009C618 = 2;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk4 = 5;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            func_8012887C(obj, 2, 0);
            *(u16 *)obj->padBC = obj->unk2E;
            if (!D_8009C345) {
                D_8009C345 = 1;
                D_8009C35F++;
            }
            func_80031124(D_8009C35F + 50, 2);
            obj->unk2E = obj->unk68 & 1;
            obj->unk90 = func_800307AC(5, 1, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            func_8012887C(obj, 0, 0);
            D_800A5398.unkB2 = 0;
            obj->unk6 = 9;
        }
        break;
    case 9:
        D_8009BCA0.unkA = 0;
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unk6 = 0;
        D_800A5398.unkB2 = 0;
        obj->unk2E = *(u16 *)obj->padBC;
        D_1F8001C6 = 0;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Run the object update in substates 0 and 1. */
inline void func_80128B8C(Obj *obj) {
    u8 state = obj->unk5;

    if (state == 0) {
        goto update;
    }
    if (state == 1) {
    update:
        func_80128900(obj);
    }
}

extern SBoxAttr D_80130428[];

/* Set up the object’s model, animation and palette. */
void func_80128BC4(Obj *obj) {
    obj->unk6C = D_80130428[obj->unk3].box[0];
    obj->unk6E = D_80130428[obj->unk3].box[1];
    obj->unk70 = D_80130428[obj->unk3].box[2];
    obj->unk72 = D_80130428[obj->unk3].box[3];
    obj->unk1E = D_80130428[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80130428[obj->unk3].idx];
    obj->unk24 = D_80130428[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 1;
    obj->unk8 = GetClut(0x120, 0x1E0);
    obj->unkA = 0;
    obj->unkF = 0;
    obj->unk5 = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
    if (D_8009C1A9 != 1) {
        obj->unk4 = 3;
    }
}

/* Initialize the actor, update active substates, advance or release it. */
void func_80128D4C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_80128BC4(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_80128B8C(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SAnimSet D_80130460[];

/* Select the animation and starting frame from the second table. */
void func_80128E14(Obj *obj, s16 anim, s16 frame) {
    obj->unk24 = D_80130460[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

/* Advance substate 5 when triggered. */
void func_80128E68(Obj *obj) {
    if (obj->unk68) {
        obj->unk5++;
    }
}
