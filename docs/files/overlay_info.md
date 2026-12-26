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
starts after `info_PlayerTask`, at or before `info_MapCopyLayer`, and the third
after `info_MapCopyLayer`, at or before `info_MapResolveSlope`.

## Header
`0x800E7388`: id word followed by `jtbl_800E738C` (switch table of the first
state machine). More jump tables (jtbl_800E73C4, jtbl_800E74C4,
jtbl_800E752C, ...) follow.

## Structures
See overlay_info2.md and include/obj.h. Info-specific: animation sets
info_animSets / info_actorAnimSets indexed by unk3, animation index unk74 (also flags,
bit 0x80) and start frame unk76; map collision bytes at *info_mapCellFlags with
row width D_800A39D8.

## Functions
| func | status | notes |
|---|---|---|
| info_MapBuildGrid | matched | Build a 12-by-10 grid of map indices at the current scroll position. Proposed name: `info_MapBuildGrid`. |
| info_MapScroll | matched | Update scroll offsets, upload both map textures and select brightness. Proposed name: `info_MapScroll`. |
| info_SeparateOverlappingObjs | matched | Resolve player contact and skip flagged interactions with kind `0x25`. |
| info_PlayerAscendTransition | matched | Move upward through two timed stages and request the task transition. |
| info_PlayerDescendLanding | matched | Initialize movement, descend to the target Y and restore control, or spawn a scripted effect. |
| info_AreaEventUpdate | matched | Wait for the event, run position triggers and the subtype update, or finish. |
| info_StartStoredAnim | matched | start stored animation |
| info_NpcDialogueUpdate | matched | Open the dialogue on contact, wait for it to finish, and restore player control. |
| info_NpcTask | matched | Initialize and dispatch the timed interaction. |
| info_NpcProgressTrigger | matched | Start the animation and process the object’s progress trigger. |
| info_UpdateSpecialAnim | matched | Start the special animation in substate zero and advance active animations. |
| info_SpriteSubstateUpdate | matched | Set up the sprite and update its animation by substate. |
| info_PushOutOfCell | matched | Push the object outside its eight-pixel cell and report the adjusted coordinates. Proposed name: `info_PushOutOfCell`. |
| info_MapCellFlag | matched | map cell flag check. Proposed name: `info_MapCellFlag`. |
| info_ObjStartStoredAnim | matched | start stored animation |
| info_AnimTickWrap | matched | animate wrapper |
| info_AnimAndResolveSlope | matched | animate + info_MapResolveSlope |
| info_SubstateClearVelTimer | matched | timer sub-state |
| info_SubstateSpawnTextTimer | matched | spawn effect via Text_CreateWithArg |
| info_WaitParentClose | matched | wait for parent state 2, clear flags |
| info_ClearInView | matched | clear byte 1 |
| info_MoveUntilAxisLimit | matched | Move until crossing the X or Y limit selected by the direction. |
| info_ObjInitAndUpdate | matched | Load subtype attributes, start its animation and update the object. |
| info_FollowParentOnce | matched | follow parent |
| info_ObjDispatchSubtype | matched | Dispatch subtype setup, update and release. |
| info_SpawnChild19 | matched | spawn type 0x19 child. Proposed name: `info_SpawnChild19`. |
| info_SpawnChild19Sub3 | matched | spawn type 0x19 sub-type 3 |
| info_NpcCheckPlayerContact | matched | Set flags from player coordinates, update the child and record contact. |
| info_NpcInitFromProgress | matched | Initialize the interaction and resume the saved progress step. |
| info_PlayerInitFromMode | matched | Player setup, as info3 func_800E8358 (adds info_SpawnChild19 and the g_PlayerControlMode 3 or 4 placement). |
| info_PlayerIdleAnimStep | matched | Idle animation by g_PlayerInteractHit (same C as info3 func_800E8560). |
| info_SetModeDirAnim | matched | Animation for mode and direction (same C as info3 func_800E8758). |
| info_UpdateDirAnim | matched | State-block animation from unk2E (same C as info3 func_800E8A20). |
| info_PlayerRectTriggerCheck | matched | Player control by unk5, as info3 func_800E9990 without the map contact and the rectangle test. |
| info_PlayerDispatchMode | matched | Player mode dispatcher (same C as info3 func_800E9708). |
| info_PlayerTask | matched | Player task (same C as info3 func_800E9ED0). |
| info_MapMarker | matched | Two-part map marker sprite with brightness unk6B (info2 func_800EBA58 is the same code). Proposed name: `info_MapMarker`. |
| info_MapCopyLayer | matched | Copy one map texture layer into a buffer (info2 func_800EBE5C is the same code). Proposed name: `info_MapCopyLayer`. |
| info_ObjModeUpdate | matched | NPC task by unk5: animate, timed animation, walk, effect, wait for the dialogue, hide. |
| info_ObjProgressUpdate | matched | Carried item: follow the player's hands by facing and release on the scene or flag. |
| info_PlayerApplyEvent | matched | Reset movement and process the pending event. |
| info_SortActorsByY | matched | Sort eligible objects by descending Y and place their children one layer above them. |
| info_MapResolveSlope | matched | Resolve a slope or edge at a signed map index and retry after a type 9 push. Proposed name: `info_MapResolveSlope`. |
| info_DrawRotatedPortraitParts | matched | Project rotated sprite parts via GTE, refresh VRAM portrait if needed, and emit POLY_FT4 primitives. |
| info_DrawSpriteParts | matched | Project sprite parts via GTE and emit clipped POLY_FT4 primitives into the ordering table. |

## Progress interaction

`info_NpcInitFromProgress` starts the animation at `info_actorAnims[0]`, reads the
initial step from `g_InfoType25Disabled[unkC]` and dispatches active updates to
`info_NpcCheckPlayerContact`. Each update checks the player against the rectangle
indexed by `unkC` in `info_regions`. Disabled rectangles use the value
of `g_PlayerBrightness` instead.

At step 1, the object starts the animation at `info_actorDefaultAnim` and copies
byte 1 to its child. Contact sets the saved progress step to 2.
When `g_PlayerControlMode` is 3, the final flag update overrides the earlier
rectangle test. It checks whether `g_PlayerBrightness` differs from 1 and
the player's X coordinate exceeds 40.

## Contact dialogue task

`info_NpcTask` initializes the object and its animation in state 0.
In active state 1 it calls `Obj_DispatchIfVisible` before running the dialogue
handler. State 2 advances to state 3, which calls `Actor_FreeEnemy`.

`info_NpcDialogueUpdate` uses `unk6` for the dialogue sub-state and updates
`unk1` from `g_PlayerBrightness` on each call.

- Sub-state 0 consumes contact from `unk68`. It opens the text object
  when `g_PlayerHitFlag` is 2 and the low three bits of `g_PlayerDirFlags` also
  equal 2. It stores the text object in `unk90`, sets the interaction
  flags, and advances to sub-state 1. Contact that fails the mode check
  goes straight to sub-state 2.
- Sub-state 1 waits for the text object's `unk4` to reach at least 2,
  then increments that field and advances to cleanup.
- Sub-state 2 clears the interaction flags, restores the player state
  to 1, and resets the dialogue sub-state.

## Matching notes
- `info_PlayerApplyEvent` uses an empty outer case 2. Grouping events 3, 10, 16,
  18 and 155 with the default reproduces the comparison tree. Advancing a
  fresh pointer from `g_ItemUseActive` for each ID read keeps the saved flag
  address as the base for all three loads.
- The subtype 1 path in `info_ObjDispatchSubtype` uses the same parent-following
  behavior as `info_FollowParentOnce`.
- For `info_NpcInitFromProgress`, indexing the model and animation tables at zero
  keeps the animation argument setup after the model store.
- info_WaitParentClose needs an unused 16-byte local (frame 0x28).
- `if (p->unk1C == 0) a = 1; else a = p->unk1;` matched where the ternary
  and reversed if did not.
- info_PlayerInitFromMode: the first BCD8 read is a plain extern and the second a
  `g_GameState` field. That reloads the byte after the struct store, where
  two field reads share one address register.
- info_MapCopyLayer reads `g_MapViewCols` and `g_InfoTextDataPtr` as plain externs. The
  cell offset goes through `i`, shifted left by 2 and added as bytes; this
  sets the register allocation. The copy is 32 or 64 explicit word moves
  per row (a macro).
- info_ObjProgressUpdate: a pointer-cast store of z keeps the `g_PlayerControlMode` load
  after it.
- info_ObjModeUpdate: the shared update prefix (ObjList2_Push in scene 3, else
  Obj_DispatchIfVisible) is a macro; the mode 1/3/4 resets share one `goto` label.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `info_MapLoad` | Map screen setup (same as info2 func_800EBD48): map header, 16 KB of cell flags, texture pages and CLUT. Proposed name: `info_MapLoad`. |
| `info_MapTask` | Map screen task (same as info2 func_800ECB64). Proposed name: `info_MapTask`. |
| `info_SubstateAnimTimerA` | Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C) unless the target direction byte unk69 says to stop, track the map cell, and count down the timer. |
| `info_SubstateAnimTimerB` | Sub-state: move along direction unk2E (in 1/1024 turns, speed unk7C) unless the target direction byte unk69 says to stop, track the map cell, and count down the timer. (Identical to info_SubstateAnimTimerA.) |
| `info_ObjInitFromTable` | Object init from box/type table info_objBoxes with its first animation. |
| `info_CheckPlayerContacts` | Refresh area bounds and check the player against qualifying active objects. Proposed name: `info_CheckPlayerContacts`. |
| `info_PadMove` | Update controller-driven movement and consume the contact state. Proposed name: `info_PadMove`. |

## Area bounds and contact pass

`info_CheckPlayerContacts` uses the same update gates and object queue as
[`func_800ECEEC` in info2](overlay_info2.md#area-bounds-and-contact-pass).
It reads the four bounds from `info_areaBounds[g_PlayerAnim[1]]`. When the
scan runs, it tests the active bit in each object's `unk0` and calls
`info_SeparateOverlappingObjs` for kinds `0x19`, `0x25`, and `0x26`.

`info_SeparateOverlappingObjs` resolves overlap as in
[`func_800ECC88` in info2](overlay_info2.md#area-bounds-and-contact-pass).
For kind `0x25`, a nonzero `g_InfoType25Disabled[obj->unkC]` prevents selection
for interaction after the function separates the objects.

## Map cell contact

The three map-cell helpers preserve the existing contact byte when
bit 2 of `unk0` is set. Otherwise, they set `unk68` to 1 if the
selected cell has bit `0x80` and to 0 if it does not.

Each helper adds its coordinate biases before shifting X and Y
right by three. It multiplies the resulting row by
`g_MapView.w`, adds the column, and uses the signed low halfword
as the index.

| Helper | X bias | Y bias | Cell bytes |
|---|---|---|---|
| `info_MapCellFlag` (info) | `+0x80` | `-0x30` | `info_mapCellFlags` |
| `func_800ED440` (info2) | `+0x80` | `-0x30` | `D_800FDCB0` |
| `func_800EBAF8` (info3) | 0 | `+0x540` | `D_800EE044` |
