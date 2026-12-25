"""Regression checks for progress after moving functions between files."""
import tempfile
import unittest
from unittest.mock import patch
from pathlib import Path

if __package__:
    from .update_readme import (count, psyq_progress, regional_builds,
                                regional_progress, collect_overlays, summary_rows)
else:
    from update_readme import (count, psyq_progress, regional_builds,
                               regional_progress, collect_overlays, summary_rows)


class ProgressTest(unittest.TestCase):
    def test_game_total_excludes_both_library_rows(self):
        with patch(summary_rows.__module__ + '.psyq_progress', side_effect=[
                (1, 2, 50, 100), (0, 1, 4, 8)]):
            rows = summary_rows([('main', 1, 2, 10, 20)], [('shared', 2, 3, 20, 40)])
        self.assertEqual(rows[0], ('Game total', (3, 5, 30, 60), 'functions'))
        self.assertEqual(rows[3], ('PsyQ 3.7', (1, 2, 50, 100), 'objects'))
        self.assertEqual(rows[4], ('Other library code', (0, 1, 4, 8), 'ranges'))

    def test_regional_maps(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            header = 'us_file,us_offset,status\n'
            row = 'test,4,exact_unique\n'
            jp = root / 'SLPS_011.44.csv'
            jp.write_text(header + row)
            for serial in ('SCES_013.30', 'SCES_013.31'):
                for slot in range(9):
                    path = root / f'{serial}-slot{slot}.csv'
                    path.write_text(header + (row if slot else 'test,4,candidate_unique\n'))
            table = regional_progress(root, 1)
            self.assertIn('1 / 1 | 0 | 24', table)
            self.assertEqual(table.count('0–1 / 1 | 0–1 | 225'), 2)
            jp.write_text(header + 'test,8,exact_unique\n')
            with self.assertRaisesRegex(ValueError, 'different set'):
                regional_progress(root, 1)
            jp.write_text(header + 'test,4,unknown\n')
            with self.assertRaisesRegex(ValueError, 'unknown comparison'):
                regional_progress(root, 1)
            for path in root.glob("*.csv"):
                path.write_text("us_file,us_offset,status,method\ntest,4,exact_unique,relocations\n")
            self.assertIn("US linker relocations", regional_progress(root, 1))
            jp.write_text(header + row)
            with self.assertRaisesRegex(ValueError, "consistent"):
                regional_progress(root, 1)
            jp.write_text(header + row + row)
            with self.assertRaises(ValueError):
                regional_progress(root, 2)

    def test_one_row_per_overlay_and_one_for_shared_code(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for area, unit in [('x00', 'x00_common'), ('x01', 'x01_common'),
                               ('x01', 'x01_a'), ('x01', 'x01_b')]:
                src = root / 'src/overlays' / area
                src.mkdir(parents=True, exist_ok=True)
                (src / (unit + '.c')).write_text('void func_80000000(void) {}')
                folder = root / 'asm/overlays' / area / 'nonmatchings' / unit
                folder.mkdir(parents=True)
                (folder / 'func_80000000.s').write_text('nonmatching func_80000000, 0x8')
            with patch(collect_overlays.__module__ + '.ROOT', tmp):
                self.assertEqual(collect_overlays(), [
                    ('Shared area code', 1, 1, 8, 8), ('x01', 2, 2, 16, 16)])

    def test_library_objects(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'scus_942.36.yaml').write_text("""
      - [0x20, c, main]
      - [0x30, c, psyq/lib/test]
      - [0x48, asm, asm_80000100]
      - [0x4C, c, psyq/extra/range_80000104]
      - [0x50, asm, psyq/lib/pending]
      - [0x70, data]
""")
            source = root / 'src/psyq/lib/test.c'
            source.parent.mkdir(parents=True)
            source.write_text('void test(void) {} /* INCLUDE_ASM() */')
            extra = root / 'src/psyq/extra/range_80000104.c'
            extra.parent.mkdir()
            extra.write_text('void func_80000104(void) {}')
            self.assertEqual(psyq_progress(root, extra=True), (0, 1, 4, 8))
            self.assertEqual(psyq_progress(root), (1, 2, 24, 56))
            source.write_text('void test(void) {}\nINCLUDE_ASM("folder", other);')
            self.assertEqual(psyq_progress(root), (0, 2, 0, 56))

            folder = root / 'asm/nonmatchings/psyq/lib/test'
            folder.mkdir(parents=True)
            for symbol in ('test', 'other', 'stale'):
                (folder / (symbol + '.s')).write_text(f'nonmatching {symbol}, 0xC')
            self.assertEqual(psyq_progress(root), (0, 2, 12, 56))

    def test_stale_files_and_declarations(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source = root / 'sample.c'
            source.write_text("""
void func_80000000(void);
void func_80000004(int i, void (*callback)(void)) { callback(); }
void func_80000008(i) int i; { func_80000000(); }
int *func_8000000C(int i) MAKE_BODY(i)
int *func_80000010(void) { return 0; }
void NamedFunc(void) {}
INCLUDE_ASM("sample", func_80000014);
/* void func_80000018(void) {} */
""")
            for offset in range(0, 28, 4):
                name = f'func_{0x80000000 + offset:08X}'
                (root / (name + '.s')).write_text(f'nonmatching {name}, 0x4\n')
            (root / 'NamedFunc.s').write_text('nonmatching NamedFunc, 0x8\n')
            self.assertEqual(count(source, root), (5, 6, 24, 28))

    def test_regional_builds(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for rel, code in [
                ('src/main.c', 'void func_80010000(void) {}'),
                ('src/eu_boot/eu_boot.c', 'void main(void) {}'),
                ('src/overlays/x00/x00_common.c', 'void c(void) {}'),
                ('src/overlays/x00/x00.c', 'void x0(void) {}'),
                ('src/overlays/x01/x01_common.c', '#include "../x00/x00_common.c"\n'),
                ('src/overlays/x01/x01.c', 'void x1(void) {}'),
            ]:
                p = root / rel
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_text(code)
            for rel, text in [
                ('regions/jp/slps_011.44.yaml',
                 'options:\n  src_path: src\n      - [0x10, c, main]\n      - [0x20, asm, psyq_all]\n      - [0x30, data]\n'),
                ('regions/jp/overlays/x00.yaml',
                 'options:\n  src_path: src/overlays/x00\n      - [0x0, c, x00_common]\n      - [0x10, c, x00]\n      - [0x18]\n'),
                ('regions/jp/overlays/x01.yaml',
                 'options:\n  src_path: src/overlays/x01\n      - [0x0, c, x01_common]\n      - [0x10, c, x01]\n      - [0x1C]\n'),
                ('regions/eu_boot/sces_013.30.yaml',
                 'options:\n  src_path: src/eu_boot\n      - [0x10, c, eu_boot]\n      - [0x18, asm, psyq_all]\n      - [0x20]\n'),
                ('regions/eu_boot/sces_013.31.yaml',
                 'options:\n  src_path: src/eu_boot\n      - [0x10, c, eu_boot]\n      - [0x1C, asm, psyq_all]\n      - [0x20]\n'),
                ('regions/eu0/main0.yaml',
                 'options:\n  src_path: src\n      - [0x10, c, main]\n      - [0x20, asm, psyq_all]\n      - [0x30]\n'),
                ('regions/eu0/overlays/x00.yaml',
                 'options:\n  src_path: src/overlays/x00\n      - [0x0, c, x00_common]\n      - [0x10, c, x00]\n      - [0x18]\n'),
            ]:
                p = root / rel
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_text(text)
            table = regional_builds(root)
            self.assertIn('| Japan | `SLPS_011.44` | 100.00% | 52 / 52 | 3 / 3 |', table)
            self.assertIn('| Europe (En, Fr, De, It, Nl) | `SCES_013.30` | 100.00% | 48 / 48 | 19 / 19 |', table)
            self.assertIn('| Europe (En, Es, Pt, Sv, Da) | `SCES_013.31` | 100.00% | 52 / 52 | 19 / 19 |', table)


if __name__ == '__main__':
    unittest.main()
