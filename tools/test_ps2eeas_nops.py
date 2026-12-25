"""Assembler-fixup regressions using small, synthetic MIPS objects."""

from contextlib import redirect_stdout
import io
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

from elf_test_objects import ElfSection, ElfSymbol, elf_bytes
import ps2eeas_nops as nops
import ps2eeas_sdata as sdata


def words(*values):
    return struct.pack("<" + "I" * len(values), *values)


LOOP = words(
    0x0C000000,  # jal external; its following nop is a delay slot, not padding
    0,
    0x1480FFFD,  # bne $4, $zero, start
    0,
    0x03E00008,  # jr $ra
    0,
)
FP = words(
    0x46020032,  # c.eq.s $f0, $f2
    0x45010001,  # bc1t after_delay
    0,
    0x03E00008,
    0,
)

SOURCE = """\t.text
\t.ent func_00100000
func_00100000:
\t.set noreorder
$Lloop:
\tjal external
\tnop
\tbne $4,$zero,$Lloop
\tnop
\tjr $ra
\tnop
\t.end func_00100000
\t.section .text.func_00200000
\t.ent func_00200000
func_00200000:
\t.set reorder
\tc.eq.s $f0,$f2
\tbc1t $Lafter
\tnop
$Lafter:
\tjr $ra
\tnop
\t.end func_00200000
"""


class FunctionSectionTests(unittest.TestCase):
    def transform(self, source, sections, symbols, extra=()):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            src, obj, dst = root / "input.s", root / "input.o", root / "output.s"
            src.write_text(source)
            indices = {name: i for i, (name, _) in enumerate(sections, 1)}
            obj.write_bytes(elf_bytes(
                [ElfSection(name, data) for name, data in sections],
                [ElfSymbol(name, indices[section], start, size, *kind)
                 for name, section, start, size, *kind in symbols],
            ))
            output = io.StringIO()
            arguments = ["ps2eeas_nops.py", str(src), str(obj), str(dst), *extra]
            with patch.object(sys, "argv", arguments), redirect_stdout(output):
                nops.main()
            return dst.read_text(), output.getvalue()

    def test_short_fp_loop_keeps_implicit_compare_gap(self):
        source = """\t.text
\t.ent func_00100000
func_00100000:
\t.set reorder
$Lagain:
\tc.eq.s $f0,$f2
\t.set noreorder
\tbc1tl $Lagain
\tsub.s $f0,$f0,$f2
\tjr $ra
\tnop
\t.end func_00100000
"""
        first = words(0x46020032, 0, 0x4503fffd, 0x46020001, 0x03e00008, 0)
        for explicit in (False, True):
            with self.subTest(explicit=explicit):
                text = source.replace("\tbc1tl", "\tnop\n\tbc1tl") if explicit else source
                result, _ = self.transform(text, [(".text", first)],
                                           [("func_00100000", ".text", 0, len(first))])
                self.assertIn("\t.set noreorder\n" + "\tnop\n" * 3 + "\tbc1tl", result)

    def test_same_offsets_in_distinct_sections_keep_hazards_separate(self):
        transformed, log = self.transform(
            SOURCE,
            [(".text", b""), (".text.func_00100000", LOOP), (".text.func_00200000", FP)],
            [("func_00100000", ".text.func_00100000", 0, len(LOOP)),
             ("func_00200000", ".text.func_00200000", 0, len(FP))],
        )
        self.assertIn("\tjal external\n\tnop\n\tnop\n\tnop\n\tbne", transformed)
        self.assertIn("\tc.eq.s $f0,$f2\n\t.set\tnoreorder\n\tnop\n\t.set\treorder\n\tbc1t", transformed)
        self.assertIn("padded 1 short loop(s), 1 FP compare(s)", log)

    def test_ordinary_text_and_function_sections_produce_identical_edits(self):
        separate, _ = self.transform(
            SOURCE,
            [(".text.func_00100000", LOOP), (".text.func_00200000", FP)],
            [("func_00100000", ".text.func_00100000", 0, len(LOOP)),
             ("func_00200000", ".text.func_00200000", 0, len(FP))],
        )
        ordinary, _ = self.transform(
            SOURCE,
            [(".text", bytes(8) + LOOP + FP)],
            [("func_00100000", ".text", 8, len(LOOP)),
             ("func_00200000", ".text", 8 + len(LOOP), len(FP))],
        )
        self.assertEqual(ordinary, separate)

    def test_source_object_event_mismatch_still_rejects(self):
        with self.assertRaisesRegex(SystemExit, "func_00100000.*refusing to guess"):
            self.transform(
                SOURCE.replace("\tbne $4,$zero,$Lloop\n", ""),
                [(".text.func_00100000", LOOP), (".text.func_00200000", FP)],
                [("func_00100000", ".text.func_00100000", 0, len(LOOP)),
                 ("func_00200000", ".text.func_00200000", 0, len(FP))],
            )

    def test_local_labels_do_not_carry_between_functions(self):
        source = SOURCE.split("\t.section", 1)[0] + """\t.section .text.func_00200000
\t.ent func_00200000
func_00200000:
\t.set noreorder
\tjal external
\tnop
\tbne $4,$zero,$Lloop
\tnop
\tjr $ra
\tnop
\t.end func_00200000
"""
        with self.assertRaisesRegex(SystemExit, "func_00200000.*refusing to guess"):
            self.transform(
                source,
                [(".text.func_00100000", LOOP), (".text.func_00200000", LOOP)],
                [("func_00100000", ".text.func_00100000", 0, len(LOOP)),
                 ("func_00200000", ".text.func_00200000", 0, len(LOOP))],
            )

    def test_mtc1_hazard_is_fixed_in_owning_function_section(self):
        source = """\t.ent func_00300000
func_00300000:
\t.set reorder
\tmtc1 $4,$f0
\tadd.s $f2,$f0,$f4
\tjr $ra
\tnop
\t.end func_00300000
"""
        code = words(0x44840000, 0x46040080, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text.func_00300000", code)],
            [("func_00300000", ".text.func_00300000", 0, len(code))],
        )
        self.assertIn("\tmtc1 $4,$f0\n\t.set\tnoreorder\n\tnop\n\t.set\treorder\n\tadd.s", transformed)
        self.assertIn("0 FP compare(s), 1 mtc1 use(s)", log)

    def test_second_back_edge_cannot_inherit_gnu_padding(self):
        source = (".set noreorder\n.ent func_00300000\nfunc_00300000:\n.Lagain:\n"
                  "addi $2,$2,1\naddi $3,$3,1\naddi $4,$4,1\naddi $5,$5,1\n"
                  "bne $2,$3,.Lagain\nnop\naddi $6,$6,1\nbeq $4,$5,.Lagain\n"
                  "nop\njr $31\nnop\n.end func_00300000\n.set reorder\n")
        # First pass has a GNU-inserted nop before the first branch only.
        code = words(0x20420001, 0x20630001, 0x20840001, 0x20A50001, 0,
                     0x1443FFFA, 0, 0x20C60001, 0x1085FFF7, 0, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text.func_00300000", code)],
            [("func_00300000", ".text.func_00300000", 0, len(code))])
        self.assertIn("unpadded 2 branch(es)", log)
        self.assertEqual(transformed.count(".Lagain - . - 4"), 2)
        self.assertIn("0x10850000", transformed)

    def test_loop_on_another_label_cannot_inherit_gnu_padding(self):
        # func_00441088: once the first loop is a .word, GNU as would pad the next one, which
        # closes on another label.
        source = (".set noreorder\n.ent func_00300000\nfunc_00300000:\n.Lfirst:\n"
                  "addi $2,$2,1\naddi $3,$3,1\naddi $4,$4,1\naddi $5,$5,1\n"
                  "bne $2,$3,.Lfirst\nnop\n.Lsecond:\naddi $6,$6,1\naddi $7,$7,1\n"
                  "addi $8,$8,1\naddi $9,$9,1\nbeq $4,$5,.Lsecond\nnop\n"
                  "jr $31\nnop\n.end func_00300000\n.set reorder\n")
        code = words(0x20420001, 0x20630001, 0x20840001, 0x20A50001, 0, 0x1443FFFA, 0,
                     0x20C60001, 0x20E70001, 0x21080001, 0x21290001, 0x1085FFFB, 0,
                     0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text.func_00300000", code)],
            [("func_00300000", ".text.func_00300000", 0, len(code))])
        self.assertIn("unpadded 2 branch(es)", log)
        self.assertIn("0x14430000 | (((.Lfirst - . - 4)", transformed)
        self.assertIn("0x10850000 | (((.Lsecond - . - 4)", transformed)

    def test_compiled_short_loop_behind_a_word_branch_keeps_its_own_padding(self):
        # func_00511398: the compiler sets noreorder around each branch only. GNU as pads the
        # second loop by itself as long as the first is a branch, and once more when it is not.
        source = (".ent func_00300000\nfunc_00300000:\n$Lfirst:\n"
                  "addi $2,$2,1\naddi $3,$3,1\naddi $4,$4,1\naddi $5,$5,1\n"
                  ".set noreorder\nbne $2,$3,$Lfirst\nnop\n.set reorder\n$Lsecond:\n"
                  "addi $6,$6,1\naddi $7,$7,1\n"
                  ".set noreorder\nbne $6,$7,$Lsecond\nnop\n.set reorder\n"
                  "j $31\n.end func_00300000\n")
        code = words(0x20420001, 0x20630001, 0x20840001, 0x20A50001, 0, 0x1443FFFA, 0,
                     0x20C60001, 0x20E70001, 0, 0, 0x14C7FFFB, 0, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text.func_00300000", code)],
            [("func_00300000", ".text.func_00300000", 0, len(code))])
        self.assertIn("unpadded 2 branch(es)", log)
        self.assertIn("$Lsecond - . - 4", transformed)

    def test_hand_written_loop_may_close_on_the_function_before(self):
        # func_L00_00672068 branches back into func_L00_00671770, in the same file.
        source = (".set noreorder\n.ent func_00300000\nfunc_00300000:\n.Lshared:\n"
                  "addi $2,$2,1\naddi $3,$3,1\naddi $4,$4,1\njr $31\nnop\n"
                  ".end func_00300000\n.ent func_00300014\nfunc_00300014:\n"
                  "bne $2,$3,.Lshared\nnop\njr $31\nnop\n.end func_00300014\n.set reorder\n")
        code = words(0x20420001, 0x20630001, 0x20840001, 0x03E00008, 0,
                     0x1443FFFA, 0, 0x03E00008, 0)
        symbols = [("func_00300000", ".text", 0, 20), ("func_00300014", ".text", 20, 16)]
        transformed, log = self.transform(source, [(".text", code)], symbols)
        self.assertEqual(transformed, source)
        self.assertIn("unpadded 0 branch(es)", log)
        # Compiled functions never share labels: the same pair in reorder mode is refused.
        with self.assertRaises(SystemExit):
            self.transform(source.replace(".set noreorder\n", ""), [(".text", code)], symbols)

    def test_float_constant_in_a_general_register_is_no_fpu_move(self):
        # `li.s $2,1.0` is a lui: its reader needs no hazard nop (func_L05_004D0B70).
        lines = ["li.s $2,1.0", "pextlw $3,$2,$8", "li.s $f2,1.0", "add.s $f0,$f2,$f4"]
        self.assertEqual(nops.move_sites(lines, 0, len(lines)), [3])

    def test_file_noreorder_covers_whole_assembly_function(self):
        source = (".set noreorder\n.globl func_00300000\n.ent func_00300000\n"
                  "func_00300000:\nmtc1 $4,$f0\nadd.s $f2,$f0,$f4\n"
                  "jr $ra\nnop\n.end func_00300000\n.set reorder\n")
        code = words(0x44840000, 0x46040080, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text.func_00300000", code)],
            [("func_00300000", ".text.func_00300000", 0, len(code))])
        self.assertEqual(transformed, source)
        self.assertIn("0 mtc1 use(s)", log)

    def test_file_noreorder_does_not_cover_mixed_modes_or_next_entry(self):
        lines = [".set push", ".set noreorder", ".ent a", ".end a",
                 ".ent b", ".set push", ".set reorder", ".set pop", ".end b",
                 ".set pop", ".ent c", ".end c"]
        self.assertEqual(nops.noreorder_entries(lines), {2})

    def test_local_small_store_follows_float_move(self):
        source = """\t.section .sdata
fade:
\t.word 0
\t.text
\t.ent func_00300000
func_00300000:
\tli.s $f0,1.0
\ts.s $f0,fade
\tjr $ra
\tnop
\t.end func_00300000
"""
        rewritten, _, _ = sdata.rewrite(source.splitlines(True))
        code = words(0x3C013F80, 0x44810000, 0xE7800000, 0x03E00008, 0)
        transformed, log = self.transform(
            "".join(rewritten), [(".text", code)],
            [("func_00300000", ".text", 0, len(code))],
        )
        self.assertIn("\tnop\n\t.set\treorder\n\ts.s $f0,fade", transformed)
        self.assertIn("1 mtc1 use(s)", log)

    def test_small_definition_after_access_still_uses_lui(self):
        lines, _, _ = sdata.rewrite([
            "\tmtc1 $4,$f0\n", "\ts.s $f0,later\n", "\t.sbss\n", "later:\n", "\t.space 4\n"
        ])
        self.assertIn("later__lui", lines[1])
        self.assertEqual(nops.move_sites(lines, 0, len(lines)), [])

    def test_pop_restores_reorder_for_following_mtc1(self):
        source = """\t.ent func_00300000
func_00300000:
\t.set push
\t.set noreorder
\tnop
\t.set pop
\tmtc1 $4,$f0
\tcvt.s.w $f0,$f0
\tjr $ra
\tnop
\t.end func_00300000
"""
        code = words(0, 0x44840000, 0x46800020, 0x03E00008, 0)
        transformed, log = self.transform(source, [(".text", code)],
                                          [("func_00300000", ".text", 0, len(code))])
        self.assertIn("\tmtc1 $4,$f0\n\t.set\tnoreorder\n\tnop\n\t.set\treorder\n\tcvt.s.w", transformed)
        self.assertIn("1 mtc1 use(s)", log)

    def test_nested_pop_restores_noreorder_then_reorder(self):
        lines = [".set push", ".set noreorder", ".set\tpush", ".set reorder",
                 ".set pop", "mtc1 $4,$f0", "cvt.s.w $f0,$f0",
                 ".set pop", "mtc1 $4,$f0", "cvt.s.w $f0,$f0"]
        self.assertEqual(nops.move_sites(lines, 0, len(lines)), [9])

    def test_zero_sized_function_is_ignored(self):
        source = "\t.ent func_00300000\nfunc_00300000:\n\t.end func_00300000\n"
        transformed, log = self.transform(source, [(".text.empty", b"")],
                                          [("func_00300000", ".text.empty", 0, 0)])
        self.assertEqual(transformed, source)
        self.assertIn("padded 0 short loop(s), 0 FP compare(s), 0 mtc1 use(s)", log)


    def test_loop_alignment_does_not_hide_an_mtc1_hazard(self):
        source = """\t.ent func_00300000
func_00300000:
\t.set reorder
\tmtc1 $4,$f0
\t.p2align 3
$Lloop:
\tadd.s $f2,$f0,$f4
\tjr $ra
\tnop
\t.end func_00300000
"""
        code = words(0x44840000, 0x46040080, 0x03E00008, 0)
        _, log = self.transform(source, [(".text", code)],
                                [("func_00300000", ".text", 0, len(code))])
        self.assertIn("1 mtc1 use(s)", log)


DIV_SOURCE = """\t.ent func_00400000
func_00400000:
\t.set reorder
\taddu $8,$9,$10
$L1:
\tdiv.s $f0,$f1,$f2
\t.set noreorder
\tbeq $4,$0,$L2
\tnop
\t.set reorder
\taddu $8,$9,$10
\tdiv.s $f0,$f1,$f2
\taddu $8,$9,$10
\taddu $8,$9,$10
\tdiv.s $f0,$f1,$f2
$L2:
\t.set noreorder
\tjr $ra
\tnop
\t.end func_00400000
"""
ADDU, DIVS = 0x012A4021, 0x46020803     # addu $8,$9,$10; div.s $f0,$f1,$f2
DIV_CODE = words(ADDU, DIVS, 0x10800006, 0, ADDU, DIVS, ADDU, ADDU, DIVS, 0x03E00008, 0)


class DivPaddingTests(unittest.TestCase):
    """Rule 4: ps2eeas's DIV padding after a label or a branch's delay slot (--div)."""

    transform = FunctionSectionTests.transform

    def div_transform(self, extra):
        return self.transform(
            DIV_SOURCE, [(".text", DIV_CODE)],
            [("func_00400000", ".text", 0, len(DIV_CODE)),
             ("$L1", ".text", 4, 0, 0), ("$L2", ".text", 36, 0, 0)], extra)

    def test_div_after_label_and_branch_is_padded(self):
        transformed, log = self.div_transform(["--div"])
        pad = "\t.set\tnoreorder\n\tnop\n\tnop\n\t.set\treorder\n"
        self.assertIn("$L1:\n" + pad + "\tdiv.s", transformed)          # 0 after a label: 2
        self.assertIn("\taddu $8,$9,$10\n\t.set\tnoreorder\n\tnop\n\t.set\treorder\n\tdiv.s",
                      transformed)                                       # 1 after the delay slot: 1
        self.assertIn("\taddu $8,$9,$10\n\taddu $8,$9,$10\n\tdiv.s", transformed)  # 2 after: 0
        self.assertIn("2 DIV op(s)", log)

    def test_padding_counts_the_nops_already_inserted(self):
        # ps2eeas: label, div.s, div.s -> `nop nop div.s div.s`, never a nop before the second.
        source = """\t.ent func_00500000
func_00500000:
\t.set reorder
\taddu $8,$9,$10
$L1:
\tdiv.s $f0,$f1,$f2
\tdiv.s $f0,$f1,$f2
\t.set noreorder
\tjr $ra
\tnop
\t.end func_00500000
"""
        code = words(ADDU, DIVS, DIVS, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text", code)],
            [("func_00500000", ".text", 0, len(code)), ("$L1", ".text", 4, 0, 0)], ["--div"])
        self.assertIn("$L1:\n\t.set\tnoreorder\n\tnop\n\tnop\n\t.set\treorder\n"
                      "\tdiv.s $f0,$f1,$f2\n\tdiv.s", transformed)
        self.assertIn("1 DIV op(s)", log)

    def test_label_on_a_hazard_reader_counts_from_the_hazard_nop(self):
        # `mtc1; nop; $L1: min.s; div.s`: ps2eeas puts the label on the nop, so the div.s is two
        # instructions behind it and gets none (retail: 11 times none, never one).
        source = """\t.ent func_00700000
func_00700000:
\t.set reorder
\tmtc1 $2,$f0
$L1:
\tmin.s $f0,$f0,$f1
\tdiv.s $f0,$f0,$f1
\t.set noreorder
\tjr $ra
\tnop
\t.end func_00700000
"""
        code = words(0x44820000, 0x46010029, 0x46010003, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text", code)],
            [("func_00700000", ".text", 0, len(code)), ("$L1", ".text", 4, 0, 0)], ["--div"])
        self.assertIn("\tmin.s $f0,$f0,$f1\n\tdiv.s $f0,$f0,$f1", transformed)
        self.assertIn("1 mtc1 use(s)", log)

    def test_label_behind_an_lwc1_has_no_hazard_nop_to_count(self):
        # `lwc1; $L1: sub.s; nop; div.s` (func_0048B1C8): no nop follows an lwc1, so the div.s is
        # one instruction behind the label and gets one.
        source = """\t.ent func_00800000
func_00800000:
\t.set reorder
\tlwc1 $f0,8($4)
$L1:
\tsub.s $f0,$f1,$f0
\tdiv.s $f0,$f0,$f2
\t.set noreorder
\tjr $ra
\tnop
\t.end func_00800000
"""
        code = words(0xC4800008, 0x46000801, 0x46020003, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text", code)],
            [("func_00800000", ".text", 0, len(code)), ("$L1", ".text", 4, 0, 0)], ["--div"])
        self.assertIn("\tsub.s $f0,$f1,$f0\n\t.set\tnoreorder\n\tnop\n\t.set\treorder\n\tdiv.s", transformed)
        self.assertIn("1 DIV op(s)", log)

    def test_sqrt_after_a_label_is_padded(self):
        # rabbitizer's R5900 table decodes sqrt.s (0x46000104 here) as a bare `c1`.
        source = """\t.ent func_00600000
func_00600000:
\t.set reorder
\taddu $8,$9,$10
$L1:
\tsqrt.s $f4,$f0
\t.set noreorder
\tjr $ra
\tnop
\t.end func_00600000
"""
        code = words(ADDU, 0x46000104, 0x03E00008, 0)
        transformed, log = self.transform(
            source, [(".text", code)],
            [("func_00600000", ".text", 0, len(code)), ("$L1", ".text", 4, 0, 0)], ["--div"])
        self.assertIn("$L1:\n\t.set\tnoreorder\n\tnop\n\tnop\n\t.set\treorder\n"
                      "\tsqrt.s", transformed)
        self.assertIn("1 DIV op(s)", log)

    def test_div_rule_is_opt_in(self):
        transformed, log = self.div_transform([])
        self.assertEqual(transformed, DIV_SOURCE)
        self.assertIn("0 DIV op(s)", log)

    def test_stabs_lines_do_not_hide_an_mtc1_hazard(self):
        source = """\t.ent func_00300000
func_00300000:
\t.set reorder
\tmtc1 $4,$f0
$LM2:
\t.stabn 68,0,2,$LM2
\tadd.s $f2,$f0,$f4
\tjr $ra
\tnop
\t.end func_00300000
"""
        code = words(0x44840000, 0x46040080, 0x03E00008, 0)
        _, log = self.transform(source, [(".text", code)],
                                [("func_00300000", ".text", 0, len(code))])
        self.assertIn("1 mtc1 use(s)", log)

    def slot_transform(self, body):
        source = "\t.ent func_00900000\nfunc_00900000:\n" + body + "\t.end func_00900000\n"
        code = words(*[ADDU] * 8)               # (rule 5 reads the source only)
        return self.transform(source, [(".text", code)], [("func_00900000", ".text", 0, len(code))])

    def test_vu0_arithmetic_stays_out_of_a_delay_slot(self):
        # ps2eeas: `vmaxw; b; nop` (func_L01_00652810); GNU as makes it `b; vmaxw`.
        for branch in ("b\t$L2", "jal\tfunc_00100000", "j\t$31"):
            with self.subTest(branch=branch):
                transformed, log = self.slot_transform(
                    " #APP\n\tvmaxw.xyzw vf6, $vf0, $vf0w\n #NO_APP\n\t%s\n$L2:\n" % branch)
                self.assertIn(" #NO_APP\n\t.set\tnoreorder\n\t%s\n\tnop\n\t.set\treorder\n$L2:" % branch, transformed)
                self.assertIn("1 VU0 slot(s)", log)

    def test_slots_the_compiler_or_a_label_settles_are_left_alone(self):
        for body in ("\tvmaxw.xyzw vf6, $vf0, $vf0w\n$LM2:\n\tb\t$L2\n$L2:\n",         # a label between
                     "\tvmove vf5,vf3\n\tb\t$L2\n$L2:\n",                               # cc1's own
                     "\tsqc2 vf1,0($4)\n\tj\t$31\n",
                     "\tvadd.xyz vf1, vf1, vf2\n\taddu $8,$9,$10\n\tb\t$L2\n$L2:\n",    # not next to it
                     "\tvadd.xyz vf1, vf1, vf2\n\t.set\tnoreorder\n\tb\t$L2\n\tnop\n\t.set\treorder\n$L2:\n"):
            with self.subTest(body=body):
                transformed, log = self.slot_transform(body)
                self.assertIn(body, transformed)
                self.assertIn("0 VU0 slot(s)", log)


class PaddedMoveTests(unittest.TestCase):
    """mtc1 $0, $f0; an alignment nop; a loop label; c.lt.s $f1, $f0"""

    MTC1, C_LT_S, ADDU = 0x44800000, 0x46000834, 0x00001021

    def moves(self, labels, *text):
        code = words(*text)
        return nops.padded_moves(0, len(code), code, labels)

    def test_reader_on_an_aligned_label_behind_a_nop(self):
        self.assertEqual(self.moves({8}, self.MTC1, 0, self.C_LT_S, 0), [8])

    def test_no_label_or_no_nop(self):
        self.assertEqual(self.moves(set(), self.MTC1, 0, self.C_LT_S, 0), [])
        self.assertEqual(self.moves({8}, 0, self.MTC1, self.C_LT_S, 0), [])

    def test_nop_that_no_move_stands_before(self):
        self.assertEqual(self.moves({8}, self.ADDU, 0, self.C_LT_S, 0), [])


if __name__ == "__main__":
    unittest.main()
