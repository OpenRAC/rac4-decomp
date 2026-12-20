import importlib.util
from pathlib import Path
import subprocess
import tempfile
import unittest

spec = importlib.util.spec_from_file_location(
    "check_repository", Path(__file__).resolve().parent.parent / "tools/check_repository.py")
cr = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cr)

US = "func_00400000\tsrc/game/00400000.c\tmatch\tfunc_00400000\tmain:.text:00400000:8\t100.00\n"
PAL = "func_00400000__pal\tsrc/pal/game/00400100.c\tmatch\tfunc_00400100\tmain:.text:00400100:8\t100.00\n"
GOOD = {
    "config/us/map.tsv": US,
    "config/pal/map.tsv": PAL,
    "config/us/inventory.tsv": "main\t.text\t00400000\t8\tfunction\n",
    "config/pal/inventory.tsv": "main\t.text\t00400100\t8\tfunction\n",
    "src/game/00400000.c": "extern int D_00200000;\n",
    "src/pal/game/00400100.c": "extern int D_00200080;\n",
}


class CheckRepository(unittest.TestCase):
    def run_check(self, **changed):
        files = {**GOOD, **changed.get("files", {})}
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            subprocess.run(["git", "init", "-q"], cwd=root, check=True)
            for rel, text in files.items():
                (root / rel).parent.mkdir(parents=True, exist_ok=True)
                (root / rel).write_text(text)
            return cr.check(root)

    def assert_error(self, part, files):
        errors, _ = self.run_check(files=files)
        self.assertEqual(len(errors), 1, errors)
        self.assertIn(part, errors[0])

    def test_good(self):
        self.assertEqual(self.run_check()[0], [])

    def test_pal_addresses(self):
        pal_copy = {"src/game/00400000.c": "extern int D_00200080;\n"}
        self.assert_error("same data addresses", pal_copy)
        listed = {**pal_copy, "config/same_addresses.txt": "# why\nsrc/game/00400000.c\n"}
        self.assertEqual(self.run_check(files=listed)[0], [])

    def test_pal_addresses_without_suffix(self):
        self.assert_error("same data addresses", {
            "src/game/00400000.c": "extern int D_00200080;\n", "config/pal/map.tsv": PAL.replace("__pal", "")})

    def test_stale_exception(self):
        self.assert_error("no longer needs", {"config/same_addresses.txt": "src/game/00400000.c\n"})

    def test_missing_source(self):
        self.assert_error("does not exist", {"config/us/map.tsv": US + US.replace("00400000", "00400010")})

    def test_unlisted_places(self):
        level = US.replace("main:.text:00400000:8", "level_01:.text:00500000:16")
        row = "func_00400000\tmain\t{}\tab\t0\t2\t00:00480000,01:00500000\n"
        for files, n in (({}, 0),
                         ({"config/us/inventory.tsv": "main\t.text\t00400000\t24\tfunction\n"}, 1),
                         ({"config/us/inventory.tsv": "main\t.text\t00400010\t8\tfunction\n"}, 1),
                         ({"config/us/map.tsv": level, "config/us/functions.tsv": row.format(16)}, 0),
                         ({"config/us/map.tsv": level, "config/us/functions.tsv": row.format(12)}, 1)):
            _, counts = self.run_check(files=files)
            self.assertEqual((counts["unlisted_us_places"], counts["unlisted_pal_places"]), (n, 0), files)

    def test_shared_catalogue_name_only_conflicts_at_the_same_placement(self):
        source = "src/game/00400010.c"
        shared = f"func_00400010\t{source}\tmatch\tfunc_00400000\t{{}}\t100.00\n"
        for placement, expected in (("level_01:.text:00400000:8", 0), ("main:.text:00400000:8", 1)):
            with self.subTest(placement=placement):
                _, counts = self.run_check(files={
                    "config/us/map.tsv": US + shared.format(placement),
                    source: "void func_00400010(void) {}\n",
                })
                self.assertEqual(counts["shared_us_places"], expected)

    def test_disassembly(self):
        # Put together here, so this file does not look like disassembly itself.
        for numbers in ("100000 24020001", "0010 00100000 24020001"):
            self.assert_error("disassembly", {"docs/note.md": f"/* {numbers} */ addiu $v0, $zero, 1\n"})

    def test_stray_file(self):
        self.assert_error("top level", {"PLAN.md": "x\n"})
        self.assert_error("unknown top-level folder", {"notes/a.md": "x\n"})

    def test_steering(self):
        code = GOOD["src/game/00400000.c"]
        self.assert_error("register pin", {"src/game/00400000.c": code + 'register int a __asm__("$4");\n'})
        self.assert_error("empty asm barrier", {"src/game/00400000.c": code + '__asm__ volatile("");\n'})
        self.assertEqual(self.run_check(files={"src/game/00400000.c": code + '/* __asm__("") */\n'})[0], [])

    def test_ratchet(self):
        _, counts = self.run_check(files={"src/game/00400000.c": "volatile int D_00200000;\n"})
        self.assertEqual(counts["volatile"], 1)
        self.assertEqual(cr.ratchet_errors({"volatile": 1}, {"volatile": 1}), [])
        self.assertEqual(len(cr.ratchet_errors({"volatile": 2}, {"volatile": 1})), 1)
        self.assertEqual(len(cr.ratchet_errors({"new": 0}, {})), 1)


if __name__ == "__main__":
    unittest.main()
