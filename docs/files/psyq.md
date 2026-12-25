# Retail PsyQ routines

Use the retail executable and local signature identifications to write original C. Keep SDK files, signature contents and disassembly out of the repository. An identified object earns no C credit until the replacement passes the [matching gate](../MATCHING.md).

Lock one complete library object under `src/psyq/<library>/<object>.c`. Preserve the existing symbol names. The coordinator owns segment changes and resplitting. Keep unsupported hardware operations and system calls in the original split. Never synthesize assembly instructions in C.

## Counting and verification

The US split identifies 232 objects covering 100,616 bytes, including a graphics object embedded among game functions. The README counts the full segment length, including padding, for complete C objects. For mixed objects it counts only the split sizes of verified C functions. Each remaining function keeps its original position via `INCLUDE_ASM` and the object stays open. The second library row tracks the other 15 ranges in the main library area separately. A repeated or cross-version signature alone does not establish object identity.

1. Run `python3 tools/cctest.py src/psyq/<library>/<object>.c <symbol>` for each function, preserving the retail spelling even for names such as `GsSetOrign`.
2. The coordinator adds each object containing verified C to `PSYQ_C` in `tools/gen_segments.py` and regenerates the main configuration with `python3 tools/gen_segments.py`. This step uses a local PsyQ 3.7 signature set at `tools/ext/sigs/370`. Check that only the intended segment types changed.
3. Re-split with `src/` moved aside, repeat the function comparisons, then run `make && make overlays` and `python3 tools/update_readme.py`. Building the committed split does not require the signature database.

After a fresh split, run `python3 tools/check_psyq.py` to compare every C
routine in both library rows. It checks that split sizes cover each
configured C segment, excludes explicit assembly stubs and compares the
remaining sizes to the README generator. It then runs `tools/cctest.py`
for each symbol, including functions defined by macros. Run `make && make overlays`
separately to verify linkage and the overlays.

### Other library code

The 15 ranges between identified objects cover 12,732 bytes. Some contain multiple functions or repeated signatures. The C sources in `src/psyq/extra/` retain the original address names. A contiguous run of complete functions can be split out at its original boundaries. Add its exclusive end to `EXTRA_ENDS` for a partial range. The byte count includes such runs, and a range is complete only when the whole interval links from C. These ranges stay out of the 232-object regional signature reports.

The nine small sound ranges cover initialization and shutdown, sequence playback, reverb controllers, damper release and automatic key-off. Their callers and callback slots help distinguish routines with the same signature. Types and parameter names are inferred from retail use.

## Regional signatures

Use `python3 tools/psyq_match.py EXE tools/ext/sigs --version 370 --coverage`. The scan examines aligned locations after the executable header. It reports signatures with one location separately from repeated signatures and counts overlapping byte ranges once. This is identification coverage only.

| Executable | Single-location signatures | Repeated signatures | Distinct bytes |
|---|---:|---:|---:|
| US SCUS_942.36 | 237 | 23 | 100,616 |
| Japan SLPS_011.44 | 242 | 24 | 101,820 |
| European boot SCES_013.30 and SCES_013.31, each | 161 | 19 | 82,976 |
| European MAIN0.EXE through MAIN8.EXE, each | 237 | 23 | 100,616 |

The nine numbered European main executables have the same signature totals as the US executable. Each numbered file is byte-identical to the corresponding file on the other European disc. The boot programs are distinct.

### Comparing retail objects

After preparing the local discs, run this command from the repository root for any regional executable.

```sh
python3 tools/psyq_match.py disc/regions/SLPS_011.44/SLPS_011.44 tools/ext/sigs --version 370 --us-map > disc/regions/japan-psyq.csv
```

Each row describes one US object. File offsets include the executable header. An exact result requires a single signature location and identical contents. A signature-only result may differ in relocated references. An absent result means the scanner did not find that signature. Ambiguous locations have no target offset.

| Target | Exact | Signature only | Absent |
|---|---:|---:|---:|
| US control | 232 | 0 | 0 |
| Japan | 63 | 166 | 3 |
| Each European boot program | 23 | 129 | 80 |
| Each numbered European main program | 63 | 169 | 0 |

The three missing Japanese signatures are LIBC2 RAND and STRCMP and LIBSND SSLOOP. The scan cannot establish whether these functions were omitted or implemented differently.

## Matching notes

- Sequence startup accesses the tick rate, manual mode, vertical blank
  flag and half-rate state through `TickState`. Shutdown uses the individual
  field symbols at the same addresses. Switching both routines to the
  same access pattern changed register allocation in one of them.
- The GPU clear path calls `_cwc` directly with only the command chain.
  The queue also supplies an unused second argument through its operations
  table. This depends on the retail calling convention. Passing an explicit
  zero in the direct call changes one word in `_clr`.
- The controller passes a 32-byte tone record by value. The original attribute handlers numbered 11 through 14 skip the envelope decode step and pass partly or wholly uninitialized fields to the rebuild routine. The C preserves this compiler-dependent behavior. See `include/retail_sound.h` for the inferred layout.
- A signed length in a local `memcpy` declaration avoided the compiler builtin but conflicted with its type. The info overlays now call through a scoped function pointer with the shared unsigned-size prototype. The library implementation tests the count as a signed value.
- `printf` matches by taking four register parameters (`fmt`, `a1`, `a2`, `a3`) and taking their addresses so GCC 2.7.2 spills all four into the caller argument home area after allocating the frame, matching the retail wrapper rather than ANSI `...` varargs prologue spills. `_SsVmPBVoice` keeps the voice's original note in a separate local from the bent output note and uses distinct branch-local products so GCC 2.7.2 preserves the load order of group, tone, and note and keeps `fine` and the products in their retail registers. `_SsVmKeyOn` matches with the shared `VoiceSelection`, `SoundVoice`, and `SeqTrack` layouts in `include/retail_sound.h` and an explicit zero argument to `_SsVmAlloc(0)` per retail calling convention.
- The remaining `psyq/extra` ranges (`0x8005B4CC` and the unmatched controller/pad and sound gaps in `0x80068B68..0x8006E65C`) were assembled with a reorder-mode assembler rather than `aspsx 2.56` (`maspsx --aspsx-version=2.56`), exhibiting return-delay-slot stack restores, split global store macros in branch/jump delay slots, destination-register indexed loads, and load-delay padding before loop labels. Most of these ranges link from C via `config/reorder_srcs.txt` and `tools/as_reorder.py`. Six remaining `libpad` functions (`func_8006A5E4`, `func_8006A670`, `func_8006ABB4`, `func_8006AD74`, `func_8006B080`, `func_8006B154`) show small delay-slot scheduling differences (`reorg.c` `fill_eager_delay_slots` / `redundant_insn` / `opposite_thread` rules) relative to `tools/gcc/2.7.2/cc1` and remain in the original split until a matching compiler build is identified.
- `libcd/bios` owns its `getintr` jump table (`0x68E4..0x68F8`), `libc/sprintf` owns its format jump table (`0x6178..0x622C`), and `libspu/s_sca` owns its two volume-mode jump tables (`0x6B70..0x6BB0`). All `libspu`, `libgpu/sys`, `libcd`, `libsnd`, `libc`, and non-assembly `libc2` objects are now 100% matched in C; all remaining PsyQ objects are BIOS syscall stubs or hand-written MIPS/GTE/CP0 assembly.
- The sequence table advances 172 bytes per track. Table setup, playback, channel controllers and pitch bend use the shared layout in `include/retail_sound.h`. In pitch bend the channel index comes first in the address calculation to keep the compiler's original operand order.
- The CD command wrappers share an ordinary `inline` helper. Removing the hint made GCC 2.7.2 emit a separate function and changed all 78 words of `CdControl`. The command argument is an unsigned byte in all three wrappers.
- Both note-to-pitch functions calculate the semitone table offset before adding the fine adjustment. The voice allocator and key handlers agree on a 52-byte voice record. The selection state has a separate 32-byte layout.
- The sequence reader passes an event byte to the meta handler, which ignores it. The reset handler receives only the two track indices. The tick-mode jump table belongs to the tick-mode object, with the data on either side retained in the original split.
- The GPU system state at `D_80090C9C` is a 128-byte struct (`GpuSys`), the cached display environment at `D_80090D08` and command queue (`D_8009FD88`, 64 entries of 96 bytes) and last-command record (`D_80090D90`) are `volatile` structs, and `MoveImage` writes its static 5-word packet through a struct view starting at its payload (`D_80090D4C`) to preserve struct-vs-scalar scheduling.
