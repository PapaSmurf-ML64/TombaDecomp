# Style

Matching overrides everything here. When a file already has a consistent style, follow the file.

## Layout

* 4 spaces, no tabs. Braces on every `if`, `else`, loop and `case` body that spans more than one statement.
* Function opening brace on the same line as the signature (`void func_800E7D60(Obj *obj) {`). Older files that put it on the next line can stay that way.
* `Type *p`: the `*` goes with the name.
* `switch` on a state byte with `case 0:`, `case 1:` ... and a `break` per case, in the order the original tests them.

## Files

Order inside a `src/` file: includes, file-local typedefs, `extern` declarations, then functions in retail address order. Declarations used by only one function can sit directly above it. Keep every function in its address position, whether it is C or an `INCLUDE_ASM` stub.

## Names

* Unknown names stay `func_XXXXXXXX`, `D_XXXXXXXX`, `unkXX` (hex offset).
* Struct fields get real names once their meaning is clear; keep the offset in a comment.
* Shared structs live in `include/obj.h` (`Obj`, the game object) and `include/globals.h` (`SGameState`, `STask`, `GteMatrix`, ...). Don't add a file-local copy of a shared struct; module-local structs may use a module prefix.

## Comments

* `/* */` only (GCC 2.7.2 as configured here is C89).
* One purpose comment above each C function: what it does, in one or two lines. Prefix guesses with `Probably:`.
* Offsets in struct definitions: `u16 w; /* 0x08: map width in cells */`.
* Unmatched functions: `/* NONMATCHING notes: ... */` directly above the `INCLUDE_ASM`, on one line ([RULES.md](RULES.md), rule 7).

## Don't

* No decompiler leftovers (`undefined4`, `FUN_`, `in_v0`).
* No commented-out attempts left in the file; summarize them in the NONMATCHING note.
