# Overlay `x09`

Area overlay. The local files in `src/overlays/x09/` group the 31 switch tables by their alignment in the original overlay. `x09.c`, `x09_801182CC.c`, `x09_sprite.c`, `x09_spawn.c`, `x09_event.c` and `x09_motion.c` hold 4, 1, 1, 1, 13 and 12 tables respectively. `x09_801182CC.c` starts a new rodata object at 0x80115274 (`jtbl_80115274`, used by `x09_WaitStartFlagSetUp`; that table is not 8-aligned relative to `x09.c`'s rodata). Its text boundary is provisional: after `x09_CountDown60SpawnTwo`, at or before `x09_WaitStartFlagSetUp`. The area overlays also compile [shared area code](overlay_common.md).

| Function | What it does | Status |
|---|---|---|
| `x09_SelectSpriteSubtypeAnimRel` | Set up the sprite by subtype and animate it relative to the camera. | matched |
| `x09_LoadSubtypeBoundsSaveInit` | Load subtype bounds, save the initial position and update the object's range. | matched |
| `x09_EventMusic` | Wait for the trigger, start or stop the event music by play time, then lock player control for a while. Proposed name: `x09_EventMusic`. | matched |
| `x09_RotRiseWaitMotionReaches` | Rotate, rise or wait according to one of six motion modes. | matched |
| `x09_EventController` | Event controller: set up unless already done, run the event steps or copy the parent's state, wake six parts, then rotate. Proposed name: `x09_EventController`. | matched |
| `x09_RunTimedTransActivateTwo` | Run a timed transition and activate two linked objects at full scale. | matched |
| `x09_StartStage14Area5` | Start the stage 14 area 5 transition on player contact. | matched |
| `x09_AnimLinkedPartsDispatchMain` | Animate the linked parts and dispatch the main object's transition. | matched |
| `x09_FindParentLinkedActor` | Scan active type-0x1C objects until a collision probe succeeds. | matched |
| `x09_ProbeAheadObjMoveToward` | Probe ahead of the object and move toward the contact point. | matched |
| `x09_MarkItemAdvanceEventCounter` | Set the item flag, advance the counter and spin while falling. | matched |
| `x09_ProbeOverlapObjMarkContact` | Probe an overlapping object and set the contact flag for ground attribute bit 1. | matched |
| `x09_OnContactResetObjRecord` | Reset contact state and record the other object on a hit. | matched |
| `x09_CarryObjPlatDisplacementSuccessful` | Apply a moving platform's displacement after a successful probe. | matched |
| `x09_StartMoveScriptApplyY` | Start a movement script and apply its vertical step if the path is clear. | matched |
| `x09_PlayAnimWait120Ticks` | Play an animation and wait 120 ticks before changing modes. | matched |
| `x09_AccelUpSpeedLimitSpin` | Accelerate vertically to a speed limit while spinning according to direction. | matched |
| `x09_SaveInitCoordsLoadTwo` | Save the initial coordinates, load two palette rows and update the sprite. | matched |
| `x09_AttachStageEffectInRange` | Attach below a type-10 object within range of the player. | matched |
| `x09_FollowTargetFlagDelayClear` | Follow the attached object, change its state after a delay and clear the event. | matched |
| `x09_DiveWaveWaitPlayerNear` | Dive along a wave, and wait while the player is near before diving again. | matched |
| `x09_SwimBesideCarrierObjA8` | Swim beside the carrier object at 0xA8; follow its moves while it signals, else switch to mode 4 or back to mode 0. | matched |
| `x09_ApproachCamPtGrabLift` | Swim toward the camera point; when the player is in reach, grab and lift them (spawning a helper sprite), then release. | matched |
| `x09_FollowParentSelectAdvanceAnim` | Follow the parent position and advance the animation for this substate. | matched |
| `x09_HopUpDownTowardParents` | Hop up or down toward the parent's height, then walk along the floor for a while. | matched |
| `x09_DiveWaveTurnTowardParent` | Dive along a wave, turn toward the parent when close, and pace back and forth otherwise. | matched |
| `x09_LungeForwardRecoilOnContact` | Lunge forward, bounce off a wall or recoil upward, then turn around. | matched |
| `x09_RollGroundSpinningTurnWalls` | Roll along the ground while spinning, turn at walls, then hop up and land back in the idle state. | matched |
| `x09_DriftInReleasedReturnIdle` | Drift in the current (sideways and vertical sine waves, wall probe) until released, then return to the idle state. | matched |
| `x09_KnockedBounceOffWallsFloor` | Knocked away: bounce off walls and the floor, rise while spinning, or on the last hit spawn object 0x8A or 12. | matched |
| `x09_MainStateMachineSpawnRun` | Main state machine: spawn, dispatch the ground and hit sub-states (or copy them from the parent for followers), shake on contact, then free the object. | matched |
| `x09_WaitTimedEventMirrorLinked` | Wait for a timed event or mirror the linked object's progress. | matched |
| `x09_SpawnAvailablePickupsInitLinked` | Spawn available pickups or initialize a linked sprite. | matched |
| `x09_PushPlayerBackSpritesSide` | Push the player back from the sprite's side while near it, then run the walk-in, patrol or dialogue state. | matched |
| `x09_WaitPlayerInRangeRun` | Wait for the player in range, then run the grab cutscene that carries the player away. | matched |
| `x09_CutsceneFreezePlayerSpawnEffects` | Cutscene: freeze the player, spawn effects and play the first slot's animations according to story flags, then release the player. | matched |
| `x09_SpawnAreaListSetRegistered` | Spawn each entry of the area spawn list and register the actors in the object slots. | matched |
| `x09_MoveSpriteUpwardSidewaysSpeed` | Spin a rising sprite while its sideways speed falls to zero, then expire it. | matched |
| `x09_StartAreaEventMovePlayer` | Start an area event and move the player along the X and Z axes. | matched |
| `x09_MapObjsSubtypeChildOffset` | Map subtype 1, 2 or 5–9 to a child offset and call `x09_SpawnChildSignedOffsetTbl`. | matched |
| `x09_AttachPlayerOffsetAnimFrame` | Place the object at the player's per-frame offset and angle; release it on listed events or when `g_TearJarEquipped` is clear. | matched |
| `x09_CopyPlayerPosSetVel` | Copy the player position and set up velocity over 20 ticks. | matched |
| `x09_FollowPlayerStartMove` | Follow the player or start the 20-tick move while active. | matched |
| `x09_InitSubtypeSpriteRunRelease` | Initialize a subtype sprite, run its state handlers and clear the event flag on release. | matched |
| `x09_AnimRotSpritePlaceOn` | Animate a rotating sprite or place it on a circle around its parent. | matched |
| `x09_PlayRequestedSfxPairMove` | Play the sound pair and move up or down until the timer expires. | matched |
| `x09_MoveRotCenterPosSprite` | Move the rotation center, position the sprite and update its phase. | matched |
| `x09_SelectContactRespSpawnType` | Select a contact response and spawn a type-0x1C effect for the eligible hit. | matched |
| `x09_LowerObjWaitRaiseReset` | Lower the object, wait, then raise it and reset its active state. | matched |
| `x09_RotationSequence` | Start and advance the rotation sequence when the player is in range. | matched. Proposed name: `x09_RotationSequence`. |
| `x09_UpdatePairedRotObjsSync` | Update the paired rotating objects and synchronize their phases. | matched |
| `x09_InitReleaseItemDispatchSubtype` | Initialize or release the item and dispatch its subtype-specific action. | matched |
| `x09_DispatchMoveUpdateSubstate` | Dispatch the movement update by substate. | matched |
| `x09_MoveUpTimedIntervalSelect` | Move up for a timed interval and select the next step. | matched |
| `x09_SpawnChildGroupSubtypeRetaining` | Spawn a group of children based on subtype, retaining two pointers for subtype 5. | matched |
| `x09_SpawnParentLinkedActor` | Spawn a type 0x1C object and save its parent-relative position when the flags equal 1. | matched |
| `x09_SpawnObjPresetPosSave` | Spawn an object at a preset position and save its offset from the parent. | matched |
| `x09_InitSpriteReleaseAnimFinishes` | Initialize the sprite and release it after the animation finishes. | matched |
| `x09_CheckPlayerOverlapEventPlayer` | Check player overlap while the event is active and the player can interact. | matched |
| `x09_CheckPlayerModePosStarting` | Check player mode and position before starting the area event. | matched |
| `x09_Patrol` | Move the sprite between its patrol bounds and advance on contact. | matched. Proposed name: `x09_Patrol`. |
| `x09_RunDialogInteractRestoreObjs` | Run the dialogue interaction and restore the object’s saved facing. | matched |
| `x09_SetFirstObjsReactFields` | Set the first object’s reaction fields on overlap with a subtype-zero object. | matched |
| `x09_MoveDownTimedIntervalSelect` | Move down until the selected timer reaches −1, then switch steps. | matched |
| `x09_DecodeScaleRotTwoNibbles` | Decode sprite scale and rotation and set the palette. | matched |
| `x09_SetUpSpriteDrawAnim` | Draw a sprite relative to the camera and advance its animation. | matched |
| `x09_MoveObjsReactStep5` | Switch both objects to reaction step 5 on a qualifying overlap. | matched |
| `x09_TestFacingSideLimitSnap` | Check the limit in the facing direction and correct small overshoots. | matched |
| `x09_ApplyParentMatrix` | Rotate a local offset by the parent matrix, add the parent position and record X and Y movement. Proposed name: `x09_ApplyParentMatrix`. | matched |
| `x09_CopyFourCoordPairsFrame` | Load four pairs of coordinates from the current frame. | matched |
| `x09_SetUpAnimObjAllocate` | Initialize the animated sprite and its linked child. | matched |
| `x09_SetUpTwoSpritesPals` | Initialize the fixed sprite corners and separate palettes for a sprite pair. | matched |
| `x09_CountDown60SpawnTwo` | Count down from 60 and try to spawn two type-0x2C objects. | matched |
| `x09_InitUpdateSpritePairResuming` | Initialize, update, pause or release the sprite pair. | matched |
| `x09_PathPlace` | Set the object and player positions from the active path segment. Proposed name: `x09_PathPlace`. | matched |
| `x09_InitObjMatrix` | Initialize the object matrix and set its rotation. | matched. Proposed name: `x09_InitObjMatrix`. |
| `x09_SpawnAnimReleaseEffect` | Spawn a type 0x26 object at its fixed starting position. | matched. Proposed name: `x09_SpawnAnimReleaseEffect`. |
| `x09_SelectCollStreamRunProbe`, `x09_SelectCollStreamRunProbe2`, `x09_SelectCollStreamRunProbe3` | Select the collision stream and run the corresponding probe. | matched |
| `x09_SelectCollStreamPassMode` | Select the collision stream and pass its mode to the probe. | matched |
| `x09_RunObjPairCheckExcept` | Run the object-pair check for types other than 0x1C. | matched |
| `x09_ClearMotionUpdateLinkedObjs` | Clear motion, update the linked object rotation, and enter substate 3. | matched |
| `x09_DrawSpriteParts` | Rotate and mirror the sprite parts, apply object color and submit visible textured quads. Proposed name: `x09_DrawSpriteParts`. | matched |
| `x09_ProjectSubmitGroupFlatTex` | Project and submit a group of flat-textured triangles (`POLY_FT3`) to the ordering table using GTE macros. | matched |
| `x09_ProjectSubmitGroupFlatTex2` | Project and submit a group of flat-textured quads (`POLY_FT4`) to the ordering table using GTE macros. | matched |
| `x09_ProjectSubmitGroupGouraudTex` | Project and submit a group of Gouraud-textured triangles (`POLY_GT3`) to the ordering table using GTE macros. | matched |
| `x09_ProjectSubmitGroupGouraudTex2` | Project and submit a group of Gouraud-textured quads (`POLY_GT4`) to the ordering table using GTE macros. | matched |
| `x09_SubmitModelPrims` | Submit the model primitive groups to the ordering table. | matched. Proposed name: `x09_SubmitModelPrims`. |
| `x09_AdvanceAnimSubstate6Zero` | Advance the animation while substate 6 is zero. | matched |
| `x09_SelectAnimStartingFrame` | Select the animation and starting frame. | matched |
| `x09_EnterState1ClearSubstates` | Enter state 1 and clear both substates. | matched |
| `x09_ObjClose` | Set object state to 3. | matched |
| `x09_RunObjUpdate` | Run the object update. | matched |
| `x09_ObjClose2` | Set object state to 3. | matched |
| `x09_InitCollBoundsModelAnim` | Initialize collision bounds, model and animation from the subtype table. | matched |
| `x09_InitUpdateAdvanceReleaseObj` | Initialize, update, advance, or release the object. | matched |
| `x09_LinkObjsTriggerContactEffect` | Link the objects and trigger the contact effect when the progress flag permits. | matched |
| `x09_SelectCollStreamProbeMode` | Select the collision stream and probe using the supplied mode and flag. | matched |
| `x09_ClearEventFlagTriggerPositional` | Clear the event flag and trigger the positional effect when enabled. | matched |
| `x09_RideCarrierObjOnEntry` | Ride with the carrier object: reset the ride state on entry, then leave on button presses. | matched |
| `x09_PlayCueSelectAnimAdvance` | Play the cue, set the animation and rotation, and advance the substate. | matched |
| `x09_InitUpdateCloseReleaseObj` | Initialize, update, close, or release the object according to its state. | matched |
| `x09_ApplyContactReactRestorePlayer` | Apply the contact reaction and restore the player on a marked hit. | matched |
| `x09_SelectContactReactClearScratchpad` | Select the contact reaction and clear the scratchpad contact flag. | matched |
| `x09_StartAnimMoveLeftObj` | Start the animation and move left until the object becomes inactive. | matched |
| `x09_SpawnChildSignedOffsetTbl` | Spawn a child at the signed offset selected by the table index. | matched |
| `x09_PickNextTimedActionOn` | Pick the next timed action based on camera range and the progress flag. | matched |
| `x09_PathAdvance` | Advance past completed path segments and calculate the active segment angles. | matched. Proposed name: `x09_PathAdvance`. |
| `x09_Area0Update` | Area 0 update: wait for the flag, start the area, then run the subtype handler and the camera-position triggers. Proposed name: `x09_Area0Update`. | matched |
| `x09_AreaUpdate` | Update for the other areas: run the subtype callback, then per area drive the camera locks, the scroll offsets and the dialogue triggers by camera position. Proposed name: `x09_AreaUpdate`. | matched |
| `x09_UploadPalCopyTilesAppend` | Load a palette and two VRAM copies once in area 0, then append the model parts in range of the camera. | matched |
| `x09_CameraArea6` | Set the camera offsets once, then rotate the view and set the camera translation (area 6). Proposed name: `x09_CameraArea6`. | matched |
| `x09_LinkChildChainObjUpdate` | Link the child chain to this object, then update its motion and rotation while active. | matched |
| `x09_WaitAnimSixTracksRun` | Wait, then animate six tracks of a g_ScorePopupPool entry and run its control record's sequence until it finishes. | matched |
| `x09_WaitStartFlagSetUp` | Wait for the start flag, set the collision boxes and pose, then hand over to the sprite update (`x09_801182CC.c`). | matched |
| `x09_ScorePopupInit` | Set up the digits of a popup number in a free display slot (same as x06 `func_801160A0`). Probably: a score popup. Proposed name: `x09_ScorePopupInit`. | matched |
| `x09_SwitchThreePosesLinkedObjs` | Switch between three poses as the linked object's mode changes, playing a cue every 240 ticks. | matched |
| `x09_SelectObjUpdateArea` | Select the object update for area 0, areas 1 through 5 or area 6. | matched |
| `x09_OscRotRevAccelTwo` | Accumulate rotation and reverse the acceleration at both velocity limits. | matched |
| `x09_PathMove` | Move the object and player along the path by mode, then turn the object and the `g_CameraWork` angles toward the path angles. Proposed name: `x09_PathMove`. | matched |
| `x09_StartAreaEventPlayerMeets` | Initialize the event task, check player conditions, or finish and release the task. | matched |
| `x09_SubmitSpriteDirectlyScrollRel` | Submit a sprite directly or scroll it relative to the camera. | matched |
| `x09_SelectContactRespModeSide` | Select a contact response by mode and hit direction. | matched |
| `x09_InitUncollectedItemAnimSpin` | Initialize, animate and release the item, dispatching its spin when collected. | matched |
| `x09_MoveLinkedObjCarrierRelease` | Move the linked object with the carrier and release it after the animation. | matched |
| `x09_SetContactSideAttachObj` | Set the contact side, link an object or start its reaction. | matched |
| `x09_PlaceObjOffsetRiseChange` | Place the object at its saved offset and change animation after rising 48 pixels. | matched |
| `x09_SpinFallingPlayImpactAnim` | Spin while falling, play the impact animation and mark the slot as used. | matched |
| `x09_SpawnSixEventPartsIn` | Spawn a row of six event parts and release them when the trigger clears. | matched |
| `x09_SelectTypePlayAnimPeriodic` | Choose a type and start its animation, periodic sound and timed action. | matched |
| `x09_JumpForwardCheckSideGround` | Jump forward and choose a new action after landing. | matched |
| `x09_WalkPauseTurningPickAction` | Walk, pause after turning and switch actions on a timer. | matched |
| `x09_TrackParentPassTypeLinked` | Pass the selected type to linked objects, then reset or remove the object. | matched |
| `x09_AimNearerScreenEdgeFly` | Fly toward a point above the nearer screen edge and check for contact. | matched |
| `x09_ProbeSidesOverlapPlatFollow` | Probe both sides of a platform and follow its horizontal motion on landing. | matched |
| `x09_JumpBackwardSlideLandingResume` | Jump backward, slide after landing and resume the selected action. | matched |
| `x09_CarryPlayerLeftOnBobbing` | Carry the player left on a bobbing platform and release them into a jump. | matched |
| `x09_SetPlayerStateShortDelay` | Set the player state after a short delay, then walk or fall according to contact. | matched |
| `x09_JumpOffCarrierCheckContact` | Jump from the carrier and test for contact during the return arc. | matched |
| `x09_JumpTowardTargetDropCrossing` | Jump toward the target and choose a new action after landing. | matched |
| `x09_RotCarrierRespondInputTurn` | Rotate around the carrier and handle input during and after the turn. | matched |
| `x09_MoveCarrierProbingAheadContact` | Move along the carrier and check for contact above, below and ahead. | matched |
| `x09_DispatchMoveHitReactsRespawn` | Dispatch movement and hit reactions, then respawn at the saved position. | matched |
| `x09_WaitCamSubtypeTimerChecking` | Wait for the camera or a subtype timer and check for a fall while active. | matched |

All local functions in `x09` are matched.

## Camera ranges

In `x09_UploadPalCopyTilesAppend`, the middle camera ranges reuse the same signed
halfword start and loop index as the surrounding loops. An inline helper
merges the start with the index. The unadjusted dividend stays in v1 and
the quotient in v0 so both divisions by 80 share a path. Keeping the
upper bound in v1 preserves the order of the clamp and index copy.

## Contact and carrier matching notes

- `x09_CarryPlayerLeftOnBobbing` adds the sine sample to itself. With the sample bound to
  v0 and the displacement to a0, multiplication by two merges the registers.
- `x09_JumpOffCarrierCheckContact` saves the X pointer before resetting rotation and reloads it
  after the step 3 X update. Separate single-pass blocks keep the signed
  vertical speed load ahead of the Y and X pointer loads. Scaling the speed
  in place in v0 and keeping the carrier width in v1 preserves the order
  of the position update and contact check.

- `x09_SelectContactRespModeSide` uses the same full-width probe result binding as
  `x09_SetContactSideAttachObj`. Comparing the other object’s contact state with the saved
  mode in case 2 keeps the mode register live.
- `x09_JumpBackwardSlideLandingResume` groups the state and facing reads, then prepares 1
  alongside the rotation reset. Incrementing the state before subtracting
  the facing value keeps those operations in order.

- `x09_ApproachCamPtGrabLift` loads 16 before 32 in substate 8 when the assignment
  of 16 is in a single-pass `do` block. Volatile stores keep the two
  sizes ahead of the two offsets and animation index.

- `x09_SetContactSideAttachObj` keeps the full result of `Contact_ClassifyWithMargin` in a1 before
  assigning it to a signed halfword. In mode 2 comparing against 3 and
  immediately setting the new state to 3 preserves the comparison.
- `x09_RotCarrierRespondInputTurn` deliberately leaves the frame unset in step 1. The
  original passes the low half of s2 to `x09_MoveRotCenterPosSprite`, which ignores
  that argument. In step 2, extracting the low byte with unsigned shifts
  before casting to a signed word keeps the final right shift arithmetic.
  The second carrier probe X read stays in v1.

## Dialogue interaction

`x09_RunDialogInteractRestoreObjs` waits in substate 0 for nonzero contact in `unk68`.
It saves the current facing in the halfword at object offset `0xBC`,
uses the low bit of the contact byte as the temporary facing, and
starts animation 32. It opens message 6 when `g_EvTearsFromAFlower` is zero
and message 7 otherwise.

When the text object reaches state 2, the handler moves it to state 3,
returns to animation 24, and sets `unk20` to 4. With the progress flag
clear it also plays a cue and sets `unk20` to 200. In substate 2,
the transition to cleanup is taken when the decremented counter is
**nonzero**. Cleanup in substate 9 restores the saved facing and player
state, clears contact, and resets the interaction.

## Collision probe wrappers

Each wrapper selects a collision strip with `Coll_FindStripForX` using
signed 16-bit X and the unsigned low byte of the mode. It writes
the strip pointer to `sp_CollRecords` before calling the probe with
signed 16-bit X and Y.

| Wrapper | Probe | Additional probe argument |
|---|---|---|
| `x09_SelectCollStreamProbeMode` | `Coll_ResolveSlopedSideA` | Mode in the high byte and the low bit of the flag in bit 0 |
| `x09_SelectCollStreamRunProbe` | `Coll_SnapToCeiling` | |
| `x09_SelectCollStreamPassMode` | `Coll_ResolveSlopedSideB` | Unsigned low byte of the mode |
| `x09_SelectCollStreamRunProbe2` | `Coll_SnapToGround` | |
| `x09_SelectCollStreamRunProbe3` | `Coll_CacheMatchingRecord` | |

## Paired rotation

The active state of `x09_UpdatePairedRotObjsSync` updates the object, then
dispatches by subtype. Subtype zero runs `x09_RotationSequence`, which
starts from phase 0 only within the inclusive X margin of 32 and
Y margin of 48 around `sp_CameraX` and `sp_CameraY`. In range,
mode 2 selects phase 1. Modes other than 1 and 2 can select
phase 3 when `g_GameplayActive` is zero, starting at angle `0xA00`.

Subtype one copies the linked object's phase from `unk90` while
its own phase is zero. Joining phase 3 starts its angle at `0x600`.
The two subtypes then rotate in opposite directions.

| Phase | Subtype zero | Subtype one |
|---|---|---|
| 1 | Subtract 32 per update, advance when the angle is at most `0xA00` | Add 32 per update, advance when the angle is at least `0x600` |
| 2 | Hold | Hold |
| 3 | Add 32 per update, return to phase 0 at angle zero | Subtract 32 per update, return to phase 0 at angle zero |

Each angle update wraps to 12 bits before testing the threshold.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x09`.

| Enclosing routine | Internal split |
|---|---|
| `x09_Area0Update` | `func_80115608` |
| `x09_DispatchMoveUpdateSubstate` | `func_80116C78` |
| `x09_MoveUpTimedIntervalSelect` | `func_80116FFC` |
| `x09_MoveUpTimedIntervalSelect` | `func_8011700C` |
| `x09_PathMove` | `func_80119798` |
| `x09_AttachPlayerOffsetAnimFrame` | `func_8011A4B4` |
| `x09_EventController` | `func_8011BA78` |
| `x09_RotCarrierRespondInputTurn` | `func_8011CC08` |
| `x09_RotCarrierRespondInputTurn` | `func_8011CCE8` |
| `x09_RotCarrierRespondInputTurn` | `func_8011CF50` |
| `x09_WaitCamSubtypeTimerChecking` | `func_8012137C` |
| `x09_JumpTowardTargetDropCrossing` | `func_80121FF4` |

## Sprite pairs and path position

`x09_InitUpdateSpritePairResuming` uses bit 7 of `unk2E` to select fixed corners
(`x09_SetUpTwoSpritesPals`) or corners indexed by animation frame
(`x09_SetUpAnimObjAllocate`). Both initializers copy the parent's coordinates
and reset the child's transform if allocation succeeds. During the
active state, the task enters state 2 when `g_GameState.unk2C` is
not 32 and `g_GameplayActive` is 1. State 2 waits for mode 32 to resume.

`x09_PathMove` drives the path in four modes. Mode 0 starts at
segment 2 with speed `0x400`. Modes 1 and 2 add 32 to the speed per
update, up to `0xC00`, and advance the distance along the path. Mode 1
ends at segment `0x66` and sets the first active object in the list at
`sp_ObjList5Saved` to state 2. Mode 2 ends at segment `0x6C` and sets `g_AreaTransitionState`
to 3 and the counters at `g_NextStage` and `g_NextEntry`. Mode 3 keeps
moving until segment `0x77` and sets the current task's `unk4C` to 7
while `g_AreaTransitionState` is 1. Each update then
turns the object toward the segment pitch and azimuth in steps of 16,
4 or 1, and the two `g_CameraWork` angles toward the object in steps of
8, 2 or 1.

`x09_PathPlace` projects the distance remaining in the active segment
onto X and Z using the azimuth and onto Y using the pitch. It adds
the segment origin, subtracts eight from Y, and copies all three
integer coordinates to the player.

## Sprite parameters

`x09_DecodeScaleRotTwoNibbles` reads the byte at offset `0x6C`. The upper nibble
selects a scale relative to `0x1000`. Values 0 through 11 add
`0x400` per step, while 12 through 15 subtract `0x200` per step
starting at `0xE00`. The low nibble selects rotation in steps of
four. Values 0 through 7 count up from zero and values 8 through
15 count down from −4, wrapping to eight bits.

`x09_SetUpSpriteDrawAnim` saves the initial X and Y coordinates before
selecting the subtype's sprite data. Each update subtracts the
camera offsets from the saved coordinates before drawing.
