#include "common.h"

extern Obj *D_8009E454;

void func_80042FE4(Obj *);
void func_800EF40C(Obj *);
void func_80103D54(Obj *);
void func_8010FFFC(Obj *);

/* Update the linked object and spawn type 1 subtype 5 at the end of the animation. */
void func_80120708(Obj *obj) {
    Obj *linked;
    Obj *child;

    switch (obj->unk7) {
    case 0:
        D_8009C650->unk84 = obj->unk88 - 192;
        obj->unk40->w += D_8009BCA0.unkC << 8;
        obj->y.w += D_8009BCA0.unkE << 8;
        func_8010DE48(obj);
        obj->unk40->w += obj->unk7C << 8;
        func_80104118(obj);
        func_801041F0(obj);
        break;
    case 1:
        func_800EE7F0(obj);
        linked = D_8009C650;
        linked->unk40->h.i = obj->unk40->h.i;
        linked->y.h.i = obj->y.h.i + linked->unk70;
        linked->unk84 = obj->unk88 - 192;
        obj->unk40->w += D_8009BCA0.unkC << 8;
        obj->y.w += D_8009BCA0.unkE << 8;
        func_800ED9E0(obj);
        func_80022A50(obj);
        if (obj->unk69 || func_80045310(obj, obj->unk40->h.i, (s16)(obj->y.h.i + 48)) ||
            (D_1F8001FC & D_1F8003C8) || (D_1F8001FC & D_1F8003C6) || func_800431CC(obj, 4, 0)) {
#ifdef VERSION_JP
            if (D_8009C9D8[0] & 0x4000) {
#else
            if (D_8009C9D8[0] & 0x40) {
#endif
                ((Obj *)D_8009B698)->unk2C = 15;
            } else {
                ((Obj *)D_8009B698)->unk2C = 14;
            }
            obj->unk9C = 0;
            obj->unk7E = 0;
            obj->unk7 = 2;
        }
        break;
    case 2:
        if (((Obj *)D_8009B698)->unk2E != ((Obj *)D_8009B698)->unk2C) {
            func_800EEF64(obj);
            func_800229FC(obj);
            ((Obj *)D_8009B698)->unk2E = ((Obj *)D_8009B698)->unk2C;
        }
        if (func_80022A50(obj)) {
            func_80020058(34, 35);
            child = func_80018248();
            if (child != NULL) {
                Fix32 *position;
                s32 x, dest;

                child->unk0 = 1;
                child->unk2 = 1;
                child->unk3 = 5;
                child->unk2E = obj->unk2E & 1;
#ifdef VERSION_JP
                if (D_8009C9D8[0] & 0x4000) {
#else
                if (D_8009C9D8[0] & 0x40) {
#endif
                    child->unk2E |= 2;
                }
                child->x.h.i = obj->x.h.i;
                child->y.h.i = obj->y.h.i;
                child->z.h.i = obj->z.h.i;
                position = child->unk40;
                x = position->h.i;
                dest = (obj->unk2E & 1) ? x - 16 : x + 16;
                position->h.i = dest;
            }
            obj->unk7E = 0;
            func_800EDEBC(obj, 29);
            obj->unk8C = 512;
            obj->unk7 = 3;
        } else {
            func_80104028(obj);
        }
        break;
    case 3:
        D_8009C650->unk4 = 2;
        D_8009C650->unk5 = 4;
        D_8009C650->unk6 = 0;
        D_8009C650->unk7 = 0;
        obj->unkB2 = 256;
        obj->unk7E = 0;
        obj->unk9C = 2;
        obj->unkAC = 1;
        obj->unk7 = 4;
        break;
    case 4:
        func_80103D54(obj);
        break;
    }
}

/* Select the falling animation and update vertical speed and rotation. */
void func_80120AC8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        D_8009B698[11] = obj->unk2E;
        if ((obj->unk2E &= 1) != 0) {
            if (obj->unkB2 > 0) {
                obj->unkB2 = -obj->unkB2;
            }
        } else if (obj->unkB2 < 0) {
            obj->unkB2 = -obj->unkB2;
        }
        obj->unkAC = 0;
        obj->unk9C = 0;
        obj->unk6B = 0;
        obj->unkC7 = 1;
        obj->unk9D = 0;
        obj->unkC6 = 0;
        OBJ_UNK_E3(obj) = 0;
        obj->unk8C = 0;
        obj->unk7C = 0;
        obj->unk7E = 256;
        D_8009B698[0] = 0;
        obj->unkA4 = 1;
        if ((obj->unkBE & 1) != obj->unk2E) {
            func_800EDEBC(obj, 8);
        } else {
            func_800EDEBC(obj, 17);
        }
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk6B = obj->unk6B < 255 ? obj->unk6B + 1 : obj->unk6B;
        func_80022A50(obj);
        func_800EDD9C(obj);
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 8;
        switch (((Obj *)D_8009B698)->unk2C) {
        case 8:
            obj->unk8C = (obj->unk2E & 1) ? 32 : 224;
            break;
        case 17:
            obj->unk8C = (obj->unk2E & 1) ? 256 - (obj->unk6B >> 2) : obj->unk6B >> 2;
            break;
        }
        if (!obj->unkBE) {
            if (obj->unk2E != (obj->unkBE & 1)) {
                obj->unkB2 = 0;
            }
            obj->unkA4 = 0;
#ifdef VERSION_JP
            {
                s32 rotY;

                if (!D_8009B698[0]) {
                    obj->unkAC = 1;
                    obj->unk84 = 0;
                    rotY = (obj->unk2E & 1) ? 0xF0 : 0x10;
                    obj->unk20 = 10;
                    obj->unk5 = 2;
                } else {
                    obj->unk20 = 10;
                    obj->unk84 = 0;
                    rotY = (obj->unk2E & 1) ? 0xF0 : 0x10;
                    obj->unk5 = 4;
                }
                obj->unk88 = rotY;
                obj->unk8C = 0;
                obj->unk6 = 3;
            }
#else
            if (!D_8009B698[0]) {
                obj->unkAC = 1;
                func_800ED788(obj);
                obj->unk5 = 2;
            } else {
                func_800ED788(obj);
                obj->unk5 = 4;
            }
            obj->unk6 = 3;
#endif
        }
        if (obj->unkBE & 2) {
            obj->unk5 = 19;
            obj->unk6 = 0;
        }
        func_800EF40C(obj);
        break;
    }
}

/* Reset the current action when inactive and launch on a button press. */
void func_80120D48(Obj *obj) {
    if (!D_8009B698[0] && !obj->unkC6) {
        func_800EEDE0((u8 *)obj);
        obj->unk9D = 0;
        if (obj->unkBE & 0x20) {
            obj->unk5 = 31;
            obj->unk6 = 1;
        } else {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
    }
    if (D_1F8001FC & D_1F8003C6) {
#ifndef VERSION_JP
        D_8009C618 = 0;
#endif
        func_8001FFE8(62);
        func_800EA16C(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 0);
        func_800EA16C(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 0);
        obj->unk9C = 1;
        obj->unk4 = 1;
        /* Keep the position store before the held-button test. */
        *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 8;
        if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4)) {
            obj->unkA7 = 1;
        }
        obj->unk5 = 2;
        obj->unk6 = 0;
    }
}

/* Start the effect, update movement and accept input after the animation resets. */
void func_80120E90(Obj *obj) {
    Obj *linked;

    obj->unkAC = 0;
    switch (obj->unk6) {
    case 0:
        func_8001FFE8(62);
#ifndef VERSION_JP
        func_80028A74(0, 0, 255, 20);
#endif
        func_800EA16C(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 0);
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk8C = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unkB6 = 0;
        obj->unk6++;
        /* fall through */
    case 2:
        func_8010FFFC(obj);
        func_800EDD2C(obj);
        func_800EF40C(obj);
        func_80120D48(obj);
        if (!obj->unkB2) {
            obj->unk6 = 3;
        }
        break;
    case 3:
        linked = (Obj *)D_8009B698;
        linked->unk2E = 0xFFFF;
        linked->unk2C = 0;
        obj->unk24 = D_800108A8;
        func_800229FC(obj);
        obj->unkB2 = 0;
        obj->unkA4 = 0;
        obj->unk9E = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk6++;
        /* fall through */
    case 4:
        func_800EE844(obj);
#ifdef VERSION_JP
        if (D_1F8001FC & 0xA000) {
#else
        if (D_1F8001FC & 0xA0) {
#endif
            func_8001FFE8(62);
        }
        if (D_1F8001FC & D_1F8003C6) {
#ifndef VERSION_JP
            D_8009C618 = 0;
#endif
            func_8001FFE8(62);
            func_800EA16C(obj->unk40->h.i, obj->y.h.i, obj->unk44->h.i, 0);
            obj->unk9C = 1;
            obj->unk4 = 1;
            /* Keep the position store before the held-button test. */
            *(volatile s16 *)&obj->y.h.i = obj->y.h.i - 8;
            if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4)) {
                obj->unkA7 = 1;
            }
            obj->unk5 = 2;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Move vertically and enter action 22 on contact at either upper corner. */
void func_801210A4(Obj *obj) {
    s16 left, right, y, z;

    switch (obj->unk6) {
    case 0:
#ifndef VERSION_JP
        obj->pad9F[1] = 0;
#endif
        func_800EDEBC(obj, 27);
        obj->unkB6 = 0;
        ((s16 *)D_8009B698)[1] = 0;
        obj->unkA2 = 3;
        obj->unkB0 = 0;
        obj->unkB2 = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk8C = 0;
        obj->unkAA = 1;
        obj->unk20 = 15;
        D_8009BCA0.unkA = 1;
        D_8009BCA0.unk7 = 1;
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 == 0) {
            obj->unk20 = 8;
            func_800EDEBC(obj, 23);
            obj->unk6++;
        }
        break;
    case 2:
        if (!func_80042F20(obj)) {
            obj->y.h.i--;
        }
        func_80022A50(obj);
        if (!(D_1F8001F8 & 15)) {
            func_80020058(29, 0);
        }
        left = obj->unk40->h.i - 8;
        right = obj->unk40->h.i + 8;
        y = obj->y.h.i - 8;
        z = obj->unk44->h.i;
        if ((func_80045780(left, y, z) & 2) || (func_80045780(right, y, z) & 2)) {
            obj->unk4 = 1;
            obj->unk5 = 22;
            obj->unk6 = 0;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->y.w += obj->unk7E << 8;
        obj->unk7E += 16;
        left = obj->unk40->h.i - 8;
        right = obj->unk40->h.i + 8;
        y = obj->y.h.i - 8;
        z = obj->unk44->h.i / 90;
        z *= 90;
        if ((func_80045780(left, y, z) & 2) || (func_80045780(right, y, z) & 2)) {
            D_8009BCAA = 0;
            obj->unk4 = 1;
            obj->unk5 = 22;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Descend for 32 ticks, then check for ground until the object lands. */
void func_8012137C(Obj *obj) {
    s16 x;

    switch (obj->unk6) {
    case 0:
        func_800EDEBC(obj, 23);
        obj->unkB6 = 0;
        ((s16 *)D_8009B698)[1] = 0;
        obj->unkA2 = 3;
        obj->unkB0 = 0;
        obj->unkB2 = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk8C = 0;
        obj->unkAA = 1;
        obj->unk20 = 32;
        obj->y.h.i += 8;
        D_8009BCA0.unkA = 1;
        D_8009BCA0.unk7 = 1;
        obj->unk6++;
        /* fall through */
    case 1:
        obj->y.h.i++;
        func_80022A50(obj);
        if (--obj->unk20 <= 0) {
            obj->unk6++;
        }
        break;
    case 2:
        obj->y.h.i++;
        func_80022A50(obj);
        x = obj->unk40->h.i;
        if (func_800436CC((u8 *)obj, x + ((obj->unk2E & 1) ? 9 : -9), obj->y.h.i + 16)) {
#ifndef VERSION_JP
            func_80042FE4(obj);
#endif
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk7 = 0;
            obj->unkAA = 0;
            obj->unk69 = 0;
            obj->unk9E = 0;
            obj->unk8C = D_80114638[obj->unkB0];
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        if (!(D_1F8001F8 & 15)) {
            func_80020058(29, 0);
        }
        break;
    }
}

/* Position the object at its rotated offset from the reference object. */
void func_8012154C(Obj *obj) {
    s32 angle = ((u32)D_8009E454->unk8C + 0x400) & 0xFFF;
    s32 x = (rcos(angle) * (s16)obj->unkBA) >> 12;
    s32 sine = rsin(angle);
    s32 y = sine * (s16)obj->unkBA;
    Obj *reference = D_8009E454;

    obj->unk40->h.i = (u16)reference->unk40->h.i + x + (u16)obj->unkB8 + reference->unk30;
    obj->y.h.i = (u16)reference->y.h.i + (y >> 12);
}

/* On a button press, reset movement and release the linked objects. */
void func_801215FC(Obj *obj) {
    Obj *child, *first;

    if (D_1F8001FC & D_1F8003C6) {
#ifndef VERSION_JP
        D_8009C618 = 0;
#endif
        obj->padA8[1] = 0;
        if (D_8009C61A - 5 < 3) {
            D_8009E454->unk0 = 1;
        }
        D_8009B698[4] = 0;
        obj->unk9C = 1;
        obj->unk20 = 10;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        first = D_8009E454->unk94;
        if (first != NULL) {
            child = first;
            if (child->unk94 == NULL) {
                child->unk0 = 1;
            } else {
                /* The label keeps the state constant inside the traversal. */
            release:
                child->unk0 = 3;
                child = child->unk94;
                if (child->unk94 != NULL) {
                    goto release;
                }
                child->unk0 = 1;
            }
        }
        {
            Fix32 *position = obj->unk40;
            s32 x = position->h.i;
            s32 dest = (obj->unk2E & 1) ? x + 16 : x - 16;
            /* Store the offset before testing held input. */
            *(volatile s16 *)&position->h.i = dest;
        }
        if ((D_8009BCEC & 0x40) && (D_8009C9D8[0] & D_1F8003C4)) {
            obj->unkA7 = 1;
        }
        obj->unk5 = 2;
        obj->unk6 = 0;
    }
}
