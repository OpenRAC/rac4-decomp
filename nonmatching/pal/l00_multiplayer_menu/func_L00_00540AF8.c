/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* BYTES 65/392 (36 words differ). Trims encoded input and decodes four-character groups. Table lookups and loop entry still use different registers.
 * Reproduce with tools/check_func.py --version pal func_L00_00540AF8.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00540AF8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00540AF8.c --diff. */
#include "common.h"

extern const u8 D_L00_004A3118[];

s32 func_L00_00540AF8(u8 *output, const u8 *input, s32 length)
{
    s32 written = 0;
    s32 i;
    u8 first = *input;

    while (D_L00_004A3118[first & 0x7F] == 0xE0 && length > 0) {
        first = *++input;
        --length;
    }
    while (length >= 4 && (D_L00_004A3118[input[length - 1] & 0x7F] | 0x13) == 0xF3) {
        --length;
    }
    if ((length & 3) != 0) {
        return -1;
    }
    if (length > 0) {
        const u8 *next = input + 1;
        i = 0;
        do {
            u64 a = D_L00_004A3118[first & 0x7F];
            u64 b = D_L00_004A3118[next[0] & 0x7F];
            u64 c = D_L00_004A3118[next[1] & 0x7F];
            u64 d = D_L00_004A3118[next[2] & 0x7F];
            u64 word;
            next += 4;
            if ((a & 0x80) || (b & 0x80) || (c & 0x80) || (d & 0x80)) {
                return -1;
            }
            word = (d | (a << 18)) | ((c << 6) | (b << 12));
            i += 4;
            written += 3;
            *output++ = word >> 16;
            *output++ = word >> 8;
            *output++ = word;
            if (i >= length) {
                break;
            }
            first = next[-1];
        } while (1);
    }
    return written;
}
