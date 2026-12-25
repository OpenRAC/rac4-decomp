#!/usr/bin/env python3
"""level_catalogue.py: every distinct function of the levels once, and frontbin's pairs.

    python3 tools/level_catalogue.py [--version us|pal]

Adapted from rac3-uya-decomp-pal's tools/level_catalogue.py (b20190e; rac1-decomp's and
rac2-decomp's catalogue, tools/overlays.py catalogue there). Writes, from baserom/ (the dumps of
tools/levels.py dump) and config/<version>/inventory.tsv:

  config/<version>/functions.tsv   name, kind, size, fingerprint, remnant, levels, places
  config/<version>/frontend_pairs.tsv  frontbin .text function -> the main image's .text function with its code

1. Each distinct level program's .text is cut into functions by tools/inventory.py (call targets,
   returns, tail calls, padding, joined pieces, linker remnants), plus the starts and ends of the
   main image's resident .text functions wherever their code (address fields masked) is found in
   the level, as rac1-decomp adds the executable's functions it finds in each level. A data
   pointer after a linker remnant can also identify an exact copy of a local callback. The 33
   levels whose program is a byte-identical copy of a lower-numbered one
   (config/<version>/levels.tsv) are not cut again: they are that level.
2. Two places are one function when their instructions are equal apart from what linking
   changes (inventory.identity(): jump targets and address halves are masked, except those
   into the resident engine core and net.text; constants, stack slots and field offsets are
   compared) and their sizes are equal. Two places in one level are always two functions: the
   k-th copy of identical code in each level, by address, is one function. Places that the
   catalogue on disk (config/<version>/functions.tsv) has already put together stay together,
   and keep their name: a new cut adds or changes its own rows only (copies_of()).
3. A function the main image's resident .text has too keeps that name (func_XXXXXXXX) and kind
   `main`: it is counted once, with the main image. One that only frontbin has is `frontbin`
   (func_FB_XXXXXXXX). Any other is `shared` (in two or more distinct level programs) or
   `level` (in one), named func_LNN_XXXXXXXX: its address in the lowest-numbered level
   that has it.

frontbin's pairs: frontbin's .text is the main image's resident menu .text linked a second
time. Each frontbin .text function (config/<version>/inventory.tsv) whose identity and size are one
main .text function's is paired with it; identical code that occurs several times is paired
copy by copy in address order, and every pair must keep both programs' order (the anchors are
the unique pairs). The report counts a pair once (tools/progress.py).

The catalogue and the pairs hold names, addresses, sizes and fingerprints, never bytes.
"""
import bisect
import collections
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import inventory as inv  # noqa: E402
import levels  # noqa: E402



def mask(w):
    """rac1-decomp's mask(): every link-dependent field and every immediate, to find a function's
    copies in another program's code."""
    op, rs = w >> 26, (w >> 21) & 31
    if op in (2, 3):
        return w & 0xFC000000
    if op == 0x0F or rs == 28 and op >= 8:
        return w & 0xFFFF0000
    if (op in inv.MEM or op in (0x09, 0x0D, 0x19)) and rs != 29:
        return w & 0xFFFF0000
    return w


def core_functions(program, section):
    """[(address, bytes, kind)] of a core program's code section, as config/<version>/inventory.tsv cuts it
    (kind: function or remnant)."""
    s = inv.program_sections(program, levels.program_path(program), [section])[0]
    data = struct.pack("<%dI" % len(s.w), *s.w)
    return [(a, data[a - s.base:a - s.base + n], k) for sec, a, n, k in inv.read_inventory()[program]
            if sec == section]


def key(body, address):
    return inv.fingerprint(body, address), len(body)


def pair_in_order(a_items, b_items):
    """Pairs (a, b) of equal keys: unique keys first (the anchors, in the same order in both
    programs), then repeated keys: between two neighbouring anchors, the copies of a key are
    paired in address order when both programs have as many there."""
    ka, kb = collections.defaultdict(list), collections.defaultdict(list)
    for addr, k in a_items:
        ka[k].append(addr)
    for addr, k in b_items:
        kb[k].append(addr)
    anchors = sorted((v[0], kb[k][0]) for k, v in ka.items() if len(v) == 1 and len(kb.get(k, ())) == 1)
    good = set(lis(anchors))
    pairs = dict(good)
    sa = sorted(good)
    sb = sorted(b for _, b in sa)
    for k, v in ka.items():
        w = kb.get(k, [])
        if len(v) == 1 and len(w) == 1 or not w:
            continue
        # the gap between anchors each copy is in, in both programs
        ga, gb = collections.defaultdict(list), collections.defaultdict(list)
        for a in sorted(v):
            ga[bisect.bisect_left(sa, (a, -1))].append(a)
        for b in sorted(w):
            gb[bisect.bisect_left(sb, b)].append(b)
        for gap, aa in ga.items():
            bb = gb.get(gap, [])
            if len(aa) == len(bb):
                pairs.update(zip(aa, bb))
    return pairs


def lis(pairs):
    """The longest subsequence of PAIRS (sorted by a) increasing in b."""
    import bisect as bs
    tails, idx, prev = [], [], [None] * len(pairs)
    for i, (_, b) in enumerate(pairs):
        j = bs.bisect_left(tails, b)
        if j == len(tails):
            tails.append(b)
            idx.append(i)
        else:
            tails[j] = b
            idx[j] = i
        prev[i] = idx[j - 1] if j else None
    out, i = [], idx[-1] if idx else None
    while i is not None:
        out.append(pairs[i])
        i = prev[i]
    return out[::-1]


def frontend_pairs(fb, be):
    pairs = pair_in_order([(a, key(b, a)) for a, b, _ in fb], [(a, key(b, a)) for a, b, _ in be])
    lines = ["# frontbin .text function\tthe main image's .text function with its code (tools/level_catalogue.py)"]
    for a, b in sorted(pairs.items(), key=lambda p: p[1]):
        lines.append("func_FB_%08X\tfunc_%08X" % (b, a))
    open(levels.cfg("frontend_pairs.tsv"), "w", newline="\n").write("\n".join(lines) + "\n")
    return pairs


def padded_copies(sec, data, entries, extra, proven, resident):
    """Recover a pointed-to resident copy following padding at a previous match's end.

    The first masked hit can be a different function with different constants.
    Short functions are not searched for at all. Require a unique full identity
    and keep any intervening linker remnant for the ordinary splitter to classify.
    """
    candidates = [(a, n) for a, n, kind in entries
                  if kind == "function" and a % 8 and a in extra and a not in proven
                  and sec.w[(a - sec.base) // 4] in (0, inv.FILL)]
    if not candidates:
        return entries
    pointers = {x for words in sec.others for x in words
                if sec.base <= x < sec.base + len(data)}
    possible = collections.defaultdict(list)
    for a, n in candidates:
        if a in pointers:
            continue
        for start in range(a + 4, a + n, 8):
            if start not in pointers:
                continue
            k = key(data[start - sec.base:a + n - sec.base], start)
            if k in resident:
                possible[k].append((a, start))
            break
    if not possible:
        return entries
    # Never choose between duplicate occurrences, or split off a called entry.
    used = {key(data[a - sec.base:a - sec.base + n], a) for a, n, _ in entries}
    targets = {inv.branch_target(w, sec.base + 4 * i) for i, w in enumerate(sec.code)}
    cuts = set()
    for k, locations in possible.items():
        if k not in used and len(locations) == 1:
            a, start = locations[0]
            if a not in targets:
                cuts.update((a + 4, start))
    return sec.entries(extra | cuts, proven=proven) if cuts else entries


def skipped_call_targets(sec, entries):
    """Targets reached only by apparent calls in words skipped by a forward b.

    Stop at any possible entry into the skipped words. A real call or branch
    to the same target anywhere else takes precedence. The DNAS library's blocks are read
    decrypted (tools/inventory.py).
    """
    lo, hi = sec.base, sec.base + 4 * len(sec.code)
    starts = {a for a, _, _ in entries} | sec.vtable
    starts.update(x for words in sec.others for x in words if lo <= x < hi)
    starts.update(x for x in sec.code if lo <= x < hi)
    targets = {lo + 4 * i: t for i, w in enumerate(sec.code)
               if (t := inv.branch_target(w, lo + 4 * i)) is not None}
    starts.update(targets.values())
    skipped, live = set(), set()
    after_slot = until = lo
    for i, w in enumerate(sec.code):
        pc = lo + 4 * i
        if pc in starts:
            until = pc
        if pc not in targets:
            continue
        if after_slot <= pc < until and w >> 26 == 3:
            skipped.add(targets[pc])
        else:
            live.add(targets[pc])
        if (pc >= until and w >> 16 == 0x1000 and pc + 8 < targets[pc] < hi
                and (not i or not inv.has_delay_slot(sec.code[i - 1])) and pc + 4 not in starts):
            after_slot, until = pc + 8, targets[pc]
    return skipped - live


def framed_copies(sec, data, entries, extra, proven, framed):
    """Keep a verified resident stack frame together across a spurious call target.

    Some data in .text decodes as calls into the middle of a known function.
    Never supersede a proven level extent, dispatch entry or data pointer.
    """
    result = []
    skipped = None
    i = 0
    while i < len(entries):
        start, size, kind = entries[i]
        i += 1
        end = start + size
        if kind == "function" and start in extra and start not in proven and start % 8 == 0:
            j = i
            while end not in extra and j < len(entries):
                a, n, part = entries[j]
                if (a != end or part != "function" or a in proven or a in sec.vtable
                        or a == sec.entry or any(a in words for words in sec.others)):
                    break
                # An aligned cut needs independent evidence unless it is
                # the stack restore in the return's delay slot.
                if a % 8 == 0 and not (n == 4 and sec.w[(a - sec.base) // 4 - 1] == inv.JR_RA):
                    if skipped is None:
                        skipped = skipped_call_targets(sec, entries)
                    if a not in skipped:
                        break
                end += n
                j += 1
            if j > i and end in extra and key(data[start - sec.base:end - sec.base], start) in framed:
                size = end - start
                i = j
        result.append((start, size, kind))
    return result


def callback_copies(sec, data, entries, extra, proven):
    """Split a pointed leaf from a linker remnant using a second copy in this level.

    Both addresses must occur in data. Compare the entire body without masking,
    excluding trivial two-word returns. Keep the original cut unless inventory
    independently classifies the prefix as a remnant and agrees on both ends.
    """
    pointers = {x for words in sec.others for x in words
                if sec.base <= x < sec.base + len(data) and x % 8 == 0}
    leaves = set()
    for a, n, kind in entries:
        if kind != "function" or a not in pointers or n < 12:
            continue
        i = (a - sec.base) // 4
        body = sec.w[i:i + n // 4]
        if (body[-2] == inv.JR_RA and not inv.has_delay_slot(body[-1])
                and not any(inv.has_delay_slot(x) for x in body[:-2])):
            leaves.add(data[a - sec.base:a - sec.base + n])
    cuts = {}
    for a, n, kind in entries:
        if (kind != "function" or a % 8 or a in proven or a in pointers
                or a in sec.vtable or a == sec.entry):
            continue
        for start in range(a + 8, a + n - 11, 8):
            if start not in pointers:
                continue
            i = start - sec.base
            if sec.w[i // 4 - 1] in (0, inv.FILL) and data[i:a + n - sec.base] in leaves:
                cuts[a] = start
            break
    if not cuts:
        return entries
    split = {a: (n, kind) for a, n, kind in sec.entries(set(extra) | set(cuts.values()), proven=proven)}
    result = []
    for a, n, kind in entries:
        start = cuts.get(a)
        if start is not None and a in split and split[a][1] == "remnant":
            size = a + n - start
            end = a + split[a][0]
            padding = sec.w[(end - sec.base) // 4:(start - sec.base) // 4]
            if (end < start and all(x in (0, inv.FILL) for x in padding)
                    and split.get(start) == (size, "function")):
                result.extend([(a, *split[a]), (start, size, "function")])
                continue
        result.append((a, n, kind))
    return result


def whole_finds(spans):
    """The starts and ends of SPANS, {(start, end)} of the found functions, without those that lie inside a
    longer one: with its immediates masked, a short function's code can look like the end of another."""
    out, last = set(), 0
    for a, b in sorted(spans, key=lambda s: (s[0], -s[1])):
        if b > last:
            out |= {a, b}
            last = b
    return out


def level_places(number, fb_masked, resident=(), framed=()):
    """[(address, bytes, remnant)] of one level's functions."""
    sec = inv.program_sections(levels.dirname(number), levels.elf_path(number), [".text"])[0]
    base, w = sec.base, sec.w
    # frontbin's functions found in the level: their starts and ends become boundaries
    m = struct.pack("<%dI" % len(w), *map(mask, w))
    spans = set()
    for size, fm in fb_masked:
        i = m.find(fm)
        while i >= 0 and i % 4:
            i = m.find(fm, i + 1)
        if i >= 0:
            spans.add((base + i, base + i + size))
    extra = whole_finds(spans)
    proven = inv.proven_extents("level_%02d" % number).get(".text", {})
    entries = sec.entries(extra, proven=proven)
    data = struct.pack("<%dI" % len(w), *w)
    if resident:
        entries = padded_copies(sec, data, entries, extra, proven, resident)
    if framed:
        entries = framed_copies(sec, data, entries, extra, proven, framed)
    if resident:
        entries = callback_copies(sec, data, entries, extra, proven)
    return [(a, data[a - base:a - base + n], k == "remnant") for a, n, k in entries]


def one_a_level(places):
    return len({level for level, _ in places}) == len(places)


def copies_of(places, before):
    """[(name on disk or None, places)]: the PLACES (level, address) of one piece of code divided
    into functions, each with at most one place a level. BEFORE: [(name, places)] of the
    functions the catalogue on disk has for this code; they keep the places that are still there.
    If there is one, and no level has two copies, the new places are its own too. Other new
    places are paired by address: the k-th in each level is one function."""
    left = set(places)
    out = []
    for name, old in before:
        kept = sorted(left.intersection(old))
        if kept:
            left.difference_update(kept)
            out.append((name, kept))
    if len(out) == 1 and one_a_level(places):
        return [(out[0][0], sorted(places))]
    per = collections.defaultdict(list)
    for level, address in sorted(left):
        per[level].append(address)
    for c in range(max(map(len, per.values()), default=0)):
        out.append((None, [(level, v[c]) for level, v in sorted(per.items()) if len(v) > c]))
    return out


def still_named(name, places, main_copies, frontbin_copies):
    """Whether the function NAME names still has this code: one of its level PLACES, or the
    function of the main image or frontbin at that address."""
    address = int(name[-8:], 16)
    if name.startswith("func_L"):
        return (int(name[6:8]), address) in places
    return address in (frontbin_copies if name.startswith("func_FB_") else main_copies)


def main(argv=()):
    levels.cli_version()
    mt = core_functions("main", ".text")
    fb = core_functions("frontbin", ".text")
    pairs = frontend_pairs(mt, fb)
    print("frontbin: %d of its %d .text functions paired with the main image's %d (%d bytes)"
          % (len(pairs), len(fb), len(mt), sum(len(b) for a, b, _ in mt if a in pairs)))
    mt_key = collections.defaultdict(list)
    resident = set()
    framed = set()
    proven = inv.proven_extents("main").get(".text", {}) if levels.V == "pal" else {}
    for a, b, k in mt:
        identity = key(b, a)
        mt_key[identity].append(a)
        if levels.V == "pal" and k == "function":
            resident.add(identity)
            if len(b) >= 32 and proven.get(a) == a + len(b):
                w = inv.words(b)
                if (inv.is_frame_opener(w[0]) and w[-2] == inv.JR_RA
                        and w[-1] == 0x27BD0000 | (-w[0] & 0xFFFF)
                        and inv.JR_RA not in w[:-2]):
                    framed.add(identity)
    resident = {k for k in resident if len(mt_key[k]) == 1}
    framed &= resident
    fb_key = collections.defaultdict(list)
    paired_fb = set(pairs.values())
    for a, b, k in fb:
        if a not in paired_fb:
            fb_key[key(b, a)].append(a)
    mt_masked = [(len(b), struct.pack("<%dI" % (len(b) // 4), *map(mask, inv.words(b))))
                 for a, b, k in mt if len(b) >= 32 and k != "remnant"]
    found = {}
    for number in inv.distinct_levels():
        for a, body, remnant in level_places(number, mt_masked, resident, framed):
            e = found.setdefault(key(body, a), {"size": len(body), "remnant": remnant, "places": []})
            e["places"].append((number, a))
        print("level %02d: %d distinct so far" % (number, len(found)), flush=True)
    path = levels.cfg("functions.tsv")
    before = collections.defaultdict(list)
    for name, kind, size, fp, _, places in read_catalogue(path) if os.path.exists(path) else ():
        before[fp, size].append((name, places))
    rows = []
    for k, e in found.items():
        for old, places in copies_of(e["places"], before[k]):
            if old and still_named(old, places, mt_key.get(k, ()), fb_key.get(k, ())):
                name = old
            elif places == sorted(e["places"]) and len(mt_key.get(k, ())) == 1 and one_a_level(places):
                name = "func_%08X" % mt_key[k][0]
            elif places == sorted(e["places"]) and len(fb_key.get(k, ())) == 1 and one_a_level(places):
                name = "func_FB_%08X" % fb_key[k][0]
            else:
                name = "func_L%02d_%08X" % places[0]
            kind = ("frontbin" if name.startswith("func_FB_") else "main" if not name.startswith("func_L")
                    else "level" if len(places) == 1 else "shared")
            rows.append((name, kind, e["size"], k[0], e["remnant"], places))
    rows.sort(key=lambda r: r[5][0])
    lines = ["# name\tkind\tsize\tfingerprint\tremnant\tlevels\tplaces (level:address) -- tools/level_catalogue.py"]
    for name, kind, size, fp, remnant, places in rows:
        lines.append("%s\t%s\t%d\t%s\t%d\t%d\t%s" % (name, kind, size, fp, int(remnant), len({p[0] for p in places}),
                                                     ",".join("%02d:%08X" % p for p in places)))
    open(levels.cfg("functions.tsv"), "w", newline="\n").write("\n".join(lines) + "\n")
    count = collections.Counter(r[1] for r in rows)
    size = collections.Counter()
    for r in rows:
        size[r[1]] += r[2]
    print("%d placements, %d distinct functions: %s" % (
        sum(len(r[5]) for r in rows), len(rows),
        ", ".join("%d %s (%d bytes)" % (count[k], k, size[k]) for k in ("main", "frontbin", "shared", "level"))))


def read_catalogue(path=None):
    """[(name, kind, size, fingerprint, remnant, [(level, address)])]"""
    out = []
    with open(path or levels.cfg("functions.tsv"), encoding="utf-8") as stream:
        for line in stream:
            if line.startswith("#"):
                continue
            name, kind, size, fp, rem, _, places = line.rstrip("\n").split("\t")
            out.append((name, kind, int(size), fp, rem == "1",
                        [(int(p[:2]), int(p[3:], 16)) for p in places.split(",")]))
    return out


def read_pairs(path=None):
    """{frontbin function name: main .text function name}"""
    out = {}
    path = path or levels.cfg("frontend_pairs.tsv")
    if os.path.exists(path):
        for line in open(path):
            if not line.startswith("#") and line.strip():
                b, f = line.split()
                out[b] = f
    return out


if __name__ == "__main__":
    main(sys.argv[1:])
