#ifndef RAC4_PAL_DECODE_CHARACTER_H
#define RAC4_PAL_DECODE_CHARACTER_H

#include "common.h"

/* Decodes one UTF-8 style multi-byte character of s at *pos and advances *pos past it. */
static inline s16 decode_character(u8 *s, s32 *pos)
{
    s32 n;
    s32 c;

    n = 0;
    c = 0;
    while ((s[*pos] << n) & 0x80) {
        n++;
    }
    switch (n) {
    case 0:
        c = s[(*pos)++] & 0x7F;
        break;
    case 2:
        c = ((s[*pos] & 0x1F) << 6) | (s[*pos + 1] & 0x3F);
        *pos += 2;
        break;
    case 3:
        c = ((s[*pos] & 0xF) << 12) | ((s[*pos + 1] & 0x3F) << 6) | (s[*pos + 2] & 0x3F);
        *pos += 3;
        break;
    case 4:
        c = (((s[*pos] & 0xF) << 18) | ((s[*pos + 1] & 0x3F) << 12) | ((s[*pos + 2] & 0x3F) << 6)
             | (s[*pos + 3] & 0x3F)) & 0x1FFFFF;
        *pos += 4;
        break;
    case 5:
        c = (((s[*pos] & 0xF) << 24) | ((s[*pos + 1] & 0x3F) << 18) | ((s[*pos + 2] & 0x3F) << 12)
             | ((s[*pos + 3] & 0x3F) << 6) | (s[*pos + 4] & 0x3F)) & 0x3FFFFFF;
        *pos += 5;
        break;
    case 6:
        c = (((u32)s[*pos] << 30) | ((s[*pos + 1] & 0x3F) << 24) | ((s[*pos + 2] & 0x3F) << 18)
             | ((s[*pos + 3] & 0x3F) << 12) | ((s[*pos + 4] & 0x3F) << 6) | (s[*pos + 5] & 0x3F))
            & 0x7FFFFFFF;
        *pos += 6;
        break;
    case 1:
    case 7:
        (*pos)++;
        c = 0x3F;
        break;
    }
    return c;
}

#endif
