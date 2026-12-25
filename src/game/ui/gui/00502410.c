/* cflags: -mno-split-addresses */
#include "common.h"

/* Returns whether bit index & 7 is set in the word of bits at index `index` rounded down to a multiple of
   8. */
s32 func_00502410(u32 *bits, u32 index) {
    return (bits[index & 0xFFFFFFF8] & (1 << (index & 7))) != 0;
}
