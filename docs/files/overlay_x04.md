# Overlay `x04`

Area overlay. Its eight source files in `src/overlays/x04/` each own the switch tables for their functions. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

The local code starts at `x04_Turn90DegreesAdjustTilt`. The next routine starts at `x04_WaitUpdatesTurnSwitchAxis`. The common overlay references addresses inside `x04_Turn90DegreesAdjustTilt` and `x04_SpinAccelDroppedObjGround`, which remain internal labels. Refresh with `python3 tools/sync_overlay_src.py x04`.

## Matched functions

| Function | What it does |
|---|---|
| `x04_Turn90DegreesAdjustTilt` | Turn through 90 degrees in either direction while varying the tilt. |
| `x04_WaitUpdatesTurnSwitchAxis` | Wait for both motion updates and the turn, then switch axes and restore the area. |
| `x04_SelectEntry7RightBound` | Select transition 7 at the boundary or transition 8 on input. |
| `x04_SelectEntry0LeftBound` | Select transition 0 at the boundary or transition 2 on input. |
| `x04_AreaExits` | Select area exits, align turns and move the player between levels. Proposed name: `x04_AreaExits`. |
| `x04_ViewCorners` | Build four view-plane corners relative to the camera. Proposed name: `x04_ViewCorners`. |
| `x04_TestDepthHorizLimitsView` | Test depth and horizontal bounds against the two planes with a 45-unit margin. |
| `x04_AppendVisible` | Append visible entries in camera order up to the 88-pointer limit. Proposed name: `x04_AppendVisible`. |
| `x04_DrawModels` | Draw models according to area and camera position and select their texture updates. Proposed name: `x04_DrawModels`. |
| `x04_ShiftQuadsTexCoordsUpdates` | Alternate vertical texture offsets every ten ticks until the first horizontal shift. |
| `x04_ScrollQuads` | Scroll two groups of textured quads and undo the first group’s offset in state 2. Proposed name: `x04_ScrollQuads`. |
| `x04_ScrollPolys` | Scroll four groups of triangles and quads every five ticks and restore their U coordinates. Proposed name: `x04_ScrollPolys`. |
| `x04_ScorePopupUpdate` | Animate the six digits and trailing element, then release the slot. Proposed name: `x04_ScorePopupUpdate`. |
| `x04_ScorePopupInit` | Allocate a display slot, choose its palette and set up the visible digits. Proposed name: `x04_ScorePopupInit`. |
| `x04_MoveEffectThreeRisingPhases` | Move the effect through three rising phases, resetting its scale at each transition. |
| `x04_SpawnRisingEffect64Ticks` | Spawn the rising effect every 64 ticks or update and release an existing effect. |
| `x04_SetUpEffectPlayArea` | Set up the effect, optionally play the area sound and delay its animation. |
| `x04_TestCamRangeChooseRot` | Test the camera range, choose a rotation phase and update the angle. |
| `x04_FollowParentStateRotForward` | Follow the parent state and rotate forward or back in 32-unit steps. |
| `x04_UseSubtypeSpecificTriggerRange` | Use the subtype-specific trigger range and slide 32 units in either direction. |
| `x04_MoveSecondAxisWaitReturn` | Move along the second axis, wait and return when the subtype trigger is active. |
| `x04_UpdatePairedObjsPlayContact` | Coordinate paired objects, play contact sounds and pause control for timed events. |
| `x04_SpawnShrinkSpriteChild` | Spawn a type 0x3C child, advance `g_CamBoundMaxX` by 320 and shrink the activated child. |
| `x04_MoveTwoEndptsOnContact` | Travel between the two points in `x04_spawnCoords` on contact and wait for the camera to pass. |
| `x04_SetSubtypeBoundsRestoreOne` | Restore one health point every 60 ticks of sustained contact, up to the current maximum. |
| `x04_TestPlayersOverlapObjContact` | Check player contact flags and overlap on three axes. |
| `x04_OnPlayerContactStartTrans` | On overlap, hold the player, expand the object and set the task state when the transition is ready. |
| `x04_RunTransOnParentRot` | Run the transition on the parent and rotate the two children in opposite directions. |
| `x04_ClampPlayerNearObjContact` | Clamp the player position until contact, slide right and wait before clearing the event flag. |
| `x04_CycleSpritesImageDrawWrapped` | Cycle images, repeat a timed fade and wrap the sprite’s camera-relative horizontal position. |
| `x04_ShakeObjFallsRetryHigh` | Alternate the offset as the object falls, retry on a matching hit and restore the saved state. |
| `x04_FollowLinkedObjFixedOffset` | Follow a linked object with a fixed offset or a timed sequence from `x04_offsetFrames`. |
| `x04_StartOscSpriteItem7E` | Oscillate the sprite for item 0x7E horizontally and set slot 1 counters. |
| `x04_DrawTwoSpriteLayersRaising` | Draw two sprite layers, lifting the second by `unk20` and skipping off-screen parts. |
| `x04_SpinAccelDroppedObjGround` | Spin and accelerate a dropped object until ground contact. |
| `x04_InitContainerUpdateFallMark` | Initialize the container, update its fall and mark its subtype after opening. |
| `x04_SelectContactEvent910` | Select contact event 9 or 10 from progress and restore the idle animation when the helper finishes. |
| `x04_SelectEvent1112Restore` | Select contact event 11 or 12 and restore the corresponding animation. |
| `x04_SelectContactEvent78` | Select contact event 7 or 8. |
| `x04_SelectContactEvent45` | Select contact event 4 or 5. |
| `x04_RunEventFirstTrigger` | Update event 0x37 for the first trigger. |
| `x04_RunEventSecondTrigger` | Update event 0x33 for the second trigger. |
| `x04_CheckTriggerPosRunEvent` | Check both trigger positions or dispatch the active event. |
| `x04_RunEvent38RestorePlayer` | Run event 0x38, restore the player state, then wait 60 ticks before ending the task. |
| `x04_SkipCompletedEventRunEvent` | Check progress, start event 0xAE when enabled and restore the player after 200 ticks. |
| `x04_WaitProgShrinkSpriteTimer` | Set priority by subtype and wait for progress or shrink the sprite until its timer expires. |
| `x04_SetInitRotGateDrawing` | Set rotation and gate drawing by subtype, area and camera position. |
| `x04_HoldEventFlagAnim41` | Run animation 0x41 for two timed phases while holding the event flag. |
| `x04_RunAnim42ChangingEvent` | Run the same 120- and 60-tick phases with animation 0x42 and leave the event flag alone. |
| `x04_SpawnCfgPosStartPlayer` | Spawn a type 0x32 object at its configured position or at the player. |
| `x04_SpawnBaseObjOneFixed` | Spawn the base object and a fixed object for each of five enabled flags. |
| `x04_ForwardObjStateDispatcher` | Forward the object to the state dispatcher. |
| `x04_CheckFacingFlagProbeRot` | Check the facing flag and probe at the rotated 16-unit offset. |
| `x04_WaitProgFlagsRunningUpdate` | Wait for the progress flags before running the active update. |
| `x04_DispatchEventSubstateAdvanceAnim` | Dispatch the event substate and advance animation. |
| `x04_InitObjUpdateAnimSubtype` | Initialize the object, update its animation and subtype, then release it. |
| `x04_RunTriggerObjsInitializationUpdate` | Run the trigger object's initialization, active update and release. |
| `x04_DispatchSubstateCheckProgIn` | Dispatch the event substate and check the five progress flags in substate 1. |
| `x04_SkipDisabledEventsInitDispatch` | Skip disabled events or initialize and run their progress checks. |
| `x04_StartSubstateProgFlagsPermit` | Start the active substate once the progress flags permit it. |
| `x04_SetStartingStateSpawnEffect` | Set the starting state and spawn an effect when progress permits. |
| `x04_RecordContactTargetsFacingSide` | Record a contact with the target’s facing-side boundary. |
| `x04_SpawnCfgChildProgSuppresses` | Spawn the configured child unless progress suppresses it. |
| `x04_SelectSfxEffectSuccessfulContact` | Select the sound and effect for a successful contact. |
| `x04_SpawnAtPlayer` | Spawn the sprite at the player’s position with the player’s facing. Proposed name: `x04_SpawnAtPlayer`. |
| `x04_SetAnimRefreshTimerNonzero` | Set the animation and refresh the timer for nonzero subtypes. |
| `x04_SelectEventScriptProgExecute` | Select an event script from progress and run its movement, contact, timer and player-state commands. |
| `x04_InitSpriteUpdateAnimRelease` | Initialize the sprite, update its animation, or release it. |
| `x04_InitObjRunUpdateAdvance` | Initialize the object, run its update, advance its state, or release it. |
| `x04_SpawnStageItemEffect` | Spawn a type-7 effect at the supplied position and inherit its parent’s timer. |
| `x04_StartMarkedReactOnSuccessful` | Start the marked reaction on a successful object-pair check. |
| `x04_RunObjPairHandlerClearing` | Run the object-pair handler after clearing the second object flag. |
| `x04_ClearScratchCounterOnSuccessful` | Clear the scratch counter on a successful object-pair check. |
| `x04_CopyParentsLowRotByte` | Copy the parent’s low rotation byte into the object. |
| `x04_CopyParentsLowRotByte2` | Copy the parent’s low rotation byte into the object. |
| `x04_RunObjUpdateInSubstates` | Run the object update in substates 0 and 1. |
| `x04_AdvanceSubstate5Trigger` | Advance substate 5 when triggered. |
| `x04_Nop` | Return immediately. |
| `x04_ObjClose` | Set the object state to 3. |
| `x04_Nop2` | Return immediately. |
| `x04_ObjClose2` | Set the object state to 3. |
| `x04_Nop3` | Return immediately. |
| `x04_ObjClose3` | Set the object state to 3. |
| `x04_ClearProgFlag` | Clear the progress flag. |
| `x04_ObjClose4` | Set the object state to 3. |
| `x04_Nop4` | Return immediately. |
| `x04_ObjClose5` | Set the object state to 3. |
| `x04_Nop5` | Return immediately. |
| `x04_ObjClose6` | Set the object state to 3. |
| `x04_ObjClose7` | Set the object state to 3. |
| `x04_AdvanceStateClearSubstates` | Advance the state and clear both substates. |
| `x04_RunObjUpdateSubstate5` | Run the object update while substate 5 is zero. |
| `x04_ObjClose8` | Set the object state to 3. |
| `x04_RunObjUpdate` | Run the object update. |
| `x04_AscendPatrolStartingPosApproach` | Ascend, patrol around the starting point and approach the saved landing position. |
| `x04_RiseAccelTowardPlayerRebound` | Accelerate toward the player, rebound and return to action 3. |
| `x04_InitActorDispatchPatrolAttack` | Initialize the actor, dispatch the patrol and reaction handlers and advance visible animations. |
| `x04_RestartAnimOnTimerChoose` | Restart the animation on a timer and use player distance to choose the next action. |
| `x04_InitBoundsRestartAnim24` | Set the bounds and priority or restart animation 24. |
| `x04_DispatchActionEaseTowardOne` | Run one of five actions and move toward one of two target depths. |
| `x04_GetProgressBit` | Read the selected progress flag bit. Proposed name: `x04_GetProgressBit`. |
| `x04_ContactOverlapBApplyResponse` | Run the hit reaction and clear the scratch counter when the object-pair check succeeds. |
| `x04_ApproachCamCoordsTrackOn` | Approach the camera coordinates, track them on arrival and switch modes when camera y drops below −130. |
| `x04_MoveDownSlowingRestorePos` | Slow the horizontal movement, descend and restore the initial position. |
| `x04_SaveStartingPosBobDispatch` | Save the starting position, bob vertically and dispatch the approach and return. |
| `x04_SelectContactEvent03` | Select contact event 0, 3 or 9 by progress and restore control when it ends. |
| `x04_ConsumeItem94RunThree` | Consume item 0x94 and run events 1, 2 and 3 with two 300-tick delays. |
| `x04_CountFirstContactRunEvent` | Count the first contact, run event 1 and restore facing. |
| `x04_HideCollectedObjsCycleLast` | Hide collected objects, set progress bits and cycle the subtype-22 palette while the count differs from 22. |
| `x04_EventSequence` | Run events 4 through 9, controlling the player’s position and rotation between events. Proposed name: `x04_EventSequence`. |
| `x04_SelectAnimStartingFrameObj` | Select the animation and starting frame for the object subtype. |
| `x04_SelectAnimStartingFrameSecond` | Select the animation and starting frame from the second table. |
| `x04_SelectAnimStartingFrameTbl` | Select the animation and starting frame from the third table. |
| `x04_AdvanceSubstateClearTriggerScratch` | Advance the substate or clear the trigger when the scratch count is too high. |
| `x04_RunHitReactOnOverlap` | Run the hit reaction on overlap when the second object has variant zero. |
| `x04_MoveFirstObjSecondObjs` | Move the first object by the second object’s velocity on a successful collision check. |
| `x04_FallReboundTwiceRotFacing` | Rebound twice, changing rotation with facing, then resume the saved action. |
| `x04_AltShortForwardRevSteps` | Alternate short steps, checking range and ground contact before repeating. |
| `x04_ApplyGravityCycleReactFrames` | Apply gravity, probe both sides and spawn an effect during the reaction sequence. |
| `x04_SetUpLinkedPartChoose` | Initialize the linked parts and choose a motion from player proximity and contact. |
| `x04_RecoilReboundMoveBackwardPlay` | Move backward, rebound and play the recovery sequence on landing. |
| `x04_CycleIdleAnimsChooseAction` | Cycle idle frames and select the next action using range and ground checks. |
| `x04_ApplySpinningRecoilWaitOn` | Apply a spinning recoil, wait on the ground and return the actor to its active state. |
| `x04_JumpSpawnLandingEffectOn` | Jump, spawn a landing effect on unflagged surfaces and restore the saved action. |
| `x04_MoveFacingDirIncreasingSpeed` | Accelerate, brake past the camera and reverse facing, switching actions after repeated missed ground checks. |
| `x04_InitActorDispatchVisActions` | Initialize the actor, dispatch visible actions and process hit reactions and removal. |
| `x04_BounceLinkedParentAdjustingFour` | Update the bouncing parent’s four corners and clear contact on all three parts at landing. |
| `x04_StartSpinningAnimIncreaseVert` | Start animation 38, accelerate the fall and spin according to facing. |
| `x04_SelectVariantsAnimUpdateMotion` | Select an animation by variant and apply motion until landing. |
| `x04_WaitInRangeRunTimed` | Wait in range after landing, play animations 48 and 66, then advance the mode. |
| `x04_WaitInRangeLandingSwitch` | Check both axes after landing and switch to mode 1 after a delay. |
| `x04_SwingParentBackForthSlowing` | Swing the parent by changing angular speed and reversing direction. |
| `x04_FollowParentHeightChangeFirst` | Follow the parent height and update the first part’s rotation and contact bounds. |
| `x04_TurnSecondPartInOpp` | Turn the second part in the opposite direction and play an area-specific cue when it stops. |
| `x04_RockBackForthReducingAngular` | Reduce the rocking speed after each cycle until the parent stops. |
| `x04_RockPlayerLinkedPartsTogether` | Rotate the player with the linked parts and lower the parts to their resting height. |
| `x04_UpdateSubtypeZeroObjPropagate` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x04_UpdateSubtypeZeroObjPropagate2` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x04_InitAdvanceReleaseObjState` | Initialize, advance, or release the object according to its state. |
| `x04_InitAdvanceReleaseObjState2` | Initialize, advance, or release the object according to its state. |
| `x04_InitAdvanceReleaseObjState3` | Initialize, advance, or release the object according to its state. |
| `x04_UpdateObjPropagateSubstateTwo` | Update the object and propagate its substate to the two distinct child parts. |
| `x04_RunUpdateOnObjChild` | Run the same update on the object and both child parts. |
| `x04_EnterSubstate2FiveProg` | Enter substate 2 when all five progress flags are set. |
| `x04_UpdateTaskEnterTerminalState` | Update the task, enter its terminal state, or release it. |
| `x04_ChangeAnimResetFrameIdx` | Change animation and set its starting frame when the index changes. |
| `x04_FirstObjsLeadingEdgePassing` | Clamp the first object’s leading edge to the second object’s near edge. |
| `x04_ApplySecondObjsVelContact` | Apply the second object’s velocity on successful contact. |
| `x04_InitCollBoundsModelAnim` | Initialize collision bounds, model and animation from the subtype table. |
| `x04_InitObjProgFlagSet` | Initialize the object when the progress flag is set, then advance its state. |
| `x04_SetUpObjsModelAnim` | Set up the object’s model, animation and palette. |
| `x04_InitObjSubtypeBrightnessAnim` | Initialize the object from its subtype and brightness-selected animation. |
| `x04_InitObjProgFlagClear` | Initialize the object when the progress flag is clear. |
| `x04_SpawnOverlayActorIfSet` | Spawn a type-0x32 object when the progress flag is set and advance the spawner. |
| `x04_InitCollBoundsModelAnim2` | Initialize collision bounds, model and animation from the subtype table. |
| `x04_SpawnOverlayActorIfClear` | Spawn a type-0x32 object when the progress flag is clear and advance the spawner. |
| `x04_SelectEventSubstateProgContact` | Select an event substate from progress and contact. |
| `x04_ImageSequence` | Advance the timed image sequence and upload its next frame. Proposed name: `x04_ImageSequence`. |
| `x04_SubmitVisible` | Check depth from −180 through 450, scale the camera bounds and submit visible objects by draw type. Proposed name: `x04_SubmitVisible`. |
| `x04_UseDepthRange90540` | Use the same camera checks with a depth range of −90 through 540. |
| `x04_PairOnContactActivateLinked` | Separate overlapping objects or activate the linked objects on contact from above. |
| `x04_LinkHitObjSpawnEffect` | Select a hit reaction by mode and spawn effect 2 when the objects link. |
| `x04_ApplyReactSubtractingTwoHp` | Apply the hit reaction, subtracting two health points for a type-6 hit. |
| `x04_AdvanceAnimReportRepeatFlagged` | Update frame bounds and duration, following the next pointer on a flagged transition. |
| `x04_MoveOnOrdinaryFramesReport` | Apply frame movement, reversing the horizontal offset when the facing bit is set. |
| `x04_ProbeGround` | Probe the ground, clamp the signed slope and update the surface and rotation fields. Proposed name: `x04_ProbeGround`. |
| `x04_SelectContactReactOverlapSubtype` | Select a contact reaction for an overlapping subtype. |
| `x04_RandomByCameraDist` | Pick a random entry from a table based on distance from the camera. Proposed name: `x04_RandomByCameraDist`. |
| `x04_SelectEventSubstatePlayerPos` | Select an event substate from the player position and progress flags. |
| `x04_SpawnChildInStartingState` | Spawn a child when the progress flag is set, then advance the spawner. |
| `x04_AnimObjSpawnChildPos` | Animate the object, spawn a child at its position, and release it. |
| `x04_RunTimedTransActivateTwo` | Run a timed transition and activate two linked objects. |
| `x04_SetContactReactObjMode` | Set the contact reaction according to the object mode and hit result. |
| `x04_StartAnim10SelectNext` | Start animation 10 and choose the next action after 112 updates. |
| `x04_RestartAnim46UpdatesAction` | Restart the animation every 46 updates until the 138-update timer expires. |
| `x04_RestartAnim1146Updates` | Restart animation 11 every 46 updates and play its cue when enabled. |
| `x04_InitUpdateReleaseActorLifecycle`, `x04_InitUpdateReleaseActorLifecycle2` | Initialize, update or release the actor. |
| `x04_RunEvent6OnContact`, `x04_RunEvent13OnContact` | Run event 6 or 13 on contact, then restore the player. |
| `x04_RunItem90ContactSeq` | Run the item 0x90 contact sequence, including the rise and exit jump. |
| `x04_RunContactEvent23` | Select event 2 or 3 and move left during the second sequence. |
| `x04_SetUpOneFourAppearances` | Set up four appearances and dispatch the eight contact handlers by subtype. |
| `x04_SpawnObjPlayerWaitStop` | Spawn the selected object at the player and wait for the movement flag to clear. |
| `x04_FaceContactRunEvent0` | Start contact event 0, optionally set progress and restore facing. |
| `x04_RunContactEventFollowUp` | Run event 14 and an optional follow-up, then bounce until the actor leaves. |
| `x04_SpawnListCloseChildrenOn` | Spawn objects and check progress flags for linked children with `unkBA == 1`. |
| `x04_SpawnListProgByteEquals` | Spawn the second list when `g_EvUnbreakableWire` equals 1. |
| `x04_SpawnTextAndOverlayActors` | Spawn the third list when `g_EvHideAndGoSeek` is set and `g_X04AreaFlagA` is clear. |
| `x04_SetProgressBit` | Set the selected progress flag bit. Proposed name: `x04_SetProgressBit`. |
| `x04_InitActorUpdateSubstatesAdvance` | Initialize the actor, run its active substates, advance or release it. |
| `x04_StartContactEventWaitHelper` | Start contact event 1 and wait for the helper, with a 200-tick delay if flag 0x38 is clear. |
| `x04_MoveTowardTargetCoordsClear` | Move toward the target coordinates and clear the movement flag once both axes stop. |
| `x04_MovePastTriggerGuidePlayer` | Guide the player to x = 160, run event 0x36 and restore the player after 120 ticks. |
| `x04_FollowPlayerConstrainMoveArea` | Follow the player at a frame-dependent offset and trigger event 10 at area boundaries. |
| `x04_InitFollowerUpdateAnimBound` | Initialize, animate, update or release the follower. |
| `x04_DispatchSubtypeUpdateWaitingTrigger` | Dispatch by subtype and advance subtype zero when triggered. |
| `x04_AdvanceAnimHandleTriggerSubstate` | Advance animation and handle the trigger or active substate. |
| `x04_SkipReleaseFlag8Set` | Skip to release if bit 3 of `g_EvilPigsDefeated` is set at startup, otherwise start and update the task. |

All other functions in this file are still `INCLUDE_ASM`.

## Contact and item timing

`x04_SpawnObjPlayerWaitStop` reads the progress flag at `g_X04ItemCollected[item - 0x2E]`
before checking whether the item is in the range 0x2E through 0x32.
After spawning a moving object it waits for `x04_MoveTowardTargetCoordsClear` to clear
`g_X04EventFlagA`, then waits another 60 ticks.

In `x04_FaceContactRunEvent0`, substate 2 advances to 9 when the decremented
timer is nonzero. Both initial values, 4 and 200, therefore advance
on the first update of substate 2.

## Child allocation and parent state

`x04_SpawnListCloseChildrenOn`, `x04_SpawnListProgByteEquals` and `x04_SpawnTextAndOverlayActors` use 28-byte
spawn records. The first halfword of 255 ends a list. Bit 7 selects
the type 0x1A allocation pool. With that bit clear the child receives
type 0x32, the extended fields and a parent pointer. In `x04_SpawnListCloseChildrenOn`
the progress check reads the child even if that allocation failed.

- `x04_AnimObjSpawnChildPos` updates the parent in state 2 and requires `unk1`
  before dispatching its child-spawn substate. In substate 2 it tries
  `PoolEC_Alloc`. A child receives the parent's position, subtype,
  and appearance fields, and its direction field is set to
  `(parent->unk2E & 1) | 2`. The parent enters state 3 even if the
  allocation fails. State 3 releases it through `Actor_FreeEnemy`.
- `x04_SpawnChildInStartingState` tries `Actor_AllocEnemy` in state 0 only when
  `g_EvTenMathBeads` is set. A child receives kind `0x32` and the defaults
  from `x04_childADirFlags` through `x04_childAPosZ`. The parent always clears both
  substates and advances to state 1. State 1 is idle, state 2 advances
  to 3, and state 3 releases the parent through `ObjPool10_Free`.

## Timed image sequence

`x04_ImageSequence` advances only when decrementing `unk22` produces −1.
It increments the frame byte in `unk6B`, wraps it at seven, and
reloads the timer from `x04_imageSeqTimers[frame]`. The separate table
`x04_imageSeqFrames[frame]` selects the 160-byte image block starting at
`x04_imageSeqPixels`. The routine uploads that block to a 16-by-5 VRAM
rectangle at (208, 480).

## Progress-based effect setup

`x04_SetStartingStateSpawnEffect` clears `g_LinkedObj` on entry. When the area and
`g_AreaEntry` both equal 2, it sets object state 5 and substate 9.
It calls `x04_SpawnAtPlayer` when `g_EvRoadToBaccusLake` equals 1. A separate
check rereads that flag after the call and can trigger the effect
when it is `0xFF`, `g_EvDrinkForGrownups` equals 1, and both `g_DrinkGrownupsCondA`
and `g_DrinkGrownupsCondB` are nonzero.

## Linked-part update order

Like the [linked-part updates in x10](overlay_x10.md#linked-part-update-order),
these handlers require subtype zero on the parent, update it first,
and follow two `unk94` links. Each part receives the parent's
`unk6` after its own handler runs.

| Entry point | Parent handler | First part | Second part |
|---|---|---|---|
| `x04_UpdateSubtypeZeroObjPropagate` | `x04_SwingParentBackForthSlowing` | `x04_CopyParentsLowRotByte` | `x04_CopyParentsLowRotByte` |
| `x04_UpdateObjPropagateSubstateTwo` | `x04_BounceLinkedParentAdjustingFour` | `x04_FollowParentHeightChangeFirst` | `x04_TurnSecondPartInOpp` |
| `x04_UpdateSubtypeZeroObjPropagate2` | `x04_RockBackForthReducingAngular` | `x04_CopyParentsLowRotByte2` | `x04_CopyParentsLowRotByte2` |
| `x04_RunUpdateOnObjChild` | `x04_RockPlayerLinkedPartsTogether` | `x04_RockPlayerLinkedPartsTogether` | `x04_RockPlayerLinkedPartsTogether` |

## Animation selection

Each selector reads an animation pointer from the table row
indexed by `unk3`. It assigns that pointer to `unk24` before
applying the requested frame through `Anim_Step`.

| Selector | Table | When it selects the requested frame |
|---|---|---|
| `x04_SelectAnimStartingFrameObj` | `x04_animsA` | Every call |
| `x04_ChangeAnimResetFrameIdx` | `x04_animsB` | The animation index differs from `unkD2` |
| `x04_SelectAnimStartingFrameSecond` | `x04_animsC` | Every call |
| `x04_SelectAnimStartingFrameTbl` | `x04_animsD` | Every call |

`x04_ChangeAnimResetFrameIdx` updates `unkD2` after selecting the frame. Requests
with the same animation index leave the current frame in place,
even when the requested frame argument changes.

## Resolved delay-slot splits

The second label in each pair was a split in a delay slot. The overlay
symbol file now keeps these labels inside the enclosing routines.

| Enclosing routine | Internal split |
|---|---|
| `x04_WaitUpdatesTurnSwitchAxis` | `func_80115D0C` |
| `x04_AreaExits` | `func_80116814` |
| `x04_AreaExits` | `func_80116FFC` |
| `x04_AreaExits` | `func_8011767C` |
| `x04_MoveSecondAxisWaitReturn` | `func_8011A7C0` |
| `x04_SetSubtypeBoundsRestoreOne` | `func_8011B91C` |
| `x04_SetInitRotGateDrawing` | `func_8011BA78` |
| `x04_CycleSpritesImageDrawWrapped` | `func_8011CB24` |
| `x04_WaitProgFlagsRunningUpdate` | `func_8012F400` |
