# Overlay `info2`

Loads at 0x800E7388. Large support overlay (~190 functions): per-character
object tasks (talking NPC / info characters) built from a common template, plus
menu tasks.

## Header
`0x800E7388`: id word followed by `jtbl_800E738C` (switch table used by the
first state machine, func_800E8A30). Further jump tables (jtbl_800E78F0,
jtbl_800E7988, ...) follow in the header rodata.

## Structures
Shared with other support overlays, see `include/agentS_obj.h`:
- `SObj`: actor. 0x00 active flags, 0x01 "done" flag set before
  func_80018C40, 0x03 sub-type (indexes animation-set tables), 0x04 state,
  0x05 sub-state, 0x06 sub-sub-state, 0x0F layer, 0x10/0x14/0x18 16.16
  position, 0x24 animation pointer, 0x2E animation base, 0x68 "on flagged
  map cell", 0x6B brightness, 0x90 parent, 0x94 child, 0xB6 character id,
  0xD2 current animation index.
- `SAnimSet` (12 bytes): first word is the animation table. Per-character
  tables: D_800FDBD8, D_800FDD84, D_800FDEC0, D_800FDEFC, D_800FDF6C,
  D_800FDFFC.
- `SGameState` (D_8009BCA0): 0x02, 0x07, 0x0A (pause/event lock),
  0x978 (= D_8009C618, mode byte; 3 = keep own y).
- `SPlayer` (D_800A5398): 0x01, 0x05, 0x06, 0xAC.

## Common templates
- Object task (`switch unk4`): 0 init, 1 func_80022E44 + update, 2 advance,
  3 func_8001872C (free). E.g. func_800EF5B0, func_800F08C0, ...
- Menu task: 0 init + advance, 1 update, 2 set 3, 3 func_8001891C.
- Animation setters: `unk24 = SET[unk3].anims[unk2E + n]; func_80022A24`.

## Functions (matched)
func_800E8648, func_800E8758, func_800ED440, func_800EDBE8, func_800EDC3C,
func_800EF5B0, func_800EF75C, func_800F0500, func_800F069C, func_800F08C0,
func_800F0A3C, func_800F0E48, func_800F10CC, func_800F1CA8, func_800F1D50,
func_800F2D84, func_800F2E2C, func_800F343C, func_800F428C, func_800F4590,
func_800F5B4C, func_800F5CF8, func_800F91E4, func_800F95BC, func_800F95C8,
func_800F9F68, func_800F9FA0, func_800F9FAC, func_800FA320, func_800FA32C,
func_800FABCC, func_800FB044, func_800FC9EC, func_800FCA0C, func_800FCA2C,
func_800FCE30, func_800FCE60, func_800FDB1C, func_800FDB28.

## Not matched
- func_800E8994: child spawn, store scheduling (best 9/39).
- func_800EA86C, func_800EA9B8 and similar: still split fragments of a
  jump-table function (start mid-function, use caller's $s0) -- split bug.
- Everything with jump tables / large bodies: not attempted yet.

## Matching notes
- Neighbouring game-state/player globals must be struct fields
  (SGameState/SPlayer); D_8009C618 is SGameState.unk978. With a separate
  extern GCC hoists its load above the position copy.
- Spawn functions: write fields in the order x, y, z, then the rest; the
  F (layer) store tends to come before E/unk90.
- `u8 state = obj->unk4; switch (state) ... case 2: obj->unk4 = state + 1;`
  gives the `andi v1, a0, 0xFF` pattern.
- If a callee is passed the object, declare the call with the argument even
  if the asm shows no `move a0` -- it changes register allocation.
