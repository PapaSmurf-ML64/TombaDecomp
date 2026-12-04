# Overlay `x19`

The overlay loads at `0x800E7388`. Its common code is compiled through
`src/overlays/x19/x19_common.c`, which includes the
[shared area module](overlay_common.md). The overlay data segment
begins at `0x80113D98`.

The local code in `src/overlays/x19/x19.c` spans
`0x801151F8` through `0x80115353`, followed by the overlay's tail
data. The three assembly entries cover a single routine.

| Local entry | Role |
|---|---|
| `func_801151F8` | Routine entry and stack frame setup |
| `func_80115214` | Internal split at the object state dispatch |
| `func_80115274` | Internal split at a jump delay slot, followed by more states and the shared return |

The dispatch reads object byte 5 and uses the frame opened at
`func_801151F8` through the shared return in the last fragment.
[`x08`](overlay_x08.md) has the same split addresses. Its last
fragment begins at a different point in the state logic.
