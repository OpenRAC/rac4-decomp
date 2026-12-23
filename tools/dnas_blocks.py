#!/usr/bin/env python3
"""dnas_blocks.py: the tables of the encrypted DNAS blocks' random words, from your own disc.

    python3 tools/dnas_blocks.py [--version us|pal] --write      # config/<version>/dnas_blocks.tsv
    python3 tools/dnas_blocks.py [--version us|pal] --check      # the committed table is your disc's
    python3 tools/dnas_blocks.py [--version us|pal] --list       # every block: function, number, place, length
    python3 tools/dnas_blocks.py [--version us|pal] --show func_003F3970   # a function with its blocks decrypted

tools/dnas.py has the layout of a block and the cipher; docs/build/dnas.md the whole story. This
tool reads the dumps of tools/levels.py, finds every block from its stubs and records, and keeps,
per block, what a build cannot compute: k2, k3 and the twelve filler words, under the catalogue
name of the function the block is in and its number there (address order, from 0). Before a table
is written or passed, every block is checked against the disc:

  - both records are what tools/dnas.py computes from k2, k3 and the length (k1, k2e, k3e, k1e);
  - k3 is a key of the driver's key table when the block has words left alone, and 0 when not;
  - decrypting the block and encrypting it again, with the words the key table lists left
    alone, gives the stored words;
  - every decrypted word the code reaches is an instruction (the text and tables a block holds
    are jumped over);
  - the block lies inside one function of the catalogue;
  - a function linked into several programs (the resident menu, frontbin's copy of it, level 00's)
    has the same words in each: one line stands for all of them.

--show prints what a function is once its blocks are decrypted: what the C must compile to
before the step encrypts it. The plaintext is printed, never written to the repository.

The key table (in `.text`, one per library; plain data) is found from the driver each block's stub
calls: `driver -> key lookup -> lui/addiu of the table`. It is `{count, count x {idword, rel},
entries}`; the entry of the first `idword >> 1 == k3 >> 1` is at `table + 4 + 8 * count + rel` and is
`{obj_off, n, n x offset}`: the block's word at `block - obj_off + offset` is left alone. The offsets
are those of the relocations the library's objects had: the step takes them from our object's own.
"""
import argparse
import bisect
import functools
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import dnas  # noqa: E402
import levels  # noqa: E402

JR_RA = 0x03E00008


class Program:
    """A program's .text as words: its base address, words, blocks and the key tables read so far."""

    def __init__(self, base, words):
        self.base, self.words = base, words
        self.blocks = dnas.find_blocks(words)
        self.tables = {}

    def index(self, address):
        return (address - self.base) // 4

    def address(self, index):
        return self.base + 4 * index

    def has(self, address):
        return self.base <= address < self.base + 4 * len(self.words) and not address % 4


@functools.lru_cache(None)
def program(version, name):
    """The .text of a program of tools/levels.py dump: main, frontbin or level_NN."""
    was = levels.V
    levels.select(version)
    try:
        path = levels.program_path(name) if name in ("main", "frontbin") else levels.elf_path(int(name[6:]))
    finally:
        levels.select(was)
    if not os.path.exists(path):
        sys.exit("%s not found: python3 tools/levels.py --version %s dump" % (os.path.relpath(path, ROOT), version))
    base, data = levels.sections_of(path)[".text"]
    return Program(base, struct.unpack("<%dI" % (len(data) // 4), data[:len(data) & ~3]))


def target(address, word):
    return (address & 0xF0000000) | ((word & 0x3FFFFFF) << 2)


def driver_of(p, b):
    """The driver a block's stub calls: the last `jal` in the eight words before its `b`."""
    for i in range(b.stub - 1, max(b.stub - 9, -1), -1):
        if p.words[i] >> 26 == 3:
            return target(p.address(i), p.words[i])
    return None


def key_table(p, driver):
    """({key id: (obj_off, [offsets])}, (first word, end)) of the key table a driver reads and
    where it is in the program's words, or None when the driver is not the code this was written from (its first call is the key lookup, which loads the
    table's address into $v1 with lui/addiu as its third and fourth instructions)."""
    if driver is None or not p.has(driver):
        return None
    d = p.index(driver)
    calls = [target(driver, w) for w in p.words[d:d + 0x36] if w >> 26 == 3]
    if not calls or not p.has(calls[0]):
        return None
    k = p.index(calls[0])
    hi, lo = p.words[k + 2], p.words[k + 3]
    if hi >> 16 != 0x3C03 or lo >> 16 != 0x2463:
        return None
    table = ((hi & 0xFFFF) << 16) + ((lo & 0xFFFF) ^ 0x8000) - 0x8000
    if not p.has(table):
        return None
    t = p.index(table)
    count = p.words[t]
    if not 0 < count < 0x1000:
        return None
    keys, end = {}, t + 1 + 2 * count
    for i in range(count):
        idword, rel = p.words[t + 1 + 2 * i], p.words[t + 2 + 2 * i]
        e = t + 1 + 2 * count + rel // 4
        if rel % 4 or e + 2 > len(p.words) or p.words[e + 1] > 0x4000:
            return None
        keys.setdefault(idword >> 1, (p.words[e], list(p.words[e + 2:e + 2 + p.words[e + 1]])))
        end = max(end, e + 2 + p.words[e + 1])
    return keys, (t, end)


def skipped(p, b):
    """(the word numbers in a block that the driver leaves alone, problem or None)"""
    if not b.k3:
        return [], None
    driver = driver_of(p, b)
    if driver not in p.tables:
        p.tables[driver] = key_table(p, driver)
    if p.tables[driver] is None:
        return [], "its stub's driver (%s) has no key table this tool can read" % (
            "0x%08X" % driver if driver is not None else "not found")
    keys = p.tables[driver][0]
    if b.k3 >> 1 not in keys:
        return [], "its key %08X is not in the driver's key table" % (b.k3 >> 1)
    obj_off, offsets = keys[b.k3 >> 1]
    length = 4 * (b.end - b.start)
    return sorted((o - obj_off) // 4 for o in offsets if 0 <= o - obj_off < length and not (o - obj_off) % 4), None


def data_of(plain):
    """The word numbers of a decrypted block that hold text or a table: what a `b` with a nop in
    its slot and two zero words after it jumps over (include/dnas.h, DNAS_STRING, DNAS_BYTES)."""
    data, i = set(), 0
    while i + 4 < len(plain):
        if plain[i] >> 16 == 0x1000 and 2 < plain[i] & 0xFFFF < 0x8000 and not any(plain[i + 1:i + 4]):
            end = i + 1 + (plain[i] & 0xFFFF)
            data.update(range(i + 2, min(end, len(plain))))
            i = end
        else:
            i += 1
    return data


def unreadable(plain):
    """The word numbers of a decrypted block that are neither its data nor an instruction."""
    import rabbitizer
    data = data_of(plain)
    return [i for i, w in enumerate(plain) if i not in data
            and not rabbitizer.Instruction(w, 0, category=rabbitizer.InstrCategory.R5900).isValid()]


def instructions(base, words):
    """The words of a .text at BASE as the program runs them: every block decrypted, and zeros for
    what is no code (its filler, its records, its text and tables, and the libraries' key tables).
    What tools/inventory.py finds the functions from: as stored, such a word can look like any
    instruction, a call into the middle of a function included."""
    p = Program(base, words)
    out = list(words)
    for b in p.blocks:
        out[b.stub + 2:b.start] = [0] * (b.start - b.stub - 2)
        out[b.end + 2:b.end + dnas.AFTER] = [0] * (dnas.AFTER - 2)
        skip, why = skipped(p, b)
        if why:
            raise ValueError("the block at 0x%08X: %s" % (p.address(b.start), why))
        plain = dnas.decrypt(words[b.start:b.end], b.k2, skip)
        for i in data_of(plain):
            plain[i] = 0
        out[b.start:b.end] = plain
    for _, (first, end) in filter(None, p.tables.values()):
        out[first:end] = [0] * (end - first)
    return tuple(out)


def problems_of(p, b, skip):
    """What is not as tools/dnas.py computes it for one block of a program."""
    w, out = p.words, []
    length = 4 * (b.end - b.start)
    r1, r2 = dnas.records(b.k2, b.k3, length)
    if list(w[b.stub + 8:b.stub + 13]) != r1:
        out.append("record 1 is not {0, k2, k3, k2 ^ len, 0}")
    if list(w[b.end + 8:b.end + 12]) != r2:
        out.append("record 2 is not {k2e, k3 | 1, k2e ^ len, 0} with k2e = second_k2(k2)")
    if bool(b.k3) != bool(skip):
        out.append("k3 is %08X but %d of its words are left alone" % (b.k3, len(skip)))
    stored = list(w[b.start:b.end])
    plain = dnas.decrypt(stored, b.k2, skip)
    if dnas.encrypt(plain, r2[0], skip) != stored:
        out.append("decrypting and encrypting again does not give the stored words")
    bad = unreadable(plain)
    if bad:
        out.append("%d of its decrypted words are no instruction (the first is word %d)" % (len(bad), bad[0]))
    return out


def functions_of(name):
    """[(address, size, catalogue name)] of a program's .text on the selected disc. frontbin's
    functions have their resident twin's name."""
    import inventory
    import level_catalogue
    if name in ("main", "frontbin"):
        pairs = level_catalogue.read_pairs() if name == "frontbin" else {}
        form = "func_FB_%08X" if name == "frontbin" else "func_%08X"
        return sorted((a, n, pairs.get(form % a, form % a)) for sec, a, n, _ in inventory.read_inventory()[name]
                      if sec == ".text")
    return sorted((a, size, fn) for fn, _, size, _, _, places in level_catalogue.read_catalogue()
                  for level, a in places if level == int(name[6:]))


def programs():
    import inventory
    return ["main", "frontbin"] + ["level_%02d" % n for n in inventory.distinct_levels()]


def scan():
    """([(Row, program, block address, [skipped word numbers])], [problem]) of every block of the
    selected disc, each under the catalogue row it is in."""
    out, problems, seen = [], [], {}
    for name in programs():
        p = program(levels.V, name)
        if not p.blocks:
            continue
        places, count = functions_of(name), {}
        starts = [a for a, _, _ in places]
        for b in p.blocks:
            where = "%s, block 0x%08X" % (name, p.address(b.start))
            i = bisect.bisect_right(starts, p.address(b.stub)) - 1
            if i < 0:
                problems.append("%s: before the first function" % where)
                continue
            start, size, function = places[i]
            if p.address(b.end + dnas.AFTER) > start + size:
                problems.append("%s: runs past %s (0x%08X, %d bytes): the catalogue cuts a function inside the block"
                                % (where, function, start, size))
            skip, why = skipped(p, b)
            problems += ["%s: %s" % (where, x) for x in ([why] if why else []) + problems_of(p, b, skip)]
            number = count.get(start, 0)
            count[start] = number + 1
            row = dnas.Row(function, number, p.address(b.start) - start, 4 * (b.end - b.start), b.k2, b.k3,
                           b.before, b.after)
            key = (function, number)
            if key in seen and seen[key][0] != row:
                problems.append("%s: %s block %d has other words in %s" % (where, function, number, seen[key][1]))
            elif key not in seen:
                seen[key] = (row, name)
                out.append((row, name, p.address(b.start), skip))
    return out, problems


def plain_words(place):
    """(words, [(Block, [skipped word numbers])]) of the function at PLACE (program, section,
    address, size) on the selected disc with its blocks decrypted (Block's indices are the
    program's). Words as they are for a place outside a program's .text."""
    name, section, address, size = place[:4]
    if section != ".text":
        raise ValueError("%s %s has no blocks" % (name, section))
    p = program(levels.V, name)
    s, e = p.index(address), p.index(address + size)
    plain, found = list(p.words[s:e]), []
    for b in p.blocks:
        if not s <= b.stub < e:
            continue
        skip, why = skipped(p, b)
        if why:
            raise ValueError("the block at 0x%08X: %s" % (p.address(b.start), why))
        text = dnas.decrypt(p.words[b.start:b.end], b.k2, skip)
        plain[b.start - s:b.end - s] = text[:max(0, e - b.start)]
        found.append((b, skip))
    return plain, found


def plain_bytes(name, version):
    """The code of the function NAME of disc VERSION, its blocks decrypted."""
    import check_func
    was = levels.V
    levels.select(version)
    try:
        words, _ = plain_words(check_func.place_of(name))
    finally:
        levels.select(was)
    return struct.pack("<%dI" % len(words), *words)


def show(name):
    """Print a function with its blocks decrypted."""
    import check_func
    import rabbitizer
    place = check_func.place_of(name)
    program_name, _, start, size = place
    try:
        plain, found = plain_words(place)
    except ValueError as err:
        sys.exit("%s: %s" % (name, err))
    p = program(levels.V, program_name)
    s, e = p.index(start), p.index(start + size)
    notes = {}
    for number, (b, skip) in enumerate(found):
        notes[b.stub] = "DNAS_BEGIN(%s, %d, ...): b to the block, nop" % (name, number)
        for i in range(b.stub + 2, b.stub + 8):
            notes[i] = "filler"
        notes[b.stub + 8] = "record 1: flag, k2, k3, k1, 0 (len 0x%X, steps %s)" % (
            4 * (b.end - b.start), "".join("%d" % t for t in dnas.schedule(b.k2)))
        for i in range(b.stub + 9, b.stub + 13):
            notes[i] = "record 1"
        for i in range(b.start, b.end):
            notes[i] = "block %d, relocated: stored as it is" % number if i - b.start in skip else "block %d" % number
        notes[b.end] = "DNAS_END(%s, %d, ...): b over the record, nop" % (name, number)
        for i in range(b.end + 2, b.end + 8):
            notes[i] = "filler"
        for i in range(b.end + 8, b.end + 12):
            notes[i] = "record 2: k2e, k3e, k1e, 0"
    print("%s: %s, 0x%08X, %d bytes, %d block(s); decrypted words are marked `block`" % (
        name, program_name, start, size, len(found)))
    for i in range(s, e):
        note, word = notes.get(i, ""), plain[i - s]
        if note.startswith(("filler", "record")):
            text = ".word 0x%08X" % word
        else:
            text = rabbitizer.Instruction(word, p.address(i), category=rabbitizer.InstrCategory.R5900).disassemble()
        print("+%04X %08X  %08X  %-40s%s" % (4 * (i - s), p.address(i), word, text, "  # " + note if note else ""))


def main():
    levels.cli_version()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--write", action="store_true", help="write the version's table from the disc")
    g.add_argument("--check", action="store_true", help="the committed table is what the disc gives")
    g.add_argument("--list", action="store_true", help="every block of the disc")
    g.add_argument("--show", metavar="FUNCTION", help="print a function with its blocks decrypted")
    a = ap.parse_args()
    if a.show:
        show(a.show)
        return
    found, problems = scan()
    path = dnas.table_path()
    rel = os.path.relpath(path, ROOT)
    if a.list:
        for row, name, address, skip in found:
            print("%s\t%d\t%s:%08X\t0x%X\tsteps %s\t%d relocated" % (
                row.function, row.block, name, address, row.length,
                "".join("%d" % t for t in dnas.schedule(row.k2)), len(skip)))
    if problems:
        sys.exit("%d problem(s) with the disc's blocks:\n  %s" % (len(problems), "\n  ".join(problems)))
    text = dnas.format_table([f[0] for f in found], levels.V)
    functions = len({f[0].function for f in found})
    if a.write:
        with open(path, "w", newline="\n", encoding="utf-8") as f:
            f.write(text)
        print("wrote %s: %d blocks in %d functions" % (rel, len(found), functions))
    elif a.check:
        have = open(path, encoding="utf-8").read() if os.path.exists(path) else ""
        if have != text:
            old = dnas.parse_table(have, rel) if have else {}
            new = {(f[0].function, f[0].block): f[0] for f in found}
            diff = sorted(k for k in set(old) | set(new) if old.get(k) != new.get(k))
            sys.exit("%s is not what the disc gives: %d line(s) differ (%s%s); python3 tools/dnas_blocks.py "
                     "--version %s --write" % (rel, len(diff), ", ".join("%s %d" % k for k in diff[:5]),
                                               ", ..." if len(diff) > 5 else "", levels.V))
        print("%s: %d blocks in %d functions, as the disc has them" % (rel, len(found), functions))
    else:
        print("%d blocks in %d functions" % (len(found), functions))


if __name__ == "__main__":
    main()
