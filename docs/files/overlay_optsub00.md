# Overlay `optsub00` (options screen)

Loads at 0x800E7388 (id word 0x34). Options menu pages: sprite lists drawn
with optsub00_SubmitTransSprite, text via optsub00_DrawGlyphs, title bounce animation.

## Structures
- Sprite lists: arrays of 16-byte entries (`s16` x first), terminated by
  x == -1 (optsub00_cursorCoords, optsub00_sharedPageSprites, per-page table optsub00_page1SpriteLists[]).
- `OptText` (local in optsub00.c): draw request {x, y, kind, pad, data,
  font, extra} passed to optsub00_DrawGlyphs(t, 0, 1, mode).
- Title bounce state: optsub00_titleBounce..optsub00_titleBouncePhase (s16 every 4 bytes; 0x370 =
  current offset, 0x378 = amplitude, 0x37C = phase).
- Task context `STask` (*0x1F8001D4) step at +0x4E, exit flag +0x4C; pad
  buttons sp_PadPressed (0x2000 back, 0x4000 select).

## Functions
| func | status | notes |
|---|---|---|
| optsub00_DrawSpriteListAtOffset | matched | Draw positioned sprites at ordering-table entry 1. |
| optsub00_MainMenu | matched | Handle the main menu, skip the unavailable row and redraw the selected step. Proposed name: `optsub00_MainMenu`. |
| optsub00_SoundPageTask | matched | page 1 task |
| optsub00_ScreenPosTask | matched | Screen-position task. |
| optsub00_InstallHandlers | matched | install handler table. Proposed name: `optsub00_InstallHandlers`. |
| optsub00_DrawFixedSprites | matched | |
| optsub00_ResetTitleBounce | matched | reset title bounce. Proposed name: `optsub00_ResetTitleBounce`. |
| optsub00_DrawTitle | matched | title bounce + draw. Proposed name: `optsub00_DrawTitle`. |
| optsub00_RedrawPage0/7EFC/7F40 | matched | redraw pages 0/1/2. Proposed name for page 0: `optsub00_RedrawPage0`. |
| optsub00_SubmitTransSprite | matched | Submit a sprite and draw mode. |
| optsub00_DrawRowHighlight | matched | Draw the current row highlight. Proposed name: `optsub00_DrawRowHighlight`. |
| optsub00_DrawPage1Highlight | matched | Draw the page 1 highlight. |
| optsub00_DrawOptionRows | matched | Draw the option rows and values. Proposed name: `optsub00_DrawOptionRows`. |
| optsub00_DrawPage1 | matched | draw page 1 |
| optsub00_DrawScreenPosControls | matched | Draw the position controls and offsets. |
| optsub00_DrawSharedSprites | matched | Draw the shared sprite list. |
| optsub00_DrawTextKind6/8908/8964/89CC | matched | text helpers |
| optsub00_DrawSignedOffset | matched | Draw a signed offset. Proposed name: `optsub00_DrawSignedOffset`. |
| optsub00_DrawGlyphs | matched | Place glyph sprites and their draw mode on the requested layer. Proposed name: `optsub00_DrawGlyphs`. |
| optsub00_DrawPalettePreview | matched | Scan the palette preview and draw labels. |
| optsub00_DrawPaletteQuad | matched | Draw a palette preview quad. Proposed name: `optsub00_DrawPaletteQuad`. |

## Page 1 input and title update

`optsub00_SoundPageTask` advances task step 0 to 1. In step 1, back takes
precedence over select when both are pressed. Back resets the step
and sets the task exit flag. Select advances `g_ControlScheme` through
0–5, wraps to 0, and calls `Camera_CopyStageParamsToScratch` to copy the selected
parameters into scratchpad. Every call redraws page 1 and returns 0,
including the call that sets the exit flag.

`optsub00_ResetTitleBounce` resets the title amplitude to `0x1000` and phase to
`0x40`. On an unpaused update, `optsub00_DrawTitle` calculates the
absolute vertical offset, advances the phase by 2, and subtracts
`0x20` from a positive amplitude. On paused updates it reuses the
last offset. Both paths draw the offset title layer and the fixed
layer.

## Matching notes
- In `optsub00_DrawSpriteListAtOffset`, a single-pass `do` block around the sprite code
  assignment keeps GCC from delaying the constant load until after the
  packet length store. The compiler then assigns both constants to the
  expected registers without fixed register declarations.
- In `optsub00_DrawPaletteQuad`, multiplying the coordinate by the glyph width
  in that order and writing each top vertex's X and Y together
  reproduces the register allocation and store order.
- In `optsub00_DrawPalettePreview`, initialize the signed halfword coordinate from
  the word argument after initializing the index. This reproduces
  the order of the prologue while keeping the coordinate signed.
- GetTPage results passed to a s16 parameter: keep the result in an `s32`
  and cast at each call (`(s16)tpage`) -- gives the per-loop `sll 16`.
- Sprite loops: `s16 *q = p; p += 8; f(q, ...)` reproduces the
  increment-before-call order.
- An implicit-int callee with a s16 parameter still needs `(s16)` on a
  negated argument.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `optsub00_Nop` | Return immediately. |
| `optsub00_RedrawPage1` | Probably redraws option page 1. Proposed name: `optsub00_RedrawPage1`. |
| `optsub00_RedrawPage2` | Probably redraws option page 2. Proposed name: `optsub00_RedrawPage2`. |
| `optsub00_DrawTextKind9` | Draws text entry `idx` (kind 9). |
| `optsub00_DrawTextKind2` | Draws text entry `idx` (kind 2) with extra data optsub00_textExtraSmall. |
| `optsub00_DrawTextKind9Mode` | Draws text entry `idx` (kind 9) with caller-chosen mode. |

## Page 1 drawing primitives

`optsub00_DrawPage1Highlight` copies a semi-transparent green tile to the current
primitive allocation pointer at `sp_NextPrim`. The tile is 56 by 24
at (96, 60). It links the tile to ordering-table entry 6 using
the low 24 bits of each link word, preserves the high byte, and
advances the primitive pointer by 16 bytes.

`optsub00_DrawPage1` draws the selected page's sprite list first,
then the shared list at `optsub00_sharedPageSprites`. Both lists use the same
texture page and terminate when the first halfword of an entry
is −1. The routine draws text entries `0x14`, `0x16`, and
`0x17` after both lists.

## Page 2 display position

`optsub00_ScreenPosTask` saves the current display offsets in
`optsub00_savedScreenOffsetX` and `optsub00_savedScreenOffsetY` at task step 0, clears the
repeat state, and advances to step 1. In step 1 it derives the
repeat mask from the inverted pad halfword at `g_RawPad1Buttons`.
A change to the directional bits reloads a 16-tick countdown.
When an unchanged mask counts down to zero, the routine adds
those bits to the pressed-button halfword and reloads six ticks.

Pressed directions take precedence in the order up, down, left,
right, even if the selected direction has reached its limit.
Successful moves change the corresponding offset by one and
call `Sound_PlayGetChannel(8)`. The permitted travel is −8 through 8
for X and 0 through 16 for Y. With no pressed direction,
select keeps the offsets and exits. Back restores both saved
offsets and exits. Select takes precedence if both are pressed.
Either exit clears task step `0x4E` and sets halfword `0x4C` to 1.

Step 1 writes the resulting position and size (256 × 224) to
both display rectangles before calling `Sound_Update`. Every
step redraws page 2 with `optsub00_RedrawPage2` and returns zero.
Only step 1 sets the direction passed to the redraw. It uses
the held buttons in `g_PadHeld[0]` before processing repeats.
On other steps the original passes through an incoming saved
register, so the highlight is unspecified.

### Page 2 drawing

`optsub00_DrawScreenPosControls` draws the sprite list at `optsub00_screenPosSprites` with
the texture page from `GetTPage(0, 0, 512, 0)`. It advances by
16 bytes per entry and stops when the first halfword is −1.

The routine then draws labels `0x1D`, `0x1E`, `0x1F`, and
`0x20` using mode 3 when its selector equals 3, 4, 1, and 2
respectively. The other labels use mode 0. It draws numeric
values at (256, 80) and (256, 112), passing the signed X offset
and the signed Y offset minus 8 to `optsub00_DrawSignedOffset`.

`optsub00_DrawSignedOffset` reserves the supplied X position for the sign.
It draws the positive entry at `optsub00_plusSignGlyph` or the negative
entry at `optsub00_minusSignGlyph`, leaving that position blank for zero.
Digits start eight pixels to the right. If the magnitude is
at least 10, the routine draws the quotient by ten, advances
X another eight pixels, and draws the remainder. Otherwise it
draws only the units digit. Both digits use the table at
`optsub00_digitGlyphs` and the original Y position.

### Shared sprite primitive helper

`optsub00_SubmitTransSprite` consumes a 16-byte entry with X, Y, U, V,
width, height, CLUT X, and CLUT Y in successive halfwords.
It keeps the low bytes of U and V and passes the signed CLUT
coordinates to `GetClut`. The sprite uses RGB values of 128.

The helper allocates a 20-byte sprite followed by a 12-byte
draw-mode packet, using the supplied texture page. Both are
inserted at ordering-table entry `4 + (third_argument & 0xFF)`.
The draw-mode packet is inserted last, so it precedes the
sprite when the ordering table is traversed. The packet links
use the low 24 address bits and preserve the upper tag byte.

### Highlight tile selection

`optsub00_DrawRowHighlight` draws a translucent green tile. It takes the
rectangle's X, Y, width, and height from four consecutive
halfwords in `optsub00_tileRects[index]`. When the index is at least
4 and `optsub00_analogAvailable` is zero, it instead uses rectangle
`index - 4` in the table at `optsub00_screenTileRects`.

The routine inserts the tile at ordering-table entry 6,
preserving the high byte of both link words, and advances
the primitive cursor by 16 bytes.

### Positioned sprite lists

`optsub00_DrawSpriteListAtOffset` walks 16-byte sprite records until the first
halfword is −1. It adds the second and third arguments to each
record's X and Y. The record supplies U and V as adjacent bytes,
width and height at offsets 6 and 8, texture page at offset 10,
and signed CLUT coordinates at offsets 12 and 14.

Each record consumes 32 bytes of primitive space. It inserts
a 20-byte sprite and then a 12-byte draw-mode packet into
ordering-table entry 1, so the draw mode is traversed first.
The fourth argument supplies the draw-to-display flag.
`optsub00_DrawFixedSprites` draws the list at `optsub00_bgSprites` with zero
coordinate offsets and the flag set.

### Separate sprite list at ordering-table entry 8

`optsub00_DrawSharedSprites` obtains a texture page with
`GetTPage(1, 0, 384, 0)` and walks the 16-byte sprite records
at `optsub00_cursorCoords` until a record begins with signed halfword −1.
It passes each record and the same texture page to
`optsub00_SubmitTransSprite` with third argument 4. This places both packets
for each sprite at ordering-table entry 8.

### Main options menu drawing

`optsub00_DrawOptionRows` draws the sprite list at `optsub00_optionRowSprites` using
`GetTPage(0, 0, 512, 0)`. The list uses 16-byte records
terminated by an X halfword of −1. Text entries 1 and 2
label the rows at Y 44 and 68. Their right-hand values use
the first argument plus 6 and the second argument plus 9
as text indices.

When `optsub00_analogAvailable` is nonzero, the function draws entry 3 at
Y 92 with value `g_RumbleEnabled + 11`, then entries 4 and 5
at Y 116 and 140. When it is zero, the third row is omitted
and entries 4 and 5 move up to Y 92 and 116.

### Main options task entry and redraw

`optsub00_MainMenu` reads the task step at `0x4E` and dispatches
steps 0–5 through `jtbl_800E738C`. Step 0 polls
`func_80068AA8(0)`. On result 2 or 6, it calls
`func_80068C60(0, -1, 0)`, stores the low byte at
`g_DualShockPads + 0xA`, and sets `optsub00_analogAvailable` according to
whether that byte is nonzero. It then advances the task step.

The common tail calls `Sound_Update`, rereads the task step,
and redraws through `optsub00_RedrawPage0(step)` when the step is
nonzero. That tail returns zero and also handles steps 6 and
above. The input branch shared by several menu steps calls
`Sound_KeyOnNote(10, 10)` and returns 1 before the redraw tail.

### Main options input priority

Steps 1–5 of `optsub00_MainMenu` test pressed inputs in the order
shown below. The input halfword is at `0x1F8001FC`. In every
row, bit `0x2000` invokes the early return described above.

| Step | Bit priority | Navigation or selection |
|---|---|---|
| 1 | `0x40`, `0x2000`, `0x4000` | `0x40` advances to step 2. `0x4000` cycles `g_TextSpeed` through 0–2. |
| 2 | `0x10`, `0x40`, `0x2000`, `0x4000` | `0x10` goes to step 1. `0x40` goes to step 3 if `optsub00_analogAvailable` is nonzero or step 4 otherwise. `0x4000` cycles `g_SoundMode` between 0 and 1 and applies stereo for 0 or mono for 1. |
| 3 | `0x10`, `0x40`, `0x2000`, `0x4000` | `0x10` goes to step 2 and `0x40` goes to step 4. `0x4000` toggles bit 0 of `g_RumbleEnabled`. |
| 4 | `0x10`, `0x40`, `0x2000`, `0x4000` | `0x10` returns to step 3 if the extra row is enabled or step 2 otherwise. `0x40` advances to step 5. `0x4000` clears the step and sets task halfword `0x4C` to 3. |
| 5 | `0x10`, `0x2000`, `0x4000` | `0x10` goes to step 4. `0x4000` clears the step and sets task halfword `0x4C` to 2. |

### Text glyph placement

`optsub00_DrawGlyphs` reads the initial X and Y from its descriptor,
the command pointer at offset 8, and the glyph table pointer
at offset 12. It reads halfword commands until −1. Command −6
skips the next three halfwords. Command −3 resets X to its initial
value and adds 8 to Y when the third argument is nonzero. Commands
−7 and −5 advance the scan without drawing.

The glyph table uses five-byte records. Glyph 0 advances X by
the record's width without emitting a sprite. For other glyphs,
a zero fifth byte draws at the current cursor and advances X by
the width. A nonzero fifth byte draws at (X − 10, Y − 10) and
preserves the cursor.

The fourth argument selects each rendered glyph's CLUT.
Modes 0, 2, and 3 write `0x7808`, `0x7C15`, and `0x7855`
respectively. Mode 1 reads a palette byte through the pointer
at descriptor offset 16 and advances that pointer by one.
It encodes the byte as `((byte + 480) << 6) | 0x15`.
Spacing and skipped commands do not consume palette bytes.

Each glyph sprite uses 20 bytes of primitive space and links
into the ordering-table entry given by the second argument.
At the terminator the routine inserts a 12-byte draw-mode
packet into the same entry using the texture page at descriptor
offset 4. The final insertion puts the draw mode ahead of
the glyph sprites, and it runs even for an empty stream.

### Palette preview scan

`optsub00_DrawPalettePreview` walks signed halfwords at `optsub00_previewGlyphs`
until −3. It advances the first argument's running coordinate
by four per entry. Every nonzero entry consumes one palette
byte through the pointer stored at `D_800E9CFC` and calls
`optsub00_DrawPaletteQuad`. Zero entries consume no palette byte.

When the low byte of the running coordinate plus 32 is below
64, the preview uses a separate index, started at zero the
first time that condition is met. In that range it passes
the index and −1 as the middle arguments to the drawing helper.
Outside the range it passes the signed running coordinate and 4.
Once started, the index advances on each entry, including zeros.

After the scan, `optsub00_DrawPalettePreview` draws text only when the current
task's halfword at `0x4C` is zero. The second argument selects
which command streams to draw. The labels share Y 166, texture
page 6, and the glyph table at `optsub00_fontLarge`. The renderer uses
per-glyph palette mode 1.

| Mode | Labels in draw order |
|---|---|
| 0 | At X 204, use the stream pointer at `D_800E9CA0` and palette pointer at `D_800E9D04`. |
| 1 | At X 100, use `D_800E9C9C` and `D_800E9D00`. Then at X 208, use `D_800E9CA0` and `D_800E9D04`. |
| 2 | At X 112, use `D_800E9C9C` and `D_800E9D00`. |
| Other | Skip the labels. |

### Palette preview quads

`optsub00_DrawPaletteQuad` skips drawing when the low byte of the second
and third arguments' sum is in 65–191. It reads the glyph's
width and height from its five-byte record in `optsub00_fontLarge`.

When the third argument's low halfword is −1, the left edge
is 160 plus glyph width times the signed index, minus
`Math_SinTableScale(224, 90)`. The right edge is one glyph width
farther right. Otherwise, it gets each edge by subtracting
`Math_SinTableScale(coordinate, 90)` from 160, using the low byte
of the second argument on the left and the low byte of the
sum on the right. The top is Y 168 and the bottom is one
glyph height below it.

The quad uses CLUT X 336 and Y 480 plus the low byte of the
fourth argument. Graph types 1 and 2 select a separate texture
page setting. The routine links the quad into ordering-table
entry 0 and advances the primitive cursor by 40 bytes.
