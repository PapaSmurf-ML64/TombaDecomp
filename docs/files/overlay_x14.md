# Overlay `x14`

Local code starts at `func_80115524` with a game state check. The area
also compiles the [shared area code](overlay_common.md).

The 25 switch tables are grouped by alignment. From `func_8011EC04`
through `func_8011F7E0`, consecutive five-entry tables start four bytes
apart modulo eight. Each therefore needs a separate object so that the
compiler can align its first table without inserting padding between
tables. The offsets and position data stay in separate read-only sections.
Refresh with `python3 tools/sync_overlay_src.py x14`.

The spawn module starts at `func_80116DF8`. Its five-entry switch
table shares the start of the module's read-only section with the label
`func_80115274`. The preceding height offsets stay in `x14_offsets`.

## Matched functions

| Function | What it does |
|---|---|
| `func_80115524` | Update movement according to player state and check held buttons. |
| `func_8011570C` | Dispatch area updates, run the transition sequence and shake the camera in area seven. Proposed name: `x14_AreaUpdate`. |
| `func_80115D60` | Cycle area palettes and select the first model part. |
| `func_8011606C` | Follow the parent while its substate matches the sprite variant. |
| `func_801163EC` | Spawn type 0x23 with the requested variant at the parent’s position. |
| `func_80116464` | Play the first animation once or move the other variants for a random duration. |
| `func_80116778` | Spawn type 0x4F using the integer parts of the parent’s coordinates. |
| `func_801167E0` | Animate the sprite for 120 updates before releasing it. |
| `func_80116C1C` | Spawn twelve triangles at an offset from the parent. |
| `func_80116DF8` | Follow the parent and spin a triangle as its edge extends and retracts. |
| `func_80116FA0` | Spawn two groups of twelve effects at staggered angles. |
| `func_80117AB0` | Dispatch effects and emit paired or periodic children. |
| `func_80118420` | Alternate steady rotation with gradual reversals. |
| `func_8011855C` | Rotate through half a turn when the parent changes direction. |
| `func_80118694` | Spawn four linked parts, rotate the parent and transform each part. |
| `func_801170E4` | Extend four vertices three times, rotating between cycles. |
| `func_80117398` | Retract four vertices twice, rotating between cycles. |
| `func_80117664` | Spawn a type 0x61 object with subtype 3 and a 32-tick timer. |
| `func_801176E0` | Set the triangle rotation and move the vertices down until the timer expires. |
| `func_801212D4` | Roll back and forth, adjusting speed to the slope and pausing at each end. |
| `func_8012175C` | Initialize and update sprite and rolling model variants. |
| `func_80121B04` | Spawn type 0x48 at a camera offset using the integer part of the parent’s Z coordinate. |
| `func_80121B90` | Choose a nearby spawn point and spawn a pair facing opposite directions. |
| `func_8011EC04` | Spawn an effect at the end of animation 21 and clear the event flag. |
| `func_8011ED78` | Spawn type 0x46 after animation 21. |
| `func_8011EEE4` | Select one spawn or three spawns at different angles. |
| `func_8011F158` | Spawn type 0x4B beside the parent after animation 21. |
| `func_8011F2C4` | Repeat with successive variants for a randomly selected number of cycles. |
| `func_8011F4A4` | Repeat once, advancing the randomly selected variant modulo four. |
| `func_8011F674` | Spawn type 0x48 when animation 20 begins. |
| `func_8011F7E0` | Spawn type 0x4F, reset the animation state and set the completion flag. |
| `func_8011C620` | Reset the second object on contact and spawn an effect for type 10. |
| `func_8011C6B4` | Choose the contact response from the relative horizontal positions. |
| `func_8011CBD0` | Set the selected animation and its four bounds. |
| `func_8011CC8C` | Use bits 1 to 3 of `unkB8` to select an animation and its bounds. |
| `func_8011C384` | Choose the contact reaction and clear the script state before dispatch. |
| `func_8011C0B0` | Choose the scripted or normal reaction after contact. |
| `func_801168F0` | Initialize the sprite and update its animation and triggered substate. |
| `func_80119FEC` | Set the sprite bounds and animation, then update or release it. |
| `func_80116210` | Initialize and animate the sprite at its parent-relative offset. |
| `func_8011CC3C` | Check whether the point is inside the camera bounds. Proposed name: `x14_IsInCameraBounds`. |
| `func_80115BF0` | Run the object update. |
| `func_80115C50` | Upload a 16-color palette to one of four VRAM rows. Proposed name: `x14_UploadPalette`. |
| `func_8011EB94` | Play the sound selected by the current area. Proposed name: `x14_PlayAreaSound`. |
| `func_8011EBCC` | Play the sound selected by the current area using the second table. Proposed name: `x14_PlayAreaSound2`. |
| `func_8011C334` | Run the hit reaction and clear the scratch counter on overlap. |
| `func_8011BEE4` | Run the contact reaction and reset the second object on a hit. |
| `func_8011C1A8` | Trigger the nonzero-subtype object on contact and update the first object when allowed. |
| `func_80115FEC` | Spawn a child at the parent position with its substate and a lower draw priority. |
| `func_80115F60` | Spawn a type 0x15 child carrying the parent state and position. Proposed name: `x14_SpawnType15Child`. |
| `func_80118960` | Initialize, update, or release the object according to its state. |
| `func_801189F4` | Reflect the direction at the screen margins and play a sound. |
| `func_80119D30` | Turn the model and calculate an offset from the player’s distance and angle. |
| `func_8011A4B4` | Reverse facing and launch the player, then apply the area offsets until landing. |
| `func_8011A7C0` | Align the player with the linked object and release it on a button press. |
| `func_8011AB74` | Scale and rotate the parts of a sprite, mirror by facing and draw with the original texture colors. Proposed name: `x14_DrawSpriteParts`. |
| `func_8011B350` | Double the scale adjustments, tint the sprite and advance the primitive buffer only when submission succeeds. |
| `func_8011DAB0` | Bounce twice, spin on the second bounce and wait after landing. |
| `func_8011CFA0` | Choose one of sixteen destinations in view and play the departure and arrival animations. |
| `func_8011D894` | Select an action by elapsed time, face the camera and dispatch the area handler. |
| `func_8011E824` | Initialize the event and dispatch the active and hit reaction states. |
| `func_8011E55C` | Run a timed area event and restore the animation after it finishes. |
| `func_80118EA8` | Pull in the linked object, bounce around the screen, change scale and set the area flag. |
| `func_801197E8` | Move vertically between two limits selected by area. |
| `func_8011994C` | Orbit a linked object, spin, or move between horizontal or vertical limits according to area. |
| `func_8011DE4C` | Time the animation changes and set the player’s facing direction. Case 5 reads the player pointer before assigning it, as in the original. |
| `func_8011E194` | Track a falling object, play the impact effect, then bounce and settle. |
| `func_8011BCE0` | Check the game state flag before applying the directional hit reaction. |
| `func_8011BF60` | Select a hit test and reaction by area and subtype. |
| `func_8011C73C` | Test the horizontal sweep and record the object contacted. |
| `func_8011C840` | Enter state 2 and trigger an effect on overlap. |
| `func_8011CAF4` | Clear the contact flag on landing or probe both sides in the air. |
| `func_8011CD14` | Initialize event tables and choose the area-seven level by counting entries equal to 0xFF. |
| `func_8011BB50` | Start the hit reaction and orient the first object toward the second. |
| `func_8011781C` | Spawn a type-0x61 object near the camera position. Proposed name: `x14_SpawnType61`. |
| `func_80117894` | Offset the falling model and spin it until it leaves the screen. |
| `func_8011C270` | Start the hit reaction and reset both objects’ substates. |
| `func_8011BC04` | Apply the hit reaction to the object selected by the second object’s subtype. |
| `func_80121DF0` | Move to the chosen height, spawn paired effects, blink and alternate two palettes. |
| `func_8012212C` | Initialize the area model and dispatch the effect phases. |
| `func_8012225C` | Spawn type 0x49 at the parent’s integer coordinates and copy its variant. |
| `func_801222E4` | Draw the player toward the object, spin and lift them, then release. |
| `func_80122A74` | Launch two groups of three children inward at the edges or apart in the middle. |
| `func_80122DF0` | Launch a child and check for contact on the downward part of its arc. |
| `func_801230A8` | Relaunch above the camera and move a child along with the object until contact. |
| `func_801234A0` | Initialize and update the type 0x4B object variants. |
| `func_80123760` | Spawn type 0x4F beside the parent with the supplied angle. |
| `func_80123814` | Accelerate along the starting angle and emit effects at random intervals. |
| `func_80123B8C` | Spawn type 0x50 with the supplied mode and index and copy the parent’s facing. |
| `func_80123E14` | Launch the object, roll along slopes and slow it when it leaves the floor. |
| `func_8012426C` | Update animation bounds, expand the effect and advance to the release state after the timer expires. |
| `func_801244F8` | Dispatch the type 0x50 animation, rolling object and paired effects. |
| `func_801229DC` | Spawn a type-0x4B object eight units to the side of its parent. Proposed name: `x14_SpawnType4BChild`. |
| `func_80116A60` | Set up the scaled sprite, activate it, or release it. |
| `func_80116B14` | Set up the subtype animation, update it, or release the sprite. |
| `func_80115C10` | Run the four movement update routines for the object. |
| `func_8011C948` | Clamp the active coordinate or probe 16 units ahead using the direction at offset 0x7A. |
| `func_8011CA00` | Clamp the active coordinate or check ahead and then below the object. |
| `func_80123C60` | Clamp the active coordinate or probe eight units ahead using the sign of the X velocity. |
| `func_80123D14` | Choose a random table entry inside the 64- or 128-unit camera bounds and return zero outside both. Proposed name: `x14_RandomByCameraDist`. |
| `func_8011662C` | Move the sprite horizontally and count down while the event lock is clear. |
| `func_80118C64` | Move the second object toward the first until it is within 16 units. |
| `func_8011A0C8` | Set 6/12 bounds and update the object at a rotated offset from its parent. |
| `func_8011A22C` | Set 10/20 bounds and update the object at a rotated offset from its parent. |
| `func_8011BDA4` | Choose the contact reaction by area, then reset the second object. |
| `func_8011F97C` | Spawn type 0x43 at the parent’s integer coordinates using its facing bit. |
| `func_8011FA04` | Carry and rotate the player, then release on contact or separation. |
| `func_801200E4` | Reflect on wall contact, scatter fragments and report ground contact. |
| `func_801204B4` | Spawn type 0x46 at a camera offset with the parent’s integer Z. |
| `func_80120534` | Start above the camera, accelerate and spin until ground contact. |
| `func_801208F4` | Select the model and bounds for the falling object or its fragments. |
| `func_80120C90` | Spawn one of two pairs of type 0x43 children at fixed offsets. |
| `func_80120E90` | Move along a fixed angle until contact or leaving the camera bounds. |
| `func_8012104C` | Split into six children and move each one with intermittent drawing. Proposed name: `x14_SplitInSix`. |
| `func_8011FF98` | Spawn three type 0x46 objects using the paired speed table and direction flags. |
| `func_80120738` | Move and spin a fragment, then blink during the final 40 updates. |
| `func_80120AB0` | Spawn type 0x47 beside the parent and compute its direction. |
| `func_80120BA0` | Spawn six type 0x47 objects with the parent's appearance and position. |
| `func_8011A38C` | Draw the sprite at a quarter of its offset from the camera. |
| `func_8011C47C` | Link the second object or select the contact reaction by mode and relative X. |
| `func_8011CE54` | Load the animation delay and check for a nearby action in area seven. |
| `func_8011D534` | Face the camera and cycle the area-seven actions or wait for the next choice. |

All other functions in this file are still `INCLUDE_ASM`.

`func_80117D3C` and `func_8011812C` transfer vertices directly to the GTE and read back projected coordinates. Both remain in assembly.

## Spawn results

The callers ignore the results of these helpers. Keeping the null allocation
result in `v0` through the test prevents GCC from setting the active flag
value in the branch delay slot. Each returns zero on allocation failure.
On success, `func_801163EC`, `func_80121B04` and `func_80123760` return
the full Z value stored in the child. `func_80116778`, `func_8011F97C`,
`func_801204B4` and `func_8012225C` return the zero-extended integer half.
`func_80120AB0` returns the angle and `func_80123B8C` returns the facing bit.

## Contact reactions

`func_8011C0B0`, `func_8011C384`, and `func_8011C270` require a
hit from `func_80050FE0`, a zero `D_1F8001A4`, and a first object
with `unkAC != 2` and bit 1 of `unk0` clear. All three clear
`D_1F80019E` after handling a hit.

- `func_8011C0B0` and `func_8011C384` use the same state values.
  Values of `unkAC` above 2 enter state 2, set direction to 1, and
  call `func_800505B0` with argument 1. Values below 2 set
  `other->unk6A`, clear `unkAC`, and call `func_800EDDDC` with
  arguments 16 and 0 before entering state 5 with substate 101.
- `func_8011C270` sets both objects to state 2 and clears their
  substates. It sets the first object's direction from the comparison
  of its integer X with the second object's X, then calls
  `func_800505B0` with argument 2.

## Sprite task variants

`func_80116A60` and `func_80116B14` both use the model at
`D_1F8002D4[0]`. The first sets scale `0x6000` and uses the
fixed animation pointer `D_801293C0`. The second selects
`D_801293D0[unk3]` and calls `func_800229FC` during setup. It
writes `(0, 0x40)` to bytes `0xA5` and `0xA6` for subtype
zero, or `(-80, 0)` for other subtypes.

In state 1 both set `unk1` and submit the sprite through
`func_80018C40`. The second also advances the animation before
submission. State 2 is idle, and state 3 releases the sprite with
`func_80018780`.

## Five-state animation handlers

The eight handlers from `func_8011EC04` through `func_8011F7E0` use
`unk7` to advance through animations 20, 21, an animation chosen by
`func_8011CC8C`, and 18. They use `unk94` as an array of eight-byte
`X14Timing` records indexed by the signed halfword at offset `0xAE`.
The delay at offset 4 controls how long animation 18 runs. The handlers
that repeat animation 21 use `X14EventWork` at offset `0xB4` to keep
the remaining repeat count and the variant.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x14`.

| Enclosing routine | Internal split |
|---|---|
| `func_80115C50` | `func_80115C70` |
| `func_801170E4` | `func_801172E8` |
| `func_8011C620` | `func_8011C678` |
| `func_8011CE54` | `func_8011CF9C` |
| `func_8011CFA0` | `func_8011D4F4` |
| `func_801212D4` | `func_8012137C` |
| `func_8012212C` | `func_80122258` |

## Remaining differences

| Routine | Words different | Detail |
|---|---|---|
| `func_80118D9C` | 1/67 | Separate `v1` scopes for the byte cast and mask match both angle writes. Holding a copy of the object in `a0` leaves the first rotation load using that copy instead of the saved pointer. Moving the last use of the `a0` copy to the X coordinate fixes the rotation read but moves the difference to the X pointer load. Binding the facing directly to `a2` instead leaves a different low-bit inversion, even with separate scopes for masking and testing the low bit. Binding just the initial or shifted facing leaves the final value in `a0`. A narrow temporary bound to `v0` still gives the alternate inversion. Comparing the masked low bit with signed 1 leaves only the comparison signedness different when the squared distances use separate result registers. Unsigned temporaries and a threshold of `1U` change the sequence again. Both `raw == 0` and `!raw` move the mask and comparison to `a2`. A local unsigned bitfield increases the frame by 16 bytes. |
