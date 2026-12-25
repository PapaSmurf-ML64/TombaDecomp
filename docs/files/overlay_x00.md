# Overlay `x00`

Area overlay. Its 11 local source files under `src/overlays/x00/` own their switch tables. The local code begins at `x00_AdjustOffsetPosInArea`, previously classified as data. Refresh with `python3 tools/sync_overlay_src.py x00`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `common_ApproachLinkedStopJp` | Approach the linked object along both axes and stop on contact. |
| `x00_LaunchObjSlowHorizMove` | Launch the object, slow its horizontal movement on contact and reset after animation. |
| `x00_RotFacingUpdateContactStates` | Rotate according to facing, update contact states and accelerate while unsupported. |
| `x00_FollowLinkedObjFixedOffset` | Follow the linked object with a fixed offset or a timed sequence of offsets. |
| `x00_SpawnCounterOrFallingSprite` | Spawn type 3 at the original position or type 2 at the player position, then release. |
| `x00_LaunchSpriteDetectLandingWait` | Launch the sprite, wait for landing and resume the active state after a delay. |
| `x00_StartOscSpriteItem7E` | Oscillate the sprite for item 0x7E and reset the counters for slot zero. |
| `x00_LaunchObjOnContactFollow` | Launch on contact, update the camera and damp each bounce. |
| `x00_MoveGroundChooseJumpPause` | Move along the ground and select a jump, pause or animation at the movement limits. |
| `x00_WaitNearCamLinkPlay` | Follow a linked object and start two animations after waiting near the camera. |
| `x00_AccelBrakePastCamMargin` | Accelerate, brake beyond the camera margin and turn after a delay. |
| `x00_AltShortRunsInOpp` | Alternate short runs in opposite directions while in range and choose whether to repeat. |
| `x00_LandWaitNearCamWalk` | Land, wait near the camera and then walk or select an action by subtype. |
| `x00_AdvanceOnContactNotifyLagging` | Advance stages on contact, notify a lagging child and scatter effects before removal. |
| `x00_AltCheckingPlayerFourObj` | Alternate contact checks between the player and the four object slots. |
| `x00_DrawFrameTransQuadExpand` | Build and submit a translucent textured quad with the current frame's margins. |
| `x00_SubmitTexQuadExtendRight` | Submit the textured quad and optionally extend its right edge with a white quad. |
| `x00_LandOnSlopePushObj` | Resolve contact with the top or underside of a slope. |
| `x00_HandleSlopeContactCopyLow` | Handle sloped contact and copy the low byte of unk2C on landing for nonzero variants. |
| `x00_ResolveContactLinkedGroupIncluding` | Separate the pair or activate the linked group on contact from above. |
| `x00_LandOnSlopeSecondObjs` | Interpolate the slope height and land on it. |
| `x00_PushObjsHorizEdgeSlope` | Interpolate the slope position at the contact height and push the object sideways. |
| `x00_ResolveSubtypeTwoCollLeft` | Resolve subtype-two contact at the left edge, top or underside. |
| `x00_LandWaitCamLimitsResuming` | Wait near the camera after landing and resume movement after a delay. |
| `x00_ChooseContactTestVariantNotify` | Select the contact check by variant and notify the affected objects. |
| `x00_InitSpriteDispatchMoveAnim` | Initialize the sprite and dispatch motion, animation and removal. |
| `x00_TestLeadingEdgeInclineLimit` | Probe along the current incline and return a distinct limit result for subtype nine. |
| `x00_JumpSpawnLandingEffectRestore` | Jump, optionally spawn a landing effect and restore the saved action after a delay. |
| `x00_RotFallTwoBouncesResume` | Rotate through a fall and two bounces, then resume the saved action. |
| `x00_RunJumpSlideStopChoose` | Run into a jump, slide to a stop and choose a new action after a rest. |
| `x00_JumpBackwardSpinOnRebound` | Jump backward, spin on the rebound and recover through three poses. |
| `x00_WalkPauseRandAnimsChoose` | Walk, pause for random animations and choose a new action or jump in range. |
| `x00_WaitInCamRangeLanding` | Wait in camera range after landing and select a timed animation sequence by depth. |
| `x00_ChooseDelayShortWalkX` | Choose a delay, a short walk around the saved X coordinate or a jump. |
| `x00_MoveFrameOffsetsAdvanceNonterminal` | Advance the animation and mirror the frame's horizontal offset according to the facing flag. |
| `x00_PatrolEnemy` | Patrol, check for the player and return to the starting position while snapping to nearby depth lanes. Proposed name: `x00_PatrolEnemy`. |
| `x00_RepeatAnimThirteenChooseNext` | Repeat animation thirteen and use player distance and random rolls to choose the next action. |
| `x00_CoordPlayerMoveDialogLinked` | Coordinate player movement, dialogue and animation changes with the linked actor. |
| `x00_RunCycleAnimNpcDialog` | Select the type-0x14 dialogue from progress flags and wait between messages. |
| `x00_RunApproachEnemyDialog` | Update the type-0x15 event and choose the dialogue and actor animations. |
| `x00_SetUpLinkedPartsSelect` | Initialize three linked parts and dispatch motion based on proximity and contact. |
| `x00_SwingLinkedPartsLowerRot` | Swing the linked parts and lower them to the target height before the final spin and release. |
| `x00_FacePlayerWaitHopRelease` | Face the player, choose whether to wait or hop, and release past the boundary in area zero. |
| `x00_StretchJumpingSpriteBounceAgain` | Stretch and rotate the jumping sprite, bouncing again when the player is close. |
| `x00_RevSwingSmallerStepsOn` | Reduce the swing speed at each reversal. |
| `x00_SwingPlayerObjTogetherLowering` | Move the object and player through a shared swing before lowering the object. |
| `x00_DiveTowardPlayerCarryContact` | Dive toward the player, carry them after contact and release them before rising. |
| `x00_DispatchFlightHitReactsAlt` | Dispatch flight and hit reactions and alternate VRAM slots on frame changes. |
| `x00_InitFourVtxSpriteRestore` | Initialize the four-vertex sprite and restore its shape after contact. |
| `x00_InitUpdateLinkedModelChild` | Initialize the linked parts and apply the parent's matrix and subtype rotations. |
| `x00_BlendThreeModelPairsOvershoot` | Blend three model pairs with a final overshoot, then restore the first model. |
| `x00_MovePlayerTowardObjLift` | Guide the player into position and update the linked parts' phases. |
| `x00_CycleVertexColors` | Cycle four vertex colors per primitive using a grouped palette table. Proposed name: `x00_CycleVertexColors`. |
| `x00_SpawnSixPartsZTrigger` | Spawn a six-part row along Z and trigger the parts on contact changes. |
| `x00_SyncLinkedPartsStartSix` | Synchronize linked object states and start six motion sequences. |
| `x00_DrawNearLayerCyclePal` | Draw with camera offsets and cycle the palette every 15 frames. |
| `x00_ToggleContactAnimsSoundsSpawn` | Alternate contact sounds and animations, then spawn six sprites. |
| `x00_CheckScoreThreshHoldEvent` | Check the score threshold, trigger the event and clear the wait flags after the timer expires. |
| `x00_SaveInitPosDrawCam` | Save the initial position and draw with camera-relative parallax. |
| `x00_DrawFarLayerWrappingVariant` | Wrap the horizontal offset for variant zero of the distant layer. |
| `x00_AreaUpdate` | Select area callbacks and update camera, event and exit states. Proposed name: `x00_AreaUpdate`. |
| `x00_ScorePopupInit` | Allocate a display slot, split the value into digits and stagger their animation delays. Proposed name: `x00_ScorePopupInit`. |
| `x00_TriggerAreaZeroEventPan` | Trigger the area-zero event, pan toward two limits and restore the previous camera range. |
| `x00_AppendModelColumns` | Append visible model columns. In areas four and five the all-parts path leaves the append range unset. Proposed name: `x00_AppendModelColumns`. |
| `x00_ScorePopupUpdate` | Animate six digits and the trailing display element, then release the display slot. Proposed name: `x00_ScorePopupUpdate`. |
| `x00_AdvanceRotTimerPhaseVariant` | Advance the rotation or timer phase selected by the variant. |
| `x00_SpawnGroupFourObjsAnim` | Spawn four objects near the source on frame 0xBD. |
| `x00_OnContactReduceMagnitudeValues` | Reduce the magnitude of values outside the signed 256-unit range on contact. |
| `x00_AdvanceAnimApplyFramesBounds` | Advance an animation and apply its frame bounds and duration. |
| `x00_CheckGroundContactUpdateTilt` | Clamp ground tilt and save the contact index. |
| `x00_SetAreaSpecificPrioritySpawn` | Set area priority and spawn objects according to the current flags. |
| `x00_WaitAnimDispatchReleaseItem` | Wait for the item animation, dispatch by subtype or release the item. |
| `x00_ApplyTypeSpecificContactChanges` | Apply type-specific contact changes and set the second object's reaction state. |
| `x00_ApplyContactRespTurnTarget` | Select a hit reaction and respond with the opposite facing. |
| `x00_EmitTypeSpecificEffectOn` | Apply a hit effect to an eligible pair of objects. |
| `x00_TransferFacingPendingHitLinked` | Transfer facing and a pending hit to a linked target. |
| `x00_LaunchAccelDownwardRotFacing` | Accelerate downward and rotate according to facing. |
| `x00_FallSpawnEffectFollowGround` | Fall, spawn an effect and follow the ground through a sequence of poses. |
| `x00_DrawSpriteParts` | Draw scaled, rotated sprite parts and mirror them according to facing. Proposed name: `x00_DrawSpriteParts`. |
| `x00_ReboundHitWaitOnGround` | Rebound, wait on the ground and return to the active state. |
| `x00_DetachThreeTiltCyclesBounce` | Follow a linked object through three tilt cycles, detach and bounce twice. |
| `x00_DispatchSubtypeMoveHandlersShake` | Dispatch subtype and movement handlers, shake on request and spawn the next object. |
| `x00_FallGroundCycleRandMovements` | Fall, choose random movement patterns and update event flags on completion. |
| `x00_FollowLinkedObjsPosCounter` | Track a linked object's position and counter its rotation. |
| `x00_StartAnimUpdateGroundTilt` | Animate and update ground tilt. |
| `x00_SpawnRandomlyFacingObjOne` | Spawn an object with random facing one priority below the player. |
| `x00_CountDownEventRestorePlayers` | Run the event timer and restore the player's movement state. |
| `x00_PosSpriteRelCamCycle` | Position the sprite relative to the camera and cycle palettes for types 1 and 3. |
| `x00_AdjustThreeChildAnglesContacts` | Adjust three child angles based on contacts and elapsed time. |
| `x00_AdjustThreeLinkedAnglesContact` | Adjust the object and two linked angles based on contacts and elapsed time. |
| `x00_AdjustThreeAnglesStartingSecond` | Adjust three angles starting at the second child according to contact and time. |
| `x00_RotSubtypeTriggerSeqVis` | Rotate the visible object according to its subtype and trigger state. |
| `x00_StoreLinkOffsetsRotChain` | Store link offsets and rotate the chain from the parent in response to contact. |
| `x00_SwingLinkedObjsTblAngles` | Swing successive links through table angles and restart the motion on contact. |
| `x00_ChainSwing` | Start a two-axis swing on tip contact and reduce the amplitudes as the links rotate. Proposed name: `x00_ChainSwing`. |
| `x00_StartRotSeqContactTip` | Select rotation tables from tip contact and apply each link’s transform. |
| `x00_ChainRotate` | Rotate linked objects from pitch and roll sequences and set the event flag after contact. Proposed name: `x00_ChainRotate`. |
| `x00_SelectTwelfthModelEventFlag` | Select the twelfth model when the event flag is set, then update or release it. |
| `x00_LowerSprite240UpdatesRestore` | Lower the sprite over 240 updates and restore the player’s movement state. |
| `x00_AnimLargeSpriteTimerExpires` | Animate the enlarged sprite until its timer expires or it leaves view. |
| `x00_DecodeSubtypePalScaleAngle` | Read the palette by subtype and decode the scale and angle from one byte. |
| `x00_OpenEventMsgWaitFinish` | Open a message and clear the event flags once it finishes. |
| `x00_DispIdxMsgOnSide` | Place the indexed message according to the player's screen position. |
| `x00_UseMsgZeroFirstEvent` | Select message zero for the first stage and the indexed message otherwise. |
| `x00_PosChildDispatchSubtypeUpdate` | Position a child and dispatch the subtype update. |
| `x00_PosChildUpdateBounds` | Place a child along the rotation and update the bounds. |
| `x00_ApplyHorizOffsetVertOsc` | Offset the child horizontally and apply the vertical oscillation. |
| `x00_ProjectSignedDistTwoSteps` | Project the signed distance two steps ahead of the current rotation. |
| `x00_ProjectSignedDistRotUpdate` | Project the signed distance at the current rotation and update the bounds. |
| `x00_TurnTriggerRegionResetEvent` | Turn inside the trigger region and reset when the event flag is set. |
| `x00_InitSpriteRotLowerRelease` | Initialize the sprite, then rotate and lower it before release. |
| `x00_StartShortJumpRepeatLonger` | Move the sprite through a short jump, then repeat longer jumps after each landing. |
| `x00_JumpPlayerApproachesMoveFixed` | Jump when the player approaches, then move to the event position and set the progress flag. |
| `x00_RunApproachEnemyEvent` | Initialize the type-0x15 sprite and dispatch its approach, animations and jumps. |
| `x00_ShiftVtxLikeLinkedPart` | Apply the same contact displacement to the object and its parent only. |
| `x00_SlowRevRotAccelIn` | Alternate between slowing the rotation and accelerating it in the opposite direction. |
| `x00_FollowParentRotFirstPart` | Follow the parent, rotate the first part and expand its bounds at rest. |
| `x00_RotSecondPartPlaySfx` | Rotate the second part and play a sound when the angle returns to zero. |
| `x00_RepeatAnimSixThreeTimes` | Run animation six three times before choosing another action. |
| `x00_RepeatAnimSevenSfxRestart` | Repeat animation seven with an optional sound at each restart. |
| `x00_InitBoundsResetAnimAction` | Set up the bounds or reset the animation for the selected action. |
| `x00_ShiftLinkedVtxOnContact` | Shift linked vertices on contact and restore them over time. |
| `x00_LoadFourSpriteVtxDispatch` | Load four sprite vertices and dispatch motion by subtype. |
| `x00_AltVtxOffsetsRevHoriz` | Alternate the vertex offsets while accelerating the sprite horizontally between speed limits. |
| `x00_AdjustOffsetPosInArea` | Adjust the offset by position in area one or by a flag in area five. |
| `x00_ChooseAreaThreePathPos` | Switch paths at two coordinate thresholds in area three and run the default update elsewhere. |
| `x00_OffsetFourVtxMoveX` | Offset four vertices vertically and move their horizontal coordinates in opposite pairs. |
| `x00_SlideSpriteLeftEventReturn` | Slide the sprite left during the event and return to the saved position. |
| `x00_SetSubtypeMotionAnimFall` | Initialize the subtype motion and animation, then fall until ground contact. |
| `x00_SpawnSixFallingSprites` | Spawn six horizontally spaced type-2 sprites, alternating their height. |
| `x00_InStageZeroSwitchFirst` | Check the first type-2 subtype-1 sprite against the contact bounds in stage zero and trigger state 2 on overlap. |
| `x00_InitCounterSpriteAdjust` | Initialize the type-3 sprite, adjust its counters and check for contact in variant one. |
| `x00_CheckPlayerTargetLatchInteract` | Check player position against the current type-0x14 target and latch the interaction. |
| `x00_CountAvailableEventTriggersRemember` | Count available triggers and record the active type-0x15 target. |
| `x00_TriggerTwoDelayedMsgEvents` | Trigger two delayed type-0x59 spawns and release the event task. |
| `x00_LaunchSpriteChangeAnimOn` | Launch the sprite and change its animation on ground contact and landing. |
| `x00_FollowPlayerFrameOffsetsLaunch` | Position the sprite relative to the player and handle area-specific jumps, landings and release. |
| `x00_SpawnFollowingLaunchEnemy` | Create a type-0x12 sprite facing the same way as the player. |
| `x00_SetUpSpriteCycleAnim` | Cycle the sprite animation, handle its launch sequence and release it. |
| `x00_IdenticalCasesOriginalSwitch` | Choose a random animation and run it for 32 or 64 updates. |
| `x00_SpawnFivePartsTriggerTogether` | Spawn five parts, retain the last twice and trigger the group after a delay. |
| `x00_RunEvent33VariantOne` | Run event 0x33 for variant one, then advance the parent after a delay. |
| `x00_MoveGroundTransferPosAngle` | Move along the ground and transfer the position and angle to the player. |
| `x00_AdvanceRotSpawnOffsetSprite` | Rotate the object and spawn an offset type-0x31 sprite every eight updates. |
| `x00_DelayPairOffsetEffectsBlink` | Trigger two offset effects, then blink before release. |
| `x00_CtrlPartSeqRotChild` | Control the part sequence and synchronize the rotating child with the parent. |
| `x00_InitDrawOrbitGroup` | Initialize the type-9 group, dispatch the subtype update and release each sprite after the event. |
| `x00_SpawnOrbitGroup` | Spawn a type-9 parent, its companion and four orbiting sprites. |
| `x00_SpawnFourOscSpritesLarger` | Attempt four sprite spawns with progressively larger horizontal and vertical radii. |
| `x00_AnimInRangeAttemptType` | Trigger an animation in range, attempt a type-2 spawn and wait before retrying. |
| `x00_FollowParentThreeOsc` | Oscillate on three axes around a parent and inherit its scale. |
| `x00_MoveOrbitGroupEvent` | Move the group through the player event or copy the parent’s movement, then apply oscillation. |
| `x00_DelayMoveSpriteUpwardAlt` | Delay the sprite, then oscillate its drift and rotation for up to 120 updates. |
| `x00_CarryPlayerTwoEndptsAnim` | Move the player and the linked sprite between endpoints, change their animations and release the event. |
| `x00_SetUpThreeLinkedArea` | Set up three area objects and store their pointers unless progress disables the event. |
| `x00_RunTwoVertMotionCycles` | Run two vertical motion cycles, wait, then reverse direction. |
| `x00_DispatchPairedEventMoveLeft` | Dispatch the paired event, then move left with a vertical oscillation. |
| `x00_CreateCompSpriteRunEvent` | Create the companion sprite and advance the event while visible. |
| `x00_InteractionScript` | Run the interaction script for movement, dialogue, fades and health recovery. Proposed name: `x00_InteractionScript`. |
| `x00_TurnTowardCamSteeringBack` | Steer toward the camera and return toward a fixed point after leaving the bounds. |
| `x00_SpawnTwoCounterSprites` | Spawn both type 3 variants at the same coordinates. |
| `x00_SpawnAnimPickupItem` | Spawn a type 0xC object using the supplied integer coordinates and current area. |
| `x00_UploadTexture` | Clear a VRAM slot and upload the selected texture and palette. Proposed name: `x00_UploadTexture`. |
| `x00_InitSpriteAdvanceAnimRelease` | Initialize the sprite, advance its animation and release it when finished. |
| `x00_SpawnThreeRisingDriftEffects` | Attempt three type-0xB spawns along a diagonal with random variants and timers. |
| `x00_RunLaunchSeqEventCtrl` | Launch the sprite and accelerate it downward until inactive. |
| `x00_CheckProgInitSpriteUpdate` | Check progress, initialize the sprite and update it by subtype. |
| `x00_SpawnCycleAnimNpc` | Spawn a type-0x14 object at a position selected by progress flags. |
| `x00_LinkTargetStartContactReact` | Link the target or start the contact reaction according to the hit result. |
| `x00_ResolveContactSlopeFloorLower` | Resolve contact with the sloped floor or lower wall. |
| `x00_AnimPairedObjsAdvanceEvent` | Animate the paired objects and advance the event once the player is ready. |
| `x00_SetSubtypeZeroBoundsAlign` | Set subtype-zero bounds and align the sprite with the player. |
| `x00_InitCfgObjDispatchUpdate` | Initialize the configured object and dispatch by subtype and variant. |
| `x00_RecordContactTargetLiesFacing` | Record the contact when the target lies within the facing-side bounds. |
| `x00_RestartSpriteAnimPlayerState` | Restart the sprite animation when the player state matches its variant. |
| `x00_InitSpriteInTwoSteps` | Initialize the sprite in two steps, then update or release it. |
| `x00_LinkAffectedObjAdvanceObjs` | Link the affected object and advance both objects’ reaction states. |
| `x00_InitSpritePlaySfxUpdate` | Initialize the sprite and play its sound, then update or release it. |
| `x00_SetSpritePalAnimUpdate` | Set the sprite palette and animation, then update or release it. |
| `x00_OnHitCopyFacingFrame` | On a hit, copy facing and frame information to the affected object. |
| `x00_RecordContactSetLinkedObjs` | Record contact and set the linked object’s reaction and facing. |
| `x00_RecordContactSetUpLinked` | Record a contact and set up the linked object’s facing and trigger. |
| `x00_FlagsStepTo80` | Move the flags value one step toward 0x80. Proposed name: `x00_FlagsStepTo80`. |
| `x00_IncreaseFlagsValueAlready8F` | Increase the flags value unless it is already 0x8F. |
| `x00_MoveFlagsValueOneStep` | Move the flags value one step toward 0x87. |
| `x00_MoveFlagsValueOneStep2` | Move the flags value one step toward 0x83. |
| `x00_IncreaseFlagsValueTwoCapped` | Increase the flags value by two, capped at 0x8F. |
| `x00_IncreaseFlagsValueTwoCapped2` | Increase the flags value by two, capped at 0x87. |
| `x00_ContactSeparateMinAxis` | Run the object-pair handler. |
| `x00_ContactSeparateMinAxis2` | Run the object-pair handler. |
| `x00_ContactClassifyTopIfNoChild` | Run the object-pair handler when the second object has no child. |
| `x00_ContactSeparateSideOrTop` | Run the object-pair handler. |
| `x00_ContactStatefulClearScratch` | Clear the scratch counter on a successful object-pair check. |
| `x00_CopyParentsLowRotByte` | Copy the parent’s low rotation byte into the object. |
| `x00_CopyParentsLowRotByte2` | Copy the parent’s low rotation byte into the object. |
| `x00_Nop` | Return immediately. |
| `x00_PlayerReachedThreshold` | Test whether the player reached the position threshold. Proposed name: `x00_PlayerReachedThreshold`. |
| `x00_ObjClose` | Set the object state to 3. |
| `x00_ObjClose2` | Set the object state to 3. |
| `x00_ObjClose3` | Set the object state to 3. |
| `common_AttachAndPlayAnimJp` | Play the object effect and trigger the effect at its position. |
| `x00_SelectObjPairHandlerOn` | Select the object-pair handler based on whether the second object has a child. |
| `x00_DispatchUpdateSubstates01` | Dispatch the update for substates 0 and 1. |
| `x00_SelectObjPairHandlerType` | Select the object-pair handler by type when the second object has no child. |
| `x00_ActivateSecondObjOnOverlap` | Activate the second object on overlap unless the first has type 8. |
| `x00_ClearScratchCounterOnSuccessful` | Clear the scratch counter on a successful check when the second object has no child. |
| `x00_ClearScratchCounterOnSuccessful2` | Clear the scratch counter on a successful check when the second object has no child. |
| `x00_SpawnAnimReleaseEffect` | Spawn a type 8 object at the supplied integer coordinates. Proposed name: `x00_SpawnAnimReleaseEffect`. |
| `x00_UpdateSubtypeZeroObjTwo` | Update the object and its two distinct child parts when its subtype is zero. |
| `x00_UpdateSubtypeZeroObjPropagate` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x00_UpdateSubtypeZeroObjPropagate2` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x00_UpdateSubtypeZeroObjPropagate3` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x00_UpdateSubtypeZeroObjPropagate4` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x00_EnterState2OnSix` | Enter state 2 on the six objects referenced by the controller. |
| `x00_SetTimerAreaProgConds` | Set the timer when the area and progress conditions hold. |
| `x00_OnOverlapUpdateLinkedObjs` | On overlap, update the linked objects and trigger the second object’s state. |
| `x00_SpawnBlinkSpriteEffect` | Spawn a type 0x44 object with the specified variant and coordinates. Proposed name: `x00_SpawnBlinkSpriteEffect`. |
| `x00_SelectSecondObjsFacingContact` | Select the second object’s facing from the contact result. |
| `x00_SpawnEffect7` | Spawn a type-7 effect at the supplied position and inherit its parent’s timer. Proposed name: `x00_SpawnEffect7`. |
| `x00_MarkContactOverlapSubtypeOne` | Mark contact with an overlapping subtype-one object. |
| `x00_RunContactReactUpdateFacing` | Run the contact reaction and update facing for eligible object types. |
| `x00_UpdateCollFlagsStartEffect` | Update the collision flags and start an effect on an eligible hit. |
| `x00_OverlapObjsFlagSideHit` | Separate overlapping objects and flag a side hit or landing. |
| `x00_LinkTargetUpdatePlayerObj` | Link the target or update the player and object reactions on contact. |
| `x00_RecordSideContactTwoColl` | Record the side of contact when the two collision boxes overlap. |
| `x00_InitSpriteEventFlagPermits` | Initialize the sprite when its event flag permits, update it, or release it. |
| `x00_RandomByCameraDist` | Pick a random entry from a table based on distance from the camera. Proposed name: `x00_RandomByCameraDist`. |
| `x00_ChooseNextActionAnimTimer` | Choose the next action when the animation timer expires, with an override when the player is in range. |
| `x00_SetContactReactObjMode` | Set the contact reaction according to the object mode and hit result. |
| `x00_InitVertMotionAdvanceColl` | Initialize the vertical motion and advance it until the collision check succeeds. |
| `x00_SetSubtypeAnimRunSubtype` | Initialize the subtype animation, run the subtype-zero update when active, or release the sprite. |
| `x00_Start128TickRotDescent` | Rotate and descend for 128 ticks after the player reaches substate 5. |
| `x00_SpawnApproachEnemyTarget` | Spawn a type-0x15 target when the progress count is below six. |
| `x00_InitTaskRunUpdatePlayer` | Initialize the task, update after the player reaches the X threshold, or finish and release the task. |
| `x00_InitTaskRunUpdateReady` | Initialize the task, update when ready, or finish and release it. |
| `x00_SpawnTargetRunEventReady` | Spawn the target, update when ready, or finish and release the task. |

All other functions in this file are still `INCLUDE_ASM`.

## Sprite alignment and paired animation

`x00_SetSubtypeZeroBoundsAlign` initializes only subtype zero. It sets the bounds and
clears all three rotation fields, assigns the layer from
`g_PlayerDepth + 1`, copies the player's integer coordinate from
`g_PlayerZRef` into the position referenced by `unk44`, and advances
the object state.

`x00_AnimPairedObjsAdvanceEvent` uses `unk90` for the child and `unk6` for the
paired animation substate. It saves the initial Y and starts the
child six units to the left. Substates 1 and 2 update both animations
and use the low byte of the phase in `unk88` to offset the parent's
Y from its saved value.

Substate 1 enters substate 2 and sets `unk20` to 40 when the halfword
starting at player offset `0x04` equals 5 and both `g_PlayerHitFlag` and
`g_PlayerBrightness` are nonzero. Substate 2 checks `unk69` before switching
the child's animation and advancing the parent's event state.

Substate 3 advances the parent animation, increases the phase by
four up to 512, and takes the absolute value of the resulting
vertical offset. It adds that offset to the old baseline in
`unk7C` to set the current Y, then checks the incremented baseline
against `unk7E`. If the incremented baseline is below that limit,
it sets the baseline to the limit, stores current Y plus 16 as the
new limit, and returns to substate 2.

## Vertical motion and contact

`x00_DispatchUpdateSubstates01` calls `x00_InitVertMotionAdvanceColl` while `unk5` is zero.
The motion handler initializes the animation, saves integer X and
Y in `unk80` and `unk82`, and selects vertical speed −1024 for
kind zero or 128 otherwise.

Substates 1 and 2 advance the animation, apply the speed to the
fixed-point Y coordinate, and add 32 to the speed. Substate 1
advances once the updated speed is positive. Substate 2 probes
at the current X and integer Y plus `16 - 16 * unkC`. On a
nonzero probe result it sets `unk5` to 1 and clears `unk6` and
`unk69`. It also sets `unk0` to 1 when `unk7A` is zero.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x00`.

| Enclosing routine | Internal split |
|---|---|
| `x00_AreaUpdate` | `func_801160A0` |
| `x00_AdjustThreeChildAnglesContacts` | `func_8011CCE8` |
| `x00_PosChildDispatchSubtypeUpdate` | `func_8011D1A8` |
| `x00_ProjectSignedDistTwoSteps` | `func_8011D41C` |
| `x00_RotSubtypeTriggerSeqVis` | `func_8011D6A8` |
| `x00_SpawnSixPartsZTrigger` | `func_80120ECC` |
| `x00_LaunchObjSlowHorizMove` | `func_80121FF4` |
