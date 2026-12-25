#!/usr/bin/env python3
"""
Expand 64-bit constants (`dli`) the way retail's assembler did, in
compiled game code.

Retail's text was assembled by SN's ps2eeas, and ps2eeas builds a 64-bit
constant with its own sequence; GNU as picks a different one for many
values. For 0x8000000044 (a GS register value), ps2eeas writes
`ori 0x8000; dsll 24; ori 0x44` and GNU as `addiu 0x80; dsll32 0;
ori 0x44`. Both are three words, so only the bytes differ. For some
values the lengths differ too.

The algorithm below was reconstructed from ps2eeas's own output and
checked against it on 871 constants (random, sparse, negative, masks and
GS-register shapes), every one exact:

- values that fit 16 or 32 bits: addiu / ori / lui [+ ori], as GNU;
- -1 << k: `addiu -1` then a left shift; a low mask 2^k - 1: `addiu -1`
  then a logical right shift;
- anything else: the significant bits in 16-bit chunks, each left-aligned
  to the highest set bit still unplaced: `ori` for the first chunk (or
  `lui` when the top 16 bits are all ones, so that it sign-extends), then
  for each further chunk a left shift up to its position and an `ori`,
  and a final shift for trailing zero bits.

It also keeps a float-to-word move next to the branch that tests it. For
`cvt.w.s $f1,$f0; mfc1 $2,$f1` and then a noreorder branch that reads $2,
GNU as writes a hazard nop after the mfc1 where `.set noreorder` begins;
ps2eeas did not: none of the 17 compiled sites in retail's NTSC-U listings
has it. After other FP instructions it did (`sub.s; mfc1; nop; bltz` in
func_004539F0). The mfc1 is put into a noreorder block of its own.

Two more forms that the compiler writes and GNU as reads otherwise:

- `li.d` of a double into a general register is the `dli` of its 64 bits (func_00122360 builds
  0.1 with `ori; dsll; ori; dsll; ori; dsll; ori`); GNU as loads the doubles that are not short
  from a literal pool, which no retail code has;
- `la $4,1($4)`, a sum that the compiler writes as an address, is one `addiu $4,$4,1`
  (func_L13_004DD350). GNU as goes through $at when both registers are the same, and that pair
  stands nowhere on the disc.

This rewrites each `dli` line into explicit instructions before the first
assembly, so tools/ps2eeas_nops.py measures the real code.

usage: python tools/ps2eeas_dli.py IN.s OUT.s
"""
import re
import struct
import sys

M64 = (1 << 64) - 1
WORD = re.compile(r"(?:cvt|trunc)\.w\.s\s+(\$f\d+)\s*,")
MOVE = re.compile(r"mfc1\s+(\$\w+)\s*,\s*(\$f\d+)$")
BRANCH = re.compile(r"b(?:eq|ne|lez|gtz|ltz|gez)l?\s+(.*)$")
LABEL = re.compile(r"\s*\$L\w*:")
DLI = re.compile(r"^(\s*)dli\s+(\$\w+)\s*,\s*(-?(?:0x[0-9A-Fa-f]+|\d+))\s*(#.*)?$")


LI_D = re.compile(r"^(\s*)li\.d\s+(\$\d+)\s*,\s*([-+0-9.eE]+)\s*(#.*)?$")
LA_SELF = re.compile(r"^(\s*)la\s+(\$\d+)\s*,\s*(-?\d+)\(\2\)\s*(#.*)?$")


def _shift(r, n, out, op="dsll"):
    while n > 0:
        if n >= 32:
            k = min(n, 63) - 32
            out.append(f"{op}32\t{r},{r},{k}")
            n -= 32 + k
        else:
            out.append(f"{op}\t{r},{r},{n}")
            n = 0


def expand(c: int, r: str) -> list[str]:
    """ps2eeas's instructions for `dli R, C`."""
    c &= M64
    v = c - (1 << 64) if c >> 63 else c
    if -0x8000 <= v < 0x8000:
        return [f"addiu\t{r},$0,{v}"]
    if 0 <= v < 0x10000:
        return [f"ori\t{r},$0,{v:#x}"]
    if -0x80000000 <= v < 0x80000000:
        out = [f"lui\t{r},{(v >> 16) & 0xFFFF:#x}"]
        if v & 0xFFFF:
            out.append(f"ori\t{r},{r},{v & 0xFFFF:#x}")
        return out
    low = (c & -c).bit_length() - 1
    if v < 0 and c >> low == M64 >> low:          # -1 << low
        out = [f"addiu\t{r},$0,-1"]
        _shift(r, low, out)
        return out
    if c == (1 << c.bit_length()) - 1:             # low mask
        out = [f"addiu\t{r},$0,-1"]
        _shift(r, 64 - c.bit_length(), out, "dsrl")
        return out
    if v >= 0 or c >> 48 != 0xFFFF:
        top, signed = c.bit_length() - 1, False    # highest set bit
    else:
        top = 63                                   # lowest bit of the leading ones
        while (c >> (top - 1)) & 1:
            top -= 1
        signed = True
    pos = max(top - 15, 0)
    chunk = (c >> pos) & 0xFFFF
    out = [f"lui\t{r},{chunk:#x}" if signed else f"ori\t{r},$0,{chunk:#x}"]
    pending = -16 if signed else 0                 # lui has shifted by 16 already
    while True:
        rest = c & ((1 << pos) - 1)
        if rest == 0:
            _shift(r, pos + pending, out)
            return out
        new = max(rest.bit_length() - 1 - 15, 0)
        _shift(r, pos - new + pending, out)
        pending = 0
        out.append(f"ori\t{r},{r},{(c >> new) & ((1 << (pos - new)) - 1) & 0xFFFF:#x}")
        pos = new


def _code(line: str) -> str:
    return line.split("#", 1)[0].strip()


def keep_word_moves(lines: list[str]) -> int:
    """Puts each `mfc1` of a converted word that the next instruction, a noreorder branch,
    reads into a noreorder block of its own. Changes LINES; returns the number of moves."""
    # labels emit nothing: retail has the two next to each other also where the branch is a jump's target
    code = [j for j, line in enumerate(lines)
            if _code(line) and not LABEL.match(line)
            and _code(line).split() not in ([".set", "nomacro"], [".set", "macro"])]
    moves = []
    for a, b, c, d in zip(code, code[1:], code[2:], code[3:]):
        word, move = WORD.match(_code(lines[a])), MOVE.match(_code(lines[b]))
        if not word or not move or move.group(2) != word.group(1):
            continue
        if _code(lines[c]).split() != [".set", "noreorder"]:
            continue
        branch = BRANCH.match(_code(lines[d]))
        if branch and move.group(1) in re.split(r"\s*,\s*", branch.group(1))[:-1]:
            moves.append(b)
    for j in moves:
        lines[j] = f"\t.set\tnoreorder\n{lines[j]}\t.set\treorder\n"
    return len(moves)


def rewrite(line: str) -> list[str] | None:
    """The instructions that ps2eeas writes for one line of assembly, or None to leave it."""
    if m := DLI.match(line):
        return [m[1] + ins for ins in expand(int(m[3], 0), m[2])]
    if m := LI_D.match(line):
        return [m[1] + ins for ins in expand(struct.unpack("<Q", struct.pack("<d", float(m[3])))[0], m[2])]
    if (m := LA_SELF.match(line)) and -0x8000 <= int(m[3]) < 0x8000:
        return [f"{m[1]}addiu\t{m[2]},{m[2]},{m[3]}"]
    return None


def main() -> None:
    src, dst = sys.argv[1:3]
    out, n = [], 0
    for line in open(src):
        new = rewrite(line.rstrip("\n"))
        out += [line] if new is None else [ins + "\n" for ins in new]
        n += new is not None
    moves = keep_word_moves(out)
    open(dst, "w").writelines(out)
    print(f"ps2eeas_dli: {n} constant(s) expanded, {moves} word move(s) kept {src} -> {dst}")


if __name__ == "__main__":
    main()
