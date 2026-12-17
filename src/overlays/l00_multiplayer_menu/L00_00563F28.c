/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_00564000;
extern PalRelocationHandler func_L00_005647E0;
extern PalRelocationHandler func_L00_005640B8;

void func_L00_00563F28(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_L00_00564000,
                       func_L00_005647E0, func_L00_005640B8);
}
