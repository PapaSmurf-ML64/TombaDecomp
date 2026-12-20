#include "common.h"
#include "agentS_obj.h"
#include "agentW3_info.h"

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
/* 12-byte per-type attribute entry: unk1E value, scratchpad table index,
   animation table. */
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

/* Dispatch the next update and test the three player trigger windows. */
void func_800E7E70(Obj *obj) {
    u8 state = obj->unk5;
    s16 x, y;

    switch (state) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            obj->unk5 = state + 1;
        }
        func_8002A334(obj);
        break;
    case 1:
        y = D_800A53AE;
        if (y >= 0x273) {
            if ((u32)((u16)D_800A53AA - 0x106) < 0x4B) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
        } else {
            x = D_800A53AA;
            if (x < -0x73) {
                if ((u16)(y - 0x1B9) < 0x1D) {
                    func_80029BD8((u8 *)obj, 1, 1);
                }
            } else if ((u16)(x - 0x117) < 0x39) {
                if ((u16)(y - 0x1A7) < 9) {
                    func_80029BD8((u8 *)obj, 1, 2);
                }
            }
        }
        D_8007C5D4[obj->unk3](obj);
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}


/* Object sub-state machine: 0 = wait for the game-state flag, 1 = track the
   player's height (func_80029BD8) and run the per-type handler, 2 = done. */
void func_800E7FE0(Obj *obj) {
    u8 state = obj->unk5;
    s16 y;

    switch (state) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            obj->unk5 = state + 1;
        }
        func_8002A334(obj);
        break;
    case 1:
        y = D_800A53AE;
        if (y >= 0x1E9) {
            func_80029BD8((u8 *)obj, 1, 0);
        } else if (y < 0x50) {
            func_80029BD8((u8 *)obj, 1, 1);
        }
        D_8007C5D4[obj->unk3](obj);
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

/* Like func_800E8388 with different player x/y trigger windows. */
void func_800E80E0(Obj *obj) {
    u8 state = obj->unk5;
    s16 x;

    switch (state) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            obj->unk5 = state + 1;
        }
        func_8002A334(obj);
        break;
    case 1:
        x = D_800A53AA;
        if (x >= 0x22C) {
            if (D_800A53AE >= 0x169 && D_800A53AE < 0x1CD) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
        } else if (D_800A53AE < 0x4F) {
            if (x >= 0xC7 && x < 0x108) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
        }
        D_8007C5D4[obj->unk3](obj);
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

/* Run the event when the player enters one of the three trigger windows. */
void func_800E821C(Obj *obj) {
    u8 state = obj->unk5;
    s16 x;

    switch (state) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            obj->unk5 = state + 1;
        }
        func_8002A334(obj);
        break;
    case 1:
        x = D_800A53AA;
        if (x < -116) {
            if ((u32)((u16)D_800A53AE - 520) < 10) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
        } else if (x >= 148) {
            if (D_800A53AE < 74) {
                func_80029BD8((u8 *)obj, 1, 2);
            }
        } else if ((u16)(x - 107) < 8) {
            if ((u32)((u16)D_800A53AE - 319) < 2) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
        }
        D_8007C5D4[obj->unk3](obj);
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}


/* Like func_800E7FE0, but the player-height triggers also need the player
   x inside a window. */
void func_800E8388(Obj *obj) {
    u8 state = obj->unk5;
    s16 y;

    switch (state) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            obj->unk5 = state + 1;
        }
        func_8002A334(obj);
        break;
    case 1:
        y = D_800A53AE;
        if (y >= 0x23B) {
            if (D_800A53AA >= 0xA7 && D_800A53AA < 0x118) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
        } else if (y < 0x50) {
            if (D_800A53AA >= 0xB0 && D_800A53AA < 0x110) {
                func_80029BD8((u8 *)obj, 1, 1);
            }
        }
        D_8007C5D4[obj->unk3](obj);
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

/* Select dialogue by area and player position, then run the NPC update. */
void func_800E84BC(Obj *obj) {
    u8 state = obj->unk5;

    switch (state) {
    case 0:
        if (D_8009BCA0.unk2 != 0) {
            obj->unk5 = state + 1;
        }
        func_8002A334(obj);
        break;
    case 1: {
        s16 x;

        switch (D_8009BCA0.unk2A) {
        case 0:
            x = D_800A53AA;
            if (x < -0x70) {
                if ((u32)((u16)D_800A53AE - 0x138) < 0x21) {
                    func_80029BD8((u8 *)obj, 1, 0);
                }
            } else if (x >= 0x119) {
                if ((u32)((u16)D_800A53AE - 0x100) < 0x77) {
                    func_80029BD8((u8 *)obj, 1, 1);
                }
            }
            break;
        case 2:
            if (D_800A53AE >= 0x1C8 && (u32)((u16)D_800A53AA - 0x2A) < 0x10) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
            break;
        }
        D_8007C5D4[obj->unk3](obj);
        break;
    }
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

/* Sets an object's animation from animation set `set`, entry `anim`, then
   starts it at frame `frame`. */
void func_800E8648(Obj *obj, s16 set, s16 anim, s16 frame) {
    obj->unk24 = D_800FDBD8[set].anims[anim];
    func_80022A24(obj, frame);
}

/* Probably an object init step: copies per-type attributes (unk1E, a
   scratchpad table entry, animation 0x20 of its set) and advances state. */
void func_800E86A0(Obj *obj) {
    obj->unk1E = D_800FDBD4[obj->unk3].unk0;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDBD6[obj->unk3].unk0];
    obj->unk24 = D_800FDBD8[obj->unk3].anims[0x20];
    func_800229FC(obj);
    obj->unk4++;
}

/* Child-object update: animate and follow the parent (unk90) position,
   keeping its own y while D_8009C618 == 3; inherit byte 1 from the parent
   or the player. */
void func_800E8758(Obj *obj) {
    Obj *p;

    func_80022E44(obj);
    p = obj->unk90;
    obj->x = p->x;
    if (D_8009BCA0.unk978 != 3) {
        obj->y = p->y;
    }
    obj->z = p->z;
    if (p->unk1C == 0) {
        obj->unk1 = D_800A5398.unk1;
    } else {
        obj->unk1 = p->unk1;
    }
    obj->unkF = 0x10;
}


/* Initialize the subtype-zero child and follow its parent while active. */
void func_800E87F4(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        if (obj->unk3 == 0) {
            obj->unk1E = D_800FDBD4[0].unk0;
            obj->unk3C = D_1F8002C8[D_800FDBD6[obj->unk3].unk0];
            obj->unk24 = D_800FDBD8[obj->unk3].anims[0x20];
            func_800229FC(obj);
            obj->unk4++;
        }
        break;
    case 1:
        if (obj->unk3 == 0) {
            Obj *parent;

            func_80022E44(obj);
            parent = obj->unk90;
            obj->x.w = parent->x.w;
            if (D_8009BCA0.unk978 != 3) {
                obj->y.w = parent->y.w;
            }
            obj->z.w = parent->z.w;
            if (parent->unk1C == 0) {
                obj->unk1 = D_800A5399;
            } else {
                obj->unk1 = parent->unk1;
            }
            obj->unkF = 16;
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

/* Spawn a type-0x3A child at the parent position and one layer above it. */
void func_800E8994(Obj *obj) {
    Obj *child = func_800183E4();
    u8 layer;

    if (child != NULL) {
        child->unk0 = 1;
        child->unk2 = 0x3A;
        child->x = obj->x;
        child->y = obj->y;
        child->z = obj->z;
        child->unk3 = 0;
        child->unk1E = D_800FDBD4[0].unk0;
        child->unkD = 0x80;
        child->unkA = 0;
        layer = obj->unkF;
        child->unkE = 1;
        child->unkF = layer + 1;
        child->unk90 = obj;
        child->unk4 = 0;
        child->unk5 = 0;
        child->unk6 = 0;
    }
}

extern void *D_80010814;
extern void *D_80010818, *D_8001081C, *D_80010820, *D_80010824, *D_80010828,
    *D_8001082C, *D_80010830, *D_80010834, *D_80010838, *D_8001083C,
    *D_80010840, *D_80010844, *D_80010848, *D_8001084C;

/* Set the animation for mode (0 to 2, others like 0) and the facing
   direction dir & 7, then start it. */
void func_800E8A30(Obj *obj, s16 mode, u16 dir) {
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

extern u8 D_800118F0[];
extern s32 D_1F8002F0[];
extern u8 D_8009BCD8;

/* Probably: player setup, as info func_800E79A4. The facing set for stages
   5, 8 and 0x13 by D_8009BCEA is overwritten by facing 6; the player then
   enters state 1, substate 0x63 (state 4, substate 5 when D_8009C618 is
   3). */
void func_800E8CF8(Obj *obj) {
    u8 *state;
    u8 *p;
    u8 unused[8]; /* Preserve the original stack frame. */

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
        if (D_8009C26E) {
            obj->unk3 = 1;
        }
        if (D_8009C36E) {
            obj->unk3 = 2;
        }
        if (((GameStateView4A *)&D_8009BCA0)->unk4A != 0) {
            obj->unk2E = 4;
        }
        obj->unk9A = D_8009BCD8;
        obj->unk98 = D_8009BCA0.unk38;
        obj->unkF = -8;
        obj->unk3C = D_1F8002F0[0];
        obj->unk24 = D_80010814;
        func_800229FC(obj);
        func_800E8994(obj);
        D_800A5403 = 0;
        switch (D_8009BCC8) {
        case 5:
            switch (((GameStateView4A *)&D_8009BCA0)->unk4A) {
            case 0:
                obj->unk2E = 6;
            case 1:
                obj->unk2E = 6;
            case 2:
                obj->unk2E = 6;
                break;
            }
            break;
        case 8:
            switch (((GameStateView4A *)&D_8009BCA0)->unk4A) {
            case 0:
                obj->unk2E = 2;
            case 1:
                obj->unk2E = 6;
                break;
            }
            break;
        case 0x13:
            switch (((GameStateView4A *)&D_8009BCA0)->unk4A) {
            case 0:
                obj->unk2E = 6;
            case 1:
                obj->unk2E = 6;
                break;
            }
            break;
        }
        obj->unk4 = 1;
        obj->unk5 = 0x63;
        obj->unk6 = 0;
        *(u16 *)((u8 *)obj + 0x2E) = 6; /* keeps the D_8009C618 load after it */
        if (D_8009C618 == 3) {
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
void func_800E8FC4(Obj *obj) {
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
        /* Unlike case 2 this sets the animation without starting it and
           copies the old id back over the new one. */
        *(u16 *)(D_8009B698 + 0x2C) = 0x5B;
        if (*(u16 *)(D_8009B698 + 0x2E) != 0x5B) {
            obj->unk24 = D_8001086C[column];
            *(u16 *)(D_8009B698 + 0x2C) = *(u16 *)(D_8009B698 + 0x2E);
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

/* Set the state-block animation id from unk2E (plus 0x10 while the
   button in D_1F8003C4 is held) and, when it changed, start the matching
   animation for direction unk2E. */
void func_800E91CC(Obj *obj) {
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

/* As func_800E8A30, but only when the state-block animation id (0x2C)
   differs from the current one (0x2E): store dir + (mode << 3) as the new id,
   set and start the animation, then make it current. */
void func_800E9490(Obj *obj, s16 mode, u16 dir) {
    if (*(u16 *)(D_8009B698 + 0x2C) != *(u16 *)(D_8009B698 + 0x2E)) {
        *(u16 *)(D_8009B698 + 0x2C) = dir + (mode << 3);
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
        *(u16 *)(D_8009B698 + 0x2E) = *(u16 *)(D_8009B698 + 0x2C);
    }
}


/* Probably sets the 8-way direction code in unk2E from pad input (keeps
   bits 0-2 as the previous facing) while unkAC < 2. */
void func_800E9794(Obj *obj) {
    volatile u16 *pad;
    u16 f;

    if (*((u8 *)obj + 0xAC) < 2) {
        pad = D_8009C9D8;
        f = obj->unk2E & 7;
        obj->unk2E = f;
        if (*pad & 0x10) {
            if (*pad & 0x20) {
                obj->unk2E = 1;
            } else if (*pad & 0x80) {
                obj->unk2E = 3;
            } else {
                obj->unk2E = 2;
            }
        } else if (*pad & 0x40) {
            if (*pad & 0x20) {
                obj->unk2E = 7;
            } else if (*pad & 0x80) {
                obj->unk2E = 5;
            } else {
                obj->unk2E = 6;
            }
        } else if (*pad & 0x80) {
            obj->unk2E = 4;
        } else if (*pad & 0x20) {
            obj->unk2E = 0;
        } else {
            obj->unk2E = f | 8;
        }
    }
}

void func_800E91CC(Obj *obj);
s32 func_800ED18C(Obj *obj, s32 x, s32 y, s32 angle);

/* Update controller-driven movement and consume the contact state. */
void func_800E9880(Obj *obj) {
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

            func_800E91CC(obj);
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
            func_800ED18C(obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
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
extern u8 D_8009C255, D_8009C137, D_8009C1B3;
extern u8 D_8009C32E, D_8009C32F, D_8009C33F;

/* Once flag C255 is at least 2 and C137 is not 0xFF: return 1 and set
   C32E if the player stands in stage 5 at x 0x90..0xBF, y 0xB6..0xC9.
   Inlined into func_800E99E4; the s16 result keeps its register copy. */
static inline s32 playerInStage5Spot(Obj *obj) {
    s16 hit = 0;

    if (D_8009C255 >= 2 && D_8009C137 != 0xFF && D_8009BCC8 == 5 &&
        (u16)(obj->unk40->h.i - 0x90) < 0x30) {
        if ((u16)(obj->y.h.i - 0xB6) < 0x14) {
            hit = 1;
            D_8009C32E = 1;
        }
    }
    return hit;
}

/* Event start, as info3 func_800E8EF8: 0 = reset movement and face the
   current direction, 1 = idle; while D_8009BCA8 is set, run the action for
   event D_8009BCA9. Events 9, 30, 31 and 35 here also check where the
   player stands (stage 5, or stage 0x13 area 2) and set progress flags. */
void func_800E99E4(Obj *obj) {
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
        func_800E91CC(obj);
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
        case 154:
            D_8009C27B = 0;
            D_8009BCA8 = 0;
            break;
        case 17:
            D_8009C1BF = 4;
            func_80029944(D_8009BCA9, 1);
            D_8009BCA8 = 0;
            break;
        case 9:
            if (!playerInStage5Spot(obj)) {
                D_8009C619 = 0;
            }
            func_80029944(D_8009BCA9, 1);
            D_8009BCA8 = 0;
            break;
        case 30:
        case 31:
            if (*(s32 *)&D_8009BCC8 == 0x20013 &&
                (u16)(obj->unk40->h.i - 6) < 0x30 &&
                (u16)(obj->y.h.i - 0xE9) < 0x60) {
                D_8009C33F = 1;
                D_8009BCA8 = 0;
            }
            break;
        case 35:
            if (D_8009C1B3 != 0xFF && D_8009BCC8 == 5 &&
                (u16)(obj->unk40->h.i - 0x90) < 0x30 &&
                (u16)(obj->y.h.i - 0xB6) < 0x14) {
                D_8009C32F = 1;
            }
            func_80029944(D_8009BCA9, 1);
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
        case 3:
        case 10:
        case 16:
        case 18:
        case 150:
            D_8009BCA8 = 0;
            break;
        default:
            D_8009BCA8 = 0;
            break;
        }
        break;
    }
}

extern u8 D_8009BCDD;

/* Advance the timed scene and request the task transition. */
void func_800E9DE8(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        u8 *playerState;

        obj->unk0 = 4;
        playerState = D_8009B698;
        *(s16 *)(playerState + 0x20) = 0;
        *(s16 *)(playerState + 0x2E) = 0xFF;
        func_800E91CC(obj);
        /* Scalar accesses preserve the initialization store order. */
        *(s16 *)((u8 *)obj + 0x20) = 0x14;
        /* Retain all three rotation clears from the original. */
        *(volatile s32 *)&obj->unk8C = 0;
        *(s16 *)((u8 *)obj + 0xE0) = 0;
        *(s16 *)((u8 *)obj + 0x22) = 0;
        *(volatile s32 *)&obj->unk8C = 0;
        *(s16 *)((u8 *)obj + 0x7C) = 0;
        *(s16 *)((u8 *)obj + 0x7E) = 0;
        D_8009C618 = 3;
        *(volatile s32 *)&obj->unk8C = 0;
        if (*(u32 *)&D_8009BCC8 != *(u32 *)&D_8009C0FC) {
            func_80020C00(1);
        }
        goto advance;
    }
    case 1:
        if (obj->unk7 && (D_1F8001F8 & 3) == 0) {
            func_8001FFE8(0x16);
        }
        func_80022A50(obj);
        obj->y.w += obj->unk7E * 0x100;
        obj->unk7E -= 8;
        if (--obj->unk20 <= 0) {
            D_8009BCDD = 3;
        advance:
            obj->unk6++;
        }
        break;
    case 2:
        func_80022A50(obj);
        /* Keep the velocity reload and both stores before the flag check. */
        *(s32 *)((u8 *)obj + 0x14) += obj->unk7E * 0x100;
        *(s16 *)((u8 *)obj + 0x7E) -= 8;
        if (D_8009BCDD == 1) {
            D_1F8001D4->unk4C = 7;
            D_1F8001D4->unk4E = 0;
        }
        break;
    }
}

/* Initialize movement, descend to the target Y and restore control on landing. */
void func_800E9FA8(Obj *obj) {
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
        func_800E91CC(obj);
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

typedef struct {
    s16 left, top, right, bottom;
} ContactRect;

extern ContactRect *D_800FDC9C[];

/* Update player movement and select the first contact rectangle containing the player. */
void func_800EA1F0(Obj *obj) {
    s32 area = 0;
    ContactRect *base, *rect;
    s16 i;
    s16 x, *y;
    u16 delta;
    s16 size;

    obj->unkE2 = 0;
    switch (obj->unk5) {
    case 0:
        D_8009C618 = 1;
        func_800E9794(obj);
        if (D_8009BCA2) {
            u8 step = obj->unk6;

            obj->unkAC = 0;
            switch (step) {
            case 0:
                obj->unk6 = step + 1;
                /* fall through */
            case 1:
                if (D_8009C377) {
                    func_800E8FC4(obj);
                } else {
                    func_800E91CC(obj);
                    func_80022A50(obj);
                }
                if (!(obj->unk2E & 8)) {
                    obj->unk5 = 1;
                    obj->unk6 = 0;
                }
                break;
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
        break;
    case 1:
        D_8009C618 = 1;
        func_800E9794(obj);
        func_800E9880(obj);
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            obj->unk2E |= 8;
            func_800E91CC(obj);
            obj->unk6++;
            break;
        case 1:
            if (D_8009C377) {
                func_800E8FC4(obj);
            } else {
                func_800E91CC(obj);
                func_80022A50(obj);
            }
            break;
        }
        break;
    case 0x30:
        func_800E99E4(obj);
        break;
    case 99:
        obj->unkAC = 0;
        switch (obj->unk6) {
        case 0:
            *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
            func_800E91CC(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            if (D_8009C377) {
                func_800E8FC4(obj);
            } else {
                func_800E91CC(obj);
            }
            break;
        }
        if (!D_8009BCDD) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            D_8009BCA2 = 1;
        }
        break;
    }
    func_800ED440(obj, obj->unk40->h.i, obj->y.h.i);
    if (obj->unk68) {
        switch (D_8009BCC8) {
        case 5:
            area = 0;
            break;
        case 11:
            area = 1;
            break;
        case 16:
            area = 2;
            break;
        case 17:
            area = 3;
            break;
        case 19:
            area = 4;
            break;
        }
        rect = D_800FDC9C[area];
        i = 0;
        if (rect->left == 255) {
            return;
        }
        y = &D_800A53AE;
        base = rect;
        x = D_800A53D8[1];
        /* A goto loop keeps the small frame. Unsigned deltas reject points below each minimum. */
    check:
        delta = x - rect->left;
        size = rect->right - rect->left;
        if (delta <= size) {
            delta = *y - rect->top;
            size = rect->bottom - rect->top;
            if (delta <= size) {
                goto found;
            }
        }
        rect = &base[++i];
        if (rect->left == 255) {
            return;
        }
        goto check;
    found:
        obj->unk6B = i + 1;
    } else {
        obj->unk6B = 0;
    }
}

void func_800227A4(Obj *obj, s32 angle, s32 speed);

/* Player mode dispatcher by unk5: 0 = idle animation, 1 = timed pose,
   2 = timed walk in direction unk2E, 3 = stand facing, 4 and 5 = the
   scripted sequences func_800E9DE8 / func_800E9FA8, 6 = set unk1. */
void func_800EA610(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C377 != 0) {
            func_800E8FC4(obj);
            break;
        }
        if (obj->unk0 == 5) {
            func_80022A50(obj);
            break;
        }
        *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
        func_800E91CC(obj);
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
            func_800E91CC(obj);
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
            func_800E91CC(obj);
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
            func_800ED18C(obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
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
            func_800E91CC(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            if (D_8009C377 != 0) {
                func_800E8FC4(obj);
            } else {
                func_800E91CC(obj);
            }
            break;
        }
        break;
    case 4:
        func_800E9DE8(obj);
        break;
    case 5:
        func_800E9FA8(obj);
        break;
    case 6:
        obj->unk1 = 1;
        break;
    case 7:
        break;
    }
}

/* The signed size makes this a non-builtin declaration, so GCC emits the
   call instead of an inline copy. */
void *memcpy(void *, const void *, s32);
void func_800288C4(void);
extern u16 D_1F8001FE;
extern u8 D_8009EB58[];

/* Player task: save the pad state, apply the fallback preset for variants
   1 and 2, reset an out-of-range D_8009C618, run the state (0 = setup,
   1 = func_800EA1F0, 2 = to state 3, 4 = mode dispatcher), publish the
   camera target and restore the pad state. */
void func_800EA898(Obj *obj) {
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
        func_800E8CF8(obj);
        break;
    case 1:
        func_800EA1F0(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 4:
        func_800EA610(obj);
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

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EAA5C);

/* NONMATCHING notes: handwritten GTE projection and packet emission require direct coprocessor operations. */
INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EB490);

extern u16 D_800FDCB8[][6];

/* Probably: draw the two-part map marker sprite at the object's position
   (shifted 32 up-left once positive), brightness unk6B, each half with its
   own texture page and CLUT from D_800A39D0. */
void func_800EBA58(Obj *obj) {
    s16 x;
    s16 y;
    s16 i;
    OptTag *mode;
    OptSprite *sprite;
    u16 *entry;

    x = (*(s16 **)((u8 *)obj + 0x40))[1];
    if (x > 0) {
        x -= 0x20;
    }
    y = obj->y.h.i;
    if (y > 0) {
        y -= 0x20;
    }
    if (obj->unk6B != 0) {
        mode = (OptTag *)D_1F800164;
        SetDrawMode(mode, 0, 0, 0, NULL);
        mode->addr = ((OptTag *)D_1F8001E0)[obj->unkF + 0x324].addr;
        ((OptTag *)D_1F8001E0)[obj->unkF + 0x324].addr = (u32)mode;
        D_1F800164 += 12;
        for (i = 0; i < 2; i++) {
            sprite = (OptSprite *)D_1F800164;
            sprite->tag.len = 4;
            sprite->code = 0x65;
            entry = D_800FDCB8[i];
            sprite->x = entry[0] + x;
            sprite->y = entry[1] + y;
            sprite->u = entry[2];
            sprite->v = entry[3];
            sprite->w = entry[4];
            sprite->h = entry[5];
            D_1F800164 += sizeof(OptSprite);
            mode = (OptTag *)D_1F800164;
            if (i == 0) {
                sprite->clut = D_800A39D0.clut0;
                SetDrawMode(mode, 0, 0, D_800A39D0.tpage0, NULL);
            } else {
                sprite->clut = D_800A39D0.clut1;
                SetDrawMode(mode, 0, 0, D_800A39D0.tpage1, NULL);
            }
            sprite->b = sprite->g = sprite->r = obj->unk6B << 7;
            sprite->tag.addr = ((OptTag *)D_1F8001E0)[obj->unkF + 0x324].addr;
            ((OptTag *)D_1F8001E0)[obj->unkF + 0x324].addr = (u32)sprite;
            mode->addr = ((OptTag *)D_1F8001E0)[obj->unkF + 0x324].addr;
            ((OptTag *)D_1F8001E0)[obj->unkF + 0x324].addr = (u32)mode;
            D_1F800164 += 12;
        }
    }
}

extern u8 *D_800FDCB0; /* map cell flags */
extern u16 *D_1F800390;
extern u8 *D_1F800394;
extern u16 LoadClut(void *clut, s32 x, s32 y);

/* Map screen setup: reads the map header (width, height) and 16 KB of cell
   flags from the loaded file, then sets up texture pages and the CLUT. */
void func_800EBD48(void) {
    u16 *hdr = D_1F800390;
    u8 **clut;
    u8 *src;
    s32 i;

    D_800A39D0.w = hdr[0];
    D_800A39D0.h = hdr[1];
    D_800A39D0.w4 = hdr[0] >> 2;
    D_800A39D0.h4 = hdr[1] >> 2;
    src = (u8 *)(hdr + 2);
    for (i = 0; i < 0x4000; i++) {
        D_800FDCB0[i] = *src++;
    }
    clut = &D_800A39D0.clutData;
    *clut = D_1F800394;
    D_800A39D0.img = D_1F800394 + 0x220;
    D_800A39D0.tpage0 = GetTPage(1, 0, 0x300, 0);
    D_800A39D0.clut0 = LoadClut(*clut + 0x14, 0x80, 0x1FE);
    D_800A39D0.tpage1 = GetTPage(1, 0, 0x380, 0);
    D_800A39D0.clut1 = GetClut(0x80, 0x1FE);
}
