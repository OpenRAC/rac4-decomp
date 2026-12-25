#include "common.h"
#include "names/net.h"

/* Returns whether the unsigned value at value lies within the inclusive range `range`[0] to `range`[1]. */
s32 u32_in_range(u32 *value, u32 *range) {
    s32 result;
    u32 number;
    s32 above;

    number = *value;
    result = 0;
    if (number >= range[0]) {
        above = range[1] < number;
        result = above == 0;
    }
    return result;
}
