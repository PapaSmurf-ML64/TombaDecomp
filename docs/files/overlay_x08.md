# Overlay `x08`

The overlay loads at `0x800E7388`. Its local code starts at
`0x801151F8` in `src/overlays/x08/x08.c`. The preceding common code
is compiled through `src/overlays/x08/x08_common.c`, which includes
the [shared area module](overlay_common.md).

## Local code entries

| Function | Status | Known callers |
|---|---|---|
| `x08_AreaUpdate` | MATCH | The main executable's `Area_DispatchSlot1` dispatches to this address for area values 1 and 3. `Area_DispatchSlot6` dispatches to it for area value 1. Proposed name: `x08_AreaUpdate`. |

The dispatcher addresses refer to the currently loaded overlay. The local
routine uses one stack frame for all states and shares a single return.

## Main-executable dispatch

The [stage-driven coordinate update](main_8002B704.md#stage-driven-coordinate-update)
calls the stage entry in `g_StageObjHandlers` with the object pointer in
object states 1 and 2 (byte 4). Stage 8 selects `Area_DispatchSlot1`
and stage 19 selects `Area_DispatchSlot6`. Both can forward the object
to `x08_AreaUpdate` in the loaded overlay.

| Stage | Area values calling `x08_AreaUpdate` | Area 0 or 2 |
|---|---|---|
| 8 | 1 or 3 | Call `func_800E7FE0`. |
| 19 | 1 | Call `func_800E84BC`. |

Each wrapper returns for area values outside its listed cases.

## Object state dispatch

The entry reads byte 5 as an unsigned state. In state 1 it
also reads byte 3 as an unsigned callback index. The table
lookup uses that index directly, with no bounds check.

| Object byte 5 | Behavior |
|---|---|
| 0 | Advance to state 1 if `g_GameplayActive` is nonzero. Call `Camera_TrackAndClampPlayer(obj)` in either case. |
| 1 | Use object byte 3 to index the function pointer table at `g_SubtypeObjHandlers` and call the selected handler with the object. After the call, read the signed halfword at `0x1F800172`. If it is below −89, call `Event_TryStart(obj, 1, 0)`. |
| 2 | Call `Area_ApplyTransition(obj)`. |
| Other | Return. |

## Event request outcome

The state-1 height check requests transition entry 0 through
`Event_TryStart(obj, 1, 0)`. The helper accepts the request when
`g_PlayerControlMode` differs from 3 and `g_AreaTransitionState` differs from 2.
On acceptance it sets object byte 3 to 1, advances byte 5,
and writes entry 0 to `g_AreaEntry`. It sets `g_TransitionActive`
to 1 on acceptance and clears it on rejection.

The height check runs after the callback even if the callback
changes object byte 5. When the check passes, the transition
helper acts on the object's current state. The overlay returns
after the request. If the selected
state-1 handler leaves the object in state 1, a rejected
request can be retried on the next update while the height
test still passes.

### State-1 callback table

The seven entries from `g_SubtypeObjHandlers` up to the separate table
at `g_InfoObjHandlers` are indexed directly by object byte 3.

| Byte 3 | Table entry |
|---|---|
| 0 | `Camera_TrackAndClampPlayer` |
| 1 | `Area_ApplyTransition` |
| 2 | `0x80115C84` |
| 3 | `Player_SlideStopStep` |
| 4 | `Camera_CheckNearTarget` |
| 5 | `Player_IdleRecoverStep` |
| 6 | `Camera_CheckNearTargetTight` |

The fixed address in entry 2 falls in the split `x08` tail
data. The table entry alone does not establish that this index
is reached with `x08` loaded.
