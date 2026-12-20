# Overlay `info2`

Loads at 0x800E7388. Large support overlay (~190 functions): per-character
object tasks (talking NPC / info characters) built from a common template, plus
menu tasks.

## Source files
Eleven source files, each owning its jump tables (rodata). Within a file,
GCC 8-aligns every table from the file's rodata start, while the tables sit
back to back in the binary; so a table with an odd word count ends its file
and the next table starts a new one. Files and rodata starts:
`info2.c` (0x800E738C), `info2_800EBE5C.c` (0x800E7818),
`info2_800ED18C.c` (0x800E782C), `info2_800EFA88.c` (0x800E78F0),
`info2_800EFE84.c` (0x800E791C), `info2_800F1E84.c` (0x800E7988),
`info2_800F3110.c` (0x800E79E4), `info2_800F4FE0.c` (0x800E7A40),
`info2_800F6600.c` (0x800E7AB4), `info2_800F984C.c` (0x800E7D10) and
`info2_800FA758.c` (0x800E7D44). The rodata boundaries are certain; the text
boundaries are provisional (each file is cut at its first table's function;
it may start earlier, after the previous table's function), and files
without tables may hide further boundaries. Each new file carries the types
and declarations needed by its routines. The walking routines use
their own animation tables and movement axes directly.

## Header
`0x800E7388`: id word followed by `jtbl_800E738C` (switch table used by the
first state machine, func_800E8A30). Further jump tables (jtbl_800E78F0,
jtbl_800E7988, ...) follow in the header rodata.

## Structures
Shared with other support overlays, see `include/agentS_obj.h`:
- `Obj`: actor. 0x00 active flags, 0x01 "done" flag set before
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
- `Obj` (D_800A5398): 0x01, 0x05, 0x06, 0xAC.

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

- func_800E8994 spawns a type-0x3A child at the parent position and one layer above it.
- func_800FC524 moves the player during the event and restores control when its timer expires.
- func_800EF7C0 and func_800F5D5C initialize, update the selection highlight, and release character objects.
- func_800F598C initializes character bounds, animation, and the mode-specific palette.

## Movement and dialogue

| Matched function | Behavior |
|---|---|
| `func_800EA1F0` | Update movement and animation. When contact is active, store the one-based index of the first area rectangle containing the player. |
| `func_800E9880` | Move in the controller direction and consume contact or button input. Proposed name: `info2_PadMove`. |
| `func_800ED05C` | Push an object out of an eight-pixel cell along the selected axis. Proposed name: `info2_PushOutOfCell`. |
| `func_800ED18C` | Resolve a slope or edge within an eight-pixel cell. Type 9 pushes the object out and retries at the adjusted coordinates. |
| `func_800ED748` | Pick the interaction animation and resume the saved progress step. |
| `func_800ED8B0` | Open the subtype's dialogue on contact, restore player control after it closes, and set brightness from the selector. |
| `func_800EFC0C` | Initialize from `D_800FDDD0`, update through `func_800EFB10`, then release. |
| `func_800EFE84` | Move types 13 and 14 between three stops and update the type 15 animation. |
| `func_800F026C` | Initialize from `D_800FDE04`, update through `func_800EFE84`, then release. |
| `func_800F0EA4` | Start the interaction and restore control immediately or after a timed event. |

## Bounded movement

All 20 functions below match. Each moves half a pixel per active axis
on each update. If `unk69` equals the direction plus one, the object
skips that movement. The handler then clears `unk69`.

Vertical and same-sign diagonal paths reverse when Y passes either limit.
Horizontal and opposite-sign diagonal paths use the X limits. Reversal
clamps both integer coordinates and negates each active velocity.

| Animation table | Vertical | Horizontal | Diagonal, same signs | Diagonal, opposite signs |
|---|---|---|---|---|
| `D_800FDD84` | `func_800EDD78` | `func_800EDFA0` | `func_800EE1C0` | `func_800EE420` |
| `D_800FDEC0` | `func_800F1164` | `func_800F1350` | `func_800F1538` | `func_800F1760` |
| `D_800FDEFC` | `func_800F228C` | `func_800F2468` | `func_800F2640` | `func_800F2858` |
| `D_800FDF6C` | `func_800F34DC` | `func_800F36D4` | `func_800F38C8` | `func_800F3AFC` |
| `D_800FDFFC` | `func_800F46CC` | `func_800F48F4` | `func_800F4B14` | `func_800F4D74` |

The animation index is the direction plus four. `D_800FDEFC` uses
the full index and the other tables use its signed low halfword.
`D_800FDD84` and `D_800FDFFC` skip the animation restart when the
index matches `unkD2`. Both store the new index after restarting.
`D_800FDF6C` also stores the index but always restarts.

## Map screen task

`func_800EBD48` reads two unsigned 16-bit dimensions from the resource
at `D_1F800390`, stores both dimensions and their quarter-size values
in `D_800A39D0`, and copies the next 16 KiB into `D_800FDCB0`.
The graphics resource at `D_1F800394` supplies the palette bytes at
offset `0x14` and the image pointer at offset `0x220`. The routine
sets up two texture page IDs and loads the palette at VRAM
`(0x80, 0x1FE)`.

`func_800ECB64` loads those resources in state 0, clears the integer
view coordinates, and calls `func_800EC8A4` before entering state 1.
The object field `unk1E` is initialized to `0x20C` for graph types 1
and 2 and to `0x8C` otherwise. State 1 calls the scroll update, sets
`unk1` to 1, and submits the object through `func_80018D40`.
State 2 advances to 3, which releases the object via `func_800188D0`.

## Progress task

`func_800FB050` uses `unk4` for the task lifecycle. Its active state shares the
step dispatcher used by `func_800FAF5C`. The dispatcher uses `unk5` for the
selected step and clears `unk6` when it selects a new one.

| Priority | Condition | Step | Counter change on selection |
|---|---|---|---|
| 1 | `D_8009C310 == 1` | 2, `func_800FAC34` | None |
| 2 | `D_8009C30F == 1` | 1, `func_800FA758` | Increment `D_8009C30F` |
| 3 | `D_8009C312 == 1` | 3, `func_800FAD6C` | Increment `D_8009C312` |

Step 2 puts the player in state 4 and uses two 30-update waits. It increments
`D_8009C310` after each wait and once more on the following update, when it
returns the player to state 1 and clears the task's step and sub-state.

## Not matched
- `func_800EB490` uses handwritten GTE operations for projection and packet emission. It remains in assembly.
- The current split config marks `func_800EA86C` as an internal label
  in `func_800EA610` and `func_800EA9B8` as an internal label in
  `func_800EA898`. Both enclosing routines remain in assembly.
- Everything with jump tables / large bodies: not attempted yet.
- Look-alikes in the info and info3 overlays (same code apart from
  addresses, so their C is a starting point):
  - Matched from info3: `func_800E8A30` (`func_800E8758`), `func_800E8FC4`
    (`func_800E8560`, case 3 differs), `func_800E91CC` (`func_800E8A20`),
    `func_800E9490` (`func_800E8758` run only when the animation id
    changes), `func_800EA610` (`func_800E9708`), `func_800EA898`
    (`func_800E9ED0`) and `func_800F3F70` (`func_800ECE6C`, two more empty
    cases).
  - Matched from info: `func_800E8CF8` (a `func_800E79A4` variant) and
    `func_800EBA58` (`func_800EA3A4`, the two-part map marker sprite).
  - `func_800EBE5C` (matched, in `info2_800EBE5C.c`) and info
    `func_800EA7A8`: the map texture layer copy.
  - `func_800ED18C` and info `func_800EBAA8`: only register allocation
    differs.
  - `func_800EAA5C` is the same as info3 `func_800EA094`, which is
    handwritten GTE code.

## Matching notes
- Neighbouring game-state/player globals must be struct fields
  (SGameState/Obj); D_8009C618 is SGameState.unk978. With a separate
  extern GCC hoists its load above the position copy.
- Spawn functions: write fields in the order x, y, z, then the rest; the
  F (layer) store tends to come before E/unk90.
- `u8 state = obj->unk4; switch (state) ... case 2: obj->unk4 = state + 1;`
  gives the `andi v1, a0, 0xFF` pattern.
- If a callee is passed the object, declare the call with the argument even
  if the asm shows no `move a0` -- it changes register allocation.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `func_800E7FE0` | Object sub-state machine: 0 = wait for the game-state flag, 1 = track the player's height (func_80029BD8) and run the per-type handler, 2 = done. |
| `func_800E80E0` | Like func_800E8388 with different player x/y trigger windows. |
| `func_800E821C` | Run the event when the player enters one of the three trigger windows. |
| `func_800E8388` | Like func_800E7FE0, but the player-height triggers also need the player x inside a window. |
| `func_800E86A0` | Probably an object init step: copies per-type attributes (unk1E, a scratchpad table entry, animation 0x20 of its set) and advances state. |
| `func_800E9794` | Probably sets the 8-way direction code in unk2E from pad input (keeps bits 0-2 as the previous facing) while unkAC < 2. Proposed name: `info2_DirFromPad`. |
| `func_800EBD48` | Map screen setup: reads the map header (width, height) and 16 KB of cell flags from the loaded file, then sets up texture pages and the CLUT. Proposed name: `info2_MapLoad`. |
| `func_800EC588` | Sort eligible actors by descending Y and place their children one layer above them. |
| `func_800EC8A4` | Build the 12-by-10 grid of map indices for the current scroll position. Proposed name: `info2_MapBuildGrid`. |
| `func_800ECA4C` | Update the scroll offsets, upload both map textures and select brightness from the player selector. Proposed name: `info2_MapScroll`. |
| `func_800ECB64` | Map screen task: 0 = load the map (func_800EBD48) and init the view, 1 = scroll/update and draw, 2 = advance, 3 = free. Proposed name: `info2_MapTask`. |
| `func_800FB1C0` | Choose the stage variant and populate the actor and prop lists. |
| `func_800FB468` | Alternate two speakers through five messages and restore control. Proposed name: `info2_TwoSpeakerDialogue`. |
| `func_800FB844` | Run the dialogue, advance progress counters, and restore player control. Proposed name: `info2_RunDialogue`. |
| `func_800E87F4` | Initialize the subtype-zero child and follow its parent while active. |
| `func_800E84BC` | Select dialogue by area and player position, then run the NPC update. |
| `func_800E7E70` | Dispatch the next update and test the three player trigger windows. |
| `func_800ED4BC` | Start the animation and process the object’s progress trigger. |
| `func_800ED654` | Object update: animate, run sub-state 0 (func_800ED4BC) or 2 (switch to the type's animation once), then show it (unk6B = 0x80) only when it matches the player's current selector D_800A5403. |
| `func_800EDAC8` | Object task: 0 = init (collision box 4/8/8/32, animation from the global table via D_800FDD58), 1 = animate + update (func_800ED8B0), 2 = advance, 3 = free. Proposed name: `info2_ObjTask`. |
| `func_800EDCC4` | Animation sub-state: on entry switch to animation unk2E of set unk3 if it changed, then keep animating. Proposed name: `info2_AnimSubState`. |
| `func_800EE67C` | Return immediately. |
| `func_800EE684` | Return immediately. |
| `func_800EE68C` | Choose a message or set progress flags for the variant, then report whether to continue the interaction. |
| `func_800EED68` | Face the player, process follow-up messages and restore the saved direction. |
| `func_800EF448` | Object init from box/type table D_800FDD7C; hidden while unkB6 is set. |
| `func_800EF658` | Object init from type table D_800FDDC4: animation by unkB4; hidden (unk6B = 0) when unkB6 is set. |
| `func_800EF984` | Object init from type table D_800FDDD0: animation by unkB4; hidden (unk6B = 0) when unkB6 is set. |
| `func_800EFD80` | Object init from type table D_800FDE04 (see func_800EF658). |
| `func_800F03E0` | Object init from type table D_800FDE34 (see func_800EF658); a non-zero unkC sets unkD to 0x80. |
| `func_800F0590` | Object task: 0 = init (func_800F03E0), 1 = visibility by selector, animate and draw twice, 2 = advance, 3 = free (func_80018780). |
| `func_800F06BC` | Initialize the object from D_800FDE58 and select its animation and brightness by mode. In mode 1, a progress flag can move the object to state 3. |
| `func_800F0968` | Object init: type attributes from the D_800FDE70 entry, animation by the low 7 bits of unkC; bit 7 of unkC skips straight to state 3. |
| `func_800F0A60` | Object task: 0 = init (inlined func_800F0968), 1 = draw, 2 = advance, 3 = free (func_80018780). |
| `func_800F0BAC` | Spawns the helper object (kind 2/4 the first time, counted in C311; kind 2/5 afterwards, or always once C15B is set). |
| `func_800F1984` | Return immediately. |
| `func_800F198C` | Return immediately. |
| `func_800F1B50` | Object init from box/type table D_800FDEB8: collision box, attributes and animation (by unkB4); brightness 0x7F. |
| `func_800F1DC4` | Probably spawns a helper object at this object's position (kind 2/2 if C14A is set, kind 2/0 unless C149 is set, in which case it only bumps C312 and returns 0). Stores the spawned object as the parent link. |
| `func_800F1E84` | Select the event helper or set the progress flag for events 9 and 10. |
| `func_800F2058` | Face the player and restore the saved direction after the helper finishes. |
| `func_800F2C28` | Object init from box/type table D_800FDEF4; animation by unk2E, started at frame 0. |
| `func_800F2EA0` | Spawns the helper object; its kind depends on progress flags C16D-C16F. |
| `func_800F2F80` | Select a group 3 helper line from progress flags or update progress without spawning a helper. Line 3 can also set `unk6` to 2. |
| `func_800F3D2C` | Return immediately. |
| `func_800F3D34` | Return immediately. |
| `func_800F4134` | Object init from box/type table D_800FDF64: collision box, attributes and animation (by unkB4); brightness 0x7F. |
| `func_800F4334` | Object init from box/type table D_800FDFA0: collision box, attributes and animation (by unkB4); brightness 0x7F. |
| `func_800F448C` | Object task: 0 = init, 1 = animate (the pad button 0x1000 cycles through 8 animation variants), 2 = advance, 3 = free. |
| `func_800F4618` | Animation sub-state like func_800EDCC4, using animation sets D_800FDFFC. |
| `func_800F4FD0` | Return immediately. |
| `func_800F4FD8` | Return immediately. |
| `func_800F51D4` | Face the player, run the selected interaction and restore control after its last step. |
| `func_800F5F20` | Spawn actors and props for the selected area, adjust individual slots for progress and optionally add an actor in slot 20. |
| `func_800F5BF4` | Object init from type table D_800FE054 (see func_800EF658). |
| `func_800FA310` | Return immediately. |
| `func_800FA318` | Return immediately. |
| `func_800FA054` | Populate actors and props, shifting slot 1 offscreen when D_8009C159 is zero. |
| `func_800FA3C4` | Filter actor variants by progress, apply relative bounds and select a prop list. |
| `func_800FA758` | Alternate five lines, advance the progress counter and move both speakers diagonally for 200 updates. |
| `func_800FB9E4` | Use the trigger index to select a route and stop, move the player on and off, and request the next stop. |
| `func_800FCF24` | Spawn actors and props, filtering slots 5, 7, 8 and 9 by progress. |
| `func_800FAC34` | Timed progress step. See Progress task above. |
| `func_800FAF5C` | Sub-state dispatcher: 0 = pick the next step from progress flags (same as func_800FABCC), 1-3 = run that step. |
| `func_800FB050` | Initialize the progress task, run the same sub-state dispatcher as func_800FAF5C, advance to closing state, or free the task. |
| `func_800FBFA8` | Checks the player position against 7 small trigger points (sub-state 3, remembering the index in unk24) and four fixed areas (sub-states 8-11). |
| `func_800F6600` | Start the two-speaker conversation at line 4, 11, 13 or 18 according to progress. Line 14 uses the first speaker’s position for the second speaker. |
| `func_800F70D8` | Choose a conversation and exchange 5, 10 or 15 units of item 0x37 according to progress and inventory. |
| `func_800F78A0` | Run the first dialogue or, when both flags equal 1, move the speaker around the player before moving both left. |
| `func_800F8BDC` | Alternate lines 19 through 27 between two speakers. When `D_8009C294` is set, start at line 26. |
| `func_800F9278` | Start an interaction with the speaker, wait for the helper to finish and restore player control. |
| `func_800F9670` | Spawn actors from `D_800FEE20` at their listed indices. `D_8009C331` disables the task and `D_8009C269` skips slot 1. |
| `func_800F984C` | Handle contact with three speakers. When both progress flags are set, move the first speaker with the player after a 60-update delay. |
| `func_800FC0E8` | Move the player up for 84 frames. The first walk sets the progress flag halfway through and again at the end. |
| `func_800FCCA4` | Allocate actors from the spawn list and register each successful allocation at its original index. |
| `func_800FC294` | Scripted player walk: 0 = lock the game, place the player at (0x74, 0x15A) and start an 84-frame timer; 1 = move the player down one pixel per frame, then unlock and reset. Proposed name: `info2_ScriptedWalkA`. |
| `func_800FC3C0` | Scripted player walk (cf. func_800FC294): start at (0x12E, 0x197) and walk up (and left every other frame down to x 0x120) for 145 frames. Proposed name: `info2_ScriptedWalkB`. |
| `func_800FC8B0` | Picks the next sub-state (unk5) from the selector, progress flags and the current stage/area. |
| `func_800FCE6C` | Object task: 0 = init (func_800FCCA4), 1 = animate while sub-state is 0, 2 = close, 3 = free (func_8001891C). |
| `func_800FD410` | Run two messages, fade down and move the final actor before returning control. |
| `func_800ECC88` | Resolve player contact and record the object when facing it. |
| `func_800ECEEC` | Refresh area bounds and check the player against qualifying active objects. Proposed name: `info2_CheckPlayerContacts`. |
| `func_800E9DE8` | Advance the timed scene and request the task transition. |
| `func_800E9FA8` | Initialize the descent and restore draw priority and control after landing, or spawn a scripted effect. |

## Area bounds and contact pass

`func_800ECEEC` runs when `D_1F8001A5` is zero. It uses
`D_800A53BC[1]` to select four halfwords from `D_800FDBDC`,
then copies them to `D_800A5404`, `D_800A5406`, `D_800A5408`,
and `D_800A540A` before checking whether to scan for contacts.

The contact pass requires `D_8009BCAA == 0`, a player state
(`unk0`) from 1 through 3, and nonzero `D_8009BCA2`. It clears
`D_800A5401` and visits the object pointers starting at
`D_1F80021C`, with the count from `D_1F800246` copied into
`D_1F80019E` and decremented as it scans. Only objects with bit 0
of `unk0` set and kind `0x2D`, `0x2E`, or `0x30` are passed
to `func_800ECC88` with the player object.

`func_800ECC88` separates the player from an overlapping object on
the axis with less penetration. A tie uses Y. Objects with `unk9C == 1`
extend the vertical test by eight pixels on each side and always
resolve along X. A player facing an eligible object while `unkAC == 1`
records it in `unk90` and ends the scan.
