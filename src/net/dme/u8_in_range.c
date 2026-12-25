#include "common.h"
#include "names/net.h"

/* Returns whether the byte at value lies within the inclusive range `range`[0] to `range`[1]. */
s32 u8_in_range(u8 *value, u8 *range) {
    s32 above;
    s32 result;
    u8 byte;

    byte = *value;
    result = 0;
    if (byte >= range[0]) {
        above = range[1] < byte;
        result = above == 0;
    }
    return result;
}
