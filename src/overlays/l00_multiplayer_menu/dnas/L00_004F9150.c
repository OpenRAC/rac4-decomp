/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_004F9228;
extern PalRelocationHandler func_L00_004F9A08;
extern PalRelocationHandler func_L00_004F92E0;

/* Handles entry or exit at a protected block boundary by passing the three block callbacks to
   the shared relocation routine. */
void func_L00_004F9150(u32 base, u32 tag, u32 flags, u32 entry)
{
    pal_relocate_block(base, tag, flags, entry, func_L00_004F9228,
                       func_L00_004F9A08, func_L00_004F92E0);
}
