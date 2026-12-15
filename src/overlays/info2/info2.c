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

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E8CF8);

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
void func_800ED18C(Obj *obj, s32 x, s32 y, s32 angle);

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

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800E99E4);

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

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EA1F0);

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
void func_800EA1F0(Obj *obj);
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

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EBE5C);

extern void func_800EBE5C(s32 layer, u8 *buf);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EC588);

/* Build ten rows of twelve map indices from the current scroll position. */
void func_800EC8A4(Obj *obj) {
    /* Read Y first, then reuse the signed coordinate for both axes. */
    u32 rawY = *(volatile u32 *)&obj->unk34 >> 5;
    s32 coord = (s16)(*(volatile u32 *)&obj->unk30 >> 5);
    s16 y;
    s16 start;
    s16 out;
    s16 row, cell;

    if (coord > 0) {
        coord--;
    }
    start = coord;
    coord = (s16)rawY;
    if (coord > 0) {
        coord--;
    }
    y = coord;
    out = 0;
    for (row = 0; row < 10; row++) {
        s16 *tiles;
        cell = start + (y + row) * D_800A39D0.w4;
        tiles = (s16 *)D_800B0680;
        tiles[out++] = cell;
        tiles[out++] = cell + 1;
        tiles[out++] = cell + 2;
        tiles[out++] = cell + 3;
        tiles[out++] = cell + 4;
        tiles[out++] = cell + 5;
        tiles[out++] = cell + 6;
        tiles[out++] = cell + 7;
        tiles[out++] = cell + 8;
        tiles[out++] = cell + 9;
        tiles[out++] = cell + 10;
        tiles[out++] = cell + 11;
    }
}

extern u8 *D_800FDCB4;

/* Scroll the map, refresh both texture pages and select the brightness. */
void func_800ECA4C(Obj *obj) {
    s16 *x = &D_1F800176;
    /* Keep the buffer live across each redraw and upload. */
    register u8 *buf __asm__("s0");

    /* Commit the scroll values before reloading the offsets. Use the scratchpad
       address for the first Y read so GCC keeps the two reads separate. */
    *(volatile s32 *)&obj->unk30 = *x + 161;
    *(volatile s32 *)&obj->unk34 = *(s16 *)((u8 *)SCR + 0x17A) - 239;
    obj->unk40->h.i = 31 - ((*(volatile u16 *)x + 160) & 31);
    obj->y.h.i = 31 - ((D_1F80017A[0] - 240) & 31);
    func_800EC8A4(obj);

    buf = D_800FDCB4;
    func_800EBE5C(0, buf);
    func_8001745C(buf, 768, 0, 128, 256);
    DrawSync(0);
    buf = D_800FDCB4;
    func_800EBE5C(1, buf);
    func_8001745C(buf, 896, 0, 64, 256);
    if (D_800A5403 == 0) {
        obj->unk6B = 128;
    } else {
        obj->unk6B = 0;
    }
}

/* Map screen task: 0 = load the map (func_800EBD48) and init the view,
   1 = scroll/update and draw, 2 = advance, 3 = free. */
void func_800ECB64(Obj *obj) {
    u8 state = obj->unk4;
    s16 v;

    switch (state) {
    case 0:
        func_800EBD48();
        obj->unkA = 3;
        if (GetGraphType() == 1 || GetGraphType() == 2) {
            v = 0x20C;
        } else {
            v = 0x8C;
        }
        obj->unk1E = v;
        obj->unk8 = 0x7F88;
        obj->unk30 = 0x20;
        obj->unk34 = 0x20;
        obj->unkF = 0;
        obj->unk40->h.i = 0;
        ((s16 *)&obj->y)[1] = 0;
        func_800EC8A4(obj);
        obj->unk6B = 0x80;
        obj->unk4++;
        break;
    case 1:
        func_800ECA4C(obj);
        obj->unk1 = 1;
        func_80018D40(obj);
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
void func_800ECC88(Obj *player, Obj *obj) {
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
    } else {
        player->y.h.i = obj->y.h.i + y;
        player->y.h.frac = 0;
        player->unk69 = 2;
        obj->unk69 = 4;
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
extern s16 D_800FDBDC[][4];
extern Obj **D_1F80021C;
extern s16 D_1F800246;

/* Refresh area bounds and test the player against qualifying active objects. */
void func_800ECEEC(void) {
    if (D_1F8001A5 == 0) {
        s16 *bounds = D_800FDBDC[D_800A53BC[1]];
        Obj *player = &D_800A5398;

        D_800A5404 = *bounds++;
        D_800A5406 = *bounds++;
        D_800A5408 = *bounds++;
        D_800A540A = *bounds;
        if (D_8009BCAA == 0) {
            s32 state = player->unk0;
            Obj **slot;

            if (state >= 4 || state == 0 || D_8009BCA2 == 0) {
                return;
            }
            slot = D_1F80021C;

            D_800A5401 = 0;
            D_1F80019E = D_1F800246;
            while (D_1F80019E != 0) {
                Obj *obj = *slot;

                D_1F80019E--;
                slot++;
                if (obj->unk0 & 1) {
                    switch (obj->unk2) {
                    case 0x2D:
                    case 0x2E:
                    case 0x30:
                        func_800ECC88(player, obj);
                        break;
                    }
                }
            }
        }
    }
}

/* Push the object outside its eight-pixel cell along the selected axis. */
void func_800ED05C(Obj *obj, s16 x, s16 y, s16 flags) {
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

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800ED18C);


/* Sets unk68 if the map cell at (x, y) has flag 0x80 (8-pixel cells,
   D_800A39D0.w cells per row). */
void func_800ED440(Obj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
        s32 row = ((y - 0x30) >> 3) * D_800A39D0.w;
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

/* Bring both integer coordinates back inside the object's movement bounds. */
static inline void clampPosition(Obj *obj) {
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

typedef enum {
    WALK_VERTICAL,
    WALK_HORIZONTAL,
    WALK_SAME_SIGN,
    WALK_OPPOSITE_SIGN
} WalkPath;

typedef enum {
    WALK_DD84,
    WALK_DEC0,
    WALK_DEFC,
    WALK_DF6C,
    WALK_DFFC
} WalkTable;

/* Select the direction's animation using the table's index and restart rules. */
static inline void setWalkAnimation(Obj *obj, WalkTable table) {
    s16 anim = obj->unk2E + 4;

    if (table == WALK_DD84 || table == WALK_DFFC) {
        if (anim != obj->unkD2) {
            obj->unk24 = (table == WALK_DFFC ? D_800FDFFC : D_800FDD84)[obj->unk3].anims[anim];
            func_80022A24(obj, 0);
            obj->unkD2 = anim;
        }
    } else {
        if (table == WALK_DEC0) {
            obj->unk24 = D_800FDEC0[obj->unk3].anims[anim];
        } else if (table == WALK_DEFC) {
            obj->unk24 = D_800FDEFC[obj->unk3].anims[obj->unk2E + 4];
        } else {
            obj->unk24 = D_800FDF6C[obj->unk3].anims[anim];
        }
        func_80022A24(obj, 0);
        if (table == WALK_DF6C) {
            obj->unkD2 = anim;
        }
    }
}

/* Reverse at the selected boundary and update the walking animation. */
static inline void walkPath(Obj *obj, WalkPath path, WalkTable table) {
    switch (obj->unk6) {
    case 0:
        if (path == WALK_HORIZONTAL) {
            obj->unk2E &= 0xE;
        } else {
            obj->unk2E |= 1;
        }
        if (path == WALK_HORIZONTAL || path == WALK_OPPOSITE_SIGN) {
            obj->unk7C = obj->unk2E & 2 ? -128 : 128;
        } else if (path == WALK_SAME_SIGN) {
            obj->unk7C = obj->unk2E & 2 ? 128 : -128;
        }
        if (path != WALK_HORIZONTAL) {
            obj->unk7E = obj->unk2E & 2 ? 128 : -128;
        }
        setWalkAnimation(obj, table);
        obj->unk6++;
        /* fall through */
    case 1:
        func_80022A50(obj);
        if (obj->unk69 - 1 != obj->unk2E) {
            if (path != WALK_VERTICAL) {
                obj->unk40->w += obj->unk7C * 256;
            }
            if (path != WALK_HORIZONTAL) {
                obj->y.w += obj->unk7E * 256;
            }
        }
        obj->unk69 = 0;
        if ((path == WALK_HORIZONTAL || path == WALK_OPPOSITE_SIGN)
                ? (u16)(obj->unk40->h.i - obj->unk74) > obj->unk78 - obj->unk74
                : (u16)(obj->y.h.i - obj->unk76) > obj->unk7A - obj->unk76) {
            clampPosition(obj);
            obj->unk2E ^= 2;
            if (path != WALK_VERTICAL) {
                obj->unk7C = -obj->unk7C;
            }
            if (path != WALK_HORIZONTAL) {
                obj->unk7E = -obj->unk7E;
            }
            setWalkAnimation(obj, table);
        }
        break;
    }
}

/* Move vertically and reverse at the Y limits. */
void func_800EDD78(Obj *obj) {
    walkPath(obj, WALK_VERTICAL, WALK_DD84);
}

/* Move horizontally and reverse at the X limits. */
void func_800EDFA0(Obj *obj) {
    walkPath(obj, WALK_HORIZONTAL, WALK_DD84);
}

/* Move diagonally and reverse at the Y limits. */
void func_800EE1C0(Obj *obj) {
    walkPath(obj, WALK_SAME_SIGN, WALK_DD84);
}

/* Move diagonally and reverse at the X limits. */
void func_800EE420(Obj *obj) {
    walkPath(obj, WALK_OPPOSITE_SIGN, WALK_DD84);
}

/* Return immediately. */
void func_800EE67C(void) {
}

/* Return immediately. */
void func_800EE684(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EE68C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EED68);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EF270);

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

/* Start the selected animation and hide the character
   when unkB6 is set. */
static inline void initCharacterDDD0(Obj *obj) {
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

/* Initialize the character from D_800FDDD0. */
void func_800EF984(Obj *obj) {
    initCharacterDDD0(obj);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFA88);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFB10);

void func_800EFB10(Obj *obj);

/* Initialize the character, run its update and release it. */
void func_800EFC0C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        initCharacterDDD0(obj);
        break;
    case 1:
        func_800EFB10(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern STypeAttr D_800FDE04[];

/* Object init from type table D_800FDE04 (see func_800EF658). */
static inline void initCharacterDE04(Obj *obj) {
    obj->unk1E = D_800FDE04[obj->unk3].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE04[obj->unk3].idx];
    obj->unkD = 1;
    obj->unk24 = D_800FDE04[obj->unk3].anims[obj->unkB4];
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

/* Initialize the character from D_800FDE04. */
void func_800EFD80(Obj *obj) {
    initCharacterDE04(obj);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800EFE84);

void func_800EFE84(Obj *obj);

/* Initialize the character, run its update and release it. */
void func_800F026C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        initCharacterDE04(obj);
        break;
    case 1:
        func_800EFE84(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern STypeAttr D_800FDE34[];

/* Object init from type table D_800FDE34 (see func_800EF658); a non-zero
   unkC sets unkD to 0x80. */
void func_800F03E0(Obj *obj) {
    obj->unk1E = D_800FDE34[obj->unk3].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE34[obj->unk3].idx];
    obj->unkD = 1;
    obj->unk24 = D_800FDE34[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unk6B = 0x80;
    obj->unk8 = 0x7FC8;
    if (obj->unkB6 != 0) {
        obj->unk6B = 0;
        obj->unk8 = 0x7F48;
    } else {
        obj->unk6B = 0x80;
        obj->unk8 = 0x7FC8;
    }
    *(s8 *)&obj->unkF = -0xC;
    obj->unk1C |= 0x80;
    if (obj->unkC != 0) {
        obj->unkD = 0x80;
    }
    obj->unk4++;
}

/* Like func_800EF75C, but also animates once and finishes twice. */
void func_800F0500(Obj *obj) {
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
    func_80022A50(obj);
    obj->unk1 = 1;
    func_80018C40(obj);
    obj->unk1 = 1;
    func_80018C40(obj);
}

/* Object task: 0 = init (func_800F03E0), 1 = visibility by selector,
   animate and draw twice, 2 = advance, 3 = free (func_80018780). */
void func_800F0590(Obj *obj) {
    u8 state = obj->unk4;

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
        obj->unk6B = 0;
        goto anim;
    show:
        obj->unk6B = 0x80;
    anim:
        func_80022A50(obj);
        obj->unk1 = 1;
        func_80018C40(obj);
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

/* Thin wrapper around func_80022A50. */
void func_800F069C(void) {
    func_80022A50();
}

extern SBoxAttr D_800FDE58[];
extern volatile u8 D_8009C269;

/* Set the character's bounds and choose its animation and brightness by mode. */
void func_800F06BC(Obj *obj) {
    u8 state, flags;
    s32 mode;

    obj->unk6C = D_800FDE58[obj->unk3].box[0];
    obj->unk6E = D_800FDE58[obj->unk3].box[1];
    obj->unk70 = D_800FDE58[obj->unk3].box[2];
    obj->unk72 = D_800FDE58[obj->unk3].box[3];
    obj->unk1E = D_800FDE58[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800FDE58[obj->unk3].idx];
    obj->unk24 = D_800FDE58[obj->unk3].anims[0];
    func_800229FC(obj);
    state = obj->unk4;
    flags = obj->unk1C;
    mode = obj->unkBA;
    obj->unk8C = 0;
    obj->unkD = 0;
    state++;
    obj->unk1C = flags | 0x80;
    obj->unk4 = state;
    switch (mode) {
    case 1:
        obj->unk24 = D_800FDE58[obj->unk3].anims[7];
        func_800229FC(obj);
        obj->unkD = 1;
        /* Keep the mode-specific stores in order before checking the progress flag. */
        *(volatile s16 *)&obj->unk8 = 0x7FC8;
        *(volatile u8 *)&obj->unk6B = 127;
        if (D_8009C269) {
            obj->unk4 = 3;
        }
        break;
    case 0:
        obj->unk24 = D_800FDE58[obj->unk3].anims[1];
        func_800229FC(obj);
        obj->unk6B = 127;
        break;
    default:
        obj->unk6B = 0;
        break;
    }
}

/* Object task: 0 = init (func_800F06BC), 1 = animate + update (func_80022A50),
   2 = advance, 3 = free (func_8001872C). */
void func_800F08C0(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F06BC(obj);
        break;
    case 1:
        func_80022E44(obj);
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

extern u16 D_800FDE70;
extern s16 D_800FDE74;
extern void **D_800FDE78;

/* Object init: type attributes from the D_800FDE70 entry, animation by the
   low 7 bits of unkC; bit 7 of unkC skips straight to state 3. */
void func_800F0968(Obj *obj) {
    *(u16 *)((u8 *)obj + 0x1E) = D_800FDE70;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE74];
    obj->unkD = 1;
    obj->unk2E = 0;
    obj->unk8 = 0x7FC8;
    obj->unk24 = D_800FDE78[obj->unkC & 0x7F];
    func_800229FC(obj);
    obj->unk6B = 0x80;
    obj->unkA = 0xD;
    *(s8 *)&obj->unkF = -0xC;
    obj->unk8C = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
    if (obj->unkC & 0x80) {
        obj->unk4 = 3;
    }
}

/* Marks the task (byte 1 = 1) and calls func_80018C40. */
void func_800F0A3C(u8 *task) {
    task[1] = 1;
    func_80018C40(task);
}

/* Object task: 0 = init (inlined func_800F0968), 1 = draw, 2 = advance,
   3 = free (func_80018780). */
void func_800F0A60(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        *(u16 *)((u8 *)obj + 0x1E) = D_800FDE70;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FDE74];
        obj->unkD = 1;
        obj->unk2E = 0;
        obj->unk8 = 0x7FC8;
        obj->unk24 = D_800FDE78[obj->unkC & 0x7F];
        func_800229FC(obj);
        obj->unk6B = 0x80;
        obj->unkA = 0xD;
        *(s8 *)&obj->unkF = -0xC;
        obj->unk8C = 0;
        obj->unk1C |= 0x80;
        obj->unk4++;
        if (obj->unkC & 0x80) {
            obj->unk4 = 3;
        }
        break;
    case 1:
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

extern u8 D_8009C311;

/* Spawns the helper object (kind 2/4 the first time, counted in C311;
   kind 2/5 afterwards, or always once C15B is set). */
s32 func_800F0BAC(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (D_8009C15B == 0) {
        if (D_8009C311 == 0) {
            *(Obj **)((u8 *)obj + 0x90) = func_800307AC(2, 4, &pos);
            D_8009C311++;
        } else {
            obj->unk90 = func_800307AC(2, 5, &pos);
            obj->unk6 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x4F;
        }
    } else {
        obj->unk90 = func_800307AC(2, 5, &pos);
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0C88);

/* Sets animation unk2E + anim from the object's set. */
void func_800F0E48(Obj *obj, s16 anim, s16 frame) {
    s16 i = obj->unk2E + anim;
    obj->unk24 = D_800FDEC0[obj->unk3].anims[i];
    func_80022A24(obj, frame);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F0EA4);

/* Sub-state 0: start animation unk2E; then keep animating. */
void func_800F10CC(Obj *obj) {
    switch (obj->unk6) {
    case 0: {
        s16 i = obj->unk2E;
        obj->unk24 = D_800FDEC0[obj->unk3].anims[i];
        func_80022A24(obj, 0);
        obj->unk6++;
    }
    case 1:
        func_80022A50(obj);
        break;
    }
}

/* Move vertically and reverse direction on leaving the movement bounds. */
void func_800F1164(Obj *obj) {
    walkPath(obj, WALK_VERTICAL, WALK_DEC0);
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void func_800F1350(Obj *obj) {
    walkPath(obj, WALK_HORIZONTAL, WALK_DEC0);
}

/* Move diagonally with matching X and Y signs. */
void func_800F1538(Obj *obj) {
    walkPath(obj, WALK_SAME_SIGN, WALK_DEC0);
}

/* Move diagonally with opposite X and Y signs. */
void func_800F1760(Obj *obj) {
    walkPath(obj, WALK_OPPOSITE_SIGN, WALK_DEC0);
}

/* Return immediately. */
void func_800F1984(void) {
}

/* Return immediately. */
void func_800F198C(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1994);

extern SBoxAttr D_800FDEB8[];

/* Object init from box/type table D_800FDEB8: collision box, attributes and
   animation (by unkB4); brightness 0x7F. */
void func_800F1B50(Obj *obj) {
    obj->unk6C = D_800FDEB8[obj->unk3].box[0];
    obj->unk6E = D_800FDEB8[obj->unk3].box[1];
    obj->unk70 = D_800FDEB8[obj->unk3].box[2];
    obj->unk72 = D_800FDEB8[obj->unk3].box[3];
    obj->unk1E = D_800FDEB8[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800FDEB8[obj->unk3].idx];
    obj->unk24 = D_800FDEB8[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk6B = 0x7F;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Object task: 0 = init (func_800F1B50), 1 = animate + update (func_800F1994),
   2 = advance, 3 = free (func_8001872C). */
void func_800F1CA8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F1B50(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F1994(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800F1D50(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;
    obj->unk24 = D_800FDEFC[obj->unk3].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->unkD2 = i;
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
        obj->unk90 = func_800307AC(2, 2, &pos);
    } else if (D_8009C149 != 0) {
        D_8009C312++;
        return 0;
    } else {
        obj->unk90 = func_800307AC(2, 0, &pos);
    }
    return 1;
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F1E84);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2058);

/* Move vertically and reverse direction on leaving the movement bounds. */
void func_800F228C(Obj *obj) {
    walkPath(obj, WALK_VERTICAL, WALK_DEFC);
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void func_800F2468(Obj *obj) {
    walkPath(obj, WALK_HORIZONTAL, WALK_DEFC);
}

/* Move diagonally with matching X and Y signs. */
void func_800F2640(Obj *obj) {
    walkPath(obj, WALK_SAME_SIGN, WALK_DEFC);
}

/* Move diagonally with opposite X and Y signs. */
void func_800F2858(Obj *obj) {
    walkPath(obj, WALK_OPPOSITE_SIGN, WALK_DEFC);
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2A6C);

extern SBoxAttr D_800FDEF4[];

/* Object init from box/type table D_800FDEF4; animation by unk2E, started
   at frame 0. */
void func_800F2C28(Obj *obj) {
    obj->unk6C = D_800FDEF4[obj->unk3].box[0];
    obj->unk6E = D_800FDEF4[obj->unk3].box[1];
    obj->unk70 = D_800FDEF4[obj->unk3].box[2];
    obj->unk72 = D_800FDEF4[obj->unk3].box[3];
    obj->unk1E = D_800FDEF4[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800FDEF4[obj->unk3].idx];
    obj->unk24 = D_800FDEF4[obj->unk3].anims[obj->unk2E];
    func_80022A24(obj, 0);
    obj->unk6B = 0x7F;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C |= 0x80;
    obj->unk4++;
}

/* Object task: 0 = init (func_800F2C28), 1 = animate + update (func_800F2A6C),
   2 = advance, 3 = free (func_8001872C). */
void func_800F2D84(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F2C28(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F2A6C(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

/* Sets animation unk2E + anim from the object's set and remembers it. */
void func_800F2E2C(Obj *obj, s16 anim, s16 frame) {
    u16 i = obj->unk2E + anim;
    obj->unk24 = D_800FDF6C[obj->unk3].anims[(s16)i];
    func_80022A24(obj, frame);
    obj->unkD2 = i;
}

extern u8 D_8009C16F;

/* Spawns the helper object; its kind depends on progress flags C16D-C16F. */
s32 func_800F2EA0(Obj *obj) {
    SPos pos;

    pos = *(SPos *)&obj->x;
    if (D_8009C16D != 0) {
        if (D_8009C16D == 0xFF) {
            obj->unk90 = func_800307AC(2, 0xA, &pos);
        } else if (D_8009C16E == 0) {
            obj->unk90 = func_800307AC(2, 5, &pos);
        } else if (D_8009C16F != 0) {
            obj->unk90 = func_800307AC(2, 9, &pos);
        } else {
            obj->unk90 = func_800307AC(2, 6, &pos);
            obj->unk6 = 2;
            *(s16 *)((u8 *)obj + 0xAC) = 0x63;
        }
    } else {
        obj->unk90 = func_800307AC(2, 5, &pos);
    }
    return 1;
}

/* NONMATCHING: 27/100 words differ because GCC merges the final helper calls. */
INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F2F80);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F3110);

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
    walkPath(obj, WALK_VERTICAL, WALK_DF6C);
}

/* Move horizontally and reverse direction on leaving the movement bounds. */
void func_800F36D4(Obj *obj) {
    walkPath(obj, WALK_HORIZONTAL, WALK_DF6C);
}

/* Move diagonally with matching X and Y signs. */
void func_800F38C8(Obj *obj) {
    walkPath(obj, WALK_SAME_SIGN, WALK_DF6C);
}

/* Move diagonally with opposite X and Y signs. */
void func_800F3AFC(Obj *obj) {
    walkPath(obj, WALK_OPPOSITE_SIGN, WALK_DF6C);
}

/* Return immediately. */
void func_800F3D2C(void) {
}

/* Return immediately. */
void func_800F3D34(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F3D3C);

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
        if (D_1F8001FC & 0x1000) {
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
    walkPath(obj, WALK_VERTICAL, WALK_DFFC);
}

/* Move horizontally and reverse at the X limits. */
void func_800F48F4(Obj *obj) {
    walkPath(obj, WALK_HORIZONTAL, WALK_DFFC);
}

/* Move diagonally and reverse at the Y limits. */
void func_800F4B14(Obj *obj) {
    walkPath(obj, WALK_SAME_SIGN, WALK_DFFC);
}

/* Move diagonally and reverse at the X limits. */
void func_800F4D74(Obj *obj) {
    walkPath(obj, WALK_OPPOSITE_SIGN, WALK_DFFC);
}

/* Return immediately. */
void func_800F4FD0(void) {
}

/* Return immediately. */
void func_800F4FD8(void) {
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F4FE0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F51D4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F57B4);

extern SBoxAttr D_800FDFF4[];
extern u8 D_8009C1BE;

/* Initialize the character object and choose its palette from its mode and progress. */
void func_800F598C(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_800FDFF4[obj->unk3].box[0];
    obj->unk6E = D_800FDFF4[obj->unk3].box[1];
    obj->unk70 = D_800FDFF4[obj->unk3].box[2];
    obj->unk72 = D_800FDFF4[obj->unk3].box[3];
    obj->unk1E = D_800FDFF4[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800FDFF4[obj->unk3].idx];
    obj->unk24 = D_800FDFF4[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    obj->unk8C = 0;
    obj->unkD = 0;
    if (obj->unkB6 != 0) {
        obj->unk6B = 0;
    } else {
        obj->unk6B = 0x80;
    }
    switch (obj->unkBA) {
    case 8:
        obj->unkD = 1;
        /* Keep the palette store ahead of the progress flag load. */
        *(volatile s16 *)&obj->unk8 = 0x7F48;
        if (D_8009C1BE == 0xFF) {
            obj->unk4 = 2;
        }
        break;
    case 9:
        obj->unkD = 1;
        obj->unk8 = 0x7B93;
        break;
    }
    state = *(volatile u8 *)&obj->unk4;
    flags = obj->unk1C;
    state++;
    obj->unk1C = flags | 0x80;
    obj->unk4 = state;
}

/* Object task: 0 = init (func_800F598C), 1 = animate + update (func_800F57B4),
   2 = advance, 3 = free (func_8001872C). */
void func_800F5B4C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_800F598C(obj);
        break;
    case 1:
        func_80022E44(obj);
        func_800F57B4(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

extern STypeAttr D_800FE054[];

/* Object init from type table D_800FE054 (see func_800EF658). */
void func_800F5BF4(Obj *obj) {
    obj->unk1E = D_800FE054[obj->unk3].unk1E;
    *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FE054[obj->unk3].idx];
    obj->unkD = 1;
    obj->unk24 = D_800FE054[obj->unk3].anims[obj->unkB4];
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
void func_800F5CF8(Obj *obj) {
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
void func_800F5D5C(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        obj->unk1E = D_800FE054[obj->unk3].unk1E;
        *(u32 *)((u8 *)obj + 0x3C) = D_1F8002C8[D_800FE054[obj->unk3].idx];
        obj->unkD = 1;
        obj->unk24 = D_800FE054[obj->unk3].anims[obj->unkB4];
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

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F5F20);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F6600);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F70D8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F78A0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F7D5C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F7F30);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F81D8);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F8480);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F869C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F8974);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F8BDC);

extern u8 D_8009C141;

/* Waits until D_8009C141 is clear and game-state byte 2 is set, then calls
   func_8001E220(0x35, 0, 0) (probably plays a sound); then resets. */
void func_800F91E4(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        if (D_8009C141 == 0 && D_8009BCA0.unk2 != 0) {
            func_8001E220(0x35, 0, 0);
            obj->unk6++;
        }
        break;
    case 1:
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

extern Obj *D_8009E66C;
extern u8 D_8009BCA6;

/* Start an interaction, wait for the helper and restore player control. */
void func_800F9278(Obj *obj) {
    Obj *speaker = D_8009E66C;
    SPos pos;
    Obj *helper;

    switch (obj->unk6) {
    case 0:
        speaker->unk5 = 2;
        speaker->unk6 = 0;
        D_800A539D = 4;
        D_800A539E = 0;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        speaker->unk2E = speaker->unk69 - 1;
        func_800EDC3C(speaker, 8, 0);
        pos = *(SPos *)&speaker->x;
        speaker->unk90 = func_800307AC(2, 53, &pos);
        obj->unk6++;
        break;
    case 1:
        helper = speaker->unk90;
        if (helper->unk4 == 2) {
            helper->unk4 = 3;
            func_800EDBE8(speaker, 3, 0);
            obj->unk6++;
        }
        break;
    case 2:
        obj->unk6 = 0;
        obj->unk5 = 0;
        D_8009BCA7 = 0;
        D_8009BCA6 = 0;
        D_8009BCAA = 0;
        D_800A5444 = 0;
        speaker->unk2E = 3;
        func_800EDC3C(speaker, 0, 0);
        speaker->unk68 = 0;
        speaker->unk6A = 0;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        speaker->unk5 = 0;
        speaker->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F9424);

/* Probably a menu-task step: set the task state byte to 3. */
void func_800F95BC(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800F5F20), 1 = update, 2 = close, 3 = free
   (func_8001891C). */
void func_800F95C8(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800F5F20(obj);
        obj->unk4++;
        break;
    case 1:
        func_800F9424(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

/* NONMATCHING: 3/119 words differ in the slot increment and first store after allocation. */
INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F9670);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800F984C);

/* Calls func_800F984C when sub-state byte 5 is 1. */
void func_800F9F68(u8 *task) {
    switch (task[5]) {
    case 0:
        break;
    case 1:
        func_800F984C(task);
        break;
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800F9FA0(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800F9670), 1 = run sub-state 1, 2 = close,
   3 = free. */
void func_800F9FAC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800F9670(obj);
        break;
    case 1:
        switch (obj->unk5) {
        case 0:
            break;
        case 1:
            func_800F984C(obj);
            break;
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FA054);

/* Return immediately. */
void func_800FA310(void) {
}

/* Return immediately. */
void func_800FA318(void) {
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FA320(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800FA054), 1 = update, 2 = close, 3 = free
   (func_8001891C). */
void func_800FA32C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800FA054(obj);
        obj->unk4++;
        break;
    case 1:
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FA3C4);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FA758);

extern u8 D_8009C30F;
extern u8 D_8009C310;
extern u8 D_8009C312;

/* Probably advances a pair of one-shot progress flags (1 -> 2) and picks the
   next sub-state: 2 if C310 is set, 1 after bumping C30F, 3 after C312. */
void func_800FABCC(Obj *obj) {
    u8 next;

    if (D_8009C310 == 1) {
        next = 2;
    } else if (D_8009C30F == 1) {
        D_8009C30F++;
        next = 1;
    } else if (D_8009C312 == 1) {
        D_8009C312++;
        next = 3;
    } else {
        return;
    }
    obj->unk5 = next;
    obj->unk6 = 0;
}

/* Progress step: three timed stages each bumping D_8009C310, then put the
   player back to state 1 and reset. */
void func_800FAC34(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        D_800A5398.unk4 = 4;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk8 = 0x1E;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk8 <= 0) {
            u8 *p = &D_8009C310;
            (*p)++;
            obj->unk8 = 0x1E;
            obj->unk6++;
        }
        break;
    case 2:
        if (--obj->unk8 <= 0) {
            u8 *p = &D_8009C310;
            (*p)++;
            obj->unk6++;
        }
        break;
    case 3: {
        u8 *p = &D_8009C310;
        D_800A5398.unk4 = 1;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        (*p)++;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FAD6C);

extern u8 D_8009C30F;
extern u8 D_8009C310;
extern u8 D_8009C312;
void func_800FA758(Obj *obj);
void func_800FAC34(Obj *obj);
void func_800FAD6C(Obj *obj);

static inline void dispatch_progress_step(Obj *obj) {
    u8 next;

    switch (obj->unk5) {
    case 0:
        if (D_8009C310 == 1) {
            next = 2;
        } else if (D_8009C30F == 1) {
            D_8009C30F++;
            next = 1;
        } else if (D_8009C312 == 1) {
            D_8009C312++;
            next = 3;
        } else {
            break;
        }
        obj->unk5 = next;
        obj->unk6 = 0;
        break;
    case 1:
        func_800FA758(obj);
        break;
    case 2:
        func_800FAC34(obj);
        break;
    case 3:
        func_800FAD6C(obj);
        break;
    }
}

/* Sub-state dispatcher: 0 = pick the next step from progress flags (same as
   func_800FABCC), 1-3 = run that step. */
void func_800FAF5C(Obj *obj) {
    dispatch_progress_step(obj);
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FB044(u8 *task) {
    task[4] = 3;
}

void func_800FA3C4(Obj *obj);

/* Initialize the progress task, dispatch its current step, or close it. */
void func_800FB050(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800FA3C4(obj);
        obj->unk4++;
        break;
    case 1:
        dispatch_progress_step(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB1C0);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB468);

extern Obj *D_8009E648;
extern u8 D_8009C306;

/* Run the dialogue, advance the progress counters, and restore player control. */
void func_800FB844(Obj *obj) {
    s32 phase = obj->unk6;
    Obj *speaker = D_8009E648;

    switch (phase) {
    case 0: {
        SPos pos;

        pos = *(SPos *)&speaker->x;
        speaker->unk90 = func_800307AC(2, 6, &pos);
        func_800F2E2C(speaker, 8, 0);
        obj->unk6 = 1;
        D_800A539D = 2;
        D_800A539E = 0;
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        break;
    }
    case 1: {
        Obj *text = speaker->unk90;

        if (text->unk4 == 2) {
            u8 *progress = &D_8009C113;

            text->unk4 = 3;
            (*progress)++;
            obj->unk6 = 2;
            func_8001E220(0x63, 0, 0);
            D_8009C306++;
        }
        break;
    }
    case 2:
        D_8009BCA7 = 0;
        D_8009BCA6 = 0;
        D_8009BCAA = 0;
        D_800A5444 = 0;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FB9E4);

extern s16 D_800FF788[7][2];

/* Checks the player position against 7 small trigger points (sub-state 3,
   remembering the index in unk24) and four fixed areas (sub-states 8-11). */
void func_800FBFA8(Obj *obj) {
    s32 i;
    s16 *tbl;
    s16 *xp;
    s16 *yp;
    s16 x, y;
    u8 next;

    i = 0;
    tbl = &D_800FF788[0][0];
    yp = tbl + 1;
    xp = tbl;
    x = D_800A53AA;
    y = D_800A53AE;
    for (; i < 7; yp += 2, i++, xp += 2) {
        if (x >= *xp && y >= *yp && *xp + 2 >= x && *yp + 2 >= y) {
            obj->unk5 = 3;
            obj->unk6 = 0;
            *(s16 *)&obj->unk24 = i;
            break;
        }
    }
    if (x >= 0x64 && x < 0x81 && y >= 0x1A4 && y < 0x1AD) {
        obj->unk5 = 8;
        obj->unk6 = 0;
        return;
    }
    if (x >= 0x6E && x < 0x81 && y >= 0x15C && y < 0x163) {
        next = 9;
    } else if (x >= 0x118 && x < 0x129 && y >= 0x10C && y < 0x111) {
        next = 0xB;
    } else if (x >= 0x127 && x < 0x139 && y >= 0x196 && y < 0x19B) {
        next = 0xA;
    } else {
        return;
    }
    obj->unk5 = next;
    obj->unk6 = 0;
}

extern u8 D_8009C309;

/* Walk the player upward for 84 frames, advancing progress on the first walk. */
void func_800FC0E8(Obj *obj) {
    s16 *py;
    s32 next;

    switch (obj->unk6) {
    case 0:
        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A53AA = 116;
        D_800A53AE = 426;
        D_800A53C6 = 2;
        D_800A5399 = 0;
        D_800A539C = 4;
        D_800A539D = 0;
        D_800A539E = 0;
        next = 2;
        if (D_8009C309) {
            next = 1;
        }
        obj->unk6 = next;
        obj->unk8 = 84;
        break;
    case 1:
        if (--obj->unk8 >= 0) {
            s16 *y = &D_800A53AE;
            (*y)--;
            if (obj->unk8 >= 11) {
                D_800A5399 = 0;
            }
        } else {
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A5399 = 1;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    case 2:
        if (--obj->unk8 >= 0) {
            py = &D_800A53AE;
            (*py)--;
            if (obj->unk8 == 42) {
                D_8009C309 = 1;
            }
            if (obj->unk8 >= 11) {
                D_800A5399 = 0;
            }
        } else {
            D_8009C309 = 2;
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A5399 = 1;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Scripted player walk: 0 = lock the game, place the player at (0x74,
   0x15A) and start an 84-frame timer; 1 = move the player down one pixel per
   frame, then unlock and reset. */
void func_800FC294(Obj *obj) {
    s16 *py;

    switch (obj->unk6) {
    case 0:
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        D_800A5398.x.h.i = 0x74;
        D_800A5398.y.h.i = 0x15A;
        D_800A5398.unk2E = 6;
        D_800A5398.unk1 = 0;
        D_800A5398.unk4 = 4;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk8 = 0x54;
        obj->unk6++;
        break;
    case 1:
        if (--obj->unk8 >= 0) {
            py = &D_800A5398.y.h.i;
            (*py)++;
            if (obj->unk8 >= 0xB) {
                D_800A5398.unk1 = 0;
            }
        } else {
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.unkA = 0;
            D_800A5398.unk1 = 1;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Scripted player walk (cf. func_800FC294): start at (0x12E, 0x197) and
   walk up (and left every other frame down to x 0x120) for 145 frames. */
void func_800FC3C0(Obj *obj) {
    s16 t;

    switch (obj->unk6) {
    case 0:
        D_8009BCA0.unk7 = 1;
        D_8009BCA0.unkA = 1;
        D_800A5398.x.h.i = 0x12E;
        D_800A5398.y.h.i = 0x197;
        D_800A5398.unk2E = 2;
        D_800A5398.unk1 = 0;
        D_800A5398.unk4 = 4;
        D_800A5398.unk5 = 0;
        D_800A5398.unk6 = 0;
        obj->unk8 = 0x91;
        obj->unk6++;
        break;
    case 1:
        t = obj->unk8 - 1;
        obj->unk8 = t;
        if (t >= 0) {
            if (t & 1) {
                s16 *px = &D_800A5398.x.h.i;
                if (*px >= 0x121) {
                    *px = *px - 1;
                }
            }
            {
                s16 *py = &D_800A5398.y.h.i;
                (*py)--;
            }
            if (obj->unk8 >= 0xB) {
                D_800A5398.unk1 = 0;
            }
        } else {
            D_8009BCA0.unk7 = 0;
            D_8009BCA0.unkA = 0;
            D_800A5398.unk1 = 1;
            D_800A5398.unk4 = 1;
            D_800A5398.unk5 = 0;
            D_800A5398.unk6 = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}


/* Move the player during the event and restore control when its timer expires. */
void func_800FC524(Obj *obj) {
    u8 unused[1]; /* Preserve the original eight-byte stack frame. */

    switch (obj->unk6) {
    case 0: {
        u8 state;

        D_8009BCA7 = 1;
        D_8009BCAA = 1;
        D_800A53AA = 0x120;
        D_800A53AE = 0x110;
        D_800A53C6 = 6;
        D_800A5399 = 0;
        D_800A539C = 4;
        D_800A539D = 0;
        D_800A539E = 0;
        state = obj->unk6;
        obj->unk8 = 0x91;
        obj->unk6 = state + 1;
        break;
    }
    case 1: {
        s16 timer = --obj->unk8;

        if (timer >= 0) {
            if (timer & 1) {
                s16 *x = &D_800A53AA;
                s16 pos = *x;

                if (pos < 0x12E) {
                    *x = pos + 1;
                }
            }
            {
                s16 *y = &D_800A53AE;
                ++*y;
            }
            if ((s16)obj->unk8 >= 11) {
                D_800A5399 = 0;
            }
        } else {
            D_8009BCA7 = 0;
            D_8009BCAA = 0;
            D_800A5399 = 1;
            D_800A539C = 1;
            D_800A539D = 0;
            D_800A539E = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FC688);

extern u8 D_8009C30E;
extern u8 D_8009C313;
void func_800FBFA8(Obj *obj);

/* Picks the next sub-state (unk5) from the selector, progress flags and the
   current stage/area. */
void func_800FC8B0(Obj *obj) {
    obj->unk6 = 0;
    if (D_800A5403 == 4 && D_8009C113 == 0) {
        obj->unk5++;
    } else if (D_8009C306 == 1) {
        obj->unk5 = 2;
    } else {
        func_800FBFA8(obj);
    }
    if (D_8009BCA0.unk8 == 1) {
        if (D_800A5403 == 5 && D_8009BCA0.unk9 == 0x3D) {
            obj->unk5 = 4;
        }
    } else {
        u8 *p = &D_8009C175;
        u8 c = *p;
        if (c == 2) {
            *p = c + 1;
            obj->unk5 = 5;
        }
    }
    {
        u8 *p = &D_8009C30E;
        u8 c = *p;
        u8 next;
        if (c == 1) {
            *p = c + 1;
            next = 7;
        } else if (D_8009C313 == 1) {
            D_8009C313 = 0;
            next = 6;
        } else {
            return;
        }
        obj->unk5 = next;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void func_800FC9EC(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void func_800FCA0C(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

/* Probably clears the task's sub-state bytes once byte 6 is zero. */
void func_800FCA2C(u8 *task) {
    if (task[6] == 0) {
        task[5] = 0;
        task[6] = 0;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCA4C);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCB34);

typedef struct {
    s16 id, character, base, animation;
    s16 param[4];
    s16 field10, field12, x, y, subtype, variant;
} Info2Spawn;

extern Info2Spawn *D_800FF8D8;

/* Populate the object slots from the spawn list, retaining each entry's index. */
void func_800FCCA4(Obj *parent) {
    /* Keep the list across allocation calls and read the next ID before advancing i. */
    register Info2Spawn *list __asm__("s3") = D_800FF8D8;
    Info2Spawn *p;
    Obj *obj;
    s32 i, next;
    register s32 id __asm__("v0");
    s32 end;
    s32 kind;

    i = 0;
    p = list;
    if (p->id == 255) {
        return;
    }
    end = 255;
    kind = 0x30;
    do {
        obj = func_80018354();
        next = i + 1;
        if (obj) {
            obj->unk0 = 1;
            obj->unk2 = kind;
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
            D_8009E640[(s16)i] = obj;
            obj->unk90 = parent;
        }
        p = &list[(s16)next];
        id = p->id;
        i = next;
    } while (id != end);
}

/* Calls func_80022A50 while sub-state byte 5 is zero. */
void func_800FCE30(u8 *task) {
    if (task[5] == 0) {
        func_80022A50();
    }
}

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FCE60(u8 *task) {
    task[4] = 3;
}

/* Object task: 0 = init (func_800FCCA4), 1 = animate while sub-state is 0,
   2 = close, 3 = free (func_8001891C). */
void func_800FCE6C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800FCCA4(obj);
        obj->unk4++;
        break;
    case 1:
        if (obj->unk5 == 0) {
            func_80022A50(obj);
        }
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FCF24);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FD410);

INCLUDE_ASM("asm/overlays/info2/nonmatchings/info2", func_800FD848);

/* Probably a menu-task step: set the task state byte to 3. */
void func_800FDB1C(u8 *task) {
    task[4] = 3;
}

/* Menu task: 0 = init (func_800FCF24), 1 = update, 2 = close, 3 = free
   (func_8001891C). */
void func_800FDB28(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_800FCF24(obj);
        obj->unk4++;
        break;
    case 1:
        func_800FD848(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 3:
        func_8001891C((s32 *)obj);
        break;
    }
}
