# Overlay `dspsub3`

Loads at 0x800E7388. Menu/display support overlay (cursor handling over a
context `D3Ctx`: unk12 column, unk16 row, unk48[] table pointers).

## Functions
| func | status | notes |
|---|---|---|
| func_800EB5A0 | asm | LoadImage + install tables; 28/53 words differ because GCC shares repeated addresses |
| func_800EB674 | matched | cursor row 3 -> 2 |
| func_800EB6A8 | matched | Handle directional input for the current cursor row. Proposed name: `dspsub3_CursorInput`. |
| func_800E7A74 | asm | Player presets, 45/70 words differ. |
| func_800E7B8C | asm | Saved menu settings, 31/73 words differ. |
| func_800EB7DC | matched | Move through eight-entry pages using the global count. |
| func_800EB964 | matched | Move through eight-entry pages using the supplied count. |
| func_800E8D68 | matched | Draw enabled menu entries in two columns. Proposed name: `dspsub3_DrawMenuEntries`. |
| func_800E8F5C | matched | Draw eight digit slots with leading zeros suppressed and submit translucent sprite parts. Proposed name: `dspsub3_DrawDigits`. |
| func_800E9858 | asm | Count and draw two totals. Loop register allocation differs in 161/195 words. |
| func_800EA180 | matched | Draw current and total page numbers and fixed icons. Proposed name: `dspsub3_DrawPageNumbers`. |
| func_800EA3A0 | matched | Draw the slot icon and the hundreds and tens places of a percentage. Proposed name: `dspsub3_DrawSlotPercent`. |
| func_800EA54C | asm | Draw frame parts. The layer calculation moves outside the loop, with 73/125 words differing. |
| others | asm | not attempted |

## Menu display

`func_800EA180` walks the records at `D_800FFA6C` until X is −1.
Indices −1 and −2 select the tens and units of the page index plus one.
Indices −3 and −4 do the same for the supplied total. Both numbers omit a
zero tens digit. Other indices select icons from the context's fifth table.

`func_800EA3A0` calculates the percentage from 60 minus the selected
byte of `D_8009C104`. At 100 it draws a leading 1 and shifts the tens
digit eight pixels to the right. The function ends after the tens digit.

## Cursor input

`func_800EB674` moves row 3 to row 2 and reports whether it moved.
`func_800EB6A8` reads the directional bits in `D_1F8001FC` and uses
`D3Ctx.unk16` as the signed row index. For rows 0–3, up takes precedence
over down when both are pressed.

| Starting row | Up | Down |
|---|---|---|
| 0 | Wrap to 8 | Move to 1 |
| 1 | Move to 0 | Move to 2 |
| 2 | Move to 1 | Stay at 2 and return 1 |
| 3 | Move to 2 | Stay at 3 and return 1 |
| 4 or greater | Ignored | Wrap to 0 |

Both down paths that hold the current row return 1 without playing sound.
The movement paths call `func_8001FFE8(8)` and also return 1. An update
with no applicable directional input returns 0.

## Matching notes
- `if (row < 4) { if (row < 3) return 0; ... }` keeps both range compares;
  `row == 3` or `<4 && >=3` get folded.
- In `func_800EB6A8`, the adjusted-row path jumps to the common successful return after the sound call, preserving the retail branch direction.
- For both page handlers, the final page number is the signed index divided
  by eight, truncated toward zero. Keeping the original index and the
  adjusted value in separate named C registers preserves the quotient
  register through the page comparison.
