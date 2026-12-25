/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Masks each of the low seven nibbles of an id to 3 bits and sets the top nibble to 5, or to the
   sign-extended top value when its low bits are set. */
u32 crypto_normalize_id(s32 id) {
    u32 result;
    s32 top;
    s32 top_nibble;
    s32 new_top;
    s32 i;

    result = 0;
    top = id >> 28;
    top_nibble = 0xF;
    top_nibble = top & top_nibble;
    if ((top & 7) != 0) {
        new_top = top_nibble - (top_nibble & 8);
    } else {
        new_top = 5;
    }
    for (i = 0; i < 7; i++) {
        result |= ((id >> (i * 4)) & 7) << (i * 4);
    }
    return (result & 0xFFFFFFF) | (new_top << 28);
}
