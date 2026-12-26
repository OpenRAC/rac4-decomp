/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/levels.h"

extern PalRelocationLookup dnas_block_info_mp_2;
extern PalRelocationHandler dnas_run_decrypt_schedule_mp;
extern PalRelocationHandler dnas_run_encrypt_schedule_mp;

/* Second copy of the protected block driver, with its own lookup and pass routines. */
void dnas_block_driver_mp_2(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, dnas_block_info_mp_2,
                       dnas_run_decrypt_schedule_mp, dnas_run_encrypt_schedule_mp);
}
