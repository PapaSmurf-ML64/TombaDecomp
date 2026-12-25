# Overlay `dspsub3`

Loads at 0x800E7388. Menu/display support overlay (cursor handling over a
context `D3Ctx`: unk12 column, unk16 row, unk48[] table pointers).

## Functions
| func | status | notes |
|---|---|---|
| dspsub3_DrawCompletedIcons | matched | Choose icon palettes and draw completed entries on the current page. |
| dspsub3_DrawItemIconPage | matched | Select item icons and mark active items according to the game state. |
| dspsub3_DrawGlyphStream | matched | Render the menu glyph stream and handle optional line breaks. Proposed name: `dspsub3_DrawGlyphStream`. |
| dspsub3_DrawItemIcon | matched | Draws the icon and optional marker. On row zero the item tests determine the highlight brightness. |
| dspsub3_DrawColumns | matched | Draw both active columns and highlight each selected row. Proposed name: `dspsub3_DrawColumns`. |
| dspsub3_MenuInit | matched | Upload the menu image, install eight table pointers and reset the cursor. Proposed name: `dspsub3_MenuInit`. |
| dspsub3_CursorUpFromBottom | matched | cursor row 3 -> 2 |
| dspsub3_CursorInput | matched | Handle directional input for the current cursor row. Proposed name: `dspsub3_CursorInput`. |
| dspsub3_ApplyPlayerPreset | matched | Apply the pending player preset, using entry 4 as a fallback. |
| dspsub3_RestoreSettings | matched | Restore saved menu settings and refresh the player preset. Proposed name: `dspsub3_RestoreSettings`. |
| dspsub3_ApplyItemEffect | matched | Apply item effects and return a menu transition. Proposed name: `dspsub3_ApplyItemEffect`. |
| dspsub3_GlobalListNavigate | matched | Move through eight-entry pages using the global count. |
| dspsub3_PagedListNavigate | matched | Move through eight-entry pages using the supplied count. |
| dspsub3_DrawMenuEntries | matched | Draw enabled menu entries in two columns. Proposed name: `dspsub3_DrawMenuEntries`. |
| dspsub3_DrawDigits | matched | Draw eight digit slots with leading zeros suppressed and submit translucent sprite parts. Proposed name: `dspsub3_DrawDigits`. |
| dspsub3_CountEntries | matched | Draw three-digit totals for values of 255 and nonzero values, excluding index 18. |
| dspsub3_DrawPageNumbers | matched | Draw current and total page numbers and fixed icons. Proposed name: `dspsub3_DrawPageNumbers`. |
| dspsub3_DrawSlotPercent | matched | Draw the slot icon and the hundreds and tens places of a percentage. Proposed name: `dspsub3_DrawSlotPercent`. |
| dspsub3_DrawFrameSprites | matched | Draw sprite parts, then submit the texture page for their layer. |
| dspsub3_DrawMenuFrames | matched | Select the menu frame list and highlight the cursor row. |
| dspsub3_DrawEntryPage | matched | Draw eight-entry pages and mark the selected row with a translucent tile. |
| dspsub3_DrawItemNames | matched | Draw names and optional two-digit counts. |
| dspsub3_DrawFrameQuads | matched | Build textured quads for the current frame. |
| dspsub3_InventoryUpdate | matched | Navigate inventory pages, cycle sort order, check item use, select destinations and show messages. Proposed name: `dspsub3_InventoryUpdate`. |
| dspsub3_ReserveMenuTextList | matched | Reserve a text list and find the initial command. |
| dspsub3_TextUpdate | matched | Process timed menu text commands and draw the active list. Proposed name: `dspsub3_TextUpdate`. |
| dspsub3_MenuUpdate | matched | Initialize the menu, apply directional repeat and update its state. Proposed name: `dspsub3_MenuUpdate`. |
| dspsub3_DrawScreen | matched | Draw page numbers, arrows and background frames. |

## Inventory

`dspsub3_ApplyItemEffect` shares the item effects in `dspsub_items.h`
with `dspsub`. The two overlays call their own preset functions and
use their own sort tables through `dspsub_menu.h`.

`dspsub3_InventoryUpdate` accepts the additional 0x1000 button bit for
confirmation. Rows 4 through 7 leave the mode unchanged here.
The list and description states play the page sound at different
points in the cursor update.

## Menu display

The main dispatcher `Menu_OverlayUpdate` selects this overlay for mode 7.
It calls `dspsub3_MenuUpdate` first and `dspsub3_DrawScreen` on a zero result.
The update initializes the context in state 0 and falls through to
state 1. Holding the same direction for 32 updates starts repeats
at four-update intervals.

`dspsub3_DrawScreen` passes the context to `dspsub3_DrawMenuFrames`. Its frame list
selection requires mode 0, 1, 2, 3 or 7. A record with X equal to −2
selects a separate pair of textured frames drawn by `dspsub3_DrawFrameQuads`.
For each part, that routine copies a 40-byte quad from scratchpad
and links it to the requested layer. The low seven palette bits select
whether to use the override or the part's palette.

`dspsub3_DrawItemNames` draws up to eight names. A high flag bit enables
the associated count. It omits the tens digit for values below ten.
`dspsub3_DrawEntryPage` draws a different eight-entry list with a translucent
green tile behind the selection.

`dspsub3_ReserveMenuTextList` uses the first available list in `g_TextListHeaders` and
sets up the fixed text object at `dspsub3_textObjState`. It returns a null
pointer when all four lists are in use.

`dspsub3_TextUpdate` advances the message as its timer runs down. Commands can
move or resize the window, select a palette, clear the page or wait for
input. Normal entries advance the cursor by the cached image width.
Type 0x6000 holds the cursor in place. Type 0x5000 advances the cursor
and processes the next command immediately.

`dspsub3_DrawPageNumbers` walks the records at `dspsub3_pageIconList` until X is −1.
Indices −1 and −2 select the tens and units of the page index plus one.
Indices −3 and −4 do the same for the supplied total. Both numbers omit a
zero tens digit. Other indices select icons from the context's fifth table.

`dspsub3_DrawSlotPercent` calculates the percentage from 60 minus the selected
byte of `g_GemExp`. At 100 it draws a leading 1 and shifts the tens
digit eight pixels to the right. The function ends after the tens digit.

## Cursor input

`dspsub3_CursorUpFromBottom` moves row 3 to row 2 and reports whether it moved.
`dspsub3_CursorInput` reads the directional bits in `sp_PadPressed` and uses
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
- The eight switch tables belong to six routines, including three in `dspsub3_InventoryUpdate`. The final table ends at overlay offset 0x640. The following padding belongs to the menu data so the first routine remains at 0x800E7A74. Run `python3 tools/sync_overlay_src.py dspsub3` after updating an existing split.
- `if (row < 4) { if (row < 3) return 0; ... }` keeps both range compares;
  `row == 3` or `<4 && >=3` get folded.
- In `dspsub3_CursorInput`, the adjusted-row path jumps to the common successful return after the sound call, preserving the retail branch direction.
- For both page handlers, the final page number is the signed index divided
  by eight, truncated toward zero. Keeping the original index and the
  adjusted value in separate named C registers preserves the quotient
  register through the page comparison.
