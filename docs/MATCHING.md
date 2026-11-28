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
