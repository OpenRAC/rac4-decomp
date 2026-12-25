"""Relocation ownership regressions using synthetic MIPS objects, not game data."""
from io import BytesIO
from pathlib import Path
import struct
import unittest
from unittest.mock import patch

from elftools.elf.elffile import ELFFile

import audit_relocs as audit
import audit_pal_relocs as pal_audit
from elf_test_objects import ElfSection, ElfSymbol, elf_bytes


FIRST = "func_00001000"
SECOND = "func_00002000"
MARKER = 0x00222220


def words(*values):
    return struct.pack("<%dI" % len(values), *values)


def checker(placements):
    result = audit.Checker.__new__(audit.Checker)
    result.alias, result.ovl, result.lib_syms, result.catalogue_copies = {}, {}, {}, {}
    result.mismatches, result.unresolved, result.checked = [], [], 0
    result.by_code = {"unique": 0, "twin": 0}
    result.place = placements.get
    return result


def section(address, data):
    return (address, len(data), ".text", data)


class PalMappedCallTests(unittest.TestCase):
    def check_reference(self, caller_program, target, *, address_taken=False):
        caller = {"name": FIRST, "places": [(caller_program, ".text", 0x1000, 8)]}
        catalogue = [("func_00003000", "main", 8, "digest", False, [(41, 0x5000)])]
        callee = {"name": SECOND, "status": "match", "names": ["func_00003000"],
                  "places": [("main", ".text", 0x3000, 8),
                             ("frontbin", ".text", 0x4000, 8)]}
        with patch.object(pal_audit.match_map, "read_map", return_value=[callee]):
            result = pal_audit.PalChecker([caller], catalogue=catalogue, gp=audit.GP)
        if address_taken:
            retail = words(0x3C040000, 0x24840000 | target)
            code = words(0x3C040000, 0x24840000)
            relocs = [(0, audit.R_HI16, 2), (4, audit.R_LO16, 2)]
        else:
            retail = words(0x0C000000 | (target >> 2), 0)
            code = words(0x0C000000, 0)
            relocs = [(0, audit.R_26, 2)]
        result.sections = lambda program: [section(0x1000, retail)]
        payload = elf_bytes(
            [ElfSection(".text", code)],
            [ElfSymbol(FIRST, 1, 0, 8), ElfSymbol(SECOND, 0, 0, 0, 0)],
            relocations=[(1, relocs)],
        )
        result.check_function(ELFFile(BytesIO(payload)), Path("synthetic.o"), caller)
        return result

    def test_mapped_calls_follow_the_caller_program(self):
        for program, target in (("main", 0x3000), ("frontbin", 0x4000), ("level_41", 0x5000)):
            with self.subTest(program=program):
                result = self.check_reference(program, target)
                self.assertEqual(result.checked, 1)
                self.assertEqual(result.mismatches, [])
                self.assertEqual(result.unresolved, [])

    def test_overlay_cannot_use_a_different_copy_when_its_own_is_known(self):
        result = self.check_reference("level_41", 0x3000)
        self.assertEqual(result.checked, 1)
        self.assertEqual(len(result.mismatches), 1)
        self.assertEqual(result.unresolved, [])

    def test_address_taken_uses_the_mapped_callback_in_the_callers_level(self):
        correct = self.check_reference("level_41", 0x5000, address_taken=True)
        self.assertEqual(correct.checked, 1)
        self.assertEqual(correct.mismatches, [])
        self.assertEqual(correct.unresolved, [])
        wrong = self.check_reference("level_41", 0x3000, address_taken=True)
        self.assertEqual(len(wrong.mismatches), 1)

    def test_distinct_pal_data_symbol_resolves_to_its_retail_address(self):
        checker = pal_audit.PalChecker([], catalogue=[], gp=0x2259FF)
        self.assertEqual(checker.named_address("D_00221818__pal"), 0x00221818)


def shared_marker_object(*, split=True, wrong_callee=False, marker=MARKER):
    """One call and two accesses to the same data owner, with colliding offsets."""
    gp_word = 0x27820000 | ((MARKER - audit.GP) & 0xFFFF)
    retail = [section(0x1000, words(0x0C000800, gp_word)),
              section(0x2000, words(gp_word))]
    if split:
        sections = [ElfSection(".text", b""),
                    ElfSection(".text.first", words(0x0C000000, 0x27820000)),
                    ElfSection(".text.second", words(0x27820000)),
                    ElfSection(".sdata", b"\0", flags=3)]
        symbols = [ElfSymbol(FIRST, 2, 0, 8), ElfSymbol(SECOND, 3, 0, 4),
                   ElfSymbol("", 2, 0, 0, 3), ElfSymbol("", 3, 0, 0, 3),
                   ElfSymbol("", 4, 0, 0, 3), ElfSymbol("D_%08X" % marker, 4, 0, 1, 1)]
        call_symbol = 3 if wrong_callee else 4
        relocations = [(2, [(0, audit.R_26, call_symbol), (4, audit.R_GPREL16, 5)]),
                       (3, [(0, audit.R_GPREL16, 5)])]
    else:
        # Offsets deliberately differ from retail addresses and from zero.
        sections = [ElfSection(".text", words(0, 0x0C000003, 0x27820000, 0x27820000)),
                    ElfSection(".sdata", b"\0", flags=3)]
        symbols = [ElfSymbol(FIRST, 1, 4, 8), ElfSymbol(SECOND, 1, 12, 4),
                   ElfSymbol("", 1, 0, 0, 3), ElfSymbol("", 2, 0, 0, 3),
                   ElfSymbol("D_%08X" % marker, 2, 0, 1, 1)]
        relocations = [(1, [(4, audit.R_26, 3), (8, audit.R_GPREL16, 4),
                            (12, audit.R_GPREL16, 4)])]
    return elf_bytes(sections, symbols, relocations=relocations), {
        FIRST: (0x1000, retail), SECOND: (0x2000, retail)
    }


class FunctionSectionRelocationTests(unittest.TestCase):
    def test_frontbin_function_name_resolves_to_its_address(self):
        self.assertEqual(audit.name_addr("func_FB_00469328"), 0x00469328)

    def check(self, payload, placements):
        result = checker(placements)
        result.check_elf(ELFFile(BytesIO(payload)), Path("synthetic.o"), set(placements), set())
        return result

    def test_split_functions_and_legacy_text_resolve_identically(self):
        for split in (False, True):
            with self.subTest(split=split):
                result = self.check(*shared_marker_object(split=split))
                self.assertEqual(result.checked, 3)
                self.assertEqual(result.mismatches, [])
                self.assertEqual(result.unresolved, [])

    def test_wrong_section_callee_is_not_hidden_by_offset_zero(self):
        result = self.check(*shared_marker_object(wrong_callee=True))
        self.assertEqual(result.checked, 3)
        self.assertEqual(result.unresolved, [])
        self.assertEqual(result.mismatches, [{
            "function": FIRST, "offset": 0, "type": "26", "symbol": "",
            "ours": 0x1000, "retail": 0x2000,
        }])

    def test_wrong_shared_data_owner_is_reported_for_both_functions(self):
        result = self.check(*shared_marker_object(marker=MARKER + 4))
        self.assertEqual(result.checked, 3)
        self.assertEqual(result.unresolved, [])
        self.assertEqual({(row["function"], row["offset"], row["type"], row["ours"], row["retail"])
                          for row in result.mismatches}, {
            (FIRST, 4, "GPREL16", MARKER + 4, MARKER),
            (SECOND, 0, "GPREL16", MARKER + 4, MARKER),
        })

    def test_hi_lo_pairs_do_not_cross_function_sections(self):
        sections = [ElfSection(".text.first", words(0x3C080000)),
                    ElfSection(".text.second", words(0x25080000))]
        symbols = [ElfSymbol(FIRST, 1, 0, 4), ElfSymbol(SECOND, 2, 0, 4),
                   ElfSymbol("D_%08X" % MARKER, 0, 0, 0, 0)]
        payload = elf_bytes(sections, symbols, relocations=[
            (1, [(0, audit.R_HI16, 3)]), (2, [(0, audit.R_LO16, 3)]),
        ])
        placements = {
            FIRST: (0x1000, [section(0x1000, words(0x3C080022))]),
            SECOND: (0x2000, [section(0x2000, words(0x25082220))]),
        }
        result = self.check(payload, placements)
        self.assertEqual(result.checked, 2)
        self.assertEqual(result.mismatches, [])
        self.assertEqual(result.unresolved, [{
            "function": SECOND, "offset": 0, "type": "LO16", "symbol": "D_%08X" % MARKER,
        }])

    def test_lo16_can_precede_the_only_hi16_in_its_function(self):
        symbol = "D_%08X" % MARKER
        code = words(0x25080000, 0x3C080000, 0x25080000)
        payload = elf_bytes(
            [ElfSection(".text", code)],
            [ElfSymbol(FIRST, 1, 0, len(code)), ElfSymbol(symbol, 0, 0, 0, 0)],
            relocations=[(1, [(0, audit.R_LO16, 2), (4, audit.R_HI16, 2),
                              (8, audit.R_LO16, 2)])],
        )
        for low in (0x2220, 0x2224):
            with self.subTest(low=low):
                placed = words(0x25080000 | low, 0x3C080022, 0x25082220)
                result = self.check(payload, {FIRST: (0x1000, [section(0x1000, placed)])})
                self.assertEqual(result.checked, 2)
                self.assertEqual(result.unresolved, [])
                self.assertEqual(len(result.mismatches), int(low != 0x2220))

    def test_us_callback_uses_the_callers_catalogue_placement(self):
        result = checker({})
        result.catalogue_copies[(SECOND, "L01")] = 0x3000
        self.assertEqual(result.mapped_callee_addresses(SECOND, "L01"), (0x3000,))
        self.assertEqual(result.mapped_callee_addresses(SECOND, "L02"), ())

    def test_jump_table_uses_its_proving_function_and_target_section(self):
        sections = [ElfSection(".text.first", words(0)),
                    ElfSection(".text.second", words(0x3C080000, 0x25080000)),
                    ElfSection(".rodata", words(0), flags=2)]
        symbols = [ElfSymbol(FIRST, 1, 0, 4), ElfSymbol(SECOND, 2, 0, 8),
                   ElfSymbol("", 2, 0, 0, 3), ElfSymbol("", 3, 0, 0, 3)]
        payload = elf_bytes(sections, symbols, relocations=[
            (2, [(0, audit.R_HI16, 4), (4, audit.R_LO16, 4)]),
            (3, [(0, audit.R_32, 3)]),
        ])
        # Only SECOND's retail image owns the table; using FIRST would fail.
        placements = {
            FIRST: (0x1000, [section(0x1000, words(0))]),
            SECOND: (0x2000, [section(0x2000, words(0x3C080000, 0x25083000)),
                              (0x3000, 4, ".rodata", words(0x2000))]),
        }
        result = self.check(payload, placements)
        self.assertEqual(result.checked, 2)
        self.assertEqual(result.mismatches, [])
        self.assertEqual(result.unresolved, [])


class UnplacedMatchTests(unittest.TestCase):
    def test_a_match_without_its_level_is_reported(self):
        result = audit.Checker.__new__(audit.Checker)
        result.ovl, result.sizes = {FIRST: ("L00", 0x1000, 8)}, {SECOND: (0x2000, 8)}
        result.secs = [section(0x2000, bytes(8))]
        with patch.object(audit.Checker, "overlay_secs", return_value=None):
            self.assertEqual(audit.unplaced(result, {FIRST: None, SECOND: None}), [FIRST])
        with patch.object(audit.Checker, "overlay_secs", return_value=[section(0x1000, bytes(8))]):
            self.assertEqual(audit.unplaced(result, {FIRST: None, SECOND: None}), [])

    def test_the_level_dump_stands_in_for_a_missing_overlay(self):
        result = audit.Checker.__new__(audit.Checker)
        result.ovl_root, result.ovl_dirs = Path("/nonexistent"), {"L01": "campaign/1_dreadzone_station"}
        self.assertEqual(result.overlay_elf("L01").parent, audit.ROOT / "baserom" / "us" / "levels")
        self.assertTrue(result.overlay_elf("L01").name.startswith("01_"))


if __name__ == "__main__":
    unittest.main()
