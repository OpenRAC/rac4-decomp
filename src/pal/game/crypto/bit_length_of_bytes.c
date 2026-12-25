/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Returns the number of significant bits of a big-endian byte string. */
u32 bit_length_of_bytes(u8 *data, u32 length)
{
    u32 i;
    u32 bits;
    u32 mask;
    u8 byte;

    for (i = 0; i < length && data[i] == 0; i++) {
    }
    if (i == length) {
        return 0;
    }
    byte = data[i++];
    bits = 8;
    for (mask = 0x80; !(byte & mask); mask >>= 1) {
        bits--;
    }
    return (length - i) * 8 + bits;
}
