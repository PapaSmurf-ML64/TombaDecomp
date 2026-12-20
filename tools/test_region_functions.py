"""Synthetic fixtures only. No disc or generated assembly needed."""
import contextlib
import csv
import io
import struct
import tempfile
import unittest
from pathlib import Path

if __package__:
    from . import region_functions as rf
else:
    import region_functions as rf


def words(*values):
    return struct.pack(f"<{len(values)}I", *values)


def pair(reg, high, low, use=9):
    return ((15 << 26) | (reg << 16) | high,
            (use << 26) | (reg << 21) | (reg << 16) | low)


class SearchTests(unittest.TestCase):
    def test_ambiguous_call_leads(self):
        fn = rf.Function("main.c", "test", "C", rf.US, 0x800, 4)
        key = (fn, "exact_ambiguous")
        data = bytes(0x800) + words(1, 1, 2)
        args = data, data, {}
        evidence = {key: {0x804: {"a", "b"}}}
        self.assertEqual(rf.call_leads(*args, evidence, []), [("test", 0x804, 2)])
        self.assertFalse(rf.call_leads(*args, evidence, [(0x800, 8)]))
        for locations in ({0x804: {"a"}}, {0x808: {"a", "b"}},
                          {0x804: {"a", "b"}, 0x800: {"c"}}):
            self.assertFalse(rf.call_leads(*args, {key: locations}, []))

    def test_direct_calls_into_mapped_main(self):
        def exe(base):
            data = bytearray(0x810)
            data[:8] = b"PS-X EXE"
            struct.pack_into("<I", data, 0x18, base)
            return data

        def call(address):
            return (3 << 26) | ((address >> 2) & ((1 << 26) - 1))

        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            expected = root / "expected"
            (expected / "overlays").mkdir(parents=True)
            (expected / rf.US).write_bytes(exe(0x80010000))
            (root / rf.JP).write_bytes(exe(0x80020000))
            main = rf.Function("main.c", "callee", "C", rf.US, 0x800, 4)
            overlay = rf.Function("ov.c", "caller", "C", "X.BIN", 0, 12)
            source_call = call(0x80010000)
            (expected / "overlays/X.BIN").write_bytes(
                words(source_call, source_call, call(0x80010004)))
            rows = [(None,) * 6 + (rf.JP, "exact_unique", 1, 0x804),
                    (None,) * 6 + ("Y.BIN", "candidate_unique", 1, 4)]
            field = (1 << 26) - 1
            args = (root, root, [main, overlay], rows,
                    {main: [0], overlay: [field, 0, field]})
            target = root / "Y.BIN"
            target.write_bytes(words(0, call(0x80020004), 0, 0))
            self.assertEqual(rf.check_calls(*args), (1, 1, [], []))
            target.write_bytes(words(0, call(0x80020008), 0, 0))
            self.assertEqual(rf.check_calls(*args), (1, 1, [("X.BIN", "caller", "callee", "unmapped")], []))
            rows[0] = (None,) * 6 + (rf.JP, "exact_ambiguous", 2, None)
            self.assertEqual(rf.check_calls(*args), (0, 0, [], []))

    def test_relocations_allow_only_marked_bits(self):
        body = words(1, 2, 3, 4, 5, 6, 7, 8)
        fields = [65535, 0, 65535, 0, 0, 0, 0, (1 << 26) - 1]
        other = words(9, 2, 10, 4, 5, 6, 7, 1 << 25)
        locate = lambda target: rf.locate(body, target, None, fields)
        self.assertEqual(locate(other), ("candidate_unique", 1, 0))
        self.assertEqual(locate(other * 2), ("candidate_ambiguous", 2, None))
        self.assertEqual(locate(other + body), ("exact_unique", 1, len(body)))
        self.assertEqual(locate(other[4:]), ("absent", 0, None))
        self.assertEqual(locate(other[:-4]), ("absent", 0, None))
        self.assertEqual(locate(other[:-4] + words(1 << 26)), ("absent", 0, None))
        self.assertEqual(locate(words(1 << 16) + other[4:]), ("absent", 0, None))
        self.assertEqual(locate(words(9, 3) + other[8:]), ("absent", 0, None))

    def test_relocations_require_context(self):
        body = words(*range(8))
        self.assertEqual(rf.relocated_hits(body, body, [65535] * 5 + [0] * 3), (0, None))
        with self.assertRaises(ValueError):
            rf.relocated_hits(body, body, [0] * 7)

    def test_alignment_and_overlap(self):
        body = words(1, 1)
        self.assertEqual(rf.hits(words(1, 1, 1), body), (2, None))
        self.assertEqual(rf.hits(b"x" + body + b"abc" + body, body), (1, 12))
        self.assertEqual(rf.locate(body, body + body, None), ("exact_ambiguous", 3, None))
        self.assertEqual(rf.locate(body, body, None), ("exact_unique", 1, 0))

    def test_priority_and_candidate_count(self):
        context = [1, 2, 3, 4, 5]
        body = words(*context, 3 << 26, *pair(8, 0x8001, 0x8000))
        other = words(*context, (3 << 26) + 10, *pair(8, 0x8010, 12))
        for target, expected in [
            (other, ("candidate_unique", 1, 0)),
            (other * 2, ("candidate_ambiguous", 2, None)),
            (other + body, ("exact_unique", 1, len(other))),
        ]:
            self.assertEqual(rf.locate(body, target, rf.normalized(target)), expected)
        self.assertEqual(rf.locate(body, other, None), ("absent", 0, None))

    def test_rejects_short_and_sparse_candidates(self):
        for context in ([1, 2, 3, 4], [1, 2, 3, 0, 0]):
            body = words(*context, 2 << 26, *pair(1, 0x8001, 4))
            other = words(*context, 2 << 26, *pair(1, 0x8002, 4))
            self.assertEqual(rf.locate(body, other, rf.normalized(other))[0], "absent")

    def test_mask_preserves_registers_constants_and_sign(self):
        high, low = pair(5, 0x8001, 16)
        for different in [pair(6, 0x8001, 16), (high, low ^ (1 << 21)),
                          pair(5, 0, 0), pair(5, 0x8000, 0x8000)]:
            self.assertNotEqual(rf.normalized(words(high, low)), rf.normalized(words(*different)))
        for use in (9, 13, 35, 43):
            valid = words(*pair(5, 0x8001, 0x8000, use))
            self.assertNotEqual(rf.normalized(valid), valid)
        for value in (words(high, 1, low), words((2 << 26) + 0x80000),
                      words(*pair(1, 0x8020, 0x8000, 13))):
            self.assertEqual(rf.normalized(value), value)

    def test_pair_crossing_search_boundary(self):
        high, low = pair(1, 0x8001, 5)
        target = words(1, 2, 3, 4, 5, 6, 7, high, low)
        body = rf.normalized(target)[:-4]
        self.assertEqual(rf.locate(body, target, rf.normalized(target))[0], "absent")


class InventoryTests(unittest.TestCase):
    def test_names(self):
        for image, name in [("INFO2", "I4NFO2"), ("X09", "X409"),
                            ("DSPSUB", "D4SPSUB"), ("OPTSUB00", "O4PTSUB0")]:
            self.assertEqual(rf.target_name(image + ".BIN", rf.PAL[1], 4),
                             "SYSTEM/" + name + ".BIN")
        self.assertEqual(rf.target_name(rf.US, rf.JP, None), rf.JP)
        self.assertEqual(rf.target_name(rf.US, rf.PAL[0], 8), "EXE/MAIN8.EXE")
        self.assertIsNone(rf.target_name("GOVER.BIN", rf.JP, None))

    def test_missing_files_and_short_source(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            overlays = root / "expected/overlays"
            overlays.mkdir(parents=True)
            (overlays / "GOVER.BIN").write_bytes(words(1))
            fn = rf.Function("test.c", "test", "C", "GOVER.BIN", 0, 4)
            rows = rf.map_image(root, [fn], root, rf.JP, None, True)
            self.assertEqual(rows[0][-3:], ("unavailable", 0, None))
            with self.assertRaises(FileNotFoundError):
                rf.map_image(root, [fn], root, rf.PAL[0], 0, True)
            (overlays / "GOVER.BIN").write_bytes(b"")
            with self.assertRaisesRegex(ValueError, "outside"):
                rf.map_image(root, [fn], root, rf.JP, None, True)

    def test_source_ownership_and_csv(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)

            def write(path, content):
                path = root / path
                path.parent.mkdir(exist_ok=True, parents=True)
                path.write_bytes(content if isinstance(content, bytes) else content.encode())

            def metadata(folder, name):
                write(f"asm/{folder}/{name}.s",
                      f"nonmatching {name}, 0x4\nglabel {name}\n/* 000004 synthetic */")

            write("src/demo.c", "void func_80000000(void) {}\n"
                  '/* INCLUDE_ASM("ignored", func_80000008); */')
            metadata("nonmatchings/demo", "func_80000000")
            metadata("nonmatchings/demo", "func_80000008")
            stub = 'INCLUDE_ASM("test", func_80000004);'
            for area in ("x00", "x01"):
                write(f"src/overlays/{area}/{area}_common.c", stub)
            with self.assertRaisesRegex(ValueError, "missing"):
                rf.inventory(root)
            metadata("overlays/x00/nonmatchings/x00_common", "func_80000004")
            functions = rf.inventory(root)
            self.assertEqual([f.state for f in functions], ["C", "stub"])
            write(f"expected/{rf.US}", words(1, 2))
            write("expected/overlays/X00.BIN", words(3, 4))
            write(rf.JP, words(2))
            write("SYSTEM/X00.BIN", words(1, 4, 4))
            with contextlib.redirect_stdout(io.StringIO()):
                rf.report(root, functions, root, rf.JP, root, [], True)
            with (root / (rf.JP + ".csv")).open() as stream:
                main, overlay = list(csv.DictReader(stream))
            self.assertEqual(main["target_offset"], "0")
            self.assertEqual(overlay["status"], "exact_ambiguous")
            self.assertEqual(overlay["target_offset"], "")


if __name__ == "__main__":
    unittest.main()
