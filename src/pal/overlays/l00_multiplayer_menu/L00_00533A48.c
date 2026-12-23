/* cflags: @ee296 -O2 -G0 */
#include "common.h"

u8 *func_L00_00533A48__pal(u8 *destination, s32 value, u32 count)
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
