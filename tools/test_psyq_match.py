"""Coverage of overlapping and repeated library signatures."""
import re
import unittest

if __package__:
    from .psyq_match import aligned_hits, coverage, object_rows
else:
    from psyq_match import aligned_hits, coverage, object_rows


class SignatureTest(unittest.TestCase):
    def test_overlapping_hits(self):
        signature = re.compile(b'x' * 16)
        self.assertEqual(list(aligned_hits(signature, b'!' + b'x' * 23)), [4, 8])

    def test_us_object_map(self):
        config = """
      - [0x800, c, psyq/lib/item]
      - [0x810, c, psyq/extra/range_80010010]
      - [0x820, data]
"""
        ref = bytes(0x800) + b'x' * 16
        for positions, data, status, target in [
            ([], b'', 'absent', ''),
            ([0, 16], b'x' * 32, 'ambiguous', ''),
            ([4], b'xxxx' + b'x' * 16, 'exact', 0x804),
            ([0], b'y' * 16, 'signature_only', 0x800),
        ]:
            with self.subTest(status=status):
                hits = {('LIB.LIB', 'ITEM.OBJ'): (positions, {'sig': '?? ' * 16})}
                row, = object_rows(config, ref, data, hits)
                self.assertEqual(row, ('psyq/lib/item', 'c', 0x800, 16, status, len(positions), target))

    def test_union_of_unique_hits(self):
        obj = {'sig': '?? ' * 16}
        hits = {'first': ([0], obj), 'overlap': ([8], obj),
                'alias': ([8], obj), 'ambiguous': ([24, 48], obj)}
        self.assertEqual(coverage(hits), (3, 1, 24))
        self.assertEqual(coverage({}), (0, 0, 0))


if __name__ == '__main__':
    unittest.main()
