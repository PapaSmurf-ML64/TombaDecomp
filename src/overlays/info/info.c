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
void func_800EBAA8(Obj *obj, s32 x, s32 y, s32 angle);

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

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E84E8);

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

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800E8BD0);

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

/* The signed size makes this a non-builtin declaration, so GCC emits the
   call instead of an inline copy. */
void *memcpy(void *, const void *, s32);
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
    memcpy((u16 *)D_8009C9D8, pad, 8);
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

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EA7A8);

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EAED4);

/* Build ten rows of twelve map indices from the current scroll position. */
void func_800EB180(Obj *obj) {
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

extern u8 *D_800EDAE8;
void func_800EA7A8(s32 layer, u8 *buf);

/* Scroll the map, refresh both texture pages and select the brightness. */
void func_800EB328(Obj *obj) {
    s16 *x = &D_1F800176;
    /* Keep the buffer live across each redraw and upload. */
    register u8 *buf __asm__("s0");

    /* Commit the scroll values before reloading the offsets. Use the scratchpad
       address for the first Y read so GCC keeps the two reads separate. */
    *(volatile s32 *)&obj->unk30 = *x + 161;
    *(volatile s32 *)&obj->unk34 = *(s16 *)((u8 *)SCR + 0x17A) - 239;
    obj->unk40->h.i = 31 - ((*(volatile u16 *)x + 160) & 31);
    obj->y.h.i = 31 - ((D_1F80017A[0] - 240) & 31);
    func_800EB180(obj);

    buf = D_800EDAE8;
    func_800EA7A8(0, buf);
    func_8001745C(buf, 768, 0, 128, 256);
    DrawSync(0);
    buf = D_800EDAE8;
    func_800EA7A8(1, buf);
    func_8001745C(buf, 896, 0, 64, 256);
    switch (D_800A5403) {
    case 0:
        obj->unk6B = 0;
        break;
    case 1:
        obj->unk6B = 128;
        break;
    default:
        obj->unk6B = 255;
        break;
    }
}

/* Map screen task (same as info2 func_800ECB64). */
void func_800EB450(Obj *obj) {
    u8 state = obj->unk4;
    s16 v;

    switch (state) {
    case 0:
        func_800EA694();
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
        func_800EB180(obj);
        obj->unk6B = 0x80;
        obj->unk4++;
        break;
    case 1:
        func_800EB328(obj);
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
void func_800EB574(Obj *player, Obj *obj) {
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
        (obj->unk2 != 0x25 || !D_8009C3CC[obj->unkC]) &&
        player->unk69 == ((player->unk2E & 7) >> 1) + 1) {
        player->unkAC = 2;
        obj->unk68 = 1;
        player->unk90 = obj;
        D_1F80019E = 0;
    }
}

extern u8 D_1F8001A5, D_800A5401;
extern s16 *D_800A53BC;
extern s16 D_800EDADC[][4];
extern Obj **D_1F80021C;
extern s16 D_1F800246;

/* Refresh area bounds and test the player against qualifying active objects. */
void func_800EB804(void) {
    if (D_1F8001A5 == 0) {
        s16 *bounds = D_800EDADC[D_800A53BC[1]];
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
                    case 0x19:
                    case 0x25:
                    case 0x26:
                        func_800EB574(player, obj);
                        break;
                    }
                }
            }
        }
    }
}

/* Push the object outside its eight-pixel cell along the selected axis. */
void func_800EB978(Obj *obj, s16 x, s16 y, s16 flags) {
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

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EBAA8);

/* Sets unk68 if the map cell at (x, y) has flag 0x80. */
void func_800EBD5C(Obj *obj, s16 x, s16 y) {
    if (!(obj->unk0 & 4)) {
        s32 row = ((y - 0x30) >> 3) * D_800A39D0.w;
        obj->unk68 = 0;
        if (D_800EDAE4[(s16)(((x + 0x80) >> 3) + row)] & 0x80) {
            obj->unk68 = 1;
        }
    }
}

/* Starts the object's stored animation (unk74, frame unk76) from its set. */
void func_800EBDD8(Obj *obj) {
    obj->unk24 = D_800EDB30[obj->unk3].anims[obj->unk74];
    func_80022A24(obj, obj->unk76);
}

/* Thin wrapper around func_80022A50. */
void func_800EBE28(Obj *obj) {
    func_80022A50(obj);
}

/* Animates, then calls func_800EBAA8 with the object's x, y and 2*unk2E. */
void func_800EBE48(Obj *obj) {
    func_80022A50(obj);
    func_800EBAA8(obj, obj->unk40->h.i, ((s16 *)&obj->y)[1], obj->unk2E * 2);
}

/* Sub-state: clear velocities once, then animate (unless paused) and count
   down the timer, resetting the sub-state when it expires. */
void func_800EBE8C(Obj *obj) {
    switch (obj->unk6) {
    case 0:
        obj->unk7C = 0;
        obj->unk7E = 0;
        obj->unk80 = 0;
        obj->unk82 = 0;
        obj->unk6++;
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            if (--obj->unk20 == 0) {
                obj->unk6A = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}


/* Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C)
   unless the target direction byte unk69 says to stop, track the map cell,
   and count down the timer.  */
void func_800EBF30(Obj *obj) {
    u8 s = obj->unk6;
    u16 a;

    switch (s) {
    case 0:
        obj->unk6 = s + 1;
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            a = obj->unk2E;
            if (obj->unk69 != a + 1) {
                *(s32 *)obj->unk40 += func_800229CC((s16)(a << 6), obj->unk7C) << 8;
                obj->y.w += func_8002299C((s16)(a << 6), obj->unk7C) << 8;
                func_800EBAA8(obj, obj->unk40->h.i, ((s16 *)&obj->y)[1], obj->unk2E * 2);
            } else {
                obj->unk69 = 0;
            }
            if (--obj->unk20 == 0) {
                obj->unk6A = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}


/* Sub-state 0: spawn an effect (func_800307D4) 0x40 above the object; then
   animate until the timer runs out and reset. */
void func_800EC050(Obj *obj) {
    SPos pos;

    switch (obj->unk6) {
    case 0:
        pos = *(SPos *)&obj->x;
        pos.y -= 0x40;
        obj->unk90 = func_800307D4(obj->unk98, obj->unk9A, &pos, obj->unk20);
        obj->unk6++;
        break;
    case 1:
        func_80022A50(obj);
        if (--obj->unk20 == 0) {
            D_8009BCA0.unk7 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}


/* Waits for the parent (unk90) to reach state 2, then closes it and clears
   the pause/event flags. */
void func_800EC134(Obj *obj) {
    Obj *p;
    u8 s = obj->unk6;
    u8 unused[16];

    switch (s) {
    case 0:
        obj->unk6 = s + 1;
    case 1:
        func_80022A50(obj);
        p = obj->unk90;
        if (p->unk4 == 2) {
            p->unk4 = 3;
            D_8009BCA0.unkA = 0;
            D_8009BCA0.unk7 = 0;
            D_800A5398.unkAC = 0;
            if (!(obj->unk74 & 0x80)) {
                D_800A5398.unk5 = 0;
                D_800A5398.unk6 = 0;
            }
            obj->unk68 = 0;
            obj->unk6A = 0;
            obj->unk5 = 0;
            obj->unk6 = 0;
        }
        break;
    }
}

/* Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C)
   unless the target direction byte unk69 says to stop, track the map cell,
   and count down the timer. (Identical to func_800EBF30.) */
void func_800EC1F4(Obj *obj) {
    u8 s = obj->unk6;
    u16 a;

    switch (s) {
    case 0:
        obj->unk6 = s + 1;
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            a = obj->unk2E;
            if (obj->unk69 != a + 1) {
                *(s32 *)obj->unk40 += func_800229CC((s16)(a << 6), obj->unk7C) << 8;
                obj->y.w += func_8002299C((s16)(a << 6), obj->unk7C) << 8;
                func_800EBAA8(obj, obj->unk40->h.i, ((s16 *)&obj->y)[1], obj->unk2E * 2);
            } else {
                obj->unk69 = 0;
            }
            if (--obj->unk20 == 0) {
                obj->unk6A = 0;
                obj->unk5 = 0;
                obj->unk6 = 0;
            }
        }
        break;
    }
}

/* Clears byte 1. */
void func_800EC314(Obj *obj) {
    obj->unk1 = 0;
}

/* End the movement substate after reaching a position limit. */
static inline void finishMove(Obj *obj) {
    obj->unk6A = 0;
    obj->unk5 = 0;
    obj->unk6 = 0;
}

/* Move along the current direction and stop at the selected axis limit. */
void func_800EC31C(Obj *obj) {
    u16 direction;

    switch (obj->unk6) {
    case 0:
        obj->unk7C = 256;
        obj->unk6++;
        /* fall through */
    case 1:
        if (D_8009BCA0.unkA == 0) {
            func_80022A50(obj);
            direction = obj->unk2E;
            if (obj->unk69 != direction + 1) {
                obj->unk40->w += func_800229CC((s16)(direction << 6), obj->unk7C) << 8;
                obj->y.w += func_8002299C((s16)(direction << 6), obj->unk7C) << 8;
                func_800EBAA8(obj, obj->unk40->h.i, obj->y.h.i, obj->unk2E * 2);
            } else {
                obj->unk69 = 0;
            }
            switch (obj->unk2E & 3) {
            case 0:
                if (obj->unk40->h.i > obj->unk84) {
                    obj->unk40->h.i = obj->unk84;
                    finishMove(obj);
                }
                break;
            case 1:
                if (obj->y.h.i < obj->unk88) {
                    obj->y.h.i = obj->unk88;
                    finishMove(obj);
                }
                break;
            case 2:
                if (obj->unk40->h.i < obj->unk84) {
                    obj->unk40->h.i = obj->unk84;
                    finishMove(obj);
                }
                break;
            case 3:
                if (obj->y.h.i > obj->unk88) {
                    obj->y.h.i = obj->unk88;
                    finishMove(obj);
                }
                break;
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800EC4EC);

extern SBoxAttr D_800EDB28[];

/* Load the subtype attributes, start its animation and update the object. */
void func_800EC9CC(Obj *obj) {
    s32 frame = obj->unk76;
    u8 state, flags;

    obj->unk6C = D_800EDB28[obj->unk3].box[0];
    obj->unk6E = D_800EDB28[obj->unk3].box[1];
    obj->unk70 = D_800EDB28[obj->unk3].box[2];
    obj->unk72 = D_800EDB28[obj->unk3].box[3];
    obj->unk1E = D_800EDB28[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800EDB28[obj->unk3].idx];
    obj->unk24 = D_800EDB28[obj->unk3].anims[obj->unk74];
    func_80022A24(obj, frame);
    state = obj->unk4 + 1;
    obj->unk8 = 0x7809;
    flags = obj->unk1C | 0x80;
    obj->unk8C = 0;
    obj->unkD = 0;
    obj->unk1C = flags;
    obj->unk4 = state;
    func_80022E44(obj);
}

/* Object init from box/type table D_800EDB28 with its first animation. */
void func_800ECB2C(Obj *obj) {
    obj->unk6C = D_800EDB28[obj->unk3].box[0];
    obj->unk6E = D_800EDB28[obj->unk3].box[1];
    obj->unk70 = D_800EDB28[obj->unk3].box[2];
    obj->unk72 = D_800EDB28[obj->unk3].box[3];
    obj->unk1E = D_800EDB28[obj->unk3].unk1E;
    obj->unk3C = D_1F8002C8[D_800EDB28[obj->unk3].idx];
    obj->unk24 = D_800EDB28[obj->unk3].anims[0];
    func_800229FC(obj);
    obj->unk4++;
}


/* Child-object update: animate and follow the parent's position. */
static inline void followParent(Obj *obj) {
    Obj *p;

    func_80022E44(obj);
    p = obj->unk90;
    obj->x = p->x;
    if (D_8009BCA0.unk978 != 3) {
        obj->y = p->y;
    }
    obj->z = p->z;
    if (p->unk1C == 0) {
        obj->unk1 = 1;
    } else {
        obj->unk1 = p->unk1;
    }
    obj->unkF = 0x10;
}

/* Follow the parent for a single update. */
void func_800ECC64(Obj *obj) {
    followParent(obj);
}

INCLUDE_ASM("asm/overlays/info/nonmatchings/info", func_800ECCF0);

void func_800EC4EC(Obj *obj);
void func_800ECCF0(Obj *obj);

/* Dispatch initialization and updates by subtype and release in state 3. */
void func_800ED068(Obj *obj) {
    switch (obj->unk4) {
    case 0:
        if (obj->unk3 == 1 || obj->unk3 == 3) {
            func_800ECB2C(obj);
        } else {
            func_800EC9CC(obj);
        }
        break;
    case 1:
        switch (obj->unk3) {
        case 1:
            followParent(obj);
            break;
        case 3:
            func_800ECCF0(obj);
            break;
        default:
            func_800EC4EC(obj);
            break;
        }
        break;
    case 2:
        func_80022E44(obj);
        break;
    case 3:
        obj->unk1 = 1;
        func_8001872C(obj);
        break;
    }
}

/* Spawns a type-0x19 child of sub-type `type` linked both ways
   (child->unk90 = obj, obj->unk94 = child). */
void func_800ED1D4(Obj *obj, u8 type) {
    Obj *c = func_80018354();

    if (c != NULL) {
        c->unk0 = 2;
        c->unk2 = 0x19;
        c->unk6C = 1;
        c->unk6E = 2;
        c->unk70 = 1;
        c->unk72 = 2;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->unk1E = 0xF;
        c->unk3 = type;
        c->unkD = 0x80;
        c->unkA = 0;
        c->unkF = obj->unkF + 1;
        c->unkE = 1;
        c->unk90 = obj;
        obj->unk94 = c;
        c->unk4 = 0;
        c->unk5 = 0;
        c->unk6 = 0;
    }
}

/* Spawns a type-0x19 (sub-type 3) object at this object's position. */
void func_800ED298(Obj *obj) {
    Obj *c = func_80018354();

    if (c != NULL) {
        c->unk0 = 2;
        c->unk2 = 0x19;
        c->x = obj->x;
        c->y = obj->y;
        c->z = obj->z;
        c->unk3 = 3;
        c->unk4 = 0;
        c->unk5 = 0;
        c->unk6 = 0;
    }
}

extern void *D_800F4640[];
extern s16 D_800EDBB0[];

/* Start the animation and process the object's progress trigger. */
void func_800ED30C(Obj *obj) {
    s32 ready;

    switch (obj->unk6) {
    case 0:
        obj->unk24 = D_800F4640[0];
        func_800229FC(obj);
        obj->unk68 = 0;
        obj->unk6++;
        break;
    case 1:
        if (obj->unk68) {
            switch (D_800EDBB0[obj->unkC]) {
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
                func_80029788(7, 1, 1);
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

typedef struct {
    s16 enabled, x, y, w, h, unkA;
} InfoRegion;

extern InfoRegion D_800EDB58[];
extern void *D_800F4650;

/* Update the interaction flags from the player position and record contact. */
void func_800ED488(Obj *obj) {
    InfoRegion *region;

    func_80022E44(obj);
    region = &D_800EDB58[obj->unkC];
    obj->unk1 = 0;
    obj->unk6B = 0;
    if (region->enabled) {
        /* Keep the coordinate and its unsigned region offset in separate registers. */
        s16 coord = D_800A53D8[1];
        u16 delta = coord - region->x;

        if (delta < region->w) {
            coord = D_800A53AE;
            delta = coord - region->y;
            if (delta < region->h) {
                obj->unk6B = 1;
                obj->unk1 = 1;
            }
        }
    } else {
        obj->unk6B = obj->unk1 = D_800A5403 != 0;
    }

    switch (obj->unk5) {
    case 0:
        func_800ED30C(obj);
        break;
    case 1: {
        u8 step = obj->unk6;

        switch (step) {
        case 0:
            obj->unk6 = step + 1;
            /* fall through */
        case 1:
            obj->unk24 = D_800F4650;
            func_800229FC(obj);
            obj->unk6++;
            obj->unk68 = 0;
            /* fall through */
        case 2:
            obj->unk94->unk1 = obj->unk1;
            if (obj->unk68) {
                D_8009C3CC[obj->unkC] = 2;
            }
            obj->unk68 = 0;
            break;
        }
        break;
    }
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_800F4650;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    }

    if (D_8009C618 == 3) {
        if (D_800A5403 != 1 && D_800A53D8[1] > 40) {
            obj->unk6B = 0x80;
            obj->unk1 = 1;
        } else {
            obj->unk6B = 0;
            obj->unk1 = 0;
        }
    }
}


/* Initialize the interaction from saved progress and update its animation. */
void func_800ED6DC(Obj *obj) {
    switch (obj->unk4) {
    case 0: {
        u32 model;
        void *animation;

        obj->unk1E = 15;
        model = D_1F8002F8[0];
        obj->unk6C = 16;
        obj->unk6E = 32;
        obj->unk70 = 13;
        obj->unkD = 0;
        obj->unk72 = 29;
        obj->unkF = 0;
        obj->unk3C = model;
        animation = D_800F4640[0];
        obj->unk24 = animation;
        func_800229FC(obj);
        obj->unk4 = 1;
        obj->unk5 = D_8009C3CC[obj->unkC];
        obj->unk6 = 0;
        break;
    }
    case 1:
        func_800ED488(obj);
        break;
    case 2:
        if (obj->unk6 == 0) {
            obj->unk24 = D_800F4650;
            func_800229FC(obj);
            obj->unk6++;
        }
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}


/* Open the dialogue on contact, wait for it to finish, and restore player control. */
void func_800ED800(Obj *obj) {
    s32 state = obj->unk6;

    obj->unk1 = D_800A5403 != 0;
    switch (state) {
    case 0: {
        s16 started = 0;

        if (obj->unk68) {
            s32 mode = D_800A5401;

            if (mode == 2 && (D_800A53C6 & 7) == mode) {
                *(Obj *volatile *)&obj->unk90 = func_80030734(1, 1, 160, 140);
                D_8009C618 = 2;
                D_8009BCAA = 1;
                D_8009BCA7 = 1;
                D_800A539C = 4;
                D_1F8001C6 = 0;
                D_800A5458 = 0;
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
        D_800A539C = 1;
        D_800A539D = 0;
        D_800A539E = 0;
        D_1F8001C6 = 0;
        D_800A5458 = 0;
        obj->unk6 = 0;
        break;
    }
}

extern void *D_800122FC[];

/* Initialize the object animation and dispatch the timed interaction. */
void func_800ED9B8(Obj *obj) {
    u8 state = obj->unk4;

    switch (state) {
    case 0: {
        u32 model;
        void *animation;

        /* Keep the attribute and animation argument in the retail registers. */
        register s32 attribute __asm__("$2") = 0x15;
        register Obj *receiver __asm__("$4") = obj;

        *(volatile s16 *)&obj->unk1E = attribute;
        model = D_1F8002D8;
        obj->unk6C = 4;
        obj->unk6E = 8;
        obj->unk70 = 8;
        obj->unkD = 0;
        obj->unkF = -11;
        animation = D_800122FC[0];
        obj->unk72 = 32;
        obj->unk3C = model;
        obj->unk24 = animation;
        func_800229FC(receiver);
        obj->unk68 = 0;
        obj->unk69 = 0;
        obj->unk4 = 1;
        obj->unk5 = 0;
        obj->unk6 = 0;
        break;
    }
    case 1:
        func_80022E44(obj);
        func_800ED800(obj);
        break;
    case 2:
        obj->unk4 = state + 1;
        break;
    case 3:
        func_8001872C(obj);
        break;
    }
}
