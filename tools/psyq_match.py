#!/usr/bin/env python3
"""Match PsyQ library object signatures against a PS-X EXE.

Usage: psyq_match.py EXE SIGDIR [--version V --dump]
Scores each PsyQ version by matched objects; --dump prints per-object hits for one version.
"""
import json, os, re, sys

def load(exe):
    d = open(exe, 'rb').read()
    return d[0x800:]

def to_re(sig):
    parts = []
    for t in sig.split():
        parts.append(b'.' if t == '??' else re.escape(bytes([int(t, 16)])))
    return re.compile(b''.join(parts), re.S)

def scan(body, vdir):
    hits = {}
    for fn in sorted(os.listdir(vdir)):
        if not fn.endswith('.json'): continue
        lib = fn[:-5]
        for obj in json.load(open(os.path.join(vdir, fn))):
            sig = obj.get('sig', '').strip()
            if len(sig.split()) < 16: continue
            ms = [m.start() for m in to_re(sig).finditer(body) if m.start() % 4 == 0]
            if ms:
                hits[(lib, obj['name'])] = (ms, obj)
    return hits

def main():
    exe, sigdir = sys.argv[1], sys.argv[2]
    body = load(exe)
    if '--version' in sys.argv:
        v = sys.argv[sys.argv.index('--version') + 1]
        for (lib, name), (ms, obj) in sorted(scan(body, os.path.join(sigdir, v)).items(), key=lambda x: x[1][0][0]):
            labels = ','.join(l['name'] for l in obj['labels'] if not re.match(r'(loc|text|data)_', l['name']))
            print(f"{0x80010000+ms[0]:08X} {len(obj['sig'].split()):6d} {lib}:{name} {labels}")
        return
    for v in sorted(d for d in os.listdir(sigdir) if d.isdigit()):
        h = scan(body, os.path.join(sigdir, v))
        nbytes = sum(len(o['sig'].split()) for _, o in h.values())
        print(f"{v:>5}: {len(h):4d} objects, {nbytes:7d} bytes matched")

main()

def symbols(exe, vdir, text_lo, text_hi):
    """Yield (addr, name) for unique, in-text object matches."""
    body = load(exe)
    out = {}
    for (lib, objn), (ms, obj) in scan(body, vdir).items():
        if len(ms) != 1: continue
        base = 0x80010000 + ms[0]
        if not (text_lo <= base < text_hi): continue
        for l in obj['labels']:
            if re.match(r'(loc|text|data|bss)_', l['name']): continue
            out[base + l['offset']] = (l['name'], lib, objn)
    return out
