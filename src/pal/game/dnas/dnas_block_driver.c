/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/game.h"

extern PalRelocationLookup dnas_block_info;
extern PalRelocationHandler dnas_run_word_chain;
extern PalRelocationHandler dnas_run_exit_schedule;

/* Driver of the encrypted code blocks: looks up the block's data and runs the transform that
   matches the entry's parity over it. */
void dnas_block_driver(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, dnas_block_info,
                       dnas_run_word_chain, dnas_run_exit_schedule);
}
