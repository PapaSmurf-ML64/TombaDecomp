#!/usr/bin/env python3
"""Locate US game function bodies in regional executables and overlays."""
import argparse
import csv
import os
import re
import struct
import subprocess
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

if __package__:
    from .update_readme import DEFINITION
else:
    from update_readme import DEFINITION

ROOT = Path(__file__).resolve().parents[1]
US = "SCUS_942.36"
JP = "SLPS_011.44"
PAL = ("SCES_013.30", "SCES_013.31")
SERIALS = (JP, *PAL)
FIELDS = ("source", "symbol", "us_state", "us_file", "us_offset", "size",
          "target_file", "status", "hits", "target_offset")


@dataclass(frozen=True)
class Function:
    source: str
    symbol: str
    state: str
    image: str
    offset: int
    size: int


def inventory(root):
    """Use README ownership rules and require a current split for every owner."""
    src = root / "src"
    functions = []
    seen = set()
    for path in sorted([*src.glob("*.c"), *src.glob("overlays/*/*.c")]):
        asm = root / "asm"
        image = US
        if path.parent != src:
            area = path.parent.name
            if path.stem.endswith("_common") and area != "x00":
                continue
            asm = asm / "overlays" / area
            image = area.upper() + ".BIN"
        code = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(), flags=re.S)
        stubs = set(re.findall(r'INCLUDE_ASM\("[^"]+",\s*(\w+)\)', code))
        for symbol in sorted(stubs | set(DEFINITION.findall(code))):
            metadata = asm / "nonmatchings" / path.stem / (symbol + ".s")
            if not metadata.is_file():
                raise ValueError(f"missing {metadata}, refresh the US split")
            text = metadata.read_text()
            length = re.search(rf"^nonmatching {symbol}, (0x[\da-fA-F]+)", text, re.M)
            start = re.search(rf"^glabel {symbol}\s+/\* ([\da-fA-F]+) ", text, re.M)
            if not length or not start:
                raise ValueError(f"missing function metadata in {metadata}")
            offset, size = int(start[1], 16), int(length[1], 16)
            if (image, offset) in seen or size == 0 or (offset | size) % 4:
                raise ValueError(f"duplicate or invalid function range in {metadata}")
            seen.add((image, offset))
            state = "stub" if symbol in stubs else "C"
            functions.append(Function(path.relative_to(root).as_posix(), symbol, state,
                                      image, offset, size))
    images = {fn.image for fn in functions}
    if US not in images or len(images) < 2:
        raise ValueError("expected both US main and overlay functions")
    return functions


def target_name(image, serial, slot):
    if image == US:
        return serial if serial == JP else f"EXE/MAIN{slot}.EXE"
    if serial == JP:
        return None if image == "GOVER.BIN" else "SYSTEM/" + image
    # PAL inserts the slot after the first letter, keeping an eight-character stem.
    stem = image[:-4]
    return "SYSTEM/" + stem[0] + str(slot) + stem[1:7] + ".BIN"


def signature(data):
    """Mask direct jumps into RAM and adjacent RAM address pairs, little-endian MIPS."""
    words = [v for v, in struct.iter_unpack("<I", data)]
    anchors = len(words) - words.count(0)
    for i, word in enumerate(words):
        op = word >> 26
        if op in (2, 3) and (word & 0x3ffffff) < 0x80000:
            words[i] = op << 26
            anchors -= 1
        elif op == 15 and i + 1 < len(words):
            reg = (word >> 16) & 31
            low = words[i + 1]
            if not reg or (low >> 21) & 31 != reg:
                continue
            # ADDIU, ORI and integer memory accesses with this base register.
            use = low >> 26
            if use not in (9, 13, 32, 33, 34, 35, 36, 37, 38, 40, 41, 42, 43, 46):
                continue
            displacement = low & 0xffff
            if use != 13 and displacement >= 0x8000:
                displacement -= 0x10000
            address = ((word & 0xffff) << 16) + displacement
            if 0x80000000 <= address < 0x80200000:
                # Canonicalize to a valid RAM base so literal zero pairs stay distinct.
                words[i] = (word & 0xffff0000) | 0x8000
                words[i + 1] &= 0xffff0000
                anchors -= 2
    return struct.pack(f"<{len(words)}I", *words), anchors


def normalized(data):
    return signature(data)[0]


def hits(data, body, verify=None):
    """Count overlapping, word-aligned occurrences, retaining only a unique offset."""
    count = start = 0
    offset = None
    while (found := data.find(body, start)) >= 0:
        if found % 4 == 0 and (verify is None or verify(found)):
            count += 1
            offset = found
        start = found + 1
    return count, offset if count == 1 else None


def text_relocations(listing):
    """Read the symbol offsets and address fields of a US text object."""
    symbols, fields = {}, {}
    in_text = False
    widths = {"R_MIPS_26": 26, "R_MIPS_HI16": 16, "R_MIPS_LO16": 16}
    for line in listing.splitlines():
        if line.startswith("RELOCATION RECORDS FOR "):
            in_text = line.startswith("RELOCATION RECORDS FOR [.text]:")
            continue
        parts = line.split()
        if len(parts) < 3 or not re.fullmatch(r"[\da-fA-F]+", parts[0]):
            continue
        if parts[-3] == ".text":
            symbols[parts[-1]] = int(parts[0], 16)
        elif in_text and parts[1] in widths:
            fields[int(parts[0], 16)] = (1 << widths[parts[1]]) - 1
    return symbols, fields


def relocation_masks(root, functions):
    """Get one bitmask per function. A set bit can change at link time."""
    objects = {}
    bases = {}
    masks = {}
    for fn in functions:
        if fn.source not in objects:
            obj = (root / "build" / fn.source).with_suffix(".o")
            listing = subprocess.check_output(
                ["mips64-linux-gnu-objdump", "-tr", obj], text=True,
                env={**os.environ, "LC_ALL": "C"})
            objects[fn.source] = text_relocations(listing)
        symbols, fields = objects[fn.source]
        if fn.symbol not in symbols:
            raise ValueError(f"missing {fn.symbol} in {fn.source} object, rebuild US first")
        start = symbols[fn.symbol]
        base = fn.offset - start
        if bases.setdefault(fn.source, base) != base:
            raise ValueError(f"inconsistent symbol layout in {fn.source}, rebuild US first")
        masks[fn] = [fields.get(i, 0) for i in range(start, start + fn.size, 4)]
    return masks


def relocated_hits(body, target, fields):
    """Anchor on a run of unchanged words, then check all non-relocated bits."""
    if len(fields) * 4 != len(body):
        raise ValueError("relocation mask length differs from body")
    anchors = start = best = length = 0
    for i, mask in enumerate(fields):
        if mask:
            start = i + 1
        elif body[4 * i:4 * i + 4] != bytes(4):
            anchors += 1
            if i + 1 - start > length:
                best, length = start, i + 1 - start
    if anchors < 4 or not any(fields):
        return 0, None
    offset = 4 * best
    anchor = body[offset:offset + 4 * length]
    allowed = int.from_bytes(struct.pack(f"<{len(fields)}I", *fields), "little")
    original = int.from_bytes(body, "little")

    def verify(pos):
        begin = pos - offset
        end = begin + len(body)
        if begin < 0 or end > len(target):
            return False
        diff = original ^ int.from_bytes(target[begin:end], "little")
        return not (diff & ~allowed)

    count, pos = hits(target, anchor, verify)
    return count, None if pos is None else pos - offset


def locate(body, target, masked, fields=None):
    count, offset = hits(target, body)
    if count:
        return ("exact_unique" if count == 1 else "exact_ambiguous", count, offset)
    if len(body) < 32:
        return "absent", 0, None
    if fields is not None:
        count, offset = relocated_hits(body, target, fields)
    elif masked is not None:
        pattern, anchors = signature(body)
        # Require some context beyond address material and padding.
        if anchors >= 4:
            # An address pair crossing a candidate boundary must not create a hit.
            def verify(start):
                return normalized(target[start:start + len(body)]) == pattern

            count, offset = hits(masked, pattern, verify)
    if count:
        return ("candidate_unique" if count == 1 else "candidate_ambiguous", count, offset)
    return "absent", 0, None


def map_image(root, functions, region, serial, slot, structural, masks=None):
    image = functions[0].image
    expected = root / "expected"
    source = (expected / image if image == US else expected / "overlays" / image).read_bytes()
    name = target_name(image, serial, slot)
    target = (region / name).read_bytes() if name else None
    masked = normalized(target) if structural and masks is None and target is not None else None
    rows = []
    for fn in functions:
        body = source[fn.offset:fn.offset + fn.size]
        if len(body) != fn.size:
            raise ValueError(f"{fn.symbol} outside {image}")
        if target is None:
            status, count, offset = "unavailable", 0, None
        else:
            status, count, offset = locate(
                body, target, masked, masks[fn] if masks is not None else None)
        rows.append((fn.source, fn.symbol, fn.state, image, fn.offset, fn.size,
                     name or "", status, count, offset))
    return rows


def exe_base(data):
    """Convert a PS-X EXE file offset to a RAM address by adding this base."""
    if not data.startswith(b"PS-X EXE") or len(data) < 0x800:
        raise ValueError("expected a PS-X EXE header for the call check")
    return struct.unpack_from("<I", data, 0x18)[0] - 0x800


def call_leads(source, target, masks, evidence, occupied):
    """Keep ambiguous main hits supported by at least two distinct mapped callers."""
    proposals = []
    for (fn, status), locations in evidence.items():
        if len(locations) != 1:
            continue
        offset, callers = next(iter(locations.items()))
        if len(callers) < 2 or offset < 0x800 or offset + fn.size > len(target):
            continue
        original = source[fn.offset:fn.offset + fn.size]
        body = target[offset:offset + fn.size]
        if status == "exact_ambiguous":
            valid = original == body
        else:
            valid = relocated_hits(original, body, masks[fn]) == (1, 0)
        if valid:
            proposals.append((fn, offset, len(callers)))
    # Discard both sides of a collision, independent of traversal order.
    coverage = Counter()
    for start, size in list(occupied) + [(off, fn.size) for fn, off, _ in proposals]:
        coverage.update(range(start, start + size, 4))
    return sorted((fn.symbol, off, n) for fn, off, n in proposals
                  if all(coverage[i] == 1 for i in range(off, off + fn.size, 4)))


def check_calls(root, region, functions, rows, masks):
    """Check mapped calls and collect leads for ambiguous main functions."""
    mapped = [(fn, row[6], row[9]) for fn, row in zip(functions, rows)
              if row[7] in ("exact_unique", "candidate_unique")]
    sources, targets = {}, {}
    expected = root / "expected"
    for fn, row in zip(functions, rows):
        if (fn.image == US or row[8] == 1) and fn.image not in sources:
            name = row[6]
            folder = expected if fn.image == US else expected / "overlays"
            sources[fn.image] = (folder / fn.image).read_bytes()
            targets[fn.image] = (region / name).read_bytes()
    if US not in sources:
        return 0, 0, [], []
    # JAL encodes the low 28 address bits in word units.
    us_base, target_base = exe_base(sources[US]), exe_base(targets[US])
    field = (1 << 26) - 1
    callees = {((us_base + fn.offset) >> 2) & field:
               (fn.symbol, ((target_base + offset) >> 2) & field)
               for fn, _, offset in mapped if fn.image == US}
    ambiguous = {((us_base + fn.offset) >> 2) & field: (fn, row[7])
                 for fn, row in zip(functions, rows)
                 if fn.image == US and row[7] in ("exact_ambiguous", "candidate_ambiguous")}
    evidence = defaultdict(lambda: defaultdict(set))
    by_address = defaultdict(list)
    for symbol, address in callees.values():
        by_address[address].append(symbol)
    checked, callers, conflicts = 0, set(), []
    for fn, _, offset in mapped:
        for i, mask in enumerate(masks[fn]):
            if mask != field:
                continue
            word = struct.unpack_from("<I", sources[fn.image], fn.offset + i * 4)[0]
            if word >> 26 != 3:
                continue
            other = struct.unpack_from("<I", targets[fn.image], offset + i * 4)[0]
            address = word & field
            if address in ambiguous and other >> 26 == 3:
                pos = ((other & field) << 2) - (target_base & 0x0FFFFFFF)
                evidence[ambiguous[address]][pos].add(fn)
            if address not in callees:
                continue
            symbol, dest = callees[address]
            checked += 1
            callers.add(fn)
            if other >> 26 != 3 or other & field != dest:
                actual = by_address[other & field] if other >> 26 == 3 else []
                conflicts.append((fn.image, fn.symbol, symbol, ",".join(actual) or "unmapped"))
    occupied = [(off, fn.size) for fn, _, off in mapped if fn.image == US]
    leads = call_leads(sources[US], targets[US], masks, evidence, occupied)
    return checked, len(callers), conflicts, leads


def report(root, functions, region, serial, output, slots, structural, masks=None, calls=False):
    groups = defaultdict(list)
    for fn in functions:
        groups[fn.image].append(fn)
    output.mkdir(parents=True, exist_ok=True)
    for slot in ([None] if serial == JP else slots):
        rows = []
        for group in groups.values():
            rows.extend(map_image(root, group, region, serial, slot, structural, masks))
        if calls:
            ordered = [fn for group in groups.values() for fn in group]
            checked, callers, conflicts, leads = check_calls(root, region, ordered, rows, masks)
            print(serial if slot is None else f"{serial}-slot{slot}", "direct calls", checked,
                  "callers", callers, "conflicts", len(conflicts), "leads", len(leads))
            for symbol, offset, count in leads:
                print("  lead", symbol, "file offset", offset, "callers", count)
            for image, caller, callee, actual in conflicts:
                print("  conflict", image, caller, "expected", callee, "found", actual)
        suffix = "" if slot is None else f"-slot{slot}"
        path = output / f"{serial}{suffix}.csv"
        with path.open("w", newline="") as stream:
            writer = csv.writer(stream)
            if masks is None:
                writer.writerow(FIELDS)
                writer.writerows(rows)
            else:
                writer.writerow((*FIELDS, "method"))
                writer.writerows((*row, "relocations") for row in rows)
        print(path.name, len(rows), dict(Counter(row[7] for row in rows)))
        print("  stubs", dict(Counter(row[7] for row in rows if row[2] == "stub")))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--regions", type=Path, default=ROOT / "disc/regions",
                        help="directory containing extracted serial subdirectories")
    parser.add_argument("--output", type=Path, help="override the default map directory")
    parser.add_argument("--serial", choices=SERIALS, action="append",
                        help="select a release (repeatable, default all)")
    parser.add_argument("--slot", type=int, choices=range(9), action="append",
                        help="select a PAL slot (repeatable, default all)")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--relocations", action="store_true",
                      help="use US build object relocations, writing REGIONS/relocation-maps")
    mode.add_argument("--exact-only", action="store_true", help="skip candidate search")
    parser.add_argument("--check-calls", action="store_true",
                        help="check direct calls to mapped main functions with --relocations")
    args = parser.parse_args()
    if args.check_calls and not args.relocations:
        parser.error("--check-calls requires --relocations")
    try:
        functions = inventory(ROOT)
        masks = relocation_masks(ROOT, functions) if args.relocations else None
        output = args.output or args.regions / ("relocation-maps" if args.relocations else "maps")
        for serial in args.serial or SERIALS:
            report(ROOT, functions, args.regions / serial, serial,
                   output, args.slot or range(9), not args.exact_only, masks, args.check_calls)
    except (OSError, ValueError, struct.error, subprocess.CalledProcessError) as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
