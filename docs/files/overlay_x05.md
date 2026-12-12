# Overlay `x05`

Area overlay. Its own code is in `src/overlays/x05/x05.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_801159E0` | Spawn a helper on trigger and restore saved flags when it finishes. |
| `func_80115E94` | Select a helper by the event flag and set the flag when it finishes. |
| `func_801163A0` | Load subtype configuration and start the selected animation. |
| `func_801164F4` | Dispatch object initialization, animation, state advance and removal. |
| `func_80116968` | Return immediately. |
| `func_80116970` | Set the object's state to 3. |
| `func_8011697C` | Spawn dependent objects, advance state or release the object. |

All other functions in this file are still `INCLUDE_ASM`.

## Contact helpers

`func_801159E0` and `func_80115E94` start a helper at the object's
position when contact is set. Both save `unk2E` at offset `0xBC`
and use the low contact bit as the temporary facing. The first
starts helper `0x33`. The second starts `0x65` while `D_8009C370`
is clear and `0x66` once it is set.

Both wait for the helper to reach state 2 before moving it to state 3
and restoring the saved facing. On the first completion of the second
handler, it calls `func_80029788(0x41, 1, 1)` before setting
`D_8009C370`. Both handlers clear the contact and interaction state.
They restore the player to state 1 only when `D_8009BCA0.unk7` is clear.

## Subtype setup and task release

`func_801163A0` takes bounds and model selection from the
`D_80116A14` row indexed by `unk3`. It takes the animation from
the same row using `unkB4` and initializes its first frame through
`func_800229FC`. It sets bit 7 of `unk1C`, clears `unk8C`,
`unkD`, and `unkF`, and advances the object state.

`func_801164F4` uses that setup in state 0. Its active state calls
`func_80022E44` before `func_801161C8`, and state 3 releases the
object through `func_8001872C`. The dependent-object task,
`func_8011697C`, calls the assembly initializer `func_8011659C`
in state 0, leaves state 1 idle, and releases through
`func_8001891C` in state 3. Both use state 2 to advance to state 3.

## Subtype update dispatch

`func_801161C8` reads the unsigned halfword at object offset `0xBA`
and uses values 0 through 6 to index `jtbl_80115218`.

| Value | Update |
|---|---|
| 0 | Call `func_80115604`. |
| 1 | Call `func_80115B40`. |
| 2 | Call `func_80115CDC`. |
| 3 | Run the contact sequence below. |
| 4 | Return. |
| 5 | Call `func_80116048`. |
| 6 | Call `func_80115E94`. |
| 7 or above | Return. |

Value 3 runs the same contact sequence as `func_801159E0`.
Nonzero contact starts helper `0x33`, sets `D_8009C618` to 2,
and puts the player in state 5. The object waits for the helper
in step 1, then restores the facing and clears its contact and step.

## Matching notes

- `func_80115330` remains in assembly. The best candidate differed in 73 of 114 words.
- `func_801161C8` needs its jump table migrated from the overlay data segment.
- Several stubs split live routines, including the boundaries at `func_80115274`, `func_801155A8`, `func_80115608`, `func_80115C70`, `func_80115D0C`, `func_801160A0` and `func_80116814`.
- In `func_80115E94`, a local pointer preserves the event flag address across the call. An explicit idle case in `func_8011697C` preserves the retail switch dispatch.

## Confirmed assembly fragment groups

| Routine start | Internal split | Evidence |
|---|---|---|
| `func_80115B40` | `func_80115C70` | The continuation updates the object state and returns through the frame set up by the first fragment. |
| `func_80115CDC` | `func_80115D0C` | Branches within the first fragment reach the continuation, which uses the saved object pointer and restores the frame. |
| `func_80116048` | `func_801160A0` | The split interrupts construction of a local position record. The latter fragment contains the shared return. |
| `func_8011659C` | `func_80116814` | The continuation finishes object initialization and restores the first fragment's frame. |
| `func_80115234` | `func_80115274` | The continuation consumes the preceding fragment's state comparison value and restores its frame. |
| `func_801154F8` | `func_801155A8` | The split interrupts object field setup. The second fragment continues with the saved object pointer and returns through the same frame. |
| `func_80115604` | `func_80115608`, `func_801158DC` | The first entry only allocates the frame. The next saves registers into it, and the last completes a pending global store before reaching the return. |
