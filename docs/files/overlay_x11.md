# Overlay `x11`

Area overlay. Its own code is in `src/overlays/x11/x11.c` and `src/overlays/x11/x11_event.c`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_801161A4` | Apply two 256-step vertical motion cycles, add horizontal movement on the first, then reverse facing. |
| `func_801162F8` | Initialize the object and animation, run `func_801161A4`, or release the object in states 2 and 3. |
| `func_801171EC` | Run messages 1 and 2 in sequence. The second call passes a local position without initializing it on that update. |
| `func_8011740C` | Run message 12, then restore facing and player control. |
| `func_801178B8` | Run message 15. |
| `func_80117AA0` | Consume pending event 60 and select state 5, or run message 16 when no event is pending. |
| `func_80117CC4` | Run message 17. |
| `func_80117EAC` | Run message 18. |
| `func_80118094` | Run messages 4 and 5, start a cue, then release the player after 360 updates. |
| `func_80118300` | Run message 5. |
| `func_80118A48` | Set bounds, animation and palette by subtype, then advance the state. |
| `func_80118C0C` | Initialize via `func_80118A48`, update via `func_80118764`, advance state 2, or release in state 3. |
| `func_80118CB4` | Return immediately. |
| `func_80118CBC` | Spawn objects from the list at `D_80118FC8` and link them to the parent. Check progress flags for entry 3. Proposed name: `x11_SpawnList`. |
| `func_80118E60` | Return immediately. |
| `func_80118E68` | Set the object's state to 3. |
| `func_80118E74` | Initialize the task, advance its closing state, or free it. |
| `func_80115310` | Run the current callback and choose the area exit from player coordinates. Proposed name: `x11_AreaExits`. |
| `func_801154CC` | Configure four sprite subtypes and apply camera offsets except for subtype 1. |
| `func_801159D8` | Blend three model pairs, overshoot the last and restore the first model. |
| `func_80115C74` | Reverse the three transitions and restore the fourth model. |
| `func_80116064` | Load a model when enabled, update it and conditionally trigger event 92. |
| `func_80115EA8` | Launch the item and advance its arc for 60 active frames. Proposed name: `x11_LaunchItem`. |
| `func_801184E8` | Start the contact interaction, count the first contact and restore facing. |
| `func_80115724` | Coordinate model changes and leftward motion with the event state. |
| `func_801163DC` | Run messages 6 through 10, waiting for the other object between messages. |
| `func_801168B0` | Consume event 65 or start message 10 near the player. |
| `func_80116B2C` | Run messages 7, 8 and 20, then jump and move left. |
| `func_80116F84` | Run messages 0 through 2. Later updates pass the local position without initializing it. |
| `func_801175F4` | Run messages 13 through 15, waiting 360 updates after the first. |
| `func_80118764` | Select an interaction by subtype and progress, then update the animation. |

All 31 local routines match. Nine jump tables now belong to their dispatch routines.
Refresh generated files with `python3 tools/sync_overlay_src.py x11`.

Probably: the event code starts at `func_801163DC`. Its first jump table
needs a separate rodata alignment base at `jtbl_80115254`. The precise
source boundary is inferred.

## Model transitions

`func_801159D8` and `func_80115C74` read each model file pointer twice,
once to read the offset and again to form the address. Scratchpad table
entries 6 through 8 of `D_1F8002F8` alias `D_1F800310`, `D_1F800314` and
`D_1F800318`. Entry 15 aliases `sp_ModelFile`. The setup cases share a
target local bound to `v1` to keep the source read between the two
target reads. In `func_80116064`, binding the address of the model
file pointer to `v1` keeps both reads ahead of the object state load.

## Task lifecycle

`func_80118E74` uses `unk4` as the task state. In state 0 it calls
the initializer at `func_80118CBC` and increments the state byte
after the call. The initializer skips entries when allocation fails.
Checking for an empty list before setting up the flag pointer and
advancing the index in a `for` loop lets the compiler allocate the
registers using ordinary local variables.

State 1 is idle. State 2 sets the state to 3, which is also the state
assigned directly by `func_80118E68`. On a state-3 update,
`ObjPool10_Free` clears the object's first two words and returns the
slot to the free stack at `D_1F800210`.

## Function boundaries

The 31 local routines use the sizes in `overlays/x11_syms.txt`.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x11`.
The table records where the former split interrupted each routine.

| Routine start | Former internal splits | Evidence |
|---|---|---|
| `func_801159D8` | `func_80115C70` | The one-instruction fragment is the delay slot of the preceding return. |
| `func_80116F84` | `func_80116FFC`, `func_8011700C` | The first split separates the two halves of an unaligned store. The last fragment restores the same stack frame. |
| `func_80117AA0` | `func_80117C4C`, `func_80117C60` | The first split comes between argument setup and a call. The later split continues the same state update and reaches the shared return. |
| `func_80115724` | `func_801158DC` | A branch from the first fragment reaches the return path in the second, which restores the original frame. |
| `func_80116064` | `func_801160A0` | The second fragment begins with a state comparison that uses a value set by the preceding fragment. It restores the same frame. |
| `func_80116B2C` | `func_80116C78` | The second fragment begins after the first writes a local record and ends by restoring the first fragment's frame. |
| `func_801171EC` | `func_801172E8`, `func_80117390`, `func_801173FC` | The first two splits interrupt animation pointer setup. The final split occurs during stack restoration. |
| `func_801154CC` | `func_801155A8`, `func_80115608` | Object setup continues across the first split. The second uses the animation pointer loaded just before it and contains the shared return. |
| `func_80115C74` | `func_80115D0C` | The first fragment jumps into the second, which continues using the saved object pointer and restores the original frame. |
| `func_801163DC` | `func_80116814` | The second fragment uses the subtype loaded immediately before the split and returns using the preceding frame. |
| `func_801175F4` | `func_8011767C`, `func_80117790` | The first split interrupts the facing update. The second follows a helper pointer load and contains the shared return for the frame opened at `func_801175F4`. |
