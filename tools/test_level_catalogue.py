"""Level copies hidden by padding after a resident function."""
import struct
import unittest

import inventory as inv
import level_catalogue as catalogue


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
