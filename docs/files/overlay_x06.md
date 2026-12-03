# Overlay `x06`

Area overlay. Its own code is in `src/overlays/x06/x06.c`. The area overlays also compile [shared area code](overlay_common.md).

| Function | What it does | Status |
|---|---|---|
| `func_8011590C` | Update the NPC and select dialogue by area and player position. | matched |
| `func_80115AB4` | Dispatch the object update by area. | matched |
| `func_801179BC` | Select the motion offset and apply falling or oscillating motion. | matched |
| `func_8011A238` | Initialize the task, advance its animation, or release it. | matched |
| `func_8011A2D4` | Resolve a model offset. The best candidate differed in 5 of 12 words. | asm |
| `func_8011AD80` | Initialize, animate, dispatch, or release the item according to its state. | matched |
| `func_8011AE68` | Allocate and submit an eight-pixel sprite using the selected palette. | matched |
| `func_8011AF40` | Reset event counters and arm the update. | matched |
| `func_8011AF78` | Reset the countdown while paused and draw when the event is ready. | matched |
| `func_8011D6A8` | Classify the current value against three thresholds. | matched |
| `func_8011D858` | Run both player update routines. | matched |
| `func_8011D6F8` | Trigger the contact reaction and decrement the linked task counter. | matched |

All other functions remain in assembly.
