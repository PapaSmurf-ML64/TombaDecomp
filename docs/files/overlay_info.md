# Overlay `info`

Loads at 0x800E7388. Support overlay with info/event objects (sign posts,
event triggers); shares `Obj` (include/obj.h) with info2.

## Source files
Three source files, each owning its jump tables (rodata), as the 8-byte
alignment of the tables shows:
`info.c` (rodata 0x800E738C, tables up to `jtbl_800E74E4`),
`info_800EA7A8.c` (rodata 0x800E74F8, the single table `jtbl_800E74F8`) and
`info_800EBAA8.c` (rodata 0x800E750C, `jtbl_800E750C` onward). The rodata
boundaries are certain; the text boundaries are provisional: the second file
starts after `func_800E92C0`, at or before `func_800EA7A8`, and the third
after `func_800EA7A8`, at or before `func_800EBAA8`.

## Header
`0x800E7388`: id word followed by `jtbl_800E738C` (switch table of the first
state machine). More jump tables (jtbl_800E73C4, jtbl_800E74C4,
jtbl_800E752C, ...) follow.

## Structures
See overlay_info2.md and include/agentS_obj.h. Info-specific: animation sets
D_800EDAC0 / D_800EDB30 indexed by unk3, animation index unk74 (also flags,
bit 0x80) and start frame unk76; map collision bytes at *D_800EDAE4 with
row width D_800A39D8.

## Functions
| func | status | notes |
|---|---|---|
| func_800EB180 | matched | Build a 12-by-10 grid of map indices at the current scroll position. |
| func_800EB328 | matched | Update scroll offsets, upload both map textures and select brightness. |
| func_800EB574 | matched | Resolve player contact and skip flagged interactions with kind `0x25`. |
| func_800E87DC | matched | Move upward through two timed stages and request the task transition. |
| func_800E898C | matched | Initialize movement, descend to the target Y and restore control, or spawn a scripted effect. |
| func_800E7574 | matched | Wait for the event, run position triggers and the subtype update, or finish. |
| func_800E76A8 | matched | start stored animation |
| func_800ED800 | matched | Open the dialogue on contact, wait for it to finish, and restore player control. |
| func_800ED9B8 | matched | Initialize and dispatch the timed interaction. |
| func_800ED30C | matched | Start the animation and process the object’s progress trigger. |
| func_800E76F8 | matched | Start the special animation in substate zero and advance active animations. |
| func_800E7780 | matched | Set up the sprite and update its animation by substate. |
| func_800EB978 | matched | Push the object outside its eight-pixel cell and report the adjusted coordinates. Proposed name: `info_PushOutOfCell`. |
| func_800EBD5C | matched | map cell flag check. Proposed name: `info_MapCellFlag`. |
| func_800EBDD8 | matched | start stored animation |
| func_800EBE28 | matched | animate wrapper |
| func_800EBE48 | matched | animate + func_800EBAA8 |
| func_800EBE8C | matched | timer sub-state |
| func_800EC050 | matched | spawn effect via func_800307D4 |
| func_800EC134 | matched | wait for parent state 2, clear flags |
| func_800EC314 | matched | clear byte 1 |
| func_800EC31C | matched | Move until crossing the X or Y limit selected by the direction. |
| func_800EC9CC | matched | Load subtype attributes, start its animation and update the object. |
| func_800ECC64 | matched | follow parent |
| func_800ED068 | matched | Dispatch subtype setup, update and release. |
| func_800ED1D4 | matched | spawn type 0x19 child. Proposed name: `info_SpawnChild19`. |
| func_800ED298 | matched | spawn type 0x19 sub-type 3 |
| func_800ED488 | matched | Set flags from player coordinates, update the child and record contact. |
| func_800ED6DC | matched | Initialize the interaction and resume the saved progress step. |
| others | asm | jump tables / not attempted |

## Progress interaction

`func_800ED6DC` starts the animation at `D_800F4640[0]`, reads the
initial step from `D_8009C3CC[unkC]` and dispatches active updates to
`func_800ED488`. Each update checks the player against the rectangle
indexed by `unkC` in `D_800EDB58`. Disabled rectangles use the value
of `D_800A5403` instead.

At step 1, the object starts the animation at `D_800F4650` and copies
byte 1 to its child. Contact sets the saved progress step to 2.
When `D_8009C618` is 3, the final flag update overrides the earlier
rectangle test. It checks whether `D_800A5403` differs from 1 and
the player's X coordinate exceeds 40.

## Contact dialogue task

`func_800ED9B8` initializes the object and its animation in state 0.
In active state 1 it calls `func_80022E44` before running the dialogue
handler. State 2 advances to state 3, which calls `func_8001872C`.

`func_800ED800` uses `unk6` for the dialogue sub-state and updates
`unk1` from `D_800A5403` on each call.

- Sub-state 0 consumes contact from `unk68`. It opens the text object
  when `D_800A5401` is 2 and the low three bits of `D_800A53C6` also
  equal 2. It stores the text object in `unk90`, sets the interaction
  flags, and advances to sub-state 1. Contact that fails the mode check
  goes straight to sub-state 2.
- Sub-state 1 waits for the text object's `unk4` to reach at least 2,
  then increments that field and advances to cleanup.
- Sub-state 2 clears the interaction flags, restores the player state
  to 1, and resets the dialogue sub-state.

## Matching notes
- The subtype 1 path in `func_800ED068` inlines the parent-following
  behavior also compiled as `func_800ECC64`.
- For `func_800ED6DC`, indexing the model and animation tables at zero
  keeps the animation argument setup after the model store.
- func_800EC134 needs an unused 16-byte local (frame 0x28).
- `if (p->unk1C == 0) a = 1; else a = p->unk1;` matched where the ternary
  and reversed if did not.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `func_800EA694` | Map screen setup (same as info2 func_800EBD48): map header, 16 KB of cell flags, texture pages and CLUT. Proposed name: `info_MapLoad`. |
| `func_800EB450` | Map screen task (same as info2 func_800ECB64). Proposed name: `info_MapTask`. |
| `func_800EBF30` | Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C) unless the target direction byte unk69 says to stop, track the map cell, and count down the timer. |
| `func_800EC1F4` | Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C) unless the target direction byte unk69 says to stop, track the map cell, and count down the timer. (Identical to func_800EBF30.) |
| `func_800ECB2C` | Object init from box/type table D_800EDB28 with its first animation. |
| `func_800EB804` | Refresh area bounds and check the player against qualifying active objects. Proposed name: `info_CheckPlayerContacts`. |
| `func_800E8384` | Update controller-driven movement and consume the contact state. Proposed name: `info_PadMove`. |

## Area bounds and contact pass

`func_800EB804` uses the same update gates and object queue as
[`func_800ECEEC` in info2](overlay_info2.md#area-bounds-and-contact-pass).
It reads the four bounds from `D_800EDADC[D_800A53BC[1]]`. When the
scan runs, it tests the active bit in each object's `unk0` and calls
`func_800EB574` for kinds `0x19`, `0x25`, and `0x26`.

`func_800EB574` resolves overlap as in
[`func_800ECC88` in info2](overlay_info2.md#area-bounds-and-contact-pass).
For kind `0x25`, a nonzero `D_8009C3CC[obj->unkC]` prevents selection
for interaction after the function separates the objects.

## Map cell contact

The three map-cell helpers preserve the existing contact byte when
bit 2 of `unk0` is set. Otherwise, they set `unk68` to 1 if the
selected cell has bit `0x80` and to 0 if it does not.

Each helper adds its coordinate biases before shifting X and Y
right by three. It multiplies the resulting row by
`D_800A39D0.w`, adds the column, and uses the signed low halfword
as the index.

| Helper | X bias | Y bias | Cell bytes |
|---|---|---|---|
| `func_800EBD5C` (info) | `+0x80` | `-0x30` | `D_800EDAE4` |
| `func_800ED440` (info2) | `+0x80` | `-0x30` | `D_800FDCB0` |
| `func_800EBAF8` (info3) | 0 | `+0x540` | `D_800EE044` |
