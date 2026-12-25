# Area-overlay common module (x00_common)

All 17 area overlays start with the same engine module (code 0x800E9120-0x80113D98).
The other 16 areas include the same four C files from `src/overlays/x00/`.
The progress table counts these files once as a single module.

| Shared source | First function | Contents |
|---|---|---|
| `x00_effects_common.c` | `common_VariantAnimLifecycle` | Stage callbacks and effects |
| `x00_contact_common.c` | `common_ProjectOffsetWait10` | Contact offsets, child updates and subtype dispatch |
| `x00_common.c` | `common_ObjLifecycle10` | Object lifecycle, player actions and animation |
| `x00_movement_common.c` | `common_UpdateHorizSpeed` | Movement, collision and object updates |

Three jump tables end translation units. They are `jtbl_800E753C` (five entries),
`jtbl_800E7550` (nine entries) and `jtbl_800E8F14` (67 entries). Each is
immediately followed by the next table. Compiling across these boundaries
can add alignment padding and shift the following code.

The 90 animation pointers at `common_defaultAnims` sit between two groups of shared
jump tables. Keep their `INCLUDE_RODATA` beside `common_SetAnimFromStatus` so the
linker preserves that order.
Keep each jump table with the function that uses it.
The stage dispatchers call area-specific functions. In other areas those
addresses can fall inside unrelated code or data, so the linker uses
`overlays/area_callbacks.ld` for missing callback symbols.
After pulling the split, refresh all area overlays with
`python3 tools/sync_overlay_src.py`.

## Structures / globals
- `Obj` (include/obj.h): actor view. 0x06 sub-state, 0x0A state,
  0x10/0x14/0x18 x/y/z as `Fix32` (16.16, `.h.i` = integer half), 0x20 timer,
  0x24 anim pointer, 0x2E flags (bit0 = facing), 0x40/0x44 point at an x coordinate,
  0x80/0x82 velocity (8.8), 0xB0/0xB2 table indices.
- `OvlGameState` = g_GameState (0xC/0xE probably wind/scroll, 0x21 spawn counter).
- Player g_Player accessed as an `Obj` (needed for matching scheduling).
- g_PlayerWork: pointer to a u8 block (HUD/status?), fields 0x2, 0x8, 0xE, 0x2C.

## Function status
Matched: common_ApplyGravityStep, common_ClearHudActionState, common_ApplyVel8_8, common_SetHudFieldsTable4570, common_SetHudFieldsTable4578,
common_SetMirroredAngle84, common_CopyByte88ToRot, common_ClearActorState, common_RunTimerEffectUnlessSub5, common_AttachToCurrentObj,
common_SpawnLaunchBounceItemAtPlayer, common_StartAttackNudge12, common_SpawnFallingBlinkWithParent, common_SpawnType1FCounted, common_ResetMotionAnim1E,
common_AnimateWindDriftTimer (plus common_EffectsNop, common_MovementNop earlier).

Session 2 (agent O, 2026-11-28) added ~65 more matches (see `git log`).
The area table split restored the subtype switch in `common_UpdateSubtypeWithDepth9`, including the case previously labeled `func_800EB728`.

The overlay resplit converted header jump-table targets to labels where
there is no independent call, so many former case fragments now appear
inside the containing functions.

## Matching notes
- Player position reads must go through the g_Player struct, not D_800A53A8
  scalars, or GCC hoists the loads.
- Spawn helpers (common_SpawnFallingBlinkWithParent/CB8) need K&R definitions with `u8 id` and
  `s16 z` to get the original argument register order.
- `s32 x = p->h.i; p->h.i = flag ? x - 12 : x + 12;` gives the lh + delay-slot form.

## Matching notes (session 2)
- `g_PlayerWork` block: 0x2C = requested HUD/animation id, 0x2E = current id
  (0xFFFF = invalid), 0x8 = busy/flag byte, 0x20/0x28/0x2A shorts.
- Pad input `g_PadHeld` is re-read for every test: use a `volatile u16 *pad`.
  Order of declaring `f` and `pad` changes register allocation.
- `common_SetHudAnimIfChanged`: the duplicated `sh` comes from storing 0x2C twice
  (an inlined common_SetHudAnimAndLatch body).
- Multi-way pad tests match when each leaf assigns `o->unk2E` directly
  (cross-jumping) rather than through a temporary.
- Many "x = tbl[i]; o->unk6 = N" pairs need the 0x8C store BEFORE the state
  store; a permutation search over statement order finds these quickly.
- Scratchpad words with no linker symbol (0x1F8001A4, 0x1F80027E) break the
  overlay link even though cctest matches; index `sp_WorkMatrix[]` instead.
- Byte-distance stepping functions (ED87C/ED7B4) and speed-from-input
  functions (1068C/1070C) keep extra register copies that GCC won't reproduce.

## Session 3 (2026-11-28)
Matched: common_SetJumpVelFromPad, common_ReleaseAndResetAction, common_InitStageAnimSet, common_InitEffectFromSpawnDef, common_CarryCurrentObjMove,
common_StartHurtKnockback, common_SpawnEffect0DAboveTimer, common_ObjLifecycle10, common_IsActionAllowedInArea, common_BeginGrabAttack1C,
common_WaitChildState2Restart, common_SpawnRandomBurstOffset, common_HoldCurrentObjOnCircle, common_BurstFiveDebris, common_ExtendVariableJump,
common_FlyAlongAngleWithWind, common_ClassifyChargeLevel, common_SpawnSubEffectCopy, common_RecordTargetTestGrab.
- Pad reads can be written `*(volatile u16 *)&g_PadHeld` inline (re-materialises the
  address after stores instead of hoisting it).
- `lhu` + `bltz` on a u16 field = `switch` (GCC keeps the sign test); 0-12/13 tables.
- A `switch` whose cases share bodies still needs separate identical bodies to get the
  original compare tree (common_ClassifyChargeLevel).
- 12-byte x/y/z copies via lwl/lwr: copy a halfword-pair struct (`OvlPos16`).
- Empty extra 0x10 frame: unused `s32 unused[4]` local (common_WaitChildState2Restart).
- g_Stage (stage+area) compared as one word: separate `extern s32 g_Stage`.
- Statement-order permutation search (/tmp script) solved EAC50 and EB954.
- Obj gained unk1C, unk1E, unk2C, unk3C, unk5C, unk68, unkB8; OvlGameState unk7.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `common_VariantAnimLifecycle` | Select the animation index and update according to variant. |
| `common_ScorePopupDispatch` | Dispatch the display update to the current stage. |
| `common_SpawnStageScoreDisplay` | Spawn the current stage’s score display at the given position. |
| `common_ActorAnimLifecycle` | Initialize the actor, advance the animation and release the actor in state three. |
| `common_InitEffectSubtype` | Reset the actor and select draw priority and animation by subtype. |
| `common_SpinFallingEffect` | Apply spin and gravity, then check for contact on descent and remove the object. |
| `common_SpawnSixOffsetEffects` | Spawn six effects at signed offsets when slots are available and copy the source model. |
| `common_UpdateParticleBurst` | Spawn type 12 particles and update drift and rotation until expiry. |
| `common_SpawnShortAreaEffect` | Spawn a short effect and occasionally a second object under the area limits. |
| `common_SpawnStage1Effect0C` | Probably: in stage 1 areas 0-1 (unless flag g_EvilPigsDefeated&1), spawn a type-0xC/2 object at (x, y, z) for 8 frames. |
| `common_AnimateStageEffect` | Choose a stage effect and release it after animation, timeout or loss of visibility. |
| `common_UpdateEvent0EActor` | Probably: simple sub-type driven actor (0x3): type 1/2 fire event 0xE (arg 4/0) once, then wait for the animation (Anim_Tick) before setting 0x4 = 2. |
| `common_AnimateVisibleSubtype` | Run the subtype animation while visible and release the object after the final state. |
| `common_SpawnStageEffect` | Spawn the stage-specific effect and retain variant zero for later updates. |
| `common_SpinFallBlinkingEffect` | Use a stage-specific animation for a falling, spinning effect that blinks near expiry. |
| `common_UpdateBlinkingSprite` | Initialize and update a sprite, then blink it on a countdown before release. |
| `common_ChildFollowAndRelease` | Copy the parent position to the child and signal the child when the link ends. |
| `common_FollowPlayerFacingOffset` | Follow the player at a direction-dependent offset and track the parent state. |
| `common_OrbitParentWithTrails` | Orbit the parent and spawn trailing copies during its active states. |
| `common_UpdateSubtypeWithDepth9` | Update the subtype and follow the player’s draw order for subtype nine. |
| `common_InitAndDispatchEffectSub` | Initialize from the spawn table, skipping initialization for subtype nine, then dispatch updates. |
| `common_SpawnChildGroupAtParent` | Spawn children at the parent position for group IDs 0 and 5 through 9. Other IDs leave the count undefined. |
| `common_SpawnEightColorParticles` | Spawn eight evenly spaced particles in one of three colors. |
| `common_OrbitCameraFadeEffect` | Move around the camera position and reduce three channel values at subtype-dependent rates. |
| `common_DrawTransQuadG4` | Build the object transform matrix, project four local vertices with the GTE, and emit a semi-transparent POLY_G4 and draw-mode primitive. |
| `common_InitBoundsAndContact` | Set bounds and orientation and dispatch the selected contact handler. |
| `common_SpringModelCompress` | Compress the model under the player, count first activations and rebound on release. |
| `common_PulseTwoModelWeights` | Pulse two model weights with a staggered start and spawn the subtype effect. |
| `common_ProjectOffsetWait10` | Project offsets from the player angle, restore saved offsets and wait ten ticks. |
| `common_FollowChildRotAfterHit` | Copy child visibility and follow the child’s rotation after contact. |
| `common_InitSubtypeContactResp` | Set subtype bounds and wait for contact before advancing the response. |
| `common_StageHook` | Probably: stage-dependent hook (stage 0 / stage 9). Proposed name: `common_StageHook`. |
| `common_VariantBoundsLifecycle` | Set the bounds by variant, update animation and release the actor. |
| `common_ResetHudAndMotion` | Probably: reset HUD block counters/markers and the object's motion state. Proposed name: `common_ResetHudAndMotion`. |
| `common_ApproachTargetAngle` | Approach the indexed angle in steps of four, two or one and keep the low byte. |
| `common_SetRotFromIndexTable` | Probably: set 0x8C from one of two per-index byte tables, chosen by flag. |
| `common_StepAngleTowardTable` | Adjust the angle one step according to the wrapped difference from the second table. |
| `common_StartAnimDB0Sub5` | Probably: play sound 0x1C, start animation g_PlayerJumpAnim, reset and enter sub-state 5. |
| `common_AdvanceSwingQuadrant` | Probably: advance angle 0xB6 by HUD 0xE and toggle HUD byte 8 when crossing quadrant ranges. |
| `common_MoveVelX2AndFinish` | Probably: move x by velocity 0x7C between two helper calls, then finish. |
| `common_SteerHeldDirWithRot` | Steer one step toward the held direction and add a periodic rotation. |
| `common_LiftYBySubtypeIndex` | Probably: lift y by an amount depending on sub-type (0x3) and whether abs(index 0xB0) <= 5. |
| `common_SpawnBelowTypeLimit` | Spawn an object if its type-specific count is below the limit. |
| `common_MoveWithWindDrift` | Probably: move by (0xB6, 0xB2), drift with the wind/scroll vector, then commit position. |
| `common_WrapTurnByteAngle` | Scale a signed turn by four and wrap it to a byte angle. |
| `common_StartAnimAtFrame` | Start the requested animation at the given frame when the animation id changes. |
| `common_SelectIdleAnim` | Probably: pick idle animation; a windy variant in stage 3 when g_WindVelX != 0. |
| `common_TiltFrameRestoreIdle` | Adjust tilt by frame and facing, restoring the idle animation at the turn limit. |
| `common_HandControlToObj47C` | Probably: if 0xAC >= 2, make g_PlayerThrownObj the current object (g_HeldObj) and set its state 2/0. |
| `common_HandControlAndClear` | Probably: like common_HandControlToObj47C (hand control to g_PlayerThrownObj), then clear more state; sets 0xC7. |
| `common_SpawnPresetEffect` | Choose a preset effect and spawn it near the player when the scratchpad count permits. |
| `common_ClearStateWithSfx1C` | Probably: play sound 0x1C, clear HUD byte 8 and the object's state bytes. |
| `common_ResetMotionPickReleaseAnim` | Reset movement on contact and choose the release animation by facing direction. |
| `common_ReleaseGrabState` | Probably: release a held/grab state (sound 0x1C, clear grab fields) when flag 0x69 is set, or when the held object (g_LinkedObj, type 0x14) reports contact. |
| `common_SetFacingFromPad` | Probably: keep facing bit of 0x2E, then set it from pad input g_PadHeld (0x20 / 0x80). Proposed name: `common_SetFacingFromPad`. |
| `common_SetFacingAndVertFromPad` | Probably: common_SetFacingFromPad plus flags 8 (pad 0x10) and 4 (pad 0x40). |
| `common_DirFlagsFromPadUpLR` | Probably: like common_DirFlagsFromPad but derives 0x2E from up/left/right input and the old facing bit. |
| `common_DirFlagsFromPadUpLR2` | Probably: variant of common_DirFlagsFromPadUpLR (directional flags from pad input and facing). |
| `common_DirFlagsFromPad` | Probably: compute 0x2E direction flags from pad input g_PadHeld and current facing. Proposed name: `common_DirFlagsFromPad`. |
| `common_SwitchAnimMapFrame` | Select an animation and map the current frame to its new sequence. |
| `common_SelectMoveAnim` | Choose an animation from movement speed, input and state and start it when it changes. |
| `common_SetAnimFromStatus` | Copy the shared animation table to the stack and select the entry indexed by the status block. |
| `common_SelectActionFromContact` | Clear contact flags and choose the next action based on contact type and mode. |
| `common_ResolveContactAltAction` | Choose a contact response by direction and speed, or switch to action 31. |
| `common_ContactResponseOrFall` | Select a contact response and accelerate downward when unsupported. |
| `common_AccelerateFallToContact` | Apply vertical acceleration until contact or the transition speed is reached. |
| `common_NudgeDownProbeGround` | Probably: if flag 0x69 set nudge y down 2 px, then call Coll_ProbeGroundThreePoints(o, 0, 0). |
| `common_PlayerAreaInit` | Probably: initialize player object, HUD block, stage callback and area entry state. |
| `common_SelectActionByFlags` | Select an action by request and event flags, returning 255 for unavailable requests. |
| `common_SelectActionAndAnim` | Select an action and animation from the direction flags and packed action codes. |
| `common_UpdateSelectedAnim76` | Select an animation by mode and occasionally restart animation 76 in mode one. |
| `common_PlayerStandingUpdate` | Handle standing actions, starting movement and button-triggered transitions. |
| `common_PlayerRunAndWallUpdate` | Handle horizontal input, sustained wall contact and direction changes. |
| `common_StartAnim4WithTrail` | Start animation four, spawn a trailing effect when enabled and advance movement. |
| `common_PlayerWindDriftUpdate` | Choose the wind animation, drift, and steer while updating the movement timer. |
| `common_EnterHeadingSubstate3` | Probably: flag HUD byte 8, stop vertical motion, 10-frame heading state, sub-state 3. |
| `common_DecelSaveSpeedRelease` | Slow horizontal movement, save the remaining speed and reset the held state. |
| `common_PlayerAirborneUpdateA` | Update jump timing, airborne movement, landing actions and nearby interactions. |
| `common_ResetWithSfx1COr3E` | Probably: play sound 0x1C, reset; if flag 0xBE&0x20, play sound 0x3E and spawn two effects at the object. |
| `common_Init10FrameHeadingSub3` | Probably: init a 10-frame state (heading by facing) and enter sub-state 3. |
| `common_PlayerAirborneUpdateB` | Handle jump timing, airborne movement and landing transitions. |
| `common_FlagHudEnterSub4` | Probably: flag HUD block (byte 8 = 1, byte 7 = facing flags) and enter sub-state 4/3. |
| `common_PlayerJumpHoldUpdate` | Vary jump height with the held button, then check for contact and descent. |
| `common_ResetAndSelectState1F` | Probably: play sound 0x1C, reset, then state 0x1F/1 if flag 0xBE&0x20 else 1/0. |
| `common_OffsetHeldObjByReleaseDir` | Probably: offset the held object according to the release direction. |
| `common_PlayerHeldDirAction` | Select a directional action and handle movement, release offsets and landing. |
| `common_OrbitOriginSignedRotA` | Position the actor around its origin and set rotation from the signed phase. |
| `common_StartFadeSfxCopyObjByte` | Probably: start a fade, play sound 3 with arg, copy a byte of g_LinkedObj into the HUD block. |
| `common_PlayerSwingSpinGrab` | Probably: climb/swing around a held object with directional spin, release and landing states. |
| `common_PlayerLaunchAndGrabCheck` | Select launch speeds, switch animation on descent, and check for a grab. |
| `common_ReleaseHeldPickDirState` | Release the held object and choose the next state from directional input. |
| `common_StopAndStepForward14` | Probably: enter a 10-frame heading state, stop all motion, and step x 14 px in the facing direction. |
| `common_PlaceOnCircle` | Probably: place the actor on a circle around its origin (0x30/0x34 + 0xB8/0xBA) at angle `a` (mirrored when facing left), radius from the HUD block byte 1. Proposed name: `common_PlaceOnCircle`. |
| `common_PlayerSwingMovingTarget` | Swing around a moving target and release on contact. |
| `common_StartAnimDB0NextSub` | Probably: play sound 0x1C, start animation g_PlayerJumpAnim, set 0x8C from index table, next sub-state. |
| `common_PlayerJumpRotOrFall` | Rotate through a jump and change movement state if the landing timer expires. |
| `common_StartAnimDB0Sub5Table` | Probably: play sound 0x1C, start animation g_PlayerJumpAnim, set 0x8C from index table, sub-state 5. |
| `common_PlayerJumpRotLanding` | Rotate through a jump, then play the landing animation and reset movement. |
| `common_StartAnimE00NextSub` | Probably: play sound 0x1C, start animation g_SharedObjAnimB, set 0x8C from index table, next sub-state. |
| `common_PlayerVerticalLaunch` | Update the vertical launch, handle contact and reset after the landing animation. |
| `common_OrbitHeldObjAdvanceAngle` | Position the actor around the held object and advance the angle. |
| `common_PlayerSwingHeldObj` | Swing with the moving object and handle release or a drop. The original leaves the unused phase argument uninitialized on the first call. |
| `common_OrbitOriginSignedRotB` | Position the actor around its origin and set rotation from the low byte of the angle. |
| `common_PlayerDescentOrLandAnim` | Choose a landing animation or move down nine pixels and forward two. |
| `common_PlayerSwingSavedPos` | Swing about the saved position and check release inputs. The original leaves the unused phase argument uninitialized on the first call. |
| `common_PlayerResetOrDropForward` | Reset movement, then switch animation or drop forward on input outside stage 0 area 3. |
| `common_PlayerSpinFallRecover` | Spin during the fall and turn back toward the target angle on recovery. |
| `common_PlayerCountStruggleInput` | Probably: count direction presses within a time limit and interrupt the action on damage. |
| `common_PlayerResetCheckOverhead` | Reset movement on input or contact and test clearance at three heights. |
| `common_AccelVerticalLimit40_120` | Adjust a fixed-point setting with held input and clamp the result to 40 through 120. |
| `common_SetChargeAnim31` | Probably: set HUD animation 0x31; animation frame from 0x84 when 0xB4 > 0x28, else 15. |
| `common_PlayerSwingArcUpdate` | Adjust swing speed, trace the arc and stop or reverse on contact. |
| `common_LookupLaunchSpeedByAngle` | Choose launch speeds from facing and directional input after the angle lookup. |
| `common_SyncHealthOrGameOver` | Probably: when the counter 0x98 changes, mirror it to the HUD/game state; at <= 0 trigger game over. Proposed name: `common_SyncHealthOrGameOver`. |
| `common_ClampOrCheckHeightLimit` | Set the height limit and clamp Y or return 2 when the object passes the margin. |
| `common_StartFastFallResponse` | Select a fast-fall response from vertical speed, area and height limits. |
| `common_PlayerKnockbackAirSpin` | Probably: player defeat, drowning and respawn state machine across water, pit and knockback transitions. |
| `common_PlayerDamageKnockback` | Apply knockback, choose the damage animation and transition to landing. |
| `common_PlayerHurtFallSequence` | Update health and play the knockback, fall and landing sequence. |
| `common_PlayerFallRespawn` | Probably: player fall, recovery and respawn sequence (cases 0..9). |
| `common_StartTransitionWait180` | Start a transition and clear two flags after 180 frames. |
| `common_Reactivate10FrameHeading` | Probably: (re)activate the object in a 10-frame heading state, state 1/2/3/0. |
| `common_ApplyWindDriftAndVel` | Probably: apply wind drift, update 0x1 from frame parity unless HUD busy, then apply velocity. |
| `common_PlayerHorizKnockbackSpin` | Apply horizontal knockback, spin for a timed interval and recover on contact. |
| `common_CountUnsuppressedFlags` | Count two flags unless the current area or mode suppresses them. |
| `common_ApplyStageHeightDrift` | Set vertical drift from player height, stage and area, skipping selected actions. |
| `common_SelectStage10ZoneValue` | Select a value by mode and stage, using X position in stage ten. |
| `common_SelectStageRecoveryPoint` | Select a recovery point by stage and area and apply the damage or drift state. |
| `common_PlayerApplyPendingEvent` | Reset movement and select the next player action from the pending event. |
| `common_PlayerDispatchAction` | Read input, dispatch the player action, update rotation and check for damage. |
| `common_PlayerDispatchSubstate` | Dispatch the substate and skip the final update for two state-five modes. |
| `common_PlayerResetFirstTime` | Probably: reset state, start animation g_PlayerIdleAnim, invalidate HUD ids, set first-time flag g_AreaEnteredFlag, next sub-state. |
| `common_PlayerReleaseAndResume` | Clear held actor flags and reset the animation on contact. |
| `common_PlayerDispatchScripted` | Dispatch the scripted player action and skip the contact check for excluded states. |
| `common_PlayerMoveAndProbe` | Dispatch movement, clear temporary flags and check for contact. |
| `common_PlayerMainStateMachine` | Probably: handle scripted depth/lane jumps, snap depth to multiples of 90 and restore control on landing. |
| `common_StageHook1Or10` | Probably: stage-dependent hook (stage 1 / stage 10). |
| `common_SetAnim0DSpawnEffect2` | Probably: set animation 0xD, spawn effect 2 at the object; current object (if type 2) to sub-state 2. |
| `common_ApproachLinkedShareRot` | Approach a linked actor, synchronize facing and rotation, then release on input. |
| `common_PlaceCurrentObjAbove` | Probably: put the current object g_HeldObj on top of this one (copy facing and x, y + 0xBA). |
| `common_ApproachLinkedAlignWait` | Approach and align with the linked actor, then wait for action input. |
| `common_ApproachLinkedTrackPos` | Approach the linked actor, track its position and handle the type 11 release action. |
| `common_AlignLinkedPickRot` | Align with the linked actor and select its substate and rotation according to type. |
| `common_StopAndCopyTableRot` | Probably: stop/reset motion, set 0x8C from the index table and copy it to the current object. |
| `common_ApproachLinkedReleaseType` | Approach the linked actor, align the pair and handle release by actor type. |
| `common_AttachAboveCurrentObj` | Probably: attach to the current object g_HeldObj: copy its x, sit 0x70 above it, copy 0x8C. Proposed name: `common_AttachAboveCurrentObj`. |
| `common_ApproachLinkedFollow` | Approach the linked actor and follow its position until the release input. |
| `common_AttachLinkedOffset` | Probably: like common_PlaceCurrentObjAbove with effect 2 spawned; carried object sits 0x70 above. |
| `common_ApproachLinkedTakePos` | Approach the linked actor, then set its position until the release input. |
| `common_PlaySfx9Anim0DSpawnEff2` | Probably: play sound 9, set animation 0xD, spawn effect 2 at the object, advance sub-state. |
| `common_MoveTowardActor11Ticks` | Move toward a second actor and advance on arrival or after eleven ticks. |
| `common_AlignLinkedDispatchType` | Align the player with the linked object and dispatch its type-specific action. |
| `common_ResetActorTableRot` | Probably: reset actor state fields; 0x8C from the D_80114638 index table. |
| `common_TurnToFacingAndCheckGrab` | Turn toward the facing limit and handle landing, grab and action requests. |
| `common_CheckButtonHudAnimEF` | Probably: on button press, choose HUD animation 0xF (pad 0x40 held) or 0xE and enter sub-state 7 = 2. |
| `common_CheckButtonHudAnimF` | Probably: if a button (mask sp_PadPressed) is pressed/held, set HUD 0x2C = 15 and sub-state 7 = 2. |
| `common_CarryObjJumpRelease` | Carry a held object through a jump and release it according to its type. |
| `common_CarryObjJumpSpawnReplace` | Carry a linked actor during a jump and create a new object with its attributes on release. |
| `common_ResetAndPickState2A2B` | Probably: reset; if the current object is type 0x1C pick state 0x2A/0x2B by g_MushroomEffect and set 0xAB bit 7. |
| `common_CarryReleaseCheckLand` | Carry and release the linked actor, then test for landing or another grab. |
| `common_CarryDriftCheckFall` | Move the linked actor and change state when falling or touching ground. |
| `common_PositionHeldDispatchType` | Position the held object and dispatch its action by type. |
| `common_ResetMotionDispatchLinked` | Reset movement and dispatch by the linked object type. |
| `common_TimedMoveAnim40Or60` | Choose a forty- or sixty-tick movement sequence and restore the angle when it ends. |
| `common_TimedMoveAnimRestore` | Run a timed animation and apply a facing-dependent launch speed for the moving variant. |
| `common_StageHook3Or4` | Dispatch the stage 3 or 4 hook. The action dispatcher passes an unused player pointer. |
| `common_PlayerSlideInitAndInput` | Select the initial animation and handle facing changes, action buttons and ground contact. |
| `common_InitSlideSpeedClamp` | Probably: (re)initialise the player-like object: clear flags, clamp 0xB2 to +-0x144 by facing, sub-state 1. |
| `common_SlideHighSpeedTurnSfx` | Adjust rotation at high speed and play a stage-specific sound every 32 ticks. |
| `common_EnterState10Sub2` | Probably: enter state 0x10/2; when flags 0xA6 bits 1-2 set, also stop all motion. |
| `common_SlideFallAndLandJump` | Limit horizontal speed, turn through the fall and check for a jump on landing. |
| `common_SlideDescentUpdate` | Select the facing animation during descent and handle contact or release. |
| `common_DepthMove120AfterFlag` | Move 120 units in depth after the transition flag clears. |
| `common_DepthMove90AfterFlag` | Move 90 units in depth and adjust height in stage 1, area 4. |
| `common_DepthStageLaunchGravity` | Select launch velocity by stage and area, apply gravity and return control on landing. |
| `common_DepthJumpAlignLane` | Move between depth lanes during a jump and check for contact before the next step. |
| `common_DepthMoveByStage` | Choose depth movement by stage and alternate depth and height in stage 1, area 4. |
| `common_StepSidewaysAnim44` | Step sideways during animation 44, then return to normal movement. |
| `common_StartAnimF94SetZ` | Probably: play sound 0x1C, start animation g_PlayerDepthJumpAnim, set z from 0xF6, sub-state 3. |
| `common_ResetDepthState` | Probably: reset object for a new state (0xF = -8, 0x8C from index table, state 1/0/0). |
| `common_JumpAdjacentDepthPlane` | Jump to the adjacent depth plane and restore control after landing. |
| `common_LaunchToTargetDepth` | Launch toward the target depth and restore control after the landing animation. |
| `common_HeldDirHorizMove` | Apply horizontal motion while a direction is held and reset on release. |
| `common_PlayerClimbUpdate` | Probably: climb up or down, check for a ledge and allow jumping away. |
| `common_TimedAnimSnapDepthLane` | Run the timed animation and snap depth to a multiple of 90 when either side makes contact. |
| `common_MapHeldDirToFacingAngle` | Map held directions to a facing-relative direction index and angle. |
| `common_SelectFacingAngleTable` | Select one of three facing-relative angle tables for the held direction. |
| `common_DescendToSavedHeight` | Reset movement, descend to a saved height and restore control. |
| `common_TwoPhaseVerticalMove` | Move vertically over two timed phases and signal the current task. |
| `common_AccelUpToHeightLimit` | Reset movement and accelerate upward until the object crosses the height threshold. |
| `common_ResetStartAnim8A8` | Probably: reset HUD/object state, start animation g_PlayerIdleAnim, next sub-state. |
| `common_CheckLinkedJumpLand` | Check the linked actor type before jumping and reset movement on landing. |
| `common_ResetStartAnim8A8Sub4` | Probably: like common_ResetStartAnim8A8 but invalidates the HUD animation id (0x2E = 0xFFFF), sub-state 4. |
| `common_CountdownJumpToDescent` | Adjust jump velocity during the countdown and reset the animation on landing. |
| `common_SetHeldObjChainActive` | Set the held object’s activity by type and activate the last object in a chain. |
| `common_FollowHeldRestoreChain` | Follow the held object, then restore its child chain and select a release action. |
| `common_StopRestoreHeldShift16` | Stop movement, restore held-object activity and shift the actor by sixteen pixels. |
| `common_TryStartButtonAction` | Probably: on button press start an action (state 2/0); returns 1 if started. |
| `common_StartAnimF0CSfx1E` | Probably: start animation g_PlayerSlideAnim, flag HUD, play sound 0x1E, set HUD x speed from g_LinkedObj 0x6E by facing. |
| `common_SwingHeldObj12Frames` | Track a held object and swing to the other side over twelve frames. |
| `common_KeepContactOffset` | Maintain the offset from the contact object or step away when contact ends. |
| `common_StopStepSideways` | Stop horizontal and vertical movement and step sixteen pixels according to input or facing. |
| `common_AttachClimbChangeSides` | Attach to the target and handle vertical movement, side changes and release. |
| `common_SelectDirAngle10Ticks` | Set the direction and angle from held buttons and select an idle frame after ten ticks. |
| `common_SetTwoAnglesFromFrameA` | Set two angles from the low four bits of the frame index. |
| `common_SelectEightDir10Ticks` | Select eight-way movement and idle frames from directional input. |
| `common_PlayerFlySteerAndBoost` | Steer toward the selected direction, boost on input and check the vertical limits. |
| `common_SetTwoAnglesFromFrameB` | Set the same two angles as `common_SetTwoAnglesFromFrameA` for the second handler. |
| `common_PlayerFlyFrameSteer` | Steer toward the frame direction and adjust speed for boost and exit inputs. |
| `common_LaunchUpSwitchDescentPose` | Launch upward, set the descent pose by facing and handle contact. |
| `common_SetAnim44State3E` | Probably: call common_SetHudAnimAndLatch(o, 0x44, 0) and switch to state 0x3E. |
| `common_SlowJumpRotToLinked` | Rotate during a slowing jump and transition on contact or timeout. |
| `common_FootstepSfxAndWallAnim` | Alternate sounds during movement and select an animation from the contact flags. |
| `common_PlayerStateStubD464` | Probably: dispatch player state-5 sub-modes via jump table `jtbl_800E8F14`. |
| `common_HandleButtonByHoldMode` | Handle a button press according to movement mode and held-object state. |
| `common_AccelDownClamp800` | Probably: accelerate 0x7E downward (clamped at -0x800); sub-state 2 when 0xCC == 3. |
| `common_Init10FrameHeadingState2` | Probably: init 10-frame state (heading by facing), state 2 / sub-state 3. |
| `common_AccelUpToDescentPose` | Accelerate upward and switch to the descent pose on contact or downward motion. |
| `common_SelectMoveGroupIndex` | Choose the jump table index by speed group and active flags. |
| `common_DecelHorizFourBands` | Reduce speed in four bands for each movement type and stop within eight units of zero. |
| `common_AdjustHorizAirSpeed` | Adjust horizontal air speed by direction, movement group and vertical speed. |
| `common_ApplyGroupJumpGravity` | Probably: select movement jump parameters from player flags and speed group and apply vertical speed. |
| `common_ApplyJumpGravity` | Apply gravity according to jump hold time and clamp vertical speed in both directions. |
| `common_SelectJumpVelByHold` | Set vertical speed from the selected jump parameters and hold time. |
| `common_UpdateHorizSpeed` | Update horizontal speed from the movement group, controller mode and facing flags. |
| `common_AccelTowardFacingOrStop` | Use movement group thresholds to accelerate toward the facing direction or slow to a stop. |
| `common_AdjustSpeedTwoDirFlags` | Adjust speed using the movement group and the two direction flags. |
| `common_ApplySpeedAdjustClamp` | Apply one of three speed adjustments and clamp to the movement group limit. |
| `common_SlowAtFourRatesClamp` | Slow horizontal motion using four rate bands and clamp to the group speed limit. |
| `common_AccelerateTowardFacing` | Probably: accelerate the 0xB2 speed towards the facing direction (0xBE bit0), with stronger steps when reversing and clamped to +-0x500. Proposed name: `common_AccelerateTowardFacing`. |
| `common_SlowHorizGroupThresholds` | Apply speed-dependent deceleration from the selected movement group and stop near zero. |
| `common_ApplyFourDecelRates` | Use the three speed thresholds for the current group to select one of four deceleration rates. |
| `common_SetHorizSpeedFromPad` | Set horizontal speed from the direction buttons and the current speed level. |
| `common_AdjustVertSpeedDownPad` | Adjust and clamp vertical speed according to the down button. |
| `common_InitBoundsModelVariant` | Initialize collision bounds, model and animation from the variant tables. |
| `common_FadeOffsetPlayerEffect` | Fade an effect beside the player and copy the player’s visibility flag. |
| `common_FadePlayerEffect` | Fade an effect above the player and draw it one priority lower. |
| `common_UpdateSubtypeLifetime` | Probably: per-subtype update, then count down lifetime 0x22 (deactivate-ish flag at 0) and refresh it on hit (0x6A). |
| `common_ActorLifecyclePause45` | Initialize and release a variant actor, pausing updates during player states four and five. |
| `common_StageHook0_4_10` | Probably: stage-dependent hook (stages 0 / 4 / 10). |
| `common_SpawnActorOrList` | Spawn a single object or a list, using random and flag-based choices for special entries. |
| `common_SlopeMoveOrFall` | Move along the slope on contact, fall otherwise and turn toward the slope. |
| `common_FollowParentUntilRelease` | Follow the parent until the camera position or parent angle triggers release. |
| `common_CarryPlayerThenFall` | Carry the player by the parent’s movement, then spawn the paired effects and fall. |
| `common_DebrisFall` | Probably: falling debris: accelerate down (max 0x400) until Coll_ProbeSideA hits ground, then flag and advance. Proposed name: `common_DebrisFall`. |
| `common_DropLaunchPairStageAnim` | Apply gravity, launch two objects and choose a stage animation. |
| `common_ClearStateAndVelY` | Clear state, y velocity and 0x84-0x8C. Proposed name: `common_ClearStateAndVelY`. |
| `common_SetState2ClearVelY` | Set state 2, clear y velocity and 0x84-0x8C. |
| `common_InitChildFromParentPos` | Probably: init a child object from its parent (0x90): state 2, copy parent x/y into 0xB4/0xB6. |
| `common_DispatchIfVisible` | Thin wrapper around Obj_DispatchIfVisible. Proposed name: `common_DispatchIfVisible`. |
| `common_RiseUntilGroundProbe` | Probably: rise 4 px per frame until Coll_ProbeSideA reports ground; then take angle from sp_GroundSlope. |
| `common_SetStageAnimCheckGround` | Use the stage flags to select an animation, then test for ground and wait for a state change. |
| `common_CallAreaHook16814` | Probably: call func_80116814 unless in area 0x21 with BCA2 == 1. |
| `common_DropShakeSpawnEffect` | Drop on activation, shake on failure and spawn an effect on contact. |
| `common_CheckSubtypeFlagOrShake` | Test the subtype flag before activation or release and shake on failure. |
| `common_SelectStageGfxDispatch` | Select stage graphics and object dimensions, then dispatch by state and subtype. |
| `common_StartAnimFromTypeTable` | Probably: select animation 0x74 from the per-type table and start it with 0x76. |
| `common_AnimTick` | Thin wrapper around Anim_Tick (animation step). Proposed name: `common_AnimTick`. |
| `common_SinkSnapGround32` | Probably: stop, then sink 4 px/frame snapping to ground for 0x20 frames, then reset state. |
| `common_TimedMoveRestrictStage2` | Move for a fixed time and limit horizontal travel in stage two. |
| `common_JumpArcResetOnLand` | Apply gravity during a jump and reset on contact or landing. |
| `common_ArcToDepthMultiple90` | Move toward a multiple of ninety in depth while jumping and stop on landing. |
| `common_KeepPlayerOutDispatch` | Constrain horizontal movement near the object and dispatch its timed movement and effect states. |
| `common_TimerSpawnStageEffect` | Spawn an effect after a 60-tick delay and restore player control on contact. |
| `common_InitSubtypeBoundsDispatch` | Initialize subtype bounds and animation, then dispatch by object state. |
| `common_Stage1DispatchHook` | Probably: area-dependent dispatch (g_GameState.unk28 == 1). |
| `common_Stage3DispatchHook` | Probably: area-dependent dispatch (g_GameState.unk28 == 3). |
