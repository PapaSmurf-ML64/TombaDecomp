# Overlay `x19`

The overlay loads at `0x800E7388`. Its common code is compiled through
`src/overlays/x19/x19_common.c`, which includes the
[shared area module](overlay_common.md). The overlay data segment
begins at `0x80113D98`.

The local code in `src/overlays/x19/x19.c` spans
`0x801151F8` through `0x80115353`, followed by the overlay's tail
data. All three local entry points remain in assembly.

| Local entry | Status |
|---|---|
| `func_801151F8` | Assembly |
| `func_80115214` | Assembly |
| `func_80115274` | Assembly |

The same entry addresses also appear in other area overlays, including
[`x08`](overlay_x08.md). Each overlay has its own local implementation.
