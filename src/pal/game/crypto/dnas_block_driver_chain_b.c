/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/game.h"

extern PalRelocationLookup dnas_find_relocation_record;
extern PalRelocationHandler dnas_run_word_chain_b;
extern PalRelocationHandler dnas_block_exit;

void dnas_block_driver_chain_b(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, dnas_find_relocation_record,
                       dnas_run_word_chain_b, dnas_block_exit);
}
