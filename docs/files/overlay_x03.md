# Overlay `x03`

Area overlay. Its 12 local source files under `src/overlays/x03/` own their switch tables. The first local routine, `x03_HeightProfile`, was previously classified as data. Refresh with `python3 tools/sync_overlay_src.py x03`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `x03_DrawSpriteParts` | Scale, rotate and mirror the parts of a sprite before submitting visible quads. Proposed name: `x03_DrawSpriteParts`. |
| `x03_PlayTriggerAnimUseSubtypes` | Play a triggered animation and read idle bounds from the first frame of the subtype. |
| `x03_LinkObjOnContactFacing` | Link the contacted object and save its facing if the subtype is nonzero. |
| `x03_SkipSubtype4MarkObj` | Skip subtype 4 and mark the second object before reacting to contact. |
| `x03_LinkSecondObjContactResult` | Link the second object for contact result 2 when its variant is nonzero. |
| `x03_StopPlayerTriggerStartActors` | Stop the player at X 440, start both actors and wait for their arrival. |
| `x03_SpawnOverlayActorsC` | Spawn type-0x32 actors and adjust the subtype of unflagged entries in area 1. |
| `x03_AltTimedMoveTurnsAdvance` | Alternate timed movement and turns, advancing when the player enters range. |
| `x03_StartSpinningObjAccelDownward` | Start a spinning object and accelerate it downward as it moves. |
| `x03_BringPlayerSwingResumeSwinging` | Move the player to the receiving swing and resume swinging after the catch. |
| `x03_SeqThreeEffectsAwardItem` | Sequence three effects, grant item 20 if absent, then release the player and move left. |
| `x03_AltTimedStepsForwardBack` | Alternate timed steps forward and backward while in range, then charge. |
| `x03_TrackBouncingObjTriggerEvent` | Track the falling object through two bounces and start event 31. |
| `x03_JumpBackwardSpinOnRebound` | Jump back, spin on the rebound and pause before moving again. |
| `x03_RecoilHitBounceRestoreState` | Limit rebound speed and restore the active state after a delay. |
| `x03_DropGroundRunTimedImpact` | Fall to the ground and coordinate a timed impact sequence with the player. |
| `x03_RotFallBounceTwiceResume` | Rotate while falling, bounce twice and resume the saved action. |
| `x03_WalkChooseAnimActionTurn` | Walk, choose actions by camera distance and turn at obstacles. |
| `x03_AccelPastCamSlowDown` | Accelerate past the camera, slow down and reverse after two timed animations. |
| `x03_InitObjDispatchMoveHit` | Dispatch movement and hit reactions, then release the object and update its parent counter. |
| `x03_AltWalkingWaitingTurningObstacle` | Alternate walking and waiting, turning at obstacles or toward the player. |
| `x03_HoldVariantSpecificAnimRand` | Hold a variant animation for a random interval, then play its exit. |
| `x03_RiseUpperProbeHitsAlign` | Rise until the upper probe hits and align to the ceiling. |
| `x03_MoveDownLowerProbeTouches` | Move down until the lower probe touches ground, then adopt the ground angle. |
| `x03_AdvanceWallPlayerDescendTurn` | Advance to a wall or the player, then descend and turn to the ground slope. |
| `x03_MoveRightWallDescendObj` | Move to the right wall and descend until offscreen. |
| `x03_JumpSlideStopOnLanding` | Jump, slide on landing or spin downward before resuming movement. |
| `x03_AdvanceTimedAnimSeqUpdate` | Advance the timed animation sequence and update the player's action. |
| `x03_LaunchSpinningSpriteAccelDownward` | Launch a spinning sprite, then accelerate it downward. |
| `x03_MoveObjInDepthTrigger` | Move in depth, trigger the selected event and restore the original depth. |
| `x03_LaunchObjRotInFlight` | Launch and rotate the object, then check for contact after a delay. |
| `x03_LaunchSidewaysRotTwentyTicks` | Launch sideways, rotate for twenty ticks and reverse on landing. |
| `x03_WaitGroundContactSustainedCam` | Wait for sustained camera proximity after landing before switching modes. |
| `x03_JumpCreateLandingEffectResume` | Jump, optionally create a landing effect, then resume the saved state. |
| `x03_SpinInFacingDirAccel` | Spin in the facing direction and accelerate downward to a speed limit. |
| `x03_TrackGroundContactCamProximity` | Use ground contact and camera proximity to advance a timed animation sequence. |
| `x03_AnimJumpDepthAdjustmentSwitch` | Animate a jump with optional depth adjustment and a delayed mode change. |
| `x03_ChangeAnimSpriteRisesFalls` | Change animations during a jump and restore the original height. |
| `x03_RockSpriteSlowingRevRot` | Reverse the rotation direction as the sprite rocks back and forth. |
| `x03_RockInPlacePlayerEnters` | Rock in place and jump when the player enters range. |
| `x03_Probe24UnitsAheadWall` | Check for walls and missing ground 24 units ahead. |
| `x03_InitSpriteAdjustTiltDrops` | Set the sprite up and adjust its tilt as it drops into view. |
| `x03_StartDelayEntryShortAnim` | Delay the sprite entry or play a short animation while following ground tilt. |
| `x03_SelectContactCodeObjsSubtype` | Choose a contact code by subtype within the reach of the other object. |
| `x03_ChooseHitReactVariantRev` | Select the hit reaction by variant and reverse facing on launch. |
| `x03_StepFrameApplyOffsetMirror` | Advance the frame and apply its signed horizontal step and vertical offset. |
| `x03_LimitGroundTiltEightUnits` | Limit ground tilt to eight units and save the contact index. |
| `x03_PathSelect` | Choose the sprite path, starting height and depth. Proposed name: `x03_PathSelect`. |
| `x03_DriftQuicklyViewRestartLeft` | Drift quickly across the view and restart from the left edge. |
| `x03_DriftSlowlyChooseStartingHeight` | Drift more slowly and choose the starting height by area. |
| `x03_PathMove` | Move along the chosen path and restart the sprite out of view. Proposed name: `x03_PathMove`. |
| `x03_SetPalDepthChooseDrift` | Set the palette and depth, then select a drift pattern. |
| `x03_AnimSpritePulseScaleHeight` | Animate a sprite or pulse its scale and height on separate timers. |
| `x03_SignalPlayerStateSlideLeft` | Signal the nearby player state and slide left and back. |
| `x03_CoordPairedObjsPausePlayer` | Coordinate paired objects and pause the player during timed events. |
| `x03_RockOnContactSpinDrop` | Rock on contact, then spin and drop out of view after four cycles. |
| `x03_InitLinksRotTblsOffsets` | Set rotation tables and offsets for each link and bounds at the end. |
| `x03_RotLinkParentAddSmaller` | Rotate a link about its parent and oscillate the end link. |
| `x03_ChooseChainInitUpdateArea` | Dispatch chain setup and motion by area, then release the object. |
| `x03_PickMotionLastLinksContacts` | Select motion from contacts at the end of the chain, then rotate from the root. |
| `x03_PullPlayerTowardObjIncreasing` | Pull the player toward the object with increasing speed until within 16 units. |
| `x03_CheckPlayerEligibilityDepthApproach` | Check the player state, depth, approach angle and distance. |
| `x03_TurnTowardAngleInSteps` | Turn toward the selected angle in steps of at most two. |
| `x03_IdleFacePlayerEntersRange` | Oscillate while waiting for the player to come within range. |
| `x03_TrackPlayerStartPullingOn` | Track the player and start the pull on contact. |
| `x03_PullPlayerInMoveForward` | Pull the player in, then move forward and reverse to the saved position. |
| `x03_SpawnTwoChildrenInPlayer` | Spawn at most two children in the player range selected by subtype. |
| `x03_AltDialogTwoActorsMove` | Alternate dialogue between actors and move them offscreen in turn. |
| `x03_RunConversationInStagesWaiting` | Advance a conversation according to progress and the item trigger. |
| `x03_InitOneTwoSpritesDispatch` | Initialize one of two sprites and dispatch the contact event by progress. |
| `x03_ApplyHorizDriftHeightLimit` | Apply horizontal drift above a height limit or vertical gusts in three ranges. |
| `x03_SpawnAreasActorsLinkingChildren` | Spawn area actors, linking children to the first and third entries. |
| `x03_SpawnPathAltSidesOn` | Spawn along either player path and alternate sides on the higher path. |
| `x03_SelectEventListAreaProg` | Select the area event list and register spawned actors. |
| `x03_PausePlayerRunActorsTimed` | Pause the player, run the third actor's timed dialogue and release both. |
| `x03_WaitActorsCueJumpPlayer` | Wait for a cue and jump the player toward the actor. |
| `x03_RunFirstActorsConversationSkipping` | Run the first actor's conversation and skip the reward on repeat visits. |
| `x03_InitEventSelectUpdateArea` | Initialize, dispatch and release the area event. |
| `x03_TriggerDialogInPlayerRange` | Trigger dialogue in the player range and bounce until out of view. |
| `x03_DispatchPatrolImpactStatesRemove` | Dispatch patrol and impact states, then remove the object or delay its respawn. |
| `x03_SwingCenterAngleCountHalf` | Swing around the center angle and count the remaining half swings. |
| `x03_WindUpSwingLaunchPlayer` | Wind up and launch the player in the chosen direction. |
| `x03_MovePlayerTowardPairedObj` | Move the player to the paired object or a fixed destination. |
| `x03_DispatchSwingStatesTurnSprite` | Dispatch the swing states and adjust the sprite angle. |
| `x03_DispatchReceivingSwingResumeSwinging` | Resume swinging after the receiving object catches the player. |
| `x03_SetUpSwingChildDispatch` | Initialize a swing and its child, then dispatch by variant. |
| `x03_PickFrameParentAngleRock` | Select a child frame and rock the parent about its starting position. |
| `x03_HoldPlayerOnContactGrow` | Hold the player on contact, grow the object and start the stage transition. |
| `x03_InitTransObjsUpdateParent` | Initialize the transition objects and update the parent or a scaled child. |
| `x03_Patrol` | Patrol within horizontal limits, turn on contact and alternate action choices. Proposed name: `x03_Patrol`. |
| `x03_TurnTowardPlayerAccelDiagonally` | Turn toward the player and accelerate diagonally until blocked or timed out. |
| `x03_RotTowardRandHeadingBack` | Rotate toward a random heading and back while spawning two types of children. |
| `x03_FollowJumpArcRiseLanding` | Follow a jump arc, rise after landing and hover before resuming. |
| `x03_RevVertMotionHoverTracking` | Reverse vertical movement and follow the player's facing while hovering. |
| `x03_DispatchPatrolVariantsRestoreSpawn` | Dispatch the patrol variants and restore the original position after a delay. |
| `x03_SelectVisModelColsUpdate` | Select visible model columns and update area-specific graphics. |
| `x03_HeightProfile` | Interpolate the vertical limit along each area's horizontal profile. Proposed name: `x03_HeightProfile`. |
| `x03_AreaUpdate` | Run area callbacks and manage exits and player transitions. Proposed name: `x03_AreaUpdate`. |
| `x03_RunTrigger41sDialogMove` | Choose dialogue for trigger 41 and run its movement and player release sequence. |
| `x03_UseHalfwordOffsetsTimersVel` | Move the player with the falling actor and pause after landing. |
| `x03_UseHalfwordFacingStoresState` | Face the player on contact and wait for message 5 to finish. |
| `x03_AdvanceOnEventState3` | Advance on event state 3 or show message 6 and release the player. |
| `x03_FacePlayerRunDialogJump` | Face the player, choose dialogue and run the jump sequence for event 0x7D. |
| `x03_HandleInteractDialogJumpingPlayer` | Select a dialogue route, move the jumping trigger and release the player. |
| `x03_SetTriggerBoundsAnimRetire` | Initialize trigger bounds and animation and retire completed triggers. |
| `x03_MovePlayerActorRunDeparture` | Move the player onto the actor and run the timed departure sequence. |
| `x03_InitActorDispatchEventPhase` | Initialize the actor and dispatch the current event phase. |
| `x03_TestVertProbesHorizMove` | Test vertical probes and horizontal movement limits. |
| `x03_StartRandDelayNearCam` | Choose a random delay near the camera and set the subtype bounds. |
| `x03_PatrolVertOscSpawnEffect` | Patrol with vertical oscillation, spawn an effect and reset the bounds. |
| `x03_StartFallingAnimUpdatePlayer` | Start the falling animation and change the player mode on the second step. |
| `x03_StartSubtypeAnimAccelSpin` | Choose the subtype animation, accelerate vertically and spin according to facing. |
| `x03_MoveSpriteRelParentAngular` | Move a sprite relative to its parent using angular offsets and a subtype speed. |
| `x03_MoveLeftDownFixedPt` | Move left and down to a fixed point, then wait twice before setting the event flag. |
| `x03_MoveUpwardPlayerHeld16` | Move up with the player held 16 units above the actor. |
| `x03_ShowMsg15OnInteract` | Show message 15 on interaction and restore the player when it finishes. |
| `x03_DispatchActorVariantRestrictPlayer` | Dispatch the five actor variants and restrict player movement for variant 4. |
| `x03_SetSubtypeBoundsModelAnim` | Set subtype bounds, model and animation and apply the area 2 override. |
| `x03_CyclePalettes` | Advance seven independent palette sequences every eight ticks. Proposed name: `x03_CyclePalettes`. |
| `x03_ScorePopupUpdate` | Animate six digits and the trailing display element, then release the slot. Proposed name: `x03_ScorePopupUpdate`. |
| `x03_ScorePopupInit` | Set up visible score digits in a free display slot. Proposed name: `x03_ScorePopupInit`. |
| `x03_StartProgEventPrepareTrans` | Start the progress event and prepare the transition to stage 10. |
| `x03_RunAnim42TwoTimed` | Run animation 0x42 for two timed phases, then restore rotation from the table. |
| `x03_AdvanceAnimReportRepeatFlagged` | Advance the frame or follow a frame pointer, reload collision bounds, and report flagged transitions. |
| `x03_LoadAnimBoundsApplyVert` | Load the variant animation and apply vertical motion until ground contact. |
| `x03_StartTimedAnimOscAdvance` | Oscillate vertically during a timed animation and switch back to the first animation. |
| `x03_TriggerDampRotOnContact` | React to contact with a diminishing swing, then reset the rotation. |
| `x03_SetBoundsUpdateSwingClearing` | Set bounds and clear the contact flag after the swing update. |
| `x03_CheckPlayerOverlapEventPlayer` | Test for player overlap on all three axes while interaction is enabled. |
| `x03_StartFinishEventAARestore` | Apply or clear event 0xAA and restore the player state after a 200-tick countdown. |
| `x03_CheckTriggerPosRunEvent` | Check the trigger position or update event 0xAA. |
| `x03_UpdateEventAAEnabledRelease` | Advance the event task while enabled and release it when finished. |
| `x03_CheckProgCondsRunCountdown` | Check progress or update the 300-tick countdown for event 0xAB. |
| `x03_StartSubstateProgPermitsUpdate` | Start or update the active substate according to progress. |
| `x03_SetBoundsSubtypeTblClear` | Set bounds from the subtype table and clear the hit flag after each update. |
| `x03_SelectHitStateFacingSecond` | Select the second object's hit state and facing on contact. |
| `x03_StartInteractOnContactEvent` | Activate on contact or event 0x7D and animate the sprite. |
| `x03_InitTriggerDispatchUpdateRelease` | Initialize the trigger, dispatch its active update and release it. |
| `x03_SetBoundsPalAnimRunning` | Set bounds, palette and animation before running the sprite update. |
| `x03_SelectObjsStartingStateArea` | Select the object’s starting state from the current area and progress. |
| `x03_SetTimedReactMotionContact` | Set the timed reaction and its motion after a qualifying contact. |
| `x03_AnimObjDescendsReboundOn` | Animate the object as it descends and rebounds on contact. |
| `x03_AnimReboundVariantFasterHoriz` | Animate the rebound variant with a faster horizontal drift. |
| `x03_MoveSpritePosAdvancePaired` | Move the sprite into position and advance the paired-object event on contact. |
| `x03_AnimMoveSecondSpritePos` | Animate and move the second sprite into position for the paired-object event. |
| `x03_InitObjBoundsChooseAnim` | Initialize bounds and select the animation from the progress flag. |
| `x03_InitObjBoundsChooseAnim2` | Initialize bounds, select an animation, and set the x coordinate when progress is complete. |
| `x03_SelectSpriteAnimSubtypeProg` | Select the sprite animation by subtype and progress, then update or release it. |
| `x03_RunHitReactSetSecond` | Run the hit reaction and set the second object’s facing on contact. |
| `x03_PlayerTrigger` | Advance the event when the player reaches the trigger position. Proposed name: `x03_PlayerTrigger`. |
| `x03_SetSpritesBoundsTexUpdate` | Set the sprite’s bounds and texture before updating its animation. |
| `x03_RunObjUpdate` | Run the object update. |
| `x03_Nop` | Return immediately. |
| `x03_ContactSeparateSideOrTop` | Run the object-pair handler. |
| `x03_RecordContactOffsetMarkLinked` | Record the contact offset and mark the linked object. |
| `x03_StartHitReactNeitherObj` | Start the hit reaction when neither the object nor scratch state blocks it. |
| `x03_ContactSeparateMinAxis` | Run the object-pair handler. |
| `x03_ContactClassifyTopIfNoChild` | Run the object-pair handler when the second object has no child. |
| `x03_ContactStatefulClearScratch` | Clear the scratch counter on a successful object-pair check. |
| `x03_ContactStatefulClearScratch2` | Clear the scratch counter on a successful object-pair check. |
| `x03_ObjClose` | Set the object state to 3. |
| `x03_Nop2` | Return immediately. |
| `x03_ObjClose2` | Set the object state to 3. |
| `x03_Nop3` | Return immediately. |
| `x03_ObjClose3` | Set the object state to 3. |
| `x03_Nop4` | Return immediately. |
| `x03_AdvanceSubstatesProgCondsHold` | Advance the substates when both progress conditions hold. |
| `x03_ObjClose4` | Set the object state to 3. |
| `x03_Nop5` | Return immediately. |
| `x03_ObjClose5` | Set the object state to 3. |
| `x03_Nop6` | Return immediately. |
| `x03_ObjClose6` | Set the object state to 3. |
| `x03_ClearScratchCounterOnSuccessful` | Clear the scratch counter on a successful check when the second object has no child. |
| `x03_ContactOverlapBApplyResponse` | Run the hit reaction when the object-pair check succeeds. |
| `x03_AnimRunSubstate` | Animate or run the active substate. |
| `x03_SelectAnimStartingFrameObj` | Select the animation and starting frame for the object subtype. |
| `x03_RunHitReactClearScratch` | Run the hit reaction, clear the scratch counter, and copy the facing flag. |
| `x03_RunHitReactClearScratch2` | Run the hit reaction, clear the scratch counter, and copy the facing flag. |
| `x03_SelectObjPairHandlerType` | Select the object-pair handler by type when the second object has no child. |
| `x03_ActivateSecondObjOnOverlap` | Activate the second object on overlap and choose its next state from the progress flag. |
| `x03_RecordCollOffsetSecondObj` | Record the collision offset and the second object on contact. |
| `x03_InitAdvanceReleaseObjState` | Initialize, advance, or release the object according to its state. |
| `x03_InitAdvanceReleaseObjState2` | Initialize, advance, or release the object according to its state. |
| `x03_InitAdvanceReleaseObjState3` | Initialize, advance, or release the object according to its state. |
| `x03_InitAdvanceReleaseObjState4` | Initialize, advance, or release the object according to its state. |
| `x03_AdvanceOnContactInitSubstate` | Advance on contact or initialize the active substate when progress is complete. |
| `x03_SelectUpdateSubstate` | Select the update for the current substate. |
| `x03_SelectUpdateSubstate2` | Select the update for the current substate. |
| `x03_SelectUpdateSubstate3` | Select the update for the current substate. |
| `x03_CheckAirborneReactTriggers` | Run the reaction once for each of a successful check and a positive timer. |
| `x03_RecordContactSetUpLinked` | Record a contact and set the linked object’s facing and trigger. |
| `x03_ResetMotionRecordObjsPos` | Reset motion and record the object’s position relative to its parent. |
| `x03_InitBoundsSelectStartingAnim` | Initialize bounds and select the starting animation frame. |
| `x03_InitCollBoundsModelAnim` | Initialize collision bounds, model and animation from the subtype table. |
| `x03_MarkSecondObjSpawnEffect` | Mark the second object and spawn an effect when their collision boxes overlap. |
| `x03_SetUpUpdateSpriteEvent` | Set up and update the sprite while its event flag allows it. |
| `x03_InitSpriteAdvanceAnimRelease` | Initialize the sprite, advance its animation, or release it. |
| `x03_InitSubtypeAnimUpdateSprite` | Initialize the subtype animation, update the sprite, or release it. |
| `x03_TestFacingProbeAheadHeight` | Test facing and probe ahead at the current height and four units above. |
| `x03_StartActionAdvanceCountdownRot` | Start the action, advance after a countdown, and rotate according to facing. |
| `x03_RunEventCountdownClearFlags` | Run the event countdown and clear its flags when the task ends. |
| `x03_RandomByCameraDist` | Pick a random entry from a table based on distance from the camera. Proposed name: `x03_RandomByCameraDist`. |
| `x03_StartContactReactObjsOverlap` | Start the contact reaction when the objects overlap and contact is enabled. |
| `x03_RunTimedAnimSelectNext` | Run the timed animation and select the next delay. |
| `x03_RunTimedTransActivateTwo` | Run a timed transition and activate two linked objects. |
| `x03_MarkFirstCompletionRestorePlayer`, `x03_MarkFirstCompletionRestorePlayer2` | Run event 13 on contact and restore the player if the completion flag was already set. |
| `x03_RunContactAnimRestorePlayer`, `x03_RunContactAnimRestorePlayer2` | Run event 14 on contact and restore the player when it ends. |
| `x03_SpawnTextAndOverlayActors` | Spawn type 0x1A and 0x32 objects when the progress flags permit. |
| `x03_SpawnOverlayActorsA` | Spawn type 0x32 objects and attach unflagged entries to the parent. |
| `x03_SpawnOverlayActorsB` | Spawn a second type 0x32 list unless the progress byte equals 255. |
| `x03_CheckFacingFlagProbeRot` | Check the facing flag and probe at a rotated 16-unit offset. |
| `x03_UpdateActorWaitVariant3` | Update the actor and wait for variant 3 to finish animating before release. |
| `x03_CheckProgFlags` | Test that `g_Inv1000YearOldKey` is set and `g_EvPreciousTreasureChest` is below 255. |
| `x03_AdvanceTriggerRunSubstateIdx` | Update the two trigger substates for index 40. |
| `x03_UpdateTriggerIdx41Advance` | Handle the trigger for index 41 and advance active animations. |
| `x03_UpdateEvent` | Select the event handler by area and substate. |
| `x03_StartTaskUpdateEventFlag` | Run the task update while the event flag is set, or finish and release it. |
| `x03_InitActorStartSubstateProg` | Start the active substate when both progress flags permit, or finish and release the actor. |

All other functions in this file are still `INCLUDE_ASM`.

## Object lists

The three list readers stop at a flags value of 255. Bit 7 selects the
allocation pool. With bit 7 clear the object also receives the extended
record fields and a pointer to the parent.

In `x03_SpawnOverlayActorsB` the per-entry selector is the result of comparing
the slot with 40. The next check compares that result with 40, so it
cannot skip a record. The initial check of `g_EvWhatsAFunga` still gates the
whole list.

`x03_SpawnOverlayActorsC` also compares the boolean slot test with 40 and 41, so
neither check can skip an entry. In area 1 it increments the subtype
of each unflagged entry.

## Paired movement

`x03_SelectUpdateSubstate` and `x03_SelectUpdateSubstate2` call `x03_MoveSpritePosAdvancePaired` and
`x03_AnimMoveSecondSpritePos`, respectively, while `unk5` is zero. The movement
routines start animation 1 and wait for `g_X03ActorArrivalCount` to become nonzero.
The second sprite continues to animate during this wait.

Once moving, both sprites use the same initial velocities but clamp
their integer X to different minimums. The first stops at 500 and
the second at 536. Each movement update probes at the clamped X
and integer Y plus 16. A nonzero probe result advances the shared
progress byte and enters substate 3 only when the sprite has reached
its X limit. The first sprite also clears its facing field. Both wait for the shared byte to equal 4 before setting
`unk5 = 1` and clearing `unk6`.

## Timed sprite animation

`x03_RunTimedAnimSelectNext` waits in substate 0 until decrementing
`unk20` produces −1. It then sets `unk0` to 3, reloads
`unk20` to 120, and starts the animation at `x03_actorAnimM`.

In substate 1 the routine advances the phase byte `unkA7` by
two and adds the signed table-derived delta to the fixed-point
Y coordinate. It advances the animation before decrementing the
timer. When the timer reaches −1, it sets `unk0` to 1, clears
`unk6`, advances `unk5`, and picks the next delay from
`x03_randTimerTableC` using the low four bits of the random value. It sets
`unkB4` to 1 for a nonzero delay or 0 otherwise, then restarts
the animation at `x03_actorAnimM`.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x03`.

| Enclosing routine | Internal split |
|---|---|
| `x03_TriggerDampRotOnContact` | `func_8011A4B4` |
| `x03_IdleFacePlayerEntersRange` | `func_8011AAF4` |
| `x03_CheckPlayerOverlapEventPlayer` | `func_8011C678` |
| `x03_InitTransObjsUpdateParent` | `func_8011CE24` |
| `x03_JumpCreateLandingEffectResume` | `func_801205D8` |
| `x03_WalkChooseAnimActionTurn` | `func_80121F54` |
| `x03_DropGroundRunTimedImpact` | `func_80122258` |
