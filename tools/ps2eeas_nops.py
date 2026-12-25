#!/usr/bin/env python3
"""
Add the nops retail's assembler added, to compiled game code.

Retail's text segment was assembled by SN Systems' own ps2eeas, not the
GNU as this build uses, and ps2eeas inserts nops GNU as does not.
core_text was assembled by the same GNU as the build runs (the compiler
driver's ee/bin/as.exe), so this runs on src/game/ objects, plus
989snd.o, whose retail code has ps2eeas's short-loop padding on loops
with calls (func_0012E688, func_0012EC60). Five rules (the fourth opt-in):

1. Short loops (the R5900 short-loop erratum). Every backward branch
   whose loop -- the target through the branch itself -- is shorter than
   six instructions gets nops right before the branch until it is
   exactly six. Measured on ps2eeas directly (tools in the toolchain
   mirrors): in reorder and noreorder code alike, branch-likely too,
   counting any other instructions in the loop, delay slots included.
   This is why 309 of retail's backward branches span exactly six
   instructions. The driver's as.exe already pads loops that contain no
   call, in the first-pass object this measures, so in effect this adds
   the padding ps2eeas also gives loops with a call.

   The driver's as.exe measures differently, though: it counts from the
   target label to the first jump after it, not to the branch. On a
   backward branch that is not a loop -- a cross-jump back into a short
   block that returns -- it pads where ps2eeas did not (func_00209188:
   three nops). Where GNU as gave a branch more nops than ps2eeas's rule,
   the branch is written as a `.word` with its offset computed from the
   label, which GNU as cannot pad, and gets ps2eeas's padding instead.
   Only branches in the compiler's noreorder blocks, whose delay slot is
   spelled out, are rewritten.

2. FP compare then branch. A `c.cond.fmt` immediately followed by a
   `bc1*` gets a nop between them. In retail text the pair is never
   adjacent (191 of 191 have the nop). GNU as adds one on its own in
   some contexts and not in others (not when the compiler leaves an
   unfilled bc1 in reorder mode), so the pairs are found in the
   assembled object, never guessed from the source.

3. GPR to FPU move. An `mtc1 $x, $fN` -- written out or from an `li.s`
   expansion -- immediately followed by an instruction that reads $fN
   gets a nop between them, in reorder code (215 times in retail text;
   the 17 adjacent pairs are all in hand-written noreorder code). GNU
   as never adds this one. Sites must be found alike in the object and in
   the source, or the tool refuses to guess. fastfunc.o is skipped: its
   retail code is hand-written noreorder assembly (every mtc1 there is
   directly followed by its reader), even where our C reproduces it.

4. DIV ops after a label or a branch (with --div only: files marked
   `@divpad`, see tools/cc.sh). For the R5900 divide-unit erratum ps2eeas
   pads `div.s`, `sqrt.s`, `rsqrt.s`, `vdiv`, `vsqrt` and `vrsqrt` (not the
   integer divides) that sit 0 or 1 instruction after a "possible branch
   destination" -- any label, a function's entry included -- or after the
   delay slot of a B-type branch (b, beq..., bal, bc1*, the likely forms;
   not j, jr, jal, jalr), with 2 - that distance nops. Measured on ps2eeas
   1.9.25 with -Wdivbug-on, which reports each pad (there is no option to
   turn it off or on). Retail's labels there are mostly -g's line labels
   ($LM<n>:), so a div.s that starts a source line got two nops; @divpad
   compiles with -g and tools/ps2eeas_stabs.py drops the stabs but keeps
   the labels. Not every retail object has these nops (func_L00_00590698
   starts with a bare div.s, func_004A9CE0's C matches without them), hence
   opt-in per file. The labels are read from IN.o, which cc.sh assembles
   with -L to keep them.

5. No VU0 arithmetic in a delay slot. GNU as moves the instruction before a branch or
   jump into its empty slot in reorder mode, VU0 instructions too; ps2eeas never moves
   a COP2 instruction (measured on v*, qmfc2, qmtc2, lqc2 and sqc2 before b, beq and
   jal) and leaves a nop. So where a v* instruction stands directly before a branch in
   reorder mode, the branch and its nop are written out (func_L01_00652810). A label
   between the two (-g's line labels, mostly) keeps GNU as from moving it as well.
   vmove and the moves, loads and stores are left alone: cc1 emits those itself and
   fills slots with them, and some of our C writes them as asm, which GNU as then
   moves to the same place (func_004538A0's sqc2).

ps2eeas itself cannot be used here: it has no -G small-data expansion
(docs/DECOMP_PROGRESS.md). Its "recursion without end" is probably a stack
overflow: its PE header reserves only 1 MiB of stack, and a copy with a larger
reserve assembles the inputs that crashed it under Wine.

Two passes, so that nothing is guessed about macro expansion or delay
slots: IN.o is IN.s assembled. Everything is measured in it, per compiled
function (the INCLUDE_ASM stubs are retail's bytes and already padded),
and the nops go into IN.s before the matching branch. A loop's span
counts the FP nops inserted inside it.

usage: python tools/ps2eeas_nops.py IN.s IN.o OUT.s [--div]
"""
import re
import sys

import rabbitizer as rz
from elftools.elf.elffile import ELFFile
from elf_layout import functions
from ps2eeas_sdata import small_to_gas

def label_index(lines, j):
    """The index of a label that DIRECTLY follows the FP compare before branch J, else J.

    A label binds to the next emitted instruction, so a nop written just below the label lands
    AT the label's address -- retail's assembler did that for the hazard nop (func_001492B8's
    `b` targets the nop and falls through into `bc1tl`). Only when the label directly follows
    the compare: if the compare's delay slot sits between them, the assembler's own placement
    is already right (func_004DC9A8 regressed when this rule fired there).
    """
    k, saw_label = j - 1, None
    while k >= 0:
        stripped = lines[k].split("#")[0].strip()
        if stripped.endswith(":") and stripped:
            saw_label = k
            k -= 1
            continue
        if stripped == "" or stripped.startswith("."):
            k -= 1
            continue
        break
    if saw_label is None or k < 0:
        return j
    return saw_label if lines[k].split("#")[0].strip().startswith("c.") else j


MIN_SPAN = 5   # target through the branch, not counting its own delay slot (6 with it)
# Objects whose retail code is hand-written noreorder assembly: none known here yet.
NOREORDER_OBJECTS = set()


def noreorder_ranges():
    """[(start, end)] of retail's hand-written noreorder objects in text."""
    return []


BRANCH_LINE = re.compile(r"^\s*(b[a-z0-9]*)\s+(.*)$")
BC1_LINE = re.compile(r"^\s*bc1(t|f)l?\s")


def is_local_branch(mnemonic: str, operands: str) -> bool:
    """A conditional or unconditional branch to a local label: what closes a
    loop in compiled code. (`break` also starts with b; its operands are
    numbers, so it never qualifies.)"""
    target = operands.split(",")[-1].strip()
    return target.startswith(("$L", ".L"))


def decode(text, addr):
    return rz.Instruction(int.from_bytes(text[addr:addr + 4], "little"), vram=addr,
                          category=rz.InstrCategory.R5900)


def opcode_name(text, addr):
    """The mnemonic of the instruction at ADDR. rabbitizer's R5900 table has no sqrt.s
    (it decodes 0x46000004-shaped words as a bare `c1`), though GCC emits it and ps2eeas
    pads it, so such a word is decoded again with the plain MIPS table."""
    name = decode(text, addr).getOpcodeName()
    if name == "c1":
        plain = rz.Instruction(int.from_bytes(text[addr:addr + 4], "little"), vram=addr)
        if plain.getOpcodeName() == "sqrt.s":
            return "sqrt.s"
    return name


def operands_of(text, addr):
    """The operands of the instruction at ADDR as text. sqrt.s is read from its bits: the R5900 encodes its source
    as ft (bits 16 to 20), where the plain MIPS table looks at fs."""
    if opcode_name(text, addr) == "sqrt.s":
        word = int.from_bytes(text[addr:addr + 4], "little")
        return f"$f{word >> 6 & 31}, $f{word >> 16 & 31}"
    parts = decode(text, addr).disassemble().split(None, 1)
    return parts[1] if len(parts) == 2 else ""


def reads_fpr(mnemonic: str, operands: str, reg: str) -> bool:
    """Does this instruction read FP register REG? Normally the first
    operand is the destination; compares, stores (swc1, or s.s as the
    compiler writes them), moves out of the FPU and the accumulator ops
    (adda.s ...) read all of theirs."""
    parts = [o.strip() for o in operands.split(",")]
    used = re.compile(re.escape(reg) + r"(?![0-9])")
    if (mnemonic.startswith("c.") or mnemonic in ("swc1", "s.s", "mfc1")
            or re.match(r"(adda|suba|mula|madda|msuba)\.s$", mnemonic)):
        return any(used.search(p) for p in parts)
    return any(used.search(p) for p in parts[1:])


def scan(start, size, text):
    """(backward, fp, moves) for one function: backward is [(target,
    branch)] for every backward branch in order; fp is [(address,
    needs_nop)] for every bc1 in order, needs_nop when the instruction
    before it is an FP compare; moves is the address of every instruction
    that reads the FP register an mtc1 right before it wrote (the mtc1
    not in a delay slot)."""
    backward, fp, moves = [], [], []
    prev = before = None
    for addr in range(start, start + size, 4):
        ins = decode(text, addr)
        name = ins.getOpcodeName()
        if name.startswith("bc1"):
            fp.append((addr, prev is not None and prev.getOpcodeName().startswith("c.")))
        if prev is not None and prev.getOpcodeName() == "mtc1" \
                and not (before is not None and (before.isBranch() or before.isJump())):
            reg = prev.disassemble().split(",")[-1].strip()
            if reads_fpr(opcode_name(text, addr), operands_of(text, addr), reg):
                moves.append(addr)
        if ins.isBranch():
            target = ins.getBranchVramGeneric()
            if target <= addr:
                backward.append((target, addr))
        before, prev = prev, ins
    return backward, fp, moves


def padded_moves(start, size, text, labels):
    """The readers of an mtc1 that stand on an 8-aligned label behind an alignment nop."""
    return [addr for addr in range(start + 8, start + size, 4)
            if addr in labels and addr % 8 == 0 and text[addr - 4:addr] == bytes(4)
            and after_move_hazard(start, addr, text)]


INSN_LINE = re.compile(r"^\s*([a-z][a-z0-9.]*)\s*(.*?)\s*(#.*)?$")

# Rule 4: the ops ps2eeas pads for the R5900 divide-unit erratum (measured: not div/divu/div1,
# mult, mul.s or madd.s).
DIV_OPS = ("div.s", "sqrt.s", "rsqrt.s", "vdiv", "vsqrt", "vrsqrt")
DIV_GAP = 2     # ps2eeas wants this many instructions between a barrier and a DIV op


# Rule 5: what ps2eeas puts in no delay slot and cc1 emits only from asm, and what has a slot.
VU0_OP = re.compile(r"^v(?!move\b)[a-z][a-z0-9]*(\.[xyzw]+)?$")
SLOT_OP = re.compile(r"^(b[a-z0-9]*|j|jr|jal|jalr)$")


def last_op(line, previous):
    """The mnemonic of the last instruction up to and with LINE, PREVIOUS being the one before it;
    None behind a label, which keeps GNU as from moving an instruction across it."""
    stripped = line.split("#")[0].strip()
    if not stripped or stripped.startswith("."):
        return None if stripped.endswith(":") else previous
    if stripped.endswith(":"):
        return None
    return stripped.split()[0]


def after_move_hazard(start, addr, text):
    """True when the instruction at ADDR reads the FP register that the mtc1 before it sets,
    with or without the assembler's hazard nop between them in this object. (An lwc1 has no
    hazard nop in retail: rule 3.)"""
    before = addr - 4
    if before > start and text[before:before + 4] == b"\0\0\0\0":
        before -= 4
    if before < start or opcode_name(text, before) != "mtc1":
        return False
    reg = decode(text, before).disassemble().split(",")[1].strip()
    return reads_fpr(opcode_name(text, addr), operands_of(text, addr), reg)


def div_padding(start, size, text, labels):
    """[(address, nops)] for every DIV op of one function, in order: the nops ps2eeas puts
    before it. A barrier is any label (a "possible branch destination", the function's own
    entry included) or the end of a B-type branch's delay slot (b, beq..., bal, bc1*, the
    likely forms; not j, jr, jal or jalr). An op k = 0 or 1 instructions after the nearest
    barrier gets DIV_GAP - k nops; one in a delay slot gets none (ps2eeas only warns).
    LABELS holds the label addresses of the first-pass object (assembled with -L).

    ps2eeas counts the nops it has just inserted: retail has `nop nop div.s div.s` 20 times
    and `nop nop div.s nop div.s` never, so nops added before an earlier op between the
    barrier and this one count as instructions. So does the hazard nop between an mtc1 and
    its reader: a label on the reader stands on that nop in ps2eeas (rule 3), while GNU as
    puts it behind. Retail has `mtc1; nop; X.s; div.s` with no nop before the div.s 11 times,
    with two 5 times (the div.s has a label of its own), with one never. An lwc1 has no such
    nop, so its labelled reader is one instruction and the div.s gets one nop (func_0048B1C8
    and its frontbin copy, the only two sites)."""
    out, added = [], {}
    for addr in range(start, start + size, 4):
        if opcode_name(text, addr) not in DIV_OPS:
            continue
        before = decode(text, addr - 4) if addr - 4 >= start else None
        if before is not None and (before.isBranch() or before.isJump()):
            out.append((addr, 0))
            continue
        k = None
        for dist in range(DIV_GAP):
            here = addr - 4 * dist
            if here < start:
                break
            if here in labels:
                k = dist + (dist > 0 and after_move_hazard(start, here, text))
                break
            branch = here - 8
            if branch >= start and decode(text, branch).isBranch():
                k = dist
                break
        need = 0
        if k is not None:
            barrier = addr - 4 * k          # first instruction after the barrier
            k += sum(n for a, n in added.items() if barrier <= a < addr)
            need = max(0, DIV_GAP - k)
        if need:
            added[addr] = need
        out.append((addr, need))
    return out


def div_sites(lines, start, end):
    """Source lines of the function's DIV ops, in order (compiled code writes them in
    reorder mode, one per line)."""
    sites = []
    for j in range(start, end):
        m = INSN_LINE.match(lines[j].strip())
        if m and not lines[j].strip().startswith(".") and m.group(1) in DIV_OPS:
            sites.append(j)
    return sites


def object_labels(obj_path):
    """{section index: set of addresses} of every symbol in an executable section: functions
    and, when the object was assembled with -L, the compiler's local labels ($L..., and -g's
    $LM line labels)."""
    labels = {}
    with open(obj_path, "rb") as stream:
        elf = ELFFile(stream)
        symtab = elf.get_section_by_name(".symtab")
        for symbol in symtab.iter_symbols() if symtab else ():
            shndx = symbol["st_shndx"]
            if not isinstance(shndx, int) or symbol["st_info"]["type"] in ("STT_SECTION", "STT_FILE"):
                continue
            if elf.get_section(shndx)["sh_flags"] & 0x4:   # SHF_EXECINSTR
                labels.setdefault(shndx, set()).add(symbol["st_value"])
    return labels


def follows_compare(lines, j):
    """True for a bc1 directly after a compare, without a join or explicit nop."""
    for k in range(j - 1, -1, -1):
        instruction = lines[k].split("#")[0].strip()
        if not instruction or instruction.startswith(".set"):
            continue
        return instruction.startswith("c.")
    return False


def gnu_padding(text, start, branch, lines, j):
    """Nops GNU as put right before the branch at BRANCH (source line J):
    the object's run of nops there, not counting a delay slot or anything
    before the branch's target (an alignment nop in front of a loop's
    label is not the loop's padding), less the nops the source itself
    writes there."""
    word = int.from_bytes(text[branch:branch + 4], "little")
    target = branch + 4 + (((word & 0xFFFF) ^ 0x8000) - 0x8000) * 4
    run, a = 0, branch - 4
    while a >= max(start, target) and text[a:a + 4] == b"\0\0\0\0":
        if a - 4 >= start:
            prev = decode(text, a - 4)
            if prev.isBranch() or prev.isJump():
                break
        run += 1
        a -= 4
    # A bc1's nop after its FP compare is the hazard nop (rule 2), which
    # ps2eeas has too.
    if run and a >= start and decode(text, branch).getOpcodeName().startswith("bc1") \
            and decode(text, a).getOpcodeName().startswith("c."):
        run -= 1
    written, k = 0, j - 1
    while k >= 0:
        stripped = lines[k].split("#")[0].strip()
        if not stripped or stripped.startswith(".") or stripped.endswith(":"):
            k -= 1
        elif stripped == "nop":
            written += 1
            k -= 1
        else:
            break
    return max(0, run - written)


REGS = {"$zero": 0, "$at": 1, "$gp": 28, "$sp": 29, "$fp": 30, "$ra": 31}
# op -> (primary opcode, operands: s = rs, t = rt, a digit = REGIMM's rt code)
BRANCHES = {
    "b": (0x04, ""), "beq": (0x04, "st"), "bne": (0x05, "st"),
    "beql": (0x14, "st"), "bnel": (0x15, "st"),
    "beqz": (0x04, "s"), "bnez": (0x05, "s"), "beqzl": (0x14, "s"), "bnezl": (0x15, "s"),
    "blez": (0x06, "s"), "bgtz": (0x07, "s"), "blezl": (0x16, "s"), "bgtzl": (0x17, "s"),
    "bltz": (0x01, "s0"), "bgez": (0x01, "s1"), "bltzl": (0x01, "s2"), "bgezl": (0x01, "s3"),
}


def branch_as_word(line):
    """LINE, a branch to a local label, as a `.word` that encodes it, or
    None for a form not handled here."""
    m = re.match(r"^(\s*)([a-z]+)\s+([^#]*?)\s*(#.*)?$", line.rstrip("\n"))
    if not m or m.group(2) not in BRANCHES:
        return None
    opcode, shape = BRANCHES[m.group(2)]
    ops = [o.strip() for o in m.group(3).split(",")]
    label, regs = ops[-1], ops[:-1]

    def reg(r):
        return REGS[r] if r in REGS else int(r[1:])
    word = opcode << 26
    if shape.startswith("s"):
        word |= reg(regs[0]) << 21
    if shape == "st":
        word |= reg(regs[1]) << 16
    elif shape[1:]:
        word |= int(shape[1:]) << 16
    return f"{m.group(1)}.word\t{word:#010x} | ((({label} - . - 4) >> 2) & 0xFFFF)\n"


EXTERN = re.compile(r"^\s*\.extern\s+(\w+)\s*,\s*(\d+)")
SMALL = 2           # -G2: an object this size or smaller is $gp-relative, one instruction


def small_symbols(lines):
    # cc.sh runs the small-data rewrite first. A local .sdata definition
    # stays bare when reached via $gp, but is renamed __lui otherwise.
    # PAL func_004F60A8 stores an li.s result directly into such a local.
    local = small_to_gas(lines)
    local.update(m[1] for line in lines if (m := EXTERN.match(line)) and int(m[2]) <= SMALL)
    return local


def macro_access(small, operands: str) -> bool:
    """A load or store to a bare symbol the assembler expands to `lui $at`
    plus the access (a global bigger than SMALL, or undeclared): the lui
    then sits between the mtc1 and the read, so there is no hazard. A
    $gp-relative one (an `__gp` alias, a small object) stays adjacent."""
    target = operands.split(",")[-1].strip()
    if "(" in target or not re.match(r"^[A-Za-z_][\w.]*(\s*[+-]\s*\w+)?$", target):
        return False
    sym = re.split(r"\s*[+-]", target)[0]
    if sym.endswith("__gp"):
        return False
    return sym not in small


def reorder_mode(line, reorder, stack):
    """Track .set directives both when finding hazards and when writing nops."""
    # abs_asm saves and restores the assembler mode. PAL L01_00598DF8
    # has the usual mtc1 / nop / cvt.s.w immediately after its .set pop.
    directive = line.split("#", 1)[0].split()
    if directive == [".set", "push"]:
        stack.append(reorder)
    elif directive == [".set", "pop"] and stack:
        return stack.pop()
    elif directive in ([".set", "noreorder"], [".set", "reorder"]):
        return directive[1] == "reorder"
    return reorder


def noreorder_entries(lines):
    """Entries enclosed in a file-level noreorder block, as emitted by ASM_FUNC.

    The PAL angle helpers keep mtc1 next to its reader. Their .set noreorder
    precedes .ent, so looking only inside the function loses the directive.
    Leave mixed-mode bodies to the normal source and object checks.
    """
    reorder, stack, entry = True, [], None
    result = set()
    for i, line in enumerate(lines):
        stripped = line.strip()
        if stripped.startswith(".set"):
            reorder = reorder_mode(stripped, reorder, stack)
            if reorder:
                entry = None
        elif re.match(r"^\.ent\s", stripped):
            entry = None if reorder else i
        elif re.match(r"^\.end\s", stripped) and entry is not None:
            result.add(entry)
            entry = None
    return result


def move_sites(lines, start, end, small=None):
    """Source lines that read the FP register a reorder-mode `mtc1`/`li.s`
    on the previous instruction line wrote; the nop goes before them. A
    macro access to a large global is not one (macro_access())."""
    sites, reorder, pending = [], True, None
    if small is None:
        small = small_symbols(lines)
    modes = []
    for j in range(start, end):
        stripped = lines[j].strip()
        if stripped.startswith(".set"):
            reorder = reorder_mode(stripped, reorder, modes)
            if stripped.split("#", 1)[0].split() in ([".set", "push"], [".set", "pop"]):
                continue  # no instruction between the move and the read
        if not stripped or stripped.startswith("#"):
            continue
        if stripped.split() in ([".set", "noat"], [".set", "at"]):
            continue        # around tools/ps2eeas_lis.py's $at sequences; no instruction
        if stripped.endswith(":") and not stripped.startswith("."):
            continue        # a label reached by fallthrough: the read after it still counts, as in scan()
        if stripped.startswith((".stabn", ".stabs", ".stabd")):
            continue        # -g's line notes emit no instruction
        if stripped.startswith((".p2align", ".align")):
            # A loop label's alignment. When it pads, the object has no adjacent pair there and
            # the source/object counts disagree, so the tool still refuses rather than guess.
            continue
        m = INSN_LINE.match(stripped)
        if not m or stripped.startswith("."):
            pending = None
            continue
        mnemonic, operands = m.group(1), m.group(2)
        if pending and reads_fpr(mnemonic, operands, pending) and not macro_access(small, operands):
            sites.append(j)
        pending = None
        # `li.s $2,1.0` puts the bits into a general register: a lui, no move to the FPU
        # (func_L05_004D0B70 passes 1.0 to its vector code that way).
        if reorder and (mnemonic == "mtc1" or mnemonic == "li.s" and re.match(r"\$f\d", operands)):
            pending = operands.split(",")[1 if mnemonic == "mtc1" else 0].strip()
    return sites


def main() -> None:
    src_path, obj_path, dst_path = sys.argv[1:4]
    div_rule = "--div" in sys.argv[4:]
    with open(src_path) as source:
        lines = source.readlines()
    with open(obj_path, "rb") as stream:
        funcs = {function.name: function for function in functions(ELFFile(stream)) if function.size}

    labels = object_labels(obj_path)
    small = small_symbols(lines)
    inserts = {}  # line index -> number of nops to put before it
    as_words = set()  # branch lines to write as .word (GNU as over-padded them)
    loops = fps = moves = divs = 0
    hand_written = noreorder_ranges()
    noreorder = noreorder_entries(lines)
    # Hand-written routines branch into each other: a later one may close its loop on a label
    # of an earlier one in the file (func_L00_00672068), which compiled code never does.
    earlier_labels = set()
    i = 0
    while i < len(lines):
        m = re.match(r"^\s*\.ent\s+(\S+)", lines[i])
        if not m or m.group(1) not in funcs:
            i += 1
            continue
        name = m.group(1)
        end = next(j for j in range(i, len(lines)) if re.match(rf"^\s*\.end\s+{re.escape(name)}\s*$", lines[j]))
        # Backward branches only: a loop closes backward, and the assembler's
        # own macro branches (the div-by-zero trap guard) all jump forward,
        # so pairing the backward ones keeps source and object one to one.
        # bc1 branches are never macro-generated, so all of them pair.
        seen, src_back, src_bc1 = set(earlier_labels) if i in noreorder else set(), [], []
        for j in range(i, end):
            lm = re.match(r"^\s*(\$L\w+|\.L\w+):", lines[j])
            if lm:
                seen.add(lm.group(1))
            if BC1_LINE.match(lines[j]):
                src_bc1.append(j)
            bm = BRANCH_LINE.match(lines[j])
            if bm and is_local_branch(bm.group(1), bm.group(2)) \
                    and bm.group(2).split(",")[-1].strip() in seen:
                src_back.append(j)
        if i in noreorder:
            earlier_labels |= seen
        function = funcs[name]
        text, start, size = function.section_data, function.start, function.size
        obj_back, obj_fp, obj_moves = scan(start, size, text)
        src_moves = move_sites(lines, i, end, small)
        vram = int(name[5:], 16) if re.fullmatch(r"func_[0-9A-Fa-f]{8}", name) else None
        if i in noreorder or (vram is not None and any(a <= vram < b for a, b in hand_written)):
            obj_moves, src_moves = [], []
        if len(obj_moves) != len(src_moves):
            # A loop label between the mtc1 and its reader, aligned with a nop in this object:
            # ps2eeas still puts the hazard nop behind the label (func_L04_00499778, 499ED0 and 49A000).
            padded = padded_moves(start, size, text, labels.get(function.section_index, set()))
            if len(obj_moves) + len(padded) == len(src_moves):
                obj_moves = sorted(obj_moves + padded)
        if len(obj_back) != len(src_back) or len(obj_fp) != len(src_bc1) \
                or len(obj_moves) != len(src_moves):
            sys.exit(f"ps2eeas_nops: {name}: object has {len(obj_back)} backward branches, "
                     f"{len(obj_fp)} bc1, {len(obj_moves)} mtc1 uses; source has "
                     f"{len(src_back)}, {len(src_bc1)}, {len(src_moves)} -- refusing to guess")
        fp_nops = [addr for addr, needs in obj_fp if needs] + obj_moves
        for (addr, needs), j in zip(obj_fp, src_bc1):
            if needs or label_index(lines, j) != j:
                # The hazard nop goes between the compare and the branch. In retail that is the
                # address the join label names (func_001492B8's `b` targets the nop and falls
                # through into `bc1tl`). GNU as binds a label after the nop it inserts for the
                # compare, so the nop has to be written BELOW the label, directly before the
                # branch: the label then names the nop. 18 retail functions have this shape.
                # With several labels in a row it goes below the last: all of retail's jumps to
                # the join name the nop (func_L41_00418CE8 has nine).
                inserts[j] = inserts.get(j, 0) + 1
                fps += 1
        for j in src_moves:
            inserts[j] = inserts.get(j, 0) + 1
            moves += 1
        if div_rule:
            obj_divs = div_padding(start, size, text, labels.get(function.section_index, set()))
            src_divs = div_sites(lines, i, end)
        else:
            obj_divs = src_divs = []
        if len(obj_divs) != len(src_divs):
            sys.exit(f"ps2eeas_nops: {name}: object has {len(obj_divs)} DIV ops, source has "
                     f"{len(src_divs)} -- refusing to guess")
        for (addr, need), j in zip(obj_divs, src_divs):
            # An mtc1 hazard nop written before the same line already separates it.
            need -= inserts.get(j, 0)
            if need > 0:
                inserts[j] = inserts.get(j, 0) + need
                divs += 1
        unpadded = False
        for (target, branch), j in zip(obj_back, src_back):
            span = (branch - target) // 4 + 1 + sum(1 for a in fp_nops if target <= a <= branch)
            gnu = gnu_padding(text, start, branch, lines, j)
            need = max(0, MIN_SPAN - (span - gnu))
            # Once one back edge is a .word, GNU as no longer sees a branch
            # there and moves its padding to the next back edge: to the same
            # label (PAL 00470C78) or to another (func_00441088's loops).
            # Keep all the later ones explicit in fully noreorder assembly, and
            # in compiled code each later one that needs padding of its own
            # (func_00511398).
            if gnu > need or (unpadded and (need or i in noreorder)):
                as_words.add(j)
                unpadded = True
                if need:
                    inserts[j] = inserts.get(j, 0) + need
                    loops += 1
            elif span < MIN_SPAN:
                # GNU as inserts a hazard nop after a reordered FP compare.
                # Writing any explicit loop padding before the bc1 replaces
                # that nop on the second pass. Keep the whole gap explicit.
                # A source nop or a join label already handled above does
                # not need another gap.
                replaces_hazard = (
                    j in src_bc1 and branch - target >= 8
                    and text[branch - 4:branch] == bytes(4)
                    and decode(text, branch - 8).getOpcodeName().startswith("c.")
                    and follows_compare(lines, j)
                )
                inserts[j] = inserts.get(j, 0) + MIN_SPAN - span + int(replaces_hazard)
                loops += 1
        i = end + 1

    out, reorder, modes = [], True, []
    slots, previous = 0, None
    for j, line in enumerate(lines):
        if j in inserts:
            nops = ["\tnop\n"] * inserts[j]
            if reorder:
                # Make the assembler keep them as written; the branch itself
                # stays in reorder mode.
                nops = ["\t.set\tnoreorder\n"] + nops + ["\t.set\treorder\n"]
            # Inside the compiler's own .set noreorder block (the usual case:
            # the branch and its delay slot are spelled out) plain nops keep
            # the branch and its delay slot exactly as they were.
            out += nops
        stripped = line.strip()
        if stripped.startswith(".set"):
            reorder = reorder_mode(stripped, reorder, modes)
        if j in as_words:
            word = branch_as_word(line)
            if word is not None and reorder:
                # In reorder mode the assembler fills the slot itself, so the
                # empty slot is written out (func_004E3038's five loops).
                word = f"\t.set\tnoreorder\n{word}\tnop\n\t.set\treorder\n"
            if word is None:
                sys.exit(f"ps2eeas_nops: {src_path}:{j + 1}: GNU as pads this branch more "
                         f"than ps2eeas did, and it cannot be written as a .word here: {stripped}")
            line = word
        elif reorder and j not in inserts and previous and VU0_OP.match(previous) \
                and SLOT_OP.match(op := last_op(line, None) or "") and op != "break":
            line = f"\t.set\tnoreorder\n{line}\tnop\n\t.set\treorder\n"
            slots += 1
        previous = last_op(lines[j], previous)
        out.append(line)
    with open(dst_path, "w") as destination:
        destination.writelines(out)
    print(f"ps2eeas_nops: padded {loops} short loop(s), {fps} FP compare(s), "
          f"{moves} mtc1 use(s), {divs} DIV op(s), {slots} VU0 slot(s), unpadded {len(as_words)} branch(es) "
          f"{src_path} -> {dst_path}")


if __name__ == "__main__":
    main()
