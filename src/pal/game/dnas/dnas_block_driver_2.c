/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/game.h"

extern PalRelocationLookup dnas_block_info_2;
extern PalRelocationHandler dnas_decrypt_run_schedule;
extern PalRelocationHandler dnas_encrypt_run_schedule;

/* Second driver of the encrypted code blocks, used by the heap: looks up the block's data and
   runs the transform that matches the entry's parity over it. */
void dnas_block_driver_2(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, dnas_block_info_2,
                       dnas_decrypt_run_schedule, dnas_encrypt_run_schedule);
}
