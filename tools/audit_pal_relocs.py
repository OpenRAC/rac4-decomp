#!/usr/bin/env python3
"""Audit relocation targets of exact C written for the PAL disc.

Run after compiling the selected src/pal/ files and updating config/pal/map.tsv:

    python3 tools/audit_pal_relocs.py func_L00_005422B8
    python3 tools/audit_pal_relocs.py                 # all exact native PAL C

Like audit_relocs.py, this checks the fields that a byte comparison masks:
calls, address halves, $gp accesses, literals and jump tables. A source's
retail place comes from the checked PAL map. Shared callees are resolved at
their address in the caller's level using config/pal/functions.tsv.

The full run needs tools/build.sh first. Missing objects, unknown requested
functions, mismatches and unresolved relocations make the command fail.
"""
import argparse
import json
import re
import struct
from pathlib import Path

from elftools.elf.elffile import ELFFile

import audit_relocs
import elf_layout
import level_catalogue
import levels
import match_map
from layout import PAL_SUFFIX, _rows, pal_catalogue_name


ROOT = Path(__file__).resolve().parent.parent


def native_rows():
    levels.select("pal")
    return {row["name"]: row for row in match_map.read_map()
            if row["status"] == "match" and row["file"].startswith("src/pal/")}


def object_path(row):
    source = row["file"]
    return ROOT / "build" / "obj" / (source.removeprefix("src/").replace("/", "_")[:-2] + ".o")


class PalChecker(audit_relocs.Checker):
    """Use the existing relocation checker with PAL native placements."""

    def named_address(self, name):
        symbol = re.sub(r"(?:__gp|__lui|_)$", "", name)
        # A PAL definition can share its address-based name with unrelated data.
        if (self.caller_program, symbol) in self.data_places:
            return self.data_places[self.caller_program, symbol]
        base = symbol.removesuffix(PAL_SUFFIX)
        return self.data_places.get((self.caller_program, base), audit_relocs.name_addr(base))

    def __init__(self, rows, catalogue=None, gp=None):
        levels.select("pal")
        if gp is None:
            with open(levels.main_elf(), "rb") as stream:
                reginfo = ELFFile(stream).get_section_by_name(".reginfo")
                if reginfo is None or len(reginfo.data()) < 24:
                    raise ValueError("PAL main ELF has no usable .reginfo")
                gp = struct.unpack_from("<I", reginfo.data(), 20)[0]
        self.gp = gp
        self.places = {}
        self.ovl = {}
        for row in rows:
            if not row["places"]:
                raise ValueError("missing PAL place for " + row["name"])
            self.set_place(row["name"], row["places"][0])
        if catalogue is None:
            catalogue = level_catalogue.read_catalogue()
        self.level_places = {
            (name, "L%02d" % level): address
            for name, _, _, _, _, places in catalogue
            for level, address in places
        }
        matched = [row for row in match_map.read_map() if row["status"] == "match"]
        self.mapped_places = {(row["name"], program): address
                              for row in matched for program, _, address, _ in row["places"]}
        self.mapped_names = {row["name"]: row["names"] for row in matched}
        self.caller_program = None
        self.data_places = {
            (program, name): int(address, 16)
            for program, name, address in _rows(ROOT / "config/pal/data_symbols.tsv")
        }
        self.sections_cache = {}
        self.alias = {}
        self.lib_syms = {name: int(address, 16)
                         for name, address in _rows(ROOT / "config/pal/library_callees.tsv")}
        self.mismatches, self.unresolved, self.checked = [], [], 0
        self.by_code = {"unique": 0, "twin": 0, "catalogue": 0}

    def set_place(self, name, place):
        program, _, address, size = place
        self.places[name] = (address, program)
        if program.startswith("level_"):
            self.ovl[name] = ("L" + program[-2:], address, size)
        else:
            self.ovl.pop(name, None)

    def check_function(self, elf, path, row, siblings=()):
        """Check one function. The assembler may pair a low half with the high half of another
        function of the same object, so the other exact functions there are resolved too."""
        name = row["name"]
        for place in audited_places(row["places"]):
            self.caller_program = place[0]
            self.set_place(name, place)
            self.check_elf(elf, path, {name, *siblings}, {name})
        self.set_place(name, row["places"][0])

    def sections(self, program):
        if program not in self.sections_cache:
            with open(levels.program_path(program), "rb") as stream:
                self.sections_cache[program] = audit_relocs.mp.sections(ELFFile(stream))
        return self.sections_cache[program]

    def place(self, name):
        if name not in self.places:
            return None
        address, program = self.places[name]
        return address, self.sections(program)

    def mapped_callee_addresses(self, name, level):
        # Resolve mapped C callees in the caller's program. For a resident
        # routine in an overlay, follow the PAL name to its copy in that level.
        mapped = self.mapped_places.get((name, self.caller_program))
        if mapped is None and level is not None:
            candidates = {self.level_places[pal_name, level]
                          for pal_name in self.mapped_names.get(name, ())
                          if (pal_name, level) in self.level_places}
            if candidates:
                return candidates
            mapped = self.mapped_places.get((name, "main"))
        return () if mapped is None else (mapped,)

    def same_code(self, name, level, target):
        candidates = self.mapped_callee_addresses(name, level)
        if candidates:
            return "catalogue" if target in candidates else None
        # A catalogue name keeps its first level's address in its spelling.
        base = pal_catalogue_name(re.sub(r"(?:__gp|__lui|_)$", "", name))
        if self.level_places.get((base, level)) == target:
            return "catalogue"
        return None


def audited_places(places):
    """The places whose relocations the audit resolves: all but frontbin's copy of a menu .text
    function, the same C linked a second time (tools/match_map.py), whose relocations point at
    frontbin's own copies of the menus' code and data."""
    menu = bool(places) and places[0][:2] == ("main", ".text")
    return [place for i, place in enumerate(places)
            if not (i and menu and place[:2] == ("frontbin", ".text"))]


def audit(rows, object_for=object_path, placed=None):
    placed = rows if placed is None else placed
    checker = PalChecker(placed)
    siblings = {}
    for row in placed:
        siblings.setdefault(row["file"], set()).add(row["name"])
    for row in rows:
        path = Path(object_for(row))
        if not path.is_file():
            raise FileNotFoundError("missing compiled object: %s (run tools/build.sh)" % path)
        with open(path, "rb") as stream:
            elf = ELFFile(stream)
            names = {function.name for function in elf_layout.functions(elf)}
            if row["name"] not in names:
                raise ValueError("compiled object %s does not define %s" % (path, row["name"]))
            checker.check_function(elf, path, row, siblings[row["file"]])
    return checker


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("functions", nargs="*", help="PAL native function names; all if omitted")
    parser.add_argument("-v", "--verbose", action="store_true", help="show all unresolved references")
    args = parser.parse_args(argv)
    known = native_rows()
    missing = sorted(set(args.functions) - known.keys())
    if missing:
        parser.error("not exact native PAL functions: " + ", ".join(missing))
    rows = [known[name] for name in (args.functions or sorted(known))]
    try:
        checker = audit(rows, placed=list(known.values()))
    except (FileNotFoundError, ValueError) as error:
        parser.error(str(error))
    result = {"mismatches": checker.mismatches, "unresolved": checker.unresolved}
    report = ROOT / "build" / "pal_relocs.json"
    report.parent.mkdir(parents=True, exist_ok=True)
    report.write_text(json.dumps(result, indent=1) + "\n")
    print("%d relocations checked in %d exact PAL native functions: %d mismatches, %d unresolved"
          % (checker.checked, len(rows), len(checker.mismatches), len(checker.unresolved)))
    for row in checker.mismatches:
        offset = "" if row["offset"] is None else "+0x%X" % row["offset"]
        ours = "?" if row["ours"] is None else "0x%08X" % row["ours"]
        retail = "?" if row["retail"] is None else "0x%08X" % row["retail"]
        print("  %s%s %s %s: ours %s, retail %s%s"
              % (row["function"], offset, row["type"], row["symbol"], ours, retail,
                 " (" + row["note"] + ")" if "note" in row else ""))
    if args.verbose or len(checker.unresolved) <= 20:
        for row in checker.unresolved:
            print("  unresolved: %(function)s+0x%(offset)X %(type)s %(symbol)s" % row)
    return int(bool(checker.mismatches or checker.unresolved))


if __name__ == "__main__":
    raise SystemExit(main())
