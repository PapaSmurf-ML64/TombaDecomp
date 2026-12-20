# TombaDecomp

Byte-matching C decompilation of *Tomba!* (USA, SCUS-94236) for PlayStation, with comparisons to the Japanese and European releases.

## Decompilation progress

<!-- STATUS-BEGIN -->
### US build

The executable and all 25 overlays rebuild byte-for-byte. Coverage measures bytes matched in C. The game total counts shared area code once and excludes both library rows.

| Scope | C coverage | Bytes matched | Completed | Remaining |
|---|---:|---:|---:|---:|
| **Game total** | 94.88% | 1,508,668 / 1,590,156 | 3,001 / 3,060 functions | 59 |
| Main executable | 85.02% | 240,228 / 282,564 | 703 / 737 functions | 34 |
| Overlays | 97.01% | 1,268,440 / 1,307,592 | 2,298 / 2,323 functions | 25 |
| [PsyQ 3.7](docs/files/psyq.md) | 48.91% | 49,216 / 100,616 | 143 / 232 objects | 89 |
| Other library code | 28.09% | 3,576 / 12,732 | 9 / 15 ranges | 6 |

<!-- REGIONS-BEGIN -->
### Japan and Europe

These scans locate US function bodies in regional files. Candidates differ only in address fields marked by US linker relocations. Regional C builds are unverified.

| Release | Boot serial | Unique exact hits | Unique candidates | Overlays scanned |
|---|---|---:|---:|---:|
| Japan | `SLPS_011.44` | 83 / 3,060 | 1,758 | 24 |
| Europe (En, Fr, De, It, Nl) | `SCES_013.30` | 94 / 3,060 | 2,488 | 225 |
| Europe (En, Es, Pt, Sv, Da) | `SCES_013.31` | 94 / 3,060 | 2,488 | 225 |

European function counts apply to each of nine sets per disc. Each set has one main program and 25 overlays.

[Disc preparation](docs/REGIONS.md) · [Comparison method and results](docs/REGION_FUNCTIONS.md) · [Regional PsyQ coverage](docs/files/psyq.md#regional-signatures)
<!-- REGIONS-END -->

<details>
<summary>US executable by source file</summary>

| Source file | C coverage | Functions matched | Bytes left |
|---|---:|---:|---:|
| `src/main_80045D0C.c` | 67.67% | 113 / 126 | 23,464 |
| `src/main_80022C08.c` | 66.51% | 81 / 97 | 11,916 |
| `src/main_8002EBC4.c` | 78.74% | 34 / 35 | 3,344 |
| `src/main_8004117C.c` | 86.15% | 48 / 51 | 2,680 |
| `src/main_8003473C.c` | 96.78% | 47 / 48 | 932 |
| `src/main_800163B0.c` | 100.00% | 2 / 2 | 0 |
| `src/main_80016A18.c` | 100.00% | 78 / 78 | 0 |
| `src/main_8001A774.c` | 100.00% | 120 / 120 | 0 |
| `src/main_8002B704.c` | 100.00% | 34 / 34 | 0 |
| `src/main_80032934.c` | 100.00% | 10 / 10 | 0 |
| `src/main_800338A8.c` | 100.00% | 1 / 1 | 0 |
| `src/main_80033964.c` | 100.00% | 4 / 4 | 0 |
| `src/main_800340FC.c` | 100.00% | 6 / 6 | 0 |
| `src/main_8003B860.c` | 100.00% | 17 / 17 | 0 |
| `src/main_8003CE18.c` | 100.00% | 54 / 54 | 0 |
| `src/main_8003FC18.c` | 100.00% | 26 / 26 | 0 |
| `src/main_8005788C.c` | 100.00% | 2 / 2 | 0 |
| `src/main_80057C74.c` | 100.00% | 26 / 26 | 0 |

</details>

<details>
<summary>US overlays and shared code</summary>

| Overlay | C coverage | Functions matched | Bytes left |
|---|---:|---:|---:|
| Shared area code | 89.04% | 297 / 306 | 19,200 |
| info2 | 95.42% | 191 / 193 | 4,092 |
| info | 85.06% | 50 / 52 | 3,872 |
| info3 | 85.53% | 51 / 53 | 3,860 |
| x09 | 97.21% | 141 / 145 | 2,324 |
| x14 | 97.18% | 123 / 125 | 1,764 |
| dspsub | 95.78% | 39 / 41 | 1,444 |
| dspsub2 | 93.24% | 30 / 31 | 1,316 |
| x10 | 98.73% | 175 / 176 | 1,280 |
| dspsub3 | 100.00% | 28 / 28 | 0 |
| gover | 100.00% | 7 / 7 | 0 |
| optsub00 | 100.00% | 27 / 27 | 0 |
| x00 | 100.00% | 236 / 236 | 0 |
| x01 | 100.00% | 243 / 243 | 0 |
| x02 | 100.00% | 33 / 33 | 0 |
| x03 | 100.00% | 220 / 220 | 0 |
| x04 | 100.00% | 199 / 199 | 0 |
| x05 | 100.00% | 16 / 16 | 0 |
| x06 | 100.00% | 48 / 48 | 0 |
| x08 | 100.00% | 1 / 1 | 0 |
| x11 | 100.00% | 31 / 31 | 0 |
| x13 | 100.00% | 13 / 13 | 0 |
| x16 | 100.00% | 37 / 37 | 0 |
| x17 | 100.00% | 30 / 30 | 0 |
| x18 | 100.00% | 31 / 31 | 0 |
| x19 | 100.00% | 1 / 1 | 0 |

</details>

_Last updated: 2026-12-20_
<!-- STATUS-END -->

No game data is included. Place your own disc image in `disc/` (gitignored).

## Setup

Tested on Ubuntu (WSL2) with Python 3.14. Everything below lands in gitignored paths.

### 1. Host packages

```bash
sudo apt install binutils-mips-linux-gnu gawk p7zip-full git python3-venv
```

The Makefile and `tools/cctest.py` call the binutils as `mips64-linux-gnu-*`. If your distribution only ships `mips-linux-gnu-*` (as Ubuntu's `binutils-mips-linux-gnu` does), link them under that name:

```bash
for t in as ld objcopy objdump nm readelf; do ln -sf /usr/bin/mips-linux-gnu-$t ~/.local/bin/mips64-linux-gnu-$t; done
```

### 2. Compiler, maspsx and splat

Use the **PSX** build of GCC 2.7.2 from [decompals/old-gcc](https://github.com/decompals/old-gcc/releases) (`gcc-2.7.2-psx.tar.gz`). The plain `gcc-2.7.2.tar.gz` build compiles but does not match.

```bash
mkdir -p tools/gcc/2.7.2
curl -L https://github.com/decompals/old-gcc/releases/download/0.17/gcc-2.7.2-psx.tar.gz | tar -xz -C tools/gcc/2.7.2
```

```bash
git clone https://github.com/mkst/maspsx tools/maspsx
```

```bash
python3 -m venv .venv && .venv/bin/pip install 'splat64[mips]'
```

### 3. Game files

Put your Tomba! (USA) disc image (`.bin`/`.cue`, raw 2352-byte sectors or a 2048-byte ISO) in `disc/`, then extract the executable and the overlays from the disc's `SYSTEM/` folder into `expected/`:

```bash
python3 tools/iso_extract.py "disc/Tomba! (USA).bin" extract disc/files SCUS_942.36 'SYSTEM/*.BIN'
```

```bash
mkdir -p expected/overlays && cp disc/files/SCUS_942.36 expected/ && cp disc/files/SYSTEM/*.BIN expected/overlays/
```

`expected/SCUS_942.36` should have the SHA-1 in `checksum.sha1`. Each overlay's SHA-1 is the `sha1:` line in its `overlays/<name>.yaml`.

### 4. Generate assembly

splat's output depends on whether the C files exist, so split the main executable with `src/` moved aside, then split the overlays with the sync script (which does the same per overlay and leaves the sources unchanged on a clean tree):

```bash
mv src src.keep && .venv/bin/python -m splat split scus_942.36.yaml; rm -rf src; mv src.keep src
```

```bash
python3 tools/sync_overlay_src.py
```

### 5. Build and check

```bash
make
```

```bash
make overlays
```

`make` should end with `build/SCUS_942.36: OK` and `make overlays` with `overlay <name>: OK` for every overlay. To check a single function, run `python3 tools/cctest.py src/<file>.c func_XXXXXXXX`. Contributing: start with [AGENTS.md](AGENTS.md) and [docs/](docs/README.md).
