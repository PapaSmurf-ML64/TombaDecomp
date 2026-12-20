# Overlay `x02`

Local code lives under `src/overlays/x02/`. The shared area routines
come from [x00_common.c](overlay_common.md).

| File | First function | First switch table |
|---|---|---|
| `x02.c` | `func_801156A8` | `jtbl_801151F8` |
| `x02_sprite.c` | `func_80115B0C` | `jtbl_8011520C` |
| `x02_collision.c` | `func_801175FC` | `jtbl_80115248` |
| `x02_motion.c` | `func_801179D4` | `jtbl_80115294` |
| `x02_event.c` | `func_801187FC` | `jtbl_80115310` |
| `x02_spawn.c` | `func_80119268` | `jtbl_80115388` |

## Matched functions

| Function | What it does |
|---|---|
| `func_801156A8` | Run the area callback and check player or camera coordinates for exits in areas 1, 2, 4 and 5. Proposed name: `x02_AreaExits`. |
| `func_80115B0C` | Set the sprite palette and layer by subtype and update its position relative to the camera. |
| `func_80115C78` | Select a subtype animation and frame, setting the layer for subtype 1. |
| `func_80116804` | Start the timed transition, increase scale, activate two linked objects and set the completion flag. |
| `func_801176BC` | Initialize collision bounds, animation and palette according to subtype. |
| `func_801193D0` | Select the event substate from three progress flags and reset its step. |
| `func_8011B814` | Dispatch the event or update the player flags while X is between 146 and 177 inclusive. |
| `func_801166F0` | Check player overlap while the event is active and the player can interact. |
| `func_80116994` | Start the area transition on contact and advance its timed phases. |
| `func_80116C44` | Initialize the transition objects, run the parent transition and move the children using the parent’s scale. |
| `func_801170C0` | Select interaction 6 or 11 by progress, then conditionally trigger event 0xA0. |
| `func_80117378` | Choose interaction 0, 1 or 2 at random and restore player control when the interaction finishes. Proposed name: `x02_RandomInteraction`. |
| `func_8011703C` | Change the animation and starting frame when needed. |
| `func_80118340` | Start the subtype animation and advance once the event flag changes. |
| `func_801183D8` | Wait for the timer, then move vertically and signal the linked object. |
| `func_80118A60` | Spawn object 0x5F when the progress and event flags allow it. |
| `func_80118AD8` | Lock player control for the progress event, then restore it after the timer. |
| `func_80118C58` | Set the object's state to 3. |
| `func_80118C64` | Manage the progress object through spawning, updating, and removal. |
| `func_8011B944` | Set the object's state to 3. |
| `func_8011B950` | Dispatch initialization, update, state advance and release. |
| `func_80119268` | Spawn a type 0x31 object and offset its position using the frame counter. Proposed name: `x02_SpawnType31`. |
| `func_801184C8` | Advance the object through event flags, animation, and vertical motion. |
| `func_8011592C` | Set the sprite palette and animation, then animate subtypes other than 4. |
| `func_801175FC` | Choose an interaction on contact and run its dialogue handler. |
| `func_80117884` | Initialize the actor, update its contact dialogue and release it. |
| `func_80118680` | Assign the subtype timer and update the moving object. |
| `func_801187FC` | Copy the area color to both buffers and advance the fade in steps of eight. Proposed name: `x02_AreaFade`. |
| `func_80118D6C` | Spawn up to three object groups and adjust their heights from progress flags. |
| `func_8011B0D0` | Sequence four messages, two actor jumps and the player exit when `D_8009C35F` reaches 6. |
| `func_80115D10` | Select the sprite animation from progress flags and update its camera-relative position. |
| `func_801179D4` | Run the movement, dialogue, fade and health recovery command list. Proposed name: `x02_CommandList`. |
| `func_8011943C` | Spawn orbiting sprites, run the dialogue sequence and restore player control. |

In `func_8011943C`, steps 4 through 7 create three type-0x31 sprites
per update. Their paths share a center at (160, −96) and use different
horizontal and vertical radii. In step 21, when `D_8009C17D` is
`0xFF`, the call for message 6 passes the local position without
initializing it on that update. Step 24 uses the same message with a
position copied from the speaker and shifted up by 80.

In `func_80115D10`, subtype 1 uses animation 4, 2 or 0 according to
`D_8009C1A9`. Subtypes 2–8 use bits in `D_8009C62B` when `D_8009C1A9`
is clear and individual flags from `D_8009C343` through `D_8009C349`
otherwise.

In `func_801179D4`, `unkB4` selects a list in `D_8011BC10`, and
`unkB6` indexes its four-byte command records. Commands 22 and 23
save the next index to `unkBA` and jump back to it. Command 17 clamps
the player’s X to 104 without advancing the index. Command 21 copies
maximum health to the player and the game state.

The first group in `func_80118D6C` uses the subtype present at allocation
to select the active byte before copying the subtype from the spawn record.
The height adjustments assume slots 2 through 7 are populated. The second
group is skipped when `D_8009C1A9` is nonzero. The third group starts
at slot 20 and uses shorter records with three coordinates and a subtype.

For subtype 1, `func_80115C78` selects layer 5 and the first animation
from `D_8011BA4C` for animation 4. Other animation indices select layer
2. The regular table at `D_8011BA04` supplies all remaining animations.
GCC merges the separate calls to `func_80022A24` in the three branches.

## Area transition timing

`func_80116994` dispatches on `unk6`. Contact in substate 0 starts
the transition only when `unk1` is set and `func_801166F0` succeeds.
It saves the object's X and Y in `D_1F80018C` and `D_1F800190` and
sets the timer to 10.

- Substate 1 decrements the timer and switches phase when it reaches
  −1. It sets `D_8009C0FC` to 14 and `D_8009C0FE` to 4 and
  reloads the timer to 20.
- Substate 2 checks the timer before decrementing. When it is zero,
  it sets `D_8009BCDD` to 3 and advances the substate. Separately,
  a scale step past `0x4000` clamps the scale and advances the
  substate again. Both increments can occur in the same update.
- Substate 3 continues the scale step and clamp. When
  `D_8009BCDD == 1`, it writes 7 and 0 to the current task's
  `unk4C` and `unk4E` and resets six bytes to `0xFF`.

Both scaling phases add 128 to `unk74` and copy the resulting scale
to `unk76` and `unk78`.

## Timed progress event

The active state of `func_80118C64` calls `func_80118AD8`.
The event starts when `D_8009BCA2` is nonzero, `D_8009C133`
is between 1 and 254, and the unsigned value of
`D_8009BCA0.unk34` is at least `D_8009BCF4`. It sets the
interaction flags and puts the player in state 5.

The next update loads a 200-update timer and plays cue `0x27`.
When the decremented timer reaches zero or below, the handler
clears the interaction flags, restores the object's layer from the
halfword at offset `0x24`, returns the player to state 1, and
clears both event substates.

## Spawn offsets

On successful allocation, `func_80119268` marks the object active, sets
kind `0x31` and subtype 1, and initializes the integer halves of its inline
X, Y, and Z coordinates from the supplied position. It selects a signed X/Y
offset pair from `D_80115344` using the low bit of the group argument and
the low three bits of the frame counter `D_1F8001F8`.

The X offset updates the integer half of the first coordinate in the position
buffer selected by `unk40`. The Y offset updates the integer half of the
inline Y coordinate. See [object allocation](main_80016A18.md) for how
frame parity selects the position buffer.

## Local function boundaries

The sizes in `overlays/x02_syms.txt` keep each routine together through
its return. Refresh an older checkout with
`python3 tools/sync_overlay_src.py x02`. The local module has 33 routines.

The return at `0x80115C70` belongs to `func_80115B0C`. Its former
empty C body counted that return as a separate match. The next routine,
`func_80115C78`, ends with its delay slot at `0x80115D0C`. The following
routine starts at `0x80115D10`.

The eleven switch tables migrate with their routines. Each group is
aligned relative to the start of its own object file. The spawn offsets
at `D_80115344` stay in a separate read-only section between the event
and spawn tables.

## Interaction cleanup

Both interaction routines save the facing value in the halfword at
offset 0xBC, lock control and reset the animation. When the spawned
object reaches state 2, they advance it to state 3. In
`func_801170C0`, step 2 advances to cleanup when the decremented
timer is **nonzero**. With either starting value (4 or 200), this
happens on the first decrement. In `func_80117378`, step 1 goes
directly to cleanup. Step 9 restores facing and clears both substates.
