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

The 23 assembly entries are a count of split units. Two confirmed
pairs span single routines.

| Routine start | Internal split | Evidence |
|---|---|---|
| `func_801156E8` | `func_801158DC` | The second fragment begins in the preceding branch's delay slot and contains the return for the frame opened by the first. |
| `func_8011602C` | `func_801160A0` | The second fragment begins in the preceding jump's delay slot. The first fragment's dispatch branches reach code in the second, which restores the shared frame. |
