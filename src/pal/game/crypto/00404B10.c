/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/game.h"

extern PalRelocationLookup func_00404BE8__pal;
extern PalRelocationHandler dnas_run_word_chain_b;
extern PalRelocationHandler dnas_block_exit;

void func_00404B10(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_00404BE8__pal,
                       dnas_run_word_chain_b, dnas_block_exit);
}
