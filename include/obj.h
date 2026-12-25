#ifndef OBJ_H
#define OBJ_H

/* 16.16 fixed-point coordinate, also readable as its integer half. */
typedef union Fix32 {
    s32 w;
    struct {
        u16 frac;
        s16 i;
    } h;
} Fix32;

/* Game object. Every object pool (and the player, g_Player) uses this
   layout; field meanings are partly guessed. */
typedef struct Obj {
    u8 active;          /* 0x00: active / class */
    u8 inView;          /* 0x01: set to 1 when active object passes camera bounds check */
    u8 type;            /* 0x02: type (bit7 = flag) */
    u8 subtype;         /* 0x03: id / subtype, indexes animation-set tables */
    u8 state;           /* 0x04: state */
    u8 substate;        /* 0x05: sub-state / script-set mode */
    u8 substate2;       /* 0x06: sub-sub-state */
    u8 unk7;            /* 0x07 */
    s16 unk8;           /* 0x08: timer; clut for items */
    u8 unkA;            /* 0x0A: state */
    u8 unkB;            /* 0x0B */
    u8 variant;         /* 0x0C: variant / slot index */
    u8 unkD;            /* 0x0D */
    u8 unkE;            /* 0x0E */
    s8 depth;           /* 0x0F: draw priority / depth offset */
    Fix32 x;            /* 0x10: 16.16 */
    Fix32 y;            /* 0x14 */
    Fix32 z;            /* 0x18 */
    u8 dispatchList;    /* 0x1C: low 7 bits select visibility dispatch queue / actor type */
    u8 unk1D;           /* 0x1D */
    s16 unk1E;          /* 0x1E */
    s16 timer;          /* 0x20: timer / animation reload count */
    s16 unk22;          /* 0x22 */
    void *anim;         /* 0x24: current animation / script pointer */
    void *unk28;        /* 0x28 */
    u16 unk2C;          /* 0x2C */
    u16 dirFlags;       /* 0x2E: flags; bit0 = facing */
    s32 unk30;          /* 0x30 */
    s32 unk34;          /* 0x34 */
    s32 unk38;          /* 0x38 */
    s32 model;          /* 0x3C: model / texture / collision data */
    Fix32 *xRef;        /* 0x40: points at an x coordinate */
    Fix32 *xRef2;       /* 0x44: secondary x coordinate pointer */
    u8 pad48[0x56 - 0x48];
    s16 unk56;          /* 0x56 */
    u8 pad58[0x5C - 0x58];
    s32 unk5C;          /* 0x5C */
    u8 pad60[0x64 - 0x60];
    s32 scale;          /* 0x64: scale (items) */
    u8 onFlaggedCell;   /* 0x68: set when standing on a flagged map cell */
    u8 unk69;           /* 0x69 */
    u8 scriptControl;   /* 0x6A: script control active */
    u8 brightness;      /* 0x6B: draw priority / brightness (0x80 = normal) */
    s16 unk6C;          /* 0x6C: collision box */
    s16 unk6E;          /* 0x6E */
    s16 unk70;          /* 0x70 */
    s16 unk72;          /* 0x72 */
    s16 animIndex;      /* 0x74: animation index */
    s16 animStartFrame; /* 0x76: animation start frame */
    s16 unk78;          /* 0x78 */
    s16 unk7A;          /* 0x7A */
    s16 velX2;          /* 0x7C: secondary x velocity / speed */
    s16 velY2;          /* 0x7E: secondary y velocity / gravity */
    s16 velX;           /* 0x80: x velocity */
    s16 velY;           /* 0x82: y velocity */
    s32 unk84;          /* 0x84 */
    s32 unk88;          /* 0x88 */
    s32 rot;            /* 0x8C: rotation */
    struct Obj *parent; /* 0x90: parent object */
    struct Obj *child;  /* 0x94: child object */
    s16 health;         /* 0x98: player health / aux value */
    s16 unk9A;          /* 0x9A */
    u8 unk9C;           /* 0x9C */
    u8 unk9D;           /* 0x9D */
    u8 unk9E;           /* 0x9E */
    u8 pad9F[0xA2 - 0x9F];
    u8 unkA2;           /* 0xA2 */
    u8 unkA3;           /* 0xA3 */
    u8 unkA4;           /* 0xA4 */
    u8 unkA5;           /* 0xA5 */
    u8 unkA6;           /* 0xA6 */
    u8 unkA7;           /* 0xA7 */
    u8 padA8[0xAA - 0xA8];
    u8 unkAA;           /* 0xAA */
    u8 unkAB;           /* 0xAB */
    u8 unkAC;           /* 0xAC */
    u8 unkAD;           /* 0xAD */
    u8 padAE[0xB0 - 0xAE];
    s16 unkB0;          /* 0xB0 */
    s16 unkB2;          /* 0xB2 */
    u16 animSelect;     /* 0xB4: variant / animation selector */
    u16 unkB6;          /* 0xB6 */
    s16 unkB8;          /* 0xB8 */
    u16 unkBA;          /* 0xBA */
    u8 padBC[0xBE - 0xBC];
    u8 unkBE;           /* 0xBE */
    u8 padBF[0xC1 - 0xBF];
    u8 unkC1;           /* 0xC1 */
    u8 unkC2;           /* 0xC2 */
    u8 padC3;
    u16 unkC4;          /* 0xC4 */
    u8 unkC6;           /* 0xC6 */
    u8 unkC7;           /* 0xC7 */
    u8 padC8[0xCC - 0xC8];
    u8 unkCC;           /* 0xCC */
    u8 padCD[0xD1 - 0xCD];
    u8 unkD1;           /* 0xD1 */
    u16 lastAnimIndex;  /* 0xD2: last animation index */
    u8 padD4[0xE0 - 0xD4];
    s16 unkE0;
    u8 unkE2;
    s8 unkE3;
    u8 padE4[0xF6 - 0xE4];
    s16 unkF6;
} Obj;

/* In JP (SLPS_011.44), Obj omits the 16-byte block before unkE0 so unkE0..unkF6
   sit 0x10 bytes earlier (sizeof == 0xE8), while enemy/icon unkD2 remains at 0xD2. */
#ifdef VERSION_JP
#define OBJ_UNK_E0(o) (*(s16 *)((u8 *)(o) + 0xD0))
#define OBJ_UNK_E2(o) (*((u8 *)(o) + 0xD2))
#define OBJ_UNK_E3(o) (*((s8 *)(o) + 0xD3))
#define OBJ_PAD_E4(o) ((u8 *)(o) + 0xD4)
#define OBJ_UNK_F6(o) (*(s16 *)((u8 *)(o) + 0xE6))
#define OBJ_SIZE 0xE8
#else
#define OBJ_UNK_E0(o) ((o)->unkE0)
#define OBJ_UNK_E2(o) ((o)->unkE2)
#define OBJ_UNK_E3(o) ((o)->unkE3)
#define OBJ_PAD_E4(o) ((o)->padE4)
#define OBJ_UNK_F6(o) ((o)->unkF6)
#define OBJ_SIZE 0xF8
#endif

/* 28-byte object list entry shared by x05 and x16. */
typedef struct {
    s16 flags;
    u16 facing;
    u16 variant;
    s16 unk06, unk08, unk0A, unk0C;
    u16 unk0E;
    s16 unk10;
    s16 x, y, z;
    u16 subtype, unk1A;
} SpawnRecord;

/* Item graphics descriptor (g_ItemDescs[D_8007E61C[id]]), read by Item_InitFromDesc. */
typedef struct ItemDesc {
    u8 unk0;    /* 0x00: -> obj 0x0A */
    u8 pad1;
    u8 unk2;    /* 0x02: -> obj 0x1E */
    u8 pad3;
    u8 texSlot; /* 0x04: index into scratchpad D_1F8002C8[] */
    u8 unk5;    /* 0x05: -> obj 0x0D */
    u8 clutMode;/* 0x06: 0 fixed, 1 + variant row, 2 table D_8007E86C, 3 by progress flags */
    u8 texMode; /* 0x07: 0 fixed, 1 indexed by variant */
    s16 clutX;  /* 0x08 */
    s16 clutY;  /* 0x0A */
    u8 box[4];  /* 0x0C: collision box -> obj 0x6C..0x72 (doubled for big items) */
    u32 **tex;  /* 0x10 */
} ItemDesc;

/* 16.16 position as halves (copied as a block). */
typedef struct SPos {
    s16 xf, x, yf, y, zf, z;
} SPos;

/* 12-byte animation set entry; first word is the animation table. */
typedef struct SAnimSet {
    void **anims;
    s32 unk4;
    s32 unk8;
} SAnimSet;

/* 12-byte per-type entry with a collision box. */
typedef struct SBoxAttr {
    u8 box[4];   /* -> unk6C..unk72 */
    u16 unk1E;
    s16 idx;     /* scratchpad table index */
    void **anims;
} SBoxAttr;

/* Score objects and individual moving digits in x06 and x17. */
typedef union {
    Obj obj;
    struct {
        u8 pad[0x90];
        s16 *motion;
        u8 pad94[0xB4 - 0x94];
        u16 digits[6], unkC0, clut, color, slot, mode;
    } display;
} ScoreDisplay;

typedef struct {
    s16 active, delay;
    s16 x, y, endX, endY;
    s16 speedY, accelY, endSpeedY, endAccelY; /* 0x0C */
} ScoreDigit;

#endif
