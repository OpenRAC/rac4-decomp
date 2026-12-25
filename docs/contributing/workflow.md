# Workflow

From a fresh clone to a matched function. The short version is in
[`CONTRIBUTING.md`](../../CONTRIBUTING.md); the compiler and the build are in
[`toolchain.md`](../build/toolchain.md); what tends to make a function match is in
[`levers.md`](../agents/levers.md).

On Linux and macOS, run the build commands through the container:
`bash tools/docker/run.sh <command>`. On Windows, run them in Git Bash; the venv's
interpreter there is `venv/Scripts/python.exe`, so use it wherever these docs say
`venv/bin/python`.

## Setup (once, and after changing config/splat.yaml)

**The executable.** Copy `SCUS_974.65` from your disc to `baserom/` (ignored by
git). Its SHA-1 must be `aa91b1c3b9b1a244320c47580b77342ef9856e95`.

**The disassembly.**

```
bash tools/setup_asm.sh
```

The retail executable is only a loader with a compressed game image
([`packed-executable.md`](../build/packed-executable.md)). The script checks the hash, unpacks the image
(`tools/unpack_wad.py`), rebuilds an ELF from its 17 sections
(`tools/split_image.py`), and runs [splat](https://github.com/ethteck/splat)
with `config/splat.yaml` into `asm/` (not tracked). A `venv/` with the pinned
tool versions is created on first use. If the splat configuration changed,
regenerate `config/functions.tsv` (every function with address and size) with
`venv/bin/python tools/gen_function_list.py`.

**The toolchain** ([`toolchain.md`](../build/toolchain.md)):

```
git clone https://github.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01 toolchain/sn-prodg-3.01
git clone https://github.com/AngheloAlf/sce_ps2_sdk_24 toolchain/sn-prodg-24
```

**The level overlays** (needed to check overlay functions, and to regenerate
`config/overlays.tsv` and `config/overlay_functions.tsv`, which are committed).
Unpack your disc with the [wrench](https://github.com/chaoticgd/wrench) build
tool, link the result to `private/overlays` (or set `$OVERLAYS`) and split it:

```
wrenchbuild unpack GAME.iso -o DIR -g dl -r us
venv/bin/python tools/split_overlays.py DIR
```

See [`overlays.md`](../build/overlays.md).

**Helper tools** (cloned locally, not vendored):

```
git clone https://github.com/matt-kempster/m2c tools/ext/m2c
git clone https://github.com/simonlindholm/asm-differ tools/ext/asm-differ
```

## 0. Before decompiling anything: is it even game code?

libgcc (`0x12EE30` to `0x131958`) and libm are not game code: they are rebuilt
from GCC's and newlib's own sources, never decompiled
([`toolchain.md`](../build/toolchain.md), `config/libgcc.tsv`, `config/libm.tsv`). Check
those tables before starting on a function in that range.

## 1. Get a sketch

Pick a function from `asm/nonmatchings/<segment>/func_XXXXXXXX.s` (or
`asm/overlays/<level>/nonmatchings/` for a level overlay). Small functions
without data tables are a good start; `config/functions.tsv` and
`config/overlay_functions.tsv` list all of them with sizes.

```
venv/bin/python tools/ext/m2c/m2c.py -t mipsee-gcc-c asm/nonmatchings/.../func_XXXXXXXX.s
```

The output is a draft: it usually needs types, struct members and cleaner
control flow.

Put it in the file its address belongs to, defining `func_XXXXXXXX` (the name in
`asm/`), starting the file with `#include "common.h"`. A file may hold several
functions.

| Function | File |
|---|---|
| core text, below `0x163B80` | `src/core/<ADDR>.c` |
| network text, from `0x1E00000` | `src/net/<ADDR>.c` |
| resident level text | `src/game/<ADDR>.c` |
| overlay code in two or more levels | `src/overlays/shared/LNN_<ADDR>.c` |
| overlay code in one level only | `src/overlays/lNN_<level>/LNN_<ADDR>.c` (e.g. `l00_multiplayer_menu/`) |

`config/overlay_functions.tsv` says which overlay functions are shared (`common`)
and which belong to one level (`level`); the level directory names come from
`config/overlays.tsv`.

When you know which system the function belongs to, put the file in that folder
(`src/game/camera/<ADDR>.c`): see [`layout.md`](layout.md).

### Automatic drafts (`tools/auto_structs.py`)

For small functions, `venv/bin/python tools/auto_structs.py prepare overlay N`
runs m2c, builds structures from the `->unkXX` accesses (members named by
offset, types from how they are used) and writes four compile variants;
`bash tools/docker/run.sh bash build/auto3/compile.sh` compiles them, `check`
keeps the ones that equal retail and `adopt` copies them into `src/`, in the
layout above. The first run matched 71 of 1,800 functions tried.

## 2. Iterate with the differ

The quickest loop leaves `src/` alone: write candidates in
`build/try/func_XXXXXXXX/` and run

```
venv/bin/python tools/try_func.py func_XXXXXXXX build/try/func_XXXXXXXX/p1.c --diff
```

It compiles the candidate through the real pipeline (in the container) and
says `EXACT`, `BYTES n/size` with the instructions that differ, `SIZE` or
`COMPILE`, in seconds. Several candidates go in one run. To see a function
already in `src/` against retail:

```
bash tools/docker/run.sh bash tools/build.sh
venv/bin/python tools/diff_func.py func_XXXXXXXX
```

`tools/diff_func.py` shows your function next to retail, word by word (for an
overlay function, against that level's `overlay.elf`). `tools/try_variants.py`
compiles several source forms of one function in a single run (see its
docstring; `EXTRA="..."` passes flags). [`levers.md`](../agents/levers.md) lists what has
made functions match so far.

## 3. Verify

```
bash tools/docker/run.sh bash tools/build.sh
venv/bin/python tools/audit_matches.py
venv/bin/python tools/audit_relocs.py
venv/bin/python tools/audit_loader_relocs.py   # src/loader/, both discs
```

`tools/audit_matches.py` compares each compiled function with the retail bytes
at its address, masking only the fields the compiled object has relocations on
(jump targets, and the immediates of `lui`/`%lo`/`$gp` accesses to symbols):
every constant and offset must equal retail. This is
**not** a link-time comparison yet: a function that calls or reads the wrong
symbol can still pass. `tools/audit_relocs.py` closes that gap for the exact
functions: it resolves each relocation (calls, `%hi`/`%lo` pairs, `$gp`
accesses with `$gp = 0x22597F`, jump tables) to the address a link would give
it and compares that with the address retail's instruction encodes. Fix every
mismatch it reports in the C (the right `D_XXXXXXXX`, callee or case label)
and build again. An overlay function counts in every level that contains it.
The audit also covers the matches of `config/us/map.tsv` that the function lists leave out, so
update the map first, and it fails when a matched source has no object.

The two audit scripts above check US source functions. For exact PAL-native C
in `src/pal/`, update its PAL map row after compiling, then check the masked
relocation targets separately:

```
venv/bin/python tools/match_map.py --version pal --update-native src/pal/.../SOURCE.c --check
venv/bin/python tools/audit_pal_relocs.py func_LNN_XXXXXXXX
```

`tools/audit_pal_relocs.py` reads the exact `src/pal/` places from the PAL map,
resolves mapped C callees and callback addresses in the caller's program,
and uses the PAL catalogue for resident copies in overlays. It checks calls,
global addresses, `$gp` accesses, literals and jump tables against the PAL
dump. It reads PAL's `$gp` from the main ELF's `.reginfo` (PAL uses
`0x2259FF`, versus US's `0x22597F`). It fails on a wrong target, an
unresolved reference or a missing object.
For PAL-native shared functions without relocations, the map also records
each catalogue placement whose bytes exactly equal the compiled function.
This preserves their boundaries when regenerating the catalogue.
With no function names it checks every exact PAL-native function and requires
the full `tools/build.sh` build. The PAL 49/49 assembly reference build does
not compile the C sources, so it does not replace this check. Existing PAL
sources may have masked reference mismatches; a full run reports those too.
For a new batch, pass its function names and resolve every reported mismatch
before landing it.

If it does not match yet, keep it out of `src/`: see
[`nonmatching.md`](nonmatching.md).

## 4. Publish

For the final full build, after preparing both versions' dumps and the
one-time newlib headers (`bash tools/get_newlib.sh`), run
`bash tools/docker/run.sh bash tools/build_all.sh` (on Windows Git Bash,
`bash tools/build_all.sh`). It rebuilds game C, libgcc and libm, then updates
both maps and reports. Continue to audit the new functions' relocation
bindings as in step 3. If a match moves an inventory cut, follow the
additional inventory and catalogue steps in [`levels.md`](../build/levels.md)
before committing the reports.

If the complete object build already exists, regenerate the reports alone:

```
python3 tools/match_map.py --write                  # where src/ matches on the US disc
python3 tools/match_map.py --version pal --write    # and on PAL
python3 tools/progress.py --write                   # progress/report.json (SCUS_974.65)
python3 tools/progress.py --version pal --write     # progress/pal/report.json (SCES_532.85)
```

After compiling C named by the selected disc's catalogue, an existing map can
instead be updated for complete source files. Replace `src/pal/.../SOURCE.c`
below with the changed PAL source path:

```
python3 tools/match_map.py --version pal --update-native src/pal/.../SOURCE.c --check
python3 tools/match_map.py --version us --update-native src/pal/.../SOURCE.c --check
```

This checks every native definition in the selected files and retains unrelated
map bytes. PAL sources on US are recorded as `other` without reading US binaries.
When an existing US source owns the same name as a different PAL function,
append `__pal` to the C symbol in `src/pal/`. Use that symbol with
`check_func.py` and `audit_pal_relocs.py`. The PAL map records the C symbol
and the original catalogue name separately.
Use the existing C symbol when the PAL map identifies an exact callee.
Use a level-qualified data name for an overlay global, or `__pal` for
resident PAL storage that would otherwise collide with a different US object.
If a catalogue entry includes `0xCDCDCDCD` fill after the matched final jump
and its delay slot, the map records the compiled extent. Regenerate the affected
catalogue from the proven extent so the report counts only the function's bytes.
When a native source is removed because every function in it moved to the
selected native files, pass `--allow-source-moves` to both map updates.
US sources on PAL and other moves or removals require the full `--write`
workflow. Regenerate both progress reports after either map update.

Map searches and native code comparisons need the dumps (`tools/levels.py dump`,
`docs/build/levels.md`). Commit the regenerated
`config/us/map.tsv`, `config/pal/map.tsv`, and both reports together with your
source. CI (Crow, `.crow/`) checks the local build scripts' Bash
syntax, runs `tools/progress.py --check` for both versions, and fails if a report
disagrees with `src/`; it cannot build the game, so the report always comes
from your machine.

## Names

Name functions by address (`func_XXXXXXXX`, `func_LNN_XXXXXXXX` for overlay
functions), types `Type1`, `Type2` ... and members by offset (`f20` for the
member at `0x20`) until you understand what something does. Then give it a
descriptive name of your own; functions and globals get theirs in one table,
`config/names.tsv` ([`names.md`](names.md)). Do not copy identifiers, file names or directory
names from any other source ([`LEGAL.md`](../../LEGAL.md)).

## Repository layout

| Path | Contents |
|---|---|
| `src/core/`, `src/net/`, `src/game/` | Resident code by system, one file per function ([`layout.md`](layout.md)) |
| `src/overlays/shared/`, `src/overlays/lNN_<level>/` | Level overlay code in two or more levels, and in one ([`overlays.md`](../build/overlays.md)) |
| `src/libgcc/`, `src/libm/` | GCC's runtime library and newlib's math library, sources that match retail |
| `nonmatching/` | Near misses, never built ([`nonmatching.md`](nonmatching.md)) |
| `include/` | Shared headers (`common.h`) and assembly macros |
| `config/` | splat configuration, section table, function lists, library tables, the level overlays |
| `tools/` | Unpacker, splitters, compile pipeline (`cc.sh`), audit, diff and report tools, the agent queue (`wave.py`, `try_func.py`, `claims.py`); `tools/docker/` the build container |
| `.claude/agents/` | The worker agent used by waves ([`agent-workflow.md`](../agents/agent-workflow.md)) |
| `docs/` | This guide, the toolchain, research notes, the overlays, levers, near misses, the agent workflow |
| `docs/history/notes/` | Notes on single functions |
| `progress/report.json` | the US (`SCUS_974.65`) objdiff-format progress report CI publishes (`tools/progress.py`) |
| `progress/pal/report.json` | the PAL (`SCES_532.85`) report (`tools/progress.py --version pal`) |
| `baserom/`, `asm/`, `assets/`, `build/`, `toolchain/`, `venv/`, `private/` | Local only, never committed |
