# Overlay `x13`

The overlay loads at `0x800E7388` and compiles the
[shared area module](overlay_common.md) through
`src/overlays/x13/x13_common.c`. The overlay data segment begins at
`0x80113D98`.

The local code in `src/overlays/x13/x13.c` begins at `0x80115304`.
Tail data starts at `0x80117378`. All 23 local entries in the source
remain in assembly.

## Main-executable dispatch

When this overlay is loaded, `func_8002D6D8` in
`src/main_8002B704.c` can enter its local code through
`func_80115584`. It selects that address when `D_8009BCCA` is zero.

## Confirmed internal splits

The 23 assembly entries count split units. The boundaries below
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
