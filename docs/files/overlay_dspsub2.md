# Overlay `dspsub2` (memory card save/load screen)

Loads at 0x800E7388. Memory card access (BIOS file I/O with retries, card
events) and the save/load menu drawing.

The five switch tables belong to the card routines in `dspsub2.c` and
the drawing routines in `dspsub2_display.c`. The menu data at `dspsub2_cardTitleData`
remains separate. Run `python3 tools/sync_overlay_src.py dspsub2` to refresh.

## Structures
- Card event handles: software g_CardHwEvEnd..g_CardHwEvNew, hardware
  g_CardSwEvEnd..g_CardSwEvNew (4 each: done / error / timeout / new card).
- `DspText` at 0x800F5D48: text draw request {x, y, kind, clut, ..., data
  (+0x10), font (+0x14)} consumed by dspsub2_DrawString; message tables
  dspsub2_cardMsgTables[table][idx].
- `STile` (include/obj.h): TILE staged at scratchpad 0x1F800000.

## Functions
| func | status | notes |
|---|---|---|
| dspsub2_DrawBackground | matched | Draw the background sprite list, one ordering table layer and texture page per entry. Proposed name: `dspsub2_DrawBackground`. |
| dspsub2_DrawSaveScreen | matched | Draw the save/load screen: background, mode label, message prompt and the visible file list. Proposed name: `dspsub2_DrawSaveScreen`. |
| dspsub2_CardPoll | matched | Poll card status and load the selected card when needed. Proposed name: `dspsub2_CardPoll`. |
| dspsub2_CardScanFiles | matched | Scan card files and assign unused save numbers. Proposed name: `dspsub2_CardScanFiles`. |
| dspsub2_CardReadFile | matched | read file, 3 retries |
| dspsub2_CardWriteFile | matched | Create or write a card file in up to three attempts. Proposed name: `dspsub2_CardWriteFile`. |
| dspsub2_CardOpenEvents / 7CF0 | matched | wait for card event |
| dspsub2_CardClearEvents | matched | clear hw events |
| dspsub2_CardClearSwEvents | matched | Clear the four software events. |
| dspsub2_CardCloseEvents | matched | Close hardware and software events inside a critical section. |
| dspsub2_SaveLoadConfirm | matched | Sort and select files, confirm the operation and save or load a card block. Proposed name: `dspsub2_SaveLoadConfirm`. |
| dspsub2_CardFormatConfirm | matched | Confirm formatting, retry the operation and display its result. |
| dspsub2_CardSlotDispatch | matched | Poll the card slots and dispatch the file list or formatting prompt. Proposed name: `dspsub2_CardSlotDispatch`. |
| dspsub2_SaveLoadInput | matched | Apply directional repeat and return the save or load menu result. Proposed name: `dspsub2_SaveLoadInput`. |
| dspsub2_BuildSaveBlock | matched | Build the card block with a title, palette, icon frames and save data. Proposed name: `dspsub2_BuildSaveBlock`. |
| dspsub2_WriteChecksum | matched | write XOR checksum |
| dspsub2_VerifyChecksum | matched | verify XOR checksum |
| dspsub2_DrawOptionSprites | matched | Draw a menu option from an eight-halfword sprite list. |
| dspsub2_DrawCursorTile | matched | green cursor tile |
| dspsub2_DrawMenuList | matched | Select one of two sprite lists and optionally draw an inset message. |
| dspsub2_DrawFixedSprites | matched | Draw a fixed sprite list at the requested depth. |
| dspsub2_DrawTexRow | matched | Stage a sprite from one of two texture rows. |
| dspsub2_DrawPromptWindow | matched | Draw a prompt window with an optional marker and footer. Proposed name: `dspsub2_DrawPromptWindow`. |
| dspsub2_DrawString | matched | Draw the text string in `dspsub2_cardDrawCtx`; codes -7 to -1 are controls (-6 skips three halfwords, -3 is a line break when enabled). Proposed name: `dspsub2_DrawString`. |
| dspsub2_DrawLabeledDigits | matched | Draw a two-character label and up to eight decimal digits, suppressing leading zeros. |
| dspsub2_DrawPlayTime | matched | Draw the elapsed hours and minutes, suppressing leading zeroes in the hour field. Proposed name: `dspsub2_DrawPlayTime`. |
| dspsub2_DrawTwoDigits | matched | Draw two digits with an optional leading zero. Proposed name: `dspsub2_DrawTwoDigits`. |
| dspsub2_DrawMessage | matched | draw message |
| dspsub2_DrawSprite16 | matched | Submit a 16 by 16 sprite and set its texture page. |
| others | asm | not attempted |

## Matching notes

- Refresh older checkouts with `python3 tools/sync_overlay_src.py dspsub2`
  to pick up the boundary between event reset and shutdown.
- The write routine builds the create mode on every attempt. When
  creation succeeds it closes the handle and retries. When creation
  fails it opens the file for writing and compares both the handle
  and the write result with the failure value returned by creation.
  Binding the block count to `s6` and the comparison constant to `v0`
  keeps both calculations inside the loop.
- The checksum helpers have an 8-byte frame: an unused `s32` local.
- Scratchpad primitive staging: use the literal pointer `SCR`
  ((STile *)0x1F800000) for the staging tile but extern symbols for
  sp_NextPrim / sp_CurFrameBuffer; addPrim written as
  `*prim = ...ot[n]...; sp_NextPrim += 0x10 bytes; ot[n] = ...prim...`.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `dspsub2_CardWaitEvent` | Waits for one of the four card events; returns 0 = done, 1 = error, 2 = timeout, 3 = new card (probably). |
| `dspsub2_DrawYesNoPrompt` | Probably a yes/no prompt: draws the two option labels (if enabled), the cursor on option `sel` (1 or 2) and the window frame. |

## Save/load screen drawing

`dspsub2_DrawSaveScreen` draws the background list (`dspsub2_DrawBackground`) and the mode
label, then either the slot prompt (phase 1) or, in phases 2 to 4, the
message for `menu->message` and the selected card's file list. Free
entries are drawn only when saving. Each used entry shows its icon row,
two numbers (`dspsub2_DrawLabeledDigits`, `dspsub2_DrawPlayTime`), three digit fields and its
label. Arrows appear when the list scrolls.

Matching notes (2026-12-15, W1):
- The original passes the menu pointer to `dspsub2_DrawBackground` before setting
  it, so the first instruction copies `s6` into `a0` before the prologue
  saves it. The C reproduces this with an uninitialized local.
- The later drawing helpers are called without prototypes (they are
  defined further down the file), so `s16` arguments are not
  sign-extended at the call.
- An empty `case 0` keeps the signed range test before the case 2 to 4
  group on the unsigned phase byte.
- The message switch calls `dspsub2_DrawPromptWindow` in every case; GCC merges the
  calls. Assigning a message number and calling once turns case 0 into a
  branchless select.
- `x - (dspsub2_scrollTopY - 0x48)` is folded to `(x + 0x48) - dspsub2_scrollTopY`; a
  temporary for the scroll offset (an `s16` in the text position code)
  keeps the original order.
- The poll check is three separate tests (`!= -1`, `>= 0`, `== 0`).

## Card selection and formatting

`dspsub2_SaveLoadInput` initializes the selection state on entry and repeats a
held direction after 32 updates, then every four updates. It assigns
a return value only in states 0 and 1 with mode 4 (save) or 5 (load).

`dspsub2_CardSlotDispatch` checks both slots after four updates and every 30
updates thereafter. It checks a selected card every 90 updates.
A change from the last poll resets the prompt. Only save mode offers
to format an unformatted card.

`dspsub2_CardFormatConfirm` starts with the cancel option selected. After confirmation
it waits four updates, then attempts formatting up to three times.
Acknowledging a successful format clears the cached card status and
makes the menu poll again on the next update.

## Save block construction

`dspsub2_BuildSaveBlock` clears one 8192-byte card block. It fills a 64-byte title
template with two digits for the slot, three hours digits, two minutes
digits and two more two-digit fields. Each digit uses a two-byte glyph.
The palette at offset 96 and three icon frames at offset 128 precede
the save data. At offset 512 it copies 0x988 bytes starting at
`g_Stage`. The checksum covers a 0xA00-byte region including the
zero padding, with the result stored in the last byte.

The glyphs are two signed bytes each. Advancing the temporary digit
pointer on each write preserves the order of the divisions. Binding the
block to `s0` and reloading a local base before each glyph loop lets GCC
advance the destination by two bytes while keeping the field offset
constant. The template supplies the colon between the hours and minutes.

## File selection and confirmation

`dspsub2_SaveLoadConfirm` builds the visible list in `dspsub2_cardBlockIndices` and sorts it by
save number. Loading skips empty entries. Saving includes them and can
select the first empty entry when `g_LastSaveSlot` is 255. The menu moves
the cursor in 40-pixel steps. Separate prompts confirm an overwrite, a
load or a new save. An overwrite preserves the last eight characters of
the filename before erasing the file. A load tries up to three times and
copies the save data only after the checksum passes.

The first read of `g_LastSaveSlot` uses a volatile access so the search loop
reloads the remembered number. Binding the address to `a1` before
copying it to a local pointer keeps that reload outside the loop.

## Card polling and directory scan

`dspsub2_CardPoll` uses channel 0 for the first slot and 16 for any
nonzero slot. It checks the existing status at offset `0x146` before
loading the card. A successful load sets this status to 1 and returns
zero. A timeout clears it and returns −1. Other errors return −2.

`dspsub2_CardScanFiles` fills the 15 summaries for one card in `dspsub2_cardSlotSummaries`.
For each matching name it reads 128 bytes at file offset 512 and
copies six fields into the summary. Scalar stores keep GCC from
grouping the six reads ahead of their writes. A file outside the
save set reserves its blocks with slot −2. After the scan, the routine
assigns each free block the lowest unused save number. The return
value counts occupied blocks in units of 8192 bytes.

## Menu sprites

`dspsub2_DrawPlayTime` displays the frame count as hours and minutes at 60 frames
per second. It suppresses the first two hour digits while they are zero.
The colon occupies a sprite position without consuming a digit.

The list routines stage a 20-byte `CardSprite` in scratchpad memory.
Each list entry supplies X and Y offsets, U and V texture coordinates,
width, height and two palette coordinates. A first halfword of −1 marks
the next entry as the end of the list. The loops read it before advancing
the primitive buffer. Binding the cursor to `v0` preserves that order.

`dspsub2_DrawString` copies each 5-byte font record (U, V, width, height,
overlay flag) byte by byte into a local array. Glyphs with the flag set
are drawn 11 pixels left and 10 up without advancing the pen; others
advance it by their width and sit 2 pixels higher when wider than 10.
Matching notes (2026-12-15, W1): load the pen Y before the pen X into
locals (register order), write the line break as `y += 9` before the
X reset, and test `w >= 11` for the raised case.

In `dspsub2_DrawBackground`, binding only the initial list address to `s5` lets
GCC derive a separate pointer for the layer while retaining the mask in
`s4`. Binding the moving cursor prevents this optimization.

In `dspsub2_DrawLabeledDigits`, keep `value` unbound so the units remainder stays in `v0`,
and bind the loop-1 and loop-2 invariants, counters and ordering-table masks
(`s2`–`s7`) with a struct-aliased tag word (`TagWord`) to preserve the original
bitfield scheduling. Binding the label U load and 8x8 size to `v0` prevents
`loop.c` from hoisting the constant 8 out of the label loop. Use `x + (i - 2) * 8`
and byte offsets `i << 2` for the label loop, write all eight digits with `*digit++`
and `% 10`, and set the starting column with `if (digits[0] || digits[1])`.

In `dspsub2_DrawPlayTime`, write the first four digits with `*digit++` and the
last with `*digit`. This keeps the divisions in order. Binding the visible
count to `s4` and the two intensities to `s6` and `s5` leaves `s3` free for
the ordering table mask.

The prompt window computes each center offset as a signed halfword before
subtracting it from the corresponding rectangle coordinate. Narrowing only
the resulting position changes the generated arithmetic.
