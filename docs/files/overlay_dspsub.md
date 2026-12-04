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
## Text window selection

Both openers populate the text window state at `D_801102F4`. They set X to
`0x10`, copy `D3Ctx.unk10` into the window's `unk4` field, select the font
`D_800FEE44`, and call `func_800EAF70(5, 0)`.

| Function | Window Y | Stage `0xE` message | Other stages | Mode overrides |
|---|---|---|---|---|
| `func_800EFEEC` | `0xB8` | `D_80107F08[area]` | `D_80107F28[index]` | `0x26`, `0x27`, and `0x2E` use `D_80107D8C`. Mode `0xC` uses `D_80107DA0`. |
| `func_800EFFF8` | `0xC8` | `D_80108124[area]` | `D_801082D8[category][index]` | Mode `0xC` uses `D_801082E0[2]`. |

The stage comes from `D_8009BCC8` and the area from `D_8009BCCA`.
The mode override runs after the stage-based selection.
