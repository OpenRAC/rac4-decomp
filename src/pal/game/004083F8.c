/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_004083F8__pal(u32 *block, u32 *out, u32 length)
{
    u32 size = *block;

    if (length % size != 0) {
        length += size - length % size;
    }
    *out = length;
    return 0;
}
