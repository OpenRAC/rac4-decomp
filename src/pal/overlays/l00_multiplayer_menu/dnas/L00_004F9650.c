/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/block_relocation.h"

extern PalRelocationLookup func_L00_004F9728;
extern PalRelocationHandler func_L00_004F9F08;
extern PalRelocationHandler func_L00_004F97E0;

/* Handles entry or exit at a protected block boundary by passing the three block callbacks to
   the shared relocation routine. */
void func_L00_004F9650(u32 base, u32 tag, u32 flags, u32 entry)
{
    pal_relocate_block(base, tag, flags, entry, func_L00_004F9728,
                       func_L00_004F9F08, func_L00_004F97E0);
}
