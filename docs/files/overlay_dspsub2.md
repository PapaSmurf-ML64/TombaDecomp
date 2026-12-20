# Overlay `dspsub2` (memory card save/load screen)

Loads at 0x800E7388. Memory card access (BIOS file I/O with retries, card
events) and the save/load menu drawing.

The five switch tables belong to the card routines in `dspsub2.c` and
the drawing routines in `dspsub2_display.c`. The menu data at `D_800E74F4`
remains separate. Run `python3 tools/sync_overlay_src.py dspsub2` to refresh.

## Structures
- Card event handles: software D_8009E45C..D_8009E468, hardware
  D_8009E474..D_8009E480 (4 each: done / error / timeout / new card).
- `DspText` at 0x800F5D48: text draw request {x, y, kind, clut, ..., data
  (+0x10), font (+0x14)} consumed by func_800EB0DC; message tables
  D_800F5C10[table][idx].
- `STile` (include/agentS_obj.h): TILE staged at scratchpad 0x1F800000.

## Functions
| func | status | notes |
|---|---|---|
| func_800E9CDC | matched | Draw the background sprite list, one ordering table layer and texture page per entry. Proposed name: `dspsub2_DrawBackground`. |
| func_800E9EF8 | matched | Draw the save/load screen: background, mode label, message prompt and the visible file list. Proposed name: `dspsub2_DrawSaveScreen`. |
| func_800E7594 | matched | Poll card status and load the selected card when needed. Proposed name: `dspsub2_CardPoll`. |
| func_800E7714 | matched | Scan card files and assign unused save numbers. Proposed name: `dspsub2_CardScanFiles`. |
| func_800E7ACC | matched | read file, 3 retries |
| func_800E7B98 | matched | Create or write a card file in up to three attempts. Proposed name: `dspsub2_CardWriteFile`. |
| func_800E7C6C / 7CF0 | matched | wait for card event |
| func_800E7D74 | matched | clear hw events |
| func_800E7DCC | matched | Clear the four software events. |
| func_800E7E24 | matched | Close hardware and software events inside a critical section. |
| func_800E7ECC | matched | Sort and select files, confirm the operation and save or load a card block. Proposed name: `dspsub2_SaveLoadConfirm`. |
| func_800E8C84 | matched | Confirm formatting, retry the operation and display its result. |
| func_800E8EB8 | matched | Poll the card slots and dispatch the file list or formatting prompt. Proposed name: `dspsub2_CardSlotDispatch`. |
| func_800E9438 | matched | Apply directional repeat and return the save or load menu result. Proposed name: `dspsub2_SaveLoadInput`. |
| func_800E954C | matched | Build the card block with a title, palette, icon frames and save data. Proposed name: `dspsub2_BuildSaveBlock`. |
| func_800E9C54 | matched | write XOR checksum |
| func_800E9C94 | matched | verify XOR checksum |
| func_800EA524 | matched | Draw a menu option from an eight-halfword sprite list. |
| func_800EA6B8 | matched | green cursor tile |
| func_800EA7A4 | matched | Select one of two sprite lists and optionally draw an inset message. |
| func_800EAA50 | matched | Draw a fixed sprite list at the requested depth. |
| func_800EAC00 | matched | Stage a sprite from one of two texture rows. |
| func_800EAD70 | matched | Draw a prompt window with an optional marker and footer. Proposed name: `dspsub2_DrawPromptWindow`. |
| func_800EB0DC | matched | Draw the text string in `D_800F5D48`; codes -7 to -1 are controls (-6 skips three halfwords, -3 is a line break when enabled). Proposed name: `dspsub2_DrawString`. |
| func_800EB358 | asm | Brightness setup, the units digit and the count and mask registers differ in 15 of 329 words. |
| func_800EB87C | matched | Draw the elapsed hours and minutes, suppressing leading zeroes in the hour field. Proposed name: `dspsub2_DrawPlayTime`. |
| func_800EBC44 | matched | Draw two digits with an optional leading zero. Proposed name: `dspsub2_DrawTwoDigits`. |
| func_800EBF1C | matched | draw message |
| func_800EBFBC | matched | Submit a 16 by 16 sprite and set its texture page. |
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
  D_1F800164 / D_1F8001E0; addPrim written as
  `*prim = ...ot[n]...; D_1F800164 += 0x10 bytes; ot[n] = ...prim...`.

## Other matched functions

From the source comments; not yet described in the sections above.

| Function | What it does |
|---|---|
| `func_800E7CF0` | Waits for one of the four card events; returns 0 = done, 1 = error, 2 = timeout, 3 = new card (probably). |
| `func_800EA448` | Probably a yes/no prompt: draws the two option labels (if enabled), the cursor on option `sel` (1 or 2) and the window frame. |

## Save/load screen drawing

`func_800E9EF8` draws the background list (`func_800E9CDC`) and the mode
label, then either the slot prompt (phase 1) or, in phases 2 to 4, the
message for `menu->message` and the selected card's file list. Free
entries are drawn only when saving. Each used entry shows its icon row,
two numbers (`func_800EB358`, `func_800EB87C`), three digit fields and its
label. Arrows appear when the list scrolls.

Matching notes (2026-12-15, W1):
- The original passes the menu pointer to `func_800E9CDC` before setting
  it, so the first instruction copies `s6` into `a0` before the prologue
  saves it. The C reproduces this with an uninitialized local.
- The later drawing helpers are called without prototypes (they are
  defined further down the file), so `s16` arguments are not
  sign-extended at the call.
- An empty `case 0` keeps the signed range test before the case 2 to 4
  group on the unsigned phase byte.
- The message switch calls `func_800EAD70` in every case; GCC merges the
  calls. Assigning a message number and calling once turns case 0 into a
  branchless select.
- `x - (D_800F5D68 - 0x48)` is folded to `(x + 0x48) - D_800F5D68`; a
  temporary for the scroll offset (an `s16` in the text position code)
  keeps the original order.
- The poll check is three separate tests (`!= -1`, `>= 0`, `== 0`).

## Card selection and formatting

`func_800E9438` initializes the selection state on entry and repeats a
held direction after 32 updates, then every four updates. It assigns
a return value only in states 0 and 1 with mode 4 (save) or 5 (load).

`func_800E8EB8` checks both slots after four updates and every 30
updates thereafter. It checks a selected card every 90 updates.
A change from the last poll resets the prompt. Only save mode offers
to format an unformatted card.

`func_800E8C84` starts with the cancel option selected. After confirmation
it waits four updates, then attempts formatting up to three times.
Acknowledging a successful format clears the cached card status and
makes the menu poll again on the next update.

## Save block construction

`func_800E954C` clears one 8192-byte card block. It fills a 64-byte title
template with two digits for the slot, three hours digits, two minutes
digits and two more two-digit fields. Each digit uses a two-byte glyph.
The palette at offset 96 and three icon frames at offset 128 precede
the save data. At offset 512 it copies 0x988 bytes starting at
`D_8009BCC8`. The checksum covers a 0xA00-byte region including the
zero padding, with the result stored in the last byte.

The glyphs are two signed bytes each. Advancing the temporary digit
pointer on each write preserves the order of the divisions. Binding the
block to `s0` and reloading a local base before each glyph loop lets GCC
advance the destination by two bytes while keeping the field offset
constant. The template supplies the colon between the hours and minutes.

## File selection and confirmation

`func_800E7ECC` builds the visible list in `D_800F5D6C` and sorts it by
save number. Loading skips empty entries. Saving includes them and can
select the first empty entry when `D_8009BCDF` is 255. The menu moves
the cursor in 40-pixel steps. Separate prompts confirm an overwrite, a
load or a new save. An overwrite preserves the last eight characters of
the filename before erasing the file. A load tries up to three times and
copies the save data only after the checksum passes.

The first read of `D_8009BCDF` uses a volatile access so the search loop
reloads the remembered number. Binding the address to `a1` before
copying it to a local pointer keeps that reload outside the loop.

## Card polling and directory scan

`func_800E7594` uses channel 0 for the first slot and 16 for any
nonzero slot. It checks the existing status at offset `0x146` before
loading the card. A successful load sets this status to 1 and returns
zero. A timeout clears it and returns −1. Other errors return −2.

`func_800E7714` fills the 15 summaries for one card in `D_800F6088`.
For each matching name it reads 128 bytes at file offset 512 and
copies six fields into the summary. Scalar stores keep GCC from
grouping the six reads ahead of their writes. A file outside the
save set reserves its blocks with slot −2. After the scan, the routine
assigns each free block the lowest unused save number. The return
value counts occupied blocks in units of 8192 bytes.

## Menu sprites

`func_800EB87C` displays the frame count as hours and minutes at 60 frames
per second. It suppresses the first two hour digits while they are zero.
The colon occupies a sprite position without consuming a digit.

The list routines stage a 20-byte `CardSprite` in scratchpad memory.
Each list entry supplies X and Y offsets, U and V texture coordinates,
width, height and two palette coordinates. A first halfword of −1 marks
the next entry as the end of the list. The loops read it before advancing
the primitive buffer. Binding the cursor to `v0` preserves that order.

`func_800EB0DC` copies each 5-byte font record (U, V, width, height,
overlay flag) byte by byte into a local array. Glyphs with the flag set
are drawn 11 pixels left and 10 up without advancing the pen; others
advance it by their width and sit 2 pixels higher when wider than 10.
Matching notes (2026-12-15, W1): load the pen Y before the pen X into
locals (register order), write the line break as `y += 9` before the
X reset, and test `w >= 11` for the raised case.

In `func_800E9CDC`, binding only the initial list address to `s5` lets
GCC derive a separate pointer for the layer while retaining the mask in
`s4`. Binding the moving cursor prevents this optimization.

In `func_800EB358`, binding the number to `s5` and the dim label intensity
to `s6` keeps the label loop offsets separate. Index each label coordinate
with the byte offset `i << 2`. Write all eight digits from most significant
to least with `*digit++`, including the last digit. Increment the column
inside the X expression. This leaves 15 words different.
Using literal intensities for both labels matches the first loop but
changes the digit cursor and mask registers. Removing the number binding
matches the units calculation but moves the input to a different register.
Copying the bound input into a separate units variable still lets GCC
reuse `s5` for the remainder. Binding only the second loop’s dim intensity
to `s5` with literal label colors preserves the label loop but moves the
ordering table mask into `s6`. Binding the digit count to `s4` moves
the first loop's mask to `s3` and changes both label offsets. An explicit
mask in either loop also changes the order of the loop increments.
Binding the units digit to `v0` adds a word to the conversion.
Sharing brightness variables across the two loops increases the stack
frame. Reusing the label X offset for the visible digit count keeps the
15 differences. Computing the units digit by subtracting ten times the
quotient reorders the earlier divisions. A local divisor of ten adds
instructions to the conversion. Initializing both intensities at the
top of the label loop matches that loop but changes the digit cursor
and mask registers, leaving 19 differences.
Use `x + (i - 2) * 8` for the label position to keep the X offset
independent of the starting X. After resetting the digit pointer, use
`if (digits[0] || digits[1])` to set the column to zero, otherwise one.
Assigning `!digits[0] && !digits[1]` directly moves the pointer setup
into the divisions and leaves 213 differences. Storing the units before
the tens changes the earlier divisions and leaves 69 differences.

In `func_800EB87C`, write the first four digits with `*digit++` and the
last with `*digit`. This keeps the divisions in order. Binding the visible
count to `s4` and the two intensities to `s6` and `s5` leaves `s3` free for
the ordering table mask.

The prompt window computes each center offset as a signed halfword before
subtracting it from the corresponding rectangle coordinate. Narrowing only
the resulting position changes the generated arithmetic.
