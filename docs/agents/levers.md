# Levers

What tends to make a function match. These came out of the work so far; add
yours here. The compiler and its flags are in [`toolchain.md`](../build/toolchain.md).

- **`do { ... } while (0)` as a reference weight**: global allocation ranks a
  value by `refs * floor_log2(refs) / live_length`, with each reference
  weighted by loop depth, so wrapping the statements that use a value in
  `do { } while (0)` (nested for more) raises its priority for a callee-saved
  register. Allowed, as in rac3-decomp, when plain wording cannot give
  retail's allocation (`func_L00_00721688`: the menu global needs about eight
  weighted references to take `$s0` from the argument).
- **Hand-written functions**: `ASM_FUNC(name, "...")` from `include/asm_func.h`
  when retail shows the function was assembly (see CONTRIBUTING.md).
- **`volatile`** describes memory that hardware, DMA or an interrupt handler
  writes: on a named declaration, with a comment that says who writes it.
- **`FAKEMATCH`**: a branch or store that leaves no code, a no-op expression or,
  last of all, a register pin or empty barrier may close a function when every
  honest form has failed. Mark it `/* FAKEMATCH: what it does and why */` and run
  `python3 tools/fakematch.py --write` (CONTRIBUTING.md, "Build fidelity").
- **Not allowed in matched C**: any other `volatile`, inline assembly for ordinary EE
  instructions (`__asm__`, `asm`), unmarked register pins and barriers, `#define` aliases
  that rename a global or an address, and hardcoded addresses
  (`*(u32 *)0x0021DDB8`, `((void (*)(void))0x00123450)()`), except an EE
  hardware register or the scratchpad: `*(volatile u32 *)0x1000F520`
  ([`CONTRIBUTING.md`](../../CONTRIBUTING.md), "Build fidelity"). A function that
  only matches with one of them is not matched: it stays in `nonmatching/`
  ([`nonmatching.md`](../contributing/nonmatching.md)). The exceptions, as in
  rac3-decomp, are the helpers in `include/vu0.h`, VU0 code and the DNAS
  library's stubs in `include/dnas.h` ([`dnas.md`](../build/dnas.md);
  [CONTRIBUTING.md](../../CONTRIBUTING.md#build-fidelity), and below).
- **Globals read with `lui`/`lw`** (not through `$gp`): declare them without a
  size so the compiler keeps them out of small data, and index them where
  they are used:
  ```c
  extern s32 D_00221ED8[];
  ... D_00221ED8[0] ...
  ```
  (never a `#define D_00221ED8 (D_00221ED8_[0])` alias), and add `/* cflags: -mno-split-addresses */` if the destination register is the
  `lui` temporary in retail.
- **`-G8`**: variables of up to 8 bytes are plain `extern` declarations when
  retail reaches them with `lui` (the destination register as temporary)
  and through `$gp` only in delay slots; reached through `$gp` elsewhere,
  they are defined above the function in the same file (`s32 D_x = 0;`).
  Retail's assembler only took data it had already seen for small
  (`tools/ps2eeas_sdata.py`).
- **A small table whose `lui`/`addiu` are adjacent**: when retail builds a
  table's address with `lui` and `addiu` back to back, rebuilt at each use,
  and schedules other work (an index `sll`) ahead of them, declare the table
  with a size of 8 bytes or less: `extern s32 D_00222148[2];` with
  `D_00222148[a0] = -1;`, or a scalar indexed through its address
  (`(&D_00222148)[a0]`). GCC then emits one `la` macro, a single insn to its
  scheduler, which the assembler step expands to the adjacent pair. Unsized,
  the split `%hi`/`%lo` pair is scheduled ahead of the `sll`
  (`func_L00_0059AA78`; the same rule is in rac3-decomp's matching patterns).
- **Hardware registers** (0x10000000 and up, the 0x70000000 scratchpad, the
  uncached 0xB0000000 range): retail builds their addresses as constants
  (`lui`/`ori`, then an access at offset 0), which only a cast of the number
  gives. A global named by its address (`extern u32 D_1000F520;`) compiles to
  `lui`/`%lo` instead and does not match (checked on 13 functions), so a
  function that touches registers that way stays in `nonmatching/`.
- **Array indexing**: `p = array + i` and `array[i].field` give different
  register orders; `*(T *)((u32)p + (i << 2))` differs again. Try them all.
- **Return values**: `return x == -1 ? 0 : x;` often matches where a temporary
  holding `~x` does not.
- **Parameter types**: an `s8` compared with `-1` adds sign extensions retail does
  not have; use `s32`.
- **Calls with unknown arguments**: a decompiler may pass a leftover register as
  an argument; if retail does not set it, declare the callee without parameters.
- **Not your fault**: a nop after `mtc1` or a loop padded to a minimum length
  is added by `tools/cc.sh`; if it is missing or extra for one function, the rule
  in `tools/ps2eeas_nops.py` needs refining, not the C.
- **Files built without `-fopt-stack`**: if a prologue saves a callee-saved
  register with `sq`/`lq` in a 16-byte slot (`sq $s0, 0x10($sp)`, `sd $ra, 0($sp)`,
  frame `0x20`) while the rest of the image uses compact 8-byte `sd` slots, the
  original file was compiled without the flag. Start the file with
  `/* cflags: -fno-opt-stack */`. 223 of the functions still in
  `asm/nonmatchings/` have those saves.
- **`div` with a zero check**: `beql $x, $zero, .+8` / `break 0, 7` after a
  `div` means the file kept the default `-mcheck-zero-division`; the build passes
  `-mno-check-zero-division`, so add `/* cflags: -mcheck-zero-division */`.
  59 of the functions still in `asm/nonmatchings/` have that pair.
- **Empty delay slots**: retail's `...; sw $x, 0x36($a0); jr $ra; nop` — the
  last instruction before the jump, with a `nop` in its slot — means the file was
  built with `-fno-delayed-branch`; add `/* cflags: -fno-delayed-branch */`.
  Only where retail fills **no** slot anywhere in the function: with a loop the
  flag nops every back edge and regresses.
- **Address materialisation**: `lui $s0,%hi` + `addiu $s0,$s0,%lo` (the
  destination as its own temporary) is the non-split form and needs
  `-mno-split-addresses`; the default splits it (`lui $v1,%hi` +
  `addiu $a2,$v1,%lo`). When both appear, go by the register **reused across a
  call**. Related: byte-offset stores into a global (`*(s32 *)(G + 0x8)`) make
  GCC split the base and re-add `%lo` at the tail — a local `s32 *` into an
  `s32[]` (`p[2] = 0;`) keeps it in one register.
- **Modules built with Sony's EE GCC (`@ee29`, `@ee296`)**: much of
  `l00_multiplayer_menu` (446 files) starts with `/* cflags: @ee29 -O2 -G0 */`
  ([`toolchain.md`](../build/toolchain.md#sony-ee-gcc-29-route-for-whole-file-builds)).
  Use the route the neighbouring files use; a 16-byte save slot with `$ra`
  restored first is its frame. Some of these files also need
  `-fno-strict-aliasing` (95 merged files carry it, nearly all on these
  routes): when a candidate is a few bytes short because a store or load
  moved across an access of another type, add it to the line
  (`/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */`;
  `func_L00_005390E0` and `func_L00_00545EA8` matched only with it).
  When such a candidate differs from retail only at a `jr`/`jal` whose delay
  slot retail fills (ours: the instruction before the jump, then `nop`), add
  `@eeas` (`/* cflags: @ee29 @eeas -O2 -G0 */`): Sony's assembler fills that
  slot where SN's does not
  ([`toolchain.md`](../build/toolchain.md#sonys-assembler-eeas);
  `func_L00_00535F10`, `func_L00_00535538`).

## Vector-library asm helpers

Some instructions in retail cannot come out of SN GCC 2.95.3 from C. The
vector library had them as small asm helpers, and `include/vu0.h` has those
helpers, each with its evidence. Include the header and use the helper by
name; never write your own `__asm__` for them.

| Retail | Plain C gives | Use |
|---|---|---|
| `sq $zero, off($x)` | `por` + `sq` from a register | `qzero(p + off)` |
| `sq $zero, off($x)` kept before a later word store to the same object | `qzero` lets the scheduler move the word store first | `qzero_f4(p + off)` |
| `mtc1 $v, $f` (x lane of `vu0_q`) | `(s32)v` adds `dsll32`/`dsra32`; union spills via `sq`/`lwc1` | `vec_x(v)` |
| `prot3w $t, $v; mtc1 $t, $f` (y lane of `vu0_q`) | shifts/masks or stack spills | `vec_y(v)` |
| `pextuw $t, $zero, $v; mtc1 $t, $f` (z lane of `vu0_q`) | shifts/masks or stack spills | `vec_z(v)` |
| `pextlw $d, $a, $b` | `__builtin_pextlw` adds `por` copies for two `u64` inputs | `pextlw_asm(a, b)` |
| `pcpyld $d, $hi, $lo` | `__builtin_pcpyld(v, 0)` builds zero in a register | `pcpyld_asm(hi, lo)` |
| `plzcw $d, $s` (as `30 - plzcw(n)`, a log2) | `__builtin_plzcw` on 128 bits adds `por` and a sign extension | `plzcw_asm(n)` |
| `blezl $x, 1f` + `sub $x, $zero, $x` (integer abs) | `bltzl` + `negu` (the `abs()` builtin) | `abs_asm(x)` |
| PAL: `pcpyud $t, $v, $v; prot3w $s, $t; mtc1 $s, $f` (w lane of `vu0_q`) | union spills via `sq`/`lwc1`; `vec_y`-style code swaps the two scratch registers | `vec_w(v)` |
| PAL: `vsqrt Q, $vfNx; sqc2; vwaitq; vaddq.x` that keeps the squared vector's YZW lanes | `vu0_sqrt_x` reuses the sum | `vu0_length_x(saved, sum, squared)` |
| PAL: `li $a, 0; li $b, 0; pextlw` (two separate zero loads) | two `pextlw_asm(0, 0)` are folded into one | `vu0_xy_zero()` |
| PAL: `li $t, z; pextlw $d, $zero, $t` (constant Z, W = 0) | `vu0_pair` shares a `daddu`; `vu0_bits(0.0f)` adds a COP1 transfer | `vu0_zw_const(z_word)` |
| PAL: `lui`/`lui`/`pextlw` for two constant float words, high word first | `vu0_pair` shares one `lui` and emits `daddu` for a zero lane | `vu0_pair_const(lo_word, hi_word)` |
| PAL: `abs.s $d, $s` outside the `jr` delay slot | `fabsf` puts `abs.s` in the `jr` slot; `x < 0 ? -x : x` gives a compare and a branch | `fabs_asm(x)` |
| PAL: `cvt.w.s $f, $f; cvt.s.w $f, $f` in place | `(f32)(s32)x` adds `mfc1`/`mtc1` | `trunc_float_asm(x)` |

To pack four signed words in order from low to high, use
`pcpyld_asm(pextlw_asm(w, z), pextlw_asm(y, x))`. Either helper accepts
literal zero for `$zero`. These forms keep the MMI instruction out of delay
slots. `pcpyud` appears only inside `vec_w`; other MMI instructions such as
`pexew` have no helper yet. The PAL rows' counts and compiler tests are in
`include/vu0.h`, next to each helper.

- A file uses a helper at all of its sites or none.
- A helper fits only where retail's use fits its evidence. Retail has
  `sq $zero` in a branch delay slot in three compiled functions
  (`func_0046D860`, `func_00512940`, `func_L01_00430D08`); `qzero` never
  lands in a slot, so it is not the form there.
- A new helper needs the same evidence as the ones there: the count in
  retail, where it is placed, and a compiler test showing C cannot produce
  it. Add it to `include/vu0.h` with that evidence, in its own commit.
- spimdisasm marks a function "Handwritten function" for some patterns, and
  is sometimes wrong: `func_00161890` is marked yet has an exact C match. The
  mark is a lead, not proof.


## Findings from the large functions

Each line starts with what the listing shows. They come from exact functions; the compiler's dumps (`-dg`, `-dL`, `-dS`, `-dG`) gave
the cause.

### Which flags

- **Every `$s` register saved with `sq`, and the function reads or passes arguments on the stack**: `@stackargs` with `STACK_ARGS` on the
  prototype ([`toolchain.md`](../build/toolchain.md)); leave `-fno-opt-stack` out then. The moves in front of a call also show
  where the floats stand between the integers of the callee's prototype, and that order decides the prologue.
- **Loop constants hoisted that yours leaves in the loop, or the other way round**: `-mvu0-use-vf0-vfN` raises the loop pass's threshold
  (64 + N), also in files without vector code. When a high N hoists too much in another loop, take the lower N of the neighbouring files
  and make the first loop shorter.
- **`fixed or forbidden register was spilled`, or a vector in a spill slot that the disc keeps in a register**: give N as the highest
  `$vf` of the listing, or one more.
- **Two nops in front of `vrsqrt` or a division**: `@divpad`.
- **`-fno-rerun-loop-opt`** where the second loop pass hoists something that the disc keeps in place.

### Loads and stores

- **A load waits for a store that it cannot alias**: its pointer variable is set twice in the function (a parameter that is used again
  further down). A pointer set once has a known base, and the scheduler lets the load pass.
- **A global's load stays behind stores through a pointer but is one instruction pair**: `extern struct { s32 v; } D;`. A plain scalar
  passes the stores, an unsized array splits its `lui` off.
- **A load in front of a branch with an empty slot**: the read is a header helper (`vu0_load_f`, `vu0_lane_at`): an asm never goes into a slot.
- **A global quadword that is only an argument, `lui` and `addiu` side by side**: declare it with a small size
  (`extern s32 D[2];`, read as `*(vu0_q *)D`).
- **A table built in one stack slot and copied to the next**: a compound literal, `ids = (Ids){ a, b, ... };`.
- **An address made again at each use** (`addu` each time): write `D[index].field` out every time instead of keeping an entry pointer.
- **A second counter that starts as a copy of the first one's zero**: the counter is set to 0 twice, in its declaration and in the `for`.

### Blocks and branches

- **A dead `li` or load in front of code that reads a field again**: a test whose arm only sets a local that nothing reads. Flow deletes the
  assignment, jump2 the branch, and the constant stays. Look for the statement in the other games first; mark it `FAKEMATCH`.
- **The same statement in several arms**: when arms load two operands in different orders and share only the operation behind them, the
  whole statement stands in every arm.
- **A constant argument that is not hoisted out of a loop although the disc has it in `$f2x`**: the loop came in through an inline. Write it
  into the function's body.
- **Two pointers in swapped registers**: local allocation ranks references against life. Look for one more or one less use, a copy that a
  helper makes, or a `do { } while (0)` in front of the block, before anything else.
- **`v0` and `v1` swapped round a call through a pointer**: the function type returns a value, also when nobody reads it.

### Spill slots in another order

GCSE numbers the values it shares by the hash of their expression modulo its table size, and the slots follow that order. The table size
grows with the instructions in front of the pass, about 1 for every 2. So a swapped pair of slots means that an inline is missing or too
many, most often one that writes to a local of its caller by address. Work the size out from the disc's order instead of trying forms.
The hash of an asm holds its file and line: a helper that is a macro (`vu0_clear_here`) takes those of its use. Do not fill the count up
with arithmetic or with helpers that only copy: such matches are refused (CONTRIBUTING.md).

### Vectors

- **ACC steps that stay though nothing reads the result**: `include/vu0_acc.h` in place of `vu0.h`.
- **The root of 2 kept in a register that is saved with `sq`**: `register_precision` on the prototype, with its `FAKEMATCH` comment.
- **`pcpyld` in front of the first `vmaddz` of a normalise**: `vu0_normalize_slot`.
- **`vmove` of a vector that every copy form merges**: a store to the stack stands between the two reads of the source.
- **`lqc2 a; vmove b,a` where yours has `lqc2 b; vmove a,b`**: some statement stood between the load and the copy.
- **Two lanes read from one program call**: one `vf15` variable for the whole block, not one in each inline.
- **A lane picked by its number**: `vu0_lane_by`. **A lane that the disc reads again at each use**: `vec_x_here`.

### Working order

- Port from a matched sibling before anything else: its structs, inlines and case bodies carry over, and a 4 KB function followed in about an
  hour that way. Then rac3's and rac2's version of the same routine.
- A match that names other callees or other global values than the disc is not one: compare both, and give globals that the file
  defines the disc's values.
- When the last words differ only in the slots, check the function at its real path: file name and line take part in the hash.
