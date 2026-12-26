/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern const u8 *hex_digit_characters;

/* Render the sixteen bytes as thirty-two hexadecimal digits. */
char *digest_to_hex_string(const u8 *src, char *out)
{
    const u8 *end = src + 16;
    char *dst = out;

    while (src < end) {
        *dst++ = hex_digit_characters[*src >> 4];
        *dst++ = hex_digit_characters[*src++ & 15];
    }
    *dst = 0;
    return out;
}
