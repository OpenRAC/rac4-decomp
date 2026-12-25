/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/game.h"

extern PalRelocationLookup dnas_block_info_2;
extern PalRelocationHandler func_003FC740__pal;
extern PalRelocationHandler func_003FC018__pal;

/* Second driver of the encrypted code blocks, used by the heap: looks up the block's data and
   runs the transform that matches the entry's parity over it. */
void dnas_block_driver_2(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, dnas_block_info_2,
                       func_003FC740__pal, func_003FC018__pal);
}
