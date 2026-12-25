# Overlay `x04`

Area overlay. Its eight source files in `src/overlays/x04/` each own the switch tables for their functions. The code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

The local code starts at `func_80115AB4`. The next routine starts at `func_80115C84`. The common overlay references addresses inside `func_80115AB4` and `func_8011D1A4`, which remain internal labels. Refresh with `python3 tools/sync_overlay_src.py x04`.

## Matched functions

| Function | What it does |
|---|---|
| `func_80115AB4` | Turn through 90 degrees in either direction while varying the tilt. |
| `func_80115C84` | Wait for both motion updates and the turn, then switch axes and restore the area. |
| `func_80115E30` | Select transition 7 at the boundary or transition 8 on input. |
| `func_80115F5C` | Select transition 0 at the boundary or transition 2 on input. |
| `func_8011608C` | Select area exits, align turns and move the player between levels. Proposed name: `x04_AreaExits`. |
| `func_80117A70` | Build four view-plane corners relative to the camera. Proposed name: `x04_ViewCorners`. |
| `func_80117C40` | Test depth and horizontal bounds against the two planes with a 45-unit margin. |
| `func_80117F4C` | Append visible entries in camera order up to the 88-pointer limit. Proposed name: `x04_AppendVisible`. |
| `func_80118464` | Draw models according to area and camera position and select their texture updates. Proposed name: `x04_DrawModels`. |
| `func_8011877C` | Alternate vertical texture offsets every ten ticks until the first horizontal shift. |
| `func_80118998` | Scroll two groups of textured quads and undo the first group’s offset in state 2. Proposed name: `x04_ScrollQuads`. |
| `func_80118D54` | Scroll four groups of triangles and quads every five ticks and restore their U coordinates. Proposed name: `x04_ScrollPolys`. |
| `func_80119404` | Animate the six digits and trailing element, then release the slot. Proposed name: `x04_ScorePopupUpdate`. |
| `func_80119798` | Allocate a display slot, choose its palette and set up the visible digits. Proposed name: `x04_ScorePopupInit`. |
| `func_80119B90` | Move the effect through three rising phases, resetting its scale at each transition. |
| `func_80119D8C` | Spawn the rising effect every 64 ticks or update and release an existing effect. |
| `func_80119EF0` | Set up the effect, optionally play the area sound and delay its animation. |
| `func_8011A2F8` | Test the camera range, choose a rotation phase and update the angle. |
| `func_8011A488` | Follow the parent state and rotate forward or back in 32-unit steps. |
| `func_8011A568` | Use the subtype-specific trigger range and slide 32 units in either direction. |
| `func_8011A788` | Move along the second axis, wait and return when the subtype trigger is active. |
| `func_8011AB14` | Coordinate paired objects, play contact sounds and pause control for timed events. |
| `func_8011B260` | Spawn a type 0x3C child, advance `D_800A38E6` by 320 and shrink the activated child. |
| `func_8011B508` | Travel between the two points in `D_8012FF7C` on contact and wait for the camera to pass. |
| `func_8011B890` | Restore one health point every 60 ticks of sustained contact, up to the current maximum. |
| `func_8011BCBC` | Check player contact flags and overlap on three axes. |
| `func_8011BF60` | On overlap, hold the player, expand the object and set the task state when the transition is ready. |
| `func_8011C210` | Run the transition on the parent and rotate the two children in opposite directions. |
| `func_8011C608` | Clamp the player position until contact, slide right and wait before clearing the event flag. |
| `func_8011C894` | Cycle images, repeat a timed fade and wrap the sprite’s camera-relative horizontal position. |
| `func_8011CF50` | Alternate the offset as the object falls, retry on a matching hit and restore the saved state. |
| `func_8011D498` | Follow a linked object with a fixed offset or a timed sequence from `D_801301C4`. |
| `func_8011D844` | Oscillate the sprite for item 0x7E horizontally and set slot 1 counters. |
| `func_8011DA28` | Draw two sprite layers, lifting the second by `unk20` and skipping off-screen parts. |
| `func_8011D1A4` | Spin and accelerate a dropped object until ground contact. |
| `func_8011D33C` | Initialize the container, update its fall and mark its subtype after opening. |
| `func_8012B2B4` | Select contact event 9 or 10 from progress and restore the idle animation when the helper finishes. |
| `func_8012B458` | Select contact event 11 or 12 and restore the corresponding animation. |
| `func_8012B680` | Select contact event 7 or 8. |
| `func_8012B824` | Select contact event 4 or 5. |
| `func_8012D26C` | Update event 0x37 for the first trigger. |
| `func_8012D4B4` | Update event 0x33 for the second trigger. |
| `func_8012D804` | Check both trigger positions or dispatch the active event. |
| `func_8012E3BC` | Run event 0x38, restore the player state, then wait 60 ticks before ending the task. |
| `func_8012E7B8` | Check progress, start event 0xAE when enabled and restore the player after 200 ticks. |
| `func_8011A074` | Set priority by subtype and wait for progress or shrink the sprite until its timer expires. |
| `func_8011BA58` | Set rotation and gate drawing by subtype, area and camera position. |
| `func_8011CCE8` | Run animation 0x41 for two timed phases while holding the event flag. |
| `func_8011CE24` | Run the same 120- and 60-tick phases with animation 0x42 and leave the event flag alone. |
| `func_8012DE28` | Spawn a type 0x32 object at its configured position or at the player. |
| `func_8012DF50` | Spawn the base object and a fixed object for each of five enabled flags. |
| `func_80117A50` | Forward the object to the state dispatcher. |
| `func_8011F1A0` | Check the facing flag and probe at the rotated 16-unit offset. |
| `func_8012F3EC` | Wait for the progress flags before running the active update. |
| `func_80128500` | Dispatch the event substate and advance animation. |
| `func_801293D4` | Initialize the object, update its animation and subtype, then release it. |
| `func_80129B68` | Run the trigger object's initialization, active update and release. |
| `func_8012E524` | Dispatch the event substate and check the five progress flags in substate 1. |
| `func_8012E60C` | Skip disabled events or initialize and run their progress checks. |
| `func_8012F5D0` | Start the active substate once the progress flags permit it. |
| `func_8011CC08` | Set the starting state and spawn an effect when progress permits. |
| `func_8011E888` | Record a contact with the target’s facing-side boundary. |
| `func_8012DCE0` | Spawn the configured child unless progress suppresses it. |
| `func_8011E6CC` | Select the sound and effect for a successful contact. |
| `func_8012A638` | Spawn the sprite at the player’s position with the player’s facing. Proposed name: `x04_SpawnAtPlayer`. |
| `func_8011A1EC` | Set the animation and refresh the timer for nonzero subtypes. |
| `func_8012A6E8` | Select an event script from progress and run its movement, contact, timer and player-state commands. |
| `func_8012B208` | Initialize the sprite, update its animation, or release it. |
| `func_8011BBE0` | Initialize the object, run its update, advance its state, or release it. |
| `func_8011D79C` | Spawn a type-7 effect at the supplied position and inherit its parent’s timer. |
| `func_8011EC90` | Start the marked reaction on a successful object-pair check. |
| `func_8011E868` | Run the object-pair handler after clearing the second object flag. |
| `func_8011ED98` | Clear the scratch counter on a successful object-pair check. |
| `func_801234D8` | Copy the parent’s low rotation byte into the object. |
| `func_801240B0` | Copy the parent’s low rotation byte into the object. |
| `func_80128B8C` | Run the object update in substates 0 and 1. |
| `func_80128E68` | Advance substate 5 when triggered. |
| `func_8012CC64` | Return immediately. |
| `func_8012CC6C` | Set the object state to 3. |
| `func_8012CEF8` | Return immediately. |
| `func_8012CF00` | Set the object state to 3. |
| `func_8012D1B0` | Return immediately. |
| `func_8012D1B8` | Set the object state to 3. |
| `func_8012D25C` | Clear the progress flag. |
| `func_8012D974` | Set the object state to 3. |
| `func_8012DAC4` | Return immediately. |
| `func_8012DACC` | Set the object state to 3. |
| `func_8012DCCC` | Return immediately. |
| `func_8012DCD4` | Set the object state to 3. |
| `func_8012E600` | Set the object state to 3. |
| `func_8012E7A0` | Advance the state and clear both substates. |
| `func_8012E910` | Run the object update while substate 5 is zero. |
| `func_8012E940` | Set the object state to 3. |
| `func_8012EC84` | Run the object update. |
| `func_80124AC8` | Ascend, patrol around the starting point and approach the saved landing position. |
| `func_80125938` | Accelerate toward the player, rebound and return to action 3. |
| `func_80126104` | Initialize the actor, dispatch the patrol and reaction handlers and advance visible animations. |
| `func_80125714` | Restart the animation on a timer and use player distance to choose the next action. |
| `func_80125F00` | Set the bounds and priority or restart animation 24. |
| `func_80125FB4` | Run one of five actions and move toward one of two target depths. |
| `func_8012672C` | Read the selected progress flag bit. Proposed name: `x04_GetProgressBit`. |
| `func_8011E818` | Run the hit reaction and clear the scratch counter when the object-pair check succeeds. |
| `func_80126DC4` | Approach the camera coordinates, track them on arrival and switch modes when camera y drops below −130. |
| `func_80127004` | Slow the horizontal movement, descend and restore the initial position. |
| `func_80127174` | Save the starting position, bob vertically and dispatch the approach and return. |
| `func_801273C4` | Select contact event 0, 3 or 9 by progress and restore control when it ends. |
| `func_801275B4` | Consume item 0x94 and run events 1, 2 and 3 with two 300-tick delays. |
| `func_80128900` | Count the first contact, run event 1 and restore facing. |
| `func_801267AC` | Hide collected objects, set progress bits and cycle the subtype-22 palette while the count differs from 22. |
| `func_8012791C` | Run events 4 through 9, controlling the player’s position and rotation between events. Proposed name: `x04_EventSequence`. |
| `func_80127370` | Select the animation and starting frame for the object subtype. |
| `func_80128E14` | Select the animation and starting frame from the second table. |
| `func_8012951C` | Select the animation and starting frame from the third table. |
| `func_80129570` | Advance the substate or clear the trigger when the scratch count is too high. |
| `func_8011EC28` | Run the hit reaction on overlap when the second object has variant zero. |
| `func_8011ED24` | Move the first object by the second object’s velocity on a successful collision check. |
| `func_8011F38C` | Rebound twice, changing rotation with facing, then resume the saved action. |
| `func_80120964` | Alternate short steps, checking range and ground contact before repeating. |
| `func_8012172C` | Apply gravity, probe both sides and spawn an effect during the reaction sequence. |
| `func_80122E44` | Initialize the linked parts and choose a motion from player proximity and contact. |
| `func_8011FD2C` | Move backward, rebound and play the recovery sequence on landing. |
| `func_80120FF4` | Cycle idle frames and select the next action using range and ground checks. |
| `func_80121D04` | Apply a spinning recoil, wait on the ground and return the actor to its active state. |
| `func_8011FA3C` | Jump, spawn a landing effect on unflagged surfaces and restore the saved action. |
| `func_8012041C` | Accelerate, brake past the camera and reverse facing, switching actions after repeated missed ground checks. |
| `func_80122A00` | Initialize the actor, dispatch visible actions and process hit reactions and removal. |
| `func_80123560` | Update the bouncing parent’s four corners and clear contact on all three parts at landing. |
| `func_801215BC` | Start animation 38, accelerate the fall and spin according to facing. |
| `func_80122480` | Select an animation by variant and apply motion until landing. |
| `func_801225C0` | Wait in range after landing, play animations 48 and 66, then advance the mode. |
| `func_80122808` | Check both axes after landing and switch to mode 1 after a delay. |
| `func_80123394` | Swing the parent by changing angular speed and reversing direction. |
| `func_80123A88` | Follow the parent height and update the first part’s rotation and contact bounds. |
| `func_80123C04` | Turn the second part in the opposite direction and play an area-specific cue when it stops. |
| `func_80123DFC` | Reduce the rocking speed after each cycle until the parent stops. |
| `func_80124138` | Rotate the player with the linked parts and lower the parts to their resting height. |
| `func_80123320` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_80123D88` | Update the subtype-zero object and propagate its substate to both child parts. |
| `func_8012CC78` | Initialize, advance, or release the object according to its state. |
| `func_8012CF0C` | Initialize, advance, or release the object according to its state. |
| `func_8012D1C4` | Initialize, advance, or release the object according to its state. |
| `func_801234EC` | Update the object and propagate its substate to the two distinct child parts. |
| `func_801240C4` | Run the same update on the object and both child parts. |
| `func_8012E344` | Enter substate 2 when all five progress flags are set. |
| `func_8012D980` | Update the task, enter its terminal state, or release it. |
| `func_8012887C` | Change animation and set its starting frame when the index changes. |
| `func_8011E67C` | Clamp the first object’s leading edge to the second object’s near edge. |
| `func_8011E78C` | Apply the second object’s velocity on successful contact. |
| `func_8012ECA4` | Initialize collision bounds, model and animation from the subtype table. |
| `func_80128650` | Initialize the object when the progress flag is set, then advance its state. |
| `func_80128BC4` | Set up the object’s model, animation and palette. |
| `func_80129278` | Initialize the object from its subtype and brightness-selected animation. |
| `func_801299F0` | Initialize the object when the progress flag is clear. |
| `func_8012DA00` | Spawn a type-0x32 object when the progress flag is set and advance the spawner. |
| `func_8012F460` | Initialize collision bounds, model and animation from the subtype table. |
| `func_8012DC00` | Spawn a type-0x32 object when the progress flag is clear and advance the spawner. |
| `func_80128444` | Select an event substate from progress and contact. |
| `func_8011CB48` | Advance the timed image sequence and upload its next frame. Proposed name: `x04_ImageSequence`. |
| `func_8011DCE0` | Check depth from −180 through 450, scale the camera bounds and submit visible objects by draw type. Proposed name: `x04_SubmitVisible`. |
| `func_8011DF28` | Use the same camera checks with a depth range of −90 through 540. |
| `func_8011E3E4` | Separate overlapping objects or activate the linked objects on contact from above. |
| `func_8011E978` | Select a hit reaction by mode and spawn effect 2 when the objects link. |
| `func_8011EAF4` | Apply the hit reaction, subtracting two health points for a type-6 hit. |
| `func_8011EDCC` | Update frame bounds and duration, following the next pointer on a flagged transition. |
| `func_8011EF38` | Apply frame movement, reversing the horizontal offset when the facing bit is set. |
| `func_8011F084` | Probe the ground, clamp the signed slope and update the surface and rotation fields. Proposed name: `x04_ProbeGround`. |
| `func_8011E170` | Select a contact reaction for an overlapping subtype. |
| `func_8011F28C` | Pick a random entry from a table based on distance from the camera. Proposed name: `x04_RandomByCameraDist`. |
| `func_8012D6FC` | Select an event substate from the player position and progress flags. |
| `func_8012DAD8` | Spawn a child when the progress flag is set, then advance the spawner. |
| `func_801244F8` | Animate the object, spawn a child at its position, and release it. |
| `func_8011BDD0` | Run a timed transition and activate two linked objects. |
| `func_8011E254` | Set the contact reaction according to the object mode and hit result. |
| `func_801246D0` | Start animation 10 and choose the next action after 112 updates. |
| `func_80124804` | Restart the animation every 46 updates until the 138-update timer expires. |
| `func_80124958` | Restart animation 11 every 46 updates and play its cue when enabled. |
| `func_801287D4`, `func_8012EDFC` | Initialize, update or release the actor. |
| `func_8012B9C8`, `func_8012BB34` | Run event 6 or 13 on contact, then restore the player. |
| `func_8012BCA0` | Run the item 0x90 contact sequence, including the rise and exit jump. |
| `func_8012C448` | Select event 2 or 3 and move left during the second sequence. |
| `func_8012C75C` | Set up four appearances and dispatch the eight contact handlers by subtype. |
| `func_8012E0C4` | Spawn the selected object at the player and wait for the movement flag to clear. |
| `func_8012EA0C` | Start contact event 0, optionally set progress and restore facing. |
| `func_8012EEA4` | Run event 14 and an optional follow-up, then bounce until the actor leaves. |
| `func_8012CA38` | Spawn objects and check progress flags for linked children with `unkBA == 1`. |
| `func_8012CD10` | Spawn the second list when `D_8009C18C` equals 1. |
| `func_8012CFA4` | Spawn the third list when `D_8009C113` is set and `D_8009C333` is clear. |
| `func_80126760` | Set the selected progress flag bit. Proposed name: `x04_SetProgressBit`. |
| `func_80128D4C` | Initialize the actor, run its active substates, advance or release it. |
| `func_80128E90` | Start contact event 1 and wait for the helper, with a 200-tick delay if flag 0x38 is clear. |
| `func_801290C4` | Move toward the target coordinates and clear the movement flag once both axes stop. |
| `func_801295CC` | Guide the player to x = 160, run event 0x36 and restore the player after 120 ticks. |
| `func_80129CC0` | Follow the player at a frame-dependent offset and trigger event 10 at area boundaries. |
| `func_8012A4C0` | Initialize, animate, update or release the follower. |
| `func_801291C0` | Dispatch by subtype and advance subtype zero when triggered. |
| `func_80129920` | Advance animation and handle the trigger or active substate. |
| `func_8012E94C` | Skip to release if bit 3 of `D_8009C62B` is set at startup, otherwise start and update the task. |

All other functions in this file are still `INCLUDE_ASM`.

## Contact and item timing

`func_8012E0C4` reads the progress flag at `D_8009C28C[item - 0x2E]`
before checking whether the item is in the range 0x2E through 0x32.
After spawning a moving object it waits for `func_801290C4` to clear
`D_8009C291`, then waits another 60 ticks.

In `func_8012EA0C`, substate 2 advances to 9 when the decremented
timer is nonzero. Both initial values, 4 and 200, therefore advance
on the first update of substate 2.

## Child allocation and parent state

`func_8012CA38`, `func_8012CD10` and `func_8012CFA4` use 28-byte
spawn records. The first halfword of 255 ends a list. Bit 7 selects
the type 0x1A allocation pool. With that bit clear the child receives
type 0x32, the extended fields and a parent pointer. In `func_8012CA38`
the progress check reads the child even if that allocation failed.

- `func_801244F8` updates the parent in state 2 and requires `unk1`
  before dispatching its child-spawn substate. In substate 2 it tries
  `PoolEC_Alloc`. A child receives the parent's position, subtype,
  and appearance fields, and its direction field is set to
  `(parent->unk2E & 1) | 2`. The parent enters state 3 even if the
  allocation fails. State 3 releases it through `Actor_FreeType2`.
- `func_8012DAD8` tries `Actor_AllocType2` in state 0 only when
  `D_8009C18A` is set. A child receives kind `0x32` and the defaults
  from `D_801306E4` through `D_801306EE`. The parent always clears both
  substates and advances to state 1. State 1 is idle, state 2 advances
  to 3, and state 3 releases the parent through `ObjPool10_Free`.

## Timed image sequence

`func_8011CB48` advances only when decrementing `unk22` produces −1.
It increments the frame byte in `unk6B`, wraps it at seven, and
reloads the timer from `D_801301AC[frame]`. The separate table
`D_801301B4[frame]` selects the 160-byte image block starting at
`D_8012FFCC`. The routine uploads that block to a 16-by-5 VRAM
rectangle at (208, 480).

## Progress-based effect setup

`func_8011CC08` clears `D_8009E454` on entry. When the area and
`D_8009BCEA` both equal 2, it sets object state 5 and substate 9.
It calls `func_8012A638` when `D_8009C13E` equals 1. A separate
check rereads that flag after the call and can trigger the effect
when it is `0xFF`, `D_8009C13D` equals 1, and both `D_8009C268`
and `D_8009C26C` are nonzero.

## Linked-part update order

Like the [linked-part updates in x10](overlay_x10.md#linked-part-update-order),
these handlers require subtype zero on the parent, update it first,
and follow two `unk94` links. Each part receives the parent's
`unk6` after its own handler runs.

| Entry point | Parent handler | First part | Second part |
|---|---|---|---|
| `func_80123320` | `func_80123394` | `func_801234D8` | `func_801234D8` |
| `func_801234EC` | `func_80123560` | `func_80123A88` | `func_80123C04` |
| `func_80123D88` | `func_80123DFC` | `func_801240B0` | `func_801240B0` |
| `func_801240C4` | `func_80124138` | `func_80124138` | `func_80124138` |

## Animation selection

Each selector reads an animation pointer from the table row
indexed by `unk3`. It assigns that pointer to `unk24` before
applying the requested frame through `Anim_Step`.

| Selector | Table | When it selects the requested frame |
|---|---|---|
| `func_80127370` | `D_80130424` | Every call |
| `func_8012887C` | `D_80130430` | The animation index differs from `unkD2` |
| `func_80128E14` | `D_80130460` | Every call |
| `func_8012951C` | `D_80130478` | Every call |

`func_8012887C` updates `unkD2` after selecting the frame. Requests
with the same animation index leave the current frame in place,
even when the requested frame argument changes.

## Resolved delay-slot splits

The second label in each pair was a split in a delay slot. The overlay
symbol file now keeps these labels inside the enclosing routines.

| Enclosing routine | Internal split |
|---|---|
| `func_80115C84` | `func_80115D0C` |
| `func_8011608C` | `func_80116814` |
| `func_8011608C` | `func_80116FFC` |
| `func_8011608C` | `func_8011767C` |
| `func_8011A788` | `func_8011A7C0` |
| `func_8011B890` | `func_8011B91C` |
| `func_8011BA58` | `func_8011BA78` |
| `func_8011C894` | `func_8011CB24` |
| `func_8012F3EC` | `func_8012F400` |
