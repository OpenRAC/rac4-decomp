#include "common.h"
#include "names/net.h"

/* Writes the bits of a recipient mask to out as bytes, four per word, covering the given number
   of bits. Returns 0. */
s32 dme_recipient_mask_to_bytes(u8 *out, u32 *mask, u32 bit_count) {
    u32 i;
    u8 *dst;
    u32 *src;

    i = 0;
    if (bit_count != 0) {
        dst = out;
        src = mask;
        do {
            i += 0x20;
            dst[0] = ((u8 *)src)[0];
            dst[1] = ((u8 *)src)[1];
            dst[2] = (*src & 0xFF0000) >> 16;
            dst[3] = (*src & 0xFF000000) >> 24;
            src++;
            dst += 4;
        } while (i < bit_count);
    }
    return 0;
}
