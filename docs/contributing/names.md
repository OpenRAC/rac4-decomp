# Names in C

The linker, the tables and the reports know a function or a global by its address: `func_0046C1F0`, `D_0021DDB8`.
The C uses a readable name where there is a reliable one:

```c
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

if (game_frame_count > start) {           /* D_0021DDB8 */
    moby_set_anim_frame(moby, 4, 0.0f);   /* func_004737F0 */
}
```

A header of `include/names/` turns each name into its address again (`#define game_frame_count D_0021DDB8`), so a name
never changes the object. The headers are generated; never edit one.

## Look a name up

    python3 tools/names.py game_frame_count      # or func_0046C1F0, or the PAL address
    python3 tools/names.py left                  # addresses in src/ without a name, most used first

You can always write the address in new C. `tools/names.py apply FILE` puts the names in.

## The tables

`config/names.tsv` has one row for each named symbol of the NTSC-U disc, and one with the symbol `X__pal` for each
function or global that only the PAL disc has, or that the PAL C spells in a second way:

| Column | What it says |
|---|---|
| `symbol` | the address name the C would use |
| `name` | snake_case, the subject first: `hero_update`, `moby_set_anim_frame`. Library functions keep their usual spelling |
| `tier` | how sure it is, see below |
| `program` | for data, whose it is: `resident`, `game`, `frontbin` or `level_NN`. Empty for a function |
| `source` | `matched C`, or the decompilation the name was taken over from (`rac1-decomp`, `rac2-decomp`, `rac3-decomp`) |
| `evidence` | the fact in the code that the name rests on, in one sentence |

| Tier | In the C | Evidence |
|---|---|---|
| `recovered` | the name | the original identifier is known, for example from a message in the game |
| `descriptive` | the name | the matched C shows what it does or holds |
| `candidate` | the address | an informed guess. It stays in the table until somebody confirms it |

`config/pal/names.tsv` ties PAL symbols to the NTSC-U row whose name they share. The C in `src/pal/` includes the
headers of `include/names/pal/`, so the same name stands for each disc's own address.

**Data has a program** because one address is something else in each program: the menus and every level are loaded
to the same place, from `0x21E180` on. A file's own path says which program its addresses belong to, and an overlay
file uses those of the level in its function's name (`func_L05_...`: level 5).

**An overlay lies over the game's code.** When an overlay file declares `func_00498DA8` as data (`extern Record
func_00498DA8[];`), it means what the overlay has there, not the game's function, and the address stays.

## Add or change a name

1. Read the function and its callers. Say in `evidence` what the code shows. Never copy a name from another source
   than our own decompilations ([`LEGAL.md`](../../LEGAL.md)).
2. Edit `config/names.tsv` (and `config/pal/names.tsv` for the PAL symbol).
3. Run

       python3 tools/names.py header        # the headers, and every file that uses a changed name
       python3 tools/names.py check
       python3 tools/fakematch.py --write
       python3 tools/gen_bytematch_names.py

4. A file may be called after its function: `tools/move_src.py` ([`layout.md`](layout.md)).

One name stands for one symbol. Where the C spells an address in two ways, the second spelling's name says so
(`_view`, `_short`, `_l05`; `_ntsc` or `_pal` for a PAL file that calls one function by either disc's address). A name
may come back only for the data of programs that never meet in one file. It must not be a C keyword, a word of a
header in `include/`, or a local, member or type of a file that includes its header: `header` and `apply` report the
file, and leave it without names. Choose a name that says the difference.

These keep the address: preprocessor lines, strings, the first argument of `ASM_FUNC` and the `DNAS_` macros, and the
files of `config/address_files.txt`, whose code changes with a line more ([`layout.md`](layout.md)).

## For tools that read src/

`tools/layout.py` reads a file as the compiler does: `address_names(text)` puts the addresses back, and `definitions`
and `definition_span` take address names. A tool outside this repository has two ways:

    python3 tools/names.py --source-map > map.tsv       # symbol, name, tier, NTSC-U twin, path, old path
    python3 tools/names.py --address-view build/view    # src/ with addresses and without the names' headers

`include/bytematch_names.h` ties the reports' names to the definitions for ByteMatch
(`tools/gen_bytematch_names.py`; `tools/progress.py --write` runs it too).

**OpenRAC**, when it moves its pin of this repository:

- a reader that preprocesses the C with `include/` on its path (hostgen) sees the addresses, as before;
- a reader of the plain text (searches for `func_...`, override lists) reads the address view or calls
  `tools/layout.py`;
- a list of files by path takes the new path from `config/file_names.tsv`, or from the source map's last two columns;
- renamed parameters, locals and struct members have no table: patches against the old text are applied to the
  function's new file by hand.
