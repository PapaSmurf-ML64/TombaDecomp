# Overlay `x18`

Area overlay. Its own code is in `src/overlays/x18/x18.c`; the code shared by all area overlays is compiled from `src/overlays/x00/x00_common.c` ([overlay_common.md](overlay_common.md)).

## Matched functions

| Function | What it does |
|---|---|
| `func_80116728` | Return immediately. |
| `func_80115EA8` | Change the animation and starting frame when the animation index changes. |
| `func_8011629C` | Run the secondary handler while the substate is zero. |
| `func_801162CC` | Load subtype configuration and close the object if its progress flag is unset. |
| `func_80116444` | Dispatch initialization, animation, state advance and removal. |
| `func_80116730` | Set the object's state to 3. |
| `func_8011673C` | Initialize the object, advance its state or release it. |
| `func_80116A9C` | Change the animation using the second table. |
| `func_801169AC` | Initialize the task and set two progress flags, advance its closing state, or free it. |
| `func_80119504` | Initialize subtype collision bounds, animation and layer. |
| `func_80115A40` | Initialize the sprite, then move it horizontally and wrap its position. |
| `func_80118824` | Start the interaction and its helper, wait for the helper to finish, then restore the original facing. |
| `func_80117FD4` | Run the interaction and finish it once the helper or timer completes. |
| `func_80118264` | Run the interaction and choose the ending delay from the progress flag. |

All other functions in this file are still `INCLUDE_ASM`.
