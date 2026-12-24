#!/usr/bin/env python3
"""match_map.py: where each function of src/ is on one disc, and whether its C matches there.

    python3 tools/match_map.py [--version us|pal] --write   # config/<version>/map.tsv from a build (needs the dumps)
    python3 tools/match_map.py [--version us|pal] --update-native SOURCE...  # checked native rows; retain the baseline
    python3 tools/match_map.py [--version us|pal] --check   # every src/ function and near miss has a row (CI)

The C in src/ is named by US addresses (func_XXXXXXXX, func_LNN_XXXXXXXX: the US executable's
and the US overlays' addresses, config/functions.tsv, config/overlay_functions.tsv) and checked
function by function by tools/audit_matches.py, which stays as it is. For each version's report
every source function is looked up in that disc's programs (tools/levels.py dump):

  - its compiled code (build/obj/, build/libgcc/, build/libm/: tools/build.sh,
    build_libgcc.sh, build_libm.sh, the file's own flags) is searched for in the section that
    holds its kind of code (core.text for core, libgcc and libm; net.text; the loader's .text for
    src/loader/ and the loader's own copy of libgcc, config/loader_libgcc.tsv; the resident menu
    .text, then frontbin's; for a level function the level programs, its own level's first),
    comparing words with only the fields its object relocates masked (retail.fields(), as
    tools/audit_matches.py does: constants and offsets must be equal);
  - where it is found it is `match`, with the place(s) (program, section, address, size) and the
    catalogue name of the function there (config/<version>/inventory.tsv for the main image and
    frontbin, functions.tsv for the levels). Which find: on the US disc the one at the address
    its name gives first; then one where the inventory starts a function of its size, then
    where it starts one, then a single find inside one (the inventory then takes the C's start
    and end as proven). When identical code is in several places of one section, the one
    nearest the address the unique finds around it predict is kept;
  - a US catalogue name the old lists do not have (phase 2's C: src/core/, src/net/,
    src/game/ ADDR.c, src/frontbin/FB_ADDR.c, src/overlays/.../LNN_ADDR.c) is, on the US disc,
    compared at its catalogue place (`match` or `nomatch`; an entry that ends in the wrong
    place takes the C's end as proven, recut()); on PAL it is looked up by its code like the
    rest, in the section its US place says;
  - where it is not found it is `differs`: the C builds to the other version's bytes only (on
    PAL: a 50 Hz constant against 60 Hz, a field moved, the code changed). Its C stays in src/.
  - C in src/pal/ is written against PAL under its PAL catalogue name (tools/check_func.py
    --version pal): on PAL it is `match` when it builds to the bytes of that function, else
    `nomatch`; on the US disc it is `other` (not a US function);
  - a near miss (nonmatching/**/func_*.c) is `near`: the function whose code is the US function's
    (its US retail bytes, tools/retail.py normalise(), same size), with the near miss's closeness
    (its verdict, rac1-decomp's closeness()) as its fuzzy match; `none` when no function has it.

config/<version>/map.tsv (committed: names, addresses, sizes; no bytes): source name, source
file, status, catalogue names, places (program:section:address:size), closeness (percent; 100
for a match). tools/progress.py counts from it without the disc, and tools/inventory.py takes a
matched place's start and end as proven.
"""
import argparse
import bisect
import collections
import glob
import os
import re
import stat
import struct
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import elf_layout
from layout import pal_catalogue_name
NAME = re.compile(r"^func_(?:(L\d\d)_|FB_)?([0-9A-F]{8})$")
HEAD = """# Each function of src/ (and each near miss in nonmatching/) on the %s disc (tools/match_map.py --write):
# source name (US names; PAL names in src/pal/), source file, status (match: its C builds to this disc's bytes;
# differs: to the other version's only; nomatch: src/pal/ C that does not build to its PAL function; other:
# src/pal/ C on the US disc; near: a near miss of a function here; none: a near miss of no function here),
# catalogue names, places (program:section:address:size), closeness (percent).
"""


def read_map(path=None):
    """[{name, file, status, names: [catalogue names], places: [(program, section, address, size)], closeness}]"""
    import levels
    path = path or levels.cfg("map.tsv")
    out = []
    if not os.path.exists(path):
        return out
    with open(path, encoding="utf-8") as source:
        for line in source:
            if line.startswith("#") or not line.strip():
                continue
            n, f, st, pal, places, close = line.rstrip("\n").split("\t")
            out.append({"name": n, "file": f, "status": st, "names": [] if pal == "-" else pal.split(","),
                        "places": parse_places(places), "closeness": float(close)})
    return out


def parse_places(text):
    """[(program, section, address, size)] of a map row's places column ("-": none)."""
    out = []
    for p in text.split(",") if text != "-" else []:
        prog, sec, a, sz = p.split(":")
        out.append((prog, sec, int(a, 16), int(sz)))
    return out


def format_place(place):
    return "%s:%s:%08X:%d" % tuple(place)


class Extents:
    """The extents C proves on the selected disc: [start, end) spans per (program, section)."""

    def __init__(self, places):
        spans = collections.defaultdict(set)
        for prog, sec, a, n in places:
            spans[(prog, sec)].add((a, a + n))
        self.spans = {key: sorted(v) for key, v in spans.items()}
        self.starts = {key: [s for s, _ in v] for key, v in self.spans.items()}
        self.reach = {}          # the furthest end of the spans up to each one
        for key, v in self.spans.items():
            furthest, reach = 0, []
            for _, e in v:
                furthest = max(furthest, e)
                reach.append(furthest)
            self.reach[key] = reach

    def overlaps(self, key, address, size, same=False):
        """Whether [address, address + SIZE) shares bytes with a proven extent that it is not
        (SAME: or that it is)."""
        spans = self.spans.get(key, ())
        j = bisect.bisect_left(self.starts.get(key, ()), address + size) - 1
        while j >= 0 and self.reach[key][j] > address:
            if spans[j][1] > address and (same or spans[j] != (address, address + size)):
                return True
            j -= 1
        return False


# --- what src/ and nonmatching/ define (no build needed) -------------------------------

def source_definitions():
    """Read C definitions and validate the PAL-specific symbol names."""
    import gen_progress_report as g
    definitions = g.source_functions()
    pal = {}
    for path, names in definitions.items():
        for name in names:
            catalogue = pal_catalogue_name(name)
            if path.startswith("src/pal/"):
                if pal.setdefault(catalogue, name) != name:
                    raise ValueError("multiple PAL definitions for catalogue function: %s" % catalogue)
            elif catalogue != name:
                raise ValueError("PAL-specific symbol outside src/pal/: %s" % name)
    return definitions


def source_functions():
    """Map each C symbol to its source file, using catalogue names for libgcc and libm."""
    out = {}
    for path, names in source_definitions().items():
        src = path.split(":")[0]
        for n in names:
            out.setdefault(n, src)
    return out


def near_misses():
    """{US name: file} of nonmatching/."""
    return {os.path.basename(p)[:-2]: os.path.relpath(p, ROOT).replace(os.sep, "/")
            for p in sorted(glob.glob(os.path.join(ROOT, "nonmatching", "*", "func_*.c")))}


# --- the build ----------------------------------------------------------------------

def object_of(src):
    return os.path.join(ROOT, "build", "obj", src[len("src/"):].replace("/", "_")[:-2] + ".o")


def compiled(paths=None):
    """{US name: (code, {offset: mask})} of every compiled function (tools/audit_matches.py's
    names: libgcc and libm symbols through config/libgcc.tsv, config/libm.tsv)."""
    import retail
    from elftools.elf.elffile import ELFFile
    sizes = {}
    with open(os.path.join(ROOT, "config", "functions.tsv")) as source:
        for l in source:
            if l.strip() and not l.startswith("#"):
                n, a, s, _ = l.rstrip("\n").split("\t")
                sizes[int(a, 16)] = n
    alias = {}
    import gen_progress_report as g
    twins = {(obj, sym): name for obj, sym, name in g.loader_libgcc_functions()}
    for tsv in ("libgcc.tsv", "libm.tsv"):
        p = os.path.join(ROOT, "config", tsv)
        if os.path.exists(p):
            with open(p) as source:
                for l in source:
                    if l.strip() and not l.startswith("#"):
                        obj, sym, a, _ = l.rstrip("\n").split("\t")
                        alias[(obj[:-2] if obj.endswith(".o") else obj, sym)] = sizes[int(a, 16)]
    out = {}
    if paths is None:
        paths = sorted(glob.glob(os.path.join(ROOT, "build", "obj", "*.o")) + glob.glob(os.path.join(ROOT, "build", "libgcc", "*.o"))
                       + glob.glob(os.path.join(ROOT, "build", "libm", "*.o")))
    for path in paths:
        with open(path, "rb") as source:
            elf = ELFFile(source)
            for function in elf_layout.functions(elf):
                s = function.symbol
                key = (os.path.splitext(os.path.basename(path))[0], s.name)
                name, twin = alias.get(key), twins.get(key)
                if name is None and twin is None:
                    if not NAME.fullmatch(pal_catalogue_name(s.name)):
                        continue
                    name = s.name
                start, code = function.start, function.code
                masks = retail.reloc_masks(elf, function.section_index)
                m = {k - start: v for k, v in masks.items() if start <= k < start + len(code)}
                for n in (name, twin):     # libgcc: one object in the main image and the loader
                    if n is not None:
                        out[n] = (code, m)
    return out


# --- the PAL programs ---------------------------------------------------------------

class Disc:
    """The selected disc's code sections and the names of their functions."""

    def __init__(self):
        import inventory as inv
        import level_catalogue as lc
        import levels
        self.sections = {}       # (program, section) -> (base, bytes)
        for prog in ("main", "frontbin"):
            for name, (a, b) in levels.sections_of(levels.program_path(prog)).items():
                if name in ("core.text", "net.text", ".text") and not (prog == "frontbin" and name == "net.text"):
                    self.sections[(prog, name)] = (a, b)
        self.sections[("loader", ".text")] = levels.sections_of(levels.loader_path())[".text"]
        self.levels = inv.distinct_levels()
        for n in self.levels:
            a, b = levels.sections_of(levels.elf_path(n))[".text"]
            self.sections[("level_%02d" % n, ".text")] = (a, b)
        self.copy_of = {r["number"]: r["copy_of"] for r in levels.read_table()}
        self.names = {}          # (program, section, address) -> (name, size)
        pairs = {v: k for k, v in lc.read_pairs().items()}
        for prog, rows in inv.read_inventory().items():
            for sec, a, n, kind in rows:
                nm = inv.function_name(prog, a)
                self.names[(prog, sec, a)] = (nm, n)
        for name, kind, size, fp, rem, places in lc.read_catalogue():
            for lv, a in places:
                self.names[("level_%02d" % lv, ".text", a)] = (name, size)
        self.pairs = pairs

    def find(self, key, code, masks):
        """Addresses in section KEY where CODE equals the bytes with MASKS' fields masked."""
        import retail
        base, data = self.sections[key]
        n = len(code)
        if n < 4:
            return []
        want = retail.fields(code, masks, 0)
        # an anchor: the longest run of unmasked words (at most 4)
        best, run = (0, 0), 0
        for i in range(n // 4):
            if masks.get(4 * i, 0):
                run = 0
            else:
                run += 1
                if run > best[0]:
                    best = (run, i - run + 1)
        out = []
        if best[0] == 0:
            cands = [a for (p, s, a) in self.names if (p, s) == key]
            for a in cands:
                o = a - base
                if retail.fields(data[o:o + n], masks, 0) == want:
                    out.append(a)
            return out
        k = min(best[0], 4)
        first = best[1]
        needle = code[4 * first:4 * first + 4 * k]
        i = data.find(needle)
        while i >= 0:
            o = i - 4 * first
            if i % 4 == 0 and o >= 0 and o + n <= len(data) and retail.fields(data[o:o + n], masks, 0) == want:
                out.append(base + o)
            i = data.find(needle, i + 1)
        return out


def search_order(name, us_seg, disc):
    """[(program, section)] to look in for a US function, best first, in groups: the first
    group with a find wins."""
    m = NAME.match(name)
    if us_seg == "loader":
        return [[("loader", ".text")]]
    if us_seg == "frontbin":
        return [[("frontbin", ".text")], [("main", ".text")],
                [("level_%02d" % n, ".text") for n in disc.levels]]
    if us_seg == "overlay" and not (m and m.group(1)):
        return [[("level_%02d" % n, ".text") for n in disc.levels], [("main", ".text")]]
    if us_seg in ("core_text", "libgcc", "libm"):
        return [[("main", "core.text")]]
    if us_seg == "net_text":
        return [[("main", "net.text")]]
    if us_seg == "text":
        return [[("main", ".text")], [("frontbin", ".text")],
                [("level_%02d" % n, ".text") for n in disc.levels]]
    lv = int(m.group(1)[1:])
    own = disc.copy_of.get(lv, lv)
    return [[("level_%02d" % own, ".text")], [("level_%02d" % n, ".text") for n in disc.levels if n != own],
            [("main", ".text")]]


SEGMENT_OF = {("main", "core.text"): "core_text", ("main", "net.text"): "net_text",
              ("main", ".text"): "text", ("frontbin", ".text"): "frontbin",
              ("loader", ".text"): "loader"}


def us_info(names=()):
    """{US name: (segment, address)}: the old US lists' (config/functions.tsv,
    config/overlay_functions.tsv), then every US catalogue name they do not have (new_us_names()),
    then any of `names` (US C) that neither has, from the name itself (name_info())."""
    import gen_progress_report as g
    out = {}
    for n, f in g.load_functions().items():
        seg = f["seg"]
        out[n] = ("overlay" if seg.startswith("ovl_") else seg, f["addr"])
    catalogue = us_catalogue()
    for n, (prog, sec, a, size, kind) in catalogue.items():
        if n not in out:
            out[n] = (SEGMENT_OF.get((prog, sec), "overlay"), a)
    for n in names:
        if n not in out:
            got = name_info(n, catalogue)
            if got:
                out[n] = got
    return out


def name_info(name, catalogue):
    """(segment, US address) a US name gives by itself, or None. A recut can count C under
    another catalogue name (the level 00 copy of a menu function, or a shared function a lower
    level turns out to have too), so neither list has the name any more; it still says where
    the function is on the US disc. A main image or loader name takes the section whose catalogue
    functions span its address."""
    m = NAME.match(name)
    if not m:
        return None
    a = int(m.group(2), 16)
    if m.group(1):
        return ("overlay", a)
    if name.startswith("func_FB_"):
        return ("frontbin", a)
    spans = {}
    for prog, sec, start, size, kind in catalogue.values():
        if prog in ("main", "loader"):
            lo, hi = spans.get((prog, sec), (start, start + size))
            spans[prog, sec] = (min(lo, start), max(hi, start + size))
    for key, (lo, hi) in spans.items():
        if lo <= a < hi:
            return (SEGMENT_OF[key], a)
    return None


_US = {}


def us_catalogue():
    """{name: (program, section, address, size, kind)} of the US disc's catalogue
    (tools/check_func.py places(), config/us/), whatever version is selected."""
    if "places" not in _US:
        import check_func
        import levels
        was = levels.V
        levels.select("us")
        try:
            _US["places"] = check_func.places()
        finally:
            levels.select(was)
    return _US["places"]


def us_bytes(name):
    """The US disc's bytes of a US catalogue function (its dump, baserom/us/), or None."""
    import check_func
    import levels
    p = us_catalogue().get(name)
    if p is None:
        return None
    was = levels.V
    levels.select("us")
    try:
        return check_func.disc_bytes(p[:4])
    finally:
        levels.select(was)


def new_us_names():
    """The US catalogue names the old US lists do not have: functions phase 2 decompiles
    under their catalogue name (src/core/, src/net/, src/game/ ADDR.c, src/frontbin/FB_ADDR.c,
    src/overlays/.../LNN_ADDR.c). On the US disc they are compared at their catalogue place."""
    import gen_progress_report as g
    old = set(g.load_functions())
    return {n for n in us_catalogue() if n not in old}


def resolve(hits_by_name, info):
    """Keep one place per section for each function: the nearest to the address the unique
    finds around it predict (US address plus their US->PAL offset)."""
    unique = collections.defaultdict(list)
    for name, (key, hits) in hits_by_name.items():
        if len(hits) == 1:
            unique[key].append((info[name][1], hits[0]))
    for k in unique:
        unique[k].sort()
    out = {}
    for name, (key, hits) in hits_by_name.items():
        if len(hits) <= 1:
            out[name] = (key, hits)
            continue
        us = info[name][1]
        u = unique.get(key, [])
        if u:
            i = bisect.bisect_left(u, (us, -1))
            near = [u[j] for j in (i - 1, i) if 0 <= j < len(u)]
            ua, pa = min(near, key=lambda x: abs(x[0] - us))
            pred = us + (pa - ua)
        else:
            pred = us
        out[name] = (key, [min(hits, key=lambda h: abs(h - pred))])
    return out


def protect_catalogue_hits(hits, built, disc):
    """Keep a resolved PAL find inside an inventory entry only if no C proves that entry.

    A US function can match an early return in another US function shared with PAL.
    The latter proves its whole extent just as it did before moving out of src/pal/.
    """
    proven = Extents((*key, a, len(built[name][0]))
                     for name, (key, addresses) in hits.items() for a in addresses
                     if disc.names.get((*key, a), (None, None))[1] == len(built[name][0]))
    return {name: (key, addresses) for name, (key, addresses) in hits.items()
            if not any(proven.overlaps(key, a, len(built[name][0])) for a in addresses)}


def near_places(near, info, disc):
    """{US name: (key, address, closeness)} for the near misses whose US function's code is a PAL
    function's (retail.normalise() equal, same size)."""
    import layout
    import retail
    idx = collections.defaultdict(list)
    for (prog, sec, a), (nm, size) in disc.names.items():
        if (prog, sec) not in disc.sections:
            continue
        base, data = disc.sections[(prog, sec)]
        idx[(retail.normalise(data[a - base:a - base + size]), size)].append(((prog, sec), a))
    out = {}
    for name, path in near.items():
        b = us_bytes(name)               # the catalogue's cut first: the old lists cut some in two
        if b is None:
            try:
                b = layout.retail_bytes(name)
            except SystemExit:
                pass
        if b is None:
            out[name] = None              # no US function of that name: nothing to carry over
            continue
        size = len(b)
        while size >= 4 and b[size - 4:size] == bytes(4) and not (size >= 8 and _jump(b[size - 8:size - 4])):
            size -= 4
        b = b[:size]
        cands = idx.get((retail.normalise(b), len(b)), [])
        if not cands:
            out[name] = None
            continue
        seg = info.get(name, ("overlay", 0))[0]
        order = [k for grp in search_order(name, seg, disc) for k in grp]
        cands.sort(key=lambda c: (order.index(c[0]) if c[0] in order else 99, abs(c[1] - info.get(name, ("", 0))[1])))
        out[name] = (cands[0][0], cands[0][1], closeness(os.path.join(ROOT, path)))
    return out


def _jump(w):
    x = struct.unpack("<I", w)[0]
    return (x & 0xFC1FFFFF) == 8 or x >> 26 == 2 or x >> 16 == 0x1000


def closeness(path):
    """rac1-decomp's closeness of a near miss: the share of bytes that match, from its verdict."""
    first = open(path, errors="replace").readline()
    m = re.search(r"BYTES (\d+)/(\d+)", first)
    return round(100.0 * (1 - int(m.group(1)) / int(m.group(2))), 2) if m else 0.0


def native_shared_places():
    """All catalogue places of each shared overlay function on the selected disc."""
    import level_catalogue
    return {
        name: [("level_%02d" % level, ".text", address, size) for level, address in places]
        for name, kind, size, _, _, places in level_catalogue.read_catalogue()
        if kind == "shared"
    }


def recorded_shared_places(rows, shared):
    """US shared extents recorded separately from the old lists' single address.

    Keep only catalogue copies. The native comparison must still prove each copy
    against this build and the current disc before it goes in the new map.
    """
    return {r["name"]: [p for p in shared[r["name"]] if p in r["places"]]
            for r in rows if r["status"] == "match" and len(r["places"]) > 1
            and r["name"] in shared and r["names"] == [r["name"]]}


def level_places():
    """{(level, address): (catalogue name, size)} of every level place in the selected disc's
    catalogue."""
    import level_catalogue
    return {(level, address): (name, size)
            for name, kind, size, _, _, places in level_catalogue.read_catalogue()
            for level, address in places}


def native_place(name, table, at=None):
    """(catalogue name, place) of the function C named NAME names on the selected disc: its own
    catalogue name's, else, for a level name the regenerated catalogue counts under another name
    (a shared function is named after the lowest-numbered level that has it), the function at the
    place the name gives (`at`: level_places()). The place is None when neither has it."""
    catalogue = pal_catalogue_name(name)
    if catalogue in table or at is None:
        return catalogue, table.get(catalogue)
    m = NAME.match(catalogue)
    if m and m.group(1):
        level, address = int(m.group(1)[1:]), int(m.group(2), 16)
        other = at.get((level, address))
        if other and other[0] in table:
            return other[0], ("level_%02d" % level, ".text", address, other[1], table[other[0]][4])
    return catalogue, None


def _transfers(x):
    """Whether instruction word X is a jump, a call or a branch."""
    op = x >> 26
    return (op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or (op == 0 and x & 0x3F in (8, 9))
            or (op in (16, 17, 18) and x >> 21 & 31 == 8))


def recut(code, disc):
    """Whether CODE, equal to the disc's bytes from an entry's start, proves that the entry DISC
    ends in the wrong place.

    Too long: the words left after CODE hold no jump, call or branch. A function cannot end
    without one, so they are what the linker left of a removed function (often only the stack
    restores of its returns, between zero words), and nothing falls into them: CODE ends in a
    return or a jump. Too short: a branch of CODE inside the entry goes to its end or past it."""
    words = struct.unpack("<%dI" % (len(code) // 4), code)
    if len(code) < len(disc):
        rest = struct.unpack("<%dI" % ((len(disc) - len(code)) // 4), disc[len(code):])
        return len(words) > 1 and _jump(code[-8:-4]) and not any(_transfers(x) for x in rest)
    end = len(disc) // 4
    return any(_transfers(x) and x >> 26 not in (0, 2, 3) and i < end <= i + 1 + (x & 0xFFFF) < len(words)
               for i, x in enumerate(words) if not x & 0x8000)


def native_row(name, source, built, table, shared=(), at=None):
    """Compare C named by this disc's catalogue, or inventory PAL C on US."""
    import levels
    if source.startswith("src/pal/") and levels.V == "us":
        return (name, source, "other", "-", "-", 0.0)
    import check_func
    import retail
    catalogue, place = native_place(name, table, at)
    if name not in built or place is None:
        return (name, source, "nomatch", "-", "-", 0.0)
    code, masks = built[name]
    disc = check_func.disc_bytes(place[:4])
    want = check_func.without_trailing_fill(disc, len(code))
    if len(code) != len(want) and len(disc) == place[3]:
        start = check_func.disc_bytes((*place[:3], len(code)))
        if (len(start) == len(code) and retail.fields(code, masks, 0) == retail.fields(start, masks, 0)
                and recut(code, disc)):
            want = start                    # the entry is cut wrong: the C proves its end
    ok = (len(disc) == place[3] and len(code) == len(want)
          and retail.fields(code, masks, 0) == retail.fields(want, masks, 0))
    places = [(*place[:3], len(code)) if ok else place[:4]]
    # A raw match without relocations proves the same extent in each matching copy.
    if ok and not masks and code == want:
        places.extend(copy for copy in shared if copy != place[:4]
                      and check_func.disc_bytes(copy) == code)
    return (name, source, "match" if ok else "nomatch", catalogue,
            ",".join("%s:%s:%08X:%d" % copy for copy in places), 100.0 if ok else 0.0)


FRONTBIN_TEXT = ("frontbin", ".text")


def frontbin_offsets(pairs):
    """Sorted [(menu address, frontbin address - menu address)] of frontbin's paired .text
    functions (frontend_pairs.tsv: frontbin name -> the main image's name)."""
    out = []
    for fb, menu in pairs.items():
        f, m = NAME.match(fb), NAME.match(menu)
        if f and m:
            out.append((int(m.group(2), 16), int(f.group(2), 16) - int(m.group(2), 16)))
    return sorted(out)


def frontbin_copy(offsets, address):
    """Where frontbin's copy of the menu .text at ADDRESS is, by the nearest pair (frontbin's
    .text is the menu .text linked a second time, shifted by region); None without pairs."""
    if not offsets:
        return None
    i = bisect.bisect_left(offsets, (address, -(1 << 40)))
    near = [offsets[j] for j in (i - 1, i) if 0 <= j < len(offsets)]
    return address + min(near, key=lambda pair: abs(pair[0] - address))[1]


def native_frontbin_twins(native, built, disc, claimed, offsets=()):
    """({name: (key, [frontbin addresses])}, {name: ("text", menu address)}) of the C of
    src/pal/ that matches in the menu .text: where frontbin has a copy of it that no other C
    proves or overlaps (for resolve(), like the US matches).
    With the pairs' offsets (frontbin_offsets()), only at the copy they predict: the same code
    elsewhere in frontbin (a short setter, say) is another function. The inventory need not
    start a function there: it takes its cuts from this map, so asking for one would let each
    --write add only the next function of a row. Without offsets, only where it starts one."""
    hits, info = {}, {}
    for name, row in native.items():
        places = parse_places(row[4]) if row[2] == "match" else []
        if not places or places[0][:2] != ("main", ".text"):
            continue
        code, masks = built[name]
        want = frontbin_copy(offsets, places[0][2])
        found = [a for a in disc.find(FRONTBIN_TEXT, code, masks)
                 if (a == want if want is not None else (*FRONTBIN_TEXT, a) in disc.names)
                 and not claimed.overlaps(FRONTBIN_TEXT, a, len(code), same=True)]
        if found:
            hits[name] = (FRONTBIN_TEXT, found)
            info[name] = ("text", places[0][2])
    return hits, info


def serialize_row(row):
    """The shared on-disk representation of a generated map row."""
    return ("%s\t%s\t%s\t%s\t%s\t%.2f\n" % row).encode("utf-8")


def write_payload(path, payload, expected=None):
    """Replace one complete map after validation; never publish a partial write."""
    directory = os.path.dirname(os.path.abspath(path))
    mode = stat.S_IMODE(os.stat(path).st_mode) if os.path.exists(path) else None
    fd, temporary = tempfile.mkstemp(prefix=os.path.basename(path) + ".", suffix=".tmp", dir=directory)
    try:
        with os.fdopen(fd, "wb") as destination:
            destination.write(payload)
        if mode is not None:
            os.chmod(temporary, mode)
        if expected is not None:
            with open(path, "rb") as source:
                if source.read() != expected:
                    raise ValueError("baseline map changed during validation: %s" % path)
        os.replace(temporary, path)
    finally:
        if os.path.exists(temporary):
            os.unlink(temporary)


def native_extents(native, built, disc, offsets, protect_twins):
    """Reserve PAL menu copies before a search can claim just their return path."""
    places = [place for row in native.values() if row[2] == "match" for place in parse_places(row[4])]
    claimed = Extents(places)
    twins, info = native_frontbin_twins(native, built, disc, claimed, offsets)
    if protect_twins and offsets:
        # A predicted, unique copy is as long as its native menu function even
        # when the previous Frontbin inventory split that function in two.
        places.extend((*key, hits[0], len(built[name][0]))
                      for name, (key, hits) in twins.items() if len(hits) == 1)
    return claimed, Extents(places) if protect_twins else Extents(()), twins, info


def write():
    import check_func
    import levels
    pal = Disc()
    src = source_functions()
    info = us_info(n for n, f in src.items() if not f.startswith("src/pal/"))
    built = compiled()
    new = new_us_names()
    table = check_func.places()
    shared = native_shared_places()
    if levels.V == "us":
        shared = recorded_shared_places(read_map(), shared)
        new.update(shared)
    # the C this disc's catalogue names is compared at its catalogue place first: a match proves
    # its function's extent, so on PAL, where US C is searched for rather than named by its
    # address, the code of other C found inside it (the same tail after PAL's own first
    # instructions, say) is not another function there
    at = level_places()
    native = {name: native_row(name, f, built, table, shared.get(native_place(name, table, at)[0], ()), at)
              for name, f in src.items() if f.startswith("src/pal/") or (levels.V == "us" and name in new)}
    import level_catalogue
    offsets = frontbin_offsets(level_catalogue.read_pairs())
    claimed, searched, twins, twin_info = native_extents(native, built, pal, offsets, protect_twins=levels.V == "pal")
    hits = {}
    for name, f in src.items():
        if name not in built or name in native:
            continue
        code, masks = built[name]
        seg, us_addr = info.get(name, ("overlay", 0))
        own = [lambda k, a: a == us_addr] if levels.V == "us" else []
        for grp in search_order(name, seg, pal):
            found = [(k, a) for k in grp for a in pal.find(k, code, masks)
                     if not searched.overlaps(k, a, len(code))]
            # (on the US disc where its name says,) where the inventory starts a function of
            # that size, else where it starts one, else (the cut is wrong) a single find inside one
            for rule in own + [lambda k, a: pal.names.get((k[0], k[1], a), (0, -1))[1] == len(code),
                               lambda k, a: (k[0], k[1], a) in pal.names]:
                best = [h for h in found if rule(*h)]
                if best:
                    found = best
                    break
            else:
                found = found if len(found) == 1 else []
            if found:
                # one section: the first that has it (the level's own program first)
                k0 = found[0][0]
                hits[name] = (k0, [a for k, a in found if k == k0])
                break
    hits = resolve(hits, info)
    if levels.V == "pal":
        hits = protect_catalogue_hits(hits, built, pal)
    # the menu .text's matches in frontbin's copy of it too (its second link): the inventory
    # takes their extents there as well, so the pairs stay pairs
    fb_hits, fb_info = {}, {}
    for name, (key, addrs) in hits.items():
        if key == ("main", ".text") and addrs:
            code, masks = built[name]
            found = [a for a in pal.find(FRONTBIN_TEXT, code, masks)
                     if not claimed.overlaps(FRONTBIN_TEXT, a, len(code), same=True)]
            if found:
                fb_hits[name] = (FRONTBIN_TEXT, found)
                fb_info[name] = ("text", addrs[0])
    # and the C of src/pal/ that matches there, so frontbin's copy keeps its proven extent too
    fb_hits.update(twins)
    fb_info.update(twin_info)
    fb_hits = resolve(fb_hits, fb_info)
    if levels.V == "pal":
        fb_hits = protect_catalogue_hits(fb_hits, built, pal)
    rows = []
    for name, f in sorted(src.items()):
        if name in native:
            row = native[name]
            if name in fb_hits and fb_hits[name][1]:
                twin = (*FRONTBIN_TEXT, fb_hits[name][1][0], len(built[name][0]))
                row = row[:4] + (row[4] + "," + format_place(twin), row[5])
            rows.append(row)
            continue
        if name not in built:
            rows.append((name, f, "differs", "-", "-", 0.0))
            continue
        code = built[name][0]
        if name not in hits:
            rows.append((name, f, "differs", "-", "-", 0.0))
            continue
        key, addrs = hits[name]
        a = addrs[0]
        nm = pal.names.get((key[0], key[1], a), (None, None))[0]
        if nm and pal.names[(key[0], key[1], a)][1] != len(code):
            nm = None                      # not where the inventory cuts: a proven extent
        if nm is None:
            nm = ("func_L%s_%08X" % (key[0][6:], a) if key[0].startswith("level_")
                  else ("func_FB_%08X" if key[0] == "frontbin" else "func_%08X") % a)
        places = "%s:%s:%08X:%d" % (key[0], key[1], a, len(code))
        if name in fb_hits and fb_hits[name][1]:
            fa = fb_hits[name][1][0]
            places += ",frontbin:.text:%08X:%d" % (fa, len(code))
        rows.append((name, f, "match", nm, places, 100.0))
    near = near_misses()
    for name, v in sorted(near_places(near, info, pal).items()):
        if name in src:
            continue
        if v is None:
            rows.append((name, near[name], "none", "-", "-", 0.0))
        else:
            (prog, sec), a, c = v
            nm, size = pal.names[(prog, sec, a)]
            rows.append((name, near[name], "near", nm, "%s:%s:%08X:%d" % (prog, sec, a, size), c))
    write_payload(levels.cfg("map.tsv"), (HEAD % levels.version_id()).encode("utf-8")
                  + b"".join(serialize_row(row) for row in rows))
    c = collections.Counter(r[2] for r in rows)
    print("wrote %s: %s" % (os.path.relpath(levels.cfg("map.tsv"), ROOT), ", ".join(
        "%d %s" % (c[k], k) for k in ("match", "differs", "nomatch", "other", "near", "none") if c[k])))


def update_native(paths, allow_source_moves=False):
    """Update selected native sources only, keeping every unrelated baseline byte."""
    import check_func
    import levels

    root = os.path.realpath(ROOT)
    src_root = os.path.realpath(os.path.join(root, "src"))
    selected = set()
    for path in paths:
        absolute = os.path.realpath(path)
        if (os.path.commonpath((src_root, absolute)) != src_root
                or not absolute.endswith(".c") or not os.path.isfile(absolute)):
            raise ValueError("expected an existing C source under src/: %s" % path)
        relative = os.path.relpath(absolute, root).replace(os.sep, "/")
        if relative in selected:
            raise ValueError("duplicate selected source: %s" % relative)
        selected.add(relative)
    if not selected:
        raise ValueError("no native sources selected")
    if levels.V == "pal" and any(not path.startswith("src/pal/") for path in selected):
        raise ValueError("US sources on PAL require the full --write search")

    definitions = source_definitions()
    owners = collections.defaultdict(list)
    for path, names in definitions.items():
        for name in names:
            owners[name].append(path.split(":")[0])
    chosen = {}
    for path in sorted(selected):
        names = definitions.get(path, [])
        if not names:
            raise ValueError("no canonical function definitions in %s" % path)
        for name in names:
            if not NAME.fullmatch(pal_catalogue_name(name)) or owners[name] != [path] or name in chosen:
                raise ValueError("duplicate, colliding or noncanonical function: %s" % name)
            chosen[name] = path

    map_path = levels.cfg("map.tsv")
    with open(map_path, "rb") as source:
        baseline = source.read()
    rows = read_map(map_path)
    if len({row["name"] for row in rows}) != len(rows):
        raise ValueError("baseline map contains duplicate function names")
    previous = {row["name"]: row for row in rows}
    moved = {row["file"] for row in rows
             if row["name"] in chosen and row["file"] != chosen[row["name"]]}
    for old_path in sorted(moved):
        if (not allow_source_moves or not old_path.startswith("src/")
                or os.path.exists(os.path.join(root, old_path))):
            raise ValueError("existing definition belongs to another source: %s" % old_path)
    checked_paths = selected | moved
    for row in rows:
        if row["file"] in checked_paths and row["name"] not in chosen:
            raise ValueError("removed or moved existing definition: %s" % row["name"])
        if row["file"] in moved and row["file"].startswith("src/pal/") != chosen[row["name"]].startswith("src/pal/"):
            raise ValueError("native move changes disc for %s" % row["name"])

    version = levels.V
    tables = {}
    try:
        for native_version in sorted({"pal" if path.startswith("src/pal/") else "us" for path in selected}):
            levels.select(native_version)
            tables[native_version] = check_func.places()
    finally:
        levels.select(version)
    shared = native_shared_places() if version == "pal" else {}
    replacements = {}
    for path in sorted(selected):
        native_version = "pal" if path.startswith("src/pal/") else "us"
        names = [name for name, source in chosen.items() if source == path]
        table = tables[native_version]
        for name in names:
            if pal_catalogue_name(name) not in table:
                raise ValueError("not a native %s catalogue function: %s" % (native_version, name))
        built = {}
        if native_version == version:
            obj = object_of(path)
            if not os.path.isfile(obj):
                raise ValueError("missing compiled object for %s: %s" % (path, obj))
            built = compiled([obj])
        for name in names:
            row = native_row(name, path, built, table, shared.get(pal_catalogue_name(name), ()))
            if row[2] not in ("match", "other"):
                raise ValueError("native bytes or object definition differ: %s" % name)
            replacements[name] = serialize_row(kept_frontbin_twin(row, previous.get(name)))

    output = []
    for line in baseline.splitlines(keepends=True):
        if line.startswith(b"#") or not line.strip():
            output.append(line)
            continue
        name = line.split(b"\t", 1)[0].decode("utf-8")
        output.append(replacements.pop(name) if name in replacements else line)
    if replacements and baseline and not baseline.endswith((b"\n", b"\r")):
        raise ValueError("baseline map must end with a newline before appending rows")
    output.extend(replacements[name] for name in sorted(replacements))
    write_payload(map_path, b"".join(output), expected=baseline)
    print("updated %d native functions in %s (baseline retained)" %
          (len(chosen), os.path.relpath(map_path, ROOT)))


def kept_frontbin_twin(row, old):
    """ROW with the frontbin copy --write linked to OLD, its baseline row, while the match keeps
    the same place and size (--update-native does not search frontbin)."""
    places = parse_places(row[4]) if row[2] == "match" else []
    if not places or old is None or old["status"] != "match" or old["places"][:1] != places[:1]:
        return row
    twins = [p for p in old["places"][1:] if p[:2] == FRONTBIN_TEXT and p[3] == places[0][3]
             and p not in places]
    if not twins:
        return row
    return row[:4] + (",".join(format_place(p) for p in places + twins), row[5])


def check():
    import levels
    rows = {r["name"]: r for r in read_map()}
    src, near = source_functions(), near_misses()
    problems = []
    for n, f in src.items():
        r = rows.get(n)
        if r is None or r["status"] not in ("match", "differs", "nomatch", "other") or r["file"] != f:
            problems.append("%s (%s) has no up-to-date row" % (n, f))
    for n, f in near.items():
        r = rows.get(n)
        if (r is None or r["status"] not in ("near", "none") or r["file"] != f) and n not in src:
            problems.append("near miss %s (%s) has no up-to-date row" % (n, f))
    for n, r in rows.items():
        if r["status"] in ("match", "differs", "nomatch", "other") and n not in src:
            problems.append("%s: a row but no C in src/" % n)
        if r["status"] in ("near", "none") and n not in near:
            problems.append("%s: a near-miss row but no file in nonmatching/" % n)
    for p in problems[:20]:
        print("error:", p)
    if problems:
        print("%d problems: rebuild (tools/build.sh, build_libgcc.sh, build_libm.sh) and run "
              "python3 tools/match_map.py --version %s --write" % (len(problems), levels.V))
        return 1
    print("%s OK (%d rows)" % (os.path.relpath(levels.cfg("map.tsv"), ROOT), len(rows)))
    return 0


def main():
    import levels
    levels.cli_version()
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--write", action="store_true")
    mode.add_argument("--update-native", nargs="+", metavar="SOURCE",
                      help="check selected native C sources and retain unrelated map rows")
    ap.add_argument("--allow-source-moves", action="store_true",
                    help="allow a removed native source if all its definitions are in the selected files")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    if a.allow_source_moves and not a.update_native:
        ap.error("--allow-source-moves requires --update-native")
    try:
        if a.write:
            write()
        elif a.update_native:
            update_native(a.update_native, allow_source_moves=a.allow_source_moves)
        if a.check or not (a.write or a.update_native):
            sys.exit(check())
    except ValueError as error:
        ap.error(str(error))


if __name__ == "__main__":
    main()
