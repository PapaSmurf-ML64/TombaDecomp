# Overlay `x17`

The overlay shares [area code](overlay_common.md) with the other stages.
Its local files keep each group of switch tables aligned relative to
the start of its own object file.

| Source under `src/overlays/x17/` | First function | First switch table |
|---|---|---|
| `x17.c` | `x17_AreaExits` | `jtbl_801151F8` |
| `x17_score.c` | `x17_ScorePopupUpdate` | `jtbl_8011522C` |
| `x17_event.c` | `x17_SetUpScenerySpriteSubtype` | `jtbl_80115248` |
| `x17_spawn.c` | `x17_SpawnActorListApplyRelease` | `jtbl_801152DC` |

Refresh existing generated files with `python3 tools/sync_overlay_src.py x17`.

## Matched functions

| Function | What it does |
|---|---|
| `x17_AreaExits` | Check area exits and scroll the camera through a scripted transition. Proposed name: `x17_AreaExits`. |
| `x17_ScorePopupUpdate` | Animate the score digits and release the display slot. Proposed name: `x17_ScorePopupUpdate`. |
| `x17_ScorePopupInit` | Reserve a display slot and prepare six decimal digits. Proposed name: `x17_ScorePopupInit`. |
| `x17_SetUpScenerySpriteSubtype` | Select sprite settings for 14 subtypes and position the sprite relative to the camera. |
| `x17_SelectObjsAnimSetStarting` | Select the object's animation and starting frame. |
| `x17_RunContactInteractSwitchWalking` | Start an interaction on contact or process the pending event. |
| `x17_RunOneTwoContactInteract` | Run interaction 0x26 or 0x23 and restore the actor and player. |
| `x17_WalkLeft` | Move left and switch player state after 60 updates. |
| `x17_StartScriptedInteractOnContact` | Start a scripted interaction on contact and restore the actor and player afterward. |
| `x17_DispatchActorInteractHandleTimed` | Dispatch the actor interactions and handle a 300-update player state change. |
| `x17_InitBoundsAnimRequestRelease` | Initialize the actor and check the release flag. |
| `x17_InitUpdateReleaseActorLifecycle` | Dispatch actor initialization, update and release. |
| `x17_SelectObjsAnimSecondTbl` | Select an animation from the second table and set its starting frame. |
| `x17_StartSubtypesInteractWaitCompletion` | Select an interaction by subtype and restore the facing afterward. |
| `x17_Nop` | Return immediately. |
| `x17_AdvanceAnimRunSecondaryState` | Advance the animation or run the secondary state handler. |
| `x17_InitSecondActorTypeChoose` | Initialize the second actor type and choose its starting substate. |
| `x17_InitUpdateReleaseActorSecond` | Dispatch the second actor type through its lifecycle. |
| `x17_Nop2` | Return immediately. |
| `x17_CameraShake` | Shake the camera, switch player animations and move the player right. Proposed name: `x17_CameraShake`. |
| `x17_ObjClose` | Set the object's state to 3. |
| `x17_AdvanceTaskRunUpdateIn` | Run the task update in state 1 and release in state 3. |
| `x17_SpawnActorListApplyRelease` | Spawn actors and check whether linked actors should be released. |
| `x17_ClearByte1ED8009b698` | Clear a byte in g_PlayerWork when the player value is in range and the flag is clear. |
| `x17_ObjClose2` | Set the object's state to 3. |
| `x17_InitObjApplyRangeCheck` | Initialize the object, apply its range check, advance or release it. |
| `x17_SpawnActorList` | Spawn a list of actors and register type-0x32 actors in script slots. |
| `x17_SeqPlayerMoveMovieTwo` | Coordinate player movement, movie playback and two actors’ interactions. |
| `x17_ObjClose3` | Set the object's state to 3. |
| `x17_ManageObjListInitializationUpdate` | Manage the object list through initialization, update and release. |

All 30 local functions are matched.

## Area transitions

`x17_AreaExits` checks exits for areas 1 through 5. The first time
the area 1 camera depth exceeds 180, the task enters a scripted camera
move and sets `g_X17IntroSeen`. Later crossings request exit 1 directly.
In area 2 the exit depends on the player's horizontal range and depth.

## Sprite updates

`x17_SetUpScenerySpriteSubtype` saves the initial X and Y before selecting the animation.
In area 5 it waits for `g_EvCivilizationMachine` to reach 0xFF. Subtypes 6 and 10
then switch animation before normal playback begins on the next update.
Other areas advance the animation immediately.

## Range check and task release

`x17_ClearByte1ED8009b698` and the state-1 path of `x17_InitObjApplyRangeCheck` clear byte
`0x1E` of `g_PlayerWork` when the player's unsigned horizontal
coordinate is in `[0x100, 0x190)` and `g_X17AreaEventFlagA` is zero.
`x17_InitObjApplyRangeCheck` calls its initializer in state 0 before incrementing
the state byte.

The list task at `x17_ManageObjListInitializationUpdate` calls `x17_SpawnActorList` first, then
sets state 3 if `g_EvWhatIsThis == 0xFF`. The check occurs after
initialization. State 1 calls the list update at `x17_SeqPlayerMoveMovieTwo`.
Both tasks use state 2 to request release and call `ObjPool10_Free`
on a state-3 update.

## Object list

`x17_SpawnActorList` walks 28-byte records at `x17_spawnList` until the first
halfword equals 0xFF. Bit 7 selects type 0x1A. Otherwise it spawns
type 0x32, writes its pointer into `g_ScriptObjSlots` at the record index,
and links it to the list task. A failed allocation skips only that entry.
When `g_EvLetsRideTheRaft` is set, type 0x32 subtypes 0 and 1 start at X 100
and 160 respectively with the flags at 0x2E cleared.

`x17_SeqPlayerMoveMovieTwo` controls the actors in the first two script slots.
The sequence begins when `g_EvLetsRideTheRaft` is clear and `g_GameplayActive` is set.
After the player moves left and back, the task requests movie 12.
State 12 sets `g_EvCivilizationMachine` to 0xFF, enabling the area 5 sprite changes,
and falls through to state 13. Both actors move left together, then the
first moves another 16 units. The first actor starts interactions 0x20
and 0x23, followed by 0x26 and 0x27 for the second actor. State 99
restores the player and requests release of the list task.

## Scripted interaction

`x17_StartScriptedInteractOnContact` starts on a nonzero contact byte and saves the flags
at 0x2E before selecting the new facing bit. It increments `g_Info2DialogClearCount`
only when setting `g_X17AreaFlagB` for the first time. When the linked
object reaches state 2, the actor resets its animation. The next
substate advances to 9 when the decremented timer is nonzero.
Substate 9 restores the flags and returns the player to state 1.

## Animation selection

`x17_SelectObjsAnimSetStarting` reads animations from `x17_animsA` and
`x17_SelectObjsAnimSecondTbl` reads them from `x17_animsB`. Both index the row
by object subtype and then index its animation array by the request.
They replace `unk24` with the selected base pointer on every call
before applying the signed frame offset via `Anim_Step`.
A repeated request therefore selects the requested frame from
the animation base again.

`x17_AdvanceAnimRunSecondaryState` advances animation through `Anim_Tick` in
substate 0 and calls `x17_StartSubtypesInteractWaitCompletion` in substate 1. Other
values of `unk5` leave the animation alone.

## Actor setup and interactions

`x17_InitBoundsAnimRequestRelease` and `x17_InitSecondActorTypeChoose` use 12-byte records starting at
`x17_objBoxesA` and `x17_objBoxesB`. The last word of each record points to
the animation table. The first routine requests release when `unkBA`
is zero and `g_EvWeNeedPower` is 0xFF. The second starts in substate 1
when `g_EvWiseMan10000` is nonzero.

`x17_RunContactInteractSwitchWalking` starts interaction 0x2C on contact. Otherwise it
consumes a pending event and selects mode 3 for event 60 when
`g_EvBreakTheRustyDoor` is 1. `x17_WalkLeft` moves the actor left by two units
per update, continuing after the player changes state.

`x17_StartSubtypesInteractWaitCompletion` starts interaction 0x23 for subtype 0 and 0x27 for
subtype 1. It waits for the linked object's state to reach 2, then
marks it for release and restores the actor on the following update.

`x17_SpawnActorListApplyRelease` uses the same record format as `x17_SpawnActorList`.
It reads the list at `x17_spawnEntries` and links type 0x32 actors to
their parent. For actors with `unkBA` equal to one, it sets state 2
if `g_EvSevenFriends` differs from one or `g_X17AreaFlagB` is nonzero.

## Digit display

`x17_ScorePopupUpdate` updates each visible digit's upper and lower edges using
a separate velocity and acceleration for each. The seventh record follows
18 pairs of offsets, then waits 30 updates before the task releases the slot.

`x17_ScorePopupInit` passes the value to `Score_Update` before checking
the eight slots at `g_ScorePopupPool` in descending index order. Each slot
has seven 20-byte records. The first six represent decimal digits.
The function suppresses leading zeros and staggers the visible
digits by four updates. The seventh record follows the last visible
digit in the delay sequence. The value also selects a palette row
using thresholds of 1,000, 10,000, 20,000 and 50,000.

## Function boundaries

The 30 local routines use the sizes in `overlays/x17_syms.txt`.
The table records where the former split interrupted each routine.

| Routine start | Former internal splits | Evidence |
|---|---|---|
| `x17_ScorePopupInit` | `func_80115D0C` | Both early exits target the second fragment. |
| `x17_SetUpScenerySpriteSubtype` | `func_801160A0` | State dispatch continues into the second fragment. |
| `x17_RunContactInteractSwitchWalking` | `func_80116814` | The second fragment completes an animation change and restores the frame. |
| `x17_WalkLeft` | `func_80116C78` | Substate dispatch targets the second fragment. |
| `x17_InitBoundsAnimRequestRelease` | `func_801172E8` | The second fragment completes the animation lookup and restores the frame. |
| `x17_InitSecondActorTypeChoose` | `func_80117790` | The second fragment continues the subtype lookup. |
| `x17_InitUpdateReleaseActorSecond` | `func_801178B8` | State 1 and the common return share the first fragment’s stack frame. |
| `x17_InitUpdateReleaseActorLifecycle` | `func_80117390`, `func_801173FC` | The opening dispatch branches into the middle fragment. The final fragment finishes restoring the original frame. |
| `x17_StartSubtypesInteractWaitCompletion` | `func_8011767C` | The return delay slot belongs to this routine. The next entry starts at `x17_Nop`. |
| `x17_AdvanceTaskRunUpdateIn` | `func_80117C4C` | The state handler jumps to this fragment to restore the frame and return. |
| `x17_AreaExits` | `func_801155A8`, `func_80115608` | The first boundary falls in a jump delay slot. The same stack frame spans both boundaries. |
| `x17_DispatchActorInteractHandleTimed` | `func_80116FFC`, `func_8011700C` | An indirect jump uses the first instruction at the second boundary as its delay slot. |
| `x17_SpawnActorListApplyRelease` | `func_80117C60` | The prologue continues after the first instruction. |
