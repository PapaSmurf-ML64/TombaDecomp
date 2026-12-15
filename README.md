# TombaDecomp

Work-in-progress matching decompilation of Tomba! (USA, SCUS-94236).

## Decompilation progress

<!-- STATUS-BEGIN -->
![Code matched](https://img.shields.io/badge/code-30.30%25-blue) ![Functions matched](https://img.shields.io/badge/functions-1769%2F3052-blue)

| Scope | Matched code | Bytes matched | Functions matched |
|---|---|---:|---:|
| **Overall** | `██████░░░░░░░░░░░░░░` 30.30% | 480,652 / 1,586,556 | 1,769 / 3,052 |
| **Main executable** | `█████████░░░░░░░░░░░` 45.75% | 129,264 / 282,564 | 558 / 737 |
| **Overlays** | `█████░░░░░░░░░░░░░░░` 26.95% | 351,388 / 1,303,992 | 1,211 / 2,315 |

Progress measures matched game-code bytes. PsyQ 3.7 library code (~112 KB from 0x8005B38C) is excluded, and shared area-overlay code counts once.

All 25 configured overlay images rebuild byte-identically.

### Main executable by file

| File | Matched code | Functions | Bytes left |
|---|---|---:|---:|
| `src/main_8004117C.c` | `███░░░░░░░░░░░░░░░░░` 16.11% | 82 / 179 | 77,948 |
| `src/main_80022C08.c` | `█████░░░░░░░░░░░░░░░` 25.27% | 59 / 97 | 26,588 |
| `src/main_8001A774.c` | `█████████░░░░░░░░░░░` 45.55% | 99 / 120 | 18,480 |
| `src/main_80033964.c` | `█████░░░░░░░░░░░░░░░` 24.51% | 40 / 58 | 24,540 |
| `src/main_8002EBC4.c` | `████████████████░░░░` 78.74% | 34 / 35 | 3,344 |
| `src/main_80016A18.c` | `███████████████████░` 94.27% | 76 / 78 | 900 |
| `src/main_80057C74.c` | `██████████████████░░` 89.36% | 24 / 26 | 1,500 |
| `src/main_8002B704.c` | `████████████████████` 100.00% | 34 / 34 | 0 |
| `src/main_8003CE18.c` | `████████████████████` 100.00% | 54 / 54 | 0 |
| `src/main_8003B860.c` | `████████████████████` 100.00% | 17 / 17 | 0 |
| `src/main_8003FC18.c` | `████████████████████` 100.00% | 26 / 26 | 0 |
| `src/main_80032934.c` | `████████████████████` 100.00% | 10 / 10 | 0 |
| `src/main_800163B0.c` | `████████████████████` 100.00% | 2 / 2 | 0 |
| `src/main_800338A8.c` | `████████████████████` 100.00% | 1 / 1 | 0 |

### Progress by overlay

| Overlay | Matched code | Functions | Bytes left |
|---|---|---:|---:|
| `area common (x00..x19)` | `██░░░░░░░░░░░░░░░░░░` 8.77% | 114 / 301 | 158,832 |
| `x01` | `██░░░░░░░░░░░░░░░░░░` 9.34% | 81 / 242 | 139,264 |
| `x00` | `██░░░░░░░░░░░░░░░░░░` 8.59% | 74 / 235 | 126,360 |
| `x03` | `███░░░░░░░░░░░░░░░░░` 16.64% | 98 / 219 | 101,324 |
| `x10` | `███░░░░░░░░░░░░░░░░░` 13.87% | 75 / 176 | 86,852 |
| `info2` | `████████░░░░░░░░░░░░` 40.05% | 132 / 193 | 53,620 |
| `x09_event` | `███░░░░░░░░░░░░░░░░░` 16.20% | 29 / 67 | 32,248 |
| `dspsub` | `███████████░░░░░░░░░` 54.72% | 34 / 41 | 15,504 |
| `x06_sprite` | `███░░░░░░░░░░░░░░░░░` 16.07% | 17 / 35 | 23,756 |
| `x04_8011DCE0` | `███░░░░░░░░░░░░░░░░░` 15.27% | 24 / 52 | 23,840 |
| `info3` | `██████████░░░░░░░░░░` 48.88% | 36 / 53 | 13,636 |
| `info` | `████████░░░░░░░░░░░░` 40.27% | 36 / 52 | 15,484 |
| `x14_event` | `███░░░░░░░░░░░░░░░░░` 16.75% | 22 / 49 | 20,900 |
| `dspsub3` | `█████████████░░░░░░░` 66.55% | 26 / 28 | 7,568 |
| `x09_motion` | `████░░░░░░░░░░░░░░░░` 22.20% | 18 / 32 | 17,188 |
| `x04_8012B2B4` | `████████░░░░░░░░░░░░` 41.77% | 42 / 57 | 10,156 |
| `x04_80119B90` | `███░░░░░░░░░░░░░░░░░` 17.08% | 10 / 32 | 13,864 |
| `x04` | `░░░░░░░░░░░░░░░░░░░░` 0.19% | 1 / 15 | 16,572 |
| `x18_event` | `████████████████████` 100.00% | 25 / 25 | 0 |
| `x09` | `████████░░░░░░░░░░░░` 38.09% | 19 / 28 | 8,620 |
| `x14_80121DF0` | `█░░░░░░░░░░░░░░░░░░░` 5.31% | 3 / 17 | 10,476 |
| `x11_event` | `████████████████████` 100.00% | 22 / 22 | 0 |
| `x02_spawn` | `████████████████████` 100.00% | 7 / 7 | 0 |
| `dspsub2` | `█████████░░░░░░░░░░░` 47.18% | 14 / 16 | 5,312 |
| `x04_801267AC` | `████░░░░░░░░░░░░░░░░` 20.77% | 11 / 19 | 7,888 |
| `dspsub2_display` | `██████████░░░░░░░░░░` 48.72% | 10 / 15 | 4,820 |
| `optsub00` | `████████████████████` 100.00% | 27 / 27 | 0 |
| `x04_80124AC8` | `░░░░░░░░░░░░░░░░░░░░` 1.73% | 2 / 8 | 7,268 |
| `x17_event` | `████████████████████` 100.00% | 19 / 19 | 0 |
| `x14` | `██████░░░░░░░░░░░░░░` 31.76% | 10 / 21 | 4,848 |
| `x14_8011F7E0` | `███░░░░░░░░░░░░░░░░░` 14.26% | 3 / 14 | 5,916 |
| `x02_sprite` | `████████████████████` 100.00% | 10 / 10 | 0 |
| `x04_80128E90` | `███████░░░░░░░░░░░░░` 34.34% | 9 / 14 | 4,092 |
| `x05` | `████████████████████` 100.00% | 16 / 16 | 0 |
| `x16_event` | `████████████████████` 100.00% | 19 / 19 | 0 |
| `x09_sprite` | `███████████░░░░░░░░░` 54.46% | 8 / 11 | 2,532 |
| `x16` | `████████████████████` 100.00% | 18 / 18 | 0 |
| `x06` | `███████████████████░` 93.38% | 8 / 9 | 328 |
| `x13_display` | `████████████████████` 100.00% | 6 / 6 | 0 |
| `x11` | `████████████████████` 100.00% | 9 / 9 | 0 |
| `x13` | `████████████████████` 100.00% | 7 / 7 | 0 |
| `x14_path` | `█░░░░░░░░░░░░░░░░░░░` 3.79% | 1 / 7 | 3,760 |
| `x17_spawn` | `████████████████████` 100.00% | 8 / 8 | 0 |
| `x02_motion` | `████████████████████` 100.00% | 5 / 5 | 0 |
| `x09_spawn` | `█████████░░░░░░░░░░░` 46.87% | 4 / 7 | 1,696 |
| `gover` | `████████████████████` 100.00% | 7 / 7 | 0 |
| `x04_8012A6E8` | `█░░░░░░░░░░░░░░░░░░░` 5.70% | 1 / 2 | 2,848 |
| `x14_801212D4` | `░░░░░░░░░░░░░░░░░░░░` 0.00% | 0 / 4 | 2,844 |
| `x02_event` | `████████████████████` 100.00% | 6 / 6 | 0 |
| `x06_motion` | `████████████████████` 100.00% | 3 / 3 | 0 |
| `x14_spawn` | `█░░░░░░░░░░░░░░░░░░░` 4.78% | 1 / 6 | 2,388 |
| `x18` | `████████████████████` 100.00% | 6 / 6 | 0 |
| `x17_score` | `████████████████████` 100.00% | 2 / 2 | 0 |
| `x17` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x02` | `████████████████████` 100.00% | 2 / 2 | 0 |
| `x02_collision` | `████████████████████` 100.00% | 3 / 3 | 0 |
| `x14_8011EEE4` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x06_event` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x14_8011F2C4` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x14_8011F4A4` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x14_8011EC04` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x14_8011ED78` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x14_8011F158` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x14_8011F674` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x19` | `████████████████████` 100.00% | 1 / 1 | 0 |
| `x08` | `████████████████████` 100.00% | 1 / 1 | 0 |

_Last updated: 2026-12-14_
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
