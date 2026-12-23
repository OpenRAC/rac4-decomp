"""Tests of the DNAS library's encrypted blocks (tools/dnas.py, tools/dnas_blocks.py): the cipher, the
block finder, the tables, the build step on an object and the view the inventory reads. No game data
and no toolchain: the words are made up here.
"""
import io
from pathlib import Path
import random
import re
import struct
import sys
import unittest
from unittest.mock import patch

from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import dnas  # noqa: E402
import dnas_blocks  # noqa: E402
import elf_layout  # noqa: E402
from elf_test_objects import ElfSection, ElfSymbol, elf_bytes  # noqa: E402

US, PAL = "func_L00_00400000", "func_L00_00400500"


def blank(length_words, body=None):
    """A block as include/dnas.h's macros compile it: the stub's `b` and nop, six zero filler words,
    the record of key 0, the block, the second `b`, filler and record."""
    body = list(body if body is not None else range(0x24020000, 0x24020000 + length_words))
    n = 4 * len(body)
    return [dnas.B_BLOCK, 0] + [0] * 6 + [0, 0, 0, n, 0] + body + [dnas.B_AFTER, 0] + [0] * 6 + [0, 1, n, 0]


def text_site(text, data_words):
    """DNAS_STRING as it compiles: `b` over the data, a nop, two zero words, the text, zeros up to
    `data_words` words, a nop and the `la` of the text (its address is the relocations')."""
    raw = text.encode() + b"\0"
    raw += b"\0" * (-len(raw) % 4)
    words = [0, 0] + list(struct.unpack("<%dI" % (len(raw) // 4), raw))
    words += [0] * (data_words - len(words))
    return [0x10000000 | (len(words) + 1), 0] + words + [0, 0x3C040000, 0x24840000]


def row(k2=0x50CA7FBF, k3=0x9413EE4E, function=US, block=0, offset=0x38, length=0xC):
    return dnas.Row(function, block, offset, length, k2, k3, tuple(range(0xA0000001, 0xA0000007)),
                    tuple(range(0xB0000001, 0xB0000007)))


class CipherTest(unittest.TestCase):
    def test_each_transform_has_its_inverse(self):
        rng = random.Random(1)
        for t in range(8):
            for _ in range(200):
                v = rng.getrandbits(32)
                self.assertEqual(dnas.D[t](dnas.E[t](v)), v, t)
                self.assertEqual(dnas.E[t](dnas.D[t](v)), v, t)
                self.assertLessEqual(dnas.E[t](v), 0xFFFFFFFF)

    def test_transforms(self):
        self.assertEqual(dnas.perm(0x11223344), 0x22441133)
        self.assertEqual(dnas.iperm(0x22441133), 0x11223344)
        self.assertEqual(dnas.rotl(0x80000001, 13), 0x00003000)
        self.assertEqual(dnas.E[0](0), dnas.X0)
        self.assertEqual(dnas.E[1](0), dnas.X1)
        self.assertEqual(dnas.E[5](1), 0x2000 ^ dnas.X0)

    def test_schedule(self):
        # the top nibble's low three bits count the steps, 0 meaning 5; step i is nibble i's low three bits
        self.assertEqual(dnas.schedule(0x50CA7FBF), [7, 3, 7, 7, 2])
        self.assertEqual(dnas.schedule(0x00000321), [1, 2, 3, 0, 0])
        self.assertEqual(dnas.schedule(0x80000321), [1, 2, 3, 0, 0])
        self.assertEqual(dnas.schedule(0x2000004D), [5, 4])
        self.assertEqual(len(dnas.schedule(0xF7654321)), 7)

    def test_second_k2_reverses_the_schedule(self):
        self.assertEqual(dnas.second_k2(0x50CA7FBF), 0x50CFBF7A)
        self.assertEqual(dnas.second_k2(0x4157528D), 0x4157D825)
        rng = random.Random(2)
        for _ in range(200):
            k2 = rng.getrandbits(32)
            e = dnas.second_k2(k2)
            self.assertEqual(dnas.schedule(e), dnas.schedule(k2)[::-1])
            self.assertEqual(dnas.second_k2(e), k2)
            n = 4 * len(dnas.schedule(k2))
            self.assertEqual(e >> n, k2 >> n)

    def test_round_trip(self):
        # decrypting with a record's k2 undoes encrypting with the second record's k2e
        rng = random.Random(3)
        for _ in range(100):
            k2 = rng.getrandbits(32)
            words = [rng.getrandbits(32) for _ in range(rng.randrange(0, 40))]
            skip = [i for i in range(len(words)) if rng.random() < 0.2]
            stored = dnas.encrypt(words, dnas.second_k2(k2), skip)
            self.assertEqual(dnas.decrypt(stored, k2, skip), words)
            self.assertEqual(dnas.encrypt(dnas.decrypt(stored, k2, skip), dnas.second_k2(k2), skip), stored)
            for i in skip:
                self.assertEqual(stored[i], words[i])

    def test_encrypt_changes_what_is_not_skipped(self):
        words = [0x3C020046, 0x92030000, 0xA0434634]
        out = dnas.encrypt(words, 0x50CFBF7A, [0, 2])
        self.assertEqual(out[0], words[0])
        self.assertEqual(out[2], words[2])
        self.assertNotEqual(out[1], words[1])
        self.assertEqual(dnas.encrypt([], 0x12345678), [])

    def test_records(self):
        r1, r2 = dnas.records(0x50CA7FBF, 0x9413EE4E, 0xC)
        self.assertEqual(r1, [0, 0x50CA7FBF, 0x9413EE4E, 0x50CA7FB3, 0])
        self.assertEqual(r2, [0x50CFBF7A, 0x9413EE4F, 0x50CFBF76, 0])
        self.assertEqual(dnas.records(0, 0, 0x58), ([0, 0, 0, 0x58, 0], [0, 1, 0x58, 0]))


class FinderTest(unittest.TestCase):
    def test_finds_a_blank_block(self):
        words = [0x27BDFFF0, 0xFFBF0008] + blank(3) + [0x03E00008, 0x27BD0010]
        (b,) = dnas.find_blocks(words)
        self.assertEqual((b.stub, b.start, b.end, b.k2, b.k3), (2, 15, 18, 0, 0))
        self.assertTrue(dnas.is_blank(b))

    def test_finds_several_and_an_empty_one(self):
        words = [1, 2] + blank(5) + [3] + blank(0) + [4, 5, 6] + blank(1)
        found = dnas.find_blocks(words)
        self.assertEqual([b.end - b.start for b in found], [5, 0, 1])
        self.assertEqual(found[1].stub, 2 + len(blank(5)) + 1)

    def test_finds_a_protected_block(self):
        words = blank(4)
        out = dnas.protect_words(words, set(), {dnas.BEFORE: row()})
        (b,) = dnas.find_blocks(out)
        self.assertEqual((b.k2, b.k3), (0x50CA7FBF, 0x9413EE4E))
        self.assertEqual(b.before, row().before)
        self.assertEqual(b.after, row().after)
        self.assertFalse(dnas.is_blank(b))

    def test_not_a_block(self):
        good = blank(3)
        self.assertEqual(len(dnas.find_blocks(good)), 1)
        for at, value in ((1, 4),                 # no nop after the b
                          (8, 1),                 # a flag word that is not 0
                          (12, 1),                # the record's last word
                          (10, 1),                # an odd k3
                          (11, 0x10),             # another length: the second stub is not there
                          (16, 0x1000000C),       # the second b
                          (17, 5),                # its nop
                          (25, 0),                # the second record's k3 without bit 0
                          (26, 0x10),             # its length
                          (27, 9)):               # its last word
            words = list(good)
            words[at] = value
            self.assertEqual(dnas.find_blocks(words), [], at)
        self.assertEqual(dnas.find_blocks(good[:-1]), [])
        self.assertEqual(dnas.find_blocks([dnas.B_BLOCK, 0]), [])
        self.assertEqual(dnas.find_blocks([]), [])

    def test_block_at(self):
        words = [7] + blank(2)
        self.assertIsNone(dnas.block_at(words, 0))
        self.assertIsNone(dnas.block_at(words, -1))
        self.assertEqual(dnas.block_at(words, 1).start, 1 + dnas.BEFORE)


class ProtectWordsTest(unittest.TestCase):
    def test_fills_and_encrypts(self):
        body = [0x3C020046, 0x92030000, 0xA0434634]
        words = [0x11111111] + blank(3, body) + [0x22222222]
        s = 1 + dnas.BEFORE
        r = row()
        out = dnas.protect_words(words, {s, s + 2}, {s: r})
        self.assertEqual(len(out), len(words))
        self.assertEqual(out[0], 0x11111111)
        self.assertEqual(out[-1], 0x22222222)
        self.assertEqual(out[1:3], [dnas.B_BLOCK, 0])
        self.assertEqual(tuple(out[3:9]), r.before)
        self.assertEqual(out[9:14], [0, r.k2, r.k3, r.k2 ^ 0xC, 0])
        k2e = dnas.second_k2(r.k2)
        # the relocated words stay as they are: the linker fills them in later
        self.assertEqual(out[s], body[0])
        self.assertEqual(out[s + 2], body[2])
        self.assertEqual(out[s + 1], dnas.encrypt([body[1]], k2e)[0])
        e = s + 3
        self.assertEqual(out[e:e + 2], [dnas.B_AFTER, 0])
        self.assertEqual(tuple(out[e + 2:e + 8]), r.after)
        self.assertEqual(out[e + 8:e + 12], [k2e, r.k3 | 1, k2e ^ 0xC, 0])
        # what the driver does at run time gives the compiled words back
        self.assertEqual(dnas.decrypt(out[s:e], r.k2, [0, 2]), body)

    def test_a_relocation_outside_the_block_changes_nothing(self):
        words = blank(2)
        s = dnas.BEFORE
        self.assertEqual(dnas.protect_words(words, {0, 3, s + 2, s + 5}, {s: row()}),
                         dnas.protect_words(words, set(), {s: row()}))

    def test_two_blocks_take_their_own_rows(self):
        words = blank(2) + [5] + blank(1)
        s0, s1 = dnas.BEFORE, len(blank(2)) + 1 + dnas.BEFORE
        r0, r1 = row(k2=0x11111111, k3=0), row(k2=0x7654321F, k3=0x10, block=1)
        out = dnas.protect_words(words, set(), {s0: r0, s1: r1})
        found = dnas.find_blocks(out)
        self.assertEqual([(b.k2, b.k3) for b in found], [(0x11111111, 0), (0x7654321F, 0x10)])

    def test_errors(self):
        words = blank(2)
        self.assertEqual(dnas.protect_words(words, set(), {}), words)      # no row: it stays plain
        once = dnas.protect_words(words, set(), {dnas.BEFORE: row()})
        with self.assertRaisesRegex(dnas.DnasError, "encrypted already"):
            dnas.protect_words(once, set(), {dnas.BEFORE: row()})
        self.assertEqual(dnas.protect_words([1, 2, 3], set(), {}), [1, 2, 3])


class TableTest(unittest.TestCase):
    LINE = ("func_L00_00400000\t0\t0x70\t0xC\t50CA7FBF\t9413EE4E\t"
            "00000001 00000002 00000003 00000004 00000005 00000006\t"
            "0000000A 0000000B 0000000C 0000000D 0000000E 0000000F")

    def test_parse(self):
        r = dnas.parse_table("# a comment\n\n" + self.LINE + "\n")[(US, 0)]
        self.assertEqual((r.offset, r.length, r.k2, r.k3), (0x70, 0xC, 0x50CA7FBF, 0x9413EE4E))
        self.assertEqual((r.before, r.after), ((1, 2, 3, 4, 5, 6), (10, 11, 12, 13, 14, 15)))

    def test_format_and_parse_again(self):
        rows = [row(function=PAL, block=1), row(function=PAL, k3=0), row(k2=1)]
        for v, disc in (("us", "NTSC-U"), ("pal", "PAL")):
            text = dnas.format_table(rows, v)
            self.assertEqual(sorted(dnas.parse_table(text).values()), sorted(rows))
            self.assertIn(disc, text)

    def test_bad_lines(self):
        f = self.LINE.split("\t")
        for change, why in (
                (f[:7], "fields"),
                (f[:6] + ["00000001 00000002", f[7]], "six words"),
                (f[:4] + ["50CA7FB"] + f[5:], "hexadecimal"),
                (f[:4] + ["50ca7fbf"] + f[5:], "hexadecimal"),
                (["400000"] + f[1:], "function name"),
                ([f[0], "x"] + f[2:], "line 1"),
                (f[:5] + ["9413EE4F"] + f[6:], "even k3"),
                (f[:2] + ["0x71"] + f[3:], "word-aligned"),
                (f[:3] + ["0xE"] + f[4:], "word-aligned")):
            with self.assertRaisesRegex(dnas.DnasError, why):
                dnas.parse_table("\t".join(change) + "\n")
        with self.assertRaisesRegex(dnas.DnasError, "twice"):
            dnas.parse_table(self.LINE + "\n" + self.LINE + "\n")
        with self.assertRaisesRegex(dnas.DnasError, "no block 0"):
            dnas.parse_table(self.LINE.replace("\t0\t0x70", "\t1\t0x70") + "\n")

    def test_committed_tables(self):
        # Both parse, are as --write writes them and list the same blocks in the same order.
        tables = {}
        for v in ("us", "pal"):
            path = Path(dnas.table_path(v))
            self.assertEqual(path, ROOT / "config" / v / "dnas_blocks.tsv")
            text = path.read_text(encoding="utf-8")
            tables[v] = dnas.parse_table(text, str(path))
            self.assertEqual(text, dnas.format_table(tables[v].values(), v), "%s is not as --write writes it" % path)
            self.assertEqual(len(tables[v]), 183)
        self.assertEqual(len(dnas.paired_names(tables["us"], tables["pal"])), 127)
        words = [(a.k2, b.k2, a.k3 == 0, b.k3 == 0) for a, b in
                 zip(sorted(tables["us"].values()), sorted(tables["pal"].values()))]
        self.assertEqual(sum(a != b for a, b, _, _ in words), 81)       # built once per region
        self.assertTrue(all(a == b for _, _, a, b in words))

    def test_paired_names(self):
        us = {(US, 0): row(), ("func_L00_00400100", 0): row(function="func_L00_00400100", length=8)}
        pal = {(PAL, 0): row(function=PAL), ("func_L00_00400600", 0): row(function="func_L00_00400600", length=8)}
        self.assertEqual(dnas.paired_names(us, pal), {US: PAL, "func_L00_00400100": "func_L00_00400600"})
        with self.assertRaisesRegex(dnas.DnasError, "same blocks"):
            dnas.paired_names(us, {(PAL, 0): row(function=PAL)})
        self.assertEqual(dnas.rows_of(US, us, pal), {"us": US, "pal": PAL})
        self.assertEqual(dnas.rows_of(PAL, us, pal), {"pal": PAL})
        self.assertEqual(dnas.rows_of(PAL + "__pal", us, pal), {"pal": PAL})
        self.assertEqual(dnas.rows_of("func_L00_00400200", us, pal), {})


class ObjectTest(unittest.TestCase):
    """The step on an object, through the reader every tool uses."""

    START = 1 + dnas.BEFORE

    def setUp(self):
        self.words = [0x27BDFFF0] + blank(3) + [0x03E00008, 0x27BD0010]
        self.tables = {"us": {(US, 0): row()}, "pal": {(PAL, 0): row(k2=0x7654321F, k3=0x10, function=PAL)}}
        reader = patch.object(dnas, "read_table", lambda v=None, path=None: self.tables[v])
        reader.start()
        self.addCleanup(reader.stop)

    def elf(self, words=None, relocations=(), symbols=None, name=US):
        words = self.words if words is None else words
        if symbols is None:
            symbols = [(name, 0, 4 * len(words)), ("dnas_blk_%s_0" % name, 4 * self.START, 0)]
        data = elf_bytes([ElfSection(".text", struct.pack("<%dI" % len(words), *words))],
                         [ElfSymbol(n, 1, at, size, 2 if size else 0) for n, at, size in symbols],
                         relocations=[(1, [(4 * i, kind, 1) for i, kind in relocations])])
        return ELFFile(io.BytesIO(data))

    def code(self, elf, version, name=US):
        (function,) = [f for f in elf_layout.functions(elf, version) if f.name == name]
        return list(struct.unpack("<%dI" % (len(function.code) // 4), function.code))

    def test_each_disc_has_its_words(self):
        s = self.START
        elf = self.elf(relocations=[(s, 5), (s + 2, 6), (0, 4)])
        for version, r in (("us", self.tables["us"][US, 0]), ("pal", self.tables["pal"][PAL, 0])):
            self.assertEqual(self.code(elf, version), dnas.protect_words(self.words, {s, s + 2}, {s: r}))

    def test_pal_source(self):
        # src/pal/ C has a PAL name: PAL's words there, and plain on the US disc
        elf = self.elf(name=PAL + "__pal")
        r = self.tables["pal"][PAL, 0]
        self.assertEqual(self.code(elf, "pal", PAL + "__pal"), dnas.protect_words(self.words, set(), {self.START: r}))
        self.assertEqual(self.code(elf, "us", PAL + "__pal"), self.words)

    def test_an_object_without_blocks(self):
        elf = self.elf([1, 2, 3, 4], symbols=[(US, 0, 16)])
        self.assertEqual(dnas.protected(elf, "us"), {})
        self.assertEqual(self.code(elf, "us"), [1, 2, 3, 4])

    def test_labels_and_blocks_must_agree(self):
        size, s = 4 * len(self.words), 4 * self.START
        self.tables["us"]["func_L00_00400100", 0] = row(function="func_L00_00400100")
        other = [(US, 0, size), ("func_L00_00400100", 0x400, 8), ("dnas_blk_func_L00_00400100_0", s, 0)]
        half = self.words[:self.START + 3] + [0] * 14
        for words, symbols, why in (
                (self.words, [(US, 0, size), ("dnas_blk_%s_1" % US, s + 4, 0)], "no dnas_blk_ label"),
                (self.words, [(US, 0, size), ("dnas_blk_%s_0" % US, s, 0), ("dnas_blk_%s_1" % US, s + 0x20, 0)],
                 "block 1 of %s .* is not a whole block" % US),
                (half, None, "block 0 of %s .* is not a whole block" % US),
                (self.words, other, "not inside func_L00_00400100")):
            with self.assertRaisesRegex(dnas.DnasError, why):
                dnas.object_blocks(self.elf(words, symbols=symbols))

    def test_a_block_without_its_line(self):
        for version in ("us", "pal"):
            with self.subTest(version=version):
                kept, self.tables[version] = self.tables[version], {}
                with self.assertRaisesRegex(dnas.DnasError, "block"):
                    dnas.lines_of(dnas.object_blocks(self.elf()))
                self.tables[version] = kept
        with self.assertRaisesRegex(dnas.DnasError, "no line for block 0 of func_L00_00400900"):
            dnas.lines_of(dnas.object_blocks(self.elf(name="func_L00_00400900")))

    def test_notes(self):
        code = struct.pack("<%dI" % len(self.words), *self.words)
        self.assertEqual(dnas.layout_notes(US, code, "us"), [])
        self.tables = {"us": {(US, 0): row(offset=0x70, length=0x10)},
                       "pal": {(PAL, 0): row(function=PAL, offset=0x70, length=0x10)}}
        self.assertEqual(dnas.layout_notes(US, code, "us"),
                         ["block 0 is 0xC bytes at +0x38 here, 0x10 at +0x70 on the disc"])
        self.assertEqual(dnas.layout_notes(US, code[:16], "us"), ["0 blocks here, 1 on the disc"])

    def test_readable(self):
        s = self.START
        stored = dnas.protect_words(self.words, {s}, {s: row()})
        plain = dnas.readable(struct.pack("<%dI" % len(stored), *stored), {s})
        self.assertEqual(list(struct.unpack("<%dI" % len(stored), plain))[s:s + 3], self.words[s:s + 3])


class DiscTest(unittest.TestCase):
    """tools/dnas_blocks.py on a made-up .text: a function with one block, its driver, the driver's
    key lookup and the key table."""

    BASE = 0x00500000

    def text(self, body, relocated, k3=0x20):
        r = row(k2=0x4157528D, k3=k3, length=4 * len(body))
        call = lambda index: 0x0C000000 | (self.BASE + 4 * index) >> 2
        words = [0x27BDFFF0, 0, 0, 0] + blank(len(body), body) + [0x03E00008, 0x27BD0010]
        start = 4 + dnas.BEFORE
        words = dnas.protect_words(words, relocated, {start: r})
        driver = len(words)
        words[2] = call(driver)
        lookup, table = driver + 4, driver + 10
        words += [0x27BDFFF0, call(lookup), 0, 0x03E00008]
        address = self.BASE + 4 * table
        words += [0, 0, 0x3C030000 | (address + 0x8000) >> 16, 0x24630000 | address & 0xFFFF, 0x03E00008, 0]
        offsets = [0x1000 + 4 * (i - start) for i in sorted(relocated)]
        words += [1, r.k3, 0, 0x1000, len(offsets)] + offsets
        return words, start, table

    def test_the_program_as_it_runs(self):
        body = ([0x3C020046, 0x92030000] + text_site("recursive call.", 6) + [0x0C100000, 0])
        linked = (0x3C020046, 0x3C040000, 0x24840000, 0x0C100000)
        relocated = {i + 4 + dnas.BEFORE for i, w in enumerate(body) if w in linked}
        words, start, table = self.text(body, relocated)
        p = dnas_blocks.Program(self.BASE, words)
        (block,) = p.blocks
        skip, why = dnas_blocks.skipped(p, block)
        self.assertIsNone(why)
        self.assertEqual([i + start for i in skip], sorted(relocated))
        self.assertEqual(dnas_blocks.problems_of(p, block, skip), [])
        self.assertNotEqual(words[start:start + len(body)], body)
        code = dnas_blocks.instructions(self.BASE, words)
        text = range(4, 10)                                             # the text's words are no instructions
        self.assertEqual(list(code[start:start + len(body)]), [0 if i in text else w for i, w in enumerate(body)])
        self.assertEqual(set(code[start - 11:start]), {0})              # nor the filler and the record
        self.assertEqual(set(code[table:]), {0})                        # nor the key table

    def test_a_key_that_is_not_there(self):
        words, start, table = self.text([0x3C020046, 0x92030000], {4 + dnas.BEFORE})
        words[table + 1] ^= 0x100
        with self.assertRaisesRegex(ValueError, "is not in the driver's key table"):
            dnas_blocks.instructions(self.BASE, words)

    def test_a_changed_word_shows(self):
        words, start, _ = self.text([0x3C020046, 0x92030000, 0xA0434634], {4 + dnas.BEFORE})
        words[start + 1] = dnas.encrypt([0x0000003D], dnas.second_k2(0x4157528D))[0]
        p = dnas_blocks.Program(self.BASE, words)
        (block,) = p.blocks
        self.assertRegex(dnas_blocks.problems_of(p, block, [0])[0], "no instruction")


class HeaderTest(unittest.TestCase):
    def test_the_macros(self):
        text = (ROOT / "include" / "dnas.h").read_text(encoding="utf-8")
        self.assertEqual(re.findall(r"#define (DNAS_\w+)\(", text),
                         ["DNAS_BEGIN", "DNAS_END_ONCE", "DNAS_END", "DNAS_STRING", "DNAS_BYTES"])


if __name__ == "__main__":
    unittest.main()
