# Overlay `x05`

Area overlay. Its own code is in `src/overlays/x05/x05.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `x05_AreaUpdate` | Dispatch the area update and advance at the camera threshold. Proposed name: `x05_AreaUpdate`. |
| `x05_SetUpSubtypeAnimUpdate` | Initialize the subtype animation and update its position relative to the camera. |
| `x05_InitAnimObjProgCounter` | Initialize the object at a progress count of six or more, then animate it. |
| `x05_ChooseContactHelperHandleAnim` | Choose a contact helper and run the follow-up animation or release the player. |
| `x05_SpawnHelperTriggerRestoreFlags` | Spawn a helper on trigger and restore saved flags when it finishes. |
| `x05_SelectContactHelperModeBit` | Choose one of three contact helpers by mode and progress. |
| `x05_SelectContactHelperModeBit2` | Choose one of four contact helpers by mode and progress. |
| `x05_SelectHelperEventFlagSet` | Select a helper by the event flag and set the flag when it finishes. |
| `x05_StartHelper62PlayCue` | Run helper `0x62` and conditionally play a cue on completion. |
| `x05_SelectInteractHandlerSpawnRecords` | Dispatch by mode and run the contact sequence directly for mode 3. |
| `x05_LoadObjsSubtypeCfgStart` | Load subtype configuration and start the selected animation. |
| `x05_ObjLifecycle` | Dispatch object initialization, animation, state advance and removal. Proposed name: `x05_ObjLifecycle`. |
| `x05_SpawnListTwoContactObjs` | Spawn a record list and two additional contact objects. |
| `x05_Nop` | Return immediately. |
| `x05_ObjClose` | Set the object's state to 3. |
| `x05_SpawnObjsDependentsAdvanceState` | Spawn dependent objects, advance state or release the object. |

All 16 functions match. Both jump tables now belong to x05 rodata. Refresh generated inputs with `python3 tools/sync_overlay_src.py x05`.

## Contact helpers

`x05_SpawnHelperTriggerRestoreFlags` and `x05_SelectHelperEventFlagSet` start a helper at the object's
position when contact is set. Both save `unk2E` at offset `0xBC`
and use the low contact bit as the temporary facing. The first
starts helper `0x33`. The second starts `0x65` while `g_X05AreaFlagA`
is clear and `0x66` once it is set.

Both wait for the helper to reach state 2 before moving it to state 3
and restoring the saved facing. On the first completion of the second
handler, it calls `Inventory_Add(0x41, 1, 1)` before setting
`g_X05AreaFlagA`. Both handlers clear the contact and interaction state.
They restore the player to state 1 only when `g_GameState.unk7` is clear.

`x05_StartHelper62PlayCue` follows
the same contact lifecycle with helper `0x62`. When the helper
reaches state 2, the routine marks it for release by setting its
state to 3. If `g_EvSafeMushroom` is clear, it calls
`Audio_StartUncachedEntry(0x73, 0, 0)` before clearing the interaction state.

## Subtype setup and task release

`x05_LoadObjsSubtypeCfgStart` takes bounds and model selection from the
`x05_subtypeConfig` row indexed by `unk3`. It takes the animation from
the same row using `unkB4` and initializes its first frame through
`Anim_ReloadCountdown`. It sets bit 7 of `unk1C`, clears `unk8C`,
`unkD`, and `unkF`, and advances the object state.

`x05_ObjLifecycle` uses that setup in state 0. Its active state calls
`Obj_DispatchIfVisible` before `x05_SelectInteractHandlerSpawnRecords`, and state 3 releases the
object through `Actor_FreeEnemy`. The dependent-object task,
`x05_SpawnObjsDependentsAdvanceState`, calls the initializer `x05_SpawnListTwoContactObjs`
in state 0, leaves state 1 idle, and releases through
`ObjPool10_Free` in state 3. Both use state 2 to advance to state 3.

## Dependent object initialization

`x05_SpawnListTwoContactObjs` uses `g_BaccusRoadNpcState` to select a record list from
`x05_spawnList`. Each record is `0x1C` bytes. A first halfword of
`0xFF` ends the list. The initializer skips a record whose halfword
at `0x0E` equals 3 when `g_InvSmallKey` is clear.

A set bit `0x80` in the first halfword selects `Actor_AllocProp` and
object type `0x1A`. The other records use `Actor_AllocEnemy` and type
`0x32`, copy the update selector at record offset `0x0E` to object
offset `0xBA`, and store the owner pointer at `0x90`. Both object
types get their position and facing from the record. A failed
allocation skips that record and continues with the next one.

After the list, the initializer attempts two more type `0x32`
allocations with fixed placements. The first uses update selector 5
and starts in state 2 if `g_EvRedHiddenPowers` is clear. The second uses
selector 6 and starts in state 2 if `g_EvFoodForFuel` is clear or
`g_X05AreaFlagA` is set. For both fixed objects and type `0x32` objects
from the list, bit `0x10` of `g_EvilPigsDefeated` adds 2 to object byte
`0x03` and subtracts 12 from integer Y.

## Subtype update dispatch

`x05_SelectInteractHandlerSpawnRecords` reads the unsigned halfword at object offset `0xBA`
and uses values 0 through 6 to index `jtbl_80115218`.

| Value | Update |
|---|---|
| 0 | Call `x05_ChooseContactHelperHandleAnim`. |
| 1 | Call `x05_SelectContactHelperModeBit`. |
| 2 | Call `x05_SelectContactHelperModeBit2`. |
| 3 | Run the contact sequence below. |
| 4 | Return. |
| 5 | Call `x05_StartHelper62PlayCue`. |
| 6 | Call `x05_SelectHelperEventFlagSet`. |
| 7 or above | Return. |

Value 3 runs the same contact sequence as `x05_SpawnHelperTriggerRestoreFlags`.
Nonzero contact starts helper `0x33`, sets `g_PlayerControlMode` to 2,
and puts the player in state 5. The object waits for the helper
in step 1, then restores the facing and clears its contact and step.

## Matching notes

- In `x05_ChooseContactHelperHandleAnim`, the shared exit labels preserve the common facing store. Step 6 reads the saved flags before clearing `sp_FadeLevel`. In mode 2, missing either progress flag leaves step 0 active even though contact still locks the player.

- In `x05_SetUpSubtypeAnimUpdate`, writing the integer X half through a scalar pointer keeps the camera Y read after the X update.
- In `x05_SelectHelperEventFlagSet`, a local pointer preserves the event flag address across the call. An explicit idle case in `x05_SpawnObjsDependentsAdvanceState` preserves the retail switch dispatch.

## Function boundaries

The 16 local routines use the sizes in `overlays/x05_syms.txt`.
Refresh an older checkout with `python3 tools/sync_overlay_src.py x05`.
The table records where the former split interrupted each routine.

| Routine start | Former internal split | Evidence |
|---|---|---|
| `x05_SelectContactHelperModeBit` | `func_80115C70` | The continuation updates the object state and returns through the frame set up by the first fragment. |
| `x05_SelectContactHelperModeBit2` | `func_80115D0C` | Branches within the first fragment reach the continuation, which uses the saved object pointer and restores the frame. |
| `x05_StartHelper62PlayCue` | `func_801160A0` | The split interrupts construction of a local position record. The latter fragment contains the shared return. |
| `x05_SpawnListTwoContactObjs` | `func_80116814` | The continuation finishes object initialization and restores the first fragment's frame. |
| `x05_AreaUpdate` | `func_80115274` | The continuation consumes the preceding fragment's state comparison value and restores its frame. |
| `x05_InitAnimObjProgCounter` | `func_801155A8` | The split interrupts object field setup. The second fragment continues with the saved object pointer and returns through the same frame. |
| `x05_ChooseContactHelperHandleAnim` | `func_80115608`, `func_801158DC` | The first entry only allocates the frame. The next saves registers into it, and the last completes a pending global store before reaching the return. |
