#ifndef GLOBALS_H
#define GLOBALS_H

/* Globals used by more than one source file, declared once
   (docs/RULES.md, rule 5). Scratchpad globals are 0x1F800xxx. */
extern u16 D_1F8001C8;
extern u16 D_8009EBA0; /* stage offset added before dispatch */
extern u8 *D_800B078C;
extern s16 D_1F80016A; /* camera x */
extern s16 D_1F800176;
extern s16 D_1F8001F4;
extern s16 D_800A53AE; /* player y */
extern s8 D_8009C618;
extern u32 D_8009BCEC;
extern s32 D_1F8002C8[];
extern u32 D_1F8002D8;
extern u16 D_1F8001F8;
extern u8 D_800B0770[]; /* 0x68-byte block, cleared by func_800181F0 */

#endif
