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
first state machine, info2_SetModeDirAnim). Further jump tables (jtbl_800E78F0,
jtbl_800E7988, ...) follow in the header rodata.

## Structures
Shared with other support overlays, see `include/obj.h`:
- `Obj`: actor. 0x00 active flags, 0x01 "done" flag set before
  ObjList3_Push, 0x03 sub-type (indexes animation-set tables), 0x04 state,
  0x05 sub-state, 0x06 sub-sub-state, 0x0F layer, 0x10/0x14/0x18 16.16
  position, 0x24 animation pointer, 0x2E animation base, 0x68 "on flagged
  map cell", 0x6B brightness, 0x90 parent, 0x94 child, 0xB6 character id,
  0xD2 current animation index.
- `SAnimSet` (12 bytes): first word is the animation table. Per-character
  tables: info2_npcAnimSetsA, info2_npcAnimSetsB, info2_npcAnimSetsC, info2_npcAnimSetsD, info2_npcAnimSetsE,
  info2_animSets.
- `SGameState` (g_GameState): 0x02, 0x07, 0x0A (pause/event lock),
  0x978 (= g_PlayerControlMode, mode byte; 3 = keep own y).
- `Obj` (g_Player): 0x01, 0x05, 0x06, 0xAC.

## Common templates
- Object task (`switch unk4`): 0 init, 1 Obj_DispatchIfVisible + update, 2 advance,
  3 Actor_FreeEnemy (free). E.g. info2_CharTaskA, info2_CharTaskE, ...
- Menu task: 0 init + advance, 1 update, 2 set 3, 3 ObjPool10_Free.
- Animation setters: `unk24 = SET[unk3].anims[unk2E + n]; Anim_Step`.

## Functions (matched)
info2_SetObjAnimFromSet, info2_ChildSyncState, info2_MapCellFlag, info2_SetOwnAnim, info2_SetDirAnimIfChangedA,
info2_CharTaskA, info2_CharSetSelectHighlightA, info2_CharHighlightAndAnim, info2_AnimTickWrap, info2_CharTaskE,
info2_PushObjList3, info2_SetDirAnimB, info2_AnimSubStateB, info2_CharTaskF, info2_SetDirAnimRememberA,
info2_CharTaskG, info2_SetDirAnimRememberB, info2_AnimSubStateC, info2_CharTaskH, info2_SetDirAnimIfChangedB,
info2_CharTaskI, info2_CharSetSelectHighlightB, info2_WaitFlagStartAudio, info2_TaskCloseA, info2_AreaTaskA,
info2_RunThreeSpeakersSub1, info2_TaskCloseB, info2_AreaTaskB, info2_TaskCloseC, info2_AreaTaskC,
info2_PickProgressSubstate, info2_TaskCloseD, info2_ResetSubstateA, info2_ResetSubstateB, info2_ResetSubstateC,
info2_AnimWhileSub0, info2_TaskCloseE, info2_TaskCloseF, info2_AreaTaskG.

- info2_SpawnChild3A spawns a type-0x3A child at the parent position and one layer above it.
- info2_EventTimedPlayerMove moves the player during the event and restores control when its timer expires.
- info2_CharTaskSelectA and info2_CharTaskSelectB initialize, update the selection highlight, and release character objects.
- info2_CharInitPalette initializes character bounds, animation, and the mode-specific palette.

## Movement and dialogue

| Matched function | Behavior |
|---|---|
| `info2_PlayerRectTriggerCheck` | Update movement and animation. When contact is active, store the one-based index of the first area rectangle containing the player. |
| `info2_PadMove` | Move in the controller direction and consume contact or button input. Proposed name: `info2_PadMove`. |
| `info2_PushOutOfCell` | Push an object out of an eight-pixel cell along the selected axis. Proposed name: `info2_PushOutOfCell`. |
| `info2_MapResolveSlope` | Resolve a slope or edge within an eight-pixel cell. Type 9 pushes the object out and retries at the adjusted coordinates. |
| `info2_NpcInitFromProgress` | Pick the interaction animation and resume the saved progress step. |
| `info2_NpcDialogueUpdate` | Open the subtype's dialogue on contact, restore player control after it closes, and set brightness from the selector. |
| `info2_CharTaskB` | Initialize from `info2_objTypesC`, update through `info2_CharDrawActive`, then release. |
| `info2_CharMoveThreeStops` | Move types 13 and 14 between three stops and update the type 15 animation. |
| `info2_CharTaskC` | Initialize from `info2_objTypesD`, update through `info2_CharMoveThreeStops`, then release. |
| `info2_RunInteractionA` | Start the interaction and restore control immediately or after a timed event. |

## Bounded movement

All 20 functions below match. Each moves half a pixel per active axis
on each update. If `unk69` equals the direction plus one, the object
skips that movement. The handler then clears `unk69`.

Vertical and same-sign diagonal paths reverse when Y passes either limit.
Horizontal and opposite-sign diagonal paths use the X limits. Reversal
clamps both integer coordinates and negates each active velocity.

| Animation table | Vertical | Horizontal | Diagonal, same signs | Diagonal, opposite signs |
|---|---|---|---|---|
| `info2_npcAnimSetsB` | `info2_PatrolVertA` | `info2_PatrolHorizA` | `info2_PatrolDiagYA` | `info2_PatrolDiagXA` |
| `info2_npcAnimSetsC` | `info2_PatrolVertB` | `info2_PatrolHorizB` | `info2_PatrolDiagSameB` | `info2_PatrolDiagOppB` |
| `info2_npcAnimSetsD` | `info2_PatrolVertC` | `info2_PatrolHorizC` | `info2_PatrolDiagSameC` | `info2_PatrolDiagOppC` |
| `info2_npcAnimSetsE` | `info2_PatrolVertD` | `info2_PatrolHorizD` | `info2_PatrolDiagSameD` | `info2_PatrolDiagOppD` |
| `info2_animSets` | `info2_PatrolVertE` | `info2_PatrolHorizE` | `info2_PatrolDiagYE` | `info2_PatrolDiagXE` |

The animation index is the direction plus four. `info2_npcAnimSetsD` uses
the full index and the other tables use its signed low halfword.
`info2_npcAnimSetsB` and `info2_animSets` skip the animation restart when the
index matches `unkD2`. Both store the new index after restarting.
`info2_npcAnimSetsE` also stores the index but always restarts.

## Map screen task

`info2_MapLoad` reads two unsigned 16-bit dimensions from the resource
at `sp_MapViewHeader`, stores both dimensions and their quarter-size values
in `g_MapView`, and copies the next 16 KiB into `info2_mapCellFlags`.
The graphics resource at `sp_MapViewClut` supplies the palette bytes at
offset `0x14` and the image pointer at offset `0x220`. The routine
sets up two texture page IDs and loads the palette at VRAM
`(0x80, 0x1FE)`.

`info2_MapTask` loads those resources in state 0, clears the integer
view coordinates, and calls `info2_MapBuildGrid` before entering state 1.
The object field `unk1E` is initialized to `0x20C` for graph types 1
and 2 and to `0x8C` otherwise. State 1 calls the scroll update, sets
`unk1` to 1, and submits the object through `ObjList6_Push`.
State 2 advances to 3, which releases the object via `Pool214_Free`.

## Progress task

`info2_AreaTaskD` uses `unk4` for the task lifecycle. Its active state shares the
step dispatcher used by `info2_ProgressStepDispatch`. The dispatcher uses `unk5` for the
selected step and clears `unk6` when it selects a new one.

| Priority | Condition | Step | Counter change on selection |
|---|---|---|---|
| 1 | `g_Info2LayoutPhase == 1` | 2, `info2_AdvanceProgressC310` | None |
| 2 | `g_Info2SpeakerFlagA == 1` | 1, `info2_DialogueMoveUpRight` | Increment `g_Info2SpeakerFlagA` |
| 3 | `g_Info2VisitCount == 1` | 3, `info2_SceneStepC310Alt` | Increment `g_Info2VisitCount` |

Step 2 puts the player in state 4 and uses two 30-update waits. It increments
`g_Info2LayoutPhase` after each wait and once more on the following update, when it
returns the player to state 1 and clears the task's step and sub-state.

## Not matched
- All functions in `info2` are matched (100%).
- Look-alikes in the info and info3 overlays (same code apart from
  addresses, so their C is a starting point):
  - Matched from info3: `info2_SetModeDirAnim` (`info2_ChildSyncState`), `info2_PlayerIdleAnimStep`
    (`func_800E8560`, case 3 differs), `info2_UpdateDirAnim` (`func_800E8A20`),
    `info2_SetAnimAndActivate` (`info2_ChildSyncState` run only when the animation id
    changes), `info2_PlayerDispatchMode` (`func_800E9708`), `info2_PlayerTask`
    (`func_800E9ED0`) and `info2_CharUpdateD` (`func_800ECE6C`, two more empty
    cases).
  - Matched from info: `info2_PlayerInitFromMode` (a `func_800E79A4` variant),
    `info2_DrawRotatedPortraitParts` (`func_800E9484`, rotated GTE sprite emitter),
    `info2_DrawSpriteParts` (`func_800E9EB8`, clipped GTE sprite emitter), and
    `info2_MapMarker` (`func_800EA3A4`, the two-part map marker sprite).
  - `info2_MapCopyLayer` (matched, in `info2_800EBE5C.c`) and info
    `func_800EA7A8`: the map texture layer copy.
  - `info2_MapResolveSlope` and info `func_800EBAA8`: only register allocation
    differs.

## Matching notes
- Neighbouring game-state/player globals must be struct fields
  (SGameState/Obj); g_PlayerControlMode is SGameState.unk978. With a separate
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
| `info2_AreaTrigger1` | Object sub-state machine: 0 = wait for the game-state flag, 1 = track the player's height (Event_TryStart) and run the per-type handler, 2 = done. |
| `info2_AreaTrigger2` | Like info2_AreaTrigger4 with different player x/y trigger windows. |
| `info2_AreaTrigger3` | Run the event when the player enters one of the three trigger windows. |
| `info2_AreaTrigger4` | Like info2_AreaTrigger1, but the player-height triggers also need the player x inside a window. |
| `info2_InitObjFromTypeTable` | Probably an object init step: copies per-type attributes (unk1E, a scratchpad table entry, animation 0x20 of its set) and advances state. |
| `info2_DirFromPad` | Probably sets the 8-way direction code in unk2E from pad input (keeps bits 0-2 as the previous facing) while unkAC < 2. Proposed name: `info2_DirFromPad`. |
| `info2_MapLoad` | Map screen setup: reads the map header (width, height) and 16 KB of cell flags from the loaded file, then sets up texture pages and the CLUT. Proposed name: `info2_MapLoad`. |
| `info2_SortActorsByY` | Sort eligible actors by descending Y and place their children one layer above them. |
| `info2_MapBuildGrid` | Build the 12-by-10 grid of map indices for the current scroll position. Proposed name: `info2_MapBuildGrid`. |
| `info2_MapScroll` | Update the scroll offsets, upload both map textures and select brightness from the player selector. Proposed name: `info2_MapScroll`. |
| `info2_MapTask` | Map screen task: 0 = load the map (info2_MapLoad) and init the view, 1 = scroll/update and draw, 2 = advance, 3 = free. Proposed name: `info2_MapTask`. |
| `info2_PopulateAreaActorsE` | Choose the stage variant and populate the actor and prop lists. |
| `info2_TwoSpeakerDialogue` | Alternate two speakers through five messages and restore control. Proposed name: `info2_TwoSpeakerDialogue`. |
| `info2_RunDialogue` | Run the dialogue, advance progress counters, and restore player control. Proposed name: `info2_RunDialogue`. |
| `info2_ChildFollowParent` | Initialize the subtype-zero child and follow its parent while active. |
| `info2_AreaNpcSelect` | Select dialogue by area and player position, then run the NPC update. |
| `info2_AreaTrigger0` | Dispatch the next update and test the three player trigger windows. |
| `info2_NpcProgressTrigger` | Start the animation and process the object’s progress trigger. |
| `info2_NpcCheckSelector` | Object update: animate, run sub-state 0 (info2_NpcProgressTrigger) or 2 (switch to the type's animation once), then show it (unk6B = 0x80) only when it matches the player's current selector g_PlayerBrightness. |
| `info2_ObjTask` | Object task: 0 = init (collision box 4/8/8/32, animation from the global table via info2_npcAnimIds), 1 = animate + update (info2_NpcDialogueUpdate), 2 = advance, 3 = free. Proposed name: `info2_ObjTask`. |
| `info2_AnimSubState` | Animation sub-state: on entry switch to animation unk2E of set unk3 if it changed, then keep animating. Proposed name: `info2_AnimSubState`. |
| `info2_Nop1` | Return immediately. |
| `info2_Nop2` | Return immediately. |
| `info2_SelectVariantInteraction` | Choose a message or set progress flags for the variant, then report whether to continue the interaction. |
| `info2_TalkFaceAndRestoreA` | Face the player, process follow-up messages and restore the saved direction. |
| `info2_CharInitTableFDD7C` | Object init from box/type table info2_objBoxesA; hidden while unkB6 is set. |
| `info2_CharInitTableFDDC4` | Object init from type table info2_objTypesB: animation by unkB4; hidden (unk6B = 0) when unkB6 is set. |
| `info2_CharInitTableFDDD0` | Object init from type table info2_objTypesC: animation by unkB4; hidden (unk6B = 0) when unkB6 is set. |
| `info2_CharInitTableFDE04` | Object init from type table info2_objTypesD (see info2_CharInitTableFDDC4). |
| `info2_CharInitTableFDE34` | Object init from type table info2_objTypesE (see info2_CharInitTableFDDC4); a non-zero unkC sets unkD to 0x80. |
| `info2_CharTaskD` | Object task: 0 = init (info2_CharInitTableFDE34), 1 = visibility by selector, animate and draw twice, 2 = advance, 3 = free (Actor_FreeEffect). |
| `info2_CharInitByMode` | Initialize the object from info2_objBoxesE and select its animation and brightness by mode. In mode 1, a progress flag can move the object to state 3. |
| `info2_CharInitTableFDE70` | Object init: type attributes from the info2_propDefaultTpage entry, animation by the low 7 bits of unkC; bit 7 of unkC skips straight to state 3. |
| `info2_CharTaskDraw` | Object task: 0 = init (inlined info2_CharInitTableFDE70), 1 = draw, 2 = advance, 3 = free (Actor_FreeEffect). |
| `info2_SpawnHelperC311` | Spawns the helper object (kind 2/4 the first time, counted in C311; kind 2/5 afterwards, or always once C15B is set). |
| `info2_Nop3` | Return immediately. |
| `info2_Nop4` | Return immediately. |
| `info2_CharInitTableFDEB8` | Object init from box/type table info2_objBoxesF: collision box, attributes and animation (by unkB4); brightness 0x7F. |
| `info2_SpawnParentHelperC312` | Probably spawns a helper object at this object's position (kind 2/2 if C14A is set, kind 2/0 unless C149 is set, in which case it only bumps C312 and returns 0). Stores the spawned object as the parent link. |
| `info2_SelectEvent9Or10Helper` | Select the event helper or set the progress flag for events 9 and 10. |
| `info2_TalkFaceAndRestoreB` | Face the player and restore the saved direction after the helper finishes. |
| `info2_CharInitTableFDEF4` | Object init from box/type table info2_objBoxesG; animation by unk2E, started at frame 0. |
| `info2_SpawnHelperC16D` | Spawns the helper object; its kind depends on progress flags C16D-C16F. |
| `info2_SpawnEffectOrAdvance` | Select a group 3 helper line from progress flags or update progress without spawning a helper. Line 3 can also set `unk6` to 2. |
| `info2_Nop5` | Return immediately. |
| `info2_Nop6` | Return immediately. |
| `info2_CharInitTableFDF64` | Object init from box/type table info2_objBoxesH: collision box, attributes and animation (by unkB4); brightness 0x7F. |
| `info2_CharInitTableFDFA0` | Object init from box/type table info2_objBoxesI: collision box, attributes and animation (by unkB4); brightness 0x7F. |
| `info2_CharTaskPadCycle` | Object task: 0 = init, 1 = animate (the pad button 0x1000 cycles through 8 animation variants), 2 = advance, 3 = free. |
| `info2_AnimSubStateD` | Animation sub-state like info2_AnimSubState, using animation sets info2_animSets. |
| `info2_Nop7` | Return immediately. |
| `info2_Nop8` | Return immediately. |
| `info2_TalkFaceAndRestoreD` | Face the player, run the selected interaction and restore control after its last step. |
| `info2_PopulateAreaActorsA` | Spawn actors and props for the selected area, adjust individual slots for progress and optionally add an actor in slot 20. |
| `info2_CharInitTableFE054` | Object init from type table info2_objTypesJ (see info2_CharInitTableFDDC4). |
| `info2_Nop9` | Return immediately. |
| `info2_Nop10` | Return immediately. |
| `info2_PopulateAreaActorsC` | Populate actors and props, shifting slot 1 offscreen when g_EvCivilizationMachine is zero. |
| `info2_PopulateAreaActorsD` | Filter actor variants by progress, apply relative bounds and select a prop list. |
| `info2_DialogueMoveUpRight` | Alternate five lines, advance the progress counter and move both speakers diagonally for 200 updates. |
| `info2_WalkOntoMovingObj` | Use the trigger index to select a route and stop, move the player on and off, and request the next stop. |
| `info2_PopulateAreaActorsF` | Spawn actors and props, filtering slots 5, 7, 8 and 9 by progress. |
| `info2_AdvanceProgressC310` | Timed progress step. See Progress task above. |
| `info2_ProgressStepDispatch` | Sub-state dispatcher: 0 = pick the next step from progress flags (same as info2_PickProgressSubstate), 1-3 = run that step. |
| `info2_AreaTaskD` | Initialize the progress task, run the same sub-state dispatcher as info2_ProgressStepDispatch, advance to closing state, or free the task. |
| `info2_CheckSevenTriggerPoints` | Checks the player position against 7 small trigger points (sub-state 3, remembering the index in unk24) and four fixed areas (sub-states 8-11). |
| `info2_DialogueTwoSpeakersA` | Start the two-speaker conversation at line 4, 11, 13 or 18 according to progress. Line 14 uses the first speaker’s position for the second speaker. |
| `info2_DialogueItemExchange` | Choose a conversation and exchange 5, 10 or 15 units of item 0x37 according to progress and inventory. |
| `info2_DialogueWalkLeft` | Run the first dialogue or, when both flags equal 1, move the speaker around the player before moving both left. |
| `info2_DialogueTwoSpeakersB` | Alternate lines 19 through 27 between two speakers. When `g_Info2TwoSpeakerSeen` is set, start at line 26. |
| `info2_RunHelperInteraction` | Start an interaction with the speaker, wait for the helper to finish and restore player control. |
| `info2_PopulateAreaActorsB` | Spawn actors from `info2_spawnListB` at their listed indices. `g_Info2DialogueFlagC` disables the task and `g_FlagGotPipe` skips slot 1. |
| `info2_DialogueThreeSpeakers` | Handle contact with three speakers. When both progress flags are set, move the first speaker with the player after a 60-update delay. |
| `info2_ScriptedWalkUp84` | Move the player up for 84 frames. The first walk sets the progress flag halfway through and again at the end. |
| `info2_PopulateIndexedSlots` | Allocate actors from the spawn list and register each successful allocation at its original index. |
| `info2_ScriptedWalkA` | Scripted player walk: 0 = lock the game, place the player at (0x74, 0x15A) and start an 84-frame timer; 1 = move the player down one pixel per frame, then unlock and reset. Proposed name: `info2_ScriptedWalkA`. |
| `info2_ScriptedWalkB` | Scripted player walk (cf. info2_ScriptedWalkA): start at (0x12E, 0x197) and walk up (and left every other frame down to x 0x120) for 145 frames. Proposed name: `info2_ScriptedWalkB`. |
| `info2_PickNextSubstate` | Picks the next sub-state (unk5) from the selector, progress flags and the current stage/area. |
| `info2_AreaTaskF` | Object task: 0 = init (info2_PopulateIndexedSlots), 1 = animate while sub-state is 0, 2 = close, 3 = free (ObjPool10_Free). |
| `info2_TwoMsgFadeScene` | Run two messages, fade down and move the final actor before returning control. |
| `info2_SeparateOverlappingObjs` | Resolve player contact and record the object when facing it. |
| `info2_CheckPlayerContacts` | Refresh area bounds and check the player against qualifying active objects. Proposed name: `info2_CheckPlayerContacts`. |
| `info2_PlayerAscendTransition` | Advance the timed scene and request the task transition. |
| `info2_PlayerDescendLanding` | Initialize the descent and restore draw priority and control after landing, or spawn a scripted effect. |
| `info2_DrawRotatedPortraitParts` | Project rotated sprite parts via GTE, refresh VRAM portrait if needed, and emit POLY_FT4 primitives. |
| `info2_DrawSpriteParts` | Project sprite parts via GTE and emit clipped POLY_FT4 primitives into the ordering table. |

## Area bounds and contact pass

`info2_CheckPlayerContacts` runs when `sp_ContactFlag` is zero. It uses
`g_PlayerAnim[1]` to select four halfwords from `info2_areaBounds`,
then copies them to `g_PlayerBoxHalfW`, `g_PlayerBoxW`, `g_PlayerBoxHalfH`,
and `g_PlayerBoxH` before checking whether to scan for contacts.

The contact pass requires `g_EventLocked == 0`, a player state
(`unk0`) from 1 through 3, and nonzero `g_GameplayActive`. It clears
`g_PlayerHitFlag` and visits the object pointers starting at
`sp_ObjList2`, with the count from `sp_ObjList2Count` copied into
`sp_ScanCount` and decremented as it scans. Only objects with bit 0
of `unk0` set and kind `0x2D`, `0x2E`, or `0x30` are passed
to `info2_SeparateOverlappingObjs` with the player object.

`info2_SeparateOverlappingObjs` separates the player from an overlapping object on
the axis with less penetration. A tie uses Y. Objects with `unk9C == 1`
extend the vertical test by eight pixels on each side and always
resolve along X. A player facing an eligible object while `unkAC == 1`
records it in `unk90` and ends the scan.
