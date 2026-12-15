# Naming proposals: re-review against master (A1, 2026-12-14)

Re-check of the four merged naming proposals (#1007, #1035, #1042, #1046) after master moved on by about 240 files of matching work. Base: master at `70fd371`.

## Checks run

* Every function address in `2026-12-14-naming.md` (110) and `2026-12-14-overlay-naming.md` (144) still exists in `src/` or `asm/` of its module or overlay. Every global in `2026-12-14-overlay-global-naming.md` (67) is still referenced in its overlay.
* None of the proposed names has been applied yet: none is in `symbol_addrs.txt`, `src/` or `include/`.
* The 230 surviving `Proposed name:` notes and the one restored here in `docs/files/` were compared with the merged versions. Changes since are status updates only (for example `func_8003BB48` and dspsub `func_800E7B1C` are now matched). The exceptions are below.
* Struct changes in `include/` since the proposal were checked against `2026-12-14-struct-field-naming.md`.

## Findings

1. **Visibility dispatch (corrected).** `func_80022E44` tests whether an active object lies within the 64-pixel camera margin. A return of 1 indicates that it passed. An unhandled selector or a full list can still prevent insertion. The revised proposal is `Obj_DispatchIfVisible`.
2. **Common wrapper (corrected).** `func_80111C48` calls that function and ignores its result. Proposed name `common_DispatchIfVisible`.
3. **Object fields (revised).** Probably: byte 1 records visibility on this path. The low seven bits of byte 0x1C select the dispatch list. The proposed names are `inView` and `dispatchList`.
4. **Object lists (corrected).** The seven push helpers in main_80016A18 append objects to lists used for rendering or contact tests. The module page now gives each list and its count.
5. **`func_8004E468` row moved (no action).** Its row, note included, moved to the new `docs/files/main_80045D0C.md` when the file was split. The note is intact.
6. **`Obj` 0x90 is reused by score displays (noted).** `ScoreDisplay` (agentS_obj.h) views 0x90 as a motion pointer for the x06/x17 score objects. That's a union view of one object type, so `parent` still fits `Obj`. The proposal now mentions it.
7. **Halfword pairs (resolved).** `S16Pair` now aliases `Pair16` from common.h. The distinct `SVec2` type names its fields x and y for coordinate pairs.
8. **GCC register bindings (clarified).** The reviewed base has 123 local register bindings. RULES.md and MATCHING.md now distinguish binding a C variable to a register from emitting instructions and explain the required checks.

New struct fields added since (`Obj` `unkC2`, `unkC4`, `unkE2`; `SGameState` `unk4A`, `unk98B`) have no documented meaning, so no names are proposed for them.
