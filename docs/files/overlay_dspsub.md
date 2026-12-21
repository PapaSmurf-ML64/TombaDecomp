# Overlay `dspsub`

Loads at 0x800E7388. Menu/display support overlay (same cursor context
layout as dspsub3, see `D3Ctx`).

The twelve switch tables now travel with their functions. The alignment
padding after the last table belongs to `menu_data`, starting at offset
0x6E8. To refresh an existing split, run `python3 tools/sync_overlay_src.py dspsub`.

## Functions
| func | status | notes |
|---|---|---|
| func_800E7B1C | matched | Restore indexed or fallback player settings. Proposed name: `dspsub_RestorePlayerSettings`. |
| func_800E7C34 | matched | Restore the counter pairs and player settings. |
| func_800E7D58 | matched | Apply item effects, including preset changes, travel and healing, and return the menu transition. Proposed name: `dspsub_ApplyItemEffect`. |
| func_800E8E10 | matched | Draw enabled entries in two columns. Proposed name: `dspsub_DrawMenuEntries`. |
| func_800E9004 | matched | Draw up to eight digits and the translucent sprite parts. Proposed name: `dspsub_DrawDigits`. |
| func_800E91F0 | matched | Draw menu frames according to mode and selected row. Proposed name: `dspsub_DrawMenuFrames`. |
| func_800E94B8 | matched | Draw icons for entries marked 255 using the item-specific palette. |
| func_800E96A8 | matched | Draw an entry page with a green selection highlight. Proposed name: `dspsub_DrawEntryPage`. |
| func_800E9900 | matched | Count full and nonempty entries except index 18 and draw both totals. |
| func_800E9C0C | matched | Draw one page of item icons with selection and item-specific marker flags. Proposed name: `dspsub_DrawItemIconPage`. |
| func_800E9FA8 | matched | Draw item names and counts for flagged items. Proposed name: `dspsub_DrawItemNames`. |
| func_800EA228 | matched | Draw the current and total page numbers along with fixed icons. Proposed name: `dspsub_DrawPageNumbers`. |
| func_800EA448 | matched | Draw a slot icon and the hundreds and tens of its completion percentage. Proposed name: `dspsub_DrawSlotPercent`. |
| func_800EA5F4 | matched | Draw frame parts as sprites. Palette bit 15 controls transparency. Proposed name: `dspsub_DrawFrameSprites`. |
| func_800EA7E8 | matched | Draw frame parts as textured quads. Palette bit 7 controls transparency. Proposed name: `dspsub_DrawFrameQuads`. |
| func_800EAA60 | matched | Draw the item icon, optional marker and selection highlight. Proposed name: `dspsub_DrawItemIcon`. |
| func_800EAF70 | matched | Draw the menu glyph stream with optional line breaks. Proposed name: `dspsub_DrawGlyphStream`. |
| func_800EB1EC | matched | Draw up to two menu columns with green tiles behind selected rows. Proposed name: `dspsub_DrawColumns`. |
| func_800EB648 | matched | Load the menu image, install the data tables and reset the cursor context. Proposed name: `dspsub_MenuInit`. |
| func_800EB72C | matched | Move the cursor to the row selected by the current column. |
| func_800EB7BC | matched | Move between menu rows and columns and play cursor tones. Proposed name: `dspsub_CursorMove`. |
| func_800EBCE0 | matched | Navigate a list using the global count. Proposed name: `dspsub_ListNavigate`. |
| func_800EBE68 | matched | Navigate a list using the supplied count. |
| func_800EBFC8 | matched | Navigate the progress list in full pages. |
| func_800EC148 | matched | Start on row six and process submenu selections and exits. Proposed name: `dspsub_SubmenuUpdate`. |
| func_800EC284 | matched | Navigate the item list, cycle its sort order, check use conditions, select destinations and display descriptions. |
| func_800ECF9C | matched | Reserve a menu text list and resolve its first command. |
| func_800ED160 | matched | Navigate progress pages and open a flagged entry's text. |
| func_800ED494 | matched | Initialize the map marker at the adjusted midpoint of the current link and record both message indices. Proposed name: `dspsub_MapMarkerInit`. |
| func_800ED698 | matched | Create menu objects from the eight placement lists whose corresponding flags are zero. |
| func_800ED7CC | matched | Move the menu position with a modifier or return the pressed direction. |
| func_800ED8D0 | matched | Project an object with the GTE, scroll the menu view near screen edges, and clamp view angles. Proposed name: `dspsub_MapViewClamp`. |
| func_800EDAC4 | matched | Map mode: save the view, set up the map objects, then step the marker between linked area points with the pad. Proposed name: `dspsub_MapMode`. |
| func_800EE650 | matched | Process timed text commands and draw the active menu list. Proposed name: `dspsub_TextUpdate`. |
| func_800EEBBC | matched | Initialize the menu, repeat held directions and dispatch to the current mode. Proposed name: `dspsub_MenuUpdate`. |
| func_800EEE28 | matched | Scan all 256 entries and return the last qualifying index plus one, with a minimum of 1. |
| func_800EEE84 | matched | Draw the status, item, progress or map screen according to the active mode. Proposed name: `dspsub_DrawScreen`. |
| func_800EFA10 | matched | Draw an 8-by-8 textured square centered at the packed position. Proposed name: `dspsub_DrawSquare8`. |
| func_800EFB3C | matched | Project unlocked map nodes and route connectors with the GTE and emit squares and flat quads. |
| func_800EFEEC | matched | Select the message for the stage and mode, then open the text window. Proposed name: `dspsub_OpenStageMessage`. |
| func_800EFFF8 | matched | Select the indexed message and open its text window. Proposed name: `dspsub_OpenIndexedMessage`. |

## Drawing the active menu

`func_800EEE84` draws modes 0 through 3. The item and progress
screens share the page arrows. Both omit the left arrow on the
first page and the right arrow on the last. The map draws its
two messages when the marker flag is set. The first message
function ignores the third argument.

`func_800ED494` adds 8 to each endpoint's X coordinate and 2 to
each Y coordinate, narrowing each adjusted coordinate to a signed
halfword before averaging. It copies all three position components
to the marker's movement fields.

## Inventory

`func_800E7D58` shares its item effects with `dspsub3` through
`agentM2_dspsub_items.h`. Both handlers index preset column two
from a pointer to the first entry in that column. This keeps the
table base first in the address calculation.

`func_800EC284` shares the sort routine in `agentM2_dspsub_menu.h`.
The sort counter starts at zero before either ordering path, so
advancing without wrapping skips the second reset. This overlay
also uses rows 4 through 7 to select other menu modes.

## Menu glyphs and selection

`func_800EEBBC` shares initialization with `func_800EB648`. It accepts
states 0 and 1 and modes 0 through 3. Other values leave the result
undefined. Holding the same direction repeats after 32 updates and
then every four updates.

`func_800EAF70` reads five-byte glyph records. A nonzero final byte
offsets the glyph ten pixels up and left without moving the cursor.
Otherwise the cursor advances by the glyph width, and glyphs wider
than ten pixels are drawn two pixels higher. The function submits
the two texture pages around the glyph list.

`func_800EC148` starts on row 6. Selecting rows 4 or 5 opens the
corresponding submenu and resets its cursor. Row 6 clears the
menu mode. Row 7 selects mode 3 and returns 2. Rows 8 through 11
return 1, as does the back button.

## Player settings

The first two routines handle the same requests as `func_800E7A74` and
`func_800E7B8C` in `dspsub3`. Each consumes a separate request flag.

- `func_800E7B1C` uses preset 4 when `D_8009C26E` is nonzero and
  `D_8009BCF8` is outside 1 through 3. Otherwise it takes the two
  preset fields from independently indexed columns.
- `func_800E7C34` restores three pairs of counters, the menu flags
  and the preset selector. It sets bit 6 in the menu flags when
  `D_8009C3FE` is nonzero or `D_8009C1B2` equals 255.

## Menu rendering

`func_800E91F0` selects a position list for modes 0 through 3 or 7.
Both frame renderers keep the remaining part count immediately after
the primitive in scratchpad and reload the part bank for its offset.
In `func_800E9900`, keeping the tens digit in a signed halfword lets
GCC store the units first. In `func_800E9FA8`, binding the record pointer
to `s3` prevents GCC from using separate pointers for the sentinel and
the position fields.

## Paged lists

The three list handlers use eight rows per page. Up and down stay
on the same page. Left and right preserve the row when the destination
exists. Each handler returns 1 on directional input, even if movement
is blocked, and 0 otherwise. Only successful moves play sound 8.

`func_800EBCE0` reads the length from `D_8009C60C`. On a move to the
previous page it plays the sound before changing the index. The other
two handlers play it after the change. `func_800EBE68` uses the count
passed by its caller. `func_800EBFC8` rounds the result of
`func_800EEE28` up to a multiple of eight.

## Text window selection

Both openers populate the text window state at `D_801102F4`. They set X to
`0x10`, copy `D3Ctx.unk10` into the window's `unk4` field, select the font
`D_800FEE44`, and call `func_800EAF70(5, 0)`.

| Function | Window Y | Stage `0xE` message | Other stages | Mode overrides |
|---|---|---|---|---|
| `func_800EFEEC` | `0xB8` | `D_80107F08[area]` | `D_80107F28[index]` | `0x26`, `0x27`, and `0x2E` use `D_80107D8C`. Mode `0xC` uses `D_80107DA0`. |
| `func_800EFFF8` | `0xC8` | `D_80108124[area]` | `D_801082D8[category][index]` | Mode `0xC` uses `D_801082E0[2]`. |

The stage comes from `D_8009BCC8` and the area from `D_8009BCCA`.
The mode override runs after the stage-based selection.

## Direction input

`func_800ED7CC` complements the controller word at `D_8009EB5A`
to obtain held buttons. If either modifier bit in `0xC00` is held,
it uses the first held direction in the order below and returns −1,
even when it moves the menu.

| Held bit | Coordinate adjustment |
|---|---|
| `0x10` | Add 2 to `D_801102C8` |
| `0x40` | Subtract 2 from `D_801102C8` |
| `0x80` | Add 2 to `D_801102D0` |
| `0x20` | Subtract 2 from `D_801102D0` |

Without a modifier, it reads pressed buttons from `D_1F8001FC`.
Bits `0x80`, `0x20`, `0x10`, and `0x40` take precedence in
that order and return 4, 0, 2, and 6 respectively. If none are
pressed, it returns −1.

## Progress scan

`func_800EEE28` visits all 256 bytes of `D_801074A8`. A value
of `0xFF` skips that entry and the scan continues. Other values
index the flag table at `D_8009C10B`. Each nonzero flag replaces
the saved index with the current position in `D_801074A8`.
The saved index starts at zero, so the return value is 1 both
when no entry qualifies and when only the first entry qualifies.

## Menu text list

`func_800ECF9C` reserves the first of four lists whose count is −1.
It returns null when all four lists are occupied. On success the routine
sets up the object at `D_801093D0` with a 256 by 48 text window. It
uses the group offset and message number to select an index, then
reloads the bank pointer to resolve the command stream. This follows
the same table layout as `func_80030800` in the main executable.

## Map mode (`func_800EDAC4`)

State 0 copies the view block at `D_1F8000C0` to `D_80109398` (restored
on every exit), sets up the marker `D_801094A4`, the area label object
`D_8010964C`, the object at `D_80109578` and the two objects at
`D_80110120`, and positions the menu view. States 2 and 4 read the
direction from `func_800ED7CC` and start a four-frame move toward a
linked point; states 3 and 5 apply it. Area links are six-byte records
in `D_800FCB80` (two point indices into `D_800FC4E4`, two values copied to
the marker, a direction); `D_800FCF1C` lists, per point, four-byte routes
ending in 0xFF.

Matching notes (2026-12-15, W1):

* Read the stage as `D_8009BCA0.unk28` where its load must stay after a
  store through `ctx`. A struct member may alias the context store, so the
  scheduler keeps the load after it; the scalar `D_8009BCC8` does not.
* In the two-object loop, 10 is hoisted into a register but the
  `D_1F8002EC` address is not. Loop invariant motion lowers its threshold
  after each hoist, so the order of the constants in the body decides which
  ones move. The match sets `depth = 10` before the model pointer load and
  stores `unkF` after it. It also counts with a second index `j` that only
  indexes `D_800FDD88`.
* The two-point midpoints in state 4 are written `(a + 8 + b + 8) / 2`.
  The `+ 16` form swaps the operands.
* In the D-pad states, store the marker's B4/B6/B8 fields before the
  BA flag.

