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

## Object state dispatch

- State 0 advances to state 1 when `D_8009BCA2` is nonzero.
  Either way, it clears the halfword at offset 2 through the
  pointer stored at object offset `0x38`, then calls
  `func_8002A334(obj)`.
- State 1 uses object byte 3 to select a handler from the
  function pointer table at `D_8007C5D4` and passes it the object.
  After the handler returns, the routine checks the two
  conditions below in order.
- State 2 calls `func_8002CFF4(obj)`. Higher values return.

All halfword comparisons in the state 1 checks are signed.

| Condition | Call |
|---|---|
| `D_800A53AA` < 30 and `D_800A53AE` ≥ −59 | `func_80029BD8(obj, 1, 0)` |
| First condition fails, and scratchpad halfwords at `0x1F800172`, `0x1F80016A`, and `0x1F80016E` are respectively equal to 90, below 17, and at least −77 | `func_80029BD8(obj, 1, 1)` |
