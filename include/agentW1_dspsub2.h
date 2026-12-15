#ifndef AGENTW1_DSPSUB2_H
#define AGENTW1_DSPSUB2_H

/* Memory card save/load screen types shared by dspsub2.c and
   dspsub2_display.c. */

/* Per-slot card state (D_800F5DD0[2], 0x15A bytes each). */
typedef struct {
    char names[15][20];
    u8 pad12C[0x140 - 0x12C];
    s16 poll;
    s16 lastPoll;
    s16 blocks;
    s16 status;
    u8 slots[16];
    s16 saves;
} CardState;

/* Save file summary read from a card (D_800F6088[slot][15]). */
typedef struct {
    s16 slot, unk2, unk4, unk6;
    s32 unk8, unkC;
    s16 unk10, unk12;
} CardSummary;

/* Save/load menu state block at D_800A3940. */
typedef struct {
    u8 state, phase, prompt, unk3;
    s16 pollTimer, timer;
    u8 pad8[0x12 - 8];
    s16 mode;
    s16 unk14, unk16, slot, message, saving;
} CardMenu;

extern CardState D_800F5DD0[];       /* both card slots */
extern CardSummary D_800F6088[][15]; /* file summaries per slot */
extern s16 D_800F5DAC[];             /* listed file count per slot */
extern s16 D_800F5D6C[][16];         /* listed file indices per slot */
extern s32 D_800F5DB8;
extern s32 D_800F5DBC[], D_800F5DC4, D_800F5DC8;
extern s16 D_800F5D60, D_800F5D64, D_800F5D68; /* list cursor and scroll */

#endif
