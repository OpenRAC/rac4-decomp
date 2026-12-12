import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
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

    def test_asm_func_macro_itself_is_not_a_definition(self):
        text = "#define ASM_FUNC(NAME, BODY) __asm__(BODY)\n"
        self.assertEqual(layout.definitions(text), [])


if __name__ == "__main__":
    unittest.main()
