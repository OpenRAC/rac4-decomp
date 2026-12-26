/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/levels.h"

extern PalRelocationLookup dnas_block_info_mp;
extern PalRelocationHandler dnas_run_word_chain_mp;
extern PalRelocationHandler dnas_apply_exit_operations_mp;

/* Driver for one protected block of code or data: runs the decrypting or re-encrypting pass over
   it, chosen by the low bit of entry. */
void dnas_block_driver_mp(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, dnas_block_info_mp,
                       dnas_run_word_chain_mp, dnas_apply_exit_operations_mp);
}
