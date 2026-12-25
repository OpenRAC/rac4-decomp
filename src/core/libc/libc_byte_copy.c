/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

/* Copies count bytes forward from the source to the destination. */
void libc_byte_copy(u8 *dest, u8 *src, s32 count) {
    s32 remaining;
    u8 *out;
    u8 *in;
    u8 byte;

    out = dest;
    in = src;
    remaining = count - 1;
    if (count != 0) {
        do {
            byte = *in;
            remaining -= 1;
            in += 1;
            *out = byte;
            out += 1;
        } while (remaining != 0xFFFFFFFF);
    }
}
