#include "common.h"

/* Double-buffered frame: reverse ordering table + display/draw environments (0xD10 bytes). */
typedef struct {
    u32 ot[0x328];   /* 0x000: ordering table, 808 entries, cleared with ClearOTagR */
    u8 disp[0x14];   /* 0xCA0: DISPENV */
    u8 draw[0x5C];   /* 0xCB4: DRAWENV */
} FrameBuffer;

extern u16 D_1F8001F4;            /* current buffer index (0/1) */
extern FrameBuffer *D_1F8001E0;   /* buffer being built this frame */
extern FrameBuffer *D_1F8001E4;   /* buffer being drawn this frame */
extern FrameBuffer D_8009CA10[2];

void PutDispEnv(void *);
void PutDrawEnv(void *);
void func_80016F5C(void *);
void DrawOTag(void *);
void ClearOTagR(void *, s32);

INCLUDE_ASM("asm/nonmatchings/main_800163B0", func_800163B0);

/* Flip the double buffer: swap build/draw frames, apply the new display and draw
 * environments, draw the previous frame's OT (func_80016F5C probably pre-processes it)
 * and clear the new frame's OT. */
void func_80016940(void) {
    FrameBuffer *prev;
    s16 idx;

    D_1F8001F4 = idx = 1 - D_1F8001F4;
    prev = D_1F8001E0;
    D_1F8001E0 = &D_8009CA10[idx];
    D_1F8001E4 = prev;
    PutDispEnv(D_1F8001E0->disp);
    PutDrawEnv(D_1F8001E0->draw);
    func_80016F5C(&D_1F8001E4->ot[0x327]);
    DrawOTag(&D_1F8001E4->ot[0x327]);
    ClearOTagR(D_1F8001E0->ot, 0x328);
}
