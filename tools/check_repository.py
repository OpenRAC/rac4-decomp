#!/usr/bin/env python3
"""
The repository's strict checks, as in rac1-decomp. They need no disc and no build.

  python3 tools/check_repository.py             # every check (CI runs this on each pull request)
  python3 tools/check_repository.py --update    # save lower counts (config/ratchets.json)

Errors, always:
- retail or build data: disc and binary file types, NUL bytes, disassembly with instruction bytes;
- a file at the top level, or of a type in src/, include/ or nonmatching/, that does not belong there;
- a register pin or an empty asm barrier in src/ or include/ (CONTRIBUTING.md, "Build fidelity"),
  but for include/vu0_fixed.h and include/vu0_zero.h, which name the two constant registers $0 and VF0, include/cpu.h,
  which names $gp, and a site marked `/* FAKEMATCH: reason */` on its line or right above;
- a FAKEMATCH comment without a reason, or that config/fakematch.tsv does not list (tools/fakematch.py);
- a map row whose source file does not exist;
- the DNAS library's macros (include/dnas.h, docs/build/dnas.md) anywhere but around that library's
  encrypted blocks: each DNAS_BEGIN with its DNAS_END, named after a function of the same file, the
  blocks numbered as the version's table config/<version>/dnas_blocks.tsv has them, DNAS_STRING and
  DNAS_BYTES only inside a block, and nothing of the header copied into another file;
- a US file that names exactly the data addresses of its PAL twin. Most data moved between the
  versions and the byte check masks addresses, so this is how a PAL copy passes as a US match.
  Where tools/audit_relocs.py proves that the addresses are right on the US disc, list the file in
  config/same_addresses.txt.

Ratchets (config/ratchets.json): counts of what the rules forbid but older files still have. A
count may go down, but never up. An EE hardware register or the scratchpad at its literal address,
`*(volatile u32 *)0x1000F520`, is allowed and not counted; so is `volatile` in a declaration (not in
a cast) whose line, or the comment right above it, says who else writes the memory:
`/* volatile: the timer interrupt handler */`. unlisted_us_places and unlisted_pal_places count the map's matches
that the function lists (inventory.tsv, functions.tsv) do not have with that size: the lists were not
regenerated after a match moved a cut (docs/build/levels.md, "After matching new functions").

The checks search text, they do not parse C. They cannot replace the build or the audits.
"""
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fakematch  # noqa: E402
import layout  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
RATCHETS = "config/ratchets.json"
SAME_ADDRESSES = "config/same_addresses.txt"
BYTEMATCH_NAMES = "include/bytematch_names.h"      # generated and never included: its #defines are no aliases

BANNED = {".iso", ".elf", ".bin", ".o", ".a", ".irx", ".vag", ".wad", ".img", ".7z", ".zip", ".pss", ".s"}
IMAGES = {".png", ".jpg", ".jpeg", ".gif", ".ico", ".svg", ".webp"}
# spimdisasm's and splat's lines: /* [file offset] [address] instruction bytes */ mnemonic
DISASSEMBLY = re.compile(r"/\*\s*(?:[0-9A-Fa-f]+\s+){1,2}[0-9A-Fa-f]{8}\s*\*/\s+[a-z]")

TOP_DIRS = {".claude", ".crow", "config", "docs", "include", "nonmatching", "progress", "research", "src", "tests",
            "tools"}
TOP_FILES = {".dockerignore", ".gitattributes", ".gitignore", ".recomp.json", "AGENTS.md", "CONTRIBUTING.md",
             "LEGAL.md", "LICENSE", "README.md", "THIRD_PARTY_NOTICES.md", "diff_settings.py", "pixi.lock",
             "pixi.toml", "requirements.txt"}
SOURCE_TYPES = {"src": {".c", ".h", ".inc"}, "include": {".h", ".inc"},
                "nonmatching": {".c", ".h", ".inc", ".json", ".md"}}

COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
DATA_NAME = re.compile(r"\bD_(?:L\d\d_)?[0-9A-F]{6,8}\b")
STEERING = {
    "register pin": re.compile(r"\bregister\b[^;{}]*?\b(?:__asm__|__asm|asm)\b"),
    "empty asm barrier": re.compile(r"\b(?:__asm__|__asm|asm)\b\s*(?:__volatile__|volatile)?\s*\(\s*\"\s*\""),
}
# `far = far * far * far * ...;`: instructions that only fill up a loop for the compiler to count. No mark allows it.
FILLER = re.compile(r"\b(\w+)\s*=\s*\1(?:\s*[*+]\s*\1){7,}\s*;")
# Registers that are never allocated, so naming one pins no variable: $0 and VF0 hold constants, $gp is
# fixed. Each only in its own header.
FIXED = {
    "include/vu0_fixed.h": re.compile(r'\bregister vu0_q \w+ __asm__\("(?:\$0|vf0)"\);'),
    "include/vu0_zero.h": re.compile(r'\bregister vu0_q \w+ __asm__\("\$0"\);'),
    "include/cpu.h": re.compile(r'\bregister void \*gp __asm__\("\$28"\);'),
}
# The one use of a literal address that matched C may have, as in rac3-decomp: an EE
# hardware register (0x1000xxxx, and the GS's at 0x1200xxxx), the VUs' memory (0x1100xxxx) or the scratchpad, `*(volatile u32 *)0x1000F520`
# (CONTRIBUTING.md, "Build fidelity").
# The scratchpad is ordinary memory, so a plain pointer to it is as good: `(u16 *)0x70003000`.
HARDWARE = re.compile(r"\(\s*(?:volatile\s+\w+(?:\s+\w+)?\s*\*\s*\)\s*0x1[02]00[0-9A-Fa-f]{4}|(?:volatile\s+)?\w+(?:\s+\w+)?\s*\*\s*\)\s*0x1100[0-9A-Fa-f]{4}|(?:volatile\s+)?\w+(?:\s+\w+)?\s*\*\s*\)\s*0x7000[0-3][0-9A-Fa-f]{3})\b")
VOLATILE_CAST = re.compile(r"\(\s*(?:const\s+)?volatile\b[^();]*\*\s*\)")
COUNTED = {
    "volatile": re.compile(r"\bvolatile\b"),
    "address_aliases": re.compile(r"^[ \t]*#[ \t]*define[ \t]+(?:D|func)_(?:L\d\d_)?[0-9A-F]{6,8}", re.M),
    "hardcoded_addresses": re.compile(r"\*\s*\)\s*\(?\s*0x[0-9A-Fa-f]{5,8}\b"),
}
DNAS_HEADER = "include/dnas.h"
DNAS_TABLES = {"us": "config/us/dnas_blocks.tsv", "pal": "config/pal/dnas_blocks.tsv"}
DNAS_USE = re.compile(r"\bDNAS_(BEGIN|END_ONCE|END|STRING|BYTES)\b\s*(\((?:[^()\"]|\"(?:\\.|[^\"\\])*\")*\))?")
DNAS_COPY = re.compile(r"#\s*define\s+DNAS_|\bdnas_(?:rec2?|blk|end|aft)_")
DNAS_TEXT = re.compile(r'\(\s*"((?:\\.|[^"\\])*)"\s*\)')
DNAS_DATA = re.compile(r"\(\s*[A-Za-z_]\w*((?:\s*,\s*(?:0[xX][0-9A-Fa-f]{1,2}|\d{1,3}))+)\s*\)")
COMMENT_OR_TEXT = re.compile(COMMENT.pattern + r'|"(?:\\.|[^"\\\n])*"', re.S)
PRIVATE_PATH = re.compile(r"\b[A-Za-z]:[\\/]+Users[\\/]+\w+|/home/\w+/|/Users/\w+/")


def tracked(root):
    """Untracked files count too, so a check before `git add` agrees with CI."""
    out = subprocess.run(["git", "ls-files", "-coz", "--exclude-standard"], cwd=root, capture_output=True, check=True)
    return sorted({p for p in out.stdout.decode().split("\0") if p and (root / p).is_file()})


def marked_lines(text, tag):
    """The lines that a comment with this tag explains: its own and the one after it."""
    lines = set()
    for m in COMMENT.finditer(text):
        if tag in m[0]:
            first = text.count("\n", 0, m.start())
            lines.update(range(first, first + m[0].count("\n") + 2))
    return lines


STACK_PROTOTYPE = re.compile(r"\)\s*STACK_ARGS\s*;")
STACK_FLAG = re.compile(r"/\* cflags: (?:.* )?@stackargs(?: .*)? \*/")


def stack_args(rel, text):
    """The marker @stackargs and one prototype with STACK_ARGS go together (docs/build/toolchain.md)."""
    if rel == "include/stack_args.h":
        return []
    flag = any(STACK_FLAG.match(line) for line in text.split("\n")[:3])
    uses = len(re.findall(r"\bSTACK_ARGS\b", COMMENT.sub("", text)))
    if flag == (uses == 1 and bool(STACK_PROTOTYPE.search(COMMENT.sub("", text)))) and (flag or not uses):
        return []
    return ["@stackargs and one prototype with STACK_ARGS go together"]


def late_flags(text):
    """A flags line below the third line, where the build does not read it (tools/build.sh)."""
    late = any(line.startswith("/* cflags:") for line in text.split("\n")[3:])
    return ["the cflags line must be one of the first three lines, or the build ignores it"] * late


def steering(rel, text):
    """The register pins, empty barriers and filler arithmetic of a source text that nothing allows."""
    code, marked = COMMENT.sub(fakematch.blank, text), marked_lines(text, fakematch.TAG)
    if rel in FIXED:
        code = FIXED[rel].sub(fakematch.blank, code)
    out = [name for name, rx in STEERING.items()
           if any(code.count("\n", 0, m.start()) not in marked for m in rx.finditer(code))]
    return out + ["filler arithmetic (refused, marked or not)"] * bool(FILLER.search(code))


def counted(text):
    """{name: count} of what the ratchets count in a source text."""
    code, marked = COMMENT.sub(fakematch.blank, text), marked_lines(text, "volatile:")
    code = HARDWARE.sub("(", code)
    out = {name: len(rx.findall(code)) for name, rx in COUNTED.items()}
    for number, line in enumerate(code.split("\n")):
        if number in marked:
            out["volatile"] -= len(COUNTED["volatile"].findall(VOLATILE_CAST.sub("", line)))
    return out


def misplaced(rel):
    path = Path(rel)
    if len(path.parts) == 1:
        return None if rel in TOP_FILES else "does not belong at the top level"
    top = path.parts[0]
    if top not in TOP_DIRS:
        return f"unknown top-level folder {top}/"
    if top in SOURCE_TYPES and path.name != "README.md" and path.suffix not in SOURCE_TYPES[top]:
        return f"not a source file, so not in {top}/"
    return None


def retail(rel, data, text):
    suffix = Path(rel).suffix.lower()
    if suffix in BANNED:
        return "banned file type"
    if suffix not in IMAGES and b"\0" in data:
        return "holds NUL bytes"
    if DISASSEMBLY.search(text):
        return "holds disassembly with retail's instruction bytes"
    return None


def map_rows(text):
    rows = (line.split("\t") for line in text.splitlines() if line and not line.startswith("#"))
    return [r for r in rows if len(r) >= 5]


def same_address_files(us_rows, pal_rows, code):
    """US sources that match, name data, and name exactly the data their own PAL source names."""
    pal = {r[0]: r[1] for r in pal_rows if r[1].startswith("src/pal/")}
    found = set()
    for name, source, status, *_ in us_rows:
        if status != "match" or source.startswith("src/pal/"):
            continue
        names = set(DATA_NAME.findall(code.get(source, "")))
        twins = {pal[n] for n in (name, name + "__pal") if n in pal}
        if names and any(names == set(DATA_NAME.findall(code.get(t, ""))) for t in twins):
            found.add(source)
    return found


def list_places(inventory, catalogue):
    """{(program, address): size} of every function in a version's inventory.tsv and functions.tsv."""
    out = {}
    for line in inventory.splitlines():
        if line and not line.startswith("#"):
            program, _, address, size, *_ = line.split("\t")
            out[program, address] = size
    for line in catalogue.splitlines():
        if line and not line.startswith("#"):
            _, _, size, _, _, _, places = line.split("\t")[:7]
            for place in places.split(","):
                level, address = place.split(":")
                out["level_" + level, address] = size
    return out


def unlisted(rows, listed):
    """The map's matched places that the function lists do not have, or have with another size."""
    places = [p.split(":") for r in rows if r[2] == "match" for p in r[4].split(",")]
    return sorted({f"{program}:{address}" for program, _, address, size in places
                   if listed.get((program, address)) != size})


def dnas_table(text):
    """{function: number of blocks} of a dnas_blocks.tsv."""
    return Counter(line.split("\t")[0] for line in text.splitlines() if line and not line.startswith("#"))


def dnas_problems(rel, text, blocks):
    """What is wrong with the DNAS macros of one source file (AGENTS.md, "The DNAS library").
    `blocks`: dnas_table() of the disc the file's names are of."""
    text = COMMENT_OR_TEXT.sub(lambda m: m[0] if m[0][0] == '"' else " ", text)
    out, seen, inside = [], {}, None
    if DNAS_COPY.search(text):
        out.append(f"the macros of {DNAS_HEADER} are written only there")
    for use in DNAS_USE.finditer(text):
        kind, args = use[1], use[2] or ""
        if kind in ("STRING", "BYTES"):
            if inside is None:
                out.append(f"DNAS_{kind} outside a block")
            literal, data = DNAS_TEXT.fullmatch(args), DNAS_DATA.fullmatch(args)
            if kind == "STRING" and (not literal or "%" in literal[1]):
                out.append("DNAS_STRING takes one string literal without a %")
            if kind == "BYTES" and (not data or any(int(v, 0) > 0xFF for v in data[1].split(",")[1:])):
                out.append("DNAS_BYTES takes a variable and byte constants (0 to 0xFF)")
            continue
        block = [a.strip() for a in args.strip("()").split(",")]
        if len(block) != (2 if kind == "END_ONCE" else 3) or not block[1].isdigit():
            driver = "" if kind == "END_ONCE" else ", the driver"
            out.append(f"DNAS_{kind} takes the function, the block's number{driver}")
            inside = None
            continue
        if kind == "BEGIN":
            if inside:
                out.append(f"block {inside[1]} of {inside[0]} has no DNAS_END")
            inside = block
            seen.setdefault(block[0], []).append(int(block[1]))
        elif inside is None or block != inside[:len(block)]:
            out.append(f"DNAS_{kind}({', '.join(block)}) does not end the block before it")
            inside = None
        else:
            inside = None
    if inside:
        out.append(f"block {inside[1]} of {inside[0]} has no DNAS_END")
    for function, numbers in seen.items():
        if not re.search(rf"\b{function}\s*\([^;{{}}]*\)\s*\{{", text):
            out.append(f"DNAS_BEGIN names {function}, which the file does not define")
        n = blocks.get(function.removesuffix("__pal"), 0)
        if sorted(numbers) != list(range(n)):
            out.append(f"{function} has the blocks {sorted(numbers)}, and the disc has {n} (dnas_blocks.tsv)")
    return [f"{rel}: {why}" for why in out]


def reviewed(text):
    return {line.split("#")[0].strip() for line in text.splitlines()} - {""}


def check(root):
    """(errors, counts) of the checkout at root."""
    errors, counts, code, texts, dnas = [], Counter(dict.fromkeys(COUNTED, 0)), {}, {}, {}
    fakes = []
    files = tracked(root)
    counts["private_paths"] = 0
    for rel in files:
        data = (root / rel).read_bytes()
        text = data.decode(errors="replace")
        if rel.startswith("config/"):
            texts[rel] = text
        for why in (misplaced(rel), retail(rel, data, text)):
            if why:
                errors.append(f"{rel}: {why}")
        counts["private_paths"] += len(PRIVATE_PATH.findall(text))
        if rel.startswith(("src/", "include/")):
            plain = layout.address_names(text)
            code[rel] = COMMENT.sub(" ", plain)
            if ("DNAS_" in text or "dnas_" in text) and rel != DNAS_HEADER:
                dnas[rel] = plain
            errors += [f"{rel}: {name}" for name in steering(rel, text) + stack_args(rel, text) + late_flags(text)]
            if rel != BYTEMATCH_NAMES:
                counts.update(counted(text))
            fakes += fakematch.rows_of(rel, text)

    errors += fakematch.problems(fakes, texts.get(fakematch.TABLE, ""))
    blocks = {version: dnas_table(texts.get(table, "")) for version, table in DNAS_TABLES.items()}
    for rel, text in dnas.items():
        errors += dnas_problems(rel, text, blocks["pal" if rel.startswith("src/pal/") else "us"])

    present, maps, stale = set(files), {}, {}
    for version in ("us", "pal"):
        table = f"config/{version}/map.tsv"
        maps[version] = map_rows(texts.get(table, ""))
        if not maps[version]:
            errors.append(f"{table}: missing or empty")
        for source in sorted({r[1] for r in maps[version]} - present):
            errors.append(f"{table}: {source} does not exist")
        stale[version] = unlisted(maps[version], list_places(
            texts.get(f"config/{version}/inventory.tsv", ""), texts.get(f"config/{version}/functions.tsv", "")))
        counts[f"unlisted_{version}_places"] = len(stale[version])
    # A shared catalogue name may represent distinct placements in several programs.
    # Count multiple claims to the same program, section and start address.
    places = Counter(tuple(place.split(":")[:3])
                     for row in maps["us"] if row[2] == "match" and not row[1].startswith("src/pal/")
                     for place in row[4].split(","))
    counts["shared_us_places"] = sum(n - 1 for n in places.values())

    same = same_address_files(maps["us"], maps["pal"], code)
    allowed = reviewed(texts.get(SAME_ADDRESSES, ""))
    errors += [f"{f}: names the same data addresses as its PAL twin ({SAME_ADDRESSES})" for f in sorted(same - allowed)]
    errors += [f"{SAME_ADDRESSES}: {f} no longer needs its line" for f in sorted(allowed - same)]
    return errors, dict(counts)


def ratchet_errors(counts, saved):
    return [f"{name}: {saved.get(name, 'not saved')} -> {n}, and it may not go up"
            for name, n in sorted(counts.items()) if name not in saved or n > saved[name]]


def main(argv):
    if argv not in ([], ["--update"]):
        print(__doc__)
        return 2
    path = ROOT / RATCHETS
    saved = json.loads(path.read_text()) if path.exists() else {}
    errors, counts = check(ROOT)
    up = ratchet_errors(counts, saved)
    if argv:
        if saved and up:
            print("\n".join(up))
            print("*** not saved: a count went up")
            return 1
        path.write_text(json.dumps(counts, indent=2, sort_keys=True) + "\n", newline="\n")
        print(f"saved {len(counts)} counts")
        return 0
    errors += up
    for e in errors:
        print(e)
    if errors:
        print(f"*** {len(errors)} problem(s)")
        return 1
    lower = sum(n < saved[name] for name, n in counts.items())
    print("repository checks OK" + (f"; {lower} count(s) lower: run --update" if lower else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
