/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_00404BE8;
extern PalRelocationHandler func_004053C8;
extern PalRelocationHandler func_L00_004F92E0;

void func_L00_004F9150(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_00404BE8,
                       func_004053C8, func_L00_004F92E0);
}
