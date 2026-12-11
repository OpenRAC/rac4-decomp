/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_00564500;
extern PalRelocationHandler func_L00_00564CE0;
extern PalRelocationHandler func_L00_005645B8;

/* Relocate a block using the multiplayer menu's entry lookup. */
void func_L00_00564428(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_L00_00564500,
                       func_L00_00564CE0, func_L00_005645B8);
}
