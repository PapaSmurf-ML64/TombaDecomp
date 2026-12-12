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

## Object state dispatch

| Object byte 5 | Behavior |
|---|---|
| 0 | Advance to state 1 if `D_8009BCA2` is nonzero. Call `func_8002CEF8(obj)` in either case. |
| 1 | Use object byte 3 to index the function pointer table at `D_8007C5B8` and call the selected handler with the object. After the call, read the signed halfword at `0x1F800172`. If it is below −89, call `func_80029BD8(obj, 1, 0)`. |
| 2 | Call `func_8002CFF4(obj)`. |
| Other | Return. |

## Event request outcome

The state-1 height check requests transition entry 0 through
`func_80029BD8(obj, 1, 0)`. The helper accepts the request when
`D_8009C618` differs from 3 and `D_8009BCDD` differs from 2.
On acceptance it sets object byte 3 to 1, advances byte 5,
and writes entry 0 to `D_8009BCEA`. It sets `D_8009C10A`
to 1 on acceptance and clears it on rejection.

The overlay returns after the request. If the selected
state-1 handler leaves the object in state 1, a rejected
request can be retried on the next update while the height
test still passes.

### State-1 callback table

The seven entries from `D_8007C5B8` up to the separate table
at `D_8007C5D4` are indexed directly by object byte 3.

| Byte 3 | Table entry |
|---|---|
| 0 | `func_8002CEF8` |
| 1 | `func_8002CFF4` |
| 2 | `0x80115C84` |
| 3 | `func_8002CA40` |
| 4 | `func_8002CC20` |
| 5 | `func_8002CB58` |
| 6 | `func_8002CD7C` |

The fixed address in entry 2 falls in the split `x08` tail
data. The table entry alone does not establish that this index
is reached with `x08` loaded.
