/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u32 D_0035618C;
extern s32 func_003FB530(s32);

/* Returns 0 if size exceeds the limit, or if the lowest set bit of size from 2 up to the limit is not its only bit; otherwise passes max(size, min) to func_003FB530. */
s32 func_003FBDD8__pal(u32 size, u32 min)
{
    u32 bit;

    if (size > D_0035618C) {
        return 0;
    }
    for (bit = 2; bit < D_0035618C; bit <<= 1) {
        if (size & bit) {
            if (size & ~bit) {
                return 0;
            }
            break;
        }
    }
    return func_003FB530(min < size ? size : min);
}
