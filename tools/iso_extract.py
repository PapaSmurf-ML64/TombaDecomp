#!/usr/bin/env python3
"""List or extract files from a PS1 disc image (raw 2352 or 2048 sectors).

Usage: iso_extract.py IMAGE list
       iso_extract.py IMAGE extract OUTDIR [PATTERN...]   (fnmatch on full path)
"""
import fnmatch, os, struct, sys

def open_image(path):
    f = open(path, 'rb')
    head = f.read(2352 * 17)
    if head[16 * 2048:16 * 2048 + 6] == b'\x01CD001':
        return f, 2048, 0
    if head[16 * 2352 + 24:16 * 2352 + 30] == b'\x01CD001':
        return f, 2352, 24
    sys.exit('no ISO9660 PVD found')

def read(f, raw, off, lba, size):
    out = bytearray()
    while len(out) < size:
        f.seek(lba * raw + off)
        out += f.read(2048)
        lba += 1
    return bytes(out[:size])

def walk(f, raw, off, lba, size, prefix=''):
    data = read(f, raw, off, lba, size)
    i = 0
    while i < len(data):
        n = data[i]
        if n == 0:
            i = (i // 2048 + 1) * 2048
            continue
        rec = data[i:i + n]
        elba, esize = struct.unpack_from('<I', rec, 2)[0], struct.unpack_from('<I', rec, 10)[0]
        flags, nlen = rec[25], rec[32]
        name = rec[33:33 + nlen]
        i += n
        if name in (b'\x00', b'\x01'):
            continue
        name = name.decode('ascii', 'replace').split(';')[0]
        path = prefix + name
        if flags & 2:
            yield from walk(f, raw, off, elba, esize, path + '/')
        else:
            yield path, elba, esize

def main():
    img, cmd = sys.argv[1], sys.argv[2]
    f, raw, off = open_image(img)
    pvd = read(f, raw, off, 16, 2048)
    root = pvd[156:156 + 34]
    rlba, rsize = struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0]
    files = list(walk(f, raw, off, rlba, rsize))
    if cmd == 'list':
        for p, l, s in files:
            print(f'{l:7d} {s:9d} {p}')
    elif cmd == 'extract':
        out, pats = sys.argv[3], sys.argv[4:] or ['*']
        for p, l, s in files:
            if any(fnmatch.fnmatch(p, pat) for pat in pats):
                dst = os.path.join(out, p)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                open(dst, 'wb').write(read(f, raw, off, l, s))
                print('extracted', p)

main()
