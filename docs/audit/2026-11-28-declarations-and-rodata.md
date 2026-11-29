# Declarations and rodata audit

Reviewed the committed source through `2ff43ae` and checked the rodata ranges against the linked map.

- `src/main_80057C74.c:7` declares `func_80018694` as returning `u8 *`. Its C definition in `src/main_80016A18.c` returns `void *`. Use a shared declaration matching the allocator definition and verify the callers.
- `src/main_8004117C.c:51` and `src/main_80016A18.c` declare `func_80024AEC` with a `void *` parameter. The C definition in `src/main_80022C08.c:182` takes `Blk32 *`. Give the copied block a common type and use a compatible prototype at the call sites, checking the generated instructions.
- `src/main_8003CE18.c:80`, `src/main_8003FC18.c:8`, and `src/main_8004117C.c:80` declare `func_8001FFE8` with return type `void`. The other declarations use `s32`, and the assembly returns a value in `$v0` along both return paths. Use the established `s32` declaration consistently and verify matching.
- `src/main_80016A18.c:10–11` and `src/main_8001A774.c:60–61` declare the scratchpad pointer `D_1F8001D4` using two distinct types. Their layouts describe offsets +0x00–0x0C and +0x4A–0x4E, respectively. Describe both portions in a shared layout and check both modules before replacing the partial views.
- `src/main_80016A18.c`, `src/main_8003CE18.c`, and `src/main_8004117C.c` declare `D_800A5398` as an array, a struct, and a scalar byte. Share a canonical player object layout while preserving the original accesses and the 0x178-byte reset. `D_800B00F8` similarly has an array declaration in `main_80016A18.c` and a `ModelList` declaration in `main_8004117C.c`.
- `docs/MATCHING.md` placed the aggregate migrated range next to `main_8004117C`, whose actual start is 0x80013B04. Listed each module’s linked range explicitly so the jump-table alignment notes use the correct module boundary.
- `src/main_80016A18.c` and `src/main_80022C08.c` lacked purpose comments for `80016A18`, `800171D4`, `80017258`, `80024CE4`, `80024CEC`, and `80024CF4`. Added source comments and the corresponding table descriptions.

- `src/main_8004117C.c`, `func_80057044`, compares a 32-bit word covering the two 16-bit stage and area fields. The value 0x10000 means stage 0 and area 1 on this target. Clarified the source and table wording. Keep the current access until a shared packed-field declaration is verified against code generation.
- `docs/MATCHING.md`, jump-table alignment, described GNU ld’s `SUBALIGN(2)` as four-byte alignment. A minimal link with that directive put the second input section at 0x2002 after a one-byte section, even though the second input declared eight-byte alignment. Clarified the linker directive and the observed word-aligned rodata addresses.
