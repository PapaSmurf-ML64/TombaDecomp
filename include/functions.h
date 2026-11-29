#ifndef FUNCTIONS_H
#define FUNCTIONS_H

/* Prototypes for functions called from more than one source file.
   One declaration per function (docs/RULES.md, rule 5); don't redeclare
   these locally. */

/* Object allocators (main_80016A18): return a free slot, or NULL. */
void *func_80018248(void);
void *func_80018354(void);
void *func_800183E4(void);
void *func_80018474(void);
void *func_80018694(void);

s32 func_8001FFE8(s32);
s32 func_80020058(s32 id, s32 arg);
s32 func_800200EC(s32 id, s32 arg);
/* Animation step; nonzero when the animation finished. */
s32 func_80022E44(void *obj);

/* Random number (main_8001A774): advances the LCG in D_1F800200, returns its upper 16 bits. */
u16 func_80022570(void);

/* Fixed-point trig (main_8001A774): table value for angle a, times b, >> 12. */
s16 func_8002293C(s16 a, s16 b);
s16 func_8002296C(s16 a, s16 b);
s16 func_8002299C(s16 a, s16 b);
s16 func_800229CC(s16 a, s16 b);
/* Direction from point a to point b (main_80022C08). */
s32 func_8002331C(SVec2 a, SVec2 b);
/* main_8004117C */
s16 func_80043AB0(u8 *a0, s16 a1, s16 a2, s32 a3);
/* Object spawning (main_8002EBC4): spawn at pos, return the object or NULL. */
void *func_80030800(s32 a0, s32 a1, void *pos, s32 a3, s32 a4);
void *func_800307AC(s32 a0, s32 a1, void *pos);
void *func_800307D4(s32 a0, s32 a1, void *pos, s16 a3);

#endif
