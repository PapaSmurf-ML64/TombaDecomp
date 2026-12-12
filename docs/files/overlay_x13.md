# Overlay `x13`

The overlay loads at `0x800E7388` and compiles the
[shared area module](overlay_common.md) through
`src/overlays/x13/x13_common.c`. The overlay data segment begins at
`0x80113D98`.

The local code in `src/overlays/x13/x13.c` begins at `0x80115304`.
Four of the 23 local entries have matching C. The configured
tail segment starts at `0x80117378` and includes callable code, beginning
with the glyph drawing helper.

| Function | Status | Purpose |
|---|---|---|
| `func_80115620` | MATCH | Run the area-zero update or clamp player coordinates. |
| `func_80115A30` | MATCH | Resolve a header-relative data pointer. |
| `func_80116D04` | MATCH | Draw four sprite lists and four rows of numbers. |
| `func_80116E9C` | MATCH | Submit an 8 × 16 sprite to ordering-table entry 5. |

The separate data segment owns `jtbl_801151F8`, so
`func_80115304` still needs jump-table migration.

## Main-executable dispatch

When this overlay is loaded, `func_8002D6D8` in
`src/main_8002B704.c` can enter its local code through
`func_80115584`. It selects that address when `D_8009BCCA` is zero.

## Confirmed internal splits

The 23 entries count split units. The boundaries below
are inside routines.

| Routine start | Internal split | Evidence |
|---|---|---|
| `func_80115584` | `func_801155A8`, `func_80115608` | The fragments continue live coordinate comparisons and branch to a common return in the last fragment. |
| `func_801156E8` | `func_801158DC` | The second fragment begins in the preceding branch's delay slot and contains the return for the frame opened by the first. |
| `func_8011602C` | `func_801160A0` | The second fragment begins in the preceding jump's delay slot. The first fragment's dispatch branches reach code in the second, which restores the shared frame. |
| `func_80115A48` | `func_80115C70`, `func_80115D0C` | Both boundaries continue live object state. The last fragment returns using the frame opened at `func_80115A48`. |
| `func_80116330` | `func_80116814`, `func_80116C78` | The first split interrupts arithmetic. The next continues an object state update and contains the shared return for the frame opened at `func_80116330`. |
| `func_80116F60` | `func_80116FFC`, `func_8011700C` | Both splits interrupt arithmetic in the routine called by `func_80116D04`. The last fragment restores the `0x48`-byte frame. |
| `func_80117164` | `func_801172E8` | The split continues arithmetic from the routine called by `func_80116D04`. The final fragment restores the `0x30`-byte frame. |

## Coordinate clamps

`func_80115584` copies the full player X word from the buffer
pointed to by `D_800A53D8` into the buffer pointed to by object
offset `0x34`. It then compares the signed integer half of the
copy against the upper bound at object offset `0x2E` and the
lower bound at `0x2C`, in that order. If a bound is exceeded,
the routine writes that bound as a 16.16 value with a zero
fraction. An in-range copy keeps the original fractional bits.

The routine also copies the player's inline 16.16 Y word to
`D_1F8000F0`. It compares the signed integer half against the
upper bound at object offset `0x32` and the lower bound at
`0x30`, again in that order. An out-of-range value is replaced
with the corresponding bound and a zero fraction. The last
fragment performs the lower-bound comparison and returns.

## Area-dependent coordinate update

`func_80115620` reads the unsigned area halfword
`D_8009BCCA`. A nonzero area uses the same X and Y clamps
as `func_80115584`. Area 0 calls `func_80115304` with the
original object pointer.

`func_80115304` uses object byte 5 as the state. The six
targets in `jtbl_801151F8` lie inside the routine. Higher
state values return.

| State | Update |
|---|---|
| 0 | With `D_8009C10A` set, run `func_8002AF44` and `func_8002B664` and clear the flag if their results share a set bit. With the flag clear, clear object byte 3 and advance the state. |
| 1 | Advance if `D_8009BCA2` is nonzero. Call `func_8002A798`, `func_8002A480`, `func_8002A31C`, then `func_8002BB9C` on the object. Clear halfword `D_8009BCEA`. |
| 2 | Call the handler selected by object byte 3 from `D_8007C59C`. If `D_800A543A` equals 2, call `func_80029C80(160)`. If the signed halfword at `0x1F800172` is then at least 80, set player bytes 1, 4, 5, and 6 to 0, 5, `0x41`, and 0, and advance the object state. |
| 3 | Load 45 into the object timer at `0x48`, clear `D_800A5416`, and advance. |
| 4 | Decrement the timer. When it becomes −1, set destination halfwords `D_8009C0FC`, `D_8009C0FE`, and `D_8009C108` to 1, 4, and 4. Clear `D_8009BCA4`, set `D_8009BCDD` to 3, and advance. Run the state-5 update on every state-4 call. |
| 5 | Add `0x20` to the signed halfword at `D_800A5416`, limiting the result to `0x500`. Add the result times 256 to `D_1F8000F0`. If `D_8009BCDD` equals 1, set task halfwords `0x4C` and `0x4E` to 7 and 0. |

## Player and object motion sequence

`func_801156E8` calls `func_80022E44` before dispatching on
object byte 6. The eight entries of `jtbl_80115210` address
code across both fragments. Higher substate values take the
shared return path.

| Substate | Progression |
|---|---|
| 0 | Wait until player bytes 4–6 equal 5, 4, and 3. Align the object and player in X, then place the player's integer Y 20 units above the object's. Call `func_800EDDDC(player, 0x2C, 0)` and `func_80057C3C(obj, 1)`, load `0x500` into object halfword `0x82`, and advance. |
| 1 | Reduce signed halfword `0x82` by 8, with a minimum of `0x100`. Add its value times 256 to both 16.16 Y positions. Once object Y is at least the signed player halfword at `0xF2` minus 30, test `func_800436CC(obj, x, y + 16)`. A nonzero low halfword result loads a timer of 30, advances the substate, and calls `func_80057C3C(obj, 0)`. |
| 2 | Decrement the timer at `0x20`. Advance on −1. |
| 3 | Add half an integer unit to the player's 16.16 Y word. Test `func_800436CC(player, x, y + 20)`. A nonzero low halfword result advances the substate and calls `func_80057C3C(obj, 0)`. |
| 4 | Reload the object timer to 30, set player halfword `0x2E` to 1, and call `func_800EDDDC(player, 1, 0)`. Advance, clear `D_8009C361`, and set object byte 0 to 2. |
| 5 | Call `func_80022A50(player)`, decrement the player's integer X by one, and decrement the timer. On −1, reload 30, advance, set player halfword `0x2E` to 1, and call `func_800EDDDC(player, 0, 0)`. |
| 6 | Decrement the timer. On −1, advance, clear `D_8009C618`, and set player bytes 4–6 to 5, `0x65`, and 0. |
| 7 | Set object byte 4 to 3 when `D_8009BCDD` equals 1. |

## Local record and sprite lifecycle

`func_80115A30` sets byte 3 of its first argument to 1.
It reads the word at offset 4 of its second argument as a
relative offset from that argument and stores the resolved
pointer at offset 4 of its first argument.

`func_8011602C` dispatches on object byte 4 across its
continuation in `func_801160A0`. State 0 selects setup by
object byte 3. Subtype 0 waits when `D_8009BCA8` is
nonzero and `D_8009BCA9` differs from `0x7E`. When both
the flag and expected value are present, it clears
`D_8009BCA8` and selects graphics parameters by stage.
Subtype 1 uses its own graphics setup. In state 1 the
routine calls `func_80022E44(obj)` and calls
`func_80022A50(obj)` only when the first call returns nonzero.

State 2 releases the object directly for nonzero subtypes.
For subtype 0 it first calls `func_8001E31C(0x77, 0)`.
The stage selects index 0 for stage 0, index 1 for stages
4 and 12, or index 2 for stage 10. At that index the
routine writes 9 to `D_8009C100`, 60 to `D_8009C104`
and `D_800B07CC`, 1 to `D_800B07D4`, and 30 to
`D_800B07D0`. It advances the object to state 3 and
releases it on the same call. State 3 calls
`func_8001887C(obj)`, the common release path.

## Record-driven object update

`func_80116330` selects the lifecycle state from object byte
4. State 0 clears halfwords `0xB4`, `0xB6`, and `0x20`,
clears byte 5 and `D_8009C3F0`, sets byte 0 to 2, and
advances to state 1. State 2 advances to state 3. State 3
calls `func_8001872C(obj)`. Higher states return.

State 1 uses the unsigned halfword at `0xB4` to select a
record list from `D_8011754C` and the unsigned halfword at
`0xB6` to select a four-byte record. The record's first
signed halfword selects an operation from the 18 entries of
`jtbl_8011528C`. Values outside 0–17 return. Operation 8
also returns without advancing the record.

Operation 0 writes 2, 0, and 0 to halfwords `0x4A`,
`0x4C`, and `0x4E` of the task pointed to by scratchpad
word `0x1F8001D4`. Operation 1 copies the low byte of the
record's second halfword into `D_8009C3F0` and advances
the record. Operation 2 loads the record's second halfword
into the timer at `0x20` if the timer is zero on entry.
Otherwise it decrements the timer. When the decrement
reaches zero, it clears object byte 5 and advances the
record.

The following operations advance the record once their
stated condition is met.

| Operation | Update |
|---|---|
| 4 | Call `func_80030734` with 2, the record's signed second halfword, and the signed X and Y halfwords selected by the low nibble of `D_8009C3F0` from the interleaved table at `D_80117550` and `D_80117552`. Store the returned pointer at object offset `0x90`. |
| 5 | Wait for byte 4 of the object at offset `0x90` to reach at least 2, then increment that byte. |
| 6 | Call `func_8001E220` with the signed record argument and two zeroes. |
| 7 | Call `func_8001E31C` with the signed record argument and zero. |
| 9 | Increment `D_800A53AA` and set `D_8009BCDD` to 3. |
| 10 | Increment `D_800A53AA` on every call. When `D_8009BCDD` is 1, set player bytes 4–6 to 5, `0x40`, and 0, and clear player byte 1. |
| 11 | Set `D_8009BCDD` to 4. |
| 12 | Wait for `D_8009BCDD` to reach zero. |
| 13 | Set scratchpad bytes at `0x1F8001CC` and `0x1F8001CD` to 1 and 20, and the halfword at `0x1F8001C6` to 2. Call `func_80020C00(0)` followed by `func_80017154(1, D_8001F1C0)`. |
| 14 | Call `func_8002065C()`. |

Operations 3, 15, and 16 use object byte 5 as a
two-step substate. Each clears the substate when it
advances the record.

| Operation | First step | Second step |
|---|---|---|
| 3 | Wait for player bytes 4 and 5 to equal 5 and `0x65`. Set `D_8009BCA2` and `D_8009BCA7` to 1, load the timer at `0x20` with 1, and advance to step 2. | Decrement the timer. At zero, set player bytes 4–6 to 5, `0x64`, and 0, set `D_800A53C6` to 1, and call `func_800EDDDC(player, 0, 0)`. |
| 15 | Clear `D_800A53C6`, call `func_800EDDDC(player, 1, 0)`, and advance to step 2. | Increment `D_800A53AA` until its signed value reaches 261. Set `D_800A53C6` to 1 and call `func_800EDDDC(player, 0, 0)`. |
| 16 | Clear `D_800A53C6`, call `func_800EDDDC(player, 1, 0)`, and advance to step 2. | Increment `D_800A53AA` until its signed value reaches 331, then advance the record. |

Operation 17 dispatches on byte 5 through the 12 entries
of `jtbl_801152D4`. In substate 0, it derives two display
values from `D_8009BCD0`. It also counts the nonzero
entries and the entries equal to `0xFF` in the 256-byte
table at `D_8009C10C`, skipping index `0x12` in both
counts. It stores the resulting values in the four words
from `D_80119C74` through `D_80119C80`. The same call
advances the substate and draws the values with
`func_80116D04`.

The operation 17 sequence continues as follows. Each
creation call uses `func_80030734(3, index, 160, 160)`,
stores the returned pointer at object offset `0x90`, and
loads the timer at `0x20` with 360. The wait substates
decrement that timer and proceed when it reaches zero or
when byte 7 of the created object equals 1.

| Substate | Update |
|---|---|
| 1 | Redraw the values and wait for any bit in mask `0x6008` to be set in the scratchpad halfword at `0x1F8001FC`. If `D_8009C1B0`, `D_8009C133`, and `D_8009C173` are all `0xFF` and `D_8009C642` is nonzero, set `D_8009BCDD` to 3 and go to substate 11. Otherwise load the timer with 1 and go to substate 2. |
| 2 | If `D_8009C1B0` is `0xFF`, skip to substate 4. Otherwise create index 0 and enter substate 3. |
| 3 | Wait, then go to substate 9 with a timer of 1 if `D_8009C133` and `D_8009C173` equal `0xFF` and `D_8009C642` is nonzero. Otherwise set byte 4 of the created object to 3 and advance to substate 4. |
| 4 | If `D_8009C133` is `0xFF`, skip to substate 6. Otherwise create index 1 and enter substate 5. |
| 5 | Wait, then go to substate 9 with a timer of 1 if `D_8009C642` is nonzero and `D_8009C173` is `0xFF`. Otherwise set byte 4 of the created object to 3 and advance to substate 6. |
| 6 | If `D_8009C642` is nonzero, skip to substate 8. Otherwise create index 2 and enter substate 7. |
| 7 | Wait. If `D_8009C173` is `0xFF`, enter substate 9 with a timer of 1. Otherwise set byte 4 of the created object to 3 and advance to substate 8. |
| 8 | Create index 3 if `D_8009C173` differs from `0xFF`, or load the timer with 1 if it equals `0xFF`. Enter substate 9. |
| 9 | Wait, set byte 7 of the object at offset `0x90` to 1, set `D_8009BCDD` to 3, and advance. |
| 10 | Advance the record when `D_8009BCDD` equals 1. |
| 11 | Redraw the values and advance the record when `D_8009BCDD` equals 1. |

## Sprite list drawing

`func_80116D04` visits the six-byte records in
`D_80117560`, `D_80117574`, `D_801175AC`, and
`D_801175F4`, in that order. Each list ends when its
first signed halfword is −1. The routine submits every
preceding record through `func_80116E9C`.

Each record supplies the sprite's X and Y halfwords and
its two texture-coordinate bytes. The helper emits an
8 × 16 sprite at the primitive cursor, with RGB components
of 128, palette field `0x7812`, and semitransparency disabled.
It inserts the packet at ordering-table entry 5 and advances
the cursor by 20 bytes.

After the lists, `func_80116D04` calls the numeric drawing
helpers with X fixed at 192. It draws `D_8009BCD4` at Y 60,
passes its first and second arguments together at Y 92,
and draws its third and fourth arguments at Y 124 and 156.
It finishes by calling `func_8004F24C(14, 5)`.

## Camera-relative sprite lifecycle

`func_80115A48` and its two continuation fragments select
the lifecycle state from object byte 4. State 0 advances
the state, sets integer Z to 200, and saves the signed
integer X and Y from offsets `0x12` and `0x16` in words
`0x30` and `0x34`. It uses byte 3 to index the 12 entries
of `jtbl_80115230` for subtype-specific graphics setup.
All setup paths call `func_800229FC(obj)`.

State 1 returns immediately when `D_8009C3F0` is
`0xFF`. Otherwise it sets byte 1 to 1 and computes the
display coordinates by subtracting scratchpad halfwords
`0x1F800176` and `0x1F800186` from the saved X and Y
words. It writes the low halves of those results to
`0x12` and `0x16` before calling `func_80018C40(obj)`.
It then reads the low nibble of `D_8009C3F0` and uses
subtypes 1–11 to index `jtbl_80115260`. The common update
calls `func_80022A50(obj)`.

State 2 advances to state 3, which calls
`func_80018780(obj)`. Higher state values return.

### Decimal drawing across split fragments

The three fragments beginning at `func_80116F60` form
the same decimal drawing routine. It takes a value followed
by the initial X and Y coordinates. The first two fragments
start the signed division calculations. The last computes the
remaining decimal places and walks eight digit slots, from
the ten-millions place to the units place.

For nonnegative values in that range, the loop skips leading
zeros without moving X. It always draws the units place, so
a value of zero still produces one digit. Once it starts
drawing, each digit uses the current X and the same Y in
`func_80117378`. Each drawn digit advances X by eight.

### Paired values

`func_80117164` draws two values on the same row using
`func_80117378`. The first value uses its three lowest decimal
places. Leading hundreds and tens zeroes are skipped, but the
units place is always drawn. The next glyph uses index 10 as a
separator. The continuation at `func_801172E8` then draws the
second value's tens and units places, including a leading zero
when the second value is below 10. The routine advances X
by eight for each emitted glyph.

### Glyph sprite helper

`func_80117378` takes a glyph index followed by X and Y. It
uses the index to select a four-byte entry from the table at
`0x80117454` and takes the low byte of each halfword as a
texture coordinate. It emits an 8 × 16 sprite with RGB
components of 128, palette field `0x7812`, and
semitransparency disabled. It inserts the packet at
ordering-table entry 5 and advances the primitive cursor by
20 bytes.

The generated labels at `0x80117390` and `0x801173FC`
continue the same leaf routine. The former begins writing
the packet at the cursor loaded by the entry point, and
the latter completes the ordering-table insertion and
returns to the caller.
