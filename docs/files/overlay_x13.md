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
