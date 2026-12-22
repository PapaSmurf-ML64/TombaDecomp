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
void func_800ED05C(Obj *obj, s16 x, s16 y, s16 flags);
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
extern s16 *D_800A53BC;
extern s16 D_800FDBDC[][4];
extern Obj **D_1F80021C;

/* Third source file of the info2 overlay: its rodata starts a new object at
 * 0x800E782C (jtbl_800E782C). The text boundary is provisional: the file
 * starts after func_800EBE5C, at or before func_800ED18C. Later jump tables
 * suggest more objects further on. */

/* Resolve a map cell, retrying type 9 at the neighboring sample. */
s32 func_800ED18C(Obj *obj, s32 x, s32 y, s32 angle) {
    s16 px = x, py = y;
    s16 flags = angle;
    s32 flag;
    s16 line;
    u8 type;
    u16 *width;
    s32 row;
    /* The first cell stays in v1 for the switch. */
    register s32 initial __asm__("v1");

    flag = obj->unk0 & 4;
    if (flag) {
        return flag;
    }
    row = (py - 0x28) >> 3;
#ifdef VERSION_EU
    width = (u16 *)((u8 *)&D_800A39D0 + 0xC);
#else
    width = &D_800A39D0.w;
#endif
    {
        s16 index = (((s16)x + 0x80) >> 3) + row * *width;
        initial = D_800FDCB0[index] & 0x7F;
    }
    type = initial;
    if (!type) {
        return 0;
    }
    if (type == 9) {
        /* Keep the second coordinate and lookup in v0, apart from the saved low bits. */
        register s32 sample __asm__("v0");

        func_800ED05C(obj, x, y, angle);
        py = D_1F800074;
        sample = D_1F800070;
        px = sample;
        sample = (s32)((u32)sample << 16) >> 16;
        sample = D_800FDCB0[(s16)(((sample + 0x80) >> 3) + ((py - 0x28) >> 3) * *width)] & 0x7F;
        type = sample;
        if (!sample) {
            return 0;
        }
    }
    px &= 7;
    py &= 7;
    switch (type) {
    case 1:
        line = ~px & 7;
        if (py < line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 2:
        line = ~px & 7;
        if (py > line) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i -= py - line;
        } else {
            obj->y.h.i += line - py;
        }
        break;
    case 3:
        if (py > px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 4:
        if (py < px) {
            return 0;
        }
        if (flags & 2) {
            obj->x.h.i += py - px;
        } else {
            obj->y.h.i += px - py;
        }
        break;
    case 5:
        obj->x.h.i -= px;
        break;
    case 6:
        obj->y.h.i -= py;
        break;
    case 7:
        obj->x.h.i += 7 - px;
        break;
    case 8:
        obj->y.h.i += 7 - py;
        break;
    }
    return 1;
}


/* Sets unk68 if the map cell at (x, y) has flag 0x80 (8-pixel cells,
   D_800A39D0.w cells per row). */
void func_800ED440(Obj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
#ifdef VERSION_EU
        s32 row = ((y - 0x30) >> 3) * *(u16 *)((u8 *)&D_800A39D0 + 0xC);
#else
        s32 row = ((y - 0x30) >> 3) * D_800A39D0.w;
#endif
        obj->unk68 = 0;
        if (D_800FDCB0[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->unk68 = 1;
        }
    }
}

extern s16 D_800FDCF4[][4], D_800FDD44[];
extern void *D_80106448[];

/* Start the animation and process the object’s progress trigger. */
void func_800ED4BC(Obj *obj) {
    s32 ready;

    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_80106448[D_800FDCF4[obj->unk3][0]];
        func_800229FC(obj);
        obj->unk68 = 0;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk68) {
            switch (D_800FDD44[obj->unkC]) {
            case 0:
                ready = D_8009C412 != 0;
                break;
            case 1:
                ready = D_8009C430 != 0;
                break;
            case 2:
                ready = D_8009C438 != 0;
                break;
            case 3:
                ready = D_8009C439 != 0;
                break;
            default:
                func_80031124(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                D_8009C3CC[obj->unkC] = 2;
                func_80029788(D_800FDCF4[obj->unk3][1], 1, 1);
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
        }
        obj->unk68 = 0;
        break;
    }
}

extern SAnimSet32 D_80106458[];

/* Object update: animate, run sub-state 0 (func_800ED4BC) or 2 (switch to
   the type's animation once), then show it (unk6B = 0x80) only when it
   matches the player's current selector D_800A5403. */
void func_800ED654(Obj *obj) {
    s32 c;

    func_80022E44(obj);
    c = obj->unkC * 2;
    switch (obj->unk5) {
    case 0:
        func_800ED4BC(obj);
        break;
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_80106458[*(s16 *)((u8 *)D_800FDD44 + c)].anims;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    }
    if (D_800A5403 != 0) {
        if (D_800A5403 == (u8)obj->unkB6) {
            goto show;
        }
    } else if (obj->unkB6 == 0) {
        goto show;
    }
    obj->unk6B = 0;
    return;
show:
    obj->unk6B = 0x80;
}

/* Initialize the interaction from saved progress and update its animation. */
void func_800ED748(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u32 model;
        s32 variant;

        obj->unk1E = 15;
        model = D_1F8002F8[0];
        variant = obj->unkC;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 13;
        obj->unkD = 0;
        obj->unk72 = 29;
        obj->unkF = 0;
        obj->unk3C = model;
        obj->unk24 = D_80106448[D_800FDD44[variant] * 8];
        func_800229FC(obj);
        obj->unk4 = 1;
        obj->unk5 = D_8009C3CC[obj->unkC];
        obj->unk6 = 0;
        break;
    }
    case 1:
        func_800ED654(obj);
        break;
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_80106448[D_800FDD44[obj->unkC] * 8];
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s16 D_800FDD54[][4], D_800FDD56[][4];

/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void func_800ED8B0(Obj *obj) {
    s16 unused[4];  /* Retain the eight bytes of local stack space. */
    s32 state = obj->unk6;

    obj->unk1 = D_800A5403 == 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->unk68) {
            s32 mode = D_800A5401;

            if (mode == 2 && (D_800A53C6 & 7) == mode) {
                /* Store the dialogue pointer before locking control. */
                *(Obj *volatile *)&obj->unk90 = func_80030734(D_800FDD54[obj->unk3][0],
                                                             D_800FDD56[obj->unk3][0], 160, 140);
                D_8009C618 = 2;
                D_8009BCAA = 1;
                D_8009BCA7 = 1;
                D_800A5398.unk4 = 4;
                D_1F8001C6 = 0;
                D_800A5398.padBF[1] = 0;
                D_800A539D = 6;
                D_800A539E = 0;
                obj->unk6++;
                started = 1;
            }
            if (started == 0) {
                obj->unk6 = 2;
            }
        }
        obj->unk69 = 0;
        obj->unk68 = 0;
        break;
    }
    case 1: {
        Obj *text = obj->unk90;
        u8 textState = text->unk4;

        if (textState >= 2) {
            text->unk4 = textState + 1;
            obj->unk6++;
        }
        break;
    }
    case 2:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        obj->unk68 = 0;
        obj->unk69 = 0;
        D_800A5398.unk4 = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        D_1F8001C6 = 0;
        D_800A5398.padBF[1] = 0;
        obj->unk6 = 0;
        break;
    }
    if (D_800A5403) {
        if (D_800A5403 == (u8)obj->unkB6) {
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

extern s16 D_800FDD58[][4];
extern void *D_800122FC[];

/* Object task: 0 = init (collision box 4/8/8/32, animation from the global
   table via D_800FDD58), 1 = animate + update (func_800ED8B0), 2 = advance,
   3 = free. */
void func_800EDAC8(Obj *obj) {
    u8 state = obj->unk4;
    u32 t;

    switch (state) {
    case 0:
        *(u16 *)((u8 *)obj + 0x1E) = 0x15;
        t = D_1F8002D8;
        obj->unk6C = 4;
        obj->unk6E = 8;
        obj->unk70 = 8;
        obj->unk72 = 0x20;
        obj->unkD = 0;
        obj->unkF = -0xB;
        obj->unk3C = t;
        obj->unk24 = D_800122FC[D_800FDD58[obj->unk3][0]];
        func_800229FC(obj);
        obj->unk68 = 0;
        obj->unk69 = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        func_80022E44(obj);
        func_800ED8B0(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets the animation from the object's own set (by unk3), entry `anim`. */
void func_800EDBE8(Obj *obj, u16 anim, s16 frame) {
    obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
    func_80022A24(obj, frame);
}

/* Changes animation to unk2E + anim unless it is already playing. */
void func_800EDC3C(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;

    if ((s16)i != obj->unkD2) {
        obj->unk24 = D_800FDD84[obj->unk3].anims[(s16)i];
        func_80022A24(obj, frame);
        obj->unkD2 = i;
    }
}

/* Animation sub-state: on entry switch to animation unk2E of set unk3 if it
   changed, then keep animating. */
void func_800EDCC4(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        anim = obj->unk2E;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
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
void func_800EDD78(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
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
                obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move horizontally and reverse at the X limits. */
void func_800EDFA0(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E &= 0xE;
        obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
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
                obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the Y limits. */
void func_800EE1C0(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = obj->unk2E & 2 ? 128 : -128;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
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
                obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the X limits. */
void func_800EE420(Obj *obj) {
    s16 anim;

    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        anim = obj->unk2E + 4;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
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
                obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
                func_80022A24(obj, 0);
                obj->unkD2 = anim;
            }
        }
        break;
    }
}

/* Return immediately. */
void func_800EE67C(void) {
}

/* Return immediately. */
void func_800EE684(void) {
}

extern u8 D_8009C24D, D_8009C24E, D_8009C254, D_8009C256, D_8009C25A;
extern u8 D_8009C30C, D_8009C32D;

/* Separate expansions keep the two switch targets and defer taking the address of pos. */
#define CYCLE_LINE(obj, pos) { \
    if (D_8009C13D == 255) { \
        obj->unk90 = func_800307AC(1, 4, &pos); \
    } else { \
        switch (D_8009C32D) { \
        case 0: \
            obj->unk90 = func_800307AC(1, 1, &pos); \
            D_8009C32D = 1; \
            break; \
        case 1: \
            obj->unk90 = func_800307AC(1, 2, &pos); \
            D_8009C32D = 2; \
            break; \
        case 2: \
            obj->unk90 = func_800307AC(1, 3, &pos); \
            D_8009C32D = 0; \
            *(s16 *)&obj->unkAC = 0x2C; \
            obj->unk6 = 2; \
            break; \
        } \
    } \
}

/* Select the interaction by variant and progress. Return whether the caller should continue. */
s16 func_800EE68C(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)&obj->unkAC = 0;
    switch (obj->unkBA) {
    case 0:
        /* Store the direction before reading the progress flag. */
        *(volatile u16 *)&obj->unk2E = obj->unk69 - 1;
        if (D_8009C131 != 255) {
            if (!D_8009C24D) {
                obj->unk90 = func_800307AC(2, 1, &pos);
                D_8009C24D = 1;
            } else {
                obj->unk90 = func_800307AC(2, 3, &pos);
            }
        } else if (D_8009C132 != 255) {
            D_8009C24F = 1;
        } else if (D_8009C292 == 2) {
            D_8009C293 = 1;
        }
        count++;
        break;
    case 1:
        if (D_8009C131 != 255) {
            if (!D_8009C24E) {
                obj->unk90 = func_800307AC(2, 2, &pos);
                D_8009C24E = 1;
            } else {
                obj->unk90 = func_800307AC(2, 3, &pos);
            }
        } else if (D_8009C132 != 255) {
            D_8009C24F = 1;
        } else {
            D_8009C293 = 1;
        }
        count++;
        break;
    case 2:
        D_8009C253 = 1;
        count++;
        break;
    case 3:
        D_8009C25B = 1;
        break;
    case 4:
        D_8009C25A = 1;
        break;
    case 5:
        if (D_8009C62B & 0x10) {
            obj->unk90 = func_800307AC(2, 84, &pos);
        } else if (D_8009C13D == 255) {
            obj->unk90 = func_800307AC(2, 74, &pos);
        } else if (D_8009C255 >= 2) {
            obj->unk90 = func_800307AC(2, 63, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 56, &pos);
        }
        count++;
        break;
    case 6:
        if (D_8009C62B & 0x10) {
            obj->unk90 = func_800307AC(2, 85, &pos);
        } else if (D_8009C145 == 255) {
            obj->unk90 = func_800307AC(2, 80, &pos);
        } else if (D_8009C13D == 255) {
            obj->unk90 = func_800307AC(2, 75, &pos);
        } else if (D_8009C255 >= 2) {
            obj->unk90 = func_800307AC(2, 64, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 57, &pos);
        }
        count++;
        break;
    case 7:
        if (D_8009C62B & 0x10) {
            obj->unk90 = func_800307AC(2, 86, &pos);
        } else if (D_8009C13D == 255) {
            obj->unk90 = func_800307AC(2, 76, &pos);
        } else if (D_8009C255 >= 2) {
            obj->unk90 = func_800307AC(2, 65, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 58, &pos);
        }
        count++;
        break;
    case 8:
        if (D_8009C62B & 0x10) {
            obj->unk90 = func_800307AC(2, 87, &pos);
        } else if (D_8009C145 == 255) {
            obj->unk90 = func_800307AC(2, 81, &pos);
        } else if (D_8009C13D == 255) {
            obj->unk90 = func_800307AC(2, 77, &pos);
        } else if (D_8009C255 >= 2) {
            obj->unk90 = func_800307AC(2, 66, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 59, &pos);
        }
        count++;
        break;
    case 9:
        CYCLE_LINE(obj, pos);
        count++;
        break;
    case 10:
        CYCLE_LINE(obj, pos);
        count++;
        break;
    case 11:
        if (D_8009C62B & 0x10) {
            obj->unk90 = func_800307AC(2, 0x5C, &pos);
            count++;
        } else if (D_8009C13A == 255 && D_8009C13D == 255) {
            D_8009C30C = 1;
            if (!D_8009C305) {
                D_8009C305++;
            }
        } else {
            D_8009C254 = 1;
        }
        break;
    case 12:
        obj->unk90 = func_800307AC(2, 0x3E, &pos);
        count++;
        break;
    case 13:
        obj->unk90 = func_800307AC(2, 0x24, &pos);
        count++;
        break;
    case 14:
        obj->unk90 = func_800307AC(2, 0x25, &pos);
        count++;
        D_8009C13A = 2;
        obj->unk6 = 2;
        break;
    case 15:
        obj->unk90 = func_800307AC(2, 0x26, &pos);
        count++;
        break;
    case 16:
        /* Volatile link stores keep the helper assignment before the counter load. */
        if (D_8009C137 == 255) {
            obj->unk90 = func_800307AC(2, 0x20, &pos);
            count++;
        } else {
            switch (D_8009C256) {
            case 0:
                *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 0x1C, &pos);
                D_8009C256++;
                count++;
                break;
            case 1:
                *(Obj *volatile *)&obj->unk90 = func_800307AC(2, 0x1D, &pos);
                D_8009C256++;
                count++;
                *(s16 *)&obj->unkAC = 0x2B;
                obj->unk6 = 2;
                break;
            case 2:
                obj->unk90 = func_800307AC(2, 0x1E, &pos);
                count++;
                break;
            }
        }
        break;
    case 17:
        if (D_8009C145 == 255) {
            obj->unk90 = func_800307AC(2, 0x53, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 0x44, &pos);
        }
        count++;
        break;
    case 18:
        if (D_8009C62B & 0x10) {
            obj->unk90 = func_800307AC(2, 0x5A, &pos);
            count++;
        } else {
            obj->unk90 = func_800307AC(2, 0x45, &pos);
            count++;
            *(s16 *)&obj->unkAC = 11;
            obj->unk6 = 2;
        }
        break;
    case 20:
        obj->unk6 = 6;
        count++;
        break;
    case 21:
        obj->unk6 = 8;
        count++;
        break;
    case 22:
        if (D_8009C62B & 0x10) {
            obj->unk90 = func_800307AC(2, 0x5B, &pos);
        } else if (D_8009C13D == 255) {
            obj->unk90 = func_800307AC(2, 0x4F, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 0x46, &pos);
        }
        count++;
        break;
    }
    return count;
}

#undef CYCLE_LINE

extern u8 D_8009C138, D_8009C346;

/* Face the player, handle follow-up messages and restore the saved direction. */
void func_800EED68(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0: {
        u16 *flags = &D_800A53C6;
        s16 anim;
        /* Keep state 2 in s3 across the animation call so the lock pointer uses s4. */
        register s32 state __asm__("s3") = 2;
        u8 *lock;

        D_800A539C = 1;
        D_800A539D = state;
        D_800A539E = 0;
        D_800A5444 = 3;
        lock = &D_8009BCA7;
        *lock = 1;
        *flags |= 8;
        obj->unkB0 = obj->unk2E;
        obj->unk2E = obj->unk69 - 1;
        anim = obj->unk2E + 8;
        if (anim != obj->unkD2) {
            obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
        obj->unk68 = state;
        obj->unk6++;
        if (!func_800EE68C(obj)) {
            D_8009BCAA = 0;
            *lock = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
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
            D_8009BCAA = 0;
            D_8009BCA7 = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            goto finish;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            if (!D_8009C10C[*(s16 *)&obj->unkAC]) {
                func_8001E220(*(s16 *)&obj->unkAC, 0, 0);
                obj->unk20 = 200;
            } else {
                obj->unk20 = 2;
            }
            obj->unk6++;
            if (obj->unkBA == 14) {
                obj->unk6 = 4;
            }
        }
        break;
    case 3:
        if (--obj->unk20 <= 0) {
            D_8009BCAA = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 0;
        finish:
            obj->unk68 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk2E = obj->unkB0;
        }
        break;
    case 4:
        pos = *(SPos *)&obj->x;
        pos.y += 80;
        obj->unk90 = func_800307AC(2, 0x61, &pos);
        func_8002E3B0(0);
        obj->unk6++;
        break;
    case 6:
        pos = *(SPos *)&obj->x;
        if (D_8009C138 < 2) {
            obj->unk90 = func_800307AC(2, 0x22, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 0x23, &pos);
        }
        obj->unk6++;
        break;
    case 7:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            u8 *progress = &D_8009C138;

            obj->unk90->unk4 = 3;
            obj->unk20 = 2;
            obj->unk6 = 3;
            switch (*progress) {
            case 0:
                func_8001E220(0x2C, 1, 1);
                obj->unk20 = 200;
                break;
            case 1:
                *progress = 2;
                break;
            case 2:
                func_8001E31C(0x2C, 1);
                obj->unk20 = 200;
                break;
            }
        }
        break;
    case 8: {
        u8 *progress;

        pos = *(SPos *)&obj->x;
        pos.y += 80;
        obj->unk90 = func_800307AC(2, 0x63, &pos);
        progress = &D_8009C346;
        if (!*progress) {
            *progress = 1;
            D_8009C35F++;
        }
        func_80031124(D_8009C35F + 0x32, 2);
        obj->unk6++;
        break;
    }
    case 5:
    case 9:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            obj->unk20 = 2;
            obj->unk6 = 3;
        }
        break;
    }
}

/* Probably: character task by unk5, as func_800F3F70: in mode 0 the
   animation for unk2E is only restarted when it differs from unkD2. */
void func_800EF270(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        switch ((u16)obj->unkB8) {
        case 0:
            switch (obj->unk6) {
            case 0: {
                s16 anim = obj->unk2E;

                if (anim != obj->unkD2) {
                    obj->unk24 = D_800FDD84[obj->unk3].anims[anim];
                    func_80022A24(obj, 0);
                    obj->unkD2 = anim;
                }
                obj->unk6++;
            }
                /* fall through */
            case 1:
                func_80022A50(obj);
                break;
            }
            break;
        case 1:
            func_800EDD78(obj);
            break;
        case 2:
            func_800EDFA0(obj);
            break;
        case 3:
            func_800EE1C0(obj);
            break;
        case 4:
            func_800EE420(obj);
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
        func_800EED68(obj);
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

extern SBoxAttr D_800FDD7C[];

/* Object init from box/type table D_800FDD7C; hidden while unkB6 is set. */
void func_800EF448(Obj *obj) {
    obj->unk6C = D_800FDD7C[obj->unk3].box[0];
    obj->unk6E = D_800FDD7C[obj->unk3].box[1];
    obj->unk70 = D_800FDD7C[obj->unk3].box[2];
    obj->unk72 = D_800FDD7C[obj->unk3].box[3];
    obj->unk1E = D_800FDD7C[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800FDD7C[obj->unk3].idx];
    obj->unk24 = D_800FDD7C[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 0;
    if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Object task: 0 = init (func_800EF448), 1 = animate + update (func_800EF270),
   2 = advance, 3 = free (func_8001872C). */
void func_800EF5B0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800EF448(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800EF270(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern STypeAttr D_800FDDC4[];

/* Object init from type table D_800FDDC4: animation by unkB4; hidden (unk6B = 0)
   when unkB6 is set. */
void func_800EF658(Obj *obj) {
    obj->unk1E = D_800FDDC4[obj->unk3].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDDC4[obj->unk3].idx];
    obj->unkD = 1;
    obj->unk24 = D_800FDDC4[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    if (obj->unkB6 != 0) {
        obj->unk6B = 0;
        obj->unk8 = 0x7F48;
    } else {
        obj->unk6B = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->unkF = -0xC;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Probably sets full brightness if the object matches the selected
   character (D_800A5403), otherwise darkens it; then finishes the task. */
void func_800EF75C(Obj *obj) {
    if (D_800A5403 != 0) {
        if (D_800A5403 == (u8)obj->unkB6) {
            obj->unk6B = 0x80;
        } else {
            obj->unk6B = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
    obj->unk1 = 1;
    func_80018C40(obj);
}

/* Initialize the character, update its selection highlight, or release it. */
void func_800EF7C0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk1E = D_800FDDC4[obj->unk3].unk1E;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDDC4[obj->unk3].idx];
        obj->unkD = 1;
        obj->unk24 = D_800FDDC4[obj->unk3].anims[obj->unkB4];
        func_800229FC(obj);
        obj->unk8C = 0;
        if (obj->unkB6 != 0) {
            obj->unk6B = 0;
            obj->unk8 = 0x7F48;
        } else {
            obj->unk6B = 0x80;
            obj->unk8 = 0x7FC8;
        }
        *(s8 *)&obj->unkF = -0xC;
        obj->unk1C |= 0x80;
        obj->unk4++;
        break;
    case 1:
        if (D_800A5403 != 0) {
            if (D_800A5403 == (u8)obj->unkB6) {
                obj->unk6B = 0x80;
            } else {
                obj->unk6B = 0;
            }
        } else if (obj->unkB6 != 0) {
            obj->unk6B = 0;
        } else {
            obj->unk6B = 0x80;
        }
        obj->unk1 = 1;
        func_80018C40(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern STypeAttr D_800FDDD0[];

/* Initialize the character from D_800FDDD0. */
void func_800EF984(Obj *obj) {
    obj->unk1E = D_800FDDD0[obj->unk3].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDDD0[obj->unk3].idx];
    obj->unkD = 1;
    obj->unk24 = D_800FDDD0[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    if (obj->unkB6 != 0) {
        obj->unk6B = 0;
        obj->unk8 = 0x7FC8;
    } else {
        obj->unk6B = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->unkF = -0xC;
    obj->unk1C |= 0x80;
    obj->unk4++;
}
