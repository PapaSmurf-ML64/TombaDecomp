# Overlay `info3`

Loads at 0x800E7388. Support overlay (decorations and event objects);
shares `SObj` (include/agentS_obj.h) with info/info2.

## Structures
Animation set table D_800EE0B0 (by unk3); map collision bytes *D_800EE044.
Decorations use unk84/unk88/unk8C (rotation, 0x8C = unk2E << 9), unk20
timer, unk8 s16 timer.

## Functions (matched)
func_800E7EA4 (type-5 spin), func_800E80F0 (decoration task),
func_800E8208, func_800E82BC, func_800EBAF8 (map cell flag),
func_800EBED4, func_800EBF48, func_800ED1C4, func_800ED8F0 (200-frame
event lock), func_800EDD58, func_800EDF64.

## Not matched
- func_800E8964, func_800E8C84, func_800E8B6C, func_800ECF74: split
  fragments of jump-table functions (start mid-switch) -- split bug.
- Rest: jump tables / not attempted.

## Matching notes
- Switch on {0,1} with case-tree `beq 1; slti 2; beqz; bnez` needs an empty
  `case 2: break;` (func_800E7EA4).
- Store-to-u8 after a table load: read into a local first, then store,
  then test (func_800EBAF8).
- Signed byte store into the u8 layer field: `*(s8 *)&obj->unkF = -4`.
