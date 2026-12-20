#!/usr/bin/env python3
"""List or extract files from a PS1 disc image (raw 2352 or 2048 sectors).

Usage: iso_extract.py IMAGE list
       iso_extract.py IMAGE extract OUTDIR [PATTERN...]   (fnmatch on full path)
"""
import argparse
import fnmatch
from pathlib import Path
import struct
import sys


def open_image(path):
    f = open(path, 'rb')
    head = f.read(2352 * 17)
    for raw, off in ((2048, 0), (2352, 24), (2352, 16)):
        start = 16 * raw + off
        if head[start:start + 6] == b'\x01CD001':
            return f, raw, off
    f.close()
    raise ValueError('no ISO9660 PVD found')


def read(f, raw, off, lba, size):
    out = bytearray()
    while len(out) < size:
        f.seek(lba * raw + off)
        sector = f.read(2048)
        if len(sector) != 2048:
            raise ValueError(f'truncated image at sector {lba} reading {size} bytes')
        out += sector
        lba += 1
    return bytes(out[:size])


def extent(record):
    return struct.unpack_from('<I', record, 2)[0], struct.unpack_from('<I', record, 10)[0]


def files(f, raw, off):
    pvd = read(f, raw, off, 16, 2048)
    yield from walk(f, raw, off, *extent(pvd[156:190]))


def walk(f, raw, off, lba, size, prefix='', seen=None):
    if seen is None:
        seen = set()
    if lba in seen:
        raise ValueError(f'repeated directory at sector {lba}')
    seen.add(lba)
    data = read(f, raw, off, lba, size)
    i = 0
    while i < len(data):
        n = data[i]
        if n == 0:
            i = (i // 2048 + 1) * 2048
            continue
        rec = data[i:i + n]
        if len(rec) < 34 or len(rec) != n or 33 + rec[32] > n:
            raise ValueError(f'invalid directory record at sector {lba}, offset {i}')
        elba, esize = extent(rec)
        flags, nlen = rec[25], rec[32]
        name = rec[33:33 + nlen]
        i += n
        if name in (b'\x00', b'\x01'):
            continue
        name = name.decode('ascii').split(';')[0]
        if name in ('', '.', '..') or any(c in name for c in '/\\:\x00'):
            raise ValueError(f'unsafe ISO name {name!r}')
        path = prefix + name
        if flags & 2:
            yield from walk(f, raw, off, elba, esize, path + '/', seen)
        else:
            yield path, elba, esize


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('image')
    commands = parser.add_subparsers(dest='cmd', required=True)
    commands.add_parser('list')
    extract = commands.add_parser('extract')
    extract.add_argument('out', type=Path)
    extract.add_argument('patterns', nargs='*', default=['*'])
    args = parser.parse_args()
    f, raw, off = open_image(args.image)
    with f:
        entries = list(files(f, raw, off))
        if args.cmd == 'list':
            for name, lba, size in entries:
                print(f'{lba:7d} {size:9d} {name}')
            return
        for name, lba, size in entries:
            if not any(fnmatch.fnmatch(name, pattern) for pattern in args.patterns):
                continue
            dest = args.out
            for part in name.split('/'):
                dest /= part
                if dest.is_symlink():
                    raise ValueError(f'refusing symlink {dest}')
            data = read(f, raw, off, lba, size)
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(data)
            print('extracted', name)


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError) as exc:
        sys.exit(str(exc))
