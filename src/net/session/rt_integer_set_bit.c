/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

/* Sets bit `bit` in the word array at number. */
void rt_integer_set_bit(s32 number, u32 bit) {
    s32 *word;

    word = number + ((bit >> 5) * 4);
    *word |= 1 << bit;
}
