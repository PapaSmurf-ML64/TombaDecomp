#!/usr/bin/env python3
"""Compare every C routine in the split US library objects and verify byte totals."""
import re
import subprocess
import sys
from pathlib import Path

if __package__:
    from .update_readme import main_segments, psyq_progress
else:
    from update_readme import main_segments, psyq_progress

ROOT = Path(__file__).resolve().parents[1]


def inventory(root):
    tasks = []
    sizes = {False: 0, True: 0}
    for kind, name, length in main_segments(root):
        if kind != 'c' or not name.startswith('psyq/'):
            continue
        source = Path('src') / (name + '.c')
        text = re.sub(r'/\*.*?\*/|//[^\n]*', '', (root / source).read_text(), flags=re.S)
        pending = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', text))
        # The split includes macro-generated functions that a C source regex misses.
        symbols = {}
        for path in sorted((root / 'asm/nonmatchings' / name).glob('*.s')):
            match = re.search(r'^nonmatching (\w+), (0x[\da-fA-F]+)', path.read_text(), re.M)
            if not match or match[1] != path.stem:
                raise ValueError(f'Invalid split metadata in {path}')
            symbols[path.stem] = int(match[2], 16)
        if sum(symbols.values()) != length or pending.difference(symbols):
            raise ValueError(f'Check split for {name} against the current configuration')
        for symbol, size in symbols.items():
            if symbol not in pending:
                tasks.append((source, symbol))
                sizes[name.startswith('psyq/extra/')] += size
    if not tasks:
        raise ValueError('No library C routines found')
    for extra, size in sizes.items():
        if size != psyq_progress(root, extra)[2]:
            raise ValueError(f'Library bytes disagree with progress for extra={extra}')
    return tasks


def main():
    try:
        tasks = inventory(ROOT)
    except (OSError, ValueError) as error:
        sys.exit(str(error))
    failed = 0
    for source, symbol in tasks:
        result = subprocess.run([sys.executable, 'tools/cctest.py', source, symbol],
                                cwd=ROOT, stdout=subprocess.PIPE, text=True)
        if result.returncode or not result.stdout.rstrip().endswith(': MATCH'):
            print(f'Failed comparison in {source} for {symbol}', file=sys.stderr)
            failed += 1
    print(f'{len(tasks) - failed}/{len(tasks)} library C routines matched')
    return int(bool(failed))


if __name__ == '__main__':
    sys.exit(main())
