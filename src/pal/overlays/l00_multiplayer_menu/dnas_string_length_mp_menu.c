/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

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

s32 dnas_string_length_mp_menu(const s8 *text)
{
    return byte_string_length(text);
}

/* Returns the number of bytes before a string's terminator. */
s32 dnas_string_length(const s8 *text)
{
    return byte_string_length(text);
}
