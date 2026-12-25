#include "common.h"
#include "info.h"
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
void Obj_SetVelocityFromAngle2(Obj *obj, s32 angle, s32 speed);
void Pad_AnalogToButtons(void);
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

    flag = obj->active & 4;
    if (flag) {
        return flag;
    }
    row = (py - 0x28) >> 3;
#ifdef VERSION_EU
    width = (u16 *)((u8 *)&g_MapView + 0xC);
#else
    width = &g_MapView.w;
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
   g_MapView.w cells per row). */
void func_800ED440(Obj *obj, s16 x, s16 y) {
    if (!(obj->active & 4)) {
#ifdef VERSION_EU
        s32 row = ((y - 0x30) >> 3) * *(u16 *)((u8 *)&g_MapView + 0xC);
#else
        s32 row = ((y - 0x30) >> 3) * g_MapView.w;
#endif
        obj->onFlaggedCell = 0;
        if (D_800FDCB0[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->onFlaggedCell = 1;
        }
    }
}

extern s16 D_800FDCF4[][4], D_800FDD44[];
extern void *D_80106448[];

/* Start the animation and process the object’s progress trigger. */
void func_800ED4BC(Obj *obj) {
    s32 ready;

    switch (obj->substate2) {
    case 0:
        obj->anim = D_80106448[D_800FDCF4[obj->subtype][0]];
        Anim_ReloadCountdown(obj);
        obj->onFlaggedCell = 0;
        obj->substate2++;
        break;
    case 1:
        if (obj->onFlaggedCell) {
            switch (D_800FDD44[obj->variant]) {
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
                Text_AllocObject(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                D_8009C3CC[obj->variant] = 2;
                Inventory_Add(D_800FDCF4[obj->subtype][1], 1, 1);
                obj->substate = 2;
                obj->substate2 = 0;
            }
        }
        obj->onFlaggedCell = 0;
        break;
    }
}

extern SAnimSet32 D_80106458[];

/* Object update: animate, run sub-state 0 (func_800ED4BC) or 2 (switch to
   the type's animation once), then show it (unk6B = 0x80) only when it
   matches the player's current selector D_800A5403. */
void func_800ED654(Obj *obj) {
    s32 c;

    Obj_DispatchIfVisible(obj);
    c = obj->variant * 2;
    switch (obj->substate) {
    case 0:
        func_800ED4BC(obj);
        break;
    case 2:
        if (obj->substate2 == 0) {
            obj->anim = D_80106458[*(s16 *)((u8 *)D_800FDD44 + c)].anims;
            Anim_ReloadCountdown(obj);
            obj->substate2++;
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
    obj->brightness = 0;
    return;
show:
    obj->brightness = 0x80;
}

/* Initialize the interaction from saved progress and update its animation. */
void func_800ED748(Obj *obj) {
    switch (obj->state) {
    case 0: {
        u32 model;
        s32 variant;

        obj->unk1E = 15;
        model = D_1F8002F8[0];
        variant = obj->variant;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 13;
        obj->unkD = 0;
        obj->unk72 = 29;
        obj->depth = 0;
        obj->model = model;
        obj->anim = D_80106448[D_800FDD44[variant] * 8];
        Anim_ReloadCountdown(obj);
        obj->state = 1;
        obj->substate = D_8009C3CC[obj->variant];
        obj->substate2 = 0;
        break;
    }
    case 1:
        func_800ED654(obj);
        break;
    case 2:
        if (obj->substate2 == 0) {
            obj->anim = D_80106448[D_800FDD44[obj->variant] * 8];
            Anim_ReloadCountdown(obj);
            obj->substate2++;
        }
        break;
    case 3:
        Actor_FreeType2(obj);
        break;
    }
}

extern s16 D_800FDD54[][4], D_800FDD56[][4];

/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void func_800ED8B0(Obj *obj) {
    s16 unused[4];  /* Retain the eight bytes of local stack space. */
    s32 state = obj->substate2;

    obj->inView = D_800A5403 == 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->onFlaggedCell) {
            s32 mode = D_800A5401;

            if (mode == 2 && (D_800A53C6 & 7) == mode) {
                /* Store the dialogue pointer before locking control. */
                *(Obj *volatile *)&obj->parent = Text_CreateAtPos(D_800FDD54[obj->subtype][0],
                                                             D_800FDD56[obj->subtype][0], 160, 140);
                D_8009C618 = 2;
                D_8009BCAA = 1;
                D_8009BCA7 = 1;
                g_Player.state = 4;
                D_1F8001C6 = 0;
                g_Player.padBF[1] = 0;
                D_800A539D = 6;
                D_800A539E = 0;
                obj->substate2++;
                started = 1;
            }
            if (started == 0) {
                obj->substate2 = 2;
            }
        }
        obj->unk69 = 0;
        obj->onFlaggedCell = 0;
        break;
    }
    case 1: {
        Obj *text = obj->parent;
        u8 textState = text->state;

        if (textState >= 2) {
            text->state = textState + 1;
            obj->substate2++;
        }
        break;
    }
    case 2:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        obj->onFlaggedCell = 0;
        obj->unk69 = 0;
        g_Player.state = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        D_1F8001C6 = 0;
        g_Player.padBF[1] = 0;
        obj->substate2 = 0;
        break;
    }
    if (D_800A5403) {
        if (D_800A5403 == (u8)obj->unkB6) {
            obj->brightness = 0x80;
        } else {
            obj->brightness = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
}

extern s16 D_800FDD58[][4];
extern void *D_800122FC[];

/* Object task: 0 = init (collision box 4/8/8/32, animation from the global
   table via D_800FDD58), 1 = animate + update (func_800ED8B0), 2 = advance,
   3 = free. */
void func_800EDAC8(Obj *obj) {
    u8 state = obj->state;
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
        obj->depth = -0xB;
        obj->model = t;
        obj->anim = D_800122FC[D_800FDD58[obj->subtype][0]];
        Anim_ReloadCountdown(obj);
        obj->onFlaggedCell = 0;
        obj->unk69 = 0;
        obj->state = 1;
        obj->substate = 0;
        obj->substate2 = 0;
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        func_800ED8B0(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeType2(obj);
        break;
    }
}

/* Sets the animation from the object's own set (by unk3), entry `anim`. */
void func_800EDBE8(Obj *obj, u16 anim, s16 frame) {
    obj->anim = D_800FDD84[obj->subtype].anims[anim];
    Anim_Step(obj, frame);
}

/* Changes animation to unk2E + anim unless it is already playing. */
void func_800EDC3C(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;

    if ((s16)i != obj->lastAnimIndex) {
        obj->anim = D_800FDD84[obj->subtype].anims[(s16)i];
        Anim_Step(obj, frame);
        obj->lastAnimIndex = i;
    }
}

/* Animation sub-state: on entry switch to animation unk2E of set unk3 if it
   changed, then keep animating. */
void func_800EDCC4(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        anim = obj->dirFlags;
        if (anim != obj->lastAnimIndex) {
            obj->anim = D_800FDD84[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->substate2++;
    case 1:
        Anim_Tick(obj);
        break;
    }
}



/* Move vertically and reverse at the Y limits. */
void func_800EDD78(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = D_800FDD84[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->unk69 - 1 != obj->dirFlags) {
            obj->y.w += obj->velY2 * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->animStartFrame) > obj->unk7A - obj->animStartFrame) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->unk78) {
                obj->xRef->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->dirFlags ^= 2;
            obj->velY2 = -obj->velY2;
            anim = obj->dirFlags + 4;
            if (anim != obj->lastAnimIndex) {
                obj->anim = D_800FDD84[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move horizontally and reverse at the X limits. */
void func_800EDFA0(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = D_800FDD84[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->unk69 - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->xRef->h.i - obj->animIndex) > obj->unk78 - obj->animIndex) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->unk78) {
                obj->xRef->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            anim = obj->dirFlags + 4;
            if (anim != obj->lastAnimIndex) {
                obj->anim = D_800FDD84[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the Y limits. */
void func_800EE1C0(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = D_800FDD84[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->unk69 - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->animStartFrame) > obj->unk7A - obj->animStartFrame) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->unk78) {
                obj->xRef->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            obj->velY2 = -obj->velY2;
            anim = obj->dirFlags + 4;
            if (anim != obj->lastAnimIndex) {
                obj->anim = D_800FDD84[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
            }
        }
        break;
    }
}

/* Move diagonally and reverse at the X limits. */
void func_800EE420(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        if (anim != obj->lastAnimIndex) {
            obj->anim = D_800FDD84[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->substate2++;
        /* fall through */
    case 1:
        Anim_Tick(obj);
        if (obj->unk69 - 1 != obj->dirFlags) {
            obj->xRef->w += obj->velX2 * 256;
            obj->y.w += obj->velY2 * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->xRef->h.i - obj->animIndex) > obj->unk78 - obj->animIndex) {
            if (obj->xRef->h.i < obj->animIndex) {
                obj->xRef->h.i = obj->animIndex;
            }
            if (obj->xRef->h.i > obj->unk78) {
                obj->xRef->h.i = obj->unk78;
            }
            if (obj->y.h.i < obj->animStartFrame) {
                obj->y.h.i = obj->animStartFrame;
            }
            if (obj->y.h.i > obj->unk7A) {
                obj->y.h.i = obj->unk7A;
            }
            obj->dirFlags ^= 2;
            obj->velX2 = -obj->velX2;
            obj->velY2 = -obj->velY2;
            anim = obj->dirFlags + 4;
            if (anim != obj->lastAnimIndex) {
                obj->anim = D_800FDD84[obj->subtype].anims[anim];
                Anim_Step(obj, 0);
                obj->lastAnimIndex = anim;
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
        obj->parent = Text_CreateDefault(1, 4, &pos); \
    } else { \
        switch (D_8009C32D) { \
        case 0: \
            obj->parent = Text_CreateDefault(1, 1, &pos); \
            D_8009C32D = 1; \
            break; \
        case 1: \
            obj->parent = Text_CreateDefault(1, 2, &pos); \
            D_8009C32D = 2; \
            break; \
        case 2: \
            obj->parent = Text_CreateDefault(1, 3, &pos); \
            D_8009C32D = 0; \
            *(s16 *)&obj->unkAC = 0x2C; \
            obj->substate2 = 2; \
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
        *(volatile u16 *)&obj->dirFlags = obj->unk69 - 1;
        if (D_8009C131 != 255) {
            if (!D_8009C24D) {
                obj->parent = Text_CreateDefault(2, 1, &pos);
                D_8009C24D = 1;
            } else {
                obj->parent = Text_CreateDefault(2, 3, &pos);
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
                obj->parent = Text_CreateDefault(2, 2, &pos);
                D_8009C24E = 1;
            } else {
                obj->parent = Text_CreateDefault(2, 3, &pos);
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
            obj->parent = Text_CreateDefault(2, 84, &pos);
        } else if (D_8009C13D == 255) {
            obj->parent = Text_CreateDefault(2, 74, &pos);
        } else if (D_8009C255 >= 2) {
            obj->parent = Text_CreateDefault(2, 63, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 56, &pos);
        }
        count++;
        break;
    case 6:
        if (D_8009C62B & 0x10) {
            obj->parent = Text_CreateDefault(2, 85, &pos);
        } else if (D_8009C145 == 255) {
            obj->parent = Text_CreateDefault(2, 80, &pos);
        } else if (D_8009C13D == 255) {
            obj->parent = Text_CreateDefault(2, 75, &pos);
        } else if (D_8009C255 >= 2) {
            obj->parent = Text_CreateDefault(2, 64, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 57, &pos);
        }
        count++;
        break;
    case 7:
        if (D_8009C62B & 0x10) {
            obj->parent = Text_CreateDefault(2, 86, &pos);
        } else if (D_8009C13D == 255) {
            obj->parent = Text_CreateDefault(2, 76, &pos);
        } else if (D_8009C255 >= 2) {
            obj->parent = Text_CreateDefault(2, 65, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 58, &pos);
        }
        count++;
        break;
    case 8:
        if (D_8009C62B & 0x10) {
            obj->parent = Text_CreateDefault(2, 87, &pos);
        } else if (D_8009C145 == 255) {
            obj->parent = Text_CreateDefault(2, 81, &pos);
        } else if (D_8009C13D == 255) {
            obj->parent = Text_CreateDefault(2, 77, &pos);
        } else if (D_8009C255 >= 2) {
            obj->parent = Text_CreateDefault(2, 66, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 59, &pos);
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
            obj->parent = Text_CreateDefault(2, 0x5C, &pos);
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
        obj->parent = Text_CreateDefault(2, 0x3E, &pos);
        count++;
        break;
    case 13:
        obj->parent = Text_CreateDefault(2, 0x24, &pos);
        count++;
        break;
    case 14:
        obj->parent = Text_CreateDefault(2, 0x25, &pos);
        count++;
        D_8009C13A = 2;
        obj->substate2 = 2;
        break;
    case 15:
        obj->parent = Text_CreateDefault(2, 0x26, &pos);
        count++;
        break;
    case 16:
        /* Volatile link stores keep the helper assignment before the counter load. */
        if (D_8009C137 == 255) {
            obj->parent = Text_CreateDefault(2, 0x20, &pos);
            count++;
        } else {
            switch (D_8009C256) {
            case 0:
                *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 0x1C, &pos);
                D_8009C256++;
                count++;
                break;
            case 1:
                *(Obj *volatile *)&obj->parent = Text_CreateDefault(2, 0x1D, &pos);
                D_8009C256++;
                count++;
                *(s16 *)&obj->unkAC = 0x2B;
                obj->substate2 = 2;
                break;
            case 2:
                obj->parent = Text_CreateDefault(2, 0x1E, &pos);
                count++;
                break;
            }
        }
        break;
    case 17:
        if (D_8009C145 == 255) {
            obj->parent = Text_CreateDefault(2, 0x53, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 0x44, &pos);
        }
        count++;
        break;
    case 18:
        if (D_8009C62B & 0x10) {
            obj->parent = Text_CreateDefault(2, 0x5A, &pos);
            count++;
        } else {
            obj->parent = Text_CreateDefault(2, 0x45, &pos);
            count++;
            *(s16 *)&obj->unkAC = 11;
            obj->substate2 = 2;
        }
        break;
    case 20:
        obj->substate2 = 6;
        count++;
        break;
    case 21:
        obj->substate2 = 8;
        count++;
        break;
    case 22:
        if (D_8009C62B & 0x10) {
            obj->parent = Text_CreateDefault(2, 0x5B, &pos);
        } else if (D_8009C13D == 255) {
            obj->parent = Text_CreateDefault(2, 0x4F, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 0x46, &pos);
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

    switch (obj->substate2) {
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
        obj->unkB0 = obj->dirFlags;
        obj->dirFlags = obj->unk69 - 1;
        anim = obj->dirFlags + 8;
        if (anim != obj->lastAnimIndex) {
            obj->anim = D_800FDD84[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
            obj->lastAnimIndex = anim;
        }
        obj->onFlaggedCell = state;
        obj->substate2++;
        if (!func_800EE68C(obj)) {
            D_8009BCAA = 0;
            *lock = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
    case 1:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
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
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_EventFlags[*(s16 *)&obj->unkAC]) {
                Audio_StartUncachedEntry(*(s16 *)&obj->unkAC, 0, 0);
                obj->timer = 200;
            } else {
                obj->timer = 2;
            }
            obj->substate2++;
            if (obj->unkBA == 14) {
                obj->substate2 = 4;
            }
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
            D_8009BCAA = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            D_8009BCA7 = 0;
        finish:
            obj->onFlaggedCell = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            obj->dirFlags = obj->unkB0;
        }
        break;
    case 4:
        pos = *(SPos *)&obj->x;
        pos.y += 80;
        obj->parent = Text_CreateDefault(2, 0x61, &pos);
        Obj_SpawnType0D(0);
        obj->substate2++;
        break;
    case 6:
        pos = *(SPos *)&obj->x;
        if (D_8009C138 < 2) {
            obj->parent = Text_CreateDefault(2, 0x22, &pos);
        } else {
            obj->parent = Text_CreateDefault(2, 0x23, &pos);
        }
        obj->substate2++;
        break;
    case 7:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            u8 *progress = &D_8009C138;

            obj->parent->state = 3;
            obj->timer = 2;
            obj->substate2 = 3;
            switch (*progress) {
            case 0:
                Audio_StartUncachedEntry(0x2C, 1, 1);
                obj->timer = 200;
                break;
            case 1:
                *progress = 2;
                break;
            case 2:
                Audio_InvalidateAndRestart(0x2C, 1);
                obj->timer = 200;
                break;
            }
        }
        break;
    case 8: {
        u8 *progress;

        pos = *(SPos *)&obj->x;
        pos.y += 80;
        obj->parent = Text_CreateDefault(2, 0x63, &pos);
        progress = &D_8009C346;
        if (!*progress) {
            *progress = 1;
            D_8009C35F++;
        }
        Text_AllocObject(D_8009C35F + 0x32, 2);
        obj->substate2++;
        break;
    }
    case 5:
    case 9:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->timer = 2;
            obj->substate2 = 3;
        }
        break;
    }
}

/* Probably: character task by unk5, as func_800F3F70: in mode 0 the
   animation for unk2E is only restarted when it differs from unkD2. */
void func_800EF270(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->unkB8) {
        case 0:
            switch (obj->substate2) {
            case 0: {
                s16 anim = obj->dirFlags;

                if (anim != obj->lastAnimIndex) {
                    obj->anim = D_800FDD84[obj->subtype].anims[anim];
                    Anim_Step(obj, 0);
                    obj->lastAnimIndex = anim;
                }
                obj->substate2++;
            }
                /* fall through */
            case 1:
                Anim_Tick(obj);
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
        if (obj->onFlaggedCell != 0) {
            obj->substate = 1;
            obj->substate2 = 0;
        }
        break;
    case 1:
        func_800EED68(obj);
        break;
    case 2:
        Anim_Tick(obj);
        break;
    }
    if (D_800A5403 != 0) {
        if (D_800A5403 == *(u8 *)&obj->unkB6) {
            obj->brightness = 0x80;
        } else {
            obj->brightness = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
}

extern SBoxAttr D_800FDD7C[];

/* Object init from box/type table D_800FDD7C; hidden while unkB6 is set. */
void func_800EF448(Obj *obj) {
    obj->unk6C = D_800FDD7C[obj->subtype].box[0];
    obj->unk6E = D_800FDD7C[obj->subtype].box[1];
    obj->unk70 = D_800FDD7C[obj->subtype].box[2];
    obj->unk72 = D_800FDD7C[obj->subtype].box[3];
    obj->unk1E = D_800FDD7C[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_800FDD7C[obj->subtype].idx];
    obj->anim = D_800FDD7C[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->unkD = 0;
    if (obj->unkB6 != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Object task: 0 = init (func_800EF448), 1 = animate + update (func_800EF270),
   2 = advance, 3 = free (Actor_FreeType2). */
void func_800EF5B0(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        func_800EF448(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        func_800EF270(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeType2(obj);
        break;
    }
}

extern STypeAttr D_800FDDC4[];

/* Object init from type table D_800FDDC4: animation by unkB4; hidden (unk6B = 0)
   when unkB6 is set. */
void func_800EF658(Obj *obj) {
    obj->unk1E = D_800FDDC4[obj->subtype].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDDC4[obj->subtype].idx];
    obj->unkD = 1;
    obj->anim = D_800FDDC4[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    if (obj->unkB6 != 0) {
        obj->brightness = 0;
        obj->unk8 = 0x7F48;
    } else {
        obj->brightness = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->depth = -0xC;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Probably sets full brightness if the object matches the selected
   character (D_800A5403), otherwise darkens it; then finishes the task. */
void func_800EF75C(Obj *obj) {
    if (D_800A5403 != 0) {
        if (D_800A5403 == (u8)obj->unkB6) {
            obj->brightness = 0x80;
        } else {
            obj->brightness = 0;
        }
    } else if (obj->unkB6 != 0) {
        obj->brightness = 0;
    } else {
        obj->brightness = 0x80;
    }
    obj->inView = 1;
    ObjList3_Push(obj);
}

/* Initialize the character, update its selection highlight, or release it. */
void func_800EF7C0(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->unk1E = D_800FDDC4[obj->subtype].unk1E;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDDC4[obj->subtype].idx];
        obj->unkD = 1;
        obj->anim = D_800FDDC4[obj->subtype].anims[obj->animSelect];
        Anim_ReloadCountdown(obj);
        obj->rot = 0;
        if (obj->unkB6 != 0) {
            obj->brightness = 0;
            obj->unk8 = 0x7F48;
        } else {
            obj->brightness = 0x80;
            obj->unk8 = 0x7FC8;
        }
        *(s8 *)&obj->depth = -0xC;
        obj->dispatchList |= 0x80;
        obj->state++;
        break;
    case 1:
        if (D_800A5403 != 0) {
            if (D_800A5403 == (u8)obj->unkB6) {
                obj->brightness = 0x80;
            } else {
                obj->brightness = 0;
            }
        } else if (obj->unkB6 != 0) {
            obj->brightness = 0;
        } else {
            obj->brightness = 0x80;
        }
        obj->inView = 1;
        ObjList3_Push(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeType3(obj);
        break;
    }
}

extern STypeAttr D_800FDDD0[];

/* Initialize the character from D_800FDDD0. */
void func_800EF984(Obj *obj) {
    obj->unk1E = D_800FDDD0[obj->subtype].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDDD0[obj->subtype].idx];
    obj->unkD = 1;
    obj->anim = D_800FDDD0[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    if (obj->unkB6 != 0) {
        obj->brightness = 0;
        obj->unk8 = 0x7FC8;
    } else {
        obj->brightness = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->depth = -0xC;
    obj->dispatchList |= 0x80;
    obj->state++;
}
