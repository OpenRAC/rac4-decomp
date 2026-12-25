#!/usr/bin/env python3
"""inventory.py: every function of the programs of one disc, found from the binaries alone.

    python3 tools/inventory.py [--version us|pal]           # the counts
    python3 tools/inventory.py [--version us|pal] --write   # config/<version>/inventory.tsv

Adapted from rac3-uya-decomp-pal's tools/inventory.py (b20190e), which ports rac1-decomp's
methods (tools/overlays.py split(), code_size(); tools/overlay_remnants.py); the rules are
unchanged, only the programs are Deadlocked's. They are applied the same way to every code
section: the main image's core.text, net.text and resident .text (the menus), frontbin's
.text and the .text of the level programs (tools/levels.py dump). .vutext is VU microcode, not
EE code, and is not counted (rac3 does the same). net.text is the same in every program (the
dumps carry it): it is counted once, in the main image. Nothing is taken from another
decompilation's lists or from splat.

Function starts (split()):
  - the start of the section, the entry point, and every jal (or bgezal/bltzal) target inside it;
  - the instruction after a `jr $ra` and its delay slot, skipping the zero words after it;
  - after a `j` and its delay slot, when what follows the zero words is a frame opener
    (`addiu $sp, $sp, -N`): a tail call that ends a function;
  - a frame opener right after a zero word (a function the alignment padding precedes);
  - a pointer in the program's data that points just after finished code; the lvl.* tables';
  - after a `j` to another function, or a `b`, and its delay slot, code that no branch, jump or
    pointer reaches: nothing falls into it either (unreached(); after a `b` a frame opener only,
    since hand-written loops have filler there);
  - never the delay slot of a `jr $ra`, unless a call or a proven C function starts there.

Read decrypted: the DNAS library's encrypted blocks (docs/build/dnas.md) as the instructions they
hold, and their filler, records and data, and the library's key tables, as zeros. As stored, their
words look like calls, returns and branches. A key table is data, so it is no function here.

Joined (rac1-decomp's joined.tsv rule, from the bytes): a conditional branch never leaves its
function, so a start that one crosses is not a start, unless a call or a dispatch table
reaches it.

Proven: where C in src/ builds to a function's bytes (config/<version>/map.tsv, tools/match_map.py),
the function starts and ends where that C does. A call from main .text into core.text can expose
a second stack restore left after a proven return. Split only if this duplicate passes the remnant
checks and the called body allocates and restores a matching frame of its own.

A function's size is its bytes without the zero words after it, but with the nop in the delay
slot of its last jump (code_size()); the zero words are padding, not code. An entry made only of
zero words or linker fill (0xCDCDCDCD) is padding, not a function.

Linker remnants (rac1-decomp's rule, docs/ASM_CLASSIFICATION.md there): what the linker left of a
function it stripped, its last word. An entry is a remnant when, in its program:
  - it starts on an 8-byte boundary, and every word of it is either zero or fill, or a word that
    is not a jump or branch (no delay slot), with at least one such word;
  - the code before it is finished: going back over earlier remnants, there is a `jr $ra` and
    its delay slot, a `j` and its delay slot, or the start of the section;
  - nothing reaches it: no branch or jump lands on one of its words, and no word of the
    program's data holds one of their addresses. (A word of code does not count: `and $v0, $v0, $s4`
    is 0x00541024, `sll $v1, $s3, 1` is 0x00131840.)
Such words can also stand right in front of a function, with no return between them: single instructions,
each alone in its 8 bytes. Where a call or a pointer in the data goes to the word behind them and nothing
reaches them, they are a remnant and the function starts where the call or pointer says (lone_words()).
A stack restore (`addiu $sp, $sp, N`) opens no function, unless a call goes there, whatever seems to point at it: an entry
that starts with some, or has one on its own between zero words, is cut there (after_restores(),
stray_restores()): the restores are a remnant, the code after them is the function.
Remnants are counted as functions, as rac1-decomp counts them (finished original bytes).
"""
import argparse
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import levels  # noqa: E402

JR_RA = 0x03E00008
FILL = 0xCDCDCDCD


def words(b):
    return struct.unpack("<%dI" % (len(b) // 4), b[:len(b) // 4 * 4])


def is_frame_opener(x):
    return x >> 16 == 0x27BD and x & 0x8000


def is_restore(x):
    """addiu $sp, $sp, N: the end of a stack frame."""
    return x >> 16 == 0x27BD and 0 < x & 0xFFFF < 0x8000


STORES = (0x1F, *range(0x28, 0x2F), 0x39, 0x3E, 0x3F)       # sq, sb..swr, swc1, sqc2, sd


def restores(ws):
    """How many of the first words of WS are what removed functions left (0: none): a stack restore,
    then more of them, stores on their own (`sw ..; nop`: a delay slot too) and padding."""
    k = 0
    if ws and is_restore(ws[0]):
        while k < len(ws):
            if is_restore(ws[k]) or ws[k] in (0, FILL):
                k += 1
            elif k % 2 == 0 and ws[k] >> 26 in STORES and k + 1 < len(ws) and ws[k + 1] == 0:
                k += 2
            else:
                break
    return k


def lone_words(ws, wanted):
    """How many of the first words of WS are single instructions that removed functions left, each alone in
    its 8 bytes (then a zero word or fill), in front of a word whose index is in WANTED (0: none)."""
    k = 0
    while k + 2 < len(ws) and ws[k] not in (0, FILL) and not has_delay_slot(ws[k]) and ws[k + 1] in (0, FILL):
        k += 2
        if k in wanted:
            return k
    return 0


def split(w, base, extra=()):
    """rac1-decomp's split(): [(word index, word count)] of each entry of a code section."""
    n = len(w)
    starts = {0} | {(a - base) // 4 for a in extra if base <= a < base + 4 * n}
    called = set()
    for i, x in enumerate(w):
        if x >> 26 == 3 or is_branch_link(x):
            t = branch_target(x, base + 4 * i)
            if base <= t < base + 4 * n:
                called.add((t - base) // 4)
    starts |= called
    for i, x in enumerate(w):
        if (x == JR_RA or x >> 26 == 2) and i + 2 < n:
            j = i + 2
            # A called address among the zero words is the start: ps2eeas puts two nops in
            # front of a divide that is a function's first instruction, inside the function.
            while j < n and w[j] == 0 and j not in called:
                j += 1
            if x == JR_RA or (j < n and is_frame_opener(w[j])):
                starts.add(j)
        if is_frame_opener(x) and i and w[i - 1] == 0:
            starts.add(i)
    s = sorted(x for x in starts if x < n)
    return [(a, b - a) for a, b in zip(s, s[1:] + [n])]


def is_branch_link(x):
    """bltzal, bgezal, bltzall, bgezall: a call (the hand-written VU0 routines call this way)."""
    return x >> 26 == 1 and (x >> 16) & 0x1F in (0x10, 0x11, 0x12, 0x13)


def ends_in_jump(x):
    """jr, j or b (beq $0, $0): a last instruction whose delay slot follows it."""
    return (x & 0xFC1FFFFF) == 0x00000008 or x >> 26 == 2 or x >> 16 == 0x1000


def ends_in_break(ws, size):
    """Whether the first SIZE of WS end in a `break` that nothing gets past: it has no delay slot, and
    no branch leads from before it to behind it (a guard's `break` is always passed)."""
    return (1 <= size and ws[size - 1] & 0xFC00003F == 0x0000000D
            and not any(x >> 26 not in (2, 3) and (branch_target(x, 4 * i) or 0) >= 4 * size
                        for i, x in enumerate(ws[:size])))


def has_trailing_fill(ws, size):
    """Whether only alignment nops and linker fill follow a complete delayed jump or a last `break`."""
    return (1 <= size < len(ws) and all(x in (0, FILL) for x in ws[size:])
            and (size >= 2 and ends_in_jump(ws[size - 2]) or ends_in_break(ws, size)))


def code_words(ws):
    """rac1-decomp's code_size(), in words."""
    k = len(ws)
    while k and ws[k - 1] == 0:
        k -= 1
    if k and ws[k - 1] == FILL:         # linker fill behind a finished function
        j = code_words_plain(ws)
        if has_trailing_fill(ws, j):
            return j
    if k < len(ws) and k and ends_in_jump(ws[k - 1]):
        return k + 1
    return k


def has_delay_slot(x):
    """A jump or branch: its next word is a delay slot."""
    op = x >> 26
    if op == 0:
        return x & 0x3F in (0x08, 0x09)                    # jr, jalr
    if op == 1:
        return (x >> 16) & 0x1F in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)   # bltz.. bgezall
    if op in (2, 3) or 4 <= op <= 7 or 0x14 <= op <= 0x17:
        return True
    if op in (0x11, 0x12) and (x >> 21) & 0x1F == 8:         # bc1x, bc2x
        return True
    return False


def branch_target(x, addr):
    op = x >> 26
    if op in (2, 3):
        return ((addr + 4) & 0xF0000000) | ((x & 0x3FFFFFF) << 2)
    if (op == 1 and (x >> 16) & 0x1F in (0, 1, 2, 3, 0x10, 0x11, 0x12, 0x13)) or 4 <= op <= 7 or \
            0x14 <= op <= 0x17 or (op in (0x11, 0x12) and (x >> 21) & 0x1F == 8):
        off = x & 0xFFFF
        off -= 0x10000 if off & 0x8000 else 0
        return addr + 4 + 4 * off
    return None


class Section:
    def __init__(self, program, name, base, data, others=()):
        import dnas_blocks
        self.program, self.name, self.base = program, name, base
        self.w = words(data)            # as stored
        self.code = dnas_blocks.instructions(base, self.w)
        self.others = others            # every other loaded section's words (pointers in data)
        self.data = others              # those of them that hold no code (program_sections())
        self.vtable = set()             # function pointers of the lvl.* dispatch tables
        self.entry = None               # the program's entry point, when it is in this section

    def entries(self, extra=(), proven=None, external_calls=()):
        """[(address, size, kind)] kind: "function" or "remnant"; padding left out. EXTRA:
        addresses that start a function whatever else holds. PROVEN: {start: end} of functions
        whose extent a byte-identical build of their C proves: no start inside one."""
        w, base = self.code, self.base
        proven = proven or {}
        extra = set(extra) | set(proven) | ({self.entry} if self.entry else set())
        # a function pointer in the program's data (outside the dispatch tables) that points just
        # after finished code (a return or jump and its delay slot, then zero words) starts one;
        # the join below still applies to it (a jump table's case can look the same)
        lo, hi = base, base + 4 * len(w)
        after = set()
        for ws in self.others:
            for x in ws:
                if lo < x < hi and not x & 3:
                    k = (x - base) // 4 - 1
                    while k > 0 and w[k] == 0:
                        k -= 1
                    # the jump in w[k] needs a zero delay slot before x: right after it, x is
                    # its delay slot (a data word that only looks like a pointer)
                    if k >= 1 and (w[k - 1] == JR_RA or w[k - 1] >> 26 == 2 or
                                   ((w[k] == JR_RA or w[k] >> 26 == 2) and k < (x - base) // 4 - 1)):
                        after.add(x)
        reached = set()
        for i, x in enumerate(w):
            t = branch_target(x, base + 4 * i)
            if t is not None:
                reached.add(t)
        pointed = {x for x in w if lo <= x < hi and not x & 3}
        for ws in self.others:
            pointed |= {x for x in ws if lo <= x < hi and not x & 3}
        known = set(extra) | after | self.vtable
        entry = {base + 4 * a for a, _ in split(w, base, known)}
        called = set(external_calls) | {branch_target(x, base + 4 * i) for i, x in enumerate(w)
                                        if x >> 26 == 3 or is_branch_link(x)}
        behind = self.unreached(reached | pointed, entry) | self.stray_restores(reached)
        raw = split(w, base, known | behind)
        raw = self.with_delay_slots(raw, reached, proven)
        independent = extra | after | self.vtable
        # A proved function end can precede linker padding. Do not turn that
        # padding into an unaligned function containing the following remnant.
        # Keep independently discovered entries, including entries at nops.
        starts = {a for a, _ in raw}
        for end in proven.values():
            at = (end - base) // 4
            if not 0 <= at < len(w):
                continue
            while at < len(w) and w[at] in (0, FILL) and at not in starts:
                at += 1
            if at < len(w):
                starts.add(at)
                extra.add(base + 4 * at)
        ordered = sorted(starts)
        raw = [(a, b - a) for a, b in zip(ordered, ordered[1:] + [len(w)])]
        if proven:
            spans = sorted(proven.items())
            import bisect
            keys = [a for a, _ in spans]
            def inside(x):
                i = bisect.bisect_right(keys, x) - 1
                return i >= 0 and keys[i] < x < spans[i][1]
            merged = []
            for a, n in raw:
                if merged and inside(base + 4 * a):
                    merged[-1] = (merged[-1][0], merged[-1][1] + n)
                else:
                    merged.append((a, n))
            raw = merged
        self.protected = set(extra)
        raw = self.joined(raw, pointed)
        # a pointer in the data (not in the code, where an instruction can look like one) or a call
        used = called | self.vtable | {x for ws in self.data for x in ws if lo <= x < hi and not x & 3}
        out = []
        for a, n in raw:
            ws = w[a:a + n]
            if all(x in (0, FILL) for x in ws):
                continue
            while ws[0] == FILL:        # the assembler's fill before a function is no part of it
                a, ws = a + 1, ws[1:]
            out.append([base + 4 * a, ws])
        result = []
        ends = set(proven.values())
        for k, (addr, ws) in enumerate(out):
            proved_size = (proven.get(addr, addr) - addr) // 4
            size = 4 * (proved_size if has_trailing_fill(ws, proved_size) else code_words(ws))
            kind = "function"
            # A stripped sibling may leave a second copy of the preceding return's
            # stack restore. The next frame can start with argument arithmetic,
            # so the ordinary prologue scan misses a call from another section.
            if (external_calls and addr in ends and addr not in independent and addr + 4 not in independent
                    and addr + 8 in external_calls and addr not in external_calls
                    and addr + 4 not in external_calls and k and size >= 20
                    and self.after_dead_restore(out[k - 1], ws[:size // 4])
                    and self.is_remnant(addr, ws[:2], result, reached, pointed)):
                result.append((addr, 4, "remnant"))
                result.append((addr + 8, size - 8, "function"))
                continue
            if self.is_remnant(addr, ws, result, reached, used):
                kind = "remnant"
                size = 4 * code_words_plain(ws)
            lead = 0 if kind == "remnant" or addr in proven or addr in called else restores(ws)
            if not lead and kind != "remnant" and addr not in proven:
                lead = lone_words(ws, {i for i in range(2, len(ws), 2) if addr + 4 * i in used})
                if lead and not self.is_remnant(addr, ws[:lead], result, reached, used):
                    lead = 0
            if lead and not any(has_delay_slot(x) for x in ws):
                kind, size = "remnant", 4 * code_words_plain(ws)
            elif lead:                  # a function does not start by closing a stack frame
                result.append((addr, 4 * code_words_plain(ws[:lead]), "remnant"))
                addr, size = addr + 4 * lead, size - 4 * lead
            result.append((addr, size, kind))
        return result

    def unreached(self, targets, entries):
        """Addresses of the code behind a tail call (a `j` to one of ENTRIES or out of the section)
        or a `b`, its delay slot and padding that nothing in TARGETS (branch targets and pointers)
        leads to: the function before it is over."""
        w, base, out = self.code, self.base, set()
        for i, x in enumerate(w):
            call = x >> 26 == 2
            if not call and x >> 16 != 0x1000 or i and has_delay_slot(w[i - 1]):
                continue
            to = branch_target(x, base + 4 * i)
            if call and base <= to < base + 4 * len(w) and to not in entries:
                continue
            k = i + 2
            while k < len(w) and w[k] in (0, FILL):
                k += 1
            if (k < len(w) and (call or is_frame_opener(w[k]))
                    and not any(base + 4 * q in targets for q in range(i + 2, k + 1))):
                out.add(base + 4 * k)
        return out

    def stray_restores(self, reached):
        """Addresses of stack restores on their own between zero words behind a call and its
        delay slot, which no branch reaches: the call does not return (exit())."""
        w, out = self.code, set()
        for i in range(3, len(w) - 1):
            if not is_restore(w[i]) or w[i - 1] or w[i + 1] or self.base + 4 * i in reached:
                continue
            k = i - 1
            while k > 1 and w[k] == 0:
                k -= 1
            if w[k] >> 26 == 3 or w[k - 1] >> 26 == 3 and k < i - 1:
                out.add(self.base + 4 * i)
        return out

    def with_delay_slots(self, raw, reached, proven):
        """RAW without the starts that cut a `jr $ra` off from its delay slot."""
        out = []
        for a, n in raw:
            addr = self.base + 4 * a
            if out and self.code[a - 1] == JR_RA and addr not in reached and addr not in proven:
                out[-1] = (out[-1][0], out[-1][1] + n)
            else:
                out.append((a, n))
        return out

    @staticmethod
    def after_dead_restore(previous, ws):
        """Check duplicated epilogue, alignment and the called function's own frame."""
        _, before = previous
        restore = ws[0]
        if (len(before) < 2 or before[-2] != JR_RA or before[-1] != restore
                or restore >> 16 != 0x27BD or not 0 < (restore & 0xFFFF) < 0x8000
                or ws[1] or ws[2] in (0, FILL) or ws[-2] != JR_RA or ws[-1] != restore):
            return False
        for word in ws[2:-2]:
            if has_delay_slot(word):
                return False
            if is_frame_opener(word):
                return ((word + restore) & 0xFFFF) == 0
        return False

    def joined(self, raw, pointed):
        """Joined functions (rac1-decomp's config/overlays/joined.tsv rule, applied from the
        bytes): a conditional branch never leaves its function, so a start that one crosses (a
        branch before it to after it, or after it back to before it) is not a function start,
        unless a jal reaches it or a dispatch table points at it. Such a piece is an early
        return, a trap block or a loop after a return of the function before it."""
        w, base = self.code, self.base
        n = len(w)
        jal = set()
        cover = [0] * (n + 2)
        for i, x in enumerate(w):
            if x >> 26 == 3:
                jal.add(((x & 0x3FFFFFF) << 2) | (base & 0xF0000000))
            elif is_branch_link(x):
                jal.add(branch_target(x, base + 4 * i))
            elif x >> 26 != 2:
                t = branch_target(x, base + 4 * i)
                if t is not None and base <= t < base + 4 * n:
                    j = (t - base) // 4
                    lo, hi = min(i, j), max(i, j)
                    cover[lo + 1] += 1
                    cover[hi + 1] -= 1
        crossed, c = [False] * (n + 1), 0
        for k in range(n + 1):
            c += cover[k]
            crossed[k] = c > 0
        out = []
        for a, m in raw:
            addr = base + 4 * a
            if out and crossed[a] and addr not in jal and addr not in self.vtable and addr not in self.protected:
                pa, pn = out[-1]
                out[-1] = (pa, pn + m)
                continue
            out.append((a, m))
        return out

    def is_remnant(self, addr, ws, before, reached, pointed):
        if addr % 8:
            return False
        if not any(x not in (0, FILL) for x in ws):
            return False
        for i, x in enumerate(ws):
            if x in (0, FILL):
                continue
            if has_delay_slot(x):
                return False
        n = len(ws)
        if any(addr + 4 * i in reached or addr + 4 * i in pointed for i in range(n)):
            return False
        # the code before it is finished
        k = (addr - self.base) // 4
        if k == 0:
            return True
        j = k - 1
        while j >= 0 and self.code[j] in (0, FILL):
            j -= 1
        # back over earlier remnants
        rem = [(a, a + n) for a, n, kind in before if kind == "remnant"]
        while j >= 0:
            at = self.base + 4 * j
            r = next((r for r in reversed(rem) if r[0] <= at < r[1]), None)
            if r is None:
                break
            j = (r[0] - self.base) // 4 - 1
            while j >= 0 and self.code[j] in (0, FILL):
                j -= 1
        if j < 1:
            return j < 0
        # a return or jump whose delay slot is the word after it, or was a nop (skipped above)
        last, prev = self.code[j], self.code[j - 1]
        return prev == JR_RA or prev >> 26 == 2 or last == JR_RA or last >> 26 == 2


def code_words_plain(ws):
    k = len(ws)
    while k and ws[k - 1] in (0, FILL):
        k -= 1
    return k


def elf_sections(path):
    """[(name, address, bytes)] of a dump's loaded sections with file bytes."""
    _, secs = levels.read_elf(open(path, "rb").read())
    return [(name, a, b) for name, a, n, k, b in secs if a and k != 8]


# the code sections counted, per program kind (.vutext is VU microcode)
CORE = {"main": ["core.text", "net.text", ".text"], "frontbin": [".text"], "loader": [".text"]}


def function_name(program, address):
    """The catalogue name of the function at ADDRESS of the main image, frontbin or the loader. The
    loader's addresses (0x800000..) are no other program's, so its names need no mark."""
    return ("func_FB_%08X" if program == "frontbin" else "func_%08X") % address


def without_image(secs, data):
    """The loader's sections without the packed game image (tools/unpack_wad.py) at the end of its
    .rodata: compressed bytes hold no pointers, but some look like one."""
    import unpack_wad
    at = unpack_wad.find_wad(data)
    return [(name, a, b.partition(data[at:at + 0x40])[0]) for name, a, b in secs]


def program_sections(program, path, code_names):
    secs = elf_sections(path)
    data = open(path, "rb").read()
    if program == "loader":
        secs = without_image(secs, data)
    entry = struct.unpack_from("<I", data, 0x18)[0]
    out = []
    for name, base, b in secs:
        if name in code_names:
            others = [words(d) for n, _, d in secs if n != name]
            sec = Section(program, name, base, b, others)
            sec.data = [words(d) for n, _, d in secs if n != name and not n.endswith("text")]
            for n, _, d in secs:
                if n.startswith("lvl."):
                    sec.vtable |= set(words(d))
            if base <= entry < base + len(b):
                sec.entry = entry
            out.append(sec)
    return out


def distinct_levels():
    """The level numbers whose program is not a byte-identical copy of a lower one."""
    return [r["number"] for r in levels.read_table() if r["copy_of"] == r["number"]]


# --- identity: what two copies of a function share (rac2-decomp's tools/levels.py identity()) ---

MEM = {0x1A, 0x1B, 0x1E, 0x1F, *range(0x20, 0x30), 0x31, 0x36, 0x37, 0x39, 0x3E, 0x3F}
# Every level program and frontbin replace the memory from the lowest .lit (0x21E180 on the US
# disc, 0x21E200 on PAL); below it,
# the engine core's code and data are resident and the same for all, and so is net.text
# (0x1E9A000.., the same bytes in every program) with the memory after it.
RESIDENT_ENDS = {"us": 0x21E180, "pal": 0x21E200}   # the lowest .lit of each disc's programs
NET_TEXT = 0x1E9A000


def is_resident(a):
    return a < RESIDENT_ENDS[levels.V] or a >= NET_TEXT


def identity(b, address=0):
    """The words of one function with only its address fields masked: jump targets, the high
    half of a RAM address (lui), $gp offsets and the offsets on a register that holds an address.
    Every other immediate is compared, so two routines that differ in a constant, a stack slot
    or a field offset stay two functions. Jumps and address halves into the resident core are
    compared too: they are the same in every program. ADDRESS is the function's start."""
    w = list(words(b))
    while w and w[-1] == 0:
        w.pop()
    hi = RESIDENT_ENDS[levels.V] >> 16
    net_hi = NET_TEXT >> 16
    tainted, grew = set(), True
    while grew:
        grew = False
        for x in w:
            op, rs, rt, rd = x >> 26, (x >> 21) & 31, (x >> 16) & 31, (x >> 11) & 31
            new = None
            if op == 0x0F and 0x10 <= x & 0xFFFF < 0x200:
                new = rt
            elif op in (0x09, 0x19) and rs in tainted:
                new = rt
            elif op == 0 and x & 0x3F in (0x21, 0x2D, 0x25) and (rs in tainted or rt in tainted):
                new = rd
            if new and new not in tainted:
                tainted.add(new)
                grew = True
    out, resident = [], {}
    for k, x in enumerate(w):
        op, rs, rt, imm = x >> 26, (x >> 21) & 31, (x >> 16) & 31, x & 0xFFFF
        if op in (2, 3):
            target = ((address + 4 * k) & 0xF0000000) | ((x & 0x3FFFFFF) << 2)
            if not (address and is_resident(target)):
                x &= 0xFC000000
        elif op == 0x0F:
            resident[rt] = 0x10 <= imm < hi or net_hi <= imm < 0x200
            if 0x10 <= imm < 0x200 and not resident[rt]:
                x &= 0xFFFF0000
        elif rs in resident and resident[rs] and (op in MEM or op in (0x09, 0x0D, 0x19)) and rs != 29:
            pass
        elif rs == 28 and op >= 8:
            x &= 0xFFFF0000
        elif (op in MEM or op in (0x09, 0x0D, 0x19)) and rs != 29:
            small = imm < 0x1000 or imm >= 0xF000
            if rs in tainted or (rs != 0 and op != 0x0D and not small):
                x &= 0xFFFF0000
        out.append(x)
    return struct.pack("<%dI" % len(out), *out)


def fingerprint(b, address=0):
    import hashlib
    return hashlib.sha1(identity(b, address)).hexdigest()[:16]


def proven_extents(program):
    """{section: {start: end}} of the functions C in src/ builds to (config/<version>/map.tsv)."""
    import match_map
    out = {}
    for row in match_map.read_map():
        if row["status"] == "match":
            for prog, sec, a, n in row["places"]:
                if prog == program:
                    out.setdefault(sec, {})[a] = a + n
    return out


def core_inventory():
    """[(program, section, address, size, kind)] of main, frontbin and the loader."""
    rows = []
    for prog, names in CORE.items():
        proven = proven_extents(prog)
        sections = program_sections(prog, levels.program_path(prog), names)
        calls = {branch_target(x, s.base + 4 * i) for s in sections
                 if prog == "main" and s.name == ".text"
                 for i, x in enumerate(s.code) if x >> 26 == 3}
        for s in sections:
            external = calls if s.name == "core.text" else ()
            for addr, size, kind in s.entries(proven=proven.get(s.name), external_calls=external):
                rows.append((prog, s.name, addr, size, kind))
    return rows


def read_inventory(path=None):
    """{program: [(section, address, size, kind)]} from config/<version>/inventory.tsv."""
    out = {}
    for line in open(path or levels.cfg("inventory.tsv")):
        if line.startswith("#") or not line.strip():
            continue
        prog, sec, a, n, kind = line.rstrip("\n").split("\t")
        out.setdefault(prog, []).append((sec, int(a, 16), int(n), kind))
    return out


HEAD = """# Every function of the %s main image (core.text, net.text, the resident menu .text), of
# frontbin's .text and of the loader's, found from the binaries (tools/inventory.py --write): program, section,
# address, size in bytes (without the padding after it), kind (function or remnant).
"""


def main():
    levels.cli_version()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true", help="rewrite config/<version>/inventory.tsv")
    a = ap.parse_args()
    rows = core_inventory()
    by = {}
    for r in rows:
        by.setdefault((r[0], r[1]), []).append(r)
    for (p, s), rs in by.items():
        print("%s %s: %d functions (%d of them linker remnants), %d bytes of code"
              % (p, s, len(rs), sum(1 for r in rs if r[4] == "remnant"), sum(r[3] for r in rs)))
    print("main, frontbin and the loader: %d functions, %d bytes" % (len(rows), sum(r[3] for r in rows)))
    if a.write:
        with open(levels.cfg("inventory.tsv"), "w", newline="\n") as f:
            f.write(HEAD % levels.version_id())
            for r in rows:
                f.write("%s\t%s\t%08X\t%d\t%s\n" % r)
        print("wrote", os.path.relpath(levels.cfg("inventory.tsv"), ROOT))


if __name__ == "__main__":
    main()
