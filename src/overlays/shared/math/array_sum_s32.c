/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Returns the sum of the first count words of an array, 0 when count is not positive. */
s32 array_sum_s32(s32 *values, s32 count) {
    s32 *cursor;
    s32 value;
    s32 left;
    s32 sum;

    cursor = values;
    left = count;
    sum = 0;
    if (left > 0) {
        do {
            value = *cursor;
            left -= 1;
            cursor += 1;
            sum += value;
        } while (left != 0);
    }
    return sum;
}
