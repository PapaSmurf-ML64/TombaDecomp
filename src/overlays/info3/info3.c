#include "common.h"
#include "agentS_obj.h"
#include "agentW3_info.h"

extern SAnimSet D_800EE0B0[];
extern u8 *D_800EE044;

extern u8 D_8009C189, D_8009C19C;

/* Clamp an object's coordinates against barriers enabled by progress flags. */
void func_800E77DC(Obj *obj) {
    s16 edge, limit;
    /* Keep the Y range sum separate from its low halfword for GCC. */
    u32 offset;
    register u32 dy __asm__("a1");

    if (D_8009C189 != 255 && obj->x.h.i >= 950 && obj->x.h.i <= 1000) {
        dy = (u16)obj->y.h.i + 422;
        offset = (u16)dy;
        if (offset < 20) {
            if (obj->y.h.i < -411) {
                obj->y.h.i = -422;
            } else {
                obj->y.h.i = -402;
            }
        }
    }
    if (D_8009C18C != 255 && obj->x.h.i >= 780 && obj->x.h.i <= 810) {
        dy = (u16)obj->y.h.i + 932;
        offset = (u16)dy;
        if (offset <= 90) {
            edge = -(obj->x.h.i + 92);
            if (obj->y.h.i > edge) {
                limit = edge + 10;
                if (obj->y.h.i < limit) {
                    obj->y.h.i = limit;
                }
            } else {
                limit = edge - 20;
                if (obj->y.h.i > limit) {
                    obj->y.h.i = limit;
                }
            }
        }
    }
    if (!D_8009C19C) {
        if (obj->x.h.i >= 764 && obj->x.h.i <= 878) {
            offset = (u16)obj->y.h.i;
            dy = offset + 484;
            offset = (u16)dy;
            if (offset <= 138) {
                if (obj->x.h.i < 822) {
                    obj->x.h.i = 764;
                } else {
                    obj->x.h.i = 878;
                }
            }
        }
        if (obj->x.h.i >= 1296 && obj->x.h.i <= 1358) {
            dy = (u16)obj->y.h.i + 857;
            offset = (u16)dy;
            if (offset <= 100) {
                limit = obj->x.h.i - 520;
                limit = -limit;
                if (obj->y.h.i > limit) {
                    obj->y.h.i = limit;
                }
            }
        }
        if (obj->x.h.i >= 1390 && obj->x.h.i <= 1450) {
            dy = (u16)obj->y.h.i + 772;
            offset = (u16)dy;
            if (offset <= 100) {
                limit = 712 - obj->x.h.i;
                if (obj->y.h.i < limit) {
                    obj->y.h.i = limit;
                }
            }
        }
    }
}

extern u8 D_8009C355;

/* Apply area barriers, update the object and check five event triggers. */
void func_800E79F8(Obj *obj) {
    Obj *player = &D_800A5398;

    switch (obj->unk5) {
    case 0:
        /* Word stores keep both initializers before the flag test. */
        *(s32 *)&obj->unk24 = 0;
        *(s32 *)&obj->unk20 = -0x1E00;
        if (D_8009BCA2) {
            obj->unk5++;
        }
        func_8002A334(obj);
        break;
    case 1:
        func_800E77DC(player);
        D_8007C5D4[obj->unk3](obj);
        if (D_800A53AA >= 1096 && D_800A53AA < 1144 &&
            (u16)(D_800A53AE + 1140) < 20) {
            func_80029BD8((u8 *)obj, 1, 0);
            break;
        }
        if (player->x.h.i < 153) {
            if ((u16)(player->y.h.i + 1278) < 128) {
                func_80029BD8((u8 *)obj, 1, 1);
                break;
            }
            if ((u16)(player->y.h.i + 744) < 128) {
                D_8009C355 = 1;
                func_80029BD8((u8 *)obj, 1, 2);
                break;
            }
        }
        if (player->x.h.i >= 1631 && player->x.h.i < 1703 &&
            (u16)(player->y.h.i + 720) < 20) {
            func_80029BD8((u8 *)obj, 1, 3);
            break;
        }
        if (player->x.h.i >= 1639 && player->x.h.i < 1711 &&
            (u16)(player->y.h.i + 1200) < 25) {
            func_80029BD8((u8 *)obj, 1, 4);
        }
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

/* Draw list of model parts (count at 3, pointers from 4). */
typedef struct SPartList {
    u8 pad0[3];
    u8 count;
    void *part[1];
} SPartList;
/* Model file: offset table from +4. */
typedef struct SPartFile {
    s32 pad0;
    s32 ofs[24];
} SPartFile;

/* Collect the fixed model part or the visible columns for area 3. */
void func_800E7C30(SPartList *list, SPartFile *file) {
    s16 start, end, i;
    s32 *offsets;

    if (D_8009BCCA != 3) {
        return;
    }
    offsets = file->ofs;
    switch (D_800A5403) {
    case 1:
    case 2:
        list->part[0] = (u8 *)file + offsets[22];
        list->count = 1;
        break;
    case 3:
        list->part[0] = (u8 *)file + offsets[23];
        list->count = 1;
        break;
    default:
        start = (D_1F800176 - 120) / 80;
        end = start + 8;
        if (start < 0) {
            start = 0;
        }
        if (end > 21) {
            end = 21;
        }
        for (i = start; i < end; i++) {
            list->part[list->count] = (u8 *)file + offsets[i];
            list->count++;
        }
        break;
    }
}


/* Like func_800E7EA4, but first waits for progress flag D_8009C18C to become 0xFF. */
void func_800E7D60(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C18C == 0xFF) {
            obj->unk20 = 0x10;
            obj->unk5++;
        }
        break;
    case 1:
        if (obj->unkC == 0) {
            if ((u16)(obj->unk40->h.i - D_1F80016A + 0x20) <= 0x40 &&
                (u16)(((u16 *)&obj->y)[1] - *(u16 *)&D_1F80016E + 0x30) <= 0x60) {
                obj->unk20 = 0x10;
                obj->unk5++;
            }
        } else {
            obj->unk20 = 0x10;
            obj->unk5 = obj->unk90->unk5;
        }
        break;
    case 2:
        if (obj->unkC == 0) {
            obj->unk8C += 0x40;
        } else {
            obj->unk8C -= 0x40;
        }
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    }
}


/* Type-5 decoration: when on screen (or linked to a parent) start a
   16-frame spin, turning by 0x40 per frame in the unkC direction. */
void func_800E7EA4(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (obj->unkC == 0) {
            if ((u16)(obj->unk40->h.i - D_1F80016A + 0x20) <= 0x40 &&
                (u16)(((u16 *)&obj->y)[1] - *(u16 *)&D_1F80016E + 0x30) <= 0x60) {
                obj->unk20 = 0x10;
                obj->unk5++;
            }
        } else {
            obj->unk20 = 0x10;
            obj->unk5 = obj->unk90->unk5;
        }
        break;
    case 1:
        if (obj->unkC == 0) {
            obj->unk8C += 0x40;
        } else {
            obj->unk8C -= 0x40;
        }
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    case 2:
        break;
    }
}

/* Like func_800E7EA4, but first waits for progress flag D_8009C189 to become 0xFF. */
void func_800E7FAC(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C189 == 0xFF) {
            obj->unk20 = 0x10;
            obj->unk5++;
        }
        break;
    case 1:
        if (obj->unkC == 0) {
            if ((u16)(obj->unk40->h.i - D_1F80016A + 0x20) <= 0x40 &&
                (u16)(((u16 *)&obj->y)[1] - *(u16 *)&D_1F80016E + 0x30) <= 0x60) {
                obj->unk20 = 0x10;
                obj->unk5++;
            }
        } else {
            obj->unk20 = 0x10;
            obj->unk5 = obj->unk90->unk5;
        }
        break;
    case 2:
        if (obj->unkC == 0) {
            obj->unk8C += 0x40;
        } else {
            obj->unk8C -= 0x40;
        }
        if (--obj->unk20 == -1) {
            obj->unk5++;
        }
        break;
    }
}

/* Object task for decorations: 0 = init rotation from unk2E, 1 = animate
   and run the per-type update (types 2, 5, 6), 3 = free. */
void func_800E80F0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk84 = 0;
        obj->unk88 = 0;
        obj->unk8C = obj->unk2E << 9;
        break;
    case 1:
        if (D_800A5403 == 0) {
            func_80022E44(obj);
            switch (obj->unk3) {
            case 2:
                func_800E7D60(obj);
                break;
            case 5:
                func_800E7EA4(obj);
                break;
            case 6:
                func_800E7FAC(obj);
                break;
            }
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Object task: 0 = skip straight to 3 if D_8009C19C is set, 1 = animate
   unless a character is selected, 3 = free (func_800187D4). */
void func_800E8208(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (D_8009C19C != 0) {
            obj->unk4 = 3;
        } else {
            obj->unk4 = state + 1;
        }
        break;
    case 1:
        if (D_800A5403 == 0) {
            func_80022E44(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

/* Object task: 0 = activate (unk0 = 2), 1 = animate unless a character is
   selected, 3 = free (func_800187D4). */
void func_800E82BC(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk4 = state + 1;
        obj->unk0 = 2;
        break;
    case 1:
        if (D_800A5403 == 0) {
            func_80022E44(obj);
        }
        break;
    case 2:
        break;
    case 3:
        func_800187D4(obj);
        break;
    }
}

extern u8 D_800118F0[];
extern void *D_80010814;
extern s32 D_1F8002F0[];
extern u8 D_800EE034[];

/* Probably: player setup. Point D_8009B698 at the state block after the
   object, reset it, pick the variant and facing from progress flags, set the
   default animation and enter state 1 (state 4, substate 5 when
   D_8009C618 is 3). */
void func_800E8358(Obj *obj) {
    u8 *state;
    u8 *p;
    u8 unused[8]; /* Preserve the original stack frame. */

    /* Pointer-cast stores below keep GCC from moving later global loads
       above them; struct-field accesses keep the remaining order. */
    D_8009B698 = (u8 *)obj + 0xF8;
    if (obj->unk5 == 0) {
        obj->unk24 = D_800118F0;
        func_800229FC(obj);
        state = D_8009B698;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
        }
        *(s16 *)(state + 0x14) = 0;
        *(s16 *)((u8 *)obj + 0x1E) = 0;
        ((ObjViewC2 *)&D_800A5398)->unkC2 = D_8009C61B;
        D_800A5398.unk8 = D_8007D5BC[D_8009BCF8][0];
        ((ObjViewC2 *)&D_800A5398)->unkC4 = D_8007D5BE[D_8009C61B][0];
        p = D_8009B698;
        *(u16 *)(p + 0x28) = 0xFFFF;
        *(u16 *)(p + 0x2A) = 0xFFFF;
        *(u16 *)(p + 0x2E) = 0xFFFF;
        p[0] = 0;
        obj->unk1 = 1;
        obj->unkA = 1;
        obj->unkA5 = 0;
        *(s16 *)((u8 *)obj + 0xB0) = 0;
        *(s16 *)((u8 *)obj + 0x80) = 0;
        *(s16 *)((u8 *)obj + 0x82) = 0;
        *(s16 *)((u8 *)obj + 0xB2) = 0;
        obj->unk6B = 1;
        obj->unk9D = 0;
        obj->unk3 = 0;
        D_8009C25F = 0;
        if (D_8009C26E) {
            obj->unk3 = 1;
        }
        if (D_8009C36E) {
            obj->unk3 = 2;
        }
        obj->unk2E = D_800EE034[((GameStateView4A *)&D_8009BCA0)->unk4A];
        if (((GameStateView4A *)&D_8009BCA0)->unk4A) {
            obj->unk2E = 4;
        }
        obj->unk9A = D_8009BCA0.unk38;
        obj->unk98 = D_8009BCA0.unk38;
        obj->unkF = -8;
        obj->unk3C = D_1F8002F0[0];
        obj->unk24 = D_80010814;
        func_800229FC(obj);
        D_800A5403 = 0;
        obj->unk5 = 0x63;
        obj->unk4 = 1;
        obj->unk6 = 0;
        obj->unk2E = 6;
        if (D_8009BCA0.unk978 == 3) {
            obj->unk4 = 4;
            obj->unk5 = 5;
            obj->unk6 = 0;
            obj->unk7 = 0;
        }
    }
}

s32 rand(void);
extern void *D_80010850[];
extern void *D_8001086C[];
extern void *D_80010860[];

/* Idle animation by D_8009C377: pick a facing column from unk2E, then start
   animation 0x5A (randomly), 0x5B or 0x5C when it is not already playing,
   and advance the animation. */
void func_800E8560(Obj *obj) {
    s16 column;

    /* One assignment per case: the extra references give column the
       first callee-saved register. */
    switch (obj->unk2E & 7) {
    case 0:
        column = 1;
        break;
    case 1:
        column = 1;
        break;
    case 2:
        column = 0;
        break;
    case 3:
        column = 1;
        break;
    case 4:
        column = 1;
        break;
    case 5:
        column = 1;
        break;
    case 6:
        column = 2;
        break;
    case 7:
        column = 1;
        break;
    }
    switch (D_8009C377) {
    case 1:
    case 5:
        if ((rand() & 0x3F) == 0) {
            *(u16 *)(D_8009B698 + 0x2C) = 0x5A;
            if (*(u16 *)(D_8009B698 + 0x2E) != 0x5A) {
                obj->unk24 = D_80010850[column];
                func_800229FC(obj);
                *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
            }
        }
        if (func_80022A50(obj)) {
            *(u16 *)(D_8009B698 + 0x2E) = 0xFF;
        }
        break;
    case 2:
        *(u16 *)(D_8009B698 + 0x2C) = 0x5B;
        if (*(u16 *)(D_8009B698 + 0x2E) != 0x5B) {
            obj->unk24 = D_8001086C[column];
            func_800229FC(obj);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        func_80022A50(obj);
        break;
    case 3:
        *(u16 *)(D_8009B698 + 0x2C) = 0x5B;
        if (*(u16 *)(D_8009B698 + 0x2E) != 0x5B) {
            obj->unk24 = D_8001086C[column];
            func_800229FC(obj);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        func_80022A50(obj);
        break;
    case 4:
        *(u16 *)(D_8009B698 + 0x2C) = 0x5C;
        if (*(u16 *)(D_8009B698 + 0x2E) != 0x5C) {
            obj->unk24 = D_80010860[column];
            func_800229FC(obj);
            *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
        }
        func_80022A50(obj);
        break;
    }
}

extern void *D_80010818, *D_8001081C, *D_80010820, *D_80010824, *D_80010828,
    *D_8001082C, *D_80010830, *D_80010834, *D_80010838, *D_8001083C,
    *D_80010840, *D_80010844, *D_80010848, *D_8001084C;

/* Set the animation for mode (0 to 2, others like 0) and the facing
   direction dir & 7, then start it. */
void func_800E8758(Obj *obj, s16 mode, u16 dir) {
    switch (mode) {
    case 0:
        switch (dir & 7) {
        case 0:
            obj->unk24 = D_8001081C;
            break;
        case 1:
            obj->unk24 = D_80010818;
            break;
        case 2:
            obj->unk24 = D_80010814;
            break;
        case 3:
            obj->unk24 = D_80010818;
            break;
        case 4:
            obj->unk24 = D_8001081C;
            break;
        case 5:
            obj->unk24 = D_80010820;
            break;
        case 6:
            obj->unk24 = D_80010824;
            break;
        case 7:
            obj->unk24 = D_80010820;
            break;
        }
        break;
    case 1:
        switch (dir & 7) {
        case 0:
            obj->unk24 = D_80010830;
            break;
        case 1:
            obj->unk24 = D_8001082C;
            break;
        case 2:
            obj->unk24 = D_80010828;
            break;
        case 3:
            obj->unk24 = D_8001082C;
            break;
        case 4:
            obj->unk24 = D_80010830;
            break;
        case 5:
            obj->unk24 = D_80010834;
            break;
        case 6:
            obj->unk24 = D_80010838;
            break;
        case 7:
            obj->unk24 = D_80010834;
            break;
        }
        break;
    case 2:
        switch (dir & 7) {
        case 0:
            obj->unk24 = D_80010844;
            break;
        case 1:
            obj->unk24 = D_80010840;
            break;
        case 2:
            obj->unk24 = D_8001083C;
            break;
        case 3:
            obj->unk24 = D_80010840;
            break;
        case 4:
            obj->unk24 = D_80010844;
            break;
        case 5:
            obj->unk24 = D_80010848;
            break;
        case 6:
            obj->unk24 = D_8001084C;
            break;
        case 7:
            obj->unk24 = D_80010848;
            break;
        }
        break;
    default:
        switch (dir & 7) {
        case 0:
            obj->unk24 = D_8001081C;
            break;
        case 1:
            obj->unk24 = D_80010818;
            break;
        case 2:
            obj->unk24 = D_80010814;
            break;
        case 3:
            obj->unk24 = D_80010818;
            break;
        case 4:
            obj->unk24 = D_8001081C;
            break;
        case 5:
            obj->unk24 = D_80010820;
            break;
        case 6:
            obj->unk24 = D_80010824;
            break;
        case 7:
            obj->unk24 = D_80010820;
            break;
        }
        break;
    }
    func_800229FC(obj);
}

/* Set the state-block animation id from unk2E (plus 0x10 while the
   button in D_1F8003C4 is held) and, when it changed, start the matching
   animation for direction unk2E. */
void func_800E8A20(Obj *obj) {
    if (D_8009C9D8[0] & D_1F8003C4) {
        u16 id;

        id = obj->unk2E + 0x10;
        *(u16 *)(D_8009B698 + 0x2C) = id;
        if (id == *(u16 *)(D_8009B698 + 0x2E)) {
            return;
        }
        switch (obj->unk2E) {
        case 0:
            obj->unk24 = D_80010844;
            break;
        case 1:
            obj->unk24 = D_80010840;
            break;
        case 2:
            obj->unk24 = D_8001083C;
            break;
        case 3:
            obj->unk24 = D_80010840;
            break;
        case 4:
            obj->unk24 = D_80010844;
            break;
        case 5:
            obj->unk24 = D_80010848;
            break;
        case 6:
            obj->unk24 = D_8001084C;
            break;
        case 7:
            obj->unk24 = D_80010848;
            break;
        case 8:
            obj->unk24 = D_8001081C;
            break;
        case 9:
            obj->unk24 = D_80010818;
            break;
        case 10:
            obj->unk24 = D_80010814;
            break;
        case 11:
            obj->unk24 = D_80010818;
            break;
        case 12:
            obj->unk24 = D_8001081C;
            break;
        case 13:
            obj->unk24 = D_80010820;
            break;
        case 14:
            obj->unk24 = D_80010824;
            break;
        case 15:
            obj->unk24 = D_80010820;
            break;
        }
    } else {
        u16 id;

        id = obj->unk2E;
        *(u16 *)(D_8009B698 + 0x2C) = id;
        if (id == *(u16 *)(D_8009B698 + 0x2E)) {
            return;
        }
        switch (obj->unk2E) {
        case 0:
            obj->unk24 = D_80010830;
            break;
        case 1:
            obj->unk24 = D_8001082C;
            break;
        case 2:
            obj->unk24 = D_80010828;
            break;
        case 3:
            obj->unk24 = D_8001082C;
            break;
        case 4:
            obj->unk24 = D_80010830;
            break;
        case 5:
            obj->unk24 = D_80010834;
            break;
        case 6:
            obj->unk24 = D_80010838;
            break;
        case 7:
            obj->unk24 = D_80010834;
            break;
        case 8:
            obj->unk24 = D_8001081C;
            break;
        case 9:
            obj->unk24 = D_80010818;
            break;
        case 10:
            obj->unk24 = D_80010814;
            break;
        case 11:
            obj->unk24 = D_80010818;
            break;
        case 12:
            obj->unk24 = D_8001081C;
            break;
        case 13:
            obj->unk24 = D_80010820;
            break;
        case 14:
            obj->unk24 = D_80010824;
            break;
        case 15:
            obj->unk24 = D_80010820;
            break;
        }
    }
    func_800229FC(obj);
    *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
}

s32 func_800EB858();
extern u8 D_8009C19D;

/* Controller-driven movement (like info func_800E8384) plus two
   position triggers for cue 0x91 once D_8009C19C is set. */
void func_800E8CE4(Obj *obj) {
    if (D_8009BCA2 != 0) {
        u8 phase = obj->unk6;

        obj->unkAC = 0;
        switch (phase) {
        case 0:
            obj->unk6 = phase + 1;
            /* fall through */
        case 1: {
            u16 direction;
            s32 speed;

            func_800E8A20(obj);
            func_80022A50(obj);
            direction = obj->unk2E;
            if (direction & 8) {
                obj->unkB2 = 0;
                obj->unkB6 = 0;
            } else {
                obj->unkB6 = (direction & 7) << 5;
                speed = D_8009C9D8[0] & D_1F8003C4;
                if (speed == 0) {
                    speed = 0x180;
                } else {
                    speed = 0x280;
                }
                obj->unkB2 = speed;
            }
            func_8002273C(obj, (s16)obj->unkB6, obj->unkB2);
            func_80022874(obj);
            if (D_8009C19C != 0 && D_8009C19D != 0xFF) {
                if ((u16)(obj->unk40->h.i - 0x546) < 0x64 &&
                    (u16)(obj->y.h.i + 0x2FF) < 0x20) {
                    func_8001E31C(0x91, 1);
                }
                if ((u16)(obj->unk40->h.i - 0x334) < 0x46 &&
                    (u16)(obj->y.h.i + 0x190) < 0x20) {
                    func_8001E31C(0x91, 1);
                }
            }
            func_800EB858(obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
            if (obj->unk2E & 8) {
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        }
        }
        if (obj->unkAC >= 2) {
            obj->unkAC = 0;
            obj->unk5 = 2;
            obj->unk6 = 0;
        } else if (D_1F8001FC & D_1F8003C4) {
            obj->unkAC = 1;
            obj->unk2E |= 8;
        }
    }
}

extern u8 D_8009C1BD, D_8009C1BF;

/* Event start: 0 = reset movement and face the current direction, 1 = idle;
   while D_8009BCA8 is set, run the action for event D_8009BCA9 (flag
   updates, the descent in state 4, or the timed sequence in state 1). */
void func_800E8EF8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unkA4 = 0;
        obj->unkA5 = 0;
        obj->unkA7 = 0;
        obj->unk9C = 0;
        obj->unkB2 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        D_8009B698[8] = 0;
        *(s16 *)(D_8009B698 + 0x20) = 0;
        obj->unk8C = 0;
        obj->unkE0 = 0;
        obj->unk22 = 0;
        obj->unk2E |= 8;
        func_800E8A20(obj);
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        if (D_8009BCA8 == 0) {
            break;
        }
        switch (D_8009BCA9) {
        case 15:
            D_8009C1BD = 5;
            func_80029944(D_8009BCA9, 1);
            D_8009BCA8 = 0;
            break;
        case 17:
            D_8009C1BF = 4;
            func_80029944(D_8009BCA9, 1);
            D_8009BCA8 = 0;
            break;
        case 3:
        case 10:
        case 16:
        case 18:
        case 150:
            D_8009BCA8 = 0;
            break;
        case 9:
            D_8009C619 = 0;
            D_8009BCA8 = 0;
            break;
        case 154:
            D_8009C27B = 0;
            D_8009BCA8 = 0;
            break;
        case 5:
        case 124:
        case 151:
        case 152:
            D_8009BCA8 = 0;
            obj->unk4 = 4;
            obj->unk5 = 4;
            obj->unk6 = 0;
            obj->unk7 = 1;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009C618 = 3;
            break;
        case 7:
            D_8009BCA8 = 0;
            obj->unk4 = 4;
            obj->unk5 = 4;
            obj->unk6 = 0;
            obj->unk7 = 0;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009C618 = 3;
            func_80029944(D_8009BCA9, 1);
            break;
        case 149:
            func_80029944(D_8009BCA9, 1);
            func_80031124(0x27, 2);
            func_8001E31C(0x7D, 1);
            D_8009BCA8 = 0;
            break;
        case 14:
            obj->unk0 = 4;
            obj->unkA4 = 0;
            obj->unkA5 = 0;
            obj->unk9C = 1;
            obj->unk1 = 1;
            obj->unkA7 = 0;
            obj->unk0 = 4;
            obj->unkB2 = 0;
            obj->unk7C = 0;
            obj->unk7E = 0;
            *(s16 *)(D_8009B698 + 0x20) = 0;
            obj->unk20 = 0x1E;
            /* Pointer-cast stores stay ahead of the flag writes. */
            *(s32 *)((u8 *)obj + 0x8C) = 0;
            *(s16 *)((u8 *)obj + 0x22) = 0;
            D_8009C618 = 3;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            obj->unk5 = 0x30;
            obj->unk8C = 0;
            obj->unk4 = 1;
            obj->unk6 = 2;
            obj->unk7 = 0;
            break;
        }
        break;
    }
}

extern u8 D_8009BCDD;

/* Start the timed animation, play its cue and request a task transition. */
void func_800E91B4(Obj *obj) {
    u8 unused; /* Preserve the original stack frame. */

    switch (obj->unk6) {
    case 0: {
        u8 *playerState = D_8009B698;

        *(s16 *)(playerState + 0x20) = 0;
        *(s16 *)(playerState + 0x2E) = 0xFF;
        func_800E8A20(obj);
        /* Scalar stores preserve initialization order and all three rotation clears. */
        *(s16 *)((u8 *)obj + 0x20) = 30;
        *(volatile s32 *)&obj->unk8C = 0;
        *(s16 *)((u8 *)obj + 0xE0) = 0;
        *(s16 *)((u8 *)obj + 0x22) = 0;
        *(volatile s32 *)&obj->unk8C = 0;
        *(s16 *)((u8 *)obj + 0x7C) = 0;
        *(s16 *)((u8 *)obj + 0x7E) = 0;
        D_8009C618 = 3;
        obj->unk8C = 0;
        func_80020C00(1);
        goto advance;
    }
    case 1:
        if (obj->unk7 && (D_1F8001F8 & 3) == 0) {
            func_8001FFE8(0x16);
        }
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 0x100;
        obj->unk7E -= 0x30;
        if (--obj->unk20 <= 0) {
            /* The scalar store keeps the timer reset ahead of the flag write. */
            *(s16 *)((u8 *)obj + 0x20) = 0x3C;
            D_8009BCDD = 3;
        advance:
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 0x100;
        obj->unk7E -= 0x30;
        if (obj->unk20 != 0 && --obj->unk20 <= 0) {
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        break;
    }
}

/* Initialize movement, descend to the target Y and restore control on landing. */
void func_800E935C(Obj *obj) {
    u8 *state;
    Obj *effect;
    s16 target;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 4;
        func_800242AC((u8 *)obj);
        obj->unkF = -12;
        /* The pointer and the two animation values use v0 in succession.
           Distinct widths keep GCC from merging the two initializers. */
        {
            register u8 *prev __asm__("v0") = D_8009B698;
            obj->unk8C = 0;
            prev[8] = 0;
            state = D_8009B698;
            *(u16 *)(prev + 0x20) = 0;
        }
        *(u16 *)(state + 0x2E) = 0xFFFF;
        *(u16 *)(state + 0x28) = 0xFFFF;
        *(u16 *)(state + 0x2A) = 0xFFFF;
        obj->unkA4 = 0;
        obj->unkA5 = 0;
        obj->unk9C = 2;
        obj->unkAC = 0;
        obj->unkA7 = 0;
        obj->unkB2 = 0;
        obj->unk7C = 0;
        obj->unk7E = 0x1000;
        *(s16 *)(D_8009B698 + 0x20) = 0;
        obj->unk1 = 1;
        state = D_8009B698;
        {
            register u16 facing __asm__("v0") = 14;
            obj->unk2E = facing;
        }
        {
            register s32 animation __asm__("v0") = 14;
            obj->unkB2 = 0;
            obj->unk7C = 0;
            obj->unk8C = 0;
            obj->unk22 = 0;
            *(u16 *)(state + 0x2C) = animation;
        }
        func_800E8A20(obj);
        D_8009BCAA = 1;
        D_8009BCA7 = 1;
        obj->unk6++;
        if (D_8009C361) {
            effect = func_80018354();
            if (effect) {
                effect->unk0 = 2;
                effect->unk2 = 0x54;
                effect->unk3 = 1;
            }
            obj->unk6 = 3;
        }
        break;
    case 1:
        func_80022A50(obj);
        D_8009B698[8] = 1;
        obj->unk9E = 0;
        obj->unkB0 = 0;
        obj->unkB6 = 0;
        obj->unk7E -= 0x3000;
        if (obj->unk7E < 0x200) {
            obj->unk7E = 0x200;
        }
        func_80022924(obj);
        target = *(s16 *)((u8 *)obj + 0xF2);
        if (obj->y.h.i >= target) {
            obj->y.h.i = target;
            func_800200EC(0x1C, 0x7F);
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk0 = 1;
        obj->unkF = -8;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        D_8009BCA2 = 1;
        D_8009C618 = 0;
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        break;
    }
}

/* Advance the timed object sequence and request the task transition. */
void func_800E95A4(Obj *obj) {
    /* Preserve the original local stack space. */
    u8 unused;

    switch (obj->unk6) {
    case 0: {
        u8 state;

        obj->unk0 = 4;
        *(s16 *)(D_8009B698 + 0x20) = 0;
        state = obj->unk6;
        /* Keep both rotation clears emitted by the original. */
        *(volatile s32 *)&obj->unk8C = 0;
        obj->unkE0 = 0;
        obj->unk20 = 0x1E;
        obj->unk22 = 0;
        *(volatile s32 *)&obj->unk8C = 0;
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk6 = state + 1;
        break;
    }
    case 1:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 0x100;
        obj->unk7E -= 0x30;
        if (--obj->unk20 <= 0) {
            /* The scalar store keeps the timer reset ahead of the flag write. */
            *(s16 *)((u8 *)obj + 0x20) = 0x3C;
            D_8009BCDD = 3;
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 0x100;
        obj->unk7E -= 0x30;
        if (obj->unk20 != 0 && --obj->unk20 <= 0) {
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        break;
    }
}

void func_800227A4(Obj *obj, s32 angle, s32 speed);

/* Player mode dispatcher by unk5: 0 = idle animation, 1 = timed pose,
   2 = timed walk in direction unk2E, 3 = stand facing, 4 and 5 = the
   scripted sequences func_800E91B4 / func_800E935C, 6 = set unk1. */
void func_800E9708(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C377 != 0) {
            func_800E8560(obj);
            break;
        }
        if (obj->unk0 == 5) {
            func_80022A50(obj);
            break;
        }
        *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
        func_800E8A20(obj);
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
            func_800E8A20(obj);
            obj->unk9E = 1;
            obj->unk6++;
            /* fall through */
        case 1:
            func_80022A50(obj);
            if (--obj->unk20 <= 0) {
                obj->unk9E = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    case 2:
        obj->unkAC = 0;
        switch (obj->unk6) {
        case 0:
            *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E &= 7;
            func_800E8A20(obj);
            obj->unk9E = 1;
            obj->unk6++;
            /* fall through */
        case 1:
            func_80022A50(obj);
            {
                u16 dir = obj->unk2E;

                obj->unkB6 = (dir & 7) << 5;
                func_800227A4(obj, (dir & 7) << 5, obj->unkB2);
            }
            func_80022874(obj);
            func_800EB858(obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
            if (--obj->unk20 <= 0) {
                obj->unk9E = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
            break;
        }
        break;
    case 3:
        obj->unkAC = 0;
        switch (obj->unk6) {
        case 0:
            *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
            func_800E8A20(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            if (D_8009C377 != 0) {
                func_800E8560(obj);
            } else {
                func_800E8A20(obj);
            }
            break;
        }
        break;
    case 4:
        func_800E91B4(obj);
        break;
    case 5:
        func_800E935C(obj);
        break;
    case 6:
        obj->unk1 = 1;
        break;
    case 7:
        break;
    }
}

/* NONMATCHING notes: 43/336 words differ (draft kept by W3): the state switch matches, but the stack frame is 16 bytes too large and the rectangle loop reads its first X bound at a different point. */
INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800E9990);

/* The signed size makes this a non-builtin declaration, so GCC emits the
   call instead of an inline copy. */
void *memcpy(void *, const void *, s32);
void func_800288C4(void);
void func_800E9990(Obj *obj);
extern u16 D_1F8001FE;
extern u8 D_8009EB58[];

/* Player task: save the pad state, apply the fallback preset for variants
   1 and 2, reset an out-of-range D_8009C618, run the state (0 = setup,
   1 = func_800E9990, 2 = to state 3, 4 = mode dispatcher), publish the
   camera target and restore the pad state. */
void func_800E9ED0(Obj *obj) {
    u16 pad[4];
    u16 pressed, released;

    memcpy(pad, (u16 *)D_8009C9D8, 8);
    pressed = D_1F8001FC;
    released = D_1F8001FE;
    if (obj->unk3 == 1) {
        D_800A5398.unk8 = D_8007D5BC[4][0];
        D_800A545C = D_8007D5BC[4][1];
    }
    if (obj->unk3 == 2) {
        D_800A5398.unk8 = D_8007D5BC[4][0];
        D_800A545C = D_8007D5BC[4][1];
    }
    {
        s8 *mode = &D_8009C618;

        if (*mode >= 5) {
            *mode = 0;
        } else if (*mode < 3) {
            *mode = 0;
        }
    }
    if (D_8009EB58[0] == 0 && D_8009C978 == 7) {
        func_800288C4();
    }
    switch (obj->unk4) {
    case 0:
        func_800E8358(obj);
        break;
    case 1:
        func_800E9990(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 4:
        func_800E9708(obj);
        break;
    case 3:
        break;
    }
    /* Pointer reads keep each load after the previous camera store. */
    D_1F80016A = (*(s16 **)((u8 *)obj + 0x40))[1];
    D_1F80016E = *(s16 *)((u8 *)obj + 0x16);
    D_1F800172 = (*(s16 **)((u8 *)obj + 0x44))[1];
    memcpy((u16 *)D_8009C9D8, pad, 8);
    D_1F8001FC = pressed;
    D_1F8001FE = released;
}

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EA094);

INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EAAC8);

/* NONMATCHING notes: 92/156 words differ: the selection sort matches in shape, but the list index and object pointers use different registers and the stack address adds take their operands in the other order. */
INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EAFA8);

extern u16 *D_1F800390;

/* Map task: 0 = read the map header and 40 KB of cell flags into
   0x80124000, 1 = idle, 2 = advance, 3 = free. */
void func_800EB218(Obj *obj) {
    u8 state = obj->unk4;
    u16 *hdr;
    u8 *src;
    s32 i;

    switch (state) {
    case 0:
        hdr = D_1F800390;
        D_800A39D0.w = hdr[0];
        D_800A39D0.h = hdr[1];
        D_800A39D0.w4 = hdr[0] >> 2;
        D_800EE044 = (u8 *)0x80124000; /* fixed map-flag buffer, no symbol in the original */
        D_800A39D0.h4 = hdr[1] >> 2;
        src = (u8 *)(hdr + 2);
        for (i = 0; i < 0x9FF0; i++) {
            D_800EE044[i] = *src++;
        }
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_800188D0(obj);
        break;
    }
}

/* Separate overlapping objects and stop the search on a facing contact. */
void func_800EB324(Obj *player, Obj *obj) {
    u16 offset;
    s16 dx, dy, x, y, width, height;

    dx = player->x.h.i - obj->x.h.i;
    x = obj->unk6C + player->unk6C;
    if ((u16)(dx + x) > obj->unk6E + player->unk6E) {
        return;
    }
    if (obj->unk9C == 1) {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->unk70 + player->unk70 + 8;
        offset = dy + y;
        if (offset > player->unk72 + obj->unk72 + 16) {
            return;
        }
    } else {
        dy = player->y.h.i - obj->y.h.i;
        y = obj->unk70 + player->unk70;
        offset = dy + y;
        if (offset > player->unk72 + obj->unk72) {
            return;
        }
    }
    width = x;
    if (dx < 0) {
        dx = -dx;
        x = -x;
    } else {
        x = width = (obj->unk6E - obj->unk6C) + (player->unk6E - player->unk6C);
    }
    height = y;
    if (dy < 0) {
        dy = -dy;
        y = -y;
    } else {
        y = height = (obj->unk72 - obj->unk70) + (player->unk72 - player->unk70);
    }
    if (obj->unk9C == 1 || width - dx < height - dy) {
        player->x.h.i = obj->x.h.i + x;
        if (x < 0) {
            player->unk69 = 1;
            obj->unk69 = 3;
        } else {
            player->unk69 = 3;
            obj->unk69 = 1;
        }
    } else if (y <= 0) {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->unk69 = 4;
        obj->unk69 = 2;
        if (obj->unk2 == 0x45) {
            obj->unkF = -12;
        }
    } else {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->unk69 = 2;
        obj->unk69 = 4;
        if (obj->unk2 == 0x45) {
            obj->unkF = -3;
        }
    }
    if (!(obj->unk0 & 2) && player->unkAC == 1 &&
        player->unk69 == ((player->unk2E & 7) >> 1) + 1) {
        player->unkAC = 2;
        obj->unk68 = 1;
        player->unk90 = obj;
        D_1F80019E = 0;
    }
}

extern u8 D_1F8001A5, D_800A5401;
extern s16 *D_800A53BC;
extern s16 D_800EE00C[][4];
extern s16 D_1F800246;
extern Obj **D_1F80021C;

/* Load the player bounds and process active contacts from the collision queue. */
void func_800EB5B8(void) {
    if (!D_1F8001A5) {
        s16 *bounds = D_800EE00C[D_800A53BC[1]];
        Obj *player = &D_800A5398;

        D_800A5404 = *bounds++;
        D_800A5406 = *bounds++;
        D_800A5408 = *bounds++;
        D_800A540A = *bounds;

        if (!D_8009BCAA) {
            s32 active = player->unk0;
            if (active < 4 && active && D_8009BCA2) {
                Obj **entry = D_1F80021C;

                D_800A5401 = 0;
                D_1F80019E = D_1F800246;
                while (D_1F80019E != 0) {
                    Obj *other = *entry++;
                    u8 type;

                    --D_1F80019E;
                    if (other->unk0 & 1) {
                        type = other->unk2;
                        switch (type) {
                        case 0x44:
                        case 0x45:
                        case 0x4C:
                            func_800EB324(player, other);
                            break;
                        }
                    }
                }
            }
        }
    }
}

/* Push the object outside its eight-pixel cell along the selected axis. */
void func_800EB728(Obj *obj, s16 x, s16 y, s16 flags) {
    s16 nextX = x;
    s16 nextY = y;
    s16 dx = x & 7;
    s16 dy = y & 7;
    s16 quadrant = dx >= 4;

    if (dy >= 4) {
        quadrant |= 2;
    }
    /* Narrow the adjusted coordinates before subtracting the cell offsets. */
    switch (quadrant) {
    case 0:
        if (!(flags & 2)) {
            nextY = (s16)(y - 1) - dy;
            obj->y.h.i = (s16)(obj->y.h.i - 1) - dy;
        } else {
            nextX = (s16)(x - 1) - dx;
            obj->x.h.i = (s16)(obj->x.h.i - 1) - dx;
        }
        break;
    case 1:
        if (!(flags & 2)) {
            nextY = (s16)(y - 1) - dy;
            obj->y.h.i = (s16)(obj->y.h.i - 1) - dy;
        } else {
            nextX = (s16)(x + 8) - dx;
            obj->x.h.i = (s16)(obj->x.h.i + 8) - dx;
        }
        break;
    case 2:
        if (!(flags & 2)) {
            nextY = (s16)(y + 8) - dy;
            obj->y.h.i = (s16)(obj->y.h.i + 8) - dy;
        } else {
            nextX = (s16)(x - 1) - dx;
            obj->x.h.i = (s16)(obj->x.h.i - 1) - dx;
        }
        break;
    case 3:
        if (!(flags & 2)) {
            nextY = (s16)(y + 8) - dy;
            obj->y.h.i = (s16)(obj->y.h.i + 8) - dy;
        } else {
            nextX = (s16)(x + 8) - dx;
            obj->x.h.i = (s16)(obj->x.h.i + 8) - dx;
        }
        break;
    }
    D_1F800070 = nextX;
    D_1F800074 = nextY;
}

/* NONMATCHING notes: 167/170 words differ (draft kept by W3): from the prologue on, the raw X copy and the sign-extended X are in swapped registers. */
INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EB858);

/* Sets unk68 if the map cell at (x, y + 0x540) has flag 0x80. */
void func_800EBAF8(Obj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
        s32 row = ((y + 0x540) >> 3) * D_800A39D0.w;
        u8 cell = D_800EE044[(s16)((x >> 3) + row)];
        obj->unk68 = 0;
        if (cell & 0x80) {
            obj->unk68 = 1;
        }
    }
}

extern void *D_800F0780[][8];
extern u8 D_800EE048[][2];

/* Set the animation and activate the event when its required flag is set. */
void func_800EBB6C(Obj *obj) {
    u8 phase = obj->unk6;

    switch (phase) {
    case 0: {
        s32 variant = obj->unkC;

        obj->unk6 = phase + 1;
        obj->unk68 = 0;
        obj->unk24 = D_800F0780[variant][0];
        func_800229FC(obj);
        break;
    }
    case 1:
        if (obj->unk68) {
            s32 ready;

            switch (obj->unkC) {
            case 0:
                ready = D_8009C412;
                break;
            case 1:
                ready = D_8009C430;
                break;
            case 2:
                ready = D_8009C438;
                break;
            case 3:
                ready = D_8009C439;
                break;
            default:
                func_80031124(0, 2);
                ready = 0;
                break;
            }
            if (ready) {
                s32 subtype = obj->unk3;

                if (subtype == 7) {
                    func_80031124(0x4E, 0);
                    func_80029548(300000);
                    func_8001E31C(0xA1, 1);
                } else {
                    func_80029788(D_800EE048[subtype][0], D_800EE048[subtype][1], 1);
                }
                func_8002367C(obj->unk6B);
                obj->unk5 = 2;
                obj->unk6 = 0;
            }
            D_800A5444 = 0;
            D_800A539D = 0;
            D_800A539E = 0;
        }
        obj->unk68 = 0;
        break;
    }
}


/* Set up the event sprite and update its animation and visibility. */
void func_800EBD20(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        s32 variant;

        obj->unk4 = state + 1;
        ((volatile Obj *)obj)->unk1E = 15;
        model = D_1F8002F8[0];
        variant = ((volatile Obj *)obj)->unkC;
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 13;
        obj->unk72 = 29;
        obj->unkD = 0;
        obj->unkF = -10;
        obj->unk3C = model;
        obj->unk24 = D_800F0780[variant][0];
        func_800229FC(obj);
        break;
    }
    case 1:
        func_80022E44(obj);
        switch (obj->unk5) {
        case 0:
            func_800EBB6C(obj);
            break;
        case 2: {
            u8 phase = obj->unk6;

            if (phase == 0) {
                s32 variant = obj->unkC;

                obj->unk6 = phase + 1;
                obj->unk24 = D_800F0780[variant][4];
                func_800229FC(obj);
            }
            break;
        }
        }
        if (D_800A5403 != 0) {
            obj->unk1 = 0;
        } else {
            obj->unk1 = 1;
        }
        break;
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_800F0780[obj->unkC][0];
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800EBED4(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;
    obj->unk24 = D_800EE0B0[obj->unk3].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->unkD2 = i;
}

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800EBF48(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        s16 i = obj->unk2E;
        obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
        func_80022A24(obj, 0);
        obj->unkD2 = i;
        obj->unk6++;
    }
    case 1:
        func_80022A50(obj);
        break;
    }
}

/* Start the directional animation and remember its index. */
static inline void start_directional_animation(Obj *obj) {
    s16 i = obj->unk2E + 8;

    obj->unk24 = D_800EE0B0[obj->unk3].anims[i];
    func_80022A24(obj, 0);
    obj->unkD2 = i;
}

/* Clamp the integer position to the object's movement bounds. */
static inline void clamp_position(Obj *obj) {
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
}

/* Move vertically and reverse direction on leaving the Y range. */
void func_800EBFE8(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7E = (obj->unk2E & 2) ? 128 : -128;
        start_directional_animation(obj);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->y.w += obj->unk7E * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            clamp_position(obj);
            obj->unk2E ^= 2;
            obj->unk7E = -obj->unk7E;
            start_directional_animation(obj);
        }
        break;
    }
}

/* Move horizontally and reverse direction on leaving the X range. */
void func_800EC1E0(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E &= 0xE;
        obj->unk7C = (obj->unk2E & 2) ? -128 : 128;
        start_directional_animation(obj);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            obj->unk40->w += obj->unk7C * 256;
        }
        obj->unk69 = 0;
        if ((u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74) {
            clamp_position(obj);
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            start_directional_animation(obj);
        }
        break;
    }
}

/* Move diagonally and reverse direction on leaving the Y range. */
void func_800EC3D4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = (obj->unk2E & 2) ? 128 : -128;
        obj->unk7E = (obj->unk2E & 2) ? 128 : -128;
        start_directional_animation(obj);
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
            clamp_position(obj);
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            start_directional_animation(obj);
        }
        break;
    }
}

/* Move diagonally and reverse direction on leaving the X range. */
void func_800EC608(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk2E |= 1;
        obj->unk7C = (obj->unk2E & 2) ? -128 : 128;
        obj->unk7E = (obj->unk2E & 2) ? 128 : -128;
        start_directional_animation(obj);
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
            clamp_position(obj);
            obj->unk2E ^= 2;
            obj->unk7C = -obj->unk7C;
            obj->unk7E = -obj->unk7E;
            start_directional_animation(obj);
        }
        break;
    }
}

/* NONMATCHING notes: a C version matches in cctest, but its jump table lands 4 bytes late until the split starts a new rodata object at 0x800E7758. */
INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EC838);

/* NONMATCHING notes: a C version matches in cctest, but its jump table lands 4 bytes late until the split starts a new rodata object at 0x800E7758. */
INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ECAF4);

/* NONMATCHING notes: a C version matches in cctest, but its jump table lands 4 bytes late until the split starts a new rodata object at 0x800E7758. */
INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800ECE6C);

extern SBoxAttr D_800EE0A8[];

/* Load subtype attributes and start the selected animation. */
void func_800ED030(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_800EE0A8[obj->unk3].box[0];
    obj->unk6E = D_800EE0A8[obj->unk3].box[1];
    obj->unk70 = D_800EE0A8[obj->unk3].box[2];
    obj->unk72 = D_800EE0A8[obj->unk3].box[3];
    obj->unk1E = D_800EE0A8[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800EE0A8[obj->unk3].idx];
    obj->unk24 = D_800EE0A8[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    obj->unk6B = 0x7F;
    obj->unkF = -4;
    flags = obj->unk1C | 0x80;
    *(s32 *)((u8 *)obj + 0x8C) = 0;
    obj->unkD = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
    if (D_8009C19C) {
        s32 id = obj->unkBA;

        if (id < 6) {
            if (id >= 4) {
                obj->unk4 = 3;
            }
        }
    }
}

/* Object task: 0 = init (func_800ED030), 1 = layer -4, animate, update
   (func_800ECE6C), 2 = advance, 3 = free. */
void func_800ED1C4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800ED030(obj);
        break;
    case 1:
        *(s8 *)&obj->unkF = -4;
        func_80022E44(obj);
        func_800ECE6C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern s16 D_800EE0CC[][4], D_800EE0CE[][4];

/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void func_800ED274(Obj *obj) {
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
                *(Obj *volatile *)&obj->unk90 = func_80030734(D_800EE0CC[obj->unk3][0],
                                                             D_800EE0CE[obj->unk3][0], 160, 140);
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

extern s16 D_800EE0D0[][4];
extern void *D_800122FC[];

/* Object task (same as info2 func_800EDAC8, update func_800ED274). */
void func_800ED48C(Obj *obj) {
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
        obj->unk24 = D_800122FC[D_800EE0D0[obj->unk3][0]];
        func_800229FC(obj);
        obj->unk68 = 0;
        obj->unk69 = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    case 1:
        func_80022E44(obj);
        func_800ED274(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

typedef struct {
    s16 id, character, base, animation;
    s16 param[4];
    s16 field10, field12, x, y, subtype, variant;
} Info3Spawn;

extern Info3Spawn *D_800EE27C;

/* Populate the object slots from the spawn list, retaining each entry's index. */
void func_800ED5AC(Obj *parent) {
    /* Keep the list across allocation calls and read the next ID before advancing i. */
    register Info3Spawn *list __asm__("s3") = D_800EE27C;
    Info3Spawn *p;
    Obj *obj;
    s32 i, next;
    register s32 id __asm__("v0");
    s32 end;
    void **slots;

    i = 0;
    p = list;
    if (p->id == 255) {
        return;
    }
    end = 255;
    slots = D_8009E640;
    do {
        /* Separate tests keep GCC from combining the signed bounds. */
        if (p->field10 < 6) {
            if (p->field10 >= 4 && D_8009C19C) {
                next = i + 1;
                goto advance;
            }
        }
        obj = func_80018354();
        next = i + 1;
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = 0x45;
            obj->unkA = 13;
            obj->unk2E = p->base;
            obj->unk3 = p->subtype;
            obj->unkC = p->variant;
            obj->unkE = p->id;
            obj->x.h.i = p->x;
            obj->y.h.i = p->y;
            obj->z.h.i = 0;
            obj->unkB4 = p->animation;
            obj->unkB6 = p->character;
            obj->unkB8 = p->field12;
            obj->unkBA = p->field10;
            obj->unk74 = p->param[0];
            obj->unk76 = p->param[1];
            obj->unk78 = p->param[2];
            obj->unk7A = p->param[3];
            slots[(s16)i] = obj;
            obj->unk90 = parent;
        }
advance:
        p = &list[(s16)next];
        id = p->id;
        i = next;
    } while (id != end);
}

/* Check whether interaction 0x95 is pending. */
static inline s16 pending_menu_event(u8 *pending) {
    s16 active = 0;
    if (*pending) {
        active = D_8009BCA9 == 0x95;
    }
    return active;
}

/* Handle interaction 0x95 and wait 200 frames before restoring control. */
void func_800ED760(Obj *obj) {
    SPos pos;
    u8 *pending;
    /* Keep the request pointer in a2 while setting the preceding control flag. */
    register u8 *request __asm__("$6");
    Obj *text;

    switch (obj->unk6) {
    case 0:
        pending = (u8 *)&D_8009BCA0 + 8;
        if (pending_menu_event(pending)) {
            pos.x = 144;
            pos.y = 64;
            D_800A539D = 2;
            D_800A539E = 0;
            request = pending;
            pending--;
            *pending = 1;
            D_8009BCAA = 1;
            *request = 0;
            D_800A5398.unk90 = func_800307AC(6, 0, &pos);
            obj->unk6++;
        } else {
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 1:
        text = D_800A5398.unk90;
        if (text->unk4 == 2) {
            text->unk4 = 3;
            func_8001E31C(0x7D, 0);
            obj->unk8 = 200;
            obj->unk6 = 9;
        }
        break;
    case 9:
        if (--obj->unk8 <= 0) {
            D_8009BCAA = 0;
            D_8009BCA7 = 0;
            D_800A5444 = 0;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Event sub-state: once game-state byte 2 is set, lock the game for 200
   frames (probably a cutscene) with func_8001E31C(0x4F, 0); then unlock and
   restore the player. */
static inline void run_timed_menu_event(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            D_800A5398.unk5 = 2;
            D_8009BCA0.unk7 = 1;
            D_8009BCA0.unkA = 1;
            D_800A5398.unk6 = 0;
            obj->unk8 = 200;
            func_8001E31C(0x4F, 0);
            obj->unk6++;
        }
        break;
    case 1:
        if (--obj->unk8 <= 0) {
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unkAC = 0;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

void func_800ED8F0(Obj *obj) {
    run_timed_menu_event(obj);
}

extern s16 D_800A5414;
extern s16 D_800A5486;
extern s16 D_800A548A;

/* Move the player to the target point and restore control after both axes clamp. */
void func_800ED9E8(Obj *obj) {
    s16 reached;

    switch (obj->unk6) {
    case 0:
        D_800A539D = 2;
        D_800A5398.unk0 = 4;
        D_800A539E = 0;
        D_800A5398.unk1 = 0;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        obj->unk6++;
        break;
    case 1:
        reached = 0;
        /* Commit each X step before reloading the player coordinate for clamping. */
        if (D_800A5414) {
            *(volatile s16 *)&D_800A5398.unk40->h.i = D_800A5398.unk40->h.i - 1;
            if (D_800A53D8[1] < D_800A5486) {
                D_800A53D8[1] = D_800A5486;
                reached = 1;
            }
        } else {
            *(volatile s16 *)&D_800A5398.unk40->h.i = D_800A5398.unk40->h.i + 1;
            if (D_800A53D8[1] > D_800A5486) {
                D_800A53D8[1] = D_800A5486;
                reached = 1;
            }
        }
        if (D_800A5416) {
            if (--D_800A53AE < D_800A548A) {
                D_800A53AE = D_800A548A;
                if (reached) {
                    obj->unk6 = 9;
                }
            }
        } else if (++D_800A53AE > D_800A548A) {
            D_800A53AE = D_800A548A;
            if (reached) {
                obj->unk6 = 9;
            }
        }
        break;
    case 9:
        D_8009BCAA = 0;
        D_8009BCA7 = 0;
        D_800A5398.unk0 = 1;
        D_800A5414 = 0;
        D_800A5416 = 0;
        D_800A5486 = 0;
        D_800A548A = 0;
        D_800A5398.unk1 = 1;
        D_800A5444 = 0;
        D_800A5398.unk4 = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

/* Trigger area: {x0, y0, x1, y1, a, b}. */
typedef struct SArea {
    s16 x0, y0, x1, y1;
    s16 a, b;
} SArea;
extern SArea D_800EE0FC[];

/* NONMATCHING: 21/80 words differ with chained bounds results in v0 and Y direction first. */
INCLUDE_ASM("asm/overlays/info3/nonmatchings/info3", func_800EDC18);
s32 func_800EDC18(void);

/* Picks the next sub-state from func_800EDC18 and two progress flags. */
void func_800EDD58(Obj *obj) {
    u8 next;

    if ((s16)func_800EDC18() != 0) {
        next = 3;
    } else if (D_8009C15B != 0xFF) {
        next = 2;
    } else if (D_8009C189 == 1) {
        next = 1;
    } else {
        return;
    }
    obj->unk5 = next;
    obj->unk6 = 0;
}

/* Select the menu update, including the timed event that locks player control. */
void func_800EDDBC(Obj *obj) {
    s32 enabled = 1;

    switch (obj->unk5) {
    case 0: {
        u8 next;

        if ((s16)func_800EDC18() != 0) {
            next = 3;
        } else if (D_8009C15B != 0xFF) {
            next = 2;
        } else if (D_8009C189 == enabled) {
            next = enabled;
        } else {
            break;
        }
        obj->unk5 = next;
        obj->unk6 = 0;
        break;
    }
    case 1:
        func_800ED760(obj);
        break;
    case 2:
        run_timed_menu_event(obj);
        break;
    case 3:
        func_800ED9E8(obj);
        break;
    }
}

/* Menu task: 0 = init (func_800ED5AC), 1 = update (func_800EDDBC),
   2 = close, 3 = free. */
void func_800EDF64(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800ED5AC(obj);
        obj->unk4++;
        break;
    case 1:
        func_800EDDBC(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
