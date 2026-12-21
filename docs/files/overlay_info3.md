# Overlay `info3`

Loads at 0x800E7388. Support overlay (decorations and event objects);
shares `Obj` (include/obj.h) with info/info2.

## Source files
Two source files, both with their own rodata (jump tables):
`info3.c` (text from 0x800E77DC, rodata 0x800E738C) and `info3_800EB858.c`
(text from 0x800EB858, rodata 0x800E7758). The rodata boundary is certain;
the text boundary is provisional: the second file starts somewhere after
`func_800E9ED0`, at or before `func_800EB858`.

## Structures
Animation set table D_800EE0B0 (by unk3); map collision bytes *D_800EE044.
Decorations use unk84/unk88/unk8C (rotation, 0x8C = unk2E << 9), unk20
timer, unk8 s16 timer.

## Functions (matched)
func_800E7EA4 (type-5 spin), func_800E80F0 (decoration task),
func_800E8208, func_800E82BC, func_800EBAF8 (map cell flag),
func_800EBED4, func_800EBF48, func_800ED1C4, func_800ED8F0 (200-frame
event lock), func_800EDC18 (trigger bounds and target directions),
func_800EDD58, func_800EDF64.

## Not matched
- All functions in `info3` are matched (100%).
- Historical notes:
  - The split config marks `func_800ECF74` as an internal label inside
    `func_800ECE6C`.
  - `func_800EC838`, `func_800ECAF4` and `func_800ECE6C` link only since
    `info3_800EB858.c` owns the rodata from 0x800E7758: the later jump tables
    are aligned for a second object. In `func_800EC838` and `func_800ECAF4` a
    flag address stays in a callee-saved register. A pointer local declared
    inside that case gives the same code; declared at function scope, GCC
    loads the address at entry.

## Matching notes
- In `func_800EDC18`, keep the unsigned target X in a 32-bit local until
  after its store, then sign-extend it for the comparison. Load target Y
  through an unsigned halfword into a signed 16-bit local. This keeps the
  direction stores in Y then X order.
- Switch on {0,1} with case-tree `beq 1; slti 2; beqz; bnez` needs an empty
  `case 2: break;` (func_800E7EA4).
- Store-to-u8 after a table load: read into a local first, then store,
  then test (func_800EBAF8).
- Signed byte store into the u8 layer field: `*(s8 *)&obj->unkF = -4`.
- `func_800E8358` needs the player fields at 0xC2/0xC4 and game-state field
  0x4A as struct fields (views in `include/agentW3_info.h`), not scalar
  externs: the struct accesses keep their order against the table loads and
  the object stores. `D_1F8002F0` read as an array element, and storing
  `unk3C` before `unk24`, give the original load placement.
- `func_800E8560`: writing the column switch with one assignment per case
  (not shared case labels) gives the column the first callee-saved
  register, as in the original.
- `func_800E8758` takes the direction as `u16`; with `s32` GCC shares one
  masked copy among all four inner switches.
- `func_800E8A20`: a separate `id` local in each branch keeps the object
  pointer out of `a0`.
- `func_800E9ED0` calls `memcpy` with a constant size. A declaration
  whose size parameter is `s32` differs from the builtin, so GCC emits the
  call instead of an inline copy.
- `func_800E9708`: reading `unk2E` into a `u16` local and writing
  `(dir & 7) << 5` twice gives the two separate shifts.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `func_800E77DC` | Clamp the player's position at barriers enabled by progress flags. |
| `func_800E79F8` | Apply the barriers, update the object and test five event regions. |
| `func_800ED5AC` | Spawn kind `0x45` actors in list order. Skip entries with field `0x10` equal to 4 or 5 when `D_8009C19C` is set. |
| `func_800EB324` | Resolve player contact and adjust the draw priority of kind `0x45`. |
| `func_800E7C30` | Build the area 3 part list from a fixed selector or visible columns. |
| `func_800E91B4` | Start the timed animation, play the cue and request the task transition. |
| `func_800E935C` | Initialize the descent and restore draw priority and control after landing, or spawn a scripted effect. |
| `func_800EB728` | Move the object outside an eight-pixel cell along the selected axis. |
| `func_800EBFE8` | Move vertically and reverse when Y leaves its range. |
| `func_800EC1E0` | Move horizontally and reverse when X leaves its range. |
| `func_800EC3D4` | Move diagonally and reverse both velocities when Y leaves its range. |
| `func_800EC608` | Move diagonally and reverse both velocities when X leaves its range. |
| `func_800EB858` | Resolve a slope or edge at an unsigned map index, sampling again after a type 9 push. Proposed name: `info3_MapResolveSlope`. |
| `func_800EBB6C` | Set the animation and activate the event when its required flag is set. |
| `func_800EBD20` | Set up the event sprite and update its animation and visibility. |
| `func_800E7D60` | Like func_800E7EA4, but first waits for progress flag D_8009C18C to become 0xFF. |
| `func_800E7FAC` | Like func_800E7EA4, but first waits for progress flag D_8009C189 to become 0xFF. |
| `func_800EAFA8` | Sort eligible actors by descending Y and place their children one layer above them. |
| `func_800EB218` | Map task: 0 = read the map header and 40 KB of cell flags into 0x80124000, 1 = idle, 2 = advance, 3 = free. |
| `func_800ED274` | Run the subtype dialogue on contact and update visibility from the player selector. |
| `func_800ED9E8` | Move the player one unit per axis and restore control once both coordinates clamp to their targets. |
| `func_800ED48C` | Object task (same as info2 func_800EDAC8, update func_800ED274). |
| `func_800ED030` | Load subtype attributes and start the selected animation. |
| `func_800EB5B8` | Load the player bounds and process active contacts from the collision queue. |
| `func_800ED760` | Consume interaction 0x95, open the dialogue, then restore control 200 frames after it finishes. |
| `func_800EDDBC` | Select the menu update, including the timed event that locks player control. |
| `func_800E95A4` | Update the timed object sequence and request the task transition. |
| `func_800E8358` | Probably player setup: reset the state block at `D_8009B698`, pick variant and facing from progress flags and set the default animation. |
| `func_800E8560` | Pick a facing column from `unk2E & 7`, then start idle animation `0x5A` (randomly), `0x5B` or `0x5C` by `D_8009C377` and advance it. |
| `func_800E8758` | Set the animation for a mode (0 to 2; others like 0) and direction, then start it. |
| `func_800E8A20` | Set the state-block animation id from `unk2E` (plus 0x10 while the `D_1F8003C4` button is held) and start the matching animation when it changed. |
| `func_800E8EF8` | Reset movement and face the current direction, then, while `D_8009BCA8` is set, run the action for event `D_8009BCA9` (flag updates, the descent in state 4, or the timed sequence). |
| `func_800E9708` | Player mode dispatcher by `unk5`: idle animation, timed pose, timed walk, stand facing, the two scripted sequences, set `unk1`. |
| `func_800E9990` | Update player facing and movement, then record the one-based index of the first rectangle in `D_800EE014` containing the player during contact. |
| `func_800E9ED0` | Player task: save the pad state, apply the fallback preset for variants 1 and 2, reset an out-of-range `D_8009C618`, run the state, publish the camera target and restore the pad state. Proposed name: `info3_PlayerTask`. |
| `func_800EC838` | Spawn the dialogue object for event `unkBA`, choosing the text from progress flags; some texts also set substate 2 with a cue in `unkAC`, or substate 4 or 5. Returns 1 for a known event. |
| `func_800ECAF4` | Talk sequence: take player control, start the facing animation, spawn the dialogue, wait for it to close, play the follow-up cue or event, then restore control and facing. Proposed name: `info3_TalkSequence`. |
| `func_800ECE6C` | Moving platform task: animate or follow the path selected by `unkB8` until map contact starts the talk sequence; bright only for the selected character. Proposed name: `info3_PlatformTask`. |
| `func_800E8CE4` | Controller-driven movement like info `func_800E8384`, plus two position triggers for cue `0x91` once `D_8009C19C` is set. |
| `func_800EA094` | Project rotated sprite parts via GTE, refresh VRAM portrait if needed, and emit POLY_FT4 primitives. |
| `func_800EAAC8` | Project sprite parts via GTE and emit clipped POLY_FT4 primitives into the ordering table. |

The scalar store through offset 0x8C in `func_800ED030` keeps GCC from moving it past the subsequent event-flag read.

## Menu event selection

`func_800EDF64` calls `func_800EDDBC` while the task is active.
When `unk5` is zero, the dispatcher uses the first applicable
condition below and clears `unk6`. `func_800EDD58` uses the same
selection order.

| Condition | Next `unk5` |
|---|---|
| The signed 16-bit result of `func_800EDC18` is nonzero | 3 |
| `D_8009C15B != 0xFF` | 2 |
| `D_8009C189 == 1` | 1 |

Step 2 uses the same helper as `func_800ED8F0`. It waits for
`D_8009BCA0.unk2` to become nonzero, sets the interaction flags,
plays cue `0x4F`, and starts a 200-update countdown. When the
decremented count reaches zero or below, it clears the flags,
returns the player to state 1, and resets both task substates.

## Area bounds and contact pass

`func_800EB5B8` uses the same update gates and object queue as
[`func_800ECEEC` in info2](overlay_info2.md#area-bounds-and-contact-pass).
It reads the bounds from `D_800EE00C[D_800A53BC[1]]` before testing
whether to scan. During the scan it passes the player and each active
object of kind `0x44`, `0x45`, or `0x4C` to `func_800EB324`.

`func_800EB324` resolves overlap and selects a facing object as in
[`func_800ECC88` in info2](overlay_info2.md#area-bounds-and-contact-pass).
On vertical contact with kind `0x45`, it also sets the object's
draw priority to −12 for a nonpositive Y offset and −3 for a positive one.
