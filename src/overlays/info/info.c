#include "common.h"
#include "agentS_obj.h"
#include "agentW3_info.h"

extern SAnimSet D_800EDAC0[];
extern SAnimSet D_800EDB30[];
extern u8 *D_800EDAE4;


/* Wait for the event, run position triggers and the subtype update, or finish. */
void func_800E7574(Obj *obj) {
    u8 state = obj->unk5;
    s16 x;

    switch (state) {
    case 0:
        if (D_8009BCA0.unk2) {
            obj->unk5 = state + 1;
        }
        func_8002A334(obj);
        break;
    case 1:
        x = D_800A53AA;
        if (x < -0x70) {
            if ((u32)((u16)D_800A53AE - 0x138) < 0x21) {
                func_80029BD8((u8 *)obj, 1, 0);
            }
        } else if (x >= 0x119 && (u32)((u16)D_800A53AE - 0x100) < 0x77) {
            func_80029BD8((u8 *)obj, 1, 1);
        }
        D_8007C5D4[obj->unk3](obj);
        break;
    case 2:
        func_8002CFF4(obj);
        break;
    }
}

/* Starts the object's stored animation (unk74, frame unk76) from its set. */
void func_800E76A8(Obj *obj) {
    obj->unk24 = D_800EDAC0[obj->unk3].anims[obj->unk74];
    func_80022A24(obj, obj->unk76);
}

/* NONMATCHING notes: switch(unk5) cases 0-5, case 0 checks unkC==0x23; best 2 words off (bltz vs bnez in case tree). */
/* Start the special animation in substate zero and advance active animations. */
void func_800E76F8(Obj *obj) {
    s16 state = obj->unk5;

    if (state >= 6) {
        return;
    }
    if ((u8)state > 0) {
        goto update;
    }
    /* Preserve the original second state check. */
    if ((s8)state != 0) {
        return;
    }
    if (obj->unkC == 0x23) {
        func_80022C08(obj, 0x6C);
    } else {
    update:
        func_80022E44(obj);
    }
    if (obj->unk1) {
        func_80022A50(obj);
    }
}

typedef struct InfoSpriteType {
    u16 layer, palette;
    s16 model, pad;
    void **animations;
} InfoSpriteType;

extern InfoSpriteType D_800EDAB8[];
extern u8 D_8009C15C;

/* Set up the sprite and update its animation according to its substate. */
void func_800E7780(Obj *obj) {
    u8 state = obj->unk4;
    s32 selection = 1;

    switch (state) {
    case 0: {
        s32 frame = obj->unk76;

        obj->unk1E = D_800EDAB8[obj->unk3].layer;
        obj->unk8 = D_800EDAB8[obj->unk3].palette;
        obj->unk3C = D_1F8002C8[D_800EDAB8[obj->unk3].model];
        obj->unk24 = D_800EDAB8[obj->unk3].animations[obj->unk74];
        func_80022A24(obj, frame);
        *(volatile s32 *)&obj->unk8C = 0;
        obj->unkA = 13;
        obj->unkD = 0;
        if (D_8009C15C == 0xFF) {
            s32 variant;
            s32 expected;

            if (D_8009C120 == selection) {
                variant = obj->unkC;
                if (variant == 0x1C) {
                    goto palette;
                }
                expected = 0x22;
                goto checkVariant;
            }
            variant = obj->unkC;
            if (variant == 0x23) {
                goto palette;
            }
            expected = 0x29;
        checkVariant:
            if (variant == expected) {
            palette:
                obj->unk8 = 0x7F88;
            }
        }
        obj->unk4++;
        break;
    }
    case 1: {
        s32 substate = obj->unk5;

        if (substate >= 6) {
            return;
        }
        if ((u8)substate > 0) {
            goto update;
        }
        if (substate != 0) {
            return;
        }
        if (obj->unkC == 0x23) {
            func_80022C08(obj, 0x6C);
        } else {
        update:
            func_80022E44(obj);
        }
        if (obj->unk1) {
            func_80022A50(obj);
        }
        break;
    }
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_80018780(obj);
        break;
    }
}

extern u8 D_800118F0[];
extern void *D_80010814;
extern s32 D_1F8002F0[];
extern u8 D_8009C213, D_8009BCD8;
void func_800ED1D4(Obj *obj, u8 type);
void func_800ED298(Obj *obj);

/* Probably: player setup, as func_800E8358 in info3. Point D_8009B698 at
   the state block after the object, reset it, pick the variant from progress
   flags, set the default animation and enter state 1 with substate 0x63
   (state 4, substate 5 when D_8009C618 is 3; raised by 8 when it is 4). */
void func_800E79A4(Obj *obj) {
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
        if (((GameStateView4A *)&D_8009BCA0)->unk4A != 0 &&
            ((GameStateView4A *)&D_8009BCA0)->unk4A != 2) {
            obj->unk2E = 4;
        }
        if (D_8009C26E) {
            obj->unk3 = 1;
        }
        if (D_8009C36E) {
            obj->unk3 = 2;
        }
        obj->unk9A = D_8009BCD8;
        obj->unk98 = D_8009BCA0.unk38;
        obj->unkF = -8;
        obj->unk3C = D_1F8002F0[0];
        obj->unk24 = D_80010814;
        func_800229FC(obj);
        func_800ED1D4(obj, 1);
        if (D_8009C213 == 3) {
            func_800ED298(obj);
        }
        D_800A5403 = 0;
        obj->unk4 = 1;
        obj->unk5 = 0x63;
        obj->unk6 = 0;
        switch (D_8009C618) {
        case 4:
            (*(s16 **)((u8 *)obj + 0x40))[1] += 8;
            obj->y.h.i += 8;
            break;
        case 3:
            (*(s16 **)((u8 *)obj + 0x40))[1] = -0x49;
            obj->unk2E = 6;
            obj->unk4 = 4;
            obj->unk5 = 5;
            obj->unk6 = 0;
            obj->unk7 = 0;
            break;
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
void func_800E7C00(Obj *obj) {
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
void func_800E7DF8(Obj *obj, s16 mode, u16 dir) {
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
void func_800E80C0(Obj *obj) {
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

void func_800E80C0(Obj *obj);
s32 func_800EBAA8(Obj *obj, s32 x, s32 y, s32 angle);

/* Update controller-driven movement and consume the contact state. */
void func_800E8384(Obj *obj) {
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

            func_800E80C0(obj);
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
            func_800EBAA8(obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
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

/* Reset movement and apply the pending event to the player. */
void func_800E84E8(Obj *obj) {
    /* Keep the pending flag address across calls that process its event. */
    register u8 *event __asm__("s1");
    u8 *id;
    u8 next;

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
        func_800E80C0(obj);
        obj->unk6++;
        /* fall through */
    case 1:
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        event = &D_8009BCA8;
        if (event[0] == 0) {
            break;
        }
        /* Advance a fresh pointer for each ID read so GCC uses the saved base. */
        id = event;
        id++;
        obj->unkE2 = *id;
        id = event;
        id++;
        switch (*id) {
        case 15:
            D_8009C1BD = 5;
            func_80029944(*id, 1);
            event[0] = 0;
            break;
        case 17:
            D_8009C1BF = 4;
            func_80029944(*id, 1);
            event[0] = 0;
            break;
        case 154:
            D_8009C27B = 0;
            event[0] = 0;
            break;
        case 9:
            D_8009C619 = 0;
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
            event[0] = 0;
            obj->unk4 = 4;
            obj->unk5 = 4;
            obj->unk6 = 0;
            obj->unk7 = 0;
            id = event;
            id++;
            next = *id;
            D_8009BCA7 = 1;
            D_8009BCAA = 1;
            D_8009C618 = 3;
            func_80029944(next, 1);
            break;
        case 14:
            obj->unk0 = 4;
            obj->unkA4 = 0;
            obj->unkA5 = 0;
            obj->unk9C = 1;
            obj->unk1 = 1;
            obj->unkA7 = 0;
            obj->unk0 = 4; /* The second state write is present in this path. */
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
        case 155:
        default:
            D_8009BCA8 = 0;
            break;
        }
        break;
    case 2:
        break;
    }
}

/* Animate the upward movement and request the task transition after two timers. */
void func_800E87DC(Obj *obj) {
    u8 unused; /* Preserve the original stack frame. */

    switch (obj->unk6) {
    case 0: {
        u8 *playerState;

        obj->unk0 = 4;
        playerState = D_8009B698;

        *(s16 *)(playerState + 0x20) = 0;
        *(s16 *)(playerState + 0x2E) = 0xFF;
        func_800E80C0(obj);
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
            D_8009BCA0.unk3D = 3;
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
void func_800E898C(Obj *obj) {
    u8 *state;
    Obj *effect;
    s16 target;

    switch (obj->unk6) {
    case 0:
        obj->unk0 = 5;
        func_800242AC((u8 *)obj);
        obj->unkF = -12;
        obj->unk6B = 1;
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
        func_800E80C0(obj);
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
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk0 = 1;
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


extern u8 D_8009BCDD;

/* Set unk2E from the held direction buttons (0 to 7, 8 = none). */
#define INFO_PAD_DIRECTION(obj)                                   \
    {                                                              \
        u16 facing = (obj)->unk2E & 7;                             \
                                                                   \
        (obj)->unk2E = facing;                                     \
        if (D_8009C9D8[0] & 0x10) {                                \
            if (D_8009C9D8[0] & 0x20) {                            \
                (obj)->unk2E = 1;                                  \
            } else if (D_8009C9D8[0] & 0x80) {                     \
                (obj)->unk2E = 3;                                  \
            } else {                                               \
                (obj)->unk2E = 2;                                  \
            }                                                      \
        } else if (D_8009C9D8[0] & 0x40) {                         \
            if (D_8009C9D8[0] & 0x20) {                            \
                (obj)->unk2E = 7;                                  \
            } else if (D_8009C9D8[0] & 0x80) {                     \
                (obj)->unk2E = 5;                                  \
            } else {                                               \
                (obj)->unk2E = 6;                                  \
            }                                                      \
        } else if (D_8009C9D8[0] & 0x80) {                         \
            (obj)->unk2E = 4;                                      \
        } else if (D_8009C9D8[0] & 0x20) {                         \
            (obj)->unk2E = 0;                                      \
        } else {                                                   \
            (obj)->unk2E = facing | 8;                             \
        }                                                          \
    }

/* Player control by unk5: 0 = stand and read the pad, 1 = walk
   (func_800E8384), 2 = stand facing, 0x30 = event start, 0x63 = wait for
   D_8009BCDD to clear. As info3 func_800E9990 without the map contact and
   the rectangle test. */
void func_800E8BD0(Obj *obj) {
    s16 i;
    s16 *rect;

    *((u8 *)obj + 0xE2) = 0; /* Obj field 0xE2 is still padding. */
    switch (obj->unk5) {
    case 0:
        D_8009BCA0.unk978 = 1;
        INFO_PAD_DIRECTION(obj);
        if (D_8009BCA2 != 0) {
            u8 phase = obj->unk6;

            switch (phase) {
            case 0:
                obj->unk6 = phase + 1;
                /* fall through */
            case 1:
                if (D_8009C377 != 0) {
                    func_800E7C00(obj);
                } else {
                    func_800E80C0(obj);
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
            } else {
                obj->unkAC = 0;
            }
        }
        break;
    case 1:
        D_8009BCA0.unk978 = 1;
        INFO_PAD_DIRECTION(obj);
        func_800E8384(obj);
        break;
    case 2:
        switch (obj->unk6) {
        case 0:
            obj->unk2E |= 8;
            func_800E80C0(obj);
            obj->unk6++;
            break;
        case 1:
            if (D_8009C377 != 0) {
                func_800E7C00(obj);
            } else {
                func_800E80C0(obj);
                func_80022A50(obj);
            }
            break;
        }
        break;
    case 0x30:
        func_800E84E8(obj);
        break;
    case 0x63:
        obj->unkAC = 0;
        switch (obj->unk6) {
        case 0:
            *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
            func_800E80C0(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            if (D_8009C377 != 0) {
                func_800E7C00(obj);
            } else {
                func_800E80C0(obj);
            }
            break;
        }
        if (D_8009BCDD == 0) {
            obj->unk4 = 1;
            obj->unk5 = 0;
            obj->unk6 = 0;
            obj->unk7 = 0;
            D_8009BCA2 = 1;
        }
        break;
    }
}

void func_800227A4(Obj *obj, s32 angle, s32 speed);

/* Player mode dispatcher by unk5: 0 = idle animation, 1 = timed pose,
   2 = timed walk in direction unk2E, 3 = stand facing, 4 and 5 = the
   scripted sequences func_800E87DC / func_800E898C, 6 = set unk1. */
void func_800E9038(Obj *obj) {
    switch (obj->unk5) {
    case 0:
        if (D_8009C377 != 0) {
            func_800E7C00(obj);
            break;
        }
        if (obj->unk0 == 5) {
            func_80022A50(obj);
            break;
        }
        *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
        func_800E80C0(obj);
        break;
    case 1:
        switch (obj->unk6) {
        case 0:
            *(u16 *)(D_8009B698 + 0x2C) = obj->unk2E |= 8;
            func_800E80C0(obj);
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
            func_800E80C0(obj);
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
            func_800EBAA8(obj, obj->unk40->h.i, obj->y.h.i, (s16)obj->unk2E);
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
            func_800E80C0(obj);
            obj->unk6++;
            /* fall through */
        case 1:
            if (D_8009C377 != 0) {
                func_800E7C00(obj);
            } else {
                func_800E80C0(obj);
            }
            break;
        }
        break;
    case 4:
        func_800E87DC(obj);
        break;
    case 5:
        func_800E898C(obj);
        break;
    case 6:
        obj->unk1 = 1;
        break;
    case 7:
        break;
    }
}

void func_800288C4(void);
void func_800E8BD0(Obj *obj);
extern u16 D_1F8001FE;
extern u8 D_8009EB58[];

/* Player task: save the pad state, apply the fallback preset for variants
   1 and 2, reset an out-of-range D_8009C618, run the state (0 = setup,
   1 = func_800E8BD0, 2 = to state 3, 4 = mode dispatcher), publish the
   camera target and restore the pad state. */
void func_800E92C0(Obj *obj) {
    u16 pad[4];
    u16 pressed, released;

    /* Keep the short copy as a call when GCC recognizes memcpy. */
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
        copy(pad, (u16 *)D_8009C9D8, 8);
    }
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
        func_800E79A4(obj);
        break;
    case 1:
        func_800E8BD0(obj);
        break;
    case 2:
        obj->unk4 = 3;
        break;
    case 4:
        func_800E9038(obj);
        break;
    case 3:
        break;
    }
    /* Pointer reads keep each load after the previous camera store. */
    D_1F80016A = (*(s16 **)((u8 *)obj + 0x40))[1];
    D_1F80016E = *(s16 *)((u8 *)obj + 0x16);
    D_1F800172 = (*(s16 **)((u8 *)obj + 0x44))[1];
    {
        void *(*copy)(void *, const void *, u32) = memcpy;
        copy((u16 *)D_8009C9D8, pad, 8);
    }
    D_1F8001FC = pressed;
    D_1F8001FE = released;
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E9484);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E9EB8);

extern u16 D_800EDAEC[][6];

/* Probably: draw the two-part map marker sprite at the object's position
   (shifted 32 up-left once positive), brightness unk6B, each half with its
   own texture page and CLUT from D_800A39D0. */
void func_800EA3A4(Obj *obj) {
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
            entry = D_800EDAEC[i];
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

extern u16 *D_1F800390;
extern u8 *D_1F800394;
extern u16 LoadClut(void *clut, s32 x, s32 y);

/* Map screen setup (same as info2 func_800EBD48): map header, 16 KB of cell
   flags, texture pages and CLUT. */
void func_800EA694(void) {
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
        D_800EDAE4[i] = *src++;
    }
    clut = &D_800A39D0.clutData;
    *clut = D_1F800394;
    D_800A39D0.img = D_1F800394 + 0x220;
    D_800A39D0.tpage0 = GetTPage(1, 0, 0x300, 0);
    D_800A39D0.clut0 = LoadClut(*clut + 0x14, 0x80, 0x1FE);
    D_800A39D0.tpage1 = GetTPage(1, 0, 0x380, 0);
    D_800A39D0.clut1 = GetClut(0x80, 0x1FE);
}
