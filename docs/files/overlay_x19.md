# Overlay `x19`

The overlay loads at `0x800E7388`. Its common code is compiled through
`src/overlays/x19/x19_common.c`, which includes the
[shared area module](overlay_common.md). The overlay data segment
begins at `0x80113D98`.

The local code in `src/overlays/x19/x19.c` spans
`0x801151F8` through `0x80115353`, followed by the overlay's tail
data. Its single routine, `x19_AreaUpdate`, dispatches on object byte 5
and shares a single return across all states. Its C implementation matches.

## Main-executable dispatch

The [stage-driven coordinate update](main_8002B704.md#stage-driven-coordinate-update)
selects `Area_DispatchSlot6` for stage 19 when object byte 4 is 1 or 2.
The wrapper forwards the object to `x19_AreaUpdate` in the loaded
area overlay for area 1, calls `func_800E84BC` for areas 0 and 2,
and returns for other values.

## Object state dispatch

- State 0 advances to state 1 when `g_GameplayActive` is nonzero.
  Either way, it clears the halfword at offset 2 through the
  pointer stored at object offset `0x38`, then calls
  `Camera_ClampTrackedPos(obj)`.
- State 1 uses object byte 3 to select a handler from the
  function pointer table at `g_InfoObjHandlers` and passes it the object.
  After the handler returns, the routine checks the two
  conditions below in order.
- State 2 calls `Area_ApplyTransition(obj)`. Higher values return.

All halfword comparisons in the state 1 checks are signed.

| Condition | Call |
|---|---|
| `g_PlayerX` < 30 and `g_PlayerY` ≥ −59 | `Event_TryStart(obj, 1, 0)` |
| First condition fails, and scratchpad halfwords at `0x1F800172`, `0x1F80016A`, and `0x1F80016E` are respectively equal to 90, below 17, and at least −77 | `Event_TryStart(obj, 1, 1)` |

Both conditions request an event through `Event_TryStart`. When
the request succeeds, it sets object byte 3 to 1, increments
the dispatch state, and writes the final argument to
`g_AreaEntry`. The [shared state 2 handler](main_8002B704.md#shared-overlay-state-2-handler)
uses that halfword to select the area's transition record. The
request clears `g_TransitionActive` first and sets it only on success.
If `g_PlayerControlMode` equals 3 or `g_AreaTransitionState` equals 2, the
helper leaves the object's dispatch state and record index as
they were at the call.

### State-1 callback table

The seven entries at `g_InfoObjHandlers` match the
[x08 callback table](overlay_x08.md#state-1-callback-table)
except at index 0. In `x19`, index 0 calls
`Camera_ClampTrackedPos`, the same helper used in state 0.

Entry 2 contains the fixed address `0x80115C84`. The `x19` split
ends at `0x80115A5C` exclusive, so the callback address lies beyond
the overlay's split range. The table alone does not establish whether
byte 3 can select this entry while `x19` is loaded.
