# Overlay `x02`

Area overlay. Its own code is in `src/overlays/x02/x02.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80115C70` | Return immediately. |
| `func_801166F0` | Check player overlap while the event is active and the player can interact. |
| `func_80116994` | Start the area transition on contact and advance its timed phases. |
| `func_8011703C` | Change the animation and starting frame when needed. |
| `func_80118340` | Start the subtype animation and advance once the event flag changes. |
| `func_801183D8` | Wait for the timer, then move vertically and signal the linked object. |
| `func_80118A60` | Spawn object 0x5F when the progress and event flags allow it. |
| `func_80118AD8` | Lock player control for the progress event, then restore it after the timer. |
| `func_80118C58` | Set the object's state to 3. |
| `func_80118C64` | Manage the progress object through spawning, updating, and removal. |
| `func_8011B944` | Set the object's state to 3. |
| `func_8011B950` | Dispatch initialization, update, state advance and release. |
| `func_80119268` | Spawn a type 0x31 object and offset its position using the frame counter. |
| `func_801184C8` | Advance the object through event flags, animation, and vertical motion. |

All other functions in this file are still `INCLUDE_ASM`.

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

## Delay-slot splits

These consecutive assembly fragments separate a control transfer from
its delay slot. The second label marks an internal boundary.

| Fragment ending in the control transfer | Fragment containing its delay slot |
|---|---|
| `func_801156A8` | `func_801158DC` |
| `func_80115C78` | `func_80115D0C` |
| `func_80116804` | `func_80116814` |
| `func_80116C78` | `func_80116FFC` |
| `func_80116FFC` | `func_8011700C` |
| `func_801170C0` | `func_801172E8` |
| `func_80117884` | `func_801178B8` |
| `func_80117C4C` | `func_80117C60` |
| `func_8011A7C0` | `func_8011AAF4` |

## Additional internal boundaries

The current split isolates the return of `func_80115B0C` as the
matched empty function `func_80115C70`. The preceding fragment restores
the saved registers and releases its stack frame, then falls directly
into that return. The two fragments belong to the same routine.

| Routine start | Internal splits | Evidence |
|---|---|---|
| `func_80116C44` | `func_80116C78` | The first fragment saves the registers that the second uses to test the object. |
| `func_80117378` | `func_80117390`, `func_801173FC` | The first split follows the substate load. The second interrupts a copy of the object's coordinates to the stack. |
| `func_801175FC` | `func_8011767C` | The second fragment continues the first fragment's case logic and restores its stack frame. |
| `func_801176BC` | `func_80117790` | The model index and subtype loaded before the split are used to select model and animation data after it. |
| `func_801193D0` | `func_80119404` | Two branches cross the boundary. Both paths set the object's substate and clear its next state byte. |
| `func_8011B814` | `func_8011B91C` | A branch from the first fragment reaches the player flag reset in the second, which restores the original frame. |

The jump tables for `func_8011592C`, `func_80118680`, `func_801187FC`
and `func_80118D6C` reside in the separate x02 data segment.
