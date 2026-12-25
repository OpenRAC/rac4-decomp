"""tools/move_src.py: the table of moved files, moves in both directions, and the units' names."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import move_src

OLD, NEW = "src/game/00400000.c", "src/game/camera/camera_update.c"
ROW = ("func_00400000", OLD, NEW)


class Repo(tempfile.TemporaryDirectory):
    def __enter__(self):
        root = Path(super().__enter__()).resolve()
        subprocess.run(["git", "init", "-q"], cwd=root, check=True)
        files = {OLD: "void func_00400000(void) {}\n", move_src.TABLE: move_src.render([ROW]),
                 "docs/a.md": f"see `{OLD}` and x{OLD}\n", "docs/history/b.md": f"{OLD}\n"}
        for name, text in files.items():
            (root / name).parent.mkdir(parents=True, exist_ok=True)
            (root / name).write_text(text)
        return root


class MoveSourceTest(unittest.TestCase):
    def test_repository(self):
        self.assertEqual(move_src.check(move_src.ROOT), [])

    def test_both_directions(self):
        with Repo() as root:
            self.assertEqual(len(move_src.check(root)), 1)
            move_src.apply(root, {OLD: NEW})
            self.assertEqual(move_src.check(root), [])
            self.assertEqual((root / "docs/a.md").read_text(), f"see `{NEW}` and x{OLD}\n")
            self.assertEqual((root / "docs/history/b.md").read_text(), f"{OLD}\n")
            self.assertEqual(move_src.unit_name(NEW, root), "game/00400000")
            with self.assertRaises(ValueError):
                move_src.apply(root, {OLD: NEW})
            move_src.apply(root, {NEW: OLD})
            self.assertEqual((root / "docs/a.md").read_text(), f"see `{OLD}` and x{OLD}\n")

    def test_dry_run(self):
        with Repo() as root:
            move_src.apply(root, {OLD: NEW}, dry_run=True)
            self.assertTrue((root / OLD).is_file())

    def test_rows(self):
        self.assertEqual(move_src.problems([ROW, ("func_L01_00500000", "src/overlays/shared/L01_00500000.c",
                                                  "src/overlays/shared/moby/L01_00500000.c")]), [])
        for bad in (("func_4", OLD, NEW), ("func_00400000", OLD, "src/game/Camera/a.c"),
                    ("func_00400000", OLD, "src/game/camera/doIt.c"), ("func_00400000", OLD, "src/pal/game/a.c")):
            self.assertEqual(len(move_src.problems([bad])), 1, bad)
        self.assertTrue(move_src.problems([ROW, ("func_00400010", "src/game/00400010.c", NEW)]))

    def test_unmoved_unit(self):
        self.assertEqual(move_src.unit_name("src/libm/e_sqrt.c"), "libm/e_sqrt")


if __name__ == "__main__":
    unittest.main()
