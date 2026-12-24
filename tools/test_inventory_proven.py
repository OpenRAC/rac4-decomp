"""Proven C boundaries must not promote alignment padding to function code."""
import struct
import unittest

import inventory


class ProvenBoundaryTests(unittest.TestCase):
    def test_external_call_after_duplicate_restore(self):
        words = [0x27BDFFE0, 0x24020001, inventory.JR_RA, 0x27BD0020,
                 0x27BD0020, 0, 0x0080402D, 0x24030070, 0x27BDFFE0,
                 0x24020002, inventory.JR_RA, 0x27BD0020]
        def scan(code, calls=(0x1018,), pointers=(), end=0x1010):
            return self.section(code, pointers).entries(
                proven={0x1000: end}, external_calls=set(calls))
        self.assertEqual(scan(words), [(0x1000, 16, 'function'),
                                      (0x1010, 4, 'remnant'),
                                      (0x1018, 24, 'function')])
        # A restore opens no function, so a lone one is cut without the call too, whatever
        # number in the data looks like its address; one that is called stays an entry.
        for rows in [scan(words, calls=()), scan(words, pointers=(0x1010,)), scan(words, pointers=(0x1014,))]:
            self.assertIn((0x1010, 4, 'remnant'), rows)
        self.assertNotIn((0x1010, 4, 'remnant'), scan(words, calls=(0x1010, 0x1018)))
        for i, word in ((4, 0x27BD0030), (5, 0x24020002), (8, 0x27BDFFF0),
                        (6, 0x10000002), (11, 0x27BD0030)):
            changed = words.copy()
            changed[i] = word
            self.assertFalse(inventory.Section.after_dead_restore(
                (0x1000, changed[:4]), changed[4:]))

    def section(self, words, pointers=()):
        return inventory.Section('main', 'core.text', 0x1000,
                                 struct.pack('<%dI' % len(words), *words),
                                 [list(pointers)] if pointers else [])

    def test_padding_before_dead_stack_restore_stays_outside_function(self):
        words = [0x24020001, inventory.JR_RA, 0, 0,
                 0x27BD0050, 0, 0x27BDFFB0, inventory.JR_RA, 0]
        rows = self.section(words).entries(proven={0x1000: 0x100C})
        self.assertEqual(rows, [(0x1000, 12, 'function'),
                                (0x1010, 4, 'remnant'),
                                (0x1018, 12, 'function')])

    def test_adjacent_proven_entry_at_nop_is_preserved(self):
        words = [0x24020001, inventory.JR_RA, 0,
                 0, 0x24020002, inventory.JR_RA, 0]
        rows = self.section(words, [0x100C]).entries(proven={0x1000: 0x100C,
                                                         0x100C: 0x101C})
        self.assertEqual(rows, [(0x1000, 12, 'function'),
                                (0x100C, 16, 'function')])

    def test_proven_tail_jump_excludes_fill_before_next_entry(self):
        words = [0x24020001, 0x08000C00, 0x27BD0020, inventory.FILL,
                 0x27BDFFE0, inventory.JR_RA, 0]
        rows = self.section(words).entries(extra=[0x1010], proven={0x1000: 0x100C})
        self.assertEqual(rows, [(0x1000, 12, 'function'), (0x1010, 12, 'function')])

    def test_proven_tail_jump_excludes_mixed_nops_and_fill(self):
        words = [0x24020001, 0x08000C00, 0x27BD0020,
                 0, 0, inventory.FILL, 0x27BDFFE0, inventory.JR_RA, 0]
        rows = self.section(words).entries(extra=[0x1018], proven={0x1000: 0x100C})
        self.assertEqual(rows, [(0x1000, 12, 'function'), (0x1018, 12, 'function')])


if __name__ == '__main__':
    unittest.main()
