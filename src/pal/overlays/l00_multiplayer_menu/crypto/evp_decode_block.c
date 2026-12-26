/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005047E8. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern const u8 base64_decode_table_l00[];

/* Decodes a base64 block, skipping leading blanks and trailing end markers; returns the bytes
   written, or -1 if the length is not a multiple of 4 or a character is invalid. */
s32 evp_decode_block(u8 *output, const u8 *input, s32 length)
{
    s32 i, written = 0, a, b, c, d;
    u64 bits;

    while (base64_decode_table_l00[*input & 0x7F] == 0xE0 && length > 0) {
        input++;
        length--;
    }
    while (length > 3 && (base64_decode_table_l00[input[length - 1] & 0x7F] | 0x13) == 0xF3) {
        length--;
    }
    if (length % 4 != 0) {
        return -1;
    }
    for (i = 0; i < length; i += 4) {
        a = base64_decode_table_l00[*input++ & 0x7F];
        b = base64_decode_table_l00[*input++ & 0x7F];
        c = base64_decode_table_l00[*input++ & 0x7F];
        d = base64_decode_table_l00[*input++ & 0x7F];
        if ((a & 0x80) || (b & 0x80) || (c & 0x80) || (d & 0x80)) {
            return -1;
        }
        bits = ((u64)a << 18) | ((u64)b << 12) | ((u64)c << 6) | (u64)d;
        *output++ = (u8)(bits >> 16) & 0xFF;
        *output++ = (u8)(bits >> 8) & 0xFF;
        *output++ = (u8)bits & 0xFF;
        written += 3;
    }
    return written;
}
