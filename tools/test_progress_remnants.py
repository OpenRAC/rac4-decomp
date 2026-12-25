"""progress.remnants(): which entries of the tables are finished without a source."""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import progress  # noqa: E402


class Remnants(unittest.TestCase):
    INV = {"main": [("core.text", 0x11A180, 32, "function"), ("core.text", 0x11A1A0, 4, "remnant")]}
    CAT = [("func_L01_005EC574", "shared", 16, "9c95bec96df79bb4", True, [(1, 0x5EC574)]),
           ("func_L01_005EC590", "shared", 16, "0c95bec96df79bb4", False, [(1, 0x5EC590)])]

    def test_only_remnants_are_finished(self):
        self.assertEqual(progress.remnants(self.INV, self.CAT), {"func_0011A1A0", "func_L01_005EC574"})


if __name__ == "__main__":
    unittest.main()
