/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Returns the number of set bits in a positive value, and 0 for zero or less. */
s32 word_bit_count(s32 mask) {
    s32 bit;
    s32 rest;
    s32 count;

    rest = mask;
    count = 0;
    if (rest > 0) {
        do {
            bit = rest & 1;
            rest = (s32) (rest + ((u32) rest >> 0x1F)) >> 1;
            count += bit;
        } while (rest > 0);
    }
    return count;
}
