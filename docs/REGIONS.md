# Preparing regional discs

Use your own disc images for local comparison. The normal US build still
reads `expected/` as described in the [setup guide](../README.md).
`tools/regions.py` runs independently of the build and leaves those inputs
alone. Keep the images, extracted files and manifests under the ignored
`disc/` directory.

## Prepare and verify

Run from the repository root with one or more image paths. For CHDs, install
`chdman` on your PATH. The raw image reader uses Python's standard library.
Pass the data track itself for BIN/CUE sets.

```sh
python3 tools/regions.py disc/*.chd
python3 tools/regions.py disc/tomba.bin
python3 tools/regions.py --output disc/check disc/japan.iso
```

Each CHD passes through `chdman verify` and then `chdman extractcd`. The
temporary CUE and BIN are removed after each disc. Allow about 500 MiB of
temporary space for the largest disc. Set `TMPDIR` to choose the temporary
volume. The reader supports ISO9660 data starting at sector zero in a
2048-byte ISO or a raw 2352-byte track with a 16- or 24-byte sector header.

The tool identifies the release from the BOOT path in `SYSTEM.CNF`. It
checks the PS-X EXE signature of every selected executable and requires the
full set of overlay filenames for that serial. Each release is staged in
the output directory and published after successful extraction. The default
layout is shown below.

```text
disc/regions/<serial>/
    <serial>          boot executable
    EXE/MAINn.EXE     European discs only
    SYSTEM/*.BIN      overlays
    manifest.json     local inventory
```

The manifest records the serial, total file count, executable and overlay
counts, and a map from each relative filename to its size in bytes and SHA-1.
The counts exclude the manifest itself. Rerunning the command compares the
fresh output against the existing files and manifest. A missing or changed
file causes an error without overwriting the directory. Use a separate
`--output` directory to investigate a difference. Passing both European
discs in one invocation also compares every corresponding main executable
and overlay byte for byte.

## Disc inventory

| Disc | Boot serial | Boot bytes | Additional mains | Overlays | Overlay bytes |
| --- | --- | ---: | ---: | ---: | ---: |
| Ore! Tomba (Japan) | SLPS_011.44 | 583,680 | 0 | 24 | 4,522,148 |
| Tomba! (USA) | SCUS_942.36 | 559,104 | 0 | 25 | 4,945,916 |
| Tombi! (Europe, En/Fr/De/It/Nl) | SCES_013.30 | 651,264 | 9 | 225 | 44,644,620 |
| Tombi! (Europe, En/Es/Pt/Sv/Da) | SCES_013.31 | 651,264 | 9 | 225 | 44,644,620 |

The Japanese disc lacks the US `GOVER.BIN` file. Both have the same 17
area numbers, 00–06, 08–11, 13, 14 and 16–19. The US boot and all 25 US
overlays matched the local build reference files.

## European slots

Each European disc contains `EXE/MAIN0.EXE` through `EXE/MAIN8.EXE`,
each 561,152 bytes. A scan of every file on all four discs found PS-X EXE
headers only in the boot files and these nine files on each European disc.
The two European boot executables differ. All nine corresponding main pairs
and all 225 corresponding overlay pairs are identical. Within one European
disc the nine mains are distinct.

Each slot from 0 through 8 has a 25-file overlay set. Insert the digit after
the first character of a US overlay stem, then keep at most eight characters.
The slot number alone does not establish a language.

| US filename | Slot 0 | Slot 8 |
| --- | --- | --- |
| DSPSUB2.BIN | D0SPSUB2.BIN | D8SPSUB2.BIN |
| GOVER.BIN | G0OVER.BIN | G8OVER.BIN |
| INFO3.BIN | I0NFO3.BIN | I8NFO3.BIN |
| OPTSUB00.BIN | O0PTSUB0.BIN | O8PTSUB0.BIN |
| X19.BIN | X019.BIN | X819.BIN |

There are 223 distinct overlay contents per European disc. `G4OVER.BIN`
matches `G5OVER.BIN`, and `G6OVER.BIN` matches `G8OVER.BIN`. The tool
retains every filename so all nine sets can be addressed independently.

Run `python3 -m unittest tools.test_regions` for regression tests using
invented images. The tests require neither the discs nor `chdman`.
