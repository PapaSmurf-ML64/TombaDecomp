# TombaDecomp

Byte-matching C decompilation of *Tomba!* for PlayStation across all four retail releases: USA (SCUS-94236), Japan (SLPS-01144), and Europe (SCES-01330 and SCES-01331).

## Decompilation progress

<!-- STATUS-BEGIN -->
### US build

The executable and all 25 overlays rebuild byte-for-byte. Coverage measures bytes matched in C. The game total counts shared area code once and excludes both library rows.

| Scope | C coverage | Bytes matched | Completed | Remaining |
|---|---:|---:|---:|---:|
| **Game total** | 100.00% | 1,590,156 / 1,590,156 | 3,060 / 3,060 functions | 0 |
| Main executable | 100.00% | 282,564 / 282,564 | 737 / 737 functions | 0 |
| Overlays | 100.00% | 1,307,592 / 1,307,592 | 2,323 / 2,323 functions | 0 |
| [PsyQ 3.7](docs/files/psyq.md) | 92.93% | 93,504 / 100,616 | 164 / 232 objects | 68 |
| Other library code | 76.75% | 9,772 / 12,732 | 9 / 15 ranges | 6 |

### Regional builds

All regional executables and overlays rebuild byte-for-byte from shared C sources (287 unique retail binaries across USA, Japan, and Europe). Game code totals count shared area code once and exclude PsyQ library code.

| Release | Boot serial | C coverage | Game code bytes | Binaries in C |
|---|---|---:|---:|---:|
| Japan | `SLPS_011.44` | 100.00% | 1,525,376 / 1,525,376 | 25 / 25 |
| Europe (En, Fr, De, It, Nl) | `SCES_013.30` | 100.00% | 1,601,108 / 1,601,108 | 235 / 235 |
| Europe (En, Es, Pt, Sv, Da) | `SCES_013.31` | 100.00% | 1,601,112 / 1,601,112 | 235 / 235 |

Each European disc has a unique boot launcher plus 9 language slots (`MAIN0.EXE`–`MAIN8.EXE` and 25 overlays each, identical between `SCES_013.30` and `SCES_013.31`).

[Disc preparation](docs/REGIONS.md) · [Comparison method and results](docs/REGION_FUNCTIONS.md) · [Regional PsyQ coverage](docs/files/psyq.md#regional-signatures)

<details>
<summary>US executable by source file</summary>

| Source file | C coverage | Functions matched | Bytes left |
|---|---:|---:|---:|
| `src/main_800163B0.c` | 100.00% | 2 / 2 | 0 |
| `src/main_80016A18.c` | 100.00% | 70 / 70 | 0 |
| `src/main_80019844.c` | 100.00% | 6 / 6 | 0 |
| `src/main_8001A51C.c` | 100.00% | 2 / 2 | 0 |
| `src/main_8001A774.c` | 100.00% | 32 / 32 | 0 |
| `src/main_8001E118.c` | 100.00% | 8 / 8 | 0 |
| `src/main_8001F158.c` | 100.00% | 38 / 38 | 0 |
| `src/main_80021340.c` | 100.00% | 10 / 10 | 0 |
| `src/main_800223E0.c` | 100.00% | 32 / 32 | 0 |
| `src/main_80022C08.c` | 100.00% | 97 / 97 | 0 |
| `src/main_8002B704.c` | 100.00% | 21 / 21 | 0 |
| `src/main_8002DA2C.c` | 100.00% | 13 / 13 | 0 |
| `src/main_8002EBC4.c` | 100.00% | 19 / 19 | 0 |
| `src/main_80030EF8.c` | 100.00% | 4 / 4 | 0 |
| `src/main_80031868.c` | 100.00% | 12 / 12 | 0 |
| `src/main_80032934.c` | 100.00% | 10 / 10 | 0 |
| `src/main_800338A8.c` | 100.00% | 1 / 1 | 0 |
| `src/main_80033964.c` | 100.00% | 4 / 4 | 0 |
| `src/main_800340FC.c` | 100.00% | 6 / 6 | 0 |
| `src/main_8003473C.c` | 100.00% | 48 / 48 | 0 |
| `src/main_8003B860.c` | 100.00% | 17 / 17 | 0 |
| `src/main_8003CE18.c` | 100.00% | 54 / 54 | 0 |
| `src/main_8003FC18.c` | 100.00% | 26 / 26 | 0 |
| `src/main_8004117C.c` | 100.00% | 46 / 46 | 0 |
| `src/main_800459E0.c` | 100.00% | 5 / 5 | 0 |
| `src/main_80045D0C.c` | 100.00% | 53 / 53 | 0 |
| `src/main_800505B0.c` | 100.00% | 73 / 73 | 0 |
| `src/main_8005788C.c` | 100.00% | 2 / 2 | 0 |
| `src/main_80057C74.c` | 100.00% | 26 / 26 | 0 |

</details>

<details>
<summary>US overlays and shared code</summary>

| Overlay | C coverage | Functions matched | Bytes left |
|---|---:|---:|---:|
| Shared area code | 100.00% | 306 / 306 | 0 |
| dspsub | 100.00% | 41 / 41 | 0 |
| dspsub2 | 100.00% | 31 / 31 | 0 |
| dspsub3 | 100.00% | 28 / 28 | 0 |
| gover | 100.00% | 7 / 7 | 0 |
| info | 100.00% | 52 / 52 | 0 |
| info2 | 100.00% | 193 / 193 | 0 |
| info3 | 100.00% | 53 / 53 | 0 |
| optsub00 | 100.00% | 27 / 27 | 0 |
| x00 | 100.00% | 236 / 236 | 0 |
| x01 | 100.00% | 243 / 243 | 0 |
| x02 | 100.00% | 33 / 33 | 0 |
| x03 | 100.00% | 220 / 220 | 0 |
| x04 | 100.00% | 199 / 199 | 0 |
| x05 | 100.00% | 16 / 16 | 0 |
| x06 | 100.00% | 48 / 48 | 0 |
| x08 | 100.00% | 1 / 1 | 0 |
| x09 | 100.00% | 145 / 145 | 0 |
| x10 | 100.00% | 176 / 176 | 0 |
| x11 | 100.00% | 31 / 31 | 0 |
| x13 | 100.00% | 13 / 13 | 0 |
| x14 | 100.00% | 125 / 125 | 0 |
| x16 | 100.00% | 37 / 37 | 0 |
| x17 | 100.00% | 30 / 30 | 0 |
| x18 | 100.00% | 31 / 31 | 0 |
| x19 | 100.00% | 1 / 1 | 0 |

</details>

_Last updated: 2026-12-25_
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

`make` should end with `build/SCUS_942.36: OK` and `make overlays` with `overlay <name>: OK` for every overlay. To check a single function, run `python3 tools/cctest.py src/<file>.c func_XXXXXXXX`.

### 6. Regional builds (Japan and Europe)

Prepare your Japanese (`SLPS_011.44`) and/or European (`SCES_013.30`, `SCES_013.31`) disc images into `disc/regions/` (see [docs/REGIONS.md](docs/REGIONS.md)), then build and verify them byte-for-byte:

```bash
python3 tools/region_build.py jp --split --all -j 8
```

```bash
make -j8 eu-boot
for r in eu0 eu1 eu2 eu3 eu4 eu5 eu6 eu7 eu8; do python3 tools/region_build.py "$r" --split --all -j 8 || break; done
```

Contributing: start with [AGENTS.md](AGENTS.md) and [docs/](docs/README.md).
