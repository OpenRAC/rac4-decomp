"""Where tools/inventory.py cuts a code section, on small made-up sections."""
import struct
import unittest

import inventory as inv

BASE = 0x300000
NOP, JR_RA = 0, inv.JR_RA
LI_V0 = 0x24020001              # addiu $v0, $zero, 1
OPEN, CLOSE = 0x27BDFFE0, 0x27BD0020
BEQZ_A0 = 0x10800000            # beqz $a0, + words


def jump(op, index):
    return op << 26 | (BASE + 4 * index & 0xFFFFFFF) >> 2


def cut(words, data=(), extra=()):
    """[(word index, bytes, kind)] of WORDS as a section; DATA: words of another
    section, EXTRA: word indices where the code of a main image function begins or ends."""
    section = inv.Section("main", ".text", BASE, struct.pack("<%dI" % len(words), *words), [list(data)])
    return [((a - BASE) // 4, n, kind) for a, n, kind in section.entries({BASE + 4 * i for i in extra})]


class RestoreTests(unittest.TestCase):
    def test_restores_before_a_function_are_a_remnant(self):
        self.assertEqual(cut([LI_V0, JR_RA, NOP, NOP, CLOSE, NOP, CLOSE, NOP, BEQZ_A0 | 1, NOP, JR_RA, LI_V0]),
                         [(0, 12, "function"), (4, 12, "remnant"), (8, 16, "function")])

    def test_a_restore_without_padding_is_cut_too(self):
        self.assertEqual(cut([JR_RA, NOP, CLOSE, BEQZ_A0 | 1, NOP, JR_RA, LI_V0]),
                         [(0, 8, "function"), (2, 4, "remnant"), (3, 16, "function")])

    def test_lone_stores_behind_a_restore_belong_to_the_remnant(self):
        store = 0xAC820000          # sw $v0, 0($a0)
        self.assertEqual(cut([JR_RA, NOP, CLOSE, NOP, store, NOP, store, JR_RA, LI_V0]),
                         [(0, 8, "function"), (2, 12, "remnant"), (6, 12, "function")])

    def test_restores_alone_are_a_remnant_whatever_points_there(self):
        self.assertEqual(cut([JR_RA, NOP, CLOSE, NOP, CLOSE, NOP], data=[BASE + 8]),
                         [(0, 8, "function"), (2, 12, "remnant")])

    def test_a_restore_behind_a_call_that_does_not_return(self):
        self.assertEqual(cut([OPEN, jump(3, 6), LI_V0, NOP, CLOSE, NOP, LI_V0, OPEN, JR_RA, CLOSE]),
                         [(0, 12, "function"), (4, 4, "remnant"), (6, 16, "function")])

    def test_the_restore_of_a_return_stays(self):
        words = [OPEN, jump(3, 6), NOP, CLOSE, JR_RA, NOP, JR_RA, LI_V0]
        self.assertEqual(cut(words), [(0, 24, "function"), (6, 8, "function")])


class LoneWordTests(unittest.TestCase):
    STORE = 0xACC30000              # sw $v1, 0($a2)

    def test_lone_words_before_a_function_that_a_pointer_names(self):
        self.assertEqual(cut([LI_V0, NOP, JR_RA, NOP, self.STORE, NOP, self.STORE, inv.FILL, JR_RA, LI_V0], data=[BASE + 32]),
                         [(0, 16, "function"), (4, 12, "remnant"), (8, 8, "function")])

    def test_without_a_pointer_they_stay(self):
        self.assertEqual(cut([LI_V0, NOP, JR_RA, NOP, self.STORE, NOP, JR_RA, LI_V0]), [(0, 16, "function"), (4, 16, "function")])

    def test_a_function_that_is_used_itself_stays_whole(self):
        self.assertEqual(cut([LI_V0, NOP, JR_RA, NOP, self.STORE, NOP, JR_RA, LI_V0], data=[BASE + 16, BASE + 24]),
                         [(0, 16, "function"), (4, 16, "function")])

    def test_an_instruction_that_looks_like_an_address_reaches_nothing(self):
        address = BASE + 24         # as an instruction: no jump, no branch
        self.assertEqual(cut([address, JR_RA, NOP, NOP, self.STORE, NOP, self.STORE, NOP]),
                         [(0, 12, "function"), (4, 12, "remnant")])


class UnreachedTests(unittest.TestCase):
    def test_a_frame_opener_behind_a_loop_starts_a_function(self):
        loop = [OPEN, BEQZ_A0 | 2, NOP, JR_RA, CLOSE, 0x1000FFFB, LI_V0]
        self.assertEqual(cut(loop + [OPEN, JR_RA, CLOSE]), [(0, 28, "function"), (7, 12, "function")])

    def test_other_code_behind_a_loop_does_not(self):
        self.assertEqual(cut([OPEN, 0x1000FFFE, NOP, 0x3C010000]), [(0, 16, "function")])

    def test_code_behind_a_tail_call_starts_an_entry(self):
        self.assertEqual(cut([JR_RA, LI_V0, jump(2, 0), NOP, LI_V0, NOP, JR_RA, NOP]),
                         [(0, 8, "function"), (2, 8, "function"), (4, 16, "function")])

    def test_fill_behind_a_tail_call_is_no_code(self):
        self.assertEqual(cut([JR_RA, LI_V0, jump(2, 0), LI_V0, inv.FILL, NOP, LI_V0, NOP, JR_RA, NOP]),
                         [(0, 8, "function"), (2, 8, "function"), (6, 16, "function")])

    def test_code_a_pointer_or_a_branch_reaches_does_not(self):
        words = [JR_RA, LI_V0, OPEN, BEQZ_A0 | 2, jump(2, 0), NOP, LI_V0, JR_RA, NOP]
        self.assertEqual(cut(words), [(0, 8, "function"), (2, 28, "function")])

    def test_a_jump_inside_the_function_ends_nothing(self):
        self.assertEqual(cut([LI_V0, LI_V0, jump(2, 1), NOP, LI_V0, JR_RA, NOP]), [(0, 28, "function")])


class BreakTests(unittest.TestCase):
    BREAK = 0x03FFFFCD          # break 1023, 1023
    BNEZ_A0 = 0x14800000        # bnez $a0, + words

    def test_fill_behind_a_last_break_is_no_code(self):
        call = [jump(3, 0), NOP]        # (a piece without any jump is a remnant)
        self.assertEqual(cut(call + [self.BREAK, inv.FILL]), [(0, 12, "function")])
        self.assertEqual(cut(call + [self.BREAK, NOP, inv.FILL, NOP]), [(0, 12, "function")])

    def test_a_break_that_a_branch_passes_ends_nothing(self):
        words = [self.BNEZ_A0 | 2, NOP, self.BREAK, inv.FILL]
        self.assertFalse(inv.has_trailing_fill(words, 3))
        self.assertTrue(inv.has_trailing_fill([self.BNEZ_A0 | 1] + words[1:], 3))

    def test_code_behind_a_break_stays(self):
        self.assertFalse(inv.has_trailing_fill([LI_V0, self.BREAK, LI_V0, inv.FILL], 2))
        self.assertEqual(cut([self.BNEZ_A0 | 2, NOP, self.BREAK, JR_RA, NOP]), [(0, 20, "function")])

    def test_other_last_words_do_not_end_before_fill(self):
        self.assertFalse(inv.has_trailing_fill([LI_V0, LI_V0, inv.FILL], 2))


class DelaySlotTests(unittest.TestCase):
    def test_a_return_keeps_its_delay_slot(self):
        # (a shorter function of the main image, equal up to the slot, ends there)
        self.assertEqual(cut([OPEN, JR_RA, CLOSE, NOP], extra=[2]), [(0, 12, "function")])


if __name__ == "__main__":
    unittest.main()
