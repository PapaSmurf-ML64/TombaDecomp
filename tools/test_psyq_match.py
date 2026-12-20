"""Coverage of overlapping and repeated library signatures."""
import re
import unittest

if __package__:
    from .psyq_match import aligned_hits, coverage
else:
    from psyq_match import aligned_hits, coverage


class SignatureTest(unittest.TestCase):
    def test_overlapping_hits(self):
        signature = re.compile(b'x' * 16)
        self.assertEqual(list(aligned_hits(signature, b'!' + b'x' * 23)), [4, 8])

    def test_union_of_unique_hits(self):
        obj = {'sig': '?? ' * 16}
        hits = {'first': ([0], obj), 'overlap': ([8], obj),
                'alias': ([8], obj), 'ambiguous': ([24, 48], obj)}
        self.assertEqual(coverage(hits), (3, 1, 24))
        self.assertEqual(coverage({}), (0, 0, 0))


if __name__ == '__main__':
    unittest.main()
