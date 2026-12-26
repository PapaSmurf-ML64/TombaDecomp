# Overlay `dspsub`

Loads at 0x800E7388. Menu/display support overlay (same cursor context
layout as dspsub3, see `D3Ctx`).

The twelve switch tables now travel with their functions. The alignment
padding after the last table belongs to `menu_data`, starting at offset
0x6E8. To refresh an existing split, run `python3 tools/sync_overlay_src.py dspsub`.

## Functions
| func | status | notes |
|---|---|---|
| dspsub_RestorePlayerSettings | matched | Restore indexed or fallback player settings. Proposed name: `dspsub_RestorePlayerSettings`. |
| dspsub_RestoreSavedCounters | matched | Restore the counter pairs and player settings. |
| dspsub_ApplyItemEffect | matched | Apply item effects, including preset changes, travel and healing, and return the menu transition. Proposed name: `dspsub_ApplyItemEffect`. |
| dspsub_DrawMenuEntries | matched | Draw enabled entries in two columns. Proposed name: `dspsub_DrawMenuEntries`. |
| dspsub_DrawDigits | matched | Draw up to eight digits and the translucent sprite parts. Proposed name: `dspsub_DrawDigits`. |
| dspsub_DrawMenuFrames | matched | Draw menu frames according to mode and selected row. Proposed name: `dspsub_DrawMenuFrames`. |
| dspsub_DrawCompletedIcons | matched | Draw icons for entries marked 255 using the item-specific palette. |
| dspsub_DrawEntryPage | matched | Draw an entry page with a green selection highlight. Proposed name: `dspsub_DrawEntryPage`. |
| dspsub_CountEntries | matched | Count full and nonempty entries except index 18 and draw both totals. |
| dspsub_DrawItemIconPage | matched | Draw one page of item icons with selection and item-specific marker flags. Proposed name: `dspsub_DrawItemIconPage`. |
| dspsub_DrawItemNames | matched | Draw item names and counts for flagged items. Proposed name: `dspsub_DrawItemNames`. |
| dspsub_DrawPageNumbers | matched | Draw the current and total page numbers along with fixed icons. Proposed name: `dspsub_DrawPageNumbers`. |
| dspsub_DrawSlotPercent | matched | Draw a slot icon and the hundreds and tens of its completion percentage. Proposed name: `dspsub_DrawSlotPercent`. |
| dspsub_DrawFrameSprites | matched | Draw frame parts as sprites. Palette bit 15 controls transparency. Proposed name: `dspsub_DrawFrameSprites`. |
| dspsub_DrawFrameQuads | matched | Draw frame parts as textured quads. Palette bit 7 controls transparency. Proposed name: `dspsub_DrawFrameQuads`. |
| dspsub_DrawItemIcon | matched | Draw the item icon, optional marker and selection highlight. Proposed name: `dspsub_DrawItemIcon`. |
| dspsub_DrawGlyphStream | matched | Draw the menu glyph stream with optional line breaks. Proposed name: `dspsub_DrawGlyphStream`. |
| dspsub_DrawColumns | matched | Draw up to two menu columns with green tiles behind selected rows. Proposed name: `dspsub_DrawColumns`. |
| dspsub_MenuInit | matched | Load the menu image, install the data tables and reset the cursor context. Proposed name: `dspsub_MenuInit`. |
| dspsub_CursorSwapRow | matched | Move the cursor to the row selected by the current column. |
| dspsub_CursorMove | matched | Move between menu rows and columns and play cursor tones. Proposed name: `dspsub_CursorMove`. |
| dspsub_ListNavigate | matched | Navigate a list using the global count. Proposed name: `dspsub_ListNavigate`. |
| dspsub_ListNavigateLen | matched | Navigate a list using the supplied count. |
| dspsub_ProgressListNavigate | matched | Navigate the progress list in full pages. |
| dspsub_SubmenuUpdate | matched | Start on row six and process submenu selections and exits. Proposed name: `dspsub_SubmenuUpdate`. |
| dspsub_InventoryUpdate | matched | Navigate the item list, cycle its sort order, check use conditions, select destinations and display descriptions. |
| dspsub_ReserveMenuTextList | matched | Reserve a menu text list and resolve its first command. |
| dspsub_ProgressPageUpdate | matched | Navigate progress pages and open a flagged entry's text. |
| dspsub_MapMarkerInit | matched | Initialize the map marker at the adjusted midpoint of the current link and record both message indices. Proposed name: `dspsub_MapMarkerInit`. |
| dspsub_PopulateMapObjects | matched | Create menu objects from the eight placement lists whose corresponding flags are zero. |
| dspsub_MapMoveOrReadDir | matched | Move the menu position with a modifier or return the pressed direction. |
| dspsub_MapViewClamp | matched | Project an object with the GTE, scroll the menu view near screen edges, and clamp view angles. Proposed name: `dspsub_MapViewClamp`. |
| dspsub_MapMode | matched | Map mode: save the view, set up the map objects, then step the marker between linked area points with the pad. Proposed name: `dspsub_MapMode`. |
| dspsub_TextUpdate | matched | Process timed text commands and draw the active menu list. Proposed name: `dspsub_TextUpdate`. |
| dspsub_MenuUpdate | matched | Initialize the menu, repeat held directions and dispatch to the current mode. Proposed name: `dspsub_MenuUpdate`. |
| dspsub_CountUnlockedMapNodes | matched | Scan all 256 entries and return the last qualifying index plus one, with a minimum of 1. |
| dspsub_DrawScreen | matched | Draw the status, item, progress or map screen according to the active mode. Proposed name: `dspsub_DrawScreen`. |
| dspsub_DrawSquare8 | matched | Draw an 8-by-8 textured square centered at the packed position. Proposed name: `dspsub_DrawSquare8`. |
| dspsub_DrawMapRoutes | matched | Project unlocked map nodes and route connectors with the GTE and emit squares and flat quads. |
| dspsub_OpenStageMessage | matched | Select the message for the stage and mode, then open the text window. Proposed name: `dspsub_OpenStageMessage`. |
| dspsub_OpenIndexedMessage | matched | Select the indexed message and open its text window. Proposed name: `dspsub_OpenIndexedMessage`. |

## Drawing the active menu

`dspsub_DrawScreen` draws modes 0 through 3. The item and progress
screens share the page arrows. Both omit the left arrow on the
first page and the right arrow on the last. The map draws its
two messages when the marker flag is set. The first message
function ignores the third argument.

`dspsub_MapMarkerInit` adds 8 to each endpoint's X coordinate and 2 to
each Y coordinate, narrowing each adjusted coordinate to a signed
halfword before averaging. It copies all three position components
to the marker's movement fields.

## Inventory

`dspsub_ApplyItemEffect` shares its item effects with `dspsub3` through
`dspsub_items.h`. Both handlers index preset column two
from a pointer to the first entry in that column. This keeps the
table base first in the address calculation.

`dspsub_InventoryUpdate` shares the sort routine in `dspsub_menu.h`.
The sort counter starts at zero before either ordering path, so
advancing without wrapping skips the second reset. This overlay
also uses rows 4 through 7 to select other menu modes.

## Menu glyphs and selection

`dspsub_MenuUpdate` shares initialization with `dspsub_MenuInit`. It accepts
states 0 and 1 and modes 0 through 3. Other values leave the result
undefined. Holding the same direction repeats after 32 updates and
then every four updates.

`dspsub_DrawGlyphStream` reads five-byte glyph records. A nonzero final byte
offsets the glyph ten pixels up and left without moving the cursor.
Otherwise the cursor advances by the glyph width, and glyphs wider
than ten pixels are drawn two pixels higher. The function submits
the two texture pages around the glyph list.

`dspsub_SubmenuUpdate` starts on row 6. Selecting rows 4 or 5 opens the
corresponding submenu and resets its cursor. Row 6 clears the
menu mode. Row 7 selects mode 3 and returns 2. Rows 8 through 11
return 1, as does the back button.

## Player settings

The first two routines handle the same requests as `func_800E7A74` and
`func_800E7B8C` in `dspsub3`. Each consumes a separate request flag.

- `dspsub_RestorePlayerSettings` uses preset 4 when `g_MouseFormActive` is nonzero and
  `g_PlayerOutfit` is outside 1 through 3. Otherwise it takes the two
  preset fields from independently indexed columns.
- `dspsub_RestoreSavedCounters` restores three pairs of counters, the menu flags
  and the preset selector. It sets bit 6 in the menu flags when
  `g_HungryMonkeyHintFlag` is nonzero or `g_EvAHungryMonkey` equals 255.

## Menu rendering

`dspsub_DrawMenuFrames` selects a position list for modes 0 through 3 or 7.
Both frame renderers keep the remaining part count immediately after
the primitive in scratchpad and reload the part bank for its offset.
In `dspsub_CountEntries`, keeping the tens digit in a signed halfword lets
GCC store the units first. In `dspsub_DrawItemNames`, binding the record pointer
to `s3` prevents GCC from using separate pointers for the sentinel and
the position fields.

## Paged lists

The three list handlers use eight rows per page. Up and down stay
on the same page. Left and right preserve the row when the destination
exists. Each handler returns 1 on directional input, even if movement
is blocked, and 0 otherwise. Only successful moves play sound 8.

`dspsub_ListNavigate` reads the length from `g_InventoryTotal`. On a move to the
previous page it plays the sound before changing the index. The other
two handlers play it after the change. `dspsub_ListNavigateLen` uses the count
passed by its caller. `dspsub_ProgressListNavigate` rounds the result of
`dspsub_CountUnlockedMapNodes` up to a multiple of eight.

## Text window selection

Both openers populate the text window state at `dspsub_textWindowState`. They set X to
`0x10`, copy `D3Ctx.unk10` into the window's `unk4` field, select the font
`dspsub_defaultFont`, and call `dspsub_DrawGlyphStream(5, 0)`.

| Function | Window Y | Stage `0xE` message | Other stages | Mode overrides |
|---|---|---|---|---|
| `dspsub_OpenStageMessage` | `0xB8` | `dspsub_stageMsgByArea[area]` | `dspsub_stageMsgExtra[index]` | `0x26`, `0x27`, and `0x2E` use `dspsub_stageMsgDefault`. Mode `0xC` uses `dspsub_stageMsgModeC`. |
| `dspsub_OpenIndexedMessage` | `0xC8` | `dspsub_indexedMsgByArea[area]` | `dspsub_indexedMsgTable[category][index]` | Mode `0xC` uses `dspsub_mapModePtr[2]`. |

The stage comes from `g_Stage` and the area from `g_Area`.
The mode override runs after the stage-based selection.

## Direction input

`dspsub_MapMoveOrReadDir` complements the controller word at `g_RawPad1Buttons`
to obtain held buttons. If either modifier bit in `0xC00` is held,
it uses the first held direction in the order below and returns −1,
even when it moves the menu.

| Held bit | Coordinate adjustment |
|---|---|
| `0x10` | Add 2 to `dspsub_mapCursorX` |
| `0x40` | Subtract 2 from `dspsub_mapCursorX` |
| `0x80` | Add 2 to `dspsub_mapCursorY` |
| `0x20` | Subtract 2 from `dspsub_mapCursorY` |

Without a modifier, it reads pressed buttons from `sp_PadPressed`.
Bits `0x80`, `0x20`, `0x10`, and `0x40` take precedence in
that order and return 4, 0, 2, and 6 respectively. If none are
pressed, it returns −1.

## Progress scan

`dspsub_CountUnlockedMapNodes` visits all 256 bytes of `dspsub_itemGridSlots`. A value
of `0xFF` skips that entry and the scan continues. Other values
index the flag table at `g_PauseMenuMode`. Each nonzero flag replaces
the saved index with the current position in `dspsub_itemGridSlots`.
The saved index starts at zero, so the return value is 1 both
when no entry qualifies and when only the first entry qualifies.

## Menu text list

`dspsub_ReserveMenuTextList` reserves the first of four lists whose count is −1.
It returns null when all four lists are occupied. On success the routine
sets up the object at `dspsub_menuObj` with a 256 by 48 text window. It
uses the group offset and message number to select an index, then
reloads the bank pointer to resolve the command stream. This follows
the same table layout as `Text_Create` in the main executable.

## Map mode (`dspsub_MapMode`)

State 0 copies the view block at `sp_ViewCam` to `dspsub_savedViewCam` (restored
on every exit), sets up the marker `dspsub_mapMarkerObj`, the area label object
`dspsub_mapBgObj`, the object at `dspsub_mapCursorObj` and the two objects at
`dspsub_mapBorderObjs`, and positions the menu view. States 2 and 4 read the
direction from `dspsub_MapMoveOrReadDir` and start a four-frame move toward a
linked point; states 3 and 5 apply it. Area links are six-byte records
in `dspsub_areaLinks` (two point indices into `dspsub_mapNodeCoords`, two values copied to
the marker, a direction); `dspsub_mapRoutes` lists, per point, four-byte routes
ending in 0xFF.

Matching notes (2026-12-15, W1):

* Read the stage as `g_GameState.unk28` where its load must stay after a
  store through `ctx`. A struct member may alias the context store, so the
  scheduler keeps the load after it; the scalar `g_Stage` does not.
* In the two-object loop, 10 is hoisted into a register but the
  `sp_UiSpriteModels` address is not. Loop invariant motion lowers its threshold
  after each hoist, so the order of the constants in the body decides which
  ones move. The match sets `depth = 10` before the model pointer load and
  stores `unkF` after it. It also counts with a second index `j` that only
  indexes `dspsub_mapBorderAnims`.
* The two-point midpoints in state 4 are written `(a + 8 + b + 8) / 2`.
  The `+ 16` form swaps the operands.
* In the D-pad states, store the marker's B4/B6/B8 fields before the
  BA flag.

