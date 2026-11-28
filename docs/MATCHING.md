# Matching notes

Toolchain: GCC 2.7.2 `cc1 -O2 -G0`, maspsx `--aspsx-version=2.56`.
Verify with `tools/cctest.py src/<file>.c <func>`; commit with
`tools/commit_verified.sh "message" <files>`.

## Techniques

- Scratchpad globals (0x1F800xxx) are `extern` variables named `D_1F800XXX`,
  not pointer casts.
- Storing `0xFFFF` via `ori` means an unsigned short target; `addiu -1` means
  signed.
- Some tables are literal-address casts (e.g. thread slots at 0x801FD800);
  GCC refolds them into `%hi/%lo`-looking accesses after calls.

## Techniques found by agents (2026-11-28)

- Writing primitives through a struct pointer (e.g. a TILE struct) instead of
  `*(s16 *)(p + N)` lets GCC 2.7 move a later global load above the stores.
- If a caller sign-extends s16 arguments before a call, define the callee in
  K&R style and cast the call arguments with `(s16)`.
- Reusing a parameter as a temporary reproduces values kept in the argument
  register.
- Splitting arithmetic into separate statements (`x *= 4; x += y * 4;`) stops
  GCC folding it into `(x + y) * 4`.
- `u8 *p = &D_x; ... f(p);` gives the early `lui/addiu` of a global's address.
- A wrong stack frame size can need an unused local array (func_8004C1E4 needed
  0x60 bytes).
- Some splat function boundaries are wrong (asm stops mid-function, e.g.
  func_80042FE4, func_800429EC); fix the split before attempting those.
