/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Returns the sum of the four integers at the pointer. */
s32 sum_four_ints(s32 *values) {
    s32 *cursor;
    s32 value;
    s32 count;
    s32 sum;

    sum = *values;
    count = 2;
    cursor = values + 1;
    do {
        value = *cursor;
        count -= 1;
        cursor += 1;
        sum += value;
    } while (count >= 0);
    return sum;
}
