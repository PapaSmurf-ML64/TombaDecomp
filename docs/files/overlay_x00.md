# Overlay `x00`

Area overlay. Its 11 local source files under `src/overlays/x00/` own their switch tables. The local code begins at `func_80115AA8`, previously classified as data. Refresh with `python3 tools/sync_overlay_src.py x00`. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `common_ApproachLinkedStopJp` | Approach the linked object along both axes and stop on contact. |
| `func_80121F54` | Launch the object, slow its horizontal movement on contact and reset after animation. |
| `func_80122258` | Rotate according to facing, update contact states and accelerate while unsupported. |
| `func_80122688` | Follow the linked object with a fixed offset or a timed sequence of offsets. |
| `func_8012D504` | Spawn type 3 at the original position or type 2 at the player position, then release. |
| `func_8012BC30` | Launch the sprite, wait for landing and resume the active state after a delay. |
| `func_80122F64` | Oscillate the sprite for item 0x7E and reset the counters for slot zero. |
| `func_80122A34` | Launch on contact, update the camera and damp each bounce. |
| `func_80128EF4` | Move along the ground and select a jump, pause or animation at the movement limits. |
| `func_8012B8DC` | Follow a linked object and start two animations after waiting near the camera. |
| `func_801282F0` | Accelerate, brake beyond the camera margin and turn after a delay. |
| `func_80128840` | Alternate short runs in opposite directions while in range and choose whether to repeat. |
| `func_8012A914` | Land, wait near the camera and then walk or select an action by subtype. |
| `func_8012DC08` | Advance stages on contact, notify a lagging child and scatter effects before removal. |
| `func_8012D808` | Alternate contact checks between the player and the four object slots. |
| `func_80123148` | Build and submit a translucent textured quad with the current frame's margins. |
| `func_80123AC4` | Submit the textured quad and optionally extend its right edge with a white quad. |
| `func_80124338` | Resolve contact with the top or underside of a slope. |
| `func_801245FC` | Handle sloped contact and copy the low byte of unk2C on landing for nonzero variants. |
| `func_801248A0` | Separate the pair or activate the linked group on contact from above. |
| `func_80123DC8` | Interpolate the slope height and land on it. |
| `func_80123F00` | Interpolate the slope position at the contact height and push the object sideways. |
| `func_801260C0` | Resolve subtype-two contact at the left edge, top or underside. |
| `func_8012BE28` | Wait near the camera after landing and resume movement after a delay. |
| `func_80124054` | Select the contact check by variant and notify the affected objects. |
| `func_8012D220` | Initialize the sprite and dispatch motion, animation and removal. |
| `func_80126928` | Probe along the current incline and return a distinct limit result for subtype nine. |
| `func_801271F4` | Jump, optionally spawn a landing effect and restore the saved action after a delay. |
| `func_80126B64` | Rotate through a fall and two bounces, then resume the saved action. |
| `func_801274D4` | Run into a jump, slide to a stop and choose a new action after a rest. |
| `func_80127BFC` | Jump backward, spin on the rebound and recover through three poses. |
| `func_801292F8` | Walk, pause for random animations and choose a new action or jump in range. |
| `func_8012B60C` | Wait in camera range after landing and select a timed animation sequence by depth. |
| `func_8012CD40` | Choose a delay, a short walk around the saved X coordinate or a jump. |
| `func_801266C4` | Advance the animation and mirror the frame's horizontal offset according to the facing flag. |
| `func_8012FEF4` | Patrol, check for the player and return to the starting position while snapping to nearby depth lanes. Proposed name: `x00_PatrolEnemy`. |
| `func_80130B28` | Repeat animation thirteen and use player distance and random rolls to choose the next action. |
| `func_80135728` | Coordinate player movement, dialogue and animation changes with the linked actor. |
| `func_80136024` | Select the type-0x14 dialogue from progress flags and wait between messages. |
| `func_80136AFC` | Update the type-0x15 event and choose the dialogue and actor animations. |
| `func_8012E0A4` | Initialize three linked parts and dispatch motion based on proximity and contact. |
| `func_8012F658` | Swing the linked parts and lower them to the target height before the final spin and release. |
| `func_801322C4` | Face the player, choose whether to wait or hop, and release past the boundary in area zero. |
| `func_8012E738` | Stretch and rotate the jumping sprite, bouncing again when the player is close. |
| `func_8012EEF4` | Reduce the swing speed at each reversal. |
| `func_8012F250` | Move the object and player through a shared swing before lowering the object. |
| `func_80130D14` | Dive toward the player, carry them after contact and release them before rising. |
| `func_801314B8` | Dispatch flight and hit reactions and alternate VRAM slots on frame changes. |
| `func_80131BF8` | Initialize the four-vertex sprite and restore its shape after contact. |
| `func_80120054` | Initialize the linked parts and apply the parent's matrix and subtype rotations. |
| `func_8011F7E4` | Blend three model pairs with a final overshoot, then restore the first model. |
| `func_8011FBE0` | Guide the player into position and update the linked parts' phases. |
| `func_801205CC` | Cycle four vertex colors per primitive using a grouped palette table. Proposed name: `x00_CycleVertexColors`. |
| `func_80120E78` | Spawn a six-part row along Z and trigger the parts on contact changes. |
| `func_80121468` | Synchronize linked object states and start six motion sequences. |
| `func_80121810` | Draw with camera offsets and cycle the palette every 15 frames. |
| `func_80126330` | Alternate contact sounds and animations, then spawn six sprites. |
| `func_801211A0` | Check the score threshold, trigger the event and clear the wait flags after the timer expires. |
| `func_801216BC` | Save the initial position and draw with camera-relative parallax. |
| `func_80121A74` | Wrap the horizontal offset for variant zero of the distant layer. |
| `func_80116064` | Select area callbacks and update camera, event and exit states. Proposed name: `x00_AreaUpdate`. |
| `func_80117390` | Allocate a display slot, split the value into digits and stagger their animation delays. Proposed name: `x00_ScorePopupInit`. |
| `func_80115B68` | Trigger the area-zero event, pan toward two limits and restore the previous camera range. |
| `func_80116A28` | Append visible model columns. In areas four and five the all-parts path leaves the append range unset. Proposed name: `x00_AppendModelColumns`. |
| `func_80116FFC` | Animate six digits and the trailing display element, then release the display slot. Proposed name: `x00_ScorePopupUpdate`. |
| `func_80121330` | Advance the rotation or timer phase selected by the variant. |
| `func_80122538` | Spawn four objects near the source on frame 0xBD. |
| `func_80125274` | Reduce the magnitude of values outside the signed 256-unit range on contact. |
| `func_80126558` | Advance an animation and apply its frame bounds and duration. |
| `func_80126810` | Clamp ground tilt and save the contact index. |
| `func_80121C00` | Set area priority and spawn objects according to the current flags. |
| `func_80122D60` | Wait for the item animation, dispatch by subtype or release the item. |
| `func_80124DF0` | Apply type-specific contact changes and set the second object's reaction state. |
| `func_80124FC8` | Select a hit reaction and respond with the opposite facing. |
| `func_801250E8` | Apply a hit effect to an eligible pair of objects. |
| `func_80125E94` | Transfer facing and a pending hit to a linked target. |
| `func_801299E8` | Accelerate downward and rotate according to facing. |
| `func_80129B64` | Fall, spawn an effect and follow the ground through a sequence of poses. |
| `func_80123314` | Draw scaled, rotated sprite parts and mirror them according to facing. Proposed name: `x00_DrawSpriteParts`. |
| `func_8012A160` | Rebound, wait on the ground and return to the active state. |
| `func_8012ADD8` | Follow a linked object through three tilt cycles, detach and bounce twice. |
| `func_8012C03C` | Dispatch subtype and movement handlers, shake on request and spawn the next object. |
| `func_8012C5D8` | Fall, choose random movement patterns and update event flags on completion. |
| `func_8012CB40` | Track a linked object's position and counter its rotation. |
| `func_8012CC5C` | Animate and update ground tilt. |
| `func_8012D3FC` | Spawn an object with random facing one priority below the player. |
| `func_80119FA8` | Run the event timer and restore the player's movement state. |
| `func_8011A0E8` | Position the sprite relative to the camera and cycle palettes for types 1 and 3. |
| `func_8011C9C0` | Adjust three child angles based on contacts and elapsed time. |
| `func_8011CD28` | Adjust the object and two linked angles based on contacts and elapsed time. |
| `func_8011C650` | Adjust three angles starting at the second child according to contact and time. |
| `func_8011D65C` | Rotate the visible object according to its subtype and trigger state. |
| `func_8011DB88` | Store link offsets and rotate the chain from the parent in response to contact. |
| `func_8011AC10` | Swing successive links through table angles and restart the motion on contact. |
| `func_8011B2B8` | Start a two-axis swing on tip contact and reduce the amplitudes as the links rotate. Proposed name: `x00_ChainSwing`. |
| `func_8011BB54` | Select rotation tables from tip contact and apply each link’s transform. |
| `func_8011DFB8` | Rotate linked objects from pitch and roll sequences and set the event flag after contact. Proposed name: `x00_ChainRotate`. |
| `func_8011E520` | Select the twelfth model when the event flag is set, then update or release it. |
| `func_8011E5D8` | Lower the sprite over 240 updates and restore the player’s movement state. |
| `func_8011A424` | Animate the enlarged sprite until its timer expires or it leaves view. |
| `func_8011A638` | Read the palette by subtype and decode the scale and angle from one byte. |
| `func_8011A800` | Open a message and clear the event flags once it finishes. |
| `func_8011A92C` | Place the indexed message according to the player's screen position. |
| `func_8011AA30` | Select message zero for the first stage and the indexed message otherwise. |
| `func_8011D080` | Position a child and dispatch the subtype update. |
| `func_8011D1D4` | Place a child along the rotation and update the bounds. |
| `func_8011D2B0` | Offset the child horizontally and apply the vertical oscillation. |
| `func_8011D378` | Project the signed distance two steps ahead of the current rotation. |
| `func_8011D43C` | Project the signed distance at the current rotation and update the bounds. |
| `func_8011D500` | Turn inside the trigger region and reset when the event flag is set. |
| `func_8011E958` | Initialize the sprite, then rotate and lower it before release. |
| `func_80133A04` | Move the sprite through a short jump, then repeat longer jumps after each landing. |
| `func_80133CC4` | Jump when the player approaches, then move to the event position and set the progress flag. |
| `func_80133F64` | Initialize the type-0x15 sprite and dispatch its approach, animations and jumps. |
| `func_80132114` | Apply the same contact displacement to the object and its parent only. |
| `func_8012E56C` | Alternate between slowing the rotation and accelerating it in the opposite direction. |
| `func_8012EBA8` | Follow the parent, rotate the first part and expand its bounds at rest. |
| `func_8012ED24` | Rotate the second part and play a sound when the angle returns to zero. |
| `func_8012FC1C` | Run animation six three times before choosing another action. |
| `func_8012FD7C` | Repeat animation seven with an optional sound at each restart. |
| `func_801313EC` | Set up the bounds or reset the animation for the selected action. |
| `func_80131EFC` | Shift linked vertices on contact and restore them over time. |
| `func_80117788` | Load four sprite vertices and dispatch motion by subtype. |
| `func_80117988` | Alternate the vertex offsets while accelerating the sprite horizontally between speed limits. |
| `func_80115AA8` | Adjust the offset by position in area one or by a flag in area five. |
| `func_801168F4` | Switch paths at two coordinate thresholds in area three and run the default update elsewhere. |
| `func_80117B5C` | Offset four vertices vertically and move their horizontal coordinates in opposite pairs. |
| `func_80117CEC` | Slide the sprite left during the event and return to the saved position. |
| `func_80117F10` | Initialize the subtype motion and animation, then fall until ground contact. |
| `func_801180DC` | Spawn six horizontally spaced type-2 sprites, alternating their height. |
| `func_801181C0` | Check the first type-2 subtype-1 sprite against the contact bounds in stage zero and trigger state 2 on overlap. |
| `func_801182E0` | Initialize the type-3 sprite, adjust its counters and check for contact in variant one. |
| `func_80135F04` | Check player position against the current type-0x14 target and latch the interaction. |
| `func_8013679C` | Count available triggers and record the active type-0x15 target. |
| `func_8013755C` | Trigger two delayed type-0x59 spawns and release the event task. |
| `func_80132598` | Launch the sprite and change its animation on ground contact and landing. |
| `func_801327B8` | Position the sprite relative to the player and handle area-specific jumps, landings and release. |
| `func_80133408` | Create a type-0x12 sprite facing the same way as the player. |
| `func_80133748` | Cycle the sprite animation, handle its launch sequence and release it. |
| `func_801334D4` | Choose a random animation and run it for 32 or 64 updates. |
| `func_80120474` | Spawn five parts, retain the last twice and trigger the group after a delay. |
| `func_8011FA84` | Run event 0x33 for variant one, then advance the parent after a delay. |
| `func_8011FF1C` | Move along the ground and transfer the position and angle to the player. |
| `func_8012095C` | Rotate the object and spawn an offset type-0x31 sprite every eight updates. |
| `func_80120A6C` | Trigger two offset effects, then blink before release. |
| `func_80120BC0` | Control the part sequence and synchronize the rotating child with the parent. |
| `func_80118944` | Initialize the type-9 group, dispatch the subtype update and release each sprite after the event. |
| `func_80119498` | Spawn a type-9 parent, its companion and four orbiting sprites. |
| `func_80119648` | Attempt four sprite spawns with progressively larger horizontal and vertical radii. |
| `func_80119768` | Trigger an animation in range, attempt a type-2 spawn and wait before retrying. |
| `func_80118BB4` | Oscillate on three axes around a parent and inherit its scale. |
| `func_80118CD8` | Move the group through the player event or copy the parent’s movement, then apply oscillation. |
| `func_80119A94` | Delay the sprite, then oscillate its drift and rotation for up to 120 updates. |
| `func_8011ED30` | Move the player and the linked sprite between endpoints, change their animations and release the event. |
| `func_80135528` | Set up three area objects and store their pointers unless progress disables the event. |
| `func_801350F4` | Run two vertical motion cycles, wait, then reverse direction. |
| `func_8011F4B4` | Dispatch the paired event, then move left with a vertical oscillation. |
| `func_8011F5F4` | Create the companion sprite and advance the event while visible. |
| `func_801341A0` | Run the interaction script for movement, dialogue, fades and health recovery. Proposed name: `x00_InteractionScript`. |
| `func_80134E50` | Steer toward the camera and return toward a fixed point after leaving the bounds. |
| `func_80118500` | Spawn both type 3 variants at the same coordinates. |
| `func_80122EA8` | Spawn a type 0xC object using the supplied integer coordinates and current area. |
| `func_8012FA34` | Clear a VRAM slot and upload the selected texture and palette. Proposed name: `x00_UploadTexture`. |
| `func_801187B8` | Initialize the sprite, advance its animation and release it when finished. |
| `func_80119D80` | Attempt three type-0xB spawns along a diagonal with random variants and timers. |
| `func_8013364C` | Launch the sprite and accelerate it downward until inactive. |
| `func_801353D4` | Check progress, initialize the sprite and update it by subtype. |
| `func_80135DDC` | Spawn a type-0x14 object at a position selected by progress flags. |
| `func_80125354` | Link the target or start the contact reaction according to the hit result. |
| `func_80125AB4` | Resolve contact with the sloped floor or lower wall. |
| `func_8011EAEC` | Animate the paired objects and advance the event once the player is ready. |
| `func_8011E850` | Set subtype-zero bounds and align the sprite with the player. |
| `func_8011C360` | Initialize the configured object and dispatch by subtype and variant. |
| `func_80125DA8` | Record the contact when the target lies within the facing-side bounds. |
| `func_80119E60` | Restart the sprite animation when the player state matches its variant. |
| `func_8011A530` | Initialize the sprite in two steps, then update or release it. |
| `func_8012543C` | Link the affected object and advance both objects’ reaction states. |
| `func_801185BC` | Initialize the sprite and play its sound, then update or release it. |
| `func_801186AC` | Set the sprite palette and animation, then update or release it. |
| `func_80124D6C` | On a hit, copy facing and frame information to the affected object. |
| `func_80125D14` | Record contact and set the linked object’s reaction and facing. |
| `func_80125C84` | Record a contact and set up the linked object’s facing and trigger. |
| `func_8011C554` | Move the flags value one step toward 0x80. Proposed name: `x00_FlagsStepTo80`. |
| `func_8011C580` | Increase the flags value unless it is already 0x8F. |
| `func_8011C5A0` | Move the flags value one step toward 0x87. |
| `func_8011C5CC` | Move the flags value one step toward 0x83. |
| `func_8011C5F8` | Increase the flags value by two, capped at 0x8F. |
| `func_8011C624` | Increase the flags value by two, capped at 0x87. |
| `func_80124240` | Run the object-pair handler. |
| `func_80124260` | Run the object-pair handler. |
| `func_801242E8` | Run the object-pair handler when the second object has no child. |
| `func_80124318` | Run the object-pair handler. |
| `func_8012608C` | Clear the scratch counter on a successful object-pair check. |
| `func_8012E6B0` | Copy the parent’s low rotation byte into the object. |
| `func_8012F1C8` | Copy the parent’s low rotation byte into the object. |
| `func_80131EF4` | Return immediately. |
| `func_80135708` | Test whether the player reached the position threshold. Proposed name: `x00_PlayerReachedThreshold`. |
| `func_80135DD0` | Set the object state to 3. |
| `func_801366B0` | Set the object state to 3. |
| `func_8013728C` | Set the object state to 3. |
| `common_AttachAndPlayAnimJp` | Play the object effect and trigger the effect at its position. |
| `func_80124200` | Select the object-pair handler based on whether the second object has a child. |
| `func_8012D1D0` | Dispatch the update for substates 0 and 1. |
| `func_80125FE8` | Select the object-pair handler by type when the second object has no child. |
| `func_80124F60` | Activate the second object on overlap unless the first has type 8. |
| `func_80125FA4` | Clear the scratch counter on a successful check when the second object has no child. |
| `func_80126048` | Clear the scratch counter on a successful check when the second object has no child. |
| `func_801188D4` | Spawn a type 8 object at the supplied integer coordinates. Proposed name: `x00_SpawnType8`. |
| `func_8012E6C4` | Update the object and its two distinct child parts when its subtype is zero. |
| `func_8012E4F8` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_8012EE80` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_8012F1DC` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_8012F5E4` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_80120E30` | Enter state 2 on the six objects referenced by the controller. |
| `func_80121CD4` | Set the timer when the area and progress conditions hold. |
| `func_801262AC` | On overlap, update the linked objects and trigger the second object’s state. |
| `func_80120DAC` | Spawn a type 0x44 object with the specified variant and coordinates. Proposed name: `x00_SpawnType44`. |
| `func_80124280` | Select the second object’s facing from the contact result. |
| `func_8012298C` | Spawn a type-7 effect at the supplied position and inherit its parent’s timer. Proposed name: `x00_SpawnEffect7`. |
| `func_80123D24` | Mark contact with an overlapping subtype-one object. |
| `func_80124CC8` | Run the contact reaction and update facing for eligible object types. |
| `func_801254DC` | Update the collision flags and start an effect on an eligible hit. |
| `func_80125584` | Separate overlapping objects and flag a side hit or landing. |
| `func_801257A8` | Link the target or update the player and object reactions on contact. |
| `func_801259DC` | Record the side of contact when the two collision boxes overlap. |
| `func_8011AB40` | Initialize the sprite when its event flag permits, update it, or release it. |
| `func_80126A64` | Pick a random entry from a table based on distance from the camera. Proposed name: `x00_RandomByCameraDist`. |
| `func_8012FAE4` | Choose the next action when the animation timer expires, with an override when the player is in range. |
| `func_80124B38` | Set the contact reaction according to the object mode and hit result. |
| `func_8012D040` | Initialize the vertical motion and advance it until the collision check succeeds. |
| `func_8011998C` | Initialize the subtype animation, run the subtype-zero update when active, or release the sprite. |
| `func_8011E8D0` | Rotate and descend for 128 ticks after the player reaches substate 5. |
| `func_801366BC` | Spawn a type-0x15 target when the progress count is below six. |
| `func_80137298` | Initialize the task, update after the player reaches the X threshold, or finish and release the task. |
| `func_8013734C` | Initialize the task, update when ready, or finish and release it. |
| `func_801373FC` | Spawn the target, update when ready, or finish and release the task. |

All other functions in this file are still `INCLUDE_ASM`.

## Sprite alignment and paired animation

`func_8011E850` initializes only subtype zero. It sets the bounds and
clears all three rotation fields, assigns the layer from
`D_800A53A7 + 1`, copies the player's integer coordinate from
`D_800A53DC` into the position referenced by `unk44`, and advances
the object state.

`func_8011EAEC` uses `unk90` for the child and `unk6` for the
paired animation substate. It saves the initial Y and starts the
child six units to the left. Substates 1 and 2 update both animations
and use the low byte of the phase in `unk88` to offset the parent's
Y from its saved value.

Substate 1 enters substate 2 and sets `unk20` to 40 when the halfword
starting at player offset `0x04` equals 5 and both `D_800A5401` and
`D_800A5403` are nonzero. Substate 2 checks `unk69` before switching
the child's animation and advancing the parent's event state.

Substate 3 advances the parent animation, increases the phase by
four up to 512, and takes the absolute value of the resulting
vertical offset. It adds that offset to the old baseline in
`unk7C` to set the current Y, then checks the incremented baseline
against `unk7E`. If the incremented baseline is below that limit,
it sets the baseline to the limit, stores current Y plus 16 as the
new limit, and returns to substate 2.

## Vertical motion and contact

`func_8012D1D0` calls `func_8012D040` while `unk5` is zero.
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
| `func_80116064` | `func_801160A0` |
| `func_8011C9C0` | `func_8011CCE8` |
| `func_8011D080` | `func_8011D1A8` |
| `func_8011D378` | `func_8011D41C` |
| `func_8011D65C` | `func_8011D6A8` |
| `func_80120E78` | `func_80120ECC` |
| `func_80121F54` | `func_80121FF4` |
