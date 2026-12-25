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

/* Source file of the info2 overlay whose rodata starts at 0x800E791C (jtbl_800E791C).
 * The text boundary is provisional: the file starts after func_800EFB10, at or
 * before func_800EFE84. */

extern u8 D_8009C307[2], D_8009C30A[2];
extern s16 D_800FDDF4[][3];

/* Move types 13 and 14 between three stops, or update the type 15 animation. */
void func_800EFE84(Obj *obj) {
    u16 type = obj->unkB8;
    s16 index;

    switch (type) {
    case 13:
    case 14:
        index = type - 13;
        switch (obj->substate) {
        case 0: {
            u8 current = D_8009C307[index] & 3;
            u8 target = D_8009C30A[index];

            if (current != target) {
                switch (current) {
                case 0:
                    obj->substate = 3;
                    break;
                case 1:
                    if (target == 2) {
                        obj->substate = 4;
                    } else {
                        obj->substate = 6;
                    }
                    break;
                case 2:
                    obj->substate = 5;
                    break;
                }
            }
            break;
        }
        case 1:
            D_8009C307[index] = (D_8009C307[index] & 128) + 1;
            obj->substate = 0;
            break;
        case 2:
            D_8009C307[index] = 130;
            obj->substate = 0;
            break;
        case 3:
            if (D_8009C307[index] & 64) {
                g_Player.x.h.i++;
            }
            if (++obj->x.h.i == D_800FDDF4[index][1]) {
                obj->substate = 1;
            }
            break;
        case 4:
            if (D_8009C307[index] & 64) {
                g_Player.x.h.i++;
            }
            if (++obj->x.h.i == D_800FDDF4[index][2]) {
                obj->substate = 2;
            }
            break;
        case 5:
            if (D_8009C307[index] & 64) {
                g_Player.x.h.i--;
            }
            if (--obj->x.h.i == D_800FDDF4[index][1]) {
                obj->substate = 1;
            }
            break;
        case 6:
            if (D_8009C307[index] & 64) {
                g_Player.x.h.i--;
            }
            if (--obj->x.h.i == D_800FDDF4[index][0]) {
                obj->substate = 7;
            }
            break;
        case 7:
            D_8009C307[index] = 0;
            obj->substate = 0;
            break;
        }
        break;
    case 15:
        if (obj->animSelect != D_8009C309 + 13) {
            obj->animSelect = D_8009C309 + 13;
            obj->anim = D_800FDE04[obj->subtype].anims[obj->animSelect];
            Anim_ReloadCountdown(obj);
        }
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
    obj->inView = 1;
    ObjList3_Push(obj);
}

/* Initialize the character, run its update and release it. */
void func_800F026C(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        obj->unk1E = D_800FDE04[obj->subtype].unk1E;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE04[obj->subtype].idx];
        obj->unkD = 1;
        obj->anim = D_800FDE04[obj->subtype].anims[obj->animSelect];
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
        break;
    case 1:
        func_800EFE84(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeType3(obj);
        break;
    }
}

extern STypeAttr D_800FDE34[];

/* Object init from type table D_800FDE34 (see func_800EF658); a non-zero
   unkC sets unkD to 0x80. */
void func_800F03E0(Obj *obj) {
    obj->unk1E = D_800FDE34[obj->subtype].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE34[obj->subtype].idx];
    obj->unkD = 1;
    obj->anim = D_800FDE34[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->rot = 0;
    obj->brightness = 0x80;
    obj->unk8 = 0x7FC8;
    if (obj->unkB6 != 0) {
        obj->brightness = 0;
        obj->unk8 = 0x7F48;
    } else {
        obj->brightness = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->depth = -0xC;
    obj->dispatchList |= 0x80;
    if (obj->variant != 0) {
        obj->unkD = 0x80;
    }
    obj->state++;
}

/* Like func_800EF75C, but also animates once and finishes twice. */
void func_800F0500(Obj *obj) {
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
    Anim_Tick(obj);
    obj->inView = 1;
    ObjList3_Push(obj);
    obj->inView = 1;
    ObjList3_Push(obj);
}

/* Object task: 0 = init (func_800F03E0), 1 = visibility by selector,
   animate and draw twice, 2 = advance, 3 = free (Actor_FreeType3). */
void func_800F0590(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        func_800F03E0(obj);
        break;
    case 1:
        if (D_800A5403 != 0) {
            if (D_800A5403 == (u8)obj->unkB6) {
                goto show;
            }
        } else if (obj->unkB6 == 0) {
            goto show;
        }
        obj->brightness = 0;
        goto anim;
    show:
        obj->brightness = 0x80;
    anim:
        Anim_Tick(obj);
        obj->inView = 1;
        ObjList3_Push(obj);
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

/* Thin wrapper around Anim_Tick. */
void func_800F069C(void) {
    Anim_Tick();
}

extern SBoxAttr D_800FDE58[];
extern volatile u8 D_8009C269;

/* Set the character's bounds and choose its animation and brightness by mode. */
void func_800F06BC(Obj *obj) {
    u8 state, flags;
    s32 mode;

    obj->unk6C = D_800FDE58[obj->subtype].box[0];
    obj->unk6E = D_800FDE58[obj->subtype].box[1];
    obj->unk70 = D_800FDE58[obj->subtype].box[2];
    obj->unk72 = D_800FDE58[obj->subtype].box[3];
    obj->unk1E = D_800FDE58[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_800FDE58[obj->subtype].idx];
    obj->anim = D_800FDE58[obj->subtype].anims[0];
    Anim_ReloadCountdown(obj);
    state = obj->state;
    flags = obj->dispatchList;
    mode = obj->unkBA;
    obj->rot = 0;
    obj->unkD = 0;
    state++;
    obj->dispatchList = flags | 0x80;
    obj->state = state;
    switch (mode) {
    case 1:
        obj->anim = D_800FDE58[obj->subtype].anims[7];
        Anim_ReloadCountdown(obj);
        obj->unkD = 1;
        /* Keep the mode-specific stores in order before checking the progress flag. */
        *(volatile s16 *)&obj->unk8 = 0x7FC8;
        *(volatile u8 *)&obj->brightness = 127;
        if (D_8009C269) {
            obj->state = 3;
        }
        break;
    case 0:
        obj->anim = D_800FDE58[obj->subtype].anims[1];
        Anim_ReloadCountdown(obj);
        obj->brightness = 127;
        break;
    default:
        obj->brightness = 0;
        break;
    }
}

/* Object task: 0 = init (func_800F06BC), 1 = animate + update (Anim_Tick),
   2 = advance, 3 = free (Actor_FreeType2). */
void func_800F08C0(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        func_800F06BC(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        Anim_Tick(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeType2(obj);
        break;
    }
}

extern u16 D_800FDE70;
extern s16 D_800FDE74;
extern void **D_800FDE78;

/* Object init: type attributes from the D_800FDE70 entry, animation by the
   low 7 bits of unkC; bit 7 of unkC skips straight to state 3. */
void func_800F0968(Obj *obj) {
    *(u16 *)((u8 *)obj + 0x1E) = D_800FDE70;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE74];
    obj->unkD = 1;
    obj->dirFlags = 0;
    obj->unk8 = 0x7FC8;
    obj->anim = D_800FDE78[obj->variant & 0x7F];
    Anim_ReloadCountdown(obj);
    obj->brightness = 0x80;
    obj->unkA = 0xD;
    *(s8 *)&obj->depth = -0xC;
    obj->rot = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
    if (obj->variant & 0x80) {
        obj->state = 3;
    }
}

/* Marks the task (byte 1 = 1) and calls ObjList3_Push. */
void func_800F0A3C(u8 *task) {
    task[1] = 1;
    ObjList3_Push(task);
}

/* Object task: 0 = init (inlined func_800F0968), 1 = draw, 2 = advance,
   3 = free (Actor_FreeType3). */
void func_800F0A60(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        *(u16 *)((u8 *)obj + 0x1E) = D_800FDE70;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE74];
        obj->unkD = 1;
        obj->dirFlags = 0;
        obj->unk8 = 0x7FC8;
        obj->anim = D_800FDE78[obj->variant & 0x7F];
        Anim_ReloadCountdown(obj);
        obj->brightness = 0x80;
        obj->unkA = 0xD;
        *(s8 *)&obj->depth = -0xC;
        obj->rot = 0;
        obj->dispatchList |= 0x80;
        obj->state++;
        if (obj->variant & 0x80) {
            obj->state = 3;
        }
        break;
    case 1:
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

extern u8 D_8009C311;

/* Spawns the helper object (kind 2/4 the first time, counted in C311;
   kind 2/5 afterwards, or always once C15B is set). */
s32 func_800F0BAC(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (D_8009C15B == 0) {
        if (D_8009C311 == 0) {
            *(Obj **)((u8 *)obj + 0x90) = Text_CreateDefault(2, 4, &pos);
            D_8009C311++;
        } else {
            obj->parent = Text_CreateDefault(2, 5, &pos);
            obj->substate2 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x4F;
        }
    } else {
        obj->parent = Text_CreateDefault(2, 5, &pos);
    }
    return 1;
}

extern u8 D_8009C30D;

/* Probably: spawn the helper object for variant unkBA (kind 3/0, or 4/n
   with n chosen by variant and progress counter D_8009C30D); variant 1
   only sets C311 to 1 or 2 by C15B. Returns the number spawned. */
s16 func_800F0C88(Obj *obj) {
    SPos pos;
    s16 count;

    pos = *(SPos *)&obj->x;
    count = 0;
    *(s16 *)((u8 *)obj + 0xAC) = 0;
    switch (obj->unkBA) {
    case 0:
        obj->parent = Text_CreateDefault(3, 0, &pos);
        count++;
        break;
    case 1:
        /* D_8009C311, read through the game state. */
        if (((u8 *)&g_GameState)[0x671] == 0) {
            if (D_8009C15B == 0) {
                ((u8 *)&g_GameState)[0x671] = 1;
            } else {
                ((u8 *)&g_GameState)[0x671] = 2;
            }
        }
        break;
    case 2:
        obj->parent = Text_CreateDefault(4, 2, &pos);
        count++;
        break;
    case 3:
        obj->parent = Text_CreateDefault(4, 0, &pos);
        count++;
        break;
    case 4:
        obj->parent = Text_CreateDefault(4, 1, &pos);
        count++;
        break;
    case 5:
        obj->parent = Text_CreateDefault(4, 2, &pos);
        count++;
        break;
    case 6:
        obj->parent = Text_CreateDefault(4, 3, &pos);
        count++;
        break;
    case 7:
        obj->parent = Text_CreateDefault(4, 4, &pos);
        count++;
        break;
    case 8:
        switch (D_8009C30D) {
        case 0:
            obj->parent = Text_CreateDefault(4, 5, &pos);
            break;
        case 1:
            obj->parent = Text_CreateDefault(4, 0xA, &pos);
            break;
        case 2:
            obj->parent = Text_CreateDefault(4, 0x10, &pos);
            break;
        }
        count++;
        break;
    case 9:
        obj->parent = Text_CreateDefault(4, 6, &pos);
        count++;
        break;
    case 10:
        if (D_8009C30D == 0) {
            obj->parent = Text_CreateDefault(4, 7, &pos);
        } else {
            obj->parent = Text_CreateDefault(4, 0xB, &pos);
        }
        count++;
        break;
    }
    return count;
}

/* Sets animation unk2E + anim from the object's set. */
void func_800F0E48(Obj *obj, s16 anim, s16 frame) {
    s16 i = obj->dirFlags + anim;
    obj->anim = D_800FDEC0[obj->subtype].anims[i];
    Anim_Step(obj, frame);
}

/* Start the interaction and restore control immediately or after the follow-up event. */
void func_800F0EA4(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        u16 *flags = &D_800A53C6;
        s16 anim;

        g_Player.state = 1;
        g_Player.substate = 2;
        g_Player.substate2 = 0;
        g_Player.unkAC = 3;
        *flags |= 8;
        obj->unkB0 = obj->dirFlags;
        anim = obj->unk69 + 7;
        obj->dirFlags = obj->unk69 - 1;
        obj->anim = D_800FDEC0[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
        obj->onFlaggedCell = 2;
        obj->substate2++;
        if (!func_800F0C88(obj)) {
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
            goto finish;
        }
        break;
    case 2:
        Anim_Tick(obj);
        if (obj->parent->state == 2) {
            obj->parent->state = 3;
            if (!g_EventFlags[*(s16 *)((u8 *)obj + 0xAC)]) {
                Audio_StartUncachedEntry(*(s16 *)((u8 *)obj + 0xAC), 0, 0);
                obj->timer = 200;
            } else {
                obj->timer = 2;
            }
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
            /* The scalar read stays after the player flag stores. */
            obj->dirFlags = *(u16 *)((u8 *)obj + 0xB0);
        }
        break;
    }
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800F10CC(Obj *obj) {
    switch (obj->substate2) {
    case 0: {
        s16 i = obj->dirFlags;
        obj->anim = D_800FDEC0[obj->subtype].anims[i];
        Anim_Step(obj, 0);
        obj->substate2++;
    }
    case 1:
        Anim_Tick(obj);
        break;
    }
}

/* Move vertically and reverse direction on leaving the movement bounds. */
void func_800F1164(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        obj->anim = D_800FDEC0[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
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
            obj->anim = D_800FDEC0[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void func_800F1350(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags &= 0xE;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        anim = obj->dirFlags + 4;
        obj->anim = D_800FDEC0[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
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
            obj->anim = D_800FDEC0[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move diagonally with matching X and Y signs. */
void func_800F1538(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? 128 : -128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        obj->anim = D_800FDEC0[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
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
            obj->anim = D_800FDEC0[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Move diagonally with opposite X and Y signs. */
void func_800F1760(Obj *obj) {
    s16 anim;

    switch (obj->substate2) {
    case 0:
        obj->dirFlags |= 1;
        obj->velX2 = obj->dirFlags & 2 ? -128 : 128;
        obj->velY2 = obj->dirFlags & 2 ? 128 : -128;
        anim = obj->dirFlags + 4;
        obj->anim = D_800FDEC0[obj->subtype].anims[anim];
        Anim_Step(obj, 0);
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
            obj->anim = D_800FDEC0[obj->subtype].anims[anim];
            Anim_Step(obj, 0);
        }
        break;
    }
}

/* Return immediately. */
void func_800F1984(void) {
}

/* Return immediately. */
void func_800F198C(void) {
}

/* Probably: character task by unk5. 0 = act by mode unkB8 (0 = play the
   animation for unk2E, 1 to 4 = func_800F1164 to func_800F1760) and switch to 1 on contact
   (unk68); 1 = func_800F0EA4; 2 = animate. Then show or hide it by D_800A5403
   and unkB6. */
void func_800F1994(Obj *obj) {
    switch (obj->substate) {
    case 0:
        switch ((u16)obj->unkB8) {
        case 0:
            switch (obj->substate2) {
            case 0:
                obj->anim = D_800FDEC0[obj->subtype].anims[(s16)obj->dirFlags];
                Anim_Step(obj, 0);
                obj->substate2++;
                /* fall through */
            case 1:
                Anim_Tick(obj);
                break;
            }
            break;
        case 1:
            func_800F1164(obj);
            break;
        case 2:
            func_800F1350(obj);
            break;
        case 3:
            func_800F1538(obj);
            break;
        case 4:
            func_800F1760(obj);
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
        func_800F0EA4(obj);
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

extern SBoxAttr D_800FDEB8[];

/* Object init from box/type table D_800FDEB8: collision box, attributes and
   animation (by unkB4); brightness 0x7F. */
void func_800F1B50(Obj *obj) {
    obj->unk6C = D_800FDEB8[obj->subtype].box[0];
    obj->unk6E = D_800FDEB8[obj->subtype].box[1];
    obj->unk70 = D_800FDEB8[obj->subtype].box[2];
    obj->unk72 = D_800FDEB8[obj->subtype].box[3];
    obj->unk1E = D_800FDEB8[obj->subtype].unk1E;
    obj->model = D_1F8002C8[D_800FDEB8[obj->subtype].idx];
    obj->anim = D_800FDEB8[obj->subtype].anims[obj->animSelect];
    Anim_ReloadCountdown(obj);
    obj->brightness = 0x7F;
    obj->rot = 0;
    obj->unkD = 0;
    obj->dispatchList |= 0x80;
    obj->state++;
}

/* Object task: 0 = init (func_800F1B50), 1 = animate + update (func_800F1994),
   2 = advance, 3 = free (Actor_FreeType2). */
void func_800F1CA8(Obj *obj) {
    u8 state = obj->state;

    switch (state) {
    case 0:
        func_800F1B50(obj);
        break;
    case 1:
        Obj_DispatchIfVisible(obj);
        func_800F1994(obj);
        break;
    case 2:
        obj->state = state + 1;
        break;
    case 3:
        Actor_FreeType2(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800F1D50(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->dirFlags + anim;
    obj->anim = D_800FDEFC[obj->subtype].anims[(s16)i];
    Anim_Step(obj, frame);
    obj->lastAnimIndex = i;
}

extern u8 D_8009C149;
extern u8 D_8009C14A;
extern u8 D_8009C312;

/* Probably spawns a helper object at this object's position (kind 2/2 if
   C14A is set, kind 2/0 unless C149 is set, in which case it only bumps
   C312 and returns 0). Stores the spawned object as the parent link. */
s32 func_800F1DC4(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (D_8009C14A != 0) {
        obj->parent = Text_CreateDefault(2, 2, &pos);
    } else if (D_8009C149 != 0) {
        D_8009C312++;
        return 0;
    } else {
        obj->parent = Text_CreateDefault(2, 0, &pos);
    }
    return 1;
}
