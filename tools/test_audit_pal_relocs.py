"""PAL native relocation checks with synthetic MIPS objects, without game data."""
from io import BytesIO
from pathlib import Path
import struct
import unittest

from elftools.elf.elffile import ELFFile

import audit_pal_relocs as pal
import audit_relocs
from elf_test_objects import ElfSection, ElfSymbol, elf_bytes


FUNCTION = "func_L01_00001000"
CALLEE = "func_L00_00003000"
DATA = "D_002214E0"
PAL_GP = 0x2259FF


def words(*values):
    return struct.pack("<%dI" % len(values), *values)


def check(payload, retail, catalogue, program="level_01"):
    row = {"name": FUNCTION, "places": [(program, ".text", 0x1000, len(retail))]}
    checker = pal.PalChecker([row], catalogue=catalogue, gp=PAL_GP)
    checker.sections = lambda _: [(0x1000, len(retail), ".text", retail)]
    checker.check_function(ELFFile(BytesIO(payload)), Path("synthetic.o"), row)
    return checker


class PalNativeRelocationTests(unittest.TestCase):
    def test_explicit_pal_data_binding_is_local_to_program_and_symbol(self):
        checker = pal.PalChecker([], catalogue=[], gp=PAL_GP)
        checker.data_places = {("level_01", DATA): 0x3000, ("level_01", DATA + "__pal"): 0x4000}
        checker.caller_program = "level_01"
        self.assertEqual(checker.named_address(DATA), 0x3000)
        for suffix in ("", "__gp", "__lui"):
            self.assertEqual(checker.named_address(DATA + "__pal" + suffix), 0x4000)
        checker.caller_program = "level_02"
        self.assertEqual(checker.named_address(DATA + "__pal"), 0x2214E0)

    def test_pal_alias_falls_back_to_shared_data_binding(self):
        checker = pal.PalChecker([], catalogue=[], gp=PAL_GP)
        checker.data_places = {("level_01", DATA): 0x3000}
        checker.caller_program = "level_01"
        self.assertEqual(checker.named_address(DATA + "__pal"), 0x3000)

    def test_compiler_generated_pal_library_callee(self):
        payload = elf_bytes(
            [ElfSection(".text", words(0x0C000000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol("__udivdi3", 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_26, 2)])],
        )
        result = check(payload, words(0x0C000000 | (0x0012FEB0 >> 2)), [])
        self.assertEqual((result.checked, result.mismatches, result.unresolved), (1, [], []))

    def test_shared_callee_uses_its_address_in_callers_level(self):
        payload = elf_bytes(
            [ElfSection(".text", words(0x0C000000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol(CALLEE, 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_26, 2)])],
        )
        catalogue = [(CALLEE, "shared", 4, "", False, [(0, 0x3000), (1, 0x2000)])]
        result = check(payload, words(0x0C000800), catalogue)
        self.assertEqual(result.checked, 1)
        self.assertEqual(result.mismatches, [])
        self.assertEqual(result.unresolved, [])

    def test_wrong_callee_is_reported(self):
        wrong = "func_L00_00004000"
        payload = elf_bytes(
            [ElfSection(".text", words(0x0C000000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol(wrong, 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_26, 2)])],
        )
        result = check(payload, words(0x0C000800), [])
        self.assertEqual(result.checked, 1)
        self.assertEqual(result.mismatches, [{
            "function": FUNCTION, "offset": 0, "type": "26", "symbol": wrong,
            "ours": 0x4000, "retail": 0x2000,
        }])

    def test_pal_callee_alias_resolves_at_its_catalogue_addresses(self):
        alias = CALLEE + "__pal"
        payload = elf_bytes(
            [ElfSection(".text", words(0x0C000000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol(alias, 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_26, 2)])],
        )
        catalogue = [(CALLEE, "shared", 4, "", False, [(0, 0x3000), (1, 0x2000)])]
        self.assertIsNone(audit_relocs.name_addr(alias))
        result = check(payload, words(0x0C000C00), [])
        self.assertEqual((result.checked, result.mismatches, result.unresolved), (1, [], []))
        result = check(payload, words(0x0C000800), catalogue)
        self.assertEqual((result.checked, result.mismatches, result.unresolved), (1, [], []))

    def test_audits_each_shared_placement(self):
        payload = elf_bytes(
            [ElfSection(".text", words(0x0C000000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol(CALLEE, 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_26, 2)])],
        )
        row = {"name": FUNCTION, "places": [("level_01", ".text", 0x1000, 4),
                                             ("level_02", ".text", 0x4000, 4)]}
        catalogue = [(CALLEE, "shared", 4, "", False, [(1, 0x2000), (2, 0x5000)])]
        checker = pal.PalChecker([row], catalogue=catalogue, gp=PAL_GP)
        sections = {"level_01": [(0x1000, 4, ".text", words(0x0C000800))],
                    "level_02": [(0x4000, 4, ".text", words(0x0C001800))]}
        checker.sections = sections.__getitem__
        checker.check_function(ELFFile(BytesIO(payload)), Path("synthetic.o"), row)
        self.assertEqual(checker.checked, 2)
        self.assertEqual(checker.unresolved, [])
        self.assertEqual([(m["ours"], m["retail"]) for m in checker.mismatches], [(0x3000, 0x6000)])
        self.assertEqual(checker.places[FUNCTION], (0x1000, "level_01"))

    def test_frontbin_second_link_of_a_menu_function_is_not_audited(self):
        name = "func_00001000"
        payload = elf_bytes(
            [ElfSection(".text", words(0x0C000000))],
            [ElfSymbol(name, 1, 0, 4), ElfSymbol("func_00003000", 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_26, 2)])],
        )
        menu = ("main", ".text", 0x1000, 4)
        sections = {"main": [(0x1000, 4, ".text", words(0x0C000C00))],
                    "frontbin": [(0x0F00, 4, ".text", words(0x0C000BC0))]}
        for places, checked, mismatched in (
                ([menu, ("frontbin", ".text", 0x0F00, 4)], 1, 0),
                ([("frontbin", ".text", 0x0F00, 4)], 1, 1),
                ([menu, ("level_01", ".text", 0x1000, 4)], 2, 0)):
            with self.subTest(places=places):
                row = {"name": name, "places": places}
                checker = pal.PalChecker([row], catalogue=[], gp=PAL_GP)
                checker.sections = dict(sections, level_01=sections["main"]).__getitem__
                checker.check_function(ELFFile(BytesIO(payload)), Path("synthetic.o"), row)
                self.assertEqual((checker.checked, len(checker.mismatches)), (checked, mismatched))
                self.assertEqual(checker.places[name], (places[0][2], places[0][0]))

    def test_wrong_global_is_reported(self):
        wrong = "D_002214E8"
        payload = elf_bytes(
            [ElfSection(".text", words(0x27820000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol(wrong, 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_GPREL16, 2)])],
        )
        retail = words(0x27820000 | ((0x2214E0 - PAL_GP) & 0xFFFF))
        result = check(payload, retail, [])
        self.assertEqual(result.checked, 1)
        self.assertEqual(result.mismatches, [{
            "function": FUNCTION, "offset": 0, "type": "GPREL16", "symbol": wrong,
            "ours": 0x2214E8, "retail": 0x2214E0,
        }])

    def test_pal_gp_value_accepts_correct_global(self):
        payload = elf_bytes(
            [ElfSection(".text", words(0x27820000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol(DATA, 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_GPREL16, 2)])],
        )
        retail = words(0x27820000 | ((0x2214E0 - PAL_GP) & 0xFFFF))
        result = check(payload, retail, [])
        self.assertEqual(result.checked, 1)
        self.assertEqual(result.mismatches, [])

    def test_shared_counter_uses_the_pal_address_of_its_program(self):
        symbol = "D_002206C4__gp"
        payload = elf_bytes(
            [ElfSection(".text", words(0x27820000))],
            [ElfSymbol(FUNCTION, 1, 0, 4), ElfSymbol(symbol, 0, 0, 0)],
            relocations=[(1, [(0, audit_relocs.R_GPREL16, 2)])],
        )
        for program, address in [("level_00", 0x220774), ("level_01", 0x2208F4), ("level_02", 0x2207B4)]:
            with self.subTest(program=program):
                retail = words(0x27820000 | ((address - PAL_GP) & 0xFFFF))
                result = check(payload, retail, [], program)
                self.assertEqual((result.checked, result.mismatches, result.unresolved), (1, [], []))

    def test_high_half_paired_with_another_function_of_the_object(self):
        # The assembler may order a function's %lo after the %hi of its neighbour.
        other = "func_L01_00001008"
        code = words(0x3C020000, 0x8C420000, 0x3C030000, 0x8C630000)
        payload = elf_bytes(
            [ElfSection(".text", code)],
            [ElfSymbol(FUNCTION, 1, 0, 8), ElfSymbol(other, 1, 8, 8), ElfSymbol(DATA, 0, 0, 0)],
            relocations=[(1, [(8, audit_relocs.R_HI16, 3), (4, audit_relocs.R_LO16, 3),
                              (0, audit_relocs.R_HI16, 3), (12, audit_relocs.R_LO16, 3)])],
        )
        rows = [{"name": FUNCTION, "places": [("level_01", ".text", 0x1000, 8)]},
                {"name": other, "places": [("level_01", ".text", 0x1008, 8)]}]
        for low, mismatches in ((0x14E0, 0), (0x14E4, 1)):
            with self.subTest(low=low):
                retail = words(0x3C020022, 0x8C420000 | low, 0x3C030022, 0x8C6314E0)
                checker = pal.PalChecker(rows, catalogue=[], gp=PAL_GP)
                checker.sections = lambda _: [(0x1000, len(retail), ".text", retail)]
                checker.check_function(ELFFile(BytesIO(payload)), Path("synthetic.o"), rows[0], {other})
                self.assertEqual((checker.checked, len(checker.mismatches), checker.unresolved), (1, mismatches, []))

    def test_object_path_uses_build_layout(self):
        self.assertEqual(pal.object_path({"file": "src/pal/overlays/shared/roaming_attacker_get_interface.c"}),
                         pal.ROOT / "build/obj/pal_overlays_shared_roaming_attacker_get_interface.o")


if __name__ == "__main__":
    unittest.main()
