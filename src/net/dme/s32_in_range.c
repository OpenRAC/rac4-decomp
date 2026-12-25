#include "common.h"
#include "names/net.h"

/* Returns whether the signed value at value lies within the inclusive range `range`[0] to `range`[1]. */
s32 s32_in_range(s32 *value, s32 *range) {
    s32 result;
    s32 number;
    s32 above;

    number = *value;
    result = 0;
    if (number >= range[0]) {
        above = range[1] < number;
        result = above == 0;
    }
    return result;
}
