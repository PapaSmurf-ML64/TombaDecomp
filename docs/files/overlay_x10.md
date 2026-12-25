# Overlay `x10`

Area overlay. Its 17 local source files under `src/overlays/x10/` own their switch tables. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

The return path of `x10_InitFourVtxStrip` ends just before `x10_InitSpriteRunSubtypeHandler`. Refresh existing splits with `python3 tools/sync_overlay_src.py x10`.

## Matched functions

| Function | What it does |
|---|---|
| `x10_ObjRotSegRecordContact` | Separate the object from the rotating segment and record the side or offset of contact. |
| `x10_ProcessAnglePerpendicularSubtypesOne` | Process the current angle and also its perpendicular for subtypes one and two. |
| `x10_SegmentAttach` | Check the projected point against the rotating segment and save attachment offsets for states 8 and 9. |
| `x10_DispatchFourObjVariantsHandle` | Dispatch four object variants, handle contact and restore the spawn after a delay. |
| `x10_JumpInPlaceChooseDelay` | Jump in place and choose a new delay or return to walking after landing. |
| `x10_ChooseHighLowJumpLanding` | Choose a high or low jump after landing and check the target range after a low jump. |
| `x10_JumpTowardTargetBounceIn` | Jump toward the target, then bounce in place with periodic sounds. |
| `x10_AltPausesSidewaysStepsTarget` | Alternate pauses and sideways steps until a nearby target starts the next phase. |
| `x10_RunTwoJumpsUpdatePlayer` | Run two jumps, move the player and open dialogues 19 through 21. |
| `x10_HandleContactDialogTriggersRelease` | Handle contact and dialogue triggers, then release the player when the dialogue ends. |
| `x10_StartDialogOnContactSet` | Start dialogue on contact or set a timer between dialogues 23 and 24. |
| `x10_MovePlayerDialogSeqRequest` | Move the player through the dialogue sequence and request a stage transition. |
| `x10_InitEventObjDispatchFour` | Initialize the event object and dispatch its four phases. |
| `x10_RaiseSpriteCheckTargetFourth` | Raise the sprite and check for a nearby target every fourth tick. |
| `x10_RaiseSpriteEightFramesTest` | Raise the sprite for eight frames and test for contact before advancing. |
| `x10_LaunchObjSlowSlideLanding` | Launch the object, slow its slide after landing and restore its active state. |
| `x10_LaunchObjAccelDownwardSpin` | Launch the object, accelerate it downward and spin it according to its facing. |
| `x10_InitFallingSpriteSpinLeaves` | Initialize a falling sprite and spin it until it leaves the active area. |
| `x10_ObjsOnFlatSlopeSurfaces` | Separate objects on flat and sloped surfaces and steer the bounce with the held buttons. |
| `x10_SelectHitReactSubtypeContact` | Select a hit reaction by subtype, contact strength and the target's flags. |
| `x10_LinkOnCloseHitPut` | Link the second object on a close hit or start a recoil reaction. |
| `x10_ResolveSideTopBottomContacts` | Resolve side, top and bottom contacts with the linked parts. |
| `x10_ProjectObjCircularBoundCarry` | Project the object onto a circular boundary and carry it along the upper arc. |
| `x10_ObjsHeightDependentOffsetSelect` | Separate objects at a height-dependent offset and select the contact side. |
| `x10_TestRotSegObjsNarrower` | Test the rotating segment and separate objects along its narrower axis. |
| `x10_TestRotSegAxesSubtypes` | Test the rotating segment at the current angle and also at a quarter turn for subtypes one and two. |
| `x10_PushObjOutObjsRad` | Push the object out to the other object's radius and flag contact. |
| `x10_SetUpThreeLinkedParts` | Initialize the linked parts and select the motion handler by proximity or contact. |
| `x10_AltDirSwingSpeedReturns` | Alternate the direction of the swing as its speed returns to the starting value. |
| `x10_RaiseLowerParentStretchingLower` | Raise and lower the parent, stretching its lower corners and testing for a bounce. |
| `x10_SelectMotionPatternConstrainParent` | Choose a motion pattern, update the position relative to the parent and clamp the vertical movement. |
| `x10_RotFirstChildAdjustVert` | Rotate the first child and adjust its vertical bounds. |
| `x10_RotSecondChildPlaySfx` | Rotate the second child and play sound 174 when it returns to zero. |
| `x10_SwingBackForthSmallerSpeed` | Swing back and forth with progressively smaller speed and acceleration. |
| `x10_SwingPlayerThreePartsLower` | Swing the player with the three parts and lower them back to their starting height. |
| `x10_InitThreeSubtypesSaveChilds` | Initialize the three subtypes and save each child's offset from the parent. |
| `x10_MoveWavePauseEndRun` | Move along a wave, pause at the end of each run and reverse direction. |
| `x10_StartPlayerEvent13Release` | Start player event 13 and release the event flags after 250 ticks. |
| `x10_MoveUpwardParentsSidesSave` | Move upward between the parent's sides, then save the new relative position. |
| `x10_DispatchWaveMovePlayerEvent` | Dispatch the wave movement, player event and parent-relative motion states. |
| `x10_FollowRotLinkMoveUp` | Follow a rotating link, climb or descend and move to the opposite side over twelve frames. |
| `x10_MoveTowardLinkedObjBtn` | Move toward the linked object and keep following it until a button press. |
| `x10_SetRotLinkOffsetFlag` | Project the link offset and flag a turn when the opposite angle passes the active limit. |
| `x10_ClimbRotSegReleaseOn` | Climb a rotating segment and release on contact loss or a button press. |
| `x10_CarryLinkedObjPlayRelease` | Carry the linked object, play the release animation and spawn its replacement. |
| `x10_PaletteFlash` | Save the palette and alternate it with the next four rows twelve times. |
| `x10_DialogueSequence` | Run dialogues 4 through 7 and move out and back between messages. |
| `x10_RunDialogs810Record` | Run dialogues 8 through 10 and record the second stage of the event. |
| `x10_MoveDialogs3840Mark` | Move between dialogues 38 through 40, then mark the third event stage. |
| `x10_ApplyPlayersHorizVelSelect` | Apply the player's horizontal velocity and select the next dialogue sequence. |
| `x10_AnimFloatingObjUpdatePal` | Animate the floating object, update its palette and dispatch dialogue sequences. |
| `x10_PeriodicallySpawnObjNearCam` | Periodically spawn an object near the camera until the event count reaches thirty. |
| `x10_SpawnKindsEventObjsList` | Spawn both kinds of event objects from the list and link type 0x32 to the parent. |
| `x10_MovePlayerLeftDropReturn` | Move the player left, then drop and return control. |
| `x10_AppendVisModelPartsCycle` | Append visible model parts and cycle the palette in areas one and five. |
| `x10_SelectSubtypesFinishTexAnim` | Select the active subtypes and finish the texture animation on its even frame. |
| `x10_AltVCoordsFourPolygon` | Alternate polygon V coordinates by 96 texels. The first three adjusted coordinates are shared across all four loops, while packed UV and extracted V values stay local to each loop. |
| `x10_ScorePopupUpdate` | Animate the six digits and the trailing display element, then release the slot. |
| `x10_ScorePopupInit` | Set up the visible digits in a free display slot. Probably: a score popup. |
| `x10_ChooseSpritePalOscSubtype` | Choose the sprite palette and oscillate subtype two horizontally. |
| `x10_RotObjNearCamPos` | Rotate when the object is near the camera position and reset on a full turn. |
| `x10_UpdateMainObjRotChild` | Update the main object or rotate its child in the opposite direction. |
| `x10_InitRotRangeTurnOn` | Initialize the rotation range and turn on contact or under continuous drive. |
| `x10_SetSubtypeBoundsToggleFacing` | Set subtype bounds and toggle the facing flag on a three-tick timer. |
| `x10_InitFourVtxStrip` | Initialize four vertices for the selected strip. |
| `x10_FocusCamScaleUpObj` | Focus the camera and scale up the object before activating its children. |
| `x10_StartTimedAreaTransOn` | Start a timed area transition on contact and enlarge the sprite. |
| `x10_InitTransObjDrawTwo` | Initialize the transition object and draw its two scaled child sprites. |
| `x10_ProjectSpriteAreaSpecificParallax` | Project the sprite with area-specific parallax and draw it in horizontal range. |
| `x10_DrawSpriteHalfOffsetCam` | Save the sprite position and draw it at half its displacement from the camera. |
| `x10_StartFlightUpdateContactMotion` | Start flight, update contact and motion, and handle the action button. |
| `x10_UpdateFlightCheckingContactVert` | Update flight, checking contact, vertical speed and the linked object's flags. |
| `x10_ResetLinkedStateUpdateObjs` | Reset the linked state, update the object's flight, and handle its exit conditions. |
| `x10_RunDialogs1014Handle` | Run dialogues 10 through 14 and handle the two stages of event 0x7F. |
| `x10_SelectDialogSeqProgRecord` | Select the dialogue sequence from progress and record each completed conversation. |
| `x10_OscPlayersHeightMoveMode` | Oscillate the player's height and move horizontally according to the mode. |
| `x10_ProbeSidesIndicatedAngleReturn` | Probe the sides indicated by the angle and return the combined contact flags. |
| `x10_AltRandHorizMotionRev` | Alternate random and horizontal motion, reversing after contact. |
| `x10_SteerTowardTargetRevOn` | Steer toward the target, reverse on contact and stop tracking outside the player range. |
| `x10_InitMoveSpriteDispatchTracking` | Initialize the moving sprite, dispatch tracking and falling, and restore its saved position. |
| `x10_HandleContactBranchDialogSeq` | Handle contact, branch through the dialogue sequence, and bounce until inactive. |
| `x10_SpawnOverlayActorsA` | Spawn type-0x32 actors, skipping variant 0x28 when its progress flag is complete. |
| `x10_WaitAreaActivationHoldPlayer` | Wait for area activation and hold the player for 200 ticks during event 0x7B. |
| `x10_OverlayStores16BitContinuation` | Run the event dialogue, timed movement and player release for variant 0x28. |
| `x10_SelectInteractSubstatesContactBit` | Select the interaction substates from the contact bit and progress flags. |
| `x10_WaitEvent5CSetPlayer` | Wait for event 0x5C, set the player state and accelerate toward the area transition. |
| `x10_RotObjBaseAngleSubtype` | Rotate the object about the base angle for its subtype. |
| `x10_DriveDampAngularSpeedRot` | Drive or damp angular speed and rotate while the speed is nonzero. |
| `x10_OnBtnPressResetMotion` | Reset motion on a button press, update the linked objects and shift the object by facing direction. |
| `x10_AccelPosResetReachingEnd` | Accelerate the object along its path and restore the saved position after it deactivates. |
| `x10_AreaExits` | Run the current area callback and select an exit from the camera and player state. |
| `x10_SetRotSubtypeBoundsUpdate` | Set the rotation and bounds for 13 subtypes, update the object, or release it. |
| `x10_RotFirstSubtypeDropOthers` | Rotate subtype zero or drop the other subtypes and signal linked objects. |
| `x10_TestPtOutlineAttachOn` | Test the saved point against a height-dependent outline and attach on the facing side. |
| `x10_CheckHeightDependentContactBounds` | Check the height-dependent contact bounds and copy the facing bit on a hit. |
| `x10_StartEventB7ResetPlayer` | Start event 0xB7 and reset the player state after a 200-tick countdown. |
| `x10_OnContactResetLinkObj` | Reset and link the other object on contact and spawn effect 2. |
| `x10_AnimFallingSpriteRotFacing` | Apply vertical acceleration and rotate the sprite according to its facing. |
| `x10_InitWaitTwoProgFlags` | Initialize the object and wait for both progress conditions before activating its substate. |
| `x10_InitSpriteRunSubtypeHandler` | Initialize the sprite, dispatch the active subtype and release the object. |
| `x10_UpdateMoveObjRunDelay` | Update the moving object and play the delayed sound for subtype 1. |
| `x10_InitSubtypeBoundsStartAction` | Set the subtype bounds and start the action on contact or a camera trigger. |
| `x10_RunVariant28InteractAnim` | Handle the variant 0x28 interaction and animate active objects. |
| `x10_SpawnOverlayActorsB` | Spawn type-0x32 actors and link unflagged entries to the parent. |
| `x10_SpawnActorGroupHoldPlayer` | Spawn the actor group and manage the timed player event. |
| `x10_MoveDownInSubtypesCam` | Move down in the subtype's camera range, then play a sound. |
| `x10_AdjustAngularSpeedSignedOffset` | Adjust angular speed by the signed offset or slow it toward zero. |
| `x10_InitBoundsSelectDrivenConstant` | Initialize the bounds and select driven or constant rotation. |
| `x10_PlaceAtRotatedOffset` | Position the object at its rotated offset from the reference object. Proposed name: `x10_PlaceAtRotatedOffset`. |
| `x10_SpawnCfgChildAdvanceSpawner` | Spawn the configured child and advance the spawner. |
| `x10_ResetEntrance` | Reset the vertical position and camera offsets for the area entrance. Proposed name: `x10_ResetEntrance`. |
| `x10_StartContactSeqWaitChild` | Start the first contact sequence and reset after its child finishes. |
| `x10_StartContactSeqWaitChild2` | Start the second contact sequence and reset after its child finishes. |
| `x10_AdjustHorizSpeedSubtypeMotion` | Adjust horizontal speed by subtype and motion flags. |
| `x10_RunHitReactObjTarget` | Run the hit reaction when the object is within the target bounds and radius. |
| `x10_InitObjBoundsVariantUpdate` | Initialize the object bounds by variant, then update or release it. |
| `x10_InitSpriteLayerUpdateRelease` | Initialize the sprite and its layer, then update or release it. |
| `x10_RunObjUpdate` | Run the object update. |
| `x10_Nop` | Return immediately. |
| `x10_PlaceRelativeToParent` | Position the object relative to its parent. Proposed name: `x10_PlaceRelativeToParent`. |
| `x10_SetEventFlagObjPair` | Set the event flag when the object-pair check succeeds. |
| `x10_ContactSeparateSideOrTop` | Run the object-pair handler. |
| `x10_ClearScratchCounterObjPair` | Clear the scratch counter when the object-pair check succeeds. |
| `x10_CopyParentsLowRotByte` | Copy the parent’s low rotation byte into the object. |
| `x10_CopyParentsLowRotByte2` | Copy the parent’s low rotation byte into the object. |
| `x10_SpawnUpEightObjsRel` | Make eight spawn attempts relative to the camera, advancing the offset table on success. |
| `x10_RunUpdateSubtype0In` | Run the update for subtype 0 in area 0. |
| `x10_Nop2` | Return immediately. |
| `x10_ObjClose` | Set the object state to 3. |
| `x10_Nop3` | Return immediately. |
| `x10_ObjClose2` | Set the object state to 3. |
| `x10_ObjClose3` | Set the object state to 3. |
| `x10_ClampPlayerHeightObjUpdate` | Clamp the player height against the object and update the player substate. |
| `x10_ObjClose4` | Set the object state to 3. |
| `x10_AdvanceStateClearSubstates` | Advance the state and clear both substates. |
| `x10_EnterSubstate1ProgFlag` | Enter substate 1 when the progress flag is clear. |
| `x10_ObjClose5` | Set the object state to 3. |
| `x10_SpawnOverlayActorDefault` | Spawn a type-0x32 object from the overlay defaults and advance the spawner. |
| `x10_Nop4` | Return immediately. |
| `x10_ObjClose6` | Set the object state to 3. |
| `x10_RunHitReactClearScratch` | Run the hit reaction and clear the scratch counter when the object-pair check succeeds. |
| `x10_ContactOverlapBApplyResponse` | Run the hit reaction when the object-pair check succeeds. |
| `x10_ChooseNextSubstateResetSecondary` | Choose the next substate and reset the secondary substate for state 10. |
| `x10_SelectAnimStartingFrameObj` | Select the animation and its starting frame for the object subtype. |
| `x10_WaitProgFlagRunSubstate` | Wait for the progress flag or run the active substate. |
| `x10_RecordCollOffsetMarkSecond` | Record the collision offset and mark the second object on contact. |
| `x10_WaitProgCondsActivateSubstate` | Wait for both progress conditions before activating the substate. |
| `x10_UpdateSubtypeZeroObjPropagate` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x10_UpdateSubtypeZeroObjPropagate2` | Update the subtype-zero object and propagate its substate to both child parts. |
| `x10_UpdateObjPropagateSubstateTwo` | Update the object and propagate its substate to the two distinct child parts. |
| `x10_RunUpdateOnObjChild` | Run the same update on the object and both child parts. |
| `x10_AdvanceRunCloseReleaseEvent` | Advance, run, close, or release the event object. |
| `x10_InitAdvanceObjCloseRelease` | Initialize and advance the object, or close and release it. |
| `x10_ExternU8D800b07d6D` | Start the animation for item 0x7E, oscillate in depth and trigger event 0x77. |
| `x10_LinkSecondObjOnClose` | Link the second object on a close hit or start the reaction for either object. |
| `x10_OnHitStartReactFace` | Start the hit reaction and set the second object’s facing opposite the first. |
| `x10_CheckPlayerOverlapEventPlayer` | Check player overlap while the event is active and the player can interact. |
| `x10_InitBoundsSelectFirstAnim` | Initialize bounds and select the first animation frame. |
| `x10_InitBoundsAnimOffsetLayer` | Initialize bounds and animation and offset the layer from the player. |
| `x10_InitCollBoundsModelAnim` | Initialize collision bounds, model and animation from the subtype table. |
| `x10_InitObjsPosRotUpdate` | Initialize the object’s position and rotation, update it, or release it. |
| `x10_SetBoundsSaveStartingCoords` | Set collision bounds, save the initial position and run the object update. |
| `x10_GateSubtypeCheckOnProg` | Check progress bit 0x40 and retry the subtype check at a quarter turn for subtypes 1 and 2. |
| `x10_SegmentContact` | Check contact against a rotated segment and adjust the response direction and strength. |
| `x10_TryQuarterTurnCheckFirst` | Run the subtype check and retry at a quarter turn if the first check fails for subtype 1 or 2. |
| `x10_CheckGroundObjProbeSides` | Check below the object and probe the sides while within the height limit. |
| `x10_DispatchSubstateAdvanceAnim` | Dispatch substates 0 through 3 and advance the animation. |
| `x10_InitUpdateAnimSubstateRelease` | Initialize the object, run the substate dispatcher during updates, and release the object. |
| `x10_RunDialog7` | Run dialogue 7 and release control before advancing. |
| `x10_RunDialog10` | Run dialogue 10 and advance before releasing control. |
| `x10_RunDialog40` | Run dialogue 40 and release control before advancing. |
| `x10_InitContactObjRunOne` | Initialize the contact object and dispatch its randomly selected sequence. |
| `x10_InitTaskUpdateAreaRelease` | Initialize the task, update it while the area is active and release it. |
| `x10_EntranceClamp` | Set the entrance height and camera offsets, then clamp the player until release. |
| `x10_RunDialogs69Restore` | Run dialogues 6 through 9, restore player health, and handle events 0x7E and 0x9C. |
| `x10_InitEventTaskWaitProg` | Initialize the event task, wait for the progress flag to clear, and run the active substate before release. |

All local functions in this overlay are matched.

## Entrance height and player clamp

`x10_ResetEntrance` writes `obj->y.w` according to the area and progress
flag. Area 1 takes precedence over the flag.

| Condition | Value written |
|---|---|
| `g_Area == 1` | −234 |
| Other area, bit `0x40` of `g_EvilPigsDefeated` clear | −952 |
| Other area, bit `0x40` of `g_EvilPigsDefeated` set | −80 |

All paths reset `D_8009BCAC` to 0 and `D_8009BCAE` to −64.

`x10_ClampPlayerHeightObjUpdate` checks the player substate. In `0x3E` it clamps
`g_PlayerY` up to `obj->y.w` if it is lower. In substates 2 and 13
it clamps the player's integer Y down to `obj->y.w` if it is higher.
When either clamp applies, it sets the player substate to `0x3D`,
clears the secondary substate, and records the clamped height.

## Linked-part update order

In `x10_SetUpThreeLinkedParts`, the bounds lookup reads the subtype independently. Switching directly on the subtype then schedules the initial height read before the state read.

These four entry points run only for a parent with subtype zero.
They call the parent's handler first, follow `unk94` twice to find
the two parts, and copy the parent's `unk6` into each part after
calling that part's handler.

| Entry point | Parent handler | First part | Second part |
|---|---|---|---|
| `x10_UpdateSubtypeZeroObjPropagate` | `x10_SetUpThreeLinkedParts` | Initialize the linked parts and select the motion handler by proximity or contact. |
| `x10_AltDirSwingSpeedReturns` | `x10_CopyParentsLowRotByte` | `x10_CopyParentsLowRotByte` |
| `x10_UpdateObjPropagateSubstateTwo` | `x10_RaiseLowerParentStretchingLower` | `x10_RotFirstChildAdjustVert` | `x10_RotSecondChildPlaySfx` |
| `x10_UpdateSubtypeZeroObjPropagate2` | `x10_SwingBackForthSmallerSpeed` | `x10_CopyParentsLowRotByte2` | `x10_CopyParentsLowRotByte2` |
| `x10_RunUpdateOnObjChild` | `x10_SwingPlayerThreePartsLower` | `x10_SwingPlayerThreePartsLower` | `x10_SwingPlayerThreePartsLower` |

The handlers assume that both child links are valid.

## Horizontal speed adjustment

`x10_AdjustHorizSpeedSubtypeMotion` adjusts `unk80` for subtypes 0 and 1. The low two
bits of `unk7C` select the step and whether the limit acts as a
maximum or a minimum. The routine applies the step before checking
the limit, so a value already beyond the limit can snap to it
during the update.

| Mode | Step | Limit for subtype 0 | Limit for subtype 1 |
|---|---|---|---|
| 0 | +8 | Maximum `0x180` | Maximum `0x280` |
| 1 | −8 | Minimum 0 | Minimum 0 |
| 2 | +8 | Maximum `0x80` | Maximum `0x1C0` |
| 3 | −8 | Minimum `0x40` | Minimum `0x100` |

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x10`.

| Enclosing routine | Internal split |
|---|---|
| `x10_RotObjNearCamPos` | `func_80117790` |
| `x10_ProjectSpriteAreaSpecificParallax` | `func_8011A4B4` |
| `x10_ClimbRotSegReleaseOn` | `func_8011C730` |
| `x10_CarryLinkedObjPlayRelease` | `func_8011CC08` |
| `x10_ExternU8D800b07d6D` | `func_8011CF50` |
| `x10_ObjRotSegRecordContact` | `func_8011D4F4` |
| `x10_SegmentAttach` | `func_8011DE38` |

## Event task boundary

The former split at `func_8012E0A4` interrupted the state dispatch in
`x10_InitEventTaskWaitProg`. The cases share a single return. Refresh older checkouts
with `python3 tools/sync_overlay_src.py x10`.

## Climbing a rotating segment

`x10_ClimbRotSegReleaseOn` uses the angle in `unk30` to set the climb limit and
project a contact point. In mode 2 it adds a quarter turn except for
subtype 3. That subtype also skips the call to `x10_ObjRotSegRecordContact`.
`x10_GateSubtypeCheckOnProg` tests the point before the player follows the segment.

As in [x01](overlay_x01.md#climbing-a-rotating-segment), repeating the
upper projection within each facing branch lets GCC 2.7.2 preserve both
angle calculations. The lower paths join after the side angle is masked
and reversed. The scaled sine reuses `s2` once the projection no longer
needs the base angle. Keeping that offset in a separate variable also
preserves the player pointer in `s3`.

## Dialogue 9 position pointer setup

In `x10_RunDialogs69Restore`, assigning the local position pointer on both sides of
an identical branch (`if (obj) posPtr = &pos; else posPtr = &pos;`) keeps
`combine` from folding the stack address into the third argument setup
after the two constant dialogue arguments; `jump2` then collapses the
redundant branch and leaves the address materialization ahead of both
constants. Wrapping the dialogue 9 call in a single-pass loop keeps the
dialogue handle store ahead of the subtype load, and sharing the animation
tail after the separate subtype read keeps the dialogue 8 and 9 calls
distinct.
