#include "common.h"
#include "agentC_obj.h"

extern void func_8002367C(s32);
extern void func_80029788(s32, s32, s32);
extern void func_8001E220(s32, s32, s32);
extern void func_8001E31C(s32, s32);
extern void func_8001FFE8(s32);
extern void func_80031124(s32, s32);
extern void func_80029A84(void);
extern void func_800E92D4(s32, s32, s32, s32);
extern u8 D_8009BCA0;
extern u8 D_8009BCE8;
extern u8 D_8009C1BD;
extern u8 D_8009C216;
extern s32 D_8007E868[];
extern u16 D_8009BCC8; /* stage number */
extern u32 D_8009BCEC; /* progress bit flags */
extern u8 D_8009C375;
extern u8 D_8009C3FE;
extern u8 D_8009C424;
extern u8 D_8009C428;
extern u8 D_8009C429;
extern s16 D_800A5430; /* player health? */
extern s16 D_800A5432;
extern u8 D_8009BCD8;
extern u8 D_8009BCD9; /* max of D_800A5430 */

/* Common tail of the collect handlers: release the linked object and advance state. */
#define ITEM_FINISH(o) \
    if (!((o)->unkC & 0x80)) { func_8002367C((o)->unk6B); } \
    (o)->unk4++;

/* Spawn descriptor read by func_8003FC18. */
typedef struct SpawnDesc {
    u8 kind;    /* 0x0: selects spawner (0..8) */
    u8 unk1;
    u8 unk2;
    u8 id;      /* 0x3: unique id (already-spawned check) */
    u8 pad4;
    u8 quiet;   /* 0x5: nonzero = no spawn sound */
} SpawnDesc;

extern s32 func_800236F4(u8);
extern void func_80023794(u8);
extern void func_80041754(u8, u8, s32);
extern void func_80041790(u8, u8, s32);
extern void func_800417CC(u8, u8, s32, s16, s16);
extern void func_80041820(u8, u8, s32, s16, s16);
extern void func_80041874(u8, u8, s32, s16, s16);
extern void func_800418C8(u8, u8, s32);
extern void func_80041904(u8, u8, s32);
extern void func_80123188(s32, u8, s16, s16);

/* Spawn an object described by d unless id d->id already exists; optionally
   register the id (mark) and play spawn sound 0x15. */
void func_8003FC18(SpawnDesc *d, s32 a1, s32 a2, s32 a3, s32 mark) {
    if (func_800236F4(d->id) == 0) {
        switch (d->kind) {
        case 0: func_80041754(d->unk1, d->unk2, a1); break;
        case 1: func_80041790(d->unk1, d->unk2, a1); break;
        case 2: func_800417CC(d->unk1, d->unk2, a1, a2, a3); break;
        case 3: func_80041820(d->unk1, d->unk2, a1, a2, a3); break;
        case 4: func_80041874(d->unk1, d->unk2, a1, a2, a3); break;
        case 5: func_800418C8(d->unk1, d->unk2, a1); break;
        case 6: func_80123188(a1, d->id, a2, a3); break;
        case 8: func_80041904(d->unk1, d->unk2, a1); break;
        }
        if (mark) {
            func_80023794(d->id);
        }
        if (d->quiet == 0) {
            func_8001FFE8(0x15);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/main_8003FC18", func_8003FDD4);

/* Item handler: no side effect, just finish. */
void func_8004008C(ItemObj *o) {
    ITEM_FINISH(o);
}

INCLUDE_ASM("asm/nonmatchings/main_8003FC18", func_800400E0);

/* NONMATCHING notes: heal pickup (+1/+2 hp capped at D_8009BCD9); only $a0/$v1 swap for hp pointer vs cap remains. */
INCLUDE_ASM("asm/nonmatchings/main_8003FC18", func_80040268);

/* Item handler: spawn effect at the object position using model table D_8007E868. */
void func_8004035C(ItemObj *o) {
    func_800E92D4(D_8007E868[(o->unkC & 0x7F) * 2], o->unk12, o->unk16, o->unk1A);
    if (!(o->unkC & 0x80)) {
        func_8002367C(o->unk6B);
    }
    func_8001FFE8(9);
    o->unk4++;
}

/* Item handler: event 0xF, increments D_8009C1BD only when it equals 3 (odd; probably a stage-progress flag). */
void func_800403E4(ItemObj *o) {
    u8 *p;
    func_80029788(0xF, 1, 1);
    p = &D_8009C1BD;
    if (*p == 3) {
        *p = *p + 1;
    }
    ITEM_FINISH(o);
}

/* Item handler: sets D_8009C216 = 5, event 0x13, sound/effect 0xB6. */
void func_80040468(ItemObj *o) {
    D_8009C216 = 5;
    func_80029788(0x13, 1, 1);
    func_8001E220(0xB6, 0, 0);
    ITEM_FINISH(o);
}

/* Item handler: only when D_8009BCA0 == 0, probably awards something (0x15). */
void func_800404E8(ItemObj *o) {
    if (D_8009BCA0 == 0) {
        func_80029A84();
        func_80031124(0x15, 3);
        func_8001FFE8(0xA);
        ITEM_FINISH(o);
    }
}

/* Item handler: set event flag 0x15, then finish. */
void func_80040564(ItemObj *o) {
    func_80029788(0x15, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x16, then finish. */
void func_800405C8(ItemObj *o) {
    func_80029788(0x16, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x17, then finish. */
void func_8004062C(ItemObj *o) {
    func_80029788(0x17, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: increments counter D_8009BCE8 up to 99 (probably lives/coins). */
void func_80040690(ItemObj *o) {
    u8 *p = &D_8009BCE8;
    if (*p < 99) {
        *p = *p + 1;
        func_80031124(0x14, 3);
        func_8001FFE8(0xA);
    }
    ITEM_FINISH(o);
}

INCLUDE_ASM("asm/nonmatchings/main_8003FC18", func_80040718);

INCLUDE_ASM("asm/nonmatchings/main_8003FC18", func_8004080C);

/* Item handler: event 0x21, effect 0xB9. */
void func_8004095C(ItemObj *o) {
    func_80029788(0x21, 1, 1);
    func_8001E31C(0xB9, 0);
    ITEM_FINISH(o);
}

/* Item handler: set event flag 0x22, then finish. */
void func_800409CC(ItemObj *o) {
    func_80029788(0x22, 1, 1);
    ITEM_FINISH(o);
}

INCLUDE_ASM("asm/nonmatchings/main_8003FC18", func_80040A30);

/* Item handler: effect 0xBB, then the object's own event id. */
void func_80040B28(ItemObj *o) {
    func_8001E31C(0xBB, 0);
    func_80029788(o->unk3, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: sound 0xF, release, then the object's own event id. */
void func_80040B98(ItemObj *o) {
    func_8001E220(0xF, 0, 0);
    if (!(o->unkC & 0x80)) {
        func_8002367C(o->unk6B);
    }
    func_80029788(o->unk3, 1, 1);
    o->unk4++;
}

/* Item handler for ids 0x25..0x2B: collect (event + jingle), then after a
   360-frame timer play a per-item follow-up sound and finish. */
void func_80040C0C(ItemObj *o) {
    s32 snd;
    switch (o->unk5) {
    case 0:
        func_80029788(o->unk3, 1, 1);
        if (!(o->unkC & 0x80)) {
            func_8002367C(o->unk6B);
        }
        switch (o->unk3) {
        case 0x25: snd = 0x1D; goto play1;
        case 0x26: snd = 0x35; goto play1;
        case 0x27: snd = 0x7B; goto play1;
        case 0x28: snd = 0xAC; goto play1;
        case 0x29: snd = 0xA8; goto play1;
        case 0x2A: snd = 0xB7; goto play1;
        case 0x2B: snd = 0xAE;
        play1:
            func_8001E31C(snd, 2);
        }
        o->unk22 = 360;
        o->unk5++;
        break;
    case 1:
        if (--o->unk22 == 0) {
            switch (o->unk3) {
            case 0x25: snd = 0x1E; goto play2;
            case 0x26: snd = 0x6F; goto play2;
            case 0x27: snd = 0x7C; goto play2;
            case 0x28: snd = 0x22; goto play2;
            case 0x29: snd = 0x50; goto play2;
            case 0x2A: snd = 0x55; goto play2;
            case 0x2B: snd = 0x36;
            play2:
                func_8001E220(snd, 0, 3);
            }
            o->unk4++;
        }
        break;
    }
}

/* Item handler: own event id only on stage 10 or when unkC == 1. */
void func_80040DA0(ItemObj *o) {
    if (D_8009BCC8 == 10 || o->unkC == 1) {
        func_80029788(o->unk3, 1, 1);
    }
    ITEM_FINISH(o);
}

INCLUDE_ASM("asm/nonmatchings/main_8003FC18", func_80040E24);

/* Item handler: effect 0x73, then the object's own event id. */
void func_80040FD8(ItemObj *o) {
    func_8001E31C(0x73, 0);
    func_80029788(o->unk3, 1, 1);
    ITEM_FINISH(o);
}

/* Item handler: reward 0xC, set progress bit 0x40, set two flags. */
void func_80041048(ItemObj *o) {
    u32 *flags;
    func_80031124(0xC, 3);
    flags = &D_8009BCEC;
    *flags |= 0x40;
    func_8001FFE8(0xA);
    if (!(o->unkC & 0x80)) {
        func_8002367C(o->unk6B);
    }
    D_8009C375 = 1;
    D_8009C3FE = 1;
    o->unk4++;
}

/* Item handler: picks event 0x1D/0x18/0x1C depending on three flags. */
void func_800410D8(ItemObj *o) {
    s32 id;
    if (D_8009C429 == 0) {
        id = 0x1D;
    } else if (D_8009C424 == 0) {
        id = 0x18;
    } else if (D_8009C428 == 0) {
        id = 0x1C;
    } else {
        goto skip;
    }
    func_80029788(id, 1, 1);
skip:
    func_8001FFE8(0xA);
    ITEM_FINISH(o);
}
