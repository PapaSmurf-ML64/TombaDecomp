# Naming proposals: re-review against master (A1, 2026-12-14)

Re-check of the four merged naming proposals (#1007, #1035, #1042, #1046) after master moved on by about 240 files of matching work. Base: master at `70fd371`.

## Checks run

* Every function address in `2026-12-14-naming.md` (110) and `2026-12-14-overlay-naming.md` (144) still exists in `src/` or `asm/` of its module or overlay. Every global in `2026-12-14-overlay-global-naming.md` (67) is still referenced in its overlay.
* None of the proposed names has been applied yet: none is in `symbol_addrs.txt`, `src/` or `include/`.
* All 231 `Proposed name:` notes in `docs/files/` were compared with the merged versions. Changes since are status updates only (for example `func_8003BB48` and dspsub `func_800E7B1C` are now matched). The exceptions are below.
* Struct changes in `include/` since the proposal were checked against `2026-12-14-struct-field-naming.md`.

## Findings

1. **`func_80022E44`: proposed name was wrong (fixed).** It was proposed as `Anim_Update` (probably). Its C now shows a visibility check: an active object within 64 px of the camera window is pushed onto a per-kind queue chosen by `Obj` offset 0x1C, and the function returns whether it was. Renamed in the proposal to `Obj_QueueDrawIfVisible` (probably). The `Proposed name:` note on its `main_80022C08` row had been dropped when the row was rewritten; it is restored with the new name.
2. **common `func_80111C48`: follows from 1 (fixed).** It wraps `func_80022E44`, so `common_AnimUpdate` becomes `common_QueueDrawIfVisible`, in both the proposal and the `overlay_common` page.
3. **`Obj` 0x1C and 0x01: field meanings sharpened (fixed).** The same code shows that 0x1C (low 7 bits) picks that queue and 0x01 marks the object as queued. Struct proposal: 0x1C `kind` → `drawList`, and a new 0x01 `drawQueued` (both probably).
4. **Queue push helpers are probably draw queues, not free stacks (doc follow-up).** `func_80018BC8`…`func_80018D40` are described in `docs/files/main_80016A18.md` as "Push p onto free stack 0x1F8002xx". The visibility check pushes visible objects through them, which suggests per-kind draw or update queues. No names were proposed for them. Suggest the page owner re-describe them before naming (for example `DrawQueue_Push1`…).
5. **`func_8004E468` row moved (no action).** Its row, note included, moved to the new `docs/files/main_80045D0C.md` when the file was split. The note is intact.
6. **`Obj` 0x90 is reused by score displays (noted).** `ScoreDisplay` (globals.h) views 0x90 as a motion pointer for the x06/x17 score objects. That's a union view of one object type, so `parent` still fits `Obj`. The proposal now mentions it.
7. **Third duplicate of the two-halfword pair (rule 5, report).** `Pair16` (globals.h, new since the proposal) has the same shape as `S16Pair` (agentC_script.h) and `SVec2` (common.h). Coordinator to merge, since this touches shared headers. The struct proposal now mentions it.
8. **Register-pinned variables are undocumented (policy, report).** There are 123 `register T x __asm__("reg")` / `asm("reg")` declarations across main and overlay sources (for example `func_80022F6C`). None is an asm statement, so RULES.md rule 1 ("No inline `asm()`") doesn't plainly cover them either way, and MATCHING.md doesn't mention the technique. Suggest the coordinator decide whether they are allowed, and record the answer in RULES.md (rule 3, "tricks need a reason") and in MATCHING.md. Not part of the naming work.

New struct fields added since (`Obj` `unkC2`, `unkC4`, `unkE2`; `SGameState` `unk4A`, `unk98B`) have no documented meaning, so no names are proposed for them.
