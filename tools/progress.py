#!/usr/bin/env python3
"""Report decompilation progress for game code (src/*.c), by functions and bytes."""
import glob, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
total_n = total_b = done_n = done_b = 0
for c in sorted(glob.glob(os.path.join(ROOT, 'src', '*.c'))):
    seg = os.path.basename(c)[:-2]
    src = open(c).read()
    pending = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', src))
    for s in glob.glob(os.path.join(ROOT, 'asm', 'nonmatchings', seg, '*.s')):
        m = re.search(r'nonmatching (\w+), 0x([0-9A-Fa-f]+)', open(s).read())
        if not m:
            continue
        size = int(m.group(2), 16)
        total_n += 1; total_b += size
        if m.group(1) not in pending:
            done_n += 1; done_b += size
print(f'game code: {done_n}/{total_n} functions, {done_b}/{total_b} bytes '
      f'({100 * done_b / max(total_b, 1):.2f}%) decompiled')
