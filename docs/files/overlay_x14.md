# Overlay `x14`

Local code starts at `x14_UpdateMovePlayerStateCheck` with a game state check. The area
also compiles the [shared area code](overlay_common.md).

The 25 switch tables are grouped by alignment. From `x14_SpawnEffectSecondAnimClear`
through `x14_AttackBossAimedShot`, consecutive five-entry tables start four bytes
apart modulo eight. Each therefore needs a separate object so that the
compiler can align its first table without inserting padding between
tables. The offsets and position data stay in separate read-only sections.
Refresh with `python3 tools/sync_overlay_src.py x14`.

The spawn module starts at `x14_FollowParentSpinTriEdge`. Its five-entry switch
table shares the start of the module's read-only section with the label
`func_80115274`. The preceding height offsets stay in `x14_offsets`.

## Matched functions

| Function | What it does |
|---|---|
| `x14_UpdateMovePlayerStateCheck` | Update movement according to player state and check held buttons. |
| `x14_AreaUpdate` | Dispatch area updates, run the transition sequence and shake the camera in area seven. Proposed name: `x14_AreaUpdate`. |
| `x14_CycleAreaPalsSelectFirst` | Cycle area palettes and select the first model part. |
| `x14_FollowParentSubstateMatchesSprite` | Follow the parent while its substate matches the sprite variant. |
| `x14_SpawnBossVariantEffect` | Spawn type 0x23 with the requested variant at the parent’s position. |
| `x14_PlayFirstAnimMoveVariants` | Play the first animation once or move the other variants for a random duration. |
| `x14_SpawnBossSparkEffect` | Spawn type 0x4F using the integer parts of the parent’s coordinates. |
| `x14_AnimSprite120UpdatesRelease` | Animate the sprite for 120 updates before releasing it. |
| `x14_SpawnTwelveTrisOffsetParent` | Spawn twelve triangles at an offset from the parent. |
| `x14_FollowParentSpinTriEdge` | Follow the parent and spin a triangle as its edge extends and retracts. |
| `x14_SpawnTwoGroupsTwelveEffects` | Spawn two groups of twelve effects at staggered angles. |
| `x14_DispatchEffectVariantEmitPaired` | Dispatch effects and emit paired or periodic children. |
| `x14_SpinConstantSpeedRevDir` | Alternate steady rotation with gradual reversals. |
| `x14_RotHalfTurnParentChanges` | Rotate through half a turn when the parent changes direction. |
| `x14_SpawnFourLinkedPartsRot` | Spawn four linked parts, rotate the parent and transform each part. |
| `x14_ExtendFourVtxThreeTimes` | Extend four vertices three times, rotating between cycles. |
| `x14_RetractFourVtxTwiceRot` | Retract four vertices twice, rotating between cycles. |
| `x14_SpawnBossPairedBurstSub3` | Spawn a type 0x61 object with subtype 3 and a 32-tick timer. |
| `x14_InitRotTriMoveVtx` | Set the triangle rotation and move the vertices down until the timer expires. |
| `x14_RollBackForthAdjustingSpeed` | Roll back and forth, adjusting speed to the slope and pausing at each end. |
| `x14_InitUpdateSpriteRollingModel` | Initialize and update sprite and rolling model variants. |
| `x14_SpawnBossPigBag` | Spawn type 0x48 at a camera offset using the integer part of the parent’s Z coordinate. |
| `x14_ChooseSpawnPtSpawnPair` | Choose a nearby spawn point and spawn a pair facing opposite directions. |
| `x14_SpawnEffectSecondAnimClear` | Spawn an effect at the end of animation 21 and clear the event flag. |
| `x14_AttackBossFallingHazard` | Spawn type 0x46 after animation 21. |
| `x14_SelectSingleSpawnThreeSpawn` | Select one spawn or three spawns at different angles. |
| `x14_AttackBossMinion` | Spawn type 0x4B beside the parent after animation 21. |
| `x14_RepeatAnimIndicesRandNumber` | Repeat with successive variants for a randomly selected number of cycles. |
| `x14_RepeatAnimAdvanceRandIdx` | Repeat once, advancing the randomly selected variant modulo four. |
| `x14_AttackBossPigBag` | Spawn type 0x48 when animation 20 begins. |
| `x14_AttackBossAimedShot` | Spawn type 0x4F, reset the animation state and set the completion flag. |
| `x14_ResetSecondObjOnContact` | Reset the second object on contact and spawn an effect for type 10. |
| `x14_SelectContactRespObjsRel` | Choose the contact response from the relative horizontal positions. |
| `x14_LoadAnimFourBoundingValues` | Set the selected animation and its four bounds. |
| `x14_PickAnimBoundsBits1` | Use bits 1 to 3 of `unkB8` to select an animation and its bounds. |
| `x14_ChooseContactReactClearScript` | Choose the contact reaction and clear the script state before dispatch. |
| `x14_ChooseScriptedNormalReactContact` | Choose the scripted or normal reaction after contact. |
| `x14_InitSpriteUpdateAnimTrigger` | Initialize the sprite and update its animation and triggered substate. |
| `x14_SetSpriteBoundsAnimUpdate` | Set the sprite bounds and animation, then update or release it. |
| `x14_InitSpriteAnimParentsTbl` | Initialize and animate the sprite at its parent-relative offset. |
| `x14_IsInCameraBounds` | Check whether the point is inside the camera bounds. Proposed name: `x14_IsInCameraBounds`. |
| `x14_RunObjUpdate` | Run the object update. |
| `x14_UploadPalette` | Upload a 16-color palette to one of four VRAM rows. Proposed name: `x14_UploadPalette`. |
| `x14_PlayAreaSound` | Play the sound selected by the current area. Proposed name: `x14_PlayAreaSound`. |
| `x14_PlayAreaSound2` | Play the sound selected by the current area using the second table. Proposed name: `x14_PlayAreaSound2`. |
| `x14_RunHitReactClearScratch` | Run the hit reaction and clear the scratch counter on overlap. |
| `x14_OnOverlapRunContactReact` | Run the contact reaction and reset the second object on a hit. |
| `x14_TriggerNonzeroSubtypeObjOn` | Trigger the nonzero-subtype object on contact and update the first object when allowed. |
| `x14_SpawnChildParentPosSubstate` | Spawn a child at the parent position with its substate and a lower draw priority. |
| `x14_SpawnBossFollowSprite` | Spawn a type 0x15 child carrying the parent state and position. Proposed name: `x14_SpawnBossFollowSprite`. |
| `x14_InitUpdateReleaseObjState` | Initialize, update, or release the object according to its state. |
| `x14_Reflect16WayDirScreen` | Reflect the direction at the screen margins and play a sound. |
| `x14_SpinModelSetOffsetPlayers` | Turn the model and calculate an offset from the player’s distance and angle. |
| `x14_FlipFacingLaunchPlayerApply` | Reverse facing and launch the player, then apply the area offsets until landing. |
| `x14_AlignPlayerLinkedObjRelease` | Align the player with the linked object and release it on a button press. |
| `x14_DrawSpriteParts` | Scale and rotate the parts of a sprite, mirror by facing and draw with the original texture colors. Proposed name: `x14_DrawSpriteParts`. |
| `x14_DoubleScaleAdjustmentsTintTex` | Double the scale adjustments, tint the sprite and advance the primitive buffer only when submission succeeds. |
| `x14_BounceTwiceSpinningOnSecond` | Bounce twice, spin on the second bounce and wait after landing. |
| `x14_ChooseVisDestPlayDeparture` | Choose one of sixteen destinations in view and play the departure and arrival animations. |
| `x14_ChooseActionFaceCamRun` | Select an action by elapsed time, face the camera and dispatch the area handler. |
| `x14_InitAreaEventDispatchHit` | Initialize the event and dispatch the active and hit reaction states. |
| `x14_PlayAreaEventWaitFinish` | Run a timed area event and restore the animation after it finishes. |
| `x14_CheckFacingDistPullingIn` | Check facing, angle to the linked object and distance before starting the pull. |
| `x14_PullInLinkedObjBounce` | Pull in the linked object, bounce around the screen, change scale and set the area flag. |
| `x14_MoveOnePixelUpdateAreas` | Move vertically between two limits selected by area. |
| `x14_SetUpAreaObjUpdate` | Orbit a linked object, spin, or move between horizontal or vertical limits according to area. |
| `x14_TimeAnimChangesTurnPlayer` | Time the animation changes and set the player’s facing direction. Case 5 reads the player pointer before assigning it, as in the original. |
| `x14_TrackFallingObjPlayImpact` | Track a falling object, play the impact effect, then bounce and settle. |
| `x14_GateDirHitRespOn` | Check the game state flag before applying the directional hit reaction. |
| `x14_SelectContactTestAreaSubtype` | Select a hit test and reaction by area and subtype. |
| `x14_CheckSweptHorizRangeRecord` | Test the horizontal sweep and record the object contacted. |
| `x14_OnOverlapSwitchFirstObj` | Enter state 2 and trigger an effect on overlap. |
| `x14_ClearContactFlagOnLanding` | Clear the contact flag on landing or probe both sides in the air. |
| `x14_InitEventTblsChooseArea` | Initialize event tables and choose the area-seven level by counting entries equal to 0xFF. |
| `x14_StartHitReactOrientFirst` | Start the hit reaction and orient the first object toward the second. |
| `x14_SpawnBossPairedBurst` | Spawn a type-0x61 object near the camera position. Proposed name: `x14_SpawnBossPairedBurst`. |
| `x14_OffsetFallingModelSpinLeaves` | Offset the falling model and spin it until it leaves the screen. |
| `x14_StartHitReactResetObjs` | Start the hit reaction and reset both objects’ substates. |
| `x14_ApplyHitReactObjSecond` | Apply the hit reaction to the object selected by the second object’s subtype. |
| `x14_MoveHeightSpawnPairedEffects` | Move to the chosen height, spawn paired effects, blink and alternate two palettes. |
| `x14_InitAreaModelDispatchTwo` | Initialize the area model and dispatch the effect phases. |
| `x14_SpawnBossVortex` | Spawn type 0x49 at the parent’s integer coordinates and copy its variant. |
| `x14_DrawPlayerTowardObjSpin` | Draw the player toward the object, spin and lift them, then release. |
| `x14_AimGroupsInwardNearEdges` | Launch two groups of three children inward at the edges or apart in the middle. |
| `x14_LaunchObjTestContactOn` | Launch a child and check for contact on the downward part of its arc. |
| `x14_RelaunchCamMoveChildObj` | Relaunch above the camera and move a child along with the object until contact. |
| `x14_InitBossMinionDispatch` | Initialize and update the type 0x4B object variants. |
| `x14_SpawnBossAimedShot` | Spawn type 0x4F beside the parent with the supplied angle. |
| `x14_AccelStartingAngleEmitEffects` | Accelerate along the starting angle and emit effects at random intervals. |
| `x14_SpawnBossRollingAttack` | Spawn type 0x50 with the supplied mode and index and copy the parent’s facing. |
| `x14_LaunchObjRollSlopesSlow` | Launch the object, roll along slopes and slow it when it leaves the floor. |
| `x14_AnimTwoVariantsExpandFixed` | Update animation bounds, expand the effect and advance to the release state after the timer expires. |
| `x14_DispatchBossRollingAttack` | Dispatch the type 0x50 animation, rolling object and paired effects. |
| `x14_SpawnBossMinionChild` | Spawn a type-0x4B object eight units to the side of its parent. Proposed name: `x14_SpawnBossMinionChild`. |
| `x14_SetUpScaleSpriteActivate` | Set up the scaled sprite, activate it, or release it. |
| `x14_SetUpSubtypeAnimUpdate` | Set up the subtype animation, update it, or release the sprite. |
| `x14_RunFourMoveUpdateRoutines` | Run the four movement update routines for the object. |
| `x14_ClampCoordOuterBoundsProbe` | Clamp the active coordinate or probe 16 units ahead using the direction at offset 0x7A. |
| `x14_ClampOuterBoundsProbeAhead` | Clamp the active coordinate or check ahead and then below the object. |
| `x14_ClampOuterBoundsProbeEight` | Clamp the active coordinate or probe eight units ahead using the sign of the X velocity. |
| `x14_RandomByCameraDist` | Choose a random table entry inside the 64- or 128-unit camera bounds and return zero outside both. Proposed name: `x14_RandomByCameraDist`. |
| `x14_MoveSpriteTimerExpiresPausing` | Move the sprite horizontally and count down while the event lock is clear. |
| `x14_PullObjCloser16Units` | Move the second object toward the first until it is within 16 units. |
| `x14_SetSmallerBoundsFollowParent` | Set 6/12 bounds and update the object at a rotated offset from its parent. |
| `x14_SetLargerBoundsFollowParent` | Set 10/20 bounds and update the object at a rotated offset from its parent. |
| `x14_ApplyAreaSpecificContactReact` | Choose the contact reaction by area, then reset the second object. |
| `x14_SpawnBossGrabSpin` | Spawn type 0x43 at the parent’s integer coordinates using its facing bit. |
| `x14_CarryRotPlayerReleaseOn` | Carry and rotate the player, then release on contact or separation. |
| `x14_BounceOffWallScatterFragments` | Reflect on wall contact, scatter fragments and report ground contact. |
| `x14_SpawnBossFallingHazard` | Spawn type 0x46 at a camera offset with the parent’s integer Z. |
| `x14_StartCamAccelSpinGround` | Start above the camera, accelerate and spin until ground contact. |
| `x14_SelectModelBoundsFallingObj` | Select the model and bounds for the falling object or its fragments. |
| `x14_SpawnOneTwoPairsChildren` | Spawn one of two pairs of type 0x43 children at fixed offsets. |
| `x14_MoveAlongFixedAngle` | Move along a fixed angle until contact or leaving the camera bounds. |
| `x14_SplitInSix` | Split into six children and move each one with intermittent drawing. Proposed name: `x14_SplitInSix`. |
| `x14_SpawnThreeObjsFacingOffsets` | Spawn three type 0x46 objects using the paired speed table and direction flags. |
| `x14_MoveSpinBossFragment` | Move and spin a fragment, then blink during the final 40 updates. |
| `x14_SpawnBossRollingShot` | Spawn type 0x47 beside the parent and compute its direction. |
| `x14_SpawnSixBossRollingShots` | Spawn six type 0x47 objects with the parent's appearance and position. |
| `x14_SetUpSpriteDrawQuarter` | Draw the sprite at a quarter of its offset from the camera. |
| `x14_LinkSecondObjSelectContact` | Link the second object or select the contact reaction by mode and relative X. |
| `x14_CountDownAnimSwitchAction` | Load the animation delay and check for a nearby action in area seven. |
| `x14_FaceCamCycleAreaSeven` | Face the camera and cycle the area-seven actions or wait for the next choice. |
| `x14_XformSubmitSemiTransparentGouraud` | Transform and submit a semi-transparent Gouraud triangle (`POLY_G3`) and its draw mode using GTE macros. |
| `x14_XformSubmitSemiTransparentGouraud2` | Transform and submit a semi-transparent Gouraud quad (`POLY_G4`) and its draw mode using GTE macros. |

All local functions in `x14` are matched.

## Spawn results

The callers ignore the results of these helpers. Keeping the null allocation
result in `v0` through the test prevents GCC from setting the active flag
value in the branch delay slot. Each returns zero on allocation failure.
On success, `x14_SpawnBossVariantEffect`, `x14_SpawnBossPigBag` and `x14_SpawnBossAimedShot` return
the full Z value stored in the child. `x14_SpawnBossSparkEffect`, `x14_SpawnBossGrabSpin`,
`x14_SpawnBossFallingHazard` and `x14_SpawnBossVortex` return the zero-extended integer half.
`x14_SpawnBossRollingShot` returns the angle and `x14_SpawnBossRollingAttack` returns the facing bit.

## Contact reactions

`x14_ChooseScriptedNormalReactContact`, `x14_ChooseContactReactClearScript`, and `x14_StartHitReactResetObjs` require a
hit from `Contact_TestBoxOverlapA`, a zero `sp_ContactBlocked`, and a first object
with `unkAC != 2` and bit 1 of `unk0` clear. All three clear
`sp_ScanCount` after handling a hit.

- `x14_ChooseScriptedNormalReactContact` and `x14_ChooseContactReactClearScript` use the same state values.
  Values of `unkAC` above 2 enter state 2, set direction to 1, and
  call `Contact_DecTimer98` with argument 1. Values below 2 set
  `other->unk6A`, clear `unkAC`, and call `common_SetHudAnimAndLatch` with
  arguments 16 and 0 before entering state 5 with substate 101.
- `x14_StartHitReactResetObjs` sets both objects to state 2 and clears their
  substates. It sets the first object's direction from the comparison
  of its integer X with the second object's X, then calls
  `Contact_DecTimer98` with argument 2.

## Sprite task variants

`x14_SetUpScaleSpriteActivate` and `x14_SetUpSubtypeAnimUpdate` both use the model at
`sp_StageSpriteModels[0]`. The first sets scale `0x6000` and uses the
fixed animation pointer `x14_fixedAnim`. The second selects
`x14_anims[unk3]` and calls `Anim_ReloadCountdown` during setup. It
writes `(0, 0x40)` to bytes `0xA5` and `0xA6` for subtype
zero, or `(-80, 0)` for other subtypes.

In state 1 both set `unk1` and submit the sprite through
`ObjList3_Push`. The second also advances the animation before
submission. State 2 is idle, and state 3 releases the sprite with
`Actor_FreeEffect`.

## Five-state animation handlers

The eight handlers from `x14_SpawnEffectSecondAnimClear` through `x14_AttackBossAimedShot` use
`unk7` to advance through animations 20, 21, an animation chosen by
`x14_PickAnimBoundsBits1`, and 18. They use `unk94` as an array of eight-byte
`X14Timing` records indexed by the signed halfword at offset `0xAE`.
The delay at offset 4 controls how long animation 18 runs. The handlers
that repeat animation 21 use `X14EventWork` at offset `0xB4` to keep
the remaining repeat count and the variant.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x14`.

| Enclosing routine | Internal split |
|---|---|
| `x14_UploadPalette` | `func_80115C70` |
| `x14_ExtendFourVtxThreeTimes` | `func_801172E8` |
| `x14_ResetSecondObjOnContact` | `func_8011C678` |
| `x14_CountDownAnimSwitchAction` | `func_8011CF9C` |
| `x14_ChooseVisDestPlayDeparture` | `func_8011D4F4` |
| `x14_RollBackForthAdjustingSpeed` | `func_8012137C` |
| `x14_InitAreaModelDispatchTwo` | `func_80122258` |

## Facing and distance

`x14_CheckFacingDistPullingIn` checks that the linked object is active and that both the
facing angle and the direction to the object are within 32 angle units
of the current rotation. It then accepts distances of at most 40 units.

For the horizontal facing test, use the same local `u32 mask = 1` to
isolate the low bit and compare it with the mask. This preserves the
unsigned comparison. A literal `1U` changes register allocation. Keep
the byte cast and the mask for the two angle stores in separate scopes
so GCC can reuse `v1`.
