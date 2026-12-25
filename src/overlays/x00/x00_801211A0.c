#include "common.h"

#ifndef VERSION_JP
/* Check the score threshold and hold the event flags during the wait. */
void func_801211A0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unk69 == 1 && D_800A543A == 1) obj->unk5++;
        break;
    case 1:
        if ((u32)D_8009BCD4 < 100000) {
            if (!D_8009C10C[16]) {
                func_8001E220(16, 0, 0);
                obj->unk5++;
                D_8009BCA7 = 1;
                D_8009BCAA = 1;
                D_8009BCA6 = 1;
            } else {
                obj->unk5--;
            }
        } else if (D_8009C10C[16] != 255) {
            func_8001E31C(16, 0);
            obj->unk5++;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009BCA6 = 1;
        } else {
            obj->unk4 = 2;
            obj->unk5 = 0;
        }
        break;
    case 2:
        obj->unk20 = 300;
        obj->unk5++;
        break;
    case 3:
        if (--obj->unk20 == -1) obj->unk5++;
        break;
    case 4:
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_8009BCA6 = 0;
        obj->unk5 = 1;
        break;
    }
}
#endif

/* Advance the rotation or timer phase for the current variant. */
void func_80121330(Obj *obj) {
    switch (obj->unkC) {
    case 0:
        obj->unk84 = (obj->unk84 + 32) & 0xFFF;
        if (obj->unk84 >= 0x400) obj->unk5++;
        break;
    case 1:
        obj->unk84 = (obj->unk84 - 32) & 0xFFF;
        if (obj->unk84 <= 0xC00) obj->unk5++;
        break;
    case 2:
        obj->y.w += 0x8000;
        obj->unk84 += 8;
        if (--obj->unk20 == -1) obj->unk5++;
        break;
    case 3:
        if (--obj->unk20 == -1) obj->unk5++;
        break;
    case 4:
        obj->unk8C = (obj->unk8C + 32) & 0xFFF;
        if (obj->unk8C >= 0x400) obj->unk5++;
        break;
    case 5:
        obj->unk8C = (obj->unk8C - 32) & 0xFFF;
        if (obj->unk8C <= 0xC00) obj->unk5++;
        break;
    }
}

extern u8 D_80138248[];
void func_80120E78(Obj *obj);

/* Synchronize the linked parts and start all six motion sequences. */
void func_80121468(Obj *obj) {
    Fix32 pos[3];

    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk88 = 0xC00;
        obj->unkA = 19;
        obj->unk74 = 0xC00;
        obj->unk76 = 0xC00;
        obj->unk78 = 0xC00;
        obj->unk84 = 0;
        obj->unk8C = 0;
        obj->unk69 = 0;
        obj->unk20 = 32;
        if (!obj->unkC) {
#ifdef VERSION_JP
            obj->unk6C = 18;
            obj->unk6E = 36;
            obj->unk70 = 36;
            obj->unk72 = 36;
#else
            obj->unk6C = 14;
            obj->unk6E = 28;
            obj->unk70 = 36;
            obj->unk72 = 36;
#endif
        } else {
            obj->unk0 = 2;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unkC) {
            func_80120E78(obj);
#ifdef VERSION_JP
            switch (obj->unk5) {
            case 0:
                if (obj->unk69 == 1 && D_800A543A == 1) obj->unk5++;
                break;
            case 1:
                if ((u32)D_8009BCD4 < 100000) {
                    func_8001E220(16, 0, 0);
                    obj->unk5--;
                } else {
                    func_8001E31C(16, 0);
                    obj->unk4 = 2;
                    obj->unk5 = 0;
                }
                break;
            }
#else
            func_801211A0(obj);
#endif
            obj->unk69 = 0;
        } else {
            obj->unk4 = obj->unk90->unk4;
            obj->unk5 = obj->unk90->unk5;
            obj->unk6 = obj->unk90->unk6;
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            if (!obj->unkC) {
                Obj **parts = (Obj **)&obj->unkB4;

                pos[0].h.i = obj->unk40->h.i;
                pos[1].h.i = obj->y.h.i - 32;
                pos[2].h.i = obj->unk44->h.i;
                func_80042104(D_80138248, (s16 *)pos, 0, -1024, (u8 *)obj);
                parts[0]->unk4 = 2;
                parts[1]->unk4 = 2;
                parts[2]->unk4 = 2;
                parts[3]->unk4 = 2;
                parts[4]->unk4 = 2;
                parts[5]->unk4 = 2;
            }
            obj->unk5++;
            break;
        case 1:
            func_80121330(obj);
            break;
        case 2:
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern Frame8 *D_8013A544[];

/* Save the initial position and draw with camera-relative parallax. */
void func_801216BC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk1E = 11;
        obj->unkD = 0;
        obj->unk24 = D_8013A544[obj->unk3];
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 3;
        obj->unk30 = obj->unk40->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk4++;
        break;
    case 1:
        if (D_1F800176 < 1818) {
            s16 x = (s16)(obj->unk30 - D_1F800176) >> 3;
#ifdef VERSION_EU
            s16 y = (s16)(obj->unk34 - D_1F800186) >> 1;
#else
            s16 y = (s16)(obj->unk34 - D_1F80017A[0]) >> 1;
#endif

            /* Scalar stores keep the camera offset after both coordinates. */
            *(s16 *)((u8 *)obj + 0x12) = x;
            *(s16 *)((u8 *)obj + 0x16) = y;
            *(s16 *)((u8 *)obj + 0x1A) = 0;
            *(s16 *)((u8 *)obj + 0x16) -= (D_800A38D8 >> 8) * 4;
            obj->unk1 = 1;
            func_80018D40(obj);
        }
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern Frame8 *D_8013A550;

/* Draw the near layer and cycle its palette back and forth every 15 frames. */
void func_80121810(Obj *obj) {
    s16 x, y;
    u16 row;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 8;
        *(s16 *)((u8 *)obj + 8) = GetClut(192, 487);
        obj->unkD = 1;
        obj->unk24 = D_8013A550;
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 2;
        obj->unk20 = 15;
        obj->unk22 = 0;
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk30 = obj->unk40->h.i;
        obj->unk34 = obj->y.h.i;
        break;
    case 1:
#ifndef VERSION_JP
        if (D_1F800176 >= 861) break;
#endif
        /* Scalar coordinate stores keep the subsequent camera offsets in order. */
        x = (s16)(obj->unk30 - D_1F800176) >> 1;
#ifdef VERSION_EU
        y = (s16)(obj->unk34 - D_1F800186) >> 1;
#else
        y = (s16)(obj->unk34 - D_1F80017A[0]) >> 1;
#endif
        *(s16 *)((u8 *)obj + 0x12) = x;
        *(s16 *)((u8 *)obj + 0x16) = y;
        *(s16 *)((u8 *)obj + 0x1A) = 0;
        *(s16 *)((u8 *)obj + 0x16) -= (D_800A38D8 >> 8) * 4;
        obj->x.h.i -= D_800A38DC >> 10;
        row = obj->unk8 & 0x7FC0;
        switch (obj->unk5) {
        case 0:
            if (!obj->unk20) {
                if (obj->unk22 == 6) {
                    row -= 64;
                    obj->unk22--;
                    obj->unk5++;
                } else {
                    row += 64;
                    obj->unk22++;
                }
                obj->unk20 = 15;
            }
            break;
        case 1:
            if (!obj->unk20) {
                if (!obj->unk22) {
                    row += 64;
                    obj->unk22++;
                    obj->unk5--;
                } else {
                    row -= 64;
                    obj->unk22--;
                }
                obj->unk20 = 15;
            }
            break;
        }
        obj->unk8 &= 0x803F;
        obj->unk8 |= row;
        obj->unk20--;
        obj->unk1 = 1;
        func_80018D40(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

extern Frame8 *D_8013A554[];

/* Draw the distant layer, wrapping variant zero at the left edge. */
void func_80121A74(Obj *obj) {
    s16 x;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 12;
        obj->unkD = 0;
#ifdef VERSION_EU
        obj->y.h.i += 0x180;
#endif
        obj->unk24 = D_8013A554[obj->unkC];
        obj->unk3C = D_1F8002D4[0];
        obj->unkF = 0;
        obj->unk30 = obj->unk40->h.i;
        obj->unk34 = obj->y.h.i;
        obj->unk4++;
        break;
    case 1:
        if (D_1F800176 < 1817) break;
        if (obj->unkC) {
            x = (s16)(obj->unk30 - D_1F800176) >> 3;
        } else {
            x = obj->unk30 - D_1F800176;
            if (x < -512) x = (x & 0xFFF) >> 3;
            else x >>= 3;
            if (x >= 384) break;
        }
        obj->x.h.i = x;
        obj->y.h.i = ((obj->unk34 - D_1F800186) & 0xFFFu) >> 4;
        obj->z.h.i = 0;
        obj->unk1 = 1;
        func_80018D40(obj);
        break;
    case 2:
        obj->unk4++;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

void func_80119498(s16 x, s16 y, s16 z, u8 subtype);
void func_80133408(s32 x, s32 y, s32 z);

/* Set area-specific priority and spawn the enabled objects. */
void func_80121C00(Obj *obj) {
    if (D_8009BCA0.unk2A == 4) obj->unkF = 8;
    if (D_8009BCA0.unk2A == 5) obj->unkF = -5;
    if (D_8009BCEC & 2) func_80133408(obj->x.h.i, obj->y.h.i, obj->z.h.i);
    if (D_8009C10E != 255) func_80119498(0, 0, 0, 6);
    if (!D_8009C617) {
        obj->unk4 = 5;
        obj->unk5 = 0;
        obj->unk6 = 0;
        obj->unk7 = 0;
    }
    D_8009E454 = NULL;
}

/* Set the timer when the area and progress conditions hold. */
void func_80121CD4(Obj *obj) {
    if (D_8009BCCA == 3 && D_8009C10D == 0xFF && D_8009BCEA == 0) {
        obj->unk20 = 0x8C;
    }
}


#ifndef VERSION_JP
/* Play the object effect and trigger the effect at its position. */
void func_80121D1C(Obj *obj) {
    func_800EDEBC(obj, 0xD);
    func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
}

/* Approach the linked object and stop at its position on contact. */
void func_80121D5C(Obj *obj) {
    s16 aligned;

    if (obj->unk6 != 1) return;
    func_8010DE48(obj);
    obj->unk40->w += obj->unk7C * 256;
    obj->unk7E += 8;
    if (obj->unk7E > 0x680) obj->unk7E = 0x680;
    if (obj->unk7E < -0x680) obj->unk7E = -0x680;
    func_80022924(obj);
    aligned = 0;
    obj->y.h.i += 8;
    if (obj->y.h.i + D_8009C650->unk70 >= D_8009C650->y.h.i) {
        obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
        aligned = 1;
    }
    if (obj->unk7C < 0) {
        obj->unk40->h.i -= 8;
        if (obj->unk40->h.i <= D_8009C650->unk40->h.i) {
            obj->unk40->h.i = D_8009C650->unk40->h.i;
            if (aligned) {
                func_800EDEBC(obj, 0xD);
                func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    } else {
        obj->unk40->h.i += 8;
        if (obj->unk40->h.i >= D_8009C650->unk40->h.i) {
            obj->unk40->h.i = D_8009C650->unk40->h.i;
            if (aligned) {
                func_800EDEBC(obj, 0xD);
                func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            }
        }
    }
    if (func_800431CC(obj, 270, 1)) {
        func_800EDEBC(obj, 13);
        obj->unkAC = 3;
        obj->unk9C = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk40->h.i = D_8009C650->unk40->h.i;
        obj->y.h.i = D_8009C650->y.h.i - D_8009C650->unk70;
        obj->unk6 = 2;
    }
}
#endif

/* Launch the object, slow its horizontal movement on contact and reset after animation. */
void func_80121F54(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk7C = (obj->unk2E & 1) ? -512 : 512;
        obj->unk20 = 20;
        obj->unk7E = -768;
        obj->unk6++;
        /* fall through */
    case 1:
        func_800EDEBC(obj, 0x37);
        func_80020058(0x23, 0x24);
        func_8001FFE8(0x1F);
        func_800FB38C(obj);
        break;
    case 2:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 64;
        if (obj->unk7E > 0) {
            obj->unk9C = 2;
            obj->unk6++;
        }
        break;
    case 3:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 64;
        if (obj->unk7E > 0x680) {
            obj->unk7E = 0x680;
        }
        if (obj->unk69 || func_800431CC(obj, 0, 0)) {
            obj->unk6++;
        }
        break;
    case 4:
        func_80022A50(obj);
        obj->unk40->w += obj->unk7C * 256;
        obj->y.w += obj->unk7E * 256;
        obj->unk7E = 0x680;
        if (obj->unk2E & 1) {
            obj->unk7C += 16;
            if (obj->unk7C > 0) {
                *(s16 *)(D_8009B698 + 0x2E) = 255;
                func_800EDE44(obj, 0x37, 2);
                obj->unk6 = 5;
            }
        } else {
            obj->unk7C -= 16;
            if (obj->unk7C < 0) {
                *(s16 *)(D_8009B698 + 0x2E) = 255;
                func_800EDE44(obj, 0x37, 2);
                obj->unk6 = 5;
            }
        }
        if (obj->unk69) {
            obj->y.h.i += 2;
            obj->unk7E = 0;
        }
        if (func_800431CC(obj, 0, 0)) {
            obj->unk7E = 0;
        }
        break;
    case 5:
        if (func_80022A50(obj)) {
            obj->unk9C = 0;
            D_8009B698[8] = 0;
            obj->unk0 = 1;
            obj->unkB2 = 0;
            obj->unkB6 = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            obj->unk80 = 0;
            obj->unk82 = 0;
            *(s16 *)(D_8009B698 + 0x2E) = 255;
            obj->unk8C = D_80114638[obj->unkB0];
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        break;
    }
}

/* Rotate according to facing, update contact states and accelerate while unsupported. */
void func_80122258(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkAC = 0;
        D_8009B698[8] = obj->unkB2 < 0;
        obj->unkA4 = 1;
        obj->unkC7 = 1;
        obj->unk9C = 0;
        obj->unk6B = 0;
        obj->unk9D = 0;
        obj->unkC6 = 0;
        OBJ_UNK_E3(obj) = 0;
        obj->unkB2 = 0;
        obj->unk8C = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk2E = obj->unkBE & 1;
        D_8009B698[0] = 0;
        func_800EDEBC(obj, 0x11);
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk6B = obj->unk6B < 255 ? obj->unk6B + 1 : obj->unk6B;
        func_80022A50(obj);
        func_800EDD9C(obj);
        obj->y.w += 8 << 16;
        func_8011023C(obj);
        if (obj->unk2E & 1) {
            func_800EDD2C(obj);
            obj->unk8C = 256 - (obj->unk6B >> 2);
        } else {
            func_800EDD2C(obj);
            obj->unk8C = obj->unk6B >> 2;
        }
        if (!obj->unkBE) {
            if (obj->unk2E != D_8009B698[8]) {
                obj->unkB2 = 0;
            }
            obj->unkA4 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        if (obj->unkBE & 2) {
            obj->unk5 = 0x13;
            obj->unk6 = 0;
        }
        obj->unkAD = 0;
        if (obj->unk69) {
            obj->unk69 = 0;
            obj->unk7E = 0;
            obj->unk8C = D_80114638[obj->unkB0];
            break;
        }
        func_800431CC(obj, 0, 0);
        if (!(obj->unk69 | obj->unk9C | obj->unk9E | obj->pad9F[0] | obj->unkBE)) {
            obj->unkAD = 1;
            obj->unk7E += 0x223;
            obj->y.w += obj->unk7E * 256;
            *(s16 *)(D_8009B698 + 0x20) = 33;
            if (obj->unk7E >= 0x447) {
                obj->unkAD = 0;
                obj->unk7E = 0;
                obj->unk9C = 2;
                obj->unkAC = 1;
                if (obj->unk5 == 3) {
                    obj->unk20 = 10;
                    obj->unk8C = 0;
                    obj->unk5 = 4;
                    obj->unk6 = 1;
                } else {
#ifdef VERSION_JP
                    obj->unk84 = 0;
                    obj->unk88 = (obj->unk2E & 1) ? 0xF0 : 0x10;
                    obj->unk20 = 10;
                    obj->unk8C = 0;
#else
                    func_800ED788(obj);
#endif
                    obj->unk5 = 2;
                    obj->unk6 = 3;
                }
            }
        } else {
            obj->unk7E = 0;
            obj->unk9C = 0;
        }
        break;
    }
#ifndef VERSION_JP
    if (!(D_1F8001F8 & 3)) {
        func_80028A74(0, 0, 255, 2);
    }
#endif
}

void func_8012D3FC(s16 x, s16 y, s16 z);

/* Spawn a group of four objects at animation frame 0xBD. */
void func_80122538(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk8C = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unkB6 = 0;
        func_800EDEBC(obj, 0x22);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
#ifdef VERSION_JP
        if (*(u16 *)obj->unk24 == 0xEF) {
#else
        if (*(u16 *)obj->unk24 == 0xBD) {
#endif
            func_8012D3FC(obj->x.h.i, obj->y.h.i, obj->z.h.i);
            func_8012D3FC(obj->x.h.i + 1, obj->y.h.i - 2, obj->z.h.i);
            func_8012D3FC(obj->x.h.i - 2, obj->y.h.i + 2, obj->z.h.i);
            func_8012D3FC(obj->x.h.i + 2, obj->y.h.i, obj->z.h.i);
            func_80029944(0, 4);
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        break;
    }
}

typedef struct {
    s16 duration, x, y, unk6;
} X00OffsetFrame;

extern void *D_8013A428, *D_801340D0;
extern u16 D_80138250[];
extern X00OffsetFrame D_80138258[];

/* Follow a linked object with a fixed offset or a timed sequence of offsets. */
void func_80122688(Obj *obj) {
    Obj *child;
    X00OffsetFrame *frame;

    switch (obj->unk4) {
    case 0:
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 8;
        obj->unk72 = 16;
        obj->unkA = 0;
        switch (obj->unk3) {
        case 0:
            obj->unk1E = 11;
            obj->unkD = 1;
            obj->unk24 = D_8013A428;
            obj->unk8 = 0x79CF;
            obj->unk3C = D_1F8002D4[0];
            break;
        case 1:
            obj->unkD = 0;
            obj->unk1E = 8;
            obj->unk24 = D_801340D0;
            obj->unk3C = D_1F8002D4[0];
            break;
        }
        func_800229FC(obj);
        obj->unk4++;
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        child = obj->unk94;
        switch (obj->unk3) {
        case 0:
            /* Finish all three position updates before checking the flag. */
            do {
                obj->unk40->h.i = child->unk40->h.i + 12;
                obj->y.h.i = child->y.h.i;
                obj->unk44->h.i = child->unk44->h.i;
            } while (0);
            if (D_8009C412) {
                obj->unk4++;
            }
            break;
        case 1:
            switch (obj->unk5) {
            case 0:
                obj->unkB8 = D_80138250[(u16)child->unkB8];
                obj->unk22 = D_80138258[(u16)obj->unkB8].duration;
                obj->unk5++;
                /* fall through */
            case 1:
                frame = &D_80138258[(u16)obj->unkB8];
                if (frame->duration == -2) {
                    obj->unkB8--;
                    frame = &D_80138258[(u16)obj->unkB8];
                }
                if (frame->duration == -1) {
                    obj->unkB8 = D_80138250[(u16)child->unkB8];
                    frame = &D_80138258[(u16)obj->unkB8];
                }
                if (--obj->unk22 == 0) {
                    obj->unkB8++;
                    obj->unk22 = frame->duration;
                }
                obj->unk40->h.i = child->unk40->h.i + frame->x;
                obj->y.h.i = child->y.h.i + frame->y;
                obj->unk44->h.i = child->unk44->h.i;
                break;
            }
            if (D_8009C430) {
                obj->unk4++;
            }
            break;
        }
        break;
    case 2:
        func_8001FFE8(9);
        obj->unk4++;
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Spawn a type-7 effect at the supplied position and inherit its parent's timer. */
void func_8012298C(Obj *parent, s16 *position, s32 variant) {
    Obj *child = (Obj *)func_80018504();

    if (child != NULL) {
        child->unk0 = 4;
        child->unk2 = 7;
        child->unk3 = variant;
        child->unkC = 0;
        child->unkF = -10;
        child->unk2E = 0;
        child->x.w = (u32)position[1] << 16;
        child->y.w = (u32)position[3] << 16;
        child->z.w = (u32)position[5] << 16;
        child->unk94 = parent;
        child->unkB4 = parent->unkB6;
    }
}

extern u8 D_8009C1B5;
extern Pair16 D_801382D0[];

/* Launch the object on contact, follow it with the camera and damp its bounce. */
void func_80122A34(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8003FDD4(obj);
        /* Finish publishing the object before advancing its state. */
        do {
            obj->unk0 = 1;
            obj->unkB4 = 0;
            D_8009BCB0 = (u32)obj;
        } while (0);
        obj->unk4++;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (func_80022E44(obj) && (obj->unk68 & 1)) {
                /* Keep the velocity stores before the camera flag check. */
                do {
                    obj->unk68 = 0;
                    obj->unk9C = 0;
                    obj->unk80 = D_801382D0[obj->unk2E].unk0;
                    obj->unk82 = D_801382D0[obj->unk2E].unk2;
                    obj->unk5++;
                } while (0);
                if (!D_8009C1B5 && !obj->unk2E) {
                    obj->unkB4 = 1;
                    D_8009BCA7 = 1;
                    D_8009BCA6 = 1;
                    D_8009BCAA = 1;
                    D_800A38BB = 3;
                    D_800A38D0 = 0;
                    /* Read the position pointer after setting the camera mode. */
                    D_1F80018C = (*(Fix32 *volatile *)&obj->unk40)->w;
                    D_1F800190 = obj->y.w;
                }
            }
            break;
        case 1:
            func_80022874(obj);
            obj->unk82 += 32;
            if (obj->unk82 > 0) {
                obj->unk9C = 0;
            }
            if ((obj->unk69 & 1) || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                if (obj->unk82 <= 256) {
                    obj->unk82 = 0;
                    obj->unk0 = 2;
                    obj->unk5++;
                } else {
                    obj->unk9C = 1;
                    obj->unk69 = 0;
                    obj->unk82 = -obj->unk82 / 4;
                }
            }
            /* fall through */
        case 2:
            if (obj->unkB4) {
                D_1F80018C = obj->unk40->w;
                D_1F800190 = obj->y.w;
            }
            func_80022E44(obj);
            break;
        }
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            D_8009BCB0 = 0;
            D_8007DE28[D_8007DD88[obj->unk3]](obj);
            break;
        case 1:
            func_80022E44(obj);
            func_8002367C(obj->unk6B);
            break;
        }
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Wait for the animation, then dispatch or release the item by state. */
void func_80122D60(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_8003FDD4(obj);
        obj->unk20 = 8;
        obj->unk4++;
        obj->unk5 = 0;
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            if (--obj->unk20 == 0) obj->unk5++;
            break;
        case 1:
            if (func_80022A50(obj)) {
                D_800A38BB = 4;
                obj->unk5++;
            }
            break;
        case 2:
            break;
        }
        func_80022E44(obj);
        break;
    case 2:
        D_8007DE28[D_8007DD88[obj->unk3]](obj);
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

/* Spawn a type 0xC object at the supplied integer coordinates. */
void func_80122EA8(Fix32 *position) {
    Obj *obj = (Obj *)func_80018504();

    if (obj) {
        obj->unk0 = 1;
        obj->unk2 = 0xC;
        obj->unk3 = 8;
        obj->unkC = 0x80;
        obj->unkF = D_8007E6E4[D_8007E61C[22]][3];
        obj->unk2E = 0;
        obj->unk40->w = (u32)position[0].h.i << 16;
        obj->y.w = (u32)position[1].h.i << 16;
        /* Keep the last coordinate store ahead of the area read. */
        *(volatile s32 *)&obj->unk44->w = (u32)position[2].h.i << 16;
        obj->unk1D = D_8009BCCA;
    }
}

extern void *D_8013A420;

/* Start a horizontally oscillating sprite for item 0x7E and reset the slot 0 counters. */
void func_80122F64(Obj *obj) {
    u8 *active;

    switch (obj->unk4) {
    case 0:
        active = &D_8009BCA8;
        if (*active) {
            if (D_8009BCA9 == 0x7E) {
                /* Reuse v1 for both constants. GCC otherwise uses v0 for both. */
                register s32 value asm("v1") = 8;

                *active = 0;
                obj->unk6C = value;
                obj->unk70 = value;
                value = 1;
                obj->unk0 = value;
                obj->unk69 = 0;
                obj->unkA = 0;
                obj->unkD = value;
                obj->unk6E = 16;
                obj->unk72 = 16;
                obj->unk1E = 6;
                obj->unk8 = 0x7C0F;
                obj->unk24 = D_8013A420;
                obj->unk3C = D_1F8002D4[0];
                obj->unk30 = obj->x.h.i;
                obj->unk22 = 0;
                func_800229FC(obj);
                obj->unk4++;
            }
        } else {
            obj->unk0 = 2;
        }
        break;
    case 1:
        if (func_80022E44(obj)) {
            func_80022A50(obj);
        }
        obj->x.h.i = obj->unk30 + (rcos(obj->unk22 & 0xFFF) >> 7);
        if ((obj->unk22 & 0xFFF) > 2048) {
            obj->unk2E = 0;
        } else {
            obj->unk2E = 1;
        }
        obj->unk22 += 16;
        break;
    case 2:
        func_8001E31C(0x77, 0);
        func_80031124(50, 2);
        D_8009C100[0] = 9;
        D_8009C104[0] = 60;
        D_800B07CC[0] = 60;
        D_800B07D4[0] = 1;
        D_800B07D0[0] = 30;
        obj->unk4++;
        break;
    case 3:
        func_8001887C(obj);
        break;
    }
}

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad2;
    s16 x3, y3;
    u16 uv3, pad3;
} X00Quad;

/* Draw the current frame as a translucent quad expanded by the object's margins. */
void func_80123148(Obj *obj) {
    X00Quad *quad;
    u8 *frame;
    s32 screen;
    s16 x, y;
    s32 base = obj->unk3C;

    base += *(u16 *)obj->unk24 * 4;
    frame = (u8 *)obj->unk3C + *(s16 *)(base + 2);
#ifdef VERSION_JP
    func_800459E0(obj, &D_1F800070, &D_1F800074);
    screen = D_1F800070;
    x = screen;
    y = screen >> 16;
    quad = (X00Quad *)D_1F800164;
    if (!obj->unk3) {
        quad->code = 0x2D;
    } else {
        quad->code = 0x2C;
        quad->r = obj->unkB6;
        quad->g = obj->unkB6;
        quad->b = obj->unkB6;
        quad->code |= 2;
    }
#else
    if (func_800459E0(obj, &D_1F800070, &D_1F800074)) return;
    screen = D_1F800070;
    quad = (X00Quad *)D_1F800164;
    quad->code = 0x2C;
    quad->r = obj->unkB6;
    quad->g = obj->unkB6;
    quad->b = obj->unkB6;
    quad->code |= 2;
#endif
    quad->uv0 = *(u16 *)&frame[0];
    quad->uv1 = *(u16 *)&frame[4];
    quad->uv2 = *(u16 *)&frame[8];
    quad->uv3 = *(u16 *)&frame[12];
    quad->tpage = obj->unk1E;
    quad->clut = obj->unk8;
#ifndef VERSION_JP
    x = screen;
    y = screen >> 16;
#endif
    x += (s8)frame[14];
    quad->x0 = x - obj->unkB8;
    y += (s8)frame[15];
    quad->y0 = y - obj->unkBA;
    quad->x1 = quad->x0 + frame[10] + (u16)obj->unkB8 * 2 - 1;
    quad->y1 = quad->y0;
    quad->x2 = quad->x0;
    quad->y2 = quad->y0 + frame[11] + obj->unkBA * 2 - 1;
    quad->x3 = quad->x1;
    quad->y3 = quad->y2;
    func_80045BA4(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x9000000);
    D_1F800164 += sizeof(X00Quad);
}

/* Round each projection separately and add the origin first. */
#define X00_PROJECT(origin, table, dx, dy, angle, turn) \
    ((origin) + (((dx) * (table)[angle]) >> 12) + \
     (((dy) * (table)[((angle) + (turn)) & 255]) >> 12))

/* Draw the scaled, rotated parts of the current frame, mirrored by facing. */
void func_80123314(Obj *obj) {
    X00Quad *quad;
    s32 screen, count;
    s16 x, y;
    s16 dx, dy, width, height;
    u16 back, angle;
    u32 scale;
    Pair16 *frame;
    u16 *index;
    typedef struct {
        u8 pad[10];
        u8 width, height;
        u16 uv;
        s8 dx, dy;
    } Part;
    Part *part;

#ifdef VERSION_JP
    func_800459E0(obj, &D_1F800070, &D_1F800074);
#else
    if (func_800459E0(obj, &D_1F800070, &D_1F800074)) return;
#endif
    /* Load both frame pointers before the projected screen coordinates. */
    do {
        frame = (Pair16 *)obj->unk3C;
        index = obj->unk24;
    } while (0);
    screen = D_1F800070;
    x = screen;
    y = screen >> 16;
    frame += *index;
    count = frame->unk0;
    part = (Part *)(obj->unk3C + frame->unk2);
    /* The scale is defined only for the two camera axes. */
    switch ((s16)D_1F8001C8) {
    case 0:
        scale = (D_1F8000F6 - obj->z.h.i) * 7 + 4096;
        break;
    case 1:
        scale = (obj->x.h.i - D_1F8000EE) * 7 + 4096;
        break;
    }
    back = (obj->unk8C + 128) & 255;
    angle = obj->unk8C & 255;
    do {
        dx = (part->dx * scale - 0x1800) >> 12;
        dy = (part->dy * scale - 0x1800) >> 12;
        width = (part->width * scale + 0x1800) >> 12;
        height = (part->height * scale + 0x1800) >> 12;
        quad = (X00Quad *)D_1F800164;
        if (obj->unk2E & 1) {
            quad->x0 = X00_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            quad->y0 = X00_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            quad->x1 = X00_PROJECT(x, D_8007DB88, (dx + width), -dy, angle, 64);
            quad->y1 = X00_PROJECT(y, D_8007D988, (dx + width), -dy, angle, 64);
            quad->x2 = X00_PROJECT(x, D_8007DB88, -dx, (dy + height), back, 64);
            quad->y2 = X00_PROJECT(y, D_8007D988, -dx, (dy + height), back, 64);
            quad->x3 = X00_PROJECT(x, D_8007DB88, (dx + width), (dy + height), angle, 192);
            quad->y3 = X00_PROJECT(y, D_8007D988, (dx + width), (dy + height), angle, 192);
        } else {
            dx = -(dx + width);
            quad->x1 = X00_PROJECT(x, D_8007DB88, -dx, -dy, back, 192);
            quad->y1 = X00_PROJECT(y, D_8007D988, -dx, -dy, back, 192);
            quad->x0 = X00_PROJECT(x, D_8007DB88, (dx + width), -dy, angle, 64);
            quad->y0 = X00_PROJECT(y, D_8007D988, (dx + width), -dy, angle, 64);
            quad->x3 = X00_PROJECT(x, D_8007DB88, -dx, (dy + height), back, 64);
            quad->y3 = X00_PROJECT(y, D_8007D988, -dx, (dy + height), back, 64);
            quad->x2 = X00_PROJECT(x, D_8007DB88, (dx + width), (dy + height), angle, 192);
            quad->y2 = X00_PROJECT(y, D_8007D988, (dx + width), (dy + height), angle, 192);
        }
        if (func_80045AF8((u8 *)quad)) {
            quad->code = 0x2D;
            if (obj->unkD >> 7) quad->code |= 2;
            else quad->code &= ~2;
            ((u8 *)&quad->uv0)[0] = obj->unkC6 << 7;
            ((u8 *)&quad->uv0)[1] = 160;
            ((u8 *)&quad->uv1)[0] = (obj->unkC6 << 7) + part->width;
            ((u8 *)&quad->uv1)[1] = 160;
            ((u8 *)&quad->uv2)[0] = obj->unkC6 << 7;
            ((u8 *)&quad->uv2)[1] = 160 + part->height;
            ((u8 *)&quad->uv3)[0] = (obj->unkC6 << 7) + part->width;
            ((u8 *)&quad->uv3)[1] = 160 + part->height;
            quad->tpage = obj->unk1E;
            quad->clut = obj->unk8;
            if (obj->unkB) {
                func_80045C00(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x9000000);
            } else {
                func_80045BA4(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x9000000);
            }
            D_1F800164 += sizeof(X00Quad);
        }
        part++;
    } while (--count);
}

#undef X00_PROJECT

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} X00FlatQuad;

/* Submit the textured quad and optionally extend its right edge with a white quad. */
void func_80123AC4(Obj *obj) {
    X00Quad *quad = (X00Quad *)D_1F800164;
    X00FlatQuad *flat;
    s32 screen, base;
    s16 x, y;
    u8 *frame;

#ifdef VERSION_JP
    func_800459E0(obj, &D_1F800070, &D_1F800074);
#else
    if (func_800459E0(obj, &D_1F800070, &D_1F800074)) {
        return;
    }
#endif
    screen = D_1F800070;
    x = screen;
    y = screen >> 16;
    quad->x0 = x + obj->unkB4;
    quad->y0 = y + obj->unkB6;
    quad->x1 = x + *(s16 *)obj->padBC;
    quad->y1 = y + *(s16 *)&obj->unkBE;
    quad->x2 = x + obj->unkC4;
    quad->y2 = y + *(s16 *)&obj->unkC6;
    quad->x3 = x + *(s16 *)&obj->unkCC;
    quad->y3 = y + *(s16 *)((u8 *)obj + 0xCE);
    if (!func_80045AF8((u8 *)quad)) {
        return;
    }
    base = obj->unk3C;
    base += *(u16 *)obj->unk24 * 4;
    frame = (u8 *)obj->unk3C + *(s16 *)(base + 2);
    func_80045C54((u8 *)obj, (u8 *)quad, frame);
    if (obj->unkB) {
        func_80045C00(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x9000000);
    } else {
        func_80045BA4(&quad->tag, D_1F8001E0 + 16, D_1F800074, obj->unkF, 0x9000000);
    }
    D_1F800164 += sizeof(X00Quad);
    if (obj->unkE == 1) {
        flat = (X00FlatQuad *)D_1F800164;
        flat->code = 0x29;
        flat->r = 255;
        flat->g = 255;
        flat->b = 255;
        flat->code &= ~2;
        *(u32 *)&flat->x0 = *(u32 *)&quad->x1;
        *(u32 *)&flat->x2 = *(u32 *)&quad->x3;
        flat->x1 = flat->x0 + 360;
        flat->y1 = flat->y0;
        flat->x3 = flat->x2 + 360;
        flat->y3 = flat->y2;
        if (obj->unkB) {
            func_80045C00(&flat->tag, D_1F8001E0 + 16, D_1F800070, obj->unkF, 0x5000000);
        } else {
            func_80045BA4(&flat->tag, D_1F8001E0 + 16, D_1F800070, obj->unkF, 0x5000000);
        }
        D_1F800164 += sizeof(X00FlatQuad);
    }
}

/* Mark contact with an overlapping subtype-one object. */
void func_80123D24(Obj *obj, Obj *other) {
    if (other->unk3 != 1) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 60) >= 121) {
        return;
    }
    if ((u16)(obj->unk40->h.i - other->unk40->h.i) >= 91) {
        return;
    }
    if ((u16)(obj->unk70 + (obj->y.h.i - other->y.h.i + 32)) <= obj->unk72 + 64) {
        obj->padA8[0] = 4;
    }
}

/* Land on the slope between the second object's stored endpoints. */
s32 func_80123DC8(Obj *obj, Obj *other) {
    s16 run, rise, pos, offset;
    u16 vertical;
    u16 horizontal;

    horizontal = obj->unk40->h.i - other->unk40->h.i;
    run = other->unk40->h.i - other->unk6C;
    horizontal += run;
    if (horizontal > run) return 0;
    vertical = obj->unk70 + (obj->y.h.i - other->y.h.i);
    rise = other->unk70 - other->y.h.i;
    if (vertical > rise + obj->unk72) return 0;
    pos = obj->unk40->h.i - other->unk6C;
    if (pos <= 0) offset = 0;
    else offset = pos * rise / run;
    if (other->unk70 - offset > obj->y.h.i + obj->unk70) return 0;
    obj->y.h.i = other->unk70 - offset - obj->unk70;
    obj->y.h.frac = 0;
    obj->unk7E = 0;
    obj->unk69 = 1;
    return 1;
}

/* Push the object's horizontal edge to the slope at its current height. */
s32 func_80123F00(Obj *obj, Obj *other) {
    s16 run, rise, pos, offset;
    u16 horizontal, vertical;

    horizontal = obj->unk40->h.i - other->unk40->h.i;
    run = other->unk40->h.i - other->unk6C;
    horizontal = (u16)(horizontal + 6) + (run + obj->unk6C);
    if (horizontal > (14 + run) + obj->unk6E) return 0;
    vertical = obj->unk70 + (obj->y.h.i - other->y.h.i);
    rise = other->unk70 - other->y.h.i;
    if (vertical > rise + obj->unk72) return 0;
    pos = obj->y.h.i + obj->unk70 - other->y.h.i;
    if (pos <= 0) offset = 0;
    else offset = pos * run / rise;
    if (other->unk40->h.i - offset > obj->unk40->h.i + obj->unk6C) return 0;
    obj->unk40->h.i = other->unk40->h.i - offset - obj->unk6C;
    obj->unk40->h.frac = 0;
    return 1;
}

/* Choose a contact test by variant and notify each affected object. */
void func_80124054(Obj *obj, Obj *other) {
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) return;
    switch (other->unkC) {
    case 0: case 1: case 2:
        func_80123F00(obj, other);
        break;
    case 3: case 4: case 5: case 6: case 7:
        if (func_80123F00(obj, other)) {
            if (obj->unk5 != 23) {
                obj->unk5 = 23;
                obj->unk6 = 0;
            }
            obj->unkBE = 5;
            obj->unkB0 = other->unkC - 12;
            obj->unk69 = 1;
            other->unk69 = 1;
        }
        break;
    case 8: case 9:
        if (func_80123DC8(obj, other)) {
            if (obj->unk4 != 2) {
                if (obj->unk5 != 23) {
                    obj->unk5 = 23;
                    obj->unk6 = 0;
                }
            }
            obj->unkBE = 5;
            obj->unkB0 = other->unkC - 12;
            other->unk69 = 1;
        }
        break;
    case 10: case 11:
        if (func_80123DC8(obj, other)) {
            obj->unkBE = 5;
            obj->unkB0 = other->unkC - 12;
            other->unk69 = 1;
            obj->pad9F[2] = 1;
        }
        break;
    case 12:
        if (func_80123DC8(obj, other)) {
            other->unk69 = 1;
            obj->unkBE = 5;
            obj->unkB0 = -1;
            obj->pad9F[2] = 1;
        }
        break;
    }
}

s16 func_80051090(void *, void *);
s32 func_80051C98(u8 *, u8 *);

/* Select the object-pair handler based on whether the second object has a child. */
void func_80124200(Obj *obj, Obj *other) {
    if (other->unk94 == 0) {
#ifdef VERSION_JP
        func_80051284(obj, other);
#else
        func_80051090(obj, other);
#endif
    } else {
        func_80051C98((u8 *)obj, (u8 *)other);
    }
}


/* Run the object-pair handler. */
void func_80124240(Obj *obj, Obj *other) {
    func_80051284(obj, other);
}

/* Run the object-pair handler. */
void func_80124260(Obj *obj, Obj *other) {
    func_80051284(obj, other);
}


/* Select the second object's facing from the contact result. */
void func_80124280(Obj *obj, Obj *other) {
    if (other->unk94 == NULL) {
        s32 contact = (s16)func_80051A18(obj, other);
        u16 facing;

        if (contact > 0) {
            if (contact == 1) {
                facing = 2;
            } else if (contact == 3) {
                facing = 3;
            } else {
                return;
            }
            other->unk2E = facing;
        }
    }
}


/* Run the object-pair handler when the second object has no child. */
void func_801242E8(Obj *obj, Obj *other) {
    if (other->unk94 == NULL) {
        func_80051804(obj, other);
    }
}

/* Run the object-pair handler. */
void func_80124318(Obj *obj, Obj *other) {
    func_80051A18(obj, other);
}

/* Land on the slope or push the object below its underside.
   Keep the two interpolations separate so GCC emits both paths. */
s16 func_80124338(Obj *obj, Obj *other) {
    s16 dx, dy, pos, rise, run, offset;

    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return 0;
    }
    dx = obj->unk40->h.i - other->unk40->h.i;
    if ((u16)(dx + (other->unk6C + obj->unk6C)) > other->unk6E + obj->unk6E) {
        return 0;
    }
    dy = obj->y.h.i - other->y.h.i;
    if ((u16)(dy + (other->unk70 + obj->unk70)) > obj->unk72 + other->unk72) {
        return 0;
    }
    if (other->unk3 == 2) {
        rise = other->unk34 - other->y.h.i;
        run = other->unk40->h.i - other->unk30;
        pos = obj->unk40->h.i - other->unk30;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->unk70;
        if (other->unk34 - offset > obj->y.h.i + obj->unk70) {
            return 0;
        }
        obj->y.h.i = other->unk34 - offset - obj->unk70;
        obj->y.h.frac = 0;
        obj->unk7E = 0;
        obj->unk69 = 1;
        other->unk69 = 1;
        return 1;
    } else if (dy <= 0) {
        rise = other->unk34 - other->y.h.i;
        run = other->unk40->h.i - other->unk30;
        pos = obj->unk40->h.i - other->unk30;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->unk70;
        if (other->unk34 - offset > obj->y.h.i + obj->unk70) {
            return 0;
        }
        obj->y.h.i = other->unk34 - offset - obj->unk70;
        obj->y.h.frac = 0;
        obj->unk7E = 0;
        obj->unk69 = 1;
        other->unk69 = 1;
        return 1;
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
        return 3;
    }
}

/* Handle a sloped contact and copy the low byte of unk2C on landing for nonzero variants. */
void func_801245FC(Obj *obj, Obj *other) {
    s16 dx, dy, x, pos, rise, run, offset;
    u16 test;

    other->unk69 = 0;
    if (other->unkC) {
        if (other->unk3 == 2) {
            if (obj->unkA2 != 3 && func_80124338(obj, other) == 1) {
                obj->pad9F[1] = other->unk2C;
            }
        } else if (func_80124338(obj, other) == 1) {
            obj->pad9F[1] = other->unk2C;
        }
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    dx = obj->unk40->h.i - other->unk40->h.i;
    x = other->unk6C + obj->unk6C;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->unk70 + obj->unk70);
    if (test > obj->unk72 + other->unk72) {
        return;
    }
    if (dx < 0) {
        s16 width = x;

        dx = -dx;
        x = -x;
        if ((u16)(width - dx) < 4) {
            obj->unk40->h.i = other->unk40->h.i + x;
            return;
        }
    }
    if (dy <= 0) {
        run = other->unk40->h.i - other->unk30;
        rise = other->unk34 - other->y.h.i;
        pos = obj->unk40->h.i - other->unk30;
        if (pos <= 0) offset = 0;
        else if (pos > run) offset = rise;
        else offset = pos * rise / run;
        offset += other->unk70;
        if (other->unk34 - offset > obj->y.h.i + obj->unk70) {
            return;
        }
        obj->y.h.i = other->unk34 - offset - obj->unk70;
        obj->y.h.frac = 0;
        obj->unk7E = 0;
        obj->unk69 = 1;
        other->unk69 = 1;
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
    }
}

/* Resolve contact with a linked group, including side and underside hits. */
void func_801248A0(Obj *obj, Obj *other) {
    s16 dx, dy, x, width, side;
    u16 test;

    if (other->unk3 == 0) {
        func_80051C98((u8 *)obj, (u8 *)other);
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    x = other->unk6C + obj->unk6C;
    dx = obj->unk40->h.i - other->unk40->h.i;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->unk70 + obj->unk70);
    if (test > obj->unk72 + other->unk72) {
        return;
    }
    width = x;
    side = dx;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C);
        width = x;
    }
    if ((u16)(width - dx) < 5) {
        obj->unk40->h.i = other->unk40->h.i + x;
        return;
    }
    if (dy <= 0) {
        if (obj->unkAC == 2) {
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
        } else if (!(obj->unk0 & 2) && other->unk6A) {
#ifndef VERSION_JP
            if (!D_1F8001A4) {
#endif
                Obj *parent = other->unk90;
                Obj *child = other->unk94;

                other->unk6A = 0;
                other->unk69 = 1;
                parent->unk69 = 1;
                child->unk69 = 1;
                other->unk0 = 2;
                parent->unk0 = 2;
                child->unk0 = 2;
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 1;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
#ifndef VERSION_JP
            }
#endif
        } else {
            obj->y.h.i = other->y.h.i - (other->unk70 + obj->unk70);
            obj->y.h.frac = 0;
            obj->unk69 = 1;
            if (!obj->unkA6) {
                if (side >= 0) {
                    obj->unkBE = 8;
                    obj->unkB0 = 2;
                } else {
                    obj->unkBE = 9;
                    obj->unkB0 = -2;
                }
            }
        }
    } else {
        obj->y.h.i = other->y.h.i + ((other->unk72 - other->unk70) + (obj->unk72 - obj->unk70));
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
    }
}


/* Set the contact reaction according to the object mode and hit result. */
void func_80124B38(Obj *obj, Obj *other) {
    s32 hit = (s16)func_80051604(obj, other);

    if (hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if (hit < 3) {
            other->unk0 = 4;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            break;
        }
        /* Fall through. */
    case 0:
    case 3:
        if (!(other->unk0 & 2)) {
            other->unk69 = 8;
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (*(u8 *)0x1F8001A4 == 0 && !(obj->unk0 & 2)) {
#endif
                s32 x, otherX;

                obj->unk0 = 2;
                otherX = other->unk40->h.i;
                x = obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk2E = x < otherX;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            s32 x, otherX;

            x = obj->unk40->h.i;
            otherX = other->unk40->h.i;
            other->unk0 = 3;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            other->unk7A = otherX < x;
        }
        break;
    }
}

s32 func_80052624(u8 *, u8 *);

/* Run the contact reaction and update facing for eligible object types. */
void func_80124CC8(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80052624((u8 *)obj, (u8 *)other) >= 0) {
        u16 facing;
        u8 type;

        func_800508E4((u8 *)obj, (u8 *)other);
        type = obj->unk2;
        if (type == 10) {
            return;
        }
        if (type != 1) {
            u16 flags = obj->unk2E;

            if (flags < 4) {
                facing = flags & 1;
            } else {
                facing = 3;
            }
        } else {
            facing = obj->unk2E & 1;
        }
        other->unk2E = facing;
        D_1F80019E = 0;
    }
}

/* On a hit, copy facing and frame information to the affected object. */
void func_80124D6C(Obj *obj, Obj *other) {
    if ((s16)func_8005242C((u8 *)obj, (u8 *)other) >= 0 &&
        func_800508E4((u8 *)obj, (u8 *)other)) {
        Obj *target = other;
        u16 frame;

        if (target->unk2C != 0) {
            target = *(Obj **)((u8 *)target + 0x28);
        }
        target->unk2E = obj->unk2E & 1;
        frame = other->unk2C;
        target->unk68 = 1;
        target->unk6B = frame;
    }
}

/* Apply type-specific contact changes and trigger the second object's reaction. */
void func_80124DF0(Obj *obj, Obj *other) {
    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        switch (obj->unk2) {
        case 0:
        case 9:
            *(s16 *)obj->padA8 -= 512;
            other->unk6A = 1;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->unkA5 = 0;
                obj->unk0 = 2;
                D_1F80019E = 0;
            }
            break;
        case 1:
            obj->unkA5 = 0;
            obj->unk0 = 2;
            other->unk6A = 1;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        case 2:
        case 3:
        case 4:
        case 8:
            break;
        case 5:
        case 6:
        case 7:
            obj->unk6A = 1;
            obj->unk0 = 2;
            *(s16 *)obj->padA8 -= 512;
            other->unk6A = 1;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->unkA5 = 0;
                obj->unk0 = 2;
                D_1F80019E = 0;
            }
            break;
        case 10:
            if (obj->unk3 != 2) {
                obj->unk6A = 1;
                obj->unk0 = 2;
                D_1F80019E = 0;
            }
            break;
        }
        if (obj->unk2 != 8) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            func_800224FC(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Activate the second object on overlap unless the first has type 8. */
void func_80124F60(Obj *obj, Obj *other) {
    if (other->unk4 == 0 && (s16)func_80052624((u8 *)obj, (u8 *)other) >= 0 &&
        obj->unk2 != 8) {
        other->unk4 = 1;
        other->unk5 = 0;
    }
}

/* Apply the contact response and turn the target away from the source. */
void func_80124FC8(Obj *obj, Obj *other) {
    s32 hit;

    if ((s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        if (other->unk6A == 2) {
            D_800A5398.unk0 = 1;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
        }
        other->unk6A = 0;
        hit = func_80050BBC((u8 *)obj, (u8 *)other);
        if (hit) {
#ifdef VERSION_JP
            if (hit == 1) {
                u16 facing;

                other->unk0 = 3;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
                other->unk2E = facing & 1;
            } else {
                u16 facing;

                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                facing = obj->unk2E;
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
                other->unk2E = 1 - (facing & 1);
            }
#else
            if (hit == 1) {
                other->unk0 = 3;
                other->unk2E = 1 - (obj->unk2E & 1);
                if (other->unk4 != 2) func_8002E404((u8 *)other);
                other->unk4 = 2;
                other->unk5 = 0;
                other->unk6 = 0;
            } else {
                func_800E92D4(500, other->x.h.i, other->y.h.i, other->z.h.i);
                other->unk0 = 2;
                other->unk2E = 1 - (obj->unk2E & 1);
                other->unk4 = 2;
                other->unk5 = 2;
                other->unk6 = 0;
            }
#endif
        }
        D_1F80019E = 0;
    }
}

/* Emit a type-specific effect on contact when the second object lacks flag 2. */
void func_801250E8(Obj *obj, Obj *other) {
    if (!(other->unk0 & 2) && (s16)func_80052624((u8 *)obj, (u8 *)other) != -1) {
        switch (obj->unk2) {
        case 0:
        case 9:
            *(s16 *)obj->padA8 -= 512;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->unkA5 = 0;
                obj->unk0 = 2;
                D_1F80019E = 0;
            }
            break;
        case 1:
            obj->unkA5 = 0;
            obj->unk0 = 2;
            obj->unk4 = 2;
            obj->unk5 = 0;
            obj->unk6 = 0;
            break;
        case 2:
        case 3:
        case 4:
            break;
        case 5:
        case 6:
        case 7:
            obj->unk6A = 1;
            *(s16 *)obj->padA8 -= 512;
            obj->unk0 = 2;
            if (*(s16 *)obj->padA8 < 1280) {
                *(s16 *)obj->padA8 = 1279;
                obj->unkA5 = 0;
                obj->unk0 = 2;
                D_1F80019E = 0;
            }
            break;
        case 8:
            obj->unk0 = 2;
            obj->unk69 = 0;
            obj->unkA5 = 0;
            *(s16 *)obj->padA8 = 1279;
            func_800224FC(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        if (obj->unk2 != 8) {
            other->unk0 = 3;
            other->unk68 = 1;
            func_800224FC(0, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* On contact, reduce the magnitude of values outside the signed 256-unit range. */
void func_80125274(Obj *obj, Obj *other) {
    if ((s16)func_80050FE0((u8 *)obj, (u8 *)other)) {
        other->unk69 = 1;
        if (obj->unk9C == 1 && *(u16 *)(D_8009B698 + 0x20) == 1) {
            *(u16 *)(D_8009B698 + 0x20) = 14;
            obj->unk7E = -1000;
        }
        if ((u16)(obj->unkB2 + 256) > 512) {
            if (obj->unkB2 < 0) {
                obj->unkB2 += 48;
                if (obj->unkB2 > -256) obj->unkB2 = -256;
            } else {
                obj->unkB2 -= 48;
                if (obj->unkB2 < 256) obj->unkB2 = 256;
            }
        }
    }
}

/* Link the target or start the contact reaction according to the hit result. */
void func_80125354(Obj *obj, Obj *other) {
    s32 hit = func_80051488(obj, other);

    if ((s16)hit == -1) {
        return;
    }
    if ((s16)hit == 3 && obj->unkAC == 1) {
        other->unk0 = 2;
        other->unk4 = 2;
        other->unk5 = 0;
        other->unk6 = 0;
        other->unk69 = 0;
        *(Obj **)OBJ_PAD_E4(obj) = other;
        obj->unkAC = 2;
    } else if (!(other->unk0 & 2) && !(obj->unk0 & 2) && obj->unk9C == 0 && (s16)hit < 2) {
        obj->unk0 = 2;
        obj->unk4 = 1;
        obj->unk2E = hit;
        obj->unk5 = 0x35;
        obj->unk6 = 0;
    }
}


/* Link the affected object and advance both objects' reaction states. */
void func_8012543C(Obj *obj, Obj *other) {
    if (other->unk2 != 0x12 || other->unk4 != 0) {
        s16 hit = func_80051488(obj, other);

        if (hit != -1 && hit == 3 && obj->unkAC == 1) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
        }
    }
}

/* Update the collision flags and start an effect on an eligible hit. */
void func_801254DC(Obj *obj, Obj *other) {
    s16 hit = func_80051284(obj, other);

    if (hit != 0) {
        u8 flags = obj->unkA6;

        if (flags & 2) {
            obj->unkA6 = flags + 2;
        }
        if (hit == 1 && obj->unkAC == hit) {
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
            other->unk69 = 0;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
        }
    }
}

/* Separate overlapping objects and flag a side hit or landing. */
void func_80125584(Obj *obj, Obj *other) {
    s16 dx, dy, x, y, width, height;

    if (obj->unk9E == 5) {
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) {
        return;
    }
    x = other->unk6C + obj->unk6C;
    dx = obj->unk40->h.i - other->unk40->h.i;
    if ((u16)(dx + x) > other->unk6E + obj->unk6E) {
        return;
    }
    dy = obj->y.h.i - other->y.h.i;
    y = other->unk70 + obj->unk70;
    if ((u16)(dy + y) > obj->unk72 + other->unk72) {
        return;
    }
    width = x;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = (other->unk6E - other->unk6C) + (obj->unk6E - obj->unk6C);
        width = x;
    }
    height = y;
    if (dy < 0) {
        dy = -dy;
        y = -y;
    } else {
        y = (other->unk72 - other->unk70) + (obj->unk72 - obj->unk70);
        height = y;
    }
    if (width - dx < height - dy) {
        obj->unk40->h.i = other->unk40->h.i + x;
        if (x < 0) {
            obj->unkA6 = 2;
        } else {
            obj->unkA6 = 3;
        }
    } else if (y <= 0) {
        if (obj->unk9C & 1) {
            obj->unk40->h.i = other->unk40->h.i + x;
            obj->unkA6 = 2;
        } else {
            obj->y.h.i = other->y.h.i + y;
            obj->y.h.frac = 0;
            obj->unk69 = 1;
            obj->unkBE = 9;
            obj->unk2E = 1;
            obj->unkB0 = -2;
            other->unk69 = 1;
        }
    } else {
        obj->y.h.i = other->y.h.i + y;
        if (obj->unk7E < 0) {
            obj->unk7E = 0;
        }
    }
}

/* Link the target or update the player and object reactions on contact. */
void func_801257A8(Obj *obj, Obj *other) {
    s32 hit = func_80051604(obj, other);

    if ((s16)hit == -1) {
        return;
    }
    switch (obj->unkAC) {
    case 1:
        if ((s16)hit < 3) {
            other->unk69 = 0;
            other->unk0 = 2;
            other->unk4 = 2;
            other->unk5 = 1;
            other->unk6 = 0;
            other->unk2E = obj->unk2E & 1;
            *(Obj **)OBJ_PAD_E4(obj) = other;
            obj->unkAC = 2;
            func_800224FC(2, obj->x.h.i, obj->y.h.i, obj->z.h.i);
            break;
        }
        /* fall through */
    case 0:
    case 3:
#ifdef VERSION_JP
        if (!(other->unk0 & 2) && !(obj->unk0 & 2)) {
#else
        if (!D_1F8001A4 && !(other->unk0 & 2) && !(obj->unk0 & 2)) {
#endif
            if (obj->unkAC != 3 && (s16)hit == 3 && other->unk6A == 1) {
                if (obj->unkAC == 1) {
                    obj->unkAC = 0;
                }
                other->unk0 = 4;
                other->unk6A = 2;
                obj->unk0 = 2;
                D_800A539C = 1;
                D_800A539D = 0x40;
                D_800A539E = 0;
                D_800A539F = 0;
            } else {
                obj->unk0 = 2;
                obj->unk2E = other->unk40->h.i > obj->unk40->h.i;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
            }
        }
        break;
    case 2:
        if (other->unk0 != 3) {
            other->unk0 = 3;
            if (other->unk6A == 2) {
                D_800A5398.unk0 = 1;
                D_800A539C = 1;
                D_800A539D = 0;
                D_800A539E = 0;
            }
            other->unk6A = 0;
            other->unk4 = 2;
            other->unk5 = 0;
            other->unk6 = 0;
        }
        break;
    }
}

/* Record the side of contact when the two collision boxes overlap. */
void func_801259DC(Obj *obj, Obj *other) {
    s32 x;

    other->unk69 = 0;
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) >= 91) {
        return;
    }
    x = (u16)obj->unk40->h.i - (u16)other->unk40->h.i;
    if ((u16)(x + (obj->unk6C + other->unk6C)) > obj->unk6E + other->unk6E) {
        return;
    }
    if ((u16)((obj->y.h.i - other->y.h.i) + (obj->unk70 + other->unk70)) > obj->unk72 + other->unk72) {
        return;
    }
    other->unk69 = (s16)x > 0 ? 3 : 2;
    obj->unk69 = 2;
    D_1F80019E = 0;
}


/* Resolve contact with the sloped floor or the lower wall. */
void func_80125AB4(Obj *obj) {
    s16 z = obj->unk44->h.i;

    if (z > 180) {
        return;
    }
    if (z == 180) {
        s16 y = obj->y.h.i;

        if (y >= -934) {
            s16 delta = obj->unk40->h.i - 3126;

            if (delta >= 0) {
                s32 slope = -132 * delta / 138;

                if ((s16)slope - 803 < y) {
                    u8 flags = obj->unk0;

                    obj->y.h.i = slope - 803;
                    obj->y.h.frac = 0;
                    obj->unk7E = 0;
                    if (flags & 2) {
                        obj->unkBE = 9;
                        obj->unkB0 = -2;
                        obj->unk69 = 1;
                        return;
                    }
#ifndef VERSION_JP
                    if (D_1F8001A4) {
                        return;
                    }
#endif
                    obj->unk0 = 2;
                    obj->unk2E = 1;
                    obj->unk4 = 2;
                    obj->unk5 = 0;
                    obj->unk6 = 0;
                    func_800505B0((u8 *)obj, 1);
                }
            }
        }
    }
    if (obj->unk44->h.i < 91) {
        Fix32 *x = obj->unk40;

        if (x->h.i >= 3125 && (u16)(-575 - obj->y.h.i) < 251) {
            x->h.i = 3125;
#ifdef VERSION_JP
            if (!(obj->unk0 & 2)) {
#else
            if (!(obj->unk0 & 2) && !D_1F8001A4) {
#endif
                obj->unk0 = 2;
                obj->unk2E = 1;
                obj->unk4 = 2;
                obj->unk5 = 0;
                obj->unk6 = 0;
                func_800505B0((u8 *)obj, 1);
            }
        }
    }
}


/* Record a contact and set up the linked object’s facing and trigger. */
void func_80125C84(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80059514((u8 *)obj, (u8 *)other)) {
        u16 offset;
        u16 facing;

        obj->unk9E = 4;
        offset = D_1F8003BC;
        /* This contact state uses the field as a signed sentinel. */
        *(s16 *)&obj->unkBA = -3;
        obj->unk7E = 0;
        D_1F80019E = 0;
        obj->unkB8 = offset;
        other->unk68 = 2;
        facing = obj->unk2E;
        D_1F8003C0 = other;
        other->unk2E = facing & 1;
    }
}


/* Record contact and set the linked object's reaction and facing. */
void func_80125D14(Obj *obj, Obj *other) {
    if (other->unk94 == NULL && (s16)func_80059638((u8 *)obj, (u8 *)other)) {
        Obj *linked;
        u16 offset;
        u16 facing;

        obj->unk9E = 1;
        offset = D_1F8003BC;
        obj->unkBA = 12;
        obj->unk7E = 0;
        obj->unkB8 = offset;
        linked = *(Obj **)((u8 *)other + 0x28);
        linked->unk69 = 1;
        facing = obj->unk2E;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        linked->unk2E = facing & 1;
    }
}

/* Record the contact when the target lies within the facing-side bounds. */
void func_80125DA8(Obj *obj, Obj *other) {
    if (other->unkC == 0 && other->unk3 != 2 &&
        (u16)(obj->unk44->h.i - other->unk44->h.i + 45) < 91 &&
        (u16)(other->unk6C + (*(u16 *)(OBJ_PAD_E4(obj) + 4) - other->unk40->h.i)) < 19 &&
        (u16)(other->unk70 + (*(u16 *)(OBJ_PAD_E4(obj) + 6) - other->y.h.i + 2)) <= other->unk72 &&
        !(obj->unk2E & 1)) {
        u16 extent;

        obj->unk9E = 2;
        extent = other->unk6C;
        obj->unkBA = 20;
        obj->unk7E = 0;
        D_1F80019E = 0;
        D_1F8003C0 = other;
        obj->unkB8 = -extent;
    }
}

/* Transfer facing and the pending hit to the linked target. */
void func_80125E94(Obj *obj, Obj *other) {
    Obj *target;
    u16 facing;

    if (!other->unk94) {
        s16 hit = func_80056284(obj, other);

        if (!hit) return;
        if (hit == 2) {
            if (!obj->unk68) return;
            target = other->unk28;
            facing = obj->unk2E & 1;
        } else {
            if (hit == 1 && obj->unk0 == 5) obj->unk69 = 0;
            return;
        }
    } else {
        if ((s16)func_800566E4((u8 *)obj, (u8 *)other) != 2 || !obj->unk68) return;
        target = other;
        if (!target->unk2C) return;
        target = target->unk28;
        facing = obj->unk2E & 1;
    }
    target->unk2E = facing;
    target->unk6B = other->unk2C;
    target->unk68 = obj->unk68;
    obj->unk68 = 0;
    D_1F80019E = 0;
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void func_80125FA4(Obj *obj, Obj *other) {
    if (other->unk94 == 0 && (s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

void func_80056804(Obj *, Obj *);

/* Select the object-pair handler by type when the second object has no child. */
void func_80125FE8(Obj *obj, Obj *other) {
    if (other->unk94 == 0) {
        u8 type = obj->unk1C;
        if (type == 2 && obj->unk2 == type) {
            func_80056804(obj, other);
        } else {
            func_80056284(obj, other);
        }
    }
}

/* Clear the scratch counter on a successful check when the second object has no child. */
void func_80126048(Obj *obj, Obj *other) {
    if (other->unk94 == 0 && (s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Clear the scratch counter on a successful object-pair check. */
void func_8012608C(Obj *obj, Obj *other) {
    if ((s16)func_80056284(obj, other)) {
        D_1F80019E = 0;
    }
}

/* Resolve subtype-two collisions at the left edge, top and underside. */
void func_801260C0(Obj *obj, Obj *other) {
    s16 dx, dy, x, width;
    u16 test;
    s16 edge;

    if (other->unk3 != 2) {
        func_80056804(obj, other);
        return;
    }
    if ((u16)(obj->unk44->h.i - other->unk44->h.i + 45) > 90) return;
    if (obj->unk2E & 1) edge = obj->unk6C;
    else edge = obj->unk6E - obj->unk6C;
    dx = obj->unk40->h.i - other->unk40->h.i;
    x = other->unk6C + edge;
    if ((u16)dx > other->unk6E + obj->unk6E) return;
    dy = obj->y.h.i - other->y.h.i;
    test = dy + (other->unk70 + (obj->unk72 - obj->unk70));
    if (test > obj->unk72 + other->unk72) return;
    if (dx < 0) {
        width = x;
        dx = -dx;
        x = -x;
        if ((u16)(width - dx) < 4) {
            if (width != dx) {
                obj->unk40->h.i = other->unk40->h.i + x;
                obj->unk9D = 2;
            }
            return;
        }
    }
    if (dy <= 0) {
        if (!(obj->unk9C & 1)) {
            obj->y.h.i = other->y.h.i - (other->unk70 + (obj->unk72 - obj->unk70));
            obj->y.h.frac = 0;
            obj->unk69 = 1;
        }
    } else if (obj->unk1C != 2 || *(u16 *)&obj->unk4 != 0x102) {
        obj->y.h.i = other->y.h.i + (obj->unk70 + (other->unk72 - other->unk70));
    }
}

s32 func_80056F94(u8 *, u8 *);

/* On overlap, update the linked objects and trigger the second object's state. */
void func_801262AC(void *a, void *b) {
    Obj *obj = a;
    Obj *other = b;

    if ((s16)func_80056F94(a, b)) {
        Obj *parent = obj->unk90;
        Obj *child = obj->unk94;

        obj->unk6A = 1;
        obj->unk69 = 2;
        parent->unk69 = 2;
        child->unk69 = 2;
        obj->unk0 = 2;
        parent->unk0 = 2;
        child->unk0 = 2;
        other->unk0 = 4;
        other->unk4 = 2;
        other->unk5 = 1;
        other->unk6 = 0;
        D_1F80019E = 0;
    }
}

extern Frame8 *D_8013A514, *D_8013A518;
void func_801180DC(Obj *parent, s16 x, s16 y, s16 z);

/* Toggle contact animations and sounds, then spawn six sprites on release. */
void func_80126330(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk4++;
        obj->unk5 = 0;
        obj->unk6C = 8;
        obj->unk6E = 16;
        obj->unk70 = 12;
        obj->unk72 = 28;
        obj->unkF = D_800A5398.unkF - 1;
        obj->unk20 = 0;
        obj->unk6A = 0;
        obj->unk69 = 0;
        obj->unkD = 0;
        obj->unk1E = 9;
        obj->unk24 = D_8013A514;
        obj->unk3C = D_1F8002D4[0];
        func_800229FC(obj);
        break;
    case 1:
        if (func_80022E44(obj)) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk69 == 1) {
                    obj->unk5 = 1;
                    obj->unk69 = 0;
                    obj->unk24 = D_8013A518;
                    func_800229FC(obj);
                }
                break;
            case 1:
                if (!obj->unk69) {
                    obj->unk5 = 0;
                    obj->unk20 = 0;
                    obj->unk24 = D_8013A514;
                    func_800229FC(obj);
                } else if (obj->unk69 == 1) {
                    obj->unk69 = 0;
                    obj->unk20++;
                    if (D_800A5398.unkB2) {
                        if (!((u16)obj->unk20 % 32)) func_8001FFE8(46);
                        else if (!((u16)obj->unk20 % 16)) func_8001FFE8(47);
                    }
                }
                break;
            }
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4++;
        if (obj->unk6A) func_8001FFE8(49);
        func_801180DC(obj, obj->x.h.i + 8, obj->y.h.i - 6, obj->z.h.i);
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern u8 D_8013831C[][4];

/* Advance the animation and apply the new frame's bounds and duration. */
s32 func_80126558(Obj *obj) {
    /* Keep a separate bounds cursor per frame change to preserve register allocation. */
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            return 1;
        }
    }
    return 0;
}

/* Move by the frame offsets after advancing a nonterminal animation frame. */
s32 func_801266C4(Obj *obj) {
    Frame8 *frame;

    if (--obj->unk2C == 0) {
        frame = obj->unk24;
        switch (frame->unk6 & 0xC000) {
        case 0:
            obj->unk24 = frame + 1;
            {
                /* Keep the signed delta in a1 so the low byte remains available to negate. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
                offset = ((Frame8 *)obj->unk24)->unk4;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->unk2E & 1) dx = -amount;
                obj->unk40->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x4000:
            obj->unk24 = frame + 1;
            obj->unk24 = *(Frame8 **)obj->unk24;
            {
                /* Keep the signed delta in a1 so the low byte remains available to negate. */
                register s16 dx __asm__("a1");
                s16 dy;
                s32 amount;
                u16 offset;

                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
                offset = ((Frame8 *)obj->unk24)->unk4;
                amount = offset & 255;
                dx = amount;
                dy = offset >> 8;
                if (obj->unk2E & 1) dx = -amount;
                obj->unk40->h.i += dx;
                obj->y.h.i += dy;
            }
            break;
        case 0x8000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        case 0xC000:
            obj->unk2C = frame->unk6 & 0x3FFF;
            return 1;
        }
    }
    return 0;
}

/* Check ground contact and update the tilt, or reset it on request. */
s32 func_80126810(Obj *obj) {
    if (obj->unk69 == 1) {
        obj->unk8C = 0;
        obj->unkB2 = 0;
        obj->unk69 = 0;
        *(s16 *)obj->padAE = -1;
        obj->unk9C = 0;
        return 1;
    }
    if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
        obj->unk69 = 0;
        {
            typedef struct { u8 pad[0xAE]; u16 contact; } State;
            s16 angle;

            angle = D_1F80027E;
            if (angle < 0) angle = -angle;
            if (angle > 8) angle = 8;
            if (D_1F80027E < 0) angle = -angle;
            obj->unk8C = -angle & 255;
            obj->unkB2 = angle;
            obj->unkB6 = (u8)((u16)-angle << 2);
            ((State *)obj)->contact = D_1F800284;
            obj->unk9C = 0;
            if ((D_1F800282 >> 5) & 8) obj->unk98 = 0;
        }
        return 1;
    }
    return 0;
}

/* Test the leading edge along the incline, with a separate limit for subtype nine. */
s32 func_80126928(Obj *obj) {
    typedef struct { u16 unk0, angle; s16 offset; } Probe;
    Probe *work = (Probe *)&obj->unkB4;
    s16 dx, dy;

    if (obj->unk3 == 9 && obj->unk2E == 1 && obj->y.h.i < -100 &&
        obj->unk40->h.i < 1094) return 2;
    if ((obj->unk9D & 2) && obj->unk2E == (obj->unk9D & 1)) {
        return 1;
    }
    if (obj->unk2E) {
        work->offset = -16;
    } else {
        work->offset = 16;
    }
    if (work->angle) {
        dy = (work->offset * D_8007D788[(u8)work->angle]) >> 12;
        dx = (work->offset * D_8007DB88[(u8)work->angle]) >> 12;
    } else {
        dy = 0;
        dx = work->offset;
    }
    return func_80043AB0((u8 *)obj, obj->unk40->h.i + dx, obj->y.h.i + dy, (s16)obj->unk2E) != 0;
}

extern u8 *D_80138424[];

/* Pick a random entry based on distance from the camera. */
s32 func_80126A64(Obj *obj) {
    s32 dx;
    s16 distance;
    s32 innerBucket;
    s32 row;
    u8 *choices;

    if ((u16)(obj->unk44->h.i - *(s16 *)0x1F800172 + 45) > 90) {
        return 0xFF;
    }
    if ((u16)(obj->y.h.i - *(s16 *)0x1F80016E + 70) > 110) {
        return 0xFF;
    }
    dx = (u16)obj->unk40->h.i - *(u16 *)0x1F80016A;
    if ((u16)(dx + 128) > 256) {
        return 0xFF;
    }
    distance = dx;
    if (distance < 0) {
        distance = -dx;
    }
    innerBucket = distance >= 66;
    row = (s8)innerBucket;
    if (distance >= 82) {
        row = innerBucket + 1;
    }
    choices = D_80138424[row];
    return choices[func_80022570() & 15];
}

typedef struct {
    u16 unk0, unk2;
    s16 dx;
    u8 pad6[4];
    u8 action, step;
    s16 rotation, unkE;
} X00Jump;

extern u8 D_800771FC[];
extern Frame8 *D_801394A8[];

/* Rotate through a fall and two bounces, then resume the saved action. */
void func_80126B64(Obj *obj) {
    Obj *effect;
    X00Jump *saved = (X00Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9C = 2;
        saved->rotation = obj->unk8C;
        saved->unkE = 0;
        obj->unk69 = 0;
        obj->unk82 = 0;
        obj->unk7++;
        if (!obj->unk28) obj->unk28 = D_80077214;
        break;
    case 1:
        func_80022684(obj);
        obj->unk82 += 32;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        saved->rotation += 8;
        if (saved->rotation > 50) {
            obj->unk69 = 0;
            obj->unk7++;
            saved->rotation = 192;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 2:
        func_80022684(obj);
        obj->unk82 += 32;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        saved->rotation += 5;
        if (saved->rotation > 255) saved->rotation = 256;
        if (func_80126810(obj)) {
            if (!(obj->unk69 & 8)) {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 0x10;
                    effect->unk3 = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->unk69 = 0;
            saved->rotation = 256;
            obj->unk28 = D_800771FC;
            obj->unk20 = 2;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 29;
            obj->unk24 = D_801394A8[29];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            obj->unk69 = 0;
            saved->rotation = 0;
            obj->unk82 = -768;
            obj->unk9C = 1;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 4:
        func_80022684(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_80126810(obj)) {
                if (!(obj->unk69 & 8)) {
                    effect = func_800183E4();
                    if (effect) {
                        effect->unk0 = 1;
                        effect->unk2 = 0x10;
                        effect->unk3 = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
                obj->unk20 = 2;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 29;
                obj->unk24 = D_801394A8[29];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk20 = 0;
            saved->rotation = 0;
            obj->unk9C = 1;
            obj->unk82 = -512;
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 6:
        func_80022684(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        if (!obj->unk20) {
            saved->rotation += 2;
            if (saved->rotation > 21) {
                saved->rotation = 224;
                obj->unk20 = 1;
                *(u16 *)&obj->unkAC = 31;
                obj->unk24 = D_801394A8[31];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        } else {
            saved->rotation += 4;
            if (saved->rotation > 255) saved->rotation = 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_80126810(obj)) {
                if (!(obj->unk69 & 8)) {
                    effect = func_800183E4();
                    if (effect) {
                        effect->unk0 = 1;
                        effect->unk2 = 0x10;
                        effect->unk3 = 1;
                        effect->x.h.i = obj->x.h.i;
                        effect->y.h.i = obj->y.h.i + 16;
                        effect->z.h.i = obj->z.h.i;
                    }
                }
                obj->unk69 = 0;
                saved->rotation = 0;
                obj->unk20 = 20;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 23;
                obj->unk24 = D_801394A8[23];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = saved->action;
            obj->unk7 = saved->step;
            obj->unk68 = 0;
        }
        break;
    }
    if (obj->unk2E) obj->unk8C = saved->rotation & 255;
    else obj->unk8C = -saved->rotation & 255;
}

/* Jump, spawn a landing effect and restore the saved state after a delay. */
void func_801271F4(Obj *obj) {
    Obj *effect;
    X00Jump *saved = (X00Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        saved->rotation = obj->unk8C;
        saved->unkE = 0;
        obj->unk28 = D_800771FC;
        obj->unk82 = -640;
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 22;
        obj->unk24 = D_801394A8[22];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        func_80022684(obj);
        func_80126558(obj);
        obj->unk82 += 32;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
        }
        obj->unk69 = 0;
        obj->unk20 = 0;
        obj->unk7++;
        break;
    case 3:
        if (obj->unk82 < 1024) {
            func_80022684(obj);
        }
        func_80126558(obj);
        obj->unk82 += 32;
        if (obj->unk82 > 1280) {
            obj->unk82 = 1280;
        }
        obj->y.w += obj->unk82 * 256;
        if (func_80126810(obj)) {
            if (!(obj->unk69 & 8)) {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 0x10;
                    effect->unk3 = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->unk7++;
        } else if (obj->unk20++ > 52) {
            obj->unk6 = 7;
            obj->unk7 = 1;
        }
        break;
    case 4:
        obj->unk20 = 30;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 23;
        obj->unk24 = D_801394A8[23];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 5:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = saved->action;
            obj->unk7 = saved->step;
            obj->unk68 = 0;
        }
        break;
    }
}

/* Run into a jump, slide to a stop and choose a new action after a rest. */
void func_801274D4(Obj *obj) {
    X00Jump *saved = (X00Jump *)&obj->unkB4;
    s16 slope;
    /* Both slope checks need the sign in v0 and the facing in v1 for the XOR. */
    register u16 uphill asm("v0");
    register u16 facing asm("v1");
    s16 magnitude;
    u8 action;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        obj->unk7++;
        func_80022474(obj);
        obj->unk20 = 40;
        obj->unk28 = D_800771FC;
        *(u16 *)&obj->unkAC = 9;
        obj->unk24 = D_801394A8[9];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 1:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 12;
            obj->unk68 = 1;
            obj->unk80 = 512;
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 17;
            obj->unk24 = D_801394A8[17];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 2:
        if (--obj->unk20 == -1) obj->unk7++;
        func_80126558(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        if (!func_80126810(obj)) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (func_80126928(obj)) {
            obj->unk6 = 4;
            obj->unk7 = 0;
        }
        obj->unk80 += 8;
        if (obj->unk80 > 592) obj->unk80 = 592;
        break;
    case 3:
        obj->unk9C = 1;
        obj->unk28 = D_80077250;
        obj->unk82 = -768;
        obj->unk69 = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 13;
        obj->unk24 = D_801394A8[13];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 4:
        func_80126558(obj);
        func_80022684(obj);
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->unk7++;
        }
        if (func_80126928(obj)) {
            obj->unk6 = 4;
            obj->unk7 = 0;
        }
        break;
    case 5:
        func_80126558(obj);
        func_80022684(obj);
        obj->unk82 += 64;
        obj->y.w += obj->unk82 * 256;
        if (func_80126810(obj)) {
            obj->unk8C = saved->unk2;
            if (obj->unk1) {
                if (obj->unk2E) saved->dx = -16;
                else saved->dx = 16;
                func_800EA16C((s16)(obj->x.h.i + saved->dx), obj->y.h.i, obj->z.h.i, 1);
            }
            obj->unk20 = 15;
            obj->unk7++;
        }
        if (func_80126928(obj)) {
            obj->unk6 = 4;
            obj->unk7 = 0;
        }
        break;
    case 6:
        if (--obj->unk20 == -1) obj->unk7++;
        func_80126558(obj);
        func_80022644(obj);
        if (!func_80126810(obj)) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (obj->unkB2) {
            uphill = obj->unkB2 > 0;
            facing = obj->unk2E;
            uphill ^= facing;
            if (uphill) obj->unk20 = 15;
        }
        if (func_80126928(obj)) {
            obj->unk6 = 4;
            obj->unk7 = 0;
        }
        break;
    case 7:
        obj->unk68 = 0;
        obj->unk80 = 592;
        obj->unk7++;
        /* fall through */
    case 8:
        func_80126558(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        func_80126928(obj);
        if (func_80126810(obj)) {
            slope = obj->unkB2;
            if (slope) {
                uphill = slope > 0;
                facing = obj->unk2E;
                uphill ^= facing;
                if (!uphill) {
                    magnitude = slope;
                    if (magnitude < 0) magnitude = -magnitude;
                    obj->unk80 -= magnitude;
                }
            }
        } else {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        obj->unk80 -= 16;
        if (obj->unk80 < 0) obj->unk7++;
        break;
    case 9:
        obj->unk20 = 120;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 14;
        obj->unk24 = D_801394A8[14];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 10:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 11;
            obj->unk24 = D_801394A8[11];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 11:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 0;
            obj->unk7 = 0;
            action = func_80126A64(obj);
            if (action == 255) break;
            obj->unk6 = action;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    }
}

typedef struct {
    u8 unk0, bounces;
    u16 rotation;
    s16 dx;
} X00Spin;

/* Jump backward, spin on the rebound and recover through three poses. */
void func_80127BFC(Obj *obj) {
    /* Each motion step uses its own local so GCC reloads the probe offset. */
    X00Spin *spin = (X00Spin *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        func_8001FFE8(7);
        obj->unk20 = 4;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 32;
        obj->unk24 = D_801394A8[32];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk9C = 1;
        /* fall through */
    case 1:
        func_80126558(obj);
        {
            X00Spin *step = (X00Spin *)&obj->unkB4;

            if (obj->unk28) func_80022618(obj, 1 - obj->unk2E);
            if (obj->unk9D) {
                if (obj->unk2E != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->unk2E == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = NULL;
            }
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk7++;
        }
        break;
    case 2:
        func_80126558(obj);
        {
            X00Spin *step = (X00Spin *)&obj->unkB4;

            if (obj->unk28) func_80022618(obj, 1 - obj->unk2E);
            if (obj->unk9D) {
                if (obj->unk2E != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->unk2E == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = NULL;
            }
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        if (func_80126810(obj)) {
            if (!obj->unk28) {
                obj->unk8C = spin->rotation;
                obj->unk7 = 4;
#ifdef VERSION_JP
                obj->unk20 = 60;
#else
                obj->unk20 = 30;
#endif
                *(u16 *)&obj->unkAC = 34;
                obj->unk24 = D_801394A8[34];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
                break;
            }
            obj->unk9C = 1;
            obj->unk82 = -640;
            obj->unk8C = 0;
            obj->unk28 = D_80077214;
            obj->unk7++;
            spin->bounces = 1;
            *(u16 *)&obj->unkAC = 33;
            obj->unk24 = D_801394A8[33];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (obj->unk2E) obj->unk8C = (obj->unk8C - 20) & 255;
        else obj->unk8C = (obj->unk8C + 20) & 255;
        {
            X00Spin *step = (X00Spin *)&obj->unkB4;

            if (obj->unk28) func_80022618(obj, 1 - obj->unk2E);
            if (obj->unk9D) {
                if (obj->unk2E != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->unk2E == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = NULL;
            }
            obj->unk82 += 48;
            obj->y.w += obj->unk82 * 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_80126810(obj)) {
                if (!obj->unk28) {
                    obj->unk8C = spin->rotation;
                    obj->unk7 = 4;
#ifdef VERSION_JP
                    obj->unk20 = 60;
#else
                    obj->unk20 = 30;
#endif
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                    break;
                }
                if (spin->bounces--) {
                    /* Keep the rebound as complement plus one. */
                    obj->unk82 = ~(obj->unk82 - 128) + 1;
                    if (obj->unk82 < 0) obj->unk9C = 1;
                    obj->unk28 = D_800771FC;
                } else {
                    obj->unk8C = spin->rotation;
#ifdef VERSION_JP
                    obj->unk20 = 60;
#else
                    obj->unk20 = 30;
#endif
                    obj->unk7++;
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                }
            }
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            obj->unk7++;
            *(u16 *)&obj->unkAC = 42;
            obj->unk24 = D_801394A8[42];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 5:
        if (func_80126558(obj)) {
#ifdef VERSION_JP
            obj->unk0 = 1;
#endif
            obj->unk20 = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 43;
            obj->unk24 = D_801394A8[43];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 6:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 44;
            obj->unk24 = D_801394A8[44];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 7:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 1;
            obj->unk69 = 0;
            obj->unk7 = 2;
            obj->unk68 = 0;
            obj->unk9C = 0;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    }
}

/* Accelerate, brake past the camera margin and turn around after a delay. */
void func_801282F0(Obj *obj) {
    /* A shared test keeps both directional comparisons as branches. */
    s32 atMargin;
    X00Jump *saved = (X00Jump *)&obj->unkB4;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        saved->unkE = 0;
        obj->unk7++;
        func_80022474(obj);
        obj->unk20 = 40;
        *(u16 *)&obj->unkAC = 9;
        obj->unk24 = D_801394A8[9];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_80126810(obj);
        break;
    case 1:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk68 = 1;
            obj->unk80 = 640;
            obj->unk28 = D_8007725C;
            obj->unk69 = 0;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 17;
            obj->unk24 = D_801394A8[17];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            break;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 2:
        func_80126558(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        if (!func_80126810(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (func_80126928(obj)) {
            obj->unk6 = 4;
            obj->unk7 = 0;
            break;
        }
        if (obj->unk2E) {
            if (obj->unk40->h.i < D_1F80016A - 48) {
                atMargin = 1;
                goto checkMargin;
            }
        } else {
            if (obj->unk40->h.i > D_1F80016A + 48) {
                atMargin = 1;
                goto checkMargin;
            }
        }
        atMargin = 0;
checkMargin:
        if (atMargin) {
            obj->unk7 = 3;
            saved->unkE = 0;
        }
        obj->unk80 += 16;
        if (obj->unk80 > 768) obj->unk80 = 768;
        break;
    case 3:
        obj->unk80 = 512;
        obj->unk68 = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 18;
        obj->unk24 = D_801394A8[18];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 4:
        func_80126558(obj);
        func_800226B0(obj);
        if (obj->unk2E) {
            obj->unk40->w -= obj->unk80 * 256;
        } else {
            obj->unk40->w += obj->unk80 * 256;
        }
        func_80126928(obj);
        if (!func_80126810(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        obj->unk80 -= 16;
        if (obj->unk80 < 0) {
            obj->unk20 = 40;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 19;
            obj->unk24 = D_801394A8[19];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 90;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 39;
            obj->unk24 = D_801394A8[39];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 6:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 1;
            obj->unk7 = 2;
            obj->unk2E = 1 - obj->unk2E;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    }
}

extern u8 D_801382EC[], D_801382FC[];

/* Alternate short runs in opposite directions while in range, then choose a repeat. */
void func_80128840(Obj *obj) {
    s32 inRange;
    typedef struct {
        u8 unk0, repeats;
        s16 unk2, dx;
        u8 pad6[4];
        u8 action, step;
        s16 rotation, unkE;
    } Run;
    Run *saved = (Run *)&obj->unkB4;
    u8 *choices;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        saved->unkE = 0;
        saved->repeats = 0;
        obj->unk20 = 60;
        obj->unk7++;
        func_80022474(obj);
        obj->unk28 = D_80077214;
        *(u16 *)&obj->unkAC = 15;
        obj->unk24 = D_801394A8[15];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->unk40->h.i - D_1F80016A + 128) <= 256;
            if (inRange) {
                obj->unk20 = 8;
                obj->unk7++;
                *(u16 *)&obj->unkAC = 16;
                obj->unk24 = D_801394A8[16];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 2:
        func_80126558(obj);
        func_80022644(obj);
        if (!func_80126810(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (--obj->unk20 == -1 || func_80126928(obj)) {
            obj->unk20 = 60;
            obj->unk7++;
            *(u16 *)&obj->unkAC = 15;
            obj->unk24 = D_801394A8[15];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->unk40->h.i - D_1F80016A + 128) <= 256;
            if (inRange) {
                obj->unk7++;
                saved->unkE = 0;
                obj->unk20 = 8;
                *(u16 *)&obj->unkAC = 16;
                obj->unk24 = D_801394A8[16];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 4:
        func_80126558(obj);
        func_800225B0(obj, 1 - obj->unk2E);
        if (!func_80126810(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (obj->unk9D) {
            if (obj->unk2E != (obj->unk9D & 1)) obj->unk20 = 0;
            obj->unk9D = 0;
        }
        if (obj->unk2E == 1) {
            saved->dx = 16;
        } else {
            saved->dx = -16;
        }
        if (func_80044694(obj, obj->unk40->h.i + saved->dx, obj->y.h.i)) {
            obj->unk20 = 0;
        }
        if (--obj->unk20 == -1) {
            obj->unk7++;
            func_80022474(obj);
            obj->unk20 = 60;
            *(u16 *)&obj->unkAC = 15;
            obj->unk24 = D_801394A8[15];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        func_80126558(obj);
        if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) inRange = 0;
        else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
        else inRange = (u16)(obj->unk40->h.i - D_1F80016A + 128) <= 256;
        if (inRange) {
            if (--obj->unk20 == -1) obj->unk7++;
        } else {
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 6:
        obj->y.h.i += 2;
        func_80126810(obj);
        if (saved->repeats == 2) {
            obj->unk6 = 3;
            obj->unk7 = 0;
            break;
        }
        choices = D_801382EC;
        if (saved->repeats) choices = D_801382FC;
        if (choices[func_80022570() & 15]) {
            obj->unk6 = 3;
            obj->unk7 = 0;
        } else {
            obj->unk7 = 2;
            saved->repeats++;
            obj->unk20 = 8;
            *(u16 *)&obj->unkAC = 16;
            obj->unk24 = D_801394A8[16];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    }
}

/* Move along the ground and choose a jump, pause or animation at the movement limits. */
void func_80128EF4(Obj *obj) {
    s16 sound;
    /* A shared test keeps both directional comparisons as branches. */
    s32 atMargin;
    X00Jump *saved = (X00Jump *)&obj->unkB4;
    s32 done;
    u8 action;

    switch (obj->unk7) {
    case 0:
        obj->unk9D = 0;
        obj->unk9C = 0;
        saved->unkE = 0;
        obj->unk69 = 0;
        obj->unk7++;
        func_80022474(obj);
        obj->unk28 = D_8007722C;
        *(u16 *)&obj->unkAC = 8;
        obj->unk24 = D_801394A8[8];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        func_80126558(obj);
        func_80022644(obj);
        if (!func_80126810(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        if (func_80126928(obj)) {
            obj->unk7 = 5;
            break;
        }
        if (obj->unk2E) {
            if (obj->unk40->h.i < D_1F80016A - 32) {
                atMargin = 1;
                goto checkMargin;
            }
        } else {
            if (obj->unk40->h.i > D_1F80016A + 32) {
                atMargin = 1;
                goto checkMargin;
            }
        }
        atMargin = 0;
checkMargin:
        if (atMargin) obj->unk7 = 2;
        break;
    case 2:
        obj->unk20 = 90;
        obj->unk9D = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 11;
        obj->unk24 = D_801394A8[11];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 3:
        if (--obj->unk20 == 0) {
            obj->unk7++;
        }
        func_80126558(obj);
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 4:
        obj->unk6 = 0;
        obj->unk7 = 0;
        action = func_80126A64(obj);
        if (action != 255) {
            obj->unk6 = action;
        }
        break;
    case 5:
        obj->unk7++;
        *(u16 *)&obj->unkAC = 6;
        obj->unk24 = D_801394A8[6];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 6:
        if (obj->unk2C == 1) {
            done = func_80126558(obj);
            sound = ((Frame8 *)obj->unk24)->unk4;
            if (sound) func_80020058(sound >> 8, sound & 255);
        } else {
            done = func_80126558(obj);
        }
        if (done) {
            action = func_80126A64(obj);
            if (action != 255) {
                obj->unk6 = action;
                obj->unk7 = 0;
            } else {
                obj->unk6 = 0;
                obj->unk7 = 0;
                obj->unk2E = 1 - obj->unk2E;
            }
        }
        break;
    }
}

extern u8 D_8013830C[];

/* Walk, pause for random animations and choose a new action or jump in range. */
void func_801292F8(Obj *obj) {
    u16 index;
    s16 sound;
    typedef struct {
        u8 variant, count;
        u8 pad2[8];
        u8 action, step;
        s16 rotation, unkE;
    } Walk;
    /* Keep the result in s1 across sound calls and the state pointer in s2. */
    register Walk *saved asm("s2") = (Walk *)&obj->unkB4;
    register s32 hit asm("s1");
    u8 action;

    switch (obj->unk7) {
    case 12:
        obj->unk7 = 0;
        obj->unk2E = 1 - obj->unk2E;
        /* fall through */
    case 0:
        obj->unk28 = D_80077214;
        saved->count = 0;
        obj->unk7++;
        /* fall through */
    case 1:
        saved->unkE = 0;
        obj->unk69 = 0;
        obj->unk9D = 0;
        obj->unk20 = 56;
        obj->unk7++;
        if (D_801382FC[func_80022570() & 15]) obj->unk20 = 96;
        *(u16 *)&obj->unkAC = 7;
        obj->unk24 = D_801394A8[7];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 2:
        if (--obj->unk20 == -1) obj->unk7++;
        func_801266C4(obj);
        obj->y.h.i += 4;
        if (!func_80126810(obj) && saved->unkE++ >= 4) {
            saved->action = 1;
            saved->step = 2;
            obj->unk6 = 7;
            obj->unk7 = 0;
            break;
        }
        hit = func_80126928(obj);
        if (hit) {
            if (hit == 1) {
                obj->unk7 = 8;
                break;
            }
            obj->unk7 = 8;
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) <= 90 &&
                (u16)(obj->unk40->h.i - D_1F80016A + 96) <= 192 &&
                obj->y.h.i + 16 <= D_1F80016E) {
                obj->unk7 = 13;
                obj->unk20 = 80;
                *(u16 *)&obj->unkAC = 40;
                obj->unk24 = D_801394A8[40];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        } else {
            action = func_80126A64(obj);
            if (action != 255) {
                obj->unk6 = action;
                obj->unk7 = 0;
            }
        }
        break;
    case 3:
        if (saved->count == 3) {
            obj->unk7 = 6;
            break;
        }
        saved->count++;
        obj->unk7++;
        saved->variant = 0;
        index = D_8013830C[func_80022570() & 15];
        *(u16 *)&obj->unkAC = index;
        obj->unk24 = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_800226B0(obj);
        func_80126810(obj);
        if (obj->unk2C == 1) {
            hit = func_80126558(obj);
            sound = ((Frame8 *)obj->unk24)->unk4;
            if (sound) func_80020058(sound >> 8, sound & 255);
        } else {
            hit = func_80126558(obj);
        }
        if (hit) {
            if (!saved->variant) {
                action = func_80126A64(obj);
                if (action != 255) {
                    obj->unk6 = action;
                    obj->unk7 = 0;
                } else {
                    obj->unk7 = 1;
                }
            } else {
                obj->unk7++;
                *(s16 *)&obj->unkAC = 3;
                if (saved->variant == 1) *(s16 *)&obj->unkAC = 5;
                obj->unk24 = D_801394A8[*(s16 *)&obj->unkAC];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        func_800226B0(obj);
        func_80126810(obj);
        if (obj->unk2C == 1) {
            hit = func_80126558(obj);
            sound = ((Frame8 *)obj->unk24)->unk4;
            if (sound) func_80020058(sound >> 8, sound & 255);
        } else {
            hit = func_80126558(obj);
        }
        if (hit) {
            action = func_80126A64(obj);
            if (action != 255) {
                obj->unk6 = action;
                obj->unk7 = 0;
            } else {
                obj->unk7 = 1;
            }
        }
        break;
    case 6:
        obj->unk20 = 90;
        obj->unk9D = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 10;
        obj->unk24 = D_801394A8[10];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 7:
        if (--obj->unk20 == -1) {
            func_80022474(obj);
            obj->unk6 = 0;
            obj->unk7 = 0;
            action = func_80126A64(obj);
            if (action == 255) break;
            obj->unk6 = action;
        }
        func_80126558(obj);
        func_800226B0(obj);
        func_80126810(obj);
        break;
    case 8:
        obj->unk7++;
        *(u16 *)&obj->unkAC = 6;
        obj->unk24 = D_801394A8[6];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 9:
        if (obj->unk2C == 1) {
            hit = func_80126558(obj);
            sound = ((Frame8 *)obj->unk24)->unk4;
            if (sound) func_80020058(sound >> 8, sound & 255);
        } else {
            hit = func_80126558(obj);
        }
        if (hit) obj->unk7++;
        func_800226B0(obj);
        func_80126810(obj);
        break;
    case 10:
        obj->unk20 = 60;
        obj->unk9D = 0;
        obj->unk7++;
        *(u16 *)&obj->unkAC = 10;
        obj->unk24 = D_801394A8[10];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 11:
        if (--obj->unk20 == -1) {
            obj->unk7 = 12;
            action = func_80126A64(obj);
            if (action == 255) break;
            obj->unk6 = action;
            obj->unk7 = 0;
        }
        func_80126558(obj);
        func_800226B0(obj);
        func_80126810(obj);
        break;
    case 13:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            /* Scalar store keeps the facing reset before the scratchpad read. */
            *(u16 *)((u8 *)obj + 0x2E) = 0;
            obj->unk7 = 0;
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) <= 90 &&
                (u16)(obj->unk40->h.i - D_1F80016A + 64) <= 128 &&
                obj->y.h.i + 16 <= D_1F80016E) {
                obj->unk2E = 1;
                saved->action = 1;
                saved->step = 2;
                obj->unk6 = 6;
                obj->unk7 = 0;
            }
        }
        break;
    }
}

extern Frame8 *D_80139540[];

/* Launch, accelerate downward and rotate according to facing. */
void func_801299E8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkB = 1;
        obj->unkF = 4;
        obj->unk0 = 2;
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        *(u16 *)&obj->unkAC = 38;
        obj->unk1C |= 0x80;
        obj->unk6++;
        obj->unk24 = D_80139540[0];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80022618(obj, 1 - obj->unk2E);
        obj->unk82 += 64;
        if (obj->unk82 > 1024) obj->unk82 = 1024;
        obj->y.w += obj->unk82 * 256;
        break;
    }
    if (obj->unk2E & 1) obj->unk8C = (obj->unk8C + 20) & 255;
    else obj->unk8C = (obj->unk8C - 20) & 255;
}

/* Fall, spawn an effect and follow the ground through a sequence of poses. */
void func_80129B64(Obj *obj) {
    Obj *effect;
    s32 dx;

    switch (obj->unk6) {
    case 0:
        obj->unk9C = 0;
        obj->unk1C |= 0x80;
        if ((u32)(obj->unk3 - 9) < 2) {
            func_8002367C(obj->unk6B);
        }
        func_80029734(0, 6);
        obj->unk28 = D_80077214;
        obj->unkF = -7;
        obj->unk68 = 0;
        obj->unk8C = 0;
        obj->unk82 = 0;
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk82 += 64;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        obj->y.w += obj->unk82 * 256;
        if (func_80126810(obj)) obj->unk82 = 0;
        break;
    case 2:
        D_800A539E = 2;
        obj->unk20 = 4;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 35;
        obj->unk24 = D_801394A8[35];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_80126810(obj);
        break;
    case 3:
        if (--obj->unk20 == -1) {
            obj->unk20 = 8;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 36;
            obj->unk24 = D_801394A8[36];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            effect = func_800183E4();
            if (effect) {
                effect->unk0 = 1;
                effect->unk2 = 16;
                effect->unk3 = 0;
                dx = (obj->unk2E & 1) ? 16 : -16;
                effect->x.h.i = obj->x.h.i + dx;
                effect->y.h.i = obj->y.h.i;
                effect->z.h.i = obj->z.h.i;
                effect->unk2E = obj->unk2E & 1;
            }
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_80126810(obj);
        break;
    case 4:
        if (--obj->unk20 == -1) {
            *(u16 *)&obj->unkAC = 37;
            obj->unk24 = D_801394A8[37];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
            obj->unk20 = 14;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_80126810(obj);
        break;
    case 5:
        func_80022684(obj);
        obj->y.h.i += 3;
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        if (func_80126810(obj)) {
            {
                typedef struct { u8 pad[0xAE]; u16 contact; } State;
                s16 angle;

                angle = D_1F80027E;
                if (angle < 0) angle = -angle;
                if (angle > 8) angle = 8;
                if (D_1F80027E < 0) angle = -angle;
                obj->unk8C = -angle & 255;
                obj->unkB2 = angle;
                obj->unkB6 = (u8)((u16)-angle << 2);
                ((State *)obj)->contact = D_1F800284;
                obj->unk9C = 0;
                if ((D_1F800282 >> 5) & 8) obj->unk98 = 0;
            }
        }
        if (--obj->unk20 == -1) {
            D_800A5444 = 3;
            *(u16 *)&obj->unkAC = 35;
            obj->unk24 = D_801394A8[35];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
            obj->unk6++;
        }
        break;
    case 6:
        *(u16 *)&obj->unkAC = 35;
        obj->unk24 = D_801394A8[35];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        func_800226B0(obj);
        func_80043AB0((u8 *)obj, obj->unk40->h.i + 8, obj->y.h.i + 8, 0);
        func_80043AB0((u8 *)obj, obj->unk40->h.i - 8, obj->y.h.i + 8, 1);
        func_80126810(obj);
        break;
    case 7:
        *(u16 *)&obj->unkAC = 38;
        obj->unk24 = D_801394A8[38];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        obj->unk6++;
        break;
    case 8:
        break;
    }
}

/* Rebound from a hit, wait on the ground and return to the active state. */
void func_8012A160(Obj *obj) {
    /* Each motion step uses its own local so GCC reloads the probe offset. */
    X00Spin *spin = (X00Spin *)&obj->unkB4;

    switch (obj->unk6) {
    case 0:
        obj->unk1C |= 0x80;
        func_8001FFE8(15);
        obj->unk82 = -1024;
        obj->unk28 = D_8007722C;
        obj->unk9C = 1;
        obj->unk69 = 0;
        obj->unk8C = 0;
        obj->unk2E = (1 - obj->unk7A) & 1;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 41;
        obj->unk24 = D_801394A8[41];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        /* fall through */
    case 1:
        {
            X00Spin *step = (X00Spin *)&obj->unkB4;

            if (obj->unk28) func_80022618(obj, 1 - obj->unk2E);
            if (obj->unk9D) {
                if (obj->unk2E != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->unk2E == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = NULL;
            }
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            obj->unk69 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        {
            X00Spin *step = (X00Spin *)&obj->unkB4;

            if (obj->unk28) func_80022618(obj, 1 - obj->unk2E);
            if (obj->unk9D) {
                if (obj->unk2E != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->unk2E == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = NULL;
            }
            obj->unk82 += 64;
            obj->y.w += obj->unk82 * 256;
        }
        if (func_80126810(obj)) {
            if (!obj->unk28) {
                obj->unk8C = spin->rotation;
                obj->unk6 = 4;
                obj->unk20 = 360;
                *(u16 *)&obj->unkAC = 34;
                obj->unk24 = D_801394A8[34];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
#ifndef VERSION_JP
                func_8002E404((u8 *)obj);
#endif
                break;
            }
            obj->unk9C = 1;
            obj->unk0 = 3;
            obj->unk82 = -640;
            obj->unk8C = 0;
            obj->unk28 = D_80077214;
            obj->unk6++;
            spin->bounces = 1;
            obj->unk69 = 0;
            *(u16 *)&obj->unkAC = 33;
            obj->unk24 = D_801394A8[33];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 3:
        if (obj->unk2E) obj->unk8C = (obj->unk8C - 20) & 255;
        else obj->unk8C = (obj->unk8C + 20) & 255;
        {
            X00Spin *step = (X00Spin *)&obj->unkB4;

            if (obj->unk28) func_80022618(obj, 1 - obj->unk2E);
            if (obj->unk9D) {
                if (obj->unk2E != (obj->unk9D & 1)) obj->unk28 = NULL;
                obj->unk9D = 0;
            }
            if (obj->unk2E == 1) {
                step->dx = 16;
            } else {
                step->dx = -16;
            }
            if (func_80043AB0((u8 *)obj, obj->unk40->h.i + step->dx, obj->y.h.i, (s16)(1 - obj->unk2E))) {
                obj->unk28 = NULL;
            }
            obj->unk82 += 48;
            obj->y.w += obj->unk82 * 256;
        }
        if (obj->unk82 > 0) {
            obj->unk9C = 2;
            if (func_80126810(obj)) {
                if (!obj->unk28) {
                    obj->unk8C = spin->rotation;
                    obj->unk6 = 4;
                    obj->unk20 = 360;
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
#ifndef VERSION_JP
                    func_8002E404((u8 *)obj);
#endif
                    break;
                }
                if (spin->bounces--) {
                    /* Keep the rebound as complement plus one. */
                    obj->unk82 = ~(obj->unk82 - 128) + 1;
                    if (obj->unk82 < 0) obj->unk9C = 1;
                    obj->unk28 = D_800771FC;
                } else {
                    obj->unk8C = spin->rotation;
                    obj->unk20 = 360;
                    obj->unk6++;
                    *(u16 *)&obj->unkAC = 34;
                    obj->unk24 = D_801394A8[34];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
#ifndef VERSION_JP
                    func_8002E404((u8 *)obj);
#endif
                }
            }
        }
        break;
    case 4:
        if (--obj->unk20 == -1) {
            obj->unk6++;
            *(u16 *)&obj->unkAC = 42;
            obj->unk24 = D_801394A8[42];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 5:
        if (func_80126558(obj)) {
#ifdef VERSION_JP
            obj->unk0 = 1;
#endif
            obj->unk20 = 120;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 43;
            obj->unk24 = D_801394A8[43];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 6:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 44;
            obj->unk24 = D_801394A8[44];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    case 7:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unkF = -9;
            obj->unk1C &= 0x7F;
            obj->unk0 = 1;
            obj->unk4 = 1;
            if (obj->unk3 == 8) obj->unk5 = 3;
            else obj->unk5 = 1;
            obj->unk6 = 1;
            obj->unk7 = 2;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unk9C = 0;
        }
        obj->y.h.i += 2;
        func_80126810(obj);
        break;
    }
}

extern u8 D_80138430[], D_80138438[];

/* Land and wait near the camera, then walk or choose an action by subtype. */
void func_8012A914(Obj *obj) {
    u16 index;
    s32 inRange;
    X00Jump *saved = (X00Jump *)&obj->unkB4;
    u16 x, z;
    u8 action;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        index = D_80138430[obj->unk3];
        *(u16 *)&obj->unkAC = index;
        obj->unk24 = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        func_800226B0(obj);
        if (func_80126810(obj)) {
            obj->unk8C = saved->unk2;
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_80126558(obj);
        if (obj->unkC == 1) break;
        x = obj->unk40->h.i - D_1F80016A + 160;
        z = obj->unk44->h.i - D_1F800172 + 45;
        if (z > 90 || x > 320) {
            obj->unk20 = 0;
        } else if (obj->unk20++ > 60) {
            obj->unk6++;
        }
        break;
    case 3:
        obj->unk20 = 120;
        obj->unk6++;
        index = D_80138438[obj->unk3];
        *(u16 *)&obj->unkAC = index;
        obj->unk24 = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            if (obj->unk3) {
                action = func_80126A64(obj);
                if (action == 255) {
                    obj->unk6 = 2;
                    index = D_80138430[obj->unk3];
                    *(u16 *)&obj->unkAC = index;
                    obj->unk24 = D_801394A8[index];
                    {
                        u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                        obj->unk6C = *bounds++;
                        obj->unk6E = *bounds++;
                        obj->unk70 = *bounds++;
                        obj->unk72 = *bounds;
                        obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                    }
                } else {
                    obj->unk6 = action;
                    obj->unk7 = 0;
                    obj->unk5++;
                }
            } else {
                obj->unk20 = 120;
                obj->unk6++;
                func_80022474(obj);
                obj->unk28 = D_800771FC;
                *(u16 *)&obj->unkAC = 47;
                obj->unk24 = D_801394A8[47];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 5:
        func_80126558(obj);
        func_80022644(obj);
        if (func_80126928(obj)) obj->unk20 = 0;
        func_80126810(obj);
        if (--obj->unk20 == -1) {
            obj->unk20 = 60;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 48;
            obj->unk24 = D_801394A8[48];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 6:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90) inRange = 0;
            else if ((u16)(obj->y.h.i - D_1F80016E + 70) > 110) inRange = 0;
            else inRange = (u16)(obj->unk40->h.i - D_1F80016A + 128) <= 256;
            if (inRange) {
                obj->unk6 = 2;
                index = D_80138430[obj->unk3];
                *(u16 *)&obj->unkAC = index;
                obj->unk24 = D_801394A8[index];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            } else {
                obj->unk6++;
                *(u16 *)&obj->unkAC = 66;
                obj->unk24 = D_801394A8[66];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        }
        break;
    case 7:
        if (func_80126558(obj)) {
            obj->unk5++;
            func_80022474(obj);
            obj->unk6 = 0;
            obj->unk7 = 0;
            action = func_80126A64(obj);
            if (action != 255) obj->unk6 = action;
        }
        break;
    }
}

/* Detach after three tilt cycles and bounce twice before returning to movement. */
void func_8012ADD8(Obj *obj) {
    u16 index;
    Obj *effect;
    Obj *link;
    switch (obj->unk6) {
    case 0:
        obj->unk0 = 5;
        obj->unk28 = D_800771FC;
        obj->unk20 = 0;
        obj->unk22 = 0;
        obj->unk69 = 0;
        obj->unk6++;
        index = D_80138430[obj->unk3];
        *(u16 *)&obj->unkAC = index;
        obj->unk24 = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        link = obj->unk94;

        obj->unk40->h.i = (s16)(link->unk40->h.i - 14) - (u16)obj->unk22 * 2;
        obj->y.h.i = link->y.h.i - 23;
        obj->unk8C = -(link->unk8C >> 4) & 255;
        if (!obj->unk20) {
            if (obj->unk8C) obj->unk20 = 1;
        } else if (!obj->unk8C) {
            obj->unk20 = 0;
            if (++obj->unk22 == 3) obj->unk6++;
        }
        break;
    case 2:
        link = obj->unk94;

        obj->unk40->h.i = (s16)(link->unk40->h.i - 14) - (u16)obj->unk22 * 2;
        obj->y.h.i = link->y.h.i - 23;
        obj->unk8C = -(link->unk8C >> 4) & 255;
        if (obj->unk8C >= 4) {
            obj->unk82 = 0;
            obj->unk6++;
        }
        break;
    case 3:
        func_80022684(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        obj->unk8C += 5;
        if (obj->unk8C > 50) {
            obj->unk9C = 2;
            obj->unk8C = 192;
            obj->unk69 = 0;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 4:
        func_80022684(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        obj->unk8C += 5;
        if (obj->unk8C > 255) obj->unk8C = 256;
        if (obj->unk69 == 1 || (obj->unk69 & 8) ||
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            if (((D_1F800282 >> 5) & 15) == 15) obj->unk98 = 0;
            if (!(obj->unk69 & 8)) {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 0x10;
                    effect->unk3 = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->unk0 = 1;
            obj->unk20 = 2;
            obj->unk69 = 0;
            obj->unk9C = 0;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 29;
            obj->unk24 = D_801394A8[29];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        if (--obj->unk20 == -1) {
            obj->unk9C = 1;
            obj->unk82 = -768;
            obj->unk20 = 0;
            obj->unk69 = 0;
            obj->unk8C = 0;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 6:
        func_80022684(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) obj->unk9C = 2;
        if (obj->unk69 == 1 || (obj->unk69 & 8) ||
            func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            if (((D_1F800282 >> 5) & 15) == 15) obj->unk98 = 0;
            if (!(obj->unk69 & 8)) {
                effect = func_800183E4();
                if (effect) {
                    effect->unk0 = 1;
                    effect->unk2 = 0x10;
                    effect->unk3 = 1;
                    effect->x.h.i = obj->x.h.i;
                    effect->y.h.i = obj->y.h.i + 16;
                    effect->z.h.i = obj->z.h.i;
                }
            }
            obj->unk20 = 2;
            obj->unk69 = 0;
            obj->unk9C = 0;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 29;
            obj->unk24 = D_801394A8[29];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 7:
        if (--obj->unk20 == -1) {
            obj->unk9C = 1;
            obj->unk82 = -512;
            obj->unk20 = 0;
            obj->unk8C = 0;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 30;
            obj->unk24 = D_801394A8[30];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 8:
        func_80022684(obj);
        obj->unk82 += 64;
        if (obj->unk82 > 1280) obj->unk82 = 1280;
        obj->y.w += obj->unk82 * 256;
        if (obj->unk82 > 0) obj->unk9C = 2;
        if (!obj->unk20) {
            obj->unk8C += 2;
            if (obj->unk8C > 21) {
                obj->unk8C = 224;
                obj->unk20 = 1;
                *(u16 *)&obj->unkAC = 31;
                obj->unk24 = D_801394A8[31];
                {
                    u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                    obj->unk6C = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk70 = *bounds++;
                    obj->unk72 = *bounds;
                    obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
                }
            }
        } else {
            obj->unk8C += 4;
            if (obj->unk8C > 255) obj->unk8C = 256;
        }
        if (obj->unk69 == 1 || func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 16)) {
            if (((D_1F800282 >> 5) & 15) == 15) obj->unk98 = 0;
            effect = func_800183E4();
            if (effect) {
                effect->unk0 = 1;
                effect->unk2 = 0x10;
                effect->unk3 = 1;
                effect->x.h.i = obj->x.h.i;
                effect->y.h.i = obj->y.h.i + 16;
                effect->z.h.i = obj->z.h.i;
            }
            obj->unk20 = 20;
            obj->unk69 = 0;
            obj->unk9C = 0;
            obj->unk8C = 0;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 23;
            obj->unk24 = D_801394A8[23];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 9:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 1;
            obj->unk7 = 2;
            obj->unk69 = 0;
            obj->unk68 = 0;
        }
        break;
    }
}

/* Wait in camera range after landing, then select a timed animation sequence by depth. */
void func_8012B60C(Obj *obj) {
    X00Jump *saved = (X00Jump *)&obj->unkB4;
    u16 x, z;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 45;
        obj->unk24 = D_801394A8[45];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        func_800226B0(obj);
        if (func_80126810(obj)) {
            obj->unk8C = saved->unk2;
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_80126558(obj);
        x = obj->unk40->h.i - D_1F80016A + 160;
        z = obj->unk44->h.i - D_1F800172 + 45;
        if (x > 320) {
            obj->unk20 = 0;
        } else if (obj->unk20++ >= 60) {
            if (z < 90) {
                obj->unk6 = 3;
            } else {
                obj->unk6 = 5;
            }
        }
        break;
    case 3:
        obj->unk20 = 180;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 48;
        obj->unk24 = D_801394A8[48];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 8;
            *(u16 *)&obj->unkAC = 66;
            obj->unk24 = D_801394A8[66];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 5:
        obj->unk6++;
        *(u16 *)&obj->unkAC = 61;
        obj->unk24 = D_801394A8[61];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 6:
        if (func_80126558(obj)) {
            obj->unk20 = 180;
            obj->unk6++;
            *(u16 *)&obj->unkAC = 11;
            obj->unk24 = D_801394A8[11];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 7:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6 = 0;
            obj->unk5++;
        }
        break;
    case 8:
        if (func_80126558(obj)) {
            obj->unk6 = 0;
            obj->unk5++;
        }
        break;
    }
}


/* Wait near the camera while following the link, then play the two animations. */
void func_8012B8DC(Obj *obj) {
    Obj *link;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_800771FC;
        obj->unk20 = 0;
        obj->unk22 = 0;
        obj->unk69 = 0;
        obj->unk6++;
        *(u16 *)&obj->unkAC = D_80138430[obj->unk3];
        obj->unk24 = D_801394A8[*(u16 *)&obj->unkAC];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        link = obj->unk94;
        obj->unk40->h.i = link->unk40->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->unk8C = -(link->unk8C >> 4) & 255;
        if ((u16)(obj->unk44->h.i - D_1F800172 + 45) > 90 ||
            (u16)(obj->unk40->h.i - D_1F80016A + 64) > 128 ||
            (u16)(obj->y.h.i - D_1F80016E + 32) > 64) {
            obj->unk20 = 0;
        } else if (obj->unk20++ > 120) {
            obj->unk6++;
        }
        break;
    case 2:
        link = obj->unk94;
        obj->unk40->h.i = link->unk40->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->unk8C = -(link->unk8C >> 4) & 255;
        obj->unk6++;
        obj->unk20 = 180;
        *(u16 *)&obj->unkAC = 49;
        obj->unk24 = D_801394A8[49];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 3:
        link = obj->unk94;
        obj->unk40->h.i = link->unk40->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->unk8C = -(link->unk8C >> 4) & 255;
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk6++;
            *(u16 *)&obj->unkAC = 66;
            obj->unk24 = D_801394A8[66];
            {
                u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

                obj->unk6C = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk70 = *bounds++;
                obj->unk72 = *bounds;
                obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
            }
        }
        break;
    case 4:
        link = obj->unk94;
        obj->unk40->h.i = link->unk40->h.i;
        obj->y.h.i = link->y.h.i - 30;
        obj->unk8C = -(link->unk8C >> 4) & 255;
        if (func_80126558(obj)) {
            obj->unk6 = 0;
            obj->unk5++;
        }
        break;
    }
}

extern Frame8 *D_80139508, *D_8013950C;

/* Launch the sprite, detect landing, then wait before returning to the active state. */
void func_8012BC30(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        /* Scalar stores keep the speed and timer writes before the frame lookup. */
        *(u32 *)((u8 *)obj + 0x28) = (u32)D_80077214;
        *(s16 *)((u8 *)obj + 0x82) = -512;
        obj->unk69 = 0;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 24;
        obj->unk24 = D_80139508;
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        obj->unk82 += 48;
        obj->y.w += obj->unk82 << 8;
        if (obj->unk82 > 0) obj->unk6++;
        break;
    case 2:
        func_80126558(obj);
        obj->unk82 += 48;
        if (obj->unk82 > 2048) obj->unk82 = 2048;
        obj->y.w += obj->unk82 << 8;
        if (func_80126810(obj)) obj->unk6++;
        break;
    case 3:
        obj->unk0 = 1;
        *(s16 *)((u8 *)obj + 0x20) = 60;
        obj->unk6++;
        *(u16 *)&obj->unkAC = 25;
        obj->unk24 = D_8013950C;
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 4:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 1;
            obj->unk7 = 2;
            obj->unk69 = 0;
            obj->unk68 = 0;
        }
        break;
    }
}

/* Land and wait within the camera limits before resuming the movement sequence. */
void func_8012BE28(Obj *obj) {
    u16 index;
    /* Keep the horizontal offset in v1 through the depth calculation. */
    register u16 x asm("v1");
    u16 z, check;
    Fix32 *depth;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_80077214;
        obj->unk69 = 0;
        obj->unk6++;
        index = D_80138430[obj->unk3];
        *(u16 *)&obj->unkAC = index;
        obj->unk24 = D_801394A8[index];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        func_800226B0(obj);
        if (func_80126810(obj)) {
            obj->unk20 = 0;
            obj->unk6++;
        }
        break;
    case 2:
        func_80126558(obj);
        /* Group the reads to preserve coordinate load order. */
        do {
            x = obj->unk40->h.i;
        } while (0);
        do {
            x = x - D_1F80016A;
            depth = obj->unk44;
        } while (0);
        z = depth->h.i - D_1F800172 + 45;
        check = x + 96;
        if (z > 90 || check > 192) {
            obj->unk20 = 0;
        } else if (obj->unk20++ >= 70) {
            obj->unk20 = 10;
            obj->unk6++;
        }
        break;
    case 3:
        func_80126558(obj);
        if (--obj->unk20 == -1) {
            obj->unk5 = 1;
            obj->unk6 = 1;
            obj->unk7 = 2;
            obj->unk69 = 0;
            obj->unk68 = 0;
        }
        break;
    }
}

extern void (*D_8013843C[])(Obj *);

/* Dispatch subtype and movement handlers, shake on request and spawn the next object. */
void func_8012C03C(Obj *obj) {
    u8 *saved = (u8 *)&obj->unkB4;
    Obj *next;
    s32 jitter;
    s16 base;
    s32 x;
    s32 px, py, pz;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            obj->unk6C = 10;
            obj->unk6E = 20;
            obj->unk70 = 16;
            obj->unk72 = 32;
            obj->unk2E &= 1;
            if (obj->unk2E) obj->unkB8 = -16;
            else obj->unkB8 = 16;
            obj->unk3C = D_1F8002D0;
            obj->unk1E = 1;
            obj->unkA = 2;
            obj->unkD = 0;
            obj->unk69 = 0;
            obj->unk68 = 0;
            obj->unkF = -9;
            saved[1] = 0;
            obj->unk8C = 0;
            obj->unk98 = 3;
            obj->unk24 = NULL;
            obj->unk5++;
            break;
        case 1:
            if (func_80022F6C(obj)) {
                obj->unk5 = 0;
                obj->unk4++;
            }
            break;
        }
        break;
    case 1:
        if (obj->unk5 == 1 && D_8009BCAA) {
            func_80022E44(obj);
            break;
        }
        func_80022E44(obj);
        if (!obj->unk9E) {
            switch (obj->unk5) {
            case 0:
                if (obj->unk6 && D_8009BCAA) {
                    func_80022E44(obj);
                    break;
                }
                if (!obj->unk98) {
                    obj->unk0 = 2;
                    obj->unk4 = 2;
                    obj->unk5 = 2;
                    obj->unk6 = 0;
                    break;
                }
                if (obj->unk1) D_8013843C[obj->unk3](obj);
                break;
            case 1:
                if (!obj->unk1) break;
                switch (obj->unk6) {
                case 0: func_801292F8(obj); break;
                case 1: func_80128EF4(obj); break;
                case 2: func_80128840(obj); break;
                case 3: func_801282F0(obj); break;
                case 4: func_80127BFC(obj); break;
                case 5: func_801274D4(obj); break;
                case 6: func_801271F4(obj); break;
                case 7: func_80126B64(obj); break;
                case 8:
                case 9:
                    break;
                }
                if (!obj->unk98) {
                    obj->unk0 = 2;
                    obj->unk4 = 2;
                    obj->unk5 = 2;
                    obj->unk6 = 0;
                }
                break;
            }
        } else if (!obj->pad9F[0]) {
            obj->unkD2 = obj->unk40->h.i;
            obj->pad9F[0] = 15;
        } else {
            jitter = func_80022570() & 3;
            base = obj->unkD2;
            base -= 2;
            obj->unk40->h.i = base + jitter;
            if (--obj->pad9F[0] == 0) {
                obj->unk9E = 0;
                obj->unk40->h.i = obj->unkD2;
            }
        }
        obj->unk9D = 0;
        break;
    case 2:
        switch (obj->unk5) {
        case 0:
            if (D_8009BCAA) {
                func_80022E44(obj);
                break;
            }
            func_8012A160(obj);
            func_80022E44(obj);
            if (!obj->unk98) {
                obj->unk0 = 2;
                obj->unk4 = 2;
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
            break;
        case 1:
            func_80129B64(obj);
            func_80022E44(obj);
            break;
        case 2:
            func_801299E8(obj);
            if (!func_80022E44(obj)) obj->unk4 = 3;
            break;
        case 3:
            func_80022E44(obj);
            switch (obj->unk6) {
            case 0:
                /* Keep coordinate reads after the event flag stores. */
                do {
                    D_8009BCA7 = 1;
                    D_8009BCAA = 1;
                    D_800A38BB = 3;
                    D_800A38D0 = 0;
                } while (0);
                px = obj->x.h.i;
                py = obj->y.h.i;
                pz = obj->z.h.i;
                x = obj->unk40->w;
                D_1F800190 = obj->y.w;
                D_1F80018C = x;
                func_800322A4(1, px, py, pz);
                func_800322A4(1, obj->x.h.i, obj->y.h.i, obj->z.h.i);
                next = func_80018354();
                if (next) {
                    next->unk0 = 1;
                    next->unk2 = 0x2B;
                    next->unk6B = obj->unk6B;
                    next->unk1D = obj->unk1D;
                    next->x.h.i = obj->x.h.i;
                    next->y.h.i = obj->y.h.i;
                    next->z.h.i = obj->z.h.i;
                }
                obj->unk20 = 10;
                obj->unk6++;
                /* fall through */
            case 1:
                func_80022A50(obj);
                if (--obj->unk20 == -1) obj->unk4 = 3;
                break;
            }
            break;
        }
        break;
    case 3:
        if (obj->unk3 == 5) (*(u16 *)obj->unk94)--;
        func_8001872C(obj);
        break;
    }
}

extern Frame8 *D_80139F00[];

/* Fall onto the ground, cycle through random movements and update event flags on completion. */
void func_8012C5D8(Obj *obj) {
    s16 dx;

    switch (obj->unk4) {
    case 0:
        /* Scalar stores keep all four bounds before the scratchpad load. */
        *(s16 *)((u8 *)obj + 0x6C) = 8;
        *(s16 *)((u8 *)obj + 0x6E) = 16;
        *(s16 *)((u8 *)obj + 0x70) = 8;
        *(s16 *)((u8 *)obj + 0x72) = 16;
        obj->unk3C = D_1F8002D0;
        obj->unk1E = 1;
        obj->unkD = 0;
        obj->unkA = 0;
        obj->unk69 = 0;
        obj->unk68 = 0;
        obj->unkF = 2;
        obj->unk8C = 0;
        obj->unk4++;
        *(u16 *)&obj->unkAC = 0;
        obj->unk24 = D_80139F00[0];
        func_800229FC(obj);
        break;
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            obj->unk20 = 30;
            obj->unk82 = -1024;
            break;
        case 1:
            D_1F80018C = obj->unk40->w;
            D_1F800190 = obj->y.w;
            if (!obj->unk20) {
                obj->y.w += obj->unk82 * 256;
                obj->unk82 += 32;
                if (obj->unk82 > 1024) obj->unk82 = 1024;
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                    obj->unk6 = 3;
                    obj->unk28 = D_80077244;
                    obj->unk20 = 30;
                    obj->unk5++;
                    D_800A38BB = 6;
                }
            } else {
                obj->unk20--;
            }
            break;
        case 2:
            if (D_8009BCA7) break;
            switch (obj->unk6) {
            case 0:
                switch (func_80022570() & 3) {
                case 0:
                    obj->unk6 = 2;
                    obj->unk28 = D_80077244;
                    obj->unk20 = 120;
                    *(u16 *)&obj->unkAC = 1;
                    obj->unk24 = D_80139F00[1];
                    func_800229FC(obj);
                    func_80022474(obj);
                    break;
                case 1:
                    obj->unk6 = 1;
                    obj->unk28 = D_800771FC;
                    obj->unk20 = 100;
                    *(u16 *)&obj->unkAC = 1;
                    obj->unk24 = D_80139F00[1];
                    func_800229FC(obj);
                    break;
                case 2:
                    obj->unk6 = 2;
                    obj->unk28 = D_80077214;
                    obj->unk20 = 50;
                    *(u16 *)&obj->unkAC = 1;
                    obj->unk24 = D_80139F00[1];
                    func_800229FC(obj);
                    obj->unk2E = func_80022570() & 1;
                    break;
                case 3:
                    obj->unk6 = 3;
                    obj->unk28 = D_80077244;
                    obj->unk20 = 150;
                    *(u16 *)&obj->unkAC = 2;
                    obj->unk24 = D_80139F00[2];
                    func_800229FC(obj);
                    break;
                }
                break;
            case 2:
                func_80022A50(obj);
                if (obj->unk20 == 1) {
                    obj->unk6 = 1;
                    obj->unk28 = D_800771FC;
                    obj->unk20 = 40;
                }
                /* fall through */
            case 1:
                func_80022A50(obj);
                func_80022644(obj);
                dx = obj->x.h.i - 83;
                if ((u16)dx > 1037) {
                    if (dx < 0) obj->unk2E = 0;
                    else obj->unk2E = 1;
                } else {
                    dx = obj->x.h.i - D_1F800176;
                    if ((u16)dx > 320) {
                        if (dx < 0) obj->unk2E = 0;
                        else obj->unk2E = 1;
                    }
                }
                goto ground;
            case 3:
                func_80022A50(obj);
                func_800226B0(obj);
            ground:
                if (func_800436CC((u8 *)obj, obj->unk40->h.i, obj->y.h.i + 8)) {
                    obj->unk8C = (-D_1F80027E * 4) & 255;
                }
                if (--obj->unk20 == -1) obj->unk6 = 0;
                break;
            }
            break;
        }
        break;
    case 2:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            obj->unk5++;
            *(u16 *)&obj->unkAC = 0;
            obj->unk24 = D_80139F00[0];
            func_800229FC(obj);
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            func_8001E220(0xA7, 0, 1);
            func_80029788(35, 1, 1);
            func_8002367C(obj->unk6B);
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern Frame8 *D_8013955C[];

/* Follow the linked object's position and counter its rotation. */
void func_8012CB40(Obj *obj) {
    Obj *parent;

    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_800771FC;
        obj->unk69 = 0;
        *(u16 *)&obj->unkAC = 45;
        obj->unk6++;
        obj->unk24 = D_8013955C[0];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        parent = obj->unk94;
        obj->unk40->h.i = parent->unk40->h.i;
        obj->y.h.i = parent->y.h.i - 23;
        obj->unk8C = -(parent->unk8C >> 4) & 255;
        break;
    }
}

extern Frame8 *D_80139590[];

/* Start the animation and update its ground tilt. */
void func_8012CC5C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk69 = 1;
        obj->unk28 = D_800771FC;
        *(u16 *)&obj->unkAC = 58;
        obj->unk6++;
        obj->unk24 = D_80139590[0];
        {
            u8 *bounds = D_8013831C[((Frame8 *)obj->unk24)->unk2];

            obj->unk6C = *bounds++;
            obj->unk6E = *bounds++;
            obj->unk70 = *bounds++;
            obj->unk72 = *bounds;
            obj->unk2C = ((Frame8 *)obj->unk24)->unk6 & 0x3FFF;
        }
        break;
    case 1:
        func_80126558(obj);
        func_80126810(obj);
        break;
    }
}

extern void *D_8013A5B4;
extern u8 D_80138468[];

/* Choose a delay, a short walk around the saved X coordinate or a jump. */
void func_8012CD40(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk28 = D_800771FC;
        obj->unk2E = func_80022570() & 1;
        obj->unk24 = D_8013A5B4;
        func_800229FC(obj);
        switch (D_80138468[func_80022570() & 15]) {
        case 0:
            *(u16 *)&obj->unkAC = 0;
            obj->unk20 = 60;
            obj->unk6 = 1;
            break;
        case 1:
            *(u16 *)&obj->unkAC = 1;
            obj->unk20 = 90;
            obj->unk6 = 2;
            break;
        case 2:
            *(u16 *)&obj->unkAC = 2;
            obj->unk7E = -512;
            obj->unk20 = 0;
            obj->unk6 = 4;
            break;
        }
        break;
    case 1:
        if (--obj->unk20 == 0) {
            obj->unk6++;
        }
        func_80022A50(obj);
        break;
    case 2:
        obj->unk24 = D_8013A5B4;
        func_800229FC(obj);
        obj->unk20 = 96;
        obj->unk6++;
        /* fall through */
    case 3:
        func_80022A50(obj);
        func_80022644(obj);
        if (obj->unk40->h.i > obj->unk80 + 8) {
            obj->unk40->h.i = obj->unk80 + 8;
        }
        if (obj->unk40->h.i < obj->unk80 - 8) {
            obj->unk40->h.i = obj->unk80 - 8;
        }
        func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)((u16)obj->y.h.i + 16 - (u16)(obj->unkC * 16)));
        if (!(D_1F8001F8 & 15) && !(func_80022570() & 3)) {
            func_80020058(0x3A, 0);
        }
        if (--obj->unk20 == 0) {
            obj->unk6 = 0;
        }
        break;
    case 4:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk6 = 5;
        }
        break;
    case 5:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)((u16)obj->y.h.i + 16 - (u16)(obj->unkC * 16)))) {
            obj->unk6 = 0;
        }
        break;
    case 6:
        obj->unkF = -7;
        func_80022A50(obj);
        break;
    }
}

/* Initialize the vertical motion, then advance it until the collision check succeeds. */
void func_8012D040(Obj *obj) {
    s16 x;
    u16 random;
    u8 kind;
    void *animation;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 2;
        obj->unk28 = D_800771FC;
        random = func_80022570();
        animation = D_8013A5B4;
        kind = obj->unkC;
        obj->unk2E = random & 1;
        *(u16 *)&obj->unkAC = 0;
        obj->unk24 = animation;
        if (kind == 0) {
            obj->unk7E = -1024;
        } else {
            obj->unk7E = 128;
        }
        x = obj->unk40->h.i;
        obj->unk82 = obj->y.h.i;
        obj->unk80 = x;
        func_800229FC(obj);
        obj->unk6 = 1;
        break;
    case 1:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 32;
        if (obj->unk7E > 0) {
            obj->unk6 = 2;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 256;
        obj->unk7E += 32;
        if (func_800436CC((u8 *)obj, obj->unk40->h.i, (s16)((u16)obj->y.h.i + 16 - (u16)(obj->unkC * 16)))) {
            if (obj->unk7A == 0) {
                obj->unk0 = 1;
            }
            obj->unk5 = 1;
            obj->unk6 = 0;
            obj->unk69 = 0;
        }
        break;
    }
}

/* Dispatch the update for substates 0 and 1. */
void func_8012D1D0(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        func_8012D040(obj);
        break;
    case 1:
        func_8012CD40(obj);
        break;
    }
}

/* Initialize the sprite and dispatch movement, animation and removal. */
void func_8012D220(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 6;
        obj->unk72 = 12;
        obj->unk1E = 11;
        obj->unk3C = D_1F8002D4[0];
        obj->unkA = 0;
        obj->unkD = 0;
        obj->unk69 = 0;
        obj->unk68 = 0;
        obj->unk24 = D_8013A5B4;
        obj->unkF = -9;
        func_800229FC(obj);
        if (func_80022F6C(obj)) obj->unk4++;
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk1) {
            switch (obj->unk5) {
            case 0:
                func_8012D040(obj);
                break;
            case 1:
                func_8012CD40(obj);
                break;
            }
        }
        break;
    case 2:
        func_80022E44(obj);
        if (!obj->unk1) break;
        switch (obj->unk5) {
        case 0:
            obj->unk5 = 1;
            break;
        case 1:
            func_80022A50(obj);
            break;
        case 2:
            func_80029788(0, 1, 1);
            func_8002367C(obj->unk6B);
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Spawn a randomly facing object one priority below the player. */
void func_8012D3FC(s16 x, s16 y, s16 z) {
    Obj *obj = func_80018354();

    if (obj != NULL) {
        obj->unk0 = 2;
        obj->unk6C = 6;
        obj->unk6E = 12;
        obj->unk70 = 6;
        obj->unk72 = 12;
        obj->unk2 = 3;
        obj->unk2E = func_80022570() & 1;
        obj->x.w = x << 16;
        obj->y.w = y << 16;
        obj->z.w = z << 16;
        obj->unk1E = 11;
        obj->unkC = 1;
        obj->unkD = 0;
        obj->unk69 = 0;
        obj->unk7A = 1;
        obj->unkF = D_800A5398.unkF - 1;
        obj->unk3C = D_1F8002D4[0];
        obj->unk24 = D_8013A5B4;
        obj->unkA = 2;
        func_800229FC(obj);
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
    }
}

typedef struct {
    Fix32 x, y, z;
} X00Position;

extern void *D_8013A44C;

/* Spawn type 3 at the original position or type 2 at the player position, then release. */
void func_8012D504(Obj *obj) {
    Obj *child;

    switch (obj->unk4) {
    case 0:
        switch (obj->unk5) {
        case 0:
            /* Keep the initialization stores before the subtype flag check. */
            do {
                obj->unk6C = 20;
                obj->unk6E = 40;
                obj->unk70 = 24;
                obj->unk72 = 48;
                obj->unk3C = D_1F8002D4[0];
                obj->unk1E = 10;
                obj->unkD = 0;
                obj->unkA = 0;
                obj->unk69 = 0;
                obj->unk68 = 0;
                obj->unkF = 0;
                obj->unk5++;
            } while (0);
            if ((D_8009C616 >> obj->unk3) & 1) {
                child = func_80018354();
                if (child) {
                    child->unk0 = 1;
                    child->unk2 = 3;
                    child->unk3 = obj->unk3;
                    child->unkC = obj->unkC;
                    *(X00Position *)&child->x = *(X00Position *)&obj->x;
                    child->unk6B = obj->unk6B;
                    child->unk1D = obj->unk1D;
                    child->unk7A = 0;
                }
                obj->unk4 = 3;
            }
            break;
        case 1:
            if (func_80022F6C(obj)) {
                obj->unk5 = 0;
                obj->unk6 = 0;
                obj->unk7 = 0;
                obj->unk4++;
            }
            break;
        }
        break;
    case 1:
        func_80022E44(obj);
        if (!obj->unk1 || obj->unk5) {
            break;
        }
        if (!obj->unk6) {
            obj->unk69 = 0;
            obj->unk24 = D_8013A44C;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 2:
        func_80022E44(obj);
        if (!obj->unk1) {
            break;
        }
        switch (obj->unk5) {
        case 0:
            obj->unk24 = D_8013A44C;
            func_800229FC(obj);
            obj->unk5 = 1;
            break;
        case 1:
            break;
        case 2:
            child = func_80018248();
            if (child) {
                child->unk0 = 1;
                child->unk2 = 2;
                child->unk2E = (obj->unk2E & 1) | 2;
                *(X00Position *)&child->x = *(X00Position *)&D_800A5398.x;
                child->unk3 = obj->unk3;
                child->unkC = obj->unkC;
                child->unk6B = obj->unk6B;
                child->unk1D = obj->unk1D;
            }
            obj->unk4 = 3;
            break;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Alternate between checking the player and the four object slots for contact. */
void func_8012D808(Obj *obj) {
    s32 contact;
    Obj *other, *player;

    switch (obj->unk4) {
    case 0:
        obj->unk6C = 25;
        obj->unk6E = 50;
        obj->unk70 = 25;
        obj->unk72 = 50;
        obj->unk4++;
        break;
    case 1:
        player = &D_800A5398;
        switch (obj->unk5) {
        case 0:
            if (!func_80022F6C(obj)) {
                break;
            }
            if ((D_1F8001F8 + D_1F800198) & 1) {
                if (obj->unk3 && (u16)(player->z.h.i - obj->z.h.i + 45) > 90) {
                    contact = 0;
                } else if ((u16)(player->x.h.i - obj->x.h.i + (player->unk6C + obj->unk6C)) >
                    player->unk6E + obj->unk6E) {
                    contact = 0;
                } else if ((u16)(player->y.h.i - obj->y.h.i + (obj->unk70 + player->unk70)) >
                    obj->unk72 + player->unk72) {
                    contact = 0;
                } else {
                    obj->unk68 = 1;
                    contact = 1;
                }
                if (contact) {
                    func_80119D80(player->x.h.i, player->y.h.i - 16, player->z.h.i);
                    func_80020058(0x39, 10);
                    if (obj->unk3 == 0) {
                        func_800238B0(22, 340, -190, 0);
                        func_800238B0(22, 380, -190, 0);
                    } else {
                        func_800238B0(22, 850, -150, 90);
                    }
                    obj->unk20 = 120;
                    obj->unk5++;
                }
            } else {
                other = (Obj *)D_800B07D8;
                for (D_1F80019C = 0; D_1F80019C < 4; D_1F80019C++) {
                    if (other->unk0 == 1) {
                        if (obj->unk3 && (u16)(other->z.h.i - obj->z.h.i + 45) > 90) {
                            contact = 0;
                        } else if ((u16)(other->x.h.i - obj->x.h.i + (other->unk6C + obj->unk6C)) >
                            other->unk6E + obj->unk6E) {
                            contact = 0;
                        } else if ((u16)(other->y.h.i - obj->y.h.i + (obj->unk70 + other->unk70)) >
                            obj->unk72 + other->unk72) {
                            contact = 0;
                        } else {
                            obj->unk68 = 1;
                            contact = 1;
                        }
                        if (contact) {
                            func_80119D80(other->x.h.i, other->y.h.i, other->z.h.i);
                            func_80020058(0x39, 10);
                            if (obj->unk3 == 0) {
                                func_800238B0(22, 340, -190, 0);
                                func_800238B0(22, 380, -190, 0);
                            } else {
                                func_800238B0(22, 850, -150, 90);
                            }
                            obj->unk20 = 120;
                            obj->unk5++;
                            break;
                        }
                    }
                    other = (Obj *)((u8 *)other + sizeof(D_800B07D8[0]));
                }
            }
            break;
        case 1:
            if (--obj->unk20 == -1) {
                obj->unk5 = 0;
            }
            break;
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

extern s16 D_80138478[], D_80138480[][3];
extern void *D_80138498[][3];
extern s16 *D_80138528[];

/* Advance on contact, notify a lagging child and scatter effects before removal. */
void func_8012DC08(Obj *obj) {
    Fix32 pos[3];
    Obj *child;
    s32 dx, dy;

    switch (obj->unk4) {
    case 0:
        obj->unk1E = 10;
        obj->unkD = 0;
        obj->unkB4 = 0;
        obj->unkB6 = 0;
        obj->unkB8 = 0;
        obj->unk24 = D_80138498[obj->unk3][obj->unkB4];
        obj->unk3C = D_1F8002D4[0];
        obj->unk2E = 1;
        obj->unkA = 0;
        obj->unkF = -12;
        switch (obj->unk3) {
        case 0:
        case 2:
        case 3:
            {
                /* Reuse v0 for the first value so the cursor stays in v1. */
                register s16 *base asm("v0") = D_80138528[obj->unk3];
                s16 *bounds;
                register s16 first asm("v0");

                bounds = base + obj->unkB4 * 4;

                first = *bounds++;
                obj->unk6C = first;
                obj->unk70 = *bounds++;
                obj->unk6E = *bounds++;
                obj->unk72 = *bounds;
            }
            break;
        case 1:
            obj->unk0 = 2;
            obj->unk6C = 0;
            obj->unk6E = 0;
            obj->unk70 = 0;
            obj->unk72 = 0;
            break;
        }
        obj->unk20 = 0;
        obj->unk4++;
        func_800229FC(obj);
        break;
    case 1:
        if (!func_80022E44(obj)) {
            break;
        }
        if (obj->unk68) {
            if (obj->unk68 == 1) {
                if (++obj->unkB4 >= D_80138478[obj->unk3]) {
                    obj->unkA = 0xFF;
                }
                child = obj->unk94;
                if (child && obj->unkB4 - child->unkB4 >= 2) {
                    child->unk68 = 1;
                }
                if (obj->unk3 == 0 && obj->unkB4 == 2) {
                    pos[0].h.i = obj->unk40->h.i - 40;
                    pos[1].h.i = obj->y.h.i - 24;
                    pos[2].h.i = 0;
                    func_80041820(0, 0, (s32)pos, -256, -256);
                }
                obj->unk24 = D_80138498[obj->unk3][obj->unkB4];
                func_80022A24(obj, 0);
                {
                    /* Reuse v0 for the first value so the cursor stays in v1. */
                    register s16 *base asm("v0") = D_80138528[obj->unk3];
                    s16 *bounds;
                    register s16 first asm("v0");

                    bounds = base + obj->unkB4 * 4;

                    first = *bounds++;
                    obj->unk6C = first;
                    obj->unk70 = *bounds++;
                    obj->unk6E = *bounds++;
                    obj->unk72 = *bounds;
                }
                obj->unkB6 = (func_80022570() & 1) + 3;
                obj->unkB8 = (func_80022570() & 7) + 5;
                obj->unk20 = 30;
            }
            obj->unk68 = 0;
        }
        if (*(u16 *)&obj->unkB8 && --obj->unkB6 == 0) {
            dx = (func_80022570() & 31) + D_80138480[obj->unk3][obj->unkB4];
            dy = func_80022570() & 63;
            func_801188D4((s32)obj, (s16)(obj->x.h.i - dx), (s16)(obj->y.h.i - dy), obj->z.h.i);
            if ((obj->unkB8 & 3) == 0) {
                func_8001FFE8(0x33);
            }
            obj->unkB6 = (func_80022570() & 1) + 1;
            obj->unkB8--;
        }
        if (obj->unk20 && --obj->unk20 == 0) {
            if (obj->unkB4 >= D_80138478[obj->unk3]) {
                func_8002367C(obj->unk6B);
                obj->unk4++;
            } else {
                obj->unk0 = 1;
            }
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
