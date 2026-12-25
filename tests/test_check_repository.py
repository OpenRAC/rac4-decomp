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

    def test_filler_arithmetic_is_refused_even_marked(self):
        code = GOOD["src/game/00400000.c"]
        filler = "/* FAKEMATCH: a dead store */\nx = x" + " * x" * 12 + ";\n"
        errors, _ = self.run_check(files={"src/game/00400000.c": code + filler})
        self.assertTrue(any("filler arithmetic" in e for e in errors), errors)
        self.assertEqual(self.run_check(files={"src/game/00400000.c": code + "y = x * x * x * x * x * x * x * x * x;\n"})[0], [])

    def test_stack_args_go_together(self):
        code = GOOD["src/game/00400000.c"]
        proto = "s32 func_00400000(s32 a) STACK_ARGS;\n"
        flag = "/* cflags: @stackargs -G16 */\n"
        self.assertEqual(self.run_check(files={"src/game/00400000.c": flag + proto + code})[0], [])
        self.assert_error("go together", {"src/game/00400000.c": proto + code})
        self.assert_error("go together", {"src/game/00400000.c": flag + code})

    def test_flags_line_is_where_the_build_reads_it(self):
        code, flag = GOOD["src/game/00400000.c"], "/* cflags: -G0 */\n"
        self.assertEqual(self.run_check(files={"src/game/00400000.c": "\n\n" + flag + code})[0], [])
        self.assert_error("first three lines", {"src/game/00400000.c": "\n\n\n" + flag + code})

    def test_constant_registers(self):
        fixed = 'register vu0_q zero __asm__("$0");\nregister vu0_q vu0_vf0 __asm__("vf0");\n'
        self.assertEqual(self.run_check(files={"include/vu0_fixed.h": fixed})[0], [])
        self.assert_error("register pin", {"include/vu0_fixed.h": 'register vu0_q v __asm__("$8");\n'})
        self.assert_error("register pin", {"include/vu0.h": fixed})
        gp = 'static __inline__ void *CpuGp(void) { register void *gp __asm__("$28"); return gp; }\n'
        self.assertEqual(self.run_check(files={"include/cpu.h": gp})[0], [])
        self.assert_error("register pin", {"include/vu0.h": gp})
        self.assert_error("register pin", {"src/game/00400000.c": GOOD["src/game/00400000.c"] + fixed})

    def test_fakematch(self):
        pin = 'register int a __asm__("$4");\n'
        source = "src/game/00400000.c"
        code = GOOD[source] + "void func_00400000(void) {\n    /* FAKEMATCH: keeps a in\n     * its register. */\n    " + pin
        table = cr.fakematch.HEADER + source + "\tfunc_00400000\tkeeps a in its register\n"
        listed = {"config/fakematch.tsv": table}
        self.assertEqual(self.run_check(files={source: code + "}\n", **listed})[0], [])
        self.assert_error("disagrees", {source: code + "}\n"})
        self.assert_error("disagrees", listed)
        self.assert_error("register pin", {source: code + "    " + pin + "}\n", **listed})
        self.assert_error("no reason", {
            source: GOOD[source] + "/* FAKEMATCH: */\n",
            "config/fakematch.tsv": cr.fakematch.HEADER + source + "\t-\t\n"})

    def test_dnas_blocks(self):
        table = "# head\nfunc_00400000\t0\t0x10\t0x8\nfunc_00400000\t1\t0x40\t0x8\n"
        good = """/* DNAS_BEGIN(func_X, 7, d) in a comment */
extern void func_00400800(int, int, int, unsigned int);
void func_00400000(void) {
    char *t;
    DNAS_BEGIN(func_00400000, 0, func_00400800);
    g(DNAS_STRING("GET http://x (1)\\r\\n"));
    DNAS_END_ONCE(func_00400000, 0);
    DNAS_BEGIN(func_00400000, 1, func_00400800);
    DNAS_BYTES(t, 0x30, 255,
        0x4C);
    DNAS_END(func_00400000, 1, func_00400800);
}
"""
        source = "src/game/00400000.c"

        def files(text, rel=source, tables=("us", "pal")):
            return {rel: text, **{f"config/{v}/dnas_blocks.tsv": table for v in tables}}
        self.assertEqual(self.run_check(files=files(good))[0], [])
        self.assertEqual(self.run_check(files=files(good.replace("func_00400000", "func_00400000__pal"),
                                                    "src/pal/game/00400100.c"))[0], [])
        end = "    DNAS_END(func_00400000, 1, func_00400800);\n"
        for old, new, part in (
                (end, "", "block 1 of func_00400000 has no DNAS_END"),
                ("DNAS_END_ONCE(func_00400000, 0)", "DNAS_END(func_00400000, 0, func_00400900)", "does not end the block"),
                ("DNAS_END_ONCE(func_00400000, 0)", "DNAS_END_ONCE(func_00400000)", "DNAS_END_ONCE takes"),
                (end, end + '    g(DNAS_STRING("late"));\n', "DNAS_STRING outside a block"),
                ('"GET http://x (1)\\r\\n"', '"GET " "x"', "one string literal"),
                ('"GET http://x (1)\\r\\n"', '"%d"', "without a %"),
                ("0x4C)", "0x4C + 1)", "byte constants"),
                (" 255,", " 256,", "byte constants"),
                ("void func_00400000(void) {", "void func_00400010(void) {", "does not define"),
                ("void func_00400000", '#define DNAS_X 1\nvoid func_00400000', "written only there"),
                ("    char *t;\n", '    char *t = "dnas_blk_func_00400000_0";\n', "written only there")):
            with self.subTest(part=part, new=new):
                self.assertIn(old, good)
                self.assert_error(part, files(good.replace(old, new)))
        self.assert_error("the disc has 0", files(good, tables=("pal",)))
        self.assert_error("the disc has 2", files(good[:good.index("    DNAS_BEGIN(func_00400000, 1")] + "}\n"))

    def test_ratchet(self):
        _, counts = self.run_check(files={"src/game/00400000.c": "volatile int D_00200000;\n"})
        self.assertEqual(counts["volatile"], 1)
        self.assertEqual(cr.ratchet_errors({"volatile": 1}, {"volatile": 1}), [])
        self.assertEqual(len(cr.ratchet_errors({"volatile": 2}, {"volatile": 1})), 1)
        self.assertEqual(len(cr.ratchet_errors({"new": 0}, {})), 1)

    def test_hardware_registers(self):
        def count(line):
            counts = self.run_check(files={"src/game/00400000.c": f"void f(void) {{ {line} }}\n"})[1]
            return counts["volatile"], counts["hardcoded_addresses"]
        self.assertEqual(count("*(volatile u32 *)0x1000F520 = 1;"), (0, 0))
        self.assertEqual(count("*(volatile unsigned int *)0x70003000 = 1;"), (0, 0))
        self.assertEqual(count("*(u32 *)0x1000F520 = 1;"), (0, 1))
        self.assertEqual(count("u16 *list = (u16 *)0x70003000;"), (0, 0))
        self.assertEqual(count("u16 *list = (u16 *)0x70004000;"), (0, 1))
        self.assertEqual(count("*(volatile u32 *)0x0021DDB8 = 1;"), (1, 1))
        self.assertEqual(count("*(volatile u32 *)0x70004000 = 1;"), (1, 1))
        self.assertEqual(count("*(volatile u64 *)0x12001000 = 1;"), (0, 0))
        self.assertEqual(count("f32 *real = (f32 *)0x11004000;"), (0, 0))
        self.assertEqual(count("f32 *real = (f32 *)0x11014000;"), (0, 1))
        self.assertEqual(count("volatile s32 value;"), (1, 0))
        self.assertEqual(count("volatile s32 id; /* volatile: the alarm interrupt handler */"), (0, 0))
        self.assertEqual(count("/* volatile: the DMA interrupt */\nextern volatile s32 D_00200000;"), (0, 0))
        self.assertEqual(count("/* volatile: the DMA interrupt */\nx = *(volatile s32 *)&D_00200000;"), (1, 0))


if __name__ == "__main__":
    unittest.main()
