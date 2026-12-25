# Overlay `info3`

Loads at 0x800E7388. Support overlay (decorations and event objects);
shares `Obj` (include/obj.h) with info/info2.

## Source files
Two source files, both with their own rodata (jump tables):
`info3.c` (text from 0x800E77DC, rodata 0x800E738C) and `info3_800EB858.c`
(text from 0x800EB858, rodata 0x800E7758). The rodata boundary is certain;
the text boundary is provisional: the second file starts somewhere after
`info3_PlayerTask`, at or before `info3_MapResolveSlope`.

## Structures
Animation set table info3_animSets (by unk3); map collision bytes *info3_mapCellFlags.
Decorations use unk84/unk88/unk8C (rotation, 0x8C = unk2E << 9), unk20
timer, unk8 s16 timer.

## Functions (matched)
info3_SpinDecorUpdate (type-5 spin), info3_DecorTask (decoration task),
info3_PropTaskFlagC19C, info3_PropTaskActive, info3_MapCellFlag (map cell flag),
info3_SetDirAnimRemember, info3_AnimSubState, info3_CharTask, info3_RestorePlayerControl (200-frame
event lock), info3_SelectTriggerTarget (trigger bounds and target directions),
info3_PickNextSubstate, info3_AreaTask.

## Not matched
- All functions in `info3` are matched (100%).
- Historical notes:
  - The split config marks `func_800ECF74` as an internal label inside
    `info3_PlatformTask`.
  - `info3_SelectCueOrSubstate`, `info3_TalkSequence` and `info3_PlatformTask` link only since
    `info3_800EB858.c` owns the rodata from 0x800E7758: the later jump tables
    are aligned for a second object. In `info3_SelectCueOrSubstate` and `info3_TalkSequence` a
    flag address stays in a callee-saved register. A pointer local declared
    inside that case gives the same code; declared at function scope, GCC
    loads the address at entry.

## Matching notes
- In `info3_SelectTriggerTarget`, keep the unsigned target X in a 32-bit local until
  after its store, then sign-extend it for the comparison. Load target Y
  through an unsigned halfword into a signed 16-bit local. This keeps the
  direction stores in Y then X order.
- Switch on {0,1} with case-tree `beq 1; slti 2; beqz; bnez` needs an empty
  `case 2: break;` (info3_SpinDecorUpdate).
- Store-to-u8 after a table load: read into a local first, then store,
  then test (info3_MapCellFlag).
- Signed byte store into the u8 layer field: `*(s8 *)&obj->unkF = -4`.
- `info3_PlayerInitFromMode` needs the player fields at 0xC2/0xC4 and game-state field
  0x4A as struct fields (views in `include/info.h`), not scalar
  externs: the struct accesses keep their order against the table loads and
  the object stores. `sp_AreaSpriteModels` read as an array element, and storing
  `unk3C` before `unk24`, give the original load placement.
- `info3_PlayerIdleAnimStep`: writing the column switch with one assignment per case
  (not shared case labels) gives the column the first callee-saved
  register, as in the original.
- `info3_SetModeDirAnim` takes the direction as `u16`; with `s32` GCC shares one
  masked copy among all four inner switches.
- `info3_UpdateDirAnim`: a separate `id` local in each branch keeps the object
  pointer out of `a0`.
- `info3_PlayerTask` calls `memcpy` with a constant size. A declaration
  whose size parameter is `s32` differs from the builtin, so GCC emits the
  call instead of an inline copy.
- `info3_PlayerDispatchMode`: reading `unk2E` into a `u16` local and writing
  `(dir & 7) << 5` twice gives the two separate shifts.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `info3_ClampToBarriers` | Clamp the player's position at barriers enabled by progress flags. |
| `info3_AreaUpdate` | Apply the barriers, update the object and test five event regions. |
| `info3_PopulateIndexedSlots` | Spawn kind `0x45` actors in list order. Skip entries with field `0x10` equal to 4 or 5 when `g_EvMillionYearOldWish` is set. |
| `info3_SeparateOverlappingObjs` | Resolve player contact and adjust the draw priority of kind `0x45`. |
| `info3_CollectModelParts` | Build the area 3 part list from a fixed selector or visible columns. |
| `info3_PlayerAscendTransition` | Start the timed animation, play the cue and request the task transition. |
| `info3_PlayerDescendLanding` | Initialize the descent and restore draw priority and control after landing, or spawn a scripted effect. |
| `info3_PushOutOfCell` | Move the object outside an eight-pixel cell along the selected axis. |
| `info3_PatrolVertical` | Move vertically and reverse when Y leaves its range. |
| `info3_PatrolHorizontal` | Move horizontally and reverse when X leaves its range. |
| `info3_PatrolDiagY` | Move diagonally and reverse both velocities when Y leaves its range. |
| `info3_PatrolDiagX` | Move diagonally and reverse both velocities when X leaves its range. |
| `info3_MapResolveSlope` | Resolve a slope or edge at an unsigned map index, sampling again after a type 9 push. Proposed name: `info3_MapResolveSlope`. |
| `info3_EventFlagTrigger` | Set the animation and activate the event when its required flag is set. |
| `info3_EventSpriteUpdate` | Set up the event sprite and update its animation and visibility. |
| `info3_SpinDecorWaitC18C` | Like info3_SpinDecorUpdate, but first waits for progress flag g_EvUnbreakableWire to become 0xFF. |
| `info3_SpinDecorWaitC189` | Like info3_SpinDecorUpdate, but first waits for progress flag g_EvTheThiefsDoor to become 0xFF. |
| `info3_SortActorsByY` | Sort eligible actors by descending Y and place their children one layer above them. |
| `info3_MapTask` | Map task: 0 = read the map header and 40 KB of cell flags into 0x80124000, 1 = idle, 2 = advance, 3 = free. |
| `info3_NpcDialogueUpdate` | Run the subtype dialogue on contact and update visibility from the player selector. |
| `info3_WalkPlayerToTarget` | Move the player one unit per axis and restore control once both coordinates clamp to their targets. |
| `info3_ObjTask` | Object task (same as info2 func_800EDAC8, update info3_NpcDialogueUpdate). |
| `info3_CharInitFromSubtype` | Load subtype attributes and start the selected animation. |
| `info3_CheckPlayerContacts` | Load the player bounds and process active contacts from the collision queue. |
| `info3_Interaction95Wait200` | Consume interaction 0x95, open the dialogue, then restore control 200 frames after it finishes. |
| `info3_AreaStepDispatch` | Select the menu update, including the timed event that locks player control. |
| `info3_PlayerTimedTransition` | Update the timed object sequence and request the task transition. |
| `info3_PlayerInitFromMode` | Probably player setup: reset the state block at `g_PlayerWork`, pick variant and facing from progress flags and set the default animation. |
| `info3_PlayerIdleAnimStep` | Pick a facing column from `unk2E & 7`, then start idle animation `0x5A` (randomly), `0x5B` or `0x5C` by `g_PlayerInteractHit` and advance it. |
| `info3_SetModeDirAnim` | Set the animation for a mode (0 to 2; others like 0) and direction, then start it. |
| `info3_UpdateDirAnim` | Set the state-block animation id from `unk2E` (plus 0x10 while the `sp_BtnConfirm` button is held) and start the matching animation when it changed. |
| `info3_PlayerApplyEvent` | Reset movement and face the current direction, then, while `g_ItemUseActive` is set, run the action for event `g_ActiveItemId` (flag updates, the descent in state 4, or the timed sequence). |
| `info3_PlayerDispatchMode` | Player mode dispatcher by `unk5`: idle animation, timed pose, timed walk, stand facing, the two scripted sequences, set `unk1`. |
| `info3_PlayerRectTriggerCheck` | Update player facing and movement, then record the one-based index of the first rectangle in `info3_contactRects` containing the player during contact. |
| `info3_PlayerTask` | Player task: save the pad state, apply the fallback preset for variants 1 and 2, reset an out-of-range `g_PlayerControlMode`, run the state, publish the camera target and restore the pad state. Proposed name: `info3_PlayerTask`. |
| `info3_SelectCueOrSubstate` | Spawn the dialogue object for event `unkBA`, choosing the text from progress flags; some texts also set substate 2 with a cue in `unkAC`, or substate 4 or 5. Returns 1 for a known event. |
| `info3_TalkSequence` | Talk sequence: take player control, start the facing animation, spawn the dialogue, wait for it to close, play the follow-up cue or event, then restore control and facing. Proposed name: `info3_TalkSequence`. |
| `info3_PlatformTask` | Moving platform task: animate or follow the path selected by `unkB8` until map contact starts the talk sequence; bright only for the selected character. Proposed name: `info3_PlatformTask`. |
| `info3_PadMove` | Controller-driven movement like info `func_800E8384`, plus two position triggers for cue `0x91` once `g_EvMillionYearOldWish` is set. |
| `info3_DrawRotatedPortraitParts` | Project rotated sprite parts via GTE, refresh VRAM portrait if needed, and emit POLY_FT4 primitives. |
| `info3_DrawSpriteParts` | Project sprite parts via GTE and emit clipped POLY_FT4 primitives into the ordering table. |

The scalar store through offset 0x8C in `info3_CharInitFromSubtype` keeps GCC from moving it past the subsequent event-flag read.

## Menu event selection

`info3_AreaTask` calls `info3_AreaStepDispatch` while the task is active.
When `unk5` is zero, the dispatcher uses the first applicable
condition below and clears `unk6`. `info3_PickNextSubstate` uses the same
selection order.

| Condition | Next `unk5` |
|---|---|
| The signed 16-bit result of `info3_SelectTriggerTarget` is nonzero | 3 |
| `g_EvWhatsUnderForest != 0xFF` | 2 |
| `g_EvTheThiefsDoor == 1` | 1 |

Step 2 uses the same helper as `info3_RestorePlayerControl`. It waits for
`g_GameState.unk2` to become nonzero, sets the interaction flags,
plays cue `0x4F`, and starts a 200-update countdown. When the
decremented count reaches zero or below, it clears the flags,
returns the player to state 1, and resets both task substates.

## Area bounds and contact pass

`info3_CheckPlayerContacts` uses the same update gates and object queue as
[`func_800ECEEC` in info2](overlay_info2.md#area-bounds-and-contact-pass).
It reads the bounds from `info3_areaBounds[g_PlayerAnim[1]]` before testing
whether to scan. During the scan it passes the player and each active
object of kind `0x44`, `0x45`, or `0x4C` to `info3_SeparateOverlappingObjs`.

`info3_SeparateOverlappingObjs` resolves overlap and selects a facing object as in
[`func_800ECC88` in info2](overlay_info2.md#area-bounds-and-contact-pass).
On vertical contact with kind `0x45`, it also sets the object's
draw priority to −12 for a nonpositive Y offset and −3 for a positive one.
