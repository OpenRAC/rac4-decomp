/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Keeps the low three bits of each of the seven low nibbles and rebuilds the top nibble from the
   top four bits. */
u32 alg_mask_nibbles(s32 value) {
    u32 result;
    s32 top_nibble;
    s32 nibble;
    s32 high_bits;
    s32 i;

    result = 0;
    top_nibble = value >> 28;
    nibble = 0xF;
    nibble = top_nibble & nibble;
    if ((top_nibble & 7) != 0) {
        high_bits = nibble - (nibble & 8);
    } else {
        high_bits = 5;
    }
    for (i = 0; i < 7; i++) {
        result |= ((value >> (i * 4)) & 7) << (i * 4);
    }
    return (result & 0xFFFFFFF) | (high_bits << 28);
}
