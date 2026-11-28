# Documentation

- `files/<source>.md`: one page per `src/*.c` file. What the module does, its
  data structures, and what each decompiled function does. Kept by whoever owns
  that source file.
- `MATCHING.md`: matching techniques and compiler quirks found while
  decompiling (GCC 2.7.2 + aspsx 2.56). Add a dated bullet per discovery.

Code itself is documented inline: every decompiled function gets a short
comment saying what it does, and struct fields get names/comments as they
become understood (`unkXX` until then).


## Overlay verification

Run `make overlays` to check each overlay with a configuration in `overlays/`.
The target uses the generated linker scripts and compares each built binary
against the SHA-1 recorded in its YAML file. The command needs GNU awk for
symbol extraction. Run `make` separately to verify the main executable.

Overlay functions can share addresses across different images. Compare
individual instructions against the assembly under the corresponding
`asm/overlays/<name>/` directory and use the linked overlay checksum to
verify the complete image.
