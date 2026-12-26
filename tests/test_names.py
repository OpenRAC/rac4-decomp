"""tools/names.py: the tables, the headers, and the way from an address to a name and back."""
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import gen_bytematch_names
import layout
import names

PARTS_OF = names.parts.__wrapped__
PARTS = {"us": {"game": {"func_00400000": "hero_update"}, "game_data": {"D_00220000": "hero_health"},
                "level_01": {"D_00220000": "sky_color"}, "resident_data": {"D_00170000": "save_state"}},
         "pal": {"pal/game": {"func_00400100__pal": "hero_update"}}}
MACROS = {f"names/{part}.h": {n: s for s, n in symbols.items()} for v in PARTS.values() for part, symbols in v.items()}
TEXT = """/* cflags: -G0 */
#include "common.h"

extern s32 D_00220000;
/* Heals. func_00400000 calls it, and `D_00220000` caps it; see src/game/func_00400000.c. */
void func_00500000(void) {
    func_00400000("func_00400000");
    DNAS_BEGIN(func_00400000, 0, func_00500000);
}
"""


class NamesTest(unittest.TestCase):
    def setUp(self):
        for patcher in (patch.object(names, "parts", PARTS.get), patch.object(layout, "readable_names", MACROS.get)):
            patcher.start()
            self.addCleanup(patcher.stop)

    def test_there_and_back(self):
        text = names.named("src/game/00500000.c", TEXT)
        self.assertIn('#include "common.h"\n#include "names/game.h"\n#include "names/game_data.h"\n\n', text)
        self.assertIn("extern s32 hero_health;", text)
        self.assertIn('    hero_update("func_00400000");\n    DNAS_BEGIN(func_00400000, 0', text)
        self.assertIn("Heals. `hero_update` calls it, and `hero_health` caps it; see src/game/func_00400000.c.", text)
        self.assertEqual(names.named("src/game/00500000.c", names.plain(text)), text)
        self.assertEqual(names.plain(text).replace("`func_00400000`", "func_00400000"), TEXT)

    def test_each_program_has_its_data(self):
        self.assertIn("extern s32 sky_color;", names.named("src/overlays/shared/L01_00500000.c", TEXT))
        self.assertIn("extern s32 D_00220000;", names.named("src/overlays/shared/L02_00500000.c", TEXT))
        self.assertEqual(names.data_program("src/net/01E9A000.c", "D_00170000"), "resident")

    def test_pal_has_its_own_addresses(self):
        text = TEXT.replace("func_00400000(\"", "func_00400100__pal(\"")
        self.assertIn('#include "names/pal/game.h"\n', names.named("src/pal/game/00500000.c", text))
        self.assertNotIn("names/", names.named("src/pal/game/00500000.c", TEXT))

    def test_an_overlay_has_data_where_the_game_has_code(self):
        text = TEXT.replace("extern s32 D_00220000;", "extern s32 D_00220000;\nextern s32 func_00400000[4];")
        self.assertIn("extern s32 func_00400000[4];", names.named("src/overlays/shared/L01_00500000.c", text))
        self.assertIn("extern s32 hero_update[4];", names.named("src/game/00500000.c", text))

    def test_a_function_of_the_pal_disc_alone(self):
        row = dict(symbol="func_00400100__pal", name="hero_reset", tier="descriptive", program="", source="", evidence="")
        tie = dict(symbol="func_00400100", program="", us_symbol="func_00400100__pal", us_program="")
        with patch.object(names, "table", lambda: [row]), patch.object(names, "pal_table", lambda: [tie]):
            self.assertEqual(PARTS_OF("us"), {})
            self.assertEqual(PARTS_OF("pal"), {"pal/game": {"func_00400100": "hero_reset"}})

    def test_an_address_of_another_game(self):
        text = TEXT.replace("Heals.", "From rac3-decomp's func_00400000.")
        text = names.named("src/game/00500000.c", text)
        self.assertIn("From rac3-decomp's func_00400000. `hero_update` calls it", text)

    def test_clash_with_a_local(self):
        text = TEXT.replace("(void) {\n", "(void) {\n    s32 hero_health = 0;\n")
        with self.assertRaises(names.Clash):
            names.named("src/game/00500000.c", text)
        self.assertEqual(len(names.file_problems("src/game/00500000.c", text)), 1)


class RepositoryTest(unittest.TestCase):
    def test_tables_headers_and_sources(self):
        self.assertEqual(names.check(), [])

    def test_bytematch_header(self):
        self.assertEqual(gen_bytematch_names.OUT.read_text(), gen_bytematch_names.header())


if __name__ == "__main__":
    unittest.main()
