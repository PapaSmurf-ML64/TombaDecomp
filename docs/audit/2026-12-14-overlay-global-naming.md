# Overlay global naming proposals (A1, 2026-12-14)

Readable names for overlay data symbols (`D_800E....`–`D_8013....`), for the coordinator to apply through each overlay's splat symbol list. Nothing here has been applied (AGENTS.md hard rule 6). The basis for each name is the overlay's `docs/files/overlay_<name>.md` page or a comment in its source. `probably` marks an inference to confirm first. Companions: [2026-12-14-naming.md](2026-12-14-naming.md) (main executable) and [2026-12-14-overlay-naming.md](2026-12-14-overlay-naming.md) (overlay functions).

Shared main-executable globals that overlays use (`D_8009BCA0`, `D_800A5398`, scratchpad `D_1F800xxx`) are covered in the main-executable doc and are not repeated here.

## Conventions

* An overlay prefix plus a lowerCamel noun, as with overlay functions: `info2_mapCellFlags`, `gover_letterSlotX`.
* Kind suffixes: `...Table` (indexed records), `...List` (record list ended by a sentinel), `...Anims` (animation pointer table), `...Boxes` (collision box/type records).
* Where the same role recurs (object init tables, spawn lists, map cell flags), the suffix stays the same in every overlay so the pattern is easy to grep.

## Structs rather than names

`src/overlays/dspsub/dspsub.c` declares about thirty separate externs at `D_801093D0`–`D_801094A2`, commented `obj.*` and `text.*`. They are fields of one `Obj` at `D_801093D0` and a text-window block that follows it (`text.commands` at `D_80109464` through `text.unkD2` at `D_801094A2`). Suggestion: name the base symbols `dspsub_menuObj` (an `Obj`) and `dspsub_textWindow`, and give the fields a struct, as MATCHING.md "Globals that live together must be one struct" recommends. Check `cctest.py` per function before converting, since splitting or merging externs changes scheduling. The text window state named in the page at `D_801102F4` looks like the same layout: compare the two before naming it `dspsub_textWindow2` (probably).

## Proposals

| Overlay | Current | Proposed | Confidence | Basis |
|---|---|---|---|---|
| common | D_80114638 | `common_actorIndexTable` | probably | Index table that sets 0x8C in actor reset. |
| dspsub | D_801102F4 | `dspsub_textWindowState` | certain | Both message openers fill the text window state here. |
| dspsub | D_80107F08 | `dspsub_stageMsgByArea` | certain | `func_800EFEEC` indexes it by area. |
| dspsub | D_80107F28 | `dspsub_stageMsgTable` | certain | Indexed message entries for `func_800EFEEC`. |
| dspsub | D_80107D8C | `dspsub_stageMsgSpecial` | probably | Used for modes 0x26, 0x27 and 0x2E. |
| dspsub | D_80107DA0 | `dspsub_stageMsgModeC` | certain | Used for mode 0xC. |
| dspsub | D_80108124 | `dspsub_indexedMsgByArea` | certain | `func_800EFFF8` by area. |
| dspsub | D_801082D8 | `dspsub_indexedMsgTable` | certain | `[category][index]`. |
| dspsub | D_801074A8 | `dspsub_progressBytes` | probably | 256 bytes scanned by `func_800EEE28`. |
| dspsub | D_801093D0 | `dspsub_menuObj` | certain | Object set up with the 256x48 text window (see above). |
| dspsub2 | D_800F5C10 | `dspsub2_msgTable` | probably | `[table][idx]` lookup. |
| dspsub3 | D_800FFA6C | `dspsub3_pageIconList` | certain | Records walked by `func_800EA180` until X is −1. |
| gover | D_800E7FF4 | `gover_letterSlotX` | certain | Target X per letter. |
| gover | D_800E8004 | `gover_letterSlotY` | certain | Target Y per letter. |
| info | D_800EDAC0 | `info_animSets` | certain | Animation sets indexed by unk3. |
| info | D_800EDAE4 | `info_mapCellFlags` | certain | Map collision bytes. |
| info | D_800EDB28 | `info_objBoxes` | certain | Box/type table for `func_800ECB2C`. |
| info | D_800EDADC | `info_areaBounds` | certain | Four bounds indexed by player area slot. |
| info | D_800EDB58 | `info_triggerRects` | probably | Rectangles indexed by unkC. |
| info2 | D_800FDCB0 | `info2_mapCellFlags` | certain | Receives 16 KiB of map cell flags. |
| info2 | D_800FDBDC | `info2_areaBounds` | certain | Four halfwords by player area slot. |
| info2 | D_800FDD58 | `info2_objAnimIndex` | probably | Global animation table index for `func_800EDAC8`. |
| info2 | D_800FDD7C | `info2_objBoxesA` | certain | Box/type table for `func_800EF448`. |
| info2 | D_800FDDC4 | `info2_objTypesB` | certain | Type table for `func_800EF658`. |
| info2 | D_800FDDD0 | `info2_objTypesC` | certain | `func_800EF984` / `func_800EFC0C`. |
| info2 | D_800FDE04 | `info2_objTypesD` | certain | `func_800EFD80` / `func_800F026C`. |
| info2 | D_800FDE34 | `info2_objTypesE` | certain | `func_800F03E0`. |
| info2 | D_800FDEB8 | `info2_objBoxesF` | certain | `func_800F1B50`. |
| info2 | D_800FDEF4 | `info2_objBoxesG` | certain | `func_800F2C28`. |
| info2 | D_800FDF64 | `info2_objBoxesH` | certain | `func_800F4134`. |
| info2 | D_800FDFA0 | `info2_objBoxesI` | certain | `func_800F4334`. |
| info2 | D_800FDFFC | `info2_animSets` | certain | Animation sets for `func_800F4618`. |
| info2 | D_800FE054 | `info2_objTypesJ` | certain | `func_800F5BF4`. |
| info3 | D_800EE0B0 | `info3_animSets` | certain | Animation sets by unk3. |
| info3 | D_800EE044 | `info3_mapCellFlags` | certain | Map collision bytes. |
| info3 | D_800EE00C | `info3_areaBounds` | certain | Bounds by player area slot. |
| optsub00 | D_800EA2A4 | `optsub00_pageLists` | certain | Per-page sprite list table. |
| optsub00 | D_800EA36C | `optsub00_titleBounce` | certain | Title bounce state block (through `D_800EA37C`). |
| optsub00 | D_800EA2BC | `optsub00_positionSprites` | certain | Sprite list drawn by `func_800E8680`. |
| optsub00 | D_800E9DB4 | `optsub00_plusSign` | probably | Drawn for a positive offset. |
| optsub00 | D_800E9DB8 | `optsub00_minusSign` | probably | Drawn for a negative offset. |
| optsub00 | D_800E9EB4 | `optsub00_optionRowSprites` | certain | Sprite list for `func_800E83EC`. |
| optsub00 | D_800E95E4 | `optsub00_paletteScan` | probably | Halfwords walked by `func_800E8E78`. |
| optsub00 | D_800E9348 | `optsub00_glyphTable` | certain | Glyph table. |
| x01 | D_8013BCDC | `x01_spawnOffsets` | certain | X/Y offset pairs consumed by the indexed spawns. |
| x02 | D_8011BA04 | `x02_anims` | certain | Regular animation table. |
| x02 | D_8011BA4C | `x02_anim4Alt` | probably | Separate entry for animation 4. |
| x04 | D_801301AC | `x04_imageSeqTimers` | certain | Timer per frame. |
| x04 | D_801301B4 | `x04_imageSeqFrames` | certain | Frame to image block. |
| x04 | D_8012FFCC | `x04_imageSeqPixels` | certain | 160-byte image blocks uploaded to VRAM. |
| x04 | D_80130424 | `x04_animsA` | certain | `func_80127370`. |
| x04 | D_80130430 | `x04_animsB` | certain | `func_8012887C`. |
| x04 | D_80130460 | `x04_animsC` | certain | `func_80128E14`. |
| x04 | D_80130478 | `x04_animsD` | certain | `func_8012951C`. |
| x05 | D_80116A14 | `x05_subtypeConfig` | certain | Row by unk3. |
| x05 | D_80116E18 | `x05_spawnList` | certain | 0x1C-byte records. |
| x11 | D_80118FC8 | `x11_spawnList` | certain | `func_80118CBC`. |
| x13 | D_8011754C | `x13_spawnList` | certain | Record list. |
| x13 | D_80117550 | `x13_dataPtrTable` | probably | Interleaved pointer table selected by the low nibble of `D_8009C3F0`. |
| x14 | D_801293C0 | `x14_fixedAnim` | certain | Fixed animation pointer. |
| x14 | D_801293D0 | `x14_anims` | certain | Indexed by unk3. |
| x17 | D_80118DA8 | `x17_spawnList` | certain | 28-byte records for `func_80117FBC`. |
| x17 | D_80118CE0 | `x17_animsA` | certain | `func_80116520`. |
| x17 | D_80118CEC | `x17_animsB` | certain | `func_8011740C`. |
| x18 | D_8011986C | `x18_spawnList1` | certain | `func_801164FC`. |
| x18 | D_801198A8 | `x18_spawnList2` | certain | `func_801167D4`. |
| x18 | D_8011BDFC | `x18_spriteData` | certain | Indexed by unkC in `func_80115A40`. |

The letter-suffixed `info2_objTypes*` / `info2_objBoxes*` names are placeholders. Each is one object kind's table, so once the kinds are known they should be renamed after the object (for example `info2_npcTypes`).

## Not proposed

Symbols mentioned only as an address in passing (the optsub00 text stream and palette pointers `D_800E9C9C`–`D_800E9D04`, the x13 list group `D_80117560`–`D_801175F4`, and ranges such as x04 `D_801306E4`–`D_801306EE`) have too little described behaviour for a name. They should get one when their functions are documented.

## Applying

1. Add the names to the overlay's splat symbol list and re-run splat for that overlay (coordinator only).
2. Rename uses in `src/overlays/<ovl>/` and in the matching `docs/files` page.
3. Run `make overlays`.
