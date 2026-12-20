# Overlay `x01`

Area overlay. Its 14 local source files under `src/overlays/x01/` own their switch tables. The first local routine, `func_80115910`, was previously classified as data. Refresh with `python3 tools/sync_overlay_src.py x01`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80121748` | Follow a rotating link, climb or descend, and switch sides over twelve frames. |
| `func_80121FF4` | Project the held object's radius onto the offset fields and report contact. |
| `func_8012228C` | Climb a rotating segment and release on contact loss or a button press. |
| `func_80122B1C` | Check the launch input and change movement on loss of speed or contact. |
| `func_80122E68` | Track the falling item with the camera and spawn effects until landing. |
| `func_8012325C` | Set up the model and bounds, then play sound 22 and add item 11 on activation. |
| `func_801237D8` | Separate an object from a rotating segment and record contact. |
| `func_801246E4` | Test contact against a rotated segment and set the hit direction and strength. |
| `func_80124CCC` | Check a height-dependent contact profile and copy the facing on a hit. |
| `func_80124EC0` | Apply the hit response to linked pieces in both directions. |
| `func_80123F58` | Look up a profile by height and resolve side or top contact. |
| `func_8012416C` | Resolve contact with a slope and limit horizontal push to eight. |
| `func_80125630` | Link the contacted object or react according to the contact side. |
| `func_8012589C` | Propagate contact and release in both directions along the linked pieces. |
| `func_80126064` | Snap a contacting object to the facing edge of the vertical profile. |
| `func_801263AC` | Test attachment to a rotating segment and save the offsets on contact. |
| `func_80126A38` | Snap the object to the slope and copy its angle on landing. |
| `func_80126BF8` | Align an object with a rotating segment and update its contact angle. |
| `func_80127448` | Turn toward the saved position outside its bounds or choose a nearby action. |
| `func_80127608` | Follow the ground, turn after a delay and choose the next action. |
| `func_8012791C` | Follow the ground and turn at a wall, a gap or the end of the timer. |
| `func_80119510` | Initialize linked parts and select motion from contact flags. |
| `func_8011CA8C` | Start an interaction and track whether the selected event has run. |
| `func_8011923C` | Select one of six animations and bob variant 3 vertically. |
| `func_8011D424` | Set contact bounds from a pair and damp the swing over 48 ticks. |
| `func_8011A4B4` | Damp the swing around the saved position and switch motion on contact. |
| `func_8011D0E4` | Initialize the wide object, spawn an event object and step the rotation. |
| `func_80127D64` | Follow a wall, turn at corners and resume floor or ceiling movement. |
| `func_801288C0` | Jump toward a ceiling, slow sideways motion and rotate to align with the ceiling. |
| `func_801290E4` | Travel toward a target and turn onto a wall or ceiling. |
| `func_801295C8` | Raise the player and release them near the top of a jump. |
| `func_80129ACC` | Track a ceiling until wall contact, a gap or a timeout. |
| `func_80129E9C` | Launch the object, slow its slide on landing and wait for recovery. |
| `func_8012A4BC` | Launch and spin the sprite while applying gravity. |
| `func_8012A60C` | Dispatch movement and hit reactions, reset offscreen and follow a scripted jump. |
| `func_80134220` | Allocate and link four or six pieces with a common head. |
| `func_801303D4` | Wait, climb into position and follow the slope to the stopping point. |
| `func_80130630` | Initialize the object and dispatch movement by subtype and mode. |
| `func_80131A98` | Spin and fall at the selected velocity, then blink before release. |
| `func_80134B88` | Alternate timed movement with a turn or face the player. |
| `func_80118BC4` | Advance the event through animation, a task change and the final delay. |
| `func_80118F44` | Start at the camera, spin toward x = 2910 and try to spawn objects on alternate ticks. |
| `func_8011A24C` | Choose the strip width and animation from the parent angle and movement phase. |
| `func_8011B6A4` | Accelerate rotation on contact and update the offset position. |
| `func_80119BAC` | Oscillate, spawn the selected object on the return stroke and settle. |
| `func_8011B0D4` | Rotate each subtype according to area, progress and parent state. |
| `func_8011B8C4` | Link objects along six arcs and carry the player on contact. |
| `func_8011C218` | Compute the offset along a swing arc and adjust it around the contact point. |
| `func_8011C5DC` | Swing adjacent points in opposite directions until they reach their angle limits. |
| `func_8011C820` | Allocate and link a vertical chain of nineteen objects. |
| `func_8011CEAC` | Apply contact-driven tilt, deceleration and angle limits. |
| `func_8012D2D0` | Jump backwards, spin during the bounces and resume movement after recovery. |
| `func_8012DE20` | Enter from the screen edge, limit the landing slope and advance to the next movement phase. |
| `func_8012E2FC` | Dispatch object behavior, shake briefly on request and release inactive objects. |
| `func_8012E780` | Rotate relative to the root object, detach and spawn an indexed item. |
| `func_8012F908` | Turn onto a wall and switch to floor or ceiling movement at its end. |
| `func_80130914` | Spawn the second part at progress step two and play each part's final animation. |
| `func_80130D00` | Follow the parent, spread the model faces and blink while falling. |
| `func_80130FDC` | Roll down the slope, bounce and advance the event after settling. |
| `func_80131E9C` | Steer the chain around contacts and reverse at the X limits. |
| `func_801339AC` | Fan out the linked pieces, decelerate horizontally and apply gravity. |
| `func_80133C7C` | Dispatch movement, falling and removal for the head and linked pieces. |
| `func_80133F38` | Build and move the chain, shaking the head briefly on request. |
| `func_801357D4` | Select the stage model and dispatch animation and movement by subtype. |
| `func_80132814` | Initialize the linked pieces and steer the head between two X limits. |
| `func_80132EDC` | Move until contact, rock the head and restore the chain's normal movement. |
| `func_801333A8` | Curl the chain around the current piece, working in both directions. |
| `func_8013449C` | Follow the player and run event 12 at position limits in areas 1 and 3. |
| `func_80134FC8` | Pause at the first jump's peak, turn on landing and continue jumping. |
| `func_8013549C` | Advance the event, wait for the animation and jump until inactive. |
| `func_80133834` | Remove linked pieces and spin the remaining piece as it falls. |
| `func_801300FC` | Follow the ceiling and switch states at a wall, gap or route end. |
| `func_80131D74` | Oscillate the angle until the delay expires and the target is reached. |
| `func_80132D5C` | Track the linked angle with a delay and a limit on the gap. |
| `func_801349F8` | Select the area animation and retire both objects for completed variants. |
| `func_80134D4C` | Assign a free slot and replace other references to this variant. |
| `func_80134E80` | Set the variant bit, cap progress at eight and update the slots. |
| `func_80125484` | Classify a contact against the secondary bounds with an extra horizontal margin. |
| `func_801233E0` | Handle the player interaction by linking an object, starting a hit response or awarding points. |
| `func_801244E8` | Resolve contact against subtype 6 at its saved coordinates. |
| `func_8012533C` | Reduce the hit counter or start the removal effects, depending on the contact result. |
| `func_80125BB4` | Select a contact side, link the contacted object or start a hit reaction. |
| `func_8011992C` | Restore the saved position and initialize the strip on the linked part. |
| `func_80119A7C` | Oscillate around the saved x coordinate and damp the motion at each full cycle. |
| `func_8011A7E8` | Initialize the strip and update the end attached to the parent. |
| `func_8011A974` | Move in a vertical arc and return to the saved position. |
| `func_8011AA9C` | Set the animation index and update the strip for each state. |
| `func_8011ACA8` | Run one vertical movement cycle, stopping early on contact. |
| `func_8011AE2C` | Clear the animation index when starting the strip, then track the parent. |
| `func_8011AFBC` | Rotate the linked pair near the camera and reset when both parts leave view. |
| `func_8011CDD8` | Initialize bounds and motion for two object widths. |
| `func_80135E84` | Follow the player frame, hop away, and reset when off camera. |
| `func_80138AA8` | Select the message by facing and release the player when it closes. |
| `func_80138C4C` | Initialize the variant and select an interaction handler from progress. |
| `func_80138F88` | Show the stage message and launch the target toward the player after the second interaction. |
| `func_80139610` | Face the target while the message for the current mode is open. |
| `func_801397E8` | Spawn a trigger target at one of two positions, activating the trigger on success. |
| `func_8013999C` | Check progress and latch player input near the target. |
| `func_80139C04` | Move the player to the event position and wait for the message to close. |
| `func_80139DF0` | Run one of two conversations and restore control after the final delay. |
| `func_8013A248` | Turn the player and target toward each other and request an area reload after the message. |
| `func_8013A42C` | Open a message and reset the target when the message closes. |
| `func_8013A67C` | Link two targets and spawn up to thirty children according to progress. |
| `func_8013A854` | Shake the target and raise it with the player and partner before changing areas. |
| `func_8013B180` | Arm a spawn delay at 32-unit intervals and track up to two children. |
| `func_8013B360` | Spawn up to two objects with randomized delays and positions. |
| `func_8012B424` | Jump, slide along the slope and pause before restarting. |
| `func_8012BC24` | Wait for 90 animation ticks and return to state 8. |
| `func_8012BD40` | Launch and spin under gravity. |
| `func_8012BEB0` | Spawn a second object and slide in the saved direction until stopped. |
| `func_8012C7E4` | Apply gravity, advance timed animations and switch to sliding on a downhill slope. |
| `func_8012F284` | Choose between waiting and walking using the eight entries at `func_801155A8`, a data label in the preceding routine’s rodata. |
| `func_8012F44C` | Move left and bounce on ground contact. |
| `func_8012F5D0` | Sample the ground angle until visible, then wait for the camera to pass. |
| `func_8012F758` | Follow a slope and distinguish a blocked path from a missing floor. |
| `func_80129904` | Fall until contact and select a facing direction. |
| `func_80128E64` | Rotate upright during a fall and change state on landing or a scripted hit. |
| `func_8012AE50` | Advance animation frames, reload bounds and report repeats or flagged transitions. |
| `func_8012B0A4` | Pause or start moving, follow the ground and trigger effects near the edge. |
| `func_8011E600` | Follow the player animation frame and advance the event when the sprite animation ends. |
| `func_8011EE60` | Initialize the subtype sprite from a table and dispatch its active and release states. |
| `func_8011F0CC` | Spawn a burst, blink for a timer interval and release the linked sprites. |
| `func_8011F43C` | Switch models on contact and move the other subtypes as the event advances. |
| `func_8011F940` | Center the camera, enlarge the object and activate its two children. |
| `func_8011FAD0` | Start a timed area transition on contact and enlarge the sprite. |
| `func_8011FD7C` | Initialize the transition object and update its two scaled child sprites. |
| `func_80136554` | Initialize two subtypes and choose the sound level from player height. |
| `func_801368D4` | Initialize sprites and save the parent offset for attached subtypes. |
| `func_80136A4C` | Drift in a wave, pause and reverse until off camera. |
| `func_80136CA0` | Align the player with the sprite and hold the control flags for 250 ticks. |
| `func_80136E34` | Accelerate within the parent bounds and stop at the upper edge. |
| `func_801370C4` | Alternate between wave motion, pauses and vertical slides within the parent bounds. |
| `func_801376D4` | Dispatch movement and update the stage counter when the interaction completes. |
| `func_80120708` | Update a linked object and spawn type 1 subtype 5 at the end of the animation. |
| `func_80120AC8` | Select the falling animation and update vertical speed and rotation. |
| `func_80120D48` | Reset the current action when inactive and launch on a button press. |
| `func_80120E90` | Start the effect, update movement and accept input after the animation resets. |
| `func_801210A4` | Move vertically and enter action 22 on contact at either upper corner. |
| `func_8012137C` | Descend for 32 ticks and check for ground until landing. |
| `func_801215FC` | Reset movement and release linked objects on a button press. |
| `func_80115CE0` | Run the area callback, check exits and manage timed player transitions. |
| `func_80115910` | Interpolate the height for each sloped section of the current area. |
| `func_80116800` | Append visible model columns for area IDs 0–4. Area 2 can append two extra ranges before the main range. |
| `func_80116F24` | Reset the bounds, scale the table angle toward zero, or release the object. |
| `func_80117130` | Initialize bounds and either accelerate vertically or follow the parent by subtype. |
| `func_801172E8` | Animate six digits and a trailing element, then release the display slot. |
| `func_8011767C` | Allocate a display slot and set up the visible digits and palette. |
| `func_80117A74` | Start a delayed sprite and set up four vertices for subtype 2. |
| `func_80117BBC` | Move along the selected heading and blink during the final 30 ticks. |
| `func_80117CE8` | Spawn up to 32 objects in pairs around the supplied point. |
| `func_80117E10` | Set the sprite scale and rotation from the packed parameter byte. |
| `func_80118AA0` | Try spawning a type 0x31 object on alternate ticks and report when the counter reaches 90. |
| `func_80118E20` | Use the same spawn logic with a threshold of 120. Both routines count failed allocations. |
| `func_8012042C` | Draw the object at its current position or apply wrapped camera offsets according to subtype. |
| `func_8011D75C` | Clear per-entry flags and update the object using its horizontal camera offset. |
| `func_8011D874` | Bend the strip on player contact and damp the oscillation. |
| `func_8011E210` | Spread the selected height along the strip and join neighboring edges. |
| `func_8011EA14` | Travel from the player to a fixed point, spin and start the next event. |
| `func_80120174` | Scroll horizontally and wrap the camera-relative height. |
| `func_8012029C` | Initialize the scrolling object and pause its update above the threshold. |
| `func_801243DC` | Select the contact check by subtype and set the hit state and facing. |
| `func_80125DA8` | Trigger event 0xB1 once on eligible contact and start the hit response. |
| `func_80125EF4` | Set the contact reaction or copy the script mode to the affected object. |
| `func_8012154C` | Position the object at its rotated offset from the reference object. Proposed name: `x01_PlaceAtRotatedOffset`. |
| `func_80119878` | Update the primary object and its linked part, then draw the part if needed. |
| `func_8012523C` | Reset script control on contact and advance the affected object on a hit. |
| `func_80124E1C` | Record the reaction strength and choose the affected object’s facing. |
| `func_801167E0` | Run the object update. |
| `func_8012437C` | Run the object-pair handler when the second object has subtype zero. |
| `func_801243AC` | Run the object-pair handler when the second object has subtype zero. |
| `func_801246C4` | Run the object-pair handler after clearing the second object flag. |
| `func_80125ED4` | Run the object-pair handler. |
| `func_80126BC4` | Clear the scratch counter on a successful object-pair check. |
| `func_80127414` | Clear the scratch counter on a successful object-pair check. |
| `func_8012ECA0` | Run the object update. |
| `func_8012ECC0` | Follow the ground, tip over the edge and advance the landing event. |
| `func_80135E64` | Advance the object animation. |
| `func_801381B4` | Begin with animation 16, turn twice, accelerate horizontally and rise. |
| `func_801384AC` | Run the same sequence starting with animation 13. |
| `func_801387A4` | Alternate frames, wait for the event flag and run the sequence selected by the object variant. |
| `func_80139404` | Set the object state to 3. |
| `func_801397DC` | Set the object state to 3. |
| `func_8013A670` | Set the object state to 3. |
| `func_8013A83C` | Test whether the progress flag is below 0xFF. |
| `func_8013ACB0` | Set the object state to 3. |
| `func_8011C5B4` | Negate the selected table angle and wrap it to 12 bits. Proposed name: `x01_NegateTableAngle`. |
| `func_8012370C` | Store whether the object-pair check succeeded in byte 0x6A. |
| `func_801252F4` | Run the hit reaction when the object-pair check succeeds. |
| `func_80123390` | Set the first object’s state and the second object’s flag when the pair check succeeds. |
| `func_80124C1C` | Run the hit reaction on a successful check when the second subtype is zero. |
| `func_80124C74` | Run the hit reaction on a successful check when the second subtype is zero. |
| `func_80125FFC` | Copy the contact byte on collision result 2 when the first object’s flag is set. |
| `func_8012629C` | Record the collision offset and mark the nonzero-subtype object on contact. |
| `func_801170C0` | Position the object relative to its parent. Proposed name: `x01_PlaceRelativeToParent`. |
| `func_8011EDF8` | Dispatch substates 1 and 2 while the object flag is set. |
| `func_8011710C` | Set the object’s two pairs of bounds. |
| `func_80117F6C` | Select the palette and sprite and decode its packed scale and rotation. |
| `func_801180F8` | Spawn falling sprites with varying speeds and lifetimes. |
| `func_80118534` | Spawn a type 0x1F object and start its lifetime timer. Proposed name: `x01_SpawnType1F`. |
| `func_801186AC` | Spawn a type 0x2D object with the supplied subtype and position. Proposed name: `x01_SpawnType2D`. |
| `func_801235F8` | Set the second object's hit state and facing after the collision check. |
| `func_80123680` | Set the hit state and start the subtype-zero message when applicable. |
| `func_80123748` | Start the marked hit reaction when the first object is ready. |
| `func_8012738C` | Advance both objects and play a sound on the eligible overlap. |
| `func_8012631C` | Record contact with a subtype-zero object and copy the facing as bit 1. |
| `func_80135DE4` | Occasionally play the area sound, with volume based on player height. Proposed name: `x01_AmbientSound`. |
| `func_8011F82C` | Check player overlap while the event is active and the player can interact. |
| `func_80118734` | Spawn alternating sprites and rotate each as it moves along an arc. |
| `func_80118A30` | Initialize a type-0x3D object and start its selected animation. |
| `func_801261C4` | Record the contact and relative offsets for a subtype-six object. |
| `func_801185B8` | Initialize the scaled sprite and advance when its animation finishes. |
| `func_8011B5C4` | Set subtype bounds, update the object, or release it. |
| `func_8011702C` | Reset vertical speed or apply upward acceleration up to the speed limit. Proposed name: `x01_AccelerateUp`. |
| `func_8013952C` | Enable the area event when the player is in range and presses the required input. |
| `func_801319D0` | Attempt seven indexed spawns, consuming an offset pair on each successful allocation. |
| `func_80137888` | Initialize from a coordinate table, update vertical and horizontal movement, and carry the player on contact. |
| `func_80137F84` | Initialize the sprite and advance its state when the animation ends. |
| `func_80138084` | Dispatch the moving or animation-only variant by subtype. |
| `func_8011E4F8` | Set the subtype animation and collision bounds, then update or release the sprite. |
| `func_8011B4A8` | Initialize collision bounds and update the sprite while its progress flags permit. |
| `func_80138E64` | Arm the area event when the player is near its target and presses the required input. |
| `func_8011F30C` | Initialize the interaction and update it when progress permits. |
| `func_80130284` | Advance the fall and enter the landing state on contact. |
| `func_801205D8` | Spawn objects at the supplied position according to area and progress flags. |
| `func_80123EE0`, `func_80127314` | Run the object-pair check and add a perpendicular check for nonzero subtypes. |
| `func_80124BA0`, `func_801269B4` | Retry a failed pair check at a right angle for nonzero subtypes. The latter returns the result. |
| `func_80135A94` | Spawn a type 0x16 object if its number is nonzero and its progress bit is clear. |
| `func_80135C0C` | Spawn a type 0x16 object and select its model and animation by area. |
| `func_80135D30` | Initialize the sprite when progress is 1 or 2. |
| `func_801367F8` | Spawn a type 0x17 object in state 2 and copy the player facing bit. |
| `func_80138DB8` | Spawn a type 0x16 target for the first input trigger. |
| `func_80139410` | Attempt two spawns and link the second object to the first. |
| `func_80123188` | Spawn item 19 with the supplied position, variant and X velocity. Proposed name: `x01_SpawnItem19`. |
| `func_8012AFBC` | Check the facing flag and probe at the rotated 16-unit offset. |
| `func_80130C3C` | Initialize the bounds, model and animation, then update or release the object. |
| `func_80131C9C` | Adjust the angle when byte 0x69 is set, otherwise run the collision probes. |
| `func_8013A58C` | Select the event handler from the two progress bytes. |
| `func_8013ACBC` | Initialize the first input trigger, run its event when armed, or release it. |
| `func_8013ADE8` | Initialize the second input trigger, run its event when armed, or release it. |
| `func_8013AF5C` | Initialize the task, dispatch the selected event when ready, or finish and release it. |
| `func_8013B0D8` | Initialize the task, update while progress is below 255, or finish and release it. |

All other functions in this file are still `INCLUDE_ASM`.

## Input-triggered events

`func_80138DB8` and `func_80139410` advance the trigger to state 1
when progress permits, even if allocation fails. Otherwise they select
state 3. The second initializer attempts both allocations independently.
If only the second succeeds, its parent pointer is null.

`func_80138E64` and `func_8013952C` check player position and mode on
every call. Once those checks pass, an armed trigger returns 1 without
reading pad input. To arm a trigger for the first time, both require
`D_8009C618 == 1` and at least one bit shared by the pressed-button
word at `0x1F8001FC` and the mask at `0x1F8003C4`. Arming sets
`D_8009BCAA` and `D_800A5458` to 1.

- `func_80138E64` uses `X01Trigger.armed`. It requires
  `D_8009C11A < 2`, bit `0x100` clear in `D_8009BCEC`, and player
  phase 1. It checks a height window and a horizontal window relative
  to the target object's integer X.
- `func_8013952C` uses `Obj.unk2C`. It requires `D_8009C213` in
  1–3, horizontal position in 2733–2796, and `D_800A53AE >= -271`.

Both require a nonzero `D_800A5401` before consulting the armed state.

## Visible model columns

`func_80116800` converts horizontal offsets into column indices by dividing
by 80. The model file starts with a count byte, followed at offset 4 by
an array of offsets relative to the file. Area 2 appends columns 33–62
within its visible range, optionally adds columns starting at 63, then
appends the visible columns from 0–32. The caller must supply an area ID
from 0 through 4 because the switch leaves the bounds unset otherwise.

## Indexed sprite spawns

`func_801319D0` makes seven allocation attempts. Each successful
allocation sets kind `0x21` and uses the attempt index as the subtype.
It consumes the next signed X/Y offset pair from `D_8013BCDC`,
adds it to the supplied X and Y, and writes the resulting coordinates
and the supplied Z as 16.16 values.

A failed allocation still advances the attempt index. It leaves
the offset pointer at the next unused pair, so the subsequent
successful spawn can have a subtype higher than its offset pair index.

## Climbing a rotating segment

`func_8012228C` projects a contact point from the segment angle and the
object's facing. Segment mode 2 adds a quarter turn before the projection.
At a half turn the facing bit determines which projection to use.
`func_801269B4` tests the resulting point at offsets `0xE8` and `0xEA`.

The two facing branches repeat the upper projection. On the opposite side
each branch masks and reverses the angle before joining the shared
projection. Joining either path earlier makes GCC 2.7.2 merge the branches
before scheduling the angle arithmetic. Keeping the sine result in `v0`
until the next projection also avoids an extra copy.

## Wave motion

`func_801370C4` selects one of four rows in `D_8013BD14`. The first
halfword gives the horizontal speed and the second gives the vertical
amplitude. Subtracting `obj->unk74 * -1` from the row pointer keeps the
table base first in GCC 2.7.2's address calculation. Ordinary indexing
and unary negation both reverse the operands.

## Bounce recovery

`func_8012D2D0` reads the phase before the facing, increments the phase
byte and reverses the facing. A separate motion pointer for each bounce
leaves the saved state pointer in `s3` for the angle and remaining count.

All three recovery paths select frame 5 and use `D_8013CE74`. Each path
repeats the recovery sequence and puts the frame pointer assignment in
its own `do ... while (0)` block. A shared recovery label makes GCC merge
the landing paths too early. Keeping the blocks separate lets GCC store
frame 5 through the object pointer and schedule the angle update in the
jump delay slot on both interrupted landings.

## Resolved delay-slot splits

The second label in each pair falls inside the enclosing routine. Refresh existing generated files with `python3 tools/sync_overlay_src.py x01`.

| Enclosing routine | Internal split |
|---|---|
| `func_80116F24` | `func_8011700C` |
| `func_8011923C` | `func_80119404` |
| `func_8011B8C4` | `func_8011B91C` |
| `func_8011C5DC` | `func_8011C730` |
| `func_8011CEAC` | `func_8011CF9C` |
| `func_80120E90` | `func_80120ECC` |
| `func_80121748` | `func_80121F54` |
| `func_8012228C` | `func_80122538` |
| `func_80122B1C` | `func_80122E44` |
| `func_8012D2D0` | `func_8012D3D8` |
