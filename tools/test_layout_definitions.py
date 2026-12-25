import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import gen_progress_report
import layout


class DefinitionTests(unittest.TestCase):
    def test_c_definitions_and_declarations(self):
        text = ("extern s32 func_L00_00100000(s32);\n"
                "s32 func_L00_00100010(s32 a) {\n"
                "    return a;\n"
                "}\n")
        self.assertEqual(layout.definitions(text), ["func_L00_00100010"])

    def test_asm_func_counts_as_a_definition(self):
        text = ('#include "asm_func.h"\n'
                "ASM_FUNC(func_L02_0050F9B8,\n"
                '    "    jr      $31\\n"\n'
                '    "    nop\\n");\n')
        self.assertEqual(layout.definitions(text), ["func_L02_0050F9B8"])

    def test_asm_func_span_covers_the_call_and_its_comment(self):
        text = ('#include "asm_func.h"\n'
                "\n"
                "/* hand-written */\n"
                "ASM_FUNC(func_L02_0050F9B8,\n"
                '    "    jr      $31\\n"\n'
                '    "    nop\\n");\n'
                "s32 func_L02_0050F9D8(void) {\n"
                "    return 0;\n"
                "}\n")
        self.assertEqual(layout.definition_span(text, "func_L02_0050F9B8"), (2, 6))
        self.assertEqual(layout.definition_span(text, "func_L02_0050F9D8"), (6, 9))

    def test_a_prototype_over_several_lines_is_not_a_definition(self):
        text = ("s32 func_00100010(void *a,\n"
                "                  s32 b);\n"
                "s32 func_00100020(void *a,\n"
                "                  s32 b) {\n"
                "    return b;\n"
                "}\n")
        self.assertEqual(layout.definitions(text), ["func_00100020"])
        self.assertIsNone(layout.definition_span(text, "func_00100010"))
        self.assertEqual(layout.definition_span(text, "func_00100020"), (2, 6))

    def test_the_report_finds_a_definition_whose_header_runs_over_several_lines(self):
        text = "s32 func_00100020(void *a,\n                  s32 b) {\n    return b;\n}\n"
        with tempfile.TemporaryDirectory() as root:
            source = Path(root) / "src" / "game" / "00100020.c"
            source.parent.mkdir(parents=True)
            source.write_text(text)
            with patch.object(gen_progress_report, "ROOT", Path(root)), \
                    patch.object(gen_progress_report, "libgcc_functions", list), \
                    patch.object(gen_progress_report, "loader_libgcc_functions", list), \
                    patch.object(gen_progress_report, "libm_functions", list):
                self.assertEqual(gen_progress_report.source_functions(), {"src/game/00100020.c": ["func_00100020"]})

    def test_asm_func_macro_itself_is_not_a_definition(self):
        text = "#define ASM_FUNC(NAME, BODY) __asm__(BODY)\n"
        self.assertEqual(layout.definitions(text), [])


if __name__ == "__main__":
    unittest.main()
