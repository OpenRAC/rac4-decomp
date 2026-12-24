#!/usr/bin/env python3
"""Audit the relocation targets of the loader's exact functions, on both discs.

    python3 tools/audit_loader_relocs.py [--version us|pal] [func_XXXXXXXX ...]    # both discs without --version

tools/audit_relocs.py and tools/audit_pal_relocs.py check the game's programs; this checks the program
that unpacks them (src/loader/, and GCC's runtime routines of config/loader_libgcc.tsv) with the same
checker: calls, address halves, literals and jump tables. Run it after tools/build.sh,
tools/build_libgcc.sh and tools/match_map.py.

One C file serves both discs. The loader's code and initialised data are at the same addresses on both;
its zero-initialised data starts at the end of the packed game image, whose size differs, so an address
there is the NTSC-U one in the C and moves with the section on PAL.
"""
import argparse
import json
from pathlib import Path

from elftools.elf.elffile import ELFFile

import audit_relocs
import gen_progress_report
import levels
import match_map

ROOT = Path(__file__).resolve().parent.parent
# The first address of the zero-initialised data (.sbss) on the NTSC-U disc.
US_ZERO_DATA = 0x99C080
# Data of the libgcc modules that no object of theirs defines, at its NTSC-U address: the list of
# constructors, and the not-a-number fp-bit.c returns.
LIBRARY_DATA = {"__CTOR_LIST__": 0x99C080, "__thenan_df": 0x99D558}


class LoaderChecker(audit_relocs.Checker):
    """The relocation checker with the loader's functions and the selected disc's loader."""

    def __init__(self, rows, sections):
        self.secs = sections
        self.shift = next(a for a, _, name, _ in sections if name == ".sbss") - US_ZERO_DATA
        self.addresses = {r["name"]: r["places"][0][2] for r in rows}
        twins = gen_progress_report.loader_libgcc_functions()
        self.alias = {(obj, symbol): name for obj, symbol, name in twins}
        self.lib_syms = {symbol: int(name[-8:], 16) for _, symbol, name in twins}
        self.lib_syms.update({name: self.moved(a) for name, a in LIBRARY_DATA.items()})
        self.ovl, self.catalogue_copies = {}, {}
        self.mismatches, self.unresolved, self.checked = [], [], 0
        self.by_code = {"unique": 0, "twin": 0, "catalogue": 0}

    def moved(self, address):
        """The selected disc's address of the NTSC-U loader's ADDRESS."""
        return address + self.shift if address >= US_ZERO_DATA else address

    def named_address(self, name):
        address = audit_relocs.name_addr(name)
        return None if address is None else self.moved(address)

    def place(self, name):
        address = self.addresses.get(name)
        return None if address is None else (address, self.secs)


def loader_rows():
    """The map's matches in the loader of the selected disc."""
    return [r for r in match_map.read_map()
            if r["status"] == "match" and r["places"][0][0] == "loader"]


def objects(rows):
    """The compiled objects that hold the functions of ROWS."""
    twins = {name: obj for obj, _, name in gen_progress_report.loader_libgcc_functions()}
    return sorted({ROOT / "build" / "libgcc" / (twins[r["name"]] + ".o") if r["name"] in twins
                   else Path(match_map.object_of(r["file"])) for r in rows})


def audit(only=()):
    """The checker after a run over the selected disc's loader, and the functions it checked."""
    rows = loader_rows()
    with open(levels.loader_path(), "rb") as stream:
        checker = LoaderChecker(rows, audit_relocs.mp.sections(ELFFile(stream)))
    exact = {r["name"] for r in rows}
    if set(only) - exact:
        raise SystemExit("not exact functions of the loader: " + ", ".join(sorted(set(only) - exact)))
    for path in objects(rows):
        if not path.is_file():
            raise SystemExit("missing compiled object: %s (run tools/build.sh and tools/build_libgcc.sh)" % path)
        checker.check_object(path, exact, set(only))
    return checker, set(only) or exact


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--version", choices=sorted(levels.VERSIONS))
    parser.add_argument("functions", nargs="*")
    args = parser.parse_args(argv)
    bad, result = 0, {}
    for version in [args.version] if args.version else ["us", "pal"]:
        levels.select(version)
        checker, functions = audit(args.functions)
        result[version] = {"mismatches": checker.mismatches, "unresolved": checker.unresolved}
        bad += len(checker.mismatches) + len(checker.unresolved)
        print("%s: %d relocations checked in %d exact functions of the loader: %d mismatches, %d unresolved"
              % (version, checker.checked, len(functions), len(checker.mismatches), len(checker.unresolved)))
        text = lambda v: "?" if v is None else "0x%08X" % v
        for m in checker.mismatches:
            print("  %s+%s %s %s: ours %s, retail %s %s" % (m["function"], text(m["offset"]), m["type"], m["symbol"],
                                                           text(m["ours"]), text(m["retail"]), m.get("note", "")))
        for u in checker.unresolved:
            print("  unresolved: %(function)s+0x%(offset)X %(type)s %(symbol)s" % u)
    report = ROOT / "build" / "loader_relocs.json"
    report.parent.mkdir(exist_ok=True)
    report.write_text(json.dumps(result, indent=1) + "\n")
    return int(bool(bad))


if __name__ == "__main__":
    raise SystemExit(main())
