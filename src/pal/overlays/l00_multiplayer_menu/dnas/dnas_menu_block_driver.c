/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"
#include "names/pal/levels.h"

extern PalRelocationLookup dnas_menu_block_info;
extern PalRelocationHandler dnas_menu_block_entry;
extern PalRelocationHandler dnas_menu_block_exit;

/* Handles entry or exit at a protected block boundary by passing the three block callbacks to
   the shared relocation routine. */
void dnas_menu_block_driver(u32 base, u32 tag, u32 flags, u32 entry)
{
    pal_relocate_block(base, tag, flags, entry, dnas_menu_block_info,
                       dnas_menu_block_entry, dnas_menu_block_exit);
}
