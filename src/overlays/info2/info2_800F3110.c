#include "common.h"
#include "agentS_obj.h"
extern SAnimSet D_800FDBD8[];
extern SAnimSet D_800FDD84[];
extern SAnimSet D_800FDEC0[];
extern SAnimSet D_800FDEFC[];
extern SAnimSet D_800FDF6C[];
extern u8 D_8009C310;
extern SAnimSet D_800FDFFC[];
typedef struct { u16 unk0; u16 pad[5]; } SU16x12;
typedef struct { s16 unk0; s16 pad[5]; } SS16x12;
extern SU16x12 D_800FDBD4[];
extern SS16x12 D_800FDBD6[];
typedef struct SAnimSet32 {
    void *anims;
    u8 pad4[0x1C];
} SAnimSet32;
typedef struct STypeAttr {
    u16 unk1E;
    s16 pad2;
    s16 idx;
    s16 pad6;
    void **anims;
} STypeAttr;
extern void (*D_8007C5D4[])(Obj *obj);
extern void *D_80010814;
extern void *D_80010818, *D_8001081C, *D_80010820, *D_80010824, *D_80010828,
    *D_8001082C, *D_80010830, *D_80010834, *D_80010838, *D_8001083C,
    *D_80010840, *D_80010844, *D_80010848, *D_8001084C;
s32 rand(void);
extern void *D_80010850[];
extern void *D_8001086C[];
extern void *D_80010860[];
void func_800E91CC(Obj *obj);
extern u8 D_8009BCDD;
void func_800227A4(Obj *obj, s32 angle, s32 speed);
void func_800288C4(void);
void func_800EA1F0(Obj *obj);
extern u16 D_1F8001FE;
extern u8 D_8009EB58[];
extern u16 D_800FDCB8[][6];
extern u8 *D_800FDCB0; 
extern u16 *D_1F800390;
extern u8 *D_1F800394;
extern u16 LoadClut(void *clut, s32 x, s32 y);
extern void func_800EBE5C(s32 layer, u8 *buf);
extern u8 *D_800FDCB4;
extern u8 D_1F8001A5, D_800A5401;
extern s16 *D_800A53BC;
extern s16 D_800FDBDC[][4];
extern Obj **D_1F80021C;
extern s16 D_1F800246;
extern s16 D_800FDCF4[][4], D_800FDD44[];
extern void *D_80106448[];
extern SAnimSet32 D_80106458[];
extern s16 D_800FDD54[][4], D_800FDD56[][4];
extern s16 D_800FDD58[][4];
extern void *D_800122FC[];
extern SBoxAttr D_800FDD7C[];
extern STypeAttr D_800FDDC4[];
extern STypeAttr D_800FDDD0[];
void func_800EFB10(Obj *obj);
extern STypeAttr D_800FDE04[];
void func_800EFE84(Obj *obj);
extern STypeAttr D_800FDE34[];
extern SBoxAttr D_800FDE58[];
extern volatile u8 D_8009C269;
extern u16 D_800FDE70;
extern s16 D_800FDE74;
extern void **D_800FDE78;
extern u8 D_8009C311;
extern SBoxAttr D_800FDEB8[];
extern u8 D_8009C149;
extern u8 D_8009C14A;
extern u8 D_8009C312;
extern SBoxAttr D_800FDEF4[];
extern u8 D_8009C16F;

/* Source file of the info2 overlay whose rodata starts at 0x800E79E4 (jtbl_800E79E4).
 * The text boundary is provisional: the file starts after func_800F2A6C, at or
 * before func_800F3110. */

extern u8 D_8009C30D;
s16 func_800F2F80(Obj *obj);

/* Probably: spawn the helper object for variant unkBA (kind 2 or 5, n
   chosen by progress flags and the stage choice D_8009C30D); as
   func_800F4FE0. Returns the number spawned. */
s16 func_800F3110(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->unkBA) {
    case 0:
        obj->unk90 = func_800307AC(2, 10, &pos);
        count++;
        break;
    case 1:
        obj->unk90 = func_800307AC(2, 7, &pos);
        count++;
        break;
    case 2:
        {
            /* Read the flag into a2 before copying the position. */
            register s32 flag asm("a2") = D_8009C16D;
            SPos pos2;

            /* Keep the address calculation with each call. */
            do {
                pos2 = *(SPos *)&obj->x;
            } while (0);
            if (flag != 0) {
                if (flag == 0xFF) {
                    obj->unk90 = func_800307AC(2, 0xA, &pos2);
                } else if (D_8009C16E != 0) {
                    if (D_8009C16F == 0) {
                        obj->unk90 = func_800307AC(2, 6, &pos2);
                        obj->unk6 = 2;
                        *(s16 *)((u8 *)obj + 0xAC) = 0x63;
                    } else {
                        obj->unk90 = func_800307AC(2, 9, &pos2);
                    }
                } else {
                    obj->unk90 = func_800307AC(2, 5, &pos2);
                }
            } else {
                obj->unk90 = func_800307AC(2, 5, &pos2);
            }
        }
        count = 1;
        break;
    case 3:
        count = func_800F2F80(obj);
        break;
    case 4:
        break;
    case 5:
        obj->unk90 = func_800307AC(5, 0, &pos);
        count++;
        break;
    case 6:
        obj->unk90 = func_800307AC(5, D_8009C30D == 2 ? 0xF : 1, &pos);
        count++;
        break;
    case 7:
        switch (D_8009C30D) {
        case 0:
            obj->unk90 = func_800307AC(5, 2, &pos);
            break;
        case 1:
            obj->unk90 = func_800307AC(5, 11, &pos);
            break;
        case 2:
            obj->unk90 = func_800307AC(5, 16, &pos);
            break;
        }
        count++;
        break;
    case 8:
        obj->unk90 = func_800307AC(5, 3, &pos);
        count++;
        break;
    case 9:
        switch (D_8009C30D) {
        case 0:
            obj->unk90 = func_800307AC(5, 4, &pos);
            break;
        case 1:
            obj->unk90 = func_800307AC(5, 12, &pos);
            break;
        case 2:
            obj->unk90 = func_800307AC(5, 17, &pos);
            break;
        }
        count++;
        break;
    case 10:
        obj->unk90 = func_800307AC(5, 5, &pos);
        count++;
        break;
    case 11:
        obj->unk90 = func_800307AC(5, 6, &pos);
        count++;
        break;
    case 12:
        obj->unk90 = func_800307AC(5, D_8009C30D == 2 ? 0x12 : 7, &pos);
        count++;
        break;
    case 13:
        switch (D_8009C30D) {
        case 0:
            obj->unk90 = func_800307AC(5, 8, &pos);
            break;
        case 1:
            obj->unk90 = func_800307AC(5, 13, &pos);
            break;
        case 2:
            obj->unk90 = func_800307AC(5, 19, &pos);
            break;
        }
        count++;
        break;
    case 14:
        obj->unk90 = func_800307AC(5, 9, &pos);
        count++;
        break;
    case 15:
        obj->unk90 = func_800307AC(5, D_8009C30D != 0 ? 0xE : 0xA, &pos);
        count++;
        break;
    }
    return count;
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800F343C(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        s16 i = obj->unk2E;
        obj->unk24 = D_800FDF6C[obj->unk3].anims[i];
        func_80022A24(obj, 0);
        obj->unkD2 = i;
        obj->unk6++;
    }
    case 1:
        func_80022A50(obj);
        break;
    }
}

/* Move vertically and reverse direction on leaving the movement bounds. */
void func_800F34DC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        {
            s16 anim = obj->unk2E + 4;

            obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7E = -obj->unk7E;
            {
                s16 anim = obj->unk2E + 4;

                obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void func_800F36D4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E &= 0xE;
        obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        {
            s16 anim = obj->unk2E + 4;

            obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            {
                s16 anim = obj->unk2E + 4;

                obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move diagonally with matching X and Y signs. */
void func_800F38C8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = obj->unk2E & 2 ? 128 : -128;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        {
            s16 anim = obj->unk2E + 4;

            obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            {
                s16 anim = obj->unk2E + 4;

                obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move diagonally with opposite X and Y signs. */
void func_800F3AFC(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        {
            s16 anim = obj->unk2E + 4;

            obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            {
                s16 anim = obj->unk2E + 4;

                obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Return immediately. */
void func_800F3D2C(void) {
}

/* Return immediately. */
void func_800F3D34(void) {
}

/* Talk sequence, as info3 func_800ECAF4 without the position copy:
   take player control and start the facing animation, spawn the helper
   (func_800F3110), wait for it to close, play the follow-up cue, then
   restore player control and facing. */
void func_800F3D3C(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u16 *playerFlags = &D_800A53C6;
        s16 anim;

        D_800A539C = 1;
        D_800A539D = 2;
        D_800A539E = 0;
        D_800A5444 = 3;
        *playerFlags |= 8;
        obj->unkB0 = obj->unk2E;
        anim = obj->unk69 + 7;
        obj->unk2E = obj->unk69 - 1;
        obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
        func_80022A24(obj, 0);
        obj->unkD2 = anim;
        obj->unk68 = 2;
        obj->unk6++;
        if (func_800F3110(obj) == 0) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            goto finish;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (D_8009C10C[*(s16 *)((u8 *)obj + 0xAC)] == 0) {
                func_8001E220(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
                obj->unk20 = 200;
            } else {
                obj->unk20 = 2;
            }
            obj->unk6++;
        }
        break;
    case 3:
        if (--obj->unk20 <= 0) {
        finish:
            D_8009BCAA = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk68 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            /* The pointer read stays after the player flag stores. */
            obj->unk2E = *(u16 *)((u8 *)obj + 0xB0);
        }
        break;
    }
}

/* Moving platform task: mode 0 = animate (unkB8 0) or move along the path
   unkB8 selects, until the map cell contact sets mode 1 (func_800F3D3C);
   mode 2 = animate. Bright (0x80) only for the selected character. */
void func_800F3F70(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch ((u16)obj->unkB8) {
        case 0:
            switch (obj->unk6) {
            case 0: {
                s16 anim = obj->unk2E;

                obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
                obj->unk6++;
            }
                /* fall through */
            case 1:
                func_80022A50(obj);
                break;
            }
            break;
        case 1:
            func_800F34DC(obj);
            break;
        case 2:
            func_800F36D4(obj);
            break;
        case 3:
            func_800F38C8(obj);
            break;
        case 4:
            func_800F3AFC(obj);
            break;
        case 5:
        case 6:
            break;
        }
        if (obj->unk68 != 0) {
            obj->unk5 = 1;
            obj->unk6 = 0;
        }
        break;
    case 1:
        func_800F3D3C(obj);
        break;
    case 2:
        func_80022A50(obj);
        break;
    }
    if (D_800A5403 != 0) {
        if (D_800A5403 == *(u8 *)&obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
}

extern SBoxAttr D_800FDF64[];

/* Object init from box/type table D_800FDF64: collision box, attributes and
   animation (by unkB4); brightness 0x7F. */
void func_800F4134(Obj *obj) {
    obj->unk6C = D_800FDF64[obj->unk3].box[0];
    obj->unk6E = D_800FDF64[obj->unk3].box[1];
    obj->unk70 = D_800FDF64[obj->unk3].box[2];
    obj->unk72 = D_800FDF64[obj->unk3].box[3];
    obj->unk1E = D_800FDF64[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800FDF64[obj->unk3].idx];
    obj->unk24 = D_800FDF64[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk6B = 0x7F;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Object task: 0 = init (func_800F4134), 1 = animate + update (func_800F3F70),
   2 = advance, 3 = free (func_8001872C). */
void func_800F428C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F4134(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F3F70(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern SBoxAttr D_800FDFA0[];

/* Object init from box/type table D_800FDFA0: collision box, attributes and
   animation (by unkB4); brightness 0x7F. */
void func_800F4334(Obj *obj) {
    obj->unk6C = D_800FDFA0[obj->unk3].box[0];
    obj->unk6E = D_800FDFA0[obj->unk3].box[1];
    obj->unk70 = D_800FDFA0[obj->unk3].box[2];
    obj->unk72 = D_800FDFA0[obj->unk3].box[3];
    obj->unk1E = D_800FDFA0[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800FDFA0[obj->unk3].idx];
    obj->unk24 = D_800FDFA0[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk6B = 0x7F;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

void func_800F4334(Obj *obj);

/* Object task: 0 = init, 1 = animate (the pad button 0x1000 cycles
   through 8 animation variants), 2 = advance, 3 = free. */
void func_800F448C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F4334(obj);
        break;
    case 1:
        func_80022E44(obj);
#ifdef VERSION_JP
        if (D_1F8001FC & 0x10) {
#else
        if (D_1F8001FC & 0x1000) {
#endif
            obj->unkB4 = (obj->unkB4 + 1) & 7;
            obj->unk24 = D_800FDFA0[obj->unk3].anims[obj->unkB4];
            func_800229FC(obj);
        }
        func_80022A50(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Changes animation to unk2E + anim unless it is already playing. */
void func_800F4590(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;

    if ((s16)i != obj->unkD2) {
        obj->unk24 = D_800FDFFC[obj->unk3].anims[(s16)i];
        func_80022A24(obj, frame);
        obj->unkD2 = i;
    }
}

/* Animation sub-state like func_800EDCC4, using animation sets D_800FDFFC. */
void func_800F4618(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        anim = obj->unk2E;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
    case 1:
        func_80022A50(obj);
        break;
    }
}

/* Move vertically and reverse at the Y limits. */
void func_800F46CC(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7E = -obj->unk7E;
            anim = obj->unk2E + 4;
            if (anim != obj->unkD2) {
                obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move horizontally and reverse at the X limits. */
void func_800F48F4(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E &= 0xE;
        obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            anim = obj->unk2E + 4;
            if (anim != obj->unkD2) {
                obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the Y limits. */
void func_800F4B14(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = obj->unk2E & 2 ? 128 : -128;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            anim = obj->unk2E + 4;
            if (anim != obj->unkD2) {
                obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the X limits. */
void func_800F4D74(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74) {
            if (obj->unk40->h.i < obj->unk74) {
                obj->unk40->h.i = obj->unk74;
            }
            if (obj->unk40->h.i > obj->unk78) {
                obj->unk40->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->unk76) {
                obj->y.h.i = obj->unk76;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            anim = obj->unk2E + 4;
            if (anim != obj->unkD2) {
                obj->unk24 = D_800FDFFC[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Return immediately. */
void func_800F4FD0(void) {
}

/* Return immediately. */
void func_800F4FD8(void) {
}
