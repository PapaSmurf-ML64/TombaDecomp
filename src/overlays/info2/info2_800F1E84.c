#include "common.h"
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

/* Source file of the info2 overlay whose rodata starts at 0x800E7988 (jtbl_800E7988).
 * The text boundary is provisional: the file starts after func_800F1994, at or
 * before func_800F1E84. */

extern u8 D_8009C2C8;
extern u8 D_800FDF24[][4];

/* Select the event helper or set the progress flag for events 9 and 10. */
s16 func_800F1E84(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->unkBA) {
    case 8: {
        /* Keep the flag in v0 across the copy and share a0/a1 across both cases. */
        register s32 progress asm("v0") = D_8009C14A;
        SPos message = *(SPos *)&obj->x;
        register s32 type asm("a0") = 2;
        register s32 id asm("a1");

        if (progress) {
            id = 2;
        } else {
            progress = D_8009C149;
            id = 0;
            if (progress) {
                goto bump;
            }
        }
        obj->parent = func_800307AC(type, id, &message);
        count = 1;
        break;
bump:
        D_8009C312++;
        count = 0;
        break;
    }
    case 9:
    case 10: {
        u8 *flag = &D_8009C30F;

        if (!*flag) {
            *flag = 1;
        }
        break;
    }
    case 12:
        /* This scalar store precedes the progress flag read. */
        *(Obj **)((u8 *)obj + 0x90) = func_800307AC(2, 21, &pos);
        if (!D_8009C173) {
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 103;
        }
        count++;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 13:
    case 14:
        obj->parent = func_800307AC(3, D_800FDF24[obj->variant][D_8009C2C8], &pos);
        count++;
        break;
    case 15:
        obj->parent = func_800307AC(2, 21, &pos);
        count++;
        break;
    }
    return count;
}

/* Face the player, wait for the helper to finish and restore the saved direction. */
void func_800F2058(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u16 *flags = &D_800A53C6;

        D_800A5398.state = 1;
        D_800A5398.substate = 2;
        D_800A5398.substate2 = 0;
        D_800A5398.unkAC = 3;
        *flags |= 8;
        obj->unkB0 = obj->dirFlags;
        obj->dirFlags = obj->unk69 - 1;
        obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 8];
        func_80022A24(obj, 0);
        obj->onFlaggedCell = 2;
        obj->substate2++;
        if (!func_800F1E84(obj)) {
            obj->state = 1;
            obj->substate = 0;
            obj->substate2 = 0;
        }
        break;
    }
    case 1:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            goto finish;
        }
        break;
    case 2:
        func_80022A50(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            obj->substate2++;
        }
        break;
    case 3:
        if (--obj->timer <= 0) {
        finish:
            D_8009BCAA = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->onFlaggedCell = 0;
            obj->scriptControl = 0;
            obj->substate = 0;
            obj->substate2 = 0;
            /* Reload the restored direction when selecting the animation. */
            *(volatile u16 *)&obj->dirFlags = *(u16 *)((u8 *)obj + 0xB0);
            obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags];
            func_80022A24(obj, 0);
        }
        break;
    }
}

/* Move vertically and reverse direction on leaving the movement bounds. */
void func_800F228C(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
        func_80022A24(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        func_80022A50(obj);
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
            obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
            func_80022A24(obj, 0);
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void func_800F2468(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
        func_80022A24(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        func_80022A50(obj);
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
            obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
            func_80022A24(obj, 0);
        }
        break;
    }
}

/* Move diagonally with matching X and Y signs. */
void func_800F2640(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
        func_80022A24(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        func_80022A50(obj);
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
            obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
            func_80022A24(obj, 0);
        }
        break;
    }
}

/* Move diagonally with opposite X and Y signs. */
void func_800F2858(Obj *obj) {
    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
        func_80022A24(obj, 0);
        obj->substate2++;
        /* fall through */
    case 1:
        func_80022A50(obj);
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
            obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags + 4];
            func_80022A24(obj, 0);
        }
        break;
    }
}

/* Probably: character task by unk5. 0 = act by mode unkB8 (0 = play the
   animation for unk2E, 1 to 4 = func_800F228C to func_800F2858) and switch to 1 on contact
   (unk68); 1 = func_800F2058; 2 = animate. Then show or hide it by D_800A5403
   and unkB6. */
void func_800F2A6C(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->unkB8) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->anim = D_800FDEFC[obj->subtype].anims[obj->dirFlags];
                func_80022A24(obj, 0);
                obj->substate2++;
                /* fall through */
            case 1:
                func_80022A50(obj);
                break;
            }
            break;
        case 1:
            func_800F228C(obj);
            break;
        case 2:
            func_800F2468(obj);
            break;
        case 3:
            func_800F2640(obj);
            break;
        case 4:
            func_800F2858(obj);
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
        func_800F2058(obj);
        break;
    case 2:
        func_80022A50(obj);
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

extern SBoxAttr D_800FDEF4[];

/* Object init from box/type table D_800FDEF4; animation by unk2E, started
   at frame 0. */
void func_800F2C28(Obj *obj) {
    obj->unk6C = D_800FDEF4[obj->subtype].box[0];
    obj->unk6E = D_800FDEF4[obj->subtype].box[1];
    obj->unk70 = D_800FDEF4[obj->subtype].box[2];
    obj->unk72 = D_800FDEF4[obj->subtype].box[3];
    obj->unk1E = D_800FDEF4[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_800FDEF4[obj->subtype].idx];
    obj->anim = D_800FDEF4[obj->subtype].anims[obj->dirFlags];
    func_80022A24(obj, 0);
    obj->brightness = 0x7F;
    obj->rot = 0;
    obj->unkD = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Object task: 0 = init (func_800F2C28), 1 = animate + update (func_800F2A6C),
   2 = advance, 3 = free (func_8001872C). */
void func_800F2D84(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        func_800F2C28(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F2A6C(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800F2E2C(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;
    obj->anim = D_800FDF6C[obj->subtype].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->lastAnimIndex = i;
}

extern u8 D_8009C16F;

/* Spawns the helper object; its kind depends on progress flags C16D-C16F. */
s32 func_800F2EA0(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (D_8009C16D != 0) {
        if (D_8009C16D == 0xFF) {
            obj->parent = func_800307AC(2, 0xA, &pos);
        } else if (D_8009C16E == 0) {
            obj->parent = func_800307AC(2, 5, &pos);
        } else if (D_8009C16F != 0) {
            obj->parent = func_800307AC(2, 9, &pos);
        } else {
            obj->parent = func_800307AC(2, 6, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x63;
        }
    } else {
        obj->parent = func_800307AC(2, 5, &pos);
    }
    return 1;
}

extern u8 D_8009C158, D_8009C482;

/* Spawn the type 3 helper or advance the progress flags without starting a message. */
s16 func_800F2F80(Obj *obj) {
    SPos pos;
    u8 progress;
    s16 result;
    /* Keep the three helper arguments in their call registers across the flag tests. */
    register SPos *position __asm__("a2");
    register s32 group __asm__("a0");
    register s32 line __asm__("a1");

    pos = *(SPos *)&obj->x;
    position = &pos;
    if (D_8009C16D != 255) {
        group = 3;
        line = 0;
        goto spawn;
    }
    progress = D_8009C175;
    if (progress == 255) {
        group = 3;
        line = 11;
        goto spawn;
    }
    if (progress == 0) {
        if (D_8009C172) {
            /* Store the helper before reading progress again. */
            *(Obj *volatile *)&obj->parent = func_800307AC(3, 3, position);
            if (D_8009C175) {
                return D_8009C175;
            }
            obj->substate2 = 2;
            *(s16 *)&obj->unkAC = 0x69;
            return 1;
        }
        if (!D_8009C30E) {
            D_8009C30E++;
            return 0;
        }
        group = 3;
        line = 2;
        goto spawn;
    }
    if (progress == 1) {
        D_8009C175 = progress + 1;
        return 0;
    }
    if (D_8009C158 == 255) {
        group = 3;
        if (D_8009C482) {
            D_8009C313 = 1;
            return 0;
        }
        line = 8;
spawn:
        obj->parent = func_800307AC(group, line, position);
        /* The separate return path keeps GCC from merging this call with line 5. */
        result = 1;
        goto done;
    }
    group = 3;
    line = 5;
    obj->parent = func_800307AC(group, line, position);
    return 1;
done:
    return result;
}
