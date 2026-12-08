/* cflags: @ee296 -O2 -G0 -mno-split-addresses -Wa,-mips4 */
/*
 * PAL near match. SIZE ours 112 / disc 108.
 *
 * The lookup expressions use different temporaries and an extra move. Both materializations of the PAL table pointer move.
 * 0/2 checked references match at their offsets; 2 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EF2190 nonmatching/pal/net/func_01EF2190.c --diff
 */
#include "common.h"

extern const u8 *D_0016E510;

/* Render the sixteen bytes as thirty-two hexadecimal digits. */
char *func_01EF2190(const u8 *src, char *out)
{
    const u8 *end = src + 16;
    char *dst = out;

    while (src < end) {
        *dst++ = D_0016E510[*src >> 4];
        *dst++ = D_0016E510[*src++ & 15];
    }
    *dst = 0;
    return out;
}
