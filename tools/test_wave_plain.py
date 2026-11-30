"""The landing gate rejects inline assembly even when GCC uses __volatile__,
and lets through the include/vu0.h helpers, which carry no __asm__ of their own."""

import unittest

import wave


class PlainCPolicyTests(unittest.TestCase):
    def test_inline_asm_volatile_barrier_is_rejected(self):
        self.assertEqual(
            wave.banned('    __asm__ __volatile__("" : "+r"(value));'),
            "inline assembly",
        )

    def test_plain_symbol_declaration_is_allowed(self):
        self.assertIsNone(wave.banned('extern u8 D_0016FD20[];'))

    def test_vu0_helpers_from_the_header_are_allowed(self):
        # CONTRIBUTING.md: the include/vu0.h helpers are the allowed asm;
        # a candidate uses them by name, never with its own __asm__.
        text = ('#include "vu0.h"\n'
                's32 f(s32 *p, s32 v) { qzero(p); return 30 - plzcw_asm(abs_asm(v)); }\n')
        self.assertIsNone(wave.banned(text))


if __name__ == "__main__":
    unittest.main()
