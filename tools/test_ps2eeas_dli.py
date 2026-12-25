"""tools/ps2eeas_dli.py: a converted word that the next branch reads gets no hazard nop."""

import unittest

import ps2eeas_dli as dli


def lines(text):
    return text.splitlines(keepends=True)


SITE = """\tcvt.w.s $f2,$f0
\tmfc1\t$2,$f2
$LM55:
\t#nop
\t.set\tnoreorder
\t.set\tnomacro
\tblez\t$2,$L287
\tmove\t$18,$0
"""


class WordMoveTests(unittest.TestCase):
    def test_move_goes_into_a_noreorder_block(self):
        out = lines(SITE)
        self.assertEqual(dli.keep_word_moves(out), 1)
        self.assertIn("\t.set\tnoreorder\n\tmfc1\t$2,$f2\n\t.set\treorder\n$LM55:\n", "".join(out))

    def test_other_moves_keep_their_nop(self):
        for old, new in (("cvt.w.s $f2,$f0", "sub.s $f2,$f0,$f1"),     # retail has the nop: func_004539F0
                         ("mfc1\t$2,$f2", "mfc1\t$2,$f4"),              # not the converted word
                         ("blez\t$2", "blez\t$3"),                      # the branch reads something else
                         ("\t.set\tnoreorder\n", "")):                  # no filled delay slot
            with self.subTest(new=new):
                out = lines(SITE.replace(old, new))
                self.assertEqual(dli.keep_word_moves(out), 0)

    def test_label_before_the_branch_changes_nothing(self):
        out = lines(SITE.replace("$LM55:", "$L285:\n$LM55:"))
        self.assertEqual(dli.keep_word_moves(out), 1)


class RewriteTests(unittest.TestCase):
    def test_double_in_a_general_register(self):   # func_00122360
        self.assertEqual([i.split("\t", 1)[1] for i in dli.rewrite("\tli.d\t$5,1.00000000000000005551e-1")],
                         ["ori\t$5,$0,0xfee6", "dsll\t$5,$5,17", "ori\t$5,$5,0xcccc", "dsll\t$5,$5,16",
                          "ori\t$5,$5,0xcccc", "dsll\t$5,$5,13", "ori\t$5,$5,0x199a"])

    def test_sum_written_as_an_address(self):      # func_L13_004DD350
        self.assertEqual(dli.rewrite("\tla\t$4,1($4)"), ["\taddiu\t$4,$4,1"])

    def test_other_lines_stay(self):
        for line in ("\tla\t$4,1($5)", "\tla\t$4,D_0021DDB8", "\tla\t$4,40000($4)", "\tli.d\t$f0,0.1", "\tli\t$4,1"):
            with self.subTest(line=line):
                self.assertIsNone(dli.rewrite(line))


if __name__ == "__main__":
    unittest.main()
