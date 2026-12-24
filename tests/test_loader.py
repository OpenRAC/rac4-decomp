"""The loader (SCUS_974.65 / SCES_532.85) in the tables and tools. No game dump or toolchain."""
import re
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tests"), str(ROOT / "tools")]
from test_audit_relocs import object_bytes      # first: the tools put their own folder in front
import audit_loader_relocs
import gen_progress_report
import inventory
import layout
import levels
import match_map
import progress


class NameTests(unittest.TestCase):
    def test_a_readable_name_is_read_as_its_address_name(self):
        text = ('#include "common.h"\n#include "names/loader.h"\n\n/* Ends it. */\n'
                'void loader_kernel_exit(s32 status) {\n    loader_exit_with_tlb_reset(status);\n}\n')
        self.assertEqual(layout.definitions(text), ["func_00800158"])
        self.assertEqual(layout.definition_span(text, "func_00800158"), (3, 7))
        self.assertIn("func_008007C8(status)", layout.address_names(text))

    def test_a_file_without_the_header_stays_as_it_is(self):
        text = "void loader_kernel_exit(s32 status) {\n}\n"
        self.assertEqual(layout.address_names(text), text)

    def test_each_name_and_each_address_is_there_once(self):
        lines = re.findall(r"^#define (\w+) (\w+)$", (ROOT / "include/names/loader.h").read_text(), re.M)
        self.assertEqual(len({n for n, _ in lines}), len(lines))
        self.assertEqual(len({a for _, a in lines}), len(lines))
        self.assertLessEqual({a for _, a in lines if a.startswith("func_")}, set(layout.loader()))

    def test_every_function_of_src_loader_is_in_the_inventory(self):
        found = [n for path, names in gen_progress_report.source_functions().items()
                 if path.startswith("src/loader/") for n in names]
        self.assertEqual(len(set(found)), len(found))
        self.assertLessEqual(set(found), set(layout.loader()))


class InventoryTests(unittest.TestCase):
    def test_only_frontbin_marks_its_names(self):
        self.assertEqual(inventory.function_name("loader", 0x800008), "func_00800008")
        self.assertEqual(inventory.function_name("frontbin", 0x3F1000), "func_FB_003F1000")

    def test_the_packed_image_is_no_data(self):
        image = b"WAD" + struct.pack("<I", 0x40) + bytes(9) + bytes([7]) * 0x30
        data = bytes(0x1000) + b"TEXT" * 4 + b"text" * 4 + image
        cut = inventory.without_image([(".text", 0, b"TEXT" * 4), (".rodata", 0x10, b"text" * 4 + image)], data)
        self.assertEqual([b for _, _, b in cut], [b"TEXT" * 4, b"text" * 4])


class MapTests(unittest.TestCase):
    def test_a_loader_name_is_looked_up_in_the_loader(self):
        catalogue = {"func_00800008": ("loader", ".text", 0x800008, 332, "loader"),
                     "func_00800160": ("loader", ".text", 0x800160, 720, "loader"),
                     "func_003F1000": ("main", ".text", 0x3F1000, 12, ".text")}
        self.assertEqual(match_map.name_info("func_00800158", catalogue), ("loader", 0x800158))
        self.assertIsNone(match_map.name_info("func_00900000", catalogue))
        self.assertEqual(match_map.search_order("func_00800158", "loader", None), [[("loader", ".text")]])


class ProgressTests(unittest.TestCase):
    def test_the_loader_is_a_category_of_its_own(self):
        was = levels.V
        try:
            for version in ("us", "pal"):
                levels.select(version)
                rows = inventory.read_inventory()["loader"]
                core, loader, files, _, _ = progress.state()
                self.assertEqual([f["addr"] for f in loader], [a for _, a, _, _ in rows])
                self.assertFalse([f for f in core if f["program"] == "loader"])
                units = progress.program_units(loader, files, [], "loader/")
                self.assertTrue(all(u["name"].startswith("loader/") for u in units))
                self.assertEqual({c for u in units for c in u["metadata"]["progress_categories"]}, {"loader"})
        finally:
            levels.select(was)


class RelocationTests(unittest.TestCase):
    def checker(self, call, zero_data):
        text = struct.pack("<2I", 0x0C000000 | call >> 2, 0)
        sections = [(0x800000, len(text), ".text", text), (zero_data, 0x10, ".sbss", b"")]
        # The synthetic object's function has a fixed name; here it stands for one of the loader's.
        return audit_loader_relocs.LoaderChecker(
            [{"name": "func_L01_00110000", "places": [("loader", ".text", 0x800000, 8)]}], sections)

    def check(self, checker, target):
        import io
        from elftools.elf.elffile import ELFFile
        name, data = object_bytes(struct.pack("<2I", 0x0C000000, 0), target)
        checker.check_elf(ELFFile(io.BytesIO(data)), "putc.o", {name}, set())
        return checker.checked, len(checker.mismatches), len(checker.unresolved)

    def test_a_call_goes_to_the_address_of_its_name(self):
        self.assertEqual(self.check(self.checker(0x800100, 0x99C080), "func_00800100"), (1, 0, 0))
        self.assertEqual(self.check(self.checker(0x800108, 0x99C080), "func_00800100"), (1, 1, 0))
        self.assertEqual(self.check(self.checker(0x800100, 0x99C080), "somewhere"), (1, 0, 1))

    def test_a_library_symbol_goes_to_the_loaders_copy(self):
        self.assertEqual(self.check(self.checker(0x802710, 0x99C080), "__divdi3"), (1, 0, 0))

    def test_only_zero_initialised_data_moves_on_pal(self):
        checker = self.checker(0x800100, 0x99D080)
        self.assertEqual(checker.named_address("D_0099D580"), 0x99E580)
        self.assertEqual(checker.named_address("D_00806080"), 0x806080)
        self.assertEqual(checker.named_address("func_00800100"), 0x800100)
        self.assertEqual(checker.lib_syms["__CTOR_LIST__"], 0x99D080)


if __name__ == "__main__":
    unittest.main()
