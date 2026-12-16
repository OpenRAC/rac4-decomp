/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"

extern const u8 *D_0016E510;

/* Render the sixteen bytes as thirty-two hexadecimal digits. */
char *func_01EF2190__pal(const u8 *src, char *out)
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
