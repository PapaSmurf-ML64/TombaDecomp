# Overlay `x16`

Area overlay. Its own code is in `src/overlays/x16/x16.c` and `src/overlays/x16/x16_event.c`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `x16_AreaExits` | Dispatch exits for six areas and run a timed camera movement on the first crossing in areas 1 and 4. Proposed name: `x16_AreaExits`. |
| `x16_SetUpSubtypeAnimDraw` | Initialize the subtype animation and update camera-relative coordinates. Subtype 2 waits for g_EvSlot61 to reach 0xFF. |
| `x16_PlayerOverlaps` | Check whether the player overlaps the object. Proposed name: `x16_PlayerOverlaps`. |
| `x16_RunTimedTransActivateTwo` | Run a timed transition and activate two linked objects. |
| `x16_StartStage14Area2` | Handle contact and start the transition to stage 14, area 2. |
| `x16_AnimLinkedPartsDispatchMain` | Initialize the linked parts, update their positions and dispatch transitions. |
| `x16_Nop` | Return immediately. |
| `x16_SetPlayerModeAdjustPlayer` | Set the player mode or adjust the player coordinate by one. |
| `x16_ObjClose` | Set the object's state to 3. |
| `x16_AdvanceUpdateReleaseObjState` | Advance, update or release the object. |
| `x16_SpawnList1` | Spawn objects from the first list when `g_EvWeNeedPower` equals 255. Proposed name: `x16_SpawnList1`. |
| `x16_Nop2` | Return immediately. |
| `x16_ObjClose2` | Set the object's state to 3. |
| `x16_InitObjAdvanceStateRelease` | Initialize, advance or release the object. |
| `x16_SpawnList2` | Spawn objects from the second list. Proposed name: `x16_SpawnList2`. |
| `x16_Nop3` | Return immediately. |
| `x16_ObjClose3` | Set the object's state to 3. |
| `x16_InitObjAdvanceStateRelease2` | Initialize, advance or release the object. |
| `x16_AdvanceObjsStateClearSubstates` | Advance state and clear both substates. |
| `x16_StartPlayerHelperWaitTimed` | Lock the player, spawn a helper and optionally wait 200 ticks before release. |
| `x16_LockPlayerTimedEventRestore` | Lock the player for the timed event, then restore the player state. |
| `x16_AdvanceEventPlayerInRange` | Advance the event when the player is in range and a trigger is active. |
| `x16_CheckPlayerRangeRunEvent` | Dispatch the range-gated event substates. |
| `x16_ObjClose4` | Set the object's state to 3. |
| `x16_AdvanceRangeGatedEventSubstates` | Initialize and dispatch the range-gated event, then release its object. |
| `x16_StartContactAnimWaitHelper` | Start the contact animation and restore the player state. |
| `x16_LimitPlayerValueActivateObjs` | Limit the player value and activate the object's substate when triggered. |
| `x16_CheckTriggerRunSubstate` | Check the trigger or run the active substate. |
| `x16_LoadSubtypeCollBoxModel` | Load the subtype collision box, model, and animation, then advance the state. |
| `x16_InitContactObjDispatchStep` | Initialize, activate or release the contact object. |
| `x16_StartDirAnimIdxChanges` | Start the directional animation when its index changes. |
| `x16_SelectContactDialogRestoreIdle` | Select the contact dialogue, play the optional cue, then restore the saved facing and idle animation. |
| `x16_RunThreeDialogHelpersIn` | Run three dialogue helpers, change direction between them and restore the idle animation. |
| `x16_ConsumeEventFlagRespondObj` | Consume the event flag or respond to the object contact flag. |
| `x16_CheckEventContactFlagsRun` | Dispatch the progress-filtered contact substates. |
| `x16_InitSubtypeCloseObjProg` | Initialize the subtype and close the object when its progress flag is set. |
| `x16_InitRunEventSubstatesAdvance` | Initialize, dispatch the event substates, advance, or release the object. |

All 37 functions match. Both files own their jump tables.
Refresh generated inputs with `python3 tools/sync_overlay_src.py x16`.

Probably: the event module begins at `x16_AdvanceObjsStateClearSubstates`, after the preceding
object's state dispatcher. The exact boundary is uncertain. Giving the event
module its own rodata lets GCC align `jtbl_80115244` relative to that section
without inserting four bytes before it.

| Routine | Jump tables |
|---|---|
| `x16_AreaExits` | `jtbl_801151F8`, `jtbl_80115218` |
| `x16_SetUpSubtypeAnimDraw` | `jtbl_80115230` |
| `x16_StartPlayerHelperWaitTimed` | `jtbl_80115244` |
| `x16_SelectContactDialogRestoreIdle` | `jtbl_80115284` |
| `x16_RunThreeDialogHelpersIn` | `jtbl_801152AC` |

## Range-gated event

`x16_AdvanceEventPlayerInRange` and the idle path of `x16_AdvanceRangeGatedEventSubstates` use the same
trigger check. It requires `g_EvSlot61 != 0xFF`, a player X from
130 through 169, and a player height of −61.

When `g_ItemUseActive` is set and `g_ActiveItemId == 0x3E`, the check
selects step 2. Otherwise, it requires bit `0x10` of
`g_PadHeld[0]` and pressed input `0x2000`. That path sets
`g_HudHidden` and selects step 1. Both successful paths clear
`unk6`.

The task runs `x16_LockPlayerTimedEventRestore` in step 2. Its first update puts the
player in state 5 and sets the interaction flags. Its next update
starts the cue and loads the 200-update timer. When the timer reaches
zero or below, it clears the flags, returns the player to state 1,
and resets the event to the trigger check.

## Progress-filtered contact task

In `x16_SelectContactDialogRestoreIdle`, step 2 advances when the decremented timer is nonzero. Both initial values (4 and 200) therefore advance on the first check. Scalar stores to the facing and timer fields keep GCC from moving the flag reads earlier.

`x16_InitRunEventSubstatesAdvance` initializes through `x16_InitSubtypeCloseObjProg`, which
loads the subtype's bounds, model, and animation before checking
`g_EvWeNeedPower`. If that byte is `0xFF`, the initializer selects
state 3 and the next update releases the object.

In state 1, the task calls `Obj_DispatchIfVisible` before dispatching
on `unk5`. The substate-zero check also runs through
`x16_ConsumeEventFlagRespondObj`. A nonzero `g_ItemUseActive` takes precedence over
local contact and is cleared whether or not it triggers a transition.
It selects substate 2 only when `g_ActiveItemId == 3` and
`g_InvBananaJuice == 0`. With `g_ItemUseActive` clear, a nonzero
`unk68` selects substate 1. Either transition clears `unk6`.

## Spawn lists

Both lists use 28-byte records and end when the first halfword is 255.
Bit 7 selects the allocation pool. With that bit clear, the child also
receives the extended record fields and a pointer to its parent. Failed
allocations skip the current record.

## Function boundaries

The 37 local routines use the sizes in `overlays/x16_syms.txt`.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x16`.
The table records where the former split interrupted each routine.

| Routine start | Former internal splits | Evidence |
|---|---|---|
| `x16_AreaExits` | `func_801155A8`, `func_80115608` | The first split continues the state handler. The final fragment restores the frame opened at `x16_AreaExits`. |
| `x16_AreaExits` | Dispatch exits for six areas and run a timed camera movement on the first crossing in areas 1 and 4. |
| `x16_SetUpSubtypeAnimDraw` | Initialize the subtype animation and update camera-relative coordinates. Subtype 2 waits for g_EvSlot61 to reach 0xFF. |
| `x16_PlayerOverlaps` | `func_801158DC` | The continuation reads the player coordinate through the pointer loaded by the first fragment. |
| `x16_AnimLinkedPartsDispatchMain` | `func_801160A0` | The continuation opens with the store in the preceding jump's delay slot and contains the shared return. |
| `x16_StartPlayerHelperWaitTimed` | `func_80116814` | The first fragment allocates the frame and saves the object pointer. The next saves the return address into that frame. |
| `x16_StartContactAnimWaitHelper` | `func_80116FFC`, `func_8011700C` | The splits interrupt the animation pointer load and then place the pointer store in the delay slot of the preceding call. |
| `x16_SelectContactDialogRestoreIdle` | `func_8011767C`, `func_80117790` | The first split separates a timer decrement from its store. The final split interrupts restoration of the original frame. |
| `x16_RunThreeDialogHelpersIn` | `func_801178B8` | The continuation begins with the animation pointer store in the preceding call's delay slot and restores the original frame at return. |
| `x16_StartStage14Area2` | `func_80115C70`, `func_80115D0C` | The first split lands in a jump delay slot. Jumps from both earlier fragments reach the shared return in the last fragment. |
| `x16_CheckPlayerRangeRunEvent` | `func_80116C78` | The substate comparison branches into the continuation, which restores the original frame. |
| `x16_InitContactObjDispatchStep` | `func_801172E8`, `func_80117390` | Branches out of the first fragment reach the middle fragment. The final fragment returns using the opening frame. |
| `x16_StartDirAnimIdxChanges` | `func_801173FC` | The continuation uses the subtype loaded immediately before the split and restores the frame. |
| `x16_CheckEventContactFlagsRun` | `func_80117C4C`, `func_80117C60` | Both splits interrupt progress flag checks. The last fragment finishes the routine and restores the return address. |
