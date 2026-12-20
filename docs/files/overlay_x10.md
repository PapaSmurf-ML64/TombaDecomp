# Overlay `x10`

Area overlay. Its 17 local source files under `src/overlays/x10/` own their switch tables. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

The return path of `func_801192A8` ends just before `func_80119410`. Refresh existing splits with `python3 tools/sync_overlay_src.py x10`.

## Matched functions

| Function | What it does |
|---|---|
| `func_8011D320` | Separate the object from the rotating segment and record the side or offset of contact. |
| `func_8011DC04` | Process the current angle and also its perpendicular for subtypes one and two. |
| `func_8011DCB0` | Check the projected point against the rotating segment and save attachment offsets for states 8 and 9. |
| `func_80129F68` | Dispatch four object variants, handle contact and restore the spawn after a delay. |
| `func_80128AF8` | Jump in place and choose a new delay or return to walking after landing. |
| `func_8012929C` | Choose a high or low jump after landing and check the target range after a low jump. |
| `func_80127A84` | Jump toward the target, then bounce in place with periodic sounds. |
| `func_801284E4` | Alternate pauses and sideways steps until a nearby target starts the next phase. |
| `func_8012668C` | Run two jumps, move the player and open dialogues 19 through 21. |
| `func_80126E98` | Handle contact and dialogue triggers, then release the player when the dialogue ends. |
| `func_80127128` | Start dialogue on contact or set a timer between dialogues 23 and 24. |
| `func_8012741C` | Move the player through the dialogue sequence and request a stage transition. |
| `func_8012787C` | Initialize the event object and dispatch its four phases. |
| `func_80128098` | Raise the sprite and check for a nearby target every fourth tick. |
| `func_80128368` | Raise the sprite for eight frames and test for contact before advancing. |
| `func_80129984` | Launch the object, slow its slide after landing and restore its active state. |
| `func_80129E04` | Launch the object, accelerate it downward and spin it according to its facing. |
| `func_8012AA08` | Initialize a falling sprite and spin it until it leaves the active area. |
| `func_8011E964` | Separate objects on flat and sloped surfaces and steer the bounce with the held buttons. |
| `func_8011F884` | Select a hit reaction by subtype, contact strength and the target's flags. |
| `func_8011FA14` | Link the second object on a close hit or start a recoil reaction. |
| `func_8011FC7C` | Resolve side, top and bottom contacts with the linked parts. |
| `func_8011FFA8` | Project the object onto a circular boundary and carry it along the upper arc. |
| `func_80120404` | Separate objects at a height-dependent offset and select the contact side. |
| `func_80120854` | Test the rotating segment and separate objects along its narrower axis. |
| `func_80120CB4` | Test the rotating segment at the current angle and also at a quarter turn for subtypes one and two. |
| `func_80120D60` | Push the object out to the other object's radius and flag contact. |
| `func_80120ECC` | Initialize the linked parts and select the motion handler by proximity or contact. |
| `func_8012124C` | Alternate the direction of the swing as its speed returns to the starting value. |
| `func_80121418` | Raise and lower the parent, stretching its lower corners and testing for a bounce. |
| `func_8012184C` | Rotate the first child and adjust its vertical bounds. |
| `func_801219C8` | Rotate the second child and play sound 174 when it returns to zero. |
| `func_80121B98` | Swing back and forth with progressively smaller speed and acceleration. |
| `func_80121ED4` | Swing the player with the three parts and lower them back to their starting height. |
| `func_80122268` | Initialize the three subtypes and save each child's offset from the parent. |
| `func_801223F0` | Move along a wave, pause at the end of each run and reverse direction. |
| `func_80122650` | Start player event 13 and release the event flags after 250 ticks. |
| `func_801227E8` | Move upward between the parent's sides, then save the new relative position. |
| `func_80123038` | Dispatch the wave movement, player event and parent-relative motion states. |
| `func_8011B1CC` | Follow a rotating link, climb or descend and move to the opposite side over twelve frames. |
| `func_8011BA78` | Move toward the linked object and keep following it until a button press. |
| `func_8011BD20` | Project the link offset and flag a turn when the opposite angle passes the active limit. |
| `func_8011C914` | Carry the linked object, play the release animation and spawn its replacement. |
| `func_8012ABE0` | Save the palette and alternate it with the next four rows twelve times. |
| `func_8012AD64` | Run dialogues 4 through 7 and move out and back between messages. |
| `func_8012B244` | Run dialogues 8 through 10 and record the second stage of the event. |
| `func_8012B540` | Move between dialogues 38 through 40, then mark the third event stage. |
| `func_8012BA0C` | Apply the player's horizontal velocity and select the next dialogue sequence. |
| `func_8012BBC0` | Animate the floating object, update its palette and dispatch dialogue sequences. |
| `func_8012C520` | Periodically spawn an object near the camera until the event count reaches thirty. |
| `func_8012C6D8` | Spawn both kinds of event objects from the list and link type 0x32 to the parent. |
| `func_8012C998` | Move the player left, then drop and return control. |
| `func_80115E58` | Append visible model parts and cycle the palette in areas one and five. |
| `func_801166B4` | Select the active subtypes and finish the texture animation on its even frame. |
| `func_80116C78` | Animate the six digits and the trailing display element, then release the slot. |
| `func_8011700C` | Set up the visible digits in a free display slot. Probably: a score popup. |
| `func_801174D8` | Choose the sprite palette and oscillate subtype two horizontally. |
| `func_80117768` | Rotate when the object is near the camera position and reset on a full turn. |
| `func_801178A8` | Update the main object or rotate its child in the opposite direction. |
| `func_80118DBC` | Initialize the rotation range and turn on contact or under continuous drive. |
| `func_80119124` | Set subtype bounds and toggle the facing flag on a three-tick timer. |
| `func_801192A8` | Initialize four vertices for the selected strip. |
| `func_80119688` | Focus the camera and scale up the object before activating its children. |
| `func_80119818` | Start a timed area transition on contact and enlarge the sprite. |
| `func_80119AC8` | Initialize the transition object and draw its two scaled child sprites. |
| `func_8011A328` | Project the sprite with area-specific parallax and draw it in horizontal range. |
| `func_8011A650` | Start flight, update contact and motion, and handle the action button. |
| `func_8011AAF4` | Update flight, checking contact, vertical speed and the linked object's flags. |
| `func_8011ADC0` | Reset the linked state, update the object's flight, and handle its exit conditions. |
| `func_801257D4` | Run dialogues 10 through 14 and handle the two stages of event 0x7F. |
| `func_80125BF4` | Select the dialogue sequence from progress and record each completed conversation. |
| `func_801264F8` | Oscillate the player's height and move horizontally according to the mode. |
| `func_801231EC` | Probe the sides indicated by the angle and return the combined contact flags. |
| `func_80123690` | Alternate random and horizontal motion, reversing after contact. |
| `func_80123D20` | Steer toward the target, reverse on contact and stop tracking outside the player range. |
| `func_80124360` | Initialize the moving sprite, dispatch tracking and falling, and restore its saved position. |
| `func_8012CC04` | Handle contact, branch through the dialogue sequence, and bounce until inactive. |
| `func_8012D434` | Spawn type-0x32 actors, skipping variant 0x28 when its progress flag is complete. |
| `func_8012DEC0` | Wait for area activation and hold the player for 200 ticks during event 0x7B. |
| `func_801246CC` | Run the event dialogue, timed movement and player release for variant 0x28. |
| `func_80125120` | Select the interaction substates from the contact bit and progress flags. |
| `func_8011840C` | Wait for event 0x5C, set the player state and accelerate toward the area transition. |
| `func_80118998` | Rotate the object about the base angle for its subtype. |
| `func_80118C48` | Drive or damp angular speed and rotate while the speed is nonzero. |
| `func_8011B07C` | Reset motion on a button press, update the linked objects and shift the object by facing direction. |
| `func_80117A30` | Accelerate the object along its path and restore the saved position after it deactivates. |
| `func_80115930` | Run the current area callback and select an exit from the camera and player state. |
| `func_80117E90` | Set the rotation and bounds for 13 subtypes, update the object, or release it. |
| `func_80119EC0` | Rotate subtype zero or drop the other subtypes and signal linked objects. |
| `func_801205F4` | Test the saved point against a height-dependent outline and attach on the facing side. |
| `func_80120710` | Check the height-dependent contact bounds and copy the facing bit on a hit. |
| `func_8012D648` | Start event 0xB7 and reset the player state after a 200-tick countdown. |
| `func_8011D178` | Reset and link the other object on contact and spawn effect 2. |
| `func_8012422C` | Apply vertical acceleration and rotate the sprite according to its facing. |
| `func_8012D330` | Initialize the object and wait for both progress conditions before activating its substate. |
| `func_80119410` | Initialize the sprite, dispatch the active subtype and release the object. |
| `func_8011817C` | Update the moving object and play the delayed sound for subtype 1. |
| `func_8011A0A4` | Set the subtype bounds and start the action on contact or a camera trigger. |
| `func_80124F70` | Handle the variant 0x28 interaction and animate active objects. |
| `func_8012D870` | Spawn type-0x32 actors and link unflagged entries to the parent. |
| `func_8012DA48` | Spawn the actor group and manage the timed player event. |
| `func_80118024` | Move down in the subtype's camera range, then play a sound. |
| `func_801186C4` | Adjust angular speed by the signed offset or slow it toward zero. |
| `func_80118830` | Initialize the bounds and select driven or constant rotation. |
| `func_8011AFCC` | Position the object at its rotated offset from the reference object. Proposed name: `x10_PlaceAtRotatedOffset`. |
| `func_8012E200` | Spawn the configured child and advance the spawner. |
| `func_8012DBE8` | Reset the vertical position and camera offsets for the area entrance. Proposed name: `x10_ResetEntrance`. |
| `func_8012BE70` | Start the first contact sequence and reset after its child finishes. |
| `func_8012C008` | Start the second contact sequence and reset after its child finishes. |
| `func_801234AC` | Adjust horizontal speed by subtype and motion flags. |
| `func_801202E0` | Run the hit reaction when the object is within the target bounds and radius. |
| `func_80118334` | Initialize the object bounds by variant, then update or release it. |
| `func_80117404` | Initialize the sprite and its layer, then update or release it. |
| `func_80115E38` | Run the object update. |
| `func_80119528` | Return immediately. |
| `func_80119530` | Position the object relative to its parent. Proposed name: `x10_PlaceRelativeToParent`. |
| `func_8011D208` | Set the event flag when the object-pair check succeeds. |
| `func_8011D23C` | Run the object-pair handler. |
| `func_801203D4` | Clear the scratch counter when the object-pair check succeeds. |
| `func_80121390` | Copy the parent’s low rotation byte into the object. |
| `func_80121E4C` | Copy the parent’s low rotation byte into the object. |
| `func_8012C2EC` | Make eight spawn attempts relative to the camera, advancing the offset table on success. |
| `func_8012C4DC` | Run the update for subtype 0 in area 0. |
| `func_8012C8E4` | Return immediately. |
| `func_8012C8EC` | Set the object state to 3. |
| `func_8012C990` | Return immediately. |
| `func_8012CB6C` | Set the object state to 3. |
| `func_8012D7A8` | Set the object state to 3. |
| `func_8012DC38` | Clamp the player height against the object and update the player substate. |
| `func_8012DCF4` | Set the object state to 3. |
| `func_8012DE84` | Advance the state and clear both substates. |
| `func_8012DE9C` | Enter substate 1 when the progress flag is clear. |
| `func_8012E058` | Set the object state to 3. |
| `func_8012E138` | Spawn a type-0x32 object from the overlay defaults and advance the spawner. |
| `func_8012E1EC` | Return immediately. |
| `func_8012E1F4` | Set the object state to 3. |
| `func_8011D25C` | Run the hit reaction and clear the scratch counter when the object-pair check succeeds. |
| `func_8011E8D4` | Run the hit reaction when the object-pair check succeeds. |
| `func_8011E91C` | Choose the next substate and reset the secondary substate for state 10. |
| `func_801250CC` | Select the animation and its starting frame for the object subtype. |
| `func_8012DFF8` | Wait for the progress flag or run the active substate. |
| `func_8011D2AC` | Record the collision offset and mark the second object on contact. |
| `func_8012D14C` | Wait for both progress conditions before activating the substate. |
| `func_801211D8` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_80121B24` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_801213A4` | Update the object and propagate its substate to the two distinct child parts. |
| `func_80121E60` | Run the same update on the object and both child parts. |
| `func_8012CB78` | Advance, run, close, or release the event object. |
| `func_8012C8F8` | Initialize and advance the object, or close and release it. |
| `func_8011CD70` | Start the animation for item 0x7E, oscillate in depth and trigger event 0x77. |
| `func_8011CF54` | Link the second object on a close hit or start the reaction for either object. |
| `func_8011D0E0` | Start the hit reaction and set the second object’s facing opposite the first. |
| `func_80119574` | Check player overlap while the event is active and the player can interact. |
| `func_80124E00` | Initialize bounds and select the first animation frame. |
| `func_80126268` | Initialize bounds and animation and offset the layer from the player. |
| `func_8012D1C0` | Initialize collision bounds, model and animation from the subtype table. |
| `func_8011A270` | Initialize the object’s position and rotation, update it, or release it. |
| `func_80117DC8` | Set collision bounds, save the initial position and run the object update. |
| `func_8011E2B8` | Check progress bit 0x40 and retry the subtype check at a quarter turn for subtypes 1 and 2. |
| `func_8011E37C` | Check contact against a rotated segment and adjust the response direction and strength. |
| `func_8011E838` | Run the subtype check and retry at a quarter turn if the first check fails for subtype 1 or 2. |
| `func_801233D8` | Check below the object and probe the sides while within the height limit. |
| `func_801261C0` | Dispatch substates 0 through 3 and advance the animation. |
| `func_801263CC` | Initialize the object, run the substate dispatcher during updates, and release the object. |
| `func_8012B104` | Run dialogue 7 and release control before advancing. |
| `func_8012B3FC` | Run dialogue 10 and advance before releasing control. |
| `func_8012B8CC` | Run dialogue 40 and release control before advancing. |
| `func_8012C1A0` | Initialize the contact object and dispatch its randomly selected sequence. |
| `func_8012D7B4` | Initialize the task, update it while the area is active and release it. |
| `func_8012DD00` | Set the entrance height and camera offsets, then clamp the player until release. |
| `func_8012E064` | Initialize the event task, wait for the progress flag to clear, and run the active substate before release. |

All other functions in this file are still `INCLUDE_ASM`.

## Entrance height and player clamp

`func_8012DBE8` writes `obj->y.w` according to the area and progress
flag. Area 1 takes precedence over the flag.

| Condition | Value written |
|---|---|
| `D_8009BCCA == 1` | −234 |
| Other area, bit `0x40` of `D_8009C62B` clear | −952 |
| Other area, bit `0x40` of `D_8009C62B` set | −80 |

All paths reset `D_8009BCAC` to 0 and `D_8009BCAE` to −64.

`func_8012DC38` checks the player substate. In `0x3E` it clamps
`D_800A53AE` up to `obj->y.w` if it is lower. In substates 2 and 13
it clamps the player's integer Y down to `obj->y.w` if it is higher.
When either clamp applies, it sets the player substate to `0x3D`,
clears the secondary substate, and records the clamped height.

## Linked-part update order

In `func_80120ECC`, the bounds lookup reads the subtype independently. Switching directly on the subtype then schedules the initial height read before the state read.

These four entry points run only for a parent with subtype zero.
They call the parent's handler first, follow `unk94` twice to find
the two parts, and copy the parent's `unk6` into each part after
calling that part's handler.

| Entry point | Parent handler | First part | Second part |
|---|---|---|---|
| `func_801211D8` | `func_80120ECC` | Initialize the linked parts and select the motion handler by proximity or contact. |
| `func_8012124C` | `func_80121390` | `func_80121390` |
| `func_801213A4` | `func_80121418` | `func_8012184C` | `func_801219C8` |
| `func_80121B24` | `func_80121B98` | `func_80121E4C` | `func_80121E4C` |
| `func_80121E60` | `func_80121ED4` | `func_80121ED4` | `func_80121ED4` |

The handlers assume that both child links are valid.

## Horizontal speed adjustment

`func_801234AC` adjusts `unk80` for subtypes 0 and 1. The low two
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
| `func_80117768` | `func_80117790` |
| `func_8011A328` | `func_8011A4B4` |
| `func_8011BFF8` | `func_8011C730` |
| `func_8011C914` | `func_8011CC08` |
| `func_8011CD70` | `func_8011CF50` |
| `func_8011D320` | `func_8011D4F4` |
| `func_8011DCB0` | `func_8011DE38` |

## Event task boundary

The former split at `func_8012E0A4` interrupted the state dispatch in
`func_8012E064`. The cases share a single return. Refresh older checkouts
with `python3 tools/sync_overlay_src.py x10`.

## Remaining register and branch differences

`func_8011BFF8` differs in 271 of 583 words. GCC combines the two
projections for the upper half of the angle range and allocates the
offsets differently. Using a local center coordinate before the facing
test matched the initial placement. Binding the horizontal offset and
using a signed halfword angle for the first cosine improved register selection
but left the projection branches merged.

`func_80122A28` differs in 7 of 388 words. Using inline helpers for the upper and lower bounds and separating the direction and speed setup from the timer stores with single-pass loops left one reversed motion-table address addition and three substate reads scheduled after their timer constants.
Saving the substate before each timer write and isolating the stores with a
single-pass loop ordered those reads correctly but displaced the following
position reads. Binding the motion table base did not fix the operand order.
A future match must also preserve the shared calls to `func_80122B1C` and
`func_80122E44` inside this routine.

`func_8011687C` differs in 26 of 255 words. Separate signed halfword
temporaries for packed coordinates, extracted V values and adjusted V
values let GCC share the same packet traversal across all four groups.
Binding the first three adjusted values to v1, t0 and t1 leaves differences
in the second triangle coordinate and the shifts used to repack each group.

`func_801252D4` differs in 3 of 320 words because GCC sets up the
position pointer after both dialogue arguments for dialogue 9.
Sharing the animation tail after a separate subtype read keeps the dialogue
8 and 9 calls distinct. Binding the pointer and constants to their argument
registers and isolating their assignments in single-pass loops left the same
three differences.
Sharing a position pointer across both calls and copying through it in
dialogue 9 also leave the argument order unchanged.

`func_8011A538` differs in 7 of 70 words with the object in a3 and the
state in a0. GCC reverses the camera registers and increments the state
in place. Grouping the camera loads fixed their order but delayed the
object pointer copy and changed the coordinate calculations.
