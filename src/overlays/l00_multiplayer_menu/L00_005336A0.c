/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_00533778;
extern PalRelocationHandler func_L00_00533F58;
extern PalRelocationHandler func_L00_00533830;

void func_L00_005336A0(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_L00_00533778,
                       func_L00_00533F58, func_L00_00533830);
}
