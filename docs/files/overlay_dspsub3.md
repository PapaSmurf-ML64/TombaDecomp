# Overlay `dspsub3`

Loads at 0x800E7388. Menu/display support overlay (cursor handling over a
context `D3Ctx`: unk12 column, unk16 row, unk48[] table pointers).

## Functions
| func | status | notes |
|---|---|---|
| func_800EB5A0 | asm | LoadImage + install tables; 28/53 words differ because GCC shares repeated addresses |
| func_800EB674 | matched | cursor row 3 -> 2 |
| func_800EB6A8 | matched | Move between cursor rows in response to directional input. |
| func_800E7A74 | asm | Player presets, 45/70 words differ. |
| func_800E7B8C | asm | Saved menu settings, 31/73 words differ. |
| func_800EB7DC | asm | Page movement, 3/98 words differ in the final quotient register. |
| func_800EB964 | asm | Count-parameterized page movement, 3/92 words differ in the final quotient register. |
| others | asm | not attempted |

## Matching notes
- `if (row < 4) { if (row < 3) return 0; ... }` keeps both range compares;
  `row == 3` or `<4 && >=3` get folded.
- In `func_800EB6A8`, the adjusted-row path jumps to the common successful return after the sound call, preserving the retail branch direction.
