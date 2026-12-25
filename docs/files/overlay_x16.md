# Overlay `x16`

Area overlay. Its own code is in `src/overlays/x16/x16.c` and `src/overlays/x16/x16_event.c`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_801152D8` | Dispatch exits for six areas and run a timed camera movement on the first crossing in areas 1 and 4. Proposed name: `x16_AreaExits`. |
| `func_80115620` | Initialize the subtype animation and update camera-relative coordinates. Subtype 2 waits for D_8009C16D to reach 0xFF. |
| `func_8011585C` | Check whether the player overlaps the object. Proposed name: `x16_PlayerOverlaps`. |
| `func_80115970` | Run a timed transition and activate two linked objects. |
| `func_80115B00` | Handle contact and start the transition to stage 14, area 2. |
| `func_80115DB0` | Initialize the linked parts, update their positions and dispatch transitions. |
| `func_801161A8` | Return immediately. |
| `func_801161B0` | Set the player mode or adjust the player coordinate by one. |
| `func_80116240` | Set the object's state to 3. |
| `func_8011624C` | Advance, update or release the object. |
| `func_801162D8` | Spawn objects from the first list when `D_8009C155` equals 255. Proposed name: `x16_SpawnList1`. |
| `func_801164CC` | Return immediately. |
| `func_801164D4` | Set the object's state to 3. |
| `func_801164E0` | Initialize, advance or release the object. |
| `func_80116578` | Spawn objects from the second list. Proposed name: `x16_SpawnList2`. |
| `func_80116744` | Return immediately. |
| `func_8011674C` | Set the object's state to 3. |
| `func_80116758` | Initialize, advance or release the object. |
| `func_801167F0` | Advance state and clear both substates. |
| `func_80116808` | Lock the player, spawn a helper and optionally wait 200 ticks before release. |
| `func_801169CC` | Lock the player for the timed event, then restore the player state. |
| `func_80116B00` | Advance the event when the player is in range and a trigger is active. |
| `func_80116BC0` | Dispatch the range-gated event substates. |
| `func_80116CE8` | Set the object's state to 3. |
| `func_80116CF4` | Initialize and dispatch the range-gated event, then release its object. |
| `func_80116E90` | Start the contact animation and restore the player state. |
| `func_80117084` | Limit the player value and activate the object's substate when triggered. |
| `func_801170D0` | Check the trigger or run the active substate. |
| `func_80117154` | Load the subtype collision box, model, and animation, then advance the state. |
| `func_801172B0` | Initialize, activate or release the contact object. |
| `func_801173C4` | Start the directional animation when its index changes. |
| `func_8011744C` | Select the contact dialogue, play the optional cue, then restore the saved facing and idle animation. |
| `func_801177A8` | Run three dialogue helpers, change direction between them and restore the idle animation. |
| `func_80117B74` | Consume the event flag or respond to the object contact flag. |
| `func_80117BE8` | Dispatch the progress-filtered contact substates. |
| `func_80117CC4` | Initialize the subtype and close the object when its progress flag is set. |
| `func_80117E38` | Initialize, dispatch the event substates, advance, or release the object. |

All 37 functions match. Both files own their jump tables.
Refresh generated inputs with `python3 tools/sync_overlay_src.py x16`.

Probably: the event module begins at `func_801167F0`, after the preceding
object's state dispatcher. The exact boundary is uncertain. Giving the event
module its own rodata lets GCC align `jtbl_80115244` relative to that section
without inserting four bytes before it.

| Routine | Jump tables |
|---|---|
| `func_801152D8` | `jtbl_801151F8`, `jtbl_80115218` |
| `func_80115620` | `jtbl_80115230` |
| `func_80116808` | `jtbl_80115244` |
| `func_8011744C` | `jtbl_80115284` |
| `func_801177A8` | `jtbl_801152AC` |

## Range-gated event

`func_80116B00` and the idle path of `func_80116CF4` use the same
trigger check. It requires `D_8009C16D != 0xFF`, a player X from
130 through 169, and a player height of −61.

When `D_8009BCA8` is set and `D_8009BCA9 == 0x3E`, the check
selects step 2. Otherwise, it requires bit `0x10` of
`g_PadHeld[0]` and pressed input `0x2000`. That path sets
`D_8009BCA6` and selects step 1. Both successful paths clear
`unk6`.

The task runs `func_801169CC` in step 2. Its first update puts the
player in state 5 and sets the interaction flags. Its next update
starts the cue and loads the 200-update timer. When the timer reaches
zero or below, it clears the flags, returns the player to state 1,
and resets the event to the trigger check.

## Progress-filtered contact task

In `func_8011744C`, step 2 advances when the decremented timer is nonzero. Both initial values (4 and 200) therefore advance on the first check. Scalar stores to the facing and timer fields keep GCC from moving the flag reads earlier.

`func_80117E38` initializes through `func_80117CC4`, which
loads the subtype's bounds, model, and animation before checking
`D_8009C155`. If that byte is `0xFF`, the initializer selects
state 3 and the next update releases the object.

In state 1, the task calls `Obj_DispatchIfVisible` before dispatching
on `unk5`. The substate-zero check also runs through
`func_80117B74`. A nonzero `D_8009BCA8` takes precedence over
local contact and is cleared whether or not it triggers a transition.
It selects substate 2 only when `D_8009BCA9 == 3` and
`D_8009C497 == 0`. With `D_8009BCA8` clear, a nonzero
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
| `func_801152D8` | `func_801155A8`, `func_80115608` | The first split continues the state handler. The final fragment restores the frame opened at `func_801152D8`. |
| `func_801152D8` | Dispatch exits for six areas and run a timed camera movement on the first crossing in areas 1 and 4. |
| `func_80115620` | Initialize the subtype animation and update camera-relative coordinates. Subtype 2 waits for D_8009C16D to reach 0xFF. |
| `func_8011585C` | `func_801158DC` | The continuation reads the player coordinate through the pointer loaded by the first fragment. |
| `func_80115DB0` | `func_801160A0` | The continuation opens with the store in the preceding jump's delay slot and contains the shared return. |
| `func_80116808` | `func_80116814` | The first fragment allocates the frame and saves the object pointer. The next saves the return address into that frame. |
| `func_80116E90` | `func_80116FFC`, `func_8011700C` | The splits interrupt the animation pointer load and then place the pointer store in the delay slot of the preceding call. |
| `func_8011744C` | `func_8011767C`, `func_80117790` | The first split separates a timer decrement from its store. The final split interrupts restoration of the original frame. |
| `func_801177A8` | `func_801178B8` | The continuation begins with the animation pointer store in the preceding call's delay slot and restores the original frame at return. |
| `func_80115B00` | `func_80115C70`, `func_80115D0C` | The first split lands in a jump delay slot. Jumps from both earlier fragments reach the shared return in the last fragment. |
| `func_80116BC0` | `func_80116C78` | The substate comparison branches into the continuation, which restores the original frame. |
| `func_801172B0` | `func_801172E8`, `func_80117390` | Branches out of the first fragment reach the middle fragment. The final fragment returns using the opening frame. |
| `func_801173C4` | `func_801173FC` | The continuation uses the subtype loaded immediately before the split and restores the frame. |
| `func_80117BE8` | `func_80117C4C`, `func_80117C60` | Both splits interrupt progress flag checks. The last fragment finishes the routine and restores the return address. |
