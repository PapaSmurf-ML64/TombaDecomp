# Documentation

- `files/<source>.md`: one page per `src/*.c` file. What the module does, its
  data structures, and what each decompiled function does. Kept by whoever owns
  that source file.
- `MATCHING.md`: matching techniques and compiler quirks found while
  decompiling (GCC 2.7.2 + aspsx 2.56). Add a dated bullet per discovery.

Code itself is documented inline: every decompiled function gets a short
comment saying what it does, and struct fields get names/comments as they
become understood (`unkXX` until then).
