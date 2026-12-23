/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "menu_block_processing.h"

extern s32 func_L00_0055C280__pal(void *data, const void *prefix, const void *suffix, u32 blocks);

/* Process 16-byte blocks in place or into a separate buffer. */
s32 func_L00_0055D148(const u8 *descriptor, u32 length, const void *data, void *output)
{
    if (data == output) {
        func_L00_0055C280__pal(output, descriptor, descriptor + 0x10, length >> 4);
    } else {
        func_L00_0055BD50(data, descriptor, output, descriptor + 0x10, length >> 4);
    }
    return 0;
}
