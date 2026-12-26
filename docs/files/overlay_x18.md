# Overlay `x18`

Area overlay. Its own code is in `src/overlays/x18/x18.c` and `x18_event.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `x18_AreaExits` | Run the current callback and select exits in areas 1 and 2 from player coordinates and progress. Proposed name: `x18_AreaExits`. |
| `x18_InArea1SelectEntry` | Resolve the second table offset in area 1. |
| `x18_SaveSpritesStartingPosSubtract` | Initialize a sprite and subtract camera offsets from its saved position each frame. |
| `x18_SpawnList1` | Spawn objects from a list of 28-byte records and assign the parent to type 0x32 objects. Proposed name: `x18_SpawnList1`. |
| `x18_Nop` | Return immediately. |
| `x18_UpdateStartingFrameRequestedAnim` | Change the animation and starting frame when the animation index changes. |
| `x18_RunSecondaryHandlerSubstateZero` | Run the secondary handler while the substate is zero. |
| `x18_LoadSubtypeCfgCloseObj` | Load subtype configuration and close the object if its progress flag is unset. |
| `x18_DispatchObjInitializationAnimState` | Dispatch initialization, animation, state advance and removal. |
| `x18_ObjClose` | Set the object's state to 3. |
| `x18_InitObjAdvanceStateRelease` | Initialize the object, advance its state or release it. |
| `x18_SpawnList2` | Spawn the second list of type-0x32 actors. Proposed name: `x18_SpawnList2`. |
| `x18_UpdateStartingFrameRequestedAnim2` | Change the animation using the second table. |
| `x18_InitTaskSetTwoProg` | Initialize the task and set two progress flags, advance its closing state, or free it. |
| `x18_SeqFourMsgsChangesFacing` | Sequence messages 6, 8, 9 and 7, wait for two animations and restore facing. |
| `x18_RunMsg5RestoreAnim` | Run message 5 and restore facing and animation during cleanup. |
| `x18_ChooseInteractProgFlagsOn` | Select an interaction from contact or a pending event. |
| `x18_InitSubtypeCollBoundsAnim` | Initialize subtype collision bounds, animation and layer. |
| `x18_ScrollSprite` | Initialize the sprite, then move it horizontally and wrap its position. Proposed name: `x18_ScrollSprite`. |
| `x18_RunObjInteractRestoreOrientation` | Start the interaction and its helper, wait for the helper to finish, then restore the original facing. |
| `x18_RunInteractFinishHelperTimer` | Run the interaction and finish it once the helper or timer completes. |
| `x18_RunInteractFinishHelperTimer2` | Run the interaction and choose the ending delay from the progress flag. |
| `x18_RotObjInRangeReset` | Advance the rotation phase when the object is in range. |
| `x18_UpdatePairedRotObjsSync` | Update the paired objects and synchronize their rotation phases. |
| `x18_InInteractHandlersVolatileTimer` | Select dialogue by variant, then restore player control and facing. |
| `x18_RunMsgs014Delay` | Run messages 0 and 14 with a delay after each. |
| `x18_RunMsgs23Wait` | Run messages 2 and 3, then wait before restoring the interaction. |
| `x18_ChooseDialog34Wait` | Select message 3 or 4 and run a timed event after message 4. |
| `x18_RunDialog12TriggerTimed` | Run message 12, trigger a timed event and restore facing and control. |
| `x18_PickMissingFlagMsg` | Record six event flags and choose a message for the first missing one. Proposed name: `x18_PickMissingFlagMsg`. |
| `x18_InitObjDispatchInteractSubstate` | Initialize the object and dispatch interactions by substate. |

All local routines now match. In state 99 of `x18_SeqFourMsgsChangesFacing`, the cleanup
reads the previous animation after clearing the interaction flags and
before clearing `sp_FadeLevel`. The scalar load in `x18RestoreAnimation`
keeps that order.

## Object lists

Both lists use `SpawnRecord`. In `x18_SpawnList1`, checking the sentinel
before assigning the flag pointer and the constant, then advancing the
index in a `for` loop, reproduces the register allocation with ordinary
C locals.

`x18_SpawnList1` reads the list at `x18_spawnList1` until the flags halfword
equals `0xFF`. Bit 7 selects type `0x1A` from `Actor_AllocProp`. The other
entries use type `0x32` from `Actor_AllocEnemy` and copy the animation fields
and parent pointer. The type `0x32` path checks `unkBA` outside the
allocation success test, so it can read through a null pointer if the
pool is exhausted. When `unkBA` is 1, the object goes to state 2 if
`g_EvSevenFriends` differs from 1 or the byte at offset `0x19F` from it is set.

`x18_SpawnList2` reads the list at `x18_spawnList2`. Both branches spawn
type 0x32. Bit 7 chooses the allocator. Entries with that bit clear
copy animation fields and link to the parent. Failed allocations skip
the entry.

## Interaction selection

`x18_ChooseInteractProgFlagsOn` prioritizes contact over pending events. On contact,
the progress flags select mode 1 through 7 or 9. Without contact,
the task consumes the pending event even when no mode changes.
Event 0x99 can select mode 8, while 8 and 0x66 through 0x6A can
select mode 10. Each mode change clears the substate.

## Dialogue completion

`x18_RunMsg5RestoreAnim` starts message 5 on contact and selects animation 4.
When the linked object reaches state 2 it requests release and moves
to cleanup. Substate 8 also enters cleanup on timer expiry. Cleanup
restores animation 1 and the original facing.


`x18_RunInteractFinishHelperTimer` and `x18_RunInteractFinishHelperTimer2` start on contact in substate 0.
Both save the current facing, use the low bit of the contact byte as
the temporary facing, and select animation 4. They store the dialogue
helper in `unk90` and animate while waiting for its state to reach 2.

- `x18_RunInteractFinishHelperTimer` opens message 10. On helper completion it sets the
  helper's state to 3, selects animation 1, and enters cleanup
  substate 9.
- `x18_RunInteractFinishHelperTimer2` opens message 11. On helper completion it sets the
  helper's state to 3 and selects animation 1. It enters substate 8
  with a timer of 4 updates, or 200 updates and a cue when
  `g_EvTakeTwoOfThese` is zero. Substate 8 enters cleanup when the
  decremented timer reaches zero or below.

Cleanup clears the interaction flags, restores the saved facing and
player state, and resets the object's contact and substates.

## Horizontal sprite wrap

`x18_ScrollSprite` selects sprite data from `x18_scrollAnims[unkC]` in
state 0. In state 1 it submits the sprite through `ObjList3_Push`
before checking `unk5`. Substate 0 copies four pairs of table
values into object offsets `0xB4` through `0xD0`, clearing the
third halfword of each group, then leaves movement to substate 1.

Each moving update adds `0xC000` to the 16.16 X coordinate. When
the integer half exceeds 480, it resets that half to −120 and
keeps the fractional half. State 2 is idle and state 3 releases
the object through `Actor_FreeEffect`.

## Switch tables

The first switch table, `jtbl_801151F8`, belongs to `x18.c`. The other
eight start at `jtbl_8011520C` and migrate with their routines in
`x18_event.c`. The separate file keeps the compiler's table alignment
relative to the start of the second group. Four labels inside these tables
come from shared area code and have explicit owners in `x18_syms.txt`.

## Function boundaries

There are 31 local routines. The return from `x18_RotObjInRangeReset` precedes
the independent entry `x18_UpdatePairedRotObjsSync`. The second file starts with
`x18_UpdateStartingFrameRequestedAnim`. See `overlays/x18_syms.txt` for explicit boundaries.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x18`.
The table records where the former split interrupted each routine.

| Routine start | Former internal splits | Evidence |
|---|---|---|
| `x18_InArea1SelectEntry` | `func_801158DC` | The area comparison and its delay slot belong to one routine with a shared return. |
| `x18_RotObjInRangeReset` | `func_80115C70`, `func_80115D0C` | The first split interrupts coordinate arithmetic. The second separates a flag load from its test. |
| `x18_RunMsgs014Delay` | `func_80116C78` | The split separates argument setup from the helper call. |
| `x18_RunMsgs23Wait` | `func_80116FFC`, `func_8011700C`, `func_801172E8` | The first two splits cross position-record setup. The last interrupts stack restoration. |
| `x18_ChooseDialog34Wait` | `func_80117390`, `func_801173FC` | The fragments continue interaction flag and table index setup, then return together. |
| `x18_SeqFourMsgsChangesFacing` | Sequence messages 6, 8, 9 and 7, wait for two animations and restore facing. |
| `x18_RunMsg5RestoreAnim` | `func_8011767C`, `func_80117790`, `func_801178B8` | The boundaries interrupt state dispatch, an unaligned load, and interaction cleanup. |
| `x18_InInteractHandlersVolatileTimer` | `func_801160A0` | The opening fragment branches past the split. The continuation restores its stack frame. |
| `x18_SpawnList2` | `func_80116814` | The opening fragment branches to a target in the continuation, which uses the saved object pointer and restores the frame. |
| `x18_SeqFourMsgsChangesFacing` | `func_80117C4C`, `func_80117C60` | The splits interrupt the animation table lookup and the branch that follows it. The last fragment contains the shared return. |
| `x18_ChooseInteractProgFlagsOn` | `func_80119404` | A progress check branches into the continuation, which contains the return. |
| `x18_InitObjDispatchInteractSubstate` | `func_80119798` | The opening task dispatch jumps to the common return in the continuation. |
