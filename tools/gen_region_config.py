#!/usr/bin/env python3
"""Generate regional splat configs and US-aliased symbol maps for JP and EU.

Uses compiled US object relocations, regional relocation maps (from
tools/region_functions.py --relocations), and PsyQ 3.70 signatures to map
US symbol names to their exact JP/EU addresses without symbol collisions.
"""
import argparse
import collections
import csv
import hashlib
import os
import pathlib
import re
import struct
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import psyq_match

CROSS = "mips64-linux-gnu-"
VRAM = 0x80010000
ROM = 0x800

REGIONS = {
    "jp": {
        "name": "SLPS_011.44",
        "basename": "slps_011.44",
        "serial": "SLPS_011.44",
        "slot": None,
        "target_rel": "disc/regions/SLPS_011.44/SLPS_011.44",
        "csv": "build/reloc-preview/SLPS_011.44.csv",
        "text_start": 0x651C,
        "psyq_start": 0x48C4C,
        "data_start": 0x61C2C,
        "file_end": 0x8E800,
        "ovl_vram": 0x800E9AF8,
        "common_text_start": 0x1D04,
        "common_text_end": 0x2A2AC,
        "area_start": 0x2B684,
        "define": "VERSION_JP",
    },
    "eu0": {
        "name": "MAIN0",
        "basename": "main0",
        "serial": "SCES_013.30",
        "slot": 0,
        "target_rel": "disc/regions/SCES_013.30/EXE/MAIN0.EXE",
        "csv": "build/reloc-preview/SCES_013.30-slot0.csv",
        "text_start": 0x6BF4,
        "psyq_start": 0x4C130,
        "data_start": 0x67BDC,
        "file_end": 0x89000,
        "ovl_vram": 0x800E7B28,
        "common_text_start": 0x1D98,
        "common_text_end": 0x2C9DC,
        "area_start": 0x2DE3C,
        "define": "VERSION_EU",
    },
}

# Verified non-auto overlay text boundaries where first/last US func differs in region.
OVL_BOUNDS_OVERRIDE = {
    "eu0": {
        "dspsub":   (0x794,   0x98B8),
        "dspsub2":  (0x27C,   0x50A4),
        "dspsub3":  (0x6EC,   0x69D8),
        "info2":    (0xB00,   0x16B54),
        "info3":    (0x454,   0x6C78),
        "optsub00": (0x50,    0x2188),
        "x06":      (0x2E1A0, 0x36F38),
    },
    "jp": {
        "dspsub":   (0x7B4,   0x94B8),
        "dspsub2":  (0x16C,   0x4770),
        "dspsub3":  (0x6FC,   0x6330),
        "info2":    (0xAB0,   0x16244),
        "optsub00": (0x4,     0xD84),
        "x00":      (0x2BF40, 0x4CE48),
        "x06":      (0x2B8C8, 0x34340),
        "x10":      (0x2BDBC, 0x43B20),
        "x13":      (0x2B7B8, 0x2D078),
        "x14":      (0x2B904, 0x38DC4),
        "x16":      (0x2B764, 0x2E50C),
        "x17":      (0x2B8C0, 0x2E81C),
    },
}


def parse_obj_relocs(obj_path):
    """Return {func_name: (sym_off, words, relocs)} for .text of obj_path."""
    dump = subprocess.check_output(
        [CROSS + "objdump", "-d", "-r", "-z", "--section=.text", str(obj_path)],
        text=True,
        env={**os.environ, "LC_ALL": "C"},
    )
    funcs = {}
    cur = None
    cur_addr = 0
    words = []
    relocs = []

    def flush():
        if cur is not None:
            funcs[cur] = (cur_addr, words[:], relocs[:])

    for line in dump.splitlines():
        m = re.match(r"^([0-9a-f]+) <(\w+)>:", line)
        if m:
            flush()
            cur = m.group(2)
            cur_addr = int(m.group(1), 16)
            words, relocs = [], []
            continue
        if cur is None:
            continue
        m = re.match(r"^\s+([0-9a-f]+):\s+([0-9a-f]{8})\s", line)
        if m:
            words.append(int(m.group(2), 16))
            relocs.append(None)
            continue
        r = re.match(r"^\s+[0-9a-f]+:\s+(R_MIPS_\w+)\s+(\S+)", line)
        if r and relocs:
            relocs[-1] = (r.group(1), r.group(2))
    flush()
    return funcs


def load_us_main_sym_types():
    """Return {sym: kind_char} from US build/scus_942.36.elf via nm."""
    out = subprocess.check_output(
        [CROSS + "nm", str(ROOT / "build" / "scus_942.36.elf")],
        text=True,
        env={**os.environ, "LC_ALL": "C"},
    )
    syms = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3:
            addr = int(parts[0], 16)
            syms[parts[2]] = (parts[1], addr)
    return syms


def vote_from_image(rows, image, target_bin, vram_base, rom_off, objs_cache, votes,
                    main_only=False, ovl_vram=0x800E7388):
    data = pathlib.Path(target_bin).read_bytes()
    for r in rows:
        if r["us_file"] != image or not r["target_offset"]:
            continue
        src = r["source"]
        sym = r["symbol"]
        toff = int(r["target_offset"])
        t_vram = vram_base + toff - rom_off
        if not main_only or t_vram < ovl_vram:
            votes[sym][t_vram] += 100
        if src not in objs_cache:
            obj = ROOT / "build" / pathlib.Path(src).with_suffix(".o")
            if not obj.exists():
                objs_cache[src] = {}
            else:
                objs_cache[src] = parse_obj_relocs(obj)
        if sym not in objs_cache[src]:
            continue
        _, uwords, urelocs = objs_cache[src][sym]
        for k, rel in enumerate(urelocs):
            if not rel:
                continue
            kind, rsym = rel
            if rsym.startswith("."):
                continue
            tw, = struct.unpack_from("<I", data, toff + 4 * k)
            if kind == "R_MIPS_26":
                tgt = 0x80000000 | ((tw & 0x3FFFFFF) << 2)
                if not main_only or tgt < ovl_vram:
                    votes[rsym][tgt] += 1
            elif kind == "R_MIPS_HI16":
                # Pair with the NEXT LO16 for the same symbol (handles multi-LO16 safely
                # when paired cleanly; skip scratchpad 0x1F80xxxx).
                if rsym.startswith("D_1F80"):
                    continue
                pair = next(
                    (j for j in range(k + 1, len(urelocs)) if urelocs[j] == ("R_MIPS_LO16", rsym)),
                    None,
                )
                if pair is None:
                    continue
                u_hi = uwords[k] & 0xFFFF
                u_lo = uwords[pair] & 0xFFFF
                u_lo_s = u_lo - 0x10000 if u_lo & 0x8000 else u_lo
                u_add = ((u_hi << 16) + u_lo_s) & 0xFFFFFFFF
                if u_add >= 0x80000000:
                    u_add -= 0x100000000
                t_hi = tw & 0xFFFF
                tw_lo, = struct.unpack_from("<I", data, toff + 4 * pair)
                t_lo = tw_lo & 0xFFFF
                t_lo_s = t_lo - 0x10000 if t_lo & 0x8000 else t_lo
                t_addr = (((t_hi << 16) + t_lo_s) - u_add) & 0xFFFFFFFF
                if not (0x80010000 <= t_addr < 0x80200000):
                    continue
                if not main_only or t_addr < ovl_vram:
                    votes[rsym][t_addr] += 1


def interpolate_rows(rows):
    """Fill target_offset for unmapped rows sandwiched between identical displacements."""
    by_img = collections.defaultdict(list)
    for idx, r in enumerate(rows):
        by_img[r["us_file"]].append((int(r["us_offset"]), int(r["size"]), idx))
    filled = 0
    for img, lst in by_img.items():
        lst.sort()
        # Find anchors (rows with target_offset)
        anchors = []
        for pos, (uoff, sz, idx) in enumerate(lst):
            toff = rows[idx]["target_offset"]
            if toff != "":
                anchors.append((pos, uoff, int(toff)))
        for a, b in zip(anchors, anchors[1:]):
            pos0, u0, t0 = a
            pos1, u1, t1 = b
            if t0 - u0 == t1 - u1 and pos1 > pos0 + 1:
                delta = t0 - u0
                for pos in range(pos0 + 1, pos1):
                    uoff, sz, idx = lst[pos]
                    if rows[idx]["target_offset"] == "" and rows[idx]["status"] != "absent":
                        rows[idx]["target_offset"] = str(uoff + delta)
                        filled += 1
    return filled


def extract_main_symbol_map(reg_name):
    cfg = REGIONS[reg_name]
    rows = list(csv.DictReader(open(ROOT / cfg["csv"])))
    filled = interpolate_rows(rows)
    print(f"[{reg_name}] interpolated {filled} sandwiched functions")
    us_syms = load_us_main_sym_types()
    objs_cache = {}
    votes = collections.defaultdict(collections.Counter)

    # 1. Main executable relocations
    vote_from_image(
        rows, "SCUS_942.36", ROOT / cfg["target_rel"], VRAM, ROM,
        objs_cache, votes, main_only=True, ovl_vram=cfg["ovl_vram"],
    )

    # 2. All overlay relocations pointing into main (< ovl_vram)
    reg_root = ROOT / "disc" / "regions" / cfg["serial"]
    images = sorted({r["us_file"] for r in rows if r["us_file"] != "SCUS_942.36"})
    for img in images:
        tname = None
        for r in rows:
            if r["us_file"] == img and r["target_file"]:
                tname = r["target_file"]
                break
        if not tname:
            continue
        tpath = reg_root / tname
        if not tpath.exists():
            continue
        vote_from_image(
            rows, img, tpath, cfg["ovl_vram"], 0,
            objs_cache, votes, main_only=True, ovl_vram=cfg["ovl_vram"],
        )

    # 3. Resolve best address per symbol (ONLY symbols that exist in US main < 0x800E7388!)
    sym_to_addr = {}
    addr_to_syms = collections.defaultdict(list)
    for sym, ctr in votes.items():
        if sym not in us_syms or us_syms[sym][1] >= 0x800E7388:
            continue
        if sym.startswith("D_1F80"):
            continue
        # Only keep unambiguous majority winners
        mc = ctr.most_common(2)
        if len(mc) > 1 and mc[0][1] < 2 * mc[1][1]:
            continue
        addr = mc[0][0]
        if not (0x80010000 <= addr < cfg["ovl_vram"]):
            continue
        sym_to_addr[sym] = addr
        addr_to_syms[addr].append((sym, mc[0][1]))

    # Deduplicate same address (keep highest-voted / canonical symbol)
    final = {}
    for addr, lst in sorted(addr_to_syms.items()):
        # Prefer named symbols over D_/func_, then highest vote count
        lst.sort(key=lambda x: (x[0].startswith(("D_", "func_", "jtbl_")), -x[1], x[0]))
        best_sym = lst[0][0]
        final[best_sym] = addr
    return final, us_syms


def write_main_config(reg_name, sym_map, us_syms, extra_avoid=()):
    cfg = REGIONS[reg_name]
    target_path = ROOT / cfg["target_rel"]
    sha = hashlib.sha1(target_path.read_bytes()).hexdigest()
    out_dir = ROOT / "regions" / reg_name
    out_dir.mkdir(parents=True, exist_ok=True)
    build_dir = f"build/regions/{reg_name}"
    asm_dir = f"asm/regions/{reg_name}"
    vram_end = VRAM + cfg["file_end"] - ROM

    # Write symbol_addrs.txt
    sym_lines = [f"// US-aliased symbol addresses for {reg_name} ({cfg['name']})"]
    used_addrs = set(sym_map.values())
    for sym, addr in sorted(sym_map.items(), key=lambda kv: (kv[1], kv[0])):
        attrs = []
        is_func = sym.startswith("func_") or (sym in us_syms and us_syms[sym][0] in ("T", "t"))
        if is_func and (VRAM + cfg["text_start"] - ROM <= addr < VRAM + cfg["data_start"] - ROM):
            attrs.append("type:func")
        if addr >= vram_end:
            attrs.append("absolute:True")
        suffix = f" // {' '.join(attrs)}" if attrs else ""
        sym_lines.append(f"{sym} = 0x{addr:08X};{suffix}")

    for prefix_sym, addr, is_func in sorted(extra_avoid, key=lambda x: x[1]):
        if addr in used_addrs:
            continue
        attrs = []
        if is_func and (VRAM + cfg["text_start"] - ROM <= addr < VRAM + cfg["data_start"] - ROM):
            attrs.append("type:func")
        if addr >= vram_end:
            attrs.append("absolute:True")
        suffix = f" // {' '.join(attrs)}" if attrs else ""
        sym_lines.append(f"{prefix_sym} = 0x{addr:08X};{suffix}")

    (out_dir / "symbol_addrs.txt").write_text("\n".join(sym_lines) + "\n")

    yaml_text = f"""name: {cfg['name']}
sha1: {sha}
options:
  basename: {cfg['basename']}
  target_path: {cfg['target_rel']}
  elf_path: {build_dir}/{cfg['basename']}.elf
  base_path: ../..
  platform: psx
  compiler: PSYQ

  asm_path: {asm_dir}
  src_path: src
  build_path: {build_dir}

  ld_script_path: {build_dir}/{cfg['basename']}.ld
  ld_dependencies: False

  find_file_boundaries: False
  o_as_suffix: True
  use_legacy_include_asm: False
  generate_asm_macros_files: False

  section_order: [".rodata", ".text", ".data", ".bss"]

  symbol_addrs_path:
    - regions/{reg_name}/symbol_addrs.txt

  undefined_funcs_auto_path: {build_dir}/undefined_funcs_auto.txt
  undefined_syms_auto_path: {build_dir}/undefined_syms_auto.txt

  subalign: 2
  migrate_rodata_to_functions: True
  ld_align_section_vram_end: False
  ld_align_segment_vram_end: False

  string_encoding: ASCII
  data_string_encoding: ASCII
  rodata_string_guesser_level: 2
  data_string_guesser_level: 2
segments:
  - name: header
    type: header
    start: 0x0

  - name: main
    type: code
    start: 0x800
    vram: 0x80010000
    subsegments:
      - [0x800, rodata]
      - [0x{cfg['text_start']:X}, asm, game_all]
      - [0x{cfg['psyq_start']:X}, asm, psyq_all]
      - [0x{cfg['data_start']:X}, data]
  - [0x{cfg['file_end']:X}]
"""
    (out_dir / f"{cfg['basename']}.yaml").write_text(yaml_text)
    return out_dir / f"{cfg['basename']}.yaml"


def find_auto_label_collisions(asm_dir, sym_map, avoid_names, seen_avoid, prefix_tag):
    """Find auto-generated hex labels in .s files whose ACTUAL vram collides with a mapped name."""
    new_col = []
    for sp in asm_dir.rglob("*.s"):
        lines = sp.read_text().splitlines()
        for i, line in enumerate(lines):
            m = re.match(r"^(glabel|dlabel)\s+((?:func|D|jtbl)_([0-9A-Fa-f]{8}))\b(.*)$", line)
            if not m:
                continue
            kind, name, hexaddr, rest = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
            # Determine actual VRAM of this label from its comment or the next instruction/data line.
            actual = None
            cm = re.search(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\b", rest)
            if cm:
                actual = int(cm.group(1), 16)
            else:
                for nxt in lines[i + 1:i + 5]:
                    cm = re.search(r"/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\b", nxt)
                    if cm:
                        actual = int(cm.group(1), 16)
                        break
            if actual is None:
                continue
            # Only an auto-generated hex label (actual == hexaddr) can collide with an alias.
            if actual != hexaddr:
                continue
            if ((name in sym_map and sym_map[name] != actual) or name in avoid_names) and actual not in seen_avoid:
                seen_avoid.add(actual)
                is_func = (kind == "glabel")
                prefix = "func" if is_func else "D"
                new_col.append((f"{prefix}_{prefix_tag}_{actual:08X}", actual, is_func))
    return new_col


def run_splat_and_fix_collisions(reg_name, sym_map, us_syms):
    cfg = REGIONS[reg_name]
    build_dir = ROOT / "build" / "regions" / reg_name
    asm_dir = ROOT / "asm" / "regions" / reg_name
    build_dir.mkdir(parents=True, exist_ok=True)
    extra_avoid = []
    seen_avoid = set()

    for attempt in range(4):
        yml = write_main_config(reg_name, sym_map, us_syms, extra_avoid)
        if asm_dir.exists():
            subprocess.run(["rm", "-rf", str(asm_dir)], check=True)
        subprocess.run(
            [str(ROOT / ".venv" / "bin" / "python"), "-m", "splat", "split", str(yml)],
            cwd=ROOT, check=True, stdout=subprocess.DEVNULL,
        )
        # Check for collisions: any auto-generated symbol in undefined_*_auto.txt or
        # auto-generated hex glabel/dlabel in asm_dir whose name is in sym_map at a DIFFERENT address!
        new_collisions = []
        for fname, is_func in [("undefined_syms_auto.txt", False), ("undefined_funcs_auto.txt", True)]:
            p = build_dir / fname
            if not p.exists():
                continue
            for m in re.finditer(r"(\w+)\s*=\s*(0x[0-9A-Fa-f]+);", p.read_text()):
                name, addr = m.group(1), int(m.group(2), 16)
                if name in sym_map and sym_map[name] != addr and addr not in seen_avoid:
                    seen_avoid.add(addr)
                    prefix = "func" if is_func else "D"
                    new_collisions.append((f"{prefix}_{reg_name}_{addr:08X}", addr, is_func))

        new_collisions.extend(find_auto_label_collisions(asm_dir, sym_map, set(), seen_avoid, reg_name))

        print(f"[{reg_name}] pass {attempt+1}: {len(sym_map)} mapped syms, {len(new_collisions)} new collisions")
        if not new_collisions:
            break
        extra_avoid.extend(new_collisions)

    return build_dir / f"{cfg['basename']}.ld"


def build_and_verify_main(reg_name):
    cfg = REGIONS[reg_name]
    build_dir = ROOT / "build" / "regions" / reg_name
    asm_dir = ROOT / "asm" / "regions" / reg_name
    sym_file = ROOT / "regions" / reg_name / "symbol_addrs.txt"

    # Write bss_syms.txt from absolute:True lines
    bss_lines = []
    for line in sym_file.read_text().splitlines():
        if "absolute:True" in line:
            bss_lines.append(re.sub(r"\s*//.*", "", line))
    bss_file = build_dir / "bss_syms.txt"
    bss_file.write_text("\n".join(bss_lines) + "\n")

    # Assemble all .s files
    s_files = sorted(p for p in asm_dir.rglob("*.s") if "nonmatchings" not in p.parts)
    for sf in s_files:
        rel = sf.relative_to(ROOT)
        of = build_dir / rel.with_suffix(".o")
        of.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(
            [CROSS + "as", "-EL", "-mabi=32", "-march=r3000", "-mtune=r3000",
             "-no-pad-sections", "-G0", "-Iinclude", "-o", str(of), str(sf)],
            cwd=ROOT, check=True,
        )

    elf = build_dir / f"{cfg['basename']}.elf"
    subprocess.run(
        [CROSS + "ld", "-EL", "-m", "elf32ltsmip", "--no-check-sections", "-nostdlib",
         "-T", str(build_dir / f"{cfg['basename']}.ld"),
         "-T", str(build_dir / "undefined_funcs_auto.txt"),
         "-T", str(build_dir / "undefined_syms_auto.txt"),
         "-T", str(bss_file),
         "-Map", str(build_dir / f"{cfg['basename']}.map"),
         "-o", str(elf)],
        cwd=ROOT, check=True,
    )
    out_bin = build_dir / cfg["name"]
    subprocess.run([CROSS + "objcopy", "-O", "binary", str(elf), str(out_bin)], cwd=ROOT, check=True)
    got = hashlib.sha1(out_bin.read_bytes()).hexdigest()
    exp = hashlib.sha1((ROOT / cfg["target_rel"]).read_bytes()).hexdigest()
    status = "OK" if got == exp else f"FAILED (got {got} != exp {exp})"
    print(f"[{reg_name}] build {cfg['name']}: {status}")
    if got != exp:
        sys.exit(1)

    # Generate main_syms.ld (all main symbols < ovl_vram and not scratchpad)
    nm_out = subprocess.check_output([CROSS + "nm", str(elf)], text=True, env={**os.environ, "LC_ALL": "C"})
    msyms = set()
    for line in nm_out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "TtDdBbRrAa":
            a = int(parts[0], 16)
            if (a < cfg["ovl_vram"] or a > 0x801FFFFF) and not (0x1F800000 <= a <= 0x1F800FFF):
                msyms.add(f"{parts[2]} = 0x{parts[0]};")
    (build_dir / "main_syms.ld").write_text("\n".join(sorted(msyms)) + "\n")
    print(f"[{reg_name}] wrote {len(msyms)} symbols to {build_dir / 'main_syms.ld'}")

    # Also write absolute-marked main symbols for splat overlay splits (zero warnings).
    abs_lines = [f"// Absolute main symbols for {reg_name} overlays"]
    for line in sym_file.read_text().splitlines():
        if line.startswith("//") or not line.strip():
            continue
        base = re.sub(r"\s*//.*", "", line).strip()
        is_func = "type:func" in line
        attrs = "type:func absolute:True" if is_func else "absolute:True"
        abs_lines.append(f"{base} // {attrs}")
    (build_dir / "main_syms_abs.txt").write_text("\n".join(abs_lines) + "\n")


def ovl_target_rel(reg_name, ovl):
    cfg = REGIONS[reg_name]
    stem = ovl.upper()
    if cfg["slot"] is None:
        return f"disc/regions/{cfg['serial']}/SYSTEM/{stem}.BIN"
    return f"disc/regions/{cfg['serial']}/SYSTEM/{stem[0]}{cfg['slot']}{stem[1:7]}.BIN"


def generate_and_verify_overlays(reg_name, only=None):
    cfg = REGIONS[reg_name]
    rows = list(csv.DictReader(open(ROOT / cfg["csv"])))
    interpolate_rows(rows)
    build_root = ROOT / "build" / "regions" / reg_name
    out_ovl_dir = ROOT / "regions" / reg_name / "overlays"
    out_ovl_dir.mkdir(parents=True, exist_ok=True)
    build_ovl_dir = build_root / "overlays"
    build_ovl_dir.mkdir(parents=True, exist_ok=True)
    main_syms_ld = build_root / "main_syms.ld"
    main_syms_abs = build_root / "main_syms_abs.txt"
    scratchpad = ROOT / "build" / "scratchpad_syms.txt"

    # Extract shared common area symbols from X00.BIN once!
    objs_cache = {}
    common_votes = collections.defaultdict(collections.Counter)
    x00_path = ROOT / ovl_target_rel(reg_name, "x00")
    x00_common_rows = [r for r in rows if r["us_file"] == "X00.BIN" and r["source"].endswith("_common.c")]
    vote_from_image(
        x00_common_rows, "X00.BIN", x00_path, cfg["ovl_vram"], 0,
        objs_cache, common_votes, main_only=False, ovl_vram=cfg["ovl_vram"],
    )
    common_sym_map = {}
    common_addr_seen = {}
    for sym, ctr in common_votes.items():
        if sym.startswith("D_1F80"):
            continue
        mc = ctr.most_common(2)
        if len(mc) > 1 and mc[0][1] < 2 * mc[1][1]:
            continue
        addr = mc[0][0]
        if cfg["ovl_vram"] <= addr < cfg["ovl_vram"] + cfg["area_start"]:
            if addr not in common_addr_seen or mc[0][1] > common_addr_seen[addr][1]:
                common_addr_seen[addr] = (sym, mc[0][1])
    for addr, (sym, _) in common_addr_seen.items():
        common_sym_map[sym] = addr

    us_ovls = sorted(p.stem for p in (ROOT / "overlays").glob("*.yaml"))
    if reg_name == "jp":
        us_ovls = [o for o in us_ovls if o != "gover"]
    if only:
        us_ovls = [o for o in us_ovls if o in only]

    # Collect ALL main symbol names from main_syms.ld to avoid main-vs-overlay collisions
    main_sym_names = set()
    for line in main_syms_ld.read_text().splitlines():
        m = re.match(r"^(\w+)\s*=", line)
        if m:
            main_sym_names.add(m.group(1))

    passed = 0
    for ovl in us_ovls:
        us_bin = ovl.upper() + ".BIN"
        trel = ovl_target_rel(reg_name, ovl)
        tpath = ROOT / trel
        data = tpath.read_bytes()
        sha = hashlib.sha1(data).hexdigest()
        is_area = ovl.startswith("x")

        # Determine text_start and text_end
        ov = OVL_BOUNDS_OVERRIDE.get(reg_name, {}).get(ovl)
        if ov:
            text_start, text_end = ov
        else:
            orows = [
                r for r in rows
                if r["us_file"] == us_bin and r["target_offset"]
                and (not is_area or (not r["source"].endswith("_common.c") and int(r["target_offset"]) >= cfg["area_start"]))
            ]
            orows.sort(key=lambda r: int(r["target_offset"]))
            text_start = int(orows[0]["target_offset"])
            text_end = max(int(r["target_offset"]) + int(r["size"]) for r in orows)

        # Extract overlay-local US-aliased symbols
        ovl_votes = collections.defaultdict(collections.Counter)
        ovl_rows = [
            r for r in rows
            if r["us_file"] == us_bin and r["target_offset"]
            and (not is_area or (not r["source"].endswith("_common.c") and int(r["target_offset"]) >= cfg["area_start"]))
        ]
        vote_from_image(
            ovl_rows, us_bin, tpath, cfg["ovl_vram"], 0,
            objs_cache, ovl_votes, main_only=False, ovl_vram=cfg["ovl_vram"],
        )
        ovl_sym_map = dict(common_sym_map) if is_area else {}
        addr_best = {a: (s, 1000) for s, a in ovl_sym_map.items()}
        for sym, ctr in ovl_votes.items():
            if sym.startswith("D_1F80") or sym in main_sym_names:
                continue
            mc = ctr.most_common(2)
            if len(mc) > 1 and mc[0][1] < 2 * mc[1][1]:
                continue
            addr = mc[0][0]
            if not (cfg["ovl_vram"] <= addr < 0x80200000):
                continue
            if is_area and addr < cfg["ovl_vram"] + cfg["area_start"]:
                continue
            if addr not in addr_best or mc[0][1] > addr_best[addr][1]:
                addr_best[addr] = (sym, mc[0][1])
        ovl_sym_map = {s: a for a, (s, _) in addr_best.items()}

        vram_end = cfg["ovl_vram"] + len(data)
        asm_dir = ROOT / "asm" / "regions" / reg_name / "overlays" / ovl
        extra_avoid = []
        seen_avoid = set()

        def is_text_addr(a):
            if is_area:
                if cfg["ovl_vram"] + cfg["common_text_start"] <= a < cfg["ovl_vram"] + cfg["common_text_end"]:
                    return True
            return cfg["ovl_vram"] + text_start <= a < cfg["ovl_vram"] + text_end

        for attempt in range(4):
            # Write <ovl>_syms.txt
            slines = [f"// US-aliased overlay symbols for {reg_name} {ovl}"]
            used = set(ovl_sym_map.values())
            for sym, addr in sorted(ovl_sym_map.items(), key=lambda kv: (kv[1], kv[0])):
                attrs = []
                if sym.startswith("func_") and is_text_addr(addr):
                    attrs.append("type:func")
                if addr >= vram_end:
                    attrs.append("absolute:True")
                suf = f" // {' '.join(attrs)}" if attrs else ""
                slines.append(f"{sym} = 0x{addr:08X};{suf}")
            for asym, addr, is_func in sorted(extra_avoid, key=lambda x: x[1]):
                if addr in used:
                    continue
                attrs = []
                if is_func and is_text_addr(addr):
                    attrs.append("type:func")
                if addr >= vram_end:
                    attrs.append("absolute:True")
                suf = f" // {' '.join(attrs)}" if attrs else ""
                slines.append(f"{asym} = 0x{addr:08X};{suf}")
            sym_path = out_ovl_dir / f"{ovl}_syms.txt"
            sym_path.write_text("\n".join(slines) + "\n")

            # Build segments YAML
            use_c_gover = (reg_name == "eu0" and ovl == "gover")
            if use_c_gover:
                segs_yaml = f"""  - name: gover
    type: code
    start: 0x0
    vram: 0x{cfg['ovl_vram']:X}
    subsegments:
      - [0x0, rodata, header]
      - [0x4, .rodata, gover]
      - [0x1C, c, gover]
      - [0xC6C, data, tail]
  - [0x{len(data):X}]"""
            elif is_area:
                area_sub = []
                if text_start > cfg["area_start"]:
                    area_sub.append(f"      - [0x{cfg['area_start']:X}, rodata, area_rodata]")
                area_sub.append(f"      - [0x{text_start:X}, asm, area_text]")
                if text_end < len(data):
                    area_sub.append(f"      - [0x{text_end:X}, data, tail]")
                area_sub_txt = "\n".join(area_sub)
                segs_yaml = f"""  - name: {ovl}_common
    type: code
    align: 4
    start: 0x0
    vram: 0x{cfg['ovl_vram']:X}
    subsegments:
      - [0x0, rodata, common_rodata]
      - [0x{cfg['common_text_start']:X}, asm, common_text]
  - name: {ovl}_data
    type: code
    align: 4
    start: 0x{cfg['common_text_end']:X}
    vram: 0x{cfg['ovl_vram'] + cfg['common_text_end']:X}
    subsegments:
      - [0x{cfg['common_text_end']:X}, data, common_data]
  - name: {ovl}
    type: code
    align: 4
    start: 0x{cfg['area_start']:X}
    vram: 0x{cfg['ovl_vram'] + cfg['area_start']:X}
    subsegments:
{area_sub_txt}
  - [0x{len(data):X}]"""
            else:
                sub = []
                if text_start > 0:
                    sub.append("      - [0x0, rodata, header]")
                sub.append(f"      - [0x{text_start:X}, asm, {ovl}_text]")
                if text_end < len(data):
                    sub.append(f"      - [0x{text_end:X}, data, tail]")
                sub_txt = "\n".join(sub)
                segs_yaml = f"""  - name: {ovl}
    type: code
    start: 0x0
    vram: 0x{cfg['ovl_vram']:X}
    subsegments:
{sub_txt}
  - [0x{len(data):X}]"""

            yml_path = out_ovl_dir / f"{ovl}.yaml"
            yml_path.write_text(f"""name: {ovl.upper()}
sha1: {sha}
options:
  basename: {ovl}
  target_path: {trel}
  elf_path: build/regions/{reg_name}/overlays/{ovl}.elf
  base_path: ../../..
  platform: psx
  compiler: PSYQ
  asm_path: asm/regions/{reg_name}/overlays/{ovl}
  src_path: src/overlays/{ovl}
  build_path: build/regions/{reg_name}
  ld_script_path: build/regions/{reg_name}/overlays/{ovl}.ld
  ld_dependencies: False
  find_file_boundaries: False
  o_as_suffix: True
  use_legacy_include_asm: False
  generate_asm_macros_files: False
  migrate_rodata_to_functions: True
  section_order: [".rodata", ".text", ".data", ".bss"]
  symbol_addrs_path:
    - build/regions/{reg_name}/main_syms_abs.txt
    - regions/{reg_name}/overlays/{ovl}_syms.txt
  undefined_funcs_auto_path: build/regions/{reg_name}/overlays/{ovl}_undefined_funcs_auto.txt
  undefined_syms_auto_path: build/regions/{reg_name}/overlays/{ovl}_undefined_syms_auto.txt
  subalign: 2
  ld_align_section_vram_end: False
  ld_align_segment_vram_end: False
  string_encoding: ASCII
  data_string_encoding: ASCII
segments:
{segs_yaml}
""")
            if asm_dir.exists():
                subprocess.run(["rm", "-rf", str(asm_dir)], check=True)
            if use_c_gover:
                # Preserve src/overlays/gover during splat
                gsrc = ROOT / "src" / "overlays" / "gover"
                gkeep = ROOT / "src" / "overlays" / "gover.keep"
                gsrc.rename(gkeep)
                try:
                    subprocess.run(
                        [str(ROOT / ".venv" / "bin" / "python"), "-m", "splat", "split", str(yml_path)],
                        cwd=ROOT, check=True, stdout=subprocess.DEVNULL,
                    )
                finally:
                    subprocess.run(["rm", "-rf", str(gsrc)], check=True)
                    gkeep.rename(gsrc)
            else:
                subprocess.run(
                    [str(ROOT / ".venv" / "bin" / "python"), "-m", "splat", "split", str(yml_path)],
                    cwd=ROOT, check=True, stdout=subprocess.DEVNULL,
                )

            # Check collisions against ovl_sym_map AND main_sym_names!
            new_col = []
            for fname, is_func in [(f"{ovl}_undefined_syms_auto.txt", False), (f"{ovl}_undefined_funcs_auto.txt", True)]:
                p = build_ovl_dir / fname
                if not p.exists():
                    continue
                for m in re.finditer(r"(\w+)\s*=\s*(0x[0-9A-Fa-f]+);", p.read_text()):
                    name, addr = m.group(1), int(m.group(2), 16)
                    if ((name in ovl_sym_map and ovl_sym_map[name] != addr) or name in main_sym_names) and addr not in seen_avoid:
                        seen_avoid.add(addr)
                        prefix = "func" if is_func else "D"
                        new_col.append((f"{prefix}_{reg_name}_{ovl}_{addr:08X}", addr, is_func))
            new_col.extend(find_auto_label_collisions(asm_dir, ovl_sym_map, main_sym_names, seen_avoid, f"{reg_name}_{ovl}"))
            if not new_col:
                break
            extra_avoid.extend(new_col)

        # Build & verify overlay!
        bss_lines = [re.sub(r"\s*//.*", "", l) for l in (out_ovl_dir / f"{ovl}_syms.txt").read_text().splitlines() if "absolute:True" in l]
        ovl_bss = build_ovl_dir / f"{ovl}_bss_syms.txt"
        ovl_bss.write_text("\n".join(bss_lines) + "\n")

        s_files = sorted(p for p in asm_dir.rglob("*.s") if "nonmatchings" not in p.parts)
        for sf in s_files:
            rel = sf.relative_to(ROOT)
            of = build_root / rel.with_suffix(".o")
            of.parent.mkdir(parents=True, exist_ok=True)
            subprocess.run(
                [CROSS + "as", "-EL", "-mabi=32", "-march=r3000", "-mtune=r3000",
                 "-no-pad-sections", "-G0", "-Iinclude", "-o", str(of), str(sf)],
                cwd=ROOT, check=True,
            )
        if use_c_gover:
            co = build_root / "src" / "overlays" / "gover" / "gover.o"
            co.parent.mkdir(parents=True, exist_ok=True)
            p1 = subprocess.Popen(
                ["cpp", "-P", "-undef", "-nostdinc", "-Iinclude", "-D_LANGUAGE_C", "-Dmips", "-D__GNUC__=2",
                 f"-D{cfg['define']}", "src/overlays/gover/gover.c"],
                cwd=ROOT, stdout=subprocess.PIPE,
            )
            p2 = subprocess.Popen(["tools/gcc/2.7.2/cc1", "-O2", "-G0", "-quiet"], cwd=ROOT, stdin=p1.stdout, stdout=subprocess.PIPE)
            p3 = subprocess.Popen(["python3", "tools/maspsx/maspsx.py", "--aspsx-version=2.56", "--expand-div"], cwd=ROOT, stdin=p2.stdout, stdout=subprocess.PIPE)
            p4 = subprocess.Popen([CROSS + "as", "-EL", "-mabi=32", "-march=r3000", "-mtune=r3000", "-no-pad-sections", "-G0", "-Iinclude", "-o", str(co)], cwd=ROOT, stdin=p3.stdout)
            p1.stdout.close(); p2.stdout.close(); p3.stdout.close()
            if p4.wait() != 0:
                sys.exit(1)

        elf = build_ovl_dir / f"{ovl}.elf"
        subprocess.run(
            [CROSS + "ld", "-EL", "-m", "elf32ltsmip", "--no-check-sections", "-nostdlib",
             "-T", str(main_syms_ld),
             "-T", str(scratchpad),
             "-T", str(build_ovl_dir / f"{ovl}.ld"),
             "-T", str(build_ovl_dir / f"{ovl}_undefined_funcs_auto.txt"),
             "-T", str(build_ovl_dir / f"{ovl}_undefined_syms_auto.txt"),
             "-T", str(ovl_bss),
             "-Map", str(build_ovl_dir / f"{ovl}.map"),
             "-o", str(elf)],
            cwd=ROOT, check=True,
        )
        out_bin = build_ovl_dir / f"{ovl}.bin"
        subprocess.run([CROSS + "objcopy", "-O", "binary", str(elf), str(out_bin)], cwd=ROOT, check=True)
        got = hashlib.sha1(out_bin.read_bytes()).hexdigest()
        ok = (got == sha)
        print(f"[{reg_name}] overlay {ovl:10s}: {'OK' if ok else 'FAILED'} ({len(ovl_sym_map)} local syms)")
        if not ok:
            sys.exit(1)
        passed += 1
    print(f"[{reg_name}] {passed}/{len(us_ovls)} overlays OK!")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("regions", nargs="+", choices=sorted(REGIONS.keys()))
    ap.add_argument("--overlays", action="store_true")
    ap.add_argument("--skip-main", action="store_true")
    ap.add_argument("--only", nargs="*", default=None)
    args = ap.parse_args()
    for reg in args.regions:
        if not args.skip_main:
            sym_map, us_syms = extract_main_symbol_map(reg)
            run_splat_and_fix_collisions(reg, sym_map, us_syms)
            build_and_verify_main(reg)
        if args.overlays:
            generate_and_verify_overlays(reg, only=set(args.only) if args.only else None)


if __name__ == "__main__":
    main()
