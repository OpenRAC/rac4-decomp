/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "menu_block_processing.h"

extern s32 func_L00_0055B8C0(const void *data, const void *prefix, void *output,
                            const void *suffix, u32 blocks, s32 prefix_size);

s32 func_L00_0055BD50(const void *data, const void *prefix, void *output, const void *suffix, u32 blocks)
{
    return func_L00_0055B8C0(data, prefix, output, suffix, blocks, 16);
}
