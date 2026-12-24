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

