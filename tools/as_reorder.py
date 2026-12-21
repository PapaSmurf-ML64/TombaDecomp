#!/usr/bin/env python3
"""Minimal filter for GCC 2.7.2 MIPS assembly assembled in reorder mode.

Used only for the specific src/psyq/extra/ ranges listed in config/reorder_srcs.txt
that were originally assembled with a MIPS reorder-mode assembler rather than
aspsx 2.56 (maspsx). Preserves `.set reorder` while normalizing R3000 `move`
encoding (`addu`) and `.rodata` section naming for modern GNU as.
"""
import re
import sys

MOVE_RE = re.compile(r'^(\s*)move\s+(\$\w+)\s*,\s*(\$\w+)(\s*(?:#.*)?)$')


def main():
    for line in sys.stdin:
        if line == '\t.rdata\n':
            sys.stdout.write('\t.section .rodata\n')
            continue
        m = MOVE_RE.match(line)
        if m:
            sys.stdout.write(f'{m.group(1)}addu\t{m.group(2)},{m.group(3)},$0{m.group(4)}\n')
            continue
        sys.stdout.write(line)


if __name__ == '__main__':
    main()
