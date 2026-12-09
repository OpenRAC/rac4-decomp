/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_005047E8. */
#include "common.h"

extern const u8 D_L00_004A3118[];

s32 func_L00_00540AF8(u8 *output, const u8 *input, s32 length)
{
    s32 i, written = 0, a, b, c, d;
    u64 group;

    while (D_L00_004A3118[*input & 0x7F] == 0xE0 && length > 0) {
        input++;
        length--;
    }
    while (length > 3 && (D_L00_004A3118[input[length - 1] & 0x7F] | 0x13) == 0xF3) {
        length--;
    }
    if (length % 4 != 0) {
        return -1;
    }
    for (i = 0; i < length; i += 4) {
        a = D_L00_004A3118[*input++ & 0x7F];
        b = D_L00_004A3118[*input++ & 0x7F];
        c = D_L00_004A3118[*input++ & 0x7F];
        d = D_L00_004A3118[*input++ & 0x7F];
        if ((a & 0x80) || (b & 0x80) || (c & 0x80) || (d & 0x80)) {
            return -1;
        }
        group = ((u64)a << 18) | ((u64)b << 12) | ((u64)c << 6) | (u64)d;
        *output++ = (u8)(group >> 16) & 0xFF;
        *output++ = (u8)(group >> 8) & 0xFF;
        *output++ = (u8)group & 0xFF;
        written += 3;
    }
    return written;
}
