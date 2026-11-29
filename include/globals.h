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
extern u8 *D_8007E6E4[]; /* item descriptors */
extern void *D_8009E640[]; /* object slot table, 64 entries */
extern s16 *D_800A53D8; /* player +0x40 */
extern u8 D_800A5970[][0xD4]; /* object pool, 0xD4-byte objects */
extern u8 *D_1F800164; /* next free primitive */
extern u8 *D_1F8001E0; /* frame buffer being built (FrameBuffer *); its ordering table starts at +0x10 */

/* Thread/task slot (0x70 bytes); D_1F8001D4 points to the current one. */
typedef struct STask {
    u16 unk0;       /* 0x00: state; 0x10 = paused flag */
    s16 unk2;
    s32 unk4;       /* 0x04: thread handle */
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0x36];
    u16 unk4A;
    u16 unk4C;      /* 0x4C: probably "exit requested" */
    u16 unk4E;      /* 0x4E: step */
    u8 pad50[0x20];
} STask;
extern STask *D_1F8001D4;

/* GTE matrix (PsyQ MATRIX). */
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} GteMatrix;

/* Scratchpad matrices: D_1F800000 scratch/local, D_1F800020 and
   D_1F800090 helpers, D_1F8000C0 the view (camera) matrix followed by
   the camera's 16.16 position/angle halves. */
typedef struct {
    GteMatrix mat;
    s16 h[12];      /* 0x20 */
} SViewCam;
extern GteMatrix D_1F800000;
extern GteMatrix D_1F800020;
extern GteMatrix D_1F800090;
extern SViewCam D_1F8000C0;

#endif
