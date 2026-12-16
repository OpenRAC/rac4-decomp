/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_005339D0 (same code), renamed to the US addresses retail uses. */
#include "common.h"

/* Return the number of bytes before the string terminator. */
static inline s32 byte_string_length(const s8 *text)
{
    const s8 *start = text;
    if (*text != 0) {
        do {
            ++text;
        } while (*text != 0);
    }
    return text - start;
}

s32 func_L00_0050B520(const s8 *text)
{
    return byte_string_length(text);
}
