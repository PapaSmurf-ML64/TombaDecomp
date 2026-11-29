# Overlay `dspsub3`

Loads at 0x800E7388. Menu/display support overlay (cursor handling over a
context `D3Ctx`: unk12 column, unk16 row, unk48[] table pointers).

## Functions
| func | status | notes |
|---|---|---|
| func_800EB5A0 | asm | LoadImage + install tables; original does not CSE repeated addresses |
| func_800EB674 | matched | cursor row 3 -> 2 |
| others | asm | not attempted |

## Matching notes
- `if (row < 4) { if (row < 3) return 0; ... }` keeps both range compares;
  `row == 3` or `<4 && >=3` get folded.
