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
| func_800E9CDC | matched | Draw the background sprite list, one ordering table layer and texture page per entry. |
| func_800E9EF8 | matched | Draw the save/load screen: background, mode label, message prompt and the visible file list. |
| func_800E7594 | matched | Poll card status and load the selected card when needed. |
| func_800E7714 | matched | Scan card files and assign unused save numbers. |
| func_800E7ACC | matched | read file, 3 retries |
| func_800E7B98 | matched | Create or write a card file in up to three attempts. |
| func_800E7C6C / 7CF0 | matched | wait for card event |
| func_800E7D74 | matched | clear hw events |
| func_800E7DCC | matched | Clear the four software events. |
| func_800E7E24 | matched | Close hardware and software events inside a critical section. |
| func_800E8C84 | matched | Confirm formatting, retry the operation and display its result. |
| func_800E8EB8 | matched | Poll the card slots and dispatch the file list or formatting prompt. |
| func_800E9438 | matched | Apply directional repeat and return the save or load menu result. |
| func_800E954C | asm | Build the save block. Best attempt 111/450 words; only register choice differs (see "Save block construction"). |
| func_800E9C54 | matched | write XOR checksum |
| func_800E9C94 | matched | verify XOR checksum |
| func_800EA524 | matched | Draw a menu option from an eight-halfword sprite list. |
| func_800EA6B8 | matched | green cursor tile |
| func_800EA7A4 | matched | Select one of two sprite lists and optionally draw an inset message. |
| func_800EAA50 | matched | Draw a fixed sprite list at the requested depth. |
| func_800EAC00 | matched | Stage a sprite from one of two texture rows. |
| func_800EAD70 | matched | Draw a prompt window with an optional marker and footer. |
| func_800EB0DC | matched | Draw the text string in `D_800F5D48`; codes -7 to -1 are controls (-6 skips three halfwords, -3 is a line break when enabled). |
| func_800EB358 | asm | Brightness setup, the units digit and the count and mask registers differ in 15 of 329 words. |
| func_800EB87C | matched | Draw the elapsed hours and minutes, suppressing leading zeroes in the hour field. |
| func_800EBC44 | matched | Draw two digits with an optional leading zero. |
| func_800EBF1C | matched | draw message |
| func_800EBFBC | matched | Submit a 16 by 16 sprite and set its texture page. |
| func_800E7ECC | asm | Card menu state machine, 16-case switch, 0xDB8 bytes; not attempted. |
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

Matching notes from the best attempt (2026-12-15, W1, 111/450 words):
- The save-block header is `D_800E1188`; byte 0x14.. holds the slot
  digits, 0x1C.. the time (hours three digits, a skipped colon cell at
  index 3, minutes two digits), 0x2E.. and 0x3E.. the `D_8009BCE8` and
  `D_8009BCDB` byte values as two digits each.
- Glyphs are copied as a two-byte struct of signed chars
  (`*(Glyph *)(q + 0x14) = *(Glyph *)D_800F5424[*d++]`, `q += 2`); this
  gives the signed byte loads, the base-plus-offset stores and the
  right instruction count.
- Hours are `frames / 216000` (unsigned), then `% 1000`; minutes are
  `frames / 3600 - hours * 60` computed after the hours remainder. The
  middle hour digit is written `h / 10 - h / 100 * 10`, sharing `h / 100`
  with the leading digit; `(h / 10) % 10` gives a different multiply.
- The byte values use a `u8` quotient (`t = v / 10`) for the masked
  second division.
- Binding the block pointer to `s0` fixes the s0/s1 swap with the slot
  argument. What remains is register choice in the glyph loops and the
  `mfhi` temporaries (the original uses `t8` for them).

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

In `func_800EB87C`, write the first four digits with `*digit++` and the
last with `*digit`. This keeps the divisions in order. Binding the visible
count to `s4` and the two intensities to `s6` and `s5` leaves `s3` free for
the ordering table mask.

The prompt window computes each center offset as a signed halfword before
subtracting it from the corresponding rectangle coordinate. Narrowing only
the resulting position changes the generated arithmetic.
