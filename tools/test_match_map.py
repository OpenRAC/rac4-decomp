"""Native map updates validate complete translation units before replacing rows."""
from contextlib import redirect_stderr, redirect_stdout
import io
from pathlib import Path
import stat
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_func
from elf_test_objects import ElfSection, ElfSymbol, elf_bytes
import gen_progress_report
import levels
import match_map


FIRST = "func_00100000"
SECOND = "func_00100040"
FIRST_CODE = struct.pack("<III", 0x27820001, 0x03E00008, 0)
SECOND_CODE = struct.pack("<IIII", 0x24820002, 0x0C000000, 0x03E00008, 0)
UNRELATED = (b"# retain this header\r\n"
             b"func_00900000\tsrc/game/00900000.c\tmatch\tfunc_00900000\tmain:.text:00900000:4\t100.000\r\n"
             b"# retain this footer\r\n")


def grouped_object(second=SECOND_CODE, first_name=FIRST):
    return elf_bytes(
        [ElfSection(".text", b""), ElfSection(".text.first", FIRST_CODE),
         ElfSection(".text.second", second), ElfSection(".sdata", b"\0", flags=3)],
        [ElfSymbol(first_name, 2, 0, len(FIRST_CODE)), ElfSymbol(SECOND, 3, 0, len(second)),
         ElfSymbol("D_00200000", 4, 0, 1, symbol_type=1)],
        relocations=[(2, [(0, 7, 3)]), (3, [(4, 4, 1)])])


class NativeUpdateTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="rac4-native-map-")
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.addCleanup(levels.select, levels.V)
        self.definitions = {}
        self.tables = {version: {} for version in ["us", "pal"]}
        self.discs = {version: {} for version in ["us", "pal"]}
        for version in ["us", "pal"]:
            (self.root / "config" / version).mkdir(parents=True)
            (self.root / "config" / version / "map.tsv").write_bytes(UNRELATED)
            (self.root / "config" / version / "functions.tsv").write_text("")
        (self.root / "config/functions.tsv").write_text("")
        self.patches = [patch.object(match_map, "ROOT", str(self.root)),
                        patch.object(levels, "ROOT", str(self.root)),
                        patch.object(gen_progress_report, "source_functions", side_effect=lambda: self.definitions),
                        patch.object(check_func, "places", side_effect=lambda: self.tables[levels.V]),
                        patch.object(check_func, "disc_bytes", side_effect=lambda place: self.discs[levels.V][tuple(place)])]
        for item in self.patches:
            item.start()
            self.addCleanup(item.stop)

    def prepare(self, native="pal", active=None, object_present=True, second=SECOND_CODE):
        levels.select(active or native)
        relative = "src/pal/game/grouped.c" if native == "pal" else "src/game/grouped.c"
        self.source = self.root / relative
        self.source.parent.mkdir(parents=True, exist_ok=True)
        self.source.write_text(f"void {FIRST}(void) {{}}\nvoid {SECOND}(void) {{}}\n")
        self.definitions = {relative: [FIRST, SECOND]}
        table = {FIRST: ("main", ".text", 0x00100000, len(FIRST_CODE), ".text"),
                 SECOND: ("main", ".text", 0x00100040, len(SECOND_CODE), ".text")}
        self.tables = {version: {} for version in ["us", "pal"]}
        self.tables[native] = table
        self.discs[native] = {table[FIRST][:4]: FIRST_CODE, table[SECOND][:4]: SECOND_CODE}
        obj = Path(match_map.object_of(relative))
        obj.parent.mkdir(parents=True, exist_ok=True)
        if object_present:
            obj.write_bytes(grouped_object(second))
        elif obj.exists():
            obj.unlink()
        self.map_path = self.root / "config" / levels.V / "map.tsv"
        self.map_path.write_bytes(UNRELATED)
        return relative

    def update(self, sources=None, allow_source_moves=False):
        with redirect_stdout(io.StringIO()):
            match_map.update_native(sources or [str(self.source)], allow_source_moves=allow_source_moves)

    def test_us_and_pal_grouped_native_sources_preserve_unrelated_bytes(self):
        for native in ["us", "pal"]:
            with self.subTest(native=native):
                relative = self.prepare(native)
                previous = match_map.serialize_row((FIRST, relative, "nomatch", "-", "-", 0.0)).replace(b"\n", b"\r\n")
                self.map_path.write_bytes(UNRELATED + previous)
                self.map_path.chmod(0o640)
                previous_mode = stat.S_IMODE(self.map_path.stat().st_mode)
                self.update()
                self.assertEqual(stat.S_IMODE(self.map_path.stat().st_mode), previous_mode)
                payload = self.map_path.read_bytes()
                self.assertTrue(payload.startswith(UNRELATED))
                rows = {row["name"]: row for row in match_map.read_map(self.map_path)}
                for name in [FIRST, SECOND]:
                    self.assertEqual(rows[name]["status"], "match")
                    self.assertEqual(rows[name]["file"], relative)
                    self.assertEqual(rows[name]["places"], [self.tables[native][name][:4]])

    def test_pal_on_us_needs_no_object_or_disc_bytes(self):
        self.prepare("pal", active="us", object_present=False)
        with patch.object(match_map, "compiled", side_effect=AssertionError("object read")), \
                patch.object(check_func, "disc_bytes", side_effect=AssertionError("disc read")):
            self.update()
        rows = {row["name"]: row for row in match_map.read_map(self.map_path)}
        self.assertEqual([rows[name]["status"] for name in [FIRST, SECOND]], ["other", "other"])
        self.assertEqual(levels.V, "us")
        self.assertTrue(self.map_path.read_bytes().startswith(UNRELATED))

    def test_pal_source_alias_keeps_the_other_us_definition_and_place(self):
        relative = self.prepare()
        alias = FIRST + "__pal"
        self.source.write_text(f"void {alias}(void) {{}}\nvoid {SECOND}(void) {{}}\n")
        self.definitions[relative] = [alias, SECOND]
        us_source = "src/game/collision.c"
        self.definitions[us_source] = [FIRST]
        old_place = ("main", ".text", 0x00100080, len(FIRST_CODE))
        previous = match_map.serialize_row(
            (FIRST, us_source, "match", "func_00100080", "main:.text:00100080:12", 100.0))
        self.map_path.write_bytes(UNRELATED + previous)
        Path(match_map.object_of(relative)).write_bytes(grouped_object(first_name=alias))
        self.update()
        self.assertTrue(self.map_path.read_bytes().startswith(UNRELATED + previous))
        rows = {row["name"]: row for row in match_map.read_map(self.map_path)}
        pal_place = self.tables["pal"][FIRST][:4]
        self.assertEqual(rows[alias]["status"], "match")
        self.assertEqual(rows[alias]["names"], [FIRST])
        self.assertEqual(rows[alias]["places"], [pal_place])
        self.assertEqual(check_func.place_of(alias), pal_place)
        self.assertEqual(check_func.place_of(FIRST), old_place)

        levels.select("us")
        self.update()
        rows = {row["name"]: row for row in match_map.read_map()}
        self.assertEqual(rows[alias]["status"], "other")
        self.assertNotIn(FIRST, rows)

    def test_pal_alias_scope_and_catalogue_ownership_are_checked(self):
        relative = self.prepare()
        for path, name, message in (
            ("src/game/other.c", FIRST + "__pal", "outside src/pal/"),
            ("src/pal/game/other.c", FIRST + "__pal", "multiple PAL definitions"),
        ):
            with self.subTest(path=path):
                self.definitions = {relative: [FIRST, SECOND], path: [name]}
                with self.assertRaisesRegex(ValueError, message):
                    self.update()
                self.assertEqual(self.map_path.read_bytes(), UNRELATED)

    def test_unrelocated_mutation_aborts_the_whole_update(self):
        changed = struct.pack("<I", 0x24820003) + SECOND_CODE[4:]
        self.prepare(second=changed)
        with self.assertRaisesRegex(ValueError, "bytes or object definition differ"):
            self.update()
        self.assertEqual(self.map_path.read_bytes(), UNRELATED)

    def test_linker_fill_after_delay_slot_records_compiled_extent(self):
        self.prepare()
        place = self.tables["pal"][SECOND][:4]
        padded = SECOND_CODE + b"\xCD" * 4
        extent = (*place[:3], len(padded))
        self.tables["pal"][SECOND] = (*extent, ".text")
        self.discs["pal"][extent] = padded
        self.update()
        rows = {row["name"]: row for row in match_map.read_map(self.map_path)}
        self.assertEqual(rows[SECOND]["status"], "match")
        self.assertEqual(rows[SECOND]["places"], [place])
        self.assertEqual(check_func.verdict(SECOND_CODE, {}, 0, padded, False), "MATCH")

    def test_fill_cannot_replace_a_delay_slot_or_follow_live_code(self):
        for code, suffix in (
            (SECOND_CODE[:-4], b"\xCD" * 4),
            (SECOND_CODE[:-8] + struct.pack("<II", 0x24820002, 0), b"\xCD" * 4),
            (SECOND_CODE, struct.pack("<II", 0x24820002, 0xCDCDCDCD)),
        ):
            with self.subTest(code=code, suffix=suffix):
                self.assertEqual(check_func.without_trailing_fill(code + suffix, len(code)),
                                 code + suffix)

    def test_complete_native_source_move_requires_opt_in_and_removed_source(self):
        relative = self.prepare()
        old_path = "src/pal/game/old.c"
        previous = match_map.serialize_row(
            (FIRST, old_path, "match", FIRST, "main:.text:00100000:12", 100.0)
        )
        self.map_path.write_bytes(UNRELATED + previous)
        with self.assertRaisesRegex(ValueError, "belongs to another source"):
            self.update()
        old_source = self.root / old_path
        old_source.touch()
        with self.assertRaisesRegex(ValueError, "belongs to another source"):
            self.update(allow_source_moves=True)
        old_source.unlink()
        self.assertEqual(self.map_path.read_bytes(), UNRELATED + previous)
        missing = match_map.serialize_row(
            ("func_00100080", old_path, "match", "func_00100080", "main:.text:00100080:12", 100.0)
        )
        self.map_path.write_bytes(UNRELATED + previous + missing)
        with self.assertRaisesRegex(ValueError, "removed or moved existing definition"):
            self.update(allow_source_moves=True)
        self.assertEqual(self.map_path.read_bytes(), UNRELATED + previous + missing)
        self.map_path.write_bytes(UNRELATED + previous)
        self.update(allow_source_moves=True)
        rows = {row["name"]: row for row in match_map.read_map(self.map_path)}
        self.assertEqual(rows[FIRST]["file"], relative)
        self.assertEqual(rows[FIRST]["status"], "match")
        self.assertTrue(self.map_path.read_bytes().startswith(UNRELATED))

    def test_shared_pal_row_only_adds_raw_matches_without_relocations(self):
        relative = self.prepare()
        primary = ("level_01", ".text", 0x00100000, len(FIRST_CODE))
        identical = ("level_02", ".text", 0x00200000, len(FIRST_CODE))
        different = ("level_03", ".text", 0x00300000, len(FIRST_CODE))
        self.tables["pal"][FIRST] = (*primary, "shared")
        self.discs["pal"].update({primary: FIRST_CODE, identical: FIRST_CODE,
                                  different: FIRST_CODE[:-1] + b"\x01"})
        catalogue = self.root / "config/pal/functions.tsv"
        catalogue.write_text(
            f"{FIRST}\tshared\t12\t-\t0\t3\t01:00100000,02:00200000,03:00300000\n"
        )
        shared = match_map.native_shared_places()[FIRST]
        for masks, expected in (({}, [primary, identical]), ({0: 0xFFFF}, [primary])):
            with self.subTest(masks=masks):
                row = match_map.native_row(FIRST, relative, {FIRST: (FIRST_CODE, masks)},
                                           self.tables["pal"], shared)
                self.assertEqual(row[2], "match")
                self.assertEqual(row[4], ",".join("%s:%s:%08X:%d" % place for place in expected))

    def test_recorded_us_copies_must_still_be_in_the_catalogue_and_match(self):
        relative = self.prepare("us")
        name = "func_L01_00100000"
        primary, same, changed, stale = [
            ("level_%02d" % i, ".text", i * 0x100000, len(FIRST_CODE)) for i in range(1, 5)]
        self.tables["us"][name] = (*primary, "shared")
        self.discs["us"].update({primary: FIRST_CODE, same: FIRST_CODE, changed: bytes(len(FIRST_CODE))})
        previous = {"name": name, "names": [name], "status": "match",
                    "places": [primary, same, changed, stale]}
        shared = match_map.recorded_shared_places([previous], {name: [primary, same, changed]})
        for masks, expected in (({}, [primary, same]), ({0: 0xFFFF}, [primary])):
            with self.subTest(masks=masks):
                row = match_map.native_row(name, relative, {name: (FIRST_CODE, masks)},
                                           self.tables["us"], shared[name])
                self.assertEqual(match_map.parse_places(row[4]), expected)

    def test_pal_level_c_counted_under_another_catalogue_name_keeps_its_place(self):
        relative = self.prepare()
        name, other = "func_L02_00200000", "func_L01_00100000"
        first = ("level_01", ".text", 0x00100000, len(FIRST_CODE))
        own = ("level_02", ".text", 0x00200000, len(FIRST_CODE))
        self.tables["pal"][other] = (*first, "shared")
        self.discs["pal"].update({first: FIRST_CODE, own: FIRST_CODE})
        at = {(1, 0x00100000): (other, len(FIRST_CODE)), (2, 0x00200000): (other, len(FIRST_CODE))}
        built = {name: (FIRST_CODE, {0: 0xFFFF})}
        row = match_map.native_row(name, relative, built, self.tables["pal"], (), at)
        self.assertEqual(row[2:5], ("match", other, "level_02:.text:00200000:12"))
        self.assertEqual(match_map.native_place(name, self.tables["pal"], {}), (name, None))
        self.assertEqual(match_map.native_row(name, relative, built, self.tables["pal"])[2], "nomatch")

    def test_update_keeps_the_frontbin_copy_of_an_unchanged_match(self):
        relative = self.prepare()
        main_place = "main:.text:00100000:12"
        for twin, kept in (("frontbin:.text:00200000:12", True),
                           ("frontbin:.text:00200000:16", False)):
            for first, same in ((main_place, True), ("main:.text:00100080:12", False)):
                with self.subTest(twin=twin, first=first):
                    previous = match_map.serialize_row(
                        (FIRST, relative, "match", FIRST, first + "," + twin, 100.0))
                    self.map_path.write_bytes(UNRELATED + previous)
                    self.update()
                    rows = {row["name"]: row for row in match_map.read_map(self.map_path)}
                    expected = [self.tables["pal"][FIRST][:4]]
                    if kept and same:
                        expected.append(("frontbin", ".text", 0x00200000, 12))
                    self.assertEqual(rows[FIRST]["places"], expected)
                    self.assertEqual(rows[SECOND]["places"], [self.tables["pal"][SECOND][:4]])

    def test_invalid_admissions_preserve_the_baseline(self):
        cases = ["collision", "duplicate", "removed", "moved", "catalogue", "object", "alias", "outside"]
        for case in cases:
            with self.subTest(case=case):
                relative = self.prepare("us" if case == "alias" else "pal", active="pal",
                                        object_present=case != "object")
                sources = None
                if case == "collision":
                    self.definitions["src/game/collision.c"] = [FIRST]
                    collision = self.root / "src/game/collision.c"
                    collision.parent.mkdir(parents=True, exist_ok=True)
                    collision.write_text(f"void {FIRST}(void) {{}}\n")
                elif case == "duplicate":
                    self.definitions[relative].append(FIRST)
                    with self.source.open("a") as source:
                        source.write(f"void {FIRST}(void) {{}}\n")
                elif case == "removed":
                    self.definitions[relative].remove(SECOND)
                    self.source.write_text(f"void {FIRST}(void) {{}}\n")
                    self.map_path.write_bytes(UNRELATED + match_map.serialize_row(
                        (SECOND, relative, "match", SECOND, "main:.text:00100040:16", 100.0)))
                elif case == "moved":
                    self.map_path.write_bytes(UNRELATED + match_map.serialize_row(
                        (FIRST, "src/pal/game/old.c", "match", FIRST, "main:.text:00100000:12", 100.0)))
                elif case == "catalogue":
                    del self.tables["pal"][SECOND]
                elif case == "outside":
                    outside = self.root / "outside.c"
                    outside.write_text(f"void {FIRST}(void) {{}}\n")
                    sources = [str(outside)]
                before = self.map_path.read_bytes()
                with self.assertRaises(ValueError):
                    self.update(sources)
                self.assertEqual(self.map_path.read_bytes(), before)

    def test_cli_write_is_exclusive_but_check_can_follow_update(self):
        with patch.object(sys, "argv", ["match_map.py", "--write", "--update-native", "source.c"]), \
                redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as error:
            match_map.main()
        self.assertEqual(error.exception.code, 2)
        with patch.object(sys, "argv", ["match_map.py", "--update-native", "source.c", "--check"]), \
                patch.object(match_map, "update_native") as update, patch.object(match_map, "check", return_value=0) as check, \
                self.assertRaises(SystemExit) as error:
            match_map.main()
        self.assertEqual(error.exception.code, 0)
        update.assert_called_once_with(["source.c"], allow_source_moves=False)
        check.assert_called_once_with()


class ExtentTests(unittest.TestCase):
    def test_shared_pal_function_protects_its_early_return(self):
        for key in (("main", ".text"), match_map.FRONTBIN_TEXT):
            with self.subTest(key=key):
                disc = FakeDisc({}, {(*key, 0x1000): ("whole", 92)})
                built = {"whole": (bytes(92), {}), "part": (bytes(12), {})}
                hits = {"part": (key, [0x100C]), "whole": (key, [0x1000])}
                self.assertEqual(match_map.protect_catalogue_hits(hits, built, disc),
                                 {"whole": (key, [0x1000])})
                # An unproved inventory entry can still be recut by a unique find.
                del hits["whole"]
                self.assertEqual(match_map.protect_catalogue_hits(hits, built, disc), hits)

    def test_only_a_different_overlapping_extent_conflicts(self):
        key = ("level_00", ".text")
        claimed = match_map.Extents([("level_00", ".text", 0x1000, 0x40),
                                     ("level_00", ".text", 0x1100, 0x10),
                                     ("main", ".text", 0x1020, 0x10)])
        for address, size, overlaps in ((0x1000, 0x40, False),   # the proven function itself
                                        (0x1014, 0x2C, True),    # its tail
                                        (0x0FF0, 0x14, True),    # running into it
                                        (0x1000, 0x20, True),    # its head only
                                        (0x0FF0, 0x10, False),   # ending where it starts
                                        (0x1040, 0xC0, False),   # between two
                                        (0x1040, 0xC4, True),
                                        (0x1110, 0x10, False)):
            with self.subTest(address=address, size=size):
                self.assertIs(claimed.overlaps(key, address, size), overlaps)
        self.assertFalse(claimed.overlaps(("frontbin", ".text"), 0x1014, 4))
        self.assertTrue(claimed.overlaps(key, 0x1000, 0x40, same=True))
        self.assertFalse(claimed.overlaps(key, 0x0FF0, 0x10, same=True))

    def test_a_long_extent_is_seen_past_later_short_ones(self):
        claimed = match_map.Extents([("main", ".text", 0x1000, 0x100),
                                     ("main", ".text", 0x1010, 0x10)])
        self.assertTrue(claimed.overlaps(("main", ".text"), 0x1080, 8))


class FakeDisc:
    def __init__(self, finds, names):
        self.finds, self.names = finds, names

    def find(self, key, code, masks):
        return self.finds.get((key, code), [])


class NativeFrontbinTwinTests(unittest.TestCase):
    def test_pal_search_skips_a_tail_inside_a_predicted_menu_copy(self):
        fb = match_map.FRONTBIN_TEXT
        native = {FIRST: (FIRST, "src/pal/game/a.c", "match", FIRST, "main:.text:00100000:12", 100.0)}
        built = {FIRST: (FIRST_CODE, {})}
        disc = FakeDisc({(fb, FIRST_CODE): [0x300000, 0x300100]},
                        {(*fb, 0x300000): ("head", 4), (*fb, 0x300004): ("tail", 8)})
        offsets = [(0x100000, 0x200000)]
        claimed, searched, twins, _ = match_map.native_extents(native, built, disc, offsets, protect_twins=True)
        self.assertEqual(twins, {FIRST: (fb, [0x300000])})
        self.assertTrue(searched.overlaps(fb, 0x300004, 8))
        self.assertFalse(searched.overlaps(fb, 0x300000, 12))
        self.assertFalse(searched.overlaps(fb, 0x30000C, 8))
        self.assertFalse(searched.overlaps(fb, 0x300104, 8))
        self.assertFalse(claimed.overlaps(fb, 0x300000, 12, same=True))

    def test_no_twin_protection_without_prediction_or_outside_pal(self):
        fb = match_map.FRONTBIN_TEXT
        native = {FIRST: (FIRST, "src/pal/game/a.c", "match", FIRST, "main:.text:00100000:12", 100.0)}
        built = {FIRST: (FIRST_CODE, {})}
        disc = FakeDisc({(fb, FIRST_CODE): [0x300000]}, {(*fb, 0x300000): ("head", 4)})
        for offsets, pal in (([], True), ([(0x100000, 0x200000)], False)):
            _, searched, _, _ = match_map.native_extents(native, built, disc, offsets, protect_twins=pal)
            self.assertFalse(searched.overlaps(fb, 0x300004, 8))
            self.assertEqual(searched.overlaps(("main", ".text"), 0x100004, 8), pal)

    def test_twins_need_an_inventory_start_outside_other_proven_extents(self):
        fb = match_map.FRONTBIN_TEXT
        native = {
            "func_00100000": ("func_00100000", "src/pal/a.c", "match", "func_00100000",
                              "main:.text:00100000:12", 100.0),
            "func_00100040": ("func_00100040", "src/pal/b.c", "match", "func_00100040",
                              "main:.text:00100040:16", 100.0),
            "func_00100080": ("func_00100080", "src/pal/c.c", "nomatch", "-", "-", 0.0),
            "func_L00_00500000": ("func_L00_00500000", "src/pal/d.c", "match", "func_L00_00500000",
                                  "level_00:.text:00500000:12", 100.0),
            "func_FB_00300100": ("func_FB_00300100", "src/pal/e.c", "match", "func_FB_00300100",
                                 "frontbin:.text:00300100:32", 100.0),
        }
        built = {name: (name.encode(), {}) for name in native}
        built["func_00100040"] = (b"own C in frontbin".ljust(32), {})   # FB_00300100's size
        finds = {(fb, b"func_00100000"): [0x00300000, 0x00300010],
                 (fb, b"own C in frontbin".ljust(32)): [0x00300104, 0x00300100],
                 (fb, b"func_00100080"): [0x00300200],
                 (fb, b"func_L00_00500000"): [0x00300300]}
        native["func_00100040"] = native["func_00100040"][:4] + ("main:.text:00100040:32", 100.0)
        names = {(*fb, a): ("func_FB_%08X" % a, 12) for a in (0x00300000, 0x00300100, 0x00300104,
                                                              0x00300200, 0x00300300)}
        claimed = match_map.Extents(match_map.parse_places(row[4]) [0]
                                    for row in native.values() if row[2] == "match")
        hits, info = match_map.native_frontbin_twins(native, built, FakeDisc(finds, names), claimed)
        self.assertEqual(hits, {"func_00100000": (fb, [0x00300000])})
        self.assertEqual(info, {"func_00100000": ("text", 0x00100000)})

    def test_twins_take_only_the_copy_the_pairs_predict(self):
        fb = match_map.FRONTBIN_TEXT
        native = {"func_00108000": ("func_00108000", "src/pal/a.c", "match", "func_00108000",
                                    "main:.text:00108000:20", 100.0)}
        built = {"func_00108000": (b"short setter".ljust(20), {})}
        # the same short code starts a function far away, and at the predicted copy
        finds = {(fb, b"short setter".ljust(20)): [0x00103000, 0x00107D80]}
        names = {(*fb, a): ("func_FB_%08X" % a, 20) for a in (0x00103000, 0x00107D80)}
        offsets = match_map.frontbin_offsets({"func_FB_00102D80": "func_00103000",
                                              "func_FB_00107E00": "func_00108080"})
        self.assertEqual(offsets, [(0x00103000, -0x280), (0x00108080, -0x280)])
        self.assertEqual(match_map.frontbin_copy(offsets, 0x00108000), 0x00107D80)
        self.assertIsNone(match_map.frontbin_copy([], 0x00108000))
        disc = FakeDisc(finds, names)
        hits, _ = match_map.native_frontbin_twins(native, built, disc, match_map.Extents(()), offsets)
        self.assertEqual(hits, {"func_00108000": (fb, [0x00107D80])})
        del names[(*fb, 0x00107D80)]               # the copy is not cut yet: the map cuts it
        hits, _ = match_map.native_frontbin_twins(native, built, disc, match_map.Extents(()), offsets)
        self.assertEqual(hits, {"func_00108000": (fb, [0x00107D80])})
        finds[(fb, b"short setter".ljust(20))] = [0x00103000]    # other code there: no twin, not the other
        hits, _ = match_map.native_frontbin_twins(native, built, disc, match_map.Extents(()), offsets)
        self.assertEqual(hits, {})


class UsInfoTests(unittest.TestCase):
    CATALOGUE = {
        "func_0011A180": ("main", "core.text", 0x0011A180, 32, "function"),
        "func_003FB4E0": ("main", ".text", 0x003FB4E0, 68, "function"),
        "func_00400000": ("main", ".text", 0x00400000, 16, "function"),
        "func_L00_00753168": ("level_00", ".text", 0x00753168, 8, "shared"),
    }

    def info(self, names):
        with patch.object(gen_progress_report, "load_functions",
                          return_value={"func_L01_00410000": {"seg": "ovl_01", "addr": 0x00410000}}), \
                patch.object(match_map, "us_catalogue", return_value=self.CATALOGUE):
            return match_map.us_info(names)

    def test_c_counted_under_another_catalogue_name_keeps_its_own_address(self):
        info = self.info(["func_L00_004F34F8", "func_L01_00627378", "func_003FB4F0",
                          "func_0011A190", "func_FB_00500000"])
        self.assertEqual(info["func_L00_004F34F8"], ("overlay", 0x004F34F8))
        self.assertEqual(info["func_L01_00627378"], ("overlay", 0x00627378))
        self.assertEqual(info["func_003FB4F0"], ("text", 0x003FB4F0))
        self.assertEqual(info["func_0011A190"], ("core_text", 0x0011A190))
        self.assertEqual(info["func_FB_00500000"], ("frontbin", 0x00500000))

    def test_lists_and_catalogue_still_come_first(self):
        info = self.info(["func_L01_00410000", "func_L00_00753168", "func_00900000", "helper"])
        self.assertEqual(info["func_L01_00410000"], ("overlay", 0x00410000))
        self.assertEqual(info["func_L00_00753168"], ("overlay", 0x00753168))
        self.assertNotIn("func_00900000", info)     # outside every main section
        self.assertNotIn("helper", info)


JR_RA, NOP, POP, FILL = 0x03E00008, 0, 0x27BD0010, 0xCDCDCDCD
MOVE, JAL, BNEZ_3 = 0x0080102D, 0x0C000010, 0x14400003


def code(*words):
    return struct.pack("<%dI" % len(words), *words)


class Recut(unittest.TestCase):
    """The entries whose end the C proves (match_map.recut())."""

    def test_removed_functions_leave_no_code(self):
        self.assertTrue(match_map.recut(code(MOVE, JR_RA, POP), code(MOVE, JR_RA, POP, NOP, POP, NOP, POP, FILL)))

    def test_code_after_the_return_is_not_a_leftover(self):
        for rest in ((MOVE, JR_RA, NOP), (JAL, NOP), (BNEZ_3, NOP)):
            self.assertFalse(match_map.recut(code(MOVE, JR_RA, POP), code(MOVE, JR_RA, POP, *rest)))

    def test_code_that_falls_through_proves_nothing(self):
        self.assertFalse(match_map.recut(code(MOVE, MOVE, MOVE), code(MOVE, MOVE, MOVE, POP)))

    def test_a_branch_past_the_end_belongs_to_the_function(self):
        c = code(BNEZ_3, NOP, JR_RA, NOP, JR_RA, MOVE)
        self.assertTrue(match_map.recut(c, c[:16]))

    def test_two_functions_in_a_row_stay_two(self):
        c = code(MOVE, NOP, JR_RA, NOP, JR_RA, MOVE)
        self.assertFalse(match_map.recut(c, c[:16]))


if __name__ == "__main__":
    unittest.main(verbosity=2)
