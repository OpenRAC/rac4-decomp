## Contributing

The full procedure is in [`docs/contributing/workflow.md`](docs/contributing/workflow.md). In short:

1. Pick a function. `config/functions.tsv` and `config/overlay_functions.tsv`
   list every function with its size; small ones without data tables are a
   good start. Before decompiling, check whether it is library code with an
   open-source original (see Sources below).
2. Get a starting point with
   [m2c](https://github.com/matt-kempster/m2c):
   `venv/bin/python tools/ext/m2c/m2c.py -t mipsee-gcc-c asm/nonmatchings/.../func_XXXXXXXX.s`.
   For small functions, `tools/auto_structs.py` drafts and checks them in bulk.
3. Iterate. `venv/bin/python tools/try_func.py func_XXXXXXXX c1.c c2.c ...`
   compiles each candidate through the real pipeline and says `EXACT` or
   how many bytes are off, in seconds, without touching `src/`.
   [`docs/agents/levers.md`](docs/agents/levers.md) lists what makes functions match.
   For register or order near misses, [`docs/contributing/permuter.md`](docs/contributing/permuter.md).
   When it matches, put the C in its file under `src/`
   ([`docs/contributing/workflow.md`](docs/contributing/workflow.md) says which).
4. Build (`bash tools/build.sh`) and verify with
   `venv/bin/python tools/audit_matches.py`. A function that does
   not match yet goes to `nonmatching/`
   ([`docs/contributing/nonmatching.md`](docs/contributing/nonmatching.md)), never into `src/`.
5. Run the full build with `bash tools/build_all.sh` on Windows Git Bash or
   `bash tools/docker/run.sh bash tools/build_all.sh` on Linux/macOS. It builds
   game C, libgcc and libm and regenerates both maps and progress reports.
   Commit the generated files with your source; CI fails if a report is stale.

The full build needs both versions' dumps and the one-time newlib header setup
(`bash tools/get_newlib.sh`). Keep `build.sh` for faster C-only iterations;
still audit new relocation bindings separately (see
[`docs/contributing/workflow.md`](docs/contributing/workflow.md)).

On macOS and Linux, prefix the build commands with `bash tools/docker/run.sh`.
m2c and asm-differ are used from local clones (not vendored):

```
git clone https://github.com/matt-kempster/m2c tools/ext/m2c
git clone https://github.com/simonlindholm/asm-differ tools/ext/asm-differ
```

## Build fidelity

The build uses retail's own compiler and reproduces only what SN's assembler
did to its output ([`docs/build/toolchain.md`](docs/build/toolchain.md)); Sony's
library code (`@ee29`, `@ee296` files) may instead be assembled with Sony's own
assembler (`@eeas`, see that page), as retail's was. So:

- never add a step that changes the compiler's output to make a function
  match; a function that only matches that way is not matched. The one step of that kind is
  Sony's own: its tool encrypted 183 blocks of the DNAS library in the compiled objects before they
  were linked, and `tools/dnas.py` does the same
  ([`docs/build/dnas.md`](docs/build/dnas.md)), only to blocks the C marks with `include/dnas.h`;
- options apply to whole source files (a `/* cflags: ... */` first line), never
  to one function: GCC 2.95 takes them per translation unit;
- if one function's nops differ from retail, refine the rule in
  `tools/ps2eeas_nops.py` with evidence from retail, not the C;
- matched C is plain C: no inline assembly for ordinary EE
  instructions, no register pins, no barriers, no `#define` that renames a
  global or an address, and no hardcoded addresses (a number cast to a
  pointer). The exceptions below are rac3-decomp's; a function that only
  matches with anything else stays in
  `nonmatching/` ([`docs/agents/levers.md`](docs/agents/levers.md)).
  The readable names of `include/names/` are no such aliases: the headers are
  generated from one table, `config/names.tsv`, and the tools read them
  ([`docs/contributing/names.md`](docs/contributing/names.md)).
  `volatile` stands only where it describes the memory: hardware registers
  and memory that the IOP, DMA or an interrupt handler writes, on a named
  declaration with a comment that says who writes it,
  `/* volatile: the timer interrupt handler */`. It is never a cast on game
  data and never a way to steer the compiler.
  The EE's hardware registers
  (`0x1000xxxx`, the GS's at `0x1200xxxx`), the VUs' memory (`0x1100xxxx`) and the scratchpad (`0x70000000` to `0x70003FFF`) are read
  and written at their literal address, `*(volatile u32 *)0x1000F520`.
  Retail builds these addresses as constants (`lui`, `ori`), which a named
  `extern` cannot give, and `volatile` describes that memory. The scratchpad
  is ordinary memory, so a plain pointer to it is right too,
  `(u16 *)0x70003000`;
  Inline assembly is allowed in these cases only, following rac3-decomp:
  - **the vector-library helpers in [`include/vu0.h`](include/vu0.h)**
    (`qzero`, `qzero_f4`, `vec_x`, `vec_y`, `vec_z`, `pextlw_asm`,
    `pcpyld_asm`, `plzcw_asm`, `abs_asm`, `dist2_asm`, `vu0_word`,
    `vu0_move_x`, `vu0_float_x`, `vu0_const_x`, `vu0_load_x`, `vu0_w_bits`,
    and for PAL `vec_w`,
    `vu0_length_x`, `vu0_xy_zero`, `vu0_zw_const`, `vu0_pair_const`,
    `fabs_asm`, `trunc_float_asm`). These are small
    macros/inlines for instructions that retail proves were asm in the original: the compiler
    cannot emit the instruction, or cannot place it the way retail does.
    Each is defined once there with its evidence, and a file uses a helper
    at all of its sites or none. A new helper needs the same evidence
    (retail counts and a compiler test, written in the header);
  - **the constant registers in [`include/vu0_fixed.h`](include/vu0_fixed.h)**
    (`qzero_r`, `vu0_zero_r`, `vu0_unit_r`, `vu0_store_unit`): `$0` and `VF0`
    cannot be written and are never allocated, so naming them pins no
    variable. Only that header names them;
  - **the ordering, interrupt and system register instructions in
    [`include/cpu.h`](include/cpu.h)** (`CpuSync`, `CpuSyncP`, `CpuEnableInt`,
    `CpuDisableInt`, `CpuGetStatus`, `CpuGetCount`), only where the disc has
    the instruction, and the helpers there that read and switch `$gp`
    (`CpuGetGp`, `CpuGp`, `CpuSwapGp`, `CpuStoreGp`, `CpuLoadGp`,
    `CpuSetGp`), in Sony's library code;
  - **VU0 code**: the macro-mode/COP2 instructions the compiler cannot emit
    (`lqc2`, `sqc2`, `vadd*`, `vsub*`, `vmul*`, `vmadd*`, `vdiv`, `vsqrt`,
    `qmfc2`/`qmtc2`, `ctc2`/`cfc2`, `vcallms`, ...). Write them the way the
    original plausibly had them: one asm block per VU0 sequence with real
    operands and clobbers, or a shared helper in `include/vu0.h`.
  - **hand-written functions**: a function that was assembly in the
    original is written with `ASM_FUNC` ([`include/asm_func.h`](include/asm_func.h)),
    its instructions as retail has them. Only with retail evidence that it
    was not compiled (instructions SN GCC never emits, no compiler prologue,
    a hand-written twin in rac3-decomp) and a note saying so above it;
  - **the DNAS library's stubs in [`include/dnas.h`](include/dnas.h)**: `DNAS_BEGIN`, `DNAS_END` and
    `DNAS_END_ONCE` around the blocks of Sony's DNAS client library that the discs store
    encrypted ([`docs/build/dnas.md`](docs/build/dnas.md)). The stub's test, loads and call are C; only its two
    address loads and the `b`, filler words and record between the stub and the block are asm. Use
    them only where the disc has the stub, with the function's own name and the block's number.
    `DNAS_STRING("text")` and `DNAS_BYTES(var, bytes...)` are the text and the binary tables stored
    inside such a block: only between a block's `DNAS_BEGIN` and its end, only where the
    decrypted block has that sequence, with one string literal (no `%`) or with byte constants.
    The macros are written in that one header and never copied into a source file, and the random words
    of a block are never written in C: the build takes them from the disc's table.

  `do { ... } while (0)` around statements is allowed, as in rac3-decomp: it
  is plain C, and it raises the reference weight of the values used inside it
  in register allocation (rac3-decomp's Matching-Patterns, "`do { } while (0)`
  as a lever"). Use it only where plain C wording cannot give retail's
  allocation, and say so in the pull request.

  A local vector may be read before it is set (`v = vu0_set_xyz(v, ...)` keeps a
  `w` that nobody wrote) only where the disc reads the same unset register or
  stack slot, with a comment above the function that names the variable.

  Code that the authors cannot have written that way, but that nothing else
  replaces, is marked `/* FAKEMATCH: what it does and why */` on its line or
  right above, and listed in `config/fakematch.tsv`
  (`python3 tools/fakematch.py --write`): a branch or store that leaves no
  code, a no-op expression, a stand-in operand. Register pins and empty
  `__asm__ volatile("")` barriers are the last resort, for a function that
  every other form has failed on. Without the mark they are refused, and an
  asm block for ordinary instructions is refused always. So is arithmetic
  that only fills up a loop for the compiler to count (`x = x * x * x * ...`).
  `__attribute__((register_precision(REG, 128)))` on a prototype, marked the
  same way, is for functions whose listing saves with `sq` a register that
  holds a 32-bit value (the word of the root of 2). A function that takes
  arguments on the stack uses `STACK_ARGS` with `@stackargs` instead
  (docs/build/toolchain.md).

The check is not link-time yet: `tools/audit_matches.py` masks the fields the
compiled object relocates (constants and offsets must equal retail), so a
function that calls or reads the wrong symbol can still pass.
`tools/audit_relocs.py` checks where the relocations of every exact function
point; it must report 0 mismatches.

## Sources

C here is reconstructed from the retail executable's own code. Allowed
as references:

- the retail binary (our assembly, m2c), and SDK library *binaries* the
  toolchain ships (`.a` archives: their code and symbol names, used the same
  way as the retail binary);
- open-source code under its own license: newlib, libgcc/GCC, and
  anything else whose license permits it, credited in
  `THIRD_PARTY_NOTICES.md`;
- other public decompilations of the engine family (rac1-decomp, the Up Your
  Arsenal decomp), credited, and public hardware documentation.

**Never** use Sony's SDK source, sample code or headers, or any leaked or
NDA material. Not as code, not as types or macros, not as a reference
to check a match against. Every name in `src/` is your own work
([`LEGAL.md`](LEGAL.md)).

## Commits and pull requests

- One open match pull request per contributor at a time: keep adding commits to it rather than
  opening one per small set of matches (AGENTS.md, "Pull requests: batch your matches").
- Commits cluster related matches (a family of twins, one file, one level), 10 or more functions
  each where possible; a tool change is its own commit. Prioritise clusters of 10+ when choosing
  what to match.
- Run `python3 tools/check_repository.py`, the build, both audits and `tools/progress.py --check` (and `--version pal --check`) before
  pushing.
- Commit messages: a short summary line, then an optional body. Add
  `Co-Authored-By:` for anyone (or any tool) who helped, and nothing else
  tool-specific: no session links.
- Never commit retail data: `asm/`, `assets/`, `baserom/`, `build/`, `venv/`,
  `toolchain/` and `private/` are ignored by git. There is one exception: the two tables
  `config/us/dnas_blocks.tsv` and `config/pal/dnas_blocks.tsv`, fifteen words per encrypted DNAS block
  that Sony's tool drew at random and no source can produce
  ([`docs/build/dnas.md`](docs/build/dnas.md)). Never a block's decrypted or encrypted code, nor a key table.
- CI (Crow, `.crow/`) runs `tools/check_repository.py` and checks both reports (`progress/report.json` for SCUS_974.65,
  `progress/pal/report.json` for SCES_532.85) and puts them on the `progress` branch for
  [ByteMatch](https://bytematch.dev/OpenRAC/rac4-decomp).
  It cannot build the game, so the report is generated on your machine.

For LLM agents, [`docs/agents/agent-workflow.md`](docs/agents/agent-workflow.md) describes
how work is split between models.
