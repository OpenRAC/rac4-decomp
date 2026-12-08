/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_00533C78;
extern PalRelocationHandler func_L00_00534458;
extern PalRelocationHandler func_L00_00533D30;

void func_L00_00533BA0(u32 base, u32 key, u32 mode, u32 entry)
{
    pal_relocate_block(base, key, mode, entry, func_L00_00533C78,
                       func_L00_00534458, func_L00_00533D30);
}
