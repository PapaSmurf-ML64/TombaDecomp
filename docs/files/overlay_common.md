# Area-overlay common module (x00_common)

All 17 area overlays start with the same engine module (code 0x800E9120-0x80113D98).
The other 16 areas include the same four C files from `src/overlays/x00/`.
The progress table counts these files once as a single module.

| Shared source | First function | Contents |
|---|---|---|
| `x00_effects_common.c` | `func_800E9120` | Stage callbacks and effects |
| `x00_contact_common.c` | `func_800ECF74` | Contact offsets, child updates and subtype dispatch |
| `x00_common.c` | `func_800ED4EC` | Object lifecycle, player actions and animation |
| `x00_movement_common.c` | `func_8010E750` | Movement, collision and object updates |

Three jump tables end translation units. They are `jtbl_800E753C` (five entries),
`jtbl_800E7550` (nine entries) and `jtbl_800E8F14` (67 entries). Each is
immediately followed by the next table. Compiling across these boundaries
can add alignment padding and shift the following code.

The 90 animation pointers at `D_800E7764` sit between two groups of shared
jump tables. Keep their `INCLUDE_RODATA` beside `func_800EEF64` so the
linker preserves that order.
Keep each jump table with the function that uses it.
The stage dispatchers call area-specific functions. In other areas those
addresses can fall inside unrelated code or data, so the linker uses
`overlays/area_callbacks.ld` for missing callback symbols.
After pulling the split, refresh all area overlays with
`tools/worker_setup.sh --no-build` in a clean worker checkout.

## Structures / globals
- `Obj` (include/obj.h): actor view. 0x06 sub-state, 0x0A state,
  0x10/0x14/0x18 x/y/z as `Fix32` (16.16, `.h.i` = integer half), 0x20 timer,
  0x24 anim pointer, 0x2E flags (bit0 = facing), 0x40/0x44 point at an x coordinate,
  0x80/0x82 velocity (8.8), 0xB0/0xB2 table indices.
- `OvlGameState` = D_8009BCA0 (0xC/0xE probably wind/scroll, 0x21 spawn counter).
- Player D_800A5398 accessed as an `Obj` (needed for matching scheduling).
- D_8009B698: pointer to a u8 block (HUD/status?), fields 0x2, 0x8, 0xE, 0x2C.

## Function status
Matched: func_800EDC80, func_800ED788, func_800EE7C0, func_800F41C8, func_800F41FC,
func_800FA3F4, func_800FA774, func_80111C40, func_801139AC, func_8010254C,
func_80110DA0, func_800F73FC, func_80113C20, func_80113CB8, func_80108C70,
func_800EDB40 (plus func_800ECF6C, func_80113010 earlier).

Session 2 (agent O, 2026-11-28) added ~65 more matches (see `git log`).
The area table split restored the subtype switch in `func_800EB6D8`, including the case previously labeled `func_800EB728`.

The overlay resplit converted header jump-table targets to labels where
there is no independent call, so many former case fragments now appear
inside the containing functions.

## Matching notes
- Player position reads must go through the D_800A5398 struct, not D_800A53A8
  scalars, or GCC hoists the loads.
- Spawn helpers (func_80113C20/CB8) need K&R definitions with `u8 id` and
  `s16 z` to get the original argument register order.
- `s32 x = p->h.i; p->h.i = flag ? x - 12 : x + 12;` gives the lh + delay-slot form.

## Matching notes (session 2)
- `D_8009B698` block: 0x2C = requested HUD/animation id, 0x2E = current id
  (0xFFFF = invalid), 0x8 = busy/flag byte, 0x20/0x28/0x2A shorts.
- Pad input `D_8009C9D8` is re-read for every test: use a `volatile u16 *pad`.
  Order of declaring `f` and `pad` changes register allocation.
- `func_800EDEBC`: the duplicated `sh` comes from storing 0x2C twice
  (an inlined func_800EDDDC body).
- Multi-way pad tests match when each leaf assigns `o->unk2E` directly
  (cross-jumping) rather than through a temporary.
- Many "x = tbl[i]; o->unk6 = N" pairs need the 0x8C store BEFORE the state
  store; a permutation search over statement order finds these quickly.
- Scratchpad words with no linker symbol (0x1F8001A4, 0x1F80027E) break the
  overlay link even though cctest matches; index `D_1F800000[]` instead.
- Byte-distance stepping functions (ED87C/ED7B4) and speed-from-input
  functions (1068C/1070C) keep extra register copies that GCC won't reproduce.

## Session 3 (2026-11-28)
Matched: func_800FB04C, func_800FB38C, func_80112708, func_800EAFC4, func_80104118,
func_800F5A44, func_80112D04, func_800ED4EC, func_800EFEBC, func_80104E34,
func_80112DDC, func_800EE3BC, func_80104028, func_800EAC50, func_800F198C,
func_8010C5D0, func_800FA5E0, func_800EB954, func_800F6188.
- Pad reads can be written `*(volatile u16 *)&D_8009C9D8` inline (re-materialises the
  address after stores instead of hoisting it).
- `lhu` + `bltz` on a u16 field = `switch` (GCC keeps the sign test); 0-12/13 tables.
- A `switch` whose cases share bodies still needs separate identical bodies to get the
  original compare tree (func_800FA5E0).
- 12-byte x/y/z copies via lwl/lwr: copy a halfword-pair struct (`OvlPos16`).
- Empty extra 0x10 frame: unused `s32 unused[4]` local (func_80112DDC).
- D_8009BCC8 (stage+area) compared as one word: separate `extern s32 D_8009BCC8`.
- Statement-order permutation search (/tmp script) solved EAC50 and EB954.
- Obj gained unk1C, unk1E, unk2C, unk3C, unk5C, unk68, unkB8; OvlGameState unk7.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `func_800E9120` | Select the animation index and update according to variant. |
| `func_800E91F8` | Dispatch the display update to the current stage. |
| `func_800E92D4` | Spawn the current stage’s score display at the given position. |
| `func_800E94C8` | Initialize the actor, advance the animation and release the actor in state three. |
| `func_800E9580` | Reset the actor and select draw priority and animation by subtype. |
| `func_800E95E4` | Apply spin and gravity, then check for contact on descent and remove the object. |
| `func_800E98A4` | Spawn six effects at signed offsets when slots are available and copy the source model. |
| `func_800E99DC` | Spawn type 12 particles and update drift and rotation until expiry. |
| `func_800EA16C` | Spawn a short effect and occasionally a second object under the area limits. |
| `func_800EA35C` | Probably: in stage 1 areas 0-1 (unless flag D_8009C62B&1), spawn a type-0xC/2 object at (x, y, z) for 8 frames. |
| `func_800EA428` | Choose a stage effect and release it after animation, timeout or loss of visibility. |
| `func_800EA5FC` | Probably: simple sub-type driven actor (0x3): type 1/2 fire event 0xE (arg 4/0) once, then wait for the animation (func_80022A50) before setting 0x4 = 2. |
| `func_800EA6F4` | Run the subtype animation while visible and release the object after the final state. |
| `func_800EA86C` | Spawn the stage-specific effect and retain variant zero for later updates. |
| `func_800EAA0C` | Use a stage-specific animation for a falling, spinning effect that blinks near expiry. |
| `func_800EAD50` | Initialize and update a sprite, then blink it on a countdown before release. |
| `func_800EAEA8` | Copy the parent position to the child and signal the child when the link ends. |
| `func_800EB0A0` | Follow the player at a direction-dependent offset and track the parent state. |
| `func_800EB2C8` | Orbit the parent and spawn trailing copies during its active states. |
| `func_800EB6D8` | Update the subtype and follow the player’s draw order for subtype nine. |
| `func_800EB780` | Initialize from the spawn table, skipping initialization for subtype nine, then dispatch updates. |
| `func_800EBA70` | Spawn children at the parent position for group IDs 0 and 5 through 9. Other IDs leave the count undefined. |
| `func_800EBBAC` | Spawn eight evenly spaced particles in one of three colors. |
| `func_800EBD20` | Move around the camera position and reduce three channel values at subtype-dependent rates. |
| `func_800EC0E8` | Build the object transform matrix, project four local vertices with the GTE, and emit a semi-transparent POLY_G4 and draw-mode primitive. |
| `func_800EC384` | Set bounds and orientation and dispatch the selected contact handler. |
| `func_800EC5B8` | Compress the model under the player, count first activations and rebound on release. |
| `func_800ECAB0` | Pulse two model weights with a staggered start and spawn the subtype effect. |
| `func_800ECF74` | Project offsets from the player angle, restore saved offsets and wait ten ticks. |
| `func_800ED15C` | Copy child visibility and follow the child’s rotation after contact. |
| `func_800ED2F4` | Set subtype bounds and wait for contact before advancing the response. |
| `func_800ED5BC` | Probably: stage-dependent hook (stage 0 / stage 9). Proposed name: `common_StageHook`. |
| `func_800ED604` | Set the bounds by variant, update animation and release the actor. |
| `func_800ED734` | Probably: reset HUD block counters/markers and the object's motion state. Proposed name: `common_ResetHudAndMotion`. |
| `func_800ED7B4` | Approach the indexed angle in steps of four, two or one and keep the low byte. |
| `func_800ED840` | Probably: set 0x8C from one of two per-index byte tables, chosen by flag. |
| `func_800ED87C` | Adjust the angle one step according to the wrapped difference from the second table. |
| `func_800ED8C0` | Probably: play sound 0x1C, start animation D_80010DB0, reset and enter sub-state 5. |
| `func_800ED928` | Probably: advance angle 0xB6 by HUD 0xE and toggle HUD byte 8 when crossing quadrant ranges. |
| `func_800ED9E0` | Probably: move x by velocity 0x7C between two helper calls, then finish. |
| `func_800EDA30` | Steer one step toward the held direction and add a periodic rotation. |
| `func_800EDBEC` | Probably: lift y by an amount depending on sub-type (0x3) and whether abs(index 0xB0) <= 5. |
| `func_800EDCA8` | Spawn an object if its type-specific count is below the limit. |
| `func_800EDD2C` | Probably: move by (0xB6, 0xB2), drift with the wind/scroll vector, then commit position. |
| `func_800EDD9C` | Scale a signed turn by four and wrap it to a byte angle. |
| `func_800EDE44` | Start the requested animation at the given frame when the animation id changes. |
| `func_800EDF24` | Probably: pick idle animation; a windy variant in stage 3 when D_8009BCAC != 0. |
| `func_800EDFA0` | Adjust tilt by frame and facing, restoring the idle animation at the turn limit. |
| `func_800EE1A0` | Probably: if 0xAC >= 2, make D_800A547C the current object (D_8009C650) and set its state 2/0. |
| `func_800EE1F0` | Probably: like func_800EE1A0 (hand control to D_800A547C), then clear more state; sets 0xC7. |
| `func_800EE26C` | Choose a preset effect and spawn it near the player when the scratchpad count permits. |
| `func_800EE4B0` | Probably: play sound 0x1C, clear HUD byte 8 and the object's state bytes. |
| `func_800EE50C` | Reset movement on contact and choose the release animation by facing direction. |
| `func_800EE6E8` | Probably: release a held/grab state (sound 0x1C, clear grab fields) when flag 0x69 is set, or when the held object (D_8009E454, type 0x14) reports contact. |
| `func_800EE7F0` | Probably: keep facing bit of 0x2E, then set it from pad input D_8009C9D8 (0x20 / 0x80). Proposed name: `common_SetFacingFromPad`. |
| `func_800EE844` | Probably: func_800EE7F0 plus flags 8 (pad 0x10) and 4 (pad 0x40). |
| `func_800EE8E8` | Probably: like func_800EEA38 but derives 0x2E from up/left/right input and the old facing bit. |
| `func_800EE98C` | Probably: variant of func_800EE8E8 (directional flags from pad input and facing). |
| `func_800EEA38` | Probably: compute 0x2E direction flags from pad input D_8009C9D8 and current facing. Proposed name: `common_DirFlagsFromPad`. |
| `func_800EEAC0` | Select an animation and map the current frame to its new sequence. |
| `func_800EEDE0` | Choose an animation from movement speed, input and state and start it when it changes. |
| `func_800EEF64` | Copy the shared animation table to the stack and select the entry indexed by the status block. |
| `func_800EEFEC` | Clear contact flags and choose the next action based on contact type and mode. |
| `func_800EF27C` | Choose a contact response by direction and speed, or switch to action 31. |
| `func_800EF40C` | Select a contact response and accelerate downward when unsupported. |
| `func_800EF6D4` | Apply vertical acceleration until contact or the transition speed is reached. |
| `func_800EF7B0` | Probably: if flag 0x69 set nudge y down 2 px, then call func_800431CC(o, 0, 0). |
| `func_800EF7F0` | Probably: initialize player object, HUD block, stage callback and area entry state. |
| `func_800EFF88` | Select an action by request and event flags, returning 255 for unavailable requests. |
| `func_800F01DC` | Select an action and animation from the direction flags and packed action codes. |
| `func_800F0668` | Select an animation by mode and occasionally restart animation 76 in mode one. |
| `func_800F07D8` | Handle standing actions, starting movement and button-triggered transitions. |
| `func_800F10A4` | Handle horizontal input, sustained wall contact and direction changes. |
| `func_800F1A84` | Start animation four, spawn a trailing effect when enabled and advance movement. |
| `func_800F1C00` | Choose the wind animation, drift, and steer while updating the movement timer. |
| `func_800F1D3C` | Probably: flag HUD byte 8, stop vertical motion, 10-frame heading state, sub-state 3. |
| `func_800F1D90` | Slow horizontal movement, save the remaining speed and reset the held state. |
| `func_800F1EF8` | Update jump timing, airborne movement, landing actions and nearby interactions. |
| `func_800F2940` | Probably: play sound 0x1C, reset; if flag 0xBE&0x20, play sound 0x3E and spawn two effects at the object. |
| `func_800F29FC` | Probably: init a 10-frame state (heading by facing) and enter sub-state 3. |
| `func_800F2A40` | Handle jump timing, airborne movement and landing transitions. |
| `func_800F324C` | Probably: flag HUD block (byte 8 = 1, byte 7 = facing flags) and enter sub-state 4/3. |
| `func_800F329C` | Vary jump height with the held button, then check for contact and descent. |
| `func_800F36AC` | Probably: play sound 0x1C, reset, then state 0x1F/1 if flag 0xBE&0x20 else 1/0. |
| `func_800F3730` | Probably: offset the held object according to the release direction. |
| `func_800F3810` | Select a directional action and handle movement, release offsets and landing. |
| `func_800F4230` | Position the actor around its origin and set rotation from the signed phase. |
| `func_800F4374` | Probably: start a fade, play sound 3 with arg, copy a byte of D_8009E454 into the HUD block. |
| `func_800F43D8` | Probably: climb/swing around a held object with directional spin, release and landing states. |
| `func_800F5B1C` | Select launch speeds, switch animation on descent, and check for a grab. |
| `func_800F5F94` | Release the held object and choose the next state from directional input. |
| `func_800F60E0` | Probably: enter a 10-frame heading state, stop all motion, and step x 14 px in the facing direction. |
| `func_800F6298` | Probably: place the actor on a circle around its origin (0x30/0x34 + 0xB8/0xBA) at angle `a` (mirrored when facing left), radius from the HUD block byte 1. Proposed name: `common_PlaceOnCircle`. |
| `func_800F63BC` | Swing around a moving target and release on contact. |
| `func_800F6D98` | Probably: play sound 0x1C, start animation D_80010DB0, set 0x8C from index table, next sub-state. |
| `func_800F6E0C` | Rotate through a jump and change movement state if the landing timer expires. |
| `func_800F738C` | Probably: play sound 0x1C, start animation D_80010DB0, set 0x8C from index table, sub-state 5. |
| `func_800F7490` | Rotate through a jump, then play the landing animation and reset movement. |
| `func_800F79C0` | Probably: play sound 0x1C, start animation D_80010E00, set 0x8C from index table, next sub-state. |
| `func_800F7A48` | Update the vertical launch, handle contact and reset after the landing animation. |
| `func_800F7EDC` | Position the actor around the held object and advance the angle. |
| `func_800F808C` | Swing with the moving object and handle release or a drop. The original leaves the unused phase argument uninitialized on the first call. |
| `func_800F88A8` | Position the actor around its origin and set rotation from the low byte of the angle. |
| `func_800F89E4` | Choose a landing animation or move down nine pixels and forward two. |
| `func_800F8C08` | Swing about the saved position and check release inputs. The original leaves the unused phase argument uninitialized on the first call. |
| `func_800F937C` | Reset movement, then switch animation or drop forward on input outside stage 0 area 3. |
| `func_800F96BC` | Spin during the fall and turn back toward the target angle on recovery. |
| `func_800F9C7C` | Probably: count direction presses within a time limit and interrupt the action on damage. |
| `func_800FA14C` | Reset movement on input or contact and test clearance at three heights. |
| `func_800FA420` | Adjust a fixed-point setting with held input and clamp the result to 40 through 120. |
| `func_800FA6D0` | Probably: set HUD animation 0x31; animation frame from 0x84 when 0xB4 > 0x28, else 15. |
| `func_800FA780` | Adjust swing speed, trace the arc and stop or reverse on contact. |
| `func_800FB114` | Choose launch speeds from facing and directional input after the angle lookup. |
| `func_800FB464` | Probably: when the counter 0x98 changes, mirror it to the HUD/game state; at <= 0 trigger game over. Proposed name: `common_SyncHealthOrGameOver`. |
| `func_800FB4EC` | Set the height limit and clamp Y or return 2 when the object passes the margin. |
| `func_800FB5A0` | Select a fast-fall response from vertical speed, area and height limits. |
| `func_800FB774` | Probably: player defeat, drowning and respawn state machine across water, pit and knockback transitions. |
| `func_800FC6B8` | Apply knockback, choose the damage animation and transition to landing. |
| `func_800FCEDC` | Update health and play the knockback, fall and landing sequence. |
| `func_800FD49C` | Probably: player fall, recovery and respawn sequence (cases 0..9). |
| `func_800FDABC` | Start a transition and clear two flags after 180 frames. |
| `func_800FDBEC` | Probably: (re)activate the object in a 10-frame heading state, state 1/2/3/0. |
| `func_800FDC58` | Probably: apply wind drift, update 0x1 from frame parity unless HUD busy, then apply velocity. |
| `func_800FDCEC` | Apply horizontal knockback, spin for a timed interval and recover on contact. |
| `func_800FE3D4` | Count two flags unless the current area or mode suppresses them. |
| `func_800FE448` | Set vertical drift from player height, stage and area, skipping selected actions. |
| `func_800FE764` | Select a value by mode and stage, using X position in stage ten. |
| `func_800FE970` | Select a recovery point by stage and area and apply the damage or drift state. |
| `func_800FF224` | Reset movement and select the next player action from the pending event. |
| `func_800FFAE8` | Read input, dispatch the player action, update rotation and check for damage. |
| `func_80100AE0` | Dispatch the substate and skip the final update for two state-five modes. |
| `func_80100BCC` | Probably: reset state, start animation D_800108A8, invalidate HUD ids, set first-time flag D_8009C617, next sub-state. |
| `func_80100C98` | Clear held actor flags and reset the animation on contact. |
| `func_801010D4` | Dispatch the scripted player action and skip the contact check for excluded states. |
| `func_80101470` | Dispatch movement, clear temporary flags and check for contact. |
| `func_80101574` | Probably: handle scripted depth/lane jumps, snap depth to multiples of 90 and restore control on landing. |
| `func_80101D58` | Probably: stage-dependent hook (stage 1 / stage 10). |
| `func_80101DAC` | Probably: set animation 0xD, spawn effect 2 at the object; current object (if type 2) to sub-state 2. |
| `func_80101E10` | Approach a linked actor, synchronize facing and rotation, then release on input. |
| `func_80102204` | Probably: put the current object D_8009C650 on top of this one (copy facing and x, y + 0xBA). |
| `func_80102290` | Approach and align with the linked actor, then wait for action input. |
| `func_801025E0` | Approach the linked actor, track its position and handle the type 11 release action. |
| `func_80102978` | Align with the linked actor and select its substate and rotation according to type. |
| `func_80102AC4` | Probably: stop/reset motion, set 0x8C from the index table and copy it to the current object. |
| `func_80102B28` | Approach the linked actor, align the pair and handle release by actor type. |
| `func_8010300C` | Probably: attach to the current object D_8009C650: copy its x, sit 0x70 above it, copy 0x8C. Proposed name: `common_AttachAboveCurrentObj`. |
| `func_80103090` | Approach the linked actor and follow its position until the release input. |
| `func_80103390` | Probably: like func_80102204 with effect 2 spawned; carried object sits 0x70 above. |
| `func_80103420` | Approach the linked actor, then set its position until the release input. |
| `func_80103744` | Probably: play sound 9, set animation 0xD, spawn effect 2 at the object, advance sub-state. |
| `func_801037A4` | Move toward a second actor and advance on arrival or after eleven ticks. |
| `func_801039E8` | Align the player with the linked object and dispatch its type-specific action. |
| `func_80103D10` | Probably: reset actor state fields; 0x8C from the D_80114638 index table. |
| `func_80103D54` | Turn toward the facing limit and handle landing, grab and action requests. |
| `func_801041F0` | Probably: on button press, choose HUD animation 0xF (pad 0x40 held) or 0xE and enter sub-state 7 = 2. |
| `func_8010427C` | Probably: if a button (mask D_1F8001FC) is pressed/held, set HUD 0x2C = 15 and sub-state 7 = 2. |
| `func_801042D8` | Carry a held object through a jump and release it according to its type. |
| `func_801049E4` | Carry a linked actor during a jump and create a new object with its attributes on release. |
| `func_80104D84` | Probably: reset; if the current object is type 0x1C pick state 0x2A/0x2B by D_8009C619 and set 0xAB bit 7. |
| `func_80104F1C` | Carry and release the linked actor, then test for landing or another grab. |
| `func_80105820` | Move the linked actor and change state when falling or touching ground. |
| `func_80105A14` | Position the held object and dispatch its action by type. |
| `func_80105D68` | Reset movement and dispatch by the linked object type. |
| `func_80105EA0` | Choose a forty- or sixty-tick movement sequence and restore the angle when it ends. |
| `func_80106100` | Run a timed animation and apply a facing-dependent launch speed for the moving variant. |
| `func_801062E8` | Dispatch the stage 3 or 4 hook. The action dispatcher passes an unused player pointer. |
| `func_8010633C` | Select the initial animation and handle facing changes, action buttons and ground contact. |
| `func_8010664C` | Probably: (re)initialise the player-like object: clear flags, clamp 0xB2 to +-0x144 by facing, sub-state 1. |
| `func_80106710` | Adjust rotation at high speed and play a stage-specific sound every 32 ticks. |
| `func_801068E0` | Probably: enter state 0x10/2; when flags 0xA6 bits 1-2 set, also stop all motion. |
| `func_80106928` | Limit horizontal speed, turn through the fall and check for a jump on landing. |
| `func_80106F50` | Select the facing animation during descent and handle contact or release. |
| `func_8010731C` | Move 120 units in depth after the transition flag clears. |
| `func_801074B8` | Move 90 units in depth and adjust height in stage 1, area 4. |
| `func_80107688` | Select launch velocity by stage and area, apply gravity and return control on landing. |
| `func_80107A58` | Move between depth lanes during a jump and check for contact before the next step. |
| `func_80107E20` | Choose depth movement by stage and alternate depth and height in stage 1, area 4. |
| `func_8010810C` | Step sideways during animation 44, then return to normal movement. |
| `func_801082B0` | Probably: play sound 0x1C, start animation D_80010F94, set z from 0xF6, sub-state 3. |
| `func_80108330` | Probably: reset object for a new state (0xF = -8, 0x8C from index table, state 1/0/0). |
| `func_80108388` | Jump to the adjacent depth plane and restore control after landing. |
| `func_801087E4` | Launch toward the target depth and restore control after the landing animation. |
| `func_80108B3C` | Apply horizontal motion while a direction is held and reset on release. |
| `func_80108D08` | Probably: climb up or down, check for a ledge and allow jumping away. |
| `func_801091A0` | Run the timed animation and snap depth to a multiple of 90 when either side makes contact. |
| `func_801094B8` | Map held directions to a facing-relative direction index and angle. |
| `func_80109868` | Select one of three facing-relative angle tables for the held direction. |
| `func_80109D44` | Reset movement, descend to a saved height and restore control. |
| `func_80109FE0` | Move vertically over two timed phases and signal the current task. |
| `func_8010A1E4` | Reset movement and accelerate upward until the object crosses the height threshold. |
| `func_8010A314` | Probably: reset HUD/object state, start animation D_800108A8, next sub-state. |
| `func_8010A3A0` | Check the linked actor type before jumping and reset movement on landing. |
| `func_8010A708` | Probably: like func_8010A314 but invalidates the HUD animation id (0x2E = 0xFFFF), sub-state 4. |
| `func_8010A794` | Adjust jump velocity during the countdown and reset the animation on landing. |
| `func_8010AAD4` | Set the held object’s activity by type and activate the last object in a chain. |
| `func_8010ABD0` | Follow the held object, then restore its child chain and select a release action. |
| `func_8010B058` | Stop movement, restore held-object activity and shift the actor by sixteen pixels. |
| `func_8010B208` | Probably: on button press start an action (state 2/0); returns 1 if started. |
| `func_8010B2C0` | Probably: start animation D_80010F0C, flag HUD, play sound 0x1E, set HUD x speed from D_8009E454 0x6E by facing. |
| `func_8010B384` | Track a held object and swing to the other side over twelve frames. |
| `func_8010BB00` | Maintain the offset from the contact object or step away when contact ends. |
| `func_8010BC24` | Stop horizontal and vertical movement and step sixteen pixels according to input or facing. |
| `func_8010BD68` | Attach to the target and handle vertical movement, side changes and release. |
| `func_8010C0F8` | Set the direction and angle from held buttons and select an idle frame after ten ticks. |
| `func_8010C300` | Set two angles from the low four bits of the frame index. |
| `func_8010C398` | Select eight-way movement and idle frames from directional input. |
| `func_8010C6E0` | Steer toward the selected direction, boost on input and check the vertical limits. |
| `func_8010CB40` | Set the same two angles as `func_8010C300` for the second handler. |
| `func_8010CBD8` | Steer toward the frame direction and adjust speed for boost and exit inputs. |
| `func_8010CE5C` | Launch upward, set the descent pose by facing and handle contact. |
| `func_8010D094` | Probably: call func_800EDDDC(o, 0x44, 0) and switch to state 0x3E. |
| `func_8010D0DC` | Rotate during a slowing jump and transition on contact or timeout. |
| `func_8010D2D4` | Alternate sounds during movement and select an animation from the contact flags. |
| `func_8010D464` | Probably: dispatch player state-5 sub-modes via jump table `jtbl_800E8F14`. |
| `func_8010D678` | Handle a button press according to movement mode and held-object state. |
| `func_8010D934` | Probably: accelerate 0x7E downward (clamped at -0x800); sub-state 2 when 0xCC == 3. |
| `func_8010D978` | Probably: init 10-frame state (heading by facing), state 2 / sub-state 3. |
| `func_8010D9BC` | Accelerate upward and switch to the descent pose on contact or downward motion. |
| `func_8010DC68` | Choose the jump table index by speed group and active flags. |
| `func_8010DCCC` | Reduce speed in four bands for each movement type and stop within eight units of zero. |
| `func_8010DE48` | Adjust horizontal air speed by direction, movement group and vertical speed. |
| `func_8010E444` | Probably: select movement jump parameters from player flags and speed group and apply vertical speed. |
| `func_8010E5A4` | Apply gravity according to jump hold time and clamp vertical speed in both directions. |
| `func_8010E678` | Set vertical speed from the selected jump parameters and hold time. |
| `func_8010E750` | Update horizontal speed from the movement group, controller mode and facing flags. |
| `func_8010F1C0` | Use movement group thresholds to accelerate toward the facing direction or slow to a stop. |
| `func_8010F604` | Adjust speed using the movement group and the two direction flags. |
| `func_8010FAB0` | Apply one of three speed adjustments and clamp to the movement group limit. |
| `func_8010FFFC` | Slow horizontal motion using four rate bands and clamp to the group speed limit. |
| `func_8011023C` | Probably: accelerate the 0xB2 speed towards the facing direction (0xBE bit0), with stronger steps when reversing and clamped to +-0x500. Proposed name: `common_AccelerateTowardFacing`. |
| `func_8011032C` | Apply speed-dependent deceleration from the selected movement group and stop near zero. |
| `func_801104BC` | Use the three speed thresholds for the current group to select one of four deceleration rates. |
| `func_8011068C` | Set horizontal speed from the direction buttons and the current speed level. |
| `func_8011070C` | Adjust and clamp vertical speed according to the down button. |
| `func_801107AC` | Initialize collision bounds, model and animation from the variant tables. |
| `func_801108E0` | Fade an effect beside the player and copy the player’s visibility flag. |
| `func_80110A64` | Fade an effect above the player and draw it one priority lower. |
| `func_80110BD0` | Probably: per-subtype update, then count down lifetime 0x22 (deactivate-ish flag at 0) and refresh it on hit (0x6A). |
| `func_80110C6C` | Initialize and release a variant actor, pausing updates during player states four and five. |
| `func_80110E30` | Probably: stage-dependent hook (stages 0 / 4 / 10). |
| `func_80110E90` | Spawn a single object or a list, using random and flag-based choices for special entries. |
| `func_80111118` | Move along the slope on contact, fall otherwise and turn toward the slope. |
| `func_801112A8` | Follow the parent until the camera position or parent angle triggers release. |
| `func_80111554` | Carry the player by the parent’s movement, then spawn the paired effects and fall. |
| `func_80111870` | Probably: falling debris: accelerate down (max 0x400) until func_800436CC hits ground, then flag and advance. Proposed name: `common_DebrisFall`. |
| `func_80111938` | Apply gravity, launch two objects and choose a stage animation. |
| `func_80111BB4` | Clear state, y velocity and 0x84-0x8C. Proposed name: `common_ClearStateAndVelY`. |
| `func_80111BCC` | Set state 2, clear y velocity and 0x84-0x8C. |
| `func_80111BE8` | Probably: init a child object from its parent (0x90): state 2, copy parent x/y into 0xB4/0xB6. |
| `func_80111C48` | Thin wrapper around func_80022E44. Proposed name: `common_DispatchIfVisible`. |
| `func_80111C68` | Probably: rise 4 px per frame until func_800436CC reports ground; then take angle from D_1F80027E. |
| `func_80111D20` | Use the stage flags to select an animation, then test for ground and wait for a state change. |
| `func_80111F30` | Probably: call func_80116814 unless in area 0x21 with BCA2 == 1. |
| `func_80111F74` | Drop on activation, shake on failure and spawn an effect on contact. |
| `func_80112384` | Test the subtype flag before activation or release and shake on failure. |
| `func_801127D4` | Select stage graphics and object dimensions, then dispatch by state and subtype. |
| `func_80112AA4` | Probably: select animation 0x74 from the per-type table and start it with 0x76. |
| `func_80112AEC` | Thin wrapper around func_80022A50 (animation step). Proposed name: `common_AnimTick`. |
| `func_80112B0C` | Probably: stop, then sink 4 px/frame snapping to ground for 0x20 frames, then reset state. |
| `func_80112BD8` | Move for a fixed time and limit horizontal travel in stage two. |
| `func_80112EBC` | Apply gravity during a jump and reset on contact or landing. |
| `func_80113018` | Move toward a multiple of ninety in depth while jumping and stop on landing. |
| `func_80113288` | Constrain horizontal movement near the object and dispatch its timed movement and effect states. |
| `func_80113610` | Spawn an effect after a 60-tick delay and restore player control on contact. |
| `func_801139DC` | Initialize subtype bounds and animation, then dispatch by object state. |
| `func_80113BE0` | Probably: area-dependent dispatch (D_8009BCA0.unk28 == 1). |
| `func_80113D58` | Probably: area-dependent dispatch (D_8009BCA0.unk28 == 3). |
