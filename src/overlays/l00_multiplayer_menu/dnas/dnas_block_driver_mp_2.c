/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/levels.h"

extern PalRelocationLookup dnas_block_info_mp_2;
extern PalRelocationHandler func_L00_005647E0;
extern PalRelocationHandler func_L00_005640B8;

/* Second copy of the protected block driver, with its own lookup and pass routines. */
void dnas_block_driver_mp_2(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, dnas_block_info_mp_2,
                       func_L00_005647E0, func_L00_005640B8);
}
