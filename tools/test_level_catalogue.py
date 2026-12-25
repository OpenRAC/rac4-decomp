"""Level copies hidden by padding after a resident function."""
import struct
import unittest

import inventory as inv
import level_catalogue as catalogue


class CallbackCopiesTests(unittest.TestCase):
    def split(self, pointers=(0x1000, 0x1018), prefix=(0x27BD0020, 0), delta=4,
              proven=None, called=False, short=False):
        body = [0x8C82000C, inv.JR_RA, 0x24420004]
        if short:
            body = body[1:]
        first = body + [0] * (4 - len(body))
        second = body[:-1] + [0x24420000 | delta]
        words = first + list(prefix) + second + [0]
        if called:
            words.extend([0x0C000404, 0])  # jal 0x1010
        data = struct.pack("<%dI" % len(words), *words)
        sec = inv.Section("level_00", ".text", 0x1000, data, [list(pointers)])
        entries = [(0x1000, 4 * len(body), "function"),
                   (0x1010, 4 * (len(prefix) + len(second)), "function")]
        return catalogue.callback_copies(sec, data, entries, {0x1010}, proven or {})

    def test_exact_local_leaf_after_remnant(self):
        self.assertEqual(self.split(), [(0x1000, 12, "function"), (0x1010, 4, "remnant"),
                                        (0x1018, 12, "function")])

    def test_requires_two_pointers_and_identical_body(self):
        for entries in (self.split((0x1018,)), self.split((0x1000,)),
                        self.split(delta=8), self.split(short=True)):
            self.assertEqual(len(entries), 2)

    def test_preserve_independent_entry_and_control_flow(self):
        # (the pointer is no evidence here: the inventory cuts a restore off before this step)
        for entries in (self.split(called=True),
                        self.split(prefix=(0x10800001, 0)), self.split(proven={0x1010: 0x1024})):
            self.assertEqual(entries[-1], (0x1010, 20, "function"))


class PaddedCopiesTests(unittest.TestCase):
    def split(self, pointers=(0x1010,), proven=None, prefix=(0,), duplicate=False,
              constant=2, call=False):
        body = [inv.JR_RA, 0x24020002]
        words = [0x0C000403 if call else 0x24020001, inv.JR_RA, 0, *prefix, *body]
        if duplicate:
            words.extend(body)
        data = struct.pack("<%dI" % len(words), *words)
        sec = inv.Section("level_00", ".text", 0x1000, data, [list(pointers)])
        extra = {0x100C}
        # Input from the first pass, before a pointed copy has its own cut.
        entries = [(0x1000, 12, "function"), (0x100C, 4 * len(prefix) + 8, "function")]
        if duplicate:
            entries.append((0x1018, 8, "function"))
        main = struct.pack("<2I", inv.JR_RA, 0x24020000 | constant)
        return catalogue.padded_copies(sec, data, entries, extra, proven or {},
                                       {catalogue.key(main, 0x2000)})

    def test_short_pointed_copy(self):
        self.assertEqual(self.split(), [(0x1000, 12, "function"), (0x1010, 8, "function")])

    def test_keep_separate_linker_remnant(self):
        entries = self.split((0x1018,), prefix=(inv.FILL, 0xAC830000, 0))
        self.assertEqual(entries[1:], [(0x1010, 4, "remnant"), (0x1018, 8, "function")])

    def test_requires_pointer_and_exact_constant(self):
        for entries in (self.split(()), self.split(constant=3)):
            self.assertIn((0x100C, 12, "function"), entries)

    def test_keep_called_pointed_and_proven_starts(self):
        for entries in (self.split(call=True), self.split((0x100C, 0x1010)),
                        self.split(proven={0x100C: 0x1018})):
            self.assertIn((0x100C, 12, "function"), entries)

    def test_does_not_duplicate_existing_copy(self):
        self.assertIn((0x100C, 12, "function"), self.split(duplicate=True))


class FramedCopiesTests(unittest.TestCase):
    def skipped(self, other=0, pointers=(), first=0x10000003, second=0):
        # A forward b skips a word that decodes as jal 0x1028.
        words = [first, second, 0x0C00040A, 0, other, 0, inv.JR_RA, 0,
                 0x27BDFFF0, 0xFFBF0000, 0xDFBF0000, 0, inv.JR_RA, 0x27BD0010]
        data = struct.pack("<14I", *words)
        sec = inv.Section("level_00", ".text", 0x1000, data, [list(pointers)])
        entries = [(0x1000, 32, "function"), (0x1020, 8, "function"), (0x1028, 16, "function")]
        frames = {catalogue.key(data[32:], 0x2000)}
        return catalogue.framed_copies(sec, data, entries, {0x1020, 0x1038}, {}, frames)

    def test_skipped_call_inside_executable_data(self):
        self.assertEqual(self.skipped()[1:], [(0x1020, 24, "function")])

    def test_keep_aligned_cut_if_call_can_execute(self):
        for entries in (self.skipped(other=0x0C00040A), self.skipped(pointers=(0x1008,)),
                        self.skipped(first=0x10800003), self.skipped(first=0x10000001),
                        self.skipped(second=0x0C00040A), self.skipped(other=0x1080FFFD)):
            self.assertEqual(entries[-1], (0x1028, 16, "function"))

    def test_multiple_splits_including_the_return_delay_slot(self):
        data = struct.pack("<9I", 0x27BDFFF0, 0xFFBF0000, 0x3C020040, 0x24422000,
                           0xDFBF0000, 0, 0, inv.JR_RA, 0x27BD0010)
        sec = inv.Section("level_00", ".text", 0x1000, data)
        entries = [(0x1000, 12, "function"), (0x100C, 20, "function"), (0x1020, 4, "function")]
        frames = {catalogue.key(data, 0x2000)}
        extra = {0x1000, 0x1024}
        self.assertEqual(catalogue.framed_copies(sec, data, entries, extra, {}, frames),
                         [(0x1000, 36, "function")])
        sec.others = [[0x1020]]
        self.assertEqual(catalogue.framed_copies(sec, data, entries, extra, {}, frames), entries)
        sec.others = []
        self.assertEqual(catalogue.framed_copies(sec, data, entries, extra, {0x100C: 0x1020}, frames),
                         entries)

    def split(self, proven=None, pointers=(), extra=(), matched=True):
        data = struct.pack("<8I", 0x27BDFFF0, 0xFFBF0000, 0x3C020040, 0x24422000,
                           0xDFBF0000, 0, inv.JR_RA, 0x27BD0010)
        sec = inv.Section("level_00", ".text", 0x1000, data, [list(pointers)])
        entries = [(0x1000, 12, "function"), (0x100C, 20, "function")]
        frames = {catalogue.key(data, 0x2000)} if matched else set()
        return catalogue.framed_copies(sec, data, entries, {0x1000, 0x1020, *extra},
                                       proven or {}, frames)

    def test_complete_frame_split_between_address_halves(self):
        self.assertEqual(self.split(), [(0x1000, 32, "function")])

    def test_keep_independent_boundaries(self):
        for entries in (self.split(proven={0x1000: 0x100C}), self.split(proven={0x100C: 0x1020}),
                        self.split(pointers=[0x100C]), self.split(extra=[0x100C]),
                        self.split(matched=False)):
            self.assertEqual(len(entries), 2)


class WholeFindsTests(unittest.TestCase):
    def test_a_find_inside_a_longer_one_makes_no_boundary(self):
        self.assertEqual(catalogue.whole_finds({(0, 64), (12, 64), (64, 80)}), {0, 64, 80})

    def test_the_longer_of_two_at_one_start_counts(self):
        self.assertEqual(catalogue.whole_finds({(8, 16), (8, 40)}), {8, 40})


class CopiesTests(unittest.TestCase):
    def test_without_a_catalogue_the_copies_pair_by_address(self):
        self.assertEqual(catalogue.copies_of([(0, 8), (0, 16), (1, 40), (1, 24)], []),
                         [(None, [(0, 8), (1, 24)]), (None, [(0, 16), (1, 40)])])

    def test_functions_on_disk_keep_their_places_beside_a_new_cut(self):
        before = [("func_L00_00000010", [(0, 16), (1, 24)]), ("func_L00_00000020", [(0, 32), (1, 40)])]
        self.assertEqual(catalogue.copies_of([(0, 8), (0, 16), (0, 32), (1, 24), (1, 40)], before),
                         [*before, (None, [(0, 8)])])

    def test_the_only_function_takes_the_copy_of_another_level(self):
        self.assertEqual(catalogue.copies_of([(0, 8), (1, 24), (2, 32)], [("func_L01_00000018", [(1, 24), (2, 32)])]),
                         [("func_L01_00000018", [(0, 8), (1, 24), (2, 32)])])

    def test_a_function_whose_place_was_recut_loses_it(self):
        self.assertEqual(catalogue.copies_of([(1, 24)], [("func_L00_00000008", [(0, 8), (1, 24)]), ("func_L00_00000010", [(0, 16)])]),
                         [("func_L00_00000008", [(1, 24)])])

    def test_a_name_stands_while_its_address_has_the_code(self):
        self.assertTrue(catalogue.still_named("func_L01_00000018", [(0, 8), (1, 24)], (), ()))
        self.assertFalse(catalogue.still_named("func_L00_00000008", [(1, 24)], (), ()))
        self.assertTrue(catalogue.still_named("func_00000040", [(1, 24)], [0x40], ()))
        self.assertFalse(catalogue.still_named("func_FB_00000040", [(1, 24)], [0x40], ()))
