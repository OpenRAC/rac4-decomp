/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_004F9728;
extern PalRelocationHandler func_L00_004F9F08;
extern PalRelocationHandler func_L00_004F97E0;

/* Relocate a block using the multiplayer menu's entry lookup. */
void func_L00_004F9650(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_L00_004F9728,
                       func_L00_004F9F08, func_L00_004F97E0);
}
