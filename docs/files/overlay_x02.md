# Overlay `x02`

Local code lives under `src/overlays/x02/`. The shared area routines
come from [x00_common.c](overlay_common.md).

| File | First function | First switch table |
|---|---|---|
| `x02.c` | `x02_AreaExits` | `jtbl_801151F8` |
| `x02_sprite.c` | `x02_SaveSpritesStartingPosSubtract` | `jtbl_8011520C` |
| `x02_collision.c` | `x02_SelectInteractOnContactDispatch` | `jtbl_80115248` |
| `x02_motion.c` | `x02_CommandList` | `jtbl_80115294` |
| `x02_event.c` | `x02_AreaFade` | `jtbl_80115310` |
| `x02_spawn.c` | `x02_SpawnRandomBurstEffect` | `jtbl_80115388` |

## Matched functions

| Function | What it does |
|---|---|
| `x02_AreaExits` | Run the area callback and check player or camera coordinates for exits in areas 1, 2, 4 and 5. Proposed name: `x02_AreaExits`. |
| `x02_SaveSpritesStartingPosSubtract` | Set the sprite palette and layer by subtype and update its position relative to the camera. |
| `x02_SelectSubtypeAnimSetLayer` | Select a subtype animation and frame, setting the layer for subtype 1. |
| `x02_RunTimedTransActivateTwo` | Start the timed transition, increase scale, activate two linked objects and set the completion flag. |
| `x02_InitBoundsAnimSubtypeSpecific` | Initialize collision bounds, animation and palette according to subtype. |
| `x02_SelectSubstateProgFlagsReset` | Select the event substate from three progress flags and reset its step. |
| `x02_DispatchProgEventUpdatePlayer` | Dispatch the event or update the player flags while X is between 146 and 177 inclusive. |
| `x02_CheckPlayerOverlapEventPlayer` | Check player overlap while the event is active and the player can interact. |
| `x02_StartAreaTransOnPlayer` | Start the area transition on contact and advance its timed phases. |
| `x02_InitTransObjsUpdateParent` | Initialize the transition objects, run the parent transition and move the children using the parent’s scale. |
| `x02_ChooseInteractProgTriggerEvent` | Select interaction 6 or 11 by progress, then conditionally trigger event 0xA0. |
| `x02_RandomInteraction` | Choose interaction 0, 1 or 2 at random and restore player control when the interaction finishes. Proposed name: `x02_RandomInteraction`. |
| `x02_ChangeStartingFrameRequestedAnim` | Change the animation and starting frame when needed. |
| `x02_StartSubtypeAnimWaitEvent` | Start the subtype animation and advance once the event flag changes. |
| `x02_WaitTimerMoveSignalLinked` | Wait for the timer, then move vertically and signal the linked object. |
| `x02_SpawnGoldFlowerIfReady` | Spawn object 0x5F when the progress and event flags allow it. |
| `x02_LockPlayerCtrlProgEvent` | Lock player control for the progress event, then restore it after the timer. |
| `x02_ObjClose` | Set the object's state to 3. |
| `x02_ManageProgObjSpawnUpdate` | Manage the progress object through spawning, updating, and removal. |
| `x02_ObjClose2` | Set the object's state to 3. |
| `x02_ObjLifecycle` | Dispatch initialization, update, state advance and release. |
| `x02_SpawnRandomBurstEffect` | Spawn a type 0x31 object and offset its position using the frame counter. Proposed name: `x02_SpawnRandomBurstEffect`. |
| `x02_AdvanceObjEventFlagsAnim` | Advance the object through event flags, animation, and vertical motion. |
| `x02_SetSpritePalAnimSubtypes` | Set the sprite palette and animation, then animate subtypes other than 4. |
| `x02_SelectInteractOnContactDispatch` | Choose an interaction on contact and run its dialogue handler. |
| `x02_InitActorUpdateContactDialog` | Initialize the actor, update its contact dialogue and release it. |
| `x02_SetSubtypeSpecificDelayUpdate` | Assign the subtype timer and update the moving object. |
| `x02_AreaFade` | Copy the area color to both buffers and advance the fade in steps of eight. Proposed name: `x02_AreaFade`. |
| `x02_SpawnThreeObjGroupsAdjust` | Spawn up to three object groups and adjust their heights from progress flags. |
| `x02_SeqFourMsgsTwoActor` | Sequence four messages, two actor jumps and the player exit when `g_Info2DialogClearCount` reaches 6. |
| `x02_ChooseSpriteAnimProgFlags` | Select the sprite animation from progress flags and update its camera-relative position. |
| `x02_CommandList` | Run the movement, dialogue, fade and health recovery command list. Proposed name: `x02_CommandList`. |
| `x02_RunProgSeqOrbitSprites` | Spawn orbiting sprites, run the dialogue sequence and restore player control. |

In `x02_RunProgSeqOrbitSprites`, steps 4 through 7 create three type-0x31 sprites
per update. Their paths share a center at (160, −96) and use different
horizontal and vertical radii. In step 21, when `g_EvBaronsStrength` is
`0xFF`, the call for message 6 passes the local position without
initializing it on that update. Step 24 uses the same message with a
position copied from the speaker and shifted up by 80.

In `x02_ChooseSpriteAnimProgFlags`, subtype 1 uses animation 4, 2 or 0 according to
`g_EvSevenFriends`. Subtypes 2–8 use bits in `g_EvilPigsDefeated` when `g_EvSevenFriends`
is clear and individual flags from `g_X02AreaFlagA` through `g_X17AreaFlagB`
otherwise.

In `x02_CommandList`, `unkB4` selects a list in `x02_motionCommands`, and
`unkB6` indexes its four-byte command records. Commands 22 and 23
save the next index to `unkBA` and jump back to it. Command 17 clamps
the player’s X to 104 without advancing the index. Command 21 copies
maximum health to the player and the game state.

The first group in `x02_SpawnThreeObjGroupsAdjust` uses the subtype present at allocation
to select the active byte before copying the subtype from the spawn record.
The height adjustments assume slots 2 through 7 are populated. The second
group is skipped when `g_EvSevenFriends` is nonzero. The third group starts
at slot 20 and uses shorter records with three coordinates and a subtype.

For subtype 1, `x02_SelectSubtypeAnimSetLayer` selects layer 5 and the first animation
from `x02_spriteAnimPtr` for animation 4. Other animation indices select layer
2. The regular table at `x02_anims` supplies all remaining animations.
GCC merges the separate calls to `Anim_Step` in the three branches.

## Area transition timing

`x02_StartAreaTransOnPlayer` dispatches on `unk6`. Contact in substate 0 starts
the transition only when `unk1` is set and `x02_CheckPlayerOverlapEventPlayer` succeeds.
It saves the object's X and Y in `sp_CamTargetX` and `sp_CamTargetY` and
sets the timer to 10.

- Substate 1 decrements the timer and switches phase when it reaches
  −1. It sets `g_NextStage` to 14 and `g_NextArea` to 4 and
  reloads the timer to 20.
- Substate 2 checks the timer before decrementing. When it is zero,
  it sets `g_AreaTransitionState` to 3 and advances the substate. Separately,
  a scale step past `0x4000` clamps the scale and advances the
  substate again. Both increments can occur in the same update.
- Substate 3 continues the scale step and clamp. When
  `g_AreaTransitionState == 1`, it writes 7 and 0 to the current task's
  `unk4C` and `unk4E` and resets six bytes to `0xFF`.

Both scaling phases add 128 to `unk74` and copy the resulting scale
to `unk76` and `unk78`.

## Timed progress event

The active state of `x02_ManageProgObjSpawnUpdate` calls `x02_LockPlayerCtrlProgEvent`.
The event starts when `g_GameplayActive` is nonzero, `g_EvPlantFlowerGarden`
is between 1 and 254, and the unsigned value of
`g_GameState.unk34` is at least `g_NextVitalityAP`. It sets the
interaction flags and puts the player in state 5.

The next update loads a 200-update timer and plays cue `0x27`.
When the decremented timer reaches zero or below, the handler
clears the interaction flags, restores the object's layer from the
halfword at offset `0x24`, returns the player to state 1, and
clears both event substates.

## Spawn offsets

On successful allocation, `x02_SpawnRandomBurstEffect` marks the object active, sets
kind `0x31` and subtype 1, and initializes the integer halves of its inline
X, Y, and Z coordinates from the supplied position. It selects a signed X/Y
offset pair from `x02_spawnOffsets` using the low bit of the group argument and
the low three bits of the frame counter `sp_FrameCount`.

The X offset updates the integer half of the first coordinate in the position
buffer selected by `unk40`. The Y offset updates the integer half of the
inline Y coordinate. See [object allocation](main_80016A18.md) for how
frame parity selects the position buffer.

## Local function boundaries

The sizes in `overlays/x02_syms.txt` keep each routine together through
its return. Refresh an older checkout with
`python3 tools/sync_overlay_src.py x02`. The local module has 33 routines.

The return at `0x80115C70` belongs to `x02_SaveSpritesStartingPosSubtract`. Its former
empty C body counted that return as a separate match. The next routine,
`x02_SelectSubtypeAnimSetLayer`, ends with its delay slot at `0x80115D0C`. The following
routine starts at `0x80115D10`.

The eleven switch tables migrate with their routines. Each group is
aligned relative to the start of its own object file. The spawn offsets
at `x02_spawnOffsets` stay in a separate read-only section between the event
and spawn tables.

## Interaction cleanup

Both interaction routines save the facing value in the halfword at
offset 0xBC, lock control and reset the animation. When the spawned
object reaches state 2, they advance it to state 3. In
`x02_ChooseInteractProgTriggerEvent`, step 2 advances to cleanup when the decremented
timer is **nonzero**. With either starting value (4 or 200), this
happens on the first decrement. In `x02_RandomInteraction`, step 1 goes
directly to cleanup. Step 9 restores facing and clears both substates.
