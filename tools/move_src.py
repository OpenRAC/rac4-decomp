#!/usr/bin/env python3
"""move_src.py: where the files of src/ are, and what they were called before (docs/contributing/layout.md).

    python3 tools/move_src.py --check                 # config/file_names.tsv agrees with src/ (the unit tests run it)
    python3 tools/move_src.py --layout [--dry-run]    # move every file that is still at its old path
    python3 tools/move_src.py --layout --reverse      # back to the old paths
    python3 tools/move_src.py OLD NEW [--dry-run]     # move one file and write it down

config/file_names.tsv has a row for each moved file: the address of its function, the path it had when it
was called after that address, and its path now. After merging a branch from before the move,
`--layout` puts the files that the branch added at their old places where they belong. A move also
rewrites the paths in the tables, docs, tests and tools; docs/history/ keeps what it says.

The progress reports name a file's unit by its first path (unit_name), so the history that
ByteMatch keeps of each unit goes on.
"""
import argparse
import re
import subprocess
import sys
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TABLE = "config/file_names.tsv"
HEADER = "key\told_path\tnew_path\n"
SOURCE = re.compile(r"(?<![\w./-])src/[\w/]+\.c\b")
KEY = re.compile(r"func_(?:L\d\d_|FB_)?[0-9A-F]{8}(?:__pal)?")
NEW = re.compile(r"src/(?:[a-z0-9_]+/)+(?:(?:L\d\d_|FB_)?[0-9A-F]{8}\w*|[a-z0-9_]+)\.c")
TEXT = (".md", ".tsv", ".txt", ".json", ".py", ".sh", ".yaml", ".toml", ".c", ".h", ".inc")


def read(text):
    """[(key, old path, new path)] of a table's text."""
    lines = text.splitlines(keepends=True)
    if not lines or lines[0] != HEADER:
        raise ValueError(f"{TABLE}: expected the header {HEADER!r}")
    return [tuple(line.rstrip("\n").split("\t")) for line in lines[1:]]


def render(rows):
    return HEADER + "".join("\t".join(r) + "\n" for r in sorted(rows, key=lambda r: r[1]))


def program(path):
    """The folder a file stays in: its program, and its disc for the C of src/pal/."""
    parts = path.split("/")[1:-1]
    pal = parts[:1] == ["pal"]
    return pal, parts[pal] if len(parts) > pal else ""


def problems(rows):
    """What is wrong with the rows themselves."""
    out, old, new = [], set(), set()
    for row in rows:
        if len(row) != 3 or not KEY.fullmatch(row[0]):
            out.append(f"not a row: {row}")
            continue
        key, a, b = row
        if not NEW.fullmatch(b):
            out.append(f"{b}: folders and names are snake_case, an address is upper case")
        if a in old or b.casefold() in new:
            out.append(f"{a} -> {b}: a path twice")
        if program(a)[0] != program(b)[0]:
            out.append(f"{a} -> {b}: C for one disc does not move to the other's folder")
        old.add(a)
        new.add(b.casefold())
    return out


def object_name(path):
    """tools/build.sh's object for a file."""
    return path.removeprefix("src/").replace("/", "_")


def check(root):
    rows = read((root / TABLE).read_text())
    out = problems(rows)
    for key, a, b in rows:
        if (root / a).exists() and a != b:
            out.append(f"{a}: belongs at {b} (tools/move_src.py --layout)")
        elif not (root / b).is_file():
            out.append(f"{b}: no such file")
    seen = {}
    for path in sorted(p.relative_to(root).as_posix() for p in (root / "src").rglob("*.c")):
        other = seen.setdefault(object_name(path).casefold(), path)
        if other != path:
            out.append(f"{path} and {other} build to one object")
    return out


@lru_cache(None)
def first_paths(root=ROOT):
    path = root / TABLE
    return {b: a for _, a, b in read(path.read_text())} if path.exists() else {}


def unit_name(source, root=ROOT):
    """The report's name for a source file: its first path without src/ and .c."""
    return first_paths(root).get(source, source).removeprefix("src/").rsplit(".", 1)[0]


def by_first_path(paths, root=ROOT):
    """Paths in the order of their first names: a function that two files define belongs to the first of these."""
    first = first_paths(root)
    return sorted(paths, key=lambda p: first.get(p.relative_to(root).as_posix(), p.relative_to(root).as_posix()))


def rewrite(text, moves):
    return SOURCE.sub(lambda m: moves.get(m[0], m[0]), text)


def tracked(root):
    out = subprocess.run(["git", "ls-files", "-co", "--exclude-standard"], cwd=root, capture_output=True, text=True,
                         check=True)
    return sorted(set(out.stdout.splitlines()))


def apply(root, moves, dry_run=False):
    """Move the files and rewrite the references to them."""
    for a, b in moves.items():
        if not (root / a).is_file() or (root / b).exists():
            raise ValueError(f"{a} -> {b}: expected the first and not the second")
    for a, b in sorted(moves.items()):
        if dry_run:
            print(f"{a} -> {b}")
            continue
        (root / b).parent.mkdir(parents=True, exist_ok=True)
        (root / a).rename(root / b)
    if dry_run or not moves:
        return
    for rel in tracked(root):
        path = root / rel
        if (path.suffix not in TEXT and path.name != ".gitattributes" or rel == TABLE
                or rel.startswith(("docs/history/", "progress/")) or not path.is_file()):
            continue
        old = path.read_bytes().decode("latin-1")
        new = rewrite(old, moves)
        if new != old:
            path.write_bytes(new.encode("latin-1"))


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*", metavar="PATH")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--layout", action="store_true")
    ap.add_argument("--reverse", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    if a.check:
        out = check(ROOT)
        print("\n".join(out) or "the source layout is in order")
        return bool(out)
    table = ROOT / TABLE
    rows = read(table.read_text())
    if a.layout:
        bad = problems(rows)
        if bad:
            print("\n".join(bad))
            return 1
        pairs = [(b, o) if a.reverse else (o, b) for _, o, b in rows]
        moves = {o: b for o, b in pairs if o != b and (ROOT / o).is_file()}
        apply(ROOT, moves, a.dry_run)
        print(f"{len(moves)} file(s) {'to move' if a.dry_run else 'moved'}: run tools/fakematch.py --write and "
              "tools/progress.py --write for both versions")
        return 0
    if len(a.paths) != 2:
        ap.print_usage()
        return 2
    old, new = a.paths
    import layout
    row = next((r for r in rows if r[2] == old), None)
    if row is None:
        names = layout.definitions((ROOT / old).read_text(errors="replace"))
        row = (names[0] if names else "", old, old)
    rows = [r for r in rows if r[1] != row[1]] + ([(row[0], row[1], new)] if row[1] != new else [])
    bad = problems(rows)
    if bad:
        print("\n".join(bad))
        return 1
    apply(ROOT, {old: new}, a.dry_run)
    if not a.dry_run:
        table.write_text(render(rows), newline="\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
