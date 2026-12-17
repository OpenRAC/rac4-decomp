/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_0055CA98;
extern PalRelocationHandler func_L00_005651B8;
extern PalRelocationHandler func_L00_0055CB50;

void func_L00_0055C9C0(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_L00_0055CA98,
                       func_L00_005651B8, func_L00_0055CB50);
}
