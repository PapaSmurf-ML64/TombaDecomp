#!/usr/bin/env python3
"""Generate the text-section subsegments of scus_942.36.yaml.

- PsyQ 3.7 library objects with a unique signature match become their own
  segment (psyq/<LIB>/<OBJ>) at the original object boundaries. The
  `c` type includes partially matched objects with INCLUDE_ASM stubs.
- Game code is split into `c` segments at GAME_BOUNDARIES (derived from
  which functions reference each rodata chunk; refine as files are learned).
- Other library ranges retain their start address and are tracked separately.

Usage: gen_segments.py  (rewrites the block between the GEN markers)
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
VRAM, ROM = 0x80010000, 0x800
TEXT_START, TEXT_END = 0x800163B0, 0x80076E38

GAME_BOUNDARIES = [
    0x800163B0, 0x80019844, 0x8001A51C,
    0x8001A774, 0x8001E118, 0x8001F158, 0x80021340, 0x800223E0,
    0x80022C08, 0x8002B704,
    0x8002EBC4, 0x80030EF8, 0x80031868,
    0x80032934, 0x800338A8, 0x80033964, 0x800340FC, 0x8003473C,
    0x8003B860, 0x8003CE18,
    0x8003FC18, 0x8004117C, 0x800459E0,
    0x80045D0C, 0x800505B0,
    0x8005788C, 0x80057C74,
]


# Keep this explicit so regeneration works with src/ moved aside for splat.
PSYQ_C = {
    'psyq/extra/range_8005B4CC',
    'psyq/extra/range_800689FC',
    'psyq/extra/range_80068B68',
    'psyq/extra/range_80068EAC',
    'psyq/extra/range_80068FF0',
    'psyq/extra/range_80069058',
    'psyq/extra/range_800692A4',
    'psyq/extra/range_800692E8',
    'psyq/extra/range_800699D0',
    'psyq/extra/range_80069A60',
    'psyq/extra/range_80069AAC',
    'psyq/extra/range_80069B4C',
    'psyq/extra/range_80069C98',
    'psyq/extra/range_80069CD0',
    'psyq/extra/range_80069DA4',
    'psyq/extra/range_80069E4C',
    'psyq/extra/range_8006A0C0',
    'psyq/extra/range_8006A128',
    'psyq/extra/range_8006A20C',
    'psyq/extra/range_8006A2A4',
    'psyq/extra/range_8006A40C',
    'psyq/extra/range_8006A9EC',
    'psyq/extra/range_8006AB4C',
    'psyq/extra/range_8006ACA8',
    'psyq/extra/range_8006AFF0',
    'psyq/extra/range_8006B04C',
    'psyq/extra/range_8006B3B8',
    'psyq/extra/range_8006B494',
    'psyq/extra/range_8006B4CC',
    'psyq/extra/range_8006B4EC',
    'psyq/extra/range_8006BA8C',
    'psyq/extra/range_8006D520',
    'psyq/extra/range_8006D56C',
    'psyq/extra/range_8006E048',
    'psyq/extra/range_8006E4F0',
    'psyq/extra/range_8006E5F4',
    'psyq/extra/range_8006E628',
    'psyq/extra/range_8006EEF8',
    'psyq/extra/range_80070864',
    'psyq/extra/range_80070C80',
    'psyq/extra/range_80073AF0',
    'psyq/extra/range_800740B4',
    'psyq/libc/memmove',
    'psyq/libc/sprintf',
    'psyq/libc2/bcopy',
    'psyq/libc2/bzero',
    'psyq/libc2/ctype',
    'psyq/libc2/memchr',
    'psyq/libc2/memcpy',
    'psyq/libc2/memset',
    'psyq/libc2/printf',
    'psyq/libc2/prnt',
    'psyq/libc2/putchar',
    'psyq/libc2/puts',
    'psyq/libc2/rand',
    'psyq/libc2/strcat',
    'psyq/libc2/strcmp',
    'psyq/libc2/strcpy',
    'psyq/libc2/strlen',
    'psyq/libc2/strncat',
    'psyq/libc2/strncpy',
    'psyq/libc2/strstr',
    'psyq/libcard/card',
    'psyq/libcard/init',
    'psyq/libcd/bios',
    'psyq/libcd/c_002',
    'psyq/libcd/c_003',
    'psyq/libcd/c_004',
    'psyq/libcd/c_005',
    'psyq/libcd/c_007',
    'psyq/libcd/c_008',
    'psyq/libcd/c_009',
    'psyq/libcd/c_010',
    'psyq/libcd/c_011',
    'psyq/libcd/cdread',
    'psyq/libcd/cdread2',
    'psyq/libcd/cdrom',
    'psyq/libcd/event',
    'psyq/libcd/sys',
    'psyq/libetc/intr',
    'psyq/libetc/intr_dma',
    'psyq/libetc/intr_vb',
    'psyq/libetc/vmode',
    'psyq/libetc/vsync',
    'psyq/libgpu/ext',
    'psyq/libgpu/prim',
    'psyq/libgpu/sys',
    'psyq/libgpu/tmd',
    'psyq/libgs/gs_013',
    'psyq/libgte/cor_05',
    'psyq/libgte/fog_01',
    'psyq/libgte/geo_00',
    'psyq/libgte/geo_01',
    'psyq/libgte/ratan',
    'psyq/libpress/libpress',
    'psyq/libsnd/cc_0',
    'psyq/libsnd/cc_10',
    'psyq/libsnd/cc_100',
    'psyq/libsnd/cc_101',
    'psyq/libsnd/cc_121',
    'psyq/libsnd/cc_6',
    'psyq/libsnd/cc_64',
    'psyq/libsnd/cc_7',
    'psyq/libsnd/cc_91',
    'psyq/libsnd/cc_98',
    'psyq/libsnd/cc_99',
    'psyq/libsnd/ccadsr',
    'psyq/libsnd/cres',
    'psyq/libsnd/de_0',
    'psyq/libsnd/de_1',
    'psyq/libsnd/de_10',
    'psyq/libsnd/de_11',
    'psyq/libsnd/de_12',
    'psyq/libsnd/de_13',
    'psyq/libsnd/de_14',
    'psyq/libsnd/de_16',
    'psyq/libsnd/de_2',
    'psyq/libsnd/de_3',
    'psyq/libsnd/de_4',
    'psyq/libsnd/de_5',
    'psyq/libsnd/de_6',
    'psyq/libsnd/de_7',
    'psyq/libsnd/de_8',
    'psyq/libsnd/de_9',
    'psyq/libsnd/decres',
    'psyq/libsnd/midibend',
    'psyq/libsnd/midicc',
    'psyq/libsnd/midimeta',
    'psyq/libsnd/midinote',
    'psyq/libsnd/midiprog',
    'psyq/libsnd/midiread',
    'psyq/libsnd/miditime',
    'psyq/libsnd/next',
    'psyq/libsnd/pause',
    'psyq/libsnd/playmode',
    'psyq/libsnd/replay',
    'psyq/libsnd/seqinit',
    'psyq/libsnd/sscall',
    'psyq/libsnd/ssclose',
    'psyq/libsnd/ssend',
    'psyq/libsnd/ssinit',
    'psyq/libsnd/ssloop',
    'psyq/libsnd/ssopenq',
    'psyq/libsnd/ssplay',
    'psyq/libsnd/sssmv',
    'psyq/libsnd/ssstart',
    'psyq/libsnd/ssstop',
    'psyq/libsnd/sstable',
    'psyq/libsnd/sstick',
    'psyq/libsnd/ssvol',
    'psyq/libsnd/tempo',
    'psyq/libsnd/ut_cp',
    'psyq/libsnd/ut_gpa',
    'psyq/libsnd/ut_gva',
    'psyq/libsnd/ut_keyv',
    'psyq/libsnd/ut_rdel',
    'psyq/libsnd/ut_rdep',
    'psyq/libsnd/ut_rev',
    'psyq/libsnd/ut_rfb',
    'psyq/libsnd/ut_sva',
    'psyq/libsnd/vm_aloc1',
    'psyq/libsnd/vm_aloc2',
    'psyq/libsnd/vm_don',
    'psyq/libsnd/vm_f',
    'psyq/libsnd/vm_init',
    'psyq/libsnd/vm_key',
    'psyq/libsnd/vm_n2p',
    'psyq/libsnd/vm_no1',
    'psyq/libsnd/vm_noff',
    'psyq/libsnd/vm_nowof',
    'psyq/libsnd/vm_nowon',
    'psyq/libsnd/vm_pb',
    'psyq/libsnd/vm_seq',
    'psyq/libsnd/vm_stav',
    'psyq/libsnd/vm_vol',
    'psyq/libsnd/vm_vsu',
    'psyq/libsnd/vs_mono',
    'psyq/libsnd/vs_srv',
    'psyq/libsnd/vs_vab',
    'psyq/libsnd/vs_vfb',
    'psyq/libsnd/vs_vh',
    'psyq/libspu/s_crwa',
    'psyq/libspu/s_dcb',
    'psyq/libspu/s_ini',
    'psyq/libspu/s_it',
    'psyq/libspu/s_itc',
    'psyq/libspu/s_m_f',
    'psyq/libspu/s_m_init',
    'psyq/libspu/s_m_int',
    'psyq/libspu/s_m_m',
    'psyq/libspu/s_m_util',
    'psyq/libspu/s_q',
    'psyq/libspu/s_r',
    'psyq/libspu/s_rrwa',
    'psyq/libspu/s_sav',
    'psyq/libspu/s_sca',
    'psyq/libspu/s_sk',
    'psyq/libspu/s_snv',
    'psyq/libspu/s_sr',
    'psyq/libspu/s_sra',
    'psyq/libspu/s_srd',
    'psyq/libspu/s_srmp',
    'psyq/libspu/s_srv',
    'psyq/libspu/s_stsa',
    'psyq/libspu/spu',
    'psyq/libspu/sr_gaks',
}


# Exclusive ends for C runs that cover only part of an unnamed range.
# A trailing gap, including any alignment padding, stays in the original split.
EXTRA_ENDS = {
    0x8005B4CC: 0x8005B768,
    0x800689FC: 0x80068B68,
    0x80068B68: 0x80068EA4,
    0x80068EAC: 0x80068FF0,
    0x80068FF0: 0x80069058,
    0x80069058: 0x800692A4,
    0x800692A4: 0x800692E8,
    0x800692E8: 0x800699D0,
    0x800699D0: 0x80069A60,
    0x80069A60: 0x80069A88,
    0x80069AAC: 0x80069B4C,
    0x80069B4C: 0x80069C98,
    0x80069C98: 0x80069CD0,
    0x80069CD0: 0x80069DA4,
    0x80069DA4: 0x80069E4C,
    0x80069E4C: 0x8006A0C0,
    0x8006A0C0: 0x8006A128,
    0x8006A128: 0x8006A20C,
    0x8006A20C: 0x8006A2A4,
    0x8006A2A4: 0x8006A400,
    0x8006A40C: 0x8006A5E4,
    0x8006A9EC: 0x8006AB4C,
    0x8006AB4C: 0x8006ABB4,
    0x8006ACA8: 0x8006AD74,
    0x8006AFF0: 0x8006B048,
    0x8006B04C: 0x8006B080,
    0x8006B3B8: 0x8006B494,
    0x8006B494: 0x8006B4C0,
    0x8006B4CC: 0x8006B4EC,
    0x8006B4EC: 0x8006B58C,
    0x8006E4F0: 0x8006E5F4,
    0x8006E5F4: 0x8006E628,
    0x8006E628: 0x8006E65C,
}


def add_extra_cuts(cuts, lib_start):
    for start, end in sorted(EXTRA_ENDS.items()):
        name = f'psyq/extra/range_{start:08X}'
        base = max(addr for addr in cuts if addr <= start)
        limit = min(addr for addr in cuts if addr > start)
        if (name not in PSYQ_C or start < lib_start or cuts[base][1] is not None
                or not start < end <= limit or (start | end) % 4):
            raise ValueError(f'invalid extra library range {name}')
        cuts[start] = ('c', name)
        cuts.setdefault(end, ('asm', None))


def lib_objects():
    from psyq_match import load, scan
    body = load(os.path.join(ROOT, 'expected', 'SCUS_942.36'))
    objs = []
    for (lib, obj), (ms, o) in scan(body, os.path.join(ROOT, 'tools', 'ext', 'sigs', '370')).items():
        if len(ms) != 1:
            continue
        start = VRAM + ms[0]
        end = start + len(o['sig'].split())
        if TEXT_START <= start and end <= TEXT_END:
            objs.append((start, end, f"psyq/{lib.split('.')[0].lower()}/{obj.split('.')[0].lower()}"))
    objs.sort()
    # drop overlaps (keep the earlier/larger match)
    out = []
    for s, e, n in objs:
        if out and s < out[-1][1]:
            continue
        out.append((s, e, n))
    return out


def main():
    libs = lib_objects()
    lib_start = min(s for s, _, _ in libs if s >= GAME_BOUNDARIES[-1])
    cuts = {}  # vram -> (type, name)
    for b in GAME_BOUNDARIES:
        if b < lib_start:
            cuts[b] = ('c', f'main_{b:08X}')
    for s, e, n in libs:
        cuts[s] = ('c' if n in PSYQ_C else 'asm', n)
        if e not in cuts:
            cuts[e] = ('asm', None)
    add_extra_cuts(cuts, lib_start)
    lines = []
    for a in sorted(cuts):
        if a >= TEXT_END:
            continue
        kind, name = cuts[a]
        if name is None:
            if a < lib_start:
                # a lib object embedded in game code: resume game code as C
                kind, name = 'c', f'main_{a:08X}'
            else:
                extra = f'psyq/extra/range_{a:08X}'
                if extra in PSYQ_C:
                    kind, name = 'c', extra
                else:
                    name = f'asm_{a:08X}'
        lines.append(f'      - [0x{a - VRAM + ROM:X}, {kind}, {name}]')
    y = open(os.path.join(ROOT, 'scus_942.36.yaml')).read()
    new = '      # GEN-TEXT-BEGIN\n' + '\n'.join(lines) + '\n      # GEN-TEXT-END\n'
    if '# GEN-TEXT-BEGIN' in y:
        y = re.sub(r'      # GEN-TEXT-BEGIN\n.*?      # GEN-TEXT-END\n', new, y, flags=re.S)
    else:
        y = y.replace('      - [0x6BB0, asm]\n', new)
    open(os.path.join(ROOT, 'scus_942.36.yaml'), 'w').write(y)
    print(f'{len(lines)} text segments ({sum(1 for l in lines if ", c," in l)} C, '
          f'{len(libs)} library objects); library code starts at 0x{lib_start:08X}')


main()
