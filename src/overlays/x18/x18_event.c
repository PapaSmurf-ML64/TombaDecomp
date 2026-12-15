#include "common.h"
#include "agentS_obj.h"

extern SAnimSet D_80119808[], D_801198B4[];
void func_80115F2C(Obj *obj);
void func_801162CC(Obj *obj);
void func_801164FC(Obj *obj);

/* Update the starting frame when the requested animation changes. */
void func_80115EA8(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_80119808[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_80115F2C);

/* Run the secondary handler while the substate is zero. */
void func_8011629C(Obj *obj) {
    if (obj->unk5 == 0) {
        func_80115F2C(obj);
    }
}

extern SBoxAttr D_80119800[];

/* Load the subtype configuration and close the object if its progress flag is unset. */
void func_801162CC(Obj *obj) {
    u8 state, flags;

    obj->unk6C = D_80119800[obj->unk3].box[0];
    obj->unk6E = D_80119800[obj->unk3].box[1];
    obj->unk70 = D_80119800[obj->unk3].box[2];
    obj->unk72 = D_80119800[obj->unk3].box[3];
    obj->unk1E = D_80119800[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_80119800[obj->unk3].idx];
    obj->unk24 = D_80119800[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    state = obj->unk4 + 1;
    obj->unkF = -4;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unkA = 0;
    obj->unk5 = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
    if (D_8009C155 != 0xFF) {
        obj->unk4 = 3;
    }
}

/* Dispatch object initialization, animation, state advance and removal. */
void func_80116444(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0:
        func_801162CC(obj);
        break;
    case 1:
        func_80022E44(obj);
        if (obj->unk5 == 0) {
            func_80115F2C(obj);
        }
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}

static inline void set_spawn_position(Obj *child, SpawnRecord *entry) {
    child->unk2E = entry->facing;
    child->unk3 = entry->subtype;
    child->unkC = entry->unk1A;
    child->x.h.i = entry->x;
    child->y.h.i = entry->y;
    child->z.h.i = entry->z;
}

/* Copy the extended record fields. */
static inline void set_spawn_parameters(Obj *child, SpawnRecord *entry) {
    child->unkB4 = entry->variant;
    child->unkB8 = entry->unk10;
    child->unkBA = entry->unk0E;
    child->unk74 = entry->unk06;
    child->unk76 = entry->unk08;
    child->unk78 = entry->unk0A;
    child->unk7A = entry->unk0C;
}

extern SpawnRecord *D_8011986C;

/* Spawn the list and close selected children based on progress flags. */
void func_801164FC(Obj *parent) {
    SpawnRecord *list = D_8011986C;
    SpawnRecord *entry;
    Obj *obj;
    s16 i = 0;
    u32 one;
    u8 *flags;

    /* Check the sentinel before GCC reserves the flag base and constant. */
    entry = list;
    if (entry->flags == 0xFF) {
        return;
    }
    one = 1;
    flags = &D_8009C1A9;

    for (; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk2 = 0x1A;
                obj->unk0 = one;
                obj->unkA = 0x10;
                set_spawn_position(obj, entry);
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                set_spawn_position(obj, entry);
                set_spawn_parameters(obj, entry);
                obj->unk90 = parent;
            }
            /* The original checks the new slot even if allocation failed. */
            if (obj->unkBA == one) {
                if (flags[0] != obj->unkBA) {
                    obj->unk4 = 2;
                }
                if (*(u8 *)((u32)flags + 0x19F)) {
                    obj->unk4 = 2;
                }
            }
        }
    }
}

/* Return immediately. */
void func_80116728(void) {
}

/* Set the object's state to 3. */
void func_80116730(Obj *obj) {
    obj->unk4 = 3;
}

/* Initialize the object, advance its state, or release it. */
void func_8011673C(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801164FC(obj);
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

extern SpawnRecord *D_801198A8;

/* Spawn type-0x32 actors and attach the unflagged entries to the parent task. */
void func_801167D4(Obj *parent) {
    SpawnRecord *list = D_801198A8;
    SpawnRecord *entry;
    Obj *obj;
    s16 i;

    for (i = 0, entry = list; entry->flags != 0xFF; entry = &list[++i]) {
        /* Test the type bit with a fresh load after the sentinel check. */
        if (*(volatile u16 *)&entry->flags & 0x80) {
            obj = func_80018474();
            if (obj) {
                obj->unk0 = 1;
                obj->unk2 = 0x32;
                obj->unkA = 0x10;
                set_spawn_position(obj, entry);
            }
        } else {
            obj = func_80018354();
            if (obj) {
                obj->unk0 = 3;
                obj->unk2 = 0x32;
                obj->unkA = 0;
                set_spawn_position(obj, entry);
                set_spawn_parameters(obj, entry);
                obj->unk90 = parent;
            }
        }
    }
}

extern u8 D_8009C17E, D_8009C180;
extern u8 D_8009C341, D_8009C342;

/* Initialize the task and set two progress flags, or advance its closing state. */
void func_801169AC(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        func_801167D4(obj);
        if (D_8009C17E == 0xFF) {
            D_8009C341 = 1;
        } else {
            D_8009C341 = 0;
        }
        if (D_8009C180 == 0xFF) {
            D_8009C342 = 1;
        } else {
            D_8009C342 = 0;
        }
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

/* Update the starting frame when the requested animation changes. */
void func_80116A9C(Obj *obj, s16 animation, s16 frame) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_801198B4[obj->unk3].anims[animation];
        func_80022A24(obj, frame);
        obj->unkD2 = animation;
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_80116B20);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_80116F88);

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_801172FC);

extern u16 D_800A544A;

static inline void x18InteractionAnimation(Obj *obj, s16 animation) {
    if (animation != obj->unkD2) {
        obj->unk24 = D_801198B4[obj->unk3].anims[animation];
        func_80022A24(obj, 0);
        obj->unkD2 = animation;
    }
}

/* Run message 5 and restore the animation and facing during cleanup. */
void func_8011764C(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            x18InteractionAnimation(obj, 4);
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 5, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            goto finish;
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
    finish:
        obj->unk6 = 9;
        break;
    case 9:
        D_8009BCA0.unk7 = 0;
        D_8009BCA0.unkA = 0;
        /* Keep the player reset before the animation check and the facing restore before the state reset. */
        D_800A5398.unkB2 = 0;
        D_1F8001C6 = 0;
        x18InteractionAnimation(obj, 1);
        *(volatile u16 *)&obj->unk2E = *(u16 *)obj->padBC;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_801178DC);

/* Run the interaction and finish it when the helper or timer completes. */
void func_80117FD4(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            x18InteractionAnimation(obj, 4);
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 10, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            x18InteractionAnimation(obj, 1);
            goto finish;
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
    finish:
        obj->unk6 = 9;
        break;
    case 9: {
        s16 facing;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

extern u8 D_8009C190;

/* Run the interaction and finish it when the helper or timer completes. */
void func_80118264(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            x18InteractionAnimation(obj, 4);
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 11, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            *(volatile s16 *)&obj->unk20 = 4;
            if (!D_8009C190) {
                func_8001E220(0x84, 0, 0);
                obj->unk20 = 200;
            }
            obj->unk6 = 8;
            x18InteractionAnimation(obj, 1);
        }
        break;
    case 8:
        if (--obj->unk20 > 0) {
            break;
        }
        obj->unk6 = 9;
        break;
    case 9: {
        s16 facing;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_8011852C);

/* Run the object interaction and restore its saved orientation when it ends. */
void func_80118824(Obj *obj) {
    SPos pos;
    s32 state = obj->unk6;

    switch (state) {
    case 0:
        if (obj->unk68) {
            pos = *(SPos *)&obj->x;
            D_8009BCAA = 1;
            D_8009BCA7 = 1;
            D_8009C618 = 2;
            D_800A539C = 5;
            D_800A539D = 0;
            D_800A539E = 0;
            {
                u8 facing = obj->unk68;
                *(s16 *)obj->padBC = obj->unk2E;
                obj->unk2E = facing & 1;
            }
            x18InteractionAnimation(obj, 4);
            pos = *(SPos *)&obj->x;
            obj->unk90 = func_800307AC(3, 13, &pos);
            obj->unk6++;
        }
        break;
    case 1:
        func_80022A50(obj);
        if (obj->unk90->unk4 == 2) {
            obj->unk90->unk4 = 3;
            x18InteractionAnimation(obj, 1);
            obj->unk6 = 9;
        }
        break;
    case 9: {
        s16 facing;
        D_8009BCA7 = 0;
        D_8009BCAA = 0;
        D_800A544A = 0;
        facing = *(volatile s16 *)obj->padBC;
        D_1F8001C6 = 0;
        *(volatile s16 *)&obj->unk2E = facing;
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        obj->unk68 = 0;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    }
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_80118A8C);

extern u8 D_8009C184;

/* Choose an interaction from progress flags on contact or consume a pending event. */
void func_80119388(Obj *obj) {
    if (obj->unk68) {
        if (D_8009C190 == 0xFF) {
            obj->unk5 = 9;
        } else if (D_8009C180 == 0xFF) {
            if (D_8009C342) {
                obj->unk5 = 7;
            } else {
                obj->unk5 = 6;
            }
        } else if (!D_8009C184) {
            obj->unk5 = 1;
        } else if (!D_8009C17E) {
            obj->unk5 = 2;
        } else if (D_8009C17E != 0xFF) {
            obj->unk5 = 3;
        } else if (D_8009C341) {
            obj->unk5 = 5;
        } else {
            obj->unk5 = 4;
        }
        obj->unk6 = 0;
    } else if (D_8009BCA0.unk8) {
        D_8009BCA0.unk8 = 0;
        switch (D_8009BCA0.unk9) {
        case 0x99:
            if (D_8009C180 == 0xFF && D_8009C342 && D_8009C190 != 0xFF) {
                obj->unk5 = 8;
                obj->unk6 = 0;
            }
            break;
        case 8:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            if (D_8009C173 && D_8009C184 != 0xFF) {
                obj->unk5 = 10;
                obj->unk6 = 0;
            }
            break;
        }
    }
}

extern SBoxAttr D_801198AC[];
extern u8 D_800A53A7;

/* Initialize subtype collision bounds, animation and layer. */
void func_80119504(Obj *obj) {
    u8 flags, state;

    obj->unk6C = D_801198AC[obj->unk3].box[0];
    obj->unk6E = D_801198AC[obj->unk3].box[1];
    obj->unk70 = D_801198AC[obj->unk3].box[2];
    obj->unk72 = D_801198AC[obj->unk3].box[3];
    obj->unk1E = D_801198AC[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_801198AC[obj->unk3].idx];
    obj->unk24 = D_801198AC[obj->unk3].anims[obj->unkB4];
    func_800229FC(obj);
    flags = obj->unk1C | 0x80;
    obj->unkD = 1;
    obj->unk8 = 0x780C;
    state = obj->unk4;
    obj->unkA = 2;
    obj->unk8C = 0;
    obj->unk68 = 0;
    obj->unk1C = flags;
    obj->unkF = D_800A53A7 + 1;
    obj->unk4 = state + 1;
}

INCLUDE_ASM("asm/overlays/x18/nonmatchings/x18_event", func_8011967C);
