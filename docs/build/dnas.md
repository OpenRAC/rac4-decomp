# The DNAS library's encrypted blocks

The resident menu and the multiplayer menu (level 00) link Sony's DNAS client library, the code that
authenticates the disc with Sony's servers before going online. 183 runs of its code (*blocks*) are
stored **encrypted**, each inside a function: a stub in front of the block decrypts it when the
function is entered, and for most blocks a second one encrypts it again before the function returns.

Up Your Arsenal links the same library, and rac3-decomp worked all of this out. Its page
[Level 39's protected DNAS blocks](https://git.openrac.dev/OpenRAC/rac3-decomp/src/branch/master/docs/build/dnas.md)
is the reference for what the two games share: the stubs and records, the cipher, the key tables, the
evidence for the macros, and how to write text or a binary table inside a block. This page says what is
on Deadlocked's discs, where our build differs, and how to match such a function here. Everything was
read from the two discs; no Sony source, header or sample was used.

## What is on the discs

| Program | Blocks | Encrypted bytes | Drivers (NTSC-U) |
|---|---|---|---|
| resident menu (`main`), and again in `frontbin` | 57 | 15,020 | `func_003F9208` (20), `func_00404B10` (19), `func_003FBE88` (18, the allocator) |
| level 00 | 165 | 42,256 | `func_L00_004F9150` (63), `func_L00_005336A0` (49), `func_00404B10`'s copy (19), `func_L00_00563F28` (19), the allocator's (15) |

39 of level 00's blocks are copies of the resident menu's, so there are **183 different blocks in 127
functions**. The PAL disc has the same 183, at the same offsets in the same functions, in the same order.
The library was built once per region: the random words of 81 blocks (level 00's first library and the
allocator) differ between the discs, the other 102 are the same on both. The cipher is Up Your Arsenal's,
constants included.

`tools/dnas_blocks.py --check` shows all of it from your own disc: both records of every block are what
`tools/dnas.py` computes, decrypting and encrypting again gives the stored bytes, and every decrypted
word is an instruction, text or a table.

## The tables

Fifteen words per block were drawn at random when Sony's tool ran: `k2`, `k3` and twelve filler words. No
source can produce them, so each disc has a table of them: `config/us/dnas_blocks.tsv` and
`config/pal/dnas_blocks.tsv` (the columns are in their first lines). **These two tables are the one
exception to "never commit retail data".** Nothing else from a disc is committed: no decrypted code, no
encrypted code, no key table.

    venv/bin/python tools/dnas_blocks.py --version us|pal --write        # the table, from your disc
    venv/bin/python tools/dnas_blocks.py --version us|pal --check        # the committed table is your disc's
    venv/bin/python tools/dnas_blocks.py --version us|pal --list         # every block: function, number, place, length
    venv/bin/python tools/dnas_blocks.py --version us|pal --show FUNC    # a function with its blocks decrypted

The rows are keyed by the disc's own catalogue names. Write both tables again when the function lists
(`inventory.tsv`, `functions.tsv`) move a cut in this library.

## Where our build differs from rac3-decomp's

rac3-decomp links a program for each disc, so it encrypts the objects themselves. Here each file is
compiled once and its object is compared with both discs, whose random words differ. So:

- **the object keeps its blocks as the compiler made them.** `tools/cc.sh` checks them
  (`tools/dnas.py check`): a `DNAS_BEGIN` without its `DNAS_END`, code the compiler moved out of a block, a
  name that is not the function's, or a block without its line in a table stops the build with the
  function's name;
- **the step runs where code is read.** `tools/elf_layout.py` reads every function of an object for every
  tool: the checkers, both audits and the map, and through the map the report. It hands out the blocks
  encrypted with the words of the disc they are compared with. `EXACT` and `MATCH` are against the disc's stored bytes;
- **the function lists are made from decrypted code.** `tools/inventory.py` and `tools/level_catalogue.py`
  read the blocks decrypted, and filler, records, text and key tables as zeros. As stored, those words
  look like calls, returns and branches, and cut or joined functions where there are none;
- a function in `src/` takes its NTSC-U words by name and PAL's from the function in the same place of the
  PAL table; C in `src/pal/` takes PAL's;
- the libraries' key tables are data, and the lists have no entry for them, so there is no `DNAS_KEY_TABLE`.

## Matching such a function

1. Read it with `--show`: it marks the stubs, the records and the words of each block, and gives each
   block's number. The `.s` file shows the encrypted words, which decode as nonsense.
2. Look for the function in rac3-decomp first: most of its level 39 functions are here with other
   addresses.
3. Write the C with [`include/dnas.h`](../../include/dnas.h), in a file whose first line is
   `/* cflags: @ee296 @eeas -O2 -G0 */`:

   ```c
   #include "common.h"
   #include "dnas.h"

   /* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
   extern void func_L00_004F9150(s32, s32, s32, u32);
   extern u8 D_00498C34;

   s32 func_L00_004F0420(u8 *a0) {
       DNAS_BEGIN(func_L00_004F0420, 0, func_L00_004F9150);
       D_00498C34 = *a0;
       DNAS_END(func_L00_004F0420, 0, func_L00_004F9150);
       return 1;
   }
   ```

   The driver is the function the stub calls. A block with no second call (the allocator's) ends with
   `DNAS_END_ONCE(function, number);`.
4. Check it as any other function, with `tools/try_func.py` or `tools/check_func.py`. `--diff` shows both sides decrypted,
   and says when a block is not where the disc has it, or not as long.
5. The compiler remembers which functions of a file cannot throw, and that changes branches after calls to
   them. A few functions therefore match only below their callees in one file (`src/game/dnas/wrterror.c`,
   `src/overlays/shared/system/dnas_heap_report_error.c`, `src/overlays/l00_multiplayer_menu/dnas/dnas_arm_timeout.c`).
6. A server name inside a block is `us` on one disc and `eu` on the other. Such a function has its NTSC-U C in
   `src/` and its PAL C in `src/pal/`.

The limits of the macros are in [CONTRIBUTING.md](../../CONTRIBUTING.md#build-fidelity);
`tools/check_repository.py` checks them.
