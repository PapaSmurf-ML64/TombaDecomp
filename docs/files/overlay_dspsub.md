# Overlay `dspsub`

Loads at 0x800E7388. Menu/display support overlay (same cursor context
layout as dspsub3, see `D3Ctx`).

## Functions
| func | status | notes |
|---|---|---|
| func_800EB72C | matched | Move the cursor to the row selected by the current column. |
| func_800ED7CC | matched | Move the menu position with a modifier or return the pressed direction. |
| func_800EEE28 | matched | 1 + last index of D_801074A8 with flag in D_8009C10B |
| func_800EFEEC | matched | Select the message for the stage and mode, then open the text window. |
| func_800EFFF8 | matched | Select the indexed message and open its text window. |
| others | asm | not attempted |
