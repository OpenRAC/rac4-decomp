# Toolchain

What builds the code and why: the compiler and its flags, how `tools/cc.sh`
turns a C file into an object, and how the libraries are rebuilt. How the
retail executable itself is laid out is in [`packed-executable.md`](packed-executable.md).

## Where the binaries come from

The compilers are third-party mirrors of commercial software and are never
committed (`toolchain/` is ignored):

```
git clone https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01 toolchain/sn-prodg-3.01
git clone https://github.com/AngheloAlf/sce_ps2_sdk_24 toolchain/sn-prodg-24
```

They are 32-bit Windows programs. On Windows they run natively (Git Bash); on
Linux and macOS through Wine in a container (see the end of this file).

## Compiler and flags

**SN GCC 2.95.3 v1.36** (`ee-gcc2953.exe` from the ProDG 3.01 mirror), flags

```
-O2 -G8 -fopt-stack -mno-check-zero-division
```

plus `-mno-split-addresses` for some files (a source file says so with
`/* cflags: -mno-split-addresses */` on its first line; `tools/build.sh` reads it).

How it was found. Five small functions whose C is certain from the assembly
were compiled with every compiler in the mirrors and compared with retail
(exact matches out of 5 / same size out of 5):

| Compiler | `-O2` | Notes |
|---|---|---|
| **SN GCC 2.95.3 v1.36** (`sn-prodg-3.01` `ee-gcc2953.exe`) | **4 / 5**, 5 / 5 | the remaining function differed in one register |
| Sony 2.9-ee-991111 (`ee-gcc.exe`) | 3 / 5, 4 / 5 | wrong code for one function |
| SN 1.14 (`sn-prodg-24` `ee-gcc2953.exe`) | 1 / 5, 5 / 5 | |
| SN 2.74 (`ee-gcc295.exe`) | 1 / 5, 5 / 5 | |

The Up Your Arsenal decomp reports the same compiler (its
`compiler_matrix_findings.md`), and also supplied the flags below.

- **`-fopt-stack`** (SN only): retail saves callee-saved registers with `sd`/`ld`
  in compact 8-byte slots (`s0` at 0, `s1` at 8, `ra` at 0x10). Without the flag
  the compiler emits `sq`/`lq` pairs in 16-byte slots, and every function that
  saves two or more registers fails.
- **`-G8`**: of retail's `$gp`-relative accesses, 1,799 are `lw`, 917 `sw`, 330
  `lwc1` and 18 are 8-byte `ld`/`sd`, so the small-data threshold is 8. Globals
  that retail reads with `lui`/`lw` are declared without a size
  (`extern T x[];`, used as `x[0]`; never a `#define` alias) so the compiler
  does not put them in `.sdata`.
- **`-mno-split-addresses`**: makes the compiler emit a global access as one
  assembler macro, and the assembler then uses the destination register as the
  temporary (`lui $a0; lw $a0, lo($a0)`). Without it the compiler splits the
  access itself and picks another register. Which files need it differs (the Up
  Your Arsenal decomp reports the same, in runs of consecutive functions).
- **`-mno-check-zero-division`**: no `break 7` after `div` (not yet needed here).

Source-level findings: a counter that retail reloads from memory needs a
call or a store through a pointer between the reads (`volatile` is not allowed
in matched C, nor are inline assembly outside the `include/vu0.h` helpers
and VU0 code, `#define` aliases or hardcoded addresses:
[`levers.md`](../agents/levers.md)); `p = array + i` gives a different register order than
`array[i].field`; an `s8` parameter compared with -1 adds sign extensions that
retail does not have (use `s32`).

## What happens to each object (`tools/cc.sh`)

`tools/build.sh` compiles every `src/**/*.c` (except the libraries) into
`build/obj/` through `tools/cc.sh`, which reproduces what SN's assembler does
because that assembler is not usable here:

1. compile to assembly (`-S`);
2. `tools/ps2eeas_dli.py`: expand 64-bit constants the way SN's assembler does;
3. `tools/ps2eeas_lis.py`: expand float constants (`li.s`) the way SN's
   assembler does (below);
4. `tools/ps2eeas_sdata.py`: reach each small global through `$gp` or with
   `lui` where SN's assembler does (below);
5. assemble once with the compiler driver's GNU `as`;
6. `tools/ps2eeas_nops.py`: add the nops SN's assembler adds (it pads short
   loops, and puts a nop after an `mtc1` whose result is read next, and between
   a float compare and its `bc1`);
7. assemble again.

A source file can add compiler flags on its first line:

```c
/* cflags: -mno-split-addresses */
```

Options apply to the whole file, never to one function: GCC 2.95 takes them per
translation unit. If one function needs other flags, it goes in a file of its
own.

On the SN route, explicit `-Wa,...` options are also forwarded, unchanged,
to both assembler driver invocations. Other compiler options, including
the compiler's `-G` setting, retain their existing routing. For example,
`/* cflags: -Wa,-G0 */` disables assembler literal-pool loads for a whole
translation unit; this is verified for the global-free `0014C368` and
`0014DE80` units. It is not a general replacement for the default assembler
settings: the small-data and nop passes assume the default threshold for
global accesses, so files with globals, `__gp` aliases or filled delay slots
need separate byte and relocation evidence before using it. The `@ee29`
route retains its existing assembler invocation.

### Isolated EE-GCC 2.9-ee-991111-01

`/* cflags: @ee29-01 -O2 -G0 -Wa,-G0 */` selects the original
`2.9-ee-991111-01` C compiler, then the existing SN assembler driver.
This profile emits the divide padding needed by `src/core/audio/voice_limit_harmonic_bins.c`.
No SN output fixups run on this route: its compiler-generated assembly is
assembled without rewriting it. Existing SN and `@ee29` routes are unchanged.

`tools/ee29_01.py` verifies each required file against its pinned SHA-256
before executing anything. The default private profile directory is
`build/isolated/ee-gcc2.9-991111-01/`; `EE29_01_ROOT` can select another
location. Supply only these files from the public compiler releases:

- [ee-gcc2.9-991111-01.tar.xz](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01.tar.xz),
  archive SHA-256 `ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8`:
  `bin/ee-gcc`, `lib/gcc-lib/ee/2.9-ee-991111-01/cc1` and `cpp`.
- [ee-gcc2.9-991111-01-dtls13010.tar.gz](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01-dtls13010.tar.gz),
  archive SHA-256 `3ab52a7ea962100f2a7df3e04d3e7a758aad669eb365251682e769b755d9d586`:
  put only `lib/ld-2.3.6.so` at `runtime/ld-2.3.6.so`, and a byte-identical
  copy of `lib/libc-2.3.6.so` at `runtime/libc.so.6`.

The compiler source is public GPL code at
[GirianSeed/ee-gcc, src-2.9-ee-991111-01](https://github.com/GirianSeed/ee-gcc/tree/src-2.9-ee-991111-01).
No SDK headers, samples or source are needed. Do not commit these binaries,
archives or runtime libraries. The installed compiler directories need no changes.

The executables are 32-bit Linux binaries. On Windows the helper uses
headless WSL (`EE29_01_WSL_DISTRO`, default `docker-desktop`); it does not
open Docker Desktop or install system libraries. It uses the private loader
and libc above. Inputs are copied unchanged to a native `/tmp` directory
because old 32-bit `stat()` cannot represent Windows-mount inode numbers;
the emitted assembly is copied back unchanged. This changes source paths
and transports only the source plus project `include/` tree. The route has
been verified for the self-contained D010 unit, which has no path-dependent
macros or source-relative includes; arbitrary units need separate validation.

### Functions with arguments on the stack

A function that takes arguments on the stack (more than eight integer or eight float ones, read or not) saves every
s-register with `sq` on the disc: 107 functions, 74 KB, and no other function built by SN's compiler does it. v1.36, the
closest release known, saves them with `sd`, and it has a bug: it works out where the incoming stack arguments are with the
save sizes that the previous function of the file left behind. The game's compiler was very likely a later release that
saves everything at full width there. None is public, so this is a reconstruction, in two parts that are the same for every
such function:

- `STACK_ARGS` (`include/stack_args.h`) on the prototype gives the width through SN's own attribute `register_precision`;
- `/* cflags: @stackargs */` compiles one fixed function in front (`tools/stack_args_front.h`) and removes it again whole
  (`tools/stack_args.py`). No instruction of the file's own function is added, changed or moved.

The two go together, and only on a function that takes stack arguments: the listing reads one, or a caller stores one.

### Isolated EE-GCC 3.2-ee-040921 evaluation

`/* cflags: @ee32-040921 -O2 -G0 */` selects an isolated C compiler from
the public [decompme compiler bundle](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc3.2-040921.tar.xz).
The observed archive SHA-256 is
`8c60ca7482523190e999524a7e4de2379dcf7ffee543c1b5663bfdf6a80ebf0f`.
This pins the evaluated download; it is not a publisher-supplied checksum
or proof of correspondence to a particular public GCC source/patch set.
Its driver and cc1 identify themselves as `3.2-ee-040921`. No SDK headers,
samples or source are used. The profile is an evaluation route, not evidence
that retail's NET component used this compiler.

`tools/ee32_040921.py` requires these hash-checked files beneath
`build/isolated/ee-gcc3.2-040921/` (override with `EE32_040921_ROOT`):

- `bin/ee-gcc`: SHA-256
  `a5095b5d7b55f91535b12e48e9d808170fa9fb8c0620c43c2fb61379b1a3663a`;
- `lib/gcc-lib/ee/3.2-ee-040921/cc1`: SHA-256
  `0bcc90bd23e10698e75047db9a84ea47e753791115fdd23d6f637a544f6d257d`;
- the same private `runtime/ld-2.3.6.so` and `runtime/libc.so.6`, with
  the same hashes, as the isolated EE 2.9 profile above. Copies live in
  the new profile; neither installed toolchain nor the old profile changes.

Windows uses headless WSL, default distro `docker-desktop` (override with
`EE32_040921_WSL_DISTRO`). It opens no desktop application and installs
no system runtime. The driver, cc1 wrapper and input/include copies use
native temporary storage where needed by the old 32-bit filesystem API.
The emitted assembly is copied back unchanged and assembled by the
existing SN driver, forwarding explicit `-Wa,...` options. No SN output
fixups or instruction rewriting run on this route. Options apply to the
whole source file; conflicting profile markers are rejected.

`@ee32-040921 @eeas` assembles the file with the compiler's own assembler
instead: `ee/bin/as` (GNU assembler 2.12-ee-040921) of the same archive,
SHA-256 `cf85edec3ea30b0918e8a78ac49affca111a45e5b0ca9a776b6ded5c0118379b`,
run by `tools/eeas.py`. The compiler writes an unaligned 8-byte load as the
macro `uld`; the SN assembler expands it as `ldl; ldr`, this one as
`ldr; ldl`, which is what the disc has in this library.

The function-free probe verifies the expected 64-bit `long`, 32-bit `int`
and 32-bit pointer ABI using only the project's `common.h`. Arbitrary
translation units, path-dependent macros and source-relative includes
need their own validation. Every claimed match still requires independent
byte, call/global and relocation-target checks.

### Additional isolated EE-GCC 3.2 profiles

Two additional opt-in profiles preserve their original driver, C compiler,
preprocessor and compiler specs. They never rewrite emitted instructions
and use the existing SN assembler, forwarding explicit `-Wa,...` options.
Their defaults are `-O2 -G0`, and profile markers cannot be combined.

| Whole-file marker | Ignored profile directory | Helper |
|---|---|---|
| `@ee32-030926` | `build/isolated/ee-gcc3.2-030926/` | `tools/ee32_030926.py` |
| `@ee32-030210` | `build/isolated/ee-gcc3.2-030210-beta2/` | `tools/ee32_030210.py` |

Each helper records all required file hashes and rejects missing or changed
inputs before executing anything. The observed public bundle SHA-256 values
are `6b92b61e40f80835b165d14fadd57d4046dbee82195599f791626180fe79b8e9`
for [030926](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc3.2-030926.tar.gz)
and `5244521973d3fa9712cc9f945e6e45c489d69d846ca6639b0c07c3e885a923a1`
for [030210 beta2](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc3.2-030210-beta2.tar.gz).
These pin the evaluated downloads; publisher checksums and exact public
source/patch correspondence have not been established. No SDK source,
headers or samples are extracted or used.

030926 uses the same private Linux loader/libc as 040921. Its `cc1`, `cpp0`
and original `specs` are pinned; the shared transport copies their executable
wrappers and specs onto native temporary storage. Override its root/distro
with `EE32_030926_ROOT` / `EE32_030926_WSL_DISTRO`.

030210 beta2 is a native Windows/Cygwin profile. Supply its original
`bin/ee-gcc.exe`, `lib/gcc-lib/ee/3.2-beta2-ee-030210/{cc1.exe,cpp0.exe,specs}`
and bundled `dll/{cygwin1.dll,cygintl-2.dll,cygiconv-2.dll}`. Its DLL path
is added only to the compiler child's environment, with no system install
or global environment change. The helper suppresses system loader/crash
dialogs and starts the compiler without a new console window. It has no
alternate runtime fallback. Override its root with `EE32_030210_ROOT`.
Both profiles passed function-free scalar/pointer ABI probes; this is not
proof of a source match. Every candidate still requires full byte and
relocation-target verification. The existing installed compiler files stay
unchanged.

### Installed older SN compiler evaluations

The opt-in whole-file markers `@sn114` and `@sn274` select the already
installed SN 1.14 (GCC 2.95.3) and SN 2.74 (GCC 2.95.2) drivers respectively
from `toolchain/sn-prodg-24/local/sce/ee/gcc/`. Each uses an explicit matching
`lib/gcc-lib/ee/<version>/` prefix. Missing backends fail rather than falling
back to another compiler. The defaults remain `-O2 -G8
-mno-check-zero-division`; the unsupported `-fopt-stack` is omitted. Both
retain the existing SN assembly passes and the default SN assembler driver.
These routes do not alter the installed files or the default compiler.
Function-free probes verified this project's scalar/pointer ABI; candidate
byte/target checks remain mandatory and no match follows from the probes.

`@sn107` selects another already installed compiler. Its directory is
misleadingly named `2.96-ee-001003-1`, but its actual `cc1.exe` and `cpp.exe`
identify as SN 2.95.3 v1.07. Both are byte-identical to the public
`ee-gcc2.95.3-107` package in decompme's `ps2_compilers.tar.xz`. The driver
is shared with the other SN versions. This route explicitly selects the
unchanged `2.95.3/specs`, which matches that original package, alongside
the v1.07 backend/preprocessor. Installed files are never renamed or edited.

### Actual isolated EE-GCC 2.96

`/* cflags: @ee296 -O2 -G0 */` selects the distinct Linux compiler from
[ee-gcc2.96.tar.xz](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz),
observed archive SHA-256
`0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a`.
It reports `2.96-ee-001003-1`; it is not the SN compiler in the same-named
installed Windows directory. The original driver, `cc1` and `cpp0` hashes
and private runtime hashes are pinned in `tools/ee296.py`. No specs file
is supplied by this archive, so the original driver uses its built-in specs.

Its default ignored root is `build/isolated/ee-gcc2.96/` (override with
`EE296_ROOT`); `EE296_WSL_DISTRO` selects the headless WSL distro, default
`docker-desktop`. It uses the shared native-storage transport, private
loader/libc and existing SN assembler, with no SN output fixups and no
compiler-output edits. No SDK source, headers or samples are used. As with
the other mirrored compiler bundles, exact public source/patch correspondence
has not been established; hashes identify the evaluated binary inputs.

The canonical early-return source for `func_01EA4EE8` matches with this
profile. Its complete opcode/register/constant fields, HI16/LO16 target,
scalar ABI and integrated rebuild were verified. The relocation pair resolves
to the address `0x001AFD28`, not the contents at that address. This is a
per-function proof, not identification of the compiler for the whole NET unit.

## The assembler

Retail's code was assembled by SN's own assembler (`ps2eeas`), not by the GNU
`as` the compiler driver calls. It differs in ways that show up as extra nops
and different constant sequences. `tools/cc.sh` reproduces them in two extra
steps around the normal compile (compile to assembly, expand 64-bit constants as
`ps2eeas` does, assemble once, add the nops `ps2eeas` adds, assemble again), with
`tools/ps2eeas_dli.py` and `tools/ps2eeas_nops.py` taken from rac1-decomp,
which measured the real assembler. The rules: loops shorter than a minimum are
padded with nops (here, 5 instructions target through branch, 6 with the
branch's delay slot: the retail histogram of backward branches in level code
starts at 5), a float compare followed directly by `bc1` gets a nop between them,
and an `mtc1` whose destination is read by the next instruction gets one too.
Retail's level code has 722 `mtc1; nop; cvt.s.w` sequences and 93 without; the
nop pass accounts for the first group.

Small data: GCC writes accesses to globals as macros (`lw $2,D_x`) and leaves
`$gp` or `lui` to the assembler. GNU `as` uses `$gp` for every object of 8
bytes or less. `ps2eeas` (1.9.6 in the SDK mirror, run on test files) reads the
file once and uses `$gp` only for a plain `D_x` whose definition in
`.sdata`/`.sbss` it has already seen, and inside `.set nomacro` (GCC's filled
delay slots), where one instruction is required; everything else becomes `lui`
plus the access. Retail agrees: in the resident and L00 code, when one function
reaches a global both ways, 1231 of 1252 `$gp` accesses sit in delay slots.
`tools/ps2eeas_sdata.py` reproduces that by renaming accesses (`D_x__gp`,
`D_x__lui`) so GNU `as` picks the same form; on all the matched sources,
`ps2eeas_dli` + `ps2eeas_sdata` + GNU `as` give the same text as `ps2eeas`
wherever the old pipeline did, and two files more (the rest differ only in
the nops step 5 adds).

Float constants: GCC writes them as `li.s $fN, value`. `ps2eeas` (1.9.25 in the
SN 3.01 mirror) always builds the value in `$at`: `lui`, `ori` when the low half
is not zero, then `mtc1`. GNU `as` does the same only for a zero low half; at -G8
it puts any other value in `.lit4` and loads it with one `lwc1 ...($gp)`.
`tools/ps2eeas_lis.py` writes the `ps2eeas` sequence out before the first
assembly. In the PAL text the `lui`/`ori`/`mtc1 $at` form appears 13,207 times.
A file whose matched code relies on the `.lit4` load can keep it with the token
`@lit4` in its cflags (`/* cflags: @lit4 */`); `tools/cc.sh` removes the token
and skips the step for that file. No source uses it now: its one user,
func_L41_003BEE28, turned out to read the small-data global `D_00220CC4`
(20.0f) defined in its file, not a `.lit4` constant.

Nops before `div.s`: retail has two before most of them (281 of 435 in level code). They
come from `ps2eeas`, which always pads the divide-unit ops (`div.s`, `sqrt.s`, `rsqrt.s`,
`vdiv`, `vsqrt`, `vrsqrt`) that sit 0 or 1 instruction after a label or after a B-type
branch's delay slot, with 2 minus that distance nops (`-Wdivbug-on` reports each pad; no
option turns it off). The labels are mostly `-g`'s line labels (`$LM<n>:`): retail was
compiled with `-g` in those files, then stripped, so a `div.s` that starts a source line has
two nops and one inside a line has none. `-g` does not change the code (a full build has the
same `.text` with and without it). A file opts in with `/* cflags: @divpad */`: `tools/cc.sh`
then compiles with `-g`, `tools/ps2eeas_stabs.py` drops the stabs but keeps the labels, and
`tools/ps2eeas_nops.py --div` adds the nops (its rule 4). Opt-in, because some retail objects
lack them (`func_L00_00590698` starts with a bare `div.s`). With it, source lines matter: put a
division on its own line when retail has two nops before it (`func_L01_004C3660`). In the
library code the compiler puts the `div.s` in a jump's delay slot and retail does not; not
explained yet.

Other near misses are a delay slot that retail leaves empty, or a register move
that retail schedules before a save where the compiler puts it after.

## libgcc

The GCC runtime library is linked in at `0x12EE30` to `0x131958`. Those functions
were not written for the game: they are GCC's own sources built by Sony's
toolchain, so they are rebuilt from GCC's sources (`src/libgcc/README.md`),
the same way as in rac1-decomp: one object per module, soft-float as two
whole-file objects, `-O2 -G2`. The compiler is the isolated
`2.9-ee-991111-01` above (`@ee29-01`); with `2.9-ee-991111` the three 64-bit
divisions `__moddi3`, `__udivdi3` and `__umoddi3` differ from retail.
`tools/build_libgcc.sh` builds, `tools/map_libgcc.py` pairs each compiled
function with its retail address (`config/libgcc.tsv`). 27 of the 36 entries in
the range match; the rest is padding and code that is not libgcc's.

## libm

The math library (`__ieee754_*`, `sqrtf`, `floorf` ...) is newlib's libm
(fdlibm), built by Sony's 2.9-ee driver with `-O2 -G2`.
`tools/map_archive.py` pairs the functions of the library archive in the
toolchain mirror with retail (`config/libm.tsv`: 40 functions, 20,220 bytes);
`tools/build_libm.sh` builds newlib's sources (snapshot 2000-02-17,
`tools/get_newlib.sh`). 27 of the 40 members match exactly (7,744 bytes);
`src/libm/README.md` lists the rest.

## Building the libraries

For a complete local build, including all C objects and both regenerated
reports, prepare the US and PAL dumps, then run:

```
bash tools/get_newlib.sh                           # once: the public libm headers
bash tools/docker/run.sh bash tools/build_all.sh    # Windows Git Bash: bash tools/build_all.sh
```

`build_all.sh` checks the private prerequisites, including the hashes of the
isolated compiler profiles, before the long game build. It then runs
`build.sh`, both library builds, the byte audit, and the US/PAL map
and report generators. It refuses linked build output directories, so a build
cannot replace another worktree's objects. `build.sh` remains the game-C-only
command for iteration. For long full builds, the wrapper enables
`RAC4_CC_CLEAN_TEMP=1` by default, as `tools/try_func.py` does for candidates;
set it to `0` to retain isolated compiler scratch files for diagnosis.

The full command chooses up to eight parallel compiler jobs by default. On
Windows, set `JOBS=N` before invoking it. For a container build, pass the
override inside the container command because `tools/docker/run.sh` does not
forward host environment variables:

```
bash tools/docker/run.sh env JOBS=16 bash tools/build_all.sh
```

To rebuild only the libraries after setup:

```
bash tools/docker/run.sh bash tools/build_libgcc.sh
bash tools/docker/run.sh bash tools/build_libm.sh
```

Each compiled function is paired with its retail address in `config/libgcc.tsv`
and `config/libm.tsv`. Only source files that match are kept in `src/libgcc/`
and `src/libm/` (their READMEs list what does not match yet).
`tools/map_archive.py ARCHIVE.a NAME` makes such a table from a library archive
in the toolchain mirror; the archive is a reference for names and addresses
only, never a substitute for source.

## Running it on macOS and Linux

`bash tools/docker/run.sh <command>` runs any command in a 32-bit Debian
container with Wine, the repository mounted at the same path as on the host.
It uses Podman if present, otherwise Docker. The image is the one rac1-decomp
publishes (`ghcr.io/lynder063/rac1-build`, override with `RAC_BUILD_IMAGE`);
if it cannot be pulled, it is built from `tools/docker/Dockerfile`.

## Sony EE GCC 2.9 route for whole-file builds

Most RAC4 code uses SN GCC 2.95.3 v1.36 and the SN-output fixups described
above. A source file may opt into Sony EE GCC 2.9-ee-991111 with a standalone
`@ee29` token in its first-line `cflags` (for example,
`/* cflags: @ee29 -O2 -G0 */`). The `tools/build.sh` flag reader passes these
flags to `tools/cc.sh` for the entire translation unit; do not treat this as a
per-function option.

For that route, `tools/cc.sh` invokes
`toolchain/sn-prodg-24/local/sce/ee/gcc/bin/ee-gcc.exe` with the explicitly
pinned backend at `lib/gcc-lib/ee/2.9-ee-991111`, emits assembly, and assembles
it with the SN GCC 2.95.3 driver. The `@ee29` marker is removed before compiler
invocation. If no other flags are supplied, the route uses `-O2 -G0`. It
intentionally skips the SN-specific `ps2eeas_dli.py`, `ps2eeas_sdata.py`, and
`ps2eeas_nops.py` passes; these reproduce transformations of SN's compiler
output and must not be applied to the Sony compiler's output.

Both toolchain mirrors are third-party distributions and remain uncommitted
under ignored `toolchain/`. This route uses their local compiler binaries; it
does not use Sony SDK source or sample code. A route-level shell test only
checks command selection, argument forwarding, output creation, and diagnostics.
It does not establish compiler byte parity. Exact matching still requires the
project's normal retail comparison and RAC4 verification pipeline, including
relocation review, before any match claim.
The command-route tests require Bash and Python but no retail files or proprietary tools:

```
python tools/test_cc_routes.py
```

### Sony's assembler (`@eeas`)

Sony's library code that retail links (the `@ee29` and `@ee296` files of
`l00_multiplayer_menu`, much of it SSLeay/OpenSSL code) was assembled with
the binutils of Sony's own toolchain, not with SN's assembler. Where the
compiler leaves a `jr` or `jal` delay slot to the assembler (`.set reorder`),
Sony's `ee-as` 2.10-ee-001003-1 moves the instruction before the jump into the
slot where SN's assembler leaves a `nop`. rac3-decomp found the same in its
level 39 libraries and builds them with this assembler: 294 lines of its
`config/levels/text_parts.txt` carry `@eeas`, among them the twins below.

`/* cflags: @ee29 @eeas -O2 -G0 */` (or `@ee296 @eeas`) compiles the file as
usual and assembles the compiler's `.s` with that program instead of SN's
driver (`tools/eeas.py`), with the options gcc's driver gives its assembler:
`-G` as given (`-G0` by default), `-EL`, an explicit MIPS ISA such as
`-mips4`, `-O2` for `-O`/`-O1`/`-O2` or `-O3` for `-O3`,
`-O0` for `-noasmopt`, `-mabi=eabi` and the file's `-Wa,` options. The compiler output
is not edited and SN's passes (`ps2eeas_*.py`) are not applied, as for the
other Sony routes. `@eeas` is refused with any other compiler profile.

The program is `bin/ee-as` of the same public `ee-gcc2.96.tar.xz` archive as
`@ee296` (its `bin/ee-gcc` hash is the one pinned in `tools/ee296.py`); put it
in that profile's root (`build/isolated/ee-gcc2.96/bin/ee-as`, or under
`EE296_ROOT`). It reports `GNU assembler 2.10-ee-001003-1` and runs with the
profile's private runtime; `tools/eeas.py` pins its hash
(`b8cfdb6ecb6931642914020f92a62e653378f57230eed4895f69afa050d47b5e`).

Evidence (NTSC-U, level 00): `func_L00_00535F10` (0xA0 bytes) and
`func_L00_00535538` (0x94), both twins of matched rac3-decomp level 39
functions built with `@ee29 @eeas`, compile with `@ee29 -O2 -G0` to retail's
instructions except at a `jr $ra`: SN's assembler gives `sw; jr; nop` (2 of 40
words differ) and leaves `nop`s in the second's delay slots (10 of 37 words
differ). The same assembly through `ee-as` 2.10-ee gives all 40 and all 37
words of retail. No source or flag change gives that layout with SN's
assembler. Elsewhere the two assemblers agree: 80 matched `@ee29` files of
`l00_multiplayer_menu` (every fifth) give byte-identical `.text` and
relocations through either, so `@eeas` changes only such delay slots.

### Private native scratch storage

The isolated Linux compiler routes normally retain native scratch directories in `/tmp`. Set `RAC4_CC_TMPDIR` to an existing writable native Linux location when that filesystem is unavailable; the route creates a private `rac4-<profile>.*` directory beneath it. Drive-backed Windows paths still do not support the old compiler's filesystem interfaces. The selected path must be absolute, must not be `/`, and must not contain parent traversal.

Set `RAC4_CC_CLEAN_TEMP=1` to remove only the private directory created by each invocation after its output is copied, including on compiler failure. The low-level compiler helpers retain scratch files by default; `build_all.sh` and `tools/try_func.py` (so also `tools/wave.py land` and every wave worker) opt into cleanup. Without it, each candidate leaves one directory behind: on Windows the routes run by default in Docker Desktop's `docker-desktop` WSL distribution, whose disk is small (150 MB here), and once it is full the distribution mounts read-only and every isolated compile fails at `mktemp`. Set `RAC4_CC_CLEAN_TEMP=0` to keep the directories for diagnosis. Compiler input, flags and emitted instructions are unchanged. Keep Windows candidate sources, logs and copied assembly when using cleanup. In Git Bash, add `RAC4_CC_TMPDIR` to `MSYS2_ENV_CONV_EXCL` so the native Python process receives the Linux path unchanged.
