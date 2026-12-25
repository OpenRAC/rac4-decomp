"""Regression tests for the near-miss index."""

import sys
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

import nonmatching


class IndexTests(unittest.TestCase):
    def test_commands_preserve_curated_pal_rows(self):
        name = "func_00400000"
        pal_rows = [
            f"| [`{name}`](pal/shared/{name}.c) | pal/shared | 16 | SIZE 24/16. Preserve [notes](notes.md). |",
            f"| [{name}](pal/l01_station/{name}.c) | pal/l01_station | 20 | BYTES 4/20. Other placement. |",
        ]
        with TemporaryDirectory() as temp:
            root = Path(temp)
            archive = root / "nonmatching"
            archive.mkdir()
            index = archive / "README.md"
            index.write_text("\n".join(pal_rows) + "\n", encoding="utf-8")
            candidate = root / "candidate.c"
            candidate.write_text("/* candidate */\n", encoding="utf-8")
            legacy = archive / "game" / f"{name}.c"
            legacy_row = f"| [`{name}`](game/{name}.c) | game | 16 | BYTES 4/16 |"

            commands = [
                (["readme"], []),
                (["stage", f"{name}=candidate.c", "BYTES 4/16"], [legacy_row]),
                (["readme"], [legacy_row]),
                (["drop", name], []),
            ]
            with (
                patch.object(nonmatching, "ROOT", root),
                patch.object(nonmatching, "DIR", archive),
                patch.object(nonmatching.layout, "catalogue", return_value={name: {"size": 16}}),
                patch.object(nonmatching.layout, "nonmatching_path", return_value=legacy),
            ):
                for args, legacy_rows in commands:
                    with self.subTest(command=args[0]), patch.object(sys, "argv", ["nonmatching.py", *args]):
                        nonmatching.main()
                        self.assertEqual(
                            index.read_text(encoding="utf-8").splitlines()[7:],
                            legacy_rows + pal_rows,
                        )

    def test_an_empty_archive_says_so(self):
        with TemporaryDirectory() as temp:
            archive = Path(temp)
            with patch.object(nonmatching, "DIR", archive), patch.object(sys, "argv", ["nonmatching.py", "readme"]):
                nonmatching.main()
                nonmatching.main()
            self.assertEqual((archive / "README.md").read_text(encoding="utf-8"), nonmatching.EMPTY)


if __name__ == "__main__":
    unittest.main()
