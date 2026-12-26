/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/levels.h"

extern PalRelocationLookup dnas_block_info_mp_menu;
extern PalRelocationHandler dnas_block_entry_mp_menu;
extern PalRelocationHandler dnas_block_exit_mp_menu;

/* Enters or leaves a protected code block: the low bit of `flags` picks decrypting on entry or
   encrypting on exit, the rest is the block id. */
void dnas_block_driver_mp_menu(u32 boundary, u32 length_tag, u32 selector, u32 flags)
{
    pal_relocate_block(boundary, length_tag, selector, flags, dnas_block_info_mp_menu,
                       dnas_block_entry_mp_menu, dnas_block_exit_mp_menu);
}
