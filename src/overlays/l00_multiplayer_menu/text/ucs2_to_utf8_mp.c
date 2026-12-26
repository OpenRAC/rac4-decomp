#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern void ucs2_to_utf8_char(u8 *, u8 *);
/* Converts a zero-terminated 16-bit character string to UTF-8. */
void ucs2_to_utf8_mp(u8 *input, u8 *output) {
    s32 length = 0;
    u8 *p;
    u8 *d;
    if ((input[0] | input[1]) != 0) {
        p = input;
        do {
            d = output + length;
            ucs2_to_utf8_char(p, d);
            p += 2;
            length += libc_strlen(d);
        } while ((p[0] | p[1]) != 0);
    }
    output[length] = 0;
}
