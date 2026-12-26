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
    u8 substate3;       /* 0x07: sub-sub-sub-state / step */
    s16 clut;           /* 0x08: GPU CLUT / palette */
    u8 drawMode;        /* 0x0A: render draw mode (0..7 sprites, 16..22 models) */
    u8 fixedDepth;      /* 0x0B: 1 = absolute OT depth, 0 = Z-relative depth */
    u8 variant;         /* 0x0C: variant / slot index */
    u8 renderFlags;     /* 0x0D: bit7 semi-trans, bit6 shade, bit0 custom CLUT */
    u8 depthLayer;      /* 0x0E: depth priority layer selector */
    s8 depth;           /* 0x0F: draw priority / depth offset */
    Fix32 x;            /* 0x10: 16.16 */
    Fix32 y;            /* 0x14 */
    Fix32 z;            /* 0x18 */
    u8 dispatchList;    /* 0x1C: low 7 bits select visibility dispatch queue / actor class */
    u8 texSlot;           /* 0x1D */
    s16 tpage;          /* 0x1E: GPU texture page */
    s16 timer;          /* 0x20: timer / animation reload count */
    s16 timer2;         /* 0x22: secondary timer / frame counter */
    void *anim;         /* 0x24: current animation / script pointer */
    void *moveTable;    /* 0x28: velocity / step table pointer */
    u16 animTimer;      /* 0x2C: animation frame countdown */
    u16 dirFlags;       /* 0x2E: flags; bit0 = facing */
    s32 originX;        /* 0x30: saved / origin X (16.16) */
    s32 originY;        /* 0x34: saved / origin Y (16.16) */
    s32 originZ;        /* 0x38: saved / origin Z (16.16) */
    s32 model;          /* 0x3C: model / texture / collision data */
    Fix32 *xRef;        /* 0x40: points at an x coordinate */
    Fix32 *xRef2;       /* 0x44: secondary x coordinate pointer */
    u8 pad48[0x56 - 0x48];
    s16 waterSurfaceY;          /* 0x56 */
    u8 pad58[0x5C - 0x58];
    s32 auxWork32;          /* 0x5C */
    u8 pad60[0x64 - 0x60];
    s32 scale;          /* 0x64: scale (items) */
    u8 onFlaggedCell;   /* 0x68: set when standing on a flagged map cell */
    u8 hitFlag;         /* 0x69: contact / hit trigger flag */
    u8 scriptControl;   /* 0x6A: script control active */
    u8 brightness;      /* 0x6B: draw priority / brightness (0x80 = normal) */
    s16 boxHalfW;       /* 0x6C: collision box left/half width */
    s16 boxW;           /* 0x6E: collision box full width */
    s16 boxHalfH;       /* 0x70: collision box top/half height */
    s16 boxH;           /* 0x72: collision box full height */
    s16 animIndex;      /* 0x74: animation index */
    s16 animStartFrame; /* 0x76: animation start frame */
    s16 limitX;          /* 0x78 */
    s16 limitY;          /* 0x7A */
    s16 velX2;          /* 0x7C: secondary x velocity / speed */
    s16 velY2;          /* 0x7E: secondary y velocity / gravity */
    s16 velX;           /* 0x80: x velocity */
    s16 velY;           /* 0x82: y velocity */
    s32 rotX;           /* 0x84: X rotation */
    s32 rotY;           /* 0x88: Y rotation */
    s32 rot;            /* 0x8C: Z rotation */
    struct Obj *parent; /* 0x90: parent object */
    struct Obj *child;  /* 0x94: child object */
    s16 health;         /* 0x98: player health / aux value */
    s16 displayHealth;          /* 0x9A */
    u8 groundState;     /* 0x9C: 0 = grounded, 1 = falling, 2 = airborne */
    u8 wallFlags;       /* 0x9D: bit1 = wall contact, bit0 = wall side */
    u8 contactState;    /* 0x9E: contact / grab / platform state */
    u8 pad9F[0xA2 - 0x9F];
    u8 slopeState;           /* 0xA2 */
    u8 wallContact;           /* 0xA3 */
    u8 interactFlag;           /* 0xA4 */
    u8 actionFlag;           /* 0xA5 */
    u8 ceilingHitSide;           /* 0xA6 */
    u8 eventFlag;           /* 0xA7 */
    u8 padA8[0xAA - 0xA8];
    u8 throwAngle;           /* 0xAA */
    u8 statusFlags;           /* 0xAB */
    u8 actionId;        /* 0xAC: current action / animation ID */
    u8 ledgeFall;       /* 0xAD: ledge step-off grace fall flag */
    u8 padAE[0xB0 - 0xAE];
    s16 slopeAngle;     /* 0xB0: ground slope angle */
    s16 moveSpeed;      /* 0xB2: horizontal / angular speed */
    u16 animSelect;     /* 0xB4: variant / animation selector */
    u16 workA;          /* 0xB6 */
    s16 workB;          /* 0xB8 */
    u16 workC;          /* 0xBA */
    u8 padBC[0xBE - 0xBC];
    u8 groundAttr;           /* 0xBE */
    u8 padBF[0xC1 - 0xBF];
    u8 speedTier;       /* 0xC1: movement speed / dash tier */
    u8 pantsType;           /* 0xC2 */
    u8 padC3;
    u16 clut2;          /* 0xC4 */
    u8 auxParamA;           /* 0xC6 */
    u8 auxFlag;           /* 0xC7 */
    u8 padC8[0xCC - 0xC8];
    u8 auxParamB;           /* 0xCC */
    u8 padCD[0xD1 - 0xCD];
    u8 fastFallFlag;           /* 0xD1 */
    u16 lastAnimIndex;  /* 0xD2: last animation index */
    u8 padD4[0xE0 - 0xD4];
    s16 invulnTimer;
    u8 usedItemId;      /* 0xE2: item ID used this frame */
    s8 activeWeapons;   /* 0xE3: active thrown weapon count */
    u8 padE4[0xF6 - 0xE4];
    s16 savedPosZ;
} Obj;

/* In JP (SLPS_011.44), Obj omits the 16-byte block before invulnTimer so invulnTimer..savedPosZ
   sit 0x10 bytes earlier (sizeof == 0xE8), while enemy/icon unkD2 remains at 0xD2. */
#ifdef VERSION_JP
#define OBJ_INVULN_TIMER(o) (*(s16 *)((u8 *)(o) + 0xD0))
#define OBJ_USED_ITEM_ID(o) (*((u8 *)(o) + 0xD2))
#define OBJ_ACTIVE_WEAPONS(o) (*((s8 *)(o) + 0xD3))
#define OBJ_PAD_E4(o) ((u8 *)(o) + 0xD4)
#define OBJ_SAVED_POS_Z(o) (*(s16 *)((u8 *)(o) + 0xE6))
#define OBJ_SIZE 0xE8
#else
#define OBJ_INVULN_TIMER(o) ((o)->invulnTimer)
#define OBJ_USED_ITEM_ID(o) ((o)->usedItemId)
#define OBJ_ACTIVE_WEAPONS(o) ((o)->activeWeapons)
#define OBJ_PAD_E4(o) ((o)->padE4)
#define OBJ_SAVED_POS_Z(o) ((o)->savedPosZ)
#define OBJ_SIZE 0xF8
#endif

/* 28-byte object list entry shared by x05 and x16. */
typedef struct {
    s16 flags;
    u16 facing;
    u16 variant;
    s16 animIndex, animStartFrame, limitX, limitY;
    u16 workC;
    s16 workB;
    s16 x, y, z;
    u16 subtype, objVariant;
} SpawnRecord;

/* Item graphics descriptor (g_ItemDescs[g_ItemDescIds[id]]), read by Item_InitFromDesc. */
typedef struct ItemDesc {
    u8 drawMode;    /* 0x00: -> obj->drawMode */
    u8 pad1;
    u8 tpage;       /* 0x02: -> obj->tpage */
    u8 pad3;
    u8 texSlot;     /* 0x04: index into scratchpad sp_TexSlots[] */
    u8 renderFlags; /* 0x05: -> obj->renderFlags */
    u8 clutMode;    /* 0x06: 0 fixed, 1 + variant row, 2 table g_ItemClutXTable, 3 by progress flags */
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
    s32 anim1;
    s32 anim2;
} SAnimSet;

/* 12-byte per-type entry with a collision box. */
typedef struct SBoxAttr {
    u8 box[4];   /* -> boxHalfW..boxH */
    u16 tpage;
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
        u16 digits[6], padC0, clut, color, slot, mode;
    } display;
} ScoreDisplay;

typedef struct {
    s16 active, delay;
    s16 x, y, endX, endY;
    s16 speedY, accelY, endSpeedY, endAccelY; /* 0x0C */
} ScoreDigit;

#endif
