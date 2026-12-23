/* cflags: @ee296 -O2 -G0 */
#include "common.h"

u32 func_00408A80__pal(u8 *data, u32 length)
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
