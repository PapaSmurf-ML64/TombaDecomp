# Overlay `x06`

The local code begins at `x06_CameraMoveY`, which `x06_TrackCamSpawnGroupUpdate` calls twice. Its 18 switch tables are grouped by alignment in `x06.c`, `x06_event.c`, `x06_sprite.c` and `x06_motion.c`. The overlay also compiles the [shared area code](overlay_common.md). Refresh generated files with `python3 tools/sync_overlay_src.py x06`.

| Function | What it does | Status |
|---|---|---|
| `x06_CameraMoveY` | Move the camera vertically and clamp its speed outside the tracking band. Proposed name: `x06_CameraMoveY`. | matched |
| `x06_CameraRotate` | Rotate the view and update the camera translation. Proposed name: `x06_CameraRotate`. | matched |
| `x06_TrackCamSpawnGroupUpdate` | Track the camera, spawn a group and update the task after a delay. | matched |
| `x06_NpcUpdate` | Update the NPC and select dialogue by area and player position. | matched |
| `x06_DispatchObjUpdateArea` | Dispatch the object update by area. | matched |
| `x06_AppendFixedModelPartsRange` | Append fixed and position-dependent model parts in area zero. | matched |
| `x06_ScorePopupUpdate` | Animate six score digits and their trailing element, then release the slot. Proposed name: `x06_ScorePopupUpdate`. | matched |
| `x06_ScorePopupInit` | Reserve a score display slot and lay out the digits and trailing element. Proposed name: `x06_ScorePopupInit`. | matched |
| `x06_PlacePlayerCamAnimOffset` | Animate an offset from the parent and copy the position to the player and camera. | matched |
| `x06_SetSubtypePalDrawAnim` | Set a subtype palette and draw the animation relative to the camera. | matched |
| `x06_RaceCountdown` | Run the countdown, display the finish time or handle retry and exit. Proposed name: `x06_RaceCountdown`. | matched |
| `x06_ClockDigit` | Display a timed glyph or a clock digit and release it after the countdown. Proposed name: `x06_ClockDigit`. | matched |
| `x06_SpawnClockDigitList` | Spawn type 0x56 objects from a list of position offsets. | matched |
| `x06_PathAdvanceSegment` | Advance past empty or spent segments and update the path angles and height difference. Proposed name: `x06_PathAdvanceSegment`. | matched |
| `x06_PathAddSpeed` | Add signed speed to path progress and handle segment crossings in either direction. Proposed name: `x06_PathAddSpeed`. | matched |
| `x06_SelectMotionOffsetApplyFalling` | Select the motion offset and apply falling or oscillating motion. | matched |
| `x06_PathSpeedInput` | Apply the path speed command or adjust speed and rotation from held buttons. Proposed name: `x06_PathSpeedInput`. | matched |
| `x06_FollowPathJumpRestoreLinked` | Follow the path through a jump and restore the linked animation at landing. | matched |
| `x06_FollowJumpPathDelayRestore` | Follow a jump and delay the animation change after landing. | matched |
| `x06_ReduceSpeedAngleDifferenceSet` | Adjust speed from the angle difference and set the vertical velocity. | matched |
| `x06_CourseFollow` | Follow the course, handle jumps and update the player and camera angles. Proposed name: `x06_CourseFollow`. | matched |
| `x06_StartModelTransParentsState` | Trigger model transitions from the parent state and oscillate while unpaused. | matched |
| `x06_InitUpdateLinkedModelChild` | Initialize and update a linked model and its child transforms. | matched |
| `x06_InitTaskAdvanceAnimRelease` | Initialize the task, advance its animation, or release it. | matched |
| `x06_ResolveModelPtr` | Resolve the model pointer from the table entry offset. | matched |
| `x06_BlendModelMoveFourLinked` | Blend a model and move four linked objects apart and back. | matched |
| `x06_BlendNextModelInSeq` | Blend through three model pairs and adjust the camera offset in area zero. | matched |
| `x06_BlendInRevOrderBounce` | Reverse the model blend sequence and bounce once before settling on model zero. | matched |
| `x06_PosSpriteRelCamDraw` | Project saved X and Y relative to the camera and submit the visible sprite. | matched |
| `x06_InitAnimDispatchReleaseItem` | Initialize, animate, dispatch, or release the item according to its state. | matched |
| `x06_DrawSprite8` | Allocate and submit an eight-pixel sprite using the selected palette. | matched |
| `x06_ResetEventCountersArmUpdate` | Reset event counters and arm the update. | matched |
| `x06_ResetCountdownPausedDrawEvent` | Reset the countdown while paused and draw when the event is ready. | matched |
| `x06_DrawEventHud` | Draw the event HUD with separate gauge and counter sprite banks. | matched |
| `x06_DrawLiveTime` | Draw the live time label, separators and five digits. Proposed name: `x06_DrawLiveTime`. | matched |
| `x06_DrawTargetTime` | Draw the threshold time label, separators and five digits. Proposed name: `x06_DrawTargetTime`. | matched |
| `x06_AnimIconZeroDrawGauge` | Animate the icon at zero and draw a gauge from the linked task counter. | matched |
| `x06_DrawCounterDigits` | Draw one or two counter digits with an icon. | matched |
| `x06_DrawSpriteParts` | Draw visible sprite parts at their original size with optional mirroring. Proposed name: `x06_DrawSpriteParts`. | matched |
| `x06_ScaleAnimFrameDrawVis` | Scale and optionally mirror the visible parts of a sprite frame. | matched |
| `x06_DrawSpritePartsRotated` | Rotate each visible sprite part and mirror the corners according to facing. Proposed name: `x06_DrawSpritePartsRotated`. | matched |
| `x06_DrawSpritePartsScaled` | Scale the part offsets and dimensions before rotating each corner. Proposed name: `x06_DrawSpritePartsScaled`. | matched |
| `x06_ClassifyThreshold` | Classify the current value against three thresholds. | matched |
| `x06_RunPlayerUpdateRoutines` | Run both player update routines. | matched |
| `x06_TriggerContactReactDecLinked` | Trigger the contact reaction and decrement the linked task counter. | matched |
| `x06_ChooseResultScriptAdvanceDialog` | Choose the result script and advance its dialogue and player-control commands. | matched |
| `x06_SubmitVisible` | Test camera-relative bounds and submit visible objects by draw type. Proposed name: `x06_SubmitVisible`. | matched |
| `x06_AnimObjSpinArcRelease` | Animate the object, then spin through an arc and release it offscreen. | matched |

## Path indexing

Both segment searches use eight-byte points and a 16-bit index. Masking
the byte offset to 19 bits leaves every valid index unchanged and keeps
GCC 2.7.2 from merging the two point addresses. The backward search
reloads the index after subtracting the segment length from the total.

## Vertical camera

`x06_CameraMoveY` uses fixed-point arithmetic throughout. A union copies the
accelerated speed through a `float` field without converting the value. This
keeps GCC 2.7.2 from using the positive speed cap store for both paths.

## Rotated sprites

`x06_DrawSpritePartsRotated` and `x06_DrawSpritePartsScaled` keep the remaining part count in
`sp_RenderTemp`. Each coordinate adds two separately shifted products
to the projected origin. The scaled version first adjusts both
offsets and dimensions by the scale derived from `obj->unk64`.

The horizontal calculation at the unscaled top corner and the
scaled lower corner needs the second product in v1. Multiplying
the bound offset in place keeps that register in both orientations.
The other two unscaled top projections narrow the partial sum to
a halfword before the final addition.

## Clock glyphs

The group 4 spawn list in `x06_spawnLists` supplies exactly the selectors that
assign a glyph in `x06_ClockDigit`. Selectors 0 through 4 extract minutes,
seconds and hundredths from a 60 Hz counter. Selectors 10 and 11 select
their glyphs directly.

The HUD draws the live time from one copy of `g_MotocrossLastTime`. It reads the
threshold `g_MotocrossTime1st` separately for minutes, seconds and hundredths.
Both handlers calculate the two digits of each pair before drawing either
sprite.

## Path jumps

Both `x06_FollowPathJumpRestoreLinked` and `x06_FollowJumpPathDelayRestore` switch to the alternate path
at index 62 or 63 when input bit 0x10 is held. At alternate index 119
they rejoin the main path at index 170. Both clamp integer Y to the
interpolated path height minus 32 during ascent. On landing, the first
restores the linked animation immediately. The second sets a timer to
12 and restores the animation when the timer reaches −1.

## Score and player position

`x06_ScorePopupInit` uses the same six-digit layout and color thresholds as
[`func_80115C70` in x17](overlay_x17.md). It searches slots 7 through 0
and skips leading zeros before laying out the visible digits.

`x06_PlacePlayerCamAnimOffset` loads two palettes in state 0. In state 1 it rotates a
local offset, adds the parent's position and copies the resulting object
coordinates to the player and camera. It sets the player's bounds to
24 and 48 on each axis pair.

## Scaled sprite frames

`x06_ScaleAnimFrameDrawVis` uses a frame header with a part count and byte offset.
Each 16-byte part supplies texture coordinates, dimensions and signed
screen offsets. Clearing bit 0 of `unk2E` mirrors the part horizontally.
The ordering table starts 16 bytes into the frame buffer. Negative depth
offsets clamp to zero. The primitive cursor advances only for visible
quads whose table entry is less than 0xCA0 bytes from the buffer base.

## Angle-dependent velocity

`x06_ReduceSpeedAngleDifferenceSet` starts state 5 and takes the difference between
`unk8C` and `unkBA` modulo 4096. At zero difference it preserves
the signed speed at offset 0xB6 and sets vertical velocity to the
negative of 512 plus one quarter of that speed. For nonzero
differences it reduces the speed first. It adds half the reduced
speed below 2048 or one third otherwise, then negates the result.
The stored speed is clamped to zero after this calculation if negative.

## Model lookup

`x06_ResolveModelPtr` reads the signed 16-bit index at object offset `0xAC`.
It uses the 32-bit offset at word index `index + 1` in the table pointed to
by `sp_ModelFile`. It adds that offset to the table base and stores the
resulting pointer at object offset `0xA0`. Reusing the index local for the
base and the final address lets GCC allocate the registers without
explicit register assignments.

## Event gate

`x06_ResetEventCountersArmUpdate` arms the event by setting bit 0 of the first byte of
`g_HudState` and clearing its other bits. It clears bytes 2 and 3 and the
halfword at `0x4A`, then leaves the halfword at `0x4C` set to 1.

`x06_ResetCountdownPausedDrawEvent` checks the countdown only when `g_GameState.unk2` is
nonzero. In that case, a nonzero `unk7` reloads `g_HudFlashTimer` to 120.
The function calls `x06_DrawEventHud` with the event context when the
countdown is zero and the event is armed.

## Vertical motion modes

`x06_SelectMotionOffsetApplyFalling` selects an offset using the low two bits of `unk7A`.
It adds that offset to `unk34` and compares the limit and current
integer Y as signed halfwords.

| Mode | Offset in `unk74` |
|---|---|
| 0 | 0 |
| 1 | Random value 0–3, overwritten with 2 when the amplitude is zero |
| 2 | Random value 2–5, overwritten with 4 when the amplitude is zero |
| 3 | 4 |

While Y is below the limit numerically, the routine clears `unk69`,
adds `0x28` to the vertical speed up to `0x600`, and applies
the speed to the fixed-point position. At or above the limit it
sets `unk69` and adjusts integer Y to the limit before adding the
sine offset. The sine uses the phase at `0xBA` and the amplitude
at `0xB6`. This path also increments integer Y and clears the
vertical speed.

## Function boundaries

The four local modules have 48 routines. The sizes in `overlays/x06_syms.txt`
keep 21 of them together across 43 former internal boundaries. Refresh
an older checkout with `python3 tools/sync_overlay_src.py x06`.

Four of the former boundaries fell in delay slots.

| Routine | Former delay-slot boundary |
|---|---|
| `x06_RaceCountdown` | `0x8011700C` |
| `x06_ClockDigit` | `0x801172E8` |
| `x06_PathSpeedInput` | `0x80117C4C` |
| `x06_BlendNextModelInSeq` | `0x8011A7C0` |

## Threshold result and contact counter

`x06_ClassifyThreshold` compares signed halfwords using strict greater-than
tests. It returns the result for the first threshold exceeded, in
this order.

| Threshold exceeded by `g_MotocrossLastTime` | Result |
|---|---|
| `g_MotocrossTime3rd` | −1 |
| `g_MotocrossTime2nd` | 2 |
| `g_MotocrossTime1st` | 1 |

If no threshold is exceeded, it returns 0.

`x06_TriggerContactReactDecLinked` requires nonzero `g_GameplayActive`, overlap, and zero
`sp_ContactBlocked`. It puts the second object in state 2 and sets its
direction from the integer X comparison. After requesting a
positional effect, it sets the linked task's substates to 4 and 0,
subtracts 16 from its signed halfword at `0xD0`, and clamps a
negative result to zero.

## Area-zero model list

`x06_AppendFixedModelPartsRange` always appends parts 0 through 3 in area zero.
Positions 3862 through 5662 also include parts 4 through 8 before
them. The following entries come from `x06_digitCounts`. A value of 255
increments the completion byte and ends the loop. Binding the end
index to `v0` preserves the signed check against the file count after
the loop limit has been copied.

## Camera-relative sprite

`x06_PosSpriteRelCamDraw` saves the integer X and Y coordinates in state 0.
State 1 projects the saved values and clears integer Z. The sprite
is submitted for projected X in the inclusive range −64 to 384.
Subtype 5 also requires the unsigned halfword at `sp_CamPosX` to
be between 2000 and 2900 inclusive.
