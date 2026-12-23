/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_003F92E0;
extern PalRelocationHandler func_00405DA0__pal;
extern PalRelocationHandler func_003F9398__pal;

void func_003F9208__pal(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_003F92E0,
                       func_00405DA0__pal, func_003F9398__pal);
}
