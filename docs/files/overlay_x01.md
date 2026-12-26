# Overlay `x01`

Area overlay. Its 14 local source files under `src/overlays/x01/` own their switch tables. The first local routine, `x01_LerpHeightSlopeSectionArea`, was previously classified as data. Refresh with `python3 tools/sync_overlay_src.py x01`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `x01_FollowRotLinkMoveUp` | Follow a rotating link, climb or descend, and switch sides over twelve frames. |
| `x01_SelectOffsetHeldObjsAngle` | Project the held object's radius onto the offset fields and report contact. |
| `x01_ClimbRotSegReleaseOn` | Climb a rotating segment and release on contact loss or a button press. |
| `x01_CheckLaunchInputReturnMove` | Check the launch input and change movement on loss of speed or contact. |
| `x01_FollowFallingItemCamScatter` | Track the falling item with the camera and spawn effects until landing. |
| `x01_SetUpModelBoundsPlay` | Set up the model and bounds, then play sound 22 and add item 11 on activation. |
| `x01_ObjRotSegRecordContact` | Separate an object from a rotating segment and record contact. |
| `x01_SegmentContact` | Test contact against a rotated segment and set the hit direction and strength. |
| `x01_CheckHeightDependentContactProfile` | Check a height-dependent contact profile and copy the facing on a hit. |
| `x01_PropagateHitRespLinkedPieces` | Apply the hit response to linked pieces in both directions. |
| `x01_SideHitsHeightIdxOffset` | Look up a profile by height and resolve side or top contact. |
| `x01_ResolveContactSlopeLimitHoriz` | Resolve contact with a slope and limit horizontal push to eight. |
| `x01_LinkContactedObjTriggerReact` | Link the contacted object or react according to the contact side. |
| `x01_PropagateContactReleaseInDirections` | Propagate contact and release in both directions along the linked pieces. |
| `x01_SnapContactingObjFacingEdge` | Snap a contacting object to the facing edge of the vertical profile. |
| `x01_SegmentAttach` | Test attachment to a rotating segment and save the offsets on contact. |
| `x01_SnapObjSlopeSurfaceCarry` | Snap the object to the slope and copy its angle on landing. |
| `x01_AlignObjRotSegSet` | Align an object with a rotating segment and update its contact angle. |
| `x01_TurnTowardPosBoundsChoose` | Turn toward the saved position outside its bounds or choose a nearby action. |
| `x01_TrackGroundTimerExpiresTurn` | Follow the ground, turn after a delay and choose the next action. |
| `x01_FollowGroundWallGapTimeout` | Follow the ground and turn at a wall, a gap or the end of the timer. |
| `x01_InitLinkedPartsSelectMotion` | Initialize linked parts and select motion from contact flags. |
| `x01_StartInteractRememberEventRun` | Start an interaction and track whether the selected event has run. |
| `x01_SetUpSixAnimVariants` | Select one of six animations and bob variant 3 vertically. |
| `x01_StartSwingOnContactAttenuate` | Set contact bounds from a pair and damp the swing over 48 ticks. |
| `x01_SwingDampAroundSavedPos` | Damp the swing around the saved position and switch motion on contact. |
| `x01_InitWideObjAdvanceRot` | Initialize the wide object, spawn an event object and step the rotation. |
| `x01_FollowWallTurnCornersResume` | Follow a wall, turn at corners and resume floor or ceiling movement. |
| `x01_JumpTowardCeilSlowSideways` | Jump toward a ceiling, slow sideways motion and rotate to align with the ceiling. |
| `x01_TravelTowardTargetTurnCeil` | Travel toward a target and turn onto a wall or ceiling. |
| `x01_LiftPlayerReleaseNearTop` | Raise the player and release them near the top of a jump. |
| `x01_FollowCeilWallGapTimeout` | Track a ceiling until wall contact, a gap or a timeout. |
| `x01_LaunchObjSlideStopOn` | Launch the object, slow its slide on landing and wait for recovery. |
| `x01_LaunchSpriteAccelDownwardSpin` | Launch and spin the sprite while applying gravity. |
| `x01_DispatchMoveHitReactsReset` | Dispatch movement and hit reactions, reset offscreen and follow a scripted jump. |
| `x01_AllocateFourSixLinkedPieces` | Allocate and link four or six pieces with a common head. |
| `x01_WaitClimbPosFollowSlope` | Wait, climb into position and follow the slope to the stopping point. |
| `x01_SetUpObjDispatchMove` | Initialize the object and dispatch movement by subtype and mode. |
| `x01_SpinFallVelBlinkingLast` | Spin and fall at the selected velocity, then blink before release. |
| `x01_WalkSixtyTicksTurningFace` | Alternate timed movement with a turn or face the player. |
| `x01_AdvanceEventAnimTaskChange` | Advance the event through animation, a task change and the final delay. |
| `x01_MoveCamTowardX2910` | Start at the camera, spin toward x = 2910 and try to spawn objects on alternate ticks. |
| `x01_ChooseStripWidthAnimParent` | Choose the strip width and animation from the parent angle and movement phase. |
| `x01_AccelRotOnContactUpdate` | Accelerate rotation on contact and update the offset position. |
| `x01_OscSpawnObjOnReturn` | Oscillate, spawn the selected object on the return stroke and settle. |
| `x01_RotSubtypeAreaProgParent` | Rotate each subtype according to area, progress and parent state. |
| `x01_BuildLinkedPathSwingPts` | Link objects along six arcs and carry the player on contact. |
| `x01_ComputePosArcTwoSwing` | Compute the offset along a swing arc and adjust it around the contact point. |
| `x01_AdvancePtAngleRemainsLimit` | Swing adjacent points in opposite directions until they reach their angle limits. |
| `x01_BuildVertChainNineteenObjs` | Allocate and link a vertical chain of nineteen objects. |
| `x01_TiltContactSlowStopCenter` | Apply contact-driven tilt, deceleration and angle limits. |
| `x01_JumpBackwardsSpinBouncesResume` | Jump backwards, spin during the bounces and resume movement after recovery. |
| `x01_EnterScreenEdgeLandSwitch` | Enter from the screen edge, limit the landing slope and advance to the next movement phase. |
| `x01_DispatchObjBehaviorShakeBriefly` | Dispatch object behavior, shake briefly on request and release inactive objects. |
| `x01_RotRootChainDetachSpawn` | Rotate relative to the root object, detach and spawn an indexed item. |
| `x01_TurnWallSwitchFloorCeil` | Turn onto a wall and switch to floor or ceiling movement at its end. |
| `x01_SpawnSecondPartOnProg` | Spawn the second part at progress step two and play each part's final animation. |
| `x01_FollowParentReleaseSpreadModel` | Follow the parent, spread the model faces and blink while falling. |
| `x01_FollowSlopeBounceEdgeAdvance` | Roll down the slope, bounce and advance the event after settling. |
| `x01_SteerMoveChainContactsRev` | Steer the chain around contacts and reverse at the X limits. |
| `x01_FanOutLinkedPiecesApply` | Fan out the linked pieces, decelerate horizontally and apply gravity. |
| `x01_DispatchLinkedMoveFallRemoval` | Dispatch movement, falling and removal for the head and linked pieces. |
| `x01_BuildMoveChainShakingHead` | Build and move the chain, shaking the head briefly on request. |
| `x01_ChooseStageSpecificModelDispatch` | Select the stage model and dispatch animation and movement by subtype. |
| `x01_InitLinkedPiecesSteerHead` | Initialize the linked pieces and steer the head between two X limits. |
| `x01_MoveChainContactRockHead` | Move until contact, rock the head and restore the chain's normal movement. |
| `x01_CurlTwoHalvesChainPiece` | Curl the chain around the current piece, working in both directions. |
| `x01_FollowPlayerRunEvent12` | Follow the player and run event 12 at position limits in areas 1 and 3. |
| `x01_PauseFirstJumpsPeakTurn` | Pause at the first jump's peak, turn on landing and continue jumping. |
| `x01_AdvanceEventWaitAnimJump` | Advance the event, wait for the animation and jump until inactive. |
| `x01_RemoveLinkedPiecesSpinPiece` | Remove linked pieces and spin the remaining piece as it falls. |
| `x01_FollowCeilChangeStateWall` | Follow the ceiling and switch states at a wall, gap or route end. |
| `x01_OscAngleReachesTargetDelay` | Oscillate the angle until the delay expires and the target is reached. |
| `x01_FollowParentAngleLimitingSeparation` | Track the linked angle with a delay and a limit on the gap. |
| `x01_SelectAreaAnimRetireObjs` | Select the area animation and retire both objects for completed variants. |
| `x01_ClaimFirstUnusedSlotReplace` | Assign a free slot and replace other references to this variant. |
| `x01_RecordVariantCapProgCounter` | Set the variant bit, cap progress at eight and update the slots. |
| `x01_ClassifyContactSecondaryBounds` | Classify a contact against the secondary bounds with an extra horizontal margin. |
| `x01_LinkContactedObjApplyHit` | Handle the player interaction by linking an object, starting a hit response or awarding points. |
| `x01_SideHitsAdjustVertPos` | Resolve contact against subtype 6 at its saved coordinates. |
| `x01_RespondHitReducingCounterStarting` | Reduce the hit counter or start the removal effects, depending on the contact result. |
| `x01_HandleContactSelectSideLinking` | Select a contact side, link the contacted object or start a hit reaction. |
| `x01_RestoreStartingPosInitStrip` | Restore the saved position and initialize the strip on the linked part. |
| `x01_OscXPosHalveSwing` | Oscillate around the saved x coordinate and damp the motion at each full cycle. |
| `x01_InitStripUpdateFarEnd` | Initialize the strip and update the end attached to the parent. |
| `x01_MoveVertArcReturnPos` | Move in a vertical arc and return to the saved position. |
| `x01_UpdateStripSelectAnimState` | Set the animation index and update the strip for each state. |
| `x01_ApplyOneCycleVertMotion` | Run one vertical movement cycle, stopping early on contact. |
| `x01_ClearAnimIdxStartingStrip` | Clear the animation index when starting the strip, then track the parent. |
| `x01_RotLinkedPairNearCam` | Rotate the linked pair near the camera and reset when both parts leave view. |
| `x01_WiderVariantUsesSignedLow` | Initialize bounds and motion for two object widths. |
| `x01_FollowPlayerFrameHopReset` | Follow the player frame, hop away, and reset when off camera. |
| `x01_SelectMsgFacingReleasePlayer` | Select the message by facing and release the player when it closes. |
| `x01_InitVariantSelectInteractHandler` | Initialize the variant and select an interaction handler from progress. |
| `x01_ShowMsgStageLaunchTarget` | Show the stage message and launch the target toward the player after the second interaction. |
| `x01_FaceTargetMsgModeOpen` | Face the target while the message for the current mode is open. |
| `x01_ActivateTriggerTargetCouldSpawned` | Spawn a trigger target at one of two positions, activating the trigger on success. |
| `x01_CheckProgSpecificTriggerLatch` | Check progress and latch player input near the target. |
| `x01_MovePlayerEventPosWait` | Move the player to the event position and wait for the message to close. |
| `x01_RunOneTwoConversationsRestore` | Run one of two conversations and restore control after the final delay. |
| `x01_TurnPlayerTargetTowardShow` | Turn the player and target toward each other and request an area reload after the message. |
| `x01_ShowEventMsgReturnCtrl` | Open a message and reset the target when the message closes. |
| `x01_LinkTwoTargetsSpawnThirty` | Link two targets and spawn up to thirty children according to progress. |
| `x01_ShakeTargetRaisePlayerPartner` | Shake the target and raise it with the player and partner before changing areas. |
| `x01_StartSpawnTimerOn32` | Arm a spawn delay at 32-unit intervals and track up to two children. |
| `x01_SpawnUpTwoObjsRandomized` | Spawn up to two objects with randomized delays and positions. |
| `x01_JumpSlideSlopeStoppedWait` | Jump, slide along the slope and pause before restarting. |
| `x01_PlayWaitingAnim90Ticks` | Wait for 90 animation ticks and return to state 8. |
| `x01_LaunchObjSpinApplyingGravity` | Launch and spin under gravity. |
| `x01_SpawnCompObjSlideIn` | Spawn a second object and slide in the saved direction until stopped. |
| `x01_FallAdvanceTimedAnimsSwitch` | Apply gravity, advance timed animations and switch to sliding on a downhill slope. |
| `x01_ChooseWaitingWalkingTurningEnds` | Choose between waiting and walking using the eight entries at `func_801155A8`, a data label in the preceding routine’s rodata. |
| `x01_MoveLeftBounceObjContacts` | Move left and bounce on ground contact. |
| `x01_FollowGroundVisAdvanceCam` | Sample the ground angle until visible, then wait for the camera to pass. |
| `x01_FollowSlopeDistinguishBlockedPath` | Follow a slope and distinguish a blocked path from a missing floor. |
| `x01_FallContactAlignGroundChoose` | Fall until contact and select a facing direction. |
| `x01_RotUprightFallingChangeState` | Rotate upright during a fall and change state on landing or a scripted hit. |
| `x01_AdvanceAnimReportRepeatFlagged` | Advance animation frames, reload bounds and report repeats or flagged transitions. |
| `x01_PauseFollowGroundEmitPair` | Pause or start moving, follow the ground and trigger effects near the edge. |
| `x01_AttachPlayerOffsetAnimFrame` | Follow the player animation frame and advance the event when the sprite animation ends. |
| `x01_InitSubtypeSpriteRunRelease` | Initialize the subtype sprite from a table and dispatch its active and release states. |
| `x01_SpawnBurstObjPosBlink` | Spawn a burst, blink for a timer interval and release the linked sprites. |
| `x01_UpdateModelOnContactMove` | Switch models on contact and move the other subtypes as the event advances. |
| `x01_CenterCamScaleUpObj` | Center the camera, enlarge the object and activate its two children. |
| `x01_StartTimedAreaTransOn` | Start a timed area transition on contact and enlarge the sprite. |
| `x01_InitTransObjDrawTwo` | Initialize the transition object and update its two scaled child sprites. |
| `x01_SetUpTwoSubtypesChoose` | Initialize two subtypes and choose the sound level from player height. |
| `x01_StartSpriteRecordParentOffset` | Initialize sprites and save the parent offset for attached subtypes. |
| `x01_DriftInWavePauseRev` | Drift in a wave, pause and reverse until off camera. |
| `x01_AlignPlayerObjHoldCtrl` | Align the player with the sprite and hold the control flags for 250 ticks. |
| `x01_AccelParentBoundsReachingUpper` | Accelerate within the parent bounds and stop at the upper edge. |
| `x01_AltWavingWaitingSlidingParent` | Alternate between wave motion, pauses and vertical slides within the parent bounds. |
| `x01_DispatchSpriteMoveCountCompleted` | Dispatch movement and update the stage counter when the interaction completes. |
| `x01_SpawnLinkedEffectSub5` | Update a linked object and spawn type 1 subtype 5 at the end of the animation. |
| `x01_SelectFallingAnimUpdateVert` | Select the falling animation and update vertical speed and rotation. |
| `x01_ResetActionInactiveLaunchOn` | Reset the current action when inactive and launch on a button press. |
| `x01_StartEffectUpdateMoveAccept` | Start the effect, update movement and accept input after the animation resets. |
| `x01_MoveEnterAction22On` | Move vertically and enter action 22 on contact at either upper corner. |
| `x01_Descend32TicksCheckGround` | Descend for 32 ticks and check for ground until landing. |
| `x01_OnBtnPressResetMove` | Reset movement and release linked objects on a button press. |
| `x01_AreaUpdate` | Run the area callback, check exits and manage timed player transitions. |
| `x01_LerpHeightSlopeSectionArea` | Interpolate the height for each sloped section of the current area. |
| `x01_AppendVisModelColsFive` | Append visible model columns for area IDs 0–4. Area 2 can append two extra ranges before the main range. |
| `x01_ClearCollBoxScaleRot` | Reset the bounds, scale the table angle toward zero, or release the object. |
| `x01_InitBoundsUpdateMotionSubtype` | Initialize bounds and either accelerate vertically or follow the parent by subtype. |
| `x01_ScorePopupUpdate` | Animate six digits and a trailing element, then release the display slot. |
| `x01_ScorePopupInit` | Allocate a display slot and set up the visible digits and palette. |
| `x01_StartDelaySpriteSetUp` | Start a delayed sprite and set up four vertices for subtype 2. |
| `x01_AdvanceHeadingBlinkLast30` | Move along the selected heading and blink during the final 30 ticks. |
| `x01_SpawnUp32ObjsIn` | Spawn up to 32 objects in pairs around the supplied point. |
| `x01_SetSpriteScaleRotPacked` | Set the sprite scale and rotation from the packed parameter byte. |
| `x01_TrySpawnOnAltTicks` | Try spawning a type 0x31 object on alternate ticks and report when the counter reaches 90. |
| `x01_TrySpawnOnAltTicks2` | Use the same spawn logic with a threshold of 120. Both routines count failed allocations. |
| `x01_DrawPosScrollRelCam` | Draw the object at its current position or apply wrapped camera offsets according to subtype. |
| `x01_ClearEntryFlagsUpdateObj` | Clear per-entry flags and update the object using its horizontal camera offset. |
| `x01_BendStripContactPtDamp` | Bend the strip on player contact and damp the oscillation. |
| `x01_SpreadHeightStripJoinAdj` | Spread the selected height along the strip and join neighboring edges. |
| `x01_MovePlayerTargetSpinSpawn` | Travel from the player to a fixed point, spin and start the next event. |
| `x01_ScrollWrap` | Scroll horizontally and wrap the camera-relative height. |
| `x01_SetUpScrollingObjPause` | Initialize the scrolling object and pause its update above the threshold. |
| `x01_OnContactFaceObjStart` | Select the contact check by subtype and set the hit state and facing. |
| `x01_HandleContactTriggerEventB1` | Trigger event 0xB1 once on eligible contact and start the hit response. |
| `x01_SetContactReactCopyScript` | Set the contact reaction or copy the script mode to the affected object. |
| `x01_PlaceAtRotatedOffset` | Position the object at its rotated offset from the reference object. Proposed name: `x01_PlaceAtRotatedOffset`. |
| `x01_UpdatePrimaryObjLinkedPart` | Update the primary object and its linked part, then draw the part if needed. |
| `x01_ResetScriptCtrlOnContact` | Reset script control on contact and advance the affected object on a hit. |
| `x01_RecordReactStrengthChooseAffected` | Record the reaction strength and choose the affected object’s facing. |
| `x01_RunObjUpdate` | Run the object update. |
| `x01_RunObjPairHandlerSecond` | Run the object-pair handler when the second object has subtype zero. |
| `x01_RunObjPairHandlerSecond2` | Run the object-pair handler when the second object has subtype zero. |
| `x01_RunObjPairHandlerClearing` | Run the object-pair handler after clearing the second object flag. |
| `x01_ContactResolveHorizOrTop` | Run the object-pair handler. |
| `x01_ClearScratchCounterOnSuccessful` | Clear the scratch counter on a successful object-pair check. |
| `x01_ClearScratchCounterOnSuccessful2` | Clear the scratch counter on a successful object-pair check. |
| `x01_RunObjUpdate2` | Run the object update. |
| `x01_FollowGroundTipEdgeWait` | Follow the ground, tip over the edge and advance the landing event. |
| `x01_AdvanceObjAnim` | Advance the object animation. |
| `x01_StartFirstEventVariantAnim` | Begin with animation 16, turn twice, accelerate horizontally and rise. |
| `x01_StartSecondEventVariantAnim` | Run the same sequence starting with animation 13. |
| `x01_AltAnimFramesTimeEvent` | Alternate frames, wait for the event flag and run the sequence selected by the object variant. |
| `x01_ObjClose` | Set the object state to 3. |
| `x01_ObjClose2` | Set the object state to 3. |
| `x01_ObjClose3` | Set the object state to 3. |
| `x01_TestProgFlagFF` | Test whether the progress flag is below 0xFF. |
| `x01_ObjClose4` | Set the object state to 3. |
| `x01_NegateTableAngle` | Negate the selected table angle and wrap it to 12 bits. Proposed name: `x01_NegateTableAngle`. |
| `x01_StoreObjPairCheckSucceeded` | Store whether the object-pair check succeeded in byte 0x6A. |
| `x01_ContactOverlapBApplyResponse` | Run the hit reaction when the object-pair check succeeds. |
| `x01_SetFirstObjsStateSecond` | Set the first object’s state and the second object’s flag when the pair check succeeds. |
| `x01_RunHitReactOnSuccessful` | Run the hit reaction on a successful check when the second subtype is zero. |
| `x01_RunHitReactOnSuccessful2` | Run the hit reaction on a successful check when the second subtype is zero. |
| `x01_CopyContactByteOnColl` | Copy the contact byte on collision result 2 when the first object’s flag is set. |
| `x01_RecordCollOffsetMarkNonzero` | Record the collision offset and mark the nonzero-subtype object on contact. |
| `x01_PlaceRelativeToParent` | Position the object relative to its parent. Proposed name: `x01_PlaceRelativeToParent`. |
| `x01_DispatchSubstates12Obj` | Dispatch substates 1 and 2 while the object flag is set. |
| `x01_SetObjsTwoPairsBounds` | Set the object’s two pairs of bounds. |
| `x01_SelectSpritePalDecodeScale` | Select the palette and sprite and decode its packed scale and rotation. |
| `x01_EmitSeriesFallingSpritesBlink` | Spawn falling sprites with varying speeds and lifetimes. |
| `x01_SpawnFallingBlinkEffect` | Spawn a type 0x1F object and start its lifetime timer. Proposed name: `x01_SpawnFallingBlinkEffect`. |
| `x01_SpawnScaleAnimEffect` | Spawn a type 0x2D object with the supplied subtype and position. Proposed name: `x01_SpawnScaleAnimEffect`. |
| `x01_SetSecondObjsHitState` | Set the second object's hit state and facing after the collision check. |
| `x01_SetHitStateStartSubtype` | Set the hit state and start the subtype-zero message when applicable. |
| `x01_StartMarkedHitReactFirst` | Start the marked hit reaction when the first object is ready. |
| `x01_AdvanceObjsPlaySfxOn` | Advance both objects and play a sound on the eligible overlap. |
| `x01_RecordContactSubtypeZeroObj` | Record contact with a subtype-zero object and copy the facing as bit 1. |
| `x01_AmbientSound` | Occasionally play the area sound, with volume based on player height. Proposed name: `x01_AmbientSound`. |
| `x01_CheckPlayerOverlapEventPlayer` | Check player overlap while the event is active and the player can interact. |
| `x01_SpawnAltSpritesMoveRot` | Spawn alternating sprites and rotate each as it moves along an arc. |
| `x01_InitAltRotEffect` | Initialize a type-0x3D object and start its selected animation. |
| `x01_RecordContactRelOffsetsSubtype` | Record the contact and relative offsets for a subtype-six object. |
| `x01_InitScaleSpriteAdvanceAnim` | Initialize the scaled sprite and advance when its animation finishes. |
| `x01_SetSubtypeBoundsUpdateObj` | Set subtype bounds, update the object, or release it. |
| `x01_AccelerateUp` | Reset vertical speed or apply upward acceleration up to the speed limit. Proposed name: `x01_AccelerateUp`. |
| `x01_EnableAreaEventPlayerIn` | Enable the area event when the player is in range and presses the required input. |
| `func_801319D0` | Attempt seven indexed spawns, consuming an offset pair on each successful allocation. |
| `x01_UpdateFallingTurningPlatCarry` | Initialize from a coordinate table, update vertical and horizontal movement, and carry the player on contact. |
| `x01_InitSpriteAdvanceStateAnim` | Initialize the sprite and advance its state when the animation ends. |
| `x01_UpdatePlatAnimVariant` | Dispatch the moving or animation-only variant by subtype. |
| `x01_SetSubtypeAnimCollBounds` | Set the subtype animation and collision bounds, then update or release the sprite. |
| `x01_InitCollBoundsUpdateSprite` | Initialize collision bounds and update the sprite while its progress flags permit. |
| `x01_ArmAreaEventPlayerNear` | Arm the area event when the player is near its target and presses the required input. |
| `x01_InitInteractUpdateProgPermits` | Initialize the interaction and update it when progress permits. |
| `x01_AdvanceFallEnterLandingState` | Advance the fall and enter the landing state on contact. |
| `x01_SpawnAreaObjsUpdateProg` | Spawn objects at the supplied position according to area and progress flags. |
| `x01_UseOriginalAngleAddPerpendicular`, `x01_UseOriginalAngleAddPerpendicular2` | Run the object-pair check and add a perpendicular check for nonzero subtypes. |
| `x01_RetryFailedCheckPerpendicularAngle`, `x01_ReturnPairCheckResultRetrying` | Retry a failed pair check at a right angle for nonzero subtypes. The latter returns the result. |
| `x01_SpawnNumberedStageActor` | Spawn a type 0x16 object if its number is nonzero and its progress bit is clear. |
| `x01_SpawnStageModelActor` | Spawn a type 0x16 object and select its model and animation by area. |
| `x01_InitSpriteInProgModes` | Initialize the sprite when progress is 1 or 2. |
| `x01_SpawnTwoSubtypeActor` | Spawn a type 0x17 object in state 2 and copy the player facing bit. |
| `x01_SpawnTargetAreaTriggerProg` | Spawn a type 0x16 target for the first input trigger. |
| `x01_SpawnTriggerTargetLinkSecond` | Attempt two spawns and link the second object to the first. |
| `x01_SpawnItem19` | Spawn item 19 with the supplied position, variant and X velocity. Proposed name: `x01_SpawnItem19`. |
| `x01_CheckFacingFlagProbeRot` | Check the facing flag and probe at the rotated 16-unit offset. |
| `x01_SetBoundsModelAnimUpdate` | Initialize the bounds, model and animation, then update or release the object. |
| `x01_AdjustAngleByte69Set` | Adjust the angle when byte 0x69 is set, otherwise run the collision probes. |
| `x01_SelectEventHandlerTwoProg` | Select the event handler from the two progress bytes. |
| `x01_InitFirstInputTriggerRun` | Initialize the first input trigger, run its event when armed, or release it. |
| `x01_InitSecondInputTriggerRun` | Initialize the second input trigger, run its event when armed, or release it. |
| `x01_InitDispatchEventReadyRelease` | Initialize the task, dispatch the selected event when ready, or finish and release it. |
| `x01_InitTaskUpdateProgIncomplete` | Initialize the task, update while progress is below 255, or finish and release it. |

All other functions in this file are still `INCLUDE_ASM`.

## Input-triggered events

`x01_SpawnTargetAreaTriggerProg` and `x01_SpawnTriggerTargetLinkSecond` advance the trigger to state 1
when progress permits, even if allocation fails. Otherwise they select
state 3. The second initializer attempts both allocations independently.
If only the second succeeds, its parent pointer is null.

`x01_ArmAreaEventPlayerNear` and `x01_EnableAreaEventPlayerIn` check player position and mode on
every call. Once those checks pass, an armed trigger returns 1 without
reading pad input. To arm a trigger for the first time, both require
`g_PlayerControlMode == 1` and at least one bit shared by the pressed-button
word at `0x1F8001FC` and the mask at `0x1F8003C4`. Arming sets
`g_EventLocked` and `g_PlayerStatusFlags` to 1.

- `x01_ArmAreaEventPlayerNear` uses `X01Trigger.armed`. It requires
  `g_EvALostChild < 2`, bit `0x100` clear in `g_AbilityFlags`, and player
  phase 1. It checks a height window and a horizontal window relative
  to the target object's integer X.
- `x01_EnableAreaEventPlayerIn` uses `Obj.unk2C`. It requires `g_InfoCarriedItemState` in
  1–3, horizontal position in 2733–2796, and `g_PlayerY >= -271`.

Both require a nonzero `g_PlayerHitFlag` before consulting the armed state.

## Visible model columns

`x01_AppendVisModelColsFive` converts horizontal offsets into column indices by dividing
by 80. The model file starts with a count byte, followed at offset 4 by
an array of offsets relative to the file. Area 2 appends columns 33–62
within its visible range, optionally adds columns starting at 63, then
appends the visible columns from 0–32. The caller must supply an area ID
from 0 through 4 because the switch leaves the bounds unset otherwise.

## Indexed sprite spawns

`func_801319D0` makes seven allocation attempts. Each successful
allocation sets kind `0x21` and uses the attempt index as the subtype.
It consumes the next signed X/Y offset pair from `x01_spawnOffsets`,
adds it to the supplied X and Y, and writes the resulting coordinates
and the supplied Z as 16.16 values.

A failed allocation still advances the attempt index. It leaves
the offset pointer at the next unused pair, so the subsequent
successful spawn can have a subtype higher than its offset pair index.

## Climbing a rotating segment

`x01_ClimbRotSegReleaseOn` projects a contact point from the segment angle and the
object's facing. Segment mode 2 adds a quarter turn before the projection.
At a half turn the facing bit determines which projection to use.
`x01_ReturnPairCheckResultRetrying` tests the resulting point at offsets `0xE8` and `0xEA`.

The two facing branches repeat the upper projection. On the opposite side
each branch masks and reverses the angle before joining the shared
projection. Joining either path earlier makes GCC 2.7.2 merge the branches
before scheduling the angle arithmetic. Keeping the sine result in `v0`
until the next projection also avoids an extra copy.

## Wave motion

`x01_AltWavingWaitingSlidingParent` selects one of four rows in `x01_animVelTable`. The first
halfword gives the horizontal speed and the second gives the vertical
amplitude. Subtracting `obj->unk74 * -1` from the row pointer keeps the
table base first in GCC 2.7.2's address calculation. Ordinary indexing
and unary negation both reverse the operands.

## Bounce recovery

`x01_JumpBackwardsSpinBouncesResume` reads the phase before the facing, increments the phase
byte and reverses the facing. A separate motion pointer for each bounce
leaves the saved state pointer in `s3` for the angle and remaining count.

All three recovery paths select frame 5 and use `x01_frameAnimC`. Each path
repeats the recovery sequence and puts the frame pointer assignment in
its own `do ... while (0)` block. A shared recovery label makes GCC merge
the landing paths too early. Keeping the blocks separate lets GCC store
frame 5 through the object pointer and schedule the angle update in the
jump delay slot on both interrupted landings.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x01`.

| Enclosing routine | Internal split |
|---|---|
| `x01_ClearCollBoxScaleRot` | `func_8011700C` |
| `x01_SetUpSixAnimVariants` | `func_80119404` |
| `x01_BuildLinkedPathSwingPts` | `func_8011B91C` |
| `x01_AdvancePtAngleRemainsLimit` | `func_8011C730` |
| `x01_TiltContactSlowStopCenter` | `func_8011CF9C` |
| `x01_StartEffectUpdateMoveAccept` | `func_80120ECC` |
| `x01_FollowRotLinkMoveUp` | `func_80121F54` |
| `x01_ClimbRotSegReleaseOn` | `func_80122538` |
| `x01_CheckLaunchInputReturnMove` | `func_80122E44` |
| `x01_JumpBackwardsSpinBouncesResume` | `func_8012D3D8` |
