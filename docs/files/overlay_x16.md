# Overlay `x16`

Area overlay. Its own code is in `src/overlays/x16/x16.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_801161A8` | Return immediately. |
| `func_801161B0` | Set the player mode or adjust the player coordinate by one. |
| `func_80116240` | Set the object's state to 3. |
| `func_8011624C` | Advance, update or release the object. |
| `func_801164CC` | Return immediately. |
| `func_801164D4` | Set the object's state to 3. |
| `func_801164E0` | Initialize, advance or release the object. |
| `func_80116744` | Return immediately. |
| `func_8011674C` | Set the object's state to 3. |
| `func_80116758` | Initialize, advance or release the object. |
| `func_801167F0` | Advance state and clear both substates. |
| `func_80116CE8` | Set the object's state to 3. |
| `func_80117084` | Limit the player value and activate the object's substate when triggered. |
| `func_801170D0` | Check the trigger or run the active substate. |
| `func_80117154` | Load the subtype collision box, model, and animation, then advance the state. |
| `func_801169CC` | Lock the player for the timed event, then restore the player state. |
| `func_80116B00` | Advance the event when the player is in range and a trigger is active. |
| `func_80117B74` | Consume the event flag or respond to the object contact flag. |
| `func_80117CC4` | Initialize the subtype and close the object when its progress flag is set. |
| `func_80117E38` | Initialize, dispatch the event substates, advance, or release the object. |
| `func_80116CF4` | Initialize and dispatch the range-gated event, then release its object. |

All other functions in this file are still `INCLUDE_ASM`.
