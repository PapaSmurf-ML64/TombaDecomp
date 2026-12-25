# Overlay `x11`

Area overlay. Its own code is in `src/overlays/x11/x11.c` and `src/overlays/x11/x11_event.c`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `x11_MoveTwoCyclesMoveOn` | Apply two 256-step vertical motion cycles, add horizontal movement on the first, then reverse facing. |
| `x11_SetUpObjsDimensionsAnim` | Initialize the object and animation, run `x11_MoveTwoCyclesMoveOn`, or release the object in states 2 and 3. |
| `x11_RunInteractMsgs12` | Run messages 1 and 2 in sequence. The second call passes a local position without initializing it on that update. |
| `x11_RunInteractMsg12` | Run message 12, then restore facing and player control. |
| `x11_RunInteractionMsg15` | Run message 15. |
| `x11_RunInteractMsg16` | Consume pending event 60 and select state 5, or run message 16 when no event is pending. |
| `x11_RunInteractMsg17` | Run message 17. |
| `x11_RunInteractMsg18` | Run message 18. |
| `x11_PlayMsgs45Wait` | Run messages 4 and 5, start a cue, then release the player after 360 updates. |
| `x11_RunInteractMsg5` | Run message 5. |
| `x11_InitBoundsAnimSubtypeSpecific` | Set bounds, animation and palette by subtype, then advance the state. |
| `x11_InitObjUpdateAdvanceRelease` | Initialize via `x11_InitBoundsAnimSubtypeSpecific`, update via `x11_SelectInteractSubtypeProgUpdate`, advance state 2, or release in state 3. |
| `x11_Nop` | Return immediately. |
| `x11_SpawnList` | Spawn objects from the list at `x11_spawnList` and link them to the parent. Check progress flags for entry 3. Proposed name: `x11_SpawnList`. |
| `x11_Nop2` | Return immediately. |
| `x11_ObjClose` | Set the object's state to 3. |
| `x11_InitTaskAdvanceClosingState` | Initialize the task, advance its closing state, or free it. |
| `x11_AreaExits` | Run the current callback and choose the area exit from player coordinates. Proposed name: `x11_AreaExits`. |
| `x11_ConfigureSpriteSubtypeApplyCam` | Configure four sprite subtypes and apply camera offsets except for subtype 1. |
| `x11_BlendThreeModelPairsOvershoot` | Blend three model pairs, overshoot the last and restore the first model. |
| `x11_RevThreeModelTransSelect` | Reverse the three transitions and restore the fourth model. |
| `x11_LoadModelEnabledUpdateObj` | Load a model when enabled, update it and conditionally trigger event 92. |
| `x11_LaunchItem` | Launch the item and advance its arc for 60 active frames. Proposed name: `x11_LaunchItem`. |
| `x11_StartInteractCountFirstContact` | Start the contact interaction, count the first contact and restore facing. |
| `x11_RunModelTransMoveLeft` | Coordinate model changes and leftward motion with the event state. |
| `x11_StartInteractRunMsgs6` | Run messages 6 through 10, waiting for the other object between messages. |
| `x11_ConsumeEvent65RunMsg` | Consume event 65 or start message 10 near the player. |
| `x11_RunMsgs7820` | Run messages 7, 8 and 20, then jump and move left. |
| `x11_RunInteractMsgs02` | Run messages 0 through 2. Later updates pass the local position without initializing it. |
| `x11_RunMsgs1315Delay` | Run messages 13 through 15, waiting 360 updates after the first. |
| `x11_SelectInteractSubtypeProgUpdate` | Select an interaction by subtype and progress, then update the animation. |

All 31 local routines match. Nine jump tables now belong to their dispatch routines.
Refresh generated files with `python3 tools/sync_overlay_src.py x11`.

Probably: the event code starts at `x11_StartInteractRunMsgs6`. Its first jump table
needs a separate rodata alignment base at `jtbl_80115254`. The precise
source boundary is inferred.

## Model transitions

`x11_BlendThreeModelPairsOvershoot` and `x11_RevThreeModelTransSelect` read each model file pointer twice,
once to read the offset and again to form the address. Scratchpad table
entries 6 through 8 of `sp_StageModels` alias `sp_StageMesh0`, `sp_StageMesh1` and
`sp_StageMesh2`. Entry 15 aliases `sp_ModelFile`. The setup cases share a
target local bound to `v1` to keep the source read between the two
target reads. In `x11_LoadModelEnabledUpdateObj`, binding the address of the model
file pointer to `v1` keeps both reads ahead of the object state load.

## Task lifecycle

`x11_InitTaskAdvanceClosingState` uses `unk4` as the task state. In state 0 it calls
the initializer at `x11_SpawnList` and increments the state byte
after the call. The initializer skips entries when allocation fails.
Checking for an empty list before setting up the flag pointer and
advancing the index in a `for` loop lets the compiler allocate the
registers using ordinary local variables.

State 1 is idle. State 2 sets the state to 3, which is also the state
assigned directly by `x11_ObjClose`. On a state-3 update,
`ObjPool10_Free` clears the object's first two words and returns the
slot to the free stack at `sp_ObjPool10Free`.

## Function boundaries

The 31 local routines use the sizes in `overlays/x11_syms.txt`.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x11`.
The table records where the former split interrupted each routine.

| Routine start | Former internal splits | Evidence |
|---|---|---|
| `x11_BlendThreeModelPairsOvershoot` | `func_80115C70` | The one-instruction fragment is the delay slot of the preceding return. |
| `x11_RunInteractMsgs02` | `func_80116FFC`, `func_8011700C` | The first split separates the two halves of an unaligned store. The last fragment restores the same stack frame. |
| `x11_RunInteractMsg16` | `func_80117C4C`, `func_80117C60` | The first split comes between argument setup and a call. The later split continues the same state update and reaches the shared return. |
| `x11_RunModelTransMoveLeft` | `func_801158DC` | A branch from the first fragment reaches the return path in the second, which restores the original frame. |
| `x11_LoadModelEnabledUpdateObj` | `func_801160A0` | The second fragment begins with a state comparison that uses a value set by the preceding fragment. It restores the same frame. |
| `x11_RunMsgs7820` | `func_80116C78` | The second fragment begins after the first writes a local record and ends by restoring the first fragment's frame. |
| `x11_RunInteractMsgs12` | `func_801172E8`, `func_80117390`, `func_801173FC` | The first two splits interrupt animation pointer setup. The final split occurs during stack restoration. |
| `x11_ConfigureSpriteSubtypeApplyCam` | `func_801155A8`, `func_80115608` | Object setup continues across the first split. The second uses the animation pointer loaded just before it and contains the shared return. |
| `x11_RevThreeModelTransSelect` | `func_80115D0C` | The first fragment jumps into the second, which continues using the saved object pointer and restores the original frame. |
| `x11_StartInteractRunMsgs6` | `func_80116814` | The second fragment uses the subtype loaded immediately before the split and returns using the preceding frame. |
| `x11_RunMsgs1315Delay` | `func_8011767C`, `func_80117790` | The first split interrupts the facing update. The second follows a helper pointer load and contains the shared return for the frame opened at `x11_RunMsgs1315Delay`. |
