/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_00404BE8__pal;
extern PalRelocationHandler func_004053C8__pal;
extern PalRelocationHandler func_00404CA0__pal;

void func_00404B10(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_00404BE8__pal,
                       func_004053C8__pal, func_00404CA0__pal);
}
