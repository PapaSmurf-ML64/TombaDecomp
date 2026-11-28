# Overlay `dspsub2` (memory card save/load screen)

Loads at 0x800E7388. Memory card access (BIOS file I/O with retries, card
events) and the save/load menu drawing.

## Structures
- Card event handles: software D_8009E45C..D_8009E468, hardware
  D_8009E474..D_8009E480 (4 each: done / error / timeout / new card).
- `DspText` at 0x800F5D48: text draw request {x, y, kind, clut, ..., data
  (+0x10), font (+0x14)} consumed by func_800EB0DC; message tables
  D_800F5C10[table][idx].
- `STile` (include/agentS_obj.h): TILE staged at scratchpad 0x1F800000.

## Functions
| func | status | notes |
|---|---|---|
| func_800E7ACC | matched | read file, 3 retries |
| func_800E7B98 | asm | write file; loop-invariant/regalloc |
| func_800E7C6C / 7CF0 | matched | wait for card event |
| func_800E7D74 | matched | clear hw events |
| func_800E7DCC | asm | split bug: a second, label-less function (close all events in a critical section) follows its `jr ra` |
| func_800E9C54 | matched | write XOR checksum |
| func_800E9C94 | matched | verify XOR checksum |
| func_800EA6B8 | matched | green cursor tile |
| func_800EBF1C | matched | draw message |
| others | asm | not attempted |

## Matching notes
- The checksum helpers have an 8-byte frame: an unused `s32` local.
- Scratchpad primitive staging: use the literal pointer `SCR`
  ((STile *)0x1F800000) for the staging tile but extern symbols for
  D_1F800164 / D_1F8001E0; addPrim written as
  `*prim = ...ot[n]...; D_1F800164 += 0x10 bytes; ot[n] = ...prim...`.
