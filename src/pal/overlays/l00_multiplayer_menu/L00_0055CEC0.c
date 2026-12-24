/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_0055CF98;
extern PalRelocationHandler func_L00_005656B8;
extern PalRelocationHandler func_L00_0055D050__pal;

/* Relocate a block using the multiplayer menu's entry lookup. */
void func_L00_0055CEC0(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_L00_0055CF98,
                       func_L00_005656B8, func_L00_0055D050__pal);
}
