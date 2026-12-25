# Overlay `dspsub3`

Loads at 0x800E7388. Menu/display support overlay (cursor handling over a
context `D3Ctx`: unk12 column, unk16 row, unk48[] table pointers).

## Functions
| func | status | notes |
|---|---|---|
| func_800E9410 | matched | Choose icon palettes and draw completed entries on the current page. |
| func_800E9B64 | matched | Select item icons and mark active items according to the game state. |
| func_800EAEC8 | matched | Render the menu glyph stream and handle optional line breaks. Proposed name: `dspsub3_DrawGlyphStream`. |
| func_800EA9B8 | matched | Draws the icon and optional marker. On row zero the item tests determine the highlight brightness. |
| func_800EB144 | matched | Draw both active columns and highlight each selected row. Proposed name: `dspsub3_DrawColumns`. |
| func_800EB5A0 | matched | Upload the menu image, install eight table pointers and reset the cursor. Proposed name: `dspsub3_MenuInit`. |
| func_800EB674 | matched | cursor row 3 -> 2 |
| func_800EB6A8 | matched | Handle directional input for the current cursor row. Proposed name: `dspsub3_CursorInput`. |
| func_800E7A74 | matched | Apply the pending player preset, using entry 4 as a fallback. |
| func_800E7B8C | matched | Restore saved menu settings and refresh the player preset. Proposed name: `dspsub3_RestoreSettings`. |
| func_800E7CB0 | matched | Apply item effects and return a menu transition. Proposed name: `dspsub3_ApplyItemEffect`. |
| func_800EB7DC | matched | Move through eight-entry pages using the global count. |
| func_800EB964 | matched | Move through eight-entry pages using the supplied count. |
| func_800E8D68 | matched | Draw enabled menu entries in two columns. Proposed name: `dspsub3_DrawMenuEntries`. |
| func_800E8F5C | matched | Draw eight digit slots with leading zeros suppressed and submit translucent sprite parts. Proposed name: `dspsub3_DrawDigits`. |
| func_800E9858 | matched | Draw three-digit totals for values of 255 and nonzero values, excluding index 18. |
| func_800EA180 | matched | Draw current and total page numbers and fixed icons. Proposed name: `dspsub3_DrawPageNumbers`. |
| func_800EA3A0 | matched | Draw the slot icon and the hundreds and tens places of a percentage. Proposed name: `dspsub3_DrawSlotPercent`. |
| func_800EA54C | matched | Draw sprite parts, then submit the texture page for their layer. |
| func_800E9148 | matched | Select the menu frame list and highlight the cursor row. |
| func_800E9600 | matched | Draw eight-entry pages and mark the selected row with a translucent tile. |
| func_800E9F00 | matched | Draw names and optional two-digit counts. |
| func_800EA740 | matched | Build textured quads for the current frame. |
| func_800EBAD4 | matched | Navigate inventory pages, cycle sort order, check item use, select destinations and show messages. Proposed name: `dspsub3_InventoryUpdate`. |
| func_800EC7AC | matched | Reserve a text list and find the initial command. |
| func_800EC96C | matched | Process timed menu text commands and draw the active list. Proposed name: `dspsub3_TextUpdate`. |
| func_800ECED8 | matched | Initialize the menu, apply directional repeat and update its state. Proposed name: `dspsub3_MenuUpdate`. |
| func_800ED0B8 | matched | Draw page numbers, arrows and background frames. |

## Inventory

`func_800E7CB0` shares the item effects in `dspsub_items.h`
with `dspsub`. The two overlays call their own preset functions and
use their own sort tables through `dspsub_menu.h`.

`func_800EBAD4` accepts the additional 0x1000 button bit for
confirmation. Rows 4 through 7 leave the mode unchanged here.
The list and description states play the page sound at different
points in the cursor update.

## Menu display

The main dispatcher `Menu_OverlayUpdate` selects this overlay for mode 7.
It calls `func_800ECED8` first and `func_800ED0B8` on a zero result.
The update initializes the context in state 0 and falls through to
state 1. Holding the same direction for 32 updates starts repeats
at four-update intervals.

`func_800ED0B8` passes the context to `func_800E9148`. Its frame list
selection requires mode 0, 1, 2, 3 or 7. A record with X equal to −2
selects a separate pair of textured frames drawn by `func_800EA740`.
For each part, that routine copies a 40-byte quad from scratchpad
and links it to the requested layer. The low seven palette bits select
whether to use the override or the part's palette.

`func_800E9F00` draws up to eight names. A high flag bit enables
the associated count. It omits the tens digit for values below ten.
`func_800E9600` draws a different eight-entry list with a translucent
green tile behind the selection.

`func_800EC7AC` uses the first available list in `g_TextListHeaders` and
sets up the fixed text object at `D_800FFD88`. It returns a null
pointer when all four lists are in use.

`func_800EC96C` advances the message as its timer runs down. Commands can
move or resize the window, select a palette, clear the page or wait for
input. Normal entries advance the cursor by the cached image width.
Type 0x6000 holds the cursor in place. Type 0x5000 advances the cursor
and processes the next command immediately.

`func_800EA180` walks the records at `D_800FFA6C` until X is −1.
Indices −1 and −2 select the tens and units of the page index plus one.
Indices −3 and −4 do the same for the supplied total. Both numbers omit a
zero tens digit. Other indices select icons from the context's fifth table.

`func_800EA3A0` calculates the percentage from 60 minus the selected
byte of `D_8009C104`. At 100 it draws a leading 1 and shifts the tens
digit eight pixels to the right. The function ends after the tens digit.

## Cursor input

`func_800EB674` moves row 3 to row 2 and reports whether it moved.
`func_800EB6A8` reads the directional bits in `sp_PadPressed` and uses
`D3Ctx.unk16` as the signed row index. For rows 0–3, up takes precedence
over down when both are pressed.

| Starting row | Up | Down |
|---|---|---|
| 0 | Wrap to 8 | Move to 1 |
| 1 | Move to 0 | Move to 2 |
| 2 | Move to 1 | Stay at 2 and return 1 |
| 3 | Move to 2 | Stay at 3 and return 1 |
| 4 or greater | Ignored | Wrap to 0 |

Both down paths that hold the current row return 1 without playing sound.
The movement paths call `Sound_PlayGetChannel(8)` and also return 1. An update
with no applicable directional input returns 0.

## Matching notes
- The eight switch tables belong to six routines, including three in `func_800EBAD4`. The final table ends at overlay offset 0x640. The following padding belongs to the menu data so the first routine remains at 0x800E7A74. Run `python3 tools/sync_overlay_src.py dspsub3` after updating an existing split.
- `if (row < 4) { if (row < 3) return 0; ... }` keeps both range compares;
  `row == 3` or `<4 && >=3` get folded.
- In `func_800EB6A8`, the adjusted-row path jumps to the common successful return after the sound call, preserving the retail branch direction.
- For both page handlers, the final page number is the signed index divided
  by eight, truncated toward zero. Keeping the original index and the
  adjusted value in separate named C registers preserves the quotient
  register through the page comparison.
