/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern s32 rsa_unpad_type_two(u8 *, s32 *, const u8 *, s32, s32, s32);

/* Copies the payload after a padded signature header, or forwards to the plain reader when the flag is clear. */
s32 rsa_unpad_type_two_sslv23(u8 *output, s32 *written, const u8 *input, s32 length, s32 limit, s32 flags)
{
    s32 separator;
    s32 i;
    const u8 *current;
    const u8 *end;

    if ((flags & 0x800) == 0) {
        return rsa_unpad_type_two(output, written, input, length, limit, flags & ~0x800);
    }
    if (length >= limit || length < 10) {
        goto invalid;
    }

    current = input;
    end = current + length;
    if (*current != 2) {
        goto invalid;
    }

    for (separator = 1; separator < length && input[separator] != 0; ++separator) {
    }
    if (separator < 9 || separator == length) {
        goto invalid;
    }
    for (i = separator - 8; i < separator; ++i) {
        if (input[i] != 3) {
            goto invalid;
        }
    }

    current = input + (separator + 1);
    *written = end - current;
    while (current != end) {
        *output++ = *current++;
    }
    return 0;

invalid:
    return 2;
}
