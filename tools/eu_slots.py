#!/usr/bin/env python3
"""Generate EU slot 1..8 splat configs and symbol tables dynamically from regions/eu0/.

All 9 European language slots (MAIN0..8.EXE + 225 overlays) share the same C
codebase and TU layout as eu0 (with a -0x18 shift in MAIN4/MAIN5 after 0x3E0B8
and per-slot overlay VRAM / localized data offsets). By comparing the relocations
in compiled eu0 objects against each target slot's retail binary, this tool
produces exact per-slot configs under build/regions/eu<slot>/cfg/ without
duplicating YAML and symbol files across 8 slots in git.
"""
import hashlib
import pathlib
import re
import struct
import subprocess

ROOT = pathlib.Path(__file__).resolve().parents[1]
CROSS = "mips64-linux-gnu-"

EU_OVL_VRAMS = [
    0x800E7B28, 0x800E7B40, 0x800E7B60, 0x800E7B58, 0x800E7B50,
    0x800E7B50, 0x800E7B50, 0x800E7B30, 0x800E7B50,
]


def slot_overlay_path(eu0_target_path, slot):
    p = pathlib.Path(eu0_target_path)
    name = p.name
    idx = name.index("0")
    return str(p.with_name(name[:idx] + str(slot) + name[idx + 1:]))


def parse_obj_relocs(obj_paths):
    """Return {func_name: [(rel_off, kind, sym, us_word)]} for all text relocs."""
    out_map = {}
    for obj in obj_paths:
        if not obj.exists():
            continue
        out = subprocess.check_output([CROSS + "objdump", "-dr", str(obj)], text=True)
        cur = None
        cur_base = 0
        lines = out.splitlines()
        for i, line in enumerate(lines):
            m = re.match(r"^([0-9a-f]+) <([^>]+)>:", line)
            if m:
                cur = m.group(2)
                cur_base = int(m.group(1), 16)
                out_map.setdefault(cur, [])
                continue
            if not cur:
                continue
            rm = re.match(r"^\s+([0-9a-f]+):\s+R_MIPS_(26|HI16|LO16)\s+(\S+)", line)
            if not rm:
                continue
            sym = rm.group(3)
            if sym.startswith("."):
                continue
            im = re.match(r"^\s+[0-9a-f]+:\s+([0-9a-f]{8})\s+", lines[i - 1])
            if not im:
                continue
            rel_off = int(rm.group(1), 16) - cur_base
            out_map[cur].append((rel_off, rm.group(2), sym, int(im.group(1), 16)))
    return out_map


def parse_elf_func_offsets(elf_path, base_vram, file_base=0):
    """Return {func_name: file_off} for text symbols in an ELF."""
    out = subprocess.check_output([CROSS + "nm", "-n", str(elf_path)], text=True)
    res = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in ("T", "t"):
            vram = int(parts[0], 16)
            if vram >= base_vram:
                res[parts[2]] = file_base + (vram - base_vram)
    return res


def extract_slot_syms_from_relocs(relocs_by_fn, fn_offsets_eu0, eu0_bin, slot_bin,
                                   offset_adjust=None):
    """Compare eu0 compiled relocs against slot_bin to map sym -> exact slot addr."""
    sym_votes = {}
    for fn, relocs in relocs_by_fn.items():
        if fn not in fn_offsets_eu0:
            continue
        off0 = fn_offsets_eu0[fn]
        hi_pending = {}
        for rel_off, kind, sym, _ in relocs:
            p0 = off0 + rel_off
            ps = offset_adjust(p0) if offset_adjust else p0
            if ps is None or p0 + 4 > len(eu0_bin) or ps + 4 > len(slot_bin):
                continue
            w0 = struct.unpack_from("<I", eu0_bin, p0)[0]
            ws = struct.unpack_from("<I", slot_bin, ps)[0]
            if (w0 >> 26) != (ws >> 26):
                continue
            if kind == "26":
                if (ws >> 26) in (2, 3):
                    a0 = 0x80000000 | ((w0 & 0x03FFFFFF) << 2)
                    a1 = 0x80000000 | ((ws & 0x03FFFFFF) << 2)
                    sym_votes.setdefault(sym, {})[a1] = sym_votes.get(sym, {}).get(a1, 0) + 1
            elif kind == "HI16":
                rt0 = (w0 >> 16) & 0x1F
                rts = (ws >> 16) & 0x1F
                if rt0 == rts:
                    hi_pending[rt0] = (sym, w0 & 0xFFFF, ws & 0xFFFF)
            elif kind == "LO16":
                rs0 = (w0 >> 21) & 0x1F
                rss = (ws >> 21) & 0x1F
                if rs0 == rss and rs0 in hi_pending and hi_pending[rs0][0] == sym:
                    _, hi0, his = hi_pending[rs0]
                    lo0 = w0 & 0xFFFF
                    if lo0 >= 0x8000:
                        lo0 -= 0x10000
                    los = ws & 0xFFFF
                    if los >= 0x8000:
                        los -= 0x10000
                    a0 = ((hi0 << 16) + lo0) & 0xFFFFFFFF
                    a1 = ((his << 16) + los) & 0xFFFFFFFF
                    # Delta from eu0 effective address preserves any constant addend!
                    delta = (a1 - a0) & 0xFFFFFFFF
                    if delta >= 0x80000000:
                        delta -= 0x100000000
                    sym_votes.setdefault(sym, {})[("delta", delta)] = (
                        sym_votes.get(sym, {}).get(("delta", delta), 0) + 1
                    )
    return sym_votes


def best_vote(votes):
    return max(votes.items(), key=lambda kv: kv[1])[0]


def apply_main_offset_shift(off, slot):
    if slot in (4, 5):
        if 0x3E078 <= off < 0x3E0DC:
            return None
        if off >= 0x3E0DC:
            return off - 0x18
    return off


def generate_slot_main_cfg(slot):
    reg = f"eu{slot}"
    cfg_dir = ROOT / "build" / "regions" / reg / "cfg"
    cfg_dir.mkdir(parents=True, exist_ok=True)
    eu0_bin = (ROOT / "disc/regions/SCES_013.30/EXE/MAIN0.EXE").read_bytes()
    slot_bin_path = ROOT / f"disc/regions/SCES_013.30/EXE/MAIN{slot}.EXE"
    slot_bin = slot_bin_path.read_bytes()
    sha1 = hashlib.sha1(slot_bin).hexdigest()
    bss_start = 0x80010000 + len(slot_bin) - 0x800
    ovl_delta = EU_OVL_VRAMS[slot] - EU_OVL_VRAMS[0]

    # Collect relocations from all compiled eu0 main objects
    eu0_elf = ROOT / "build/regions/eu0/main0.elf"
    eu0_ld = ROOT / "build/regions/eu0/main0.ld"
    obj_paths = [ROOT / m.group(1) for m in re.finditer(r"(build/[^\s();]+\.o)\(", eu0_ld.read_text())]
    relocs = parse_obj_relocs([p for p in obj_paths if "/data/" not in str(p)])
    fn_offs = parse_elf_func_offsets(eu0_elf, 0x80010000, file_base=0x800)
    votes = extract_slot_syms_from_relocs(
        relocs, fn_offs, eu0_bin, slot_bin,
        offset_adjust=lambda off: apply_main_offset_shift(off, slot),
    )

    # Also infer the global BSS shift from high-address symbols (>= bss_start, < 0x800E7000)
    eu0_sym_lines = (ROOT / "regions/eu0/symbol_addrs.txt").read_text().splitlines()
    eu0_syms = {}
    for l in eu0_sym_lines:
        m = re.match(r"^(\S+)\s*=\s*0x([0-9A-Fa-f]+);", l.strip())
        if m:
            eu0_syms[m.group(1)] = int(m.group(2), 16)

    bss_deltas = {}
    for sym, v in votes.items():
        if sym in eu0_syms and bss_start <= eu0_syms[sym] < 0x800E7000:
            top = best_vote(v)
            if isinstance(top, tuple) and top[0] == "delta":
                bss_deltas[top[1]] = bss_deltas.get(top[1], 0) + 1
    default_bss_delta = max(bss_deltas.items(), key=lambda kv: kv[1])[0] if bss_deltas else ovl_delta

    # Rewrite symbol_addrs.txt for this slot
    out_sym_lines = []
    used_in_file_addrs = {}
    for l in eu0_sym_lines:
        m = re.match(r"^(\S+)\s*=\s*0x([0-9A-Fa-f]+);(.*)$", l)
        if not m:
            out_sym_lines.append(l)
            continue
        sym, addr_hex, rest = m.group(1), m.group(2), m.group(3)
        addr0 = int(addr_hex, 16)
        addr_s = addr0
        if sym in votes:
            top = best_vote(votes[sym])
            if isinstance(top, tuple) and top[0] == "delta":
                addr_s = (addr0 + top[1]) & 0xFFFFFFFF
            else:
                addr_s = top
        else:
            if addr0 >= 0x800E7B28:
                addr_s = addr0 + ovl_delta
            elif addr0 >= bss_start:
                addr_s = addr0 + default_bss_delta
            elif slot in (4, 5) and addr0 >= 0x8004D900:
                addr_s = addr0 - 0x18
        if "absolute:True" not in rest and addr_s < bss_start:
            if addr_s in used_in_file_addrs:
                # Keep first name at this in-file address; mark second as absolute:True
                rest = rest + (" absolute:True" if "//" in rest else " // absolute:True")
            else:
                used_in_file_addrs[addr_s] = sym
        out_sym_lines.append(f"{sym} = 0x{addr_s:08X};{rest}")

    # Prevent splat from auto-naming in-file data or BSS addresses that collide with aliased US D_XXXXXXXX names
    all_target_addrs = set()
    aliased_us_addrs = []
    for l in out_sym_lines:
        m = re.match(r"^(\S+)\s*=\s*0x([0-9A-Fa-f]+);", l.strip())
        if not m:
            continue
        sym, addr_s = m.group(1), int(m.group(2), 16)
        all_target_addrs.add(addr_s)
        dm = re.fullmatch(r"D_([0-9A-F]{8})", sym)
        if dm:
            us_addr = int(dm.group(1), 16)
            if 0x80010000 <= us_addr < 0x800E7000 and us_addr != addr_s:
                aliased_us_addrs.append(us_addr)
    guards = []
    for a in sorted(set(aliased_us_addrs)):
        if a not in all_target_addrs:
            if a >= bss_start:
                guards.append(f"D_{reg}_{a:08X} = 0x{a:08X}; // absolute:True")
            else:
                guards.append(f"D_{reg}_{a:08X} = 0x{a:08X};")
    if guards:
        out_sym_lines.append("// Guard data/BSS addresses against auto-label collisions with aliased US names")
        out_sym_lines.extend(guards)

    sym_out = cfg_dir / "symbol_addrs.txt"
    sym_out.write_text("\n".join(out_sym_lines) + "\n")

    # Rewrite main{slot}.yaml from regions/eu0/main0.yaml
    yml = (ROOT / "regions/eu0/main0.yaml").read_text()
    yml = re.sub(r"^name:.*$", f"name: MAIN{slot}", yml, flags=re.M)
    yml = re.sub(r"^sha1:.*$", f"sha1: {sha1}", yml, flags=re.M)
    yml = yml.replace("basename: main0", f"basename: main{slot}")
    yml = yml.replace("EXE/MAIN0.EXE", f"EXE/MAIN{slot}.EXE")
    yml = yml.replace("base_path: ../..", "base_path: ../../../..")
    yml = yml.replace("regions/eu0", f"regions/{reg}")
    yml = yml.replace("main0.elf", f"main{slot}.elf")
    yml = yml.replace("main0.ld", f"main{slot}.ld")
    yml = yml.replace(f"regions/{reg}/symbol_addrs.txt", f"build/regions/{reg}/cfg/symbol_addrs.txt")

    if slot in (4, 5):
        # Shift all subsegments >= 0x3E600 by -0x18 (after func_80031124 in main_80030EF8)
        def shift_sub(match):
            off = int(match.group(1), 16)
            if off >= 0x3E600 and off < 0x89000:
                off -= 0x18
            return f"- [0x{off:X},"
        yml = re.sub(r"-\s*\[0x([0-9A-Fa-f]+),", shift_sub, yml)

    yml_out = cfg_dir / f"main{slot}.yaml"
    yml_out.write_text(yml)
    return yml_out, sym_out


def generate_slot_overlay_cfg(slot, ovl):
    reg = f"eu{slot}"
    cfg_ovl_dir = ROOT / "build" / "regions" / reg / "cfg" / "overlays"
    cfg_ovl_dir.mkdir(parents=True, exist_ok=True)
    ovl_delta = EU_OVL_VRAMS[slot] - EU_OVL_VRAMS[0]

    yml0_text = (ROOT / f"regions/eu0/overlays/{ovl}.yaml").read_text()
    tp0 = re.search(r"target_path:\s*(\S+)", yml0_text).group(1)
    tps = slot_overlay_path(tp0, slot)
    eu0_bin = (ROOT / tp0).read_bytes()
    slot_bin = (ROOT / tps).read_bytes()
    sha1 = hashlib.sha1(slot_bin).hexdigest()

    # Load eu0 overlay ELF + objects to map ALL overlay-local data/text & area_callbacks symbols accurately!
    eu0_elf = ROOT / f"build/regions/eu0/overlays/{ovl}.elf"
    eu0_ld = ROOT / f"build/regions/eu0/overlays/{ovl}.ld"
    obj_paths = [ROOT / m.group(1) for m in re.finditer(r"(build/[^\s();]+\.o)\(", eu0_ld.read_text())]
    relocs = parse_obj_relocs([p for p in obj_paths if "/data/" not in str(p)])
    fn_offs = parse_elf_func_offsets(eu0_elf, EU_OVL_VRAMS[0], file_base=0)
    votes = extract_slot_syms_from_relocs(relocs, fn_offs, eu0_bin, slot_bin)

    # Generate per-overlay slot-shifted area_callbacks.ld using exact relocation votes
    cb_out = cfg_ovl_dir / f"{ovl}_area_callbacks.ld"
    cb0 = ROOT / "regions/eu0/overlays/area_callbacks.ld"
    if cb0.exists():
        cb_lines = []
        for l in cb0.read_text().splitlines():
            m = re.match(r"^PROVIDE\((\S+)\s*=\s*0x([0-9A-Fa-f]+)\);$", l.strip())
            if m:
                sym, addr0 = m.group(1), int(m.group(2), 16)
                if sym in votes:
                    top = best_vote(votes[sym])
                    addr_s = ((addr0 + top[1]) & 0xFFFFFFFF) if isinstance(top, tuple) else top
                else:
                    addr_s = addr0 + ovl_delta if addr0 >= 0x800E7B28 else addr0
                cb_lines.append(f"PROVIDE({sym} = 0x{addr_s:08X});")
            else:
                cb_lines.append(l)
        cb_out.write_text("\n".join(cb_lines) + "\n")

    # Rewrite overlay syms
    eu0_sym_lines = (ROOT / f"regions/eu0/overlays/{ovl}_syms.txt").read_text().splitlines()
    out_sym_lines = []
    # Also load slot main_syms.ld to avoid redefining main symbols inside overlay_syms
    main_syms_path = ROOT / f"build/regions/{reg}/main_syms.ld"
    main_syms = {}
    if main_syms_path.exists():
        for l in main_syms_path.read_text().splitlines():
            m = re.match(r"^(\S+)\s*=\s*0x([0-9A-Fa-f]+);", l.strip())
            if m:
                main_syms[m.group(1)] = int(m.group(2), 16)

    used_ovl_addrs = {}
    all_ovl_addrs = set()
    for l in eu0_sym_lines:
        m = re.match(r"^(\S+)\s*=\s*0x([0-9A-Fa-f]+);(.*)$", l)
        if not m:
            out_sym_lines.append(l)
            continue
        sym, addr_hex, rest = m.group(1), m.group(2), m.group(3)
        # Drop eu0-only auto-collision guards; fix_auto_label_collisions recreates per-slot guards
        if sym.startswith("D_eu0_"):
            continue
        addr0 = int(addr_hex, 16)
        if sym in votes:
            top = best_vote(votes[sym])
            if isinstance(top, tuple) and top[0] == "delta":
                addr_s = (addr0 + top[1]) & 0xFFFFFFFF
            else:
                addr_s = top
        elif sym in main_syms and addr0 < 0x800E7B28:
            addr_s = main_syms[sym]
        elif addr0 >= 0x800E7B28:
            addr_s = addr0 + ovl_delta
        else:
            addr_s = addr0
        all_ovl_addrs.add(addr_s)
        if "absolute:True" not in rest and addr_s >= EU_OVL_VRAMS[slot]:
            if addr_s in used_ovl_addrs:
                rest = rest + (" absolute:True" if "//" in rest else " // absolute:True")
            else:
                used_ovl_addrs[addr_s] = sym
        out_sym_lines.append(f"{sym} = 0x{addr_s:08X};{rest}")

    # Guard against splat auto-creating dlabel/glabel or undefined_funcs_auto entries
    # matching an area_callbacks.ld US-named symbol
    if ovl.startswith("x") and cb_out.exists():
        ovl_start = EU_OVL_VRAMS[slot]
        ovl_end = ovl_start + len(slot_bin)
        cb_guards = []
        for l in cb_out.read_text().splitlines():
            m = re.match(r"^PROVIDE\(((?:func|D)_([0-9A-F]{8}))\s*=", l.strip())
            if m:
                cb_us_addr = int(m.group(2), 16)
                if cb_us_addr >= ovl_start and cb_us_addr not in all_ovl_addrs:
                    guard_name = f"D_{reg}_{ovl}_cb_{cb_us_addr:08X}"
                    if cb_us_addr < ovl_end:
                        cb_guards.append(f"{guard_name} = 0x{cb_us_addr:08X};")
                    else:
                        cb_guards.append(f"{guard_name} = 0x{cb_us_addr:08X}; // absolute:True")
                    all_ovl_addrs.add(cb_us_addr)
        if cb_guards:
            out_sym_lines.append("// Guard area_callbacks.ld US-named symbols against splat auto-labels")
            out_sym_lines.extend(cb_guards)

    sym_out = cfg_ovl_dir / f"{ovl}_syms.txt"
    sym_out.write_text("\n".join(out_sym_lines) + "\n")

    # Rewrite overlay yaml
    yml = yml0_text
    yml = re.sub(r"^sha1:.*$", f"sha1: {sha1}", yml, flags=re.M)
    yml = yml.replace(tp0, tps)
    yml = yml.replace("base_path: ../../..", "base_path: ../../../../..")
    yml = yml.replace("regions/eu0", f"regions/{reg}")
    yml = yml.replace(f"regions/{reg}/overlays/{ovl}_syms.txt", f"build/regions/{reg}/cfg/overlays/{ovl}_syms.txt")
    # Shift all vram: 0x80xxxxxx entries by ovl_delta
    def shift_vram(match):
        v = int(match.group(1), 16) + ovl_delta
        return f"vram: 0x{v:08X}"
    yml = re.sub(r"vram:\s*0x([0-9A-Fa-f]+)", shift_vram, yml)
    # Replace final end-of-file segment marker `- [0x...]` with exact slot_bin length
    yml = re.sub(r"-\s*\[0x[0-9A-Fa-f]+\]\s*$", f"- [0x{len(slot_bin):X}]\n", yml)

    yml_out = cfg_ovl_dir / f"{ovl}.yaml"
    yml_out.write_text(yml)
    return yml_out, sym_out, cb_out


if __name__ == "__main__":
    import sys
    s = int(sys.argv[1])
    print("Generated main cfg:", generate_slot_main_cfg(s))
