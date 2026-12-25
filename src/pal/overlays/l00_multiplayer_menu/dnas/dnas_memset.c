/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Fills `count` bytes at `destination` with `value` and returns `destination`. */
u8 *func_00403558__pal(u8 *destination, s32 value, u32 count)
{
    u8 *current = destination;
    u32 remaining = count - 1;

    if (count != 0) {
        do {
            --remaining;
            *current++ = value;
        } while (remaining != (u32)-1);
    }
    return destination;
}
