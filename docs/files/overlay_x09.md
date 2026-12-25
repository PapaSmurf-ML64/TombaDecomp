# Overlay `x09`

Area overlay. The local files in `src/overlays/x09/` group the 31 switch tables by their alignment in the original overlay. `x09.c`, `x09_801182CC.c`, `x09_sprite.c`, `x09_spawn.c`, `x09_event.c` and `x09_motion.c` hold 4, 1, 1, 1, 13 and 12 tables respectively. `x09_801182CC.c` starts a new rodata object at 0x80115274 (`jtbl_80115274`, used by `func_801182CC`; that table is not 8-aligned relative to `x09.c`'s rodata). Its text boundary is provisional: after `func_80118150`, at or before `func_801182CC`. The area overlays also compile [shared area code](overlay_common.md).

| Function | What it does | Status |
|---|---|---|
| `func_80118C2C` | Set up the sprite by subtype and animate it relative to the camera. | matched |
| `func_8011A01C` | Load subtype bounds, save the initial position and update the object's range. | matched |
| `func_8011B65C` | Wait for the trigger, start or stop the event music by play time, then lock player control for a while. Proposed name: `x09_EventMusic`. | matched |
| `func_8011B7E4` | Rotate, rise or wait according to one of six motion modes. | matched |
| `func_8011B91C` | Event controller: set up unless already done, run the event steps or copy the parent's state, wake six parts, then rotate. Proposed name: `x09_EventController`. | matched |
| `func_8011BC94` | Run a timed transition and activate two linked objects at full scale. | matched |
| `func_8011BE24` | Start the stage 14 area 5 transition on player contact. | matched |
| `func_8011C0D4` | Animate the linked parts and dispatch the main object's transition. | matched |
| `func_8011E00C` | Scan active type-0x1C objects until a collision probe succeeds. | matched |
| `func_80120608` | Probe ahead of the object and move toward the contact point. | matched |
| `func_801238A0` | Set the item flag, advance the counter and spin while falling. | matched |
| `func_8011FC08` | Probe an overlapping object and set the contact flag for ground attribute bit 1. | matched |
| `func_80120598` | Reset contact state and record the other object on a hit. | matched |
| `func_801209E4` | Apply a moving platform's displacement after a successful probe. | matched |
| `func_80121070` | Start a movement script and apply its vertical step if the path is clear. | matched |
| `func_801225D8` | Play an animation and wait 120 ticks before changing modes. | matched |
| `func_8012302C` | Accelerate vertically to a speed limit while spinning according to direction. | matched |
| `func_801197F8` | Save the initial coordinates, load two palette rows and update the sprite. | matched |
| `func_801199F0` | Attach below a type-10 object within range of the player. | matched |
| `func_80119B30` | Follow the attached object, change its state after a delay and clear the event. | matched |
| `func_801244B0` | Dive along a wave, and wait while the player is near before diving again. | matched |
| `func_8012477C` | Swim beside the carrier object at 0xA8; follow its moves while it signals, else switch to mode 4 or back to mode 0. | matched |
| `func_80124D7C` | Swim toward the camera point; when the player is in reach, grab and lift them (spawning a helper sprite), then release. | matched |
| `func_80125410` | Follow the parent position and advance the animation for this substate. | matched |
| `func_80125504` | Hop up or down toward the parent's height, then walk along the floor for a while. | matched |
| `func_801257A8` | Dive along a wave, turn toward the parent when close, and pace back and forth otherwise. | matched |
| `func_80125BD8` | Lunge forward, bounce off a wall or recoil upward, then turn around. | matched |
| `func_80126028` | Roll along the ground while spinning, turn at walls, then hop up and land back in the idle state. | matched |
| `func_801265D8` | Drift in the current (sideways and vertical sine waves, wall probe) until released, then return to the idle state. | matched |
| `func_80126B64` | Knocked away: bounce off walls and the floor, rise while spinning, or on the last hit spawn object 0x8A or 12. | matched |
| `func_801276EC` | Main state machine: spawn, dispatch the ground and hit sub-states (or copy them from the parent for followers), shake on contact, then free the object. | matched |
| `func_80126A14` | Wait for a timed event or mirror the linked object's progress. | matched |
| `func_801274C8` | Spawn available pickups or initialize a linked sprite. | matched |
| `func_8012843C` | Push the player back from the sprite's side while near it, then run the walk-in, patrol or dialogue state. | matched |
| `func_801288A4` | Wait for the player in range, then run the grab cutscene that carries the player away. | matched |
| `func_80129240` | Cutscene: freeze the player, spawn effects and play the first slot's animations according to story flags, then release the player. | matched |
| `func_80128FE0` | Spawn each entry of the area spawn list and register the actors in the object slots. | matched |
| `func_80127C00` | Spin a rising sprite while its sideways speed falls to zero, then expire it. | matched |
| `func_80128C5C` | Start an area event and move the player along the X and Z axes. | matched |
| `func_8011A1E4` | Map subtype 1, 2 or 5–9 to a child offset and call `func_8011A268`. | matched |
| `func_8011A36C` | Place the object at the player's per-frame offset and angle; release it on listed events or when `D_8009C360` is clear. | matched |
| `func_8011A6F8` | Copy the player position and set up velocity over 20 ticks. | matched |
| `func_8011A858` | Follow the player or start the 20-tick move while active. | matched |
| `func_8011AA0C` | Initialize a subtype sprite, run its state handlers and clear the event flag on release. | matched |
| `func_8011AC30` | Animate a rotating sprite or place it on a circle around its parent. | matched |
| `func_80116C7C` | Play the sound pair and move up or down until the timer expires. | matched |
| `func_8011C9C4` | Move the rotation center, position the sprite and update its phase. | matched |
| `func_8011FD70` | Select a contact response and spawn a type-0x1C effect for the eligible hit. | matched |
| `func_80123FB4` | Lower the object, wait, then raise it and reset its active state. | matched |
| `func_80119D54` | Start and advance the rotation sequence when the player is in range. | matched. Proposed name: `x09_RotationSequence`. |
| `func_80119E94` | Update the paired rotating objects and synchronize their phases. | matched |
| `func_8011E46C` | Initialize or release the item and dispatch its subtype-specific action. | matched |
| `func_80116C00` | Dispatch the movement update by substate. | matched |
| `func_80116F40` | Move up for a timed interval and select the next step. | matched |
| `func_80117098` | Spawn a group of children based on subtype, retaining two pointers for subtype 5. | matched |
| `func_80117210` | Spawn a type 0x1C object and save its parent-relative position when the flags equal 1. | matched |
| `func_80117334` | Spawn an object at a preset position and save its offset from the parent. | matched |
| `func_80117B88` | Initialize the sprite and release it after the animation finishes. | matched |
| `func_8011BB80` | Check player overlap while the event is active and the player can interact. | matched |
| `func_80128E14` | Check player mode and position before starting the area event. | matched |
| `func_80128214` | Move the sprite between its patrol bounds and advance on contact. | matched. Proposed name: `x09_Patrol`. |
| `func_80127F8C` | Run the dialogue interaction and restore the object’s saved facing. | matched |
| `func_8011F650` | Set the first object’s reaction fields on overlap with a subtype-zero object. | matched |
| `func_80116DEC` | Move down until the selected timer reaches −1, then switch steps. | matched |
| `func_80118ABC` | Decode sprite scale and rotation and set the palette. | matched |
| `func_80118EFC` | Draw a sprite relative to the camera and advance its animation. | matched |
| `func_80120B3C` | Switch both objects to reaction step 5 on a qualifying overlap. | matched |
| `func_80120CA8` | Check the limit in the facing direction and correct small overshoots. | matched |
| `func_80116814` | Rotate a local offset by the parent matrix, add the parent position and record X and Y movement. Proposed name: `x09_ApplyParentMatrix`. | matched |
| `func_80117CC0` | Load four pairs of coordinates from the current frame. | matched |
| `func_80117DD0` | Initialize the animated sprite and its linked child. | matched |
| `func_80117F48` | Initialize the fixed sprite corners and separate palettes for a sprite pair. | matched |
| `func_80118150` | Count down from 60 and try to spawn two type-0x2C objects. | matched |
| `func_80118500` | Initialize, update, pause or release the sprite pair. | matched |
| `func_8011919C` | Set the object and player positions from the active path segment. Proposed name: `x09_PathPlace`. | matched |
| `func_801167B4` | Initialize the object matrix and set its rotation. | matched. Proposed name: `x09_InitObjMatrix`. |
| `func_80117C60` | Spawn a type 0x26 object at its fixed starting position. | matched. Proposed name: `x09_SpawnType26`. |
| `func_80120814`, `func_80120904`, `func_80120974` | Select the collision stream and run the corresponding probe. | matched |
| `func_80120884` | Select the collision stream and pass its mode to the probe. | matched |
| `func_80120C78` | Run the object-pair check for types other than 0x1C. | matched |
| `func_8011C6BC` | Clear motion, update the linked object rotation, and enter substate 3. | matched |
| `func_8011E584` | Rotate and mirror the sprite parts, apply object color and submit visible textured quads. Proposed name: `x09_DrawSpriteParts`. | matched |
| `func_8011ECB0` | Project and submit a group of flat-textured triangles (`POLY_FT3`) to the ordering table using GTE macros. | matched |
| `func_8011EE90` | Project and submit a group of flat-textured quads (`POLY_FT4`) to the ordering table using GTE macros. | matched |
| `func_8011F108` | Project and submit a group of Gouraud-textured triangles (`POLY_GT3`) to the ordering table using GTE macros. | matched |
| `func_8011F324` | Project and submit a group of Gouraud-textured quads (`POLY_GT4`) to the ordering table using GTE macros. | matched |
| `func_8011F5C4` | Submit the model primitive groups to the ordering table. | matched. Proposed name: `x09_SubmitModelPrims`. |
| `func_80123870` | Advance the animation while substate 6 is zero. | matched |
| `func_80127E40` | Select the animation and starting frame. | matched |
| `func_80128C48` | Enter state 1 and clear both substates. | matched |
| `func_80128EAC` | Set object state to 3. | matched |
| `func_80129A28` | Run the object update. | matched |
| `func_80129A48` | Set object state to 3. | matched |
| `func_8012868C` | Initialize collision bounds, model and animation from the subtype table. | matched |
| `func_801287FC` | Initialize, update, advance, or release the object. | matched |
| `func_8011F710` | Link the objects and trigger the contact effect when the progress flag permits. | matched |
| `func_80120778` | Select the collision stream and probe using the supplied mode and flag. | matched |
| `func_8011C678` | Clear the event flag and trigger the positional effect when enabled. | matched |
| `func_8011D1A8` | Ride with the carrier object: reset the ride state on entry, then leave on button presses. | matched |
| `func_8011D3A8` | Play the cue, set the animation and rotation, and advance the substate. | matched |
| `func_80129A54` | Initialize, update, close, or release the object according to its state. | matched |
| `func_8011FEE4` | Apply the contact reaction and restore the player on a marked hit. | matched |
| `func_801204C4` | Select the contact reaction and clear the scratchpad contact flag. | matched |
| `func_80127E94` | Start the animation and move left until the object becomes inactive. | matched |
| `func_8011A268` | Spawn a child at the signed offset selected by the table index. | matched |
| `func_801217F0` | Pick the next timed action based on camera range and the progress flag. | matched |
| `func_8011907C` | Advance past completed path segments and calculate the active segment angles. | matched. Proposed name: `x09_PathAdvance`. |
| `func_801155C8` | Area 0 update: wait for the flag, start the area, then run the subtype handler and the camera-position triggers. Proposed name: `x09_Area0Update`. | matched |
| `func_801158F0` | Update for the other areas: run the subtype callback, then per area drive the camera locks, the scroll offsets and the dialogue triggers by camera position. Proposed name: `x09_AreaUpdate`. | matched |
| `func_8011619C` | Load a palette and two VRAM copies once in area 0, then append the model parts in range of the camera. | matched |
| `func_80115F20` | Set the camera offsets once, then rotate the view and set the camera translation (area 6). Proposed name: `x09_CameraArea6`. | matched |
| `func_801168EC` | Link the child chain to this object, then update its motion and rotation while active. | matched |
| `func_801173FC` | Wait, then animate six tracks of a D_800A3348 entry and run its control record's sequence until it finishes. | matched |
| `func_801182CC` | Wait for the start flag, set the collision boxes and pose, then hand over to the sprite update (`x09_801182CC.c`). | matched |
| `func_80117790` | Set up the digits of a popup number in a free display slot (same as x06 `func_801160A0`). Probably: a score popup. Proposed name: `x09_ScorePopupInit`. | matched |
| `func_8011869C` | Switch between three poses as the linked object's mode changes, playing a cue every 240 ticks. | matched |
| `func_80116120` | Select the object update for area 0, areas 1 through 5 or area 6. | matched |
| `func_80116B48` | Accumulate rotation and reverse the acceleration at both velocity limits. | matched |
| `func_801192AC` | Move the object and player along the path by mode, then turn the object and the `D_800A38B8` angles toward the path angles. Proposed name: `x09_PathMove`. | matched |
| `func_80128EB8` | Initialize the event task, check player conditions, or finish and release the task. | matched |
| `func_8011C4CC` | Submit a sprite directly or scroll it relative to the camera. | matched |
| `func_80120278` | Select a contact response by mode and hit direction. | matched |
| `func_80123A14` | Initialize, animate and release the item, dispatching its spin when collected. | matched |
| `func_8011C730` | Move the linked object with the carrier and release it after the animation. | matched |
| `func_8011FFAC` | Set the contact side, link an object or start its reaction. | matched |
| `func_80120D9C` | Place the object at its saved offset and change animation after rising 48 pixels. | matched |
| `func_8011E194` | Spin while falling, play the impact animation and mark the slot as used. | matched |
| `func_8011B328` | Spawn a row of six event parts and release them when the trigger clears. | matched |
| `func_80121410` | Choose a type and start its animation, periodic sound and timed action. | matched |
| `func_80121900` | Jump forward and choose a new action after landing. | matched |
| `func_8012224C` | Walk, pause after turning and switch actions on a timer. | matched |
| `func_80123C18` | Pass the selected type to linked objects, then reset or remove the object. | matched |
| `func_80124148` | Fly toward a point above the nearer screen edge and check for contact. | matched |
| `func_8011F7C0` | Probe both sides of a platform and follow its horizontal motion on landing. | matched |
| `func_80122734` | Jump backward, slide after landing and resume the selected action. | matched |
| `func_8011AE5C` | Carry the player left on a bobbing platform and release them into a jump. | matched |
| `func_80122B6C` | Set the player state after a short delay, then walk or fall according to contact. | matched |
| `func_8011D41C` | Jump from the carrier and test for contact during the return arc. | matched |
| `func_80121CF0` | Jump toward the target and choose a new action after landing. | matched |
| `func_8011CB24` | Rotate around the carrier and handle input during and after the turn. | matched |
| `func_8011D9CC` | Move along the carrier and check for contact above, below and ahead. | matched |
| `func_80123168` | Dispatch movement and hit reactions, then respawn at the saved position. | matched |
| `func_801211A0` | Wait for the camera or a subtype timer and check for a fall while active. | matched |

All local functions in `x09` are matched.

## Camera ranges

In `func_8011619C`, the middle camera ranges reuse the same signed
halfword start and loop index as the surrounding loops. An inline helper
merges the start with the index. The unadjusted dividend stays in v1 and
the quotient in v0 so both divisions by 80 share a path. Keeping the
upper bound in v1 preserves the order of the clamp and index copy.

## Contact and carrier matching notes

- `func_8011AE5C` adds the sine sample to itself. With the sample bound to
  v0 and the displacement to a0, multiplication by two merges the registers.
- `func_8011D41C` saves the X pointer before resetting rotation and reloads it
  after the step 3 X update. Separate single-pass blocks keep the signed
  vertical speed load ahead of the Y and X pointer loads. Scaling the speed
  in place in v0 and keeping the carrier width in v1 preserves the order
  of the position update and contact check.

- `func_80120278` uses the same full-width probe result binding as
  `func_8011FFAC`. Comparing the other object’s contact state with the saved
  mode in case 2 keeps the mode register live.
- `func_80122734` groups the state and facing reads, then prepares 1
  alongside the rotation reset. Incrementing the state before subtracting
  the facing value keeps those operations in order.

- `func_80124D7C` loads 16 before 32 in substate 8 when the assignment
  of 16 is in a single-pass `do` block. Volatile stores keep the two
  sizes ahead of the two offsets and animation index.

- `func_8011FFAC` keeps the full result of `Contact_ClassifyWithMargin` in a1 before
  assigning it to a signed halfword. In mode 2 comparing against 3 and
  immediately setting the new state to 3 preserves the comparison.
- `func_8011CB24` deliberately leaves the frame unset in step 1. The
  original passes the low half of s2 to `func_8011C9C4`, which ignores
  that argument. In step 2, extracting the low byte with unsigned shifts
  before casting to a signed word keeps the final right shift arithmetic.
  The second carrier probe X read stays in v1.

## Dialogue interaction

`func_80127F8C` waits in substate 0 for nonzero contact in `unk68`.
It saves the current facing in the halfword at object offset `0xBC`,
uses the low bit of the contact byte as the temporary facing, and
starts animation 32. It opens message 6 when `D_8009C134` is zero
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
| `func_80120778` | `Coll_ResolveSlopedSideA` | Mode in the high byte and the low bit of the flag in bit 0 |
| `func_80120814` | `Coll_SnapToCeiling` | |
| `func_80120884` | `Coll_ResolveSlopedSideB` | Unsigned low byte of the mode |
| `func_80120904` | `Coll_SnapToGround` | |
| `func_80120974` | `Coll_CacheMatchingRecord` | |

## Paired rotation

The active state of `func_80119E94` updates the object, then
dispatches by subtype. Subtype zero runs `func_80119D54`, which
starts from phase 0 only within the inclusive X margin of 32 and
Y margin of 48 around `sp_CameraX` and `D_1F80016E`. In range,
mode 2 selects phase 1. Modes other than 1 and 2 can select
phase 3 when `D_8009BCA2` is zero, starting at angle `0xA00`.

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
| `func_801155C8` | `func_80115608` |
| `func_80116C00` | `func_80116C78` |
| `func_80116F40` | `func_80116FFC` |
| `func_80116F40` | `func_8011700C` |
| `func_801192AC` | `func_80119798` |
| `func_8011A36C` | `func_8011A4B4` |
| `func_8011B91C` | `func_8011BA78` |
| `func_8011CB24` | `func_8011CC08` |
| `func_8011CB24` | `func_8011CCE8` |
| `func_8011CB24` | `func_8011CF50` |
| `func_801211A0` | `func_8012137C` |
| `func_80121CF0` | `func_80121FF4` |

## Sprite pairs and path position

`func_80118500` uses bit 7 of `unk2E` to select fixed corners
(`func_80117F48`) or corners indexed by animation frame
(`func_80117DD0`). Both initializers copy the parent's coordinates
and reset the child's transform if allocation succeeds. During the
active state, the task enters state 2 when `g_GameState.unk2C` is
not 32 and `D_8009BCA2` is 1. State 2 waits for mode 32 to resume.

`func_801192AC` drives the path in four modes. Mode 0 starts at
segment 2 with speed `0x400`. Modes 1 and 2 add 32 to the speed per
update, up to `0xC00`, and advance the distance along the path. Mode 1
ends at segment `0x66` and sets the first active object in the list at
`D_1F80026C` to state 2. Mode 2 ends at segment `0x6C` and sets `D_8009BCDD`
to 3 and the counters at `D_8009C0FC` and `D_8009C108`. Mode 3 keeps
moving until segment `0x77` and sets the current task's `unk4C` to 7
while `D_8009BCDD` is 1. Each update then
turns the object toward the segment pitch and azimuth in steps of 16,
4 or 1, and the two `D_800A38B8` angles toward the object in steps of
8, 2 or 1.

`func_8011919C` projects the distance remaining in the active segment
onto X and Z using the azimuth and onto Y using the pitch. It adds
the segment origin, subtracts eight from Y, and copies all three
integer coordinates to the player.

## Sprite parameters

`func_80118ABC` reads the byte at offset `0x6C`. The upper nibble
selects a scale relative to `0x1000`. Values 0 through 11 add
`0x400` per step, while 12 through 15 subtract `0x200` per step
starting at `0xE00`. The low nibble selects rotation in steps of
four. Values 0 through 7 count up from zero and values 8 through
15 count down from −4, wrapping to eight bits.

`func_80118EFC` saves the initial X and Y coordinates before
selecting the subtype's sprite data. Each update subtracts the
camera offsets from the saved coordinates before drawing.
