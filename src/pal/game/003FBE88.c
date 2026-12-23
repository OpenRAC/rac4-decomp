/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_003FBF60;
extern PalRelocationHandler func_003FC740__pal;
extern PalRelocationHandler func_003FC018__pal;

void func_003FBE88__pal(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_003FBF60,
                       func_003FC740__pal, func_003FC018__pal);
}
