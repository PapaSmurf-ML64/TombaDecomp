# Finding US game functions in other releases

`tools/region_functions.py` searches the Japanese and European retail files
for US game function bodies. A hit describes an occurrence in a file. Even
an exact hit can be embedded in another routine or in data. This search
does not compile C, establish target function boundaries or count toward
decompilation progress.

## Reproducing the README comparison

After a verified US build, run the following commands from the repository root.

```sh
make -j8 && make -j8 overlays
python3 tools/region_functions.py --relocations
python3 tools/update_readme.py --region-maps disc/regions/relocation-maps
```

This mode reads symbol offsets and text relocations from the built US objects
using `mips64-linux-gnu-objdump`. It keeps the original US body and allows
only the 26-bit target of a relocated jump or call and the 16-bit immediates
of high and low address relocations to differ. It can follow separated
address halves. The minimum length and four-word context requirements
still apply. Exact hits take priority.

The 19 reports go to `disc/regions/relocation-maps/` with a `method` column
set to `relocations`. The README generator rejects mixed methods. A normal
README refresh preserves the regional snapshot without requiring discs.

| Map at US revision 587b82d | Unique exact | Ambiguous exact | Unique candidate | Ambiguous candidate | Absent | Unavailable |
|---|---:|---:|---:|---:|---:|---:|
| Japan | 83 | 107 | 1,758 | 176 | 929 | 7 |
| Each European slot | 94 | 107 | 2,488 | 183 | 188 | 0 |

Among 59 US stubs, Japan has 12 unique candidates. Every European set has
27 unique candidates and one unique exact hit, `func_8011ECB0` in X09.
The three additional Japanese leads are `func_80036618`, `func_800EFB3C`
and `func_8010E444`. All three also appear among the 13 new European leads.

A relocation identifies bits the linker can change. This scan cannot
confirm that a target refers to the same symbol, or that a regional
function starts and ends at the reported offsets. Even the US stubs
have relocation records. Keep these findings separate from C progress.

## Checking call destinations

Run `python3 tools/region_functions.py --relocations --check-calls` to
check direct calls from uniquely located functions in the main program
and overlays. The check uses US call relocations and the load address in
each executable header. It compares destinations only when the US callee
is a main function with a unique regional hit. Indirect calls, calls into
libraries and calls into overlays are outside this check.

| Release | Callers checked | Call sites | Conflicting destinations |
|---|---:|---:|---:|
| Japan | 1,147 | 3,467 | 3 |
| Each European slot on both discs | 1,744 | 6,514 | 0 |

Three Japanese overlay candidates call a different mapped function.
The last column names the US function whose Japanese hit is at the
observed destination.

| Overlay | US caller | US callee | Japanese destination by US symbol |
|---|---|---|---|
| X00 | `func_80124200` | `func_80051090` | `func_80051284` |
| X04 | `func_8011ED98` | `func_800566E4` | `func_80055ED4` |
| X09 | `func_80118ABC` | `func_80022D3C` | `func_80022C08` |

The evidence favors changes to the calls. The 435 uniquely located main
functions in Japan and 585 per European slot have distinct, non-overlapping
spans. Other calls to the same pairs of functions support their identities.
The behavior below is inferred from the corresponding US code.

- **X00**. Eleven consecutive functions fit one displacement, including two
  ambiguous neighbors. The two callees are adjacent unique hits. Six other
  calls agree. When the second object's `unk94` is zero, Japan appears to
  separate objects along the axis of least overlap. The US routine resolves
  horizontal hits or places the source on the upper edge. The other branch
  calls the same function in both releases.
- **X04**. The caller lies in a run of seven consecutive unique hits and
  both callees lie in a run of nine. The US contact test handles horizontal
  separation. Its Japanese replacement can also place the object on top.
- **X09**. The caller lies in a run of 25 consecutive unique hits. The two
  adjacent callees lie in a run of 16. The other 17 checked calls to this
  pair agree. In state 1 the Japanese candidate checks both camera axes
  with a margin of 200. The US code checks only the horizontal axis.

The check reports these findings without changing the CSV maps or README
counts. Regional function boundaries still need independent verification.

### Narrowing down repeated function bodies

The same command prints `lead` lines for 16 of the 69 ambiguous main
functions in Japan and 25 of 72 in each European slot. The European
leads have the same offsets and caller counts in all 18 reports.

A lead requires at least two distinct, uniquely located callers. All
checked calls to that US function must agree on one regional destination.
The body at that destination must pass the original exact or relocation
comparison, and its span must be clear of other leads and unique hits.
For example, 80 mapped Japanese callers point to the same candidate for
`func_80018780`. These are leads for manual review. The body still has
multiple hits, so it stays out of the unique totals.

## Running the default scan

Use the normal US checkout with a current split, `expected/SCUS_942.36`
and `expected/overlays/*.BIN`. Prepare regional extracts in
`disc/regions/<serial>/` with the regional disc tooling. Run from the repo root.

```sh
python3 tools/region_functions.py
python3 -m unittest tools.test_region_functions
```

The first command writes 19 CSV files in the ignored `disc/regions/maps/`
directory. Keep them local. Use `--regions DIR` for another extraction root
and `--output DIR` to redirect reports. Each run replaces the selected
reports. To search only the Spanish disc's slot 5 for exact bodies,
keeping those results separate, run

```sh
python3 tools/region_functions.py --serial SCES_013.31 --slot 5 --exact-only --output build/exact-maps
```

The serial and PAL slot options are repeatable. The slot filter applies
only to PAL releases.

## Reading a map

One file contains one row per US function. The mapper uses the README
definition pattern and source-owned `INCLUDE_ASM` names, counts shared area
code under X00 once, and excludes SDK units. It reads the start offset
and size from US splat metadata, then takes the body from the original US
image. Stale assembly with no source owner is ignored. Missing metadata
for an owned function is an error.

* `source`, `symbol` and `us_state` identify the owner and whether the US
  source contains C or a stub. Symbols can recur in different overlays.
* `us_file`, `us_offset` and `size` identify the US body. Sizes and offsets
  are decimal bytes from the start of each file, including executable headers.
* `target_file` is relative to the serial directory. `hits` counts aligned
  occurrences, including overlaps. `target_offset` is filled only for a
  unique hit. Zero is a valid offset.

| Status | Meaning |
|---|---|
| `exact_unique` | One identical body at a four-byte boundary |
| `exact_ambiguous` | Several identical bodies in this file |
| `candidate_unique` | One occurrence after address normalization |
| `candidate_ambiguous` | Several occurrences after normalization |
| `absent` | No occurrence under the selected search rules |
| `unavailable` | No Japanese counterpart for GOVER |

An exact hit always takes priority. For bodies of at least 32 bytes with
no exact hit, the default search also normalizes direct jump and call
targets in the first 2 MiB of cached PS1 RAM. It normalizes an upper
address load and its immediately following add, logical OR or integer
memory access only when the second uses that register as its base and
the resulting address is in the same RAM range. It preserves registers,
opcodes, branch displacements and other constants. At least four nonzero
words outside these patterns must remain. A candidate must still agree
when normalized within its own boundaries.

This conservative test can miss separated address pairs and changes to
instruction scheduling. An apparent address can also be a constant, and
a changed call target can change behavior. Check candidates manually
before assigning a meaning to them.

## Regional files

* `SLPS_011.44.csv` searches the Japanese serial executable and same-named
  files under `SYSTEM/`. Japan has 24 overlays. The seven US GOVER
  functions receive `unavailable`.
* `SCES_013.30-slotN.csv` and `SCES_013.31-slotN.csv` pair
  `EXE/MAINN.EXE` with the corresponding 25 overlays for each slot
  from 0 to 8. For example, slot 0 uses `EXE/MAIN0.EXE`,
  `SYSTEM/D0SPSUB.BIN`, `SYSTEM/O0PTSUB0.BIN` and `SYSTEM/X000.BIN`
  for the main game, DSPSUB, OPTSUB00 and X00. The PAL serial boot
  files had no unique exact US main bodies. Each slot executable had 48.
  Treat each map independently to avoid counting the same US functions
  nine times.

## Default scan at US revision f42dcd9

The 3,060 functions include 737 in the main executable and 2,323 in
overlays. The table gives counts for one map per row. Both PAL releases
have the same counts for all nine slots.

| Map | Unique exact | Ambiguous exact | Unique candidate | Ambiguous candidate | Absent | Unavailable |
|---|---:|---:|---:|---:|---:|---:|
| Japan | 83 | 107 | 992 | 116 | 1,755 | 7 |
| Each PAL slot | 94 | 107 | 1,350 | 118 | 1,391 | 0 |

PAL slots 4 and 5 place 34 unique main candidates 24 bytes earlier than
the other slots. These include four US stubs, `func_800459E0`,
`func_80046428`, `func_80047FC8` and `func_8004CC84`. All other reported
unique offsets agree across PAL slots.

### The 59 remaining US stubs

Of the 34 main and 25 overlay stubs, Japan has nine unique candidates
and 50 absent. Each PAL slot has one unique exact hit, 14 unique
candidates and 44 absent. Neither has an ambiguous stub hit.
The only exact hit is **X09 `func_8011ECB0` in PAL**.

| File | Unique candidates in both | Japan only | PAL only |
|---|---|---|---|
| Main | `func_80043740`, `func_80044B0C` | `func_8002A0A0` | `func_800459E0`, `func_80046428`, `func_80047FC8`, `func_8004CC84` |
| INFO | `func_800E9484` | `func_800E9EB8` | |
| INFO2 | `func_800EAA5C` | `func_800EB490` | |
| INFO3 | `func_800EA094`, `func_800EAAC8` | | |
| X00 | | | `func_8010D464` |
| X09 | | | `func_8011EE90`, `func_8011F108`, `func_8011F324` |
