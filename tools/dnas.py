#!/usr/bin/env python3
"""dnas.py: the encrypted blocks of Sony's DNAS client library, and the build step that makes them.

    python3 tools/dnas.py check FILE.o...     # every block of an object is whole and has its line (tools/cc.sh)
    python3 tools/dnas.py blocks FILE.o       # the blocks an object holds

The multiplayer menu (level 00) and the resident menu link the DNAS client library. 183 runs of
its code are stored encrypted, each inside a function, between a stub that decrypts it when the
function is entered and (for most) one that encrypts it again before the function returns. The
functions were C, and Sony's tool worked on the compiled objects, before linking. This module is
that step for our build, ported from rac3-decomp's tools/dnas.py (Up Your Arsenal links the same
library). docs/build/dnas.md has what is on the discs and how to write such a function.

Per block (word offsets from the stub's `b`):

     0  b +0xC; nop              jumps over the next eleven words, to the block
     2  six filler words         random, never read
     8  record 1: 0, k2, k3, k1, 0     (the first word is a flag the driver sets at run time)
    13  the block, len bytes     encrypted
        b +0xB; nop              jumps over the next ten words
        six filler words
        record 2: k2e, k3e, k1e, 0

`len = k1 ^ k2`. The driver, `driver(block, k1, k2, k3)`, decrypts `[block, block + len)` when
`k3 & 1` is 0 and encrypts `[block - len, block)` when it is 1. `k3 >> 1` names a list of the
block's words it leaves alone: the words the linker relocates (`jal`, `%hi`, `%lo`).

The cipher, as the library's own routines run it: `(k2 >> 28) & 7` steps, 5 when that is 0; step i
applies transform `(k2 >> 4i) & 7` to every word of the block that is not left alone (E below; D
is their inverses). Decrypting and encrypting both run their steps first to last, so record 2 has
record 1's steps reversed (second_k2()).

What a build cannot compute is fifteen words per block that Sony's tool drew at random: k2, k3 and
the twelve filler words. config/<version>/dnas_blocks.tsv holds them (tools/dnas_blocks.py writes
and checks it from a disc). Everything else follows: k1 = k2 ^ len, k2e = second_k2(k2),
k3e = k3 | 1, k1e = k2e ^ len.

## The step

The C marks a block with DNAS_BEGIN(function, n, driver) and DNAS_END(function, n, driver)
(include/dnas.h). Compiled, that is the layout above with zero for the fifteen words and the labels
`dnas_blk_<function>_<n>` and so on. The step finds every block from its stub and its two records,
names it from its label, writes the filler and both records from the block's line, and encrypts
every word of the block that carries no relocation.

The build compiles a file once and compares the object with both discs, whose random words differ.
So the object keeps the blocks plain, tools/cc.sh checks them (`check`: a block without its line or
its end stops the build), and tools/elf_layout.py, which every tool that compares code reads objects
through, takes the step with the words of the disc the code is compared with (protected()).
"""
import collections
import functools
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))

M = 0xFFFFFFFF
X0, X1 = 0x09F8ED17, 0xA95128C3


class DnasError(ValueError):
    pass


# --- the cipher -------------------------------------------------------------------------------

def rotl(v, n):
    return ((v << n) | (v >> (32 - n))) & M


def rotr(v, n):
    return ((v >> n) | (v << (32 - n))) & M


def perm(v):
    """bytes (b3 b2 b1 b0) -> (b2 b0 b3 b1)"""
    return ((v << 8) & 0xFF000000) | ((v << 16) & 0x00FF0000) | ((v >> 16) & 0x0000FF00) | ((v >> 8) & 0xFF)


def iperm(v):
    """perm()'s inverse: bytes (b3 b2 b1 b0) -> (b1 b3 b0 b2)"""
    return ((v << 16) & 0xFF000000) | ((v >> 8) & 0x00FF0000) | ((v << 8) & 0x0000FF00) | ((v >> 16) & 0xFF)


E = (
    lambda v: v ^ X0,
    lambda v: v ^ X1,
    lambda v: rotl(v, 13),
    lambda v: rotl(v, 8),
    perm,
    lambda v: rotl(v, 13) ^ X0,
    lambda v: perm(rotl(v, 8) ^ X1),
    lambda v: rotl(rotl(perm(v), 13), 8) ^ X0,
)
D = (
    lambda v: v ^ X0,
    lambda v: v ^ X1,
    lambda v: rotr(v, 13),
    lambda v: rotr(v, 8),
    iperm,
    lambda v: rotr(v ^ X0, 13),
    lambda v: rotr(iperm(v) ^ X1, 8),
    lambda v: iperm(rotr(rotr(v ^ X0, 8), 13)),
)


def schedule(k2):
    """The transform numbers a record's k2 selects, in the order they are applied."""
    steps = (k2 >> 28) & 7 or 5
    return [(k2 >> (4 * i)) & 7 for i in range(steps)]


def second_k2(k2):
    """The k2 of the record after the block: k2 with its schedule nibbles (the low `steps`
    nibbles) in reverse order and every other bit kept."""
    n = len(schedule(k2))
    out = k2 & ~((1 << (4 * n)) - 1)
    for i in range(n):
        out |= ((k2 >> (4 * (n - 1 - i))) & 0xF) << (4 * i)
    return out & M


def crypt(words, steps, table, skip=()):
    """`words` with each step's transform applied to every word whose index is not in `skip`."""
    out = list(words)
    skip = set(skip)
    for t in steps:
        f = table[t]
        for i, v in enumerate(out):
            if i not in skip:
                out[i] = f(v)
    return out


def encrypt(words, k2, skip=()):
    return crypt(words, schedule(k2), E, skip)


def decrypt(words, k2, skip=()):
    return crypt(words, schedule(k2), D, skip)


# --- a block's stubs and records ----------------------------------------------------------------

B_BLOCK, B_AFTER = 0x1000000C, 0x1000000B     # `b +0xC`, `b +0xB`
BEFORE, AFTER = 13, 12                        # words from each `b` to what follows its record
MAX_LENGTH = 0x4000                           # the largest block on the discs is 0x7DC bytes

Block = collections.namedtuple("Block", "stub start end k2 k3 before after")
Block.__doc__ = """One block in a list of words: `stub` the index of its `b +0xC`, `start` and `end` the
block's word range, k2 and k3 as record 1 has them, `before` and `after` the six filler words
of each group."""


def records(k2, k3, length):
    """(record 1, record 2) of a block of `length` bytes: [0, k2, k3, k1, 0] and
    [k2e, k3e, k1e, 0]."""
    k2e = second_k2(k2)
    return [0, k2, k3, k2 ^ length, 0], [k2e, k3 | 1, k2e ^ length, 0]


def block_at(words, i):
    """The Block whose `b +0xC` is words[i], or None: both stubs and both records must be
    there and agree (a first flag word of 0, len = k1 ^ k2 a whole number of words, the second
    record's k3 the first's with bit 0 set, its k1 ^ k2 the same length)."""
    if i < 0 or i + BEFORE > len(words) or words[i] != B_BLOCK or words[i + 1] or words[i + 8] or words[i + 12]:
        return None
    k2, k3, k1 = words[i + 9], words[i + 10], words[i + 11]
    length = k1 ^ k2
    if length % 4 or length > MAX_LENGTH or k3 & 1:
        return None
    s = i + BEFORE
    e = s + length // 4
    if e + AFTER > len(words) or words[e] != B_AFTER or words[e + 1] or words[e + 11]:
        return None
    if words[e + 9] != k3 | 1 or words[e + 8] ^ words[e + 10] != length:
        return None
    return Block(i, s, e, k2, k3, tuple(words[i + 2:i + 8]), tuple(words[e + 2:e + 8]))


def find_blocks(words):
    """Every Block in `words`, in order. A block is known by its stubs and records alone."""
    out, i = [], 0
    while i + BEFORE <= len(words):
        b = block_at(words, i) if words[i] == B_BLOCK else None
        if b:
            out.append(b)
            i = b.end + AFTER
        else:
            i += 1
    return out


def is_blank(b):
    """True for a block as the compiler leaves it: key 0, zero filler (include/dnas.h)."""
    return not (b.k2 or b.k3 or any(b.before) or any(b.after))


def protect_words(words, relocated, rows):
    """The step on a list of words. `relocated`: the indices of the words that carry a
    relocation; `rows`: {index of a block's first word (Block.start): Row}. Returns the new
    list. A block without a row stays as it is; one with a row must be blank."""
    out = list(words)
    for b in find_blocks(words):
        row = rows.get(b.start)
        if row is None:
            continue
        if not is_blank(b):
            raise DnasError("the block at +0x%X is encrypted already (k2 %08X)" % (4 * b.start, b.k2))
        r1, r2 = records(row.k2, row.k3, 4 * (b.end - b.start))
        out[b.stub + 2:b.stub + 8] = row.before
        out[b.stub + 8:b.stub + 13] = r1
        skip = [k - b.start for k in range(b.start, b.end) if k in relocated]
        out[b.start:b.end] = encrypt(words[b.start:b.end], r2[0], skip)
        out[b.end + 2:b.end + 8] = row.after
        out[b.end + 8:b.end + 12] = r2
    return out


# --- the tables of random words -------------------------------------------------------------------

Row = collections.namedtuple("Row", "function block offset length k2 k3 before after")
Row.__doc__ = """One line of a table: the catalogue name of the function and the block's number in it (in
address order, from 0), the block's offset in the function and its length in bytes (the disc's
layout, for messages and checks), then the fifteen random words: k2, k3 and the six filler
words of each group."""

HEAD = """# The random words of the encrypted DNAS blocks on the %(disc)s disc (docs/build/dnas.md).
# Sony's tool drew fifteen words per block when it encrypted the library's objects: k2 (the
# steps and the mask of the length), k3 (a key id; 0 for a block with no relocated word) and
# twelve filler words that nothing reads. They are not functions of the code, so the build takes
# them from here (tools/dnas.py). This table is the one exception to "never commit game data"
# (AGENTS.md); nothing else from a disc is here.
# Written and checked from your own disc by tools/dnas_blocks.py --version %(v)s --write / --check.
#
# function (its catalogue name on this disc), the block's number in it (address order), the
# block's offset in the function and its length in bytes, k2, k3, the six filler words before
# record 1, the six before record 2. Tab-separated; the words are hexadecimal.
"""
WORD = re.compile(r"^[0-9A-F]{8}$")
DISCS = {"us": "NTSC-U", "pal": "PAL"}


def table_path(v=None):
    """config/<version>/dnas_blocks.tsv."""
    import levels
    return os.path.join(ROOT, "config", v or levels.V, "dnas_blocks.tsv")


def parse_table(text, where="the table"):
    """{(function, block): Row} of a table's text. DnasError names the line that is wrong."""
    out = {}
    for n, line in enumerate(text.splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        f = line.split("\t")
        try:
            if len(f) != 8:
                raise ValueError("%d fields, not 8" % len(f))
            before, after = f[6].split(" "), f[7].split(" ")
            words = [f[4], f[5]] + before + after
            if len(before) != 6 or len(after) != 6 or not all(WORD.match(w) for w in words):
                raise ValueError("it needs k2, k3 and two groups of six words, each 8 hexadecimal digits")
            if not re.match(r"^func_\w+$", f[0]):
                raise ValueError("%r is not a function name" % f[0])
            row = Row(f[0], int(f[1]), int(f[2], 16), int(f[3], 16), int(f[4], 16), int(f[5], 16),
                      tuple(int(w, 16) for w in before), tuple(int(w, 16) for w in after))
            if row.block < 0 or row.offset % 4 or row.length % 4 or row.k3 & 1:
                raise ValueError("a block number, a word-aligned offset and length, and an even k3 are needed")
        except ValueError as e:
            raise DnasError("%s, line %d: %s" % (where, n, e))
        if (row.function, row.block) in out:
            raise DnasError("%s, line %d: %s block %d is there twice" % (where, n, row.function, row.block))
        out[(row.function, row.block)] = row
    for (function, block) in out:
        if block and (function, block - 1) not in out:
            raise DnasError("%s: %s has a block %d but no block %d" % (where, function, block, block - 1))
    return out


def format_table(rows, v="us"):
    """A table's text from Rows, in the order of their names: the resident menu's functions, then
    level 00's, by address."""
    lines = [(HEAD % {"disc": DISCS[v], "v": v}).rstrip("\n")]
    for r in sorted(rows, key=lambda r: (r.function, r.block)):
        lines.append("\t".join([r.function, "%d" % r.block, "0x%X" % r.offset, "0x%X" % r.length,
                                "%08X" % r.k2, "%08X" % r.k3, " ".join("%08X" % w for w in r.before),
                                " ".join("%08X" % w for w in r.after)]))
    return "\n".join(lines) + "\n"


@functools.lru_cache(None)
def read_table(v=None, path=None):
    """{(function, block): Row} of a version's table ({} when the file is not there)."""
    path = path or table_path(v)
    if not os.path.exists(path):
        return {}
    with open(path, encoding="utf-8") as f:
        return parse_table(f.read(), os.path.relpath(path, ROOT))


def layout_of(table):
    """[(function, ((offset, length), ...))] of a table, in its order."""
    out = collections.OrderedDict()
    for (function, _), row in sorted(table.items()):
        out.setdefault(function, []).append((row.offset, row.length))
    return [(function, tuple(blocks)) for function, blocks in out.items()]


def paired_names(us, pal):
    """{US name: PAL name} of the functions with blocks. The discs link the same functions in the
    same order, so the k-th of one table is the k-th of the other; their blocks must agree."""
    a, b = layout_of(us), layout_of(pal)
    if len(a) != len(b) or any(x[1] != y[1] for x, y in zip(a, b)):
        bad = next((x[0] for x, y in zip(a, b) if x[1] != y[1]), "the last function")
        raise DnasError("the US and PAL tables do not list the same blocks (first difference: %s)" % bad)
    return {x[0]: y[0] for x, y in zip(a, b)}


def rows_of(function, us=None, pal=None):
    """{version: PAL or US catalogue name} of a function as the C names it: a US name (src/), or a
    PAL name (src/pal/, with or without layout.PAL_SUFFIX), which has no US entry. Empty for a
    function neither table has."""
    from layout import PAL_SUFFIX
    us = read_table("us") if us is None else us
    pal = read_table("pal") if pal is None else pal
    if (function, 0) in us and not function.endswith(PAL_SUFFIX):
        return {"us": function, "pal": paired_names(us, pal)[function]}
    name = function.removesuffix(PAL_SUFFIX)
    return {"pal": name} if (name, 0) in pal else {}


# --- an object file ---------------------------------------------------------------------------------

LABEL = re.compile(r"^dnas_(rec|blk|end|rec2|aft)_(func_\w+)_(\d+)$")

CodeBlock = collections.namedtuple("CodeBlock", "block function number section words")
CodeBlock.__doc__ = """A block of an object: its Block (indices in the section's words), the function and number
its label names, the index of its section and the section's words."""


def object_blocks(elf):
    """[CodeBlock] of the blocks the C of a relocatable object made (a pyelftools ELFFile). A
    blank block without its label, a label without its whole block, or a block outside the
    function its label names is a DnasError."""
    symtab = elf.get_section_by_name(".symtab")
    if symtab is None or elf["e_type"] != "ET_REL":
        return []
    labels, functions = {}, {}
    for s in symtab.iter_symbols():
        if not isinstance(s["st_shndx"], int):
            continue
        m = LABEL.match(s.name)
        if m and m.group(1) == "blk":
            labels.setdefault(s["st_shndx"], {})[s["st_value"]] = (m.group(2), int(m.group(3)))
        elif s["st_info"]["type"] == "STT_FUNC":
            functions[(s["st_shndx"], s.name)] = (s["st_value"], s["st_size"])
    out = []
    for index, here in sorted(labels.items()):
        data = elf.get_section(index).data()
        words = struct.unpack("<%dI" % (len(data) // 4), data[:len(data) & ~3])
        for b in find_blocks(words):
            if 4 * b.start not in here:
                raise DnasError("the block at +0x%X has no dnas_blk_ label: write it with include/dnas.h's "
                                "DNAS_BEGIN and DNAS_END" % (4 * b.start))
            function, number = here.pop(4 * b.start)
            own = functions.get((index, function))
            if own is None or not own[0] <= 4 * b.stub < own[0] + own[1]:
                raise DnasError("block %d of %s is not inside %s: DNAS_BEGIN names the function it is in"
                                % (number, function, function))
            out.append(CodeBlock(b, function, number, index, words))
        for at, (function, number) in sorted(here.items()):
            raise DnasError("block %d of %s (+0x%X) is not a whole block: DNAS_BEGIN without its DNAS_END, "
                            "or code the compiler moved out of it" % (number, function, at))
    return out


def lines_of(blocks, us=None, pal=None):
    """[{version: Row}] of an object's blocks, in order. DnasError for a block without its line:
    in the US table (and its PAL twin's) for C with a US name, in the PAL table for a PAL name."""
    us = read_table("us") if us is None else us
    pal = read_table("pal") if pal is None else pal
    out = []
    for c in blocks:
        names = rows_of(c.function, us, pal)
        rows = {v: {"us": us, "pal": pal}[v].get((name, c.number)) for v, name in names.items()}
        if not rows or None in rows.values():
            raise DnasError("no line for block %d of %s in config/us/dnas_blocks.tsv or config/pal/dnas_blocks.tsv "
                            "(tools/dnas_blocks.py --write makes them from your discs)" % (c.number, c.function))
        out.append(rows)
    return out


def protected(elf, version=None):
    """{section index: its bytes with the step taken} for the sections of an object that hold
    blocks, with the words of one disc (default: the selected one, tools/levels.py V). Empty for
    any other file. On a disc its C is not for (src/pal/ on the US disc) a block stays plain."""
    import levels
    import retail
    blocks = object_blocks(elf)
    if not blocks:
        return {}
    version = version or levels.V
    rows, words = {}, {}
    for c, lines in zip(blocks, lines_of(blocks)):
        words[c.section] = c.words
        if version in lines:
            rows.setdefault(c.section, {})[c.block.start] = lines[version]
    out = {}
    for index, code in words.items():
        relocated = {offset // 4 for offset in retail.reloc_masks(elf, index)}
        code = protect_words(code, relocated, rows.get(index, {}))
        out[index] = struct.pack("<%dI" % len(code), *code)
    return out


def layout_notes(function, code, version=None):
    """What a listing says of a compiled function (its bytes, the step taken) whose blocks are
    not where the disc has them, or not as long."""
    import levels
    version = version or levels.V
    name, table = rows_of(function).get(version), read_table(version)
    words = struct.unpack("<%dI" % (len(code) // 4), code[:len(code) & ~3])
    here = [(4 * b.start, 4 * (b.end - b.start)) for b in find_blocks(words)] if name else []
    disc = [(r.offset, r.length) for (f, _), r in sorted(table.items()) if f == name]
    out = ["block %d is 0x%X bytes at +0x%X here, 0x%X at +0x%X on the disc" % (i, a[1], a[0], b[1], b[0])
           for i, (a, b) in enumerate(zip(here, disc)) if a != b]
    if len(here) != len(disc):
        out.append("%d blocks here, %d on the disc" % (len(here), len(disc)))
    return out


def readable(code, relocated):
    """`code` (bytes) with its blocks decrypted, for a listing. `relocated`: the word numbers that
    were left alone."""
    words = list(struct.unpack("<%dI" % (len(code) // 4), code[:len(code) & ~3]))
    for b in find_blocks(words):
        words[b.start:b.end] = decrypt(words[b.start:b.end], b.k2, [k - b.start for k in relocated])
    return struct.pack("<%dI" % len(words), *words)


def main(argv):
    if len(argv) < 2 or argv[0] not in ("check", "blocks"):
        print(__doc__)
        return 2
    from elftools.elf.elffile import ELFFile
    for path in argv[1:]:
        with open(path, "rb") as f:
            try:
                blocks = object_blocks(ELFFile(f))
                lines = lines_of(blocks)
            except DnasError as e:
                print("dnas: %s: %s" % (path, e), file=sys.stderr)
                return 1
        for c, rows in zip(blocks, lines) if argv[0] == "blocks" else ():
            print("%s block %d: +0x%X..+0x%X, %s" % (c.function, c.number, 4 * c.block.start, 4 * c.block.end, ", ".join(
                "%s 0x%X bytes at +0x%X of %s" % (DISCS[v], r.length, r.offset, r.function) for v, r in sorted(rows.items()))))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
