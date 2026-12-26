#ifndef DSPSUB2_H
#define DSPSUB2_H

/* Memory card save/load screen types shared by dspsub2.c and
   dspsub2_display.c. */

/* Per-slot card state (dspsub2_cardStates[2], 0x15A bytes each). */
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

/* Save file summary read from a card (dspsub2_cardSlotSummaries[slot][15]). */
typedef struct {
    s16 slot, stage, area, lives;
    s32 adventurePoints, playFrames;
    s16 eventsCleared, eventProgress;
} CardSummary;

/* Save/load menu state block at g_CardMenuState. */
typedef struct {
    u8 state, phase, prompt, pad3;
    s16 pollTimer, timer;
    u8 pad8[0x12 - 8];
    s16 mode;
    s16 prevSelection, selection, slot, message, saving;
} CardMenu;

extern CardState dspsub2_cardStates[];       /* both card slots */
extern CardSummary dspsub2_cardSlotSummaries[][15]; /* file summaries per slot */
extern s16 dspsub2_cardFileCount[];             /* listed file count per slot */
extern s16 dspsub2_cardBlockIndices[][16];         /* listed file indices per slot */
extern s32 dspsub2_confirmChoice;
extern s32 dspsub2_cardSlotPresent[], dspsub2_cardActiveSlot, dspsub2_cardOpStatus;
extern s16 dspsub2_scrollTargetY, dspsub2_scrollCurY, dspsub2_scrollTopY; /* list cursor and scroll */

#endif
