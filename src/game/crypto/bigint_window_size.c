/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* Returns the sliding window width, 2 to 6 bits, for an exponent with the given number of bits. */
s32 bigint_window_size(s32 bits) {
    if (bits >= 0x3FC) {
        return 6;
    }
    if (bits >= 0x17E) {
        return 5;
    }
    if (bits >= 0x50) {
        return 4;
    }
    return bits >= 0x13 ? 3 : 2;
}
