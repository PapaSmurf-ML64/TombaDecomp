# Overlay `info`

Loads at 0x800E7388. Support overlay with info/event objects (sign posts,
event triggers); shares `Obj` (include/obj.h) with info2.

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
| func_800E7574 | matched | Wait for the event, run position triggers and the subtype update, or finish. |
| func_800E76A8 | matched | start stored animation |
| func_800ED800 | matched | Open the dialogue on contact, wait for it to finish, and restore player control. |
| func_800ED9B8 | matched | Initialize and dispatch the timed interaction. |
| func_800ED30C | matched | Start the animation and process the object’s progress trigger. |
| func_800E76F8 | matched | Start the special animation in substate zero and advance active animations. |
| func_800E7780 | matched | Set up the sprite and update its animation by substate. |
| func_800EBD5C | matched | map cell flag check |
| func_800EBDD8 | matched | start stored animation |
| func_800EBE28 | matched | animate wrapper |
| func_800EBE48 | matched | animate + func_800EBAA8 |
| func_800EBE8C | matched | timer sub-state |
| func_800EC050 | matched | spawn effect via func_800307D4 |
| func_800EC134 | matched | wait for parent state 2, clear flags |
| func_800EC314 | matched | clear byte 1 |
| func_800EC9CC | matched | Load subtype attributes, start its animation and update the object. |
| func_800ECC64 | matched | follow parent |
| func_800ED1D4 | matched | spawn type 0x19 child |
| func_800ED298 | matched | spawn type 0x19 sub-type 3 |
| others | asm | jump tables / not attempted |

## Matching notes
- func_800EC134 needs an unused 16-byte local (frame 0x28).
- `if (p->unk1C == 0) a = 1; else a = p->unk1;` matched where the ternary
  and reversed if did not.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `func_800EA694` | Map screen setup (same as info2 func_800EBD48): map header, 16 KB of cell flags, texture pages and CLUT. |
| `func_800EB450` | Map screen task (same as info2 func_800ECB64). |
| `func_800EBF30` | Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C) unless the target direction byte unk69 says to stop, track the map cell, and count down the timer. |
| `func_800EC1F4` | Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C) unless the target direction byte unk69 says to stop, track the map cell, and count down the timer. (Identical to func_800EBF30.) |
| `func_800ECB2C` | Object init from box/type table D_800EDB28 with its first animation. |
| `func_800EB804` | Refresh area bounds and check the player against qualifying active objects. |
| `func_800E8384` | Update controller-driven movement and consume the contact state. |
