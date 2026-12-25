# Overlay `gover` (game over screen)

Loads at 0x800E7388. Draws the game-over scene: 8 letter actors (from the
main actor pool g_ActorPool, 0xD4 bytes each) hop into place under their own
camera (scratch 0x1F8000C0) and GTE light setup (scratch 0x1F800118).

## Header
`0x800E7388`: id word 0x35, immediately followed by the jump table
`jtbl_800E738C` of gover_LetterUpdate (6 entries). Entry functions are
gover_Mode0 (mode 0) and gover_Mode1 (mode 1).

## Structures
- `GoverCam` at 0x1F8000C0: MATRIX (0x20) + 16.16 halves at 0xE0..0xF7
  (position at E2/E6/EA, offset at EE/F2/F6).
- `GoverLight` at 0x1F800118: light matrix, colour matrix (0x138), back colour
  bytes (0x158), light angles (0x15C).
- `Obj` (actor pool entry): idx 0x02, state/step/sub bytes 0x04-0x06,
  16.16 x/y at 0x10/0x14, z 0x1A, timer 0x20, velocity 0x30/0x34, gravity
  0x7E/0x82, rotation 0x84-0x8C, model pointer 0xA0.
- `sp_CurThread->state` (u16 at +0x4E): current task step.

## Functions
| func | status | notes |
|---|---|---|
| gover_InitCamera | matched | camera setup. Proposed name: `gover_InitCamera`. |
| gover_InitLighting | matched | lighting setup. Proposed name: `gover_InitLighting`. |
| gover_LetterHop | matched | letter hop toward slot. Proposed name: `gover_LetterHop`. |
| gover_LetterUpdate | matched | Initialize a letter, then run the six movement and lighting phases. Proposed name: `gover_LetterUpdate`. |
| gover_DrawLetters | matched | draw 8 letters. Proposed name: `gover_DrawLetters`. |
| gover_Mode0 | matched | initialize and update letters in mode 0. Proposed name: `gover_Mode0`. |
| gover_Mode1 | matched | initialize and update letters in mode 1. Proposed name: `gover_Mode1`. |

## Matching notes
- In both entries, loading the model table pointer and then incrementing it to skip the count keeps it in one register. Separate loop counters keep the setup counter out of a saved register.
- Switch on {0,1} compiled as `beq 1; slti 2; beqz; bnez` needs an extra
  empty `case 2: break;`.
- `lui/addiu &field; addiu base = field-0x22` comes from taking a pointer to
  the struct field first (`s16 *p = &cam.h[1]`) and using `&cam` later.

## Camera and lighting

`gover_InitCamera` sets the camera position to (0, 0, −544) and
the offset to (160, −120, 0). It resets the rotation matrix,
then adds the rotated negative offset to the negative position
to obtain the translation.

`gover_InitLighting` sets the GTE far color to black and the
background color to RGB (128, 128, 128). The color matrix's
first column gives the single light equal intensity in all
three channels. The routine rotates the positive Y direction
around X and Y using angles `0x638` and `0x800`, then
stores the resulting direction in the light matrix's first
row and zeros the other rows.

## Letter motion and drawing

`gover_LetterHop` uses the actor's index to read the target X from
`gover_letterSlotX` and Y from `gover_letterSlotY`. Substate 0 subtracts each integer position
component from its target, converts the displacement to 16.16,
and divides by 24 to get the base velocity. Substate 1 adds
the base velocities to the position, adds the signed hop velocity
`unk82` scaled by 256 to Y, and increases `unk82` by the gravity
field `unk7E`. Substate 0 initializes gravity to `0x200` and
hop velocity to `-0x1600`. The function leaves substate 2
idle.

`gover_DrawLetters` visits the first eight actor slots in order. It
combines each letter's rotation with the scene camera and adds the
camera translation to the rotated position. Each model goes through
four primitive passes using the same ordering-table address at
`sp_CurFrameBuffer + 0x10`. The first three passes return the pointer
used by the next one.

## Letter state dispatch

`gover_LetterUpdate` uses byte 4 to select initialization or update.
Initialization advances the state to 1, selects the initial X and Y
from tables indexed by the letter, and clears Z and rotation. State 1
dispatches through `jtbl_800E738C` using byte 5. Values 6 and above
return without running a substate. The inner switch in `gover_LetterUpdate`
emits all six targets. Initialization also sets
the timer at `0x20` to 24 and stores the letter index modulo
3 in byte 3.

| Byte 5 | Update |
|---|---|
| 0 | Decrement the timer. At −1, advance to 1 and reload with 8. On other frames, call the hop helper and add 40 to integer Z. |
| 1 | Decrement the timer. At −1, advance to 2 and reload with 12. |
| 2 | Decrement the timer. At −1, advance to 3 and reload with 120. On other frames, subtract 80 from integer Z. |
| 3 | In mode 0, decrement the timer and advance to 4 at −1. In mode 1, jump to 5 when the signed task halfword at `0x5C` falls below 61. |
| 4 | Move the letter down and rotate it around X and Y. Classes 0, 1, and 2 from byte 3 add Y displacements of 5, 2, and 3.5 respectively. |
| 5 | Only letter index 0 updates the shared lighting. If the red background channel is nonzero, subtract 2 from each channel and submit the new background color. Reduce the first column of the color matrix by 72 while its first entry is positive. Otherwise zero the column. Submit the matrix each update. |

## Entry routines

Both entries use the task step at offset `0x4E` of the task
pointed to by `sp_CurThread`.

- Step 0 initializes the camera and lighting, assigns indices 0–7
  to the first eight actors, and clears the word at actor offset
  `0x04`. Each model pointer is the base read from `0x1F800334`
  plus the actor's model offset. The offset table begins four
  bytes into that block. The entry increments the task step and
  returns.
- Step 1 calls `gover_LetterUpdate` once per actor. `gover_Mode0`
  passes mode 0 and `gover_Mode1` passes mode 1. Both select
  the primitive buffer at `g_PrimBuffers` plus the frame-buffer
  index times `0xC000`, store its low 24 address bits at
  `0x1F800164`, and call `gover_DrawLetters` to draw.
- Other steps return.

## Main-executable callers

The main task starts both countdowns at 240 and clears the
separate overlay step at task offset `0x4E`. After the load
completes, each caller invokes its overlay entry at main task
step 2 (`0x4C`) before decrementing the signed countdown at `0x5C`.

- [`Game_RunMode0Countdown`](main_8001A774.md#game-mode-dispatch-and-deferred-transition)
  calls the mode 0 entry, `gover_Mode0`. A qualifying input
  after the countdown falls below 200 clears the countdown.
  The letters use their own timers to leave state 3 in this mode.
- [`Game_RunMode1Countdown`](main_8001A774.md#post-title-substate-2-countdown)
  calls the mode 1 entry, `gover_Mode1`. A qualifying input
  can shorten the countdown to 60. A letter in state 3 checks
  that value on the next overlay update and advances to state 5.
