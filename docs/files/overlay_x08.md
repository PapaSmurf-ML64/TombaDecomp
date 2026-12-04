# Overlay `x08`

The overlay loads at `0x800E7388`. Its local code starts at
`0x801151F8` in `src/overlays/x08/x08.c`. The preceding common code
is compiled through `src/overlays/x08/x08_common.c`, which includes
the [shared area module](overlay_common.md).

## Local code entries

| Function | Status | Known callers |
|---|---|---|
| `func_801151F8` | Assembly | The main executable's `func_8002D5AC` dispatches to this address for area values 1 and 3. `func_8002D714` dispatches to it for area value 1. |
| `func_80115214` | Assembly fragment | Falls through from the entry prologue and dispatches on object byte 5. |
| `func_80115274` | Assembly fragment | Continues the byte-5 dispatch and contains the shared return path. |

The dispatcher addresses refer to the currently loaded overlay.
The three `INCLUDE_ASM` entries in `x08.c` cover one routine.
The first opens the stack frame and reads the object state. The
second begins inside that frame, and the third closes it. Treat the
latter two addresses as internal split boundaries when counting
independent routines.
